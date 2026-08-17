//CHIRATA ANDREI 313 CA

#include "bitcheck.h"

void check_byte(unsigned char prev, unsigned char current, unsigned char next,
				int type, int row, int col, int height, int start, int end,
				unsigned char r, unsigned char g, unsigned char b)
{
	unsigned int val = (prev << 16) | (current << 8) | next;
	int start1 = start ? 5 : 7;

	for (int i = start1; i >= 0; i--) {
		if (end && i == 0)
			continue;

		int shift = 7 + i;
		int pattern = (val >> shift) & 15;
		int err = 0;

		if (pattern == 2)
			err = 1;
		else if (pattern == 13)
			err = 1;

		if (err) {
			unsigned char wrong_bit = current;
			int y_coord = height - row - 1;

			wrong_bit ^= (1 << i);
			if (type == 0) {
				printf("Warning: pixel at (%d, %d) may be read as "
				       "(%d, %d, %d)\n", col, y_coord, wrong_bit, g, b);
			} else if (type == 1) {
				printf("Warning: pixel at (%d, %d) may be read as "
				       "(%d, %d, %d)\n", col, y_coord, r, wrong_bit, b);
			} else if (type == 2) {
				printf("Warning: pixel at (%d, %d) may be read as "
				       "(%d, %d, %d)\n", col, y_coord, r, g, wrong_bit);
			}
		}
	}
}

void bit_check(image *img)
{
	if (!img) {
		printf("No image loaded\n");
		return;
	}
	unsigned char last_byte = 0;
	int first_byte = 1;

	for (int i = 0; i < img->height; i++) {
		for (int j = 0; j < img->width; j++) {
			unsigned char r = img->data[i][j].r;
			unsigned char g = img->data[i][j].g;
			unsigned char b = img->data[i][j].b;
			unsigned char next_byte = 0;

			if (j < img->width - 1)
				next_byte = img->data[i][j + 1].r;
			else if (i < img->height - 1)
				next_byte = img->data[i + 1][0].r;
			else
				next_byte = 0;

			int is_last_pixel = (i == img->height - 1 &&
					     j == img->width - 1);
			check_byte(last_byte, r, g, 0, i, j, img->height,
					   first_byte, 0, r, g, b);
			first_byte = 0;
			check_byte(r, g, b, 1, i, j, img->height, 0, 0, r, g, b);
			check_byte(g, b, next_byte, 2, i, j, img->height, 0, is_last_pixel,
					   r, g, b);
			last_byte = b;
		}
	}
}
