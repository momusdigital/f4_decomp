// Functions of Scaleform/kernel/SF_UTF8Util in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include <new>
#include <cstdint>
#include <windows.h>
#include <stdint.h>
#include <Windows.h>

// @f4 0x14211cf90  Scaleform/kernel/SF_UTF8Util.cpp:128
namespace ns_Scaleform_UTF8Util_DecodeNextChar_Advance0 {
namespace Scaleform {
namespace UTF8Util {

// Decodes one UTF-8 character from *putf8Buffer, advancing the pointer past it.
// Returns 0 at a NUL byte without advancing, 0xFFFD for an invalid or overlong
// sequence, and the code point otherwise.
// src: PC_PDB_2019 0x14211cf90
unsigned long DecodeNextChar_Advance0(char const** putf8Buffer)
{
    unsigned long uc;
    char c;

    c = **putf8Buffer;
    (*putf8Buffer)++;
    if (c == 0)
        return 0;  // End of buffer.

    if ((c & 0x80) == 0)
        return (unsigned long)c;  // Conventional 7-bit ASCII.

    // Multi-byte sequences.
    if ((c & 0xE0) == 0xC0)
    {
        // Two-byte sequence.
        uc = (c & 0x1F) << 6;
        c = **putf8Buffer;
        if (c == 0)
            return 0;  // End of buffer, do not advance.
        if ((c & 0xC0) != 0x80)
            return 0xFFFD;  // Standard continuation check.
        (*putf8Buffer)++;
        uc |= (c & 0x3F);
        if (uc < 0x80)
            return 0xFFFD;  // Overlong.
        return uc;
    }
    else if ((c & 0xF0) == 0xE0)
    {
        // Three-byte sequence.
        uc = (c & 0x0F) << 12;
        c = **putf8Buffer;
        if (c == 0)
            return 0;
        if ((c & 0xC0) != 0x80)
            return 0xFFFD;
        (*putf8Buffer)++;
        uc |= (c & 0x3F) << 6;
        c = **putf8Buffer;
        if (c == 0)
            return 0;
        if ((c & 0xC0) != 0x80)
            return 0xFFFD;
        (*putf8Buffer)++;
        uc |= (c & 0x3F);
        if (uc < 0x800)
            return 0xFFFD;  // Overlong.
        return uc;
    }
    else if ((c & 0xF8) == 0xF0)
    {
        // Four-byte sequence.
        uc = (c & 0x07) << 18;
        c = **putf8Buffer;
        if (c == 0)
            return 0;
        if ((c & 0xC0) != 0x80)
            return 0xFFFD;
        (*putf8Buffer)++;
        uc |= (c & 0x3F) << 12;
        c = **putf8Buffer;
        if (c == 0)
            return 0;
        if ((c & 0xC0) != 0x80)
            return 0xFFFD;
        (*putf8Buffer)++;
        uc |= (c & 0x3F) << 6;
        c = **putf8Buffer;
        if (c == 0)
            return 0;
        if ((c & 0xC0) != 0x80)
            return 0xFFFD;
        (*putf8Buffer)++;
        uc |= (c & 0x3F);
        if (uc < 0x010000)
            return 0xFFFD;  // Overlong.
        return uc;
    }
    else if ((c & 0xFC) == 0xF8)
    {
        // Five-byte sequence.
        uc = (c & 0x03) << 24;
        c = **putf8Buffer;
        if (c == 0)
            return 0;
        if ((c & 0xC0) != 0x80)
            return 0xFFFD;
        (*putf8Buffer)++;
        uc |= (c & 0x3F) << 18;
        c = **putf8Buffer;
        if (c == 0)
            return 0;
        if ((c & 0xC0) != 0x80)
            return 0xFFFD;
        (*putf8Buffer)++;
        uc |= (c & 0x3F) << 12;
        c = **putf8Buffer;
        if (c == 0)
            return 0;
        if ((c & 0xC0) != 0x80)
            return 0xFFFD;
        (*putf8Buffer)++;
        uc |= (c & 0x3F) << 6;
        c = **putf8Buffer;
        if (c == 0)
            return 0;
        if ((c & 0xC0) != 0x80)
            return 0xFFFD;
        (*putf8Buffer)++;
        uc |= (c & 0x3F);
        if (uc < 0x0200000)
            return 0xFFFD;  // Overlong.
        return uc;
    }
    else if ((c & 0xFE) == 0xFC)
    {
        // Six-byte sequence.
        uc = (c & 0x01) << 30;
        c = **putf8Buffer;
        if (c == 0)
            return 0;
        if ((c & 0xC0) != 0x80)
            return 0xFFFD;
        (*putf8Buffer)++;
        uc |= (c & 0x3F) << 24;
        c = **putf8Buffer;
        if (c == 0)
            return 0;
        if ((c & 0xC0) != 0x80)
            return 0xFFFD;
        (*putf8Buffer)++;
        uc |= (c & 0x3F) << 18;
        c = **putf8Buffer;
        if (c == 0)
            return 0;
        if ((c & 0xC0) != 0x80)
            return 0xFFFD;
        (*putf8Buffer)++;
        uc |= (c & 0x3F) << 12;
        c = **putf8Buffer;
        if (c == 0)
            return 0;
        if ((c & 0xC0) != 0x80)
            return 0xFFFD;
        (*putf8Buffer)++;
        uc |= (c & 0x3F) << 6;
        c = **putf8Buffer;
        if (c == 0)
            return 0;
        if ((c & 0xC0) != 0x80)
            return 0xFFFD;
        (*putf8Buffer)++;
        uc |= (c & 0x3F);
        if (uc < 0x04000000)
            return 0xFFFD;  // Overlong.
        return uc;
    }
    else
    {
        // Invalid.
        return 0xFFFD;
    }
}

}  // namespace UTF8Util
}  // namespace Scaleform
}   // namespace ns_Scaleform_UTF8Util_DecodeNextChar_Advance0

