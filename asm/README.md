This is an ARM assembly realisation of a simple C function.

### Project structure

- `main.c` - program entry point and console output
- `calculate.S` - calculate function on ARM assembly
- `check.c` - C function for result validation

### Commentary on optimizations

```c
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
```

- `i` used only as a counter and desn't need another register
- `mul` is only added to `res`, so in-built `MLA` instruction that multiplies two number and adds result to another register is used
- ternary operator is implemented via fast conditional branch `ITE` (if-then-else) - so `thumb2` is required
- `R0` = repeat - i; `R1` = x; `R2` = y; `R3` = max; `R4` = res; `R5` = sum.
- since `max` is defined inside function, we can use the value as a constant, without using a register - but that doesn't make code faster

### Prerequisites

Project is set for  **Linux / WSL**. For cross-compilation and emulation of ARM processor, install cross-compiler and QEMU: 

```bash
sudo apt update
sudo apt install gcc-arm-none-eabi libc6-armhf-cross qemu-user
```

### Build
Executables will be created in `/bin`. To compile assembly code, run:
```bash 
mkdir -p bin
arm-none-eabi-gcc main.c calculate.S -march=armv7e-m -specs=rdimon.specs -g -O0 -o bin/factorial
```
Flag `-g` is for debug, `-O0` can be changed to other optimizators.

To compile C function, run:
```bash
gcc check.c -g -O0 -o bin/check
```

### Run

Emulate with QEMU:
```bash
qemu-arm -L /usr/arm-linux-gnueabihf/ -cpu cortex-m7 ./bin/calculate
```
You should see the calculated result in command line, for example:
```bash
Result: 229
```
Now, run validation function:
```bash
./bin/check
```
You should see the same result:
```bash
Result: 229
```

