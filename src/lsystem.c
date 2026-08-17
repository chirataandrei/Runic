//CHIRATA ANDREI 313 CA

#include "lsystem.h"

char *process_lsystem(const char *command, int silent)
{
	char *filename = strchr(command, ' ') + 1;
	char *lsystem_text = read_file(filename);
	if (!silent) {
		if (!lsystem_text) {
			printf("Failed to load %s\n", filename);
			return NULL;
		}

		char *nr = strchr(lsystem_text, '\n') + 1;
		printf("Loaded %s (L-system with %c rules)\n", filename, nr[0]);
	}
	return lsystem_text;
}

char **assign_rule(char *text)
{
	char **rule = (char **)calloc(26, sizeof(char *));
	if (!rule) {
		FILE *err = fopen("errors.log", "a");
		if (err) {
			fprintf(err, "ERROR! NOT ENOUGH MEMORY TO ASSIGN RULE");
			fclose(err);
		}
		return NULL;
	}
	char *line = strtok(text, "\n");
	if (line) {
		line = strtok(NULL, "\n");
	}
	if (line) {
		line = strtok(NULL, "\n");
	}
	while (line) {
		char symbol = line[0];
		if (symbol >= 'A' && symbol <= 'Z' && strlen(line) > 2) {
			rule[symbol - 'A'] = strdup(line + 2);
		}
		line = strtok(NULL, "\n");
	}
	return rule;
}

int convert(char *s)
{
	int nr = 0;
	for (size_t i = 0; i < strlen(s); i++) {
		nr = nr * 10 + (s[i] - '0');
	}
	return nr;
}

char *derive(char *text, int nr)
{
	char *text_copy = strdup(text);
	char **rule = assign_rule(text_copy);
	free(text_copy);
	if (rule) {
		char *temp_text = strdup(text);
		char *first_line = strtok(temp_text, "\n");
		char *current_deriv = strdup(first_line);
		free(temp_text);
		size_t dim = 100;
		while (nr > 0) {
			char *derivative = (char *)calloc(dim, sizeof(char));
			size_t current_len = 0;
			size_t len_deriv = strlen(current_deriv);
			for (size_t i = 0; i < len_deriv; i++) {
				char *to_add = NULL;
				if (current_deriv[i] >= 'A' && current_deriv[i] <= 'Z') {
					to_add = rule[current_deriv[i] - 'A'];
				}
				char temp_char[2] = {current_deriv[i], '\0'};
				if (!to_add) {
					to_add = temp_char;
				}
				size_t add_len = strlen(to_add);
				if (current_len + add_len + 1 >= dim) {
					dim = dim * 2;
					while (current_len + add_len + 1 >= dim) {
						dim = dim * 2;
					}
					char *temp = realloc(derivative, dim);
					if (!temp) {
						FILE *err = fopen("errors.log", "a");
						fprintf(err,
								"ERROR! NOT ENOUGH MEMORY FOR DERIVATIVE");
						fclose(err);
						free(derivative);
						free(current_deriv);
						return NULL;
					}
					derivative = temp;
				}
				strcpy(derivative + current_len, to_add);
				current_len += add_len;
			}
			free(current_deriv);
			current_deriv = derivative;
			nr--;
		}
		for (int i = 0; i < 26; i++) {
			free(rule[i]);
		}
		free(rule);
		return current_deriv;
	}
	return NULL;
}

void handle_derive(const char *command, char *text)
{
	if (!text) {
		printf("No L-system loaded\n");
		return;
	}
	int nr_deriv = convert(strchr(command, ' ') + 1);
	char *result = derive(text, nr_deriv);
	printf("%s\n", result);
	free(result);
}

void free_lsys(char *lsystem)
{
	if (!lsystem) {
		return;
	}
	free(lsystem);
}
