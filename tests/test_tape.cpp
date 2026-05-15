#include "../libs/simple_test.hpp"

#include "itape.hpp"
#include "tape.hpp"
#include "tape_format.hpp"

#include "test_common.hpp"

#include <fstream>

TEST(tape, implements_ITape) {
    const auto dir = test_work_dir("itape");
    const auto path = dir / "t.bin";
    write_tape_file(path, {42});

    FileTape file(path, zero_timing());
    Int32Tape& tape = file;

    tape.rewind();
    ASSERT_TRUE(tape.can_read());
    ASSERT_EQ(tape.read(), 42);
    ASSERT_EQ(tape.position(), 0u);
    ASSERT_EQ(tape.length(), 1u);

    remove_dir(dir);
}

TEST(tape, read_write_move_rewind) {
    const auto dir = test_work_dir("tape_ops");
    const auto path = dir / "t.bin";
    FileTape w(path, zero_timing(), true);
    w.write(10);
    w.move_right();
    w.write(20);
    w.move_right();
    w.write(30);

    FileTape r(path, zero_timing());
    r.rewind();
    ASSERT_EQ(r.read(), 10);
    r.move_right();
    ASSERT_EQ(r.read(), 20);
    r.move_left();
    ASSERT_EQ(r.read(), 10);
    r.rewind();
    ASSERT_EQ(r.read(), 10);
    ASSERT_EQ(r.length(), 3u);

    remove_dir(dir);
}

TEST(tape, move_left_stops_at_zero) {
    const auto dir = test_work_dir("tape_left");
    const auto path = dir / "t.bin";
    write_tape_file(path, {1, 2});

    FileTape t(path, zero_timing());
    t.rewind();
    ASSERT_EQ(t.position(), 0u);
    t.move_left();
    ASSERT_EQ(t.position(), 0u);

    remove_dir(dir);
}

TEST(tape, read_past_end_throws) {
    const auto dir = test_work_dir("tape_eof");
    const auto path = dir / "t.bin";
    write_tape_file(path, {7});

    FileTape t(path, zero_timing());
    t.rewind();
    ASSERT_EQ(t.read(), 7);
    t.move_right();
    ASSERT_ANY_THROW(t.read());

    remove_dir(dir);
}

TEST(tape, honors_timing_from_config) {
    const auto dir = test_work_dir("tape_delay");
    const auto path = dir / "t.bin";
    const auto cfg_path = dir / "cfg.json";
    {
        std::ofstream f(cfg_path);
        f << R"({"read_ms":2,"write_ms":2,"rewind_ms":2,"shift_ms":2,"M":4096})";
    }

    const Config cfg(cfg_path);
    FileTape t(path, cfg.timing(), true);

    const auto t0 = std::chrono::steady_clock::now();
    t.write(1);
    t.move_right();
    t.write(2);
    t.rewind();
    t.read();
    const auto ms = std::chrono::duration_cast<std::chrono::milliseconds>(
        std::chrono::steady_clock::now() - t0);

    ASSERT_GE(ms.count(), 4);

    remove_dir(dir);
}

TEST(tape, stores_int32_little_endian) {
    const auto dir = test_work_dir("tape_le");
    const auto path = dir / "t.bin";

    FileTape t(path, zero_timing(), true);
    t.write(0x01020304);
    t.rewind();

    std::ifstream raw(path, std::ios::binary);
    char b[4]{};
    raw.read(b, 4);
    ASSERT_EQ(static_cast<unsigned char>(b[0]), 4u);
    ASSERT_EQ(static_cast<unsigned char>(b[1]), 3u);
    ASSERT_EQ(static_cast<unsigned char>(b[2]), 2u);
    ASSERT_EQ(static_cast<unsigned char>(b[3]), 1u);

    remove_dir(dir);
}
