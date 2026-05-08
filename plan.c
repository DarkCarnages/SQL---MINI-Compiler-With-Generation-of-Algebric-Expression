#include <stdio.h>
#include "ast.h"

void print_condition(ASTCondition *c);

/* reuse optimizer logic */
void print_filters(ASTCondition *cond) {

    if (!cond) return;

    if (cond->type == COND_AND) {
        print_filters(cond->left_cond);
        printf("  |\n");
        print_filters(cond->right_cond);
    }
    else {
        printf("Filter(");
        print_condition(cond);
        printf(")\n");
    }
}

void print_execution_plan(ASTQuery *q) {

    printf("\n--- EXECUTION PLAN ---\n");

    /* projection */
    printf("Projection(");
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

    /* filters */
    if (q->where_clause) {
        print_filters(q->where_clause);
        printf("  |\n");
    }

    /* scan */
    printf("Table Scan(%s)\n", q->table_names[0]);

    printf("-----------------------\n");
}