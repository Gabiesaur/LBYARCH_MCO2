#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>

extern void imgCvtGrayIntToDouble(int height, int width, uint8_t *inputImage, double *outputImage);

int main() {

	int height, width;
	
	printf("Enter height and width: ");
	scanf_s("%d %d", &height, &width);
	while (height <= 0 || width <= 0) {
		printf("Please input a valid size of image!\n");
		printf("Enter height and width: ");
		scanf_s("%d %d", &height, &width);
	}
	
	size_t size = (size_t)height * (size_t)width;
	uint8_t*inputImage = malloc(size * sizeof(uint8_t));
	double *outputImage = malloc(size * sizeof(double));

	for (int i = 0; i < height; i++) {
		printf("Row %d: ", i + 1);
		for (int j = 0; j < width; j++) {
			int pixel;
			scanf_s("%d", &pixel); 
			inputImage[i * width + j] = (uint8_t)pixel;
		}
	}

	imgCvtGrayIntToDouble(height, width, inputImage, outputImage);

	printf("\nOutput:\n");
	for (int i = 0; i < height; i++) {
		for (int j = 0; j < width; j++) {
			printf("%.2f ", outputImage[i * width + j]);
		}
		printf("\n");
	}

	free(inputImage);
	free(outputImage);
	return 0;
}