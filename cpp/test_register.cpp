#include "register.hpp"
#include <iostream>

int passed = 0;
int failed = 0;

void check(bool result, const char* name) {
    std::cout << name << ": "
              << (result ? "PASS" : "FAIL")
              << '\n';

    if (result) passed++;
    else failed++;
}

int main() {
    volatile uint32_t memory = 0;
    Register<uint32_t> reg(memory);

    reg.write(0x12345678);
    check(reg.read() == 0x12345678,
          "REGISTER READ WRITE TEST");

    reg.write(0);
    reg.set_bits(0x05);
    check(reg.read() == 0x05,
          "BIT SET TEST");

    reg.clear_bits(0x01);
    check(reg.read() == 0x04,
          "BIT CLEAR TEST");

    check(reg.check_bits(0x04),
          "BIT CHECK TEST");

    reg.write(0xA0);
    reg.write_field(0x0F, 0x05);
    check(reg.read() == 0xA5,
          "BIT FIELD TEST");

    std::cout << "Total Tests: "
              << passed + failed << '\n';
    std::cout << "Passed: " << passed << '\n';
    std::cout << "Failed: " << failed << '\n';

    return failed == 0 ? 0 : 1;
}
