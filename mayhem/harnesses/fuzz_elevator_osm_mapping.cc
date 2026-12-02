// elevator-id to OSM-id mapping CSV (operator-supplied file): motis::parse_elevator_id_osm_mapping(std::string_view), the entry the elevator updater feeds the fetched body to.
#include <cstddef>
#include <cstdint>
#include <exception>
#include <string_view>

#include "motis/elevators/parse_elevator_id_osm_mapping.h"

extern "C" int LLVMFuzzerTestOneInput(uint8_t const* data, size_t size) {
  try {
    (void)motis::parse_elevator_id_osm_mapping(
        std::string_view{reinterpret_cast<char const*>(data), size});
  } catch (std::exception const&) {
  }
  return 0;
}
