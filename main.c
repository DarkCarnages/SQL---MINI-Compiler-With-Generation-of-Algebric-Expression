#include <stdio.h>
#include "ast.h"
#include "semantic.h"
#include "sql_generator.h"
#include "cost.h"
#include "join_optimizer.h"

extern int yyparse();
extern ASTQuery *root;
//extern int yydebug;

void print_query(ASTQuery *query);
void execute_query(ASTQuery *q);

int main() {
    //yydebug = 1;
    printf("Enter SQL Query:\n");

    if (yyparse() == 0) {
        printf("\nParsing Successful!\n");

        if (check_semantics(root)) {
          
          print_query(root);
                  
          
          execute_query(root);
                  
          print_ra(root);
                  
          
          print_optimized_ra(root);
                  
          
          print_execution_plan(root);
          print_optimized_sql(root);
          print_cost_analysis(root);
          print_join_optimizer(root);        
        }
         else {
            printf("Semantic Check Failed!\n");
        }

    } else {
        printf("Parsing Failed!\n");
    }

    return 0;
}