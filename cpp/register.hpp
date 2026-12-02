#pragma once
#include <cstdint>
#include <type_traits>

template<typename T = uint32_t>
class Register {
    static_assert(std::is_unsigned<T>::value,
                  "Unsigned register type required");

    volatile T& reg;

public:
    explicit Register(volatile T& r) : reg(r) {}

    T read() const {
        return reg;
    }

    void write(T value) {
        reg = value;
    }

    void set_bits(T mask) {
        write(read() | mask);
    }

    void clear_bits(T mask) {
        write(read() & ~mask);
    }

    bool check_bits(T mask) const {
        return (read() & mask) == mask;
    }

    void write_field(T mask, T value) {
        write((read() & ~mask) | (value & mask));
    }
};
