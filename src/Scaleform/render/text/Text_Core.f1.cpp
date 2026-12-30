// Functions of Scaleform/render/text/Text_Core in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x14226f220  Scaleform/render/text/Text_Core.cpp:389
namespace ns_Scaleform_Render_Text_TextFormat_HashFunctor_CalcHash {
namespace Scaleform {

class String {
public:
    struct DataDesc {
        size_t Size;
        volatile int RefCount;
        char Data[1];
    };

    uintptr_t HeapTypeBits;

    DataDesc* GetData() const {
        return reinterpret_cast<DataDesc*>(HeapTypeBits & ~static_cast<uintptr_t>(3));
    }

    const char* ToCStr() const {
        return GetData()->Data;
    }

    size_t GetSize() const {
        return GetData()->Size & static_cast<size_t>(0x7FFFFFFFFFFFFFFFULL);
    }

    size_t GetLength() const;
    static size_t BernsteinHashFunctionCIS(const void* pdataIn, size_t size, size_t seed = 5381);
};

namespace Render {
namespace Text {

class HTMLImageTagDesc {
public:
    size_t GetHash() const;
};

class TextFormat {
public:
    uint8_t pad00[0x10];
    String FontList;
    uint8_t pad18[0x08];
    String Url;
    uint8_t pad28[0x08];
    HTMLImageTagDesc* pImageDesc;
    void* pFontHandle;
    uint32_t ColorV;
    int16_t LetterSpacing;
    uint16_t FontSize;
    uint8_t FormatFlags;
    uint8_t pad49;
    uint16_t PresentMask;

    bool IsColorSet() const { return (PresentMask & 0x0001) != 0; }
    bool IsLetterSpacingSet() const { return (PresentMask & 0x0002) != 0; }
    bool IsFontListSet() const { return (PresentMask & 0x0004) != 0; }
    bool IsFontSizeSet() const { return (PresentMask & 0x0008) != 0; }
    bool IsImageDescSet() const { return (PresentMask & 0x0200) != 0; }
    bool IsAlphaSet() const { return (PresentMask & 0x0400) != 0; }

    struct HashFunctor {
        static size_t CalcHash(const TextFormat& data);
    };
};

// src: PC_PDB_2019 0x14226f220
size_t TextFormat::HashFunctor::CalcHash(const TextFormat& data) {
    uint64_t v[4];
    v[0] = 0;
    v[1] = 0;
    v[2] = 0;
    v[3] = 0;

    if (data.IsColorSet() || data.IsAlphaSet()) {
        v[0] = data.ColorV;
    }
    if (data.IsLetterSpacingSet()) {
        v[1] = static_cast<int64_t>(data.LetterSpacing);
    }
    if (data.IsFontSizeSet()) {
        v[1] |= static_cast<uint64_t>(data.FontSize) << 16;
    }
    v[0] |= static_cast<uint64_t>(data.FormatFlags) << 24;
    v[1] |= static_cast<uint64_t>(data.PresentMask) << 24;
    if (data.pFontHandle != NULL) {
        v[2] = 1;
    }
    if (data.IsImageDescSet() && data.pImageDesc != NULL) {
        v[3] = data.pImageDesc->GetHash();
    }

    size_t i = sizeof(v);
    size_t hash = 5381;
    const uint8_t* p = reinterpret_cast<const uint8_t*>(v);
    while (i) {
        --i;
        hash = hash * 65599 + p[i];
    }

    if (data.IsFontListSet()) {
        hash ^= String::BernsteinHashFunctionCIS(data.FontList.ToCStr(), data.FontList.GetSize(), 5381);
    }
    if ((data.PresentMask & 0x0100) && data.Url.GetLength() != 0) {
        hash ^= String::BernsteinHashFunctionCIS(data.Url.ToCStr(), data.Url.GetSize(), 5381);
    }

    return hash;
}

} // namespace Text
} // namespace Render
} // namespace Scaleform
}   // namespace ns_Scaleform_Render_Text_TextFormat_HashFunctor_CalcHash

