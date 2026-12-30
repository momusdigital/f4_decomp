// Functions of Havok/behavior/behavior/classes/reflections/hkbEvaluateExpressionModifierReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include <intrin.h>
#include <xmmintrin.h>
#include <stdint.h>
#include "shared/GameObject.h"
#include "shared/Handler.h"
#include "shared/ThreadData.h"
#include "shared/hkSignal.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141de1d60  Havok/behavior/behavior/classes/reflections/hkbEvaluateExpressionModifierReflection.cpp:71
namespace ns_finishLoadedObjecthkbEvaluateExpressionModifierInternalExpressionData {
// Empty stub: returns immediately without touching any state.
void finishLoadedObjecthkbEvaluateExpressionModifierInternalExpressionData() {
}
}   // namespace ns_finishLoadedObjecthkbEvaluateExpressionModifierInternalExpressionData

// @f4 0x141de1d70  Havok/behavior/behavior/classes/reflections/hkbEvaluateExpressionModifierReflection.cpp:77
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthkbEvaluateExpressionModifierInternalExpressionData() {
}

// @f4 0x141de1da0  Havok/behavior/behavior/classes/reflections/hkbEvaluateExpressionModifierReflection.cpp:146
namespace ns_cleanupLoadedObjecthkbEvaluateExpressionModifier {
struct hkbEvaluateExpressionModifier;

struct hkbEvaluateExpressionModifier
{
    virtual void vf0(int);
};


void cleanupLoadedObjecthkbEvaluateExpressionModifier(hkbEvaluateExpressionModifier* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkbEvaluateExpressionModifier

// @f4 0x141de1db0  Havok/behavior/behavior/classes/reflections/hkbEvaluateExpressionModifierReflection.cpp:150
namespace ns_getVtablehkbEvaluateExpressionModifier {
// src: REASONED 0x141de1db0

class hkFinishLoadedObjectFlag
{
public:
    hkFinishLoadedObjectFlag(bool finishing) : m_finishing(finishing) {}

    bool m_finishing;
};

class hkbEvaluateExpressionModifier
{
public:
    hkbEvaluateExpressionModifier(hkFinishLoadedObjectFlag flag);

    void* m_name;
    unsigned char m_reserved[120];
};

void* getDefaulthkbEvaluateExpressionModifierName()
{
    hkbEvaluateExpressionModifier u(hkFinishLoadedObjectFlag(false));
    return u.m_name;
}
}   // namespace ns_getVtablehkbEvaluateExpressionModifier

// @f4 0x141de1e00  Havok/behavior/behavior/classes/reflections/hkbEvaluateExpressionModifierReflection.cpp:289
namespace ns_cleanupLoadedObjecthkbExpressionData {
void hkStringPtr_dtor();

void cleanupLoadedObjecthkbExpressionData(void)
{
    hkStringPtr_dtor();
    return;
}
}   // namespace ns_cleanupLoadedObjecthkbExpressionData

// @f4 0x141de1e10  Havok/behavior/behavior/classes/reflections/hkbEvaluateExpressionModifierReflection.cpp:347
extern uint8_t hkbExpressionDataArray_vftable;

void finishLoadedObjecthkbExpressionDataArray(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &hkbExpressionDataArray_vftable;
    }
}

// @f4 0x141de1e30  Havok/behavior/behavior/classes/reflections/hkbEvaluateExpressionModifierReflection.cpp:353
namespace ns_cleanupLoadedObjecthkbExpressionDataArray {
struct hkbExpressionDataArray;

struct hkbExpressionDataArray
{
    virtual void vf0(int);
};


void cleanupLoadedObjecthkbExpressionDataArray(hkbExpressionDataArray* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkbExpressionDataArray

// @f4 0x141de1e40  Havok/behavior/behavior/classes/reflections/hkbEvaluateExpressionModifierReflection.cpp:357
namespace ns_getVtablehkbExpressionDataArray {
extern unsigned char hkbExpressionDataArray_vftable[];

void* getVtablehkbExpressionDataArray()
{
    return hkbExpressionDataArray_vftable;
}
}   // namespace ns_getVtablehkbExpressionDataArray

// @f4 0x141de1e50  Havok/common/base/container/array/hkArrayUtil.inl:66
namespace ns_hkArrayUtil_destruct_hkbExpressionData {
void hkStringPtr_dtor(void* entry);

struct hkStringPtr {
    char unk00[0x18];
};

struct hkbExpressionData {
    hkStringPtr entries[1];
};

void hkArrayUtil_destruct_hkbExpressionData(hkbExpressionData* t, int n)
{
    for (int index = n - 1; index >= 0; --index)
    {
        hkStringPtr_dtor(&t->entries[index]);
    }
}
}   // namespace ns_hkArrayUtil_destruct_hkbExpressionData

// @f4 0x141de1ed0  Havok/behavior/behavior/modifier/evaluateexpression/hkbEvaluateExpressionModifier.h:71
void hkStringPtr_ctor_hkFinishLoadedObjectFlag(void*);

void* hkbExpressionData_ctor_hkFinishLoadedObjectFlag(void* apArg1)
{
    hkStringPtr_ctor_hkFinishLoadedObjectFlag(apArg1);
    return apArg1;
}

// @f4 0x141de1f00  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hkbExpressionData_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x141de1f00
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


struct hkbExpressionData
{
public:
	hkStringPtr m_member;
	char m_tail[16];

	~hkbExpressionData() {}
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

// src: PC_PDB_2019 0x141de1f00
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

template hkArray<hkbExpressionData, hkContainerHeapAllocator>::~hkArray();
}   // namespace ns_hkArray_hkbExpressionData_hkContainerHeapAllocator_dtor

// @f4 0x141de1fa0
namespace ns_hkbExpressionDataArray_dtor {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

// hkContainerHeapAllocator::s_alloc
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkContainerHeapAllocator
{
    static hkMemoryAllocator& get()
    {
        hkMemoryAllocator* allocator = &hkContainerHeapAllocator_s_alloc;
        return *allocator;
    }
};


template <class T, class Allocator>
class hkArray
{
public:
    void clearAndDeallocate()
    {
        for (int i = m_size - 1; i >= 0; --i)
        {
            m_data[i].~T();
        }
        m_size = 0;
        if (m_capacityAndFlags >= 0)
        {
            Allocator::get().bufFree(m_data, (m_capacityAndFlags & 0x3fffffff) * static_cast<int>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = 0x80000000;
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct hkbExpressionData
{
    hkStringPtr m_expression;
    int m_assignmentVariableIndex;
    int m_assignmentEventIndex;
    int8_t m_eventMode;
    bool m_raisedEvent;
    bool m_wasTrueInPreviousFrame;
};

// hkBaseObject vtable.
extern const void* hkBaseObject_vftable[];

// hkbExpressionDataArray: hkReferencedObject header, then the expression array.
struct hkbExpressionDataArray
{
    const void* const* vtable;
    uint32_t m_memSizeAndRefCount;
    hkArray<hkbExpressionData, hkContainerHeapAllocator> m_expressionsData;

    void hkbExpressionDataArray_dtor();
};

// The destructor body: tear down the array, then fall back to the base vtable.
void hkbExpressionDataArray::hkbExpressionDataArray_dtor()
{
    hkbExpressionData* data = m_expressionsData.m_data;
    for (int i = m_expressionsData.m_size - 1; i >= 0; --i)
    {
        data[i].~hkbExpressionData();
    }
    m_expressionsData.m_size = 0;
    if (m_expressionsData.m_capacityAndFlags >= 0)
    {
        hkContainerHeapAllocator::get().bufFree(m_expressionsData.m_data,
                                                (m_expressionsData.m_capacityAndFlags & 0x3fffffff) * static_cast<int>(sizeof(hkbExpressionData)));
    }
    m_expressionsData.m_data = 0;
    m_expressionsData.m_capacityAndFlags = 0x80000000;
    const void* const** slot = &vtable;
    *slot = hkBaseObject_vftable;
}
}   // namespace ns_hkbExpressionDataArray_dtor

// @f4 0x141de2070  Havok/behavior/behavior/modifier/evaluateexpression/hkbEvaluateExpressionModifier.h:27
namespace ns_hkbExpressionData_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);



extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;


void hkbExpressionData_operator_delete(void* p)
{
    if (p)
    {
        hkMemoryRouter& router = hkMemoryRouter::getInstance();
        router.heap().blockFree(p, 0x18);
    }
}
}   // namespace ns_hkbExpressionData_operator_delete

// @f4 0x141de20b0  Havok/behavior/behavior/modifier/evaluateexpression/hkbEvaluateExpressionModifier.h:80
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkbExpressionDataArray_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}

// @f4 0x141de2100
namespace ns_hkbExpressionData_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkStringPtr_dtor(void* self);

struct hkMemoryAllocator {
    virtual void v0();
    virtual void blockAlloc();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    hkMemoryAllocator* alloc58;
};

void* target(void* self, uint32_t flags) {
    hkStringPtr_dtor(self);
    if ((flags & 1) && self) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, 0x18);
    }
    return self;
}
}   // namespace ns_hkbExpressionData_scalar_deleting_dtor

// @f4 0x141de2150
namespace ns_hkbExpressionDataArray_scalar_deleting_dtor {
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);




extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;




extern void hkbExpressionDataArray_dtor(hkReferencedObject* self);

void* hkbExpressionDataArray_scalar_deleting_dtor(hkReferencedObject* self, unsigned int flags)
{
    hkbExpressionDataArray_dtor(self);
    if (flags & 1)
    {
        hkReferencedObject::operator delete(self, 0x20);
    }
    return self;
}
}   // namespace ns_hkbExpressionDataArray_scalar_deleting_dtor

