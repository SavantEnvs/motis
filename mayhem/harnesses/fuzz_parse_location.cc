// HTTP request-parameter parsers (src/parse_location.cc): the first byte picks the parser, the rest is
// the raw query value — motis::parse_location (fromPlace/toPlace/... "lat,lon[,level]"),
// motis::parse_cursor (pageCursor "EARLIER|<unix>"/"LATER|<unix>") or motis::parse_iso_date (date).
// Invalid values are rejected by the parsers themselves (std::nullopt / net::bad_request_exception).
#include <cstddef>
#include <cstdint>
#include <exception>
#include <string_view>

#include "motis/parse_location.h"

extern "C" int LLVMFuzzerTestOneInput(uint8_t const* data, size_t size) {
  if (size < 1) {
    return -1;
  }
  auto const s =
      std::string_view{reinterpret_cast<char const*>(data) + 1, size - 1};
  try {
    switch (data[0] % 3) {
      case 0: (void)motis::parse_location(s); break;
      case 1: (void)motis::parse_cursor(s); break;
      default: (void)motis::parse_iso_date(s); break;
    }
  } catch (std::exception const&) {
  }
  return 0;
}
