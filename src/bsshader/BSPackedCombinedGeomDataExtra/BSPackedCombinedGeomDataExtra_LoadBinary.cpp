#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "NiExtraData.h"
#include "NiTransform.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include "f4_common.h"
#include <new>
#include <string.h>
#include <xmmintrin.h>

extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[]; // BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> vtable
extern const void* BSTAlignedHeapArrayAllocator_AllocatorFunctor_vftable[]; // BSTAlignedHeapArrayAllocator<16>::AllocatorFunctor
                                    // vtable
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[]; // BSTArrayBase::IAllocatorFunctor vtable
extern __declspec(thread) unsigned etMemContextS;

struct MemoryContext
{
    unsigned previous;
    __forceinline MemoryContext(unsigned context) : previous(etMemContextS) { etMemContextS = context; }
    __forceinline ~MemoryContext() { etMemContextS = previous; }
};

struct ArrayFunctor
{
    const void* const* vtable;
    void* allocator;
};

extern void BSTArrayBase_ctor(BSTArrayBase* self);
extern void BSTAlignedHeapArrayAllocatorBase_ctor(void* self);
extern void BSCRC32_GenerateCRC_uint64(unsigned int& aiCRC, unsigned __int64 auiData, unsigned int aInitialValue);
// Both calls pass the scatter table inside the map, eight bytes past the start of the map.
extern void BSTScatterTableBase_ReserveImpl_BSStaticTriShapeDB(void* self, unsigned int auiSize);
extern void BSTScatterTableBase_Rehash_BSStaticTriShapeDB(void* self);

struct NiBinaryStream
{
    virtual ~NiBinaryStream();
    virtual bool good() const;
    virtual void seek(int);
    virtual size_t tell() const;
    virtual void info(void*);
    virtual size_t readBytes(void*, size_t);
    virtual size_t writeBytes(const void*, size_t);
    size_t position;
    void read(void* data, unsigned bytes) { position += readBytes(data, bytes); }
};

class NiStream
{
  public:
    char pad00[8];
    unsigned version;
    char pad0c[0x398 - 0xc];
    NiBinaryStream* input;
    template <class T> void read(T& v) { input->read(&v, sizeof(T)); }
};

// Each element copies the three rotation rows and the translation with its scale.
struct ElementTransform : NiTransform
{
    ElementTransform() { m_fScale = 1.0f; }
    ElementTransform(const ElementTransform& src)
    {
        _mm_store_ps(m_Rotate.m_pEntry[0].m_pt, _mm_load_ps(src.m_Rotate.m_pEntry[0].m_pt));
        _mm_store_ps(m_Rotate.m_pEntry[1].m_pt, _mm_load_ps(src.m_Rotate.m_pEntry[1].m_pt));
        _mm_store_ps(m_Rotate.m_pEntry[2].m_pt, _mm_load_ps(src.m_Rotate.m_pEntry[2].m_pt));
        m_fScale = 1.0f;
        _mm_store_ps(&m_Translate.x, _mm_load_ps(&src.m_Translate.x));
    }
};

class NiBound
{
  public:
    NiPoint3 center;
    union {
        float fRadius;
        int iRadius;
    };
    NiBound() : center(NiPoint3::ZERO), fRadius(0.0f) {}
    NiBound(const NiBound& b) : center(b.center), fRadius(b.fRadius) { iRadius = b.iRadius; }
    void LoadBinary(NiStream& kStream);
};

struct __declspec(align(16)) CombinedElement
{
    ElementTransform transform;
    NiBound bound;
    float scale;
};

struct ElementArray
{
    void* data;
    unsigned capacity;
    unsigned allocatorPadding;
    BSTArrayBase base;

    __forceinline ElementArray(unsigned reserve)
    {
        BSTAlignedHeapArrayAllocatorBase_ctor(this);
        BSTArrayBase_ctor(&base);
        ArrayFunctor functor;
        functor.vtable = BSTAlignedHeapArrayAllocator_AllocatorFunctor_vftable;
        functor.allocator = this;
        base.InitialReserve(reinterpret_cast<const BSTArrayBase::IAllocatorFunctor&>(functor), reserve,
                            sizeof(CombinedElement));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
    }
    __forceinline void Add(const CombinedElement& value)
    {
        unsigned available = capacity;
        ArrayFunctor functor;
        functor.vtable = BSTAlignedHeapArrayAllocator_AllocatorFunctor_vftable;
        functor.allocator = this;
        unsigned index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor),
                                               available, sizeof(CombinedElement));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff)
            new (&static_cast<CombinedElement*>(data)[index]) CombinedElement(value);
    }
    static void* operator new(size_t size) { return MemoryManager::Instance().Allocate(size, 0, false); }
};

struct ShapeData
{
    ElementArray* elements;
    unsigned triangles[3];
    unsigned offsets[3];
    unsigned vertexCount;
};

struct ShapeDataArray
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
    __forceinline void Reserve(unsigned count)
    {
        unsigned capacity = allocator.capacity;
        ArrayFunctor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        base.SetAllocSize(reinterpret_cast<const BSTArrayBase::IAllocatorFunctor&>(functor), capacity, count,
                          sizeof(ShapeData));
    }
    __forceinline ShapeData& AddUninit()
    {
        unsigned capacity = allocator.capacity;
        ArrayFunctor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        unsigned index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor),
                                               capacity, sizeof(ShapeData));
        ShapeData& entry = static_cast<ShapeData*>(allocator.data)[index];
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        return entry;
    }
};

