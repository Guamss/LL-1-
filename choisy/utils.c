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
  printf("%c:", rule.left_member.token);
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

symbol *first(rule *rules, int rules_len, symbol *word, int symbol_len,
              int *result_len, int *has_epsilon) {
  // START INIT
  *result_len = 0;
  int rule_index = 0;
  *has_epsilon = 0;
  symbol current_symbol = word[0];
  symbol *r = (symbol *)malloc(sizeof(*r));
  if (r == NULL) {
    *result_len = 0;
    return NULL;
  }

  if (symbol_len == 0) {
    *has_epsilon = 1;
    return r;
  }
  // END INIT

  if (current_symbol.is_terminal) {
    r[0] = current_symbol;
    return r;
  }

  stack pile;
  rule current_rule;
  stack_init(&pile, rules_len);
  stack_push(&pile, &rules[0]);
  // il faudrait empiler les symboles plutot que les règles, c'est une mémoire
  // pour le parcours des symboles, le parcours des règles peut être
  // parfaitement itératif.
  while (!stack_is_empty(&pile)) {
    // TOUT CE CODE EST NUL, ce n'est pas ce qu'il faut vraiment faire
    // stack_pop(&pile, &current_rule);
    // if (current_rule.left_member.token == current_symbol.token &&
    //     !current_rule.visited) {
    //   if (current_rule.right_len == 0) {
    //     *has_epsilon = 1;
    //   } else if (current_rule.right_member[0].is_terminal) {
    //     *result_len += 1;
    //     r[*result_len - 1] = current_rule.right_member[0];
    //   }
    // } else {
    //   rule_index++;
    //   stack_push(&pile, &rules[rule_index]);
    // }
  }

  return r;
}
