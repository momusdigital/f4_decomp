// Functions of Scaleform/render/Render_TextLayout in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <string.h>
#include <math.h>
#include <new>
#include <type_traits>

// @f4 0x1423e5d30  Scaleform/render/Render_TextLayout.cpp:145
namespace ns_Scaleform_Render_TextLayout_Builder_ctor {
struct Allocator;

template <class T, int N>
struct InlineBuffer
{
    void Init(Allocator* a) throw()
    {
        allocator = a;
        count = 0;
        capacity = N;
        data = storage;
    }

    Allocator* allocator;     // +0x00
    uint64_t count;                     // +0x08
    uint64_t capacity;                  // +0x10
    T storage[N];                       // +0x18
    T* data;
};

struct Header
{
    void Init() throw() { a = 0; b = 0; flags = 0x100000; }
    uint64_t a;
    uint64_t b;
    uint32_t flags;
    uint32_t pad;
};

struct Builder
{
    Header h0;
    Header h1;
    uint64_t f30;
    uint32_t f38;
    uint32_t pad3c;
    uint64_t f40;
    uint64_t f48;
    uint64_t f50;
    uint64_t f58;
    InlineBuffer<uint8_t, 0x400> bytes;      // 0x60
    InlineBuffer<uint64_t, 0x20> a;          // 0x480
    InlineBuffer<uint64_t, 0x20> b;          // 0x5a0
    InlineBuffer<uint64_t, 0x20> c;          // 0x6c0
    uint64_t f7e0;
    float f7e8;
};

Builder* Scaleform_Render_TextLayout_Builder_ctor(Builder* self, Allocator* heap)
{
    self->h0.Init();
    self->h1.Init();
    self->f30 = 0;
    self->f38 = 0;
    self->f40 = 0;
    self->f48 = 0;
    self->f50 = 0;
    self->f58 = 0;
    self->bytes.Init(heap);
    self->a.Init(heap);
    self->b.Init(heap);
    self->c.Init(heap);
    self->f7e0 = 0;
    self->f7e8 = 1.0f;
    return self;
}
}   // namespace ns_Scaleform_Render_TextLayout_Builder_ctor

// @f4 0x1423e5ff0  Scaleform/render/Render_TextLayout.cpp:53
namespace ns_Scaleform_Render_TextLayout_dtor {
struct TextLayout;
class MemoryHeap;

struct TextLayout
{
	char* p0;
	char pad08[0x68];
	unsigned __int64 u70;
};

class MemoryHeap
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12(unsigned __int64);
};

extern char Scaleform_Render_TextLayout_vftable[];
extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_Render_TextLayout_Clear();
void Scaleform_RefCountImplCore_dtor(TextLayout*);

void Scaleform_Render_TextLayout_dtor(TextLayout* apThis)
{
	apThis->p0 = Scaleform_Render_TextLayout_vftable;
	Scaleform_Render_TextLayout_Clear();
	unsigned __int64 u702 = apThis->u70;
	Scaleform_Memory_pGlobalHeap->V12(u702);
	Scaleform_RefCountImplCore_dtor(apThis);
}
}   // namespace ns_Scaleform_Render_TextLayout_dtor

