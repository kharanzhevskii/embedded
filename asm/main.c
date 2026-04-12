#include <stdio.h>
#include <stdint.h>

extern uint32_t calculate(uint32_t repeat, uint32_t x, uint32_t y);

uint32_t check_calculate(uint32_t repeat, uint32_t x, uint32_t y) {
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
    uint32_t repeat = 1001;
    uint32_t x = 9;
    uint32_t y = 12;
    
    uint32_t res = calculate(repeat, x, y);
    uint32_t check = check_calculate(repeat, x, y);
    
    printf("ASM: %u\nC:   %u\n", res, check);
    return 0;
}