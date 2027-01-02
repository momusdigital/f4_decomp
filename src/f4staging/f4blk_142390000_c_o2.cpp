// src/f4staging/f4blk_142390000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x14239c150
namespace f4m_14239c150 {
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
    static MemoryHeap *DAT_146577eb0;
    static void         __stdcall Free(void *p)                    { return DAT_146577eb0->Free(p); }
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
                    Data = (T*)Allocator::Realloc(Data, sizeof(T) * newCapacity, "Src/Kernel/SF_Array.h", 137);
                }
                else
                {
                    T* newData = (T*)Allocator::Alloc(pheapAddr, sizeof(T) * newCapacity, "Src/Kernel/SF_Array.h", 142);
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
                Data = (T*)Allocator::Alloc(pheapAddr, sizeof(T) * newCapacity, "Src/Kernel/SF_Array.h", 161);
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
}   // namespace f4m_14239c150

// @f4 0x14239c240
namespace f4m_14239c240 {
// Removes an item from the container's array (+0x10 data, +0x18 size): uses the item's cached index (+0x12) when it
// still points at the item, otherwise searches for it and refreshes the cached index; the removal itself is virtual
// slot 2 (index, count 1). Nothing happens when the item isn't present. Real names unknown.

struct Item14239c240
{
    char unk00[0x12];
    uint16_t index;   // 12
};

class Container14239c240
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void RemoveAt(size_t index, size_t count);   // slot 2

    void Remove(Item14239c240* item);

    char unk08[0x10 - 0x08];
    Item14239c240** data;   // 10
    size_t size;            // 18
};

void Container14239c240::Remove(Item14239c240* item)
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
}   // namespace f4m_14239c240

