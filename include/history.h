//CHIRATA ANDREI 313 CA

#ifndef HISTORY_H
#define HISTORY_H

typedef enum {
	TO_UNDO,
	TO_REDO
} command_status;

typedef struct{
	char **commands;
	command_status *status;
	int size;
	int capacity;
} command_history;

#include "utils.h"

void init_history(command_history * history);

void free_history(command_history *history);

command_type find(const char *text);

void add_command(command_history *history, const char *text);

command_type perform_undo(command_history *history);

void exec_undo(command_history *history, image **img, char **lsys, char **font);

command_type perform_redo(command_history *history, char **command);

void exec_redo(command_history *history, image **img, char **lsys, char **font);

#endif
