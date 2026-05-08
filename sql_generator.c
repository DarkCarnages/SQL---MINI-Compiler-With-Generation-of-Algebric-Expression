#include <stdio.h>
#include <string.h>
#include "ast.h"

/* ===== PRINT CONDITION ===== */

void print_sql_condition(ASTCondition *c)
{
    if (!c) return;

    if (c->type == COND_SIMPLE) {

        if (c->left->type == EXPR_IDENTIFIER)
            printf("%s", c->left->identifier);

        if (c->op == OP_EQ) printf(" = ");
        if (c->op == OP_GT) printf(" > ");
        if (c->op == OP_LT) printf(" < ");

        if (c->right->type == EXPR_INT)
            printf("%d", c->right->int_val);
        else if (c->right->type == EXPR_IDENTIFIER)
            printf("%s", c->right->identifier);
    }
    else {
        printf("(");
        print_sql_condition(c->left_cond);

        if (c->type == COND_AND) printf(" AND ");
        if (c->type == COND_OR) printf(" OR ");

        print_sql_condition(c->right_cond);
        printf(")");
    }
}

/* ===== MAIN SQL GENERATOR ===== */

void print_optimized_sql(ASTQuery *q)
{
    printf("\n--- OPTIMIZED SQL QUERY ---\n");

    /* SELECT */
    printf("SELECT ");

    if (q->col_list->type == COL_ALL) {
        printf("*");
    }
    else if (q->col_list->type == COL_AGG) {

        switch (q->col_list->agg_type) {

            case AGG_COUNT:
                printf("COUNT(%s)",
                    q->col_list->agg_column ?
                    q->col_list->agg_column : "*");
                break;

            case AGG_SUM:
                printf("SUM(%s)", q->col_list->agg_column);
                break;

            case AGG_AVG:
                printf("AVG(%s)", q->col_list->agg_column);
                break;

            case AGG_MIN:
                printf("MIN(%s)", q->col_list->agg_column);
                break;

            case AGG_MAX:
                printf("MAX(%s)", q->col_list->agg_column);
                break;

            case AGG_UPPER:
                printf("UPPER(%s)", q->col_list->agg_column);
                break;
        }
    }
    else {
        for (int i = 0; i < q->col_list->count; i++) {
            printf("%s", q->col_list->columns[i]);
            if (i < q->col_list->count - 1)
                printf(", ");
        }
    }

    /* FROM */
    printf(" FROM ");

    for (int i = 0; i < q->table_count; i++) {
        printf("%s", q->table_names[i]);
        if (i < q->table_count - 1)
            printf(", ");
    }

    /* WHERE */
    if (q->where_clause) {
        printf(" WHERE ");
        print_sql_condition(q->where_clause);
    }
    if (q->group_by_column) {
    printf(" GROUP BY %s",
           q->group_by_column);
}
if (q->having_value != -1)
{
    printf(" HAVING COUNT(*) ");

    if (q->having_op == OP_GT)
        printf("> ");

    if (q->having_op == OP_LT)
        printf("< ");

    if (q->having_op == OP_EQ)
        printf("= ");

    printf("%d", q->having_value);
}
if (q->order_by_column) {

    printf(" ORDER BY %s",
           q->order_by_column);

    if (q->order_desc)
        printf(" DESC");
    else
        printf(" ASC");
}


    printf(";\n");
    printf("----------------------------\n");
}