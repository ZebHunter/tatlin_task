#pragma once

#include "sorter.hpp"
#include "tape.hpp"
#include "tape_format.hpp"

#include <algorithm>
#include <chrono>
#include <filesystem>
#include <fstream>
#include <random>
#include <string>
#include <vector>

inline std::filesystem::path test_work_dir(const std::string& name) {
    const auto dir = std::filesystem::temp_directory_path() / ("tatlin_" + name);
    std::filesystem::create_directories(dir);
    return dir;
}

inline void remove_dir(const std::filesystem::path& dir) {
    std::error_code ec;
    std::filesystem::remove_all(dir, ec);
}

inline void write_tape_file(const std::filesystem::path& path, const std::vector<std::int32_t>& data) {
    std::ofstream out(path, std::ios::binary | std::ios::trunc);
    for (const std::int32_t v : data) {
        char bytes[4]{};
        tape_format::to_le(v, bytes);
        out.write(bytes, sizeof bytes);
    }
}

inline std::vector<std::int32_t> read_tape_file(const std::filesystem::path& path) {
    std::ifstream in(path, std::ios::binary);
    in.seekg(0, std::ios::end);
    const auto bytes = static_cast<std::size_t>(in.tellg());
    in.seekg(0, std::ios::beg);
    std::vector<std::int32_t> data(bytes / sizeof(std::int32_t));
    for (std::int32_t& v : data) {
        char raw[4]{};
        in.read(raw, sizeof raw);
        v = tape_format::from_le(raw);
    }
    return data;
}

inline std::vector<std::int32_t> sorted_copy(std::vector<std::int32_t> data) {
    std::sort(data.begin(), data.end());
    return data;
}

inline TapeTiming zero_timing() {
    return TapeTiming{};
}

inline void run_sort_in_dir(
    const std::filesystem::path& dir,
    const std::vector<std::int32_t>& input,
    std::size_t M) {
    const auto in = dir / "in.bin";
    const auto out = dir / "out.bin";
    write_tape_file(in, input);

    FileTape input_tape(in, zero_timing());
    FileTape output_tape(out, zero_timing(), true);
    TapeSorter sorter(zero_timing(), M, dir / "tmp");
    sorter.sort(input_tape, output_tape);
}
