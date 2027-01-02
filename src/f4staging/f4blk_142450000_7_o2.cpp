// src/f4staging/f4blk_142450000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <windows.h>

// @f4 0x142457020
namespace f4m_142457020 {
// Scaleform::ArrayData<Scaleform::GFx::Text::CSSToken<wchar_t>,
//     Scaleform::AllocatorGH<Scaleform::GFx::Text::CSSToken<wchar_t>, 2>,
//     Scaleform::ArrayDefaultPolicy>::Resize
// src: PDB 1.10.155

namespace Scaleform
{
    struct ArrayDefaultPolicy
    {
    };

    template <class T, int Alignment>
    struct AllocatorGH
    {
    };

    namespace GFx
    {
        namespace Text
        {
            template <class T>
            struct CSSToken
            {
                int Type;
                const T* pData;
                size_t Size;

                CSSToken() : Type(11), pData(0), Size(0) { }
            };
        }
    }

    template <class T, class Allocator, class SizePolicy>
    struct ArrayDataBase
    {
        void Reserve(const void* pdata, size_t size);

        T* pData;
        size_t Size;
        size_t Capacity;
    };

    template <class T, class Allocator, class SizePolicy = ArrayDefaultPolicy>
    struct ArrayData : public ArrayDataBase<T, Allocator, SizePolicy>
    {
        void Resize(size_t newSize);
    };
}

typedef Scaleform::GFx::Text::CSSToken<wchar_t> CSSTokenWide;
typedef Scaleform::AllocatorGH<CSSTokenWide, 2> CSSTokenAllocator;
typedef Scaleform::ArrayData<CSSTokenWide, CSSTokenAllocator, Scaleform::ArrayDefaultPolicy> CSSTokenArray;

void FUN_142457020(CSSTokenArray* self, size_t newSize)
{
    size_t oldSize = self->Size;

    if (newSize < oldSize)
    {
        if (newSize < (self->Capacity >> 1))
            self->Reserve(self, newSize);
    }
    else if (newSize > self->Capacity)
    {
        self->Reserve(self, newSize + (newSize >> 2));
    }

    self->Size = newSize;

    if (newSize > oldSize)
    {
        CSSTokenWide* p = self->pData + oldSize;
        for (size_t count = newSize - oldSize; count != 0; --count)
        {
            if (p)
                new (p) CSSTokenWide();
            ++p;
        }
    }
}
}   // namespace f4m_142457020

// @f4 0x1424570b0
namespace f4m_1424570b0 {
extern "C" void FUN_142456e60(void* self, void* alloc, size_t cap);
struct GArr {
    void* data;
    size_t size;
    size_t cap;
    void FUN_1424570b0(void* alloc, size_t newSize);
};
void GArr::FUN_1424570b0(void* alloc, size_t newSize) {
    if (newSize < size) {
        if (newSize >= (cap >> 1)) {
            size = newSize;
            return;
        }
        FUN_142456e60(this, alloc, newSize);
    } else {
        if (newSize <= cap) {
            size = newSize;
            return;
        }
        FUN_142456e60(this, alloc, newSize + (newSize >> 2));
    }
    size = newSize;
}
}   // namespace f4m_1424570b0

// @f4 0x142457110
namespace f4m_142457110 {
extern "C" void FUN_142456f00(void* self, void* alloc, size_t cap);
struct GArr {
    void* data;
    size_t size;
    size_t cap;
    void FUN_142457110(void* alloc, size_t newSize);
};
void GArr::FUN_142457110(void* alloc, size_t newSize) {
    if (newSize < size) {
        if (newSize >= (cap >> 1)) {
            size = newSize;
            return;
        }
        FUN_142456f00(this, alloc, newSize);
    } else {
        if (newSize <= cap) {
            size = newSize;
            return;
        }
        FUN_142456f00(this, alloc, newSize + (newSize >> 2));
    }
    size = newSize;
}
}   // namespace f4m_142457110

