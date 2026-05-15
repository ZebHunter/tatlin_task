#include "config.hpp"
#include "sorter.hpp"
#include "tape.hpp"

#include <iostream>

int main(int argc, char** argv) {
    if (argc < 3) {
        std::cerr << "usage: tatlin <input.bin> <output.bin> [config.json]" << std::endl;
        return 1;
    }

    const std::filesystem::path input_path = argv[1];
    const std::filesystem::path output_path = argv[2];
    const std::filesystem::path config_path = (argc >= 4) ? argv[3] : "config.json";

    try {
        const Config cfg(config_path);
        FileTape input(input_path, cfg.timing());
        FileTape output(output_path, cfg.timing(), true);
        TapeSorter sorter(cfg.timing(), cfg.M(), "tmp");
        sorter.sort(input, output);
    } catch (const std::exception& ex) {
        std::cerr << "error: " << ex.what() << std::endl;
        return 1;
    }

    return 0;
}