// @f4 0x1423e60c0
namespace ns_Scaleform_RefCountBase_scalar_deleting_dtor_TextLayout {
class MemoryHeap
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Unknown04();
	virtual void Unknown05();
	virtual void Unknown06();
	virtual void Unknown07();
	virtual void Unknown08();
	virtual void Unknown09();
	virtual void Unknown10();
	virtual void Unknown11();
	virtual void Deallocate(void* apMemory);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_RefCountImplCore_dtor(void* apThis);

void* Scaleform_RefCountBase_scalar_deleting_dtor_TextLayout(void* apThis, unsigned int auiFlags)
{
	Scaleform_RefCountImplCore_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_RefCountBase_scalar_deleting_dtor_TextLayout

// @f4 0x1423e6100
namespace ns_Scaleform_Render_TextLayout_scalar_deleting_dtor {
extern "C" void* Scaleform_Render_TextLayout_vftable;
extern "C" void* Scaleform_Memory_pGlobalHeap;
extern "C" void Scaleform_Render_TextLayout_Clear(void* self);
extern "C" void Scaleform_RefCountImplCore_dtor(void* self);

struct TextLayout {
    void* vtable;
    uint8_t unk08[0x68];
    void* ptr70;
};

extern "C" TextLayout* Scaleform_Render_TextLayout_scalar_deleting_dtor(TextLayout* self, uint32_t flags)
{
    self->vtable = &Scaleform_Render_TextLayout_vftable;
    Scaleform_Render_TextLayout_Clear(self);
    void* mgr = Scaleform_Memory_pGlobalHeap;
    void** vtbl = *reinterpret_cast<void***>(mgr);
    typedef void (*Fn)(void*, void*);
    reinterpret_cast<Fn>(vtbl[0xC])(mgr, self->ptr70);
    Scaleform_RefCountImplCore_dtor(self);
    if (flags & 1) {
        void* mgr2 = Scaleform_Memory_pGlobalHeap;
        void** vtbl2 = *reinterpret_cast<void***>(mgr2);
        reinterpret_cast<Fn>(vtbl2[0xC])(mgr2, self);
    }
    return self;
}
}   // namespace ns_Scaleform_Render_TextLayout_scalar_deleting_dtor

// @f4 0x1423e6160  Scaleform/render/Render_TextLayout.cpp:160
namespace ns_Scaleform_Render_TextLayout_Builder_AddChar {
extern "C" void Scaleform_ArrayStaticBuffPOD_unsigned_char_1024_2_PushBack(void* array, const uint8_t* value);

namespace Scaleform
{
    namespace Render
    {
        namespace TextLayout
        {
            class Builder
            {
            public:
                void AddChar(unsigned int glyphIndex, float advance, bool invisible, bool fauxBold, bool fauxItalic);

            private:
                uint8_t param[0x40];
                uint8_t bounds[0x10];
                uint8_t clipBox[0x10];
                uint8_t data[0x420];
                uint8_t rest[0x790];
            };
        }
    }
}

// src: PC_PDB_2019 0x1423e6160
void Scaleform::Render::TextLayout::Builder::AddChar(unsigned int glyphIndex, float advance, bool invisible, bool fauxBold, bool fauxItalic)
{
    uint8_t rec[8];
    uint8_t style = 0;
    if (invisible)
        style = 1;
    if (fauxBold)
        style = static_cast<uint8_t>(style | 2);
    if (fauxItalic)
        style = static_cast<uint8_t>(style | 4);
    rec[0] = 0;
    rec[1] = style;
    *reinterpret_cast<uint16_t*>(&rec[2]) = static_cast<uint16_t>(glyphIndex);
    *reinterpret_cast<float*>(&rec[4]) = advance;

    uint8_t* current = rec;
    for (int count = 8; count != 0; --count)
    {
        Scaleform_ArrayStaticBuffPOD_unsigned_char_1024_2_PushBack(reinterpret_cast<uint8_t*>(this) + 0x60, current);
        ++current;
    }
}
}   // namespace ns_Scaleform_Render_TextLayout_Builder_AddChar

// @f4 0x1423e6280  Scaleform/render/Render_TextLayout.cpp:262
namespace ns_Scaleform_Render_TextLayout_Builder_AddImage {
namespace Scaleform {
class MemoryHeap;
class RefCountImpl;

// src: reasoned layout for the array's heap and inline storage
template <class T, size_t StaticCapacity, int Stat>
class ArrayStaticBuffPOD {
public:
    void PushBack(const T& value);

    MemoryHeap* pHeap;
    size_t Size;
    size_t Reserved;
    T StaticBuffer[StaticCapacity];
    T* pData;
};

namespace Render {
class Font;
class Image;

template <class T>
class Rect {
public:
    T x1;
    T y1;
    T x2;
    T y2;
};

class TextLayout {
public:
    class Builder {
    public:
        void AddImage(Image* img, float scaleX, float scaleY, float baseLine, float advance);

    private:
        std::aligned_storage<64, 8>::type Param;
        Rect<float> Bounds;
        Rect<float> ClipBox;
        ArrayStaticBuffPOD<unsigned char, 1024, 2> Data;
        ArrayStaticBuffPOD<Font*, 32, 2> Fonts;
        ArrayStaticBuffPOD<Image*, 32, 2> Images;
        ArrayStaticBuffPOD<RefCountImpl*, 32, 2> RefCntData;
        Font* LastFont;
        float LastScale;
    };
};

// src: reasoned name for the image record in the text layout
struct ImageRecord {
    enum { ImageType = 8 };

    unsigned Type;
    Image* pImage;
    float ScaleX;
    float ScaleY;
    float BaseLine;
    float Advance;
};

// src: PC_PDB_2019 0x1423e6280
void TextLayout::Builder::AddImage(Image* const img, float scaleX, float scaleY, float baseLine,
                                   float advance)
{
    Image* const image = img;
    ImageRecord rec;
    rec.Type = ImageRecord::ImageType;
    rec.pImage = img;
    rec.BaseLine = baseLine;
    rec.Advance = advance;
    rec.ScaleX = scaleX;
    rec.ScaleY = scaleY;

    size_t i = 0;
    const unsigned char* bytes = reinterpret_cast<const unsigned char*>(&rec);
    for (unsigned remaining = sizeof(rec); remaining != 0; --remaining) {
        Data.PushBack(*bytes++);
    }

    for (; i < Images.Size; ++i) {
        if (image == Images.pData[i]) {
            return;
        }
    }
    Images.PushBack(img);
}
}
}
}   // namespace ns_Scaleform_Render_TextLayout_Builder_AddImage

// @f4 0x1423e6350  Scaleform/render/Render_TextLayout.cpp:221
namespace ns_Scaleform_Render_TextLayout_Builder_AddRefCntData {
// src: Scaleform GFx 4.3.28, Src/Render/Render_TextLayout.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// Note: __forceinline is the library's own SF_INLINE (Kernel/SF_Types.h:388) on recordData (render/render_textlayout.cpp:151).
// src: PC_PDB_2019 0x1423e6350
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
    UPInt GetSize() const
    {
        return Size;
    }
    const T& operator [] (UPInt i) const { return Data[i]; }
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
class Image;
}}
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
class Font;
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
    };
    struct CursorRecord
    {
    };
    struct ImageRecord
    {
    };
    struct RefCntDataRecord
    {
        UByte           Tag;
        UByte           Flags;
        RefCountImpl*   pData;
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
        void AddRefCntData(RefCountImpl*);
    private:
        void recordData(const UByte* data);
        TextFieldParam  Param;
        RectF           Bounds;
        RectF           ClipBox;
        ArrayStaticBuffPOD<UByte,   StaticDataSize>     Data;
        ArrayStaticBuffPOD<Font*,   StaticFontSize>     Fonts;
        ArrayStaticBuffPOD<Image*,  StaticImageSize>    Images;
        ArrayStaticBuffPOD<RefCountImpl*, StaticRefCntSize> RefCntData;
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
void TextLayout::Builder::AddRefCntData(RefCountImpl* p)
{
    RefCntDataRecord rec = { Record_RefCntData, 0, p };
    recordData((const UByte*)&rec);
    for(UPInt i = 0; i < RefCntData.GetSize(); ++i)
    {
        if (p == RefCntData[i])
            return;
    }
    RefCntData.PushBack(p);
}
}}
}   // namespace ns_Scaleform_Render_TextLayout_Builder_AddRefCntData

