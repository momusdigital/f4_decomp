// Functions of Scaleform/gfx/GFx_ASUtils in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x1421ae020  Scaleform/gfx/GFx_ASUtils.cpp:401
namespace ns_Scaleform_GFx_ASUtils_AS3_EncodeURI {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

extern unsigned int const unescaped_mask_URI[];

namespace Scaleform {

class String;

namespace GFx {
namespace ASUtils {
namespace AS3 {

class Formatter
{
    uint8_t unknown000[0x200];
    uint8_t * unknown200;
    Formatter * unknown208;
public:
    Formatter() : unknown200(unknown000 + 0x1FF), unknown208(this) {}
    void EscapeWithMask(char const * source, uint64_t length, String & output, unsigned int const * mask, bool encodeReserved);
};

void EncodeURI(char const * psrc, uint64_t length, String & escapedStr, bool useUtf8)
{
    Formatter f;
    f.EscapeWithMask(psrc, length, escapedStr, unescaped_mask_URI, useUtf8);
}

}
}
}

}
}   // namespace ns_Scaleform_GFx_ASUtils_AS3_EncodeURI

// @f4 0x1421ae090  Scaleform/gfx/GFx_ASUtils.cpp:408
namespace ns_Scaleform_GFx_ASUtils_AS3_EncodeURIComponent {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

extern unsigned int const unescaped_mask_URIComponent[];

namespace Scaleform {

class String;

namespace GFx {
namespace ASUtils {
namespace AS3 {

class Formatter
{
    uint8_t unknown000[0x200];
    uint8_t * unknown200;
    Formatter * unknown208;
public:
    Formatter() : unknown200(unknown000 + 0x1FF), unknown208(this) {}
    void EscapeWithMask(char const * source, uint64_t length, String & output, unsigned int const * mask, bool encodeReserved);
};

void EncodeURIComponent(char const * psrc, uint64_t length, String & escapedStr, bool useUtf8)
{
    Formatter f;
    f.EscapeWithMask(psrc, length, escapedStr, unescaped_mask_URIComponent, useUtf8);
}

}
}
}

}
}   // namespace ns_Scaleform_GFx_ASUtils_AS3_EncodeURIComponent

// @f4 0x1421ae100  Scaleform/gfx/GFx_ASUtils.cpp:394
namespace ns_Scaleform_GFx_ASUtils_AS3_EncodeVar {
// src: PC_PDB_2019 0x1421ae100

namespace Scaleform
{

class String;

namespace GFx
{
namespace ASUtils
{
namespace AS3
{

// Builds the escaped run in its own buffer before handing it over.
class Formatter
{
public:
    Formatter() : m_pEnd(m_buffer + sizeof(m_buffer) - 1), m_pBase(m_buffer) {}

    void EscapeWithMask(const char* psrc, unsigned __int64 length, Scaleform::String& escapedStr,
                        const unsigned int* mask, bool useUtf8);

    char m_buffer[0x200];  // 0x000: the escaped run is built here
    char* m_pEnd;          // 0x200: last byte of the buffer
    char* m_pBase;         // 0x208: first byte of the buffer
};

// The escape mask table the ASCII formatter uses.
extern const unsigned int unescaped_mask_VAR[];

void EncodeVar(const char* psrc, unsigned __int64 length, Scaleform::String& escapedStr, bool useUtf8)
{
    Formatter f;
    f.EscapeWithMask(psrc, length, escapedStr, unescaped_mask_VAR, useUtf8);
}

}  // namespace AS3
}  // namespace ASUtils
}  // namespace GFx
}  // namespace Scaleform
}   // namespace ns_Scaleform_GFx_ASUtils_AS3_EncodeVar

// @f4 0x1421ae170  Scaleform/gfx/GFx_ASUtils.cpp:387
namespace ns_Scaleform_GFx_ASUtils_AS3_Escape {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

extern unsigned int const unescaped_mask[];

namespace Scaleform {

class String;

namespace GFx {
namespace ASUtils {
namespace AS3 {

class Formatter
{
    uint8_t unknown000[0x200];
    uint8_t * unknown200;
    Formatter * unknown208;
public:
    Formatter() : unknown200(unknown000 + 0x1FF), unknown208(this) {}
    void EscapeWithMask(char const * source, uint64_t length, String & output, unsigned int const * mask, bool encodeReserved);
};

void Escape(char const * psrc, uint64_t length, String & escapedStr, bool useUtf8)
{
    Formatter f;
    f.EscapeWithMask(psrc, length, escapedStr, unescaped_mask, useUtf8);
}

}
}
}

}
}   // namespace ns_Scaleform_GFx_ASUtils_AS3_Escape

