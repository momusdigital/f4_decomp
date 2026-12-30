// src: expat 2.1.0 stock source (xmlparse.c, XML_GetCurrentLineNumber)
typedef unsigned long XML_Size;
typedef struct XML_ParserStruct *XML_Parser;
typedef struct ENCODING ENCODING;
typedef struct
{
   XML_Size lineNumber;
   XML_Size columnNumber;
} POSITION;

struct ENCODING
{
   unsigned char pad[0x68];
   void (*updatePosition)(ENCODING *enc, const char *ptr, const char *end,
       POSITION *pos);
};

struct XML_ParserStruct
{
   unsigned char pad0[0x120];
   ENCODING *m_encoding;
   unsigned char pad1[0x100];
   const char *m_eventPtr;
   unsigned char pad2[8];
   const char *m_positionPtr;
   unsigned char pad3[0xc0];
   POSITION m_position;
};

XML_Size XML_GetCurrentLineNumber(XML_Parser parser)
{
   if (parser->m_eventPtr && parser->m_eventPtr >= parser->m_positionPtr)
   {
      parser->m_encoding->updatePosition(parser->m_encoding,
          parser->m_positionPtr, parser->m_eventPtr, &parser->m_position);
      parser->m_positionPtr = parser->m_eventPtr;
   }
   return parser->m_position.lineNumber + 1;
}