// @f4 0x1423e6490  Scaleform/render/Render_TextLayout.cpp:179
namespace ns_Scaleform_Render_TextLayout_Builder_AddText {
namespace Scaleform {
namespace UTF8Util {
unsigned long DecodeNextChar_Advance0(const char**);
inline unsigned long DecodeNextChar(const char** cursor) {
    const unsigned long code = DecodeNextChar_Advance0(cursor);
    if (!code)
        --*cursor;
    return code;
}
}
class MemoryHeap;
class RefCountImpl;
template<class T, int N, int Stat> class ArrayStaticBuffPOD {
    MemoryHeap* pHeap;
    size_t Size, Reserved;
    T Static[N];
    T* Data;
public:
    void PushBack(const T& value);
};
namespace Render {
class Image;
class Font {
public:
    virtual ~Font();
    virtual const char* GetName() const;
    virtual int GetGlyphIndex(unsigned short code);
    virtual float GetAdvance(unsigned glyphIndex) const;
};
struct TextFieldParam { unsigned char storage[64]; };
template<class T> struct Rect { T x1, y1, x2, y2; };
class TextLayout {
    struct RecordChar {
        unsigned char Type, Flags;
        unsigned short GlyphIndex;
        float Advance;
    };
public:
    class Builder {
        TextFieldParam Param;
        Rect<float> Bounds, ClipBox;
        ArrayStaticBuffPOD<unsigned char, 1024, 2> Data;
        ArrayStaticBuffPOD<Font*, 32, 2> Fonts;
        ArrayStaticBuffPOD<Image*, 32, 2> Images;
        ArrayStaticBuffPOD<RefCountImpl*, 32, 2> RefCntData;
        Font* LastFont;
        float LastScale;
    public:
        void AddChar(unsigned glyph, float advance, bool invisible = false,
                     bool fauxBold = false, bool fauxItalic = false) {
            RecordChar record = {
                0, static_cast<unsigned char>((invisible ? 1 : 0) | (fauxBold ? 2 : 0) | (fauxItalic ? 4 : 0)),
                static_cast<unsigned short>(glyph), advance
            };
            const unsigned char* bytes = reinterpret_cast<const unsigned char*>(&record);
            for (unsigned n = sizeof(record); n; --n)
                Data.PushBack(*bytes++);
        }
        void AddText(const char* utfStr);
    };
};

// src: PC_PDB_2019 0x1423e6490
void TextLayout::Builder::AddText(const char* utfStr) {
    while (unsigned long code = UTF8Util::DecodeNextChar(&utfStr)) {
        int glyph = LastFont->GetGlyphIndex(static_cast<unsigned short>(code));
        // Q14: Keep the font's advance before scaling it for the layout.
        float advance = LastFont->GetAdvance(glyph);
        AddChar(glyph, advance * LastScale);
    }
}
}
}
}   // namespace ns_Scaleform_Render_TextLayout_Builder_AddText

// @f4 0x1423e65c0  Scaleform/render/Render_TextLayout.cpp:192
namespace ns_Scaleform_Render_TextLayout_Builder_ChangeColor {
// src: PC_PDB_2019 0x1423e65c0
// Scaleform::Render::TextLayout::Builder::ChangeColor: appends an 8-byte
// color record (type 1 followed by the color) to the builder's byte buffer.

void Scaleform_ArrayStaticBuffPOD_unsigned_char_1024_2_PushBack(void *buffer, const unsigned char *value);

struct Builder
{
    unsigned char pad[0x60];
    unsigned char Data[1024 + 16];
    void ChangeColor(unsigned long color);
};

void Builder::ChangeColor(unsigned long color)
{
    unsigned int rec[2];
    rec[0] = 1;
    rec[1] = color;
    const unsigned char *p = reinterpret_cast<const unsigned char *>(rec);
    for (unsigned int n = 8; n != 0; --n, ++p)
    {
        Scaleform_ArrayStaticBuffPOD_unsigned_char_1024_2_PushBack(Data, p);
    }
}
}   // namespace ns_Scaleform_Render_TextLayout_Builder_ChangeColor

