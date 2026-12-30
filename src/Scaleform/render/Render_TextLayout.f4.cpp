// Functions of Scaleform/render/Render_TextLayout in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x1423e5e10  Scaleform/render/Render_TextLayout.cpp:48
// Scaleform::Render::TextLayout vftable
extern const void* const Scaleform_Render_TextLayout_vftable[];

namespace Scaleform
{
    typedef unsigned __int64 UPInt;

    class RefCountImplCore
    {
    public:
        RefCountImplCore() : RefCount(1) {}
        virtual ~RefCountImplCore();

        volatile int RefCount;
    };

    class RefCountImpl : public RefCountImplCore
    {
    public:
        RefCountImpl() {}
    };

    template <class Base, int StatType>
    class RefCountBaseStatImpl : public Base
    {
    public:
        RefCountBaseStatImpl() {}
    };

    template <class C, int StatType>
    class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, StatType>
    {
    public:
        RefCountBase() {}
    };

    struct ArrayDefaultPolicy
    {
        ArrayDefaultPolicy() : Capacity(0) {}

        UPInt Capacity;
    };

    template <class T, int SID = 2, class SizePolicy = ArrayDefaultPolicy>
    class ArrayLH_POD
    {
    public:
        ArrayLH_POD() : Data(0), Size(0) {}

        T* Data;
        UPInt Size;
        SizePolicy Policy;
    };

    namespace Render
    {
        class FontCacheHandle;
        class Font;
        class Image;

        template <class T>
        class Rect
        {
        public:
            Rect() : x1(0), y1(0), x2(0), y2(0) {}

            T x1, y1, x2, y2;
        };

        struct GlyphParam
        {
            void Clear()
            {
                pFont = 0;
                GlyphIndex = 0;
                FontSize = 0;
                Flags = 0;
                BlurX = 0;
                BlurY = 0;
                BlurStrength = 1 << 4;
            }

            FontCacheHandle* pFont;
            unsigned short GlyphIndex;
            unsigned short FontSize;
            unsigned short Flags;
            unsigned short BlurX;
            unsigned short BlurY;
            unsigned short BlurStrength;
        };

        struct TextFieldParam
        {
            TextFieldParam() { Clear(); }
            void Clear()
            {
                TextParam.Clear();
                ShadowParam.Clear();
                ShadowColor = 0;
                ShadowOffsetX = 0;
                ShadowOffsetY = 0;
            }

            GlyphParam TextParam;
            GlyphParam ShadowParam;
            unsigned long ShadowColor;
            float ShadowOffsetX;
            float ShadowOffsetY;
        };

        class TextLayout;
    }

    // The TextLayout vftable (Scaleform_Render_TextLayout_vftable, no symbol-map name) is stored by hand right after
    // the refcount base is built, where the compiler would store the real one.
    template <>
    inline RefCountBase<Render::TextLayout, 74>::RefCountBase()
    {
        *reinterpret_cast<const void* const**>(this) = Scaleform_Render_TextLayout_vftable;
    }

    namespace Render
    {
        class __declspec(novtable) TextLayout : public RefCountBase<TextLayout, 74>
        {
        public:
            class Builder;

            TextLayout(const Builder& builder);

            void Create(const Builder& builder);

            TextFieldParam Param;
            Rect<float> Bounds;
            Rect<float> ClipBox;
            ArrayLH_POD<unsigned char, 74, ArrayDefaultPolicy> Data;
            UPInt DataSize;
            Font** pFonts;
            UPInt FontCount;
            Image** pImages;
            UPInt ImageCount;
            RefCountImpl** pRefCntData;
            UPInt RefCntCount;
        };

        // src: PC_PDB_2019 0x1423e5e10
        TextLayout::TextLayout(const Builder& builder) : pFonts(0), FontCount(0), pImages(0), ImageCount(0), pRefCntData(0), RefCntCount(0)
        {
            Create(builder);
        }
    }
}