// @f4 0x14211d2f0  Scaleform/kernel/SF_UTF8Util.cpp:325
namespace ns_Scaleform_UTF8Util_DecodeString {
namespace Scaleform {
namespace UTF8Util {

// The unbounded path below decodes one character per iteration. The original
// unit let the compiler inline the decoder there, while the bounded path keeps
// a call to the shared helper; this local copy reproduces that inlining.
static unsigned long DecodeNextCharInline(char const** putf8Buffer)
{
    unsigned long uc;
    char c;

    c = **putf8Buffer;
    (*putf8Buffer)++;
    if (c == 0)
        return 0;  // End of buffer.

    if ((c & 0x80) == 0)
        return (unsigned long)c;  // Conventional 7-bit ASCII.

    // Multi-byte sequences.
    if ((c & 0xE0) == 0xC0)
    {
        // Two-byte sequence.
        uc = (c & 0x1F) << 6;
        c = **putf8Buffer;
        if (c == 0)
            return 0;  // End of buffer, do not advance.
        if ((c & 0xC0) != 0x80)
            return 0xFFFD;  // Standard continuation check.
        (*putf8Buffer)++;
        uc |= (c & 0x3F);
        if (uc < 0x80)
            return 0xFFFD;  // Overlong.
        return uc;
    }
    else if ((c & 0xF0) == 0xE0)
    {
        // Three-byte sequence.
        uc = (c & 0x0F) << 12;
        c = **putf8Buffer;
        if (c == 0)
            return 0;
        if ((c & 0xC0) != 0x80)
            return 0xFFFD;
        (*putf8Buffer)++;
        uc |= (c & 0x3F) << 6;
        c = **putf8Buffer;
        if (c == 0)
            return 0;
        if ((c & 0xC0) != 0x80)
            return 0xFFFD;
        (*putf8Buffer)++;
        uc |= (c & 0x3F);
        if (uc < 0x800)
            return 0xFFFD;  // Overlong.
        return uc;
    }
    else if ((c & 0xF8) == 0xF0)
    {
        // Four-byte sequence.
        uc = (c & 0x07) << 18;
        c = **putf8Buffer;
        if (c == 0)
            return 0;
        if ((c & 0xC0) != 0x80)
            return 0xFFFD;
        (*putf8Buffer)++;
        uc |= (c & 0x3F) << 12;
        c = **putf8Buffer;
        if (c == 0)
            return 0;
        if ((c & 0xC0) != 0x80)
            return 0xFFFD;
        (*putf8Buffer)++;
        uc |= (c & 0x3F) << 6;
        c = **putf8Buffer;
        if (c == 0)
            return 0;
        if ((c & 0xC0) != 0x80)
            return 0xFFFD;
        (*putf8Buffer)++;
        uc |= (c & 0x3F);
        if (uc < 0x010000)
            return 0xFFFD;  // Overlong.
        return uc;
    }
    else if ((c & 0xFC) == 0xF8)
    {
        // Five-byte sequence.
        uc = (c & 0x03) << 24;
        c = **putf8Buffer;
        if (c == 0)
            return 0;
        if ((c & 0xC0) != 0x80)
            return 0xFFFD;
        (*putf8Buffer)++;
        uc |= (c & 0x3F) << 18;
        c = **putf8Buffer;
        if (c == 0)
            return 0;
        if ((c & 0xC0) != 0x80)
            return 0xFFFD;
        (*putf8Buffer)++;
        uc |= (c & 0x3F) << 12;
        c = **putf8Buffer;
        if (c == 0)
            return 0;
        if ((c & 0xC0) != 0x80)
            return 0xFFFD;
        (*putf8Buffer)++;
        uc |= (c & 0x3F) << 6;
        c = **putf8Buffer;
        if (c == 0)
            return 0;
        if ((c & 0xC0) != 0x80)
            return 0xFFFD;
        (*putf8Buffer)++;
        uc |= (c & 0x3F);
        if (uc < 0x0200000)
            return 0xFFFD;  // Overlong.
        return uc;
    }
    else if ((c & 0xFE) == 0xFC)
    {
        // Six-byte sequence.
        uc = (c & 0x01) << 30;
        c = **putf8Buffer;
        if (c == 0)
            return 0;
        if ((c & 0xC0) != 0x80)
            return 0xFFFD;
        (*putf8Buffer)++;
        uc |= (c & 0x3F) << 24;
        c = **putf8Buffer;
        if (c == 0)
            return 0;
        if ((c & 0xC0) != 0x80)
            return 0xFFFD;
        (*putf8Buffer)++;
        uc |= (c & 0x3F) << 18;
        c = **putf8Buffer;
        if (c == 0)
            return 0;
        if ((c & 0xC0) != 0x80)
            return 0xFFFD;
        (*putf8Buffer)++;
        uc |= (c & 0x3F) << 12;
        c = **putf8Buffer;
        if (c == 0)
            return 0;
        if ((c & 0xC0) != 0x80)
            return 0xFFFD;
        (*putf8Buffer)++;
        uc |= (c & 0x3F) << 6;
        c = **putf8Buffer;
        if (c == 0)
            return 0;
        if ((c & 0xC0) != 0x80)
            return 0xFFFD;
        (*putf8Buffer)++;
        uc |= (c & 0x3F);
        if (uc < 0x04000000)
            return 0xFFFD;  // Overlong.
        return uc;
    }
    else
    {
        // Invalid.
        return 0xFFFD;
    }
}

unsigned long DecodeNextChar_Advance0(char const** putf8Buffer);

// Decodes a UTF-8 string into a wchar_t buffer. Characters above 0xFFFF are
// replaced with U+FFFD. Returns the number of characters written.
// src: PC_PDB_2019 0x14211d2f0
unsigned __int64 DecodeString(wchar_t* pbuff, char const* putf8str, __int64 bytesLen)
{
    wchar_t* pbegin = pbuff;

    if (bytesLen == -1)
    {
        while (1)
        {
            unsigned long ch = DecodeNextCharInline(&putf8str);
            if (ch == 0)
                break;
            else if (ch >= 0xFFFF)
                ch = 0xFFFD;
            *pbuff++ = wchar_t(ch);
        }
    }
    else
    {
        char const* p = putf8str;
        while ((p - putf8str) < bytesLen)
        {
            unsigned long ch = DecodeNextChar_Advance0(&p);
            if (ch >= 0xFFFF)
                ch = 0xFFFD;
            *pbuff++ = wchar_t(ch);
        }
    }

    *pbuff = 0;
    return pbuff - pbegin;
}

}  // namespace UTF8Util
}  // namespace Scaleform
}   // namespace ns_Scaleform_UTF8Util_DecodeString