// @f4 0x1423e6620  Scaleform/render/Render_TextLayout.cpp:206
namespace ns_Scaleform_Render_TextLayout_Builder_ChangeFont {
// src: Scaleform GFx 4.3.28, Src/Render/Render_TextLayout.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// Note: __forceinline is the library's own SF_INLINE (Kernel/SF_Types.h:388) on recordData (render/render_textlayout.cpp:151).
// src: PC_PDB_2019 0x1423e6620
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
    UPInt GetSize() const
    {
        return Size;
    }
    const T& operator [] (UPInt i) const { return Data[i]; }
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
public:
     virtual ~RefCountImplCore();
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
namespace Scaleform {
class String
{
};
}
namespace Scaleform { namespace Render {
class Image;
}}
namespace Scaleform { namespace Render {
class FontCacheHandle;
struct TextureGlyph : public RefCountBase<TextureGlyph, Stat_Default_Mem>
{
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
class Font;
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
        UByte   Tag;
        UByte   Flags;
        UInt16  Filler;
        float   mSize;
        Font*   pFont;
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
        void ChangeFont(Font* f, float size);
    private:
        void recordData(const UByte* data);
        TextFieldParam  Param;
        RectF           Bounds;
        RectF           ClipBox;
        ArrayStaticBuffPOD<UByte,   StaticDataSize>     Data;
        ArrayStaticBuffPOD<Font*,   StaticFontSize>     Fonts;
        ArrayStaticBuffPOD<Image*,  StaticImageSize>    Images;
        ArrayStaticBuffPOD<RefCountImpl*, StaticRefCntSize> RefCntData;
        Font*                                           LastFont;
        float                                           LastScale;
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
class GlyphRaster : public RefCountBaseNTS<GlyphRaster, StatRender_Font_Mem>
{
};
class GlyphShape : public ShapeDataPacked<ArrayLH_POD<UByte> >
{
};
class Font : public RefCountBase<Font, StatRender_Font_Mem>
{
public:
    virtual const char* GetName() const = 0;
    virtual int    GetGlyphIndex(UInt16 code) = 0;
    virtual float  GetAdvance(unsigned glyphIndex) const = 0;
    virtual float  GetKerningAdjustment(unsigned lastCode, unsigned thisCode) const = 0;
    virtual float  GetGlyphWidth(unsigned glyphIndex) const = 0;
    virtual float  GetGlyphHeight(unsigned glyphIndex) const = 0;
    virtual RectF& GetGlyphBounds(unsigned glyphIndex, RectF* prect) const = 0;
    virtual bool IsHintedVectorGlyph(unsigned glyphIndex, unsigned hintedSize) const;
    virtual bool IsHintedRasterGlyph(unsigned glyphIndex, unsigned hintedSize) const;
    virtual const TextureGlyph* GetTextureGlyph(unsigned glyphIndex) const ;
    virtual void*       GetTextureGlyphData() const ;
    virtual void        SetTextureGlyphData(void*) ;
    virtual float GetTextureGlyphHeight() const ;
    virtual const ShapeDataInterface* GetPermanentGlyphShape(unsigned glyphIndex) const = 0;
    virtual bool GetTemporaryGlyphShape(unsigned glyphIndex, unsigned hintedSize, GlyphShape* shape);
    virtual bool GetGlyphRaster(unsigned glyphIndex, unsigned hintedSize, GlyphRaster* raster);
    virtual int         GetCharValue(unsigned glyphIndex) const ;
    virtual unsigned    GetGlyphShapeCount() const ;
    virtual bool        HasVectorOrRasterGlyphs() const ;
    virtual String      GetCharRanges() const ;
    virtual float       GetNominalGlyphWidth() const  ;
    virtual float       GetNominalGlyphHeight() const ;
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
void TextLayout::Builder::ChangeFont(Font* f, float size)
{
    FontRecord rec = { Record_Font, 0, 0, size, f };
    recordData((const UByte*)&rec);
    LastFont = f;
    LastScale = size / f->GetNominalGlyphHeight();
    for(UPInt i = 0; i < Fonts.GetSize(); ++i)
    {
        if (f == Fonts[i])
            return;
    }
    Fonts.PushBack(f);
}
}}
}   // namespace ns_Scaleform_Render_TextLayout_Builder_ChangeFont

// @f4 0x1423e66f0  Scaleform/kernel/sf_array.h:457
namespace ns_Scaleform_ArrayBase_Clear_uchar_74 {
struct Buffer {
    void* data;
    uint64_t length;
    uint64_t capacity;
};

void Scaleform_ArrayDataBase_Reserve_uchar_74(Buffer* self, Buffer* other, uint64_t flag);

void Scaleform_ArrayBase_Clear_uchar_74(Buffer* self)
{
    if (self->length > 0 && (self->capacity & ~1ULL) > 0)
        Scaleform_ArrayDataBase_Reserve_uchar_74(self, self, 0);
    self->length = 0;
}
}   // namespace ns_Scaleform_ArrayBase_Clear_uchar_74

// @f4 0x1423e6740  Scaleform/render/Render_TextLayout.cpp:58
namespace ns_Scaleform_Render_TextLayout_Clear {
extern "C" void Scaleform_RefCountImpl_Release(void* self);
extern "C" void* Scaleform_Memory_pGlobalHeap;

struct TextLayout {
    uint8_t unk00[0x70];
    void* unk70;
    uint64_t Data_Data_Size;
    uint64_t unk80;
    uint8_t unk88[8];
    void** unk90;
    uint64_t unk98;
    void** unk_a0;
    uint64_t unk_a8;
    void** unk_b0;
    uint64_t unk_b8;
};

extern "C" void Scaleform_Render_TextLayout_Clear(TextLayout* self)
{
    uint64_t i = 0;
    if (self->unk98 > 0) {
        do {
            Scaleform_RefCountImpl_Release(self->unk90[i]);
            ++i;
        } while (i < self->unk98);
    }

    i = 0;
    if (self->unk_a8 > 0) {
        do {
            void* p = self->unk_a0[i];
            void** vtbl = *reinterpret_cast<void***>(p);
            reinterpret_cast<void(*)(void*)>(vtbl[2])(p);
            ++i;
        } while (i < self->unk_a8);
    }

    i = 0;
    if (self->unk_b8 > 0) {
        do {
            Scaleform_RefCountImpl_Release(self->unk_b0[i]);
            ++i;
        } while (i < self->unk_b8);
    }

    if (self->Data_Data_Size > 0 && (self->unk80 & ~1ULL) > 0) {
        void* p = self->unk70;
        if (p != nullptr) {
            void** vtbl = *reinterpret_cast<void***>(Scaleform_Memory_pGlobalHeap);
            reinterpret_cast<void(*)(void*, void*)>(vtbl[0xc])(Scaleform_Memory_pGlobalHeap, p);
            self->unk70 = nullptr;
        }
        self->unk80 = 0;
    }
    self->Data_Data_Size = 0;
}
}   // namespace ns_Scaleform_Render_TextLayout_Clear

// @f4 0x1423e6830  Scaleform/render/Render_TextLayout.cpp:71
namespace ns_Scaleform_Render_TextLayout_Create {
// src: Scaleform GFx 4.3.28, Src/Render/Render_TextLayout.cpp, TextLayout::Create
// src: PC_PDB_2019 0x1423e6830

extern "C" void* memcpy(void*, const void*, size_t);

namespace Scaleform {

typedef size_t UPInt;
typedef unsigned char UByte;
class MemoryHeap;

class RefCountVImpl {
public:
    virtual ~RefCountVImpl() {}
    void AddRef();
};
class RefCountImpl : public RefCountVImpl {};

template<class T, int SID> struct AllocatorLH_POD {};
struct ArrayDefaultPolicy
{
    ArrayDefaultPolicy() : Capacity(0) {}
    UPInt Capacity;
};

template<class T, class Allocator, class SizePolicy>
class ArrayData
{
public:
    T*         Data;
    UPInt      Size;
    SizePolicy Policy;
    void Resize(UPInt newSize);
};

template<class T, int SID, class SizePolicy = ArrayDefaultPolicy>
class ArrayLH_POD
{
public:
    typedef ArrayData<T, AllocatorLH_POD<T, SID>, SizePolicy> ArrayDataType;
    ArrayDataType Data;
    UPInt GetSize() const { return Data.Size; }
    void  Resize(UPInt newSize) { Data.Resize(newSize); }
    T& operator[](UPInt i) { return Data.Data[i]; }
    const T& operator[](UPInt i) const { return Data.Data[i]; }
};

template<class T, int StaticSize, int SID>
class ArrayStaticBuffPOD
{
public:
    UPInt GetSize() const { return Size; }
    const T& operator[](UPInt i) const { return Data[i]; }
    T& operator[](UPInt i) { return Data[i]; }
    MemoryHeap* pHeap;
    UPInt       Size;
    UPInt       Reserved;
    T           Static[StaticSize];
    T*          Data;
};

namespace Render {

template<class T>
class RectData
{
public:
    __declspec(align(16)) T x1;
    T y1, x2, y2;
};

template<class T> class Rect : public RectData<T>
{
public:
    using RectData<T>::x1;
    using RectData<T>::y1;
    using RectData<T>::x2;
    using RectData<T>::y2;
    Rect(const Rect& r) { x1 = r.x1; y1 = r.y1; x2 = r.x2; y2 = r.y2; }
    void SetRect(T a, T b, T c, T d) { x1 = a; y1 = b; x2 = c; y2 = d; }
    Rect& operator=(const Rect& r) { SetRect(r.x1, r.y1, r.x2, r.y2); return *this; }
};
typedef Rect<float> RectF;

struct TextFieldParam { char Raw[64]; };

class Font : public RefCountVImpl {};
class Image
{
public:
    virtual void f0();
    virtual void AddRef();
    virtual void Release();
};

class TextLayout
{
public:
    class Builder
    {
    public:
        TextFieldParam Param;
        RectF          Bounds;
        RectF          ClipBox;
        ArrayStaticBuffPOD<UByte, 1024, 2>      Data;
        ArrayStaticBuffPOD<Font*, 32, 2>        Fonts;
        ArrayStaticBuffPOD<Image*, 32, 2>       Images;
        ArrayStaticBuffPOD<RefCountImpl*, 32, 2> RefCntData;
    };

