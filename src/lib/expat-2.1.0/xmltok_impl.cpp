// Functions of lib/expat-2.1.0/xmltok_impl in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x142440800
#pragma push_macro("XML_TOK_PI")
#pragma push_macro("XML_TOK_XML_DECL")
#define XML_TOK_PI 11
#define XML_TOK_XML_DECL 12

// src: expat xmltok_impl.c PREFIX(checkPiTarget)
int checkPiTarget(const char *ptr, const char *end, int *tokPtr)
{
    int upper = 0;
    *tokPtr = XML_TOK_PI;
    if (end - ptr != 3)
        return 1;
    switch (*ptr) {
    case 'x':
        break;
    case 'X':
        upper = 1;
        break;
    default:
        return 1;
    }
    ptr++;
    switch (*ptr) {
    case 'm':
        break;
    case 'M':
        upper = 1;
        break;
    default:
        return 1;
    }
    ptr++;
    switch (*ptr) {
    case 'l':
        break;
    case 'L':
        upper = 1;
        break;
    default:
        return 1;
    }
    if (upper)
        return 0;
    *tokPtr = XML_TOK_XML_DECL;
    return 1;
}
#pragma pop_macro("XML_TOK_PI")
#pragma pop_macro("XML_TOK_XML_DECL")

// @f4 0x142440c50
int normal_scanCdataSection(const char* rcx, const char* __restrict rdx, const char** r8)
{
    int ret_p2;
    {
      if ((rdx - rcx) < 0x6) {
          { ret_p2 = -1; goto exit_p2; }
      }
    }

    const char* start;
    start = rcx;
    for (int i = 0; 6 > i; ++i) {
        if (*start != ("CDATA[")[i]) {
            *r8 = start;
            { ret_p2 = 0; goto exit_p2; }
        } else {
          ++start;
        }
    }

    *r8 = start;
    ret_p2 = 8;
    exit_p2:
    return ret_p2;
}

// @f4 0x142441220
namespace ns_normal_scanCharRef {
// Character classes in the scanner's per-instance table.
enum : unsigned char {
    kDigitClass = 0x19,
    kSuffixClass = 0x12
};

// Continuation of the numeric scan after a leading 'x'.
int normal_scanHexCharRef(void* self, const char* p, const char* end, const char** out);

// Stand-in fields keep the class table at its in-game offset of 0x90.
struct Scanner {
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    uint64_t unk80, unk88;
    unsigned char classTable[256];
};

int normal_scanCharRef(void* self, const char* p, const char* end, const char** out) {
    const Scanner* scanner = static_cast<const Scanner*>(self);

    if (p == end)
        return -1;

    unsigned char c = static_cast<unsigned char>(*p);
    if (c == 'x')
        return normal_scanHexCharRef(self, p + 1, end, out);

    if (scanner->classTable[c] != kDigitClass) {
        *out = p;
        return 0;
    }

    ++p;
    while (p != end) {
        c = static_cast<unsigned char>(*p);
        unsigned char cls = scanner->classTable[c];
        if (cls == kSuffixClass) {
            const char*& cur = p;
            *out = cur + 1;
            return 10;
        }
        if (cls != kDigitClass) {
            *out = p;
            return 0;
        }
        ++p;
    }
    return -1;

    return -1;
}
}   // namespace ns_normal_scanCharRef

