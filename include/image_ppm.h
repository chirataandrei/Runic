//CHIRATA ANDREI 313 CA

#ifndef IMAGE_PPM_H
#define IMAGE_PPM_H

#define PI 3.14159265358979323846

typedef enum {
	DRAW = 'F',
	RIGHT = '+',
	LEFT = '-',
	PUSH = '[',
	POP = ']',
} turtlecommands;

typedef struct {
	double x, y;
	double angle;
} turtlestate;

typedef struct {
	unsigned char r, g, b;
} pixel;

typedef struct {
	int width;
	int height;
	pixel **data;
} image;

#include "utils.h"

image * load(const char *command, int silent);

void save_img(const char *command, image *img);

double to_radians(int angle);

void draw_line(turtlestate *current_st, int step_len, image *img, pixel color);

void draw(const char *command, image *img, char *lsystem, int silent);

void free_ppm(image *img);

#endif