// @f4 0x142457170
namespace f4m_142457170 {
#pragma pack(push, 4)
struct StringData_142457170
{
    uint64_t lengthAndFlags;    // 0x00
    char chars[1];              // 0x0c in original; see below
};
#pragma pack(pop)

struct StringData2_142457170
{
    uint64_t lengthAndFlags;    // 0x00
    uint32_t extra;             // 0x08
    char chars[1];              // 0x0c
};

struct StringRef_142457170
{
    uintptr_t bits;
};

struct Part_142457170 { uint64_t v; };

void FUN_142123730(Part_142457170* dst, const StringRef_142457170* src);
uint64_t FUN_142124600(const char* chars, uint64_t length, uint32_t seed);

struct Key_142457170
{
    int32_t type;               // 0x00
    Part_142457170 name;        // 0x08
    int64_t hash;               // 0x10

    void FUN_142457170(int32_t t, const StringRef_142457170& s);
};

void Key_142457170::FUN_142457170(int32_t t, const StringRef_142457170& s)
{
    type = t;
    FUN_142123730(&name, &s);
    const StringData2_142457170* data = (const StringData2_142457170*)(s.bits & ~(uintptr_t)3);
    int64_t h = FUN_142124600(data->chars, data->lengthAndFlags & 0x7fffffffffffffffULL, 0x1505);
    hash = (int64_t)type + h;
}
}   // namespace f4m_142457170