// @f4 0x1424433d0
namespace ns_normal_isPublicId {
// Byte types of the XML tokenizer's single-byte encodings.
enum {
    BT_NONXML, BT_MALFORM, BT_LT, BT_AMP, BT_RSQB, BT_LEAD2, BT_LEAD3, BT_LEAD4, BT_TRAIL,
    BT_CR, BT_LF, BT_GT, BT_QUOT, BT_APOS, BT_EQUALS, BT_QUEST, BT_EXCL, BT_SOL, BT_SEMI, BT_NUM,
    BT_LSQB, BT_S, BT_NMSTRT, BT_COLON, BT_HEX, BT_DIGIT, BT_NAME, BT_MINUS, BT_OTHER, BT_NONASCII,
    BT_PERCNT, BT_LPAR, BT_RPAR, BT_AST, BT_PLUS, BT_COMMA, BT_VERBAR
};

// The tokenizer's encoding record.
struct ENCODING {
    void* scanners[4];
    void* literalScanners[2];
    void* sameName;
    void* nameMatchesAscii;
    void* nameLength;
    void* skipS;
    void* getAtts;
    void* charRefNumber;
    void* predefinedEntityName;
    void* updatePosition;
    void* isPublicId;
    void* utf8Convert;
    void* utf16Convert;
    int minBytesPerChar;
    char isUtf8;
    char isUtf16;
};

// A single-byte encoding: the common encoding record followed by the byte type table.
struct normal_encoding {
    ENCODING enc;
    unsigned char type[256];
};

// Checks that a public identifier literal holds only allowed characters.  src: expat xmltok_impl.c (isPublicId)
int normal_isPublicId_2(const ENCODING* enc, const char* ptr, const char* end, const char** badPtr)
{
    ptr += 1;
    end -= 1;
    for (; ptr != end; ptr += 1) {
        switch (((const normal_encoding*)enc)->type[(unsigned char)*ptr]) {
        case BT_DIGIT:
        case BT_HEX:
        case BT_MINUS:
        case BT_APOS:
        case BT_LPAR:
        case BT_RPAR:
        case BT_PLUS:
        case BT_COMMA:
        case BT_SOL:
        case BT_EQUALS:
        case BT_QUEST:
        case BT_CR:
        case BT_LF:
        case BT_SEMI:
        case BT_EXCL:
        case BT_AST:
        case BT_PERCNT:
        case BT_NUM:
        case BT_COLON:
            break;
        case BT_S:
            if (*ptr == 0x09) {
                *badPtr = ptr;
                return 0;
            }
            break;
        case BT_NAME:
        case BT_NMSTRT:
            if (!(*ptr & ~0x7f))
                break;
        default:
            switch (*ptr) {
            case 0x24:
            case 0x40:
                break;
            default:
                *badPtr = ptr;
                return 0;
            }
            break;
        }
    }
    return 1;
}
}   // namespace ns_normal_isPublicId

// @f4 0x142443720
// Decodes one of the five predefined XML entity names in [begin, end); 0 when it is not one of them.
int32_t normal_predefinedEntityName_2(void* parser, const char* begin, const char* end) {
    switch (end - begin) {
    case 2:
        if (begin[1] == 't') {
            switch (begin[0]) {
            case 'g':
                return '>';
            case 'l':
                return '<';
            }
        }
        break;
    case 3:
        if (begin[0] == 'a' && begin[1] == 'm' && begin[2] == 'p') {
            return '&';
        }
        break;
    case 4:
        switch (begin[0]) {
        case 'a':
            if (begin[1] == 'p' && begin[2] == 'o' && begin[3] == 's') {
                return '\'';
            }
            break;
        case 'q':
            if (begin[1] == 'u' && begin[2] == 'o' && begin[3] == 't') {
                return '"';
            }
            break;
        }
        break;
    }
    return 0;
}

// @f4 0x1424438c0
int normal_nameMatchesAscii_2(void* context, const uint8_t* first, const uint8_t* last, const uint8_t* source)
{
    while (*source != 0)
    {
        if (first == last)
            return false;
        if (*first != *source)
            return false;
        ++first;
        ++source;
    }
    return first == last;
}

