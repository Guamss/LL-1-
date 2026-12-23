#include "reader.h"

#include "const.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Lit une ligne de taille quelconque avec les fonctions C standard.
   Retourne 1 pour une ligne, 0 pour la fin du fichier, -1 pour une erreur.
   Le buffer est réalloué si nécessaire et le '\n' final est retiré. */
static int read_line(FILE *file, char **line, int *capacity) {
  int length = 0;
  int c;

  if (*line == NULL) {
    *capacity = 128;
    *line = malloc(*capacity);
    if (*line == NULL)
      return -1;
  }

  while ((c = fgetc(file)) != EOF && c != '\n') {
    if (length + 1 >= *capacity) {
      int new_capacity = *capacity * 2;
      char *new_line = realloc(*line, new_capacity);

      if (new_line == NULL)
        return -1;
      *line = new_line;
      *capacity = new_capacity;
    }
    (*line)[length++] = (char)c;
  }

  if (c == EOF && length == 0)
    return ferror(file) ? -1 : 0;

  /* Accepte aussi les fichiers avec des fins de ligne CRLF. */
  if (length > 0 && (*line)[length - 1] == '\r')
    --length;
  (*line)[length] = '\0';
  return 1;
}

/* Convertit une production textuelle en tableau de symboles.
   "n $F" sans les espaces, par exemple "n$F", donne deux symboles :
   le terminal 'n', puis le non-terminal 'F'. */
static int parse_production(const char *text, symbol **symbols,
                            int *length) {
  int max_length = strlen(text);
  int i = 0;
  int n = 0;
  symbol *result = NULL;

  *symbols = NULL;
  *length = 0;

  if (max_length > 0) {
    /* Chaque symbole occupe au moins un caractère dans le texte. */
    result = malloc(max_length * sizeof(*result));
    if (result == NULL)
      return -2;
  }

  while (text[i] != '\0') {
    if (text[i] == NON_TERMINAL_PREFIX) {
      if (text[i + 1] == '\0') {
        free(result);
        return -1;
      }
      result[n].token = text[i + 1];
      result[n].is_terminal = 0;
      i += 2;
    } else {
      result[n].token = text[i];
      result[n].is_terminal = 1;
      ++i;
    }
    ++n;
  }

  *symbols = result;
  *length = n;
  return 0;
}

/* Analyse une ligne de la forme "A:production". */
static int parse_rule(const char *line, rule *result) {
  int status;

  result->left_member.token = '\0';
  result->left_member.is_terminal = 0;
  result->right_member = NULL;
  result->right_len = 0;

  if (line[0] == '\0' || line[1] != ':')
    return -1;

  status =
      parse_production(line + 2, &result->right_member, &result->right_len);
  if (status != 0) {
    result->right_member = NULL;
    result->right_len = 0;
    return status;
  }

  result->left_member.token = line[0];
  result->left_member.is_terminal = 0;
  return 0;
}

rule *create_rules(const char *filename, int *count) {
  FILE *file;
  rule *rules = NULL;
  int size = 0;
  int capacity = 0;
  int line_number = 0;
  char *line = NULL;
  int line_capacity = 0;
  int status;

  if (filename == NULL || count == NULL)
    return NULL;
  *count = 0;

  file = fopen(filename, "r");
  if (file == NULL) {
    perror(filename);
    return NULL;
  }

  while ((status = read_line(file, &line, &line_capacity)) > 0) {
    rule parsed;

    ++line_number;
    if (line[0] == '\0')
      continue; /* Ignore les lignes vides. */

    if (size == capacity) {
      int new_capacity = (capacity == 0) ? 8 : capacity * 2;
      rule *new_rules = realloc(rules, new_capacity * sizeof(*new_rules));

      if (new_rules == NULL) {
        fprintf(stderr, "reader: mémoire insuffisante\n");
        goto error;
      }
      rules = new_rules;
      capacity = new_capacity;
    }

    status = parse_rule(line, &parsed);
    if (status != 0) {
      if (status == -2)
        fprintf(stderr, "reader: mémoire insuffisante\n");
      else
        fprintf(stderr, "reader: %s:%d: règle invalide\n", filename,
                line_number);
      goto error;
    }
    rules[size++] = parsed;
  }

  if (status < 0) {
    fprintf(stderr, "reader: erreur pendant la lecture de %s\n", filename);
    goto error;
  }
  if (size == 0) {
    fprintf(stderr, "reader: %s: grammaire vide\n", filename);
    goto error;
  }

  free(line);
  fclose(file);
  *count = size;
  return rules;

error:
  free(line);
  fclose(file);
  free_rules(rules, size);
  return NULL;
}

void free_rules(rule *rules, int count) {
  int i;

  for (i = 0; i < count; ++i)
    free(rules[i].right_member);
  free(rules);
}
