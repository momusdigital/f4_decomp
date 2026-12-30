// Functions of Scaleform/gfx/text/Text_StyleSheet in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <string.h>
#include <intrin.h>

// @f4 0x1424538a0  Scaleform/kernel/sf_hash.h:291
namespace ns_Scaleform_HashSetBase_RemoveAlt_StyleKey {
namespace Scaleform {

template <class T, int SID> struct AllocatorLH {};
template <class T, int SID> struct AllocatorGH {};
template <class T, int SID> struct AllocatorDH {};

class String {
public:
    struct DataDesc {
        uint64_t Size;
        volatile int32_t RefCount;
        char Data[1];
    };
    uintptr_t HeapTypeBits;

    __forceinline DataDesc* GetData() const {
        return reinterpret_cast<DataDesc*>(HeapTypeBits & ~static_cast<uintptr_t>(3));
    }
    __forceinline uint64_t GetSize() const {
        return GetData()->Size & 0x7fffffffffffffffULL;
    }
    __forceinline const char* ToCStr() const {
        return GetData()->Data;
    }
    static uint64_t BernsteinHashFunctionCIS(const void* pdataIn, uint64_t size, uint64_t seed);
};

template <class T>
class IdentityHash {
public:
    __forceinline uint64_t operator()(const T& data) const {
        return reinterpret_cast<uint64_t>(data);
    }
};

template <class T, class HashF>
class HashsetCachedEntry {
public:
    int64_t NextInChain;
    uint64_t HashValue;
    T Value;

    __forceinline HashsetCachedEntry(const HashsetCachedEntry& e) : NextInChain(e.NextInChain), HashValue(e.HashValue), Value(e.Value) {}
    __forceinline void Clear() { Value.~T(); NextInChain = -2; }

    bool IsEmpty() const { return NextInChain == -2; }
    bool IsEndOfChain() const { return NextInChain == -1; }
    uint64_t GetCachedHash(uint64_t) const { return HashValue; }
};

template <class T, class HashF>
class HashsetNodeEntry {
public:
    int64_t NextInChain;
    T Value;

    HashsetNodeEntry(const HashsetNodeEntry& e);
    void Clear();

    bool IsEmpty() const { return NextInChain == -2; }
    bool IsEndOfChain() const { return NextInChain == -1; }
    uint64_t GetCachedHash(uint64_t maskValue) const { return HashF()(Value) & maskValue; }
};

template <class T, class HashF>
class HashsetCachedNodeEntry {
public:
    int64_t NextInChain;
    uint64_t HashValue;
    T Value;

    __forceinline HashsetCachedNodeEntry(const HashsetCachedNodeEntry& e) : NextInChain(e.NextInChain), HashValue(e.HashValue), Value(e.Value) {}
    __forceinline void Clear() { Value.~T(); NextInChain = -2; }

    bool IsEmpty() const { return NextInChain == -2; }
    bool IsEndOfChain() const { return NextInChain == -1; }
    uint64_t GetCachedHash(uint64_t) const { return HashValue; }
};

template <class C, class U, class HashF>
struct HashNode {
    C First;
    U Second;

    __forceinline HashNode(const HashNode& src) : First(src.First), Second(src.Second) {}
    template <class K>
    __forceinline bool operator==(const K& src) const { return First == src; }

