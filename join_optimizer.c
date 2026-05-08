#include <stdio.h>
#include <string.h>
#include "ast.h"
#include "cost.h"

// int get_table_size(char *name)
// {
//     if (strcmp(name, "student") == 0) return 3;
//     if (strcmp(name, "marks") == 0) return 3;
//     return 1;
// }

int nested_loop_cost(int r1, int r2)
{
    return r1 * r2;
}

int hash_join_cost(int r1, int r2)
{
    return r1 + r2;
}

void print_join_optimizer(ASTQuery *q)
{
    if (q->table_count < 2)
        return;

    int r1 = get_table_size(q->table_names[0]);
    int r2 = get_table_size(q->table_names[1]);

    int nested = nested_loop_cost(r1, r2);
    int hash = hash_join_cost(r1, r2);

    printf("\n--- JOIN OPTIMIZER ---\n");

    printf("Nested Loop Cost : %d\n", nested);
    printf("Hash Join Cost   : %d\n", hash);

    if (nested < hash)
        printf("\nChosen Algorithm : NESTED LOOP JOIN\n");
    else
        printf("\nChosen Algorithm : HASH JOIN\n");

    printf("------------------------\n");
}