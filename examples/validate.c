#include "vmar_lss_es/resources.h"
#include <stdio.h>
#include <string.h>
static void csv_field(const char *s){
 putchar('"');for(;*s;s++){if(*s=='"')putchar('"');putchar((unsigned char)*s);}putchar('"');
}
int main(int argc,char **argv){
 if(argc!=2&&argc!=4){fprintf(stderr,"usage: %s RESOURCE_DIR [--dump TABLE_0_TO_4]\n",argv[0]);return 2;}
 lss_es_bundle *b=NULL;lss_es_error e;
 lss_es_status s=lss_es_load(argv[1],&b,&e);
 if(s){fprintf(stderr,"LSS-ES %s table=%d row=%zu %s\n",lss_es_status_name(s),e.table,e.row,e.message);return 1;}
 if(argc==4){
  if(strcmp(argv[2],"--dump")||strlen(argv[3])!=1||argv[3][0]<'0'||argv[3][0]>'4'){lss_es_free(b);return 2;}
  int t=argv[3][0]-'0';size_t cols=lss_es_columns(b,t);
  for(size_t c=0;c<cols;c++){if(c)putchar(',');csv_field(lss_es_column(t,c));}putchar('\n');
  for(size_t r=0;r<lss_es_rows(b,t);r++){
   for(size_t c=0;c<cols;c++){if(c)putchar(',');csv_field(lss_es_value(b,t,r,c));}putchar('\n');
  }
 }else{
  for(int t=0;t<5;t++)printf("%d\t%zu\t%zu\n",t,lss_es_rows(b,t),lss_es_columns(b,t));
 }
 lss_es_free(b);return 0;
}
