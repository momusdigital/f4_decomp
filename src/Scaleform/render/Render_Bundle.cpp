// Functions of Scaleform/render/Render_Bundle in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <stdint.h>
#include <stddef.h>
#include <string.h>
#include <intrin.h>
#include "BSTArray.h"
#include "shared/Matrix3x4.h"

// @f4 0x14239bc70  Scaleform/kernel/SF_RefCount.h:430
// src: REASONED compares an unsigned field with the requested or fixed value.
bool QwordAt0Equals(const uint64_t* fields, uint64_t expected) {
    return fields[0] == expected;
}

// @f4 0x14239bc80  Scaleform/kernel/sf_array.h:457
namespace ns_Scaleform_ArrayBase_Clear_BundleEntry {
struct MemoryHeap
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060(void* pointer);
};

struct Object
{
    void* pointer;
    uint64_t unknown008;
    uint64_t unknown010;
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

void Scaleform_ArrayBase_Clear_BundleEntry(Object* object)
{
    if (object->unknown008 <= 0ull || (object->unknown010 & ~1ull) <= 0ull)
    {
        object->unknown008 = 0ull;
        return;
    }
    if (object->pointer != NULL)
    {
        Scaleform_Memory_pGlobalHeap->unknown060(object->pointer);
        object->pointer = NULL;
    }
    object->unknown010 = 0ull;
    object->unknown008 = 0ull;
}
}   // namespace ns_Scaleform_ArrayBase_Clear_BundleEntry

// @f4 0x14239bd80  Scaleform/kernel/sf_array.h:597
namespace ns_Scaleform_ArrayBase_InsertAt_BundleEntry {
struct Buffer
{
    void** items;
    uint64_t count;
};

extern "C" void Scaleform_ArrayData_Resize_BundleEntry(Buffer* object, uint64_t count);
extern "C" void memmove_2(void* destination, const void* source, uint64_t size);

void Scaleform_ArrayBase_InsertAt_BundleEntry(Buffer* object, uint64_t index, void* const& val)
{
    Scaleform_ArrayData_Resize_BundleEntry(object, object->count + 1);
    uint64_t count = object->count;
    if (index < count - 1)
    {
        void** items = object->items;
        memmove_2(&items[index + 1], &items[index], (count - index - 1) * 8);
    }
    void** slot = &object->items[index];
    if (slot != NULL)
        *slot = val;
}
}   // namespace ns_Scaleform_ArrayBase_InsertAt_BundleEntry

// @f4 0x14239bdf0  Scaleform/render/Render_Bundle.cpp:332
namespace ns_Scaleform_Render_Bundle_InsertEntry {
void* memmove_2(void* destination, const void* source, size_t byteCount);

struct DisplayEntry;

struct DisplayArray
{
    DisplayEntry** entries;
    size_t count;
};

void Scaleform_ArrayData_Resize_BundleEntry(DisplayArray* array, size_t count);

struct Bundle
{
    void* owner;
    void* heap;
    DisplayArray children;

    void Scaleform_Render_Bundle_InsertEntry(size_t index, DisplayEntry* entry);
};

void Bundle::Scaleform_Render_Bundle_InsertEntry(size_t index, DisplayEntry* shape)
{
    DisplayArray& array = children;
    Scaleform_ArrayData_Resize_BundleEntry(&array, array.count + 1);
    const size_t count = array.count;
    if (index < count - 1)
    {
        DisplayEntry** first = array.entries + index;
        memmove_2(first + 1, first, (count - index - 1) * sizeof(*first));
    }
    new (array.entries + index) DisplayEntry*(shape);
}
}   // namespace ns_Scaleform_Render_Bundle_InsertEntry

// @f4 0x14239be80  Scaleform/render/Render_Bundle.cpp:167
namespace ns_Scaleform_Render_BundleEntryRangeMatcher_Match {
// src: Scaleform GFx 4.3.28, Src/Render/Render_Bundle.cpp, BundleEntryRangeMatcher::Match
// src: PC_PDB_2019 0x14239be80

namespace Scaleform {

typedef size_t UPInt;
typedef unsigned int UInt32;
typedef unsigned short UInt16;

template<class T> class Ptr {
public:
    T* pObject;
    Ptr() : pObject(0) {}
    ~Ptr() { if (pObject) pObject->Release(); }
};

namespace Render {

class BundleEntry;
class Bundle { public: void Release(); };
class SortKey;

enum SortKeyFlags
{
    SKF_RangeStart          = 0x1000,
    SKF_MatchNoOverlap      = 0x2000,
    SKF_MatchSingleOverlap  = 0x4000,
    SKF_MatchNever          = 0x8000
};

enum SortKeyType { SortKey_None };

enum SortKeyTransition
{
    SKT_Skip,
    SKT_Replace,
    SKT_End
};

typedef void* SortKeyData;

struct SortKeyInterface
{
    SortKeyType Type;
    unsigned    Flags;

