#include "const.h"
#include "reader.h"
#include "utils.h"
#include <stddef.h>

int main() {
  int count;
  rule *rules = create_rules("../test4.txt", &count);
  rule r = rules[2];
  symbol *s = malloc(sizeof(symbol));
  s[0] = r.left_member;
  // print_rule(r);
  int result_len;
  symbol *temp = first(rules, count, s, 1, &result_len);
  // print_symbols(temp, result_len);
  return 0;
}
