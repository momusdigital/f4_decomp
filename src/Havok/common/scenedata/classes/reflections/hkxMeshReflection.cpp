// Functions of Havok/common/scenedata/classes/reflections/hkxMeshReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include "hkPlanarPrelude.h"
#include <new>
#include <intrin.h>
#include <stdint.h>
#include "shared/GameObject.h"
#include "shared/Handler.h"
#include "shared/HkReferencedObject.h"
#include "shared/ThreadData.h"
#include "shared/hkSignal.h"
#include "havok_base.h"

// @f4 0x141a68e60  Havok/common/scenedata/classes/reflections/hkxMeshReflection.cpp:71
namespace ns_finishLoadedObjecthkxMeshUserChannelInfo {
class hkFinishLoadedObjectFlag
{
public:
    hkFinishLoadedObjectFlag(int finishing) : m_finishing(finishing) {}
    int m_finishing;
};

class hkStringPtr
{
public:
    hkStringPtr(hkFinishLoadedObjectFlag f) throw();
    const char* m_stringAndFlag;
};

namespace hkxMesh {

class UserChannelInfo
{
public:
    UserChannelInfo(hkFinishLoadedObjectFlag f) throw() : m_name(f), m_className(f) {}
    virtual ~UserChannelInfo();

    uint64_t pad08[3];
    hkStringPtr m_name;         // 0x20
    hkStringPtr m_className;    // 0x28
};

}

// src: PC_PDB_2019 0x141a68e60
extern "C" void finishLoadedObjecthkxMeshUserChannelInfo(void* p, int finishing)
{
    if (p)
        new (p) hkxMesh::UserChannelInfo(hkFinishLoadedObjectFlag(finishing));
}
}   // namespace ns_finishLoadedObjecthkxMeshUserChannelInfo

