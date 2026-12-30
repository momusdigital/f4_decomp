// Functions of Havok/behavior/behavior/classes/reflections/hkbEventsFromRangeModifierReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include <intrin.h>
#include <xmmintrin.h>
#include <stdint.h>
#include "hkPlanarPrelude.h"
#include "shared/GameObject.h"
#include "shared/Handler.h"
#include "shared/ThreadData.h"
#include "shared/hkRefObj.h"
#include "havok_base.h"
#include "types/hkbEventPayload.h"

// @f4 0x141de29d0  Havok/behavior/behavior/classes/reflections/hkbEventsFromRangeModifierReflection.cpp:141
namespace ns_finishLoadedObjecthkbEventRangeData {
// Empty stub: returns immediately without touching any state.
void finishLoadedObjecthkbEventRangeData() {
}
}   // namespace ns_finishLoadedObjecthkbEventRangeData

// @f4 0x141de29e0  Havok/behavior/behavior/classes/reflections/hkbEventsFromRangeModifierReflection.cpp:147
namespace ns_cleanupLoadedObjecthkbEventRangeData {
// src: PC_PDB_2019 0x141de29e0

struct hkbClipTrigger {
    uint8_t unk00[0x10];
    hkRefObj* m_pntr;
};

void target(hkbClipTrigger* p) {
    if (p->m_pntr) {
        p->m_pntr->removeReference();
    }
    p->m_pntr = nullptr;
}
}   // namespace ns_cleanupLoadedObjecthkbEventRangeData

// @f4 0x141de2a50  Havok/behavior/behavior/classes/reflections/hkbEventsFromRangeModifierReflection.cpp:205
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t hkbEventRangeDataArray_vftable;

void finishLoadedObjecthkbEventRangeDataArray(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &hkbEventRangeDataArray_vftable;
    }
}

