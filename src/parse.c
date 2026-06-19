#include "hashmap.h"
#include "mlang.h"
#include "printutils.h"
#include <stdlib.h>

hashmap_t variables;

void parser_init()
{
    hashmap_init(&variables);
}

node_t *new_node(int kind)
{
    node_t *node = malloc(sizeof(node_t));
    node->kind = kind;
    return node;
}

obj_t *new_obj(void)
{
    obj_t *obj = malloc(sizeof(obj_t));
    return obj;
}

node_t *new_num(int64_t num)
{
    node_t *node = new_node(ND_NUM);
    node->num = num;
    return node;
}

node_t *new_var(obj_t *var)
{
    node_t *node = new_node(ND_VAR);
    node->var = var;
    return node;
}

node_t *new_str(strview_t str)
{
    node_t *node = new_node(ND_STR);
    node->str = str;
    return node;
}

node_t *new_binary(int kind, node_t *lhs, node_t *rhs)
{
    node_t *node = new_node(kind);
    node->lhs = lhs;
    node->rhs = rhs;
    return node;
}

node_t *prim()
{
    if (peak().kind == TK_NUM)
    {
        return new_num(next().num);
    }
    else if (peak().kind == '(')
    {
        next();
        node_t *node = add();
        if (next().kind != ')')
            goto err;
        return node;
    } else if (peak().kind == TK_IDENTIFIER)
    {
        obj_t *obj = new_obj();
        obj->name = next().identifier;
        return new_var(obj);
    } else if (peak().kind == TK_STRING)
    {
        return new_str(next().str);
    }
    
err:
    eprintfln("Invalid primary expression");
    exit(1);
}

node_t *mul()
{
    node_t *node = prim();
    
    while (peak().kind == '*' || peak().kind == '/' || peak().kind == '%')
    {
        token_t token = next();
        if (token.kind == '*')
        {
            node = new_binary(ND_MUL, node, prim());
        } else if (token.kind == '/') {
            node = new_binary(ND_DIV, node, prim());
        } else {
            node = new_binary(ND_MOD, node, prim());
        }
    }
    return node;
}

node_t *add()
{
    node_t *node = mul();

    while (peak().kind == '+' || peak().kind == '-')
    {
        if (next().kind == '+')
        {
            node = new_binary(ND_PLUS, node, mul());
        } else {
            node = new_binary(ND_MINUS, node, mul());
        }
    }

    return node;
}

node_t *bitand()
{
    node_t *node = add();

    while (peak().kind == '&') {
        next();
        node = new_binary(ND_BITAND, node, add());
    }
    
    return node;
}

node_t *bitxor()
{
    node_t *node = bitand();

    while (peak().kind == '^') {
        next();
        node = new_binary(ND_BITXOR, node, bitand());
    }
    
    return node;
}

node_t *bitor()
{
    node_t *node = bitxor();

    while (peak().kind == '|') {
        next();
        node = new_binary(ND_BITOR, node, bitxor());
    }
    
    return node;
}

node_t *assign()
{
    node_t *node = bitor();
    
    // TODO: This is not the best way to do it
    if (peak().kind == '=')
    {
        while (peak().kind == '=') {
            next();
            node = new_binary(ND_ASSIGN, node, assign());
        }
        return node;
    }
    
    if (peak().kind == TK_PUNC)
    {
        token_t tk = next();
        node = new_binary(ND_ASSIGN, node, new_binary(tk.punc, node, bitor()));
    }

    return node;
}