// @f4 0x141a68eb0  Havok/common/scenedata/classes/reflections/hkxMeshReflection.cpp:77
namespace ns_cleanupLoadedObjecthkxMeshUserChannelInfo {
// Same code as 0x14174c600 (matched). Original name unknown.

struct UserChannelInfo;

struct UserChannelInfo
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkxMeshUserChannelInfo(UserChannelInfo* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkxMeshUserChannelInfo

// @f4 0x141a68ec0  Havok/common/scenedata/classes/reflections/hkxMeshReflection.cpp:81
namespace ns_getVtablehkxMeshUserChannelInfo {
// addr: 0x141a68ec0
// src: reasoned

extern void* hkxMesh_UserChannelInfo_vftable;
extern void hkStringPtr_ctor_hkFinishLoadedObjectFlag(void* object, uint32_t flags);

struct UserChannelInfo
{
    void* vtable;
    uint8_t pad[0x18];
    uint8_t s1[8];
    uint8_t s2[8];
};

void* getVtablehkxMeshUserChannelInfo()
{
    UserChannelInfo u;
    u.vtable = &hkxMesh_UserChannelInfo_vftable;
    hkStringPtr_ctor_hkFinishLoadedObjectFlag(&u.s1, 0);
    hkStringPtr_ctor_hkFinishLoadedObjectFlag(&u.s2, 0);
    return u.vtable;
}
}   // namespace ns_getVtablehkxMeshUserChannelInfo

// @f4 0x141a68f00  Havok/common/scenedata/classes/reflections/hkxMeshReflection.cpp:141
// Same code as 0x1414d8440 (matched). Original name unknown.

void hkxMesh_ctor(void* apThis);

void finishLoadedObjecthkxMesh(void* apThis)
{
	if (apThis)
		hkxMesh_ctor(apThis);
}

// @f4 0x141a68f20  Havok/common/scenedata/classes/reflections/hkxMeshReflection.cpp:147
namespace ns_cleanupLoadedObjecthkxMesh {
// Same code as 0x14174c600 (matched). Original name unknown.

struct hkxMesh;

struct hkxMesh
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkxMesh(hkxMesh* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkxMesh

// @f4 0x141a68f30  Havok/common/scenedata/classes/reflections/hkxMeshReflection.cpp:151
namespace ns_getVtablehkxMesh {
class hkFinishLoadedObjectFlag { public: int m_finishing; };

struct hkxMesh
{
    void* vtable;
    long long m_field0;
    long long m_field1;
    long long m_field2;
    long long m_field3;
    hkxMesh(hkFinishLoadedObjectFlag);
};

void* getVtablehkxMesh()
{
    hkFinishLoadedObjectFlag flag = {0};
    hkxMesh u(flag);
    return u.vtable;
}
}   // namespace ns_getVtablehkxMesh

// @f4 0x141a68ff0  Havok/common/base/container/array/hkArrayUtil.inl:66
namespace ns_hkArrayUtil_destruct_hkxAttributeGroup {
void hkxAttributeGroup_dtor(void* entry);

struct hkStringPtr {
    char unk00[0x18];
};

struct hkxAttributeGroup {
    hkStringPtr entries[1];
};

void hkArrayUtil_destruct_hkxAttributeGroup(hkxAttributeGroup* t, int n)
{
    for (int index = n - 1; index >= 0; --index)
    {
        hkxAttributeGroup_dtor(&t->entries[index]);
    }
}
}   // namespace ns_hkArrayUtil_destruct_hkxAttributeGroup

// @f4 0x141a69180  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hkxAttributeGroup_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x141a69180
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


struct hkxAttributeGroup
{
public:
	~hkxAttributeGroup();

	char m_pad[24];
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

// src: PC_PDB_2019 0x141a69180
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

template hkArray<hkxAttributeGroup, hkContainerHeapAllocator>::~hkArray();
}   // namespace ns_hkArray_hkxAttributeGroup_hkContainerHeapAllocator_dtor

// @f4 0x141a69220
namespace ns_hkxMesh_UserChannelInfo_dtor {
struct UserChannelInfo;

struct UserChannelInfo
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
    uint8_t pad21[0x7];
    unsigned char m28; // +0x28
};

void hkStringPtr_dtor(void*);
void hkxAttributeHolder_dtor(void*);

void hkxMesh_UserChannelInfo_dtor(UserChannelInfo* apArg1)
{
    hkStringPtr_dtor(&apArg1->m28);
    hkStringPtr_dtor(&apArg1->m20);
    hkxAttributeHolder_dtor(apArg1);
}
}   // namespace ns_hkxMesh_UserChannelInfo_dtor

// @f4 0x141a693b0  Havok/common/scenedata/mesh/hkxMesh.h:36
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkxMesh_UserChannelInfo_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}

// @f4 0x141a69400  Havok/common/scenedata/attributes/hkxAttribute.h:21
namespace ns_hkxAttribute_operator_delete {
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

void hkxAttribute_operator_delete(void* p, uint64_t __formal)
{
    hkReferencedObject::operator delete(p, __formal);
}
}   // namespace ns_hkxAttribute_operator_delete

// @f4 0x141a69440  Havok/common/scenedata/attributes/hkxAttributeGroup.h:30
namespace ns_hkxAttributeGroup_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);



extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;


void hkxAttributeGroup_operator_delete(void* p)
{
    if (p)
    {
        hkMemoryRouter& router = hkMemoryRouter::getInstance();
        router.heap().blockFree(p, 0x18);
    }
}
}   // namespace ns_hkxAttributeGroup_operator_delete

// @f4 0x141a69480  Havok/common/scenedata/attributes/hkxAttributeHolder.h:22
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkxAttributeHolder_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}

