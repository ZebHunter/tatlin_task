#include "../libs/simple_test.hpp"

#include "config.hpp"

#include "test_common.hpp"

#include <fstream>

TEST(config, loads_timing_and_M) {
    const auto dir = test_work_dir("cfg_load");
    const auto path = dir / "cfg.json";
    {
        std::ofstream f(path);
        f << R"({"read_ms":1,"write_ms":2,"rewind_ms":3,"shift_ms":4,"M":8192})";
    }

    const Config cfg(path);
    ASSERT_EQ(cfg.timing().read.count(), 1);
    ASSERT_EQ(cfg.timing().write.count(), 2);
    ASSERT_EQ(cfg.timing().rewind.count(), 3);
    ASSERT_EQ(cfg.timing().shift.count(), 4);
    ASSERT_EQ(cfg.M(), 8192u);

    remove_dir(dir);
}

TEST(config, default_M_when_missing) {
    const auto dir = test_work_dir("cfg_default");
    const auto path = dir / "cfg.json";
    {
        std::ofstream f(path);
        f << R"({"read_ms":0,"write_ms":0,"rewind_ms":0,"shift_ms":0})";
    }

    const Config cfg(path);
    ASSERT_EQ(cfg.M(), 1048576u);

    remove_dir(dir);
}

TEST(config, throws_on_missing_file) {
    ASSERT_ANY_THROW(Config(std::filesystem::path("/nonexistent/tatlin_config.json")));
}

TEST(config, throws_when_M_too_small) {
    const auto dir = test_work_dir("cfg_small_M");
    const auto cfg_path = dir / "cfg.json";
    {
        std::ofstream f(cfg_path);
        f << R"({"M":2})";
    }

    ASSERT_ANY_THROW({ (void)Config(cfg_path); });

    remove_dir(dir);
}
