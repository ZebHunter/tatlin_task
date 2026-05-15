#include "../libs/simple_test.hpp"

#include "sorter.hpp"
#include "tape.hpp"

#include "test_common.hpp"

#include <random>

namespace {

void run_sort(const std::vector<std::int32_t>& input, std::size_t M, const std::filesystem::path& dir) {
    const auto in = dir / "in.bin";
    const auto out = dir / "out.bin";
    write_tape_file(in, input);

    FileTape input_tape(in, zero_timing());
    FileTape output_tape(out, zero_timing(), true);
    TapeSorter sorter(zero_timing(), M, dir / "tmp");
    sorter.sort(input_tape, output_tape);
}

void expect_sorted(const std::vector<std::int32_t>& input, std::size_t M, const char* tag) {
    const auto dir = test_work_dir(std::string("sort_") + tag);
    run_sort(input, M, dir);
    ASSERT_EQ(read_tape_file(dir / "out.bin"), sorted_copy(input));
    remove_dir(dir);
}

}

TEST(sorter, empty_input) {
    expect_sorted({}, 4096, "empty");
}

TEST(sorter, single_element) {
    expect_sorted({42}, 4096, "single");
}

TEST(sorter, small_sequence) {
    expect_sorted({3, 1, 4, 1, 5, 9, 2, 6}, 4096, "small");
}

TEST(sorter, already_sorted) {
    expect_sorted({1, 2, 3, 4, 5}, 4096, "sorted");
}

TEST(sorter, reverse_sorted) {
    expect_sorted({9, 8, 7, 6, 5, 4, 3, 2, 1}, 4096, "reverse");
}

TEST(sorter, all_equal) {
    expect_sorted({5, 5, 5, 5, 5}, 4096, "equal");
}

TEST(sorter, negative_values) {
    expect_sorted({-3, 10, -1, 0, 7, -8}, 4096, "negative");
}

TEST(sorter, tiny_M_16_bytes) {
    std::vector<std::int32_t> data;
    for (int i = 40; i >= 1; --i) {
        data.push_back(i);
    }
    expect_sorted(data, 16, "tiny_M");
}

TEST(sorter, M_8_one_element_chunk) {
    expect_sorted({5, 4, 3, 2, 1}, 8, "M8");
}

TEST(sorter, M_4_minimum) {
    expect_sorted({4, 3, 2, 1}, 4, "M4");
}

TEST(sorter, random_medium) {
    std::vector<std::int32_t> data(500);
    std::mt19937 rng(12345);
    std::uniform_int_distribution<std::int32_t> dist(-100000, 100000);
    for (auto& v : data) {
        v = dist(rng);
    }
    expect_sorted(data, 2048, "random500");
}

TEST(sorter, random_large) {
    std::vector<std::int32_t> data(5000);
    std::mt19937 rng(99);
    std::uniform_int_distribution<std::int32_t> dist(-1000, 1000);
    for (auto& v : data) {
        v = dist(rng);
    }
    expect_sorted(data, 65536, "random5k");
}

TEST(sorter, output_same_length_as_input) {
    const auto dir = test_work_dir("sort_len");
    const std::vector<std::int32_t> input{9, 1, 5, 3, 7};
    run_sort(input, 4096, dir);
    ASSERT_EQ(read_tape_file(dir / "out.bin").size(), input.size());
    remove_dir(dir);
}
