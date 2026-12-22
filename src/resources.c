#include "vmar_lss_es/resources.h"
#include "vmar_lss/lss.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include "schema.inc"
#include "catalogos_r.inc"
static const char *const *const columns[]={cols_0,cols_1,cols_2,cols_3,cols_4};
static const size_t keycols[]={0,0,0,0,0};
struct table {char **cells;size_t count,capacity,cols;};
struct lss_es_bundle {struct table tables[5];};
static int valid_table(int t){return t>=0&&t<5;}
static size_t ncols(int t){size_t n=0;if(valid_table(t))while(columns[t][n])n++;return n;}
const char *lss_es_filename(lss_es_table t){return valid_table(t)?filenames[t]:NULL;}
const char *lss_es_column(lss_es_table t,size_t c){return valid_table(t)&&c<ncols(t)?columns[t][c]:NULL;}
size_t lss_es_columns(const lss_es_bundle *b,lss_es_table t){return b&&valid_table(t)?b->tables[t].cols:0;}
size_t lss_es_rows(const lss_es_bundle *b,lss_es_table t){
 return b&&valid_table(t)&&b->tables[t].cols?b->tables[t].count/b->tables[t].cols-1:0;
}
const char *lss_es_value(const lss_es_bundle *b,lss_es_table t,size_t r,size_t c){
 if(!b||!valid_table(t)||c>=lss_es_columns(b,t)||r>=lss_es_rows(b,t))return NULL;
 return b->tables[t].cells[(r+1)*b->tables[t].cols+c];
}
static int column_index(int t,const char *name){
 if(!valid_table(t)||!name)return -1;
 for(size_t i=0;columns[t][i];i++)if(!strcmp(columns[t][i],name))return (int)i;
 return -1;
}
const char *lss_es_lookup(const lss_es_bundle *b,lss_es_table t,const char *id,const char *col){
 int c=column_index(t,col);if(!b||c<0||!id)return NULL;
 for(size_t r=0;r<lss_es_rows(b,t);r++){
  const char *key=lss_es_value(b,t,r,keycols[t]);
  if(!strcmp(key,id))return lss_es_value(b,t,r,(size_t)c);
 }
 return NULL;
}
const char *lss_es_status_name(lss_es_status s){
 static const char *const names[]={"ok","argument","io","encoding","csv","schema","duplicate","reference","value","memory"};
 return s>=0&&s<=LSS_ES_MEMORY?names[s]:"unknown";
}
static lss_es_status fail(lss_es_error *e,lss_es_status s,int t,size_t row,const char *msg){
 if(e){e->status=s;e->table=t;e->row=row;snprintf(e->message,sizeof(e->message),"%s",msg);}
 return s;
}
void lss_es_free(lss_es_bundle *b){
 if(!b)return;
 for(int t=0;t<5;t++){struct table *a=&b->tables[t];
  for(size_t i=0;i<a->count;i++)free(a->cells[i]);
  free(a->cells);
 }
 free(b);
}
static int push(struct table *t,const char *s,size_t n){
 if(t->count==t->capacity){
  size_t cap=t->capacity?t->capacity*2:256;
  if(cap<t->capacity||cap>SIZE_MAX/sizeof(char*))return 0;
  char **p=realloc(t->cells,cap*sizeof(*p));if(!p)return 0;
  t->cells=p;t->capacity=cap;
 }
 char *v=malloc(n+1);if(!v)return 0;
 memcpy(v,s,n);v[n]='\0';t->cells[t->count++]=v;return 1;
}
/* RFC 4180-style quoted fields, doubled quotes, LF/CRLF; strict after closing quote. */
static lss_es_status parse_file(lss_es_bundle *b,const char *dir,int ti,lss_es_error *e){
 size_t dl=strlen(dir),fl=strlen(filenames[ti]);
 if(dl>SIZE_MAX-fl-2)return fail(e,LSS_ES_ARGUMENT,ti,0,"path too long");
 char *path=malloc(dl+fl+2);if(!path)return fail(e,LSS_ES_MEMORY,ti,0,"path allocation");
 snprintf(path,dl+fl+2,"%s/%s",dir,filenames[ti]);
 FILE *f=fopen(path,"rb");free(path);
 if(!f)return fail(e,LSS_ES_IO,ti,0,"cannot open resource");
 if(fseek(f,0,SEEK_END)!=0){fclose(f);return fail(e,LSS_ES_IO,ti,0,"seek failed");}
 long sz=ftell(f);
 if(sz<0||sz>32L*1024*1024||fseek(f,0,SEEK_SET)!=0){fclose(f);return fail(e,LSS_ES_IO,ti,0,"invalid file size");}
 size_t n=(size_t)sz;char *buf=malloc(n+1),*field=malloc(n+1);
 if(!buf||!field){free(buf);free(field);fclose(f);return fail(e,LSS_ES_MEMORY,ti,0,"buffer allocation");}
 size_t got=fread(buf,1,n,f);int io=ferror(f);fclose(f);buf[n]=0;
 if(got!=n||io){free(buf);free(field);return fail(e,LSS_ES_IO,ti,0,"read failed");}
 if(memchr(buf,0,n)||vmar_lss_utf8_validate(buf,n)!=VMAR_LSS_OK){
  free(buf);free(field);return fail(e,LSS_ES_ENCODING,ti,0,"invalid UTF-8 or embedded NUL");
 }
 struct table *t=&b->tables[ti];t->cols=ncols(ti);
 size_t i=(n>=3&&(unsigned char)buf[0]==0xef&&(unsigned char)buf[1]==0xbb&&(unsigned char)buf[2]==0xbf)?3:0;
 size_t row=1,col=0;
 lss_es_status result=LSS_ES_OK;
 while(i<n){
  size_t w=0;
  if(buf[i]=='"'){
   i++;int closed=0;
   while(i<n){
    if(buf[i]=='"'){
     if(i+1<n&&buf[i+1]=='"'){field[w++]='"';i+=2;}
     else {i++;closed=1;break;}
    }else field[w++]=buf[i++];
   }
   if(!closed||(i<n&&buf[i]!=','&&buf[i]!='\n'&&buf[i]!='\r')){
    result=fail(e,LSS_ES_CSV,ti,row,"invalid quoted field");break;
   }
  }else{
   while(i<n&&buf[i]!=','&&buf[i]!='\n'&&buf[i]!='\r'){
    if(buf[i]=='"'){result=fail(e,LSS_ES_CSV,ti,row,"quote in unquoted field");break;}
    field[w++]=buf[i++];
   }
   if(result!=LSS_ES_OK)break;
  }
  if(col>=t->cols){result=fail(e,LSS_ES_SCHEMA,ti,row,"too many columns");break;}
  if(row==1&&(strlen(columns[ti][col])!=w||memcmp(columns[ti][col],field,w))){
   result=fail(e,LSS_ES_SCHEMA,ti,row,"unexpected header");break;
  }
  if(!push(t,field,w)){result=fail(e,LSS_ES_MEMORY,ti,row,"cell allocation");break;}
  col++;
  if(i<n&&buf[i]==','){
   i++;
   if(i==n){ /* a final delimiter denotes an empty last field */
    if(col>=t->cols||row==1){result=fail(e,LSS_ES_SCHEMA,ti,row,"trailing delimiter");break;}
    if(!push(t,"",0)){result=fail(e,LSS_ES_MEMORY,ti,row,"cell allocation");break;}
    col++;break;
   }
   continue;
  }
  if(col!=t->cols){result=fail(e,LSS_ES_SCHEMA,ti,row,"wrong column count");break;}
  col=0;row++;
  if(i<n&&buf[i]=='\r'){i++;if(i<n&&buf[i]=='\n')i++;}
  else if(i<n&&buf[i]=='\n')i++;
 }
 if(result==LSS_ES_OK&&(t->count<t->cols||t->count%t->cols))
  result=fail(e,LSS_ES_SCHEMA,ti,row,"incomplete table");
 free(buf);free(field);return result;
}
static int contains(const char *const *allowed,const char *v){
 for(size_t i=0;allowed[i];i++)if(!strcmp(allowed[i],v))return 1;
 return 0;
}
static lss_es_status validate(lss_es_bundle *b,lss_es_error *e){
 static const char *const *const enums[5][3]={
  {categorias_gramaticales_ds,confianza_ds,stopword_ds},
  {tipos_semanticos_ds,confianza_ds,NULL},
  {roles_funcionales_ds,NULL,NULL},
  {intenciones_pregunta_ds,NULL,NULL},
  {categorias_gramaticales_ds,confianza_ds,NULL}};
 static const char *const enumcols[5][3]={
  {"categoria_gramatical","confianza","procesar_como_stopword"},
  {"tipo_semantico","confianza",NULL},{"rol_funcional",NULL,NULL},
  {"intencion",NULL,NULL},{"categoria_gramatical","confianza",NULL}};
 static const char *const required[5][6]={
  {"id_palabra","palabra","lema","categoria_gramatical",NULL},
  {"id_palabra","lema","tipo_semantico","dominio",NULL},
  {"id_palabra","lema","rol_funcional",NULL},
  {"id_pregunta","patron_pregunta","intencion",NULL},
  {"id_variante","forma","lema","id_palabra","tipo_variante",NULL}};
 for(int t=0;t<5;t++){
  size_t nr=lss_es_rows(b,t);
  if(!nr)return fail(e,LSS_ES_SCHEMA,t,1,"empty table");
  for(size_t r=0;r<nr;r++){
   for(int k=0;required[t][k];k++){
    int col=column_index(t,required[t][k]);
    const char *value=col<0?NULL:lss_es_value(b,t,r,(size_t)col);
    if(!value||!*value)return fail(e,LSS_ES_VALUE,t,r+2,required[t][k]);
   }
   const char *id=lss_es_value(b,t,r,keycols[t]);
   if(!*id)return fail(e,LSS_ES_VALUE,t,r+2,"empty identifier");
   for(size_t j=0;j<r;j++)if(!strcmp(id,lss_es_value(b,t,j,keycols[t])))
    return fail(e,LSS_ES_DUPLICATE,t,r+2,"duplicate identifier");
   for(int k=0;k<3;k++)if(enumcols[t][k]){
    int col=column_index(t,enumcols[t][k]);
    if(col<0||!contains(enums[t][k],lss_es_value(b,t,r,(size_t)col)))
     return fail(e,LSS_ES_VALUE,t,r+2,enumcols[t][k]);
   }
   if(t==1||t==2||t==4){
    int idcol=column_index(t,"id_palabra"),lemacol=column_index(t,"lema");
    const char *ref=lss_es_value(b,t,r,(size_t)idcol);
    const char *lemma=lss_es_lookup(b,LSS_ES_LEXICON,ref,"lema");
    if(!lemma||strcmp(lemma,lss_es_value(b,t,r,(size_t)lemacol)))
     return fail(e,LSS_ES_REFERENCE,t,r+2,"unknown id or inconsistent lemma");
   }
  }
 }
 /* Base semantic and functional tables must cover every lexical ID. */
 for(size_t r=0;r<lss_es_rows(b,0);r++){
  const char *id=lss_es_value(b,0,r,0);
  for(int t=1;t<=2;t++)if(!lss_es_lookup(b,t,id,"lema"))
   return fail(e,LSS_ES_REFERENCE,t,0,"missing lexical coverage");
 }
 return LSS_ES_OK;
}
lss_es_status lss_es_load(const char *dir,lss_es_bundle **out,lss_es_error *e){
 if(e){memset(e,0,sizeof(*e));e->table=-1;}
 if(!out)return fail(e,LSS_ES_ARGUMENT,-1,0,"null output");
 *out=NULL;if(!dir||!*dir)return fail(e,LSS_ES_ARGUMENT,-1,0,"empty directory");
 lss_es_bundle *b=calloc(1,sizeof(*b));if(!b)return fail(e,LSS_ES_MEMORY,-1,0,"bundle allocation");
 for(int t=0;t<5;t++){lss_es_status s=parse_file(b,dir,t,e);if(s){lss_es_free(b);return s;}}
 lss_es_status s=validate(b,e);if(s){lss_es_free(b);return s;}
 *out=b;return LSS_ES_OK;
}