// @f4 0x1424571f0
namespace f4m_1424571f0 {
// src: Scaleform GFx 4.3.28, Src/GFx/Text/Text_StyleSheet.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x1424571f0
namespace Scaleform {
typedef size_t              UPInt;
typedef ptrdiff_t           SPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef UInt8               UByte;
typedef long                SInt32;
}
inline void*   operator new        (Scaleform::UPInt n, void *ptr)   ;
inline void    operator delete     (void *ptr, void *ptr2)           ;
namespace Scaleform {
struct AtomicOpsRawBase
{
};
struct AtomicOpsRaw_4ByteImpl : public AtomicOpsRawBase
{
    typedef LONG T;
    typedef T* InterlockTPtr;
    inline static T     ExchangeAdd_NoSync(T* p, T val)         { return _InterlockedExchangeAdd((InterlockTPtr)p, val); }
};
template<class O>
struct AtomicOpsRaw_DefImpl : public O
{
};
template<int size>
struct AtomicOpsRaw : public AtomicOpsRawBase { };
template<>
struct AtomicOpsRaw<4> : public AtomicOpsRaw_DefImpl<AtomicOpsRaw_4ByteImpl>
{
};
template<class C>
class AtomicOps
{
    typedef AtomicOpsRaw<sizeof(C)>       Ops;
    typedef typename Ops::T               T;
    typedef typename Ops::T*     PT;
    union C2T_union { C c; T t; };
public:
    inline static C     ExchangeAdd_NoSync(C* p, C val)        { C2T_union u; u.c = val; u.t = Ops::ExchangeAdd_NoSync((PT)p, u.t); return u.c; }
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
class SysAllocBase
{
};
class SysAllocPaged : public SysAllocBase
{
};
}
namespace Scaleform {
struct AllocInfo
{
    unsigned    StatId;
    AllocInfo(unsigned statId, const char*, unsigned) : StatId(statId)
    { }
};
}
namespace Scaleform {
class MemoryHeap : public ListNode<MemoryHeap>
{
public:
    struct HeapDesc
    {
    };
    struct LimitHandler
    {
    };
protected:
    virtual ~MemoryHeap() ;
public:
    virtual void CreateArena(UPInt arena, SysAllocPaged* sysAlloc) = 0;
    virtual void DestroyArena(UPInt arena) = 0;
    virtual bool ArenaIsEmpty(UPInt arena) = 0;
    virtual MemoryHeap* CreateHeap(const char* name,
                                   const HeapDesc& desc) = 0;
    virtual void    SetLimitHandler(LimitHandler* handler) = 0;
    virtual void    SetLimit(UPInt newLimit) = 0;
    virtual void    AddRef() = 0;
    virtual void    Release() = 0;
    virtual void*   Alloc(UPInt size, const AllocInfo* info = 0) = 0;
    virtual void*   Alloc(UPInt size, UPInt align, const AllocInfo* info = 0) = 0;
    virtual void*   Realloc(void* oldPtr, UPInt newSize) = 0;
    virtual void    Free(void* ptr) = 0;
    virtual void*   AllocAutoHeap(const void *thisPtr, UPInt size,
                                  const AllocInfo* info = 0) = 0;
    virtual void*   AllocAutoHeap(const void *thisPtr, UPInt size, UPInt align,
                                  const AllocInfo* info = 0) = 0;
};
}
namespace Scaleform {
class MemoryHeap;
}
extern Scaleform::MemoryHeap* DAT_146577eb0;
namespace Scaleform {
class Memory
{
public:
    static void* __stdcall Alloc(UPInt size)                                       ;
    static void* __stdcall AllocAutoHeap(const void *p, UPInt size, const AllocInfo& info)              { return DAT_146577eb0->AllocAutoHeap(p, size, &info); }
    static void         __stdcall Free(void *p)                    { return DAT_146577eb0->Free(p); }
    static MemoryHeap*  __stdcall GetHeapByAddress(const void* p)  ;
};
struct MemAddressStub { };
typedef MemAddressStub* MemAddressPtr;
template<int Stat>
class NewOverrideBase
{
public:
     void* operator new(UPInt sz, Scaleform::MemoryHeap* heap) ;            void operator delete(void *p, Scaleform::MemoryHeap*) ;
};
}
namespace Scaleform {
template<int SID = Stat_Default_Mem>
class AllocatorBaseLH
{
public:
    enum { StatId = SID };
    static void*   Alloc(const void* pheapAddr, UPInt size, const char*, unsigned)
    {
        return Memory::AllocAutoHeap(pheapAddr, size, AllocInfo(StatId, 0, 0));
    }
    static void Free(void *p)
    {
        Memory::Free(p);
    }
};
template<int SID = Stat_Default_Mem>
class AllocatorBaseDH
{
};
template<int SID = Stat_Default_Mem>
class AllocatorBaseGH
{
};
template<class T>
class ConstructorMov
{
};
template<class T, int SID = Stat_Default_Mem> struct AllocatorGH     : AllocatorBaseGH<SID>, ConstructorMov<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH     : AllocatorBaseLH<SID>, ConstructorMov<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorDH     : AllocatorBaseDH<SID>, ConstructorMov<T> {};
}
namespace Scaleform {
struct ArrayDefaultPolicy
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
    typedef T                                           ValueType;
};
template<class T, class Allocator, class SizePolicy> struct ArrayData :
ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class ArrayData> class ArrayBase
{
public:
    typedef typename ArrayData::ValueType       ValueType;
    void    PushBack(const ValueType& val);
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class Array : public ArrayBase<ArrayData<T, AllocatorGH<T, SID>, SizePolicy> >
{
};
}
namespace Scaleform {
namespace UTF8Util
{
    UPInt    __stdcall DecodeStringSafe(wchar_t *pbuff, UPInt buffLen, const char* putf8str, SPInt bytesLen = -1);
}
}
namespace Scaleform { namespace Alg {
inline UByte UpperBit(UPInt val);
}}
namespace Scaleform {
class String
{
protected:
    struct DataDesc
    {
        UPInt   Size;
        SInt32 RefCount;
        void    Release()
        {
            if ((AtomicOps<SInt32>::ExchangeAdd_NoSync(&RefCount, -1) - 1) == 0)
                Scaleform::Memory::Free((this));
        }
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
    ~String()
    {
        GetData()->Release();
    }
    void        AppendString(const wchar_t* pstr, SPInt len = -1);
};
class StringLH : public String
{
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
}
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
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSetBase
{
    enum { HashMinSize = 8 };
public:
    typedef HashSetBase<C, HashF, AltHashF, Allocator, Entry>    SelfType;
    HashSetBase() : pTable(0)                       {   }
    void Clear();
    template<class CRef>
    inline void Add(void* pmemAddr, const CRef& key)
    {
        UPInt hashValue = HashF()(key);
        add(pmemAddr, key, hashValue);
    }
    void CheckExpand(void* pmemAddr)
    {
        if (pTable == 0)
        {
            setRawCapacity(pmemAddr, HashMinSize);
        }
        else if (pTable->EntryCount * 5 > (pTable->SizeMask + 1) * 4)
        {
            setRawCapacity(pmemAddr, (pTable->SizeMask + 1) * 2);
        }
    }
private:
    template<class CRef>
    void add(void* pmemAddr, const CRef& key, UPInt hashValue)
    {
        CheckExpand(pmemAddr);
        hashValue &= pTable->SizeMask;
        pTable->EntryCount++;
        SPInt   index        = hashValue;
        Entry*  naturalEntry = &(E(index));
        if (naturalEntry->IsEmpty())
        {
            new (naturalEntry) Entry(key, -1);
        }
        else
        {
            SPInt blankIndex = index;
            do {
                blankIndex = (blankIndex + 1) & pTable->SizeMask;
            } while(!E(blankIndex).IsEmpty());
            Entry*  blankEntry = &E(blankIndex);
            if (naturalEntry->GetCachedHash(pTable->SizeMask) == (UPInt)index)
            {
                new (blankEntry) Entry(*naturalEntry);
                naturalEntry->Value       = key;
                naturalEntry->NextInChain = blankIndex;
            }
            else
            {
                SPInt collidedIndex = naturalEntry->GetCachedHash(pTable->SizeMask);
                for (;;)
                {
                    Entry*  e = &E(collidedIndex);
                    if (e->NextInChain == index)
                    {
                        new (blankEntry) Entry(*naturalEntry);
                        e->NextInChain = blankIndex;
                        break;
                    }
                    collidedIndex = e->NextInChain;
                }
                naturalEntry->Value       = key;
                naturalEntry->NextInChain = -1;
            }
        }
        naturalEntry->SetCachedHash(hashValue);
    }
    Entry& E(UPInt index)
    {
        return *(((Entry*) (pTable + 1)) + index);
    }
    void    setRawCapacity(void* pheapAddr, UPInt newSize)
    {
        if (newSize == 0)
        {
            Clear();
            return;
        }
        if (newSize < HashMinSize)
            newSize = HashMinSize;
        else
        {
            int bits = Alg::UpperBit(newSize-1) + 1;
            newSize = UPInt(1) << bits;
        }
        SelfType  newHash;
        newHash.pTable = (TableType*)
            Allocator::Alloc(
                pheapAddr,
                sizeof(TableType) + sizeof(Entry) * newSize,
                "Src/Kernel/SF_Hash.h", 850);
        newHash.pTable->EntryCount = 0;
        newHash.pTable->SizeMask = newSize - 1;
        UPInt i, n;
        for (i = 0; i < newSize; i++)
            newHash.E(i).NextInChain = -2;
        if (pTable)
        {
            for (i = 0, n = pTable->SizeMask; i <= n; i++)
            {
                Entry*  e = &E(i);
                if (e->IsEmpty() == false)
                {
                    newHash.Add(pheapAddr, e->Value);
                    e->Clear();
                }
            }
            Allocator::Free(pTable);
        }
        pTable = newHash.pTable;
        newHash.pTable = 0;
    }
    struct TableType
    {
        UPInt EntryCount;
        UPInt SizeMask;
    };
    TableType*  pTable;
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSet : public HashSetBase<C, HashF, AltHashF, Allocator, Entry>
{
public:
    typedef HashSetBase<C, HashF, AltHashF, Allocator, Entry> BaseType;
    template<class CRef>
    inline void Add(const CRef& key)
    {
        BaseType::Add(this, key);
    }
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         int SID = Stat_Default_Mem,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSetDH : public HashSetBase<C, HashF, AltHashF, AllocatorDH<C, SID>, Entry>
{
};
template<class C, class U, class HashF>
struct HashNode
{
    C   First;
    U   Second;
    struct NodeRef
    {
        NodeRef(const C& f, const U& s) ;
        inline UPInt GetHash() const            ;
    };
     HashNode(const NodeRef& src) ;
    inline UPInt GetHash() const           { return HashF()(First); }
    struct NodeHashF
    {
        template<class K>
        UPInt operator()(const K& data) const { return data.GetHash(); }
    };
    struct NodeAltHashF
    {
    };
};
template<class C, class HashF>
class HashsetNodeEntry
{
public:
    SPInt NextInChain;
    C     Value;
    HashsetNodeEntry(const C& key, SPInt next);
    bool    IsEmpty() const             { return NextInChain == -2;  }
    UPInt   GetCachedHash(UPInt maskValue) const  ;
    void    SetCachedHash(UPInt hashValue)        ;
    void    Clear()
    {
        Value.~C();
        NextInChain = -2;
    }
};
template<class C, class U,
         class HashF = FixedSizeHash<C>,
         class Allocator = AllocatorGH<C>,
         class HashNode = Scaleform::HashNode<C,U,HashF>,
         class Entry = HashsetCachedNodeEntry<HashNode, typename HashNode::NodeHashF>,
         class Container =  HashSet<HashNode, typename HashNode::NodeHashF,
             typename HashNode::NodeAltHashF, Allocator,
             Entry> >
class Hash
{
public:
    Container   mHash;
public:
    inline void    Add(const C& key, const U& value)
    {
        typename HashNode::NodeRef e(key, value);
        mHash.Add(e);
    }
};
template<class C, class U,
         class HashF = FixedSizeHash<C>,
         int SID = Stat_Default_Mem,
         class HashNode = Scaleform::HashNode<C,U,HashF>,
         class Entry = HashsetCachedNodeEntry<HashNode, typename HashNode::NodeHashF> >
class HashLH
    : public Hash<C, U, HashF, AllocatorLH<C, SID>, HashNode, Entry>
{
};
template<class C, class U, class HashF = FixedSizeHash<C>, int StatId = Stat_Default_Mem>
class HashUncachedLH
    : public HashLH<C, U, HashF, StatId, HashNode<C,U,HashF>,
                   HashsetNodeEntry<HashNode<C,U,HashF>, typename HashNode<C,U,HashF>::NodeHashF> >
{
};
}
namespace Scaleform {
namespace Render {
namespace Text {
class TextFormat : public NewOverrideBase<StatRender_Text_Mem>
{
};
}}}
namespace Scaleform {
namespace Render {
namespace Text {
struct Style : public NewOverrideBase<StatRender_Text_Mem>
{
    Style(MemoryHeap *pheap) ;
    void                Reset();
};
class StyleManagerBase
{
public:
    enum KeyType
    {
        CSS_Tag   = 0,
        CSS_Class = 1,
        CSS_None  = 2
    };
};
}}}
namespace Scaleform { namespace GFx {
enum StatMovieView
{
    StatMV_Default = StatGroup_GFxMovieView,
    StatMV_Mem,
      StatMV_MovieClip_Mem,
      StatMV_ActionScript_Mem,
          StatMV_ASString_Mem,
      StatMV_Text_Mem,
      StatMV_XML_Mem,
      StatMV_Other_Mem,
      StatMV_VM,
        StatMV_VM_VM_Mem,
        StatMV_VM_CallFrame_Mem,
        StatMV_VM_VTable_Mem,
        StatMV_VM_SlotInfo_Mem,
            StatMV_VM_SlotInfoHash_Mem,
        StatMV_VM_CTraits_Mem,
        StatMV_VM_Class_Mem,
        StatMV_VM_ITraits_Mem,
        StatMV_VM_Instance_Mem,
        StatMV_VM_AbcFile_Mem,
        StatMV_VM_AbcConstPool_Mem,
        StatMV_VM_VMAbcFile_Mem,
        StatMV_VM_Tracer_Mem,
    StatMV_Tks,
      StatMV_Advance_Tks,
        StatMV_Action_Tks,
          StatMV_Seek_Tks,
        StatMV_Timeline_Tks,
        StatMV_Input_Tks,
            StatMV_Mouse_Tks,
      StatMV_ScriptCommunication_Tks,
        StatMV_GetVariable_Tks,
        StatMV_SetVariable_Tks,
        StatMV_Invoke_Tks,
          StatMV_InvokeAction_Tks,
      StatMV_Display_Tks,
        StatMV_FontThrash_Tks,
        StatMV_GradientGen_Tks,
        StatMV_FontMiss_Tks,
    StatMV_Counters,
      StatMV_Invoke_Cnt,
      StatMV_MCAdvance_Cnt,
      StatMV_Tessellate_Cnt
};
}}
namespace Scaleform {
namespace GFx {
namespace Text {
using Render::Text::StyleManagerBase;
using Render::Text::Style;
struct StyleKey
{
    typedef StyleManagerBase::KeyType KeyType;
    KeyType     Type;
    StringLH    Value;
    UPInt       HashValue;
};
template<class C>
class StyleHashFunc
{
public:
    UPInt   operator() (const C &str) const
    {
        return str.HashValue;
    }
};
typedef HashUncachedLH<StyleKey, Style*,
    StyleHashFunc<StyleKey>, StatMV_Text_Mem> StyleHash;
class StyleManager : public Render::Text::StyleManagerBase
{
    friend class TextStyleParserHandlerBase;
public:
    bool ParseCSS(const char* buffer, UPInt len);
private:
    template <typename Char>
    bool ParseCSSImpl(const Char* buffer, UPInt len);
private:
    StyleHash         Styles;
};
}}}
namespace Scaleform {
namespace GFx {
namespace Text {
template <typename T>
struct CSSToken
{
    const T*        pBase;
    UPInt           Length;
};
template <typename T>
class CSSHandler
{
public:
    virtual void    OpenCSSSelectorBlock(const CSSToken<T>& name, void* pdata) = 0;
};
template <typename T>
class CSSParser
{
public:
    bool Parse(const T* buffer, UPInt len, CSSHandler<T>* handler, void* pdata);
};
class TextStyleParserHandlerBase
{
protected:
    TextStyleParserHandlerBase(StyleManager* manager) ;
    Style* GetStyle(const StyleKey& key);
    void AddStyle(const StyleKey& key, Style* pstyle)
    {
        pManager->Styles.Add(key, pstyle);
    }
    const StyleKey&  GetTempStyleKey(StyleKey::KeyType t, const String& val);
    StyleManager*        GetTextStyleManager() const ;
private:
    StyleManager*        pManager;
};
template <typename T>
class TextStyleParserHandler : public CSSHandler<T>, public TextStyleParserHandlerBase
{
public:
    TextStyleParserHandler(StyleManager* manager) : TextStyleParserHandlerBase(manager) {}
    void OpenCSSSelectorBlock(const CSSToken<T>& name, void* pdata);
};
template <typename T>
void TextStyleParserHandler<T>::OpenCSSSelectorBlock(const CSSToken<T>& name, void* pdata)
{
    String keystr;
    StyleKey::KeyType type = StyleManager::CSS_Tag;
    if (name.Length > 0 && name.pBase[0] == '.')
    {
        type = StyleManager::CSS_Class;
        keystr.AppendString(name.pBase+1, name.Length-1);
    }
    else
        keystr.AppendString(name.pBase, name.Length);
    const StyleKey& key = GetTempStyleKey(type, keystr);
    Style* pstyle = GetStyle(key);
    if (!pstyle)
    {
        MemoryHeap* pheap = Memory::GetHeapByAddress(GetTextStyleManager());
        pstyle = new(pheap) Style(pheap);
        AddStyle(key, pstyle);
    }
    else
    {
        pstyle->Reset();
    }
    Array<Style*>* parr = (Array<Style*>*)pdata;
    parr->PushBack(pstyle);
}
template <typename Char>
bool StyleManager::ParseCSSImpl(const Char* buffer, UPInt len)
{
    CSSParser<Char> parser;
    Array<Style*> selectors;
    TextStyleParserHandler<Char> handler(this);
    return parser.Parse(buffer, len, &handler, &selectors);
}
typedef HashNode<StyleKey, Style*, StyleHashFunc<StyleKey> > StyleNode;
}}}
template void Scaleform::HashSetBase<
    Scaleform::GFx::Text::StyleNode,
    Scaleform::GFx::Text::StyleNode::NodeHashF,
    Scaleform::GFx::Text::StyleNode::NodeAltHashF,
    Scaleform::AllocatorLH<Scaleform::GFx::Text::StyleKey, Scaleform::GFx::StatMV_Text_Mem>,
    Scaleform::HashsetNodeEntry<Scaleform::GFx::Text::StyleNode, Scaleform::GFx::Text::StyleNode::NodeHashF>
>::setRawCapacity(void*, Scaleform::UPInt);

}   // namespace f4m_1424571f0

// @f4 0x142457370
namespace f4m_142457370 {
struct Object_142457370 {
    void* vtable;                 
    uint8_t unk08[0x20];          
    void* owner;                  
    uint8_t unk30[0x88];          
    uint64_t unk_b8;              
    uint8_t unk_c0[0x10];         
};

struct Owner_142457370 {
    uint8_t unk00[0xdd8];
    void* field_dd8;
};

struct Temp_142457370 {
    void* unk00;
    void* unk08;
};

extern uint8_t DAT_143029ed0;

void* FUN_142477a60(Temp_142457370* temp, int zero, uint8_t flag);
void FUN_14235f4c0(Object_142457370* object, void* arg, void* temp, void* r9, uint32_t size);
void FUN_1424696a0(void* dest, void* src);

Object_142457370* FUN_142457370(Object_142457370* object, void* arg, void* r8, uint32_t flags)
{
    Temp_142457370 temp;
    uint8_t flag = (uint8_t)((flags >> 9) & 1);
    void* result = FUN_142477a60(&temp, 0, flag);

    FUN_14235f4c0(object, arg, result, r8, flags);

    void* tempObj = temp.unk00;
    void* tempArg = temp.unk08;
    void** vtable = *(void***)tempObj;
    ((void (*)(void*, void*))vtable[2])(tempObj, tempArg);

    Owner_142457370* owner = (Owner_142457370*)object->owner;
    object->vtable = &DAT_143029ed0;
    object->unk_b8 = 0;
    void* src = owner->field_dd8;
    FUN_1424696a0(&object->unk_c0, src);

    return object;
}
}   // namespace f4m_142457370

// @f4 0x142457420
namespace f4m_142457420 {
struct Memberc0
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0xb8];
	Memberc0 kc0;
};
extern void* DAT_143029ed0[];
void FUN_142469a80(void* apThis);
void FUN_14235f710(Object* apThis);

void FUN_142457420(Object* apThis)
{
	apThis->pVtable = DAT_143029ed0;
	FUN_142469a80(&apThis->kc0);
	FUN_14235f710(apThis);
}
}   // namespace f4m_142457420

// @f4 0x142457470
namespace f4m_142457470 {
extern "C" void* DAT_143029ed0;
extern "C" void FUN_142469a80(void* self);
extern "C" void FUN_14235f710(void* self);
extern "C" void* DAT_146577eb0;

struct Cls_142457470 {
    void* vtable;
    uint8_t unk08[0xb8];
    void* fieldC0;
};

extern "C" Cls_142457470* FUN_142457470(Cls_142457470* self, uint32_t flags)
{
    self->vtable = &DAT_143029ed0;
    FUN_142469a80(&self->fieldC0);
    FUN_14235f710(self);
    if (flags & 1) {
        void* obj = DAT_146577eb0;
        void** vtbl = *reinterpret_cast<void***>(obj);
        reinterpret_cast<void(*)(void*, void*)>(vtbl[0xc])(obj, self);
    }
    return self;
}
}   // namespace f4m_142457470

// @f4 0x142457820
namespace f4m_142457820 {
// Returns a null value for this interface slot.
int FUN_142457820()
{
    return 0;
}
}   // namespace f4m_142457820

// @f4 0x142457830
namespace f4m_142457830 {
// Reasoned: the part at 0xc0 while bit 5 of the flags at 0xe0 is set, else NULL.
struct FUN_142457830_Object
{
    void* FUN_142457830();
    bool IsBit5() const { return ((flags >> 5) & 1) ? true : false; }

