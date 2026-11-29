#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <math.h>
#include <time.h>
#include <windows.h>

// ASM converter
extern void imgCvtGrayIntToDouble(int height, int width, uint8_t *inputImage, double *outputImageASM);

void getDimensions(int *height, int *width) {
	printf("Enter height and width: ");
	scanf_s("%d %d", height, width);
	while (*height <= 0 || *width <= 0) {
		printf("Please input a valid size of image!\n");
		printf("Enter height and width: ");
		scanf_s("%d %d", height, width);
	}
}

// C converter
void imgCvtGrayIntToDoubleC(size_t size, uint8_t *inputImage, double *outputImageC) {
	for (size_t i = 0; i < size; i++) {
		outputImageC[i] = (double)inputImage[i] / 255.0;
	}
}

// Random pixels generator
void generateRandomPixels(size_t size, uint8_t *inputImage) {
	for (size_t i = 0; i < size; i++) {
		inputImage[i] = (uint8_t)(rand() % 256);
	}
}

void manualInput(int height, int width, uint8_t* inputImage) {
	for (int i = 0; i < height; i++) {
		printf("Row %d: ", i + 1);
		for (int j = 0; j < width; j++) {
			int pixel;
			scanf_s("%d", &pixel);
			while (pixel < 0 || pixel > 255) {
				printf("Invalid pixel (0-255 only). Re-enter: ");
				scanf_s("%d", &pixel);
			}
			inputImage[i * width + j] = (uint8_t)pixel;
		}
	}
}

void randomInput(size_t size, uint8_t* inputImage) {
	generateRandomPixels(size, inputImage);
	printf("Generated %zu random pixels.\n", size);
}

// Compare converters outputs
size_t compareOutputs(size_t size, double *outputImageASM, double *outputImageC) {
	size_t mismatch = 0;
	for (size_t i = 0; i < size; i++) {
		if (outputImageC[i] - outputImageASM[i] != 0) {
			mismatch++;
		}
	}
	printf("Comparison: %s (%zu mismatches out of %zu)\n", mismatch == 0 ? "Pass" : "Fail", mismatch, size);
	return mismatch;
}

void getAverageTime(void) {
	int iterations = 30;  // Change this if you want a different amount of runs
	int sizes[] = { 10, 100, 1000 };
	LARGE_INTEGER freq, start, end;
	QueryPerformanceFrequency(&freq);

	printf("\n--- Average time (%d iterations per size) ---\n", iterations);

	for (int i = 0; i < 3; i++) {
		int n = sizes[i];
		size_t size = (size_t)n * (size_t)n;

		uint8_t *inputImage = malloc(size * sizeof(uint8_t));
		double *outputImageASM = malloc(size * sizeof(double));
		double *outputImageC = malloc(size * sizeof(double));

		generateRandomPixels(size, inputImage);

		// Time x86-64 ASM
		double asmTime = 0.0;
		for (int k = 0; k < iterations; k++) {
			QueryPerformanceCounter(&start);
			imgCvtGrayIntToDouble(n, n, inputImage, outputImageASM);
			QueryPerformanceCounter(&end);
			asmTime += (double)(end.QuadPart - start.QuadPart) * 1000.0 / (double)freq.QuadPart;
		}

		// Time C
		double cTime = 0.0;
		for (int k = 0; k < iterations; k++) {
			QueryPerformanceCounter(&start);
			imgCvtGrayIntToDoubleC(size, inputImage, outputImageC);
			QueryPerformanceCounter(&end);
			cTime += (double)(end.QuadPart - start.QuadPart) * 1000.0 / (double)freq.QuadPart;
		}

		printf("\nSize %d x %d\n", n, n);
		printf("  ASM average: %.6f ms\n", asmTime / iterations);
		printf("  C   average: %.6f ms\n", cTime / iterations);
		printf("  ");
		compareOutputs(size, outputImageC, outputImageASM);

		free(inputImage);
		free(outputImageC);
		free(outputImageASM);
	}
}

void printInput(int height, int width, uint8_t *image) {
	for (int i = 0; i < height; i++) {
		for (int j = 0; j < width; j++) {
			printf("%3u ", image[i * width + j]);
		}
		printf("\n");
	}
}

void printOutput(int height, int width, double *image) {
	for (int i = 0; i < height; i++) {
		for (int j = 0; j < width; j++) {
			printf("%.2f ", image[i * width + j]);
		}
		printf("\n");
	}
}

void convert(int height, int width, uint8_t *inputImage) {
	size_t size = (size_t)height * (size_t)width;
	double* outputImageASM = malloc(size * sizeof(double));
	double* outputImageC = malloc(size * sizeof(double));

	imgCvtGrayIntToDoubleC(size, inputImage, outputImageC);
	imgCvtGrayIntToDouble(height, width, inputImage, outputImageASM);

	printf("\nImage dimensions: %d x %d\n", height, width);
	if (size <= 100) { // avoid flooding the console on big images
		printf("Input:\n");
		printInput(height, width, inputImage);
		printf("\nOutput (ASM):\n");
		printOutput(height, width, outputImageASM);
		printf("\nOutput (C):\n");
		printOutput(height, width, outputImageC);
	}
	else {
		printf("Image too large to print.\n");
	}
	printf("\n");
	compareOutputs(size, outputImageASM, outputImageC);

	free(outputImageASM);
	free(outputImageC);
}

void runImage(BOOL random) {
	int height, width;
	getDimensions(&height, &width);

	size_t size = (size_t)height * (size_t)width;
	uint8_t* inputImage = malloc(size * sizeof(uint8_t));

	if (random) {
		randomInput(size, inputImage);
	}
	else {
		manualInput(height, width, inputImage);
	}

	convert(height, width, inputImage);
	free(inputImage);
}

int getChoice(void) {
	int choice;
	printf("\nChoose method:\n");
	printf("1. Manual input\n");
	printf("2. Random values (0-255)\n");
	printf("3. Get average times\n");
	printf("0. Exit\n");
	printf("Please enter your choice: ");
	scanf_s("%d", &choice);
	while (choice < 0 || choice > 3) {
		printf("Invalid choice! Enter 0, 1, 2, or 3: ");
		scanf_s("%d", &choice);
	}
	return choice;
}

int main() {
	srand((unsigned int)time(NULL)); // Initiate randomizer

	int choice = getChoice();
	while (choice != 0) {
		if (choice == 1) {
			runImage(FALSE);
		}
		else if (choice == 2) {
			runImage(TRUE);
		}
		else {
			getAverageTime();
		}
		choice = getChoice();
	}
	return 0;
}