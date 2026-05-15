#include "tape.hpp"

#include "tape_format.hpp"

#include <thread>

namespace {
    std::size_t count_cells(std::fstream& file, const std::filesystem::path& path) {
        file.seekg(0, std::ios::end);
        const auto bytes = static_cast<std::size_t>(file.tellg());
        if (bytes % sizeof(std::int32_t) != 0)
            throw std::runtime_error("invalid tape file size: " + path.string()); 
        return bytes / sizeof(std::int32_t);
    }
} 

FileTape::FileTape(const std::filesystem::path& path, TapeTiming timing, const bool truncate)
    : path_(path), timing_(timing) {
    auto flags = static_cast<std::ios::openmode>(std::ios::binary | std::ios::in | std::ios::out);
    if (truncate) flags |= std::ios::trunc;

    file_.open(path_, flags);
    if (!file_) throw std::runtime_error("cannot open tape: " + path_.string());

    cells_ = truncate ? 0 : count_cells(file_, path_);
    pos_ = 0;
}

void FileTape::sleep_shift() const {
    if (timing_.shift.count() > 0) std::this_thread::sleep_for(timing_.shift);
}

void FileTape::sleep_read() const {
    if (timing_.read.count() > 0) std::this_thread::sleep_for(timing_.read);
}

void FileTape::sleep_write() const {
    if (timing_.write.count() > 0) std::this_thread::sleep_for(timing_.write);
}

void FileTape::sleep_rewind() const {
    if (timing_.rewind.count() > 0) std::this_thread::sleep_for(timing_.rewind);
}

void FileTape::refresh_length() {
    cells_ = count_cells(file_, path_);
}

void FileTape::seek(const std::size_t cell) {
    const auto off = static_cast<std::streamoff>(cell * sizeof(std::int32_t));
    file_.seekg(off, std::ios::beg);
    file_.seekp(off, std::ios::beg);
    if (!file_) throw std::runtime_error("seek failed: " + path_.string());
}

void FileTape::rewind() {
    sleep_rewind();
    pos_ = 0;
    file_.seekg(0, std::ios::beg);
    file_.seekp(0, std::ios::beg);
    refresh_length();
}

void FileTape::move_left() {
    if (pos_ == 0) return;
    sleep_shift();
    --pos_;
}

void FileTape::move_right() {
    sleep_shift();
    ++pos_;
}

std::int32_t FileTape::read() {
    if (!can_read()) throw std::runtime_error("read past end: " + path_.string());
    sleep_read();
    seek(pos_);
    char bytes[4]{};
    file_.read(bytes, sizeof bytes);
    if (!file_ || file_.gcount() != static_cast<std::streamsize>(sizeof bytes)) {
        throw std::runtime_error("read failed: " + path_.string());
    }
    return tape_format::from_le(bytes);
}

void FileTape::write(const std::int32_t value) {
    sleep_write();
    seek(pos_);
    char bytes[4]{};
    tape_format::to_le(value, bytes);
    file_.write(bytes, sizeof bytes);
    if (!file_) throw std::runtime_error("write failed: " + path_.string());
    file_.flush();
    cells_ = std::max(cells_, pos_ + 1);
}
