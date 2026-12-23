#include "utils.h"
#include "struct.h"

void print_symbols(symbol *symbols, int size) {
  for (int i = 0; i < size; i++) {
    symbols[i].is_terminal ? printf("%c", symbols[i].token)
                           : printf("$%c", symbols[i].token);
  }
  printf("\n");
}

void print_rule(rule rule) {
  printf("%c: ", rule.left_member.token);
  print_symbols(rule.right_member, rule.right_len);
}

int are_rules_right_member_equal(symbol *a, int a_len, symbol *b, int b_len) {
  if (a_len != b_len)
    return 0;
  for (int i = 0; i < a_len; i++) {
    if (a[i].token != b[i].token || a[i].is_terminal != b[i].is_terminal)
      return 0;
  }
  return 1;
}

symbol *first(rule *rules, symbol *word, int symbol_len, int *result_len,
              int rules_count) {
  int r_size = symbol_len > 0 ? symbol_len : 1;
  symbol *r = (symbol *)malloc(sizeof(symbol) * r_size);
  int i = 0;

  if (r == NULL) {
    *result_len = 0;
    return NULL;
  }
  *result_len = 0;

  for (int j = 0; j < symbol_len; j++) {
    if (word[j].is_terminal) {
      if (i >= r_size) {
        int new_size = r_size * 2;
        symbol *new_r = (symbol *)realloc(r, sizeof(symbol) * new_size);
        if (new_r == NULL) {
          free(r);
          *result_len = 0;
          return NULL;
        }
        r = new_r;
        r_size = new_size;
      }
      r[i] = word[j];
      i++;
    } else {
      int rule_index = 0;
      int temp_len = 0;
      symbol *temp;

      while ((rule_index < rules_count &&
              word[j].token != rules[rule_index].left_member.token) ||
             are_rules_right_member_equal(word, symbol_len,
                                          rules[rule_index].right_member,
                                          rules[rule_index].right_len)) {
        rule_index++;
      }
      if (rule_index == rules_count) {
        free(r);
        *result_len = 0;
        return NULL;
      }

      temp = first(rules, rules[rule_index].right_member,
                   rules[rule_index].right_len, &temp_len, rules_count);
      if (temp == NULL) {
        free(r);
        *result_len = 0;
        return NULL;
      }

      if (i + temp_len > r_size) {
        int new_size = i + temp_len;
        symbol *new_r = (symbol *)realloc(r, sizeof(symbol) * new_size);
        if (new_r == NULL) {
          free(temp);
          free(r);
          *result_len = 0;
          return NULL;
        }
        r = new_r;
        r_size = new_size;
      }
      memcpy(r + i, temp, temp_len * sizeof(*temp));
      free(temp);
      i += temp_len;
    }
    *result_len = i;
  }

  *result_len = i;
  return r;
}
