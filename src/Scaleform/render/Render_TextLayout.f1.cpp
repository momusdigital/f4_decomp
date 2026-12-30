// Functions of Scaleform/render/Render_TextLayout in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x1423e61e0  Scaleform/render/Render_TextLayout.cpp:255
namespace ns_Scaleform_Render_TextLayout_Builder_AddCursor {
extern "C" {
extern void Scaleform_ArrayStaticBuffPOD_unsigned_char_1024_2_PushBack(void* array, const uint8_t& value);
}

namespace Scaleform {

namespace Render {

template <class T> struct RectData
{
    T x1;
    T y1;
    T x2;
    T y2;
};

template <class T> class Rect : public RectData<T>
{
};

class TextLayout
{
public:
    class Builder
    {
    public:
        uint8_t pad00[0x60];
        uint8_t Data[1024];

        void AddCursor(const Rect<float>& r, unsigned long color);
    };
};

// src: PC_PDB_2019 0x1423e61e0
void TextLayout::Builder::AddCursor(const Rect<float>& r, unsigned long color)
{
    uint8_t rec[0x18];

    *(unsigned int*)&rec[0] = 7;
    *(unsigned long*)&rec[4] = color;
    *(float*)&rec[8] = r.x1;
    *(float*)&rec[0xC] = r.y1;
    *(float*)&rec[0x10] = r.x2;
    *(float*)&rec[0x14] = r.y2;

    uint8_t* p = rec;
    unsigned int n = 0x18;
    while (n--)
        Scaleform_ArrayStaticBuffPOD_unsigned_char_1024_2_PushBack(Data, *p++);
}

}
}
}   // namespace ns_Scaleform_Render_TextLayout_Builder_AddCursor

// @f4 0x1423e63f0  Scaleform/render/Render_TextLayout.cpp:241
// src: PC_PDB_2019 0x1423e63f0 (declaration types; members are read and written at byte offsets)

void Scaleform_ArrayStaticBuffPOD_unsigned_char_1024_2_PushBack(uint8_t*, uint8_t*);

void Scaleform_Render_TextLayout_Builder_AddSelection(uint8_t* self, uint8_t* r, uint32_t color)
{
    uint8_t l28[24];
    uint8_t* v0;
    uint32_t v1;
    float t0;
    float t1;
    float t2;
    float t3;
    t0 = *(float*)(r);
    t1 = *(float*)(r + 0x4);
    ((uint32_t*)(l28))[0] = 5;
    ((uint32_t*)(l28 + 0x4))[0] = color;
    ((float*)(l28 + 0x8))[0] = t0;
    t2 = *(float*)(r + 0x8);
    ((float*)(l28 + 0xc))[0] = t1;
    t3 = *(float*)(r + 0xc);
    ((float*)(l28 + 0x10))[0] = t2;
    ((float*)(l28 + 0x14))[0] = t3;
    v0 = (l28);
    v1 = 0x18;
    do {
        Scaleform_ArrayStaticBuffPOD_unsigned_char_1024_2_PushBack((self + 0x60), v0);
        v0 = (uint8_t*)((uint64_t)v0 + (uint64_t)1);
        v1 = (v1 - 1);
    } while ((v1 != 0));
}