    void Create(const Builder& builder);

    char                       pad0[16];
    TextFieldParam             Param;
    RectF                      Bounds;
    RectF                      ClipBox;
    ArrayLH_POD<UByte, 74>     Data;
    UPInt                      DataSize;
    Font**                     pFonts;
    UPInt                      FontCount;
    Image**                    pImages;
    UPInt                      ImageCount;
    RefCountImpl**             pRefCntData;
    UPInt                      RefCntCount;
};

void TextLayout::Create(const Builder& builder)
{
    pFonts = 0; FontCount = 0;
    pImages = 0; ImageCount = 0;
    pRefCntData = 0; RefCntCount = 0;

    Bounds  = builder.Bounds;
    ClipBox = builder.ClipBox;
    Param   = builder.Param;

    DataSize = builder.Data.GetSize();
    UPInt fonts = (DataSize + sizeof(void*)-1) & ~(sizeof(void*)-1);
    UPInt total = fonts + (builder.Fonts.GetSize() + builder.Images.GetSize() + builder.RefCntData.GetSize()) * sizeof(void*);
    Data.Resize(total);
    UPInt off = fonts;
    if (builder.Fonts.GetSize())
    {
        pFonts = (Font**)(&Data[off]);
        FontCount = builder.Fonts.GetSize();
        off += FontCount * sizeof(void*);
    }
    if (builder.Images.GetSize())
    {
        pImages = (Image**)(&Data[off]);
        ImageCount = builder.Images.GetSize();
        off += ImageCount * sizeof(void*);
    }
    if (builder.RefCntData.GetSize())
    {
        pRefCntData = (RefCountImpl**)(&Data[off]);
        RefCntCount = builder.RefCntData.GetSize();
        off += RefCntCount * sizeof(void*);
    }

    if (builder.Data.GetSize())
        memcpy(&Data[0], &builder.Data[0], DataSize);

    if (pFonts)
        memcpy(pFonts, &builder.Fonts[0], FontCount * sizeof(void*));

    if (pImages)
        memcpy(pImages, &builder.Images[0], ImageCount * sizeof(void*));

    if (pRefCntData)
        memcpy(pRefCntData, &builder.RefCntData[0], RefCntCount * sizeof(void*));

    UPInt i;
    for(i = 0; i < FontCount; ++i)
        pFonts[i]->AddRef();

    for(i = 0; i < ImageCount; ++i)
        pImages[i]->AddRef();

    for(i = 0; i < RefCntCount; ++i)
        pRefCntData[i]->AddRef();
}

}}
}   // namespace ns_Scaleform_Render_TextLayout_Create

// @f4 0x1423e6b30  Scaleform/kernel/sf_arraystaticbuff.h:51
namespace ns_Scaleform_ArrayStaticBuffPOD_unsigned_char_1024_2_PushBack {
struct MemoryHeap {
    void (**vtbl)(void);
    __forceinline void* Alloc(size_t sz, const void* info) {
        return ((void* (*)(MemoryHeap*, size_t, const void*))vtbl[10])(this, sz, info);
    }
    __forceinline void* Realloc(void* p, size_t sz) {
        return ((void* (*)(MemoryHeap*, void*, size_t))vtbl[11])(this, p, sz);
    }
    __forceinline void* AllocAutoHeap(const void* thisPtr, size_t sz, const void* info) {
        return ((void* (*)(MemoryHeap*, const void*, size_t, const void*))vtbl[14])(this, thisPtr, sz, info);
    }
};

extern "C" extern MemoryHeap* Scaleform_Memory_pGlobalHeap;


struct ArrayStaticBuffPOD {
    MemoryHeap* pHeap;
    size_t Size;
    size_t Reserved;
    uint8_t StaticBuff[1024];
    uint8_t* Data;

