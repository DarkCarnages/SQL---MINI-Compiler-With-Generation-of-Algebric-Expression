#include <string.h>
#include "symbol_table.h"

/* ===== STUDENT TABLE ===== */

Column student_cols[] = {
    {"id", TYPE_INT},
    {"name", TYPE_STRING},
    {"age", TYPE_INT}
};

Table student_table = {
    "student",
    student_cols,
    3
};

/* ===== MARKS TABLE ===== */

Column marks_cols[] = {
    {"id", TYPE_INT},
    {"score", TYPE_INT}
};

Table marks_table = {
    "marks",
    marks_cols,
    2
};

/* ===== FUNCTIONS ===== */

Table* get_table(char *name) {

    if (strcmp(name, "student") == 0)
        return &student_table;

    if (strcmp(name, "marks") == 0)
        return &marks_table;

    return NULL;
}

Column* get_column(Table *table, char *col_name) {

    for (int i = 0; i < table->column_count; i++) {

        if (strcmp(table->columns[i].name, col_name) == 0)
            return &table->columns[i];
    }

    return NULL;
}