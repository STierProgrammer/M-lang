#include <stdint.h>
#include <stdio.h>
#include <stdbool.h>

enum
{
    WHOLE_NUMBER,
    RATIONAL_NUMBER,
};

typedef struct
{
    int kind;
    union   
    {   
        double floating;
        int64_t whole;
    } as;
} num_t;

typedef struct {
    bool (*belongs)(void*);
} set_t;

bool z_belongs(void *p)
{   
    num_t *num = p;
    return num->kind == WHOLE_NUMBER;    
}

const set_t Z = { .belongs = z_belongs };

bool q_belongs(void *p)
{
    num_t *num = p;
    return num->kind == RATIONAL_NUMBER;
}

int main()
{
    
    return 0;
}
