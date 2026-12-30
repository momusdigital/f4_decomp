// Functions of Havok/common/scenedata/classes/reflections/hkxSparselyAnimatedEnumReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include <new>
#include <intrin.h>
#include <windows.h>
#include "hkPlanarPrelude.h"
#include <stdint.h>
#include "shared/GameObject.h"
#include "shared/Handler.h"
#include "shared/HkReferencedObject.h"
#include "shared/ThreadData.h"
#include "shared/hkSignal.h"
#include "havok_base.h"
#include "types/hkxEnum.h"

// @f4 0x141ab89d0  Havok/common/scenedata/classes/reflections/hkxSparselyAnimatedEnumReflection.cpp:69
namespace ns_finishLoadedObjecthkxEnumItem {
void hkStringPtr_ctor_hkFinishLoadedObjectFlag(void* ptr);

void finishLoadedObjecthkxEnumItem(void* p)
{
    if (p != 0)
        hkStringPtr_ctor_hkFinishLoadedObjectFlag((uint8_t*)p + 8);
}
}   // namespace ns_finishLoadedObjecthkxEnumItem

// @f4 0x141ab89f0  Havok/common/scenedata/classes/reflections/hkxSparselyAnimatedEnumReflection.cpp:75
namespace ns_cleanupLoadedObjecthkxEnumItem {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void hkStringPtr_dtor(void*);

void cleanupLoadedObjecthkxEnumItem(Object* p)
{
    hkStringPtr_dtor(&p->m8);
}
}   // namespace ns_cleanupLoadedObjecthkxEnumItem

// @f4 0x141ab8a00  Havok/common/scenedata/classes/reflections/hkxSparselyAnimatedEnumReflection.cpp:122
extern uint8_t hkxEnum_vftable;

void finishLoadedObjecthkxEnum(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &hkxEnum_vftable;
    }
}

