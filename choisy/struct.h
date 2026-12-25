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
  int visited;
} rule;

typedef struct stack {
  void *data;       /* tableau contigu des éléments */
  size_t elem_size; /* taille d’un élément en octets */
  int len;          /* nombre d’éléments présents */
  int capacity;     /* capacité allouée */
} stack;

int stack_init(stack *s, size_t elem_size);
int stack_push(stack *s, const void *element);
int stack_pop(stack *s, void *out);
void *stack_peek(stack *s);
void stack_destroy(stack *s);
int stack_is_empty(stack *s);