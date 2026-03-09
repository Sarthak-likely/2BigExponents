#include "bigint.h"
#include <stdio.h>
#include <stdlib.h>
#include <getopt.h>
#include <time.h>
#include <inttypes.h>
void h(){printf("2BigExponents v3\n\n-o: Output to file\n-b: Benchmark mode\n-q: Quiet mode\n--head N: Show first N digits\n--tail N: Show last N digits\n-h: This help\n");}
int main(int a,char**b){
static struct option o[]={{"output",1,0,'o'},{"head",1,0,256},{"tail",1,0,257},{"benchmark",0,0,'b'},{"quiet",0,0,'q'},{"help",0,0,'h'},{0}};
const char*out=0;size_t hd=0,tl=0;int bm=0,quiet=0,c;
while((c=getopt_long(a,b,"o:bqh",o,0))!=-1){
if(c=='o')out=optarg;else if(c==256)hd=atoi(optarg);else if(c==257)tl=atoi(optarg);else if(c=='b')bm=1;else if(c=='q')quiet=1;else if(c=='h'){h();return 0;}}
if(optind>=a){h();return 1;}
uint64_t e=strtoull(b[optind],0,10);
clock_t s=clock();Z*z=P(e);clock_t t=clock();
if(bm&&!quiet)printf("2^%llu = %zu digits\nCompute: %.3fs\n",(unsigned long long)e,z->s*18,(double)(t-s)/CLOCKS_PER_SEC);
s=clock();
if(out)W(z,out);else if(hd||tl)R(z,stdout,hd?hd:50,tl?tl:50);else{for(size_t i=z->s;i--;){if(i==z->s-1)printf("%"PRIu64,z->d[i]);else printf("%0*"PRIu64,18,z->d[i]);}printf("\n");}
t=clock();
if(bm&&!quiet)printf("Output: %.3fs\nTotal: %.3fs\n",(double)(t-s)/CLOCKS_PER_SEC,(double)(t-(s-(t-s)))/CLOCKS_PER_SEC);
F(z);return 0;}
