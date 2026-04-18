#include <iostream>
#include <bitset>
#include <cstring>
#include <cstdint>

uint32_t floatToBits(float value)
{
    uint32_t bits;
    memcpy(&bits, &value, sizeof(float));
    return bits;
}

void printFormatted(uint32_t bits)
{
    int sign = (bits >> 31) & 1;
    int exponent = (bits >> 23) & 0xFF;
    int fraction = bits & 0x7FFFFF;

    std::cout << sign << " "
              << std::bitset<8>(exponent) << " "
              << std::bitset<23>(fraction) << std::endl;
}

int getExponent(uint32_t bits)
{
    return (bits >> 23) & 0xFF;
}

float buildThreshold(int exp)
{
    uint32_t bits = (exp << 23);
    float result;
    memcpy(&result, &bits, sizeof(float));
    return result;
}

int main(int argc, char *argv)

    if (argc != 3)
    {
        std::cout << "usage: ./fp_overflow_checker loop_bound loop_counter" << std::endl;
        std::cout << "    loop_bound is a positive floating-point value" << std::endl;
        std::cout << "    loop_counter is a positive floating-point value" << std::endl;
        return 1;
    }

    float loop_bound = std::stof(argv[1]);
    float loop_counter = std::stof(argv[2]);

    uint32_t bound_bits = floatToBits(loop_bound);
    uint32_t counter_bits = floatToBits(loop_counter);

    std::cout << "Loop bound: ";
    printFormatted(bound_bits);

    std::cout << "Loop counter: ";
    printFormatted(counter_bits);

    int exact_bound = getExponent(bound_bits);
    int exact_counter = getExponent(counter_bits);

    if ((exact_bound - exact_counter) >= 23)
    {

        std::cout << std::endl;
        std::cout << "Warning: Possible overflow!" << std::endl;

        int thresh_exp = exact_bound - 23;
        float thresh = buildThreshold(thresh_exp);

        std::cout << "Overflow threshold:" << std::endl;
        std::cout << thresh << std::endl;

        uint32_t thresh_bits = floatToBits(thresh);
        printFormatted(thresh_bits);
    }
    else
    {
        std::cout << std::endl;
        std::cout << "There is no overflow!" << std::endl;
    }

    return 0;
}