// @f4 0x142443900
namespace ns_normal_nameLength {
enum
{
    BT_LEAD2 = 5, BT_LEAD3 = 6, BT_LEAD4 = 7,
    BT_NONASCII = 29, BT_NMSTRT = 22, BT_COLON = 23, BT_HEX = 24, BT_DIGIT = 25, BT_NAME = 26, BT_MINUS = 27
};

struct ENCODING
{
    char pad[0x90];
    unsigned char type[256];
};

// expat nameLength (little-endian UTF-8 flavour)
int normal_nameLength_2(const ENCODING* enc, const char* ptr)
{
    const char* start = ptr;
    for (;;)
    {
        switch (enc->type[(unsigned char)*ptr])
        {
        case BT_LEAD2:
            ptr += 2;
            break;
        case BT_LEAD3:
            ptr += 3;
            break;
        case BT_LEAD4:
            ptr += 4;
            break;
        case BT_NONASCII:
        case BT_NMSTRT:
        case BT_COLON:
        case BT_HEX:
        case BT_DIGIT:
        case BT_NAME:
        case BT_MINUS:
            ++ptr;
            break;
        default:
            return (int)(ptr - start);
        }
    }
}
}   // namespace ns_normal_nameLength

// @f4 0x1424439a0
// Table held at byte offset 0x90 of the scanner state. The byte at the input
// position selects a classification entry; values 9, 10 and 0x15 are skippable.
struct ScannerState {
    unsigned char unused[0x90];
    unsigned char classification[256];
};

// Advances past every input byte whose classification is a skip code.
// No PDB name is available for this address.
const char* normal_skipS_2(const ScannerState* state, const char* input)
{
    for (;;) {
        unsigned char v = state->classification[(unsigned char)*input];
        if (v < 9) return input;
        if (v > 10) {
            if (v != 0x15) return input;
            ++input;
        } else {
            ++input;
        }
    }
}

// @f4 0x1424439d0
namespace ns_normal_updatePosition {
// normal_updatePosition  // src: expat 2.1.0 xmltok.cpp, expat_2.1.0 version string in the executable ("expat_2.1.0" version string in the executable)


extern "C" {

typedef char XML_Char;
typedef char XML_LChar;

typedef long XML_Index;
typedef unsigned long XML_Size;


}

extern "C" {

typedef struct position {

  XML_Size lineNumber;
  XML_Size columnNumber;
} POSITION;

typedef struct {
  const char *name;
  const char *valuePtr;
  const char *valueEnd;
  char normalized;
} ATTRIBUTE;

struct encoding;
typedef struct encoding ENCODING;

typedef int ( *SCANNER)(const ENCODING *,
                               const char *,
                               const char *,
                               const char **);

struct encoding {
  SCANNER scanners[4];
  SCANNER literalScanners[2];
  int ( *sameName)(const ENCODING *,
                          const char *,
                          const char *);
  int ( *nameMatchesAscii)(const ENCODING *,
                                  const char *,
                                  const char *,
                                  const char *);
  int ( *nameLength)(const ENCODING *, const char *);
  const char *( *skipS)(const ENCODING *, const char *);
  int ( *getAtts)(const ENCODING *enc,
                         const char *ptr,
                         int attsMax,
                         ATTRIBUTE *atts);
  int ( *charRefNumber)(const ENCODING *enc, const char *ptr);
  int ( *predefinedEntityName)(const ENCODING *,
                                      const char *,
                                      const char *);
  void ( *updatePosition)(const ENCODING *,
                                 const char *ptr,
                                 const char *end,
                                 POSITION *);
  int ( *isPublicId)(const ENCODING *enc,
                            const char *ptr,
                            const char *end,
                            const char **badPtr);
  void ( *utf8Convert)(const ENCODING *enc,
                              const char **fromP,
                              const char *fromLim,
                              char **toP,
                              const char *toLim);
  void ( *utf16Convert)(const ENCODING *enc,
                               const char **fromP,
                               const char *fromLim,
                               unsigned short **toP,
                               const unsigned short *toLim);
  int minBytesPerChar;
  char isUtf8;
  char isUtf16;
};

typedef struct {
  ENCODING initEnc;
  const ENCODING **encPtr;
} INIT_ENCODING;

int XmlParseXmlDecl(int isGeneralTextEntity,
                    const ENCODING *enc,
                    const char *ptr,
                    const char *end,
                    const char **badPtr,
                    const char **versionPtr,
                    const char **versionEndPtr,
                    const char **encodingNamePtr,
                    const ENCODING **namedEncodingPtr,
                    int *standalonePtr);

int XmlInitEncoding(INIT_ENCODING *, const ENCODING **, const char *name);
const ENCODING *XmlGetUtf8InternalEncoding(void);
const ENCODING *XmlGetUtf16InternalEncoding(void);
int  XmlUtf8Encode(int charNumber, char *buf);
int  XmlUtf16Encode(int charNumber, unsigned short *buf);
int XmlSizeOfUnknownEncoding(void);


typedef int (__cdecl *CONVERTER) (void *userData, const char *p);

ENCODING *
XmlInitUnknownEncoding(void *mem,
                       int *table,
                       CONVERTER convert,
                       void *userData);

int XmlParseXmlDeclNS(int isGeneralTextEntity,
                      const ENCODING *enc,
                      const char *ptr,
                      const char *end,
                      const char **badPtr,
                      const char **versionPtr,
                      const char **versionEndPtr,
                      const char **encodingNamePtr,
                      const ENCODING **namedEncodingPtr,
                      int *standalonePtr);

int XmlInitEncodingNS(INIT_ENCODING *, const ENCODING **, const char *name);
const ENCODING *XmlGetUtf8InternalEncodingNS(void);
const ENCODING *XmlGetUtf16InternalEncodingNS(void);
ENCODING *
XmlInitUnknownEncodingNS(void *mem,
                         int *table,
                         CONVERTER convert,
                         void *userData);

}