// @f4 0x1423e6530  Scaleform/render/Render_TextLayout.cpp:248
namespace ns_Scaleform_Render_TextLayout_Builder_AddUnderline {
// src: Scaleform GFx 4.3.28, Src/Render/Render_TextLayout.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// Note: __forceinline is the library's own SF_INLINE (Kernel/SF_Types.h:388) on recordData (render/render_textlayout.cpp:151).
// src: PC_PDB_2019 0x1423e6530
extern "C" void* memcpy(void* dst, const void* src, size_t count);
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef UInt8               UByte;
typedef unsigned short      UInt16;
typedef unsigned long       UInt32;
}
namespace Scaleform {
struct AtomicOpsRawBase
{
};
}
namespace Scaleform {
enum StatBasicValues
{
    StatGroup_Default              = 0,
    StatGroup_Core                 = 16,
    Stat_Mem                       = StatGroup_Default + 1,
    Stat_Default_Mem               = Stat_Mem + 1,
    StatHeap_Start                 =  StatGroup_Core,
    Stat_MaxId         = 64 << 6,
    Stat_EntryCount    = 512,
    HeapId_Default     = 1
};
enum StatGroup
{
    StatGroup_Renderer             = 1 << 6,
    StatGroup_RenderGen            = 2 << 6,
    StatGroup_GFxFontCache         = 3 << 6,
    StatGroup_GFxMovieData         = 4 << 6,
    StatGroup_GFxMovieView         = 5 << 6,
    StatGroup_GFxRenderCache       = 6 << 6,
    StatGroup_GFxPlayer            = 7 << 6,
    StatGroup_GFxIME               = 8 << 6,
    StatGroup_GFxAmp               = 9 << 6,
    Stat_Image_Mem = Stat_Default_Mem + 1,
    Stat_String_Mem,
    Stat_Debug_Mem,
        Stat_DebugHUD_Mem,
        Stat_DebugTracker_Mem,
        Stat_StatBag_Mem,
};
class MemoryHeap;
}
namespace Scaleform {
class Memory
{
public:
    static void* __stdcall AllocAutoHeap(const void *p, UPInt size)                                     ;
    static void* __stdcall AllocInHeap(MemoryHeap* heap, UPInt size)                                       ;
    static void* __stdcall Realloc(void *p, UPInt newSize)         ;
};
struct MemAddressStub { };
typedef MemAddressStub* MemAddressPtr;
}
namespace Scaleform {
template<int SID = Stat_Default_Mem>
class AllocatorBaseLH
{
};
template<int SID = Stat_Default_Mem>
class AllocatorBaseGH
{
};
template<class T>
class ConstructorPOD
{
};
template<class T>
class ConstructorMov
{
};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH_POD : AllocatorBaseLH<SID>, ConstructorPOD<T> {};
}
namespace Scaleform {
struct ArrayDefaultPolicy
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayData :
ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class ArrayData> class ArrayBase
{
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayLH_POD : public ArrayBase<ArrayData<T, AllocatorLH_POD<T, SID>, SizePolicy> >
{
};
}
namespace Scaleform {
template<class T, int StaticSize, int SID=Stat_Default_Mem> class ArrayStaticBuffPOD
{
public:
    typedef T ValueType;
    void PushBack(const T& val)
    {
        if (Size < StaticSize)
        {
            Static[Size++] = val;
            return;
        }
        if (Size == StaticSize)
        {
            Reserved *= 2;
            Data = (T*)(pHeap ? Scaleform::Memory::AllocInHeap((pHeap),(Reserved * sizeof(T))):
                                Scaleform::Memory::AllocAutoHeap((this),(Reserved * sizeof(T))));
            memcpy(Data, Static, sizeof(Static));
        }
        else
        if (Size >= Reserved)
        {
            Reserved *= 2;
            Data = (T*)Memory::Realloc(Data, Reserved * sizeof(T));
        }
        Data[Size++] = val;
    }
private:
    MemoryHeap* pHeap;
    UPInt       Size;
    UPInt       Reserved;
    ValueType   Static[StaticSize];
    ValueType*  Data;
};
}
namespace Scaleform {
class RefCountImplCore
{
};
class RefCountNTSImplCore
{
};
class RefCountImpl : public RefCountImplCore
{
};
class RefCountNTSImpl : public RefCountNTSImplCore
{
};
template<class Base, int StatType>
class RefCountBaseStatImpl : public Base
{
};
template<class C, int Stat>
class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, Stat>
{
};
template<class C, int Stat>
class RefCountBaseNTS : public RefCountBaseStatImpl<RefCountNTSImpl, Stat>
{
};
}
namespace Scaleform { namespace Render {
template <class T>
class RectData
{
public:
    T x1, y1, x2, y2;
};
template <class T>
class Rect : public RectData<T>
{
};
typedef Rect<float>  RectF;
}}
namespace Scaleform { namespace Render {
template <typename T>
class Matrix2x4Data
{
};
}}
namespace Scaleform {
enum GStatRenderer
{
    StatRender_Default = StatGroup_Renderer,
    StatRender_Mem,
        StatRender_MeshStaging_Mem,
        StatRender_RenderPipeline_Mem,
        StatRender_MeshCacheMgmt_Mem,
        StatRender_Context_Mem,
        StatRender_NodeData_Mem,
        StatRender_TreeCache_Mem,
        StatRender_TextureManager_Mem,
        StatRender_MatrixPool_Mem,
        StatRender_Text_Mem,
        StatRender_Font_Mem
};
}
namespace Scaleform { namespace Render {
class FontCacheHandle;
enum TextUnderlineStyle
{
    TextUnderline_Single,
    TextUnderline_Thick,
    TextUnderline_Dotted,
    TextUnderline_DottedThick,
    TextUnderline_Dithered,
    TextUnderline_DitheredThick
};
struct GlyphParam
{
    FontCacheHandle*    pFont;
    UInt16              GlyphIndex;
    UInt16              FontSize;
    UInt16              Flags;
    UInt16              BlurX;
    UInt16              BlurY;
};
struct TextFieldParam
{
    GlyphParam  TextParam;
    GlyphParam  ShadowParam;
    UInt32      ShadowColor;
    float       ShadowOffsetX;
    float       ShadowOffsetY;
};
}}
namespace Scaleform { namespace Render {
class TextLayout : public RefCountBase<TextLayout, StatRender_Text_Mem>
{
public:
    enum RecordType
    {
        Record_Char         = 0,
        Record_Color        = 1,
        Record_Background   = 2,
        Record_NewLine      = 3,
        Record_Font         = 4,
        Record_Selection    = 5,
        Record_Underline    = 6,
        Record_Cursor       = 7,
        Record_Image        = 8,
        Record_RefCntData   = 9
    };
    struct CharRecord
    {
    };
    struct ColorRecord
    {
    };
    struct BackgroundRecord
    {
    };
    struct FontRecord
    {
    };
    struct LineRecord
    {
    };
    struct SelectionRecord
    {
    };
    struct UnderlineRecord
    {
        UByte   Tag;
        UByte   Flags;
        UInt16  Style;
        float   x, y;
        float   Len;
        UInt32  mColor;
    };
    struct CursorRecord
    {
    };
    struct ImageRecord
    {
    };
    struct RefCntDataRecord
    {
    };
    enum RecordSizes
    {
        Size_Char           = sizeof(CharRecord),
        Size_Color          = sizeof(ColorRecord),
        Size_Background     = sizeof(BackgroundRecord),
        Size_Font           = sizeof(FontRecord),
        Size_Line           = sizeof(LineRecord),
        Size_Selection      = sizeof(SelectionRecord),
        Size_Underline      = sizeof(UnderlineRecord),
        Size_Cursor         = sizeof(CursorRecord),
        Size_Image          = sizeof(ImageRecord),
        Size_RefCntData     = sizeof(RefCntDataRecord)
    };
    class Builder
    {
        enum { StaticDataSize = 1024, StaticFontSize = 32, StaticImageSize = 32, StaticRefCntSize = StaticFontSize };
    public:
        void AddUnderline(float x, float y, float len, TextUnderlineStyle style, UInt32 color);
    private:
        void recordData(const UByte* data);
        TextFieldParam  Param;
        RectF           Bounds;
        RectF           ClipBox;
        ArrayStaticBuffPOD<UByte,   StaticDataSize>     Data;
    };
};
}}
namespace Scaleform { namespace Render {
class ShapeDataInterface : public RefCountBase<ShapeDataInterface, StatRender_TreeCache_Mem>
{
};
}}
namespace Scaleform { namespace Render {
template<class ContainerType> class ShapeDataPacked : public ShapeDataInterface
{
};
}}
namespace Scaleform { namespace Render {
static const unsigned TextLayout_RecordSizes[] =
{
    TextLayout::Size_Char,
    TextLayout::Size_Color,
    TextLayout::Size_Background,
    TextLayout::Size_Line,
    TextLayout::Size_Font,
    TextLayout::Size_Selection,
    TextLayout::Size_Underline,
    TextLayout::Size_Cursor,
    TextLayout::Size_Image,
    TextLayout::Size_RefCntData
};
__forceinline void TextLayout::Builder::recordData(const UByte* data)
{
    unsigned size = TextLayout_RecordSizes[data[0]];
    while(size--)
        Data.PushBack(*data++);
}
void TextLayout::Builder::AddUnderline(float x, float y, float len, TextUnderlineStyle style, UInt32 color)
{
    UnderlineRecord rec = { Record_Underline, 0, (UInt16)style, x, y, len, color };
    recordData((const UByte*)&rec);
}
}}
}   // namespace ns_Scaleform_Render_TextLayout_Builder_AddUnderline

