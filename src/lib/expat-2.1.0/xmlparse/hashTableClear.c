/* expat 2.1.0, xmlparse.c: hashTableClear, the library's own text, unchanged. The declarations before it are copied from the
 * library's own headers and files, with the game's build configuration applied. */

#include <stddef.h>

// src: expat 2.1.0 expat_external.h
typedef char XML_Char;

// src: expat 2.1.0 expat.h
typedef struct {
  void *(*malloc_fcn)(size_t size);
  void *(*realloc_fcn)(void *ptr, size_t size);
  void (*free_fcn)(void *ptr);
} XML_Memory_Handling_Suite;

// src: expat 2.1.0 internal.h
#define FASTCALL

// src: expat 2.1.0 xmlparse.c
typedef const XML_Char *KEY;

typedef struct {
  KEY name;
} NAMED;

typedef struct {
  NAMED **v;
  unsigned char power;
  size_t size;
  size_t used;
  const XML_Memory_Handling_Suite *mem;
} HASH_TABLE;

// src: f4decomp symbol map
/* expat declares this function static (file-local); it is written here with external linkage, because the checker cannot see a static function that nothing in this file calls. */
void FASTCALL
hashTableClear(HASH_TABLE *table)
{
  size_t i;
  for (i = 0; i < table->size; i++) {
    table->mem->free_fcn(table->v[i]);
    table->v[i] = NULL;
  }
  table->used = 0;
}