 const unsigned namingBitmap[] = {
0x00000000, 0x00000000, 0x00000000, 0x00000000,
0x00000000, 0x00000000, 0x00000000, 0x00000000,
0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF,
0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF,
0x00000000, 0x04000000, 0x87FFFFFE, 0x07FFFFFE,
0x00000000, 0x00000000, 0xFF7FFFFF, 0xFF7FFFFF,
0xFFFFFFFF, 0x7FF3FFFF, 0xFFFFFDFE, 0x7FFFFFFF,
0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFE00F, 0xFC31FFFF,
0x00FFFFFF, 0x00000000, 0xFFFF0000, 0xFFFFFFFF,
0xFFFFFFFF, 0xF80001FF, 0x00000003, 0x00000000,
0x00000000, 0x00000000, 0x00000000, 0x00000000,
0xFFFFD740, 0xFFFFFFFB, 0x547F7FFF, 0x000FFFFD,
0xFFFFDFFE, 0xFFFFFFFF, 0xDFFEFFFF, 0xFFFFFFFF,
0xFFFF0003, 0xFFFFFFFF, 0xFFFF199F, 0x033FCFFF,
0x00000000, 0xFFFE0000, 0x027FFFFF, 0xFFFFFFFE,
0x0000007F, 0x00000000, 0xFFFF0000, 0x000707FF,
0x00000000, 0x07FFFFFE, 0x000007FE, 0xFFFE0000,
0xFFFFFFFF, 0x7CFFFFFF, 0x002F7FFF, 0x00000060,
0xFFFFFFE0, 0x23FFFFFF, 0xFF000000, 0x00000003,
0xFFF99FE0, 0x03C5FDFF, 0xB0000000, 0x00030003,
0xFFF987E0, 0x036DFDFF, 0x5E000000, 0x001C0000,
0xFFFBAFE0, 0x23EDFDFF, 0x00000000, 0x00000001,
0xFFF99FE0, 0x23CDFDFF, 0xB0000000, 0x00000003,
0xD63DC7E0, 0x03BFC718, 0x00000000, 0x00000000,
0xFFFDDFE0, 0x03EFFDFF, 0x00000000, 0x00000003,
0xFFFDDFE0, 0x03EFFDFF, 0x40000000, 0x00000003,
0xFFFDDFE0, 0x03FFFDFF, 0x00000000, 0x00000003,
0x00000000, 0x00000000, 0x00000000, 0x00000000,
0xFFFFFFFE, 0x000D7FFF, 0x0000003F, 0x00000000,
0xFEF02596, 0x200D6CAE, 0x0000001F, 0x00000000,
0x00000000, 0x00000000, 0xFFFFFEFF, 0x000003FF,
0x00000000, 0x00000000, 0x00000000, 0x00000000,
0x00000000, 0x00000000, 0x00000000, 0x00000000,
0x00000000, 0xFFFFFFFF, 0xFFFF003F, 0x007FFFFF,
0x0007DAED, 0x50000000, 0x82315001, 0x002C62AB,
0x40000000, 0xF580C900, 0x00000007, 0x02010800,
0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF,
0x0FFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0x03FFFFFF,
0x3F3FFFFF, 0xFFFFFFFF, 0xAAFF3F3F, 0x3FFFFFFF,
0xFFFFFFFF, 0x5FDFFFFF, 0x0FCF1FDC, 0x1FDC1FFF,
0x00000000, 0x00004C40, 0x00000000, 0x00000000,
0x00000007, 0x00000000, 0x00000000, 0x00000000,
0x00000080, 0x000003FE, 0xFFFFFFFE, 0xFFFFFFFF,
0x001FFFFF, 0xFFFFFFFE, 0xFFFFFFFF, 0x07FFFFFF,
0xFFFFFFE0, 0x00001FFF, 0x00000000, 0x00000000,
0x00000000, 0x00000000, 0x00000000, 0x00000000,
0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF,
0xFFFFFFFF, 0x0000003F, 0x00000000, 0x00000000,
0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF,
0xFFFFFFFF, 0x0000000F, 0x00000000, 0x00000000,
0x00000000, 0x07FF6000, 0x87FFFFFE, 0x07FFFFFE,
0x00000000, 0x00800000, 0xFF7FFFFF, 0xFF7FFFFF,
0x00FFFFFF, 0x00000000, 0xFFFF0000, 0xFFFFFFFF,
0xFFFFFFFF, 0xF80001FF, 0x00030003, 0x00000000,
0xFFFFFFFF, 0xFFFFFFFF, 0x0000003F, 0x00000003,
0xFFFFD7C0, 0xFFFFFFFB, 0x547F7FFF, 0x000FFFFD,
0xFFFFDFFE, 0xFFFFFFFF, 0xDFFEFFFF, 0xFFFFFFFF,
0xFFFF007B, 0xFFFFFFFF, 0xFFFF199F, 0x033FCFFF,
0x00000000, 0xFFFE0000, 0x027FFFFF, 0xFFFFFFFE,
0xFFFE007F, 0xBBFFFFFB, 0xFFFF0016, 0x000707FF,
0x00000000, 0x07FFFFFE, 0x0007FFFF, 0xFFFF03FF,
0xFFFFFFFF, 0x7CFFFFFF, 0xFFEF7FFF, 0x03FF3DFF,
0xFFFFFFEE, 0xF3FFFFFF, 0xFF1E3FFF, 0x0000FFCF,
0xFFF99FEE, 0xD3C5FDFF, 0xB080399F, 0x0003FFCF,
0xFFF987E4, 0xD36DFDFF, 0x5E003987, 0x001FFFC0,
0xFFFBAFEE, 0xF3EDFDFF, 0x00003BBF, 0x0000FFC1,
0xFFF99FEE, 0xF3CDFDFF, 0xB0C0398F, 0x0000FFC3,
0xD63DC7EC, 0xC3BFC718, 0x00803DC7, 0x0000FF80,
0xFFFDDFEE, 0xC3EFFDFF, 0x00603DDF, 0x0000FFC3,
0xFFFDDFEC, 0xC3EFFDFF, 0x40603DDF, 0x0000FFC3,
0xFFFDDFEC, 0xC3FFFDFF, 0x00803DCF, 0x0000FFC3,
0x00000000, 0x00000000, 0x00000000, 0x00000000,
0xFFFFFFFE, 0x07FF7FFF, 0x03FF7FFF, 0x00000000,
0xFEF02596, 0x3BFF6CAE, 0x03FF3F5F, 0x00000000,
0x03000000, 0xC2A003FF, 0xFFFFFEFF, 0xFFFE03FF,
0xFEBF0FDF, 0x02FE3FFF, 0x00000000, 0x00000000,
0x00000000, 0x00000000, 0x00000000, 0x00000000,
0x00000000, 0x00000000, 0x1FFF0000, 0x00000002,
0x000000A0, 0x003EFFFE, 0xFFFFFFFE, 0xFFFFFFFF,
0x661FFFFF, 0xFFFFFFFE, 0xFFFFFFFF, 0x77FFFFFF,
};