    virtual ~SortKeyInterface() {}
    virtual void AddRef(SortKeyData) { }
    virtual void Release(SortKeyData) { }
    virtual SortKeyTransition GetRangeTransition(SortKeyData, const SortKey&) { return SKT_Skip; }
};

class SortKey
{
protected:
    SortKeyInterface* pImpl;
    SortKeyData       Data;
public:
    unsigned    GetFlags() const { return pImpl->Flags; }

    bool MatchNoOverlap(const SortKey& other)
    {
        if (GetFlags() & SKF_MatchNever)
            return false;
        return (Data == other.Data) && (pImpl == other.pImpl) && (GetFlags() & SKF_MatchNoOverlap);
    }

    bool IsRangeStartKey() const { return (GetFlags() & SKF_RangeStart) != 0; }

    SortKeyTransition GetRangeTransition(const SortKey& other) const
    {
        return pImpl->GetRangeTransition(Data, other);
    }
};

class TreeCacheNode
{
public:
    char   pad[0x48];
    UInt16 Depth;
};

class BundleEntry
{
    friend class BundleEntryRange;
    friend class BundleEntryRangeMatcher;
private:
    BundleEntry*  pNextPattern;
public:
    BundleEntry*  pChain;
    UInt16        ChainHeight;
    UInt16        IndexHint;
    SortKey       Key;
    Ptr<Bundle>   pBundle;
    bool          Removed;
    TreeCacheNode* pSourceNode;
};

class BundleEntryRange
{
    friend class BundleEntryRangeMatcher;
    BundleEntry*  pFirst;
    BundleEntry*  pLast;
    UInt32        Length;
public:
    unsigned     GetLength() const  { return (unsigned)(Length & ~0x80000000u); }
    BundleEntry* GetFirst() const   { return pFirst; }
    BundleEntry* GetLast() const    { return pLast; }
};

enum { Bundle_MergeLengthLimit = 8 };

class BundleEntryRangeMatcher : public BundleEntryRange
{
    mutable BundleEntry* pLastEntries[Bundle_MergeLengthLimit];
    mutable UPInt        LastEntryCount;

    inline BundleEntry* getLastEntry(UPInt index) const;
    inline void         setLastEntry(UPInt index, BundleEntry* entry) const;

public:
    bool Match(BundleEntryRange& other, unsigned *mergeDepth = 0) const;
};

inline BundleEntry* BundleEntryRangeMatcher::getLastEntry(UPInt index) const
{
    return (index < LastEntryCount) ? pLastEntries[index] : 0;
}
inline void BundleEntryRangeMatcher::setLastEntry(UPInt index, BundleEntry* entry) const
{
    if (index >= LastEntryCount)
    {
        if (index >= Bundle_MergeLengthLimit)
            return;
        while (LastEntryCount < index)
            pLastEntries[LastEntryCount++] = 0;
        LastEntryCount++;
    }
    pLastEntries[index] = entry;
}

bool BundleEntryRangeMatcher::Match(BundleEntryRange& other, unsigned *mergeDepth) const
{
    if (other.GetLength() > GetLength())
        return false;

    BundleEntry* p0 = pFirst;
    BundleEntry* p1 = other.pFirst;

    if (!p0 || !p1)
        return (p1 == 0);

    enum { KeyStackLimit = 6 };
    unsigned    keyStackTop = 0;
    unsigned    matchTop = 0;
    SortKey*    keyStack[KeyStackLimit];
    UPInt       chainIndex = 0;

    do {
        bool mergedItem = false;
        if ((matchTop == keyStackTop) && (p0->Key.MatchNoOverlap(p1->Key)))
        {
            if (mergeDepth)
            {
                BundleEntry* chain = getLastEntry(chainIndex);
                if (!chain)
                    chain = p0;
                while(chain->pChain)
                    chain = chain->pChain;

                chain->pChain = p1;
                chain->ChainHeight = (UInt16)(chain->pSourceNode->Depth - *mergeDepth);

                setLastEntry(chainIndex, p1);
            }

            p1 = (p1 != other.GetLast()) ? p1->pNextPattern : 0;
            mergedItem = true;
        }

        if (p0->Key.IsRangeStartKey())
        {
            if (keyStackTop == KeyStackLimit)
                return false;
            keyStack[keyStackTop++] = &p0->Key;
            if (mergedItem)
                matchTop++;
        }

        else if (keyStackTop != 0)
        {
            SortKeyTransition t =
                keyStack[keyStackTop-1]->GetRangeTransition(p0->Key);

            if (t != SKT_Skip)
            {
                if ((matchTop == keyStackTop) && !mergedItem)
                    return false;

                if (t == SKT_End)
                {
                    if (matchTop == keyStackTop)
                        matchTop--;
                    keyStackTop--;
                }
                else
                {
                    keyStack[keyStackTop-1] = &p0->Key;
                }
            }
        }

        if (p0 == GetLast())
            break;
        p0 = p0->pNextPattern;
        chainIndex++;

    } while(p1);

    return (p1 == 0);
}

}}
}   // namespace ns_Scaleform_Render_BundleEntryRangeMatcher_Match

