//CHIRATA ANDREI 313 CA

#ifndef LSYSTEM_H
#define LSYSTEM_H

#include "utils.h"

char *process_lsystem(const char *command, int silent);

char **assign_rule(char *text);

int convert(char *s);

char *derive(char *text, int nr);

void handle_derive(const char *command, char *text);

void free_lsys(char *lsystem);

#endif