    struct NodeHashF {
        __forceinline uint64_t operator()(const HashNode& data) const {
            return HashF()(data.First);
        }
    };
    struct NodeAltHashF {
        template <class K>
        __forceinline uint64_t operator()(const K& data) const {
            return HashF()(data);
        }
    };
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase {
public:
    struct TableType {
        uint64_t EntryCount;
        uint64_t SizeMask;
    };

    TableType* pTable;

    __forceinline Entry& E(uint64_t index) { return reinterpret_cast<Entry*>(pTable + 1)[index]; }

    template <class K>
    void RemoveAlt(const K& key);

    struct Iterator {
        HashSetBase* pHash;
        int64_t Index;

        template <class K>
        void RemoveAlt(const K& key);
    };
};

namespace Render { namespace Text { struct Style; } }
namespace GFx { namespace Text {
struct StyleKey {
    uint32_t Type;
    uint32_t unk04;
    String Value;
    uint64_t HashValue;
    __forceinline bool operator==(const StyleKey& o) const {
        return Type == o.Type && strcmp(Value.ToCStr(), o.Value.ToCStr()) == 0;
    }
};
template <class T>
class StyleHashFunc {
public:
    __forceinline uint64_t operator()(const StyleKey& k) const {
        return k.HashValue;
    }
};
} }
}

typedef Scaleform::HashNode<Scaleform::GFx::Text::StyleKey, Scaleform::Render::Text::Style*, Scaleform::GFx::Text::StyleHashFunc<Scaleform::GFx::Text::StyleKey> > NodeT;
typedef Scaleform::HashsetNodeEntry<NodeT, NodeT::NodeHashF> EntryT;
typedef NodeT::NodeAltHashF AltHashF_T;
typedef Scaleform::HashSetBase<NodeT, NodeT::NodeHashF, NodeT::NodeAltHashF, Scaleform::AllocatorLH<Scaleform::GFx::Text::StyleKey, 325>, EntryT> TargetHashSet;

// src: PC_PDB_2019 0x1424538a0
template <>
template <>
void TargetHashSet::RemoveAlt<Scaleform::GFx::Text::StyleKey >(const Scaleform::GFx::Text::StyleKey& key)
{
    if (pTable == 0)
        return;

    uint64_t hashValue = AltHashF_T()(key);
    int64_t index = hashValue & pTable->SizeMask;

    EntryT* e = &E(index);

    if (e->IsEmpty() || (e->GetCachedHash(pTable->SizeMask) != static_cast<uint64_t>(index)))
        return;

    int64_t naturalIndex = index;
    int64_t prevIndex = -1;

    while ((e->GetCachedHash(pTable->SizeMask) != static_cast<uint64_t>(naturalIndex)) || !(e->Value == key)) {
        prevIndex = index;
        index = e->NextInChain;
        if (index == -1)
            return;
        e = &E(index);
    }

    if (naturalIndex == index) {
        if (!e->IsEndOfChain()) {
            EntryT* nextEntry = &E(e->NextInChain);
            e->Clear();
            new (e) EntryT(*nextEntry);
            e = nextEntry;
        }
    } else {
        E(prevIndex).NextInChain = e->NextInChain;
    }

    e->Clear();
    pTable->EntryCount--;
}
}   // namespace ns_Scaleform_HashSetBase_RemoveAlt_StyleKey

// @f4 0x142454990  Scaleform/gfx/text/Text_StyleSheet.cpp:1514
namespace ns_Scaleform_GFx_Text_StyleManager_ClearStyle_char {
namespace Scaleform
{
class MemoryHeap
{
public:
    virtual void Slot00(); virtual void Slot01(); virtual void Slot02(); virtual void Slot03();
    virtual void Slot04(); virtual void Slot05(); virtual void Slot06(); virtual void Slot07();
    virtual void Slot08(); virtual void Slot09(); virtual void Slot0a(); virtual void Slot0b();
    virtual void Free(void* p);   // 0x60
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

class String
{
public:
    struct DataDesc
    {
        uint64_t Size;
        volatile long RefCount;
    };

    String(const char* pdata, uint64_t len);
    ~String()
    {
        DataDesc* d = (DataDesc*)(HeapTypeBits & ~(uintptr_t)3);
        long old = _InterlockedExchangeAdd(&d->RefCount, -1);
        if (old - 1 == 0)
            Scaleform_Memory_pGlobalHeap->Free(d);
    }