// @f4 0x14239c150  Scaleform/render/Render_Bundle.cpp:338
namespace ns_Scaleform_Render_Bundle_RemoveEntries {
// src: Scaleform GFx 4.3.28, Src/Render/Render_Bundle.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x14239c150
extern "C" void* memmove(void* dst, const void* src, size_t count);
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef unsigned short      UInt16;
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
}
namespace Scaleform {
template<int SID = Stat_Default_Mem>
class AllocatorBaseLH
{
public:
    static void*   Alloc(const void* pheapAddr, UPInt size, const char*, unsigned);
    static void*   Realloc(void* p, UPInt newSize, const char*, unsigned);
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
public:
    static void Construct(void* p, const T& source);
    static void ConstructArray(void* p, UPInt count);
    static void Destruct(T* p);
    static void DestructArray(T* p, UPInt count)
    {
        p += count - 1;
        for (UPInt i=0; i<count; ++i, --p)
            p->~T();
    }
    static void CopyArrayForward(T* dst, const T* src, UPInt count)
    {
        memmove(dst, src, count * sizeof(T));
    }
    static bool IsMovable() ;
};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH     : AllocatorBaseLH<SID>, ConstructorMov<T> {};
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
public:
     void    Release() const;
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
protected:
    C   *pObject;
public:
    inline void    Clear()
    {
        if (pObject) pObject->Release();
        pObject = 0;
    }
};
}
namespace Scaleform {
struct ArrayDefaultPolicy
{
    UPInt GetMinCapacity() const { return 0; }
    UPInt GetGranularity() const ;
    bool  NeverShrinking() const { return 0; }
    UPInt GetCapacity()    const      { return Capacity; }
    void  SetCapacity(UPInt capacity) { Capacity = capacity; }
private:
    UPInt Capacity;
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
    typedef T                                           ValueType;
    UPInt GetCapacity() const;
    void Reserve(const void* pheapAddr, UPInt newCapacity)
    {
        if (Policy.NeverShrinking() && newCapacity < GetCapacity())
            return;
        if (newCapacity < Policy.GetMinCapacity())
            newCapacity = Policy.GetMinCapacity();
        if (newCapacity == 0)
        {
            if (Data)
            {
                Allocator::Free(Data);
                Data = 0;
            }
            Policy.SetCapacity(0);
        }
        else
        {
            UPInt gran = Policy.GetGranularity();
            newCapacity = (newCapacity + gran - 1) / gran * gran;
            if (Data)
            {
                if (Allocator::IsMovable())
                {
                    Data = (T*)Allocator::Realloc(Data, sizeof(T) * newCapacity, "C:\\Users\\CHAOSEN3\\f4decomp\\ext\\scaleform_gfx_4328\\Src\\Kernel/SF_Array.h", 137);
                }
                else
                {
                    T* newData = (T*)Allocator::Alloc(pheapAddr, sizeof(T) * newCapacity, "C:\\Users\\CHAOSEN3\\f4decomp\\ext\\scaleform_gfx_4328\\Src\\Kernel/SF_Array.h", 142);
                    UPInt i, s;
                    s = (Size < newCapacity) ? Size : newCapacity;
                    for (i = 0; i < s; ++i)
                    {
                        Allocator::Construct(&newData[i], Data[i]);
                        Allocator::Destruct(&Data[i]);
                    }
                    for (i = s; i < Size; ++i)
                    {
                        Allocator::Destruct(&Data[i]);
                    }
                    Allocator::Free(Data);
                    Data = newData;
                }
            }
            else
            {
                Data = (T*)Allocator::Alloc(pheapAddr, sizeof(T) * newCapacity, "C:\\Users\\CHAOSEN3\\f4decomp\\ext\\scaleform_gfx_4328\\Src\\Kernel/SF_Array.h", 161);
            }
            Policy.SetCapacity(newCapacity);
        }
    }
    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
    {
        UPInt oldSize = Size;
        if (newSize < oldSize)
        {
            Allocator::DestructArray(Data + newSize, oldSize - newSize);
            if (newSize < (Policy.GetCapacity() >> 1))
            {
                Reserve(pheapAddr, newSize);
            }
        }
        else if (newSize > Policy.GetCapacity())
        {
            Reserve(pheapAddr, newSize + (newSize >> 2));
        }
        Size = newSize;
    }
    ValueType*  Data;
    UPInt       Size;
    SizePolicy  Policy;
};
template<class T, class Allocator, class SizePolicy> struct ArrayData :
ArrayDataBase<T, Allocator, SizePolicy>
{
    typedef Allocator                                   AllocatorType;
    typedef ArrayDataBase<T, Allocator, SizePolicy>     BaseType;
    void Resize(UPInt newSize)
    {
        UPInt oldSize = this->Size;
        BaseType::ResizeNoConstruct(this, newSize);
        if(newSize > oldSize)
            Allocator::ConstructArray(this->Data + oldSize, newSize - oldSize);
    }
};
template<class ArrayData> class ArrayBase
{
public:
    typedef typename ArrayData::ValueType       ValueType;
    typedef typename ArrayData::AllocatorType   AllocatorType;
    void    Clear()                     { Data.Resize(0); }
    ValueType& operator [] (UPInt index)
    {
        return Data.Data[index];
    }
    void    RemoveMultipleAt(UPInt index, UPInt num)
    {
        if (Data.Size == num)
        {
            Clear();
        }
        else
        {
            AllocatorType::DestructArray(Data.Data + index, num);
            AllocatorType::CopyArrayForward(
                Data.Data + index,
                Data.Data + index + num,
                Data.Size - num - index);
            Data.Size -= num;
        }
    }
protected:
    ArrayData   Data;
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, SID>, SizePolicy> >
{
};
}
namespace Scaleform {
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSetBase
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
namespace Scaleform { namespace Render {
typedef void* SortKeyData;
struct SortKeyInterface
{
};
class SortKey
{
protected:
    SortKeyInterface* pImpl;
    SortKeyData       Data;
};
class BundleEntry
{
    friend class Bundle;
private:
    BundleEntry*  pNextPattern;
public:
    BundleEntry*  pChain;
    UInt16        ChainHeight;
    UInt16        IndexHint;
    SortKey       Key;
    Ptr<Bundle>   pBundle;
private:
    inline void  clearBundlePtr();
};
class Bundle : public RefCountBaseNTS<Bundle, StatRender_RenderPipeline_Mem>
{
protected:
    ArrayLH<BundleEntry*> Entries;
public:
    virtual void RemoveEntries(UPInt index, UPInt count);
};
inline void  BundleEntry::clearBundlePtr()
{
    pBundle.Clear(); IndexHint = 0;
}
}}
namespace Scaleform { namespace Render {
void Bundle::RemoveEntries(UPInt index, UPInt count)
{
    for (unsigned i = 0; i< count; i++)
        Entries[index + i]->clearBundlePtr();
    Entries.RemoveMultipleAt(index, count);
}
}}
}   // namespace ns_Scaleform_Render_Bundle_RemoveEntries

// @f4 0x14239c240  Scaleform/render/Render_Bundle.cpp:351
// Removes an item from the container's array (+0x10 data, +0x18 size): uses the item's cached index (+0x12) when it
// still points at the item, otherwise searches for it and refreshes the cached index; the removal itself is virtual
// slot 2 (index, count 1). Nothing happens when the item isn't present. Real names unknown.

struct Item
{
    char unk00[0x12];
    uint16_t index;   // 12
};

class Container
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void RemoveAt(size_t index, size_t count);   // slot 2