// @f4 0x1421ae200  Scaleform/gfx/GFx_ASUtils.cpp:415
namespace ns_Scaleform_GFx_ASUtils_AS3_EscapeWithMask {
// src: PC_PDB_2019 0x1421ae200
namespace Scaleform {
class String;
namespace GFx { namespace ASUtils { namespace AS3 {

class Formatter
{
public:
    Formatter() : pEnd(Buffer + sizeof(Buffer) - 1), pCur(Buffer) {}
    void EscapeWithMask(const char* psrc, unsigned __int64 length, String& escapedStr, const unsigned int* escapeMask, bool useUtf8);
    char Buffer[0x200];
    char* pEnd;
    char* pCur;
};

void EscapeWithMask(const char* psrc, unsigned __int64 length, String& escapedStr, const unsigned int* escapeMask, bool useUtf8)
{
    Formatter f;
    f.EscapeWithMask(psrc, length, escapedStr, escapeMask, useUtf8);
}

} } } }
}   // namespace ns_Scaleform_GFx_ASUtils_AS3_EscapeWithMask

// @f4 0x1421ae270  Scaleform/gfx/GFx_ASUtils.cpp:61
namespace ns_Scaleform_GFx_ASUtils_EscapeWithMask {
namespace Scaleform {
struct String {
    void* pData;
    void AppendString(const char* pstr, int64_t len);
};

namespace GFx {
namespace ASUtils {

// src: PC_PDB_2019 0x1421ae270
void EscapeWithMask(const char* psrc, uint64_t length, String* pescapedStr, const uint32_t* escapeMask)
{
    char buf[256];
    char* pbuf = buf;
    for (uint32_t i = 0; i < length; i++) {
        int c = (uint8_t)psrc[i];
        if (pbuf + 4 >= buf + sizeof(buf) - 1) {
            *pbuf = 0;
            pescapedStr->AppendString(buf, -1);
            pbuf = buf;
        }
        if (c < 128 && (escapeMask[c / 32] & (1u << (c % 32)))) {
            *pbuf++ = (char)c;
        } else {
            int hi = c / 16;
            int lo = c % 16;
            *pbuf++ = '%';
            *pbuf++ = (char)(hi + (hi <= 9 ? '0' : 'A' - 10));
            *pbuf++ = (char)(lo + (lo <= 9 ? '0' : 'A' - 10));
        }
    }
    *pbuf = 0;
    pescapedStr->AppendString(buf, -1);
}

}
}
}
}   // namespace ns_Scaleform_GFx_ASUtils_EscapeWithMask

// @f4 0x1421af3e0  Scaleform/gfx/GFx_ASUtils.cpp:422
namespace ns_Scaleform_GFx_ASUtils_AS3_Unescape {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace Scaleform {

class String;

namespace GFx {
namespace ASUtils {
namespace AS3 {

class Formatter
{
    uint8_t unknown000[0x200];
    uint8_t * unknown200;
    Formatter * unknown208;
public:
    Formatter() : unknown200(unknown000 + 0x1FF), unknown208(this) {}
    bool Unescape(char const * source, uint64_t length, String & output, bool decodeReserved);
};

bool Unescape(char const * psrc, uint64_t length, String & unescapedStr, bool useUtf8)
{
    Formatter f;
    return f.Unescape(psrc, length, unescapedStr, useUtf8);
}

}
}
}

}
}   // namespace ns_Scaleform_GFx_ASUtils_AS3_Unescape

// @f4 0x1421af440  Scaleform/gfx/GFx_ASUtils.cpp:95
namespace ns_Scaleform_GFx_ASUtils_Unescape {
// src: PC_PDB_2019 0x1421af440
namespace Scaleform {
class String { public: void AppendString(char const* text, __int64 length); };
namespace GFx {
namespace ASUtils {

void Unescape(char const* psrc, unsigned __int64 length, String* punescapedStr)
{
    char buf[255];
    char* write = buf;
    char const* end = psrc + length;

    while (psrc < end) {
        int current = (unsigned char)*psrc++;
        if (write + 1 >= buf + sizeof(buf)) {
            *write = 0;
            punescapedStr->AppendString(buf, -1);
            write = buf;
        }
        if (current == '%') {
            unsigned int high = (unsigned char)psrc[0];
            if (high >= 'a' && high <= 'z') high -= 0x20;
            unsigned int low = (unsigned char)psrc[1];
            if (low >= 'a' && low <= 'z') low -= 0x20;
            psrc += 2;
            int ecx = (int)high - '0';
            if (ecx > 9) { int s = (int)high; s -= 0x37; high = (unsigned int)s; } else high = (unsigned int)ecx;
            int edx = (int)low - '0';
            if (edx > 9) { int s = (int)low; s -= 0x37; low = (unsigned int)s; } else low = (unsigned int)edx;
            if ((int)high >= 0x10 || (int)low >= 0x10) continue;
            *write = (char)(((int)high << 4) + (int)low);
        } else {
            *write = (char)current;
        }
        ++write;
    }
    *write = 0;
    punescapedStr->AppendString(buf, -1);
}

} } }
}   // namespace ns_Scaleform_GFx_ASUtils_Unescape
