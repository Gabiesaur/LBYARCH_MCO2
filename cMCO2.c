#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <math.h>
#include <time.h>
#include <windows.h>

#define ITERATIONS 30

// ASM converter
extern void imgCvtGrayIntToDouble(int height, int width, uint8_t *inputImage, double *outputImageASM);

// C converter
void imgCvtGrayIntToDoubleC(size_t size, const uint8_t *inputImage, double *outputImageC) {
	for (size_t i = 0; i < size; i++) {
		outputImageC[i] = (double)inputImage[i] / 255.0;
	}
}

// Random pixels generator (0-255)
void generateRandomPixels(size_t size, uint8_t *inputImage) {
	for (size_t i = 0; i < size; i++) {
		inputImage[i] = (uint8_t)(rand() % 256);
	}
}

// Compare converters outputs
size_t compareOutputs(size_t size, const double *outputImageASM, const double *outputImageC) {
	size_t mismatch = 0;
	for (size_t i = 0; i < size; i++) {
		if (fabs(outputImageC[i] - outputImageASM[i]) != 0) {
			mismatch++;
		}
	}
	printf("Comparison: %s (%zu mismatches out of %zu)\n", mismatch == 0 ? "Pass" : "Fail", mismatch, size);
	return mismatch;
}

// Prints a full uint8 image
void printInput(int height, int width, const uint8_t *image) {
	for (int i = 0; i < height; i++) {
		for (int j = 0; j < width; j++) {
			printf("%3u ", image[(size_t)i * (size_t)width + (size_t)j]);
		}
		printf("\n");
	}
}

// Prints a full double image
void printOutput(int height, int width, const double *image) {
	for (int i = 0; i < height; i++) {
		for (int j = 0; j < width; j++) {
			printf("%.2f ", image[(size_t)i * (size_t)width + (size_t)j]);
		}
		printf("\n");
	}
}

// Prints the top-left 10x10 block of a width-by-width uint8 image
void printInputCorner(int width, const uint8_t *image) {
	for (int i = 0; i < 10; i++) {
		for (int j = 0; j < 10; j++) {
			printf("%3u ", image[(size_t)i * (size_t)width + (size_t)j]);
		}
		printf("\n");
	}
}

// Prints the top-left 10x10 block of a width-by-width double image
void printOutputCorner(int width, const double *image) {
	for (int i = 0; i < 10; i++) {
		for (int j = 0; j < 10; j++) {
			printf("%.2f ", image[(size_t)i * (size_t)width + (size_t)j]);
		}
		printf("\n");
	}
}

// Hardcoded 3x4 spec sample
void runSample(void) {
	const int height = 3;
	const int width = 4;
	const size_t size = (size_t)height * (size_t)width;
	const uint8_t samplePixels[12] = {
		 64,  89, 114,  84,
		140, 166, 191,  84,
		216, 242,  38,  84
	};

	uint8_t *inputImage = malloc(size * sizeof(uint8_t));
	double *outputImageASM = malloc(size * sizeof(double));
	double *outputImageC = malloc(size * sizeof(double));

	for (size_t i = 0; i < size; i++) {
		inputImage[i] = samplePixels[i];
	}

	imgCvtGrayIntToDoubleC(size, inputImage, outputImageC);
	imgCvtGrayIntToDouble(height, width, inputImage, outputImageASM);

	printf("=== Spec Sample (%d x %d) ===\n", height, width);
	printf("Input:\n");
	printInput(height, width, inputImage);
	printf("\nOutput (ASM):\n");
	printOutput(height, width, outputImageASM);
	printf("\nOutput (C):\n");
	printOutput(height, width, outputImageC);
	printf("\n");
	compareOutputs(size, outputImageASM, outputImageC);

	free(inputImage);
	free(outputImageASM);
	free(outputImageC);
}

// Times ASM and C for 10x10, 100x100, 1000x1000 and prints first 10x10 block
void getAverageTime(void) {
	int sizes[] = { 10, 100, 1000 };
	LARGE_INTEGER freq, start, end;
	QueryPerformanceFrequency(&freq);

	printf("\n=== Average Time (%d iterations per size) ===\n", ITERATIONS);

	for (int i = 0; i < 3; i++) {
		int n = sizes[i];
		size_t size = (size_t)n * (size_t)n;

		uint8_t *inputImage = malloc(size * sizeof(uint8_t));
		double *outputImageASM = malloc(size * sizeof(double));
		double *outputImageC = malloc(size * sizeof(double));

		generateRandomPixels(size, inputImage);

		// Untimed warm-up calls so cold cache does not skew run 1
		imgCvtGrayIntToDouble(n, n, inputImage, outputImageASM);
		imgCvtGrayIntToDoubleC(size, inputImage, outputImageC);

		// Time x86-64 ASM only
		double asmTime = 0.0;
		for (int k = 0; k < ITERATIONS; k++) {
			QueryPerformanceCounter(&start);
			imgCvtGrayIntToDouble(n, n, inputImage, outputImageASM);
			QueryPerformanceCounter(&end);
			asmTime += (double)(end.QuadPart - start.QuadPart) * 1000.0 / (double)freq.QuadPart;
		}

		// Time C separately for comparison
		double cTime = 0.0;
		for (int k = 0; k < ITERATIONS; k++) {
			QueryPerformanceCounter(&start);
			imgCvtGrayIntToDoubleC(size, inputImage, outputImageC);
			QueryPerformanceCounter(&end);
			cTime += (double)(end.QuadPart - start.QuadPart) * 1000.0 / (double)freq.QuadPart;
		}

		double avgAsmMs = asmTime / ITERATIONS;
		double avgCMs = cTime / ITERATIONS;

		printf("\n--- Size %d x %d ---\n", n, n);
		printf("  ASM average: %.6f ms (%.3f us)\n", avgAsmMs, avgAsmMs * 1000.0);
		printf("  C   average: %.6f ms (%.3f us)\n", avgCMs, avgCMs * 1000.0);

		printf("\nFirst 10x10 input pixels:\n");
		printInputCorner(n, inputImage);
		printf("\nFirst 10x10 output (ASM):\n");
		printOutputCorner(n, outputImageASM);
		printf("\nFirst 10x10 output (C):\n");
		printOutputCorner(n, outputImageC);

		printf("\n");
		compareOutputs(size, outputImageASM, outputImageC);

		free(inputImage);
		free(outputImageASM);
		free(outputImageC);
	}
}

int main(void) {
	srand((unsigned int)time(NULL)); // Seed randomizer once

	runSample();
	getAverageTime();

	return 0;
}