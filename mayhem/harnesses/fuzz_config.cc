// motis config.yml (YAML via reflect-cpp): motis::config::read(std::string const&) parses and
// validates the whole configuration, exactly as `motis server`/`motis import` do with config.yml.
#include <cstddef>
#include <cstdint>
#include <exception>
#include <string>

#include "motis/config.h"

extern "C" int LLVMFuzzerTestOneInput(uint8_t const* data, size_t size) {
  try {
    auto const c = motis::config::read(
        std::string{reinterpret_cast<char const*>(data), size});
    (void)c;
  } catch (std::exception const&) {
  }
  return 0;
}
