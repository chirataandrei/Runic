//CHIRATA ANDREI 313 CA

#include "utils.h"

char *read_file(const char *filename)
{
	FILE *f = fopen(filename, "rb");
	if (!f) {
		FILE *err = fopen("errors.log", "a");
		if (err) {
			fprintf(err, "ERROR! CANNOT OPEN FILE: %s\n", filename);
			fclose(err);
		}
		return NULL;
	}
	fseek(f, 0, SEEK_END);
	size_t len = ftell(f);
	rewind(f);
	char *buffer = (char *)malloc((len + 1) * sizeof(char));
	if (!buffer) {
		FILE *err = fopen("errors.log", "a");
		if (err) {
			fprintf(err, "ERROR! NOT ENOUGH MEMORY FOR %s\n", filename);
			fclose(err);
		}
		fclose(f);
		return NULL;
	}
	size_t read = fread(buffer, 1, len, f);
	if (read != len) {
		FILE *err = fopen("errors.log", "a");
		if (err) {
			fprintf(err, "ERROR! CANNOT READ FILE %s COMPLETELY\n", filename);
			fclose(err);
		}
		free(buffer);
		return NULL;
	}
	fclose(f);
	buffer[len] = '\0';
	return buffer;
}

char *read_command(FILE *f)
{
	size_t len = 10;
	size_t dim = 0;
	char *buffer = (char *)malloc(len);
	int c = 0;
	while ((c = fgetc(f)) != EOF && c != '\n') {
		if (dim >= len - 1) {
			size_t new_len = len * 2;
			char *temp = (char *)realloc(buffer, new_len);
			if (!temp) {
				FILE *err = fopen("errors.log", "a");
				if (err) {
					fprintf(err, "ERROR! NOT ENOUGH MEMORY TO READ COMMAND\n");
					fclose(err);
				}
				free(buffer);
				return NULL;
			}
			buffer = temp;
			len = new_len;
		}
		buffer[dim] = c;
		dim++;
	}
	if (dim == 0 && c == EOF) {
		free(buffer);
		return NULL;
	}
	buffer[dim] = '\0';
	return buffer;
}

void free_all(image *img, char *lsys, char *font, command_history *history)
{
	free_ppm(img);
	free_lsys(lsys);
	free_f(font);
	free_history(history);
}
