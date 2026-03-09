#include "bigint.h"
#include <stdlib.h>
#include <string.h>
#include <inttypes.h>
static void A(Z*z,size_t n){if(n<=z->c)return;size_t nc=z->c;while(nc<n)nc*=2;uint64_t*nd=malloc(nc*8);memcpy(nd,z->d,z->s*8);memset(nd+z->s,0,(nc-z->s)*8);free(z->d);z->d=nd;z->c=nc;z->s=n;}
Z*C(uint64_t n){Z*z=malloc(sizeof(Z));z->c=n?n:1;z->d=calloc(z->c,8);z->s=1;z->d[0]=1;return z;}
void F(Z*z){free(z->d);free(z);}
static Z*M(const Z*a,const Z*b){size_t ns=a->s+b->s;Z*r=C(ns);r->s=ns;memset(r->d,0,ns*8);for(size_t i=0;i<a->s;i++){uint64_t ai=a->d[i];if(!ai)continue;uint64_t c=0;for(size_t j=0;j<b->s;j++){__uint128_t p=(__uint128_t)ai*b->d[j];__uint128_t s=(__uint128_t)r->d[i+j]+p+c;r->d[i+j]=s%B;c=s/B;}size_t k=i+b->s;while(c){__uint128_t s=(__uint128_t)r->d[k]+c;r->d[k]=s%B;c=s/B;k++;}}while(r->s>1&&!r->d[r->s-1])r->s--;return r;}
Z*P(uint64_t n){Z*r=C(1);Z*b=C(1);b->d[0]=2;uint64_t e=n;while(e){if(e&1){Z*t=M(r,b);F(r);r=t;}Z*t=M(b,b);F(b);b=t;e>>=1;}F(b);return r;}
static void D(uint64_t n,char*out,int w){if(w==L)sprintf(out,"%0*"PRIu64,w,n);else sprintf(out,"%"PRIu64,n);}
void R(const Z*z,FILE*f,size_t h,size_t t){size_t T=z->s*L;char buf[100000];if(h){size_t n=h<T?h:T;size_t ch=(n+L-1)/L;for(size_t i=0;i<ch;i++){uint64_t v=z->d[z->s-1-i];char tmp[L+1];if(i==0)D(v,tmp,0);else D(v,tmp,L);size_t l=strlen(tmp);size_t c=n<l?n:l;memcpy(buf,tmp,c);fwrite(buf,1,c,f);n-=c;if(!n)break;}if(h<T)fwrite("...",1,3,f);}if(t&&t<T){if(h)fputc(10,f);fwrite("...",1,3,f);size_t n=t;for(size_t i=0;i<z->s&&n;i++){uint64_t v=z->d[i];char tmp[L+1];if(i==0)D(v,tmp,0);else D(v,tmp,L);size_t l=strlen(tmp);size_t c=n<l?n:l;memcpy(buf,tmp+l-c,c);fwrite(buf,1,c,f);n-=c;}}fputc(10,f);}
void W(const Z*z,const char*fn){FILE*f=fopen(fn,"w");if(!f)return;fprintf(stderr,"Writing %zu digits...\n",z->s*L);char buf[100000];size_t p=0;for(size_t i=z->s;i--;){char tmp[L+1];if(i==z->s-1)D(z->d[i],tmp,0);else D(z->d[i],tmp,L);size_t l=strlen(tmp);memcpy(buf+p,tmp,l);p+=l;if(p>90000){fwrite(buf,1,p,f);p=0;}}if(p)fwrite(buf,1,p,f);fclose(f);fprintf(stderr,"\nDone\n");}
