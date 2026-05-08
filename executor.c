#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include "ast.h"

typedef struct {
    int id;
    char *name;
    int age;
} Student;

typedef struct {
    int id;
    int score;
} Marks;

Student students[] = {
    {1, "John", 22},
    {2, "Alice", 19},
    {3, "Bob", 25}
};

Marks marks[] = {
    {1, 90},
    {2, 85},
    {3, 70}
};

int student_rows = 3;
int marks_rows = 3;

int evaluate_condition(ASTCondition *cond, Student s, Marks m)
{
    if (!cond)
        return 1;

    if (cond->type == COND_SIMPLE) {

        // student.id = marks.id
        if (cond->left->type == EXPR_IDENTIFIER &&
            cond->right->type == EXPR_IDENTIFIER)
        {
            if (strcmp(cond->left->identifier, "student.id") == 0 &&
                strcmp(cond->right->identifier, "marks.id") == 0)
            {
                if (cond->op == OP_EQ)
                    return s.id == m.id;
            }
        }

        // age conditions
        if (cond->left->type == EXPR_IDENTIFIER &&
            strcmp(cond->left->identifier, "age") == 0)
        {
            int val = cond->right->int_val;

            if (cond->op == OP_GT) return s.age > val;
            if (cond->op == OP_LT) return s.age < val;
            if (cond->op == OP_EQ) return s.age == val;
        }

        // marks.score conditions
        if (cond->left->type == EXPR_IDENTIFIER &&
            strcmp(cond->left->identifier, "marks.score") == 0)
        {
            int val = cond->right->int_val;

            if (cond->op == OP_GT) return m.score > val;
            if (cond->op == OP_LT) return m.score < val;
            if (cond->op == OP_EQ) return m.score == val;
        }
    }

    if (cond->type == COND_AND)
        return evaluate_condition(cond->left_cond, s, m) &&
               evaluate_condition(cond->right_cond, s, m);

    if (cond->type == COND_OR)
        return evaluate_condition(cond->left_cond, s, m) ||
               evaluate_condition(cond->right_cond, s, m);

    return 0;
}

void execute_query(ASTQuery *q)
{
    /* ================= GROUP BY ================= */

    if (q->group_by_column &&
        q->col_list->type == COL_AGG)
    {
        printf("\n--- QUERY RESULT ---\n");

        int groups[100];
        int counts[100];

        int unique = 0;

        for (int i = 0; i < student_rows; i++) {

            int where_pass =
        evaluate_condition(
        q->where_clause,
        students[i],
        marks[0]
    );

        if (!where_pass)
        continue;
            int key = 0;

            if (strcmp(q->group_by_column, "age") == 0)
                key = students[i].age;

            else if (strcmp(q->group_by_column, "id") == 0)
                key = students[i].id;

            int found = -1;

            for (int j = 0; j < unique; j++) {

                if (groups[j] == key) {
                    found = j;
                    break;
                }
            }

            if (found == -1) {

                groups[unique] = key;
                counts[unique] = 1;

                unique++;
            }
            else {
                counts[found]++;
            }
        }

     for (int i = 0; i < unique; i++)
    {
    int pass = 1;

    if (q->having_value != -1)
    {
        if (q->having_op == OP_GT)
            pass = counts[i] > q->having_value;

        if (q->having_op == OP_LT)
            pass = counts[i] < q->having_value;

        if (q->having_op == OP_EQ)
            pass = counts[i] == q->having_value;
    }

    if (pass)
    {
        printf("%d -> %d\n",
               groups[i],
               counts[i]);
    }
    }

        printf("---------------------\n");

        return;
    }

    /* ================= NORMAL AGGREGATION ================= */

    if (q->col_list->type == COL_AGG)
    {
        int count = 0;
        int sum = 0;
        int min = 999999;
        int max = -999999;

        for (int i = 0; i < student_rows; i++) {

            int pass =
                evaluate_condition(
                    q->where_clause,
                    students[i],
                    marks[0]
                );

            if (!pass)
                continue;

            int val = students[i].age;

            if (q->col_list->agg_column) {

                if (strcmp(q->col_list->agg_column, "age") == 0)
                    val = students[i].age;

                else if (strcmp(q->col_list->agg_column, "id") == 0)
                    val = students[i].id;
            }

            count++;
            sum += val;

            if (val < min)
                min = val;

            if (val > max)
                max = val;
        }

        printf("\n--- QUERY RESULT ---\n");

        switch (q->col_list->agg_type) {

            case AGG_COUNT:
                printf("%d\n", count);
                break;

            case AGG_SUM:
                printf("%d\n", sum);
                break;

            case AGG_AVG:

                if (count == 0)
                    printf("0\n");
                else
                    printf("%.2f\n",
                           (float)sum / count);

                break;

            case AGG_MIN:
                printf("%d\n", min);
                break;

            case AGG_MAX:
                printf("%d\n", max);
                break;

            case AGG_UPPER:

                for (int i = 0; i < student_rows; i++) {

                    char *s = students[i].name;

                    for (int j = 0; s[j]; j++)
                        printf("%c", toupper(s[j]));

                    printf("\n");
                }

                break;
        }

        printf("---------------------\n");

        return;
    }

    /* ================= ORDER BY ================= */

    if (q->order_by_column &&
        strcmp(q->order_by_column, "age") == 0)
    {
        for (int i = 0; i < student_rows; i++) {

            for (int j = i + 1; j < student_rows; j++) {

                int swap = 0;

                // ASC
                if (!q->order_desc &&
                    students[i].age > students[j].age)
                {
                    swap = 1;
                }

                // DESC
                if (q->order_desc &&
                    students[i].age < students[j].age)
                {
                    swap = 1;
                }

                if (swap) {

                    Student temp = students[i];
                    students[i] = students[j];
                    students[j] = temp;
                }
            }
        }
    }

    printf("\n--- QUERY RESULT ---\n");

    /* ================= SINGLE TABLE ================= */

    if (q->table_count == 1)
    {
        for (int i = 0; i < student_rows; i++) {

            int pass =
                evaluate_condition(
                    q->where_clause,
                    students[i],
                    marks[0]
                );

            if (pass) {

                // SELECT *
                if (q->col_list->type == COL_ALL) {

                    printf("%d %s %d\n",
                           students[i].id,
                           students[i].name,
                           students[i].age);
                }

                // SELECT columns
                else {

                    for (int j = 0;
                         j < q->col_list->count;
                         j++)
                    {
                        if (strcmp(q->col_list->columns[j],
                                   "name") == 0)
                        {
                            printf("%s ",
                                   students[i].name);
                        }

                        else if (strcmp(q->col_list->columns[j],
                                        "age") == 0)
                        {
                            printf("%d ",
                                   students[i].age);
                        }
                    }

                    printf("\n");
                }
            }
        }
    }

    /* ================= JOIN ================= */

    else if (q->table_count == 2)
    {
        for (int i = 0; i < student_rows; i++) {

            for (int j = 0; j < marks_rows; j++) {

                int pass =
                    evaluate_condition(
                        q->where_clause,
                        students[i],
                        marks[j]
                    );

                if (pass) {

                    for (int k = 0;
                         k < q->col_list->count;
                         k++)
                    {
                        if (strcmp(q->col_list->columns[k],
                                   "student.name") == 0)
                        {
                            printf("%s ",
                                   students[i].name);
                        }

                        else if (strcmp(q->col_list->columns[k],
                                        "marks.score") == 0)
                        {
                            printf("%d ",
                                   marks[j].score);
                        }
                    }

                    printf("\n");
                }
            }
        }
    }

    printf("---------------------\n");
}