// @f4 0x141de21b0  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hkbExpressionData_clearAndDeallocate {
// src: PC_PDB_2019 0x141de21b0
class hkMemoryAllocator
{
public:
	virtual void Unknown00();
	virtual void blockAlloc();
	virtual void blockFree();
	virtual void bufAlloc();
	virtual void Free(void* p, int numBytes);
};



class hkbExpressionData
{
public:
	hkStringPtr m_name;
	char m_pad[16];
};

template <typename T>
class hkArrayBase
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	void _clearAndDeallocate(hkMemoryAllocator& alloc);
};

// src: PC_PDB_2019 0x141de21b0
template <typename T>
void hkArrayBase<T>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
	if (m_capacityAndFlags >= 0)
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

template class hkArrayBase<hkbExpressionData>;
}   // namespace ns_hkArrayBase_hkbExpressionData_clearAndDeallocate

// @f4 0x141de2240  Havok/common/base/container/array/hkarray.inl:90
namespace ns_hkArrayBase_hkbExpressionData_clear {

namespace hkArrayUtil
{
    template<typename T>
    inline void destruct(T* t, int n)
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
    // src: PC_PDB_2019 0x141de2240
    void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct hkbExpressionData
{
    hkStringPtr m_name;
    uint64_t unk08;
    uint64_t unk10;
};


template void hkArrayBase<hkbExpressionData>::clear();
}   // namespace ns_hkArrayBase_hkbExpressionData_clear

// @f4 0x141de2290  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_hkbExpressionData_hkContainerHeapAllocator_clearAndDeallocate {
// src: PC_PDB_2019 0x141de2290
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


class Elem
{
public:
	hkStringPtr m_member;
	char m_tail[16];

