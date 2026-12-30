typedef struct Encoding Encoding;
typedef struct Pool Pool;

typedef int (*NameLength)(const Encoding *, const char *);
typedef const char *(*SkipSpace)(const Encoding *, const char *);
typedef const char *(*StoreString)(Pool *, const Encoding *, const char *,
                                   const char *);

struct Encoding {
  char pad000[0x40];
  NameLength nameLength;
  SkipSpace skipS;
  char pad050[0x38];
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
  char pad010[0x70];
  void (*processingInstructionHandler)(void *, const char *, const char *);
  char pad088[0x18];
  void (*defaultHandler)(void *, const Encoding *, const char *,
                         const char *);
  char pad0a8[0x260];
  Pool tempPool;
} Parser;

extern const char *poolStoreString(Pool *, const Encoding *, const char *,
                                   const char *);
extern void poolClear(Pool *);
extern void reportDefault(void *, const Encoding *, const char *, const char *);


__declspec(dllexport) void normalizeLines(char *s)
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

int reportProcessingInstruction(void *parserObject, const Encoding *encoding,
                                  const char *start, const char *end)
{
   Parser *parser = parserObject;
   const char *target;
   const char *data;
   const char *tem;

   if (!parser->processingInstructionHandler) {
      if (parser->defaultHandler)
         reportDefault(parser, encoding, start, end);
      return 1;
   }

   start += encoding->minBytesPerChar * 2;
   tem = start + encoding->nameLength(encoding, start);
   target = poolStoreString(&parser->tempPool, encoding, start, tem);
   if (!target)
      return 0;
   parser->tempPool.start = parser->tempPool.ptr;
   data = poolStoreString(&parser->tempPool, encoding,
       encoding->skipS(encoding, tem), end - encoding->minBytesPerChar * 2);
   if (!data)
      return 0;
   normalizeLines(data);
   parser->processingInstructionHandler(parser->handlerArg, target, data);
   poolClear(&parser->tempPool);
   return 1;
}
