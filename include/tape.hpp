#ifndef TAPE_HPP
#define TAPE_HPP

#include "config.hpp"
#include "itape.hpp"

#include <cstdint>
#include <filesystem>
#include <fstream>

class FileTape : public ITape<std::int32_t> {
public:
    FileTape(const std::filesystem::path& path, TapeTiming timing, bool truncate = false);
    void rewind() override;
    void move_left() override;
    void move_right() override;
    std::int32_t read() override;
    void write(std::int32_t value) override;
    std::size_t position() const override { return pos_; }
    std::size_t length() const override { return cells_; }
    bool can_read() const override { return pos_ < cells_; }
    const std::filesystem::path& path() const { return path_; }

private:
    void sleep_shift() const;
    void sleep_read() const;
    void sleep_write() const;
    void sleep_rewind() const;
    void refresh_length();
    void seek(std::size_t cell);

    std::filesystem::path path_;
    TapeTiming timing_;
    std::fstream file_;
    std::size_t pos_{0};
    std::size_t cells_{0};
};

#endif
