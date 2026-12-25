#pragma once

#include "const.h"
#include "struct.h"
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
/* Lit une grammaire dans filename.
   En cas de succès, retourne un tableau de règles et place leur nombre dans
   *count. En cas d'erreur, retourne NULL et place *count à 0. */
rule *create_rules(const char *filename, int *count);

/* Libère un tableau retourné par create_rules. */
void free_rules(rule *rules, int count);
