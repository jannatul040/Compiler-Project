
%{
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "parser.tab.h"

extern int lineNumber;

#define TOKEN(name) do { \
    printf("[TOKEN] %-18s %s\n", #name, yytext); \
    return name; \
} while (0)

static void countNewlines(const char *text)
{
    while (*text) {
        if (*text == '\n')
            lineNumber++;
        text++;
    }
}
%}

%option noyywrap

DIGIT       [0-9]
ID          [A-Za-z_][A-Za-z0-9_]*
NUMBER      {DIGIT}+(\.{DIGIT}+)?
STRING_LIT  \"([^\\\n\"]|\\.)*\"
CHAR_LIT    \'([^\\\n\']|\\.)\'

%%

"public"            { TOKEN(PUBLIC); }
"private"           { TOKEN(PRIVATE); }
"protected"         { TOKEN(PROTECTED); }
"static"            { TOKEN(STATIC); }
"class"             { TOKEN(CLASS); }

"int"               { TOKEN(INT); }
"float"             { TOKEN(FLOAT); }
"double"            { TOKEN(DOUBLE); }
"boolean"           { TOKEN(BOOL); }
"char"              { TOKEN(CHAR); }
"String"            { TOKEN(STRING); }
"void"              { TOKEN(VOID); }

"if"                { TOKEN(IF); }
"else"              { TOKEN(ELSE); }
"while"             { TOKEN(WHILE); }
"do"                { TOKEN(DO); }
"for"               { TOKEN(FOR); }

"true"              { TOKEN(TRUE); }
"false"             { TOKEN(FALSE); }

"break"             { TOKEN(BREAK); }
"continue"          { TOKEN(CONTINUE); }
"return"            { TOKEN(RETURN); }

"System"            { TOKEN(SYSTEM); }
"out"               { TOKEN(OUT); }
"println"           { TOKEN(PRINTLN); }
"print"             { TOKEN(PRINT); }

"new"               { TOKEN(NEW); }
"this"              { TOKEN(THIS); }

"++"                { TOKEN(INC); }
"--"                { TOKEN(DEC); }
"=="                { TOKEN(EQ); }
"!="                { TOKEN(NE); }
"<="                { TOKEN(LE); }
">="                { TOKEN(GE); }
"&&"                { TOKEN(AND); }
"||"                { TOKEN(OR); }

"+"                 { TOKEN(PLUS); }
"-"                 { TOKEN(MINUS); }
"*"                 { TOKEN(MULTIPLY); }
"/"                 { TOKEN(DIVIDE); }
"%"                 { TOKEN(MODULO); }
"<"                 { TOKEN(LT); }
">"                 { TOKEN(GT); }
"!"                 { TOKEN(NOT); }
"="                 { TOKEN(ASSIGN); }
"."                 { TOKEN(DOT); }

";"                 { TOKEN(SEMICOLON); }
","                 { TOKEN(COMMA); }
":"                 { TOKEN(COLON); }
"("                 { TOKEN(LPAREN); }
")"                 { TOKEN(RPAREN); }
"{"                 { TOKEN(LBRACE); }
"}"                 { TOKEN(RBRACE); }
"["                 { TOKEN(LBRACKET); }
"]"                 { TOKEN(RBRACKET); }

{NUMBER} {
    yylval.text = strdup(yytext);
    printf("[TOKEN] %-18s %s\n", "NUMBER_TOKEN", yytext);
    return NUMBER_TOKEN;
}

{STRING_LIT} {
    yylval.text = strdup(yytext);
    printf("[TOKEN] %-18s %s\n", "STRING_TOKEN", yytext);
    return STRING_TOKEN;
}

{CHAR_LIT} {
    yylval.text = strdup(yytext);
    printf("[TOKEN] %-18s %s\n", "CHAR_TOKEN", yytext);
    return CHAR_TOKEN;
}

{ID} {
    yylval.text = strdup(yytext);
    printf("[TOKEN] %-18s %s\n", "IDENTIFIER_TOKEN", yytext);
    return IDENTIFIER_TOKEN;
}

"//"[^\n]* {
    /* Ignore single-line comments. */
}

"/*"([^*]|\*+[^*/])*\*+"/" {
    countNewlines(yytext);
    /* Ignore block comments. */
}

[ \t\r]+ {
    /* Ignore whitespace. */
}

\n {
    lineNumber++;
}

. {
    fprintf(stderr,
        "Lexical Error at line %d: Unknown character '%s'\n",
        lineNumber, yytext);
}

%%
