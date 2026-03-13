#include <stdio.h>
#include <stdint.h>

uint32_t calculate(uint32_t repeat, uint32_t x, uint32_t y) {
    uint32_t max = 10; uint32_t res = 0;
    for (int i = 0; i < repeat; i++) {
        uint32_t sum = x + y;
        uint32_t mul = x * y;
        res += sum + mul;
        x = (sum < max) ? sum : max;
    }
    return res;
}

int main() {
    uint32_t repeat = 3;
    uint32_t x = 6;
    uint32_t y = 7;
    
    uint32_t res = calculate(repeat, x, y);
    
    printf("Result: %u\n", res);
    return 0;
}