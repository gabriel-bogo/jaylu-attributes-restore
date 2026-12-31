#include "nucleo.h"
#include <stdio.h>
#include <stdlib.h>
static Bytes ler(const char *f){Bytes b={0,0};FILE*h=fopen(f,"rb");if(!h)return b;fseek(h,0,SEEK_END);b.n=ftell(h);rewind(h);b.p=malloc(b.n+1);b.n=fread(b.p,1,b.n,h);fclose(h);return b;}
/* teste SAVE PERFIL SAIDA TEMPO [LUCIA JASON REL]  |  teste SAVE PERFIL SAIDA g LUCIA JASON REL  |  teste SAVE PERFIL - e */
int main(int c,char**v){Bytes r=ler(v[1]),p=ler(v[2]),o={0,0};char s[2048]="";unsigned m[3]={~0u,~0u,1};if(c>7)for(int i=0;i<3;i++)m[i]=strtoul(v[5+i],0,0);
int x;if(*v[4]=='e'){Bytes q;x=padrao((char*)p.p,p.n,&q);if(!x){printf("{\"pad\":%s,",q.p);free(q.p);}x=x?x:estado(r.p,r.n,(char*)p.p,p.n,&o);if(x)printf("ERRO %s\n",g_erro);else printf("\"save\":%s}\n",o.p);free(o.p);free(r.p);free(p.p);return x<0;}
x=*v[4]=='g'?guardar(r.p,r.n,(char*)p.p,p.n,m,"2026-01-01",&o,s,sizeof s):restaurar(r.p,r.n,(char*)p.p,p.n,m,strtoull(v[4],0,10),&o,s,sizeof s);printf("%d %s\n%s\n",x,x<0?g_erro:"",s);if(x==1){FILE*h=fopen(v[3],"wb");fwrite(o.p,1,o.n,h);fclose(h);free(o.p);}free(r.p);free(p.p);return x<0;}