// @f4 0x14226fa00  Scaleform/render/text/Text_Core.cpp:24
namespace ns_Scaleform_Render_Text_HTMLImageTagDesc_GetHash {
// src: Scaleform GFx 4.3.28, Src/Render/Text/Text_Core.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x14226fa00
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef UInt8               UByte;
typedef long                SInt32;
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
}
namespace Scaleform {
template<class T>
struct ListNode
{
};
}
namespace Scaleform {
class MemoryHeap : public ListNode<MemoryHeap>
{
};
}
namespace Scaleform {
struct MemAddressStub { };
typedef MemAddressStub* MemAddressPtr;
}
namespace Scaleform {
class RefCountImplCore
{
};
class RefCountNTSImplCore
{
protected:
    mutable int    RefCount;
public:
     virtual ~RefCountNTSImplCore();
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
class RefCountBaseNTS : public RefCountBaseStatImpl<RefCountNTSImpl, Stat>
{
};
template<class C>
class Ptr
{
};
}
namespace Scaleform {
template<int SID = Stat_Default_Mem>
class AllocatorBaseLH
{
};
template<class T>
class ConstructorMov
{
};
}
namespace Scaleform {
class String
{
protected:
    enum FlagConstants
    {
        Flag_LengthIsSizeShift   = (sizeof(UPInt)*8 - 1)
    };
    struct DataDesc
    {
        UPInt   Size;
        SInt32 RefCount;
        char    Data[1];
        static UPInt GetLengthFlagBit()     { return UPInt(1) << Flag_LengthIsSizeShift; }
        UPInt       GetSize() const         { return Size & ~GetLengthFlagBit() ; }
    };
    enum HeapType
    {
        HT_Global   = 0,
        HT_Local    = 1,
        HT_Dynamic  = 2,
        HT_Mask     = 3
    };
    union {
        DataDesc* pData;
        UPInt     HeapTypeBits;
    };
    typedef union {
        DataDesc* pData;
        UPInt     HeapTypeBits;
    } DataDescUnion;
    inline DataDesc*   GetData() const
    {
        DataDescUnion u;
        u.pData    = pData;
        u.HeapTypeBits = (u.HeapTypeBits & ~(UPInt)HT_Mask);
        return u.pData;
    }
public:
    operator const char*() const        { return GetData()->Data; }
    const char* ToCStr() const          { return GetData()->Data; }
    UPInt       GetSize() const         { return GetData()->GetSize() ; }
    static UPInt __stdcall BernsteinHashFunctionCIS(const void* pdataIn, UPInt size, UPInt seed = 5381);
};
class StringLH : public String
{
};
}
namespace Scaleform { namespace Render {
template <class T>
class RectData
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
template <typename T>
class Matrix2x4Data
{
};
template <typename T>
class Matrix2x4 : public Matrix2x4Data<T>
{
};
typedef Matrix2x4<float> Matrix2F;
template<>
class Matrix2x4Data<float>
{
public:
    static const unsigned Rows = 2;
    __declspec(align(16)) float M[Rows][4];
};
}}
namespace Scaleform { namespace Render {
class Image;
}}
namespace Scaleform {
template<class C>
class FixedSizeHash
{
public:
    static inline UPInt SDBM_Hash(const void* data_in, UPInt size, UPInt seed = 5381)
    {
        const UByte* data = (const UByte*) data_in;
        UPInt        h = seed;
        while (size > 0)
        {
            size--;
            h = (h << 16) + (h << 6) - h + (UPInt)data[size];
        }
        return h;
    }
};
}
namespace Scaleform {
namespace Render {
namespace Text {
struct ImageDesc : public RefCountBaseNTS<ImageDesc, StatRender_Text_Mem>
{
    typedef Matrix2F   MatrixType;
    Ptr<Image>              pImage;
    float                   BaseLineX, BaseLineY;
    float                   ScreenWidth, ScreenHeight;
    MatrixType              Matrix;
};
struct HTMLImageTagDesc : public ImageDesc
{
    StringLH    Url;
    StringLH    Id;
    int         VSpace, HSpace;
    unsigned    ParaId;
    UByte     Alignment;
    UPInt GetHash() const;
};
}}}
namespace Scaleform {
namespace Render {
namespace Text {
UPInt HTMLImageTagDesc::GetHash() const
{
    UPInt v[] = { 0, 0, 0, 0};
    v[0] = VSpace;
    v[1] = HSpace;
    v[2] = ParaId;
    v[3] = Alignment;
    UPInt hash = FixedSizeHash<int>::SDBM_Hash(&v, sizeof(v));
    hash ^= String::BernsteinHashFunctionCIS(Url, Url.GetSize());
    hash ^= String::BernsteinHashFunctionCIS(Id.ToCStr(), Id.GetSize());
    return hash;
}
}}}
}   // namespace ns_Scaleform_Render_Text_HTMLImageTagDesc_GetHash
