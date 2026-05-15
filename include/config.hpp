#ifndef CONFIG_HPP
#define CONFIG_HPP

#include <chrono>
#include <cstddef>
#include <filesystem>

struct TapeTiming {
    std::chrono::milliseconds read{0};
    std::chrono::milliseconds write{0};
    std::chrono::milliseconds rewind{0};
    std::chrono::milliseconds shift{0};
};

class Config {
public:
    explicit Config(const std::filesystem::path& path);
    const TapeTiming& timing() const { return timing_; }
    std::size_t M() const { return M_; }

private:
    TapeTiming timing_;
    std::size_t M_{0};
};

#endif
