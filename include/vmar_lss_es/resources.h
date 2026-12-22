#ifndef VMAR_LSS_ES_RESOURCES_H
#define VMAR_LSS_ES_RESOURCES_H
#include <stddef.h>
#ifdef __cplusplus
extern "C" {
#endif
#define VMAR_LSS_ES_VERSION "0.1.0-h03"
typedef enum { LSS_ES_LEXICON=0, LSS_ES_SEMANTIC=1, LSS_ES_FUNCTIONAL=2,
 LSS_ES_QUESTIONS=3, LSS_ES_VARIANTS=4 } lss_es_table;
typedef enum { LSS_ES_OK=0,LSS_ES_ARGUMENT=1,LSS_ES_IO=2,LSS_ES_ENCODING=3,
 LSS_ES_CSV=4,LSS_ES_SCHEMA=5,LSS_ES_DUPLICATE=6,LSS_ES_REFERENCE=7,
 LSS_ES_VALUE=8,LSS_ES_MEMORY=9 } lss_es_status;
typedef struct lss_es_bundle lss_es_bundle;
typedef struct {lss_es_status status;int table;size_t row;char message[240];} lss_es_error;
/* Load and validate all five tables transactionally. row is 1-based incl. header. */
lss_es_status lss_es_load(const char *directory,lss_es_bundle **out,lss_es_error *error);
void lss_es_free(lss_es_bundle *bundle);
const char *lss_es_status_name(lss_es_status status);
const char *lss_es_filename(lss_es_table table);
size_t lss_es_rows(const lss_es_bundle *bundle,lss_es_table table);
size_t lss_es_columns(const lss_es_bundle *bundle,lss_es_table table);
const char *lss_es_column(lss_es_table table,size_t column);
/* Zero-based data row. Returned pointers owned by bundle until free. NULL on error. */
const char *lss_es_value(const lss_es_bundle *bundle,lss_es_table table,size_t row,size_t column);
const char *lss_es_lookup(const lss_es_bundle *bundle,lss_es_table table,const char *id,const char *column);
#ifdef __cplusplus
}
#endif
#endif
