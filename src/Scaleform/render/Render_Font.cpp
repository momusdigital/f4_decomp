// Functions of Scaleform/render/Render_Font in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x1424686a0  Scaleform/render/Render_Font.cpp:44
namespace ns_Scaleform_Render_Font_calcLowerUpperTop {
// src: Scaleform GFx 4.3.28, Src/Render/Render_Font.cpp, Font::calcLowerUpperTop
// src: PC_PDB_2019 0x1424686a0

extern const unsigned char str_HEFTUVWXZ[10];
extern const unsigned char str_zxvwy[6];
extern const char str_empty[];
extern const char str_Italic[];
extern const char str_Bold[];
extern const char str_Font_s_s_s_No_hinting_chars_any_of_HEFTU[];

namespace Scaleform {

typedef unsigned char UByte;
typedef unsigned short UInt16;
typedef short SInt16;

namespace Render {

template<class T>
struct RectData
{
    T x1, y1, x2, y2;
};

template<>
struct __declspec(align(16)) RectData<float>
{
    float x1, y1, x2, y2;
};

template<class T>
class Rect : public RectData<T>
{
public:
    Rect() { this->x1 = 0; this->y1 = 0; this->x2 = 0; this->y2 = 0; }
};
typedef Rect<float> RectF;

class GlyphCache;
}}
extern "C" void Scaleform_Render_GlyphCache_LogWarning(Scaleform::Render::GlyphCache* self, const char* fmt, ...);
namespace Scaleform { namespace Render {


class Font
{
public:
    enum FontFlags
    {
        FF_Italic = 0x0001,
        FF_Bold   = 0x0002
    };

    virtual ~Font();
    virtual const char* GetName() const = 0;
    virtual int GetGlyphIndex(UInt16 code) = 0;
    virtual float v03();
    virtual float v04();
    virtual float v05();
    virtual float v06();
    virtual RectF& GetGlyphBounds(unsigned glyphIndex, RectF* prect) const = 0;

    bool IsItalic() const { return (Flags & FF_Italic) != 0; }
    bool IsBold() const   { return (Flags & FF_Bold) != 0; }

    void calcLowerUpperTop(GlyphCache* log);

protected:
    UInt16 calcTopBound(UInt16 code);

    unsigned RefCount;
    unsigned pad0;
    float Ascent;
    float Descent;
    float Leading;
    unsigned Flags;
    SInt16 LowerCaseTop;
    SInt16 UpperCaseTop;
};

void Font::calcLowerUpperTop(GlyphCache* log)
{
    SInt16 lowerCaseTop = 0;
    SInt16 upperCaseTop = 0;
    if (LowerCaseTop == 0 && UpperCaseTop == 0)
    {
        UByte upperCaseCandidates[10];
        UByte lowerCaseCandidates[6];
        memcpy(upperCaseCandidates, str_HEFTUVWXZ, sizeof(upperCaseCandidates));
        memcpy(lowerCaseCandidates, str_zxvwy, sizeof(lowerCaseCandidates));

        const UByte* p;
        for (p = upperCaseCandidates; *p; ++p)
        {
            upperCaseTop = calcTopBound(*p);
            if (upperCaseTop)
                break;
        }

        if (upperCaseTop)
        {
            for (p = lowerCaseCandidates; *p; ++p)
            {
                RectF bounds;
                int idx = GetGlyphIndex(*p);
                if (idx != -1)
                {
                    GetGlyphBounds(idx, &bounds);
                    lowerCaseTop = UInt16(-bounds.y1);
                }
                else
                    lowerCaseTop = 0;
                if (lowerCaseTop)
                    break;
            }
        }
    }
    if (lowerCaseTop && upperCaseTop)
    {
        LowerCaseTop = lowerCaseTop;
        UpperCaseTop = upperCaseTop;
    }
    else
    {
        if (log)
            Scaleform_Render_GlyphCache_LogWarning(log, str_Font_s_s_s_No_hinting_chars_any_of_HEFTU,
                            GetName(),
                            IsBold() ? str_Bold : str_empty,
                            IsItalic() ? str_Italic : str_empty);
        LowerCaseTop = -1;
        UpperCaseTop = -1;
    }
}

}}
}   // namespace ns_Scaleform_Render_Font_calcLowerUpperTop

// @f4 0x142468830  Scaleform/render/Render_Font.cpp:28
namespace ns_Scaleform_Render_Font_calcTopBound {
// Scaleform::Render::Font::calcTopBound: the height of a glyph above the baseline (the negated top of its bounds),
// 0 for a character the font does not have.
// src: symbol map (?calcTopBound@Font@Render@Scaleform@@IEAAGG@Z)

namespace Scaleform
{
namespace Render
{
    // A glyph's bounds (left, top, right, bottom), kept as one aligned array.
    class __declspec(align(16)) GlyphBounds
    {
    public:
        GlyphBounds() { v[0] = 0; v[1] = 0; v[2] = 0; v[3] = 0; }

        float v[4];
    };


    class Font
    {
    public:
        virtual void v00();
        virtual void v08();
        virtual int GetGlyphIndex(unsigned short code);
        virtual void v18();
        virtual void v20();
        virtual void v28();
        virtual void v30();
        virtual GlyphBounds& GetGlyphBounds(unsigned glyphIndex, GlyphBounds* prect);

    protected:
        unsigned short calcTopBound(unsigned short code);
    };

    unsigned short Font::calcTopBound(unsigned short code)
    {
        GlyphBounds bounds;
        int glyphIndex = GetGlyphIndex(code);
        if (glyphIndex != -1)
        {
            GetGlyphBounds(glyphIndex, &bounds);
            return (unsigned short)(unsigned)(-bounds.v[1]);
        }
        return 0;
    }
}
}
}   // namespace ns_Scaleform_Render_Font_calcTopBound