 const unsigned char nmstrtPages[] = {
0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0x00,
0x00, 0x09, 0x0A, 0x0B, 0x0C, 0x0D, 0x0E, 0x0F,
0x10, 0x11, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x12, 0x13,
0x00, 0x14, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
0x15, 0x16, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x01,
0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01,
0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01,
0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01,
0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01,
0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01,
0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01,
0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01,
0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01,
0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01,
0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x17,
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
0x00, 0x00, 0x00, 0x00, 0x01, 0x01, 0x01, 0x01,
0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01,
0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01,
0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01,
0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01,
0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x18,
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
};

 const unsigned char namePages[] = {
0x19, 0x03, 0x1A, 0x1B, 0x1C, 0x1D, 0x1E, 0x00,
0x00, 0x1F, 0x20, 0x21, 0x22, 0x23, 0x24, 0x25,
0x10, 0x11, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x12, 0x13,
0x26, 0x14, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
0x27, 0x16, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x01,
0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01,
0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01,
0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01,
0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01,
0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01,
0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01,
0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01,
0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01,
0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01,
0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x17,
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
0x00, 0x00, 0x00, 0x00, 0x01, 0x01, 0x01, 0x01,
0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01,
0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01,
0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01,
0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01,
0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x18,
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
};

int isNever(const ENCODING *enc, const char *p);

int utf8_isName2(const ENCODING *enc, const char *p);

int utf8_isName3(const ENCODING *enc, const char *p);

int utf8_isNmstrt2(const ENCODING *enc, const char *p);

int utf8_isNmstrt3(const ENCODING *enc, const char *p);

int utf8_isInvalid2(const ENCODING *enc, const char *p);

int utf8_isInvalid3(const ENCODING *enc, const char *p);

int utf8_isInvalid4(const ENCODING *enc, const char *p);

struct normal_encoding {
  ENCODING enc;
  unsigned char type[256];

