%{
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "ast.h"
#include "trace.h"

int order_desc_flag = 0;

void yyerror(const char *s);
int yylex();

ASTQuery *root;
int having_value_global = -1;
OperatorType having_op_global = OP_EQ;

%}

%code requires {
    #include "ast.h"
}

%union {
    char *str;
    int num;
    ColumnList *col_list;
    ASTExpression *expr;
    ASTCondition *cond;
    char **table_list;
}

/* TOKENS */
%token SELECT FROM WHERE
%token <str> IDENTIFIER STRING
%token <num> NUMBER
%token AND OR
%token STAR
%token EQ GT LT
%token COMMA SEMICOLON
%token COUNT SUM AVG MIN MAX UPPER
%token LPAREN RPAREN
%token DOT
%token GROUP 
%left OR
%left AND
%token ORDER ASC DESC
%token HAVING
%token BY


/* TYPES */
%type <expr> expression
%type <cond> condition opt_where
%type <col_list> column_list
%type <str> table
%type <table_list> table_list
%type <str> opt_group
%type <str> opt_order


%%

/* ================= QUERY ================= */

query:
    SELECT column_list
    FROM table_list
    opt_where
    opt_group
    opt_having
    opt_order
    SEMICOLON
{
    int count = 0;

    while ($4[count] != NULL)
        count++;

    root = create_query(
        $2,
        $4,
        count,
        $5,
        $6,
        $8,
        order_desc_flag
    );

    root->having_op = having_op_global;
    root->having_value = having_value_global;
}
;

/* ================= WHERE ================= */

opt_where:
    WHERE condition { $$ = $2; }
    | /* empty */   { $$ = NULL; }
;

/* ================= COLUMN LIST ================= */

column_list:
    STAR
    {
        print_trace("REDUCE", "column_list -> *");

        ColumnList *cl = malloc(sizeof(ColumnList));
        cl->type = COL_ALL;
        cl->count = -1;
        $$ = cl;
    }

| IDENTIFIER
    {
        print_trace("REDUCE", "column_list -> IDENTIFIER");

        ColumnList *cl = malloc(sizeof(ColumnList));
        cl->type = COL_NORMAL;
        cl->columns = malloc(sizeof(char*));
        cl->columns[0] = strdup($1);
        cl->count = 1;
        $$ = cl;
    }

| column_list COMMA IDENTIFIER
    {
        print_trace("REDUCE", "column_list -> column_list , IDENTIFIER");

        ColumnList *cl = $1;
        cl->columns = realloc(cl->columns, sizeof(char*) * (cl->count + 1));
        cl->columns[cl->count] = strdup($3);
        cl->count++;
        $$ = cl;
    }
| IDENTIFIER DOT IDENTIFIER
{
    print_trace("REDUCE", "column_list -> table.column");

    ColumnList *cl = malloc(sizeof(ColumnList));
    cl->type = COL_NORMAL;
    cl->columns = malloc(sizeof(char*));

    char buffer[100];
    sprintf(buffer, "%s.%s", $1, $3);

    cl->columns[0] = strdup(buffer);
    cl->count = 1;

    $$ = cl;
}
| column_list COMMA IDENTIFIER DOT IDENTIFIER
{
    ColumnList *cl = $1;

    char buffer[100];
    sprintf(buffer, "%s.%s", $3, $5);

    cl->columns = realloc(cl->columns,
        sizeof(char*) * (cl->count + 1));

    cl->columns[cl->count] = strdup(buffer);
    cl->count++;

    $$ = cl;
}

| COUNT LPAREN STAR RPAREN
    {
        ColumnList *cl = malloc(sizeof(ColumnList));
        cl->type = COL_AGG;
        cl->agg_type = AGG_COUNT;
        cl->agg_column = NULL;
        $$ = cl;
    }

| COUNT LPAREN IDENTIFIER RPAREN
    {
        ColumnList *cl = malloc(sizeof(ColumnList));
        cl->type = COL_AGG;
        cl->agg_type = AGG_COUNT;
        cl->agg_column = strdup($3);
        $$ = cl;
    }

