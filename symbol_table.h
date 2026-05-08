#ifndef SYMBOL_TABLE_H
#define SYMBOL_TABLE_H

typedef enum {
    TYPE_INT,
    TYPE_STRING
} DataType;

typedef struct {
    char *name;
    DataType type;
} Column;

typedef struct {
    char *table_name;
    Column *columns;
    int column_count;
} Table;

/* FUNCTIONS */
Table* get_table(char *name);
Column* get_column(Table *table, char *col_name);

#endif