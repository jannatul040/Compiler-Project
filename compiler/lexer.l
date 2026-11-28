
%{
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "ast.h"
#include "parser.tab.h"

extern int lineNumber;

#define LOG_TOKEN(type) \
    printf("[TOKEN] %-12s | %-20s | Line %d\n", \
           type, yytext, lineNumber)
%}

%option noyywrap

DIGIT       [0-9]
LETTER      [a-zA-Z_]
IDENTIFIER  {LETTER}({LETTER}|{DIGIT})*
NUMBER      {DIGIT}+(\.{DIGIT}+)?
STRINGVAL   \"([^\\\n\"]|\\.)*\"
CHARVAL     \'([^\\\n\']|\\.)\'

%%

"int"           { LOG_TOKEN("KEYWORD"); return INT; }
"float"         { LOG_TOKEN("KEYWORD"); return FLOAT; }
"double"        { LOG_TOKEN("KEYWORD"); return DOUBLE; }
"bool"          { LOG_TOKEN("KEYWORD"); return BOOL; }
"char"          { LOG_TOKEN("KEYWORD"); return CHAR; }
"string"        { LOG_TOKEN("KEYWORD"); return STRING; }
"void"          { LOG_TOKEN("KEYWORD"); return VOID; }

"if"            { LOG_TOKEN("KEYWORD"); return IF; }
"else"          { LOG_TOKEN("KEYWORD"); return ELSE; }
"while"         { LOG_TOKEN("KEYWORD"); return WHILE; }
"do"            { LOG_TOKEN("KEYWORD"); return DO; }
"for"           { LOG_TOKEN("KEYWORD"); return FOR; }

"print"         { LOG_TOKEN("KEYWORD"); return PRINT; }
"input"         { LOG_TOKEN("KEYWORD"); return INPUT; }

"true"          { LOG_TOKEN("BOOLEAN"); return TRUE; }
"false"         { LOG_TOKEN("BOOLEAN"); return FALSE; }

"switch"        { LOG_TOKEN("KEYWORD"); return SWITCH; }
"case"          { LOG_TOKEN("KEYWORD"); return CASE; }
"default"       { LOG_TOKEN("KEYWORD"); return DEFAULT; }

"break"         { LOG_TOKEN("KEYWORD"); return BREAK; }
"continue"      { LOG_TOKEN("KEYWORD"); return CONTINUE; }
"return"        { LOG_TOKEN("KEYWORD"); return RETURN; }

"class"         { LOG_TOKEN("KEYWORD"); return CLASS; }
"public"        { LOG_TOKEN("KEYWORD"); return PUBLIC; }
"private"       { LOG_TOKEN("KEYWORD"); return PRIVATE; }
"static"        { LOG_TOKEN("KEYWORD"); return STATIC; }

"new"           { LOG_TOKEN("KEYWORD"); return NEW; }
"this"          { LOG_TOKEN("KEYWORD"); return THIS; }
"super"         { LOG_TOKEN("KEYWORD"); return SUPER; }

"++"            { LOG_TOKEN("OPERATOR"); return INC; }
"--"            { LOG_TOKEN("OPERATOR"); return DEC; }

"=="            { LOG_TOKEN("OPERATOR"); return EQ; }
"!="            { LOG_TOKEN("OPERATOR"); return NE; }
"<="            { LOG_TOKEN("OPERATOR"); return LE; }
">="            { LOG_TOKEN("OPERATOR"); return GE; }

"&&"            { LOG_TOKEN("OPERATOR"); return AND; }
"||"            { LOG_TOKEN("OPERATOR"); return OR; }

"+"             { LOG_TOKEN("OPERATOR"); return PLUS; }
"-"             { LOG_TOKEN("OPERATOR"); return MINUS; }
"*"             { LOG_TOKEN("OPERATOR"); return MULTIPLY; }
"/"             { LOG_TOKEN("OPERATOR"); return DIVIDE; }
"%"             { LOG_TOKEN("OPERATOR"); return MODULO; }

"<"             { LOG_TOKEN("OPERATOR"); return LT; }
">"             { LOG_TOKEN("OPERATOR"); return GT; }
"="             { LOG_TOKEN("OPERATOR"); return ASSIGN; }
"!"             { LOG_TOKEN("OPERATOR"); return NOT; }

"."             { LOG_TOKEN("OPERATOR"); return DOT; }

";"             { LOG_TOKEN("SEPARATOR"); return SEMICOLON; }
","             { LOG_TOKEN("SEPARATOR"); return COMMA; }
":"             { LOG_TOKEN("SEPARATOR"); return COLON; }

"("             { LOG_TOKEN("SEPARATOR"); return LPAREN; }
")"             { LOG_TOKEN("SEPARATOR"); return RPAREN; }

"{"             { LOG_TOKEN("SEPARATOR"); return LBRACE; }
"}"             { LOG_TOKEN("SEPARATOR"); return RBRACE; }

"["             { LOG_TOKEN("SEPARATOR"); return LBRACKET; }
"]"             { LOG_TOKEN("SEPARATOR"); return RBRACKET; }

{NUMBER}        {
                    LOG_TOKEN("NUMBER");
                    yylval.text = strdup(yytext);
                    return NUMBER_TOKEN;
                }

{STRINGVAL}     {
                    LOG_TOKEN("STRING");
                    yylval.text = strdup(yytext);
                    return STRING_TOKEN;
                }

{CHARVAL}       {
                    LOG_TOKEN("CHARACTER");
                    yylval.text = strdup(yytext);
                    return CHAR_TOKEN;
                }

{IDENTIFIER}    {
                    LOG_TOKEN("IDENTIFIER");
                    yylval.text = strdup(yytext);
                    return IDENTIFIER_TOKEN;
                }

"//".*          { /* Single-line comment */ }

"/*"([^*]|\*+[^*/])*\*+"/" {
                    /* Multi-line comment */
                }

[ \t\r]+        { /* Ignore whitespace */ }

\n              { lineNumber++; }

.               {
                    fprintf(stderr,
                    "Lexical Error at line %d: Unknown character '%s'\n",
                    lineNumber, yytext);
                }

%%
