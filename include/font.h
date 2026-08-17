//CHIRATA ANDREI 313 CA

#ifndef FONT_H
#define FONT_H

typedef struct {
	int dwix, dwiy;
	int bb_w, bb_h, bb_x_off, bb_y_off;
	char **bitmap;
} glyph;

#include "utils.h"

char *load_font(const char *command, int silent);

int decode_hex(char c);

glyph extract_data(const char c, char *font);

void write_glyph(int start_x, int start_y, glyph g, image *img, pixel color);

void write(const char *command, char *font, image *img, int silent);

void free_f(char *font);

#endif
