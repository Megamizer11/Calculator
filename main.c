#include <stdio.h>
#include "Lexer_C.h"
#include "Parser_C.h"
#include "Runner_C.h"

int main(int argc, const char *argv[]) {
    printf("Hello world\n");
    const char* expr = "2*(3+4)*5";
    // const char* expr = "2+(3+4)5";  // Раньше не вызывало ошибку
    // const char* expr = "2(3)";  // Раньше не вызывало ошибку
    // const char* expr = "2*(3+4(*5";  // Раньше не вызывало ошибку, теперь ошибка выглядит очень красиво
    test(expr);
    printf("Result of %s = %d", expr, solve(expr));
    return 0;
}