// @f4 0x141ab8a20  Havok/common/scenedata/classes/reflections/hkxSparselyAnimatedEnumReflection.cpp:128
namespace ns_cleanupLoadedObjecthkxEnum {
struct hkxEnum;

struct hkxEnum
{
    virtual void vf0(int);
};


void cleanupLoadedObjecthkxEnum(hkxEnum* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkxEnum

// @f4 0x141ab8a30  Havok/common/scenedata/classes/reflections/hkxSparselyAnimatedEnumReflection.cpp:132
namespace ns_getVtablehkxEnum {
extern unsigned char hkxEnum_vftable[];

void* getVtablehkxEnum()
{
    return hkxEnum_vftable;
}
}   // namespace ns_getVtablehkxEnum

// @f4 0x141ab8a40  Havok/common/scenedata/classes/reflections/hkxSparselyAnimatedEnumReflection.cpp:191
extern uint8_t hkxSparselyAnimatedEnum_vftable;

void finishLoadedObjecthkxSparselyAnimatedEnum(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &hkxSparselyAnimatedEnum_vftable;
    }
}

// @f4 0x141ab8a60  Havok/common/scenedata/classes/reflections/hkxSparselyAnimatedEnumReflection.cpp:197
namespace ns_cleanupLoadedObjecthkxSparselyAnimatedEnum {
struct hkxSparselyAnimatedEnum;

struct hkxSparselyAnimatedEnum
{
    virtual void vf0(int);
};


void cleanupLoadedObjecthkxSparselyAnimatedEnum(hkxSparselyAnimatedEnum* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkxSparselyAnimatedEnum

// @f4 0x141ab8a70  Havok/common/scenedata/classes/reflections/hkxSparselyAnimatedEnumReflection.cpp:201
namespace ns_getVtablehkxSparselyAnimatedEnum {
extern unsigned char hkxSparselyAnimatedEnum_vftable[];

void* getVtablehkxSparselyAnimatedEnum()
{
    return hkxSparselyAnimatedEnum_vftable;
}
}   // namespace ns_getVtablehkxSparselyAnimatedEnum

// @f4 0x141ab8a80  Havok/common/base/container/array/hkArrayUtil.inl:66
namespace ns_hkArrayUtil_destruct_hkxEnum_Item {
void hkStringPtr_dtor(void* entry);

struct hkStringPtr {
    char unk00[0x10];
};

struct Item {
    uint64_t unk00;
    hkStringPtr entries[1];
};

void hkArrayUtil_destruct_hkxEnum_Item(Item* t, int n)
{
    for (int index = n - 1; index >= 0; --index)
    {
        hkStringPtr_dtor(&t->entries[index]);
    }
}
}   // namespace ns_hkArrayUtil_destruct_hkxEnum_Item

// @f4 0x141ab8af0  Havok/common/scenedata/attributes/hkxSparselyAnimatedEnum.h:49
namespace ns_hkxEnum_Item_ctor {
struct Item;

struct Item
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void hkStringPtr_ctor_hkFinishLoadedObjectFlag(void*);

void* hkxEnum_Item_ctor(Item* apArg1)
{
    hkStringPtr_ctor_hkFinishLoadedObjectFlag(&apArg1->m8);
    return apArg1;
}
}   // namespace ns_hkxEnum_Item_ctor

// @f4 0x141ab8b30  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hkxEnum_Item_hkContainerHeapAllocator_dtor {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);
};
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // hkContainerHeapAllocator::s_alloc
struct hkContainerHeapAllocator { static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; } };
template <typename T, typename Allocator>
class hkArray {
public:
    ~hkArray();
    void clear() {
        T* p = m_data;
        for (int i = m_size - 1; i >= 0; --i)
            p[i].~T();
        m_size = 0;
    }
    void releaseMemory() {
        if ((m_capacityAndFlags & 0x80000000) == 0)
            Allocator::get().bufFree(m_data, (m_capacityAndFlags & 0x3fffffff) * sizeof(T));
        m_data = 0;
        m_capacityAndFlags = 0x80000000;
    }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
class hkxEnum { public: struct Item { int m_value; hkStringPtr m_name; }; };
typedef hkxEnum::Item V4Info;

// src: PC_PDB_2019 0x141ab8b30
template <>
hkArray<V4Info, hkContainerHeapAllocator>::~hkArray() {
    clear();
    releaseMemory();
}
}   // namespace ns_hkArray_hkxEnum_Item_hkContainerHeapAllocator_dtor

// @f4 0x141ab8bd0  Havok/common/base/types/hkrefptr.inl:61
namespace ns_hkRefPtr_hkxEnum_dtor {
struct hkReferencedObject {
    virtual ~hkReferencedObject();
    virtual void calcContentStatistics();
    virtual void getClassType();
    virtual void deleteObj();
    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_memSizeAndRefCount;
    };
};

struct hkRefPtr {
    hkReferencedObject* m_pntr;
    ~hkRefPtr();
};

hkRefPtr::~hkRefPtr() {
    hkReferencedObject* ptr = m_pntr;
    if (ptr && ptr->m_memSizeAndFlags != 0) {
        long oldVal;
        long newVal;
        do {
            oldVal = ptr->m_memSizeAndRefCount;
            newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
        } while (_InterlockedCompareExchange(&ptr->m_memSizeAndRefCount, newVal, oldVal) != oldVal);
        if ((uint16_t)newVal == 0) {
            ptr->deleteObj();
        }
    }
    m_pntr = nullptr;
}
}   // namespace ns_hkRefPtr_hkxEnum_dtor

// @f4 0x141ab8ce0
namespace ns_hkxSparselyAnimatedEnum_dtor {
struct hkxSparselyAnimatedEnum;

struct hkxSparselyAnimatedEnum
{
    uint8_t pad0[0x30];
    hkxEnum* m_enum; // +0x30
};

void hkxSparselyAnimatedInt_dtor(void*);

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

void hkxSparselyAnimatedEnum_dtor(hkxSparselyAnimatedEnum* apArg1)
{
    if (apArg1->m_enum != 0)
    {
        HkRemoveReference(apArg1->m_enum);
    }
    apArg1->m_enum = 0;
    hkxSparselyAnimatedInt_dtor(apArg1);
}
}   // namespace ns_hkxSparselyAnimatedEnum_dtor

