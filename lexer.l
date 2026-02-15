%{
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "y.tab.h"

extern int line_num;
extern void yyerror(const char* s);

// Sembol tablosu için
typedef struct symbol {
    char name[50];
    char type[20];
    char category[20];
    int line;
    struct symbol* next;
} Symbol;

extern Symbol* symbol_table;
void add_symbol(char* name, char* type, char* category, int line);
Symbol* lookup_symbol(char* name);

%}

%option yylineno

DIGIT       [0-9]
LETTER      [a-zA-Z_]
IDENTIFIER  {LETTER}({LETTER}|{DIGIT})*
INTEGER     {DIGIT}+
FLOAT       {DIGIT}+\.{DIGIT}+

%%

"int"           { return INT_TYPE; }
"float"         { return FLOAT_TYPE; }
"if"            { return IF; }
"else"          { return ELSE; }
"for"           { return FOR; }
"while"         { return WHILE; }
"return"        { return RETURN; }
"main"          { return MAIN; }

{INTEGER}       { 
                    yylval.ival = atoi(yytext); 
                    return INTEGER; 
                }

{FLOAT}         { 
                    yylval.fval = atof(yytext); 
                    return FLOAT; 
                }

{IDENTIFIER}    { 
                    strcpy(yylval.sval, yytext); 
                    return IDENTIFIER; 
                }

"+"             { return PLUS; }
"-"             { return MINUS; }
"*"             { return MULTIPLY; }
"/"             { return DIVIDE; }
"%"             { return MODULO; }  // 5. aritmetik işlem
"="             { return ASSIGN; }
"=="            { return EQ; }
"!="            { return NE; }
"<"             { return LT; }
">"             { return GT; }
"<="            { return LE; }
">="            { return GE; }
"&&"            { return AND; }
"||"            { return OR; }
"!"             { return NOT; }

"("             { return LPAREN; }
")"             { return RPAREN; }
"{"             { return LBRACE; }
"}"             { return RBRACE; }
"["             { return LBRACKET; }
"]"             { return RBRACKET; }
";"             { return SEMICOLON; }
","             { return COMMA; }

[ \t]+          { /* whitespace - ignore */ }
\n              { line_num++; }
"//".*          { /* single line comment - ignore */ }
"/*"            { 
                    int c;
                    while ((c = input()) != 0) {
                        if (c == '\n') line_num++;
                        if (c == '*') {
                            if ((c = input()) == '/') break;
                            else unput(c);
                        }
                    }
                }

.               { 
                    printf("Lexical Error: Invalid character '%s' at line %d\n", 
                           yytext, line_num); 
                }

%%

int yywrap() {
    return 1;
}
