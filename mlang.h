#pragma once
#include <stdint.h>
#include <stddef.h>

enum
{
    ND_PLUS = '+',
    ND_MINUS = '-',
    ND_MUL = '*',
    ND_DIV = '/',
    ND_MOD = '%',
    ND_VAR,
    ND_ASSIGN = '=',
    ND_NUM,
};

enum
{
    TK_NUM = 256,
    TK_STRING,
    TK_IDENTIFIER,
    TK_EOF,
};

typedef struct {
    const char *str;
    size_t len;
} strview_t;

typedef struct
{
    int kind;
    int64_t num;
    strview_t str;
    strview_t identifier;
} token_t;

typedef struct
{   
    const char *src;
    const char *head;
    size_t row, col;
} lexer_t;

typedef struct {
    // Variables
    strview_t   name;
    token_t     token;
} obj_t;

typedef struct node_t node_t;
typedef struct node_t
{
    int kind;

    node_t *lhs, *rhs;
    int64_t num;
    obj_t *var;
} node_t;

node_t *new_node(int kind);
node_t *new_num(int64_t num);
node_t *new_binary(int kind, node_t *lhs, node_t *rhs);
node_t *prim(void);
node_t *mul(void);
node_t *add(void);
node_t *assign(void);

token_t peak(void);
token_t next(void);