// @f4 0x14239c290
namespace f4m_14239c290 {
struct vc0 {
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

extern unsigned char DAT_146577eb0[];
extern "C" void* memmove(void*, const void*, __int64);

void FUN_14239c290(__int64 a0, __int64 a1, __int64 a2)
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
    v1004 = (__int64)((__int64)(a2));
    v1005 = (__int64)(*(__int64*)((char*)((__int64)(a0)) + 8));
    v1006 = (__int64)((__int64)(a1));
    v1007 = (__int64)((__int64)(a0));
    if (v1005 == v1004) {
        v1008 = (unsigned int)((unsigned int)0);
        if (v1005 != (__int64)0) {
            t3 = (__int64)((__int64)*(__int64*)((char*)((__int64)(a0)) + 16) & (__int64)(-2));
            if ((unsigned __int64)(t3) > (unsigned __int64)0) {
                v1009 = (__int64)(*(__int64*)((char*)((__int64)(a0))));
                if (v1009 != (__int64)0) {
                    v1010 = (__int64)((__int64)(*(__int64*)DAT_146577eb0));
                    v1011 = (__int64)(*(__int64*)((char*)(v1010)));
                    v1001 = (__int64)((vc0*)(v1010))->s12((__int64)(v1009), (__int64)(v1005), (__int64)(v1006));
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
    v1026 = (__int64)(*(__int64*)((char*)((__int64)(a0))));
    v1027 = (__int64)(v1005 - (__int64)(a1));
    v1028 = (__int64)((__int64)(a1) + v1004);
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
}   // namespace f4m_14239c290

// @f4 0x14239c320
namespace f4m_14239c320 {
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
extern Scaleform::MemoryHeap* DAT_146577eb0;

namespace Scaleform {

template <class T, int SID>
struct AllocatorLH
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        AllocInfo info(SID);
        return DAT_146577eb0->AllocAutoHeap(pheapAddr, size, &info);
    }
    static void* Realloc(void* p, UPInt newSize) { return DAT_146577eb0->Realloc(p, newSize); }
    static void Free(void* p) { DAT_146577eb0->Free(p); }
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
}   // namespace f4m_14239c320

// @f4 0x14239c3c0
namespace f4m_14239c3c0 {
struct UnkArray_14239c3c0
{
    void* data;            // 00
    unsigned __int64 size;     // 08
    unsigned __int64 capacity; // 10
};

void FUN_14239c320(UnkArray_14239c3c0* a_this, UnkArray_14239c3c0* a_array, unsigned __int64 a_capacity);

void FUN_14239c3c0(UnkArray_14239c3c0* a_this, unsigned __int64 a_size)
{
    if (a_size < a_this->size) {
        if (a_size < a_this->capacity / 2) {
            FUN_14239c320(a_this, a_this, a_size);
        }
    } else if (a_size > a_this->capacity) {
        FUN_14239c320(a_this, a_this, a_size + a_size / 4);
    }
    a_this->size = a_size;
}
}   // namespace f4m_14239c3c0

// @f4 0x14239c440
namespace f4m_14239c440 {
// Sets the element count of a growable buffer, reallocating when it outgrows or shrinks well below its capacity.
struct GrowBuffer_14239c440
{
    void* data;
    unsigned long long size;
    unsigned long long capacity;
};

void FUN_14239c320(GrowBuffer_14239c440* buffer, void* context, unsigned long long newCapacity);

void FUN_14239c440(GrowBuffer_14239c440* buffer, void* context, unsigned long long count)
{
    if (count < buffer->size) {
        if (count < (buffer->capacity >> 1)) {
            FUN_14239c320(buffer, context, count);
        }
    } else if (count > buffer->capacity) {
        FUN_14239c320(buffer, context, count + (count >> 2));
    }
    buffer->size = count;
}
}   // namespace f4m_14239c440

// @f4 0x14239c4e0
namespace f4m_14239c4e0 {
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

void FUN_14239c4e0(TrackList* list, uint32_t offset)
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
}   // namespace f4m_14239c4e0

// @f4 0x14239c560
namespace f4m_14239c560 {
class DispatchInterface14239c560_24 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual uint64_t Invoke(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t) = 0;
};
uint64_t FUN_14210ecb0(uint64_t);
uint64_t FUN_14239c600(uint64_t, uint64_t);

uint8_t FUN_14239c560(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    const uint64_t value91 = *reinterpret_cast<const uint64_t*>(arg1 + 0x18);
    const uint64_t value241 = *reinterpret_cast<const uint64_t*>(arg1 + 0x20);
    reinterpret_cast<DispatchInterface14239c560_24*>(value91)->Invoke(value241, arg1, arg2, arg3, arg4);
    const uint64_t value391 = *reinterpret_cast<const uint64_t*>(arg1 + 0x28);
    if (!(value391 == 0)) {
        *reinterpret_cast<uint32_t*>(value391 + 0x8) = (*reinterpret_cast<const uint32_t*>(value391 + 0x8) + 1);
        const uint64_t value561 = *reinterpret_cast<const uint64_t*>(arg1 + 0x28);
        const uint8_t value601 = *reinterpret_cast<const uint8_t*>(value561 + 0x30);
        if (!(value601 == 0)) {
            FUN_14239c600(value561, arg1);
        }
        FUN_14210ecb0(value561);
    }
    return 1;
}
}   // namespace f4m_14239c560

// @f4 0x14239c5d0
namespace f4m_14239c5d0 {
struct Object;
class Type1_0;

struct Object
{
	Type1_0* p0;
	unsigned __int64 u8;
};

class Type1_0
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4(unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64);
};



void FUN_14239c5d0(Object* apThis, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3, unsigned __int64 auiArg4)
{
	apThis->p0->V4(apThis->u8, auiArg1, auiArg2, auiArg3, auiArg4);
}
}   // namespace f4m_14239c5d0

// @f4 0x14239c600
namespace f4m_14239c600 {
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

void Bundle::UpdateChain(BundleEntry* pnewTop)
{
    mChainChanged = false;

    uint64_t index = 0;
    for (BundleEntry* pentry = pnewTop; pentry != 0; pentry = pentry->pNext, ++index)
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

    mTop = pnewTop;
}

}
}
}   // namespace f4m_14239c600

// @f4 0x14239c700
namespace f4m_14239c700 {
// Does nothing (an empty override or callback).
void FUN_14239c700()
{
}
}   // namespace f4m_14239c700

// @f4 0x14239c710
namespace f4m_14239c710 {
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

void FUN_14239c710(Wrapper* wrapper)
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
}   // namespace f4m_14239c710

// @f4 0x14239c740
namespace f4m_14239c740 {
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
}   // namespace f4m_14239c740

// @f4 0x14239c790
namespace f4m_14239c790 {
// Reasoned: item i of the inline array at 0x18 (count at 0x58), or NULL.
struct FUN_14239c790_List
{
    void* FUN_14239c790(uint64_t index) const;

    uint8_t  unk00[0x18];
    void*    items[8]; // 0x18
    uint64_t count;    // 0x58
};

void* FUN_14239c790_List::FUN_14239c790(uint64_t index) const
{
    if (index < count)
        return items[index];
    return NULL;
}
}   // namespace f4m_14239c790

// @f4 0x14239c7a0
namespace f4m_14239c7a0 {
struct SlotArray_14239c7a0 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t slots[8];   
    uint64_t count;      
};

void FUN_14239c7a0(SlotArray_14239c7a0* array, uint64_t index, uint64_t value)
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
}   // namespace f4m_14239c7a0