// @f4 0x141a694d0
namespace ns_hkxMesh_UserChannelInfo_scalar_deleting_dtor {
struct UserChannelInfo;
struct Object2;
struct hkMemoryAllocator;

struct UserChannelInfo
{
    uint8_t pad0[0xa];
    unsigned short ma; // +0xa
    uint8_t padc[0x14];
    unsigned char m20; // +0x20
    uint8_t pad21[0x7];
    unsigned char m28; // +0x28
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
void hkStringPtr_dtor(void*);
void hkxAttributeHolder_dtor(void*);
extern "C" __declspec(dllimport) Object2* __stdcall TlsGetValue(int);

void* hkxMesh_UserChannelInfo_scalar_deleting_dtor(UserChannelInfo* apArg1, int apArg2)
{
    hkStringPtr_dtor(&apArg1->m28);
    hkStringPtr_dtor(&apArg1->m20);
    hkxAttributeHolder_dtor(apArg1);
    if ((apArg2 & 1) != 0)
    {
        int value4 = 0x30;
        if (apArg1->ma != 0xffff)
        {
            value4 = apArg1->ma;
        }
        Object2* result4 = TlsGetValue(hkMemoryRouter_s_memoryRouter);
        result4->m58->blockFree(apArg1, value4);
    }
    return apArg1;
}
}   // namespace ns_hkxMesh_UserChannelInfo_scalar_deleting_dtor

// @f4 0x141a69540
namespace ns_hkxAttribute_scalar_deleting_dtor {
struct hkxAttribute;
struct Object2;
struct hkMemoryAllocator;

struct hkxAttribute
{
    uint8_t pad0[0x8];
    hkReferencedObject* m_value_m_pntr; // +0x8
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
    virtual void blockFree(hkxAttribute*, int);
};

extern int hkMemoryRouter_s_memoryRouter;
void hkStringPtr_dtor(hkxAttribute*);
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

hkxAttribute* hkxAttribute_scalar_deleting_dtor(hkxAttribute* apArg1, int apArg2)
{
    if (apArg1->m_value_m_pntr != 0)
    {
        HkRemoveReference(apArg1->m_value_m_pntr);
    }
    apArg1->m_value_m_pntr = 0;
    hkStringPtr_dtor(apArg1);
    if ((apArg2 & 1) != 0)
    {
        Object2* result2 = TlsGetValue(hkMemoryRouter_s_memoryRouter);
        result2->m58->blockFree(apArg1, 0x10);
    }
    return apArg1;
}
}   // namespace ns_hkxAttribute_scalar_deleting_dtor

// @f4 0x141a695e0
namespace ns_hkxAttributeGroup_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkxAttributeGroup_dtor(void* self);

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
    hkxAttributeGroup_dtor(self);
    if ((flags & 1) && self) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, 0x18);
    }
    return self;
}
}   // namespace ns_hkxAttributeGroup_scalar_deleting_dtor

// @f4 0x141a69630
namespace ns_hkxAttributeHolder_scalar_deleting_dtor {
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);




extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;




extern void hkxAttributeHolder_dtor(hkReferencedObject* self);

void* hkxAttributeHolder_scalar_deleting_dtor(hkReferencedObject* self, unsigned int flags)
{
    hkxAttributeHolder_dtor(self);
    if (flags & 1)
    {
        hkReferencedObject::operator delete(self, 0x20);
    }
    return self;
}
}   // namespace ns_hkxAttributeHolder_scalar_deleting_dtor

// @f4 0x141a69770  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hkxAttributeGroup_clearAndDeallocate {
// src: PC_PDB_2019 0x141a69770
class hkMemoryAllocator
{
public:
	virtual void Unknown00();
	virtual void blockAlloc();
	virtual void blockFree();
	virtual void bufAlloc();
	virtual void Free(void* p, int numBytes);
};



class hkxAttributeGroup
{
public:
	~hkxAttributeGroup();

	char m_pad[24];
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

// src: PC_PDB_2019 0x141a69770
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

template class hkArrayBase<hkxAttributeGroup>;
}   // namespace ns_hkArrayBase_hkxAttributeGroup_clearAndDeallocate

// @f4 0x141a698d0  Havok/common/base/container/array/hkarray.inl:90
namespace ns_hkArrayBase_hkxAttributeGroup_clear {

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
    // src: PC_PDB_2019 0x141a698d0
    void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct hkxAttributeGroup
{
    ~hkxAttributeGroup();

    uint64_t m_name_m_stringAndFlag;
    uint64_t m_attributes_m_data;
    uint64_t unk10;
};


template void hkArrayBase<hkxAttributeGroup>::clear();
}   // namespace ns_hkArrayBase_hkxAttributeGroup_clear

// @f4 0x141a69a00  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_hkxAttributeGroup_hkContainerHeapAllocator_clearAndDeallocate {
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

    // Allocates room for at least numInOut elements and returns how many fit.
    template <class T>
    T* _bufAlloc(int& numInOut)
    {
        int numBytes = numInOut * int(sizeof(T));
        T* p = bufAlloc(numBytes);
        numInOut = numBytes / int(sizeof(T));
        return p;
    }
};

namespace hkTrait
{
template <bool B>
struct TraitBool
{
    enum
    {
        result = B
    };
};
}