// @f4 0x1423e7270  Scaleform/render/Render_TextLayout.cpp:199
namespace ns_Scaleform_Render_TextLayout_Builder_SetBackground {
// src: Scaleform GFx 4.3.28, Src/Render/Render_TextLayout.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// Note: __forceinline is the library's own SF_INLINE (Kernel/SF_Types.h:388) on recordData (render/render_textlayout.cpp:151).
// src: PC_PDB_2019 0x1423e7270
extern "C" void* memcpy(void* dst, const void* src, size_t count);
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef UInt8               UByte;
typedef unsigned short      UInt16;
typedef unsigned long       UInt32;
}
namespace Scaleform {
struct AtomicOpsRawBase
{
};
}
namespace Scaleform {
enum StatBasicValues
{
    StatGroup_Default              = 0,
    StatGroup_Core                 = 16,
    Stat_Mem                       = StatGroup_Default + 1,
    Stat_Default_Mem               = Stat_Mem + 1,
    StatHeap_Start                 =  StatGroup_Core,
    Stat_MaxId         = 64 << 6,
    Stat_EntryCount    = 512,
    HeapId_Default     = 1
};
enum StatGroup
{
    StatGroup_Renderer             = 1 << 6,
    StatGroup_RenderGen            = 2 << 6,
    StatGroup_GFxFontCache         = 3 << 6,
    StatGroup_GFxMovieData         = 4 << 6,
    StatGroup_GFxMovieView         = 5 << 6,
    StatGroup_GFxRenderCache       = 6 << 6,
    StatGroup_GFxPlayer            = 7 << 6,
    StatGroup_GFxIME               = 8 << 6,
    StatGroup_GFxAmp               = 9 << 6,
    Stat_Image_Mem = Stat_Default_Mem + 1,
    Stat_String_Mem,
    Stat_Debug_Mem,
        Stat_DebugHUD_Mem,
        Stat_DebugTracker_Mem,
        Stat_StatBag_Mem,
};
class MemoryHeap;
}
namespace Scaleform {
class Memory
{
public:
    static void* __stdcall AllocAutoHeap(const void *p, UPInt size)                                     ;
    static void* __stdcall AllocInHeap(MemoryHeap* heap, UPInt size)                                       ;
    static void* __stdcall Realloc(void *p, UPInt newSize)         ;
};
struct MemAddressStub { };
typedef MemAddressStub* MemAddressPtr;
}
namespace Scaleform {
template<int SID = Stat_Default_Mem>
class AllocatorBaseLH
{
};
template<int SID = Stat_Default_Mem>
class AllocatorBaseGH
{
};
template<class T>
class ConstructorPOD
{
};
template<class T>
class ConstructorMov
{
};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH_POD : AllocatorBaseLH<SID>, ConstructorPOD<T> {};
}
namespace Scaleform {
template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayData :
ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class ArrayData> class ArrayBase
{
};
}
namespace Scaleform {
template<class T, int StaticSize, int SID=Stat_Default_Mem> class ArrayStaticBuffPOD
{
public:
    typedef T ValueType;
    void PushBack(const T& val)
    {
        if (Size < StaticSize)
        {
            Static[Size++] = val;
            return;
        }
        if (Size == StaticSize)
        {
            Reserved *= 2;
            Data = (T*)(pHeap ? Scaleform::Memory::AllocInHeap((pHeap),(Reserved * sizeof(T))):
                                Scaleform::Memory::AllocAutoHeap((this),(Reserved * sizeof(T))));
            memcpy(Data, Static, sizeof(Static));
        }
        else
        if (Size >= Reserved)
        {
            Reserved *= 2;
            Data = (T*)Memory::Realloc(Data, Reserved * sizeof(T));
        }
        Data[Size++] = val;
    }
private:
    MemoryHeap* pHeap;
    UPInt       Size;
    UPInt       Reserved;
    ValueType   Static[StaticSize];
    ValueType*  Data;
};
}
namespace Scaleform {
class RefCountImplCore
{
};
class RefCountNTSImplCore
{
};
class RefCountImpl : public RefCountImplCore
{
};
class RefCountNTSImpl : public RefCountNTSImplCore
{
};
template<class Base, int StatType>
class RefCountBaseStatImpl : public Base
{
};
template<class C, int Stat>
class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, Stat>
{
};
template<class C, int Stat>
class RefCountBaseNTS : public RefCountBaseStatImpl<RefCountNTSImpl, Stat>
{
};
}
namespace Scaleform { namespace Render {
template <class T>
class RectData
{
public:
    T x1, y1, x2, y2;
};
template <class T>
class Rect : public RectData<T>
{
};
typedef Rect<float>  RectF;
}}
namespace Scaleform { namespace Render {
template <typename T>
class Matrix2x4Data
{
};
}}
namespace Scaleform {
enum GStatRenderer
{
    StatRender_Default = StatGroup_Renderer,
    StatRender_Mem,
        StatRender_MeshStaging_Mem,
        StatRender_RenderPipeline_Mem,
        StatRender_MeshCacheMgmt_Mem,
        StatRender_Context_Mem,
        StatRender_NodeData_Mem,
        StatRender_TreeCache_Mem,
        StatRender_TextureManager_Mem,
        StatRender_MatrixPool_Mem,
        StatRender_Text_Mem,
        StatRender_Font_Mem
};
}
namespace Scaleform { namespace Render {
class FontCacheHandle;
struct GlyphParam
{
    FontCacheHandle*    pFont;
    UInt16              GlyphIndex;
    UInt16              FontSize;
    UInt16              Flags;
    UInt16              BlurX;
    UInt16              BlurY;
};
struct TextFieldParam
{
    GlyphParam  TextParam;
    GlyphParam  ShadowParam;
    UInt32      ShadowColor;
    float       ShadowOffsetX;
    float       ShadowOffsetY;
};
}}
namespace Scaleform { namespace Render {
class TextLayout : public RefCountBase<TextLayout, StatRender_Text_Mem>
{
public:
    enum RecordType
    {
        Record_Char         = 0,
        Record_Color        = 1,
        Record_Background   = 2,
        Record_NewLine      = 3,
        Record_Font         = 4,
        Record_Selection    = 5,
        Record_Underline    = 6,
        Record_Cursor       = 7,
        Record_Image        = 8,
        Record_RefCntData   = 9
    };
    struct CharRecord
    {
    };
    struct ColorRecord
    {
    };
    struct BackgroundRecord
    {
        UByte  Tag;
        UByte  Flags;
        UInt16 Filler;
        UInt32 BackgroundColor;
        UInt32 BorderColor;
    };
    struct FontRecord
    {
    };
    struct LineRecord
    {
    };
    struct SelectionRecord
    {
    };
    struct UnderlineRecord
    {
    };
    struct CursorRecord
    {
    };
    struct ImageRecord
    {
    };
    struct RefCntDataRecord
    {
    };
    enum RecordSizes
    {
        Size_Char           = sizeof(CharRecord),
        Size_Color          = sizeof(ColorRecord),
        Size_Background     = sizeof(BackgroundRecord),
        Size_Font           = sizeof(FontRecord),
        Size_Line           = sizeof(LineRecord),
        Size_Selection      = sizeof(SelectionRecord),
        Size_Underline      = sizeof(UnderlineRecord),
        Size_Cursor         = sizeof(CursorRecord),
        Size_Image          = sizeof(ImageRecord),
        Size_RefCntData     = sizeof(RefCntDataRecord)
    };
    class Builder
    {
        enum { StaticDataSize = 1024, StaticFontSize = 32, StaticImageSize = 32, StaticRefCntSize = StaticFontSize };
    public:
        void SetBackground(UInt32 bkColor, UInt32 brColor);
    private:
        void recordData(const UByte* data);
        TextFieldParam  Param;
        RectF           Bounds;
        RectF           ClipBox;
        ArrayStaticBuffPOD<UByte,   StaticDataSize>     Data;
    };
};
}}
namespace Scaleform { namespace Render {
static const unsigned TextLayout_RecordSizes[] =
{
    TextLayout::Size_Char,
    TextLayout::Size_Color,
    TextLayout::Size_Background,
    TextLayout::Size_Line,
    TextLayout::Size_Font,
    TextLayout::Size_Selection,
    TextLayout::Size_Underline,
    TextLayout::Size_Cursor,
    TextLayout::Size_Image,
    TextLayout::Size_RefCntData
};
__forceinline void TextLayout::Builder::recordData(const UByte* data)
{
    unsigned size = TextLayout_RecordSizes[data[0]];
    while(size--)
        Data.PushBack(*data++);
}
void TextLayout::Builder::SetBackground(UInt32 bkColor, UInt32 brColor)
{
    BackgroundRecord rec = { Record_Background, 0, 0, bkColor, brColor };
    recordData((const UByte*)&rec);
}
}}
}   // namespace ns_Scaleform_Render_TextLayout_Builder_SetBackground

