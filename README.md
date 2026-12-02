# LBYARCH MCO2

The program converts an image of 8-bit unsigned grayscale pixels to double-precision values between 0.0 and 1.0. Each output pixel is the input pixel divided by 255.0.

## Group Members

- Carl Martin Manalo (S30D)
- Ronald Gabriel Leoncio (S30D)

## Build and Run

Use 64-bit Windows with NASM and an x86-64 MinGW-w64 GCC toolchain on your PATH. From the repository root in PowerShell, run:

```powershell
New-Item -ItemType Directory -Force build | Out-Null
nasm -f win64 asmMCO2.asm -o build/asmMCO2.obj
gcc -std=c17 -O0 -D__USE_MINGW_ANSI_STDIO=1 -Wall -Wextra -Wpedantic cMCO2.c build/asmMCO2.obj -o build/lbyarch-mco2.exe
.\build\lbyarch-mco2.exe
```

[`cMCO2.c`](cMCO2.c) initializes the 3 × 4 assignment sample, generates random inputs for the benchmarks, allocates the image buffers, and compares the results from both implementations. The program runs all cases automatically.

[`asmMCO2.asm`](asmMCO2.asm) implements `imgCvtGrayIntToDouble` using the Windows x64 calling convention. The function receives the height, width, input pointer, and output pointer in `ECX`, `EDX`, `R8`, and `R9`. It uses `XMM0` and `XMM1` with scalar double-precision instructions. `CVTSI2SD` converts a pixel to double, `DIVSD` divides it by 255.0, and `MOVSD` stores the result.

## Correctness

The 3 × 4 sample produced the expected values to two decimal places. The program compares the underlying double values for every pixel and reported zero mismatches in the sample and all three benchmark images.

![Specs Sample Output](docs/spec-output.png)
![10x10 Output](docs/10-output.png)
![100x100 Output](docs/100-output.png)
![1000x1000 Output](docs/1000-output.png)

## Performance

Measured on an AMD Ryzen 5 5600 under 64-bit Windows using NASM 3.02 and MinGW-w64 GCC 13.2.0 with `-O0`. Both implementations received the same input for each size. After one untimed warm-up per implementation, the program measured 30 calls per implementation using `QueryPerformanceCounter`. The assembly measurements cover only calls to the assembly conversion function. The C reference was timed separately.

| Image size  | Pixels checked | Assembly average |   C average | Mismatches |
| ----------- | -------------: | ---------------: | ----------: | ---------: |
| 10 × 10     |            100 |      0.000127 ms | 0.000123 ms |          0 |
| 100 × 100   |         10,000 |      0.010287 ms | 0.011140 ms |          0 |
| 1000 × 1000 |      1,000,000 |      2.531193 ms | 1.076363 ms |          0 |

At 10 × 10, C and Assembly differed by only 0.000004 ms per call, a small enough gap possibly affected by timer overhead and run-to-run variation. At 100 × 100, Assembly took about 7.7% less time than C, but they both had averages under 0.02 ms so that difference is still relatively small. At 1000 × 1000 is the biggest difference, where C was more than twice as fast as Assembly. Both loops perform one division per pixel, and these figures reflect this machine and compiler configuration.

## Video Demo

Link: https://drive.google.com/file/d/1atlIlZA8M9ihTauM9lzkhX1enaZFkmkO/view?usp=sharing
