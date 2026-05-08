#include <stdio.h>
#include <string.h>
#include "ast.h"

/* ===== MOCK TABLE SIZES ===== */

int get_table_size(char *name)
{
    if (strcmp(name, "student") == 0) return 3;
    if (strcmp(name, "marks") == 0) return 3;
    return 1;
}

/* ===== ESTIMATE CONDITION SELECTIVITY ===== */

float estimate_selectivity(ASTCondition *cond)
{
    if (!cond) return 1.0;

    if (cond->type == COND_SIMPLE)
        return 0.3;   // assume 30% filter

    if (cond->type == COND_AND)
        return estimate_selectivity(cond->left_cond) *
               estimate_selectivity(cond->right_cond);

    if (cond->type == COND_OR)
        return estimate_selectivity(cond->left_cond) +
               estimate_selectivity(cond->right_cond);

    return 1.0;
}

/* ===== ORIGINAL COST ===== */

int compute_original_cost(ASTQuery *q)
{
    float rows = 1.0;

    for (int i = 0; i < q->table_count; i++) {
        rows *= (float)get_table_size(q->table_names[i]);
    }

    float cost = rows;

    if (q->where_clause) {
        float sel = estimate_selectivity(q->where_clause);
        cost += rows * sel;
    }

    cost += rows * 0.5;

    return (int) cost;
}

/* ===== OPTIMIZED COST ===== */

int compute_optimized_cost(ASTQuery *q)
{
    float rows = 1.0;

    for (int i = 0; i < q->table_count; i++) {

        float size = (float) get_table_size(q->table_names[i]);

        if (q->where_clause) {
            float sel = estimate_selectivity(q->where_clause);
            size = size * sel;
        }

        rows *= size;
    }

    int cost = (int) rows;

    /* projection cost */
    cost += (int)(rows * 0.5);

    if (cost == 0) cost = 1;   // safety

    return cost;
}

/* ===== PRINT COST ===== */

void print_cost_analysis(ASTQuery *q)
{
    int original = compute_original_cost(q);
    int optimized = compute_optimized_cost(q);

    float improvement = 0;

    if (original != 0)
        improvement = ((float)(original - optimized) / original) * 100;

    printf("\n--- COST ANALYSIS ---\n");
    printf("Original Plan Cost   : %d\n", original);
    printf("Optimized Plan Cost  : %d\n", optimized);
    printf("Improvement          : %.2f%%\n", improvement);
    printf("----------------------\n");
}