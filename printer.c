#include <stdio.h>
#include "ast.h"

void print_expression(ASTExpression *expr) {
    if (!expr) return;

    switch (expr->type) {
        case EXPR_IDENTIFIER:
            printf("%s", expr->identifier);
            break;
        case EXPR_INT:
            printf("%d", expr->int_val);
            break;
        case EXPR_STRING:
            printf("'%s'", expr->str_val);
            break;
    }
}

void print_condition(ASTCondition *c)
{
    if (c->type == COND_SIMPLE) {
        print_expression(c->left);

        if (c->op == OP_GT) printf(" > ");
        if (c->op == OP_LT) printf(" < ");
        if (c->op == OP_EQ) printf(" = ");

        print_expression(c->right);
    }
    else {
        printf("(");
        print_condition(c->left_cond);

        if (c->type == COND_AND) printf(" AND ");
        if (c->type == COND_OR) printf(" OR ");

        print_condition(c->right_cond);
        printf(")");
    }
}

void print_query(ASTQuery *q) {
    printf("\n--- AST TREE ---\n");

    printf("QUERY\n");

    printf(" |-- SELECT\n");
if (q->col_list->type == COL_ALL) {
    printf(" |     |-- *\n");
}
else if (q->col_list->type == COL_AGG) {

    switch (q->col_list->agg_type) {
        case AGG_COUNT: printf(" |     |-- COUNT(%s)\n",
            q->col_list->agg_column ? q->col_list->agg_column : "*"); break;

        case AGG_SUM: printf(" |     |-- SUM(%s)\n", q->col_list->agg_column); break;
        case AGG_AVG: printf(" |     |-- AVG(%s)\n", q->col_list->agg_column); break;
        case AGG_MIN: printf(" |     |-- MIN(%s)\n", q->col_list->agg_column); break;
        case AGG_MAX: printf(" |     |-- MAX(%s)\n", q->col_list->agg_column); break;
        case AGG_UPPER: printf(" |     |-- UPPER(%s)\n", q->col_list->agg_column); break;
    }
}
else {
    for (int i = 0; i < q->col_list->count; i++) {
        printf(" |     |-- %s\n", q->col_list->columns[i]);
    }
}
    printf(" |-- FROM\n");
   for (int i = 0; i < q->table_count; i++) {
    printf(" |     |-- %s\n", q->table_names[i]);
}

    if (q->where_clause) {
        printf(" |-- WHERE\n");
        printf(" |     |-- ");
        print_condition(q->where_clause);
printf("\n");
    }
    if (q->group_by_column) {
    printf(" |-- GROUP BY\n");
    printf(" |     |-- %s\n", q->group_by_column);
}
if (q->having_value != -1) {

    printf(" |-- HAVING\n");
    printf(" |     |-- COUNT(*) ");

    if (q->having_op == OP_GT)
        printf("> ");

    if (q->having_op == OP_LT)
        printf("< ");

    if (q->having_op == OP_EQ)
        printf("= ");

    printf("%d\n", q->having_value);
}

if (q->order_by_column) {

    printf(" |-- ORDER BY\n");

    printf(" |     |-- %s ",
           q->order_by_column);

    if (q->order_desc)
        printf("DESC\n");
    else
        printf("ASC\n");
}

    printf("-----------------\n");
}