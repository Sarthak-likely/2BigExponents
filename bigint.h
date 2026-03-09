#ifndef H
#define H
#include <stdint.h>
#include <stdio.h>
#define B 1000000000000000000ULL
#define L 18
typedef struct{uint64_t*d;size_t s;size_t c;}Z;
Z*C(uint64_t n);
void F(Z*z);
Z*P(uint64_t n);
void R(const Z*z,FILE*f,size_t h,size_t t);
void W(const Z*z,const char*fn);
#endif