    void Remove(Item* item);

    char unk08[0x10 - 0x08];
    Item** data;   // 10
    size_t size;            // 18
};

void Container::Remove(Item* item)
{
    size_t index = item->index;
    if (index >= size || data[index] != item) {
        index = 0;
        for (;;) {
            if (index >= size)
                return;
            if (data[index] == item)
                break;
            ++index;
        }
        item->index = (uint16_t)index;
    }
    RemoveAt(index, 1);
}

// @f4 0x14239c290  Scaleform/kernel/sf_array.h:558
namespace ns_Scaleform_ArrayBase_RemoveMultipleAt_BundleEntry {
struct MemoryHeap {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
    virtual void s11();
    virtual __int64 s12(__int64, __int64, __int64);
};

extern unsigned char Scaleform_Memory_pGlobalHeap[];
extern "C" void* memmove(void*, const void*, __int64);

void Scaleform_ArrayBase_RemoveMultipleAt_BundleEntry(__int64 self, __int64 index, __int64 num)
{
    __int64 v1004;
    __int64 v1005;
    __int64 v1006;
    __int64 v1007;
    __int64 v1008;
    __int64 v1009;
    __int64 v1010;
    __int64 v1011;
    __int64 v1001;
    __int64 v1026;
    __int64 v1027;
    __int64 v1028;
    __int64 v1029;
    __int64 v1030;
    __int64 v1031;
    __int64 v1032;
    __int64 t3;
    __int64 t10;
    __int64 t11;
    v1004 = (__int64)((__int64)(num));
    v1005 = (__int64)(*(__int64*)((char*)((__int64)(self)) + 8));
    v1006 = (__int64)((__int64)(index));
    v1007 = (__int64)((__int64)(self));
    if (v1005 == v1004) {
        v1008 = (unsigned int)((unsigned int)0);
        if (v1005 != (__int64)0) {
            t3 = (__int64)((__int64)*(__int64*)((char*)((__int64)(self)) + 16) & (__int64)(-2));
            if ((unsigned __int64)(t3) > (unsigned __int64)0) {
                v1009 = (__int64)(*(__int64*)((char*)((__int64)(self))));
                if (v1009 != (__int64)0) {
                    v1010 = (__int64)((__int64)(*(__int64*)Scaleform_Memory_pGlobalHeap));
                    v1011 = (__int64)(*(__int64*)((char*)(v1010)));
                    v1001 = (__int64)((MemoryHeap*)(v1010))->s12((__int64)(v1009), (__int64)(v1005), (__int64)(v1006));
                    *(__int64*)((char*)(v1007)) = (__int64)(v1008);
                }
                *(__int64*)((char*)(v1007) + 16) = (__int64)(v1008);
            }
        }
        do {
            *(__int64*)((char*)(v1007) + 8) = (__int64)(v1008);
            v1004 = (__int64)((__int64)0);
        } while (v1004 != (__int64)0);
        return;
    }
    v1026 = (__int64)(*(__int64*)((char*)((__int64)(self))));
    v1027 = (__int64)(v1005 - (__int64)(index));
    v1028 = (__int64)((__int64)(index) + v1004);
    t10 = (__int64)(v1028 << (int)3);
    v1029 = (__int64)(v1026 + t10);
    v1030 = (__int64)(v1027 - v1004);
    t11 = (__int64)(v1006 << (int)3);
    v1031 = (__int64)(v1026 + t11);
    v1032 = (__int64)(v1030 << (unsigned char)3);
    memmove((void*)v1031, (void*)v1029, v1032);
    *(__int64*)((char*)(v1007) + 8) -= v1004;
    return;
}
}   // namespace ns_Scaleform_ArrayBase_RemoveMultipleAt_BundleEntry