// @f4 0x14239c7e0
namespace f4m_14239c7e0 {
struct MatrixRow
{
    float x;
    float y;
    float z;
    float w;

    void CopyFrom(const MatrixRow& source)
    {
        x = source.x;
        y = source.y;
        z = source.z;
        w = source.w;
    }
};

struct Matrix3x4
{
    MatrixRow rows[3];
};

struct Matrix4x4
{
    MatrixRow rows[4];

    Matrix4x4* FUN_14239c7e0(const Matrix3x4& source);
};

Matrix4x4* Matrix4x4::FUN_14239c7e0(const Matrix3x4& source)
{
    rows[0].CopyFrom(source.rows[0]);
    rows[1].CopyFrom(source.rows[1]);
    rows[2].x = source.rows[2].x;
    rows[2].y = source.rows[2].y;
    rows[2].z = source.rows[2].z;
    uint32_t translationZ;
    memcpy(&translationZ, &source.rows[2].w, sizeof(translationZ));
    rows[3].w = 1.0f;
    memcpy(&rows[2].w, &translationZ, sizeof(translationZ));
    rows[3].x = 0.0f;
    rows[3].y = 0.0f;
    rows[3].z = 0.0f;
    return this;
}
}   // namespace f4m_14239c7e0

// @f4 0x14239c840
namespace f4m_14239c840 {
// src: reasoned name; a constructor filling a row-major 4x4 float matrix from 16 values, returning this.
struct Matrix4x4
{
    float m[4][4];

    Matrix4x4(float m00, float m01, float m02, float m03,
              float m10, float m11, float m12, float m13,
              float m20, float m21, float m22, float m23,
              float m30, float m31, float m32, float m33);
};

Matrix4x4::Matrix4x4(float m00, float m01, float m02, float m03,
                     float m10, float m11, float m12, float m13,
                     float m20, float m21, float m22, float m23,
                     float m30, float m31, float m32, float m33)
{
    m[0][0] = m00; m[0][1] = m01; m[0][2] = m02; m[0][3] = m03;
    m[1][0] = m10; m[1][1] = m11; m[1][2] = m12; m[1][3] = m13;
    m[2][0] = m20; m[2][1] = m21; m[2][2] = m22; m[2][3] = m23;
    m[3][0] = m30; m[3][1] = m31; m[3][2] = m32; m[3][3] = m33;
}
}   // namespace f4m_14239c840

// @f4 0x14239c8f0
namespace f4m_14239c8f0 {
void* FUN_14239c8f0(void* value)
{
    return value;
}
}   // namespace f4m_14239c8f0

// @f4 0x14239c900
namespace f4m_14239c900 {
namespace Scaleform {
namespace Render {

// Matrix data lives in a base class template so it can be specialized for alignment.
template <typename T>
class Matrix4x4Data
{
public:
    static const unsigned Rows = 4;
    T   M[Rows][4];
};

template <typename T>
class Matrix4x4 : public Matrix4x4Data<T>
{
public:
    using Matrix4x4Data<T>::M;

    enum NoInitType { NoInit };

    // Construct matrix with no initializer; later assignment expected.
    Matrix4x4(NoInitType) { }
    // construct identity
    Matrix4x4() { SetIdentity(); }
    inline Matrix4x4(
        T v1, T v2, T v3, T v4,
        T v5, T v6, T v7, T v8,
        T v9, T v10, T v11, T v12,
        T v13, T v14, T v15, T v16);
    // copy constructor
    Matrix4x4(const Matrix4x4 &mat) { *this = mat; }

    void Set(const T *pVals, int count) { memcpy(M, pVals, count * sizeof(T)); }
    void Set(const Matrix4x4 &mat) { Set(&mat.M[0][0], 16); }

    void SetIdentity();
    void Clear() { memset(M, 0, sizeof(M)); }

    T &Tx() { return M[0][3]; }
    T &Ty() { return M[1][3]; }
    T &Tz() { return M[2][3]; }

    const T &Tx() const { return M[0][3]; }
    const T &Ty() const { return M[1][3]; }
    const T &Tz() const { return M[2][3]; }

    // assignment
    inline const Matrix4x4& operator = (const Matrix4x4 &m)
    {
        Set(m);
        return *this;
    }

