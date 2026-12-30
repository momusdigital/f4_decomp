// Functions of Havok/common/geometryutilities/mesh/memory/hkMemoryMeshShape in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <new>
#include <stdint.h>
#include "shared/GameObject.h"
#include "shared/Handler.h"
#include "shared/HkReferencedObject.h"
#include "shared/ThreadData.h"
#include "shared/hkObj.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "types/hkMeshVertexBuffer.h"
#include "types/hkMeshMaterial.h"
#include "types/hkMeshBoneIndexMapping.h"
#include "types/hkMeshSection.h"

// @f4 0x141f5c0c0  Havok/common/geometryutilities/mesh/memory/hkMemoryMeshShape.cpp:87
namespace ns_hkMemoryMeshShape_ctor_hkFinishLoadedObjectFlag {
struct hkStringPtr
{
	char data[0x8];
};

struct hkMemoryMeshShape
{
	void** pVtable;
	char pad08[0x38];
	hkStringPtr m_name;
};
extern void* hkMemoryMeshShape_vftable[];
void hkStringPtr_ctor_hkFinishLoadedObjectFlag(void* apThis);

hkMemoryMeshShape* hkMemoryMeshShape_ctor(hkMemoryMeshShape* apThis)
{
	apThis->pVtable = hkMemoryMeshShape_vftable;
	hkStringPtr_ctor_hkFinishLoadedObjectFlag(&apThis->m_name);
	return apThis;
}
}   // namespace ns_hkMemoryMeshShape_ctor_hkFinishLoadedObjectFlag

// @f4 0x141f5c210  Havok/common/geometryutilities/mesh/memory/hkMemoryMeshShape.cpp:93
namespace ns_hkMemoryMeshShape_getNumSections {
// src: PC_PDB_2019 0x141f5c210
class hkMemoryMeshShape {
public:
    virtual int getNumSections() const;
};

int hkMemoryMeshShape::getNumSections() const
{
    return *reinterpret_cast<const int*>(reinterpret_cast<const char*>(this) + 0x18);
}
}   // namespace ns_hkMemoryMeshShape_getNumSections

// @f4 0x141f5c3e0  Havok/common/geometryutilities/mesh/memory/hkMemoryMeshShape.cpp:130
namespace ns_hkMemoryMeshShape_unlockSection {
struct hkMemoryMeshShape;
struct Object3;


struct hkMemoryMeshShape
{
    uint8_t pad0[0x10];
    void* m_sections_m_data; // +0x10
};

struct Object3
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
};

static inline void HkAddReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal + 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
    }
}

static inline void HkRemoveReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((newVal & 0xffff) == 0)
        {
            o->vf3();
        }
    }
}

void hkMemoryMeshShape_unlockSection(const hkMemoryMeshShape* apArg1, const hkMeshSection& section)
{
    Object3* value3 = (Object3*)((uint8_t*)apArg1->m_sections_m_data + ((__int64)section.m_sectionIndex * 0x38));
    void* value4 = section.m_material;
    if (section.m_material != 0)
    {
        void* value = (uint8_t*)apArg1->m_sections_m_data + ((__int64)section.m_sectionIndex * 0x38);
        void* value2 = section.m_material;
        HkAddReference(section.m_material);
        value3 = (Object3*)value;
        value4 = value2;
    }
    if (value3->m8 != 0)
    {
        HkRemoveReference(value3->m8);
    }
    value3->m8 = value4;
}
}   // namespace ns_hkMemoryMeshShape_unlockSection

// @f4 0x141f5c4c0  Havok/common/base/container/array/hkArrayUtil.inl:66
namespace ns_hkArrayUtil_destruct_hkMemoryMeshShape_Section {
namespace hkTrait
{
    template <int Value>
    struct TraitBool {};
}




class hkMeshSection
{
public:
    enum PrimitiveType;
    enum MeshSectionIndexType;
};


class hkMemoryMeshShape
{
public:
    struct Section
    {
        ~Section();

