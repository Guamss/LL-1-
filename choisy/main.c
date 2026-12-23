#include "const.h"
#include "reader.h"
#include "utils.h"
#include <stddef.h>

int main() {
  int count;
  rule *rules = create_rules("../test2.txt", &count);
  int res_len;
  print_rule(rules[0]);
  symbol *temp =
      first(rules, rules[0].right_member, rules[0].right_len, &res_len, count);
  print_symbols(temp, res_len);
  free_rules(rules, count);
  return 0;
}
