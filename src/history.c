//CHIRATA ANDREI 313 CA

#include "history.h"

void init_history(command_history *history)
{
	history->size = 0;
	history->capacity = 10;
	history->commands = (char **)calloc(history->capacity, sizeof(char *));
	history->status = (command_status *)calloc(history->capacity,
											   sizeof(command_status));
	if (!history->commands || !history->status) {
		FILE *err = fopen("errors.log", "a");
		if (err) {
			fprintf(err, "ERROR! NOT ENOUGH MEMORY TO ALOCATE HISTORY");
			fclose(err);
		}
		return;
	}
}

void free_history(command_history *history)
{
	for (int i = 0; i < history->size; i++) {
		free(history->commands[i]);
	}
	free(history->commands);
	free(history->status);
	history->size = 0;
}

command_type find(const char *text)
{
	if (strstr(text, "REDO") == text) {
		return REDO;
	} else if (strstr(text, "UNDO") == text) {
		return UNDO;
	} else if (strstr(text, "LSYSTEM") == text) {
		return LSYSTEM;
	} else if (strstr(text, "DERIVE") == text) {
		return DERIVE;
	} else if (strstr(text, "LOAD") == text) {
		return LOAD;
	} else if (strstr(text, "SAVE") == text) {
		return SAVE;
	} else if (strstr(text, "TURTLE") == text) {
		return TURTLE;
	} else if (strstr(text, "FONT") == text) {
		return FONT;
	} else if (strstr(text, "TYPE") == text) {
		return TYPE;
	} else if (strstr(text, "BITCHECK") == text) {
		return BITCHECK;
	} else {
		return UNKNOWN;
	}
}

void add_command(command_history *history, const char *text)
{
	while (history->size > 0 &&
		   history->status[history->size - 1] == TO_REDO) {
		free(history->commands[history->size - 1]);
		history->size--;
	}
	if (history->size >= history->capacity) {
		int new_capacity = history->capacity * 2;
		char **temp = (char **)realloc(history->commands,
									   new_capacity * sizeof(char *));
		if (!temp) {
			FILE *err = fopen("errors.log", "a");
			if (err) {
				fprintf(err, "ERROR! NOT ENOUGH MEMORY TO ADD COMMAND");
				fclose(err);
			}
			return;
		}
		history->commands = temp;
		command_status *temp_status = (command_status *)realloc(history->status,
			new_capacity * sizeof(command_status));
		if (!temp_status) {
			FILE *err = fopen("errors.log", "a");
			if (err) {
				fprintf(err, "ERROR! NOT ENOUGH MEMORY TO ADD COMMAND");
				fclose(err);
			}
			return;
		}
		history->status = temp_status;
		history->capacity = new_capacity;
	}
	history->commands[history->size] = strdup(text);
	history->status[history->size] = TO_UNDO;
	history->size++;
}

command_type perform_undo(command_history *history)
{
	int len = history->size - 1;
	while (len >= 0) {
		if (history->status[len] == TO_UNDO) {
			command_type type = find(history->commands[len]);
			switch (type) {
			case LSYSTEM:
				history->status[len] = TO_REDO;
				return LSYSTEM;
			case LOAD:
				history->status[len] = TO_REDO;
				return LOAD;
			case TURTLE:
				history->status[len] = TO_REDO;
				return TURTLE;
			case FONT:
				history->status[len] = TO_REDO;
				return FONT;
			case TYPE:
				history->status[len] = TO_REDO;
				return TYPE;
			default:
				break;
			}
		}
		len--;
	}
	return NULL_COMMAND;
}

void exec_undo(command_history *history, image **img, char **lsys, char **font)
{
	command_type type = perform_undo(history);
	switch (type) {
	case LSYSTEM:
		free_lsys(*lsys);
		*lsys = NULL;
		for (int i = history->size - 1; i >= 0; i--) {
			if (history->status[i] == TO_UNDO &&
				find(history->commands[i]) == LSYSTEM) {
				*lsys = process_lsystem(history->commands[i], 1);
				break;
			}
		}
		break;
	case FONT:
		free_f(*font);
		*font = NULL;
		for (int i = history->size - 1; i >= 0; i--) {
			if (history->status[i] == TO_UNDO &&
				find(history->commands[i]) == FONT) {
				*font = load_font(history->commands[i], 1);
				break;
			}
		}
		break;
	case LOAD:
	case TURTLE:
	case TYPE:
		free_ppm(*img);
		*img = NULL;
		int idx = -1;
		for (int i = history->size - 1; i >= 0; i--) {
			if (history->status[i] == TO_UNDO &&
				find(history->commands[i]) == LOAD) {
				*img = load(history->commands[i], 1);
				idx = i;
				break;
			}
		}
		free_f(*font);
		*font = NULL;
		for (int i = idx - 1; i >= 0; i--) {
			if (history->status[i] == TO_UNDO &&
				find(history->commands[i]) == FONT) {
				*font = load_font(history->commands[i], 1);
				break;
			}
		}
		for (int i = idx + 1; i < history->size; i++) {
			if (history->status[i] == TO_UNDO) {
				command_type t = find(history->commands[i]);
				switch (t) {
				case LSYSTEM:
					free_lsys(*lsys);
					*lsys = process_lsystem(history->commands[i], 1);
					break;
				case FONT:
					free_f(*font);
					*font = load_font(history->commands[i], 1);
					break;
				case TURTLE:
					draw(history->commands[i], *img, *lsys, 1);
					break;
				case TYPE:
					write(history->commands[i], *font, *img, 1);
					break;
				default:
					break;
				}
			}
		}
		break;
	case NULL_COMMAND:
		printf("Nothing to undo\n");
		break;
	default:
		break;
	}
}

command_type perform_redo(command_history *history, char **command)
{
	int len = 0;
	while (len < history->size) {
		if (history->status[len] == TO_REDO) {
			*command = history->commands[len];
			command_type type = find(history->commands[len]);
			switch (type) {
			case LSYSTEM:
				history->status[len] = TO_UNDO;
				return LSYSTEM;
			case LOAD:
				history->status[len] = TO_UNDO;
				return LOAD;
			case TURTLE:
				history->status[len] = TO_UNDO;
				return TURTLE;
			case FONT:
				history->status[len] = TO_UNDO;
				return FONT;
			case TYPE:
				history->status[len] = TO_UNDO;
				return TYPE;
			default:
				break;
			}
		}
		len++;
	}
	return NULL_COMMAND;
}

void exec_redo(command_history *history, image **img, char **lsys, char **font)
{
	char *command = NULL;
	command_type type = perform_redo(history, &command);
	switch (type) {
	case LSYSTEM:
		free_lsys(*lsys);
		*lsys = process_lsystem(command, 0);
		break;
	case LOAD:
		free_ppm(*img);
		*img = load(command, 0);
		break;
	case TURTLE:
		draw(command, *img, *lsys, 0);
		break;
	case FONT:
		free_f(*font);
		*font = load_font(command, 0);
		break;
	case TYPE:
		write(command, *font, *img, 0);
		break;
	case NULL_COMMAND:
		printf("Nothing to redo\n");
	default:
		break;
	}
}