// @f4 0x141ab8d70  Havok/common/scenedata/attributes/hkxSparselyAnimatedEnum.h:44
namespace ns_hkxEnum_Item_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);



extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;



class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, uint64_t __formal)
    {
        if (p)
        {
            hkMemoryRouter& memoryRouter = hkMemoryRouter::getInstance();
            memoryRouter.heap().blockFree(p, 0x10);
        }
    }
    virtual ~hkReferencedObject() {}
};

void hkxEnum_Item_operator_delete(void* p, uint64_t __formal)
{
    hkReferencedObject::operator delete(p, __formal);
}
}   // namespace ns_hkxEnum_Item_operator_delete

// @f4 0x141ab8db0  Havok/common/scenedata/attributes/hkxSparselyAnimatedEnum.h:26
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkxEnum_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}

// @f4 0x141ab8e00  Havok/common/scenedata/attributes/hkxSparselyAnimatedEnum.h:68
namespace ns_hkxSparselyAnimatedEnum_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkxSparselyAnimatedEnum_operator_delete(GameObject* p, uint64_t nbytes)
{
    uint16_t stored = p->storedIndex;
    if (stored != 0xffff)
        nbytes = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(p, (unsigned int)nbytes);
}
}   // namespace ns_hkxSparselyAnimatedEnum_operator_delete

// @f4 0x141ab8e50
namespace ns_hkxEnum_Item_scalar_deleting_dtor {
struct Item;
struct Object2;
struct hkMemoryAllocator;

struct Item
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

struct Object2
{
    uint8_t pad0[0x58];
    hkMemoryAllocator* m58; // +0x58
};

struct hkMemoryAllocator
{
    virtual void vf0();
    virtual void blockAlloc();
    virtual void blockFree(void*, int);
};

extern int hkMemoryRouter_s_memoryRouter;
void hkStringPtr_dtor(void*, int);
extern "C" __declspec(dllimport) Object2* __stdcall TlsGetValue(int);

void* hkxEnum_Item_scalar_deleting_dtor(Item* apArg1, int apArg2)
{
    hkStringPtr_dtor(&apArg1->m8, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (apArg1 != 0)
        {
            TlsGetValue(hkMemoryRouter_s_memoryRouter)->m58->blockFree(apArg1, 0x10);
        }
    }
    return apArg1;
}
}   // namespace ns_hkxEnum_Item_scalar_deleting_dtor

// @f4 0x141ab8ea0
namespace ns_hkxEnum_scalar_deleting_dtor {
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);




extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;




extern void hkxEnum_dtor(hkReferencedObject* self);

void* hkxEnum_scalar_deleting_dtor(hkReferencedObject* self, unsigned int flags)
{
    hkxEnum_dtor(self);
    if (flags & 1)
    {
        hkReferencedObject::operator delete(self, 0x20);
    }
    return self;
}
}   // namespace ns_hkxEnum_scalar_deleting_dtor

