
@echo off

echo Building CodeClash...

gcc -o codeclash.exe parser.tab.c lex.yy.c ast.c symbol_table.c semantic.c tac.c metrics.c comparison.c main.c

if errorlevel 1 (
    echo.
    echo Build FAILED!
    exit /b 1
)

echo.
echo Build SUCCESSFUL!
echo Executable created: codeclash.exe
