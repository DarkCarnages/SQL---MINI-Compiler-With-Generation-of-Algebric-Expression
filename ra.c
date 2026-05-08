#include <stdio.h>
#include "ast.h"

/* reuse your condition printer */
void print_condition(ASTCondition *c);

void print_projection(ColumnList *cols) {

    if (cols->type == COL_ALL) {
        printf("π(*)");
        return;
    }

    if (cols->type == COL_AGG) {
        printf("π(");

        switch (cols->agg_type) {
            case AGG_COUNT:
                printf("COUNT(%s)", cols->agg_column ? cols->agg_column : "*");
                break;
            case AGG_SUM:
                printf("SUM(%s)", cols->agg_column); break;
            case AGG_AVG:
                printf("AVG(%s)", cols->agg_column); break;
            case AGG_MIN:
                printf("MIN(%s)", cols->agg_column); break;
            case AGG_MAX:
                printf("MAX(%s)", cols->agg_column); break;
            case AGG_UPPER:
                printf("UPPER(%s)", cols->agg_column); break;
        }

        printf(")");
        return;
    }

    printf("π(");
    for (int i = 0; i < cols->count; i++) {
        printf("%s", cols->columns[i]);
        if (i < cols->count - 1) printf(", ");
    }
    printf(")");
}

void print_ra(ASTQuery *q) {

    printf("\n--- RELATIONAL ALGEBRA ---\n");


    // Order By 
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
    
    if (q->group_by_column)
{
    printf("GAMMA(%s)\n",
           q->group_by_column);

    printf("  |\n");
}
    /* Projection */
    print_projection(q->col_list);
    printf("\n");

    printf("  |\n");

    /* Selection */
    if (q->where_clause) {
        printf("σ(");
        print_condition(q->where_clause);
        printf(")\n");
        printf("  |\n");
    }

    /* Base table */
    printf("%s\n", q->table_names[0]);

    printf("---------------------------\n");
}