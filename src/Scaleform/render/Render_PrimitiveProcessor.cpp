// Functions of Scaleform/render/Render_PrimitiveProcessor in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <new>
#include "shared/Matrix3x4.h"

// @f4 0x14243ac40  Scaleform/kernel/sf_hash.h:392
namespace ns_Scaleform_HashSetBase_GetAlt_MeshCacheItem {
struct Object;
struct MeshContent;
struct Type2_0;
struct Arg2;

struct Object
{
	Type2_0* p0;
};

struct MeshContent
{
	char pad00[0x18];
	unsigned int u18;
};

struct Type2_0
{
	char pad00[0x8];
	unsigned __int64 u8;
	char pad10[0x10];
	unsigned __int64 a20[1];
};

struct Arg2
{
	unsigned __int64 u0;
};

unsigned __int64 Scaleform_HashSetBase_findIndexCore_MeshCacheItem(Object*, MeshContent*, unsigned __int64);

unsigned char Scaleform_HashSetBase_GetAlt_MeshCacheItem(Object* apThis, MeshContent* key, Arg2* pval)
{
	Type2_0* v0 = apThis->p0;
	if (v0)
	{
	unsigned __int64 r0 = Scaleform_HashSetBase_findIndexCore_MeshCacheItem(apThis, key, (unsigned __int64)key->u18 & v0->u8);
	if ((__int64)r0 >= 0)
	{
	if (pval)
	{
	unsigned __int64 v1 = r0 * 3;
	pval->u0 = v0->a20[v1];
	}
	return 1;
	}
	}
	return 0;
}
}   // namespace ns_Scaleform_HashSetBase_GetAlt_MeshCacheItem

// @f4 0x14243acc0  Scaleform/kernel/sf_hash.h:700
namespace ns_Scaleform_HashSetBase_findIndexCore_MeshCacheItem {
// Strided view of a list of pointers used as the lookup key.
struct MeshContent
{
    void* const* At(uint32_t i) const { return (void* const*)((const char*)data + i * stride); }

    void* const* data;      // 0x00
    uint32_t count;         // 0x08
    uint64_t stride;        // 0x10: bytes between elements
};

struct Object
{
    char pad00[0x34];
    uint32_t count;         // 0x34
    void** items;           // 0x38
};

inline bool operator==(Object* const& value, const MeshContent& key)
{
    if (value->count != key.count)
        return false;
    for (uint32_t i = 0; i < value->count; ++i)
    {
        if (value->items[i] != *key.At(i))
            return false;
    }
    return true;
}

struct Entry
{
    bool IsEmpty() const { return nextInChain == -2; }
    uint64_t GetCachedHash(uint64_t) const { return hashValue; }

    int64_t nextInChain;            // 0x00: -2 empty, -1 end of chain
    uint64_t hashValue;             // 0x08
    Object* value;        // 0x10
};

struct TableType
{
    uint64_t entryCount;            // 0x00
    uint64_t sizeMask;              // 0x08
    Entry entries[1];     // 0x10
};

// Scaleform HashSetBase::findIndexCore keyed by a pointer list.
struct HashSet
{
    const Entry& E(uint64_t index) const { return pTable->entries[index]; }

    int64_t Scaleform_HashSetBase_findIndexCore_MeshCacheItem(const MeshContent& key, uint64_t hashValue) const;

    TableType* pTable;
};

int64_t HashSet::Scaleform_HashSetBase_findIndexCore_MeshCacheItem(const MeshContent& key, uint64_t hashValue) const
{
    uint64_t index = hashValue;
    const Entry* e = &E(index);
    if (e->IsEmpty() || e->GetCachedHash(pTable->sizeMask) != index)
        return -1;
    for (;;)
    {
        if (e->GetCachedHash(pTable->sizeMask) == hashValue && e->value == key)
            return index;
        index = e->nextInChain;
        if (index == (uint64_t)-1)
            break;
        e = &E(index);
    }
    return -1;
}
}   // namespace ns_Scaleform_HashSetBase_findIndexCore_MeshCacheItem

// @f4 0x14243ae20  Scaleform/render/Render_MeshCache.h:189
namespace ns_Scaleform_Render_MeshCacheItem_MeshContent_ctor {
struct Block
{
    char pad00[0x40];
    char* data;                 // 0x40
};

struct Source
{
    char pad00[0x48];
    uint32_t used;              // 0x48
    char pad4c[0x58 - 0x4c];
    uint32_t limit;             // 0x58
};

void Scaleform_Render_Primitive_updateMeshIndicies_Impl(Source* source);

struct Range
{
    char* begin;                // 0x00
    uint64_t count;             // 0x08
    uint64_t stride;            // 0x10
    uint32_t hash;              // 0x18
};

struct Entry
{
    char pad00[0x28];
    int kind;                   // 0x28
    char pad2c[0x40 - 0x2c];
    Block* block;     // 0x40
    uint32_t count;             // 0x48
    uint32_t first;             // 0x4c
};

Range Scaleform_Render_MeshCacheItem_MeshContent_ctor(Entry* pbatch)
{
    Source* source = (Source*)pbatch->block;
    if (source->limit < source->used)
        Scaleform_Render_Primitive_updateMeshIndicies_Impl(source);
    uint32_t n = 1;
    if (pbatch->kind != 2)
        n = pbatch->count;
    Range range;
    char* p = pbatch->block->data + (uint64_t)pbatch->first * 16 + 8;
    uint64_t h = 0;
    range.stride = 0x10;
    range.count = n;
    range.begin = p;
    if (n != 0)
    {
        uint64_t remaining = n;
        do
        {
            h ^= *(uint64_t*)p >> 5;
            p += 16;
        } while (--remaining != 0);
    }
    range.hash = (uint32_t)h;
    return range;
}
}   // namespace ns_Scaleform_Render_MeshCacheItem_MeshContent_ctor

// @f4 0x14243af60  Scaleform/render/Render_PrimitiveProcessor.cpp:35
extern "C" {
void* Scaleform_Render_Primitive_emitToHAL(void* arg1, void* arg2, void* arg3, void* arg4, void* arg5);
}

// Node whose tail holds the linked record and whose head carries a vtable.
// src: layout inferred from this function's field offsets
struct RecordNode {
    void* vtable;          // +0x00
    char reserved04[0x28]; // +0x04
    uint32_t flag;         // +0x30
    char reserved34[0xD4]; // +0x34
};

// Scaleform_Render_Primitive_EmitToHAL: forwards to the record visitor when the node is still live.
extern "C" void* Scaleform_Render_Primitive_EmitToHAL(void* owner, void* context, RecordNode* node)
{
    if (node->flag != 0)
        return node;
    return Scaleform_Render_Primitive_emitToHAL((char*)owner - 0x10, context, (char*)node + 0x48,
                         (char*)node + 0x108, node->vtable);
}