        hkRefPtr<hkMeshVertexBuffer> m_vertexBuffer;
        hkRefPtr<hkMeshMaterial> m_material;
        hkMeshBoneIndexMapping m_boneMatrixMap;
        hkEnum<hkMeshSection::PrimitiveType, unsigned char> m_primitiveType;
        int m_numPrimitives;
        hkEnum<hkMeshSection::MeshSectionIndexType, unsigned char> m_indexType;
        int m_vertexStartIndex;
        int m_transformIndex;
        int m_indexBufferOffset;
    };
};

class hkArrayUtil
{
public:
    template <class Type>
    static void destruct(Type* t, int n, hkTrait::TraitBool<0>);
};

// src: PC_PDB_2019 0x141f5c4c0
template <>
void hkArrayUtil::destruct<hkMemoryMeshShape::Section>(
    hkMemoryMeshShape::Section* t, int n, hkTrait::TraitBool<0>)
{
    for (int index = n - 1; index >= 0; --index)
        t[index].~Section();
}
}   // namespace ns_hkArrayUtil_destruct_hkMemoryMeshShape_Section

// @f4 0x141f5c6a0  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hkMemoryMeshShape_Section_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x141f5c6a0
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void blockAlloc();
	virtual void blockFree();
	virtual void bufAlloc();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;

namespace hkMemoryMeshShape
{
	class Section
	{
	public:
		~Section();

		char m_pad[56];
	};
}

template <typename T, typename A>
class hkArrayOut
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArrayOut();
};

// src: PC_PDB_2019 0x141f5c6a0
template <typename T, typename A>
hkArrayOut<T, A>::~hkArrayOut()
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}
template hkArrayOut<hkMemoryMeshShape::Section, hkContainerHeapAllocator>::~hkArrayOut();
}   // namespace ns_hkArray_hkMemoryMeshShape_Section_hkContainerHeapAllocator_dtor

// @f4 0x141f5c740  Havok/common/geometryutilities/mesh/memory/hkMemoryMeshShape.h:24
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkMemoryMeshShape_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}

// @f4 0x141f5c790  Havok/common/geometryutilities/mesh/hkMeshShape.h:249
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkMeshShape_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}

// @f4 0x141f5c7e0  Havok/common/base/types/hkrefptr.inl:109
namespace ns_hkRefPtr_hkMeshMaterial_operator_assign {

class Obj : public hkReferencedObject {};

template <typename T>
class hkRefPtr {
public:
    T* m_pntr;
    void operator=(T* e);
};

// src: PC_PDB_2019 0x141f5c7e0
template <>
void hkRefPtr<Obj>::operator=(Obj* e) {
    if (e) {
        e->addReference();
    }
    if (m_pntr) {
        m_pntr->removeReference();
    }
    m_pntr = e;
}
}   // namespace ns_hkRefPtr_hkMeshMaterial_operator_assign

// @f4 0x141f5c870  Havok/common/base/types/hkrefptr.inl:109
namespace ns_hkRefPtr_hkMeshVertexBuffer_operator_assign_hkMemoryMeshShape {

class Obj : public hkReferencedObject {};

template <typename T>
class hkRefPtr {
public:
    T* m_pntr;
    void operator=(T* e);
};

// src: PC_PDB_2019 0x141f5c870
template <>
void hkRefPtr<Obj>::operator=(Obj* e) {
    if (e) {
        e->addReference();
    }
    if (m_pntr) {
        m_pntr->removeReference();
    }
    m_pntr = e;
}
}   // namespace ns_hkRefPtr_hkMeshVertexBuffer_operator_assign_hkMemoryMeshShape

// @f4 0x141f5c960
namespace ns_hkMemoryMeshShape_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkMemoryMeshShape_dtor(void* self);

struct hkMemoryAllocator {
    virtual void v0();
    virtual void blockAlloc();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    hkMemoryAllocator* alloc58;
};

hkObj* target(hkObj* self, uint32_t flags) {
    hkMemoryMeshShape_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x48 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkMemoryMeshShape_scalar_deleting_dtor

// @f4 0x141f5c9c0
namespace ns_hkMeshShape_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* hkBaseObject_vftable;

struct hkMemoryAllocator {
    virtual void v0();
    virtual void blockAlloc();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    hkMemoryAllocator* alloc58;
};

hkObj* target(hkObj* self, uint32_t flags) {
    self->vtbl = &hkBaseObject_vftable;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x10 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkMeshShape_scalar_deleting_dtor

// @f4 0x141f5ca20  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hkMemoryMeshShape_Section_clearAndDeallocate {
// Havok's array base: storage, size and capacity with a "do not deallocate" flag; the allocator is passed
// to every operation that allocates or frees.

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);

    template <class T>
    void _bufFree(T* p, int numElements) { bufFree(p, numElements * int(sizeof(T))); }
};

namespace hkArrayUtil
{
// Destroys n elements, last first.
template <class T>
__forceinline void destruct(T* ptr, int numElements)
{
    for (int i = numElements - 1; i >= 0; --i)
        ptr[i].~T();
}
}

template <class T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3fffffff,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    void _clearAndDeallocate(hkMemoryAllocator& alloc);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class T>
__forceinline void hkArrayBase<T>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
    clear();
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        alloc._bufFree<T>(m_data, getCapacity());
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}

class hkMemoryMeshShape
{
public:
    struct Section
    {
    public:
        ~Section();

        void* unk00;
        void* unk08;
        void* unk10;
        void* unk18;
        void* unk20;
        void* unk28;
        void* unk30;
    };
};

// src: PC_PDB_2019 0x141f5ca20
template <>
void hkArrayBase<hkMemoryMeshShape::Section>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
    clear();
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        alloc._bufFree<hkMemoryMeshShape::Section>(m_data, getCapacity());
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}
}   // namespace ns_hkArrayBase_hkMemoryMeshShape_Section_clearAndDeallocate

// @f4 0x141f5cab0  Havok/common/base/container/array/hkarray.inl:76
struct HashSlot;
struct HashTable;

struct LocalHashSlot
{
    uint32_t value;
};

struct LocalHashTable
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};
void hkArrayUtil_reserve(HashSlot*,void*,HashTable*,int,int);

LocalHashSlot* hkArrayBase_hkMemoryMeshShape_Section_reserve(LocalHashTable* table, LocalHashSlot* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        hkArrayUtil_reserve((HashSlot*)slot, key, (HashTable*)table, capacity, 0x38);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}

// @f4 0x141f5cb00  Havok/common/base/container/array/hkarray.inl:310
namespace ns_hkArrayBase_hkMemoryMeshShape_Section_setSize {


class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqElem, int sizeElem);

    // (Havok declares these HK_FORCE_INLINE.)
    template<typename T>
    static __forceinline void destruct(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
        {
            t[i].~T();
        }
    }

    template<typename T>
    static __forceinline void construct(T* t, int n)
    {
        for (int i = 0; i < n; ++i)
        {
            new (t + i) T();
        }
    }
};

template<typename T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void _reserve(hkMemoryAllocator& alloc, int n)
    {
        const int capacity = getCapacity();
        if (capacity < n)
        {
            int cap2 = 2 * capacity;
            int newSize = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
    }

    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    void _clearAndDeallocate(hkMemoryAllocator& alloc)
    {
        clear();
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        {
            alloc.bufFree(m_data, getCapacity() * static_cast<int>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    // Resizes to n elements, destroying removed ones and default-constructing new ones.
    // src: PC_PDB_2019 0x141f5cb00
    void _setSize(hkMemoryAllocator& alloc, int n)
    {
        _reserve(alloc, n);
        hkArrayUtil::destruct(m_data + n, m_size - n);
        hkArrayUtil::construct(m_data + m_size, n - m_size);
        m_size = n;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct hkContainerHeapAllocator
{
    struct Allocator : public hkMemoryAllocator
    {
    };

    static hkMemoryAllocator& get(const void*);
};

// hkContainerHeapAllocator::s_alloc
extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

inline hkMemoryAllocator& hkContainerHeapAllocator::get(const void*)
{
    return hkContainerHeapAllocator_s_alloc;
}

template<typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    hkArray()
    {
        this->m_data = 0;
        this->m_size = 0;
        this->m_capacityAndFlags = hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }

    ~hkArray()
    {
        this->_clearAndDeallocate(Allocator::get(this));
    }
};

class hkMemoryMeshShape
{
public:
    // A mesh section (56 bytes): two pointers, an index array and counters.
    struct Section
    {
        Section() : unk00(0), unk08(0), unk24(0), unk34(0) {}
        ~Section();

        void*                                             unk00;
        void*                                             unk08;
        hkArray<unsigned short, hkContainerHeapAllocator> m_indices;
        unsigned int                                      unk20;
        unsigned int                                      unk24;
        uint64_t                                          unk28;
        unsigned int                                      unk30;
        unsigned int                                      unk34;
    };
};

template void hkArrayBase<hkMemoryMeshShape::Section>::_setSize(hkMemoryAllocator& alloc, int n);
}   // namespace ns_hkArrayBase_hkMemoryMeshShape_Section_setSize

// @f4 0x141f5cbe0  Havok/common/base/container/array/hkarray.inl:90
namespace ns_hkArrayBase_hkMemoryMeshShape_Section_clear {
namespace hkMemoryMeshShape {
struct Section {
    ~Section();
};
}  // namespace hkMemoryMeshShape

template <class T>
class hkArrayBase {
public:
    void clear();

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// src: PC_PDB_2019 0x141f5cbe0
template <>
void hkArrayBase<hkMemoryMeshShape::Section>::clear() {
    char* base = reinterpret_cast<char*>(m_data);
    for (int i = m_size - 1; i >= 0; --i) {
        reinterpret_cast<hkMemoryMeshShape::Section*>(base + static_cast<long long>(i) * 0x38)
            ->~Section();
    }
    m_size = 0;
}
}   // namespace ns_hkArrayBase_hkMemoryMeshShape_Section_clear

// @f4 0x141f5cc30  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_hkMemoryMeshShape {
// src: PC_PDB_2019 0x141f5cc30
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void blockAlloc();
	virtual void blockFree();
	virtual void bufAlloc();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;

namespace hkMemoryMeshShape
{
	class Section
	{
	public:
		~Section();

		char m_pad[56];
	};
}

template <typename T, typename A>
class hkArrayOut
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArrayOut();
};

// src: PC_PDB_2019 0x141f5cc30
template <typename T, typename A>
hkArrayOut<T, A>::~hkArrayOut()
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}
template hkArrayOut<hkMemoryMeshShape::Section, hkContainerHeapAllocator>::~hkArrayOut();
}   // namespace ns_hkArray_clearAndDeallocate_hkMemoryMeshShape

// @f4 0x141f5ccc0  Havok/common/geometryutilities/mesh/memory/hkMemoryMeshShape.h:96
extern unsigned char hkMemoryMeshShapeClass[];

void* hkMemoryMeshShape_getClassType()
{
    return hkMemoryMeshShapeClass;
}

// @f4 0x141f5ccd0  Havok/common/geometryutilities/mesh/memory/hkMemoryMeshShape.h:98
namespace ns_hkMemoryMeshShape_getName {
// src: RTTI (vtable of hkMemoryMeshShape, virtual function slot 7)

// The memory-backed mesh shape is not part of the shared headers, so only what this accessor
// touches is declared here.

class hkMemoryMeshShape
{
public:
    void* getMesh() const;

    unsigned char m_unk000[0x40];  // 0x00
    void* m_mesh;                  // 0x40: mesh pointer tagged with a user flag in bit 0
};

void* hkMemoryMeshShape::getMesh() const
{
    return (void*)((uintptr_t)m_mesh & ~(uintptr_t)1);
}
}   // namespace ns_hkMemoryMeshShape_getName

// @f4 0x141f5cce0  Havok/common/geometryutilities/mesh/hkMeshShape.h:277
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int hkMeshShape_getName();
};

int BGSActionData::hkMeshShape_getName() {
    return 0;
}

// @f4 0x141f5ccf0  Havok/common/base/container/array/hkarray.inl:41
namespace ns_hkArrayBase_hkMemoryMeshShape_Section_getSize {
// src: PC_PDB_2019 0x141f5ccf0

namespace hkMemoryMeshShape { struct Section; }

template <typename T>
class hkArrayBase
{
public:
    int getSize() const { return m_size; }

private:
    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

template class hkArrayBase<hkMemoryMeshShape::Section>;
}   // namespace ns_hkArrayBase_hkMemoryMeshShape_Section_getSize

// @f4 0x141f5cd00  Havok/common/geometryutilities/mesh/memory/hkMemoryMeshShape.h:99
namespace ns_hkMemoryMeshShape_setName {
struct hkMemoryMeshShape;

struct hkMemoryMeshShape
{
    uint8_t pad0[0x40];
    unsigned char m40; // +0x40
};

void hkStringPtr_operator_assign_char(void*);

void hkMemoryMeshShape_setName(hkMemoryMeshShape* apArg1)
{
    hkStringPtr_operator_assign_char(&apArg1->m40);
}
}   // namespace ns_hkMemoryMeshShape_setName

// @f4 0x141f5cd10  Havok/common/geometryutilities/mesh/hkMeshShape.h:280
// Empty stub: returns immediately without touching any state.
void hkMeshShape_setName() {
}