    uint8_t  unk00[0xc0];
    uint8_t  part[0x20]; // 0xc0
    uint32_t flags;      // 0xe0
};

void* FUN_142457830_Object::FUN_142457830()
{
    if (IsBit5())
        return part;
    return NULL;
}
}   // namespace f4m_142457830

// @f4 0x142457850
namespace f4m_142457850 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

void* FUN_142457850(UnkObject* self) {
    return self->unk20;
}
}   // namespace f4m_142457850

// @f4 0x142457860
namespace f4m_142457860 {
// src: REASONED finds the entry in its owning page and returns its untagged handle.
uintptr_t ReadPageEntryHandleAt20_142457860(const uintptr_t* fields) {
    const uintptr_t entry = fields[4];
    const uintptr_t page = entry & ~uintptr_t(0xfff);
    const uintptr_t* table = *reinterpret_cast<const uintptr_t* const*>(page + 0x28);
    const unsigned index = static_cast<unsigned>((static_cast<intptr_t>(entry - page) - 0x38) / 56);
    return table[static_cast<size_t>(index) + 5] & ~uintptr_t(1);
}
}   // namespace f4m_142457860

// @f4 0x1424578a0
namespace f4m_1424578a0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint8_t unk10;
};

void* FUN_1424578a0(UnkObject* self) {
    return &self->unk10;
}
}   // namespace f4m_1424578a0