// @f4 0x14239c320  Scaleform/kernel/sf_array.h:114
namespace ns_Scaleform_ArrayDataBase_Reserve_BundleEntry {
namespace Scaleform {
typedef unsigned __int64 UPInt;

struct AllocInfo
{
    AllocInfo(unsigned statId) : StatId(statId) {}
    unsigned StatId;
};

// Only the slots this function calls are named.
class MemoryHeap
{
public:
    virtual void Virtual00();
    virtual void Virtual01();
    virtual void Virtual02();
    virtual void Virtual03();
    virtual void Virtual04();
    virtual void Virtual05();
    virtual void Virtual06();
    virtual void Virtual07();
    virtual void Virtual08();
    virtual void Virtual09();
    virtual void Virtual10();
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void Virtual13();
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info);
};

}

// Scaleform::Memory::pGlobalHeap (no symbol in the shared map)
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {

template <class T, int SID>
struct AllocatorLH
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        AllocInfo info(SID);
        return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(pheapAddr, size, &info);
    }
    static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};

struct ArrayDefaultPolicy
{
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return false; }
    UPInt GetGranularity() const { return 4; }
    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, UPInt newCapacity);

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};
}

namespace Scaleform {
namespace Render {
class BundleEntry;
}
}

namespace Scaleform {
// src: PC_PDB_2019 0x14239c320
template <>
void ArrayDataBase<Scaleform::Render::BundleEntry*, AllocatorLH<Scaleform::Render::BundleEntry*, 2>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity)
{
    typedef AllocatorLH<Scaleform::Render::BundleEntry*, 2> Allocator;
    if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
        return;
    if (newCapacity == 0) {
        if (Data) {
            Allocator::Free(Data);
            Data = 0;
        }
        Policy.SetCapacity(0);
    } else {
        UPInt gran = Policy.GetGranularity();
        newCapacity = (newCapacity + gran - 1) / gran * gran;
        if (Data) {
            Data = (Scaleform::Render::BundleEntry**)Allocator::Realloc(Data, sizeof(Scaleform::Render::BundleEntry*) * newCapacity);
        } else {
            Data = (Scaleform::Render::BundleEntry**)Allocator::Alloc(pheapAddr, sizeof(Scaleform::Render::BundleEntry*) * newCapacity);
        }
        Policy.SetCapacity(newCapacity);
    }
}
}
}   // namespace ns_Scaleform_ArrayDataBase_Reserve_BundleEntry

