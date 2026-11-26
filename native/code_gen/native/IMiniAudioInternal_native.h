// ##### extgen :: Auto-generated file do not edit!! #####

#pragma once
#include <cstdint>
#include <string_view>
#include <vector>
#include <array>
#include <optional>
#include "core/GMExtWire.h"

namespace gm_consts
{
}


namespace gm_enums
{
}


namespace gm_structs
{

}

namespace gm::wire::codec
{
}

namespace gm::wire::details
{
}

gm::wire::DataStream ima_native_call(std::string_view name, const gm::wire::GMValue& args, gm::wire::GMBuffer buffer, std::uint32_t capacity);
void ima_native_shutdown();
std::int32_t ima_native_copy(gm::wire::GMBuffer source, gm::wire::GMBuffer destination, std::uint32_t sourceOffset, std::uint32_t destinationOffset, std::uint32_t bytes);
