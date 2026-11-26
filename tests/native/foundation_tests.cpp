#include "iminiaudio/foundation.hpp"
#include <array>
#include <iostream>
#include <thread>
#include <vector>
using namespace ima;
static int checks=0;
#define CHECK(condition) do { ++checks; if (!(condition)) throw std::runtime_error(#condition); } while (false)
template<class F> bool rejects(F f) { try { f(); return false; } catch (const BindingError&) { return true; } }
int main() {
 try {
  Registry registry;
  auto parent=registry.own<int>(std::make_unique<int>(17));
  CHECK(*registry.get<int>(parent)==17);
  CHECK(rejects([&]{ registry.get<float>(parent); }));
  auto child=registry.own<int>(std::make_unique<int>(23), {parent});
  CHECK(rejects([&]{ registry.release(parent); }));
  auto view=registry.borrow(registry.get<int>(parent), parent);
  CHECK(rejects([&]{ registry.release(view); }));
  registry.release(child);
  registry.release(parent);
  CHECK(rejects([&]{ registry.get<int>(view); }));
  CHECK(rejects([&]{ registry.release(parent); }));
  auto next=registry.own<int>(std::make_unique<int>(31));
  CHECK(next!=parent);
  CHECK(rejects([&]{ registry.get<int>(parent); }));
  registry.shutdown();
  CHECK(registry.live_count()==0);
  auto ancestor=registry.own<int>(std::make_unique<int>(1));
  auto borrowed=registry.borrow(registry.get<int>(ancestor),ancestor);
  auto dependent=registry.own<int>(std::make_unique<int>(2),{borrowed});
  CHECK(rejects([&]{registry.release(ancestor);}));
  CHECK(rejects([&]{registry.release_view(borrowed);}));
  registry.release(dependent);
  registry.release(ancestor);
  CHECK(rejects([&]{registry.get<int>(borrowed);}));
  CHECK(rejects([&]{ checked_bytes(UINT64_MAX, 2, 4); }));
  CHECK(checked_bytes(3, 2, 4)==24);
  CHECK(rejects([&]{ PcmQueue invalid(0,2,4); }));
  PcmQueue pcm(4,2,4);
  std::array<float,12> source{1,2,3,4,5,6,7,8,9,10,11,12};
  std::array<float,12> output{};
  CHECK(pcm.write(source.data(),4)==4);
  CHECK(pcm.write(source.data()+8,2)==0);
  CHECK(pcm.dropped_frames()==2);
  CHECK(pcm.read(output.data(),3,false)==3);
  CHECK(output[0]==1 && output[5]==6);
  CHECK(pcm.write(source.data()+8,2)==2);
  CHECK(pcm.read(output.data(),4,true)==3);
  CHECK(output[0]==7 && output[1]==8 && output[2]==9 && output[5]==12 && output[6]==0 && output[7]==0);
  CHECK(pcm.underrun_frames()==1);
  CHECK(pcm.available_read()==0);
  EventQueue events(2);
  Event event{}; event.kind=1; event.object=next;
  CHECK(events.push(event)); CHECK(events.push(event)); CHECK(!events.push(event));
  CHECK(events.dropped()==1);
  Event received{}; CHECK(events.pop(received)); CHECK(received.object==next);
  CHECK(events.pop(received)); CHECK(!events.pop(received));
  EventQueue concurrent(1024);
  constexpr int count=20000;
  std::atomic<int> finished{0};
  std::thread a([&]{ for(int i=0;i<count;++i) { Event e{};e.kind=1;concurrent.push(e); } ++finished; });
  std::thread b([&]{ for(int i=0;i<count;++i) { Event e{};e.kind=2;concurrent.push(e); } ++finished; });
  std::uint64_t consumed=0;
  while(finished.load()!=2) { if(concurrent.pop(received)) ++consumed; }
  a.join(); b.join();
  while(concurrent.pop(received)) ++consumed;
  CHECK(consumed+concurrent.dropped()==2*count);
  PcmQueue streaming(257,1,sizeof(std::uint32_t));std::atomic<bool> sourceDone{false};std::atomic<bool> contentOk{true};
  constexpr std::uint32_t total=50000;
  std::thread producer([&]{for(std::uint32_t i=0;i<total;){if(streaming.write(&i,1)==1)++i;else std::this_thread::yield();}sourceDone=true;});
  std::uint32_t expected=0;
  while(expected<total){std::uint32_t sample=UINT32_MAX;if(streaming.read(&sample,1,false)==1){if(sample!=expected)contentOk=false;++expected;}else std::this_thread::yield();}
  producer.join();CHECK(sourceDone.load());CHECK(contentOk.load());CHECK(streaming.available_read()==0);
  std::cout<<"IMINIAUDIO_FOUNDATION_RESULT checks="<<checks<<" failures=0\n";
  return 0;
 } catch(const std::exception& error) { std::cerr<<"FAIL: "<<error.what()<<"\n"; return 1; }
}