// @f4 0x141de2a70  Havok/behavior/behavior/classes/reflections/hkbEventsFromRangeModifierReflection.cpp:211
namespace ns_cleanupLoadedObjecthkbEventRangeDataArray {
// Same code as 0x14174c600 (matched). Original name unknown.

struct hkbEventRangeDataArray;

struct hkbEventRangeDataArray
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbEventRangeDataArray(hkbEventRangeDataArray* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkbEventRangeDataArray

// @f4 0x141de2a80  Havok/behavior/behavior/classes/reflections/hkbEventsFromRangeModifierReflection.cpp:215
namespace ns_getVtablehkbEventRangeDataArray {
extern unsigned char hkbEventRangeDataArray_vftable[];

void* getVtablehkbEventRangeDataArray()
{
    return hkbEventRangeDataArray_vftable;
}
}   // namespace ns_getVtablehkbEventRangeDataArray

// @f4 0x141de2a90  Havok/behavior/behavior/classes/reflections/hkbEventsFromRangeModifierReflection.cpp:314
void hkbEventsFromRangeModifier_ctor_hkFinishLoadedObjectFlag(void* object);

void finishLoadedObjecthkbEventsFromRangeModifier(void* object)
{
    if (object != 0)
        hkbEventsFromRangeModifier_ctor_hkFinishLoadedObjectFlag(object);
}

// @f4 0x141de2ab0  Havok/behavior/behavior/classes/reflections/hkbEventsFromRangeModifierReflection.cpp:320
namespace ns_cleanupLoadedObjecthkbEventsFromRangeModifier {
struct hkbEventsFromRangeModifier;

struct hkbEventsFromRangeModifier
{
    virtual void vf0(int);
};


void cleanupLoadedObjecthkbEventsFromRangeModifier(hkbEventsFromRangeModifier* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkbEventsFromRangeModifier

// @f4 0x141de2ac0  Havok/behavior/behavior/classes/reflections/hkbEventsFromRangeModifierReflection.cpp:324
namespace ns_getVtablehkbEventsFromRangeModifier {
// src: REASONED 0x141de2ac0

class hkFinishLoadedObjectFlag
{
public:
    hkFinishLoadedObjectFlag(bool finishing) : m_finishing(finishing) {}

    bool m_finishing;
};

class hkbEventsFromRangeModifier
{
public:
    hkbEventsFromRangeModifier(hkFinishLoadedObjectFlag flag);

    void* m_name;
    unsigned char m_reserved[120];
};

void* getDefaulthkbEventsFromRangeModifierName()
{
    hkbEventsFromRangeModifier u(hkFinishLoadedObjectFlag(false));
    return u.m_name;
}
}   // namespace ns_getVtablehkbEventsFromRangeModifier

// @f4 0x141de2ae0  Havok/common/base/container/array/hkArrayUtil.inl:66
namespace ns_hkArrayUtil_destruct_hkbEventRangeData {

struct hkbEventRangeData
{
public:
	char m_pad0[0x10];
	hkReferencedObject* m_pData;
	char m_pad1[8];

	~hkbEventRangeData()
	{
		if (m_pData != 0)
			m_pData->removeReference();
		m_pData = 0;
	}
};

namespace hkTrait
{
	template <int N>
	struct TraitBool
	{
	};
}

class hkArrayUtil
{
public:
	template <typename T>
	static void destruct(T* p, int n, hkTrait::TraitBool<0> aTrait);
};

// src: PC_PDB_2019 0x141de2ae0
template <typename T>
void hkArrayUtil::destruct(T* t, int n, hkTrait::TraitBool<0>)
{
	for (int i = n - 1; i >= 0; --i)
		t[i].~T();
}

template void hkArrayUtil::destruct<hkbEventRangeData>(hkbEventRangeData* p, int n, hkTrait::TraitBool<0> aTrait);
}   // namespace ns_hkArrayUtil_destruct_hkbEventRangeData

// @f4 0x141de2bc0  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hkbEventRangeData_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x141de2bc0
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


struct Elem
{
	char m_head[16];
	hkReferencedObject* m_ref;
	char m_tail[8];

	~Elem()
	{
		if (m_ref != 0)
			m_ref->removeReference();
		m_ref = 0;
	}
};

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArray();
};

// src: PC_PDB_2019 0x141de2bc0
template <typename T, typename A>
hkArray<T, A>::~hkArray()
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
template hkArray<Elem, hkContainerHeapAllocator>::~hkArray();
}   // namespace ns_hkArray_hkbEventRangeData_hkContainerHeapAllocator_dtor

// @f4 0x141de2ca0
namespace ns_hkbEventRangeData_dtor {
// src: PC_PDB_2019 0x141de2ca0

struct hkbClipTrigger {
    uint8_t unk00[0x10];
    hkRefObj* m_pntr;
};

void target(hkbClipTrigger* self) {
    if (self->m_pntr) {
        self->m_pntr->removeReference();
    }
    self->m_pntr = nullptr;
}
}   // namespace ns_hkbEventRangeData_dtor

// @f4 0x141de2e20  Havok/behavior/behavior/modifier/eventsfromrange/hkbEventsFromRangeModifier.h:24
namespace ns_hkbEventRangeData_operator_delete {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hkbEventRangeData_operator_delete(int64_t p)
{
  int64_t value1;

  if (p != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(p), (uint64_t)(0x20));
  }
  return;
}
}   // namespace ns_hkbEventRangeData_operator_delete

// @f4 0x141de2e60  Havok/behavior/behavior/modifier/eventsfromrange/hkbEventsFromRangeModifier.h:64
namespace ns_hkbEventRangeDataArray_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkbEventRangeDataArray_operator_delete(GameObject* p, uint64_t nbytes)
{
    uint16_t stored = p->storedIndex;
    if (stored != 0xffff)
        nbytes = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(p, (unsigned int)nbytes);
}
}   // namespace ns_hkbEventRangeDataArray_operator_delete

// @f4 0x141de2eb0
namespace ns_hkbEventRangeData_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
extern unsigned long hkMemoryRouter_s_memoryRouter;


struct hkMemoryRouter {
    uint8_t pad[0x58];
    hkMemoryAllocator* m_heap;
};


struct hkbEventProperty {
    int32_t m_id;
    hkReferencedObject* m_payload;

    ~hkbEventProperty() {
        if (m_payload) {
            m_payload->removeReference();
        }
        m_payload = nullptr;
    }
};

struct hkbEventRangeData {
    float m_upperBound;
    hkbEventProperty m_event;
    int8_t m_eventMode;

    static void operator delete(void* p) {
        if (p) {
            hkMemoryRouter* pRouter = static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
            pRouter->m_heap->blockFree(p, sizeof(hkbEventRangeData));
        }
    }
};

void* hkbEventRangeData_scalar_deleting_dtor(hkbEventRangeData* pThis, unsigned int flags) {
    pThis->~hkbEventRangeData();
    if (flags & 1) {
        hkbEventRangeData::operator delete(pThis);
    }
    return pThis;
}
}   // namespace ns_hkbEventRangeData_scalar_deleting_dtor

// @f4 0x141de2f50
namespace ns_hkbEventRangeDataArray_scalar_deleting_dtor {
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);




extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;




extern void hkbEventRangeDataArray_dtor(hkReferencedObject* self);

void* hkbEventRangeDataArray_scalar_deleting_dtor(hkReferencedObject* self, unsigned int flags)
{
    hkbEventRangeDataArray_dtor(self);
    if (flags & 1)
    {
        hkReferencedObject::operator delete(self, 0x20);
    }
    return self;
}
}   // namespace ns_hkbEventRangeDataArray_scalar_deleting_dtor

