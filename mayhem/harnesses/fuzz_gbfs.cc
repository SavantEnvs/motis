// GBFS feed JSON (third-party bike/scooter sharing feeds fetched by motis' gbfs updater):
// the input is one JSON document; its first byte selects which motis::gbfs loader consumes it,
// mirroring how gbfs::update hands each fetched feed file to its loader. Fresh provider per input.
#include <cstddef>
#include <cstdint>
#include <exception>
#include <string_view>

#include "boost/json.hpp"

#include "motis/gbfs/data.h"
#include "motis/gbfs/parser.h"

using namespace motis::gbfs;

extern "C" int LLVMFuzzerTestOneInput(uint8_t const* data, size_t size) {
  if (size < 1) {
    return 0;
  }
  auto const sel = data[0] % 7U;
  auto const json =
      std::string_view{reinterpret_cast<char const*>(data + 1), size - 1};
  boost::system::error_code ec;
  auto const root = boost::json::parse(json, ec);
  if (ec) {
    return 0;
  }
  auto provider = gbfs_provider{.id_ = "fuzz"};
  try {
    switch (sel) {
      case 0: (void)parse_discovery(root); break;
      case 1: load_system_information(provider, root); break;
      case 2: load_station_information(provider, root); break;
      case 3:
        // station_status refers to stations; load the same document as both.
        load_station_information(provider, root);
        load_station_status(provider, root);
        break;
      case 4: load_vehicle_types(provider, root); break;
      case 5:
        load_vehicle_types(provider, root);
        load_vehicle_status(provider, root);
        break;
      default: load_geofencing_zones(provider, root); break;
    }
  } catch (std::exception const&) {
  }
  return 0;
}
