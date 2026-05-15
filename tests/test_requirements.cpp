#include "../libs/simple_test.hpp"

#include "config.hpp"
#include "sorter.hpp"
#include "tape.hpp"

#include "test_common.hpp"

#include <cstdlib>
#include <fstream>

#ifndef TATLIN_BIN
#define TATLIN_BIN "./tatlin"
#endif

TEST(requirements, temp_tape_in_tmp_dir) {
    const auto dir = test_work_dir("req_tmp");
    write_tape_file(dir / "in.bin", {3, 1, 2});
    run_sort_in_dir(dir, {3, 1, 2}, 4096);

    ASSERT_TRUE(std::filesystem::is_directory(dir / "tmp"));
    ASSERT_EQ(read_tape_file(dir / "out.bin"), (std::vector<std::int32_t>{1, 2, 3}));

    remove_dir(dir);
}

TEST(requirements, temp_file_removed_after_sort) {
    const auto dir = test_work_dir("req_cleanup");
    const auto aux = dir / "tmp" / "aux.bin";
    run_sort_in_dir(dir, {2, 1}, 4096);

    ASSERT_FALSE(std::filesystem::exists(aux));

    remove_dir(dir);
}

TEST(requirements, sorts_input_tape_to_output_tape) {
    const auto dir = test_work_dir("req_io");
    run_sort_in_dir(dir, {100, 1, 50, 2}, 4096);
    ASSERT_EQ(read_tape_file(dir / "out.bin"), (std::vector<std::int32_t>{1, 2, 50, 100}));
    remove_dir(dir);
}

TEST(requirements, works_when_M_smaller_than_data) {
    std::vector<std::int32_t> data;
    for (int i = 100; i >= 1; --i) {
        data.push_back(i);
    }
    const auto dir = test_work_dir("req_small_M");
    run_sort_in_dir(dir, data, 32);
    ASSERT_EQ(read_tape_file(dir / "out.bin"), sorted_copy(data));
    remove_dir(dir);
}

TEST(requirements, config_without_recompile) {
    const auto dir = test_work_dir("req_cfg");
    const auto cfg_path = dir / "config.json";
    {
        std::ofstream f(cfg_path);
        f << R"({"read_ms":0,"write_ms":0,"rewind_ms":0,"shift_ms":0,"M":2048})";
    }

    const Config cfg(cfg_path);
    ASSERT_EQ(cfg.M(), 2048u);
    ASSERT_NO_THROW(TapeSorter(cfg.timing(), cfg.M(), dir / "tmp"));

    remove_dir(dir);
}

TEST(requirements, console_app_sorts_files) {
    const auto dir = test_work_dir("req_cli");
    const auto in = dir / "in.bin";
    const auto out = dir / "out.bin";
    const auto cfg = dir / "config.json";
    write_tape_file(in, {3, 1, 4, 1, 5});

    {
        std::ofstream f(cfg);
        f << R"({"read_ms":0,"write_ms":0,"rewind_ms":0,"shift_ms":0,"M":1048576})";
    }

    const std::string cmd = std::string(TATLIN_BIN) + " \"" + in.string() + "\" \"" + out.string() + "\" \"" +
                            cfg.string() + "\"";
    ASSERT_EQ(std::system(cmd.c_str()), 0);
    ASSERT_EQ(read_tape_file(out), (std::vector<std::int32_t>{1, 1, 3, 4, 5}));

    remove_dir(dir);
}