    void PushBack(const uint8_t& val);
};

// src: PC_PDB_2019 0x1423e6b30
void ArrayStaticBuffPOD::PushBack(const uint8_t& val) {
    if (Size < 1024) {
        StaticBuff[Size++] = val;
        return;
    }
    if (Size == 1024) {
        Reserved *= 2;
        uint8_t* newData;
        if (pHeap) {
            newData = static_cast<uint8_t*>(pHeap->Alloc(Reserved * sizeof(uint8_t), 0));
        } else {
            newData = static_cast<uint8_t*>(Scaleform_Memory_pGlobalHeap->AllocAutoHeap(this, Reserved * sizeof(uint8_t), 0));
        }
        Data = newData;
        memcpy(newData, StaticBuff, sizeof(StaticBuff));
    } else if (Size >= Reserved) {
        Reserved *= 2;
        Data = static_cast<uint8_t*>(Scaleform_Memory_pGlobalHeap->Realloc(Data, Reserved * sizeof(uint8_t)));
    }
    Data[Size++] = val;
}
}   // namespace ns_Scaleform_ArrayStaticBuffPOD_unsigned_char_1024_2_PushBack

// @f4 0x1423e6c70  Scaleform/kernel/sf_arraystaticbuff.h:51
namespace ns_Scaleform_ArrayStaticBuffPOD_Scaleform_Render_Font_32_2_PushBack {
struct MemoryHeap {
    void (**vtbl)(void);
    __forceinline void* Alloc(size_t sz, const void* info) {
        return ((void* (*)(MemoryHeap*, size_t, const void*))vtbl[10])(this, sz, info);
    }
    __forceinline void* Realloc(void* p, size_t sz) {
        return ((void* (*)(MemoryHeap*, void*, size_t))vtbl[11])(this, p, sz);
    }
    __forceinline void* AllocAutoHeap(const void* thisPtr, size_t sz, const void* info) {
        return ((void* (*)(MemoryHeap*, const void*, size_t, const void*))vtbl[14])(this, thisPtr, sz, info);
    }
};

extern "C" extern MemoryHeap* Scaleform_Memory_pGlobalHeap;


typedef void* ElemT;
struct ArrayStaticBuffPOD {
    MemoryHeap* pHeap;
    size_t Size;
    size_t Reserved;
    ElemT StaticBuff[32];
    ElemT* Data;

    void PushBack(const ElemT& val);
};

// src: PC_PDB_2019 0x1423e6c70
void ArrayStaticBuffPOD::PushBack(const ElemT& val) {
    if (Size < 32) {
        StaticBuff[Size++] = val;
        return;
    }
    if (Size == 32) {
        Reserved *= 2;
        ElemT* newData;
        if (pHeap) {
            newData = static_cast<ElemT*>(pHeap->Alloc(Reserved * sizeof(ElemT), 0));
        } else {
            newData = static_cast<ElemT*>(Scaleform_Memory_pGlobalHeap->AllocAutoHeap(this, Reserved * sizeof(ElemT), 0));
        }
        Data = newData;
        memcpy(newData, StaticBuff, sizeof(StaticBuff));
    } else if (Size >= Reserved) {
        Reserved *= 2;
        Data = static_cast<ElemT*>(Scaleform_Memory_pGlobalHeap->Realloc(Data, Reserved * sizeof(ElemT)));
    }
    Data[Size++] = val;
}
}   // namespace ns_Scaleform_ArrayStaticBuffPOD_Scaleform_Render_Font_32_2_PushBack

// @f4 0x1423e6dc0  Scaleform/kernel/sf_arraystaticbuff.h:51
namespace ns_Scaleform_ArrayStaticBuffPOD_Scaleform_Render_Image_32_2_PushBack {
struct MemoryHeap {
    void (**vtbl)(void);
    __forceinline void* Alloc(size_t sz, const void* info) {
        return ((void* (*)(MemoryHeap*, size_t, const void*))vtbl[10])(this, sz, info);
    }
    __forceinline void* Realloc(void* p, size_t sz) {
        return ((void* (*)(MemoryHeap*, void*, size_t))vtbl[11])(this, p, sz);
    }
    __forceinline void* AllocAutoHeap(const void* thisPtr, size_t sz, const void* info) {
        return ((void* (*)(MemoryHeap*, const void*, size_t, const void*))vtbl[14])(this, thisPtr, sz, info);
    }
};

extern "C" extern MemoryHeap* Scaleform_Memory_pGlobalHeap;


typedef void* ElemT;
struct ArrayStaticBuffPOD {
    MemoryHeap* pHeap;
    size_t Size;
    size_t Reserved;
    ElemT StaticBuff[32];
    ElemT* Data;