    // Inverse
    inline Matrix4x4<T> GetInverse() const;
};

// construct from data elements
template <typename T>
inline Matrix4x4<T>::Matrix4x4(
    T v1, T v2, T v3, T v4,
    T v5, T v6, T v7, T v8,
    T v9, T v10, T v11, T v12,
    T v13, T v14, T v15, T v16)
{
    M[0][0] = v1;
    M[0][1] = v2;
    M[0][2] = v3;
    M[0][3] = v4;

    M[1][0] = v5;
    M[1][1] = v6;
    M[1][2] = v7;
    M[1][3] = v8;

    M[2][0] = v9;
    M[2][1] = v10;
    M[2][2] = v11;
    M[2][3] = v12;

    M[3][0] = v13;
    M[3][1] = v14;
    M[3][2] = v15;
    M[3][3] = v16;
}

// set to identity
template <typename T>
inline void Matrix4x4<T>::SetIdentity()
{
    Clear();

    M[0][0] = 1;
    M[1][1] = 1;
    M[2][2] = 1;
    M[3][3] = 1;
}

// Returns the inverse matrix
// src: PC_PDB_2019 0x14239c900
template <typename T>
inline Matrix4x4<T> Matrix4x4<T>::GetInverse() const
{
    T m00 = M[0][0], m01 = M[0][1], m02 = M[0][2], m03 = M[0][3];
    T m10 = M[1][0], m11 = M[1][1], m12 = M[1][2], m13 = M[1][3];
    T m20 = M[2][0], m21 = M[2][1], m22 = M[2][2], m23 = M[2][3];
    T m30 = M[3][0], m31 = M[3][1], m32 = M[3][2], m33 = M[3][3];

    T v0 = m20 * m31 - m21 * m30;
    T v1 = m20 * m32 - m22 * m30;
    T v2 = m20 * m33 - m23 * m30;
    T v3 = m21 * m32 - m22 * m31;
    T v4 = m21 * m33 - m23 * m31;
    T v5 = m22 * m33 - m23 * m32;

    T t00 = + (v5 * m11 - v4 * m12 + v3 * m13);
    T t10 = - (v5 * m10 - v2 * m12 + v1 * m13);
    T t20 = + (v4 * m10 - v2 * m11 + v0 * m13);
    T t30 = - (v3 * m10 - v1 * m11 + v0 * m12);

    T det = (t00 * m00 + t10 * m01 + t20 * m02 + t30 * m03);
    if (det == 0)
    {
        // Not invertible: set to identity and negate the translation.
        Matrix4x4<T> tmp;   // identity
        tmp.Tx() = -Tx();
        tmp.Ty() = -Ty();
        tmp.Tz() = -Tz();
        return tmp;
    }
    T invDet = 1 / det;

    T d00 = t00 * invDet;
    T d10 = t10 * invDet;
    T d20 = t20 * invDet;
    T d30 = t30 * invDet;

    T d01 = - (v5 * m01 - v4 * m02 + v3 * m03) * invDet;
    T d11 = + (v5 * m00 - v2 * m02 + v1 * m03) * invDet;
    T d21 = - (v4 * m00 - v2 * m01 + v0 * m03) * invDet;
    T d31 = + (v3 * m00 - v1 * m01 + v0 * m02) * invDet;

    v0 = m10 * m31 - m11 * m30;
    v1 = m10 * m32 - m12 * m30;
    v2 = m10 * m33 - m13 * m30;
    v3 = m11 * m32 - m12 * m31;
    v4 = m11 * m33 - m13 * m31;
    v5 = m12 * m33 - m13 * m32;

    T d02 = + (v5 * m01 - v4 * m02 + v3 * m03) * invDet;
    T d12 = - (v5 * m00 - v2 * m02 + v1 * m03) * invDet;
    T d22 = + (v4 * m00 - v2 * m01 + v0 * m03) * invDet;
    T d32 = - (v3 * m00 - v1 * m01 + v0 * m02) * invDet;

    v0 = m21 * m10 - m20 * m11;
    v1 = m22 * m10 - m20 * m12;
    v2 = m23 * m10 - m20 * m13;
    v3 = m22 * m11 - m21 * m12;
    v4 = m23 * m11 - m21 * m13;
    v5 = m23 * m12 - m22 * m13;

    T d03 = - (v5 * m01 - v4 * m02 + v3 * m03) * invDet;
    T d13 = + (v5 * m00 - v2 * m02 + v1 * m03) * invDet;
    T d23 = - (v4 * m00 - v2 * m01 + v0 * m03) * invDet;
    T d33 = + (v3 * m00 - v1 * m01 + v0 * m02) * invDet;

    return Matrix4x4<T>(
        d00, d01, d02, d03,
        d10, d11, d12, d13,
        d20, d21, d22, d23,
        d30, d31, d32, d33);
}

template Matrix4x4<float> Matrix4x4<float>::GetInverse() const;

} // namespace Render
} // namespace Scaleform
}   // namespace f4m_14239c900