    uintptr_t HeapTypeBits;
};

namespace Render { namespace Text {
class StyleManagerBase
{
public:
    enum KeyType { Key_CodeKey };
};
} }

namespace GFx { namespace Text {

class StyleManager : public Render::Text::StyleManagerBase
{
public:
    void ClearStyle(KeyType type, const String& name);
    void ClearStyle(KeyType type, const char* name, uint64_t len);
};

// src: PC_PDB_2019 0x142454990
void StyleManager::ClearStyle(KeyType type, const char* name, uint64_t len)
{
    String str(name, len == (uint64_t)-1 ? strlen(name) : len);
    ClearStyle(type, str);
}

} }
}
}   // namespace ns_Scaleform_GFx_Text_StyleManager_ClearStyle_char

// @f4 0x142454a10  Scaleform/gfx/text/Text_StyleSheet.cpp:1525
namespace ns_Scaleform_GFx_Text_StyleManager_ClearStyles {
// src: Scaleform GFx 4.3.28, Src/GFx/Text/Text_StyleSheet.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x142454a10
typedef __int64 ptrdiff_t;
namespace Scaleform {
typedef size_t              UPInt;
typedef ptrdiff_t           SPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef UInt8               UByte;
typedef short               SInt16;
typedef unsigned short      UInt16;
typedef long                SInt32;
typedef unsigned long       UInt32;
typedef unsigned __int64    UInt64;
}
namespace Scaleform {
struct AtomicOpsRawBase
{
};
struct AtomicOpsRaw_4ByteImpl : public AtomicOpsRawBase
{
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
public:
    inline static C     ExchangeAdd_NoSync(C* p, C val)        ;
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
};
}
namespace Scaleform {
class Memory
{
public:
    static MemoryHeap *Scaleform_Memory_pGlobalHeap;
    static void         __stdcall Free(void *p)                    { return Scaleform_Memory_pGlobalHeap->Free(p); }
};
struct MemAddressStub { };
typedef MemAddressStub* MemAddressPtr;
template<int Stat>
class NewOverrideBase
{
public:
              void operator delete(void *p) { ; Scaleform::Memory::Free((p)); }
};
}
namespace Scaleform {
template<int SID = Stat_Default_Mem>
class AllocatorBaseLH
{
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
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH     : AllocatorBaseLH<SID>, ConstructorMov<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorDH     : AllocatorBaseDH<SID>, ConstructorMov<T> {};
}
namespace Scaleform {
template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
};
}
namespace Scaleform {
class String
{
protected:
    struct DataDesc
    {
        SInt32 RefCount;
    };
    union {
        DataDesc* pData;
        UPInt     HeapTypeBits;
    };
};
class StringLH : public String
{
};
class StringDH : public String
{
    MemoryHeap* pHeap;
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
template<class C>
class Ptr
{
protected:
    C   *pObject;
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
namespace Scaleform { namespace Render {
template <typename T>
class Matrix2x4Data
{
};
template <typename T>
class Matrix2x4 : public Matrix2x4Data<T>
{
};
}}
namespace Scaleform {
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSetBase
{
public:
    typedef HashSetBase<C, HashF, AltHashF, Allocator, Entry>    SelfType;
    void Clear();
    struct ConstIterator
    {
        const C*    operator -> () const
        {
            return &pHash->E(Index).Value;
        }
        void    operator ++ ()
        {
            if (Index <= (SPInt)pHash->pTable->SizeMask)
            {
                Index++;
                while ((UPInt)Index <= pHash->pTable->SizeMask &&
                    pHash->E(Index).IsEmpty())
                {
                    Index++;
                }
            }
        }
        bool    operator == (const ConstIterator& it) const
        {
            if (IsEnd() && it.IsEnd())
            {
                return true;
            }
            else
            {
                return (pHash == it.pHash) && (Index == it.Index);
            }
        }
        bool    operator != (const ConstIterator& it) const
        {
            return ! (*this == it);
        }
        bool    IsEnd() const
        {
            return (pHash == 0) ||
                (pHash->pTable == 0) ||
                (Index > (SPInt)pHash->pTable->SizeMask);
        }
    public:
        ConstIterator(const SelfType* h, SPInt index)
            : pHash(h), Index(index)
        { }
    protected:
        const SelfType* pHash;
        SPInt           Index;
    };
    struct Iterator : public ConstIterator
    {
    public:
        Iterator(const SelfType* h, SPInt index)
            : ConstIterator(h, index)
        { }
    };
    Iterator    Begin()
    {
        if (pTable == 0)
            return Iterator(0, 0);
        UPInt  i0 = 0;
        while (i0 <= pTable->SizeMask && E(i0).IsEmpty())
        {
            i0++;
        }
        return Iterator(this, i0);
    }
    Iterator        End()           { return Iterator(0, 0); }
private:
    const Entry& E(UPInt index) const
    {
        return *(((Entry*) (pTable + 1)) + index);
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
    struct NodeHashF
    {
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
    bool    IsEmpty() const             { return NextInChain == -2;  }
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
    inline void    Clear() { mHash.Clear(); }
    typedef typename Container::Iterator        Iterator;
    inline Iterator        Begin()              { return mHash.Begin(); }
    inline Iterator        End()                { return mHash.End(); }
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
class FontHandle : public RefCountBase<FontHandle, StatRender_Text_Mem>
{
};
}}}
namespace Scaleform {
namespace Render {
namespace Text {
struct ImageDesc : public RefCountBaseNTS<ImageDesc, StatRender_Text_Mem>
{
};
struct HTMLImageTagDesc : public ImageDesc
{
};
class TextFormat : public NewOverrideBase<StatRender_Text_Mem>
{
private:
    class Allocator*                pAllocator;
    mutable unsigned                RefCount;
protected:
    StringDH                        FontList;
    StringDH                        Url;
    Ptr<HTMLImageTagDesc>           pImageDesc;
    Ptr<FontHandle>                 pFontHandle;
    UInt32                          ColorV;
    SInt16                          LetterSpacing;
    UInt16                          FontSize;
    UInt8       FormatFlags;
public:
    ~TextFormat();
};
class ParagraphFormat : public NewOverrideBase<StatRender_Text_Mem>
{
public:
    ~ParagraphFormat();
};
}}}
namespace Scaleform {
namespace Render {
namespace Text {
struct Style : public NewOverrideBase<StatRender_Text_Mem>
{
    TextFormat          mTextFormat;
    ParagraphFormat     mParagraphFormat;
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
};
typedef HashUncachedLH<StyleKey, Style*,
    StyleHashFunc<StyleKey>, StatMV_Text_Mem> StyleHash;
class StyleManager : public Render::Text::StyleManagerBase
{
public:
    virtual const Style*    GetStyle(KeyType type, const wchar_t* name, UPInt len = Scaleform::UInt64(0xFFFFFFFFFFFFFFFF)) const;
    void                    ClearStyles();
private:
    StyleHash         Styles;
};
}}}
namespace Scaleform {
namespace GFx {
namespace Text {
template <typename T>
class CSSHandler
{
};
void StyleManager::ClearStyles()
{
    for (StyleHash::Iterator iter = Styles.Begin(); iter != Styles.End(); ++iter)
        delete iter->Second;
    Styles.Clear();
}
}}}
}   // namespace ns_Scaleform_GFx_Text_StyleManager_ClearStyles

// @f4 0x142455720  Scaleform/gfx/text/Text_StyleSheet.cpp:895
namespace ns_Scaleform_GFx_Text_TextStyleParserHandler_wchar_t_HandleFontFamily {
// src: PC_PDB_2019 0x142455720 (function name, class names)
// src: PDB 1.10.155 (members, parameter and local names, layouts, base classes, template arguments, enum values)
namespace Scaleform
{
    class MemoryHeap;