struct hkArrayUtil
{
    // Destroys n elements, last first.
    template <class T>
    static __forceinline void destruct(T* ptr, int numElements)
    {
        for (int i = numElements - 1; i >= 0; --i)
            ptr[i].~T();
    }

    // Copy-constructs n plain-data elements from one value.
    template <class T>
    static __forceinline void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
            t[i] = tcopy;
    }

    // Copies n plain-data elements.
    template <class T>
    static __forceinline void copy(T* dst, const T* src, int n)
    {
        for (int i = 0; i < n; ++i)
            dst[i] = src[i];
    }

    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
};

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
    void _pushBack(hkMemoryAllocator& alloc, const T& t);
    void _setSize(hkMemoryAllocator& alloc, int n, const T& fill);

protected:
    hkArrayBase& copyFromArray(hkMemoryAllocator& alloc, const hkArrayBase& a, hkTrait::TraitBool<true>);

public:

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

template <class T>
__forceinline void hkArrayBase<T>::_pushBack(hkMemoryAllocator& alloc, const T& t)
{
    if (m_size == getCapacity())
        hkArrayUtil::_reserveMore(alloc, this, int(sizeof(T)));
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
    m_size++;
}

template <class T>
__forceinline void hkArrayBase<T>::_setSize(hkMemoryAllocator& alloc, int n, const T& fill)
{
    const int cap = getCapacity();
    if (cap < n)
    {
        int cap2 = 2 * cap;
        int newSize = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(alloc, this, newSize, int(sizeof(T)));
    }
    hkArrayUtil::destruct<T>(m_data + n, m_size - n);
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, n - m_size, fill);
    m_size = n;
}

// The container heap allocator's shared instance.
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkContainerHeapAllocator
{
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};

template <class T, class Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    void pushBack(const T& t);
    void clearAndDeallocate();
    T* expandBy(int n);
};

template <class T, class Allocator>
__forceinline void hkArray<T, Allocator>::pushBack(const T& t)
{
    this->_pushBack(Allocator::get(), t);
}

template <class T, class Allocator>
__forceinline void hkArray<T, Allocator>::clearAndDeallocate()
{
    this->_clearAndDeallocate(Allocator::get());
}

template <class T, class Allocator>
__forceinline T* hkArray<T, Allocator>::expandBy(int n)
{
    const int oldSize = this->m_size;
    const int newSize = oldSize + n;
    const int cap = this->getCapacity();
    if (cap < newSize)
    {
        int cap2 = 2 * cap;
        hkArrayUtil::_reserve(Allocator::get(), this, (newSize < cap2) ? cap2 : newSize, int(sizeof(T)));
    }
    this->m_size += n;
    return this->m_data + oldSize;
}

class hkxAttribute;
struct hkxAttributeGroup
{
public:
    ~hkxAttributeGroup();

    void* m_name_m_stringAndFlag;
    hkxAttribute* m_attributes_m_data;
    void* unk10;
};

// src: PC_PDB_2019 0x141a69a00
template <>
void hkArray<hkxAttributeGroup, hkContainerHeapAllocator>::clearAndDeallocate()
{
    this->_clearAndDeallocate(hkContainerHeapAllocator::get());
}
}   // namespace ns_hkArray_hkxAttributeGroup_hkContainerHeapAllocator_clearAndDeallocate

// @f4 0x142ae7f00  Havok/common/scenedata/classes/reflections/hkxMeshReflection.cpp:131
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

extern unsigned char hkxMeshClass_Members[];
extern unsigned char hkxMeshClass[];
extern unsigned char hkReferencedObjectClass_2[];

void hkClass_ctor(void* registry, const char* name, void* typeInfo, int typeSize,
                   void* primary, int primaryFlags, void* secondary, int secondaryFlags,
                   void* tertiary, int tertiaryFlags, void* auxiliary, void* context,
                   int auxiliaryFlags, int contextFlags);

void init_hkxMeshClass()
{
    hkClass_ctor(hkxMeshClass, "hkxMesh", hkReferencedObjectClass_2, 48,
                  0, 0, 0, 0, hkxMeshClass_Members, 2, 0, 0, 0, 1);
}

