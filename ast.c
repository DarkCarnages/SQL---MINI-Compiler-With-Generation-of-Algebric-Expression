#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "ast.h"

// ===== SAFE MEMORY =====

void* safe_malloc(size_t size) {
    void *ptr = malloc(size);
    if (!ptr) {
        printf("Memory allocation failed\n");
        exit(1);
    }
    return ptr;
}

char* safe_strdup(const char *str) {
    char *copy = (char*) safe_malloc(strlen(str) + 1);
    strcpy(copy, str);
    return copy;
}

// ===== EXPRESSION CREATION =====

ASTExpression* create_identifier(char *name) {
    ASTExpression *expr = (ASTExpression*) safe_malloc(sizeof(ASTExpression));
    expr->type = EXPR_IDENTIFIER;
    expr->identifier = safe_strdup(name);
    return expr;
}

ASTExpression* create_int(int value) {
    ASTExpression *expr = (ASTExpression*) safe_malloc(sizeof(ASTExpression));
    expr->type = EXPR_INT;
    expr->int_val = value;
    return expr;
}

ASTExpression* create_string(char *value) {
    ASTExpression *expr = (ASTExpression*) safe_malloc(sizeof(ASTExpression));
    expr->type = EXPR_STRING;
    expr->str_val = safe_strdup(value);
    return expr;
}

// ===== CONDITION CREATION =====

ASTCondition* create_condition(ASTExpression *left, OperatorType op, ASTExpression *right)
{
    ASTCondition *cond = safe_malloc(sizeof(ASTCondition));
    cond->type = COND_SIMPLE;
    cond->left = left;
    cond->op = op;
    cond->right = right;
    return cond;
}

ASTCondition* create_logic_condition(CondType type, ASTCondition *l, ASTCondition *r)
{
    ASTCondition *cond = safe_malloc(sizeof(ASTCondition));
    cond->type = type;
    cond->left_cond = l;
    cond->right_cond = r;
    return cond;
}

// ===== QUERY CREATION =====

ASTQuery* create_query(
    ColumnList *cols,
    char **tables,
    int count,
    ASTCondition *cond,
    char *group_col,
    char *order_col,
    int order_desc
)
{
    ASTQuery *query = safe_malloc(sizeof(ASTQuery));

    query->col_list = cols;

    query->table_names = tables;
    query->table_count = count;

    query->where_clause = cond;

    query->group_by_column =
        group_col ? safe_strdup(group_col) : NULL;

    query->order_by_column =
        order_col ? safe_strdup(order_col) : NULL;

    query->order_desc = order_desc;

    return query;
}

// ===== FREE FUNCTIONS =====

void free_expression(ASTExpression *expr) {
    if (!expr) return;

    if (expr->type == EXPR_IDENTIFIER) {
        free(expr->identifier);
    } else if (expr->type == EXPR_STRING) {
        free(expr->str_val);
    }

    free(expr);
}


void free_condition(ASTCondition *cond) {
    if (!cond) return;

    if (cond->type == COND_SIMPLE) {
        free_expression(cond->left);
        free_expression(cond->right);
    } else {
        free_condition(cond->left_cond);
        free_condition(cond->right_cond);
    }

    free(cond);
}


void free_query(ASTQuery *query) {
    if (!query) return;

    // ===== COLUMN LIST =====
    if (query->col_list) {

        if (query->col_list->type == COL_NORMAL) {
            for (int i = 0; i < query->col_list->count; i++) {
                free(query->col_list->columns[i]);
            }
            free(query->col_list->columns);
        }

        if (query->col_list->type == COL_AGG && query->col_list->agg_column) {
            free(query->col_list->agg_column);
        }

        free(query->col_list);
    }

    // ===== TABLE NAMES =====
    if (query->table_names) {
        for (int i = 0; i < query->table_count; i++) {
            free(query->table_names[i]);
        }
        free(query->table_names);
    }

    // ===== WHERE =====
    if (query->where_clause) {
        free_condition(query->where_clause);
    }

    free(query);
}