// @f4 0x14243afe0  Scaleform/render/Render_MeshCache.h:553
namespace ns_Scaleform_Render_MeshCache_GetHashPrimitive {
namespace Scaleform {
class MemoryHeap;
template<class T, int Stat> struct AllocatorLH;
template<class T, class H> class HashsetCachedEntry {
public:
    ptrdiff_t NextInChain;
    size_t HashValue;
    T Value;
    size_t GetCachedHash(size_t) const { return HashValue; }
};
template<class T, class HashF, class AltHashF, class Alloc, class Entry> class HashSetBase {
    struct TableType {
        size_t EntryCount, SizeMask;
        Entry Entries[1];
    };
    TableType* pTable;
    template<class K> ptrdiff_t findIndexCore(const K& key, size_t hash) const {
        ptrdiff_t index = hash;
        const Entry* entry = &pTable->Entries[index];
        if (entry->NextInChain == -2 || entry->GetCachedHash(pTable->SizeMask) != hash)
            return -1;
        for (;;) {
            if (entry->GetCachedHash(pTable->SizeMask) == hash && key == entry->Value)
                return index;
            index = entry->NextInChain;
            if (index == -1)
                return -1;
            entry = &pTable->Entries[index];
        }
    }
    template<class K> ptrdiff_t findIndexAlt(const K& key) const {
        if (!pTable)
            return -1;
        size_t hash = AltHashF()(key);
        return findIndexCore(key, hash & pTable->SizeMask);
    }
public:
    template<class K> bool GetAlt(const K& key, T* result) const {
        ptrdiff_t index = findIndexAlt(key);
        if (index >= 0) {
            if (result)
                *result = pTable->Entries[index].Value;
            return true;
        }
        return false;
    }
};
template<class T> struct ListNode { T* pPrev; T* pNext; };
template<class T, class Node = T> class List { ListNode<Node> Root; };

namespace Render {
class Mesh;
class MeshStagingNode;
class RQCacheInterface;
template<class T> class StrideArray {
    T* Data;
    size_t Size, Stride;
public:
    size_t GetSize() const { return Size; }
    const T& operator[](size_t index) const {
        return *reinterpret_cast<const T*>(reinterpret_cast<const char*>(Data) + index * Stride);
    }
};
class MeshCacheListSet;
class MeshCacheItemUseNode;
class MeshBase;
class MeshCacheItem : public ListNode<MeshCacheItem> {
    MeshCacheListSet* pCacheList;
    unsigned ListType, MeshType;
    List<MeshCacheItemUseNode> UseNodes;
    unsigned HashKey, MeshCount;
    MeshBase** pMeshes;
public:
    struct MeshContent {
        StrideArray<MeshBase*> Meshes;
        unsigned HashKey;
        bool operator==(const MeshCacheItem* item) const;
    };
    class HashFunctor {
    public:
        size_t operator()(const MeshContent& content) const { return content.HashKey; }
    };
};
inline bool MeshCacheItem::MeshContent::operator==(const MeshCacheItem* item) const
{
    if (item->MeshCount != unsigned(Meshes.GetSize()))
        return false;
    for (unsigned i = 0; i < item->MeshCount; ++i)
        if (item->pMeshes[i] != Meshes[i])
            return false;
    return true;
}
class MeshCacheItemUseNode : public ListNode<MeshCacheItemUseNode> {
    MeshCacheItem* pMeshItem;
public:
    void SetMeshItem(MeshCacheItem* item);
};
class PrimitiveBatch : public ListNode<PrimitiveBatch> {
public:
    MeshCacheItemUseNode CacheItem;
};

// The primary base exposes cache unlocking to the render queue; its spelling is inferred.
class CacheBase {
public:
    virtual ~CacheBase();
    virtual void UnlockBuffers() = 0;
};
class MeshCacheConfig {
public:
    virtual ~MeshCacheConfig();
};
struct MeshCacheParams {
    size_t MemReserve, MemLimit, MemGranularity, LRUTailSize;
    size_t StagingBufferSize, VBLockEvictSizeLimit;
    unsigned MaxBatchInstances, InstancingThreshold, NoBatchVerticesSizeThreshold;
    unsigned MaxVerticesSizeInBatch, MaxIndicesInBatch;
};
class MeshStagingBuffer {
    unsigned char* pBuffer;
    size_t BufferSize, TotalPinnedSize, PinSizeLimit;
    List<MeshStagingNode> StagingNodes;
};
class MeshCache : public CacheBase, public MeshCacheConfig {
    MemoryHeap* pHeap;
    RQCacheInterface* pRQCache;
    MeshCacheParams Params;
    MeshStagingBuffer StagingBuffer;
    typedef MeshCacheItem::HashFunctor HashFunctor;
    HashSetBase<MeshCacheItem*, HashFunctor, HashFunctor, AllocatorLH<MeshCacheItem*, 2>,
                HashsetCachedEntry<MeshCacheItem*, HashFunctor> > MeshSet;
public:
    bool GetHashPrimitive(PrimitiveBatch* batch, MeshCacheItem::MeshContent& content);
};

// src: PC_PDB_2019 0x14243afe0
bool MeshCache::GetHashPrimitive(PrimitiveBatch* pbatch, MeshCacheItem::MeshContent& mc)
{
    MeshCacheItem* item;
    if (!MeshSet.GetAlt(mc, &item))
        return false;
    pbatch->CacheItem.SetMeshItem(item);
    return true;
}
}}
}   // namespace ns_Scaleform_Render_MeshCache_GetHashPrimitive

// @f4 0x14243b050  Scaleform/render/Render_Primitive.h:1078
namespace ns_Scaleform_Render_PrimitiveBatch_GetMeshes_InstanceAdjusted {
namespace Scaleform { namespace Render {
class MeshBase;
template <class T>
class StrideArray {
public:
    StrideArray(T* p, size_t size, size_t stride) : pData(p), Size(size), Stride(stride) {}
    T* pData;
    size_t Size;
    size_t Stride;
};
struct PrimitiveMeshEntry { void* pFill; MeshBase* pMesh; };
class Primitive {
public:
    void Scaleform_Render_Primitive_updateMeshIndicies_Impl();   // update mesh indices (unnamed)
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    PrimitiveMeshEntry* MeshesData;   // 40
    unsigned MeshesSize;              // 48
    unsigned unk4c;
    uint64_t unk50;
    unsigned ModifyIndex;             // 58
};
class PrimitiveBatch {
public:
    enum BatchType { DP_Batch, DP_Virtual, DP_Instanced };
    StrideArray<MeshBase*> GetMeshes_InstanceAdjusted() const;
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    BatchType Type;          // 28
    uint32_t unk2c;
    uint64_t unk30, unk38;
    Primitive* pPrimitive;   // 40
    unsigned MeshCount;      // 48
    unsigned MeshIndex;      // 4c
};
}}

using namespace Scaleform::Render;

// src: PC_PDB_2019 0x14243b050
StrideArray<MeshBase*> PrimitiveBatch::GetMeshes_InstanceAdjusted() const {
    if (pPrimitive->ModifyIndex < pPrimitive->MeshesSize)
        pPrimitive->Scaleform_Render_Primitive_updateMeshIndicies_Impl();
    unsigned count = (Type == DP_Instanced) ? 1 : MeshCount;
    return StrideArray<MeshBase*>(&pPrimitive->MeshesData[MeshIndex].pMesh, count, sizeof(PrimitiveMeshEntry));
}
}   // namespace ns_Scaleform_Render_PrimitiveBatch_GetMeshes_InstanceAdjusted

// @f4 0x14243b0d0  Scaleform/render/Render_MeshCache.h:548
namespace ns_Scaleform_Render_MeshCache_MoveToCacheListFront {
// src: PC_PDB_2019 0x14243b0d0 (Scaleform::Render::MeshCache::MoveToCacheListFront, Render_PrimitiveProcessor.cpp)

namespace Scaleform {

typedef size_t UPInt;

template <class T>
struct ListNode
{
    union {
        T* pPrev;
        void* pVoidPrev;
    };
    union {
        T* pNext;
        void* pVoidNext;
    };

    void RemoveNode()
    {
        pPrev->pNext = pNext;
        pNext->pPrev = pPrev;
        pPrev = (T*)(UPInt)-1;
        pNext = (T*)(UPInt)-1;
    }
};

template <class T, class B = T>
class List
{
public:
    T* GetFirst() const { return Root.pNext; }

    void PushFront(T* p)
    {
        p->pNext = Root.pNext;
        p->pPrev = (T*)&Root;
        Root.pNext->pPrev = p;
        Root.pNext = p;
    }

    ListNode<B> Root;
};

namespace Render {

enum MeshCacheListType
{
    MCL_Uncached = -1,
    MCL_InFlight,
    MCL_PrevFrame,
    MCL_ThisFrame,
    MCL_LRUTail,
    MCL_PendingFree,
    MCL_ItemCount
};

class MeshCacheItem;

class MeshCacheListSet
{
public:
    struct ListSlot
    {
        List<MeshCacheItem> Items;
        UPInt Size;
    };

    void Remove(MeshCacheItem* p);
    void PushFront(MeshCacheListType list, MeshCacheItem* p);

    void* pCache;                      // 00
    ListSlot Slots[MCL_ItemCount];     // 08
};

class MeshCacheItem : public ListNode<MeshCacheItem>
{
public:
    MeshCacheListSet* pCacheList;  // 10
    MeshCacheListType ListType;    // 18
    int Type;                      // 1c
    char pad20[0x20];
    UPInt AllocSize;               // 40
};

inline void MeshCacheListSet::Remove(MeshCacheItem* p)
{
    p->RemoveNode();
    Slots[p->ListType].Size -= p->AllocSize;
}

inline void MeshCacheListSet::PushFront(MeshCacheListType list, MeshCacheItem* p)
{
    p->ListType = list;
    Slots[list].Items.PushFront(p);
    Slots[list].Size += p->AllocSize;
}

class MeshCache
{
public:
    void MoveToCacheListFront(MeshCacheListType list, MeshCacheItem* p);
};

void MeshCache::MoveToCacheListFront(MeshCacheListType list, MeshCacheItem* p)
{
    if (p) {
        MeshCacheListSet* cacheList = p->pCacheList;
        cacheList->Remove(p);
        p->pCacheList->PushFront(list, p);
    }
}

}  // namespace Render
}  // namespace Scaleform
}   // namespace ns_Scaleform_Render_MeshCache_MoveToCacheListFront

// @f4 0x14243b150  Scaleform/render/Render_PrimitiveProcessor.cpp:26
extern uint64_t Scaleform_Render_PrimitivePrepareBuffer_ProcessPrimitive(uint64_t, uint64_t);
extern void Scaleform_Render_PrimitivePrepareBuffer_StartPrimitive(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);

uint64_t Scaleform_Render_Primitive_Prepare(int64_t self,int64_t item,uint64_t *qp,uint8_t waitForCache)
{
  uint64_t processPrimitive;

  if (*(int *)((int64_t)qp + 0x2c) != 0) {
    return 0;
  }
  if (item != qp[9]) {
    Scaleform_Render_PrimitivePrepareBuffer_StartPrimitive((uint64_t)(qp + 9), (uint64_t)(item), (uint64_t)(self + -0x10), (uint64_t)(qp + 0x21), (uint64_t)(*qp), (uint64_t)(qp[1]));
  }
  processPrimitive = Scaleform_Render_PrimitivePrepareBuffer_ProcessPrimitive((uint64_t)(qp + 9), (uint64_t)(waitForCache));
  return processPrimitive;
}