    extern MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Memory::pGlobalHeap (src: PDB 1.10.155)

    // src: PDB 1.10.155 (members, constructor, destructor, GetSize, AppendChar, AppendString, ToCStr)
    class StringBuffer
    {
    public:
        StringBuffer(MemoryHeap* = Scaleform_Memory_pGlobalHeap);
        ~StringBuffer();

        unsigned __int64 GetSize() const { return Size; }
        const char* ToCStr() const { return pData ? pData : ""; }

        void AppendChar(unsigned long);
        void AppendString(const wchar_t*, __int64);

        char* pData;
        unsigned __int64 Size;
        unsigned __int64 BufferSize;
        unsigned __int64 GrowSize;
        bool LengthIsSize;
        MemoryHeap* pHeap;
    };

    // src: PDB 1.10.155 (member)
    struct ArrayDefaultPolicy
    {
        unsigned __int64 Capacity;
    };

    // src: PDB 1.10.155 (members, GetSize, operator[])
    template <class Item, int Id, class Growth>
    class Array
    {
    public:
        unsigned __int64 GetSize() const { return Size; }
        const Item& operator[](unsigned __int64 index) const { return Data[index]; }

        Item* Data;
        unsigned __int64 Size;
        Growth Policy;
    };

    namespace Render
    {
        namespace Text
        {
            // src: PDB 1.10.155 (SetFontList)
            class TextFormat
            {
            public:
                void SetFontList(const char*, unsigned __int64);

