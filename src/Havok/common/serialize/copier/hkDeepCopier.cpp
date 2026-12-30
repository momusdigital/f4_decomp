// Functions of Havok/common/serialize/copier/hkDeepCopier in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <cstdint>
#include <intrin.h>
#include "havok_base.h"

// @f4 0x1418e1750  Havok/common/serialize/copier/hkDeepCopier.cpp:200
// hkMemoryRouter::getEasyAllocSize (not bound in the symbol map)
hk_size_t hkMemoryRouter_getEasyAllocSize(hkMemoryAllocator& b, const void* ptr);

// Havok 2014.1 hkTypeInfo.h
class hkTypeInfo
{
	public:
		void cleanupLoadedObject(void* ptr) const;
};

// Havok 2014.1 hkDeepCopier.h
namespace hkDeepCopier
{
	// One record per copied object that needs cleanup, stored at the end of the copy block before the record count.
	struct CleanupRecord
	{
		const hkTypeInfo* m_typeInfo;
		void* m_object;
	};

	hkResult freeDeepCopy(void* data);
}

// src: PC_PDB_2019 0x1418e1750
hkResult hkDeepCopier::freeDeepCopy(void* data)
{
	hk_size_t size = hkMemoryRouter_getEasyAllocSize(hkMemoryRouter::getInstance().heap(), data);
	int numRecords = *(int*)((char*)data + size - sizeof(int));
	if (numRecords)
	{
		CleanupRecord* records = (CleanupRecord*)((char*)data + size - (numRecords * int(sizeof(CleanupRecord)) + int(sizeof(int))));
		for (int i = 0; i < numRecords; ++i)
		{
			if (records[i].m_typeInfo)
			{
				records[i].m_typeInfo->cleanupLoadedObject(records[i].m_object);
			}
		}
	}
	hkMemoryRouter::easyFree(hkMemoryRouter::getInstance().heap(), data);
	return HK_SUCCESS;
}

// @f4 0x1418e18f0  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_Copy_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x1400653a0 (twin 0x1418e18f0)


extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[3];
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_Copy_hkContainerHeapAllocator_dtor

// @f4 0x1418e1960  Havok/common/base/container/pointermap/hkpointermap.h:123
extern unsigned char hkContainerHeapAllocator_s_alloc[];
void hkMapBase_dtor_uint64(void*);
void hkMapBase_clearAndDeallocate_uint64(void*, void*);

void hkPointerMap_void_int_hkContainerHeapAllocator_dtor_hkDeepCopier(void* apArg1)
{
    hkMapBase_clearAndDeallocate_uint64(apArg1, hkContainerHeapAllocator_s_alloc);
    hkMapBase_dtor_uint64(apArg1);
}

// @f4 0x1418e19a0  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_Copy_clearAndDeallocate {
// src: PC_PDB_2019 0x1418e19a0

struct hkMemoryAllocator {
    virtual void v0();
    virtual void blockAlloc();
    virtual void v2();
    virtual void bufAlloc();
    virtual void blockFree(void* p, int32_t numBytes);
};

struct hkArrayBase {
    void* m_data;
    int32_t m_size;
    uint32_t m_capacityAndFlags;
};

void target(hkArrayBase* self, hkMemoryAllocator* alloc) {
    self->m_size = 0;
    if ((self->m_capacityAndFlags & 0x80000000u) == 0) {
        alloc->blockFree(self->m_data, static_cast<int32_t>((self->m_capacityAndFlags & 0x3FFFFFFFu) * 24u));
    }
    self->m_data = nullptr;
    self->m_capacityAndFlags = 0x80000000u;
}
}   // namespace ns_hkArrayBase_Copy_clearAndDeallocate

// @f4 0x1418e19f0  Havok/common/base/container/array/hkarray.inl:274
namespace ns_hkArrayBase_Copy_pushBack {
struct Object;
struct Copy;
struct Object3;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
    int mc; // +0xc
};

struct Copy
{
    void* m0; // +0x0
    void* original; // +0x8
    void* klass; // +0x10
};

struct Object3
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
};

void hkArrayUtil_reserveMore(void*, Object*, int);

void hkArrayBase_Copy_pushBack(Object* apArg1, void* alloc, Copy* t)
{
    if (apArg1->m8 == (apArg1->mc & 0x3fffffff))
    {
        hkArrayUtil_reserveMore(alloc, apArg1, 0x18);
    }
    if (((uint8_t*)apArg1->m0 + (__int64)apArg1->m8 * 24) != 0)
    {
        Object3* sub = (Object3*)((uint8_t*)apArg1->m0 + (__int64)apArg1->m8 * 24);
        sub->m0 = t->m0;
        sub->m8 = t->original;
        sub->m10 = t->klass;
    }
    ++apArg1->m8;
}
}   // namespace ns_hkArrayBase_Copy_pushBack

// @f4 0x1418e1a70  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_Copy_hkContainerHeapAllocator_clearAndDeallocate {
// src: PC_PDB_2019 0x1400653a0 (twin 0x1418e1a70)


extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[3];
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_Copy_hkContainerHeapAllocator_clearAndDeallocate

// @f4 0x1418e1b30  Havok/common/base/container/array/hkarray.h:345
namespace ns_hkArray_Copy_hkContainerHeapAllocator_pushBack {
struct Object;
struct Copy;
struct Object3;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
    int mc; // +0xc
};

struct Copy
{
    void* m0; // +0x0
    void* original; // +0x8
    void* klass; // +0x10
};

struct Object3
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
};

extern unsigned char hkContainerHeapAllocator_s_alloc[];
void hkArrayUtil_reserveMore(void*, Object*, int);

void hkArray_Copy_hkContainerHeapAllocator_pushBack(Object* apArg1, Copy* e)
{
    if (apArg1->m8 == (apArg1->mc & 0x3fffffff))
    {
        hkArrayUtil_reserveMore(hkContainerHeapAllocator_s_alloc, apArg1, 0x18);
    }
    if (((uint8_t*)apArg1->m0 + (__int64)apArg1->m8 * 24) != 0)
    {
        Object3* sub = (Object3*)((uint8_t*)apArg1->m0 + (__int64)apArg1->m8 * 24);
        sub->m0 = e->m0;
        sub->m8 = e->original;
        sub->m10 = e->klass;
    }
    ++apArg1->m8;
}
}   // namespace ns_hkArray_Copy_hkContainerHeapAllocator_pushBack
