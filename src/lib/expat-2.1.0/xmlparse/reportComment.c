typedef struct Encoding Encoding;
typedef struct Pool Pool;

typedef const char *(*StoreString)(Pool *, const Encoding *, const char *,
                                   const char *);

struct Encoding {
  char pad000[0x88];
  int minBytesPerChar;
};

struct Pool {
  void *blocks;
  void *freeBlocks;
  const char *end;
  char *ptr;
  char *start;
  const void *memory;
};

typedef struct Parser {
  char pad000[8];
  void *handlerArg;
  char pad010[0x78];
  void (*commentHandler)(void *, const char *);
  char pad090[0x10];
  void (*defaultHandler)(void *, const Encoding *, const char *,
                         const char *);
  char pad0a8[0x260];
  Pool tempPool;
} Parser;

extern const char *poolStoreString(Pool *, const Encoding *, const char *,
                                   const char *);
extern void poolClear(Pool *);
extern void reportDefault(void *, const Encoding *, const char *, const char *);


static void normalizeLines(char *s, ...)
{
  char *p;
  for (;; s++) {
    if (*s == 0)
      return;
    if (*s == 0xD)
      break;
  }
  p = s;
  do {
    if (*s == 0xD) {
      *p++ = 0xA;
      if (*++s == 0xA)
        s++;
    }
    else
      *p++ = *s++;
  } while (*s);
  *p = 0;
}

int reportComment(void *parserObject, const Encoding *encoding,
                   const char *start, const char *end)
{
   Parser *parser = parserObject;
   const char *data;

   if (!parser->commentHandler) {
      if (parser->defaultHandler)
         reportDefault(parser, encoding, start, end);
      return 1;
   }

   data = poolStoreString(&parser->tempPool, encoding,
       start + encoding->minBytesPerChar * 4,
       end - encoding->minBytesPerChar * 3);
   if (!data)
      return 0;
   normalizeLines(data);
   parser->commentHandler(parser->handlerArg, data);
   poolClear(&parser->tempPool);
   return 1;
}
