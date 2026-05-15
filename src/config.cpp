#include "config.hpp"

#include <fstream>
#include <nlohmann/json.hpp>
#include <stdexcept>

Config::Config(const std::filesystem::path& path) {
    std::ifstream in(path);
    if (!in) throw std::runtime_error("cannot open config file: " + path.string());
    
    nlohmann::json j;
    in >> j;
    timing_.read = std::chrono::milliseconds(j.value("read_ms", 0));
    timing_.write = std::chrono::milliseconds(j.value("write_ms", 0));
    timing_.rewind = std::chrono::milliseconds(j.value("rewind_ms", 0));
    timing_.shift = std::chrono::milliseconds(j.value("shift_ms", 0));
    M_ = j.value("M", std::size_t{1} << 20);

    if (M_ < sizeof(std::int32_t)) throw std::runtime_error("M too small");
}