                uint8_t unknown000[0x50];
            };

            // src: PDB 1.10.155 (member, size)
            struct Style
            {
                TextFormat mTextFormat;
                uint8_t unknown050[0x28];
            };
        }
    }

    namespace GFx
    {
        namespace Text
        {
            // src: PDB 1.10.155 (members, TokenType)
            template <class Ch>
            struct CSSToken
            {
                enum TokenType
                {
                    TT_Name = 0,
                    TT_QString = 1,
                    TT_WhiteSpace = 2,
                    TT_Comma = 5
                };

                TokenType Type;
                const Ch* pBase;
                unsigned __int64 Length;
            };

            template <class Ch> class TextStyleParserHandler;

            // src: PDB 1.10.155 (HandleFontFamily; size)
            template <>
            class TextStyleParserHandler<wchar_t>
            {
            private:
                void HandleFontFamily(const Array<Render::Text::Style*, 2, ArrayDefaultPolicy>& styles,
                                      const Array<CSSToken<wchar_t>, 2, ArrayDefaultPolicy>& value);

                uint8_t unknown000[0x10];
            };

            // the comma-separated font names of a font-family value become every style's font list
            void TextStyleParserHandler<wchar_t>::HandleFontFamily(
                const Array<Render::Text::Style*, 2, ArrayDefaultPolicy>& styles,
                const Array<CSSToken<wchar_t>, 2, ArrayDefaultPolicy>& value)
            {
                typedef CSSToken<wchar_t> Token;

                unsigned __int64 pos = 0;
                unsigned __int64 count = value.GetSize();
                StringBuffer fontstr;
                while (pos < count)
                {
                    if (fontstr.GetSize() > 0)
                    {
                        fontstr.AppendChar(',');
                    }
                    // one blank before a name is skipped
                    if (value[pos].Type == Token::TT_WhiteSpace)
                    {
                        pos++;
                        if (count < pos + 1)
                        {
                            return;
                        }
                    }
                    // a plain name, or a quoted one that holds more than its quotes
                    if (value[pos].Type != Token::TT_Name &&
                        !(value[pos].Type == Token::TT_QString && value[pos].Length > 2))
                    {
                        return;
                    }
                    const wchar_t* name = value[pos].pBase;
                    unsigned __int64 length = value[pos].Length;
                    if (value[pos].Type == Token::TT_QString)
                    {
                        name++;
                        length -= 2;
                    }
                    fontstr.AppendString(name, length);
                    // on to the token after the next comma
                    while (pos < count && value[pos++].Type != Token::TT_Comma)
                    {
                    }
                }
                for (unsigned __int64 i = 0; i < styles.GetSize(); i++)
                {
                    styles[i]->mTextFormat.SetFontList(fontstr.ToCStr(), ~0ull);
                }
            }
        }
    }
}
}   // namespace ns_Scaleform_GFx_Text_TextStyleParserHandler_wchar_t_HandleFontFamily

// @f4 0x142456b70  Scaleform/gfx/text/Text_StyleSheet.cpp:760
namespace ns_Scaleform_GFx_Text_TextStyleParserHandler_PushCSSSelectorProperty {
// src: Scaleform GFx 4.3.28, Src/GFx/Text/Text_StyleSheet.cpp, TextStyleParserHandler<T>::PushCSSSelectorProperty
// src: PC_PDB_2019 0x142456b70
extern "C" int strcmp(const char*, const char*);

namespace Scaleform {

typedef size_t UPInt;

class IMemoryHeap {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v0a(); virtual void v0b();
    virtual void Free(void* memory);
};
extern IMemoryHeap* Scaleform_Memory_pGlobalHeap_heap;

struct StringData { UPInt Size; long RefCount; char Data[1]; };

class String {
public:
    UPInt HData;
    String();
    void AppendString(const wchar_t* pstr, long long len);
    ~String()
    {
        StringData* d = GetData();
        if (_InterlockedDecrement(&d->RefCount) == 0)
            Scaleform_Memory_pGlobalHeap_heap->Free(d);
    }
    StringData* GetData() const { return (StringData*)(HData & ~(UPInt)3); }
    bool operator == (const char* str) const { return strcmp(GetData()->Data, str) == 0; }
};

struct ArrayDefaultPolicy {};

template<class T, int, class P = ArrayDefaultPolicy> class Array {
public:
    T* Data;
    UPInt Size;
    UPInt Policy;
    UPInt GetSize() const { return Size; }
};

namespace Render { namespace Text { struct Style; } }

namespace GFx { namespace Text {

template<class T> struct CSSToken {
    int Type;
    const T* pBase;
    UPInt Length;
};

template<class T> class CSSHandler { public: virtual ~CSSHandler() {} };
class TextStyleParserHandlerBase { public: virtual ~TextStyleParserHandlerBase() {} };

template<class T>
class TextStyleParserHandler : public CSSHandler<T>, public TextStyleParserHandlerBase
{
public:
    typedef Render::Text::Style Style;
    void HandleColor(const Array<Style*,2>&, const Array<CSSToken<T>,2>&);
    void HandleDisplay(const Array<Style*,2>&, const Array<CSSToken<T>,2>&);
    void HandleFontFamily(const Array<Style*,2>&, const Array<CSSToken<T>,2>&);
    void HandleFontSize(const Array<Style*,2>&, const Array<CSSToken<T>,2>&);
    void HandleFontStyle(const Array<Style*,2>&, const Array<CSSToken<T>,2>&);
    void HandleFontWeight(const Array<Style*,2>&, const Array<CSSToken<T>,2>&);
    void HandleKerning(const Array<Style*,2>&, const Array<CSSToken<T>,2>&);
    void HandleLeading(const Array<Style*,2>&, const Array<CSSToken<T>,2>&);
    void HandleLetterSpacing(const Array<Style*,2>&, const Array<CSSToken<T>,2>&);
    void HandleMarginLeft(const Array<Style*,2>&, const Array<CSSToken<T>,2>&);
    void HandleMarginRight(const Array<Style*,2>&, const Array<CSSToken<T>,2>&);
    void HandleTextAlign(const Array<Style*,2>&, const Array<CSSToken<T>,2>&);
    void HandleTextDecoration(const Array<Style*,2>&, const Array<CSSToken<T>,2>&);
    void HandleTextIndent(const Array<Style*,2>&, const Array<CSSToken<T>,2>&);

