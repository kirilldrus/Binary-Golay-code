#include <iostream>
#include "Goley.hpp"
#include <bitset>

int main() {
    unsigned int message = 0b100110011001;
    GolayCode a(message);
    a.received = 0b10010011100111110001101;
    std::cout << std::bitset<12>(a.decode());
}
