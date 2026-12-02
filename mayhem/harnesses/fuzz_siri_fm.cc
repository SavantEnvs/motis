// SIRI-FM facility-monitoring XML (elevator status feed): motis::parse_siri_fm(std::string_view), the entry the elevator updater feeds the fetched body to.
#include <cstddef>
#include <cstdint>
#include <exception>
#include <string_view>

#include "motis/elevators/parse_siri_fm.h"

extern "C" int LLVMFuzzerTestOneInput(uint8_t const* data, size_t size) {
  try {
    (void)motis::parse_siri_fm(
        std::string_view{reinterpret_cast<char const*>(data), size});
  } catch (std::exception const&) {
  }
  return 0;
}
