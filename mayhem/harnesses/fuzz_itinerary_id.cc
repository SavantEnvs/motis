// Itinerary id of the refresh-itinerary endpoint (GET /api/v5/refresh-itinerary?id=...):
// motis::decode_itinerary_id(std::string const&) base64-decodes the id, parses it as the
// ItineraryId protobuf and joins interlined legs. It throws net::bad_request_exception on bad ids.
// fuzz.cmake compiles decode_itinerary_id + join_interlined from upstream's src/itinerary_id.cc on
// their own (the rest of that file needs the whole timetable/routing stack).
#include <cstddef>
#include <cstdint>
#include <exception>
#include <string>

#include "itinerary_id.pb.h"

namespace motis {
ItineraryId decode_itinerary_id(std::string const& base64_id);
}  // namespace motis

extern "C" int LLVMFuzzerTestOneInput(uint8_t const* data, size_t size) {
  try {
    (void)motis::decode_itinerary_id(
        std::string{reinterpret_cast<char const*>(data), size});
  } catch (std::exception const&) {
  }
  return 0;
}
