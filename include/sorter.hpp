#ifndef SORTER_HPP
#define SORTER_HPP

#include "config.hpp"
#include "tape.hpp"

#include <filesystem>

class TapeSorter {
public:
    TapeSorter(TapeTiming timing, std::size_t M, std::filesystem::path tmp_dir);
    void sort(FileTape& input, FileTape& output);

private:
    TapeTiming timing_;
    std::size_t M_;
    std::filesystem::path tmp_dir_;
};

#endif
