#ifndef ITAPE_HPP
#define ITAPE_HPP

#include <cstddef>
#include <cstdint>

template<typename T>
class ITape {
public:
    virtual ~ITape() = default;
    virtual void rewind() = 0;
    virtual void move_left() = 0;
    virtual void move_right() = 0;
    virtual T read() = 0;
    virtual void write(T value) = 0;
    virtual std::size_t position() const = 0;
    virtual std::size_t length() const = 0;
    virtual bool can_read() const = 0;
};

using Int32Tape = ITape<std::int32_t>;

#endif
