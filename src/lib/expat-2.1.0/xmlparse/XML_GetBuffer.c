// src: expat 2.1.0 xmlparse.c (stock), XML_GetBuffer
#include <stddef.h>
#include <string.h>

#define XML_CONTEXT_BYTES 1024
#define INIT_BUFFER_SIZE 1024

#define XML_ERROR_NO_MEMORY 1
#define XML_ERROR_SUSPENDED 33
#define XML_ERROR_FINISHED 36

typedef enum {
  XML_INITIALIZED,
  XML_PARSING,
  XML_FINISHED,
  XML_SUSPENDED
} XML_Parsing;

typedef struct XML_ParserStruct {
  char pad00[0x10];
  char *buffer;
  void *(*malloc_fcn)(size_t);
  void *(*realloc_fcn)(void *, size_t);
  void (*free_fcn)(void *);
  char *bufferPtr;
  char *bufferEnd;
  char *bufferLim;
  char pad48[0x1d8];
  int errorCode;
  char pad224[4];
  void *eventPtr;
  void *eventEndPtr;
  void *positionPtr;
  char pad240[0x140];
  XML_Parsing ps_parsing;
} XML_ParserStruct;

typedef XML_ParserStruct *XML_Parser;

void *XML_GetBuffer(XML_Parser parser, int len)
{
  switch (parser->ps_parsing) {
  case XML_SUSPENDED:
    parser->errorCode = XML_ERROR_SUSPENDED;
    return NULL;
  case XML_FINISHED:
    parser->errorCode = XML_ERROR_FINISHED;
    return NULL;
  default: ;
  }

  if (len > parser->bufferLim - parser->bufferEnd) {
    int neededSize = len + (int)(parser->bufferEnd - parser->bufferPtr);
    int keep = (int)(parser->bufferPtr - parser->buffer);

    if (keep > XML_CONTEXT_BYTES)
      keep = XML_CONTEXT_BYTES;
    neededSize += keep;
    if (neededSize <= parser->bufferLim - parser->buffer) {
      if (keep < parser->bufferPtr - parser->buffer) {
        int offset = (int)(parser->bufferPtr - parser->buffer) - keep;
        memmove(parser->buffer, &parser->buffer[offset],
                parser->bufferEnd - parser->bufferPtr + keep);
        parser->bufferEnd -= offset;
        parser->bufferPtr -= offset;
      }
    }
    else {
      char *newBuf;
      int bufferSize = (int)(parser->bufferLim - parser->bufferPtr);
      if (bufferSize == 0)
        bufferSize = INIT_BUFFER_SIZE;
      do {
        bufferSize *= 2;
      } while (bufferSize < neededSize);
      newBuf = parser->malloc_fcn(bufferSize);
      if (newBuf == 0) {
        parser->errorCode = XML_ERROR_NO_MEMORY;
        return NULL;
      }
      parser->bufferLim = newBuf + bufferSize;
      if (parser->bufferPtr) {
        int keep = (int)(parser->bufferPtr - parser->buffer);
        if (keep > XML_CONTEXT_BYTES)
          keep = XML_CONTEXT_BYTES;
        memcpy(newBuf, &parser->bufferPtr[-keep],
               parser->bufferEnd - parser->bufferPtr + keep);
        parser->free_fcn(parser->buffer);
        parser->buffer = newBuf;
        parser->bufferEnd = parser->buffer + (parser->bufferEnd - parser->bufferPtr) + keep;
        parser->bufferPtr = parser->buffer + keep;
      }
      else {
        parser->bufferEnd = newBuf + (parser->bufferEnd - parser->bufferPtr);
        parser->bufferPtr = parser->buffer = newBuf;
      }
    }
    parser->eventPtr = parser->eventEndPtr = NULL;
    parser->positionPtr = NULL;
  }
  return parser->bufferEnd;
}
