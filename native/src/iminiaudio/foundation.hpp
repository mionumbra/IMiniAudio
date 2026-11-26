#pragma once
#include <algorithm>
#include <atomic>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <functional>
#include <limits>
#include <memory>
#include <map>
#include <stdexcept>
#include <string>
#include <typeindex>
#include <utility>
#include <vector>

namespace ima {
using Handle = std::uint64_t;
class BindingError : public std::runtime_error {
public:
    explicit BindingError(const std::string& message) : std::runtime_error(message) {}
};
inline std::size_t checked_bytes(std::uint64_t frames, std::uint64_t channels, std::uint64_t bytes_per_sample) {
    if (channels == 0 || bytes_per_sample == 0) throw BindingError("PCM channels and sample width must be positive");
    constexpr auto limit = std::numeric_limits<std::size_t>::max();
    if (channels > limit / bytes_per_sample) throw BindingError("PCM frame size overflow");
    const auto stride = channels * bytes_per_sample;
    if (frames > limit / stride) throw BindingError("PCM buffer size overflow");
    return static_cast<std::size_t>(frames * stride);
}

// Only the serialized control path accesses the registry. Object addresses never move.
class Registry {
public:
    struct Entry {
        void* pointer = nullptr;
        std::type_index type{typeid(void)};
        bool owned = false;
        std::uint32_t generation = 1;
        std::size_t bytes = 0;
        std::uint32_t capabilities = 0;
        std::vector<Handle> dependencies;
        std::map<std::string,Handle,std::less<>> links;
        std::vector<std::shared_ptr<void>> keep_alive;
        std::map<std::string,std::shared_ptr<void>,std::less<>> attachments;
        std::function<void()> destroy;
    };
private:
    std::vector<std::unique_ptr<Entry>> slots_;
    std::vector<std::uint32_t> generations_;
    std::vector<std::size_t> free_;
    static std::size_t index(Handle handle) { return static_cast<std::uint32_t>(handle) - 1ULL; }
    Handle insert(std::unique_ptr<Entry> entry) {
        for (auto dependency : entry->dependencies) inspect(dependency);
        std::size_t slot;
        if (free_.empty()) {
            if (slots_.size() >= UINT32_MAX - 1ULL) throw BindingError("Native handle capacity exceeded");
            slot = slots_.size(); slots_.push_back(nullptr); generations_.push_back(1);
        } else { slot = free_.back(); free_.pop_back(); }
        entry->generation = generations_[slot];
        slots_[slot] = std::move(entry);
        return (static_cast<Handle>(generations_[slot]) << 32U) | (slot + 1ULL);
    }
    bool depends_on(const Entry& entry, Handle handle) const {
        for (auto dependency : entry.dependencies) {
            if (dependency == handle) return true;
            if (depends_on(inspect(dependency), handle)) return true;
        }
        for(const auto& link:entry.links) { if(link.second==handle || depends_on(inspect(link.second),handle)) return true; }
        return false;
    }
    void erase(std::size_t slot) {
        slots_[slot].reset();
        if (generations_[slot] < 0x7fffffffU) { ++generations_[slot]; free_.push_back(slot); }
    }
    void invalidate_views(Handle parent) {
        std::vector<Handle> children;
        for (std::size_t i = 0; i < slots_.size(); ++i) {
            if (slots_[i] && !slots_[i]->owned && depends_on(*slots_[i], parent))
                children.push_back((static_cast<Handle>(generations_[i]) << 32U) | (i + 1ULL));
        }
        for (auto child : children) { if(slots_[index(child)] && slots_[index(child)]->generation==static_cast<std::uint32_t>(child>>32U)) {invalidate_views(child); erase(index(child));} }
    }
public:
    Registry() = default;
    Registry(const Registry&) = delete;
    Registry& operator=(const Registry&) = delete;
    ~Registry() { try { shutdown(); } catch (...) {} }
    Entry& inspect(Handle handle) {
        if (handle == 0 || static_cast<std::uint32_t>(handle) == 0 || index(handle) >= slots_.size()) throw BindingError("Invalid native handle");
        auto& slot = slots_[index(handle)];
        if (!slot || slot->generation != static_cast<std::uint32_t>(handle >> 32U)) throw BindingError("Stale native handle");
        return *slot;
    }
    const Entry& inspect(Handle handle) const { return const_cast<Registry*>(this)->inspect(handle); }
    template<class T> T* get(Handle handle) {
        auto& entry = inspect(handle);
        if (entry.type != std::type_index(typeid(std::remove_cv_t<T>))) throw BindingError("Native handle type mismatch");
        return static_cast<T*>(entry.pointer);
    }
    template<class T> Handle own(std::unique_ptr<T> value, std::vector<Handle> dependencies = {}, std::function<void(T*)> uninit = {}) {
        if (!value) throw BindingError("Cannot register a null native object");
        auto shared = std::shared_ptr<T>(value.release(), [uninit](T* pointer) { if (uninit) uninit(pointer); delete pointer; });
        auto entry = std::make_unique<Entry>();
        entry->pointer = shared.get(); entry->type = typeid(T); entry->owned = true; entry->bytes = sizeof(T);
        entry->dependencies = std::move(dependencies);
        entry->destroy = [shared = std::move(shared)]() mutable { shared.reset(); };
        return insert(std::move(entry));
    }
    template<class T> Handle own_raw(T* value,std::vector<Handle> dependencies,std::function<void(T*)> deleter) {
        if(!value)throw BindingError("Cannot register a null native allocation");
        auto shared=std::shared_ptr<T>(value,std::move(deleter));auto entry=std::make_unique<Entry>();
        entry->pointer=value;entry->type=typeid(T);entry->owned=true;entry->bytes=sizeof(T);entry->dependencies=std::move(dependencies);
        entry->destroy=[shared=std::move(shared)]()mutable{shared.reset();};return insert(std::move(entry));
    }
    template<class T> Handle borrow(T* pointer, Handle parent, std::uint32_t capabilities = 0) {
        if (!pointer) return 0;
        inspect(parent);
        // Mutable next/current links may outlive the query that produced this alias.
        // Bind to an independently registered owner whenever its address is known.
        const auto type=std::type_index(typeid(std::remove_cv_t<T>));
        for(std::size_t i=0;i<slots_.size();++i) {
            const auto& owner=slots_[i];
            if(owner && owner->owned && owner->pointer==pointer &&
               (owner->type==type || (capabilities && (owner->capabilities&capabilities)==capabilities))) {
                parent=(static_cast<Handle>(generations_[i])<<32U)|(i+1ULL);break;
            }
        }
        for(std::size_t i=0;i<slots_.size();++i) {
            const auto& existing=slots_[i];
            if(existing && !existing->owned && existing->pointer==pointer && existing->type==type && existing->dependencies==std::vector<Handle>{parent}) {
                existing->capabilities|=capabilities;
                return (static_cast<Handle>(generations_[i])<<32U)|(i+1ULL);
            }
        }
        auto entry = std::make_unique<Entry>();
        entry->pointer = const_cast<std::remove_const_t<T>*>(pointer); entry->type = typeid(std::remove_cv_t<T>);
        entry->dependencies = {parent};entry->capabilities=capabilities;
        if constexpr (!std::is_void_v<T>) entry->bytes = sizeof(T);
        return insert(std::move(entry));
    }
    bool has_owned_dependents(Handle handle) const {
        inspect(handle);
        for(const auto& slot:slots_) if(slot && slot->owned && depends_on(*slot,handle)) return true;
        return false;
    }
    void release(Handle handle) {
        auto& entry = inspect(handle);
        if (!entry.owned) throw BindingError("Borrowed native handles cannot be uninitialized");
        for (const auto& slot : slots_) if (slot && slot->owned && depends_on(*slot, handle)) throw BindingError("Native object still has live dependents");
        invalidate_views(handle);
        auto destroy = std::move(entry.destroy);
        // Keep retained input storage alive until the upstream uninitializer returns.
        if (destroy) destroy();
        erase(index(handle));
    }
    void release_view(Handle handle) {
        if (inspect(handle).owned) throw BindingError("Expected a borrowed native view");
        for (const auto& slot : slots_) if (slot && slot->owned && depends_on(*slot, handle)) throw BindingError("Native view still has live dependents");
        invalidate_views(handle); erase(index(handle));
    }
    void check_link(Handle owner,Handle target) const {
        inspect(owner);
        if(target && (owner==target || depends_on(inspect(target),owner))) throw BindingError("Cyclic native object link");
    }
    void set_link(Handle owner,const std::string& key,Handle target) {
        check_link(owner,target);auto& links=inspect(owner).links;if(target) links[key]=target;else links.erase(key);
    }
    template<class F> void for_each(F&& callback) {
        for(std::size_t i=0;i<slots_.size();++i)if(slots_[i])callback((static_cast<Handle>(generations_[i])<<32U)|(i+1ULL),*slots_[i]);
    }
    std::size_t live_count() const {
        return static_cast<std::size_t>(std::count_if(slots_.begin(), slots_.end(), [](const auto& item) { return static_cast<bool>(item); }));
    }
    void shutdown() {
        while (live_count()) {
            bool progress = false;
            for (std::size_t i = slots_.size(); i-- > 0;) {
                if (!slots_[i] || !slots_[i]->owned) continue;
                const Handle handle = (static_cast<Handle>(generations_[i]) << 32U) | (i + 1ULL);
                bool child = false;
                for (const auto& other : slots_) if (other && other->owned && depends_on(*other, handle)) { child = true; break; }
                if (!child) { release(handle); progress = true; }
            }
            if (!progress) {
                for (std::size_t i = 0; i < slots_.size(); ++i) if (slots_[i] && !slots_[i]->owned) { erase(i); progress = true; }
            }
            if (!progress) throw BindingError("Cyclic native ownership dependencies");
        }
    }
};

// Single producer/single consumer. The caller owns buffer capacity checks.
class PcmQueue {
    std::uint64_t capacity_;
    std::size_t stride_;
    std::vector<std::byte> storage_;
    alignas(64) std::atomic<std::uint64_t> write_{0};
    alignas(64) std::atomic<std::uint64_t> read_{0};
    std::atomic<std::uint64_t> dropped_{0}, underrun_{0};
public:
    PcmQueue(std::uint64_t capacity, std::uint32_t channels, std::uint32_t bytes_per_sample)
        : capacity_(capacity), stride_(checked_bytes(1, channels, bytes_per_sample)), storage_(checked_bytes(capacity, channels, bytes_per_sample)) {
        if (capacity == 0 || capacity > (UINT64_MAX >> 1U)) throw BindingError("PCM queue capacity must be positive and bounded");
    }
    std::size_t stride() const noexcept { return stride_; }
    std::uint64_t capacity() const noexcept { return capacity_; }
    std::uint64_t available_read() const noexcept { return write_.load(std::memory_order_acquire) - read_.load(std::memory_order_acquire); }
    std::uint64_t dropped_frames() const noexcept { return dropped_.load(std::memory_order_relaxed); }
    std::uint64_t underrun_frames() const noexcept { return underrun_.load(std::memory_order_relaxed); }
    std::uint64_t write(const void* source, std::uint64_t requested) noexcept {
        if (!source && requested) { dropped_.fetch_add(requested, std::memory_order_relaxed); return 0; }
        const auto position = write_.load(std::memory_order_relaxed);
        const auto used = position - read_.load(std::memory_order_acquire);
        const auto count = std::min(requested, capacity_ - used);
        const auto first = std::min(count, capacity_ - position % capacity_);
        if (first) std::memcpy(storage_.data() + (position % capacity_) * stride_, source, static_cast<std::size_t>(first) * stride_);
        if (count > first) std::memcpy(storage_.data(), static_cast<const std::byte*>(source) + first * stride_, static_cast<std::size_t>(count - first) * stride_);
        write_.store(position + count, std::memory_order_release);
        dropped_.fetch_add(requested - count, std::memory_order_relaxed);
        return count;
    }
    std::uint64_t read(void* destination, std::uint64_t requested, bool zero_fill) noexcept {
        if (!destination && requested) return 0;
        const auto position = read_.load(std::memory_order_relaxed);
        const auto count = std::min(requested, write_.load(std::memory_order_acquire) - position);
        const auto first = std::min(count, capacity_ - position % capacity_);
        if (first) std::memcpy(destination, storage_.data() + (position % capacity_) * stride_, static_cast<std::size_t>(first) * stride_);
        if (count > first) std::memcpy(static_cast<std::byte*>(destination) + first * stride_, storage_.data(), static_cast<std::size_t>(count - first) * stride_);
        if (zero_fill && requested > count && requested <= std::numeric_limits<std::size_t>::max() / stride_)
            std::memset(static_cast<std::byte*>(destination) + count * stride_, 0, static_cast<std::size_t>(requested - count) * stride_);
        read_.store(position + count, std::memory_order_release);
        underrun_.fetch_add(requested - count, std::memory_order_relaxed);
        return count;
    }
};

struct Event {
    std::uint32_t kind = 0;
    Handle object = 0;
    std::uint64_t token = 0, frames = 0;
    char message[256]{};
};
// Preallocated bounded MPSC queue; producers do at most 32 CAS attempts.
class EventQueue {
    struct Cell { std::atomic<std::uint64_t> sequence{0}; Event event{}; };
    std::size_t capacity_;
    std::unique_ptr<Cell[]> cells_;
    alignas(64) std::atomic<std::uint64_t> write_{0};
    alignas(64) std::atomic<std::uint64_t> read_{0};
    std::atomic<std::uint64_t> dropped_{0};
public:
    explicit EventQueue(std::size_t capacity) : capacity_(capacity), cells_(std::make_unique<Cell[]>(capacity)) {
        if (capacity < 2) throw BindingError("Event queue capacity must be at least two");
        for (std::size_t i = 0; i < capacity; ++i) cells_[i].sequence.store(i, std::memory_order_relaxed);
    }
    bool push(const Event& event) noexcept {
        auto position = write_.load(std::memory_order_relaxed);
        for (int attempt = 0; attempt < 32; ++attempt) {
            auto& cell = cells_[position % capacity_];
            const auto sequence = cell.sequence.load(std::memory_order_acquire);
            const auto difference = static_cast<std::int64_t>(sequence - position);
            if (difference < 0) break;
            if (difference == 0 && write_.compare_exchange_weak(position, position + 1, std::memory_order_relaxed)) {
                cell.event = event; cell.sequence.store(position + 1, std::memory_order_release); return true;
            }
            position = write_.load(std::memory_order_relaxed);
        }
        dropped_.fetch_add(1, std::memory_order_relaxed); return false;
    }
    bool pop(Event& event) noexcept {
        const auto position = read_.load(std::memory_order_relaxed);
        auto& cell = cells_[position % capacity_];
        if (cell.sequence.load(std::memory_order_acquire) != position + 1) return false;
        event = cell.event;
        cell.sequence.store(position + capacity_, std::memory_order_release);
        read_.store(position + 1, std::memory_order_relaxed); return true;
    }
    std::uint64_t dropped() const noexcept { return dropped_.load(std::memory_order_relaxed); }
};
} // namespace ima
