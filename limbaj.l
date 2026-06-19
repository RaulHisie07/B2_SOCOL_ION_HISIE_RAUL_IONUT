%{

#include<iostream>
#include <string>
#include "limbaj.tab.h"
using namespace std;

%}

%option noyywrap
%option yylineno

%%
"//".* {  }
"/*"([^*]|\*+[^*/])*\*+"/" {  }

"int"|"float"|"string"|"bool"|"string"|"void" { yylval.strVal=new string(yytext); return TYPE; }
"class" { return CLASS; }
"function" { return FUNCTION; }
"main" { return MAIN; }
"check_that" { return CHECK; }
"as_long_as" { return LOOP; }
"Print" { return PRINT; }
"->"    { return ARROW; }
"begin" { return BGIN; }
"end"   { return END; }
"true"  { return TRUE; }
"false" { return FALSE; }
"send_back" { return SND; }

[a-zA-Z][a-zA-Z0-9]* { yylval.strVal=new string(yytext); return ID; }
\"[^\"]*\" { yylval.strVal = new string(yytext); return STR_VAL; }
[0-9]+\.[0-9]+ {yylval.floatVal = atof(yytext); return NR_REAL; }
[0-9]+ { yylval.intVal = atoi(yytext); return NR; }

":="        { return ASSIGN; }
"=="        { return EQ; }
"!="        { return NEQ; }
"<="        { return LE; }
">="        { return GE; }
"&&"        { return AND; }
"||"        { return OR; }

"+"         { return '+'; }
"-"         { return '-'; }
"*"         { return '*'; }
"/"         { return '/'; }
"<"         { return '<'; }
">"         { return '>'; }
"("         { return '('; }
")"         { return ')'; }
";"         { return ';'; }
","         { return ','; }
"."         { return '.'; }

[ \t\n\r]   ;
.   { return yytext[0]; }

%%