    void PushBack(const ElemT& val);
};

// src: PC_PDB_2019 0x1423e6dc0
void ArrayStaticBuffPOD::PushBack(const ElemT& val) {
    if (Size < 32) {
        StaticBuff[Size++] = val;
        return;
    }
    if (Size == 32) {
        Reserved *= 2;
        ElemT* newData;
        if (pHeap) {
            newData = static_cast<ElemT*>(pHeap->Alloc(Reserved * sizeof(ElemT), 0));
        } else {
            newData = static_cast<ElemT*>(Scaleform_Memory_pGlobalHeap->AllocAutoHeap(this, Reserved * sizeof(ElemT), 0));
        }
        Data = newData;
        memcpy(newData, StaticBuff, sizeof(StaticBuff));
    } else if (Size >= Reserved) {
        Reserved *= 2;
        Data = static_cast<ElemT*>(Scaleform_Memory_pGlobalHeap->Realloc(Data, Reserved * sizeof(ElemT)));
    }
    Data[Size++] = val;
}
}   // namespace ns_Scaleform_ArrayStaticBuffPOD_Scaleform_Render_Image_32_2_PushBack

// @f4 0x1423e6f10  Scaleform/kernel/sf_arraystaticbuff.h:51
namespace ns_Scaleform_ArrayStaticBuffPOD_Scaleform_RefCountImpl_32_2_PushBack {
struct MemoryHeap {
    void (**vtbl)(void);
    __forceinline void* Alloc(size_t sz, const void* info) {
        return ((void* (*)(MemoryHeap*, size_t, const void*))vtbl[10])(this, sz, info);
    }
    __forceinline void* Realloc(void* p, size_t sz) {
        return ((void* (*)(MemoryHeap*, void*, size_t))vtbl[11])(this, p, sz);
    }
    __forceinline void* AllocAutoHeap(const void* thisPtr, size_t sz, const void* info) {
        return ((void* (*)(MemoryHeap*, const void*, size_t, const void*))vtbl[14])(this, thisPtr, sz, info);
    }
};

extern "C" extern MemoryHeap* Scaleform_Memory_pGlobalHeap;


typedef void* ElemT;
struct ArrayStaticBuffPOD {
    MemoryHeap* pHeap;
    size_t Size;
    size_t Reserved;
    ElemT StaticBuff[32];
    ElemT* Data;

    void PushBack(const ElemT& val);
};

// src: PC_PDB_2019 0x1423e6f10
void ArrayStaticBuffPOD::PushBack(const ElemT& val) {
    if (Size < 32) {
        StaticBuff[Size++] = val;
        return;
    }
    if (Size == 32) {
        Reserved *= 2;
        ElemT* newData;
        if (pHeap) {
            newData = static_cast<ElemT*>(pHeap->Alloc(Reserved * sizeof(ElemT), 0));
        } else {
            newData = static_cast<ElemT*>(Scaleform_Memory_pGlobalHeap->AllocAutoHeap(this, Reserved * sizeof(ElemT), 0));
        }
        Data = newData;
        memcpy(newData, StaticBuff, sizeof(StaticBuff));
    } else if (Size >= Reserved) {
        Reserved *= 2;
        Data = static_cast<ElemT*>(Scaleform_Memory_pGlobalHeap->Realloc(Data, Reserved * sizeof(ElemT)));
    }
    Data[Size++] = val;
}
}   // namespace ns_Scaleform_ArrayStaticBuffPOD_Scaleform_RefCountImpl_32_2_PushBack

// @f4 0x1423e7060  Scaleform/render/Render_TextLayout.cpp:129
namespace ns_Scaleform_Render_TextLayout_ReadNext {
extern "C" uint32_t TextLayout_RecordSizes[];

struct TextLayout {
    uint8_t unk00[0x70];
    uint8_t* data;
    uint8_t unk78[0x10];
    uint64_t size;
};

extern "C" uint64_t Scaleform_Render_TextLayout_ReadNext(TextLayout* self, uint64_t pos, uint8_t* rec)
{
    if (pos >= self->size) {
        return 0;
    }
    uint8_t* src = self->data;
    uint8_t c = src[pos];
    *rec = c;
    ++rec;
    ++pos;
    uint32_t count = TextLayout_RecordSizes[c] - 1;
    if (count != 0) {
        do {
            src = self->data;
            c = src[pos];
            *rec = c;
            ++pos;
            ++rec;
            --count;
        } while (count != 0);
    }
    return pos;
}
}   // namespace ns_Scaleform_Render_TextLayout_ReadNext

// @f4 0x1423e70c0  Scaleform/kernel/sf_allocator.h:158
namespace ns_Scaleform_AllocatorBaseLH_74_Realloc {
// src: Scaleform MemoryHeap (Realloc is virtual 0x58)
class MemoryHeap
{
public:
    virtual void Unk000();
    virtual void Unk001();
    virtual void Unk002();
    virtual void Unk003();
    virtual void Unk004();
    virtual void Unk005();
    virtual void Unk006();
    virtual void Unk007();
    virtual void Unk008();
    virtual void Unk009();
    virtual void Unk00A();    virtual void* Realloc(void* block, uint64_t newSize); // 0x58
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap; // Scaleform::Memory::pGlobalHeap

// Reasoned: Scaleform::Memory::Realloc on the global heap.
void* Scaleform_AllocatorBaseLH_74_Realloc(void* p, uint64_t newSize)
{
    return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize);
}
}   // namespace ns_Scaleform_AllocatorBaseLH_74_Realloc

// @f4 0x1423e7190  Scaleform/kernel/sf_array.h:234
namespace ns_Scaleform_ArrayData_Resize_uchar_74 {
struct ByteArray
{
    uint8_t* data;
    size_t size;
    size_t capacity;

