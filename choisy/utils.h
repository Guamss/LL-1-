#pragma once
#include "const.h"
#include "struct.h"
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void print_symbols(symbol *symbols, int size);
void print_rule(rule rule);
symbol *first(rule *rules, int rules_len, symbol *word, int symbol_len,
              int *result_len, int *has_epsilon);
char next(char non_terminal);
char *prediction(rule r);