// @f4 0x14211d690  Scaleform/kernel/SF_UTF8Util.cpp:232
namespace ns_Scaleform_UTF8Util_EncodeChar {
namespace Scaleform {
namespace UTF8Util {

void EncodeChar(char* pbuffer, intptr_t* pindex, unsigned long ucsCharacter);

// src: reasoned name (the UTF-8 helpers of the Scaleform GFx library, UTF8Util)
// appends the character as UTF-8 at *pindex and advances it; characters above 0x7FFFFFFF are skipped
void EncodeChar(char* pbuffer, intptr_t* pindex, unsigned long ucs_character)
{
    if (ucs_character <= 0x7F) {
        pbuffer[(*pindex)++] = (char)ucs_character;
    } else if (ucs_character <= 0x7FF) {
        pbuffer[(*pindex)++] = 0xC0 | (char)(ucs_character >> 6);
        pbuffer[(*pindex)++] = 0x80 | (char)((ucs_character >> 0) & 0x3F);
    } else if (ucs_character <= 0xFFFF) {
        pbuffer[(*pindex)++] = 0xE0 | (char)(ucs_character >> 12);
        pbuffer[(*pindex)++] = 0x80 | (char)((ucs_character >> 6) & 0x3F);
        pbuffer[(*pindex)++] = 0x80 | (char)((ucs_character >> 0) & 0x3F);
    } else if (ucs_character <= 0x1FFFFF) {
        pbuffer[(*pindex)++] = 0xF0 | (char)(ucs_character >> 18);
        pbuffer[(*pindex)++] = 0x80 | (char)((ucs_character >> 12) & 0x3F);
        pbuffer[(*pindex)++] = 0x80 | (char)((ucs_character >> 6) & 0x3F);
        pbuffer[(*pindex)++] = 0x80 | (char)((ucs_character >> 0) & 0x3F);
    } else if (ucs_character <= 0x3FFFFFF) {
        pbuffer[(*pindex)++] = 0xF8 | (char)(ucs_character >> 24);
        pbuffer[(*pindex)++] = 0x80 | (char)((ucs_character >> 18) & 0x3F);
        pbuffer[(*pindex)++] = 0x80 | (char)((ucs_character >> 12) & 0x3F);
        pbuffer[(*pindex)++] = 0x80 | (char)((ucs_character >> 6) & 0x3F);
        pbuffer[(*pindex)++] = 0x80 | (char)((ucs_character >> 0) & 0x3F);
    } else if (ucs_character <= 0x7FFFFFFF) {
        pbuffer[(*pindex)++] = 0xFC | (char)(ucs_character >> 30);
        pbuffer[(*pindex)++] = 0x80 | (char)((ucs_character >> 24) & 0x3F);
        pbuffer[(*pindex)++] = 0x80 | (char)((ucs_character >> 18) & 0x3F);
        pbuffer[(*pindex)++] = 0x80 | (char)((ucs_character >> 12) & 0x3F);
        pbuffer[(*pindex)++] = 0x80 | (char)((ucs_character >> 6) & 0x3F);
        pbuffer[(*pindex)++] = 0x80 | (char)((ucs_character >> 0) & 0x3F);
    }
}

}
}
}   // namespace ns_Scaleform_UTF8Util_EncodeChar

// @f4 0x14211d7a0  Scaleform/kernel/SF_UTF8Util.cpp:303
namespace ns_Scaleform_UTF8Util_EncodeString {
namespace Scaleform {
namespace UTF8Util {

void EncodeChar(char* pbuffer, intptr_t* pindex, uint32_t ucsCharacter)
{
    if (ucsCharacter <= 0x7F) {
        pbuffer[(*pindex)++] = (char)ucsCharacter;
    } else if (ucsCharacter <= 0x7FF) {
        pbuffer[(*pindex)++] = 0xC0 | (char)(ucsCharacter >> 6);
        pbuffer[(*pindex)++] = 0x80 | (char)((ucsCharacter >> 0) & 0x3F);
    } else if (ucsCharacter <= 0xFFFF) {
        pbuffer[(*pindex)++] = 0xE0 | (char)(ucsCharacter >> 12);
        pbuffer[(*pindex)++] = 0x80 | (char)((ucsCharacter >> 6) & 0x3F);
        pbuffer[(*pindex)++] = 0x80 | (char)((ucsCharacter >> 0) & 0x3F);
    } else if (ucsCharacter <= 0x1FFFFF) {
        pbuffer[(*pindex)++] = 0xF0 | (char)(ucsCharacter >> 18);
        pbuffer[(*pindex)++] = 0x80 | (char)((ucsCharacter >> 12) & 0x3F);
        pbuffer[(*pindex)++] = 0x80 | (char)((ucsCharacter >> 6) & 0x3F);
        pbuffer[(*pindex)++] = 0x80 | (char)((ucsCharacter >> 0) & 0x3F);
    } else if (ucsCharacter <= 0x3FFFFFF) {
        pbuffer[(*pindex)++] = 0xF8 | (char)(ucsCharacter >> 24);
        pbuffer[(*pindex)++] = 0x80 | (char)((ucsCharacter >> 18) & 0x3F);
        pbuffer[(*pindex)++] = 0x80 | (char)((ucsCharacter >> 12) & 0x3F);
        pbuffer[(*pindex)++] = 0x80 | (char)((ucsCharacter >> 6) & 0x3F);
        pbuffer[(*pindex)++] = 0x80 | (char)((ucsCharacter >> 0) & 0x3F);
    } else if (ucsCharacter <= 0x7FFFFFFF) {
        pbuffer[(*pindex)++] = 0xFC | (char)(ucsCharacter >> 30);
        pbuffer[(*pindex)++] = 0x80 | (char)((ucsCharacter >> 24) & 0x3F);
        pbuffer[(*pindex)++] = 0x80 | (char)((ucsCharacter >> 18) & 0x3F);
        pbuffer[(*pindex)++] = 0x80 | (char)((ucsCharacter >> 12) & 0x3F);
        pbuffer[(*pindex)++] = 0x80 | (char)((ucsCharacter >> 6) & 0x3F);
        pbuffer[(*pindex)++] = 0x80 | (char)((ucsCharacter >> 0) & 0x3F);
    }
}

void EncodeString(char* pbuff, const wchar_t* pchar, intptr_t length);

// src: Scaleform GFx SDK (Kernel/SF_UTF8Util.cpp)
// writes the wide string as UTF-8 and terminates it; a length of -1 means the string is null-terminated
void EncodeString(char* pbuff, const wchar_t* pchar, intptr_t length)
{
    intptr_t ofs = 0;
    if (length != -1) {
        for (int i = 0; i < length; i++) {
            EncodeChar(pbuff, &ofs, pchar[i]);
        }
    } else {
        for (int i = 0;; i++) {
            if (pchar[i] == 0)
                break;
            EncodeChar(pbuff, &ofs, pchar[i]);
        }
    }
    pbuff[ofs] = 0;
}

}
}
}   // namespace ns_Scaleform_UTF8Util_EncodeString

// @f4 0x14211d9b0  Scaleform/kernel/SF_UTF8Util.cpp:83
namespace ns_Scaleform_UTF8Util_GetByteIndex {
namespace Scaleform
{
    typedef unsigned long UInt32;
    typedef __int64 SPInt;

    namespace UTF8Util
    {
        // Decodes one character and advances past it, also past a terminating zero (returns 0 there). Malformed
        // sequences give 0xFFFD.
        inline UInt32 DecodeNextChar_Advance0(const char** putf8Buffer)
        {
            UInt32 uc;
            char c;

            c = **putf8Buffer;
            (*putf8Buffer)++;
            if (c == 0)
                return 0;

            if ((c & 0x80) == 0)
                return (UInt32)c;

            if ((c & 0xE0) == 0xC0)
            {
                uc = (c & 0x1F) << 6;
                c = **putf8Buffer;
                if (c == 0)
                    return 0;
                if ((c & 0xC0) != 0x80)
                    return 0x0FFFD;
                (*putf8Buffer)++;
                uc |= (c & 0x3F);
                if (uc < 0x80)
                    return 0x0FFFD;
                return uc;
            }
            else if ((c & 0xF0) == 0xE0)
            {
                uc = (c & 0x0F) << 12;
                c = **putf8Buffer;
                if (c == 0)
                    return 0;
                if ((c & 0xC0) != 0x80)
                    return 0x0FFFD;
                (*putf8Buffer)++;
                uc |= (c & 0x3F) << 6;
                c = **putf8Buffer;
                if (c == 0)
                    return 0;
                if ((c & 0xC0) != 0x80)
                    return 0x0FFFD;
                (*putf8Buffer)++;
                uc |= (c & 0x3F);
                if (uc < 0x800)
                    return 0x0FFFD;
                return uc;
            }
            else if ((c & 0xF8) == 0xF0)
            {
                uc = (c & 0x07) << 18;
                c = **putf8Buffer;
                if (c == 0)
                    return 0;
                if ((c & 0xC0) != 0x80)
                    return 0x0FFFD;
                (*putf8Buffer)++;
                uc |= (c & 0x3F) << 12;
                c = **putf8Buffer;
                if (c == 0)
                    return 0;
                if ((c & 0xC0) != 0x80)
                    return 0x0FFFD;
                (*putf8Buffer)++;
                uc |= (c & 0x3F) << 6;
                c = **putf8Buffer;
                if (c == 0)
                    return 0;
                if ((c & 0xC0) != 0x80)
                    return 0x0FFFD;
                (*putf8Buffer)++;
                uc |= (c & 0x3F);
                if (uc < 0x010000)
                    return 0x0FFFD;
                return uc;
            }
            else if ((c & 0xFC) == 0xF8)
            {
                uc = (c & 0x03) << 24;
                c = **putf8Buffer;
                if (c == 0)
                    return 0;
                if ((c & 0xC0) != 0x80)
                    return 0x0FFFD;
                (*putf8Buffer)++;
                uc |= (c & 0x3F) << 18;
                c = **putf8Buffer;
                if (c == 0)
                    return 0;
                if ((c & 0xC0) != 0x80)
                    return 0x0FFFD;
                (*putf8Buffer)++;
                uc |= (c & 0x3F) << 12;
                c = **putf8Buffer;
                if (c == 0)
                    return 0;
                if ((c & 0xC0) != 0x80)
                    return 0x0FFFD;
                (*putf8Buffer)++;
                uc |= (c & 0x3F) << 6;
                c = **putf8Buffer;
                if (c == 0)
                    return 0;
                if ((c & 0xC0) != 0x80)
                    return 0x0FFFD;
                (*putf8Buffer)++;
                uc |= (c & 0x3F);
                if (uc < 0x0200000)
                    return 0x0FFFD;
                return uc;
            }
            else if ((c & 0xFE) == 0xFC)
            {
                uc = (c & 0x01) << 30;
                c = **putf8Buffer;
                if (c == 0)
                    return 0;
                if ((c & 0xC0) != 0x80)
                    return 0x0FFFD;
                (*putf8Buffer)++;
                uc |= (c & 0x3F) << 24;
                c = **putf8Buffer;
                if (c == 0)
                    return 0;
                if ((c & 0xC0) != 0x80)
                    return 0x0FFFD;
                (*putf8Buffer)++;
                uc |= (c & 0x3F) << 18;
                c = **putf8Buffer;
                if (c == 0)
                    return 0;
                if ((c & 0xC0) != 0x80)
                    return 0x0FFFD;
                (*putf8Buffer)++;
                uc |= (c & 0x3F) << 12;
                c = **putf8Buffer;
                if (c == 0)
                    return 0;
                if ((c & 0xC0) != 0x80)
                    return 0x0FFFD;
                (*putf8Buffer)++;
                uc |= (c & 0x3F) << 6;
                c = **putf8Buffer;
                if (c == 0)
                    return 0;
                if ((c & 0xC0) != 0x80)
                    return 0x0FFFD;
                (*putf8Buffer)++;
                uc |= (c & 0x3F);
                if (uc < 0x04000000)
                    return 0x0FFFD;
                return uc;
            }
            else
            {
                return 0x0FFFD;
            }
        }

        SPInt GetByteIndex(SPInt index, const char* putf8str, SPInt length);
    }
}

// Byte offset of character `index` within length bytes (or the zero-terminated string when length is -1).
// src: PC_PDB_2019 0x14211d9b0
Scaleform::SPInt Scaleform::UTF8Util::GetByteIndex(SPInt index, const char* putf8str, SPInt length)
{
    const char* buf = putf8str;
    if (length != -1)
    {
        while ((buf - putf8str) < length && index > 0)
        {
            DecodeNextChar_Advance0(&buf);
            index--;
        }
        return buf - putf8str;
    }
    while (index > 0)
    {
        index--;
        UInt32 c = DecodeNextChar_Advance0(&buf);
        if (c == 0)
            return buf - putf8str;
    }
    return buf - putf8str;
}
}   // namespace ns_Scaleform_UTF8Util_GetByteIndex

// @f4 0x14211dba0  Scaleform/kernel/SF_UTF8Util.cpp:49
namespace ns_Scaleform_UTF8Util_GetCharAt {
// Scaleform UTF8Util: returns the Unicode character at a given index of a UTF-8 string.
// src: reasoned from the code; it is the UTF-8 helper shared by Scaleform GFx (UTF8Util::GetCharAt),
// with UTF8Util::DecodeNextChar_Advance0 (Scaleform_UTF8Util_DecodeNextChar_Advance0) as the decoder.

typedef unsigned int UInt32;
typedef __int64 SPInt;

// This isn't actually an invalid character; it's a valid char that looks like an inverted question mark.

// Decodes the next character and advances the pointer; stops at (and does not step past) a zero byte.
UInt32 Scaleform_UTF8Util_DecodeNextChar_Advance0(const char** putf8Buffer);

static inline UInt32 DecodeNextChar(const char** putf8Buffer)
{
    UInt32 uc;
    char c;

    c = **putf8Buffer;
    (*putf8Buffer)++;
    if (c == 0)
        return 0;  // End of buffer.

    if ((c & 0x80) == 0) return (UInt32)c;  // Conventional 7-bit ASCII.

    // Multi-byte sequences.
    if ((c & 0xE0) == 0xC0) {
        // Two-byte sequence.
        uc = (c & 0x1F) << 6;
        c = **putf8Buffer;
        if (c == 0) return 0;
        if ((c & 0xC0) != 0x80) return 0xFFFD;
        (*putf8Buffer)++;
        uc |= (c & 0x3F) << 0;
        if (uc < 0x80) return 0xFFFD;  // overlong
        return uc;
    } else if ((c & 0xF0) == 0xE0) {
        // Three-byte sequence.
        uc = (c & 0x0F) << 12;
        c = **putf8Buffer;
        if (c == 0) return 0;
        if ((c & 0xC0) != 0x80) return 0xFFFD;
        (*putf8Buffer)++;
        uc |= (c & 0x3F) << 6;
        c = **putf8Buffer;
        if (c == 0) return 0;
        if ((c & 0xC0) != 0x80) return 0xFFFD;
        (*putf8Buffer)++;
        uc |= (c & 0x3F) << 0;
        if (uc < 0x800) return 0xFFFD;  // overlong
        return uc;
    } else if ((c & 0xF8) == 0xF0) {
        // Four-byte sequence.
        uc = (c & 0x07) << 18;
        c = **putf8Buffer;
        if (c == 0) return 0;
        if ((c & 0xC0) != 0x80) return 0xFFFD;
        (*putf8Buffer)++;
        uc |= (c & 0x3F) << 12;
        c = **putf8Buffer;
        if (c == 0) return 0;
        if ((c & 0xC0) != 0x80) return 0xFFFD;
        (*putf8Buffer)++;
        uc |= (c & 0x3F) << 6;
        c = **putf8Buffer;
        if (c == 0) return 0;
        if ((c & 0xC0) != 0x80) return 0xFFFD;
        (*putf8Buffer)++;
        uc |= (c & 0x3F) << 0;
        if (uc < 0x010000) return 0xFFFD;  // overlong
        return uc;
    } else if ((c & 0xFC) == 0xF8) {
        // Five-byte sequence.
        uc = (c & 0x03) << 24;
        c = **putf8Buffer;
        if (c == 0) return 0;
        if ((c & 0xC0) != 0x80) return 0xFFFD;
        (*putf8Buffer)++;
        uc |= (c & 0x3F) << 18;
        c = **putf8Buffer;
        if (c == 0) return 0;
        if ((c & 0xC0) != 0x80) return 0xFFFD;
        (*putf8Buffer)++;
        uc |= (c & 0x3F) << 12;
        c = **putf8Buffer;
        if (c == 0) return 0;
        if ((c & 0xC0) != 0x80) return 0xFFFD;
        (*putf8Buffer)++;
        uc |= (c & 0x3F) << 6;
        c = **putf8Buffer;
        if (c == 0) return 0;
        if ((c & 0xC0) != 0x80) return 0xFFFD;
        (*putf8Buffer)++;
        uc |= (c & 0x3F) << 0;
        if (uc < 0x0200000) return 0xFFFD;  // overlong
        return uc;
    } else if ((c & 0xFE) == 0xFC) {
        // Six-byte sequence.
        uc = (c & 0x01) << 30;
        c = **putf8Buffer;
        if (c == 0) return 0;
        if ((c & 0xC0) != 0x80) return 0xFFFD;
        (*putf8Buffer)++;
        uc |= (c & 0x3F) << 24;
        c = **putf8Buffer;
        if (c == 0) return 0;
        if ((c & 0xC0) != 0x80) return 0xFFFD;
        (*putf8Buffer)++;
        uc |= (c & 0x3F) << 18;
        c = **putf8Buffer;
        if (c == 0) return 0;
        if ((c & 0xC0) != 0x80) return 0xFFFD;
        (*putf8Buffer)++;
        uc |= (c & 0x3F) << 12;
        c = **putf8Buffer;
        if (c == 0) return 0;
        if ((c & 0xC0) != 0x80) return 0xFFFD;
        (*putf8Buffer)++;
        uc |= (c & 0x3F) << 6;
        c = **putf8Buffer;
        if (c == 0) return 0;
        if ((c & 0xC0) != 0x80) return 0xFFFD;
        (*putf8Buffer)++;
        uc |= (c & 0x3F) << 0;
        if (uc < 0x04000000) return 0xFFFD;  // overlong
        return uc;
    } else {
        // Invalid.
        return 0xFFFD;
    }
}

UInt32 Scaleform_UTF8Util_GetCharAt(SPInt index, const char* putf8str, SPInt length)
{
    const char* buf = putf8str;
    UInt32 c = 0;

    if (length != -1) {
        const char* buf = putf8str;
        while (buf - putf8str < length) {
            c = DecodeNextChar(&buf);
            if (index == 0)
                return c;
            index--;
        }

        return c;
    }

    do {
        c = Scaleform_UTF8Util_DecodeNextChar_Advance0(&buf);
        index--;

        if (c == 0) {
            // We've hit the end of the string; don't go further.
            return c;
        }
    } while (index >= 0);

    return c;
}
}   // namespace ns_Scaleform_UTF8Util_GetCharAt

// @f4 0x14211dfb0  Scaleform/kernel/SF_UTF8Util.cpp:110
// Returns how many bytes a code point takes in UTF-8, using the original 1-6 byte form of the encoding;
// 0 for values above 0x7FFFFFFF.  src: reasoned name
int GetUtf8SequenceLength(unsigned int codePoint)
{
    if (codePoint <= 0x7F) {
        return 1;
    }
    if (codePoint <= 0x7FF) {
        return 2;
    }
    if (codePoint <= 0xFFFF) {
        return 3;
    }
    if (codePoint <= 0x1FFFFF) {
        return 4;
    }
    if (codePoint <= 0x3FFFFFF) {
        return 5;
    }
    return codePoint <= 0x7FFFFFFF ? 6 : 0;
}

// @f4 0x14211e010  Scaleform/kernel/SF_UTF8Util.cpp:285
// src: PC_PDB_2019 0x14211e010

static inline int GetEncodeCharSize(uint32_t c) {
    if (c <= 0x7Fu) return 1;
    if (c <= 0x7FFu) return 2;
    if (c <= 0xFFFFu) return 3;
    if (c <= 0x1FFFFFu) return 4;
    if (c <= 0x3FFFFFFu) return 5;
    if (c <= 0x7FFFFFFFu) return 6;
    return 0;
}

int64_t target(const uint16_t* pchar, int64_t length) {
    int64_t size = 0;
    if (length != -1) {
        for (int32_t i = 0; i < length; ++i) {
            size += GetEncodeCharSize(pchar[i]);
        }
        return size;
    }
    for (int64_t i = 0; pchar[i] != 0; ++i) {
        size += GetEncodeCharSize(pchar[i]);
    }
    return size;
}

// @f4 0x14211e120  Scaleform/kernel/SF_UTF8Util.cpp:26
namespace ns_Scaleform_UTF8Util_GetLength {
namespace Scaleform
{
    typedef unsigned long UInt32;
    typedef __int64 SPInt;

    namespace UTF8Util
    {
        // Decodes one character and advances past it, also past a terminating zero (returns 0 there). Malformed
        // sequences give 0xFFFD.
        inline UInt32 DecodeNextChar_Advance0(const char** putf8Buffer)
        {
            UInt32 uc;
            char c;

            c = **putf8Buffer;
            (*putf8Buffer)++;
            if (c == 0)
                return 0;

            if ((c & 0x80) == 0)
                return (UInt32)c;

            if ((c & 0xE0) == 0xC0)
            {
                uc = (c & 0x1F) << 6;
                c = **putf8Buffer;
                if (c == 0)
                    return 0;
                if ((c & 0xC0) != 0x80)
                    return 0x0FFFD;
                (*putf8Buffer)++;
                uc |= (c & 0x3F);
                if (uc < 0x80)
                    return 0x0FFFD;
                return uc;
            }
            else if ((c & 0xF0) == 0xE0)
            {
                uc = (c & 0x0F) << 12;
                c = **putf8Buffer;
                if (c == 0)
                    return 0;
                if ((c & 0xC0) != 0x80)
                    return 0x0FFFD;
                (*putf8Buffer)++;
                uc |= (c & 0x3F) << 6;
                c = **putf8Buffer;
                if (c == 0)
                    return 0;
                if ((c & 0xC0) != 0x80)
                    return 0x0FFFD;
                (*putf8Buffer)++;
                uc |= (c & 0x3F);
                if (uc < 0x800)
                    return 0x0FFFD;
                return uc;
            }
            else if ((c & 0xF8) == 0xF0)
            {
                uc = (c & 0x07) << 18;
                c = **putf8Buffer;
                if (c == 0)
                    return 0;
                if ((c & 0xC0) != 0x80)
                    return 0x0FFFD;
                (*putf8Buffer)++;
                uc |= (c & 0x3F) << 12;
                c = **putf8Buffer;
                if (c == 0)
                    return 0;
                if ((c & 0xC0) != 0x80)
                    return 0x0FFFD;
                (*putf8Buffer)++;
                uc |= (c & 0x3F) << 6;
                c = **putf8Buffer;
                if (c == 0)
                    return 0;
                if ((c & 0xC0) != 0x80)
                    return 0x0FFFD;
                (*putf8Buffer)++;
                uc |= (c & 0x3F);
                if (uc < 0x010000)
                    return 0x0FFFD;
                return uc;
            }
            else if ((c & 0xFC) == 0xF8)
            {
                uc = (c & 0x03) << 24;
                c = **putf8Buffer;
                if (c == 0)
                    return 0;
                if ((c & 0xC0) != 0x80)
                    return 0x0FFFD;
                (*putf8Buffer)++;
                uc |= (c & 0x3F) << 18;
                c = **putf8Buffer;
                if (c == 0)
                    return 0;
                if ((c & 0xC0) != 0x80)
                    return 0x0FFFD;
                (*putf8Buffer)++;
                uc |= (c & 0x3F) << 12;
                c = **putf8Buffer;
                if (c == 0)
                    return 0;
                if ((c & 0xC0) != 0x80)
                    return 0x0FFFD;
                (*putf8Buffer)++;
                uc |= (c & 0x3F) << 6;
                c = **putf8Buffer;
                if (c == 0)
                    return 0;
                if ((c & 0xC0) != 0x80)
                    return 0x0FFFD;
                (*putf8Buffer)++;
                uc |= (c & 0x3F);
                if (uc < 0x0200000)
                    return 0x0FFFD;
                return uc;
            }
            else if ((c & 0xFE) == 0xFC)
            {
                uc = (c & 0x01) << 30;
                c = **putf8Buffer;
                if (c == 0)
                    return 0;
                if ((c & 0xC0) != 0x80)
                    return 0x0FFFD;
                (*putf8Buffer)++;
                uc |= (c & 0x3F) << 24;
                c = **putf8Buffer;
                if (c == 0)
                    return 0;
                if ((c & 0xC0) != 0x80)
                    return 0x0FFFD;
                (*putf8Buffer)++;
                uc |= (c & 0x3F) << 18;
                c = **putf8Buffer;
                if (c == 0)
                    return 0;
                if ((c & 0xC0) != 0x80)
                    return 0x0FFFD;
                (*putf8Buffer)++;
                uc |= (c & 0x3F) << 12;
                c = **putf8Buffer;
                if (c == 0)
                    return 0;
                if ((c & 0xC0) != 0x80)
                    return 0x0FFFD;
                (*putf8Buffer)++;
                uc |= (c & 0x3F) << 6;
                c = **putf8Buffer;
                if (c == 0)
                    return 0;
                if ((c & 0xC0) != 0x80)
                    return 0x0FFFD;
                (*putf8Buffer)++;
                uc |= (c & 0x3F);
                if (uc < 0x04000000)
                    return 0x0FFFD;
                return uc;
            }
            else
            {
                return 0x0FFFD;
            }
        }

        SPInt GetLength(const char* buf, SPInt buflen);
    }
}

// Number of characters in buflen bytes (zeros included), or up to the terminating zero when buflen is -1.
// src: PC_PDB_2019 0x14211e120
Scaleform::SPInt Scaleform::UTF8Util::GetLength(const char* buf, SPInt buflen)
{
    const char* p = buf;
    SPInt length = 0;

    if (buflen != -1)
    {
        while (p - buf < buflen)
        {
            DecodeNextChar_Advance0(&p);
            length++;
        }
    }
    else
    {
        while (DecodeNextChar_Advance0(&p))
            length++;
    }

    return length;
}
}   // namespace ns_Scaleform_UTF8Util_GetLength