// @f4 0x14239c3c0  Scaleform/kernel/sf_array.h:234
namespace ns_Scaleform_ArrayData_Resize_BundleEntry {
struct UnkArray
{
    void* data;            // 00
    unsigned __int64 size;     // 08
    unsigned __int64 capacity; // 10
};

void Scaleform_ArrayDataBase_Reserve_BundleEntry(UnkArray* a_this, UnkArray* a_array, unsigned __int64 a_capacity);

void Scaleform_ArrayData_Resize_BundleEntry(UnkArray* a_this, unsigned __int64 newSize)
{
    if (newSize < a_this->size) {
        if (newSize < a_this->capacity / 2) {
            Scaleform_ArrayDataBase_Reserve_BundleEntry(a_this, a_this, newSize);
        }
    } else if (newSize > a_this->capacity) {
        Scaleform_ArrayDataBase_Reserve_BundleEntry(a_this, a_this, newSize + newSize / 4);
    }
    a_this->size = newSize;
}
}   // namespace ns_Scaleform_ArrayData_Resize_BundleEntry

// @f4 0x14239c440  Scaleform/kernel/sf_array.h:176
namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_BundleEntry {
// Sets the element count of a growable buffer, reallocating when it outgrows or shrinks well below its capacity.
struct GrowBuffer
{
    void* data;
    unsigned long long size;
    unsigned long long capacity;
};

void Scaleform_ArrayDataBase_Reserve_BundleEntry(GrowBuffer* buffer, void* context, unsigned long long newCapacity);

void Scaleform_ArrayDataBase_ResizeNoConstruct_BundleEntry(GrowBuffer* buffer, void* pheapAddr, unsigned long long newSize)
{
    if (newSize < buffer->size) {
        if (newSize < (buffer->capacity >> 1)) {
            Scaleform_ArrayDataBase_Reserve_BundleEntry(buffer, pheapAddr, newSize);
        }
    } else if (newSize > buffer->capacity) {
        Scaleform_ArrayDataBase_Reserve_BundleEntry(buffer, pheapAddr, newSize + (newSize >> 2));
    }
    buffer->size = newSize;
}
}   // namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_BundleEntry

// @f4 0x14239c4e0  Scaleform/render/Render_Bundle.cpp:65
struct TrackInfo {
    uint8_t pad[0x48];
    uint16_t limit;         // +0x48
};

struct NodeFlags {
    uint8_t pad[0x30];
    uint8_t dirty;          // +0x30
};

struct TrackNode {
    TrackNode* next;        // +0
    TrackNode* child;       // +8
    uint16_t key;           // +0x10
    uint8_t pad12[0x28 - 0x12];
    NodeFlags* flags;       // +0x28
    uint8_t pad30[8];
    TrackInfo* info;        // +0x38
};

struct TrackList {
    TrackNode* head;        // +0
    TrackNode* tail;        // +8
};

void Scaleform_Render_BundleEntryRange_StripChainsByDepth(TrackList* list, uint32_t offset)
{
    TrackNode* node = list->head;
    if (!node)
        return;
    for (;;) {
        TrackNode* cur = node;
        if (node->flags)
            node->flags->dirty = 1;
        TrackNode** link = &node->child;
        if (node->child) {
            do {
                if (cur->key > (uint32_t)cur->info->limit - offset)
                    break;
                cur = *link;
                link = &cur->child;
            } while (cur->child);
        }
        cur->child = 0;
        cur->key = 0;
        if (node == list->tail)
            break;
        node = node->next;
    }
}

