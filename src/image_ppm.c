//CHIRATA ANDREI 313 CA

#include "image_ppm.h"

image *load(const char *command, int silent)
{
	char *filename = strchr(command, ' ') + 1;
	FILE *f = fopen(filename, "rb");
	if (!f) {
		if (!silent)
			printf("Failed to load %s\n", filename);
		return NULL;
	}
	char name[3];
	int w, h, max_val = 0;
	if (fscanf(f, "%2s", name) != 1) {
		fclose(f);
		return NULL;
	}
	if (fscanf(f, "%d %d", &w, &h) != 2) {
		fclose(f);
		return NULL;
	}
	if (fscanf(f, "%d", &max_val) != 1) {
		fclose(f);
		return NULL;
	}
	fgetc(f);
	image *img = (image *)malloc(sizeof(image));
	if (!img) {
		fclose(f);
		return NULL;
	}
	img->width = w;
	img->height = h;
	img->data = (pixel **)malloc(h * sizeof(pixel *));
	if (!img->data) {
		free(img);
		fclose(f);
		return NULL;
	}
	for (int i = 0; i < h; i++) {
		img->data[i] = (pixel *)malloc(w * sizeof(pixel));
		if (fread(img->data[i], sizeof(pixel), w, f) != (size_t)w) {
			for (int j = 0; j <= i; j++)
				free(img->data[j]);
			free(img->data);
			free(img);
			fclose(f);
			return NULL;
		}
	}
	fclose(f);
	if (!silent)
		printf("Loaded %s (PPM image %dx%d)\n", filename, w, h);
	return img;
}

void save_img(const char *command, image *img)
{
	if (!img) {
		printf("No image loaded\n");
		return;
	}
	char *filename = strchr(command, ' ') + 1;
	FILE *f = fopen(filename, "wb");
	if (!f) {
		FILE *err = fopen("errors.log", "a");
		if (err) {
			fprintf(err, "ERROR! CANNOT OPEN FILE: %s\n", filename);
			fclose(err);
		}
		return;
	}
	fprintf(f, "P6\n%d %d\n255\n", img->width, img->height);
	for (int i = 0; i < img->height; i++)
		fwrite(img->data[i], sizeof(pixel), img->width, f);
	fclose(f);
	printf("Saved %s\n", filename);
}

double to_radians(int degrees)
{
	return degrees * (PI / 180.0);
}

void draw_line(turtlestate *s, int step_len, image *img, pixel color)
{
	double rad = to_radians((int)s->angle);
	double new_x = s->x + (double)step_len * cos(rad);
	double new_y = s->y + (double)step_len * sin(rad);
	int x0 = (int)round(s->x);
	int y0 = (int)round(s->y);
	int x1 = (int)round(new_x);
	int y1 = (int)round(new_y);
	int dx = abs(x1 - x0);
	int sx = (x0 < x1) ? 1 : -1;
	int dy = -abs(y1 - y0);
	int sy = (y0 < y1) ? 1 : -1;
	int err = dx + dy;
	while (1) {
		if (x0 >= 0 && x0 < img->width && y0 >= 0 && y0 < img->height)
			img->data[img->height - 1 - y0][x0] = color;
		if (x0 == x1 && y0 == y1)
			break;
		int e2 = 2 * err;
		if (e2 >= dy) {
			err += dy;
			x0 += sx;
		}
		if (e2 <= dx) {
			err += dx;
			y0 += sy;
		}
	}
	s->x = new_x;
	s->y = new_y;
}

void draw(const char *command, image *img, char *lsystem, int silent)
{
	if (!lsystem) {
		if (!silent)
			printf("No L-system loaded\n");
		return;
	}
	if (!img) {
		if (!silent)
			printf("No image loaded\n");
		return;
	}
	int start_x, start_y, step_len, start_angle, turn_angle;
	int nr, r_temp, g_temp, b_temp, size = 0;
	pixel color;
	turtlestate *state;
	turtlestate current_state;
	int capacity = 1000;
	state = (turtlestate *)malloc(capacity * sizeof(turtlestate));
	if (!state) {
		FILE *err = fopen("errors.log", "a");
		if (err) {
			fprintf(err, "ERROR! NOT ENOUGH MEMORY FOR DRAWING");
			fclose(err);
		}
		return;
	}
	sscanf(command, "TURTLE %d %d %d %d %d %d %d %d %d",
	       &start_x, &start_y, &step_len, &start_angle, &turn_angle,
	       &nr, &r_temp, &g_temp, &b_temp);
	if (nr > 10)
		nr = 10;
	color.r = (unsigned char)r_temp;
	color.g = (unsigned char)g_temp;
	color.b = (unsigned char)b_temp;
	current_state.x = start_x;
	current_state.y = start_y;
	current_state.angle = start_angle;
	char *turtle_commands = derive(lsystem, nr);
	int len = strlen(turtle_commands);
	for (int i = 0; i < len; i++) {
		switch (turtle_commands[i]) {
		case DRAW:
			draw_line(&current_state, step_len, img, color);
			break;
		case RIGHT:
			current_state.angle += turn_angle;
			break;
		case LEFT:
			current_state.angle -= turn_angle;
			break;
		case PUSH:
			if (size >= capacity) {
				capacity *= 2;
				state = (turtlestate *)realloc(state,
							       capacity * sizeof(turtlestate));
			}
			state[size++] = current_state;
			break;
		case POP:
			if (size > 0)
				current_state = state[--size];
			break;
		default:
			break;
		}
	}
	free(state);
	free(turtle_commands);
	if (!silent)
		printf("Drawing done\n");
}

void free_ppm(image *img)
{
	if (!img)
		return;
	int h = img->height;
	for (int i = 0; i < h; i++)
		free(img->data[i]);
	free(img->data);
	free(img);
}