    void Scaleform_ArrayData_Resize_uchar_74(size_t newSize);
};

void Scaleform_ArrayDataBase_Reserve_uchar_74(ByteArray* array, const void* heapOwner, size_t capacity);

void ByteArray::Scaleform_ArrayData_Resize_uchar_74(size_t newSize)
{
    if (newSize < size)
    {
        if (newSize < capacity / 2)
            Scaleform_ArrayDataBase_Reserve_uchar_74(this, this, newSize);
    }
    else if (newSize > capacity)
    {
        Scaleform_ArrayDataBase_Reserve_uchar_74(this, this, newSize + newSize / 4);
    }
    size = newSize;
}
}   // namespace ns_Scaleform_ArrayData_Resize_uchar_74

// @f4 0x1423e7210  Scaleform/kernel/sf_array.h:176
namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_uchar_74 {
extern "C" void Scaleform_ArrayDataBase_Reserve_uchar_74(void* self, void* alloc, size_t cap);
struct GArr {
    void* data;
    size_t size;
    size_t cap;
    void Scaleform_ArrayDataBase_ResizeNoConstruct_uchar_74(void* alloc, size_t newSize);
};
void GArr::Scaleform_ArrayDataBase_ResizeNoConstruct_uchar_74(void* pheapAddr, size_t newSize) {
    if (newSize < size) {
        if (newSize >= (cap >> 1)) {
            size = newSize;
            return;
        }
        Scaleform_ArrayDataBase_Reserve_uchar_74(this, pheapAddr, newSize);
    } else {
        if (newSize <= cap) {
            size = newSize;
            return;
        }
        Scaleform_ArrayDataBase_Reserve_uchar_74(this, pheapAddr, newSize + (newSize >> 2));
    }
    size = newSize;
}
}   // namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_uchar_74

// @f4 0x1423e7350  Scaleform/render/Render_TextLayout.cpp:152
namespace ns_Scaleform_Render_TextLayout_Builder_recordData {
namespace Scaleform
{
struct AllocInfo;

// src: reasoned from the heap allocation interface
class MemoryHeap
{
public:
    struct HeapDesc;
    struct LimitHandler;

    virtual ~MemoryHeap();
    virtual MemoryHeap* CreateHeap(const char* name, const HeapDesc& desc);
    virtual void SetLimitHandler(LimitHandler* handler);
    virtual void SetLimit(size_t limit);
    virtual void AddRef();
    virtual void Release();
    virtual void* AllocSysDirect(size_t size);
    virtual void FreeSysDirect(void* ptr, size_t size);
    virtual MemoryHeap* GetAllocHeap(const void* ptr);
    virtual void* Alloc(size_t size, const AllocInfo* info);
    virtual void* Alloc(size_t size, size_t alignment, const AllocInfo* info);
    virtual void* Realloc(void* ptr, size_t size);
    virtual void Free(void* ptr);
    virtual size_t GetUsableSize(const void* ptr);
    virtual void* AllocAutoHeap(const void* owner, size_t size, const AllocInfo* info);
};
}

extern "C" Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;
extern "C" const unsigned TextLayout_RecordSizes[];

namespace Scaleform
{
class RefCountImpl;

// src: PC_PDB_2019 0x1423e7350 (array type)
// src: reasoned member names from inline and heap buffer growth
template <class T, size_t StaticSize, size_t GrowFactor>
class ArrayStaticBuffPOD
{
public:
    void PushBack(const T& value)
    {
        if (Size < StaticSize)
        {
            StaticData[Size] = value;
        }
        else
        {
            if (Size == StaticSize)
            {
                Capacity *= GrowFactor;
                T* newData = static_cast<T*>(
                    Heap ? Heap->Alloc(Capacity * sizeof(T), nullptr)
                         : Scaleform_Memory_pGlobalHeap->AllocAutoHeap(this, Capacity * sizeof(T), nullptr));
                DynamicData = newData;
                memcpy(newData, StaticData, sizeof(StaticData));
            }
            else if (Size >= Capacity)
            {
                Capacity *= GrowFactor;
                DynamicData = static_cast<T*>(
                    Scaleform_Memory_pGlobalHeap->Realloc(DynamicData, Capacity * sizeof(T)));
            }
            DynamicData[Size] = value;
        }
        ++Size;
    }

private:
    MemoryHeap* Heap;
    size_t Size;
    size_t Capacity;
    T StaticData[StaticSize];
    T* DynamicData;
};

namespace Render
{
class Font;
class Image;
class FontCacheHandle;

// src: reasoned from the glyph and shadow parameters
struct GlyphParam
{
    FontCacheHandle* Font;
    unsigned short GlyphIndex;
    unsigned short FontSize;
    unsigned short Flags;
    unsigned short BlurX;
    unsigned short BlurY;
    unsigned short BlurStrength;
};

struct TextFieldParam
{
    GlyphParam TextParam;
    GlyphParam ShadowParam;
    unsigned ShadowColor;
    float ShadowOffsetX;
    float ShadowOffsetY;
};

// src: reasoned coordinate names for the layout rectangle
template <class T>
struct Rect
{
    T x1;
    T y1;
    T x2;
    T y2;
};

// src: PC_PDB_2019 0x1423e7350
class TextLayout
{
public:
    class Builder
    {
        TextFieldParam Param;
        Rect<float> Bounds;
        Rect<float> ClipBox;
        ArrayStaticBuffPOD<unsigned char, 1024, 2> Data;
        ArrayStaticBuffPOD<Font*, 32, 2> Fonts;
        ArrayStaticBuffPOD<Image*, 32, 2> Images;
        ArrayStaticBuffPOD<RefCountImpl*, 32, 2> RefCntData;
        Font* LastFont;
        float LastScale;

        void recordData(const unsigned char* data);
    };
};

// src: PC_PDB_2019 0x1423e7350
void TextLayout::Builder::recordData(const unsigned char* data)
{
    unsigned size = TextLayout_RecordSizes[*data];
    while (size--)
        Data.PushBack(*data++);
}
}
}
}   // namespace ns_Scaleform_Render_TextLayout_Builder_recordData
