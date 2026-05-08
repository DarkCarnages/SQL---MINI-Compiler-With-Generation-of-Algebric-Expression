#include <stdio.h>
#include <string.h>
#include "semantic.h"
#include "symbol_table.h"

/* ===== HELPER ===== */

char* extract_column(char *full)
{
    char *dot = strchr(full, '.');
    if (dot)
        return dot + 1;   // return part after '.'
    return full;
}

/* ===== FIND COLUMN IN MULTIPLE TABLES ===== */

Column* find_column_in_tables(ASTQuery *query, char *col_name)
{
    for (int i = 0; i < query->table_count; i++) {

        Table *tbl = get_table(query->table_names[i]);

        if (tbl) {
            Column *c = get_column(tbl, col_name);
            if (c)
                return c;
        }
    }
    return NULL;
}

/* ===== EXPRESSION TYPE ===== */

DataType get_expr_type(ASTExpression *expr, ASTQuery *query)
{
    if (!expr) return -1;

    if (expr->type == EXPR_INT)
        return TYPE_INT;

    if (expr->type == EXPR_STRING)
        return TYPE_STRING;

    if (expr->type == EXPR_IDENTIFIER) {

        char *col = extract_column(expr->identifier);

        Column *c = find_column_in_tables(query, col);

        if (!c) {
            printf("Semantic Error: Column '%s' not found\n", col);
            return -1;
        }

        return c->type;
    }

    return -1;
}

/* ===== CONDITION CHECK ===== */

int check_condition(ASTCondition *cond, ASTQuery *query)
{
    if (!cond) return 1;

    if (cond->type == COND_SIMPLE) {

        DataType left = get_expr_type(cond->left, query);
        DataType right = get_expr_type(cond->right, query);

        if (left == -1 || right == -1)
            return 0;

        if (left != right) {
            printf("Semantic Error: Type mismatch in WHERE clause\n");
            return 0;
        }

        return 1;
    }

    // AND / OR
    return check_condition(cond->left_cond, query) &&
           check_condition(cond->right_cond, query);
}

/* ===== MAIN SEMANTIC CHECK ===== */

int check_semantics(ASTQuery *query)
{
    /* ===== TABLE CHECK ===== */

    for (int i = 0; i < query->table_count; i++) {

        Table *tbl = get_table(query->table_names[i]);

        if (!tbl) {
            printf("Semantic Error: Table '%s' not found\n",
                   query->table_names[i]);
            return 0;
        }
    }

    /* ===== COLUMN CHECK ===== */

    if (query->col_list->type == COL_NORMAL) {

        for (int i = 0; i < query->col_list->count; i++) {

            char *col = extract_column(query->col_list->columns[i]);

            Column *c = find_column_in_tables(query, col);

            if (!c) {
                printf("Semantic Error: Column '%s' not found\n", col);
                return 0;
            }
        }
    }

    /* ===== AGGREGATION CHECK ===== */

    if (query->col_list->type == COL_AGG &&
        query->col_list->agg_column != NULL)
    {
        char *col = extract_column(query->col_list->agg_column);

        Column *c = find_column_in_tables(query, col);

        if (!c) {
            printf("Semantic Error: Column '%s' not found\n", col);
            return 0;
        }
    }

    /* ===== WHERE CHECK ===== */

    if (query->where_clause) {
        if (!check_condition(query->where_clause, query))
            return 0;
    }

    return 1;
}