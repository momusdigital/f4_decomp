// src: expat 2.1.0 stock source (xmlparse.c, doIgnoreSection)
#include <stddef.h>

typedef unsigned char XML_Bool;
typedef int XML_Error;
typedef struct XML_ParserStruct *XML_Parser;
typedef struct ENCODING ENCODING;

typedef struct
{
   const char *internalEventPtr;
   const char *internalEventEndPtr;
} INTERNAL_ENTITY;

struct ENCODING
{
   unsigned char pad[0x18];
   int (*ignoreSectionTok)(const ENCODING *enc, const char *ptr,
       const char *end, const char **nextTokPtr);
};

struct XML_ParserStruct
{
   unsigned char pad0[0xa0];
   void *defaultHandler;
   unsigned char pad1[0x120 - 0xa8];
   ENCODING *m_encoding;
   unsigned char pad2[0x228 - 0x128];
   const char *m_eventPtr;
   const char *m_eventEndPtr;
   unsigned char pad3[0x240 - 0x238];
   INTERNAL_ENTITY *openInternalEntities;
   unsigned char pad4[0x380 - 0x248];
   int ps_parsing;
};

void reportDefault(XML_Parser parser, const ENCODING *enc, const char *start,
    const char *end);

XML_Error doIgnoreSection(XML_Parser parser, const ENCODING *enc,
    const char **startPtr, const char *end, const char **nextPtr,
    XML_Bool haveMore)
{
   const char *next;
   int tok;
   const char *s = *startPtr;
   const char **eventPP;
   const char **eventEndPP;

   if (enc == parser->m_encoding)
   {
      eventPP = &parser->m_eventPtr;
      *eventPP = s;
      eventEndPP = &parser->m_eventEndPtr;
   }
   else
   {
      eventPP = &(parser->openInternalEntities->internalEventPtr);
      eventEndPP = &(parser->openInternalEntities->internalEventEndPtr);
   }
   *eventPP = s;
   *startPtr = NULL;
   tok = enc->ignoreSectionTok(enc, s, end, &next);
   *eventEndPP = next;
   switch (tok)
   {
   case 42:
      if (parser->defaultHandler)
         reportDefault(parser, enc, s, next);
      *startPtr = next;
      *nextPtr = next;
      if (parser->ps_parsing == 2)
         return 0x23;
      else
         return 0;
   case 0:
      *eventPP = next;
      return 4;
   case -2:
      if (haveMore)
      {
         *nextPtr = s;
         return 0;
      }
      return 6;
   case -1:
   case -4:
      if (haveMore)
      {
         *nextPtr = s;
         return 0;
      }
      return 2;
   default:
      *eventPP = next;
      return 0x17;
   }
}
