#pragma once
#include <stddef.h>

typedef struct symbol {
  char token;
  int is_terminal;
} symbol;

typedef struct rule {
  symbol left_member;
  symbol *right_member;
  int right_len;
} rule;