// @f4 0x1424578b0
namespace f4m_1424578b0 {
struct VObject {
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03(__int64);
};
typedef void (*Callback)(__int64, int, int, __int64);

void FUN_14246a460(__int64);

void FUN_1424578b0(__int64 obj, int value)
{
    __int64 ptr;
    __int64 value2;
    __int64 ptr2;
    __int64 ptr3;
    __int64 value3;
    unsigned int value4;
    unsigned int value5;
    unsigned int value6;
    if ((value & (unsigned int)1024) != 0) {
        ptr = *(__int64*)((char*)obj + 0x98);
        if (ptr != 0) {
            ((VObject*)ptr)->Unk_03(obj + 112);
        }
        FUN_14246a460(obj + 192);
    }
    if (((unsigned char)(unsigned int)value & 32) != 0) {
        value2 = *(__int64*)((char*)obj + 0x20);
        ptr2 = *(__int64*)((char*)obj + 0x30);
        ptr3 = value2 & -4096;
        value3 = (value2 - ptr3 - 56) / 56;
        if (ptr2 != 0) {
            value4 = (unsigned int)*(unsigned short*)((char*)ptr2 + 0x4a) & 12;
            if (value4 != 12) goto done;
            value5 = value4;
            goto done2;
        }
        value4 = 4;
        done:
        value6 = (unsigned int)*(unsigned short*)((char*)(*(__int64*)((char*)*(__int64*)((char*)ptr3 + 0x28) + (__int64)(unsigned int)value3 * 8 + 40) & -2) + 0xa) & 12;
        value5 = value6 == 0 ? value4 : value6;
        done2:
        ((Callback)*(__int64*)((char*)*(__int64*)obj + 0x38))(obj, (int)value5, (int)value4, ptr3);
    }
}
}   // namespace f4m_1424578b0