// @f4 0x14239c560  Scaleform/render/Render_Bundle.cpp:29
class DispatchInterface_24 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual uint64_t Invoke(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t) = 0;
};
uint64_t Scaleform_RefCountNTSImpl_Release(uint64_t);
uint64_t Scaleform_Render_Bundle_UpdateChain(uint64_t, uint64_t);

uint8_t Scaleform_Render_BundleEntry_UpdateBundleEntry(uint64_t self, uint64_t tr, uint64_t r, uint64_t ibundles)
{
    const uint64_t value91 = *reinterpret_cast<const uint64_t*>(self + 0x18);
    const uint64_t value241 = *reinterpret_cast<const uint64_t*>(self + 0x20);
    reinterpret_cast<DispatchInterface_24*>(value91)->Invoke(value241, self, tr, r, ibundles);
    const uint64_t value391 = *reinterpret_cast<const uint64_t*>(self + 0x28);
    if (!(value391 == 0)) {
        *reinterpret_cast<uint32_t*>(value391 + 0x8) = (*reinterpret_cast<const uint32_t*>(value391 + 0x8) + 1);
        const uint64_t value561 = *reinterpret_cast<const uint64_t*>(self + 0x28);
        const uint8_t value601 = *reinterpret_cast<const uint8_t*>(value561 + 0x30);
        if (!(value601 == 0)) {
            Scaleform_Render_Bundle_UpdateChain(value561, self);
        }
        Scaleform_RefCountNTSImpl_Release(value561);
    }
    return 1;
}

// @f4 0x14239c5d0  Scaleform/render/Render_Bundle.h:307
namespace ns_Scaleform_Render_SortKey_UpdateBundleEntry {
struct SortKey;
class SortKeyInterface;

struct SortKey
{
	SortKeyInterface* pImpl;
	unsigned __int64 Data;
    void UpdateBundleEntry(unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3, unsigned __int64 auiArg4);
};

class SortKeyInterface
{

public:
	virtual void V0();
	virtual void AddRef();
	virtual void Release();
	virtual void GetRangeTransition();
	virtual void UpdateBundleEntry(unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64);
};

void SortKey::UpdateBundleEntry(unsigned __int64 e, unsigned __int64 tr, unsigned __int64 r, unsigned __int64 ibundles)
{
	pImpl->UpdateBundleEntry(Data, e, tr, r, ibundles);
}
}   // namespace ns_Scaleform_Render_SortKey_UpdateBundleEntry

// @f4 0x14239c600  Scaleform/render/Render_Bundle.cpp:279
namespace ns_Scaleform_Render_Bundle_UpdateChain {
// Scaleform::Render::Bundle::UpdateChain
// src: PC_PDB_2019 0x14239c600

namespace Scaleform
{
namespace Render
{

class Bundle;

class BundleEntry
{
public:
    virtual void Release(bool freeMemory);      // 0x00
    BundleEntry* pNext;                         // 0x08

    void SetBundle(Bundle* pbundle, uint64_t index);

private:
    uint8_t unk10[0x18];                        // 0x10

public:
    Bundle* pBundle;                            // 0x28
};

class Bundle
{
public:
    virtual void Destroy() = 0;                                          // 0x00
    virtual void InsertEntry(uint64_t index, BundleEntry* pentry) = 0;   // 0x08
    virtual void RemoveEntries(uint64_t index, uint64_t count) = 0;      // 0x10

    void UpdateChain(BundleEntry* pnewTop);

private:
    uint8_t unk08[8];               // 0x08
    BundleEntry** mEntries;         // 0x10
    uint64_t mEntryCount;           // 0x18
    uint8_t unk20[8];               // 0x20
    BundleEntry* mTop;              // 0x28
    bool mChainChanged;             // 0x30
};

void Bundle::UpdateChain(BundleEntry* newTop)
{
    mChainChanged = false;

    uint64_t index = 0;
    for (BundleEntry* pentry = newTop; pentry != 0; pentry = pentry->pNext, ++index)
    {
        if (index < mEntryCount && pentry == mEntries[index])
            continue;

        if (pentry->pBundle == this)
        {
            uint64_t found = index;
            while (found < mEntryCount && mEntries[found] != pentry)
                ++found;

            if (found > index)
                RemoveEntries(index, found - index);

            if (index < mEntryCount && pentry == mEntries[index])
                continue;
        }

        pentry->SetBundle(this, index);
        InsertEntry(index, pentry);
    }

    if (index < mEntryCount)
        RemoveEntries(index, mEntryCount - index);

    mTop = newTop;
}

}
}
}   // namespace ns_Scaleform_Render_Bundle_UpdateChain