    virtual void PushCSSSelectorProperty(const CSSToken<T>& name,
                                         const Array< CSSToken<T>, 2 >& value,
                                         void* pdata);
};

template <typename T>
void TextStyleParserHandler<T>::PushCSSSelectorProperty(const CSSToken<T>& name,
                                                        const Array< CSSToken<T>, 2 >& value,
                                                        void* pdata)
{
    String sname;
    sname.AppendString(name.pBase, (long long)name.Length);

    Array<Style*,2>* parr = (Array<Style*,2>*)pdata;

    if (value.GetSize() < 1) return;

    if      (sname == "color")              HandleColor(*parr, value);
    else if (sname == "display")            HandleDisplay(*parr, value);
    else if (sname == "font-family")        HandleFontFamily(*parr, value);
    else if (sname == "font-size")          HandleFontSize(*parr, value);
    else if (sname == "font-style")         HandleFontStyle(*parr, value);
    else if (sname == "font-weight")        HandleFontWeight(*parr, value);
    else if (sname == "kerning")            HandleKerning(*parr, value);
    else if (sname == "leading")            HandleLeading(*parr, value);
    else if (sname == "letter-spacing")     HandleLetterSpacing(*parr, value);
    else if (sname == "margin-left")        HandleMarginLeft(*parr, value);
    else if (sname == "margin-right")       HandleMarginRight(*parr, value);
    else if (sname == "text-align")         HandleTextAlign(*parr, value);
    else if (sname == "text-decoration")    HandleTextDecoration(*parr, value);
    else if (sname == "text-indent")        HandleTextIndent(*parr, value);
}

template void TextStyleParserHandler<wchar_t>::PushCSSSelectorProperty(const CSSToken<wchar_t>&, const Array< CSSToken<wchar_t>, 2 >&, void*);

}}}
}   // namespace ns_Scaleform_GFx_Text_TextStyleParserHandler_PushCSSSelectorProperty
