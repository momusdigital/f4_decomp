// src: expat 2.1.0 stock source (xmlparse.c, handleUnknownEncoding)
#include <stddef.h>

typedef char XML_Char;
typedef int XML_Error;
typedef unsigned char XML_Bool;
typedef struct XML_ParserStruct *XML_Parser;
typedef struct ENCODING ENCODING;

typedef struct
{
   int map[256];
   void *data;
   int (*convert)(void *data, const char *s);
   void (*release)(void *data);
} XML_Encoding;

struct XML_ParserStruct
{
   unsigned char pad0[0x18];
   void *(*m_malloc)(unsigned __int64 size);
   unsigned char pad1[0xf8 - 0x20];
   int (*m_unknownEncodingHandler)(void *data, const XML_Char *name,
       XML_Encoding *info);
   unsigned char pad2[0x120 - 0x100];
   ENCODING *m_encoding;
   unsigned char pad3[0x1d0 - 0x128];
   XML_Bool m_ns;
   unsigned char pad4[0x1d8 - 0x1d1];
   void *m_unknownEncodingMem;
   void *m_unknownEncodingData;
   void *m_unknownEncodingHandlerData;
   void *m_unknownEncodingRelease;
};

int XmlSizeOfUnknownEncoding(void);
ENCODING *XmlInitUnknownEncoding(void *mem, const int *map,
    int (*convert)(void *data, const char *s), void *data);
ENCODING *XmlInitUnknownEncodingNS(void *mem, const int *map,
    int (*convert)(void *data, const char *s), void *data);

XML_Error handleUnknownEncoding(XML_Parser parser,
    const XML_Char *encodingName)
{
   if (parser->m_unknownEncodingHandler)
   {
      XML_Encoding info;
      int i;
      for (i = 0; i < 256; i++)
         info.map[i] = -1;
      info.convert = NULL;
      info.data = NULL;
      info.release = NULL;
      if (parser->m_unknownEncodingHandler(
             parser->m_unknownEncodingHandlerData, encodingName, &info))
      {
         ENCODING *enc;
         parser->m_unknownEncodingMem = parser->m_malloc(XmlSizeOfUnknownEncoding());
         if (!parser->m_unknownEncodingMem)
         {
            if (info.release)
               info.release(info.data);
            return 1;
         }
         enc = (parser->m_ns ? XmlInitUnknownEncodingNS : XmlInitUnknownEncoding)
             (parser->m_unknownEncodingMem, info.map, info.convert,
              info.data);
         if (enc)
         {
            parser->m_unknownEncodingData = info.data;
            parser->m_unknownEncodingRelease = info.release;
            parser->m_encoding = enc;
            return 0;
         }
      }
      if (info.release != NULL)
         info.release(info.data);
   }
   return 0x12;
}
