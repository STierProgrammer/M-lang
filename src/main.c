#include "mlang.h"
#include "fileutils.h"
#include "printutils.h"

#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <stdarg.h>
#include <ctype.h>
#include <string.h>

lexer_t lexer = { .row = 0, .col = 0, .src = NULL, .head = NULL };

void error_at(const char *fmt, ...)
{
    va_list args;
    va_start(args, fmt);
    eprintf("%s:%ld:%ld error: ", lexer.curr_file, lexer.row, lexer.col);
    evprintfln(fmt, args);
    va_end(args);
}

bool isoper(int c)
{
    return c == '+' || c == '-' || c == '/' || c == '*' || c == '%' || c == '|' || c == '&' || c == '^';
}

void advance(void)
{
    if (*lexer.head == '\0')
        return;
    
    if (*lexer.head == '\n')   
    {
        lexer.row++;
        lexer.col = 0;
    } else {
        lexer.col++;
    }
    
    lexer.head++;

    return;
}

token_t next(void)
{
    token_t token = {0};
    while (isspace(*lexer.head))
        advance();

    if (*lexer.head == '\0')
    {
        token.kind = TK_EOF;
        return token;
    }

    if (*lexer.head == '#')
    {
        advance();
        while (*lexer.head != '\n')
            advance();

        return next();
    }

    switch (*lexer.head) {
    case '"':
    {
        advance();
        
        const char *start = lexer.head;
        while (*lexer.head != '"')
        {
            if (*lexer.head == '\n')
                goto err;

            if (*lexer.head == '\\')
            {
                advance();
            }

            advance();
        }
        const char *end = lexer.head;
        
        if (*lexer.head != '"')
            goto err;

        advance();
        
        token.kind = TK_STRING;
        token.str = mkstrview(start, end - start);
        
        return token;
    err:
        error_at("Unclosed string literal!");
        token.kind = TK_EOF;
        return token;
    }
    case '+':
    case '-':
    case '/':
    case '*':
    case '%':
    case '(':
    case ')':
    case '=':
    case '|':
    case '&':
    case '^':
    {
        if (isoper(*lexer.head) && *(lexer.head + 1) == '=')
        {
            token.punc = *lexer.head;
            advance();
            token.kind = TK_PUNC; 
            advance();
        } else {
            token.kind = *lexer.head;
            advance();
        }
        break;
    }
    case '0':
    case '1':
    case '2':
    case '3':
    case '4':
    case '5':
    case '6':
    case '7':
    case '8':
    case '9':
    {
        int base = 10;
        if (*lexer.head == '0')
        {
            advance();
            switch (*lexer.head) {
            case 'x':
            case 'X':
                base = 16;
                break;
            case 'o':
            case 'O':
                base = 8;
                break;
            case 'b':
            case 'B':
                base = 2;
                break;
            default:
                error_at("Invalid number base!");
                token.kind = TK_EOF;
                return token;
            }

            advance();
        }
    
        int64_t num = 0;
        while (!isspace(*lexer.head))
        {
            int d = 17;
            if (*lexer.head <= '9' && *lexer.head >= '0')
                d = *lexer.head - '0';
            else if (*lexer.head >= 'a' && *lexer.head <= 'f' || *lexer.head >= 'A' && *lexer.head <= 'F')
                d = tolower(*lexer.head) - 'a' + 10;

            if (d >= base)
                break;
            num *= base;
            num += d;

            advance();
        }

        token.kind = TK_NUM;
        token.num = num;

        break;
    }
    default:    
    {
        const char *start = lexer.head;
        advance();
        
        while (isalnum(*lexer.head)) 
            advance();

        size_t len = lexer.head - start;
        token.kind = TK_IDENTIFIER;
        token.identifier = (strview_t){ .len = len, .str = start };

        return token;
    }
    }

    return token;
}

token_t peak(void)
{
    const char *prev_head = lexer.head;
    size_t prev_row = lexer.row, prev_col = lexer.col;
    token_t token = next();
    lexer.head = prev_head;
    lexer.col = prev_col;
    lexer.row = prev_row;
    return token;
}

void print_node(node_t *node)
{
    switch (node->kind) {
    case ND_NUM:
    {
        printf("%ld", node->num);
        break;
    }
    case ND_STR:
    {
        printf("\"%.*s\"", (int)node->str.len, node->str.str);
        break;
    }
    case ND_DIV:
    case ND_MINUS:
    case ND_MUL:
    case ND_PLUS:
    case ND_MOD:
    case ND_BITAND:
    case ND_BITOR:
    case ND_BITXOR:
    case ND_ASSIGN:
    {
        printf("(");
        print_node(node->lhs);
        printf(" %c ", node->kind);
        print_node(node->rhs);
        printf(")");
        break;
    }
    case ND_VAR:
    {
        printf("%.*s", (int)node->var->name.len, node->var->name.str);
        break;
    }
    }
}

int main(int argc, char *argv[])
{
    if (argc < 2)
    {
        eprintfln("Insufficient amount of arguments provided");
        printfln("Usage: ./mc {path}");
        exit(EXIT_FAILURE);
    }

    const char *path = argv[1];
    char *src = read_file_content(path);
    if (!src)
    {
        eprintfln("Failed to read the file: %s", path);
        exit(EXIT_FAILURE);
    }

    lexer.src = src;
    lexer.head = src;
    lexer.curr_file = path;
    
    token_t token = {0};
    while ((token = peak()).kind != TK_EOF)
    {
        node_t *node = assign();
        print_node(node);
        printfln();
    }
    
    return 0;
}