// @f4 0x141ab8f00
namespace ns_hkxSparselyAnimatedEnum_scalar_deleting_dtor {
struct hkxSparselyAnimatedEnum;
struct Object2;
struct hkMemoryAllocator;

struct hkxSparselyAnimatedEnum
{
    void* m0;
    uint8_t pad8[0x2];
    unsigned short ma;
    uint8_t padc[0x24];
    hkxEnum* m_enum;
};

struct Object2
{
    uint8_t pad0[0x58];
    hkMemoryAllocator* m58;
};

struct hkMemoryAllocator
{
    virtual void vf0();
    virtual void blockAlloc();
    virtual void blockFree(hkxSparselyAnimatedEnum*, int);
};

extern int hkMemoryRouter_s_memoryRouter;
extern unsigned char hkBaseObject_vftable[];
extern "C" __declspec(dllimport) Object2* __stdcall TlsGetValue(int);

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

extern "C" void hkxSparselyAnimatedInt_dtor(hkxSparselyAnimatedEnum* a);

hkxSparselyAnimatedEnum* hkxSparselyAnimatedEnum_scalar_deleting_dtor(hkxSparselyAnimatedEnum* apArg1, int apArg2)
{
    if (apArg1->m_enum != 0)
    {
        HkRemoveReference(apArg1->m_enum);
    }
    apArg1->m_enum = 0;
    hkxSparselyAnimatedInt_dtor(apArg1);
    if ((apArg2 & 1) != 0)
    {
        int value = 0x38;
        if (apArg1->ma != 0xffff)
        {
            value = apArg1->ma;
        }
        Object2* result = TlsGetValue(hkMemoryRouter_s_memoryRouter);
        result->m58->blockFree(apArg1, value);
    }
    return apArg1;
}
}   // namespace ns_hkxSparselyAnimatedEnum_scalar_deleting_dtor

// @f4 0x141ab8fb0  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hkxEnum_Item_clearAndDeallocate {
// src: PC_PDB_2019 0x141ab8fb0
class hkMemoryAllocator
{
public:
	virtual void Unknown00();
	virtual void blockAlloc();
	virtual void blockFree();
	virtual void bufAlloc();
	virtual void Free(void* p, int numBytes);
};



namespace hkxEnum
{
	struct Item
	{
	public:
		char m_head[8];
		hkStringPtr m_name;
		};
}

template <typename T>
class hkArrayBase
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	void _clearAndDeallocate(hkMemoryAllocator& alloc);
};

// src: PC_PDB_2019 0x141ab8fb0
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

template class hkArrayBase<hkxEnum::Item>;
}   // namespace ns_hkArrayBase_hkxEnum_Item_clearAndDeallocate

// @f4 0x141ab9040  Havok/common/base/container/array/hkarray.inl:90
namespace ns_hkArrayBase_hkxEnum_Item_clear {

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
    // src: PC_PDB_2019 0x141ab9040
    void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

namespace hkxEnum { struct Item
{
    uint64_t unk00;
    hkStringPtr m_string08;
};
}

template void hkArrayBase<hkxEnum::Item>::clear();
}   // namespace ns_hkArrayBase_hkxEnum_Item_clear

// @f4 0x141ab90a0  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_hkxEnum_Item_hkContainerHeapAllocator_clearAndDeallocate {
// src: PC_PDB_2019 0x141ab90a0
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


namespace hkxEnum
{
	struct Item
	{
	public:
		char m_head[8];
		hkStringPtr m_member;

		~Item() {}
	};
}

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArray();
};

// src: PC_PDB_2019 0x141ab90a0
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

template hkArray<hkxEnum::Item, hkContainerHeapAllocator>::~hkArray();
}   // namespace ns_hkArray_hkxEnum_Item_hkContainerHeapAllocator_clearAndDeallocate

// @f4 0x142aea820  Havok/common/scenedata/classes/reflections/hkxSparselyAnimatedEnumReflection.cpp:112
extern unsigned char hkxEnumClass_Members[];
extern unsigned char hkReferencedObjectClass_2[];
extern unsigned char hkxEnumClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkxEnumClass()
{
    hkClass_ctor(hkxEnumClass, "hkxEnum", hkReferencedObjectClass_2, 32, 0, 0, 0, 0, hkxEnumClass_Members, 1, 0, 0, 0, 0);
}

