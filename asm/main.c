#include <stdio.h>
#include <stdint.h>

extern uint32_t calculate(uint32_t repeat, uint32_t x, uint32_t y);

int main() {
    uint32_t repeat = 3;
    uint32_t x = 6;
    uint32_t y = 7;
    
    uint32_t res = calculate(repeat, x, y);
    
    printf("Result: %u\n", res);
    return 0;
}