| SUM LPAREN IDENTIFIER RPAREN
    {
        ColumnList *cl = malloc(sizeof(ColumnList));
        cl->type = COL_AGG;
        cl->agg_type = AGG_SUM;
        cl->agg_column = strdup($3);
        $$ = cl;
    }

| AVG LPAREN IDENTIFIER RPAREN
    {
        ColumnList *cl = malloc(sizeof(ColumnList));
        cl->type = COL_AGG;
        cl->agg_type = AGG_AVG;
        cl->agg_column = strdup($3);
        $$ = cl;
    }

| MIN LPAREN IDENTIFIER RPAREN
    {
        ColumnList *cl = malloc(sizeof(ColumnList));
        cl->type = COL_AGG;
        cl->agg_type = AGG_MIN;
        cl->agg_column = strdup($3);
        $$ = cl;
    }

| MAX LPAREN IDENTIFIER RPAREN
    {
        ColumnList *cl = malloc(sizeof(ColumnList));
        cl->type = COL_AGG;
        cl->agg_type = AGG_MAX;
        cl->agg_column = strdup($3);
        $$ = cl;
    }

| UPPER LPAREN IDENTIFIER RPAREN
    {
        ColumnList *cl = malloc(sizeof(ColumnList));
        cl->type = COL_AGG;
        cl->agg_type = AGG_UPPER;
        cl->agg_column = strdup($3);
        $$ = cl;
    }
;

/* ================= TABLE ================= */

table:
    IDENTIFIER
    {
        $$ = strdup($1);
    }
;

table_list:
    table
    {
        $$ = malloc(sizeof(char*) * 10);
        $$[0] = $1;
        $$[1] = NULL;

        print_trace("REDUCE", "table_list -> table");
    }

| table_list COMMA table
    {
        int i = 0;
        while ($1[i] != NULL) i++;

        $1[i] = $3;
        $1[i+1] = NULL;

        $$ = $1;

        print_trace("REDUCE", "table_list -> table_list , table");
    }
;

/* ================= CONDITION ================= */

condition:
    condition AND condition
    {
        $$ = create_logic_condition(COND_AND, $1, $3);
    }

| condition OR condition
    {
        $$ = create_logic_condition(COND_OR, $1, $3);
    }

| expression GT expression
    {
        $$ = create_condition($1, OP_GT, $3);
    }

| expression LT expression
    {
        $$ = create_condition($1, OP_LT, $3);
    }

| expression EQ expression
    {
        $$ = create_condition($1, OP_EQ, $3);
    }
;

/* ================= EXPRESSION ================= */

expression:
    IDENTIFIER
        { $$ = create_identifier($1); }

| IDENTIFIER DOT IDENTIFIER
    {
        char buffer[100];
        sprintf(buffer, "%s.%s", $1, $3);
        $$ = create_identifier(buffer);   // ✅ correct type
    }

| NUMBER
        { $$ = create_int($1); }

| STRING
        { $$ = create_string($1); }
;

opt_group:
    GROUP BY IDENTIFIER
    {
        $$ = strdup($3);
    }
|
    /* empty */
    {
        $$ = NULL;
    }
;

opt_order:
    ORDER BY IDENTIFIER
    {
        $$ = strdup($3);
        order_desc_flag = 0;
    }

|   ORDER BY IDENTIFIER DESC
    {
        $$ = strdup($3);
        order_desc_flag = 1;
    }

|   ORDER BY IDENTIFIER ASC
    {
        $$ = strdup($3);
        order_desc_flag = 0;
    }

|   /* empty */
    {
        $$ = NULL;
        order_desc_flag = 0;
    }
;

opt_having:

    HAVING COUNT LPAREN STAR RPAREN GT NUMBER
    {
        having_op_global = OP_GT;
        having_value_global = $7;
    }

|   HAVING COUNT LPAREN STAR RPAREN LT NUMBER
    {
        having_op_global = OP_LT;
        having_value_global = $7;
    }

|   HAVING COUNT LPAREN STAR RPAREN EQ NUMBER
    {
        having_op_global = OP_EQ;
        having_value_global = $7;
    }

|   /* empty */
    {
        having_value_global = -1;
    }
;



%%

void yyerror(const char *s) {
    printf("Parse Error: %s\n", s);
}