// @f4 0x14243b1c0  Scaleform/render/Render_PrimitiveProcessor.cpp:151
namespace ns_Scaleform_Render_PrimitivePrepareBuffer_ProcessPrimitive {
// src: Scaleform GFx 4.3.28, Src/Render/Render_PrimitiveProcessor.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x14243b1c0
typedef __int64 ptrdiff_t;
namespace Scaleform {
typedef size_t              UPInt;
typedef ptrdiff_t           SPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef UInt8               UByte;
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
template<class T>
struct ListNode
{
    union {
        T*    pPrev;
        void* pVoidPrev;
    };
    union {
        T*    pNext;
        void* pVoidNext;
    };
    void    RemoveNode()
    {
        pPrev->pNext = pNext;
        pNext->pPrev = pPrev;
        pPrev = reinterpret_cast<T*>(~UPInt(0));
        pNext = reinterpret_cast<T*>(~UPInt(0));
    }
};
template<class T, class B = T> class List
{
public:
    typedef T ValueType;
    bool IsNull (const ValueType* p) const { return p == (const T*)(const B*)&Root; }
    void PushFront(ValueType* p)
    {
        p->pNext          =  Root.pNext;
        p->pPrev          = (ValueType*)&Root;
        Root.pNext->pPrev =  p;
        Root.pNext        =  p;
    }
private:
    ListNode<B> Root;
};
}
namespace Scaleform {
struct MemAddressStub { };
typedef MemAddressStub* MemAddressPtr;
}
namespace Scaleform {
class RefCountImplCore
{
protected:
    int    RefCount;
public:
     virtual ~RefCountImplCore();
};
class RefCountNTSImplCore
{
};
class RefCountImpl : public RefCountImplCore
{
};
class RefCountVImpl : public RefCountImplCore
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
class RefCountBaseV : public RefCountBaseStatImpl<RefCountVImpl, Stat>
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
class AllocAddr
{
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
}
namespace Scaleform {
struct ArrayDefaultPolicy
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
    typedef T                                           ValueType;
    ValueType*  Data;
    UPInt       Size;
    SizePolicy  Policy;
};
template<class T, class Allocator, class SizePolicy> struct ArrayData :
ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class ArrayData> class ArrayBase
{
public:
    typedef typename ArrayData::ValueType       ValueType;
    UPInt   GetSize()       const       { return Data.Size;  }
    const ValueType& operator [] (UPInt index) const
    {
        return Data.Data[index];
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
template<class C, class HashF>
class HashsetCachedEntry
{
public:
    SPInt       NextInChain;
    UPInt       HashValue;
    C           Value;
    bool    IsEmpty() const          { return NextInChain == -2;  }
    UPInt   GetCachedHash(UPInt maskValue) const  { (maskValue); return HashValue; }
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSetBase
{
public:
    template<class K>
    bool GetAlt(const K& key, C* pval) const
    {
        SPInt   index = findIndexAlt(key);
        if (index >= 0)
        {
            if (pval)
                *pval = E(index).Value;
            return true;
        }
        return false;
    }
private:
    template<class K>
    SPInt findIndexAlt(const K& key) const
    {
        if (pTable == 0)
            return -1;
        UPInt hashValue = AltHashF()(key) & pTable->SizeMask;
        return findIndexCore(key, hashValue);
    }
    template<class K>
    SPInt findIndexCore(const K& key, UPInt hashValue) const
    {
        UPInt           index = hashValue;
        const Entry*    e     = &E(index);
        if (e->IsEmpty() || (e->GetCachedHash(pTable->SizeMask) != index))
            return -1;
        while(1)
        {
            if (e->GetCachedHash(pTable->SizeMask) == hashValue && e->Value == key)
            {
                return index;
            }
            index = e->NextInChain;
            if (index == (UPInt)-1)
                break;
            e = &E(index);
        }
        return -1;
    }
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
class HashSetLH : public HashSet<C, HashF, AltHashF, AllocatorLH<C, SID>, Entry>
{
};
}
namespace Scaleform { namespace Render {
template <class T>
class RectData
{
};
template <class T>
class Rect : public RectData<T>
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
namespace MatrixPoolImpl {
    class HMatrix;
}
    using MatrixPoolImpl::HMatrix;
}}
namespace Scaleform { namespace Render { namespace MatrixPoolImpl {
class HMatrixConstants
{
};
class HMatrix : public HMatrixConstants
{
};
}}}
namespace Scaleform { namespace Render {
template<class C>
class StrideArray
{
    C*      pData;
    UPInt   Size;
    UPInt   StrideSize;
public:
    StrideArray(C* data, UPInt size, UPInt strideSize = sizeof(C))
        : pData(data), Size(size), StrideSize(strideSize)
    { }
    UPInt   GetSize() const { return Size; }
    const C& operator[] (UPInt index) const
    {
        return *(const C*)(((const UByte*)pData) + index * StrideSize);
    }
};
}}
namespace Scaleform { namespace Render {
class HAL;
}}
namespace Scaleform { namespace Render {
enum ImageTarget
{
    ImageTarget_Any       = 0,
    ImageTarget_X360      = 0x2000,
    ImageTarget_PS3       = 0x3000,
    ImageTarget_Wii       = 0x4000,
    ImageTarget_3DS       = 0x5000,
    ImageTarget_PSVita    = 0x6000,
    ImageTarget_WiiU      = 0x7000,
    ImageTarget_Adreno    = 0x8000,
    ImageTarget_DX11      = 0x9000,
    ImageTarget_Orbis     = 0xA000,
    ImageTarget_Mask      = 0xF000
};
enum ImageStorage
{
    ImageStorage_Linear   = 0,
    ImageStorage_Swizzle  = 0x10000,
    ImageStorage_Tile     = 0x20000,
    ImageStorage_Mask     = 0x30000
};
class Image;
class ImageBase : public RefCountBaseV<Image, Stat_Image_Mem>
{
};
}}
namespace Scaleform { namespace Render {
struct VertexFormat
{
};
}}
namespace Scaleform { namespace Render {
class MeshCacheItem;
struct MeshStagingNode : public ListNode<MeshStagingNode>
{
};
class MeshBase : public RefCountBase<MeshBase, StatRender_MeshCacheMgmt_Mem>, public MeshStagingNode
{
};
class Mesh : public MeshBase
{
public:
    enum MeshUseStatus GetUseStatus() const;
};
class PrimitiveFill : public RefCountBaseNTS<PrimitiveFill, StatRender_TreeCache_Mem>
{
};
class CacheBase
{
public:
    virtual ~CacheBase() ;
    virtual void UnlockBuffers() = 0;
};
class RQCacheInterface
{
};
class RenderQueueProcessor;
class PrimitiveEmitBuffer;
class MeshCache;
class RenderQueueItem
{
public:
    enum QIPrepareResult
    {
        QIP_Done,
        QIP_NeedCache,
    };
    class Interface
    {
    public:
        virtual void             EmitToHAL(RenderQueueItem&, RenderQueueProcessor&) ;
    };
};
class Primitive : public RefCountBase<Primitive, StatRender_RenderPipeline_Mem>,
                  public RenderQueueItem::Interface
{
    friend class PrimitiveBatch;
public:
    HAL*                    pHAL;
    Ptr<PrimitiveFill>      pFill;
    List<PrimitiveBatch>    Batches;
    const UByte             MatricesPerMesh;
    struct MeshEntry
    {
        HMatrix   M;
        Ptr<Mesh> pMesh;
    };
    ArrayLH<MeshEntry> Meshes;
    unsigned           ModifyIndex;
    unsigned    GetMeshCount() const { return (unsigned)Meshes.GetSize();}
    void    UpdateMeshIndicies()
    {
        if (ModifyIndex < GetMeshCount())
            Scaleform_Render_Primitive_updateMeshIndicies_Impl();
    }
protected:
    void    Scaleform_Render_Primitive_updateMeshIndicies_Impl();
};
struct MeshCacheItemUseNode : public ListNode<MeshCacheItemUseNode>
{
    MeshCacheItem* pMeshItem;
    void        SetMeshItem(MeshCacheItem* p);
};
class PrimitiveBatch : public ListNode<PrimitiveBatch>
{
    friend class PrimitivePrepareBuffer;
public:
    enum BatchType
    {
        DP_Single,
        DP_Batch,
        DP_Instanced,
        DP_Virtual,
        DP_Failed,
        DP_None,
        DP_DrawableCount = DP_Instanced+1,
    };
    MeshCacheItemUseNode MeshNode;
    BatchType            Type;
    const VertexFormat*  pFormat;
    bool                 LargeMesh;
protected:
    Primitive*  pPrimitive;
    unsigned    MeshCount;
    unsigned    MeshIndex;
public:
    StrideArray<MeshBase*> GetMeshes_InstanceAdjusted() const
    {
        pPrimitive->UpdateMeshIndicies();
        return StrideArray<MeshBase*>((MeshBase**)(void*)&pPrimitive->Meshes[MeshIndex].pMesh,
                                      IsInstanced() ? 1 : MeshCount,
                                      sizeof(Primitive::MeshEntry));
    }
    MeshCacheItem* GetCacheItem() const         { return MeshNode.pMeshItem; }
    void        SetCacheItem(MeshCacheItem* p)  { MeshNode.SetMeshItem(p); }
    bool        IsVirtual() const   { return Type == DP_Virtual; }
    bool        IsInstanced() const { return Type == DP_Instanced; }
};
}}
namespace Scaleform { namespace Render {
struct MeshCacheParams
{
    UPInt    MemReserve;
    UPInt    MemLimit;
    UPInt    MemGranularity;
    UPInt    LRUTailSize;
    UPInt    StagingBufferSize;
    UPInt    VBLockEvictSizeLimit;
    unsigned MaxBatchInstances;
    unsigned InstancingThreshold;
    unsigned NoBatchVerticesSizeThreshold;
    unsigned MaxVerticesSizeInBatch;
    unsigned MaxIndicesInBatch;
};
class MeshCacheConfig
{
public:
    virtual ~MeshCacheConfig() ;
};
}}
namespace Scaleform { namespace Render {
enum MeshCacheListType
{
    MCL_Uncached,
    MCL_InFlight,
    MCL_ThisFrame,
    MCL_PrevFrame,
    MCL_LRUTail,
    MCL_PendingFree,
    MCL_ItemCount
};
class MeshCacheItem : public ListNode<MeshCacheItem>
{
    friend class MeshCacheListSet;
    MeshCacheListSet*   pCacheList;
    MeshCacheListType   ListType;
public:
    List<MeshCacheItemUseNode> PrimitiveBatches;
    unsigned   MeshCount;
    MeshBase** pMeshes;
    UPInt       AllocSize;
    inline void     MoveToCacheListFront(MeshCacheListType list);
    static UPInt    CalcHashKey(const StrideArray<MeshBase*>& meshes)
    {
        UPInt i, key = 0;
        for (i = 0; i< meshes.GetSize(); i++)
            key ^= ((UPInt)meshes[i]) >> 5;
        return key;
    }
    struct MeshBaseContent
    {
        StrideArray<MeshBase*> Meshes;
        unsigned   HashKey;
        MeshBaseContent(const StrideArray<MeshBase*>& meshes)
          : Meshes(meshes),
            HashKey((unsigned)MeshCacheItem::CalcHashKey(meshes))
        { }
    };
    struct MeshContent : public MeshBaseContent
    {
        MeshContent(PrimitiveBatch* pbatch)
          : MeshBaseContent(pbatch->GetMeshes_InstanceAdjusted())
        { }
    };
    class HashFunctor
    {
    public:
        UPInt operator()(const MeshBaseContent &c) const { return c.HashKey; }
    };
    typedef MeshBaseContent AltLookupKey;
    inline bool    Equals(const StrideArray<MeshBase*>& meshes)
    {
        if (MeshCount != (unsigned)meshes.GetSize())
            return false;
        for (unsigned i = 0; i < MeshCount; i++)
            if (pMeshes[i] != meshes[i])
                return false;
        return true;
    }
};
inline bool operator == (MeshCacheItem* pmeshData, const MeshCacheItem::AltLookupKey& key)
{
    return pmeshData->Equals(key.Meshes);
}
class  MeshCacheListSet
{
public:
    struct ListSlot : public List<MeshCacheItem>
    {
        UPInt Size;
    };
private:
    MeshCache*   pCache;
    ListSlot     Slots[MCL_ItemCount];
public:
    void    PushFront(MeshCacheListType type, MeshCacheItem* p)
    {
        p->ListType = type;
        Slots[type].PushFront(p);
        Slots[type].Size += p->AllocSize;
    }
    void    RemoveNode(MeshCacheItem* p)
    {
        p->RemoveNode();
        Slots[p->ListType].Size -= p->AllocSize;
    }
};
inline void       MeshCacheItem::MoveToCacheListFront(MeshCacheListType list)
{
    pCacheList->RemoveNode(this);
    pCacheList->PushFront(list, this);
}
class MeshStagingBuffer
{
    UByte*  pBuffer;
    UPInt   BufferSize;
    UPInt   TotalPinnedSize;
    UPInt   PinSizeLimit;
    List<MeshStagingNode>  MeshList;
};
class MeshCache : public CacheBase, public MeshCacheConfig
{
public:
    typedef HashSetLH<MeshCacheItem*,
                      MeshCacheItem::HashFunctor> CacheItemHashType;
    MemoryHeap*         pHeap;
    RQCacheInterface*   pRQCaches;
    MeshCacheParams     Params;
    MeshStagingBuffer   StagingBuffer;
    CacheItemHashType   BatchCacheItemHash;
    enum QueueMode
    {
        QM_WaitForFences,
        QM_ExtendLocks
    };
    virtual QueueMode GetQueueMode() const ;
    virtual void    BeginFrame() ;
    virtual void    EndFrame()      = 0;
    virtual bool      LockBuffers() ;
    virtual bool      AreBuffersLocked() const ;
    virtual MeshUseStatus GetItemUseStatus(const MeshCacheItem* item);
    void            MoveToCacheListFront(MeshCacheListType list, MeshCacheItem* p)
    {
        if (p) { p->MoveToCacheListFront(list); }
    }
    bool            GetHashPrimitive(PrimitiveBatch* pbatch, MeshCacheItem::MeshContent &mc)
    {
        MeshCacheItem* pmesh;
        if (BatchCacheItemHash.GetAlt(mc, &pmesh))
        {
            pbatch->SetCacheItem(pmesh);
            return true;
        }
        return false;
    }
    virtual UPInt   Evict(MeshCacheItem* p, AllocAddr* pallocator = 0, MeshBase* pskipMesh = 0) = 0;
    virtual bool    PreparePrimitive(PrimitiveBatch* pbatch,
                                     MeshCacheItem::MeshContent &mc, bool waitForCache) = 0;
};
}}
namespace Scaleform { namespace Render {
struct RQPrepareBuffer
{
private:
    void* pItem;
};
}}
namespace Scaleform { namespace Render {
class PrimitivePrepareBuffer : public RQPrepareBuffer
{
public:
    typedef RenderQueueItem::QIPrepareResult QIPrepareResult;
    QIPrepareResult ProcessPrimitive(bool waitForCache);
private:
    enum ProcessorState
    {
        PS_Loop,
        PS_NeedCache
    };
    PrimitiveEmitBuffer* pEmitBuffer;
    HAL*                 pHal;
    MeshCache*           pCache;
    Primitive*           pPrimitive;
    unsigned             MaximumBatchCount;
    const VertexFormat *pSourceVFormat;
    const VertexFormat  *pSingleVFormat, *pBatchVFormat, *pInstancedVFormat;
    ProcessorState  State;
    PrimitiveBatch* pPrepare, *pPrepareTail;
    PrimitiveBatch* pConvert;
    bool            Converting;
    Primitive*      getPrimitive() const { return pPrimitive; }
    inline bool     batchConvertBegin();
    void            batchConvertStep();
};
}}
namespace Scaleform { namespace Render {
PrimitivePrepareBuffer::QIPrepareResult
PrimitivePrepareBuffer::ProcessPrimitive(bool waitForCache)
{
    List<PrimitiveBatch>& batches = getPrimitive()->Batches;
    while(!batches.IsNull(pPrepare))
    {
        while (pPrepare != pPrepareTail)
        {
            if (!pPrepare->GetCacheItem())
            {
                MeshCacheItem::MeshContent mc(pPrepare);
                if (pPrepare->Type != PrimitiveBatch::DP_Failed)
                {
                    if ((State == PS_Loop) && pCache->GetHashPrimitive(pPrepare, mc))
                    {
                    }
                    else if (!pCache->PreparePrimitive(pPrepare, mc, waitForCache))
                    {
                        State = PS_NeedCache;
                        return RenderQueueItem::QIP_NeedCache;
                    }
                }
                State = PS_Loop;
                waitForCache = false;
            }
            pCache->MoveToCacheListFront(MCL_InFlight, pPrepare->GetCacheItem());
            pPrepare = pPrepare->pNext;
        }
        if (!Converting)
        {
            while(!batches.IsNull(pConvert) && !pConvert->IsVirtual())
            {
                pPrepareTail = pConvert;
                pConvert     = pConvert->pNext;
            }
            if (batches.IsNull(pConvert))
            {
                 pPrepareTail = pConvert;
                 continue;
            }
            if (!batchConvertBegin())
                continue;
        }
        batchConvertStep();
    }
    return RenderQueueItem::QIP_Done;
}
bool PrimitivePrepareBuffer::batchConvertBegin()
{
    pConvert->pPrimitive->UpdateMeshIndicies();
    if (pConvert->MeshCount == 0)
        return false;
    Converting = true;
    return true;
}
}}
}   // namespace ns_Scaleform_Render_PrimitivePrepareBuffer_ProcessPrimitive

// @f4 0x14243b430  Scaleform/render/Render_PrimitiveProcessor.cpp:98
namespace ns_Scaleform_Render_PrimitivePrepareBuffer_StartPrimitive {
struct PrimitiveFill
{
    char pad00[0x10];
    uint32_t Data_Type;                    // 0x10
    char pad14[0x1c];
    void* data;                     // 0x30
};

struct Primitive
{
    char pad00[0x20];
    PrimitiveFill* info;           // 0x20
    char pad28[8];
    void* cursor;                   // 0x30
};

class HAL
{
public:
    virtual void v00();
    virtual void initHAL();
    virtual void initMatrices();
    virtual void shutdownHAL();
    virtual void IsInitialized();
    virtual void BeginFrame();
    virtual void EndFrame();
    virtual void FinishFrame();
    virtual void Flush();
    virtual void BeginScene();
    virtual void EndScene();
    virtual void beginDisplay();
    virtual void endDisplay();
    virtual void v0d();
    virtual void v0e();
    virtual void CalcHWViewMatrix();
    virtual void GetOrientationMatrix();
    virtual void updateViewport();
    virtual void clearSolidRectangle();
    virtual void GetRenderBufferManager();
    virtual void GetDefaultRenderTarget();
    virtual void CreateRenderTarget();
    virtual void CreateTempRenderTarget();
    virtual void SetRenderTarget();
    virtual void PushRenderTarget();
    virtual void PopRenderTarget();
    virtual void createDefaultRenderBuffer();
    virtual void destroyRenderBuffers();
    virtual void CreatePrimitiveFill();
    virtual void IsPrepassRequired();
    virtual void SetDisplayPass();
    virtual void GetDisplayPass();
    virtual void DrawBundleEntries();
    virtual void Draw();
    virtual void DrawProcessedPrimitive();
    virtual void DrawProcessedComplexMeshes();
    virtual void PushMask_BeginSubmit();
    virtual void EndMaskSubmit();
    virtual void PopMask();
    virtual void PushBlendMode();
    virtual void PopBlendMode();
    virtual void applyBlendModeEnable();
    virtual void applyBlendModeImpl();
    virtual void applyBlendModeEnableImpl();
    virtual void shouldRenderTargetBlend();
    virtual void IsRasterModeSupported();
    virtual void PrepareCacheable();
    virtual void PushFilters();
    virtual void PopFilters();
    virtual void drawUncachedFilter();
    virtual void drawCachedFilter();
    virtual void DrawableCommandGetFlags();
    virtual void DrawableCxform();
    virtual void DrawableCompare();
    virtual void DrawableCopyChannel();
    virtual void DrawableMerge();
    virtual void DrawableCopyPixels();
    virtual void DrawablePaletteMap();
    virtual void DrawableCopyback();
    virtual void GetStats();
    virtual void GetEvent();
    virtual void GetTextureManager();
    virtual void GetMeshCache();
    virtual void GetRQCacheInterface();
    virtual void GetRQProcessor();
    virtual void GetRenderSync();
    virtual void Read(uint32_t id, void* data, void** a, void** b, void** c, int flag);     // 0x210
    virtual int Count(Primitive* source);                                  // 0x218
};

struct PrimitivePrepareBuffer
{
    void* f00;                      // 0x00
    void* f08;                      // 0x08
    HAL* reader;       // 0x10
    void* f18;                      // 0x18
    Primitive* source;       // 0x20
    int count;                      // 0x28
    void* data;                     // 0x30
    void* a;                        // 0x38
    void* b;                        // 0x40
    void* c;                        // 0x48
    int f50;                        // 0x50
    void* cur0;                     // 0x58
    void* cur1;                     // 0x60
    void* cur2;                     // 0x68
    uint8_t f70;                    // 0x70

    void Scaleform_Render_PrimitivePrepareBuffer_StartPrimitive(void* p0, Primitive* src, void* p1, HAL* rd, void* p3);
};

void PrimitivePrepareBuffer::Scaleform_Render_PrimitivePrepareBuffer_StartPrimitive(void* item, Primitive* p, void* emitBuffer, HAL* hal, void* cache)
{
    f00 = item;
    f08 = emitBuffer;
    reader = hal;
    f18 = cache;
    source = p;
    count = 0;
    data = p->info->data;
    if (data)
    {
        hal->Read(p->info->Data_Type, data, &a, &b, &c, 0);
        count = reader->Count(p);
    }
    else
    {
        c = 0;
        b = 0;
        a = 0;
    }
    f50 = 0;
    void* cursor = p->cursor;
    f70 = 0;
    cur2 = cursor;
    cur1 = cursor;
    cur0 = cursor;
}
}   // namespace ns_Scaleform_Render_PrimitivePrepareBuffer_StartPrimitive

// @f4 0x14243b500  Scaleform/render/Render_PrimitiveProcessor.cpp:552
namespace ns_Scaleform_Render_PrimitivePrepareBuffer_attemptMergeBatches {
// src: PC_PDB_2019 0x14243b500 (function name, class names)
// src: PDB 1.10.155 (member and parameter names, layouts, base classes, virtual slots, enum values, helpers)
namespace Scaleform
{
    namespace Render
    {
        // src: PDB 1.10.155 (member, IsEmitting)
        struct RQEmitBuffer
        {
            bool IsEmitting(void* item) const { return item == pItem; }

            void* pItem;
        };

        // src: PDB 1.10.155 (member, GetItem)
        struct RQPrepareBuffer
        {
            void* GetItem() const { return pItem; }

            void* pItem;
        };

        // src: PDB 1.10.155 (member)
        struct VertexFormat
        {
            unsigned int Size;
        };

        // src: PDB 1.10.155 (members)
        struct MeshCacheParams
        {
            uint8_t unknown000[0x3c];
            unsigned int MaxVerticesSizeInBatch;
            unsigned int MaxIndicesInBatch;
        };

        // src: PDB 1.10.155 (slots)
        class CacheBase
        {
        public:
            virtual ~CacheBase();
            virtual void UnlockBuffers() = 0;
        };

        // src: PDB 1.10.155 (slots)
        class MeshCacheConfig
        {
        public:
            virtual ~MeshCacheConfig();
            virtual void unknown008();
            virtual const MeshCacheParams& GetParams() const = 0;
        };

        class MeshCache : public CacheBase, public MeshCacheConfig
        {
        };

        // src: PDB 1.10.155 (BatchType, members, CalcMeshSizes, ClearCacheItem, RemoveAndFree)
        class PrimitiveBatch
        {
        public:
            enum BatchType
            {
                DP_Single = 0,
                DP_Batch = 1,
                DP_Instanced = 2
            };

            void CalcMeshSizes(unsigned int* pvertexCount, unsigned int* pindexCount);
            void ClearCacheItem();
            void RemoveAndFree();

            uint8_t unknown000[0x28];
            BatchType Type;
            uint8_t unknown02c[0xc];
            bool LargeMesh;
            uint8_t unknown039[0xf];
            unsigned int MeshCount;
            unsigned int MeshIndex;
        };

        // src: PDB 1.10.155 (base, member)
        class PrimitiveEmitBuffer : public RQEmitBuffer
        {
        public:
            PrimitiveBatch* pDraw;
        };

        // src: PDB 1.10.155 (base, members, attemptMergeBatches, patchEmitDrawStartIfEq)
        class PrimitivePrepareBuffer : public RQPrepareBuffer
        {
        public:
            PrimitiveEmitBuffer* pEmitBuffer;
            uint8_t unknown010[0x8];
            MeshCache* pCache;
            uint8_t unknown020[0x8];
            unsigned int MaximumBatchCount;
            uint8_t unknown02c[0x14];
            const VertexFormat* pBatchVFormat;
            uint8_t unknown048[0x10];
            PrimitiveBatch* pPrepare;
            uint8_t unknown060[0x8];
            PrimitiveBatch* pConvert;
            bool Converting;

        private:
            bool attemptMergeBatches(PrimitiveBatch* pfirst, PrimitiveBatch* psecond, PrimitiveBatch* pother,
                                     PrimitiveBatch* pknown, unsigned int& knownVerticesSize,
                                     unsigned int& knownIndexCount);

            // declared inline by the library
            inline void patchEmitDrawStartIfEq(PrimitiveBatch* oldStart, PrimitiveBatch* newStart);
        };

        void PrimitivePrepareBuffer::patchEmitDrawStartIfEq(PrimitiveBatch* oldStart, PrimitiveBatch* newStart)
        {
            if (pEmitBuffer->IsEmitting(GetItem()))
            {
                if (pEmitBuffer->pDraw == oldStart)
                {
                    pEmitBuffer->pDraw = newStart;
                }
            }
        }

        bool PrimitivePrepareBuffer::attemptMergeBatches(PrimitiveBatch* pfirst, PrimitiveBatch* psecond,
                                                         PrimitiveBatch* pother, PrimitiveBatch* pknown,
                                                         unsigned int& knownVerticesSize, unsigned int& knownIndexCount)
        {
            if (pother->LargeMesh || !pBatchVFormat ||
                ((pother->Type != PrimitiveBatch::DP_Batch) && (pother->Type != PrimitiveBatch::DP_Single)))
            {
                return false;
            }

            const MeshCacheParams& cacheParams = pCache->GetParams();
            unsigned int meshCount = pfirst->MeshCount + psecond->MeshCount;
            if (meshCount > MaximumBatchCount)
            {
                return false;
            }

            // room for the other batch's meshes
            unsigned int otherVertexCount, otherIndexCount;
            pother->CalcMeshSizes(&otherVertexCount, &otherIndexCount);

            if (((knownVerticesSize + otherVertexCount * pBatchVFormat->Size) > cacheParams.MaxVerticesSizeInBatch) ||
                ((knownIndexCount + otherIndexCount) > cacheParams.MaxIndicesInBatch))
            {
                return false;
            }

            // the known batch takes over both; the first batch has the smaller mesh index
            pknown->MeshCount = meshCount;
            pknown->MeshIndex = pfirst->MeshIndex;
            pknown->Type = PrimitiveBatch::DP_Batch;
            pknown->ClearCacheItem();

            pother->RemoveAndFree();

            patchEmitDrawStartIfEq(pfirst, pknown);
            if (pPrepare == pfirst)
            {
                pPrepare = pknown;
            }
            pConvert = pknown;

            knownVerticesSize += otherVertexCount * pBatchVFormat->Size;
            knownIndexCount += otherIndexCount;

            // the conversion has to run again, the first mesh index changed
            Converting = false;
            return false;
        }
    }
}
}   // namespace ns_Scaleform_Render_PrimitivePrepareBuffer_attemptMergeBatches

// @f4 0x14243b640  Scaleform/render/Render_PrimitiveProcessor.cpp:229
namespace ns_Scaleform_Render_PrimitivePrepareBuffer_batchConvertBegin {
extern "C" void Scaleform_Render_Primitive_updateMeshIndicies_Impl(void* self);

struct Primitive {
    uint8_t unk00[0x48];
    uint32_t unk48;
    uint8_t unk4c[0x0c];
    uint32_t unk58;
};

struct PrimitiveBatch {
    uint8_t unk00[0x40];
    Primitive* unk40;
    uint32_t unk48;
};

struct PrimitivePrepareBuffer {
    uint8_t unk00[0x68];
    PrimitiveBatch* unk68;
    uint8_t unk70;
};

extern "C" bool Scaleform_Render_PrimitivePrepareBuffer_batchConvertBegin(PrimitivePrepareBuffer* self)
{
    Primitive* inner = self->unk68->unk40;
    if (inner->unk58 < inner->unk48) {
        Scaleform_Render_Primitive_updateMeshIndicies_Impl(inner);
    }
    if (self->unk68->unk48 == 0) {
        return false;
    }
    self->unk70 = 1;
    return true;
}
}   // namespace ns_Scaleform_Render_PrimitivePrepareBuffer_batchConvertBegin

// @f4 0x14243b680  Scaleform/render/Render_PrimitiveProcessor.cpp:263
namespace ns_Scaleform_Render_PrimitivePrepareBuffer_batchConvertStep {
// src: Scaleform GFx 4.3.28, Src/Render/Render_PrimitiveProcessor.cpp, PrimitivePrepareBuffer::batchConvertStep
// src: PC_PDB_2019 0x14243b680

namespace Scaleform { namespace Render {

class VertexFormat { public: unsigned Size; };
class Mesh
{
public:
    char pad[0x44];
    unsigned VertexCount;
    unsigned IndexCount;
    char pad2[0xe0 - 0x4c];
    bool LargeMesh;
};

struct MeshCacheParams
{
    char pad[0x34];
    unsigned InstancingThreshold;
    unsigned pad38;
    unsigned MaxVerticesSizeInBatch;
    unsigned MaxIndicesInBatch;
};

class MCBase1 { public: virtual void b1_0(); };
class MCBase2 { public: virtual void b2_0(); virtual void b2_1(); virtual const MeshCacheParams& GetParams() const; };

class MeshCache : public MCBase1
{
public:
    struct MeshResult
    {
        enum ResultType
        {
            Success_Staging          = 0x0,
            Success_LargeMesh        = 0x1,
            Fail_Staging_NoBuffer    = 0x2,
            Fail_LargeMesh_NeedCache = 0x3,
            Fail_LargeMesh_TooBig    = 0x5,
            Fail_LargeMesh_ThisFrame = 0x7,
            Fail_General             = 0x6
        };
        MeshResult(ResultType val) : Value(val) { }
        MeshResult(const MeshResult& arg) : Value(arg.Value) { }
        bool operator == (const MeshResult& other) { return Value == other.Value; }
        bool operator != (const MeshResult& other) { return Value != other.Value; }
        bool operator == (ResultType val)          { return Value == val; }
        bool operator != (ResultType val)          { return Value != val; }
        bool Succeded() const       { return Value <= Success_LargeMesh; }
        ResultType Value;
    };
    MCBase2 Sub;
    MeshResult GenerateMesh(Mesh* mesh, const VertexFormat* sourceFormat,
                             const VertexFormat* singleFormat, const VertexFormat* batchFormat,
                             bool waitForCache);
};

class Primitive;

class PrimitiveBatch
{
public:
    enum BatchType { DP_Single, DP_Batch, DP_Instanced, DP_Virtual, DP_Failed, DP_None };
    PrimitiveBatch* pPrev;
    PrimitiveBatch* pNext;
    char MeshNode[0x28 - 0x10];
    BatchType Type;
    unsigned pad2c;
    const VertexFormat* pFormat;
    bool LargeMesh;
    Primitive* pPrimitive;
    unsigned MeshCount;
    unsigned MeshIndex;

    static PrimitiveBatch* Create(Primitive* p, BatchType type, unsigned meshIndex, unsigned meshCount);
    void RemoveAndFree();
    PrimitiveBatch* GetNext() { return pNext; }
    PrimitiveBatch* GetPrev() { return pPrev; }
    void InsertNodeBefore(PrimitiveBatch* p)
    {
        p->pNext = pNext->pPrev;
        p->pPrev = pPrev;
        pPrev->pNext = p;
        pPrev = p;
    }
};

struct MeshEntry { void* M; Mesh* pMesh; };

class Primitive
{
public:
    char pad[0x28];
    PrimitiveBatch* RootPrev; PrimitiveBatch* RootNext;
    char pad2[0x40 - 0x38];
    MeshEntry* Meshes;
};

class PrimitiveEmitBuffer
{
public:
    void* pItem;
    PrimitiveBatch* pDraw;
};

class PrimitivePrepareBuffer
{
public:
    void batchConvertStep();
    bool attemptMergeBatches(PrimitiveBatch* pfirst, PrimitiveBatch* psecond,
                       PrimitiveBatch* pother, PrimitiveBatch* pknown,
                       unsigned& knownVerticesSize, unsigned& knownIndexCount);
    void patchEmitDrawStartIfEq(PrimitiveBatch* check, PrimitiveBatch* drawStart)
    {
        if (pItem == pEmitBuffer->pItem)
        {
            if (pEmitBuffer->pDraw == check)
                pEmitBuffer->pDraw = drawStart;
        }
    }

    void*                pItem;
    PrimitiveEmitBuffer* pEmitBuffer;
    void*                pHal;
    MeshCache*           pCache;
    Primitive*           pPrimitive;
    unsigned             MaximumBatchCount;
    const VertexFormat*  pSourceVFormat;
    const VertexFormat*  pSingleVFormat;
    const VertexFormat*  pBatchVFormat;
    const VertexFormat*  pInstancedVFormat;
    int                  State;
    PrimitiveBatch*      pPrepare;
    PrimitiveBatch*      pPrepareTail;
    PrimitiveBatch*      pConvert;
    bool                 Converting;
};

void PrimitivePrepareBuffer::batchConvertStep()
{
    MeshCache* __restrict cache = pCache;
    unsigned vertSum = 0;
    unsigned totalVerticesSize = 0;
    unsigned indexSum = 0;
    unsigned totalIndexCount = 0;
    Mesh*                     pprevMesh         = 0;
    unsigned                  tailRepeatCount   = 0;
    bool                      largeTailMesh     = false;
    bool                      meshTooBigFail    = false;
    PrimitiveBatch::BatchType tailMeshType      = PrimitiveBatch::DP_Batch;
    const MeshCacheParams&    params = cache->Sub.GetParams();

    unsigned                  instancingThreshold = params.InstancingThreshold;
    unsigned                  batchVertexSize = pBatchVFormat ? pBatchVFormat->Size : 0;
    bool                      instancingSupported = pInstancedVFormat ? true : false;

    Primitive* primitive = pConvert->pPrimitive;
    MeshEntry* convertMeshes = &primitive->Meshes[pConvert->MeshIndex];

    unsigned meshIndex;
    unsigned originalConvertMeshCount = pConvert->MeshCount;

    for (meshIndex = 0; meshIndex < originalConvertMeshCount; meshIndex++)
    {
        Mesh *pmesh = convertMeshes[meshIndex].pMesh;

        if (pmesh != pprevMesh)
        {
            if (instancingSupported && (tailRepeatCount >= instancingThreshold))
                break;
            tailRepeatCount = 1;
        }
        else
        {
            if (instancingSupported)
            {
                if (tailRepeatCount == MaximumBatchCount)
                    break;
                tailRepeatCount++;
                if (tailRepeatCount >= MaximumBatchCount)
                {
                    meshIndex++;
                    break;
                }
            }
            else
            {
                tailRepeatCount++;
            }
        }

        if (!pmesh->IndexCount)
        {
            MeshCache::MeshResult mr =
                pCache->GenerateMesh(pmesh, pSourceVFormat,
                                      pSingleVFormat, pBatchVFormat, false);
            if (!mr.Succeded() && (mr != MeshCache::MeshResult::Fail_LargeMesh_NeedCache))
            {
                if (mr == MeshCache::MeshResult::Fail_LargeMesh_TooBig)
                    meshTooBigFail = true;
                if (mr != MeshCache::MeshResult::Fail_LargeMesh_ThisFrame)
                {
                    tailMeshType = PrimitiveBatch::DP_Failed;
                }
            }
        }

        if ((pmesh->LargeMesh) || (tailMeshType == PrimitiveBatch::DP_Failed) || !pBatchVFormat)
        {
            instancingThreshold = 1;
            largeTailMesh       = true;
            meshIndex++;
            break;
        }

        if (((indexSum + pmesh->IndexCount) > params.MaxIndicesInBatch) ||
            ((vertSum + pmesh->VertexCount * batchVertexSize) > params.MaxVerticesSizeInBatch) ||
            (meshIndex >= MaximumBatchCount))
        {
            if (pmesh == pprevMesh)
                tailRepeatCount--;
            break;
        }

        indexSum += pmesh->IndexCount;
        vertSum  += pmesh->VertexCount * batchVertexSize;
        totalIndexCount   = indexSum;
        totalVerticesSize = vertSum;
        pprevMesh = pmesh;
    }

    Mesh *   pmesh           = convertMeshes[meshIndex-1].pMesh;
    unsigned repeatMeshIndex = meshIndex;

    if (instancingSupported)
    {
        while((repeatMeshIndex < pConvert->MeshCount) &&
            (convertMeshes[repeatMeshIndex].pMesh == pmesh) &&
            (tailRepeatCount < MaximumBatchCount))
        {
            tailRepeatCount++;
            repeatMeshIndex++;
        }
    }
    else
    {
        if (tailRepeatCount > 1)
            tailRepeatCount = 0;
    }

    if ((tailRepeatCount >= instancingThreshold) ||
        ((repeatMeshIndex == tailRepeatCount) && (tailRepeatCount != 1)) )
    {
        meshIndex = repeatMeshIndex;
    }
    else
    {
        tailRepeatCount = 0;
    }

    unsigned frontMeshCount = meshIndex - tailRepeatCount;

    if (frontMeshCount)
    {
        PrimitiveBatch* presult;

        if ((meshIndex == pConvert->MeshCount) && !tailRepeatCount)
        {
            pConvert->Type = PrimitiveBatch::DP_Batch;

            if (pPrepareTail != pConvert)
            {
                PrimitiveBatch* pprev = pConvert->GetPrev();
                attemptMergeBatches(pprev, pConvert,
                              pprev, pConvert, totalVerticesSize, totalIndexCount);
            }

            if (pConvert->GetNext() != reinterpret_cast<PrimitiveBatch*>(&pPrimitive->RootPrev))
                attemptMergeBatches(pConvert, pConvert->GetNext(),
                              pConvert->GetNext(), pConvert,
                              totalVerticesSize, totalIndexCount);

            presult = pConvert;
        }
        else
        {
            PrimitiveBatch* pnewChunk =
                PrimitiveBatch::Create(pConvert->pPrimitive, PrimitiveBatch::DP_Batch,
                                              pConvert->MeshIndex, frontMeshCount);
            presult = pnewChunk;

            pConvert->InsertNodeBefore(pnewChunk);
            pConvert->MeshIndex += frontMeshCount;
            pConvert->MeshCount -= frontMeshCount;

            patchEmitDrawStartIfEq(pConvert, pnewChunk);
            if (pPrepare == pConvert)
                pPrepare = pnewChunk;
        }

        if (presult->MeshCount == 1)
        {
            presult->Type    = PrimitiveBatch::DP_Single;
            presult->pFormat = pSingleVFormat;
        }
        else
        {
            presult->pFormat = pBatchVFormat;
        }

        pPrepareTail = pConvert;
    }

    if (tailRepeatCount)
    {
        if ((tailRepeatCount > 1) && (tailMeshType != PrimitiveBatch::DP_Failed))
            tailMeshType = PrimitiveBatch::DP_Instanced;
        else if (!meshTooBigFail)
            tailMeshType = PrimitiveBatch::DP_Single;

        PrimitiveBatch* pnewChunk =
            PrimitiveBatch::Create(pConvert->pPrimitive, tailMeshType,
                                          pConvert->MeshIndex, tailRepeatCount);
        pnewChunk->LargeMesh = largeTailMesh;

        if (tailMeshType == PrimitiveBatch::DP_Instanced)
            pnewChunk->pFormat = pInstancedVFormat;
        else if ((tailMeshType == PrimitiveBatch::DP_Single) ||
                 (tailMeshType == PrimitiveBatch::DP_Failed))
            pnewChunk->pFormat = pSingleVFormat;

        pConvert->InsertNodeBefore(pnewChunk);
        pConvert->MeshIndex += tailRepeatCount;
        pConvert->MeshCount -= tailRepeatCount;

        patchEmitDrawStartIfEq(pConvert, pnewChunk);
        if (pPrepare == pConvert)
            pPrepare = pnewChunk;

        if (pConvert->MeshCount == 0)
        {
            pConvert->RemoveAndFree();
            pConvert = pnewChunk;
        }
        pPrepareTail = pnewChunk;
    }

    if (meshIndex >= originalConvertMeshCount)
        Converting = false;
}

}}
}   // namespace ns_Scaleform_Render_PrimitivePrepareBuffer_batchConvertStep

// @f4 0x14243bb10  Scaleform/render/Render_PrimitiveProcessor.cpp:61
namespace ns_Scaleform_Render_Primitive_emitToHAL {
struct PrimitiveEmitBuffer;
struct Primitive;
struct PrimitivePrepareBuffer;
struct PrimitiveBatch;
class HAL;

struct PrimitiveEmitBuffer
{
	unsigned __int64 pItem;
	unsigned __int64 pDraw;
};

struct Primitive
{
	char pad00[0x28];
	PrimitiveBatch* Batches_Root_pPrev;
	unsigned __int64 Batches_Root_pNext;
	char pad38[0x10];
	unsigned int u48;
	char pad4c[0xc];
	unsigned int ModifyIndex;
    void emitToHAL(unsigned __int64 auiArg1, PrimitivePrepareBuffer* apArg2, PrimitiveEmitBuffer* apArg3, HAL* apArg4);
};

struct PrimitivePrepareBuffer
{
	unsigned __int64 pItem;
	char pad08[0x50];
	unsigned __int64 pPrepare;
};

struct PrimitiveBatch
{
	char pad00[0x8];
	unsigned __int64 pNext;
};

class HAL
{

public:
	virtual void V0();
	virtual void initHAL();
	virtual void initMatrices();
	virtual void shutdownHAL();
	virtual void IsInitialized();
	virtual void BeginFrame();
	virtual void EndFrame();
	virtual void FinishFrame();
	virtual void Flush();
	virtual void BeginScene();
	virtual void EndScene();
	virtual void beginDisplay();
	virtual void endDisplay();
	virtual void V13();
	virtual void V14();
	virtual void CalcHWViewMatrix();
	virtual void GetOrientationMatrix();
	virtual void updateViewport();
	virtual void clearSolidRectangle();
	virtual void GetRenderBufferManager();
	virtual void GetDefaultRenderTarget();
	virtual void CreateRenderTarget();
	virtual void CreateTempRenderTarget();
	virtual void SetRenderTarget();
	virtual void PushRenderTarget();
	virtual void PopRenderTarget();
	virtual void createDefaultRenderBuffer();
	virtual void destroyRenderBuffers();
	virtual void CreatePrimitiveFill();
	virtual void IsPrepassRequired();
	virtual void SetDisplayPass();
	virtual void GetDisplayPass();
	virtual void DrawBundleEntries();
	virtual void Draw();
	virtual void DrawProcessedPrimitive(Primitive*, unsigned __int64, unsigned __int64);
};

void Scaleform_Render_Primitive_updateMeshIndicies_Impl();

void Primitive::emitToHAL(unsigned __int64 item, PrimitivePrepareBuffer* prepareBuffer, PrimitiveEmitBuffer* emitBuffer, HAL* hal)
{
	unsigned __int64 v1;
	if (item != emitBuffer->pItem)
	{
	unsigned __int64 u302 = Batches_Root_pNext;
	emitBuffer->pItem = item;
	emitBuffer->pDraw = u302;
	v1 = u302;
	}
	else
	{
	v1 = emitBuffer->pDraw;
	}
	unsigned __int64 v3;
	if (item != prepareBuffer->pItem)
	{
	v3 = Batches_Root_pPrev->pNext;
	}
	else
	{
	unsigned __int64 u582 = prepareBuffer->pPrepare;
	emitBuffer->pDraw = u582;
	v3 = u582;
	}
	if (ModifyIndex < u48)
	{
	Scaleform_Render_Primitive_updateMeshIndicies_Impl();
	}
	hal->DrawProcessedPrimitive(this, v1, v3);
}
}   // namespace ns_Scaleform_Render_Primitive_emitToHAL

// @f4 0x14243bbc0  Scaleform/render/Render_PrimitiveProcessor.cpp:51
void Scaleform_Render_PrimitivePrepareBuffer_StartPrimitive(uint64_t* out, uint64_t a2, void* a1, uint64_t a4, uint64_t a5, uint64_t a6);
int Scaleform_Render_PrimitivePrepareBuffer_ProcessPrimitive(uint64_t* node, bool flag);

int Scaleform_Render_Primitive_prepare(void* self, uint64_t item, uint64_t* prepareBuffer, uint64_t emitBuffer, uint64_t hal, uint64_t cache, bool waitForCache)
{
    if (item != *prepareBuffer) {
        Scaleform_Render_PrimitivePrepareBuffer_StartPrimitive(prepareBuffer, item, self, emitBuffer, hal, cache);
    }
    return Scaleform_Render_PrimitivePrepareBuffer_ProcessPrimitive(prepareBuffer, waitForCache);
}

// @f4 0x142b37ee0  Scaleform/kernel/sf_array.h:61
extern Matrix3x4 Scaleform_Render_Matrix3x4_float_Identity;

// src: reasoned name, twin of 0x142b212d0 (zeroes a 3x4 float matrix and sets its diagonal to 1)
void InitIdentityMatrix()
{
    memset(&Scaleform_Render_Matrix3x4_float_Identity, 0, sizeof(Scaleform_Render_Matrix3x4_float_Identity));
    Scaleform_Render_Matrix3x4_float_Identity.rows[0][0] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity.rows[1][1] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity.rows[2][2] = 1.0f;
}
