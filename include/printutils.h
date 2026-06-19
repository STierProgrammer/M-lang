#pragma once

#include <stdio.h>

#define eprintf(fmt, ...)       fprintf(stderr, fmt, ##__VA_ARGS__)
#define eprintfln(fmt, ...)     fprintf(stderr, fmt "\n", ##__VA_ARGS__)
#define evprintfln(fmt, ...)    vfprintf(stderr, fmt, __VA_ARGS__)
#define printfln(fmt, ...)      fprintf(stdout, fmt "\n", ##__VA_ARGS__)



