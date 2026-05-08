#include <stdio.h>
#include "ast.h"

/* forward reuse */
void print_condition(ASTCondition *c);

/* split AND into two selections */
void print_sigma(ASTCondition *cond) {

    if (!cond) return;

    if (cond->type == COND_AND) {

        print_sigma(cond->left_cond);
        printf("  |\n");
        print_sigma(cond->right_cond);
    }
    else {
        printf("SIGMA(");
        print_condition(cond);
        printf(")\n");
    }
}

void print_optimized_ra(ASTQuery *q) {

    printf("\n--- OPTIMIZED RELATIONAL ALGEBRA ---\n");

    if (q->group_by_column)


    if (q->order_by_column)
{
    printf("TAU(%s ",
           q->order_by_column);

    if (q->order_desc)
        printf("DESC");
    else
        printf("ASC");

    printf(")\n");
    printf("  |\n");
}
{
    printf("GAMMA(%s)\n",
           q->group_by_column);

    printf("  |\n");
}
    /* projection */
    printf("PI(");
    if (q->col_list->type == COL_NORMAL) {
        for (int i = 0; i < q->col_list->count; i++) {
            printf("%s", q->col_list->columns[i]);
            if (i < q->col_list->count - 1) printf(", ");
        }
    } else {
        printf("*");
    }
    printf(")\n");

    printf("  |\n");

    
    /* optimized selection */
    if (q->where_clause) {
        print_sigma(q->where_clause);
        printf("  |\n");
    }

    /* base table */
    printf("%s\n", q->table_names[0]);

    printf("-----------------------------------\n");
}