//CHIRATA ANDREI 313 CA

#include "font.h"

char *load_font(const char *command, int silent)
{
	char *filename = strchr(command, ' ') + 1;
	char *font_text = read_file(filename);
	if (!silent) {
		if (!font_text) {
			printf("Failed to load %s\n", filename);
			return NULL;
		}
		if (!strstr(font_text, "FONT")) {
			printf("Failed to load %s\n", filename);
			return NULL;
		}
		char *name = strstr(font_text, "\nFONT") + 6;
		char *end = strstr(name, "\n");
		int name_len = end - name;
		printf("Loaded %s (bitmap font %.*s)\n", filename, name_len, name);
	}
	return font_text;
}

int decode_hex(char c)
{
	if (c >= '0' && c <= '9')
		return c - '0';
	else if (c >= 'A' && c <= 'F')
		return c - 'A' + 10;
	else if (c >= 'a' && c <= 'f')
		return c - 'a' + 10;
	return 0;
}

glyph extract_data(const char c, char *font)
{
	glyph g;
	memset(&g, 0, sizeof(glyph));
	char encoding[20];
	sprintf(encoding, "ENCODING %d", (int)c);
	char *start = strstr(font, encoding);
	if (!start)
		return g;
	char *dwidth = strstr(start, "DWIDTH");
	if (dwidth) {
		if (sscanf(dwidth, "DWIDTH %d %d", &g.dwix, &g.dwiy) != 2) {
			g.dwix = 0;
			g.dwiy = 0;
		}
	}
	char *bbx = strstr(start, "BBX");
	if (bbx) {
		if (sscanf(bbx, "BBX %d %d %d %d", &g.bb_w, &g.bb_h,
				   &g.bb_x_off, &g.bb_y_off) != 4) {
			memset(&g, 0, sizeof(glyph));
		}
	}
	g.bitmap = (char **)calloc(g.bb_h, sizeof(char *));
	if (!g.bitmap) {
		FILE *err = fopen("errors.log", "a");
		if (err) {
			fprintf(err, "ERROR! NOT ENOUGH MEMORY TO WRITE");
			fclose(err);
		}
		return g;
	}
	char *bmp = strstr(start, "BITMAP");
	if (bmp) {
		char *line_ptr = strchr(bmp, '\n');
		if (line_ptr)
			line_ptr++;
		for (int i = 0; i < g.bb_h; i++) {
			if (!line_ptr)
				break;
			char *new_line = strchr(line_ptr, '\n');
			int len = 0;
			if (new_line)
				len = new_line - line_ptr;
			else
				len = strlen(line_ptr);
			g.bitmap[i] = (char *)malloc((len + 1) * sizeof(char));
			memcpy(g.bitmap[i], line_ptr, len);
			g.bitmap[i][len] = '\0';
			if (new_line)
				line_ptr = new_line + 1;
			else
				line_ptr = NULL;
		}
	}
	return g;
}

void write_glyph(int start_x, int start_y, glyph g, image *img, pixel color)
{
	int px = start_x + g.bb_x_off;
	int py = img->height - start_y - g.bb_y_off - g.bb_h;
	for (int i = 0; i < g.bb_h; i++) {
		char *hex = g.bitmap[i];
		if (!hex)
			continue;
		int current_y = py + i;
		for (int j = 0; hex[j] != '\0'; j++) {
			int val = decode_hex(hex[j]);
			for (int bit = 3; bit >= 0; bit--) {
				if (val & (1 << bit)) {
					int current_x = px + j * 4 + (3 - bit);
					if (current_x >= 0 && current_x < img->width &&
					    current_y >= 0 && current_y < img->height) {
						img->data[current_y][current_x] = color;
					}
				}
			}
		}
	}
}

void write(const char *command, char *font, image *img, int silent)
{
	if (!img) {
		if (!silent)
			printf("No image loaded\n");
		return;
	}
	if (!font) {
		if (!silent)
			printf("No font loaded\n");
		return;
	}
	const char *start = strchr(command, '"');
	const char *end = strchr(start + 1, '"');
	int len = end - (start + 1);
	char *text = (char *)calloc(len + 1, sizeof(char));
	if (!text) {
		FILE *err = fopen("errors.log", "a");
		if (err) {
			fprintf(err, "ERROR! NOT ENOUGH MEMORY TO WRITE");
			fclose(err);
		}
		return;
	}
	memcpy(text, start + 1, len);
	text[len] = '\0';
	int start_x, start_y, r_temp, g_temp, b_temp;
	pixel color;
	if (sscanf(end + 1, "%d %d %d %d %d", &start_x, &start_y,
			   &r_temp, &g_temp, &b_temp) != 5) {
		free(text);
		return;
	}
	color.r = (unsigned char)r_temp;
	color.g = (unsigned char)g_temp;
	color.b = (unsigned char)b_temp;
	len = strlen(text);
	for (int i = 0; i < len; i++) {
		glyph g = extract_data(text[i], font);
		write_glyph(start_x, start_y, g, img, color);
		start_x += g.dwix;
		start_y += g.dwiy;
		for (int j = 0; j < g.bb_h; j++)
			free(g.bitmap[j]);
		free(g.bitmap);
	}
	free(text);
	if (!silent)
		printf("Text written\n");
}

void free_f(char *font)
{
	if (font)
		free(font);
}
