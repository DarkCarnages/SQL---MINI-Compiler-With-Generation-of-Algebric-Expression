%{
#include "parser.tab.h"
#include <string.h>
#include <stdlib.h>
#include <stdio.h>
#include "trace.h"
%}

%%

SELECT  { print_trace("SHIFT", "SELECT"); return SELECT; }
FROM    { print_trace("SHIFT", "FROM"); return FROM; }
WHERE   { print_trace("SHIFT", "WHERE"); return WHERE; }

"="     { print_trace("SHIFT" ,"EQ"); return EQ; }
">"     { print_trace("SHIFT" ,"GT"); return GT; }
"<"     { print_trace("SHIFT" ,"LT"); return LT; }

","     { print_trace("SHIFT", "COMMA"); return COMMA; }
";"     { print_trace("SHIFT", "SEMICOLON"); return SEMICOLON; }
"*"     { print_trace("SHIFT", "STAR"); return STAR; }
"."     { print_trace("SHIFT", "DOT"); return DOT; }

[Cc][Oo][Uu][Nn][Tt] { print_trace("SHIFT", "COUNT"); return COUNT; }
[Ss][Uu][Mm]         { print_trace("SHIFT", "SUM"); return SUM; }
[Aa][Vv][Gg]         { print_trace("SHIFT", "AVG"); return AVG; }
[Mm][Ii][Nn]         { print_trace("SHIFT", "MIN"); return MIN; }
[Mm][Aa][Xx]         { print_trace("SHIFT", "MAX"); return MAX; }
[Uu][Pp][Pp][Ee][Rr] { print_trace("SHIFT", "UPPER"); return UPPER; }
[Gg][Rr][Oo][Uu][Pp] { print_trace("SHIFT", "GROUP"); return GROUP; }
[Bb][Yy]             { print_trace("SHIFT", "BY"); return BY; }
[Hh][Aa][Vv][Ii][Nn][Gg] { print_trace("SHIFT", "HAVING"); return HAVING; }
[Oo][Rr][Dd][Ee][Rr] { print_trace("SHIFT", "ORDER"); return ORDER; }
[Aa][Ss][Cc] { print_trace("SHIFT", "ASC"); return ASC; }
[Dd][Ee][Ss][Cc] { print_trace("SHIFT", "DESC"); return DESC; }
[Aa][Nn][Dd]         { print_trace("SHIFT" ,"AND"); return AND; }
[Oo][Rr]             { print_trace("SHIFT" ,"OR"); return OR; }

"(" { return LPAREN; }
")" { return RPAREN; }

[0-9]+ {
    printf("[TOKEN] NUMBER: %s\n", yytext);
    yylval.num = atoi(yytext);
    return NUMBER;
}

[a-zA-Z_][a-zA-Z0-9_]* {
    printf("[TOKEN] IDENTIFIER: %s\n", yytext);
    yylval.str = strdup(yytext);
    return IDENTIFIER;
}

[ \t\n]+ { }

. {
    printf("Unknown: %s\n", yytext);
}

%%

int yywrap() {
    return 1;
}