// @f4 0x141de2fb0  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hkbEventRangeData_clearAndDeallocate {
typedef uint16_t hkUint16;
typedef uint32_t hkUint32;





namespace hkArrayUtil
{
    // (Havok declares this HK_FORCE_INLINE.)
    template<typename T>
    __forceinline void destruct(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
        {
            t[i].~T();
        }
    }
}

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

    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    // Destroys the elements and frees the buffer (unless it is not owned).
    // src: PC_PDB_2019 0x141de2fb0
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

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};




class hkbEventBase
{
public:
    int                       m_id;
    hkRefPtr<hkbEventPayload> m_payload;
};

class hkbEventProperty : public hkbEventBase
{
};


struct hkbEventRangeData
{
    enum EventRangeMode
    {
        EVENT_MODE_SEND_ON_ENTER_RANGE = 0,
        EVENT_MODE_SEND_WHEN_IN_RANGE = 1
    };

    float                                   m_upperBound;
    hkbEventProperty                        m_event;
    hkEnum<EventRangeMode, signed char>     m_eventMode;
};

template void hkArrayBase<hkbEventRangeData>::_clearAndDeallocate(hkMemoryAllocator& alloc);
}   // namespace ns_hkArrayBase_hkbEventRangeData_clearAndDeallocate

// @f4 0x141de3090  Havok/common/base/container/array/hkarray.inl:90
namespace ns_hkArrayBase_hkbEventRangeData_clear {
typedef uint16_t hkUint16;
typedef uint32_t hkUint32;





namespace hkArrayUtil
{
    // (Havok declares this HK_FORCE_INLINE.)
    template<typename T>
    __forceinline void destruct(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
        {
            t[i].~T();
        }
    }
}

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

    // Destroys the elements.
    // src: PC_PDB_2019 0x141de3090
    void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    // Destroys the elements and frees the buffer (unless it is not owned).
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

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};




class hkbEventBase
{
public:
    int                       m_id;
    hkRefPtr<hkbEventPayload> m_payload;
};

class hkbEventProperty : public hkbEventBase
{
};


struct hkbEventRangeData
{
    enum EventRangeMode
    {
        EVENT_MODE_SEND_ON_ENTER_RANGE = 0,
        EVENT_MODE_SEND_WHEN_IN_RANGE = 1
    };

    float                                   m_upperBound;
    hkbEventProperty                        m_event;
    hkEnum<EventRangeMode, signed char>     m_eventMode;
};

template void hkArrayBase<hkbEventRangeData>::clear();
}   // namespace ns_hkArrayBase_hkbEventRangeData_clear

// @f4 0x141de3140  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_hkbEventRangeData_hkContainerHeapAllocator_clearAndDeallocate {
// src: PC_PDB_2019 0x141de3140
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


struct Elem
{
	char m_head[16];
	hkReferencedObject* m_ref;
	char m_tail[8];

	~Elem()
	{
		if (m_ref != 0)
			m_ref->removeReference();
		m_ref = 0;
	}
};

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArray();
};

// src: PC_PDB_2019 0x141de3140
template <typename T, typename A>
hkArray<T, A>::~hkArray()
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
template hkArray<Elem, hkContainerHeapAllocator>::~hkArray();
}   // namespace ns_hkArray_hkbEventRangeData_hkContainerHeapAllocator_clearAndDeallocate

// @f4 0x142afbd40  Havok/behavior/behavior/classes/reflections/hkbEventsFromRangeModifierReflection.cpp:195
extern unsigned char hkbEventRangeDataArrayClass_Members[];
extern unsigned char hkReferencedObjectClass_2[];
extern unsigned char hkbEventRangeDataArrayClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkbEventRangeDataArrayClass()
{
    hkClass_ctor(hkbEventRangeDataArrayClass, "hkbEventRangeDataArray", hkReferencedObjectClass_2, 32, 0, 0, 0, 0, hkbEventRangeDataArrayClass_Members, 1, 0, 0, 0, 0);
}

// @f4 0x142afbdb0  Havok/behavior/behavior/classes/reflections/hkbEventsFromRangeModifierReflection.cpp:237
namespace ns_init_hkbEventRangeDataArrayTypeInfo {
void finishLoadedObjecthkbEventRangeDataArray(void* object);
void cleanupLoadedObjecthkbEventRangeDataArray(void* object);
void* getVtablehkbEventRangeDataArray();

struct TypeInfo
{
    const char* name;                     // 0x00
    const char* scopedName;               // 0x08
    void (*finishLoaded)(void* object);   // 0x10
    void (*cleanupLoaded)(void* object);  // 0x18
    void* classInfo;                      // 0x20
    uint64_t size;                        // 0x28
};

extern TypeInfo hkbEventRangeDataArrayTypeInfo;

// Registers the Havok type info for hkbEventRangeDataArray (src: STRING "hkbEventRangeDataArray").
void init_hkbEventRangeDataArrayTypeInfo()
{
    void* classInfo = getVtablehkbEventRangeDataArray();
    hkbEventRangeDataArrayTypeInfo.name = "hkbEventRangeDataArray";
    hkbEventRangeDataArrayTypeInfo.scopedName = "!hkbEventRangeDataArray";
    hkbEventRangeDataArrayTypeInfo.finishLoaded = finishLoadedObjecthkbEventRangeDataArray;
    hkbEventRangeDataArrayTypeInfo.cleanupLoaded = cleanupLoadedObjecthkbEventRangeDataArray;
    hkbEventRangeDataArrayTypeInfo.classInfo = classInfo;
    hkbEventRangeDataArrayTypeInfo.size = 0x20;
}
}   // namespace ns_init_hkbEventRangeDataArrayTypeInfo

// @f4 0x142afbe10  Havok/behavior/behavior/classes/reflections/hkbEventsFromRangeModifierReflection.cpp:131
namespace ns_init_hkbEventRangeDataClass {
extern unsigned char hkbEventRangeDataEnums[];
extern unsigned char hkbEventRangeData_Default[];
extern unsigned char hkbEventRangeDataClass_Members[];
extern unsigned char hkbEventRangeDataClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, void*, int64_t, int, int);

void init_hkbEventRangeDataClass()
{
    hkClass_ctor(hkbEventRangeDataClass, "hkbEventRangeData", 0, 32, 0, 0, hkbEventRangeDataEnums, 1, hkbEventRangeDataClass_Members, 3, hkbEventRangeData_Default, 0, 0, 0);
}
}   // namespace ns_init_hkbEventRangeDataClass

// @f4 0x142afbe80  Havok/behavior/behavior/classes/reflections/hkbEventsFromRangeModifierReflection.cpp:94
extern uint64_t hkbEventRangeDataEventRangeModeEnum;
extern uint64_t hkbEventRangeDataClass_Members_2_m_enum;

void init_hkbEventRangeDataClass_Members()
{
    hkbEventRangeDataClass_Members_2_m_enum = hkbEventRangeDataEventRangeModeEnum;
}

// @f4 0x142afbe90  Havok/behavior/behavior/classes/reflections/hkbEventsFromRangeModifierReflection.cpp:304
namespace ns_init_hkbEventsFromRangeModifierClass {
extern unsigned char hkbEventsFromRangeModifier_Members[];
extern unsigned char hkbModifierClass[];
extern unsigned char hkbEventsFromRangeModifierClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkbEventsFromRangeModifierClass()
{
    hkClass_ctor(hkbEventsFromRangeModifierClass, "hkbEventsFromRangeModifier", hkbModifierClass, 120, 0, 0, 0, 0, hkbEventsFromRangeModifier_Members, 4, 0, 0, 0, 0);
}
}   // namespace ns_init_hkbEventsFromRangeModifierClass

// @f4 0x142afbf00  Havok/behavior/behavior/classes/reflections/hkbEventsFromRangeModifierReflection.cpp:346
extern const char* hkbEventsFromRangeModifierTypeInfo;
extern const char* hkbEventsFromRangeModifierTypeInfo_m_scopedName;
extern void* hkbEventsFromRangeModifierTypeInfo_m_finishLoadedObjectFunction;
extern void* hkbEventsFromRangeModifierTypeInfo_m_cleanupLoadedObjectFunction;
extern void* hkbEventsFromRangeModifierTypeInfo_m_vtable;
extern unsigned __int64 hkbEventsFromRangeModifierTypeInfo_m_size;
void* getVtablehkbEventsFromRangeModifier();
void finishLoadedObjecthkbEventsFromRangeModifier(void* apObject);
void cleanupLoadedObjecthkbEventsFromRangeModifier(void* apObject);

void init_hkbEventsFromRangeModifierTypeInfo()
{
	void* pType = getVtablehkbEventsFromRangeModifier();
	hkbEventsFromRangeModifierTypeInfo = "hkbEventsFromRangeModifier";
	hkbEventsFromRangeModifierTypeInfo_m_scopedName = "!hkbEventsFromRangeModifier";
	hkbEventsFromRangeModifierTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkbEventsFromRangeModifier;
	hkbEventsFromRangeModifierTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkbEventsFromRangeModifier;
	hkbEventsFromRangeModifierTypeInfo_m_vtable = pType;
	hkbEventsFromRangeModifierTypeInfo_m_size = 0x78;
}