// @f4 0x14239c700  Scaleform/render/Render_Bundle.cpp:345
// Does nothing (an empty override or callback).
void Scaleform_Render_Bundle_UpdateMesh()
{
}

// @f4 0x14239c710  Scaleform/render/Render_Bundle.cpp:46
struct Node
{
    Node* next;
    Node* value;
};

struct Wrapper
{
    Node* current;
    Node* end;
};

void Scaleform_Render_BundleEntryRange_VerifyValidChildDepth(Wrapper* wrapper)
{
    Node* node = wrapper->current;
    Node* end = wrapper->end;
    while (true)
    {
        Node* item = node->value;
        while (item != 0)
            item = item->value;
        if (node == end)
            return;
        node = node->next;
    }
}

// @f4 0x14239c740  Scaleform/render/Render_Bundle.cpp:358
// src: reasoned pointer lookup with a validated 16-bit cached index.
bool FindCachedDisplayEntry(const void *collection, uint64_t *index,
                            void *entry) {
  const uint8_t *data = static_cast<const uint8_t *>(collection);
  uint16_t *cached = reinterpret_cast<uint16_t *>(
      static_cast<uint8_t *>(entry) + 0x12);
  uint64_t cachedIndex = *cached;
  uint64_t count = *reinterpret_cast<const uint64_t *>(data + 0x18);
  if (cachedIndex < count &&
      (*reinterpret_cast<void *const *const *>(data + 0x10))[cachedIndex] == entry) {
    *index = cachedIndex;
    return true;
  }
  uint64_t found = 0;
  if (count) {
    void *const *entries =
        *reinterpret_cast<void *const *const *>(data + 0x10);
    do {
      if (*entries == entry) {
        *cached = static_cast<uint16_t>(found);
        *index = found;
        return true;
      }
      ++found;
      ++entries;
    } while (found < count);
  }
  return false;
}

// @f4 0x14239c790  Scaleform/render/Render_Bundle.cpp:146
// Reasoned: item i of the inline array at 0x18 (count at 0x58), or NULL.
struct Scaleform_Render_BundleEntryRangeMatcher_getLastEntry_List
{
    void* Scaleform_Render_BundleEntryRangeMatcher_getLastEntry(uint64_t index) const;

    uint8_t  unk00[0x18];
    void*    items[8]; // 0x18
    uint64_t count;    // 0x58
};

void* Scaleform_Render_BundleEntryRangeMatcher_getLastEntry_List::Scaleform_Render_BundleEntryRangeMatcher_getLastEntry(uint64_t index) const
{
    if (index < count)
        return items[index];
    return NULL;
}

// @f4 0x14239c7a0  Scaleform/render/Render_Bundle.cpp:150
struct SlotArray {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t slots[8];
    uint64_t count;
};

void Scaleform_Render_BundleEntryRangeMatcher_setLastEntry(SlotArray* array, uint64_t index, uint64_t value)
{
    uint64_t count = array->count;

    if (index < count)
    {
        array->slots[index] = value;
        return;
    }

    if (index >= 8)
        return;

    if (count < index)
    {
        do
        {
            array->slots[array->count] = 0;
            ++array->count;
        } while (array->count < index);
    }

    ++array->count;
    array->slots[index] = value;
}

// @f4 0x142b319f0  Scaleform/kernel/sf_array.h:61
extern Matrix3x4 Scaleform_Render_Matrix3x4_float_Identity;

// src: reasoned name, twin of 0x142b212d0 (zeroes a 3x4 float matrix and sets its diagonal to 1)
void InitIdentityMatrix()
{
    memset(&Scaleform_Render_Matrix3x4_float_Identity, 0, sizeof(Scaleform_Render_Matrix3x4_float_Identity));
    Scaleform_Render_Matrix3x4_float_Identity.rows[0][0] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity.rows[1][1] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity.rows[2][2] = 1.0f;
}

// @f4 0x142b31a30  Scaleform/render/Render_Bundle.cpp:26
void atexit_Scaleform_Render_SortKeyInterface_NullInterface();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_Scaleform_Render_SortKeyInterface_NullInterface()
{
    atexit_atonexit(atexit_Scaleform_Render_SortKeyInterface_NullInterface);
}

// @f4 0x142c01b70
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char Scaleform_Render_SortKeyInterface_vftable;
extern void* Scaleform_Render_SortKeyInterface_NullInterface;

void atexit_Scaleform_Render_SortKeyInterface_NullInterface()
{
    Scaleform_Render_SortKeyInterface_NullInterface = &Scaleform_Render_SortKeyInterface_vftable;
}