// @f4 0x142aea890  Havok/common/scenedata/classes/reflections/hkxSparselyAnimatedEnumReflection.cpp:59
namespace ns_init_hkxEnumItemClass {
extern unsigned char hkxEnum_ItemClass_Members[];
extern unsigned char hkxEnumItemClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkxEnumItemClass()
{
    hkClass_ctor(hkxEnumItemClass, "hkxEnumItem", 0, 16, 0, 0, 0, 0, hkxEnum_ItemClass_Members, 2, 0, 0, 0, 0);
}
}   // namespace ns_init_hkxEnumItemClass

// @f4 0x142aea8f0  Havok/common/scenedata/classes/reflections/hkxSparselyAnimatedEnumReflection.cpp:154
extern const char* hkxEnumTypeInfo;
extern const char* hkxEnumTypeInfo_m_scopedName;
extern void* hkxEnumTypeInfo_m_finishLoadedObjectFunction;
extern void* hkxEnumTypeInfo_m_cleanupLoadedObjectFunction;
extern void* hkxEnumTypeInfo_m_vtable;
extern unsigned __int64 hkxEnumTypeInfo_m_size;
void* getVtablehkxEnum();
void finishLoadedObjecthkxEnum(void* apObject);
void cleanupLoadedObjecthkxEnum(void* apObject);

void init_hkxEnumTypeInfo()
{
	void* pType = getVtablehkxEnum();
	hkxEnumTypeInfo = "hkxEnum";
	hkxEnumTypeInfo_m_scopedName = "!hkxEnum";
	hkxEnumTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkxEnum;
	hkxEnumTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkxEnum;
	hkxEnumTypeInfo_m_vtable = pType;
	hkxEnumTypeInfo_m_size = 0x20;
}

// @f4 0x142aea950  Havok/common/scenedata/classes/reflections/hkxSparselyAnimatedEnumReflection.cpp:181
namespace ns_init_hkxSparselyAnimatedEnumClass {
extern unsigned char hkxSparselyAnimatedEnumClass_Members[];
extern unsigned char hkxSparselyAnimatedIntClass[];
extern unsigned char hkxSparselyAnimatedEnumClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hkxSparselyAnimatedEnumClass()
{
    hkClass_ctor(hkxSparselyAnimatedEnumClass, "hkxSparselyAnimatedEnum", hkxSparselyAnimatedIntClass, 56, 0, 0, 0, 0, hkxSparselyAnimatedEnumClass_Members, 1, 0, 0, 0, 1);
}
}   // namespace ns_init_hkxSparselyAnimatedEnumClass

// @f4 0x142aea9c0  Havok/common/scenedata/classes/reflections/hkxSparselyAnimatedEnumReflection.cpp:223
extern const char* hkxSparselyAnimatedEnumTypeInfo;
extern const char* hkxSparselyAnimatedEnumTypeInfo_m_scopedName;
extern void* hkxSparselyAnimatedEnumTypeInfo_m_finishLoadedObjectFunction;
extern void* hkxSparselyAnimatedEnumTypeInfo_m_cleanupLoadedObjectFunction;
extern void* hkxSparselyAnimatedEnumTypeInfo_m_vtable;
extern unsigned __int64 hkxSparselyAnimatedEnumTypeInfo_m_size;
void* getVtablehkxSparselyAnimatedEnum();
void finishLoadedObjecthkxSparselyAnimatedEnum(void* apObject);
void cleanupLoadedObjecthkxSparselyAnimatedEnum(void* apObject);

void init_hkxSparselyAnimatedEnumTypeInfo()
{
	void* pType = getVtablehkxSparselyAnimatedEnum();
	hkxSparselyAnimatedEnumTypeInfo = "hkxSparselyAnimatedEnum";
	hkxSparselyAnimatedEnumTypeInfo_m_scopedName = "!hkxSparselyAnimatedEnum";
	hkxSparselyAnimatedEnumTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkxSparselyAnimatedEnum;
	hkxSparselyAnimatedEnumTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkxSparselyAnimatedEnum;
	hkxSparselyAnimatedEnumTypeInfo_m_vtable = pType;
	hkxSparselyAnimatedEnumTypeInfo_m_size = 0x38;
}