namespace BSStaticTriShapeDB
{
struct CpuBuffer;
}
extern BSStaticTriShapeDB::CpuBuffer* BSStaticTriShapeDB_CreateShape(NiStream&, unsigned __int64, unsigned, unsigned);
struct BufferTable
{
    struct Entry
    {
        BSStaticTriShapeDB::CpuBuffer* key;
        unsigned value;
        Entry* next;
        Entry(BSStaticTriShapeDB::CpuBuffer* k, unsigned v, Entry* n) : key(k), value(v), next(n) {}
    };
    unsigned storagePolicy, capacity, freeCount, freeIndex;
    Entry* sentinel;
    void* allocator;
    Entry* entries;
    Entry* bucket(unsigned value) const { return entries + (static_cast<size_t>(value) & (capacity - 1)); }
    __forceinline bool Insert(Entry* cells, unsigned h, BSStaticTriShapeDB::CpuBuffer* key,
                              const unsigned& value)
    {
        if (!cells)
            return false;
        unsigned mask = capacity - 1;
        Entry* home = bucket(h);
        if (!home->next)
        {
            new (home) Entry(key, value, sentinel);
            --freeCount;
            return true;
        }
        Entry* p = home;
        do
        {
            if (p->key == key)
            {
                p->value = value;
                return true;
            }
            p = p->next;
        } while (p != sentinel);
        Entry* slot = 0;
        unsigned freeEntries = freeCount;
        if (!freeEntries)
            return false;
        do
        {
            freeIndex = (freeIndex - 1) & mask;
            Entry* entry = cells + freeIndex;
            if (!entry->next)
                slot = entry;
        } while (!slot);
        freeCount = freeEntries - 1;
        unsigned crc;
        BSCRC32_GenerateCRC_uint64(crc, (unsigned __int64)home->key, 0);
        Entry* prev = cells + (size_t(crc) & (capacity - 1));
        if (home == prev)
        {
            new (slot) Entry(key, value, home->next);
            home->next = slot;
        }
        else
        {
            while (prev->next != home)
                prev = prev->next;
            memcpy_s(slot, sizeof(Entry), home, sizeof(Entry));
            prev->next = slot;
            new (home) Entry(key, value, sentinel);
        }
        return true;
    }
    __forceinline void SetAt(BSStaticTriShapeDB::CpuBuffer* const& key, const unsigned& value)
    {
        unsigned crc;
        BSCRC32_GenerateCRC_uint64(crc, (unsigned __int64)key, 0);
        unsigned h = crc;
        while (!Insert(entries, h, key, value))
            BSTScatterTableBase_Rehash_BSStaticTriShapeDB(this);
    }
};

class BSPackedCombinedGeomDataExtra : public NiExtraData
{
  public:
    struct ShapeMap
    {
        void* policy;
        BufferTable table;
    };
    ShapeMap DataMap;
    ShapeMap SrcDataMap;
    ShapeDataArray ShapeDataA;
    unsigned __int64 uiVertexDesc;
    unsigned uiTotalVerts, uiTotalPrims;
    float fExtraLeafAnimDatas[2];
    bool bOwnShapeData;
    virtual void LoadBinary(NiStream& arStream);
};

// src: PC_PDB_2019 0x1428429e0
void BSPackedCombinedGeomDataExtra::LoadBinary(NiStream& arStream)
{
    MemoryContext context(43);
    NiExtraData::LoadBinary(arStream);
    arStream.read(uiVertexDesc);
    arStream.read(uiTotalVerts);
    arStream.read(uiTotalPrims);
    if (arStream.version < 0x80)
    {
        fExtraLeafAnimDatas[0] = fExtraLeafAnimDatas[1] = 0.0f;
    }
    else
    {
        arStream.read(fExtraLeafAnimDatas[0]);
        arStream.read(fExtraLeafAnimDatas[1]);
    }
    unsigned uigeomdatacount = 0;
    arStream.read(uigeomdatacount);
    BSTScatterTableBase_ReserveImpl_BSStaticTriShapeDB(&DataMap.table, uigeomdatacount);
    ShapeDataA.Reserve(uigeomdatacount);
    for (unsigned shapecount = 0; shapecount < uigeomdatacount; ++shapecount)
    {
        ShapeData& gd = ShapeDataA.AddUninit();
        arStream.read(gd.vertexCount);
        unsigned uisavedmaxlevels = 0;
        arStream.read(uisavedmaxlevels);
        unsigned total = 0;
        for (unsigned i = 0; i < 3; ++i)
        {
            arStream.read(gd.triangles[i]);
            total += gd.triangles[i];
            arStream.read(gd.offsets[i]);
        }
        unsigned count = 0;
        arStream.read(count);
        gd.elements = new ElementArray(count);
        for (unsigned j = 0; j < count; ++j)
        {
            CombinedElement element;
            if (arStream.version < 0x7b)
                element.scale = 0.0f;
            else
                arStream.read(element.scale);
            element.transform.LoadBinary(arStream);
            if (arStream.version >= 0x7e)
                element.bound.LoadBinary(arStream);
            gd.elements->Add(element);
        }
        unsigned __int64 uivertexdesc = 0;
        arStream.read(uivertexdesc);
        BSStaticTriShapeDB::CpuBuffer* pdata =
            BSStaticTriShapeDB_CreateShape(arStream, uivertexdesc, gd.vertexCount, total * 3);
        DataMap.table.SetAt(pdata, shapecount);
    }
    bOwnShapeData = true;
}
