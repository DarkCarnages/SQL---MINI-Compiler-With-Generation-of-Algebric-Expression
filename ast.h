#ifndef AST_H
#define AST_H

// ===== ENUMS =====

typedef enum {
    EXPR_IDENTIFIER,
    EXPR_INT,
    EXPR_STRING
} ExprType;


typedef enum {
    COL_NORMAL,
    COL_ALL,
    COL_AGG
} ColumnType;

typedef enum {
    AGG_COUNT,
    AGG_SUM,
    AGG_AVG,
    AGG_MIN,
    AGG_MAX,
    AGG_UPPER
} AggType;

typedef struct {
    ColumnType type;

    // for normal columns
    char **columns;
    int count;

    // for aggregation
    AggType agg_type;
    char *agg_column;   // NULL for COUNT(*)
} ColumnList;

typedef enum {
    OP_EQ,     // =
    OP_GT,     // >
    OP_LT      // <
} OperatorType;

// ===== STRUCTS =====

typedef struct ASTExpression {
    ExprType type;

    union {
        char *identifier;   // column name
        int int_val;        // integer value
        char *str_val;      // string value
    };

} ASTExpression;

typedef enum {
    COND_SIMPLE,
    COND_AND,
    COND_OR
} CondType;

typedef struct ASTCondition {

    CondType type;

    // for AND / OR
    struct ASTCondition *left_cond;
    struct ASTCondition *right_cond;

    // for simple condition
    ASTExpression *left;
    OperatorType op;
    ASTExpression *right;

} ASTCondition;

typedef struct ASTQuery {
    ColumnList *col_list;

    char **table_names;
    int table_count;

    ASTCondition *where_clause; // NULL if no WHERE
    char *group_by_column;
    char *order_by_column;
    int order_desc;
    OperatorType having_op;
    int having_value;

    
} ASTQuery;

// ===== FUNCTION DECLARATIONS =====

// Expression creators
ASTExpression* create_identifier(char *name);
ASTExpression* create_int(int value);
ASTExpression* create_string(char *value);
ASTCondition* create_logic_condition(CondType type, ASTCondition *l, ASTCondition *r);

// Condition creator
ASTCondition* create_condition(ASTExpression *left, OperatorType op, ASTExpression *right);

// Query creator
//ASTQuery* create_query(ColumnList *cols, char **tables, int count, ASTCondition *cond);
// Free functions (important for memory)
ASTQuery* create_query(
    ColumnList *cols,
    char **tables,
    int count,
    ASTCondition *cond,
    char *group_col,
    char *order_col,
    int order_desc
);
void free_condition(ASTCondition *cond);
void free_query(ASTQuery *query);
void print_ra(ASTQuery *q);
void print_optimized_ra(ASTQuery *q);
void print_execution_plan(ASTQuery *q);

#endif