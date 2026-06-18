#include <stdio.h>
#include <stdlib.h>
#include "fileutils.h"

char* read_file_content(const char *path)
{
    FILE* file = fopen(path, "r");
    if (!file)
        return NULL;

    fseek(file, 0, SEEK_END);
    long  fsize = ftell(file);
    fseek(file, 0, SEEK_SET);

    char *src = malloc(fsize + 1);
    fread(src, sizeof(char), fsize, file);
    src[fsize] = '\0';
    
    fclose(file);
    return src;
}
