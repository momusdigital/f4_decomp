// src: expat 2.1.0 stock source (xmlparse.c, setElementTypePrefix)
typedef char XML_Char;
typedef struct XML_ParserStruct *XML_Parser;
typedef struct DTD DTD;
typedef struct PREFIX PREFIX;

typedef struct
{
   unsigned char pad[0x10];
   XML_Char *end;
   XML_Char *ptr;
   XML_Char *start;
} STRING_POOL;

struct DTD
{
   unsigned char pad0[0x78];
   void *prefixes;
   unsigned char pad1[0xa0 - 0x80];
   STRING_POOL pool;
};

struct XML_ParserStruct
{
   unsigned char pad[0x2a8];
   DTD *m_dtd;
};

struct PREFIX
{
   const XML_Char *name;
   void *binding;
};

typedef struct
{
   const XML_Char *name;
   PREFIX *prefix;
} ELEMENT_TYPE;

unsigned char poolGrow(STRING_POOL *pool);
void *lookup_2(XML_Parser parser, void *table, const XML_Char *name,
    int size);

int setElementTypePrefix(XML_Parser parser, ELEMENT_TYPE *elementType)
{
   DTD *const dtd = parser->m_dtd;
   const XML_Char *name;

   for (name = elementType->name; *name; name++)
   {
      if (*name == ':')
      {
         PREFIX *prefix;
         const XML_Char *s;

         for (s = elementType->name; s != name; s++)
         {
            if (dtd->pool.ptr == dtd->pool.end)
            {
               if (!poolGrow(&dtd->pool))
                  return 0;
            }
            *dtd->pool.ptr++ = *s;
         }

         if (dtd->pool.ptr == dtd->pool.end)
         {
            if (!poolGrow(&dtd->pool))
               return 0;
         }
         *dtd->pool.ptr++ = 0;

         prefix = lookup_2(parser, &dtd->prefixes,
             dtd->pool.start, sizeof(PREFIX));
         if (!prefix)
            return 0;
         if (prefix->name == dtd->pool.start)
            dtd->pool.start = dtd->pool.ptr;
         else
            dtd->pool.ptr = dtd->pool.start;
         elementType->prefix = prefix;
      }
   }
   return 1;
}