  int ( *isName2)(const ENCODING *, const char *);
  int ( *isName3)(const ENCODING *, const char *);
  int ( *isName4)(const ENCODING *, const char *);
  int ( *isNmstrt2)(const ENCODING *, const char *);
  int ( *isNmstrt3)(const ENCODING *, const char *);
  int ( *isNmstrt4)(const ENCODING *, const char *);
  int ( *isInvalid2)(const ENCODING *, const char *);
  int ( *isInvalid3)(const ENCODING *, const char *);
  int ( *isInvalid4)(const ENCODING *, const char *);
};

 int  checkCharRefNumber(int);

enum {
  BT_NONXML,
  BT_MALFORM,
  BT_LT,
  BT_AMP,
  BT_RSQB,
  BT_LEAD2,
  BT_LEAD3,
  BT_LEAD4,
  BT_TRAIL,
  BT_CR,
  BT_LF,
  BT_GT,
  BT_QUOT,
  BT_APOS,
  BT_EQUALS,
  BT_QUEST,
  BT_EXCL,
  BT_SOL,
  BT_SEMI,
  BT_NUM,
  BT_LSQB,
  BT_S,
  BT_NMSTRT,
  BT_COLON,
  BT_HEX,
  BT_DIGIT,
  BT_NAME,
  BT_MINUS,
  BT_OTHER,
  BT_NONASCII,
  BT_PERCNT,
  BT_LPAR,
  BT_RPAR,
  BT_AST,
  BT_PLUS,
  BT_COMMA,
  BT_VERBAR
};

int normal_scanComment(const ENCODING *enc, const char *ptr, const char *end, const char **nextTokPtr);

int normal_scanDecl(const ENCODING *enc, const char *ptr, const char *end, const char **nextTokPtr);

int normal_checkPiTarget(const ENCODING *enc, const char *ptr, const char *end, int *tokPtr);

int normal_scanPi(const ENCODING *enc, const char *ptr, const char *end, const char **nextTokPtr);

int normal_scanCdataSection(const ENCODING *enc, const char *ptr, const char *end, const char **nextTokPtr);

int normal_cdataSectionTok(const ENCODING *enc, const char *ptr, const char *end, const char **nextTokPtr);

int normal_scanEndTag(const ENCODING *enc, const char *ptr, const char *end, const char **nextTokPtr);

int normal_scanHexCharRef(const ENCODING *enc, const char *ptr, const char *end, const char **nextTokPtr);

int normal_scanCharRef(const ENCODING *enc, const char *ptr, const char *end, const char **nextTokPtr);

int normal_scanRef(const ENCODING *enc, const char *ptr, const char *end, const char **nextTokPtr);

int normal_scanAtts(const ENCODING *enc, const char *ptr, const char *end, const char **nextTokPtr);

int normal_scanLt(const ENCODING *enc, const char *ptr, const char *end, const char **nextTokPtr);

int normal_contentTok(const ENCODING *enc, const char *ptr, const char *end, const char **nextTokPtr);

int normal_scanPercent(const ENCODING *enc, const char *ptr, const char *end, const char **nextTokPtr);

int normal_scanPoundName(const ENCODING *enc, const char *ptr, const char *end, const char **nextTokPtr);

int normal_scanLit(int open, const ENCODING *enc, const char *ptr, const char *end, const char **nextTokPtr);

int normal_prologTok(const ENCODING *enc, const char *ptr, const char *end, const char **nextTokPtr);

int normal_attributeValueTok(const ENCODING *enc, const char *ptr, const char *end, const char **nextTokPtr);

int normal_entityValueTok(const ENCODING *enc, const char *ptr, const char *end, const char **nextTokPtr);

int normal_ignoreSectionTok(const ENCODING *enc, const char *ptr, const char *end, const char **nextTokPtr);

int normal_isPublicId(const ENCODING *enc, const char *ptr, const char *end, const char **badPtr);

int normal_getAtts(const ENCODING *enc, const char *ptr, int attsMax, ATTRIBUTE *atts);

int normal_charRefNumber(const ENCODING *enc, const char *ptr);

int normal_predefinedEntityName(const ENCODING *enc, const char *ptr, const char *end);

int normal_sameName(const ENCODING *enc, const char *ptr1, const char *ptr2);

int normal_nameMatchesAscii(const ENCODING *enc, const char *ptr1, const char *end1, const char *ptr2);

int normal_nameLength(const ENCODING *enc, const char *ptr);

const char * normal_skipS(const ENCODING *enc, const char *ptr);

// referenced game functions/data:

 void
normal_updatePosition(const ENCODING *enc,
                       const char *ptr,
                       const char *end,
                       POSITION *pos)
{
  while (ptr < end) {
    switch ((((struct normal_encoding *)(enc))->type[(unsigned char)*(ptr)])) {

    case BT_LEAD2: ptr += 2; break; case BT_LEAD3: ptr += 3; break; case BT_LEAD4: ptr += 4; break;

    case BT_LF:
      pos->columnNumber = (XML_Size)-1;
      pos->lineNumber++;
      ptr += 1;
      break;
    case BT_CR:
      pos->lineNumber++;
      ptr += 1;
      if (ptr != end && (((struct normal_encoding *)(enc))->type[(unsigned char)*(ptr)]) == BT_LF)
        ptr += 1;
      pos->columnNumber = (XML_Size)-1;
      break;
    default:
      ptr += 1;
      break;
    }
    pos->columnNumber++;
  }
}
}   // namespace ns_normal_updatePosition
