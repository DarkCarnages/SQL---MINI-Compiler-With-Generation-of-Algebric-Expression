#ifndef COST_H
#define COST_H

#include "ast.h"

void print_cost_analysis(ASTQuery *q);

int get_table_size(char *name);

#endif