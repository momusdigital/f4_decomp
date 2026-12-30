// Functions of Scaleform/render/text/Text_WWHelper in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdlib.h>
#include <stdio.h>
#include <wchar.h>
#include <math.h>

// @f4 0x1422f6d90  Scaleform/render/text/Text_WWHelper.cpp:170
namespace ns_Scaleform_Render_Text_WordWrapHelper_FindCharWithFlags {
struct CharBreakEntry
{
    uint16_t Char;
    uint8_t Flags;
    uint8_t Pad;
};

extern CharBreakEntry Scaleform_Render_Text_WordWrapHelper_CharBreakInfoArray[0x71];

namespace Scaleform { namespace Render { namespace Text {

class WordWrapHelper
{
public:
    // src: PC_PDB_2019 0x1422f6d90
    static bool FindCharWithFlags(unsigned int wwMode, wchar_t c, unsigned int charBreakFlags);
};

bool WordWrapHelper::FindCharWithFlags(unsigned int wwMode, wchar_t c, unsigned int charBreakFlags)
{
    if (!(wwMode & 2))
        return false;
    long long l = 0;
    long long h = 0x70;
    while (l <= h)
    {
        long long mid = l + (h - l) / 2;
        wchar_t ch = Scaleform_Render_Text_WordWrapHelper_CharBreakInfoArray[mid].Char;
        if (c == ch)
            return (Scaleform_Render_Text_WordWrapHelper_CharBreakInfoArray[mid].Flags & charBreakFlags) != 0;
        if (c < ch)
            h = mid - 1;
        else
            l = mid + 1;
    }
    return false;
}

}}}
}   // namespace ns_Scaleform_Render_Text_WordWrapHelper_FindCharWithFlags

// @f4 0x1422f6e10  Scaleform/render/text/Text_WWHelper.h:105
namespace ns_Scaleform_Render_Text_WordWrapHelper_FindNextNonWhiteSpace {
// Finding the next non-white-space position in a text buffer for word wrapping; a line feed right after the
// white space is stepped over too. Positions past maxPos come back as "none".

namespace Scaleform {

typedef unsigned short UInt16;
typedef unsigned __int64 UPInt;

extern const UInt16 Scaleform_UnicodeSpaceBits[];

inline int UnicodeCharIs(const UInt16* table, wchar_t charCode)
{
    unsigned offset = table[charCode >> 8];
    if (offset == 0)
        return 0;
    if (offset == 1)
        return 1;
    return (table[offset + ((charCode >> 4) & 15)] & (1 << (charCode & 15))) != 0;
}

inline int SFiswspace(wchar_t charCode)
{
    return UnicodeCharIs(Scaleform_UnicodeSpaceBits, charCode);
}

namespace Render { namespace Text {

class WordWrapHelper
{
public:
    static UPInt FindNextNonWhiteSpace(const wchar_t* pbuffer, UPInt pos, UPInt maxPos);
};

// src: PC_PDB_2019 0x1422f6e10
UPInt WordWrapHelper::FindNextNonWhiteSpace(const wchar_t* pwstr, UPInt pos, UPInt maxPos)
{
    wchar_t c;
    for (;;)
    {
        c = pwstr[pos];
        if (!SFiswspace(c))
            break;
        ++pos;
    }
    if (pwstr && c == '\n')
        ++pos;
    return (pos <= maxPos) ? pos : ~UPInt(0);
}

}}
}
}   // namespace ns_Scaleform_Render_Text_WordWrapHelper_FindNextNonWhiteSpace

// @f4 0x1422f6ea0  Scaleform/render/text/Text_WWHelper.h:114
namespace ns_Scaleform_Render_Text_WordWrapHelper_FindPrevNonWhiteSpace {
// Finding the previous position in a text buffer that is neither white space nor a line feed; none -> "none".

namespace Scaleform {

typedef unsigned short UInt16;
typedef unsigned __int64 UPInt;
typedef __int64 SPInt;
typedef unsigned long UInt32;

extern const UInt16 Scaleform_UnicodeSpaceBits[];

inline int UnicodeCharIs(const UInt16* table, wchar_t charCode)
{
    unsigned offset = table[charCode >> 8];
    if (offset == 0)
        return 0;
    if (offset == 1)
        return 1;
    return (table[offset + ((charCode >> 4) & 15)] & (1 << (charCode & 15))) != 0;
}

inline int SFiswspace(wchar_t charCode)
{
    return UnicodeCharIs(Scaleform_UnicodeSpaceBits, charCode);
}

namespace Render { namespace Text {

class WordWrapHelper
{
public:
    static UPInt FindPrevNonWhiteSpace(const wchar_t* pbuffer, UPInt pos);
};

// src: PC_PDB_2019 0x1422f6ea0
UPInt WordWrapHelper::FindPrevNonWhiteSpace(const wchar_t* pwstr, UPInt pos)
{
    SPInt i = (SPInt)pos;
    for (; i >= 0; --i)
    {
        wchar_t c = pwstr[i];
        if (!SFiswspace(c) && c != '\n')
            break;
    }
    return (i < 0) ? ~UPInt(0) : (UPInt)i;
}

}}
}
}   // namespace ns_Scaleform_Render_Text_WordWrapHelper_FindPrevNonWhiteSpace

// @f4 0x1422f6f30  Scaleform/render/text/Text_WWHelper.cpp:194
namespace ns_Scaleform_Render_Text_WordWrapHelper_FindWordWrapPos {
extern const uint16_t Scaleform_UnicodeSpaceBits[];

namespace Scaleform {

typedef size_t UPInt;
typedef ptrdiff_t SPInt;

static const UPInt SF_MAX_UPINT = static_cast<UPInt>(-1);

inline int SFiswspace(wchar_t charCode) {
    unsigned i = Scaleform_UnicodeSpaceBits[static_cast<UPInt>(charCode) >> 8];
    if (i == 0) {
        return 0;
    }
    if (i == 1) {
        return 1;
    }
    return (Scaleform_UnicodeSpaceBits[i + ((charCode >> 4) & 15)] & (1 << (charCode & 15))) != 0;
}

namespace Render {
namespace Text {

class WordWrapHelper {
public:
    enum {
        WWT_Default = 0x00,
        WWT_Asian = 0x01,
        WWT_Prohibition = 0x02,
        WWT_NoHangulWrap = 0x04,
        WWT_All = WWT_Asian | WWT_Prohibition | WWT_NoHangulWrap
    };

    static bool IsWhiteSpaceChar(wchar_t c) {
        return SFiswspace(c) != 0;
    }

    static bool IsLineFeedChar(wchar_t c) {
        return c == L'\n';
    }

    static bool IsLineBreakOpportunityAt(unsigned int wwMode, wchar_t prevChar, wchar_t curChar);
    static UPInt FindNextNonWhiteSpace(const wchar_t* ptext, UPInt pos, UPInt maxPos);

    static UPInt FindPrevNonWhiteSpace(const wchar_t* ptext, UPInt pos) {
        SPInt i = static_cast<SPInt>(pos);
        for (; i >= 0; --i) {
            if (!IsWhiteSpaceChar(ptext[i]) && !IsLineFeedChar(ptext[i])) {
                break;
            }
        }
        return (i < 0) ? SF_MAX_UPINT : static_cast<UPInt>(i);
    }

    static UPInt SkipWhiteSpaceForward(const wchar_t* ptext, UPInt pos, UPInt maxPos) {
        while (IsWhiteSpaceChar(ptext[pos])) {
            ++pos;
        }
        if (ptext && IsLineFeedChar(ptext[pos])) {
            ++pos;
        }
        return (pos <= maxPos) ? pos : SF_MAX_UPINT;
    }

    static UPInt FindWordWrapPos(
        unsigned int wwMode,
        UPInt wordWrapPos,
        const wchar_t* pparaText,
        UPInt paraLen,
        UPInt lineStartPos,
        UPInt lineLen);
};

// src: PC_PDB_2019 0x1422f6f30
UPInt WordWrapHelper::FindWordWrapPos(
    unsigned int wwMode,
    UPInt wordWrapPos,
    const wchar_t* pparaText,
    UPInt paraLen,
    UPInt lineStartPos,
    UPInt lineLen) {
    (void)wordWrapPos;
    if ((wwMode & WWT_All) == 0 || lineLen == 0) {
        return SF_MAX_UPINT;
    }

    const wchar_t* plineText = pparaText + lineStartPos;
    UPInt maxLen = paraLen - lineStartPos;
    UPInt newPos = lineLen - 1;

    UPInt pos = newPos;
    for (; pos > 0; --pos) {
        if (IsWhiteSpaceChar(plineText[pos])) {
            UPInt eow = FindPrevNonWhiteSpace(plineText, pos);
            if (eow == SF_MAX_UPINT) {
                pos = SkipWhiteSpaceForward(plineText, pos + 1, maxLen - 1);
                break;
            }
            pos = eow + 1;
        }
        if (pos > 0 && IsLineBreakOpportunityAt(wwMode, plineText[pos - 1], plineText[pos])) {
            break;
        }
    }

    if (pos != 0) {
        UPInt nextPos = FindNextNonWhiteSpace(plineText, pos, maxLen - 1);
        newPos = (nextPos == SF_MAX_UPINT) ? newPos : nextPos;
    }

    return newPos;
}

} // namespace Text
} // namespace Render
} // namespace Scaleform
}   // namespace ns_Scaleform_Render_Text_WordWrapHelper_FindWordWrapPos