// @f4 0x1423e72e0  Scaleform/render/Render_TextLayout.cpp:234
namespace ns_Scaleform_Render_TextLayout_Builder_SetNewLine {
// src: PC_PDB_2019 0x1423e72e0

namespace Scaleform {

template <class T, int Capacity, int Stat = 2>
class ArrayStaticBuffPOD {
public:
    void PushBack(const T& val);
};

namespace Render {

class TextLayout {
public:
    struct RecordNewLine {
        unsigned int Type;
        float X;
        float Y;
        char _pad[4];

        RecordNewLine(float x, float y) : Type(3), X(x), Y(y) {}
    };

    class Builder {
    public:
        char pad[96];
        Scaleform::ArrayStaticBuffPOD<unsigned char, 1024, 2> Data;

        // src: PC_PDB_2019 0x1423e72e0
        void SetNewLine(float x, float y);
    };
};

} // namespace Render
} // namespace Scaleform

void Scaleform::Render::TextLayout::Builder::SetNewLine(float x, float y)
{
    RecordNewLine rec(x, y);
    const unsigned char* p = (const unsigned char*)&rec;
    unsigned int i = 12;
    do {
        Data.PushBack(*p++);
    } while (--i);
}
}   // namespace ns_Scaleform_Render_TextLayout_Builder_SetNewLine