// @f4 0x1424579b0
namespace f4m_1424579b0 {
// Does nothing (an empty override or callback).
void FUN_1424579b0()
{
}
}   // namespace f4m_1424579b0

// @f4 0x1424579c0
namespace f4m_1424579c0 {
struct Object;
struct Arg1;

struct Object
{
	char pad00[0x18];
	unsigned __int64 u18;
	char pad20[0x28];
	unsigned short u48;
};

struct Arg1
{
	char pad00[0x18];
	unsigned __int64 u18;
};



void FUN_1424579c0(Object* apThis, Arg1* apArg1, unsigned short auiArg2)
{
	apThis->u48 = (unsigned short)auiArg2;
	unsigned __int64 v0 = apArg1->u18;
	apThis->u18 = v0;
}
}   // namespace f4m_1424579c0

// @f4 0x1424579d0
namespace f4m_1424579d0 {
namespace Scaleform {
namespace Render {

namespace ContextImpl {
class EntryData {
public:
    uint64_t vptr;
    uint16_t Type;
    uint16_t Flags;
    uint32_t pad0C;

    bool Is3D() const { return (Flags & 0x200) != 0; }
};
} // namespace ContextImpl

class TreeNode {
public:
    class NodeData : public ContextImpl::EntryData {
    public:
        uint8_t pad10[128];
    };
};

class TreeCacheNode {
public:
    uint8_t pad08[0x28];
    TreeCacheNode* pParent;
    uint8_t pad38[0x12];
    uint16_t Flags;

    virtual void UpdateChildSubtree(TreeNode::NodeData const* data, unsigned short depth);
    void updateMaskCache(TreeNode::NodeData const* data, unsigned short depth, bool updateSubtree);
};

class TreeCacheMeshBase : public TreeCacheNode {
public:
    uint8_t pad4C[0x6C];
};

class TreeCacheText : public TreeCacheMeshBase {
public:
    virtual void UpdateChildSubtree(TreeNode::NodeData const* data, unsigned short depth);
};

// src: PC_PDB_2019 0x1424579d0
void TreeCacheText::UpdateChildSubtree(TreeNode::NodeData const* data, unsigned short depth) {
    uint16_t oldFlags = Flags;
    unsigned int newFlags = (oldFlags & ~0x40u) | ((pParent->Flags | ((oldFlags & 0x20u) << 1)) & 0xC0u);
    if (data && data->Is3D()) {
        newFlags |= 0x200u;
    }
    if (newFlags != oldFlags) {
        Flags = static_cast<uint16_t>(newFlags);
    }
    if (data) {
        updateMaskCache(data, depth, true);
    }
}

} // namespace Render
} // namespace Scaleform
}   // namespace f4m_1424579d0