// @f4 0x142ae7f70  Havok/common/scenedata/classes/reflections/hkxMeshReflection.cpp:173
namespace ns_init_hkxMeshTypeInfo {
// Havok runtime type information for a reflected class (hkTypeInfo layout).
struct hkTypeInfo
{
    const char* m_typeName;
    const char* m_scopedName;      // 0x08
    void (*m_finishLoadedObjectFunction)();   // 0x10
    void (*m_cleanupLoadedObjectFunction)();  // 0x18
    const void* m_vtable;          // 0x20
    size_t m_size;                 // 0x28
};

extern hkTypeInfo hkxMeshTypeInfo;

const void* getVtablehkxMesh();
void finishLoadedObjecthkxMesh();
void cleanupLoadedObjecthkxMesh();

// Static initializer: fills in the type information of hkxMesh.
void init_hkxMeshTypeInfo()
{
    const void* vtable = getVtablehkxMesh();
    hkxMeshTypeInfo.m_typeName = "hkxMesh";
    hkxMeshTypeInfo.m_scopedName = "!hkxMesh";
    hkxMeshTypeInfo.m_finishLoadedObjectFunction = finishLoadedObjecthkxMesh;
    hkxMeshTypeInfo.m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkxMesh;
    hkxMeshTypeInfo.m_vtable = vtable;
    hkxMeshTypeInfo.m_size = 0x30;
}
}   // namespace ns_init_hkxMeshTypeInfo

// @f4 0x142ae7fd0  Havok/common/scenedata/classes/reflections/hkxMeshReflection.cpp:61
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;

extern hkClass hkxMeshUserChannelInfoClass;
extern const hkClass hkxAttributeHolderClass;
extern hkClassMember const hkxMesh_UserChannelInfoClass_Members[];

// Constructs an hkClass in place (Havok reflection: name, parent, size, interfaces, enums, members, defaults,
// attributes, flags, version).
void hkClass_ctor(hkClass* cls, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                   const hkClass* const* implementedInterfaces, int numImplementedInterfaces,
                   const hkClassEnum* declaredEnums, int numDeclaredEnums,
                   const hkClassMember* declaredMembers, int numDeclaredMembers,
                   const void* defaults, const hkCustomAttributes* attributes, uint32_t flags, uint32_t version);

// src: string in the exe ("hkxMeshUserChannelInfo"); named like the bound hkClassInit_ siblings
void hkClassInit_hkxMeshUserChannelInfo()
{
    hkClass_ctor(&hkxMeshUserChannelInfoClass, "hkxMeshUserChannelInfo", &hkxAttributeHolderClass, 0x30, 0, 0,
                  0, 0, hkxMesh_UserChannelInfoClass_Members, 2, 0, 0, 0, 0);
}

// @f4 0x142ae8040  Havok/common/scenedata/classes/reflections/hkxMeshReflection.cpp:103
extern const char* hkxMeshUserChannelInfoTypeInfo;
extern const char* hkxMeshUserChannelInfoTypeInfo_m_scopedName;
extern void* hkxMeshUserChannelInfoTypeInfo_m_finishLoadedObjectFunction;
extern void* hkxMeshUserChannelInfoTypeInfo_m_cleanupLoadedObjectFunction;
extern void* hkxMeshUserChannelInfoTypeInfo_m_vtable;
extern unsigned __int64 hkxMeshUserChannelInfoTypeInfo_m_size;
void* getVtablehkxMeshUserChannelInfo();
void finishLoadedObjecthkxMeshUserChannelInfo(void* apObject);
void cleanupLoadedObjecthkxMeshUserChannelInfo(void* apObject);

void init_hkxMeshUserChannelInfoTypeInfo()
{
	void* pType = getVtablehkxMeshUserChannelInfo();
	hkxMeshUserChannelInfoTypeInfo = "hkxMeshUserChannelInfo";
	hkxMeshUserChannelInfoTypeInfo_m_scopedName = "!hkxMesh::UserChannelInfo";
	hkxMeshUserChannelInfoTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkxMeshUserChannelInfo;
	hkxMeshUserChannelInfoTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkxMeshUserChannelInfo;
	hkxMeshUserChannelInfoTypeInfo_m_vtable = pType;
	hkxMeshUserChannelInfoTypeInfo_m_size = 0x30;
}
