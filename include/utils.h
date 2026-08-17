//CHIRATA ANDREI 313 CA

#ifndef UTILS_H
#define UTILS_H

typedef enum{
	UNKNOWN,
	REDO,
	UNDO,
	LSYSTEM,
	DERIVE,
	LOAD,
	SAVE,
	TURTLE,
	FONT,
	TYPE,
	BITCHECK,
	NULL_COMMAND
} command_type;

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "image_ppm.h"
#include "history.h"
#include "lsystem.h"
#include "font.h"

char *read_file(const char *filename);

char *read_command(FILE *f);

void free_all(image *img, char *lsys, char *font, command_history *history);

#endif
