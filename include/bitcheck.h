//CHIRATA ANDREI 313 CA

#ifndef BITCHECK_H
#define BITCHECK_H

#include "utils.h"

void check_byte(unsigned char prev, unsigned char current, unsigned char next,
				int type, int row, int col, int height, int start, int end,
				unsigned char r, unsigned char g, unsigned char b);

void bit_check(image *img);

#endif