	~Elem() {}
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

// src: PC_PDB_2019 0x141de2290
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
}   // namespace ns_hkArray_hkbExpressionData_hkContainerHeapAllocator_clearAndDeallocate

// @f4 0x142afb690  Havok/behavior/behavior/classes/reflections/hkbEvaluateExpressionModifierReflection.cpp:130
namespace ns_init_hkbEvaluateExpressionModifierClass {
extern unsigned char hkbEvaluateExpressionModifier_Members[];
extern unsigned char hkbModifierClass[];
extern unsigned char hkbEvaluateExpressionModifierClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hkbEvaluateExpressionModifierClass()
{
    hkClass_ctor(hkbEvaluateExpressionModifierClass, "hkbEvaluateExpressionModifier", hkbModifierClass, 120, 0, 0, 0, 0, hkbEvaluateExpressionModifier_Members, 3, 0, 0, 0, 1);
}
}   // namespace ns_init_hkbEvaluateExpressionModifierClass

// @f4 0x142afb700  Havok/behavior/behavior/classes/reflections/hkbEvaluateExpressionModifierReflection.cpp:61
extern unsigned char hkbEvaluateExpressionModifier_InternalExpressionDataClass_Members[];
extern unsigned char hkbEvaluateExpressionModifierInternalExpressionDataClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkbEvaluateExpressionModifierInternalExpressionDataClass()
{
    hkClass_ctor(hkbEvaluateExpressionModifierInternalExpressionDataClass, "hkbEvaluateExpressionModifierInternalExpressionData", 0, 2, 0, 0, 0, 0, hkbEvaluateExpressionModifier_InternalExpressionDataClass_Members, 2, 0, 0, 0, 0);
}

// @f4 0x142afb760  Havok/behavior/behavior/classes/reflections/hkbEvaluateExpressionModifierReflection.cpp:172
namespace ns_init_hkbEvaluateExpressionModifierTypeInfo {
struct HavokTypeInfo
{
    const char* name;
    const char* scopedName;
    void (*finish)(void* object, int finishing);
    void (*cleanup)(void* object);
    const void* vtable;
    size_t objectSize;
};

extern HavokTypeInfo hkbEvaluateExpressionModifierTypeInfo;
void finishLoadedObjecthkbEvaluateExpressionModifier(void* object, int finishing);
void cleanupLoadedObjecthkbEvaluateExpressionModifier(void* object);
const void* getVtablehkbEvaluateExpressionModifier();

void init_hkbEvaluateExpressionModifierTypeInfo()
{
    const void* modifierVtable = getVtablehkbEvaluateExpressionModifier();
    hkbEvaluateExpressionModifierTypeInfo.name = "hkbEvaluateExpressionModifier";
    hkbEvaluateExpressionModifierTypeInfo.scopedName = "!hkbEvaluateExpressionModifier";
    hkbEvaluateExpressionModifierTypeInfo.finish = finishLoadedObjecthkbEvaluateExpressionModifier;
    hkbEvaluateExpressionModifierTypeInfo.cleanup = cleanupLoadedObjecthkbEvaluateExpressionModifier;
    hkbEvaluateExpressionModifierTypeInfo.vtable = modifierVtable;
    hkbEvaluateExpressionModifierTypeInfo.objectSize = 0x78;
}
}   // namespace ns_init_hkbEvaluateExpressionModifierTypeInfo

// @f4 0x142afb7c0  Havok/behavior/behavior/classes/reflections/hkbEvaluateExpressionModifierReflection.cpp:337
namespace ns_init_hkbExpressionDataArrayClass {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;
struct hkClassInterface;

extern hkClass hkbExpressionDataArrayClass;
extern const hkClass hkReferencedObjectClass_2;
extern const hkClassMember hkbExpressionDataArrayClass_Members;

hkClass* hkClass_ctor(hkClass* type, const char* name, const hkClass* parent,
    int objectSize, const hkClassInterface* interfaces, int interfaceCount,
    const hkClassEnum* enums, int enumCount, const hkClassMember* members,
    int memberCount, const void* defaults, const hkCustomAttributes* attributes,
    uint32_t flags, int version);

void init_hkbExpressionDataArrayClass()
{
    hkClass_ctor(&hkbExpressionDataArrayClass, "hkbExpressionDataArray",
        &hkReferencedObjectClass_2, 0x20, 0, 0, 0, 0, &hkbExpressionDataArrayClass_Members, 1, 0, 0, 0, 0);
}
}   // namespace ns_init_hkbExpressionDataArrayClass

// @f4 0x142afb830  Havok/behavior/behavior/classes/reflections/hkbEvaluateExpressionModifierReflection.cpp:379
extern const char* hkbExpressionDataArrayTypeInfo;
extern const char* hkbExpressionDataArrayTypeInfo_m_scopedName;
extern void* hkbExpressionDataArrayTypeInfo_m_finishLoadedObjectFunction;
extern void* hkbExpressionDataArrayTypeInfo_m_cleanupLoadedObjectFunction;
extern void* hkbExpressionDataArrayTypeInfo_m_vtable;
extern unsigned __int64 hkbExpressionDataArrayTypeInfo_m_size;
void* getVtablehkbExpressionDataArray();
void finishLoadedObjecthkbExpressionDataArray(void* apObject);
void cleanupLoadedObjecthkbExpressionDataArray(void* apObject);

void init_hkbExpressionDataArrayTypeInfo()
{
	void* pType = getVtablehkbExpressionDataArray();
	hkbExpressionDataArrayTypeInfo = "hkbExpressionDataArray";
	hkbExpressionDataArrayTypeInfo_m_scopedName = "!hkbExpressionDataArray";
	hkbExpressionDataArrayTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkbExpressionDataArray;
	hkbExpressionDataArrayTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkbExpressionDataArray;
	hkbExpressionDataArrayTypeInfo_m_vtable = pType;
	hkbExpressionDataArrayTypeInfo_m_size = 0x20;
}

// @f4 0x142afb890  Havok/behavior/behavior/classes/reflections/hkbEvaluateExpressionModifierReflection.cpp:273
namespace ns_init_hkbExpressionDataClass {
extern const char hkbExpressionDataEnums[];
extern unsigned char hkbExpressionData_Default[];
extern unsigned char hkbExpressionDataClass_Members[];
extern unsigned char hkbExpressionDataClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, const char*, uint32_t, void*, uint32_t, void*, int64_t, int, int);

void init_hkbExpressionDataClass()
{
    hkClass_ctor(hkbExpressionDataClass, "hkbExpressionData", 0, 24, 0, 0, hkbExpressionDataEnums, 1, hkbExpressionDataClass_Members, 6, hkbExpressionData_Default, 0, 0, 0);
}
}   // namespace ns_init_hkbExpressionDataClass

// @f4 0x142afb900  Havok/behavior/behavior/classes/reflections/hkbEvaluateExpressionModifierReflection.cpp:234
extern uint64_t hkbExpressionDataExpressionEventModeEnum;
extern uint64_t hkbExpressionDataClass_Members_3_m_enum;

void init_hkbExpressionDataClass_Members()
{
    hkbExpressionDataClass_Members_3_m_enum = hkbExpressionDataExpressionEventModeEnum;
}
