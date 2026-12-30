// Functions of Havok/common/serialize/resourcedatabase/hkResourceHandle in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <time.h>
#include "BSTArray.h"
#include "havok_base.h"
#include <stdint.h>
#include <intrin.h>
#include <cstdint>
#include "shared/GameObject.h"
#include "shared/Handler.h"
#include "shared/Scaleform_ArrayDataBase_GetCapacity_ButtonActionBase_Object.h"
#include "shared/ThreadData.h"
#include "shared/ValueBuffer.h"
#include "shared/hkCachedHashMap.h"
#include "shared/hkObj.h"
#include "shared/hkRefObj.h"
#include "shared/hkStringMapOperations.h"
#include "fields/hkMemoryResourceHandle.h"
#include "fields/hkMemoryResourceContainer.h"
#include "types/hkResourceContainer.h"
#include "types/hkResourceHandle.h"
#include "types/hkResourceMap.h"
#include "types/hkResourceBase.h"

// @f4 0x141ef7940  Havok/common/serialize/resourcedatabase/hkResourceHandle.cpp:224
namespace ns_hkResourceContainer_findAllResourceRecursively {
class hkStringBuf;

// Havok 2014.1 hkResourceHandle.h
class hkResourceBase : public hkReferencedObject
{
public:
	enum Type
	{
		TYPE_RESOURCE,
		TYPE_CONTAINER
	};

	virtual Type getType() const = 0;
	virtual const char* getName(hkStringBuf& buffer) const = 0;
};

// Havok 2014.1 hkResourceHandle.h
class hkResourceContainer : public hkResourceBase
{
public:
	virtual Type getType() const { return TYPE_RESOURCE; }
	virtual hkResourceHandle* createResource(const char* name, void* object, const hkClass* klass) = 0;
	virtual void destroyResource(hkResourceHandle* handle) = 0;
	virtual int getNumResources() = 0;
	virtual hkResourceHandle* findResourceByName(const char* resourceName, const hkClass* klass = nullptr, const hkResourceHandle* prevObject = nullptr) const = 0;

	void findAllResourceRecursively(hkArray<hkResourceHandle*>& resourcesOut);

	virtual hkResourceContainer* getParent() = 0;
	virtual hkResourceContainer* createContainer(const char* path) = 0;
	virtual void destroyContainer(hkResourceContainer* container) = 0;
	virtual int getNumContainers() = 0;
	virtual hkResourceContainer* findContainerByName(const char* containerName, const hkResourceContainer* prevContainer = nullptr) const = 0;
};

// src: PC_PDB_2019 0x141ef7940
void hkResourceContainer::findAllResourceRecursively(hkArray<hkResourceHandle*>& resourcesOut)
{
	for (hkResourceContainer* container = findContainerByName(nullptr); container; container = findContainerByName(nullptr, container))
	{
		container->findAllResourceRecursively(resourcesOut);
	}

	for (hkResourceHandle* handle = findResourceByName(nullptr); handle; handle = findResourceByName(nullptr, nullptr, handle))
	{
		resourcesOut.pushBack(handle);
	}
}
}   // namespace ns_hkResourceContainer_findAllResourceRecursively

// @f4 0x141ef7a10  Havok/common/serialize/resourcedatabase/hkResourceHandle.cpp:237
namespace ns_hkResourceContainer_findAllContainersRecursively {
class hkStringBuf;

// Havok 2014.1 hkResourceHandle.h
class hkResourceBase : public hkReferencedObject
{
public:
	enum Type
	{
		TYPE_RESOURCE,
		TYPE_CONTAINER
	};

	virtual Type getType() const = 0;
	virtual const char* getName(hkStringBuf& buffer) const = 0;
};

// Havok 2014.1 hkResourceHandle.h
class hkResourceContainer : public hkResourceBase
{
public:
	virtual Type getType() const { return TYPE_RESOURCE; }
	virtual hkResourceHandle* createResource(const char* name, void* object, const hkClass* klass) = 0;
	virtual void destroyResource(hkResourceHandle* handle) = 0;
	virtual int getNumResources() = 0;
	virtual hkResourceHandle* findResourceByName(const char* resourceName, const hkClass* klass = nullptr, const hkResourceHandle* prevObject = nullptr) const = 0;

	void findAllContainersRecursively(hkArray<hkResourceContainer*>& resourcesOut);

	virtual hkResourceContainer* getParent() = 0;
	virtual hkResourceContainer* createContainer(const char* path) = 0;
	virtual void destroyContainer(hkResourceContainer* container) = 0;
	virtual int getNumContainers() = 0;
	virtual hkResourceContainer* findContainerByName(const char* containerName, const hkResourceContainer* prevContainer = nullptr) const = 0;
};

// src: PC_PDB_2019 0x141ef7a10
void hkResourceContainer::findAllContainersRecursively(hkArray<hkResourceContainer*>& resourcesOut)
{
	resourcesOut.pushBack(this);

	for (hkResourceContainer* container = findContainerByName(nullptr); container; container = findContainerByName(nullptr, container))
	{
		container->findAllContainersRecursively(resourcesOut);
	}
}
}   // namespace ns_hkResourceContainer_findAllContainersRecursively

// @f4 0x141ef7ab0  Havok/common/serialize/resourcedatabase/hkResourceHandle.cpp:209
namespace ns_hkResourceContainer_getPath {
struct Object
{
    uint8_t unk00[0x80];
};

struct Request
{
    Object* buffer;
    uint32_t count;
    uint32_t flags;
    Object data;
};

struct hkResourceContainer
{
    virtual void unk00();
    virtual void unk08();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual void getType();
    virtual void* getName(Request* request);
    virtual void createResource();
    virtual void destroyResource();
    virtual void getNumResources();
    virtual void findResourceByName();
    virtual hkResourceContainer* getParent();
    void getPath(void* target);
};

struct VTable
{
    void* pTraits;
    void* VTMethods_Data_Data;
    void* VTMethods_Data_Size;
    void* VTMethods_Data_Policy_Capacity;
    void (*getType)(void* self, Object* buffer, uint32_t flags);
};

struct Dispatch
{
    VTable* vtable;
};

extern uint8_t str_empty_39;
extern Dispatch hkContainerTempAllocator_s_alloc;

void hkStringBuf_operator_add_assign(void* target, void* value);

void hkResourceContainer::getPath(void* pathOut)
{
    hkResourceContainer* child = getParent();
    if (child != 0)
        child->getPath(pathOut);

    Request request;
    request.buffer = &request.data;
    request.flags = 0x80000080;
    request.count = 1;
    request.data.unk00[0] = 0;

    void* result = getName(&request);

    hkStringBuf_operator_add_assign(pathOut, &str_empty_39);
    hkStringBuf_operator_add_assign(pathOut, result);

    uint32_t flags = request.flags;
    request.count = 0;
    if ((int32_t)flags >= 0)
    {
        VTable* vtable = hkContainerTempAllocator_s_alloc.vtable;
        vtable->getType(&hkContainerTempAllocator_s_alloc, request.buffer, flags & 0x3fffffff);
    }
}
}   // namespace ns_hkResourceContainer_getPath

// @f4 0x141ef7b70  Havok/common/serialize/resourcedatabase/hkResourceHandle.cpp:198
namespace ns_hkResourceContainer_tryToResolveLinks {
class hkResourceContainer;
class hkMemoryAllocator {
public:
    virtual void unk00();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void bufFree(void* block, uint32_t size);
};

struct hkResourceHandle {
    virtual void unk00();
    virtual void unk08();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual void getType();
    virtual void getName();
    virtual void setName();
    virtual void getObject();
    virtual void getClass();
    virtual void setObject();
    virtual void addExternalLink();
    virtual void removeExternalLink();
    virtual void getExternalLinks();
    virtual void clearExternalLinks();
    virtual void tryToResolveLinks(void* arg);
};

struct Object {
    hkResourceHandle** data;
    uint32_t size;
    uint32_t capacity;
};

extern uint8_t hkContainerHeapAllocator_s_alloc;

void hkResourceContainer_findAllResourceRecursively(void* source, Object* array);

void hkResourceContainer_tryToResolveLinks(hkResourceContainer* source, void* map)
{
    Object handles;
    handles.data = 0;
    handles.size = 0;
    handles.capacity = 0x80000000;

    hkResourceContainer_findAllResourceRecursively(source, &handles);

    for (int index = 0; index < (int)handles.size; ++index) {
        hkResourceHandle* element = handles.data[index];
        element->tryToResolveLinks(map);
    }

    uint32_t capacity = handles.capacity;
    handles.size = 0;
    if ((int)capacity >= 0) {
        hkMemoryAllocator* allocator = reinterpret_cast<hkMemoryAllocator*>(reinterpret_cast<uint8_t*>(&hkContainerHeapAllocator_s_alloc));
        allocator->bufFree(handles.data, (capacity & 0x3fffffff) * 8);
    }
}
}   // namespace ns_hkResourceContainer_tryToResolveLinks

// @f4 0x141ef7c30  Havok/common/serialize/resourcedatabase/hkResourceHandle.cpp:15
extern uint8_t hkMemoryResourceHandle_vftable[];
extern void hkStringPtr_ctor(uint64_t);

uint64_t * hkMemoryResourceHandle_ctor_hkResourceHandle(uint64_t *self)
{
  *(uint32_t *)(self + 1) = 0xffff0001;
  *self = reinterpret_cast<uint64_t>(hkMemoryResourceHandle_vftable);
  self[2] = 0;
  hkStringPtr_ctor((uint64_t)(self + 3));
  self[4] = 0;
  *(uint32_t *)(self + 5) = 0;
  *(uint32_t *)&((fields::hkMemoryResourceHandle *)self)->m_references_m_capacityAndFlags = 0x80000000;
  return self;
}

// @f4 0x141ef7da0  Havok/common/serialize/resourcedatabase/hkResourceHandle.cpp:37
namespace ns_hkMemoryResourceHandle_getName {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

class hkStringBuf;

class hkMemoryResourceHandle
{
public:
    uint8_t unknown008[0x10];
    uint64_t m_name_m_stringAndFlag;
    virtual char const* getName(hkStringBuf& string) const;
};

char const* hkMemoryResourceHandle_getName(hkMemoryResourceHandle const* object, hkStringBuf& buffer)
{
    uint64_t name = object->m_name_m_stringAndFlag & 0xfffffffffffffffeull;
    if (name != 0)
        return (char const*)name;
    return "null";
}
}   // namespace ns_hkMemoryResourceHandle_getName

// @f4 0x141ef7dc0  Havok/common/serialize/resourcedatabase/hkResourceHandle.cpp:47
namespace ns_hkMemoryResourceHandle_setName {
struct hkMemoryResourceHandle;

struct hkMemoryResourceHandle
{
    uint8_t pad0[0x18];
    unsigned char m18; // +0x18
};

void hkStringPtr_operator_assign_char(void*);

void hkMemoryResourceHandle_setName(hkMemoryResourceHandle* apArg1)
{
    hkStringPtr_operator_assign_char(&apArg1->m18);
}
}   // namespace ns_hkMemoryResourceHandle_setName

// @f4 0x141ef7dd0  Havok/common/serialize/resourcedatabase/hkResourceHandle.cpp:53
uint64_t hkMemoryResourceHandle_getObject(Scaleform_ArrayDataBase_GetCapacity_ButtonActionBase_Object *object)
{
    return object->unk10;
}

// @f4 0x141ef7de0  Havok/common/serialize/resourcedatabase/hkResourceHandle.cpp:59
namespace ns_hkMemoryResourceHandle_getClass {
struct hkMemoryResourceHandle;

struct hkMemoryResourceHandle
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

void hkRefVariant_getClass(void*);

void hkMemoryResourceHandle_getClass(hkMemoryResourceHandle* apArg1)
{
    hkRefVariant_getClass(&apArg1->m10);
}
}   // namespace ns_hkMemoryResourceHandle_getClass

// @f4 0x141ef7df0  Havok/common/serialize/resourcedatabase/hkResourceHandle.cpp:65
namespace ns_hkMemoryResourceHandle_setObject {
struct hkMemoryResourceHandle;

struct hkMemoryResourceHandle
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

void hkRefVariant_set(void*);

void hkMemoryResourceHandle_setObject(hkMemoryResourceHandle* apArg1)
{
    hkRefVariant_set(&apArg1->m10);
}
}   // namespace ns_hkMemoryResourceHandle_setObject

// @f4 0x141ef7e00  Havok/common/serialize/resourcedatabase/hkResourceHandle.cpp:71
namespace ns_hkMemoryResourceHandle_addExternalLink {
struct PairEntryArray;

struct ExternalLink
{
    uint64_t m_memberName;
    uint64_t m_externalId;
};

struct PairArray
{
    ExternalLink* data;
    int32_t size;
    uint32_t capacityBits;
};

struct hkMemoryResourceHandle
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t m_variant;
    uint64_t m_name;
    PairArray m_references;
};

extern uint8_t hkContainerHeapAllocator_s_alloc;
void hkArrayUtil_reserveMore(void*,PairEntryArray*,uint32_t);
void hkStringPtr_ctor(void* dst);
void hkStringPtr_operator_assign_char(void*,const char*);

void hkMemoryResourceHandle_addExternalLink(hkMemoryResourceHandle* owner, const void* memberName, const void* externalId)
{
    PairArray* array = &owner->m_references;

    if (array->size == (int32_t)(array->capacityBits & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, (PairEntryArray*)array, 0x10);

    ExternalLink* slot = array->data + array->size;
    if (slot != 0)
    {
        hkStringPtr_ctor(&slot->m_memberName);
        hkStringPtr_ctor(&slot->m_externalId);
    }

    ExternalLink* entry = array->data + array->size;
    array->size++;
    hkStringPtr_operator_assign_char(&entry->m_memberName, (const char*)memberName);
    hkStringPtr_operator_assign_char(&entry->m_externalId, (const char*)externalId);
}
}   // namespace ns_hkMemoryResourceHandle_addExternalLink

// @f4 0x141ef82b0  Havok/common/serialize/resourcedatabase/hkResourceHandle.cpp:248
extern uint8_t hkMemoryResourceContainer_vftable[];
extern void hkStringPtr_ctor_char(uint64_t);

uint64_t * hkMemoryResourceContainer_ctor_char(uint64_t *self)
{
  *(uint32_t *)(self + 1) = 0xffff0001;
  *self = reinterpret_cast<uint64_t>(hkMemoryResourceContainer_vftable);
  hkStringPtr_ctor_char((uint64_t)(self + 2));
  self[3] = 0;
  self[4] = 0;
  *(uint32_t *)(self + 5) = 0;
  *(uint32_t *)&((fields::hkMemoryResourceContainer *)self)->m_resourceHandles_m_capacityAndFlags = 0x80000000;
  self[6] = 0;
  *(uint32_t *)(self + 7) = 0;
  *(uint32_t *)&((fields::hkMemoryResourceContainer *)self)->m_children_m_capacityAndFlags = 0x80000000;
  return self;
}

// @f4 0x141ef84f0  Havok/common/serialize/resourcedatabase/hkResourceHandle.cpp:336
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

uint64_t hkMemoryResourceContainer_getName(UnkObject* obj)
{
    return obj->unk10 & ~(uint64_t)1;
}

// @f4 0x141ef88c0  Havok/common/serialize/resourcedatabase/hkResourceHandle.cpp:326
namespace ns_hkMemoryResourceContainer_destroyResource {



class hkMemoryResourceHandle : public hkResourceHandle
{
};


class hkMemoryResourceContainer : public hkResourceContainer
{
	public:

		void destroyResource(hkResourceHandle* resourceHandle);

	protected:

		hkStringPtr m_name;
		hkMemoryResourceContainer* m_parent;
		hkArray< hkRefPtr<hkMemoryResourceHandle> > m_resourceHandles;
		hkArray< hkRefPtr<hkMemoryResourceContainer> > m_children;
};

// src: PC_PDB_2019 0x141ef88c0
void hkMemoryResourceContainer::destroyResource(hkResourceHandle* resourceHandle)
{
	int index = m_resourceHandles.indexOf( static_cast<hkMemoryResourceHandle*>(resourceHandle) );
	if ( index > -1 )
	{
		m_resourceHandles.removeAtAndCopy(index);
	}
}
}   // namespace ns_hkMemoryResourceContainer_destroyResource

// @f4 0x141ef8b90  Havok/common/serialize/resourcedatabase/hkResourceHandle.cpp:359

class hkMemoryResourceContainer : public hkResourceContainer
{
public:
    virtual void destroyContainer(hkResourceContainer* container2);

    void* m_name;
    hkMemoryResourceContainer* m_parent;
    hkArray<hkRefPtr<hkReferencedObject>, hkContainerHeapAllocator> m_resourceHandles;
    hkArray<hkRefPtr<hkMemoryResourceContainer>, hkContainerHeapAllocator> m_children;
};

void hkMemoryResourceContainer::destroyContainer(hkResourceContainer* container2)
{
    int idx = m_children.indexOf(static_cast<hkMemoryResourceContainer*>(container2));
    if (idx > -1)
    {
        m_children.removeAt(idx);
    }
}

// @f4 0x141ef8cc0  Havok/common/serialize/resourcedatabase/hkResourceHandle.cpp:369
namespace ns_hkMemoryResourceContainer_getNumContainers {
// src: PC_PDB_2019 0x141ef8cc0
class hkMemoryResourceContainer {
public:
    virtual int getNumContainers();
};

int hkMemoryResourceContainer::getNumContainers()
{
    return *reinterpret_cast<const int*>(reinterpret_cast<const char*>(this) + 0x38);
}
}   // namespace ns_hkMemoryResourceContainer_getNumContainers

// @f4 0x141ef9010  Havok/common/serialize/resourcedatabase/hkResourceHandle.cpp:374
namespace ns_hkMemoryResourceContainer_findContainerByName {
// src: PC_PDB_2019 0x141ef9010
namespace hkString { int strCmp(const char* string1, const char* string2); }


class hkResourceContainer
{
public:
    virtual ~hkResourceContainer();
    unsigned int m_memSizeAndRefCount;
};

class hkMemoryResourceContainer : public hkResourceContainer
{
public:
    virtual hkResourceContainer* findContainerByName(const char* containerName, const hkResourceContainer* prevContainer) const;
    hkStringPtr m_name;                          // +0x10
    char pad18[0x18];
    hkRefPtr<hkMemoryResourceContainer>* m_childrenData;  // +0x30
    int m_childrenSize;                          // +0x38
};

hkResourceContainer* hkMemoryResourceContainer::findContainerByName(const char* containerName, const hkResourceContainer* prevContainer) const
{
    int i = 0;
    while (prevContainer && i < m_childrenSize && m_childrenData[i++] != prevContainer)
    {
    }
    for (; i < m_childrenSize; i++)
    {
        hkMemoryResourceContainer* container = m_childrenData[i].val();
        if (!containerName || hkString::strCmp(containerName, container->m_name.cString()) == 0)
            return container;
    }
    return 0;
}
}   // namespace ns_hkMemoryResourceContainer_findContainerByName

// @f4 0x141ef9230  Havok/common/serialize/resourcedatabase/hkResourceHandle.cpp:445
namespace ns_hkContainerResourceMap_findObjectByName {
struct hkResourceHandle
{
    virtual ~hkResourceHandle();
    virtual void unk08();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual void getType();
    virtual void getName();
    virtual void setName();
    virtual void* getObject();
    virtual void* getClass();
};

struct hkContainerResourceMap
{
    uint64_t unk00;
};

extern "C" hkResourceHandle* hkCachedHashMap_getWithDefault_hkContainerHeapAllocator(hkContainerResourceMap* source, void* arg, uint32_t flags);

void* hkContainerResourceMap_findObjectByName(hkContainerResourceMap* source, void* objectName, void** klassOut)
{
    if (klassOut)
        *klassOut = 0;

    hkResourceHandle* result = hkCachedHashMap_getWithDefault_hkContainerHeapAllocator(source + 1, objectName, 0);
    if (!result)
        return 0;

    if (klassOut)
        *klassOut = result->getClass();

    return result->getObject();
}
}   // namespace ns_hkContainerResourceMap_findObjectByName

// @f4 0x141ef9290  Havok/common/base/container/array/hkArrayUtil.inl:15
extern void hkStringPtr_ctor(uint64_t);

void hkArrayUtil_construct_hkMemoryResourceHandle_ExternalLink(int64_t t,uint32_t n)
{
  uint64_t value1;

  if (0 < (int)n) {
    value1 = (uint64_t)n;
    do {
      if (t != 0) {
        hkStringPtr_ctor((uint64_t)(t));
        hkStringPtr_ctor((uint64_t)(t + 8));
      }
      t = t + 0x10;
      value1 = value1 - 1;
    } while (value1 != 0);
  }
  return;
}

// @f4 0x141ef9470  Havok/common/base/container/array/hkArrayUtil.inl:66
namespace ns_hkArrayUtil_destruct_hkRefPtr_hkMemoryResourceContainer {
// hkArrayUtil_destruct_hkRefPtr_hkMemoryResourceContainer: destroys a run of reference-counted object pointers from the last to the first, releasing each
// reference (the out-of-line copy of the SDK's hkArrayUtil::destruct for hkRefPtr elements).
// Written after the Havok 2014.1.0 SDK headers (hkArrayUtil, hkRefPtr, hkReferencedObject, hkBaseObject), whose
// HK_FORCE_INLINE is __forceinline on this compiler; private stand-ins of those classes until include/ has them.


// src: Havok 2014.1.0 SDK, Common/Base/Object/hkReferencedObject.h and .inl
class hkClass;


// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArrayUtil.h and .inl (the class-type overload)
struct hkArrayUtil
{
    template <class T>
    static void hkArrayUtil_destruct_hkRefPtr_hkMemoryResourceContainer(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
            t[i].~T();
    }
};

template void hkArrayUtil::hkArrayUtil_destruct_hkRefPtr_hkMemoryResourceContainer<hkRefPtr<hkReferencedObject> >(hkRefPtr<hkReferencedObject>* t, int n);
}   // namespace ns_hkArrayUtil_destruct_hkRefPtr_hkMemoryResourceContainer

// @f4 0x141ef94f0  Havok/common/base/container/array/hkArrayUtil.inl:66
namespace ns_hkArrayUtil_destruct_hkRefPtr_hkMemoryResourceHandle {
// hkArrayUtil_destruct_hkRefPtr_hkMemoryResourceHandle: destroys a run of reference-counted object pointers from the last to the first, releasing each
// reference (the out-of-line copy of the SDK's hkArrayUtil::destruct for hkRefPtr elements).
// Written after the Havok 2014.1.0 SDK headers (hkArrayUtil, hkRefPtr, hkReferencedObject, hkBaseObject), whose
// HK_FORCE_INLINE is __forceinline on this compiler; private stand-ins of those classes until include/ has them.


// src: Havok 2014.1.0 SDK, Common/Base/Object/hkReferencedObject.h and .inl
class hkClass;


// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArrayUtil.h and .inl (the class-type overload)
struct hkArrayUtil
{
    template <class T>
    static void hkArrayUtil_destruct_hkRefPtr_hkMemoryResourceHandle(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
            t[i].~T();
    }
};

template void hkArrayUtil::hkArrayUtil_destruct_hkRefPtr_hkMemoryResourceHandle<hkRefPtr<hkReferencedObject> >(hkRefPtr<hkReferencedObject>* t, int n);
}   // namespace ns_hkArrayUtil_destruct_hkRefPtr_hkMemoryResourceHandle

// @f4 0x141ef9850  Havok/common/base/container/stringmap/hkstringmap.h:48
// src: PC_PDB_2019 0x141ef9850



template<class T, class Alloc>
class hkStringMap : public hkCachedHashMap<hkStringMapOperations, Alloc>
{
public:
    hkStringMap();
};

template<class T, class Alloc>
hkStringMap<T, Alloc>::hkStringMap()
    : hkCachedHashMap<hkStringMapOperations, Alloc>(hkStringMapOperations())
{
}

template class hkStringMap<hkResourceHandle *, hkContainerHeapAllocator>;

// @f4 0x141ef9870  Havok/common/serialize/resourcedatabase/hkResourceHandle.h:262
namespace ns_hkMemoryResourceHandle_ExternalLink_ctor_hkResourceHandle {
struct ExternalLink;

struct ExternalLink
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void hkStringPtr_ctor(void*);

void* hkMemoryResourceHandle_ExternalLink_ctor(ExternalLink* apArg1)
{
    hkStringPtr_ctor(apArg1);
    hkStringPtr_ctor(&apArg1->m8);
    return apArg1;
}
}   // namespace ns_hkMemoryResourceHandle_ExternalLink_ctor_hkResourceHandle

// @f4 0x141ef9950  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hkResourceHandle_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x140060630 (twin 0x141ef9950)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void blockFree() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f;
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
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
}   // namespace ns_hkArray_hkResourceHandle_hkContainerHeapAllocator_dtor

// @f4 0x141ef9a40  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hkResourceHandle_Link_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x140060630 (twin 0x141ef9a40)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void blockFree() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[4];
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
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
}   // namespace ns_hkArray_hkResourceHandle_Link_hkContainerHeapAllocator_dtor

// @f4 0x141ef9aa0  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hkRefPtr_hkMemoryResourceContainer_hkContainerHeapAllocator_dtor {
// Havok array of reference-counted pointers: releases every element, newest first, then frees the
// buffer unless the array does not own it.

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

// The container heap allocator's shared instance.
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkContainerHeapAllocator
{
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};


template <class T>
class hkRefPtr
{
public:
    ~hkRefPtr()
    {
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = 0;
    }

    T* m_pntr;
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

template <class T, class Allocator>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3fffffff,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    ~hkArray();

    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    void clearAndDeallocate();

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class T, class Allocator>
__forceinline void hkArray<T, Allocator>::clearAndDeallocate()
{
    clear();
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        Allocator::get().bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(T));
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}

class hkMemoryResourceContainer : public hkReferencedObject
{
};

// src: PC_PDB_2019 0x141ef9aa0
template <>
hkArray<hkRefPtr<hkMemoryResourceContainer>, hkContainerHeapAllocator>::~hkArray()
{
    clearAndDeallocate();
}
}   // namespace ns_hkArray_hkRefPtr_hkMemoryResourceContainer_hkContainerHeapAllocator_dtor

// @f4 0x141ef9b70  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hkRefPtr_hkMemoryResourceHandle_hkContainerHeapAllocator_dtor {
// Havok array of reference-counted pointers: releases every element, newest first, then frees the
// buffer unless the array does not own it.

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

// The container heap allocator's shared instance.
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkContainerHeapAllocator
{
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};


template <class T>
class hkRefPtr
{
public:
    ~hkRefPtr()
    {
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = 0;
    }

    T* m_pntr;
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

template <class T, class Allocator>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3fffffff,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    ~hkArray();

    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    void clearAndDeallocate();

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class T, class Allocator>
__forceinline void hkArray<T, Allocator>::clearAndDeallocate()
{
    clear();
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        Allocator::get().bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(T));
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}

class hkMemoryResourceHandle : public hkReferencedObject
{
};

// src: PC_PDB_2019 0x141ef9b70
template <>
hkArray<hkRefPtr<hkMemoryResourceHandle>, hkContainerHeapAllocator>::~hkArray()
{
    clearAndDeallocate();
}
}   // namespace ns_hkArray_hkRefPtr_hkMemoryResourceHandle_hkContainerHeapAllocator_dtor

// @f4 0x141ef9c90  Havok/common/base/types/hkrefptr.inl:61
namespace ns_hkRefPtr_hkMemoryResourceContainer_dtor {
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
}   // namespace ns_hkRefPtr_hkMemoryResourceContainer_dtor

// @f4 0x141ef9cf0  Havok/common/base/types/hkrefptr.inl:61
namespace ns_hkRefPtr_hkMemoryResourceHandle_dtor {

class hkMemoryResourceHandle : public hkReferencedObject
{
};

template <class T> class hkRefPtr
{
public:
	~hkRefPtr();
	T* m_pntr;
};

// src: PC_PDB_2019 0x141ef9cf0
template <>
hkRefPtr<hkMemoryResourceHandle>::~hkRefPtr()
{
	if (m_pntr)
		m_pntr->removeReference();
	m_pntr = 0;
}
}   // namespace ns_hkRefPtr_hkMemoryResourceHandle_dtor

// @f4 0x141ef9d60
extern uint8_t hkResourceMap_vftable[];
extern void hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_dtor(uint64_t);

void hkContainerResourceMap_dtor(uint64_t *self)
{
  hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_dtor((uint64_t)(self + 1));
  *self = reinterpret_cast<uint64_t>(hkResourceMap_vftable);
  return;
}

// @f4 0x141ef9dd0  Havok/common/serialize/resourcedatabase/hkResourceHandle.h:318
namespace ns_hkMemoryResourceContainer_operator_new {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread data

class hkMemoryAllocator
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    hkMemoryAllocator* handler;
};

void hkMemoryResourceContainer_operator_new(unsigned long long nbytes)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(nbytes));
}
}   // namespace ns_hkMemoryResourceContainer_operator_new

// @f4 0x141ef9e00  Havok/common/serialize/resourcedatabase/hkResourceHandle.h:243
namespace ns_hkMemoryResourceHandle_operator_new {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread data

class hkMemoryAllocator
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    hkMemoryAllocator* handler;
};

void hkMemoryResourceHandle_operator_new(unsigned long long nbytes)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(nbytes));
}
}   // namespace ns_hkMemoryResourceHandle_operator_new

// @f4 0x141ef9e50  Havok/common/serialize/resourcedatabase/hkResourceHandle.h:364
namespace ns_hkContainerResourceMap_operator_delete {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hkContainerResourceMap_operator_delete(int64_t p)
{
  int64_t value1;

  if (p != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(p), (uint64_t)(0x20));
  }
  return;
}
}   // namespace ns_hkContainerResourceMap_operator_delete

// @f4 0x141ef9e90  Havok/common/serialize/resourcedatabase/hkResourceHandle.h:318
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkMemoryResourceContainer_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}

// @f4 0x141ef9ee0  Havok/common/serialize/resourcedatabase/hkResourceHandle.h:243
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkMemoryResourceHandle_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}

// @f4 0x141ef9f30  Havok/common/serialize/resourcedatabase/hkResourceHandle.h:39
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkResourceBase_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}

// @f4 0x141ef9f80  Havok/common/serialize/resourcedatabase/hkResourceHandle.h:132
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkResourceContainer_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}

// @f4 0x141ef9fd0  Havok/common/serialize/resourcedatabase/hkResourceHandle.h:68
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkResourceHandle_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}

// @f4 0x141efa020  Havok/common/serialize/resourcedatabase/hkResourceHandle.h:218
namespace ns_hkResourceMap_operator_delete {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hkResourceMap_operator_delete(int64_t p)
{
  int64_t value1;

  if (p != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(p), (uint64_t)(8));
  }
  return;
}
}   // namespace ns_hkResourceMap_operator_delete

// @f4 0x141efa0f0
namespace ns_hkRefPtr_hkMemoryResourceContainer_scalar_deleting_dtor {
// src: PC_PDB_2019 0x141efa0f0

struct hkRefPtr {
    hkRefObj* m_pntr;
};

hkRefPtr* target(hkRefPtr* self) {
    if (self->m_pntr) {
        self->m_pntr->removeReference();
    }
    self->m_pntr = nullptr;
    return self;
}
}   // namespace ns_hkRefPtr_hkMemoryResourceContainer_scalar_deleting_dtor

// @f4 0x141efa160
namespace ns_hkRefPtr_hkMemoryResourceHandle_scalar_deleting_dtor {
// src: PC_PDB_2019 0x141efa160

struct hkRefPtr {
    hkRefObj* m_pntr;
};

hkRefPtr* target(hkRefPtr* self) {
    if (self->m_pntr) {
        self->m_pntr->removeReference();
    }
    self->m_pntr = nullptr;
    return self;
}
}   // namespace ns_hkRefPtr_hkMemoryResourceHandle_scalar_deleting_dtor

// @f4 0x141efa1d0
namespace ns_hkContainerResourceMap_scalar_deleting_dtor {
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern void* hkResourceMap_vftable;
extern void* (__stdcall *imp_TlsGetValue)(uint32_t index);

void hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_dtor(void* allocator);

struct ThreadContext
{
    uint64_t m_data;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    void* handler;
};

struct HandlerVtable
{
    void* unk00;
    void* unk08;
    void (*unk10)(void* context, void* resource, uint32_t size);
};

struct hkContainerResourceMap
{
    void* vtable;
    void* m_resources_m_map_m_elem;
};

void* hkContainerResourceMap_scalar_deleting_dtor(hkContainerResourceMap* resourceMap, uint32_t flags)
{
    hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_dtor(&resourceMap->m_resources_m_map_m_elem);
    resourceMap->vtable = &hkResourceMap_vftable;

    if (flags & 1) {
        void* tls = imp_TlsGetValue(hkMemoryRouter_s_memoryRouter);
        ThreadContext* context = (ThreadContext*)tls;
        void* handler = context->handler;
        HandlerVtable* handlerVtable = *(HandlerVtable**)handler;
        handlerVtable->unk10(handler, resourceMap, 0x20);
    }

    return resourceMap;
}
}   // namespace ns_hkContainerResourceMap_scalar_deleting_dtor

// @f4 0x141efa230
namespace ns_hkMemoryResourceContainer_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkMemoryResourceContainer_dtor(void* self);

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
    hkMemoryResourceContainer_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x40 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkMemoryResourceContainer_scalar_deleting_dtor

// @f4 0x141efa290
namespace ns_hkMemoryResourceHandle_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkMemoryResourceHandle_dtor(void* self);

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
    hkMemoryResourceHandle_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x30 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkMemoryResourceHandle_scalar_deleting_dtor

// @f4 0x141efa2f0
namespace ns_hkResourceBase_scalar_deleting_dtor {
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
}   // namespace ns_hkResourceBase_scalar_deleting_dtor

// @f4 0x141efa350
namespace ns_hkResourceContainer_scalar_deleting_dtor {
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
}   // namespace ns_hkResourceContainer_scalar_deleting_dtor

// @f4 0x141efa3b0
namespace ns_hkResourceHandle_scalar_deleting_dtor {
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
}   // namespace ns_hkResourceHandle_scalar_deleting_dtor

// @f4 0x141efa410
namespace ns_hkResourceMap_scalar_deleting_dtor {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint8_t hkResourceMap_vftable[];
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

uint64_t * hkResourceMap_scalar_deleting_dtor(uint64_t *argument1,uint64_t argument2)
{
  int64_t value1;

  *argument1 = reinterpret_cast<uint64_t>(hkResourceMap_vftable);
  if ((argument2 & 1) != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(8));
  }
  return argument1;
}
}   // namespace ns_hkResourceMap_scalar_deleting_dtor

// @f4 0x141efa450  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hkResourceHandle_clearAndDeallocate {
// addr: 0x141505ed0
// src: reasoned name

class hkMemoryAllocator {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

void hkArrayBase_hkResourceHandle_clearAndDeallocate(ValueBuffer* buffer, hkMemoryAllocator* alloc)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 8;
        alloc->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace ns_hkArrayBase_hkResourceHandle_clearAndDeallocate

// @f4 0x141efa540  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hkResourceHandle_Link_clearAndDeallocate {
// src: PC_PDB_2019 0x14005f6c0 (twin 0x141efa540)


struct Elem {
    uint64_t f[4];
};

template <typename T>
struct hkArrayBase {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator& alloc) {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            alloc.bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArrayBase<Elem>;
}   // namespace ns_hkArrayBase_hkResourceHandle_Link_clearAndDeallocate

// @f4 0x141efa5a0  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hkRefPtr_hkMemoryResourceContainer_clearAndDeallocate {
struct hkReferencedObject {
    virtual void dtor() = 0;
    virtual void f08() = 0;
    virtual void getClassType() = 0;
    virtual void deleteThis() const = 0;
    union {
        long m_refCountAndSize;
        struct {
            unsigned short m_referenceCount;
            unsigned short m_memSizeAndFlags;
        };
    };
};

struct hkRefPtr {
    const hkReferencedObject* m_pntr;
    ~hkRefPtr() {
        const hkReferencedObject* p = m_pntr;
        if (p && p->m_memSizeAndFlags != 0) {
            long oldVal;
            long nextVal;
            do {
                oldVal = p->m_refCountAndSize;
                nextVal = oldVal ^ (((oldVal - 1) ^ oldVal) & 0xFFFF);
            } while (_InterlockedCompareExchange((long*)&p->m_refCountAndSize, nextVal, oldVal) != oldVal);
            if ((short)nextVal == 0) {
                p->deleteThis();
            }
        }
        m_pntr = 0;
    }
};

struct hkMemoryAllocator {
    virtual void f00() = 0;
    virtual void blockAlloc() = 0;
    virtual void blockFree() = 0;
    virtual void bufAlloc() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct hkArrayBase {
    hkRefPtr* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator& alloc);
};

// src: PC_PDB_2019 0x141efa5a0
void hkArrayBase::_clearAndDeallocate(hkMemoryAllocator& alloc) {
    hkRefPtr* p = m_data;
    for (int i = m_size - 1; i >= 0; --i) {
        p[i].~hkRefPtr();
    }
    m_size = 0;
    if (m_capacityAndFlags >= 0) {
        alloc.bufFree(m_data, (m_capacityAndFlags & 0x3fffffff) * (int)sizeof(hkRefPtr));
    }
    m_data = 0;
    m_capacityAndFlags = (int)0x80000000;
}
}   // namespace ns_hkArrayBase_hkRefPtr_hkMemoryResourceContainer_clearAndDeallocate

// @f4 0x141efa670  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hkRefPtr_hkMemoryResourceHandle_clearAndDeallocate {
struct hkReferencedObject {
    virtual void dtor() = 0;
    virtual void f08() = 0;
    virtual void getClassType() = 0;
    virtual void deleteThis() const = 0;
    union {
        long m_refCountAndSize;
        struct {
            unsigned short m_referenceCount;
            unsigned short m_memSizeAndFlags;
        };
    };
};

struct hkRefPtr {
    const hkReferencedObject* m_pntr;
    ~hkRefPtr() {
        const hkReferencedObject* p = m_pntr;
        if (p && p->m_memSizeAndFlags != 0) {
            long oldVal;
            long nextVal;
            do {
                oldVal = p->m_refCountAndSize;
                nextVal = oldVal ^ (((oldVal - 1) ^ oldVal) & 0xFFFF);
            } while (_InterlockedCompareExchange((long*)&p->m_refCountAndSize, nextVal, oldVal) != oldVal);
            if ((short)nextVal == 0) {
                p->deleteThis();
            }
        }
        m_pntr = 0;
    }
};

struct hkMemoryAllocator {
    virtual void f00() = 0;
    virtual void blockAlloc() = 0;
    virtual void blockFree() = 0;
    virtual void bufAlloc() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct hkArrayBase {
    hkRefPtr* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator& alloc);
};

// src: PC_PDB_2019 0x141efa670
void hkArrayBase::_clearAndDeallocate(hkMemoryAllocator& alloc) {
    hkRefPtr* p = m_data;
    for (int i = m_size - 1; i >= 0; --i) {
        p[i].~hkRefPtr();
    }
    m_size = 0;
    if (m_capacityAndFlags >= 0) {
        alloc.bufFree(m_data, (m_capacityAndFlags & 0x3fffffff) * (int)sizeof(hkRefPtr));
    }
    m_data = 0;
    m_capacityAndFlags = (int)0x80000000;
}
}   // namespace ns_hkArrayBase_hkRefPtr_hkMemoryResourceHandle_clearAndDeallocate

// @f4 0x141efa740  Havok/common/base/container/array/hkarray.inl:361
namespace ns_hkArrayBase_hkMemoryResourceHandle_ExternalLink_expandOne {
struct ExternalLink
{
    uint64_t m_memberName;
    uint64_t m_externalId;
};

struct PairEntryArray
{
    ExternalLink* data;
    int32_t size;
    uint32_t flags;
};

void hkArrayUtil_reserveMore(void* lock, PairEntryArray* array, uint32_t count);
void hkStringPtr_ctor(void* item);

ExternalLink* hkArrayBase_hkMemoryResourceHandle_ExternalLink_expandOne(PairEntryArray* array, void* alloc)
{
    if (array->size == (int32_t)(array->flags & 0x3fffffff))
        hkArrayUtil_reserveMore(alloc, array, 0x10);

    ExternalLink* entry = array->data + array->size;
    if (entry != 0)
    {
        hkStringPtr_ctor(&entry->m_memberName);
        hkStringPtr_ctor(&entry->m_externalId);
    }

    return array->data + array->size++;
}
}   // namespace ns_hkArrayBase_hkMemoryResourceHandle_ExternalLink_expandOne

// @f4 0x141efa7b0  Havok/common/base/container/array/hkarray.inl:274
namespace ns_hkArrayBase_hkResourceContainer_pushBack {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);

    template<typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
        {
            t[i] = tcopy;
        }
    }
};

class hkResourceContainer;

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // src: PC_PDB_2019 0x141efa7b0
    void _pushBack(hkMemoryAllocator& alloc, const T& t)
    {
        if (m_size == getCapacity())
        {
            hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
        }
        hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
        m_size++;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

template void hkArrayBase<hkResourceContainer*>::_pushBack(hkMemoryAllocator& alloc, hkResourceContainer* const& t);
}   // namespace ns_hkArrayBase_hkResourceContainer_pushBack

// @f4 0x141efa800  Havok/common/base/container/array/hkarray.inl:274
namespace ns_hkArrayBase_hkResourceHandle_pushBack {

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);

    template<typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
        {
            t[i] = tcopy;
        }
    }
};


template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // src: PC_PDB_2019 0x141efa800
    void _pushBack(hkMemoryAllocator& alloc, const T& t)
    {
        if (m_size == getCapacity())
        {
            hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
        }
        hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
        m_size++;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

template void hkArrayBase<hkResourceHandle*>::_pushBack(hkMemoryAllocator& alloc, hkResourceHandle* const& t);
}   // namespace ns_hkArrayBase_hkResourceHandle_pushBack

// @f4 0x141efa850  Havok/common/base/container/array/hkarray.inl:274
namespace ns_hkArrayBase_hkRefPtr_hkMemoryResourceContainer_pushBack {


class hkMemoryResourceContainer : public hkReferencedObject
{
};

template <typename T>
class hkRefPtr
{
public:
	T* m_pntr;

	hkRefPtr& operator=(const hkRefPtr& rhs)
	{
		if (rhs.m_pntr)
			rhs.m_pntr->addReference();
		m_pntr = rhs.m_pntr;
		return *this;
	}
};

class hkArrayUtil
{
public:
	static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};

template <typename T>
class hkArrayBase
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	void _pushBack(hkMemoryAllocator& alloc, const T& t);
};

template <typename T>
void hkArrayBase<T>::_pushBack(hkMemoryAllocator& alloc, const T& t)
{
	if (m_size == (m_capacityAndFlags & 0x3FFFFFFF))
		hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
	T* p = &m_data[m_size];
	if (p)
		*p = t;
	++m_size;
}

template class hkArrayBase<hkRefPtr<hkMemoryResourceContainer>>;
}   // namespace ns_hkArrayBase_hkRefPtr_hkMemoryResourceContainer_pushBack

// @f4 0x141efa8e0  Havok/common/base/container/array/hkarray.inl:274
namespace ns_hkArrayBase_hkRefPtr_hkMemoryResourceHandle_pushBack {
// src: PC_PDB_2019 0x141efa8e0
class hkMemoryAllocator
{
public:
	virtual void Unknown00();
};


class hkMemoryResourceHandle : public hkReferencedObject
{
};

template <typename T>
class hkRefPtr
{
public:
	T* m_pntr;

	hkRefPtr& operator=(const hkRefPtr& rhs)
	{
		if (rhs.m_pntr)
			rhs.m_pntr->addReference();
		m_pntr = rhs.m_pntr;
		return *this;
	}
};

class hkArrayUtil
{
public:
	static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};

template <typename T>
class hkArrayBase
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	void _pushBack(hkMemoryAllocator& alloc, const T& t);
};

template <typename T>
void hkArrayBase<T>::_pushBack(hkMemoryAllocator& alloc, const T& t)
{
	if (m_size == (m_capacityAndFlags & 0x3FFFFFFF))
		hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
	T* p = &m_data[m_size];
	if (p)
		*p = t;
	++m_size;
}

template class hkArrayBase<hkRefPtr<hkMemoryResourceHandle>>;
}   // namespace ns_hkArrayBase_hkRefPtr_hkMemoryResourceHandle_pushBack

// @f4 0x141efa970  Havok/common/base/container/array/hkarray.inl:76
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

LocalHashSlot* hkArrayBase_hkResourceHandle_Link_reserve(LocalHashTable* table, LocalHashSlot* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        hkArrayUtil_reserve((HashSlot*)slot, key, (HashTable*)table, capacity, 0x20);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}

// @f4 0x141efaa40  Havok/common/base/container/array/hkarray.inl:90
namespace ns_hkArrayBase_hkRefPtr_hkMemoryResourceContainer_clear {
struct hkReferencedObject {
    virtual void dtor() = 0;
    virtual void f08() = 0;
    virtual void getClassType() = 0;
    virtual void deleteThis() const = 0;
    union {
        long m_refCountAndSize;
        struct {
            unsigned short m_referenceCount;
            unsigned short m_memSizeAndFlags;
        };
    };
};

struct hkRefPtr {
    const hkReferencedObject* m_pntr;
    ~hkRefPtr() {
        const hkReferencedObject* p = m_pntr;
        if (p && p->m_memSizeAndFlags != 0) {
            long oldVal;
            long nextVal;
            do {
                oldVal = p->m_refCountAndSize;
                nextVal = oldVal ^ (((oldVal - 1) ^ oldVal) & 0xFFFF);
            } while (_InterlockedCompareExchange((long*)&p->m_refCountAndSize, nextVal, oldVal) != oldVal);
            if ((short)nextVal == 0) {
                p->deleteThis();
            }
        }
        m_pntr = 0;
    }
};

struct hkArrayBase {
    hkRefPtr* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clear();
};

// src: PC_PDB_2019 0x141efaa40
void hkArrayBase::clear() {
    hkRefPtr* p = m_data;
    for (int i = m_size - 1; i >= 0; --i) {
        p[i].~hkRefPtr();
    }
    m_size = 0;
}
}   // namespace ns_hkArrayBase_hkRefPtr_hkMemoryResourceContainer_clear

// @f4 0x141efaaf0  Havok/common/base/container/array/hkarray.inl:90
namespace ns_hkArrayBase_hkRefPtr_hkMemoryResourceHandle_clear {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);
};

class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void v1();
    virtual void getClassType();
    virtual void deleteThisReferencedObject() const;   // 18
    void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long lOld, lNew;
            do {
                lOld = m_refCountWord;
                lNew = (((lOld - 1) ^ lOld) & 0xffff) ^ lOld;
            } while (_InterlockedCompareExchange(&m_refCountWord, lNew, lOld) != lOld);
            if (static_cast<uint16_t>(lNew) == 0)
                deleteThisReferencedObject();
        }
    }
    union {
        mutable volatile long m_refCountWord;
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
    };
};

template <class T>
class hkRefPtr {
public:
    ~hkRefPtr() {
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = 0;
    }
    T* m_pntr;
};

template <typename T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3fffffff, DONT_DEALLOCATE_FLAG = 0x80000000 };
    static __forceinline void destruct(T* p, int n) {
        for (int64_t i = n - 1; i >= 0; --i)
            p[i].~T();
    }
    void clear();
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkMemoryResourceHandle : public hkReferencedObject {};

// src: PC_PDB_2019 0x141efaaf0
template <>
void hkArrayBase<hkRefPtr<hkMemoryResourceHandle> >::clear() {
    destruct(m_data, m_size);
    m_size = 0;
}
}   // namespace ns_hkArrayBase_hkRefPtr_hkMemoryResourceHandle_clear

// @f4 0x141efaba0  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_hkResourceHandle_hkContainerHeapAllocator_clearAndDeallocate {
// src: PC_PDB_2019 0x140060630 (twin 0x141efaba0)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void blockFree() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f;
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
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
}   // namespace ns_hkArray_hkResourceHandle_hkContainerHeapAllocator_clearAndDeallocate

// @f4 0x141efac90  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_hkResourceHandle {
// src: PC_PDB_2019 0x140060630 (twin 0x141efac90)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void blockFree() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[4];
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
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
}   // namespace ns_hkArray_clearAndDeallocate_hkResourceHandle

// @f4 0x141efacf0  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_hkMemoryResourceContainer {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);           // 0x20
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

inline hkMemoryAllocator& hkContainerHeapAllocator_get() { return hkContainerHeapAllocator_s_alloc; }

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    virtual void Slot1();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();   // 0x18

    void removeReference()
    {
        if (m_memSizeAndFlags)
        {
            long expected;
            long updated;
            do
            {
                expected = m_refAndSize;
                updated = (((expected - 1) ^ expected) & 0xffff) ^ expected;
            } while (_InterlockedCompareExchange(&m_refAndSize, updated, expected) != expected);
            if ((updated & 0xffff) == 0)
                deleteThisReferencedObject();
        }
    }

    union
    {
        volatile long m_refAndSize;
        struct
        {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
    };
};

class hkMemoryResourceContainer : public hkReferencedObject
{
};

template <class T>
class hkRefPtr
{
public:
    ~hkRefPtr()
    {
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = 0;
    }
    T* m_pntr;
};

struct hkContainerHeapAllocator {};

template <class T, class A>
class hkArray
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };

    void clearAndDeallocate();

    T* m_data;                  // 0x00
    int m_size;                 // 0x08
    int m_capacityAndFlags;     // 0x0C
};

// src: PC_PDB_2019 0x141efacf0
template <>
void hkArray<hkRefPtr<hkMemoryResourceContainer>, hkContainerHeapAllocator>::clearAndDeallocate()
{
    hkRefPtr<hkMemoryResourceContainer>* data = m_data;
    for (int i = m_size - 1; i >= 0; --i)
        data[i].~hkRefPtr();
    m_size = 0;
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        hkContainerHeapAllocator_get().bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(hkRefPtr<hkMemoryResourceContainer>));
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}
}   // namespace ns_hkArray_clearAndDeallocate_hkMemoryResourceContainer

// @f4 0x141efadc0  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_hkRefPtr_hkMemoryResourceHandle {
// Havok array of reference-counted pointers: releases every element, newest first, then frees the
// buffer unless the array does not own it.

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

// The container heap allocator's shared instance.
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkContainerHeapAllocator
{
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    virtual void unk08();
    virtual void getClassType();
    virtual void deleteThisReferencedObject() const;

    void removeReference() const
    {
        if ((m_memSizeAndRefCount >> 16) & 0xffff)
        {
            long expected;
            long desired;
            do
            {
                expected = m_memSizeAndRefCount;
                desired = (expected & ~0xffff) | ((expected - 1) & 0xffff);
            } while (_InterlockedCompareExchange(&m_memSizeAndRefCount, desired, expected) != expected);
            if ((desired & 0xffff) == 0)
                deleteThisReferencedObject();
        }
    }

    mutable long m_memSizeAndRefCount;
};

template <class T>
class hkRefPtr
{
public:
    ~hkRefPtr()
    {
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = 0;
    }

    T* m_pntr;
};

// A reference to any referenced object (it also keeps its class, not used here).
class hkRefVariant : public hkRefPtr<hkReferencedObject>
{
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

template <class T, class Allocator>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3fffffff,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    ~hkArray();

    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    void clearAndDeallocate();

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class T, class Allocator>
__forceinline void hkArray<T, Allocator>::clearAndDeallocate()
{
    clear();
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        Allocator::get().bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(T));
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}

class hkMemoryResourceHandle : public hkReferencedObject
{
};

// src: PC_PDB_2019 0x141efadc0
template <>
void hkArray<hkRefPtr<hkMemoryResourceHandle>, hkContainerHeapAllocator>::clearAndDeallocate()
{
    clear();
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        hkContainerHeapAllocator::get().bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(hkRefPtr<hkMemoryResourceHandle>));
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}
}   // namespace ns_hkArray_clearAndDeallocate_hkRefPtr_hkMemoryResourceHandle

// @f4 0x141efaeb0  Havok/common/base/container/array/hkarray.h:351
namespace ns_hkArray_expandOne_hkMemoryResourceHandle {
struct PairEntryArray;

struct ExternalLink
{
    uint64_t m_memberName;
    uint64_t m_externalId;
};

struct LocalPairEntryArray
{
    ExternalLink* data;
    int32_t size;
    uint32_t flags;
};

extern uint8_t hkContainerHeapAllocator_s_alloc;
void hkArrayUtil_reserveMore(void*,PairEntryArray*,uint32_t);
void hkStringPtr_ctor(void* item);

ExternalLink* hkArray_expandOne_hkMemoryResourceHandle(LocalPairEntryArray* array)
{
    if (array->size == (int32_t)(array->flags & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, (PairEntryArray*)array, 0x10);

    ExternalLink* entry = array->data + array->size;
    if (entry != 0)
    {
        hkStringPtr_ctor(&entry->m_memberName);
        hkStringPtr_ctor(&entry->m_externalId);
    }

    return array->data + array->size++;
}
}   // namespace ns_hkArray_expandOne_hkMemoryResourceHandle

// @f4 0x141efaf80  Havok/common/serialize/resourcedatabase/hkResourceHandle.h:331
namespace ns_hkMemoryResourceContainer_getNumResources {
struct hkMemoryResourceContainer
{
    char pad[40];
    int m_resourceHandles_m_size;
};

int hkMemoryResourceContainer_getNumResources(hkMemoryResourceContainer* p)
{
    return p->m_resourceHandles_m_size;
}
}   // namespace ns_hkMemoryResourceContainer_getNumResources

// @f4 0x141efaf90  Havok/common/serialize/resourcedatabase/hkResourceHandle.h:337
// Accessor for the callback object (RTTI: bnet::Callback<bnet_std::void_t,
// bnet::HttpResponseInfo>, virtual slot 3): returns the pointer held at offset 0x18.
class Unk {
public:
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* hkMemoryResourceContainer_getParent();
};

void* Unk::hkMemoryResourceContainer_getParent() {
    return unk18;
}

// @f4 0x141efafa0  Havok/common/base/container/array/hkarray.inl:41
namespace ns_hkArrayBase_hkResourceHandle_getSize {
struct Obj
{
    char pad[8];
    int f;
    int hkArrayBase_hkResourceHandle_getSize();
};

int Obj::hkArrayBase_hkResourceHandle_getSize()
{
    return f;
}
}   // namespace ns_hkArrayBase_hkResourceHandle_getSize

// @f4 0x141efafb0  Havok/common/base/container/array/hkarray.inl:41
namespace ns_hkArrayBase_hkMemoryResourceHandle_ExternalLink_getSize {
struct Obj
{
    char pad[8];
    int f;
    int hkArrayBase_hkMemoryResourceHandle_ExternalLink_getSize();
};

int Obj::hkArrayBase_hkMemoryResourceHandle_ExternalLink_getSize()
{
    return f;
}
}   // namespace ns_hkArrayBase_hkMemoryResourceHandle_ExternalLink_getSize

// @f4 0x141efafc0  Havok/common/base/container/array/hkarray.inl:41
namespace ns_hkArrayBase_hkResourceHandle_Link_getSize {
struct Obj
{
    char pad[8];
    int f;
    int hkArrayBase_hkResourceHandle_Link_getSize();
};

int Obj::hkArrayBase_hkResourceHandle_Link_getSize()
{
    return f;
}
}   // namespace ns_hkArrayBase_hkResourceHandle_Link_getSize

// @f4 0x141efafd0  Havok/common/base/container/array/hkarray.inl:41
namespace ns_hkArrayBase_hkRefPtr_hkMemoryResourceContainer_getSize {
struct Obj
{
    char pad[8];
    int f;
    int hkArrayBase_hkRefPtr_hkMemoryResourceContainer_getSize();
};

int Obj::hkArrayBase_hkRefPtr_hkMemoryResourceContainer_getSize()
{
    return f;
}
}   // namespace ns_hkArrayBase_hkRefPtr_hkMemoryResourceContainer_getSize

// @f4 0x141efafe0  Havok/common/base/container/array/hkarray.inl:41
namespace ns_hkArrayBase_hkRefPtr_hkMemoryResourceHandle_getSize {
struct Obj
{
    char pad[8];
    int f;
    int hkArrayBase_hkRefPtr_hkMemoryResourceHandle_getSize();
};

int Obj::hkArrayBase_hkRefPtr_hkMemoryResourceHandle_getSize()
{
    return f;
}
}   // namespace ns_hkArrayBase_hkRefPtr_hkMemoryResourceHandle_getSize

// @f4 0x141efaff0  Havok/common/serialize/resourcedatabase/hkResourceHandle.h:135
namespace ns_hkResourceContainer_getType {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int hkResourceContainer_getType();
};

int BGSActionData::hkResourceContainer_getType() {
    return hkResourceBase::TYPE_RESOURCE;
}
}   // namespace ns_hkResourceContainer_getType

// @f4 0x141efb000  Havok/common/serialize/resourcedatabase/hkResourceHandle.h:70
namespace ns_hkResourceHandle_getType {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int hkResourceHandle_getType();
};

int BGSActionData::hkResourceHandle_getType() {
    return hkResourceBase::TYPE_RESOURCE;
}
}   // namespace ns_hkResourceHandle_getType

// @f4 0x141efb010  Havok/common/base/container/stringmap/hkstringmap.h:87
void hkCachedHashMap_getWithDefault_hkContainerHeapAllocator();

void hkStringMap_hkResourceHandle_hkContainerHeapAllocator_getWithDefault(void)
{
    hkCachedHashMap_getWithDefault_hkContainerHeapAllocator();
    return;
}

// @f4 0x141efb020  Havok/common/base/container/array/hkarray.inl:236
namespace ns_hkArrayBase_hkRefPtr_hkMemoryResourceContainer_indexOf {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

class hkRemoteObjectServerSideListener;

template <typename T>
class hkArrayBase
{
public:
    T** m_data;
    int m_size;
    int m_capacityAndFlags;

    int indexOf(T* const& value, int startIdx, int endIdx) const;
};

int hkArrayBase_hkRefPtr_hkMemoryResourceContainer_indexOf(const hkArrayBase<hkRemoteObjectServerSideListener>* object, hkRemoteObjectServerSideListener* const& t, int startIdx, int endIdx)
{
    if (endIdx < 0)
        endIdx = object->m_size;

    int index = startIdx;
    for (int i = startIdx; i < endIdx; ++i)
    {
        if (object->m_data[i] == t)
            return i;
    }
    return -1;
}
}   // namespace ns_hkArrayBase_hkRefPtr_hkMemoryResourceContainer_indexOf

// @f4 0x141efb060  Havok/common/base/container/array/hkarray.inl:236
namespace ns_hkArrayBase_hkRefPtr_hkMemoryResourceHandle_indexOf {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

class hkRemoteObjectServerSideListener;

template <typename T>
class hkArrayBase
{
public:
    T** m_data;
    int m_size;
    int m_capacityAndFlags;

    int indexOf(T* const& value, int startIdx, int endIdx) const;
};

int hkArrayBase_hkRefPtr_hkMemoryResourceHandle_indexOf(const hkArrayBase<hkRemoteObjectServerSideListener>* object, hkRemoteObjectServerSideListener* const& t, int startIdx, int endIdx)
{
    if (endIdx < 0)
        endIdx = object->m_size;

    int index = startIdx;
    for (int i = startIdx; i < endIdx; ++i)
    {
        if (object->m_data[i] == t)
            return i;
    }
    return -1;
}
}   // namespace ns_hkArrayBase_hkRefPtr_hkMemoryResourceHandle_indexOf

// @f4 0x141efb0a0  Havok/common/base/container/stringmap/hkstringmap.h:56
void hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_insert();

void hkStringMap_hkResourceHandle_hkContainerHeapAllocator_insert(void)
{
    hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_insert();
    return;
}

// @f4 0x141efb0b0  Havok/common/base/container/array/hkarray.inl:266
namespace ns_hkArrayBase_hkResourceHandle_Link_popBack {
struct Obj
{
    char pad[8];
    int f;
    void hkArrayBase_hkResourceHandle_Link_popBack(int v);
};

void Obj::hkArrayBase_hkResourceHandle_Link_popBack(int numToRemove)
{
    f -= numToRemove;
}
}   // namespace ns_hkArrayBase_hkResourceHandle_Link_popBack

// @f4 0x141efb0c0  Havok/common/base/container/array/hkarray.h:345
namespace ns_hkArray_hkResourceContainer_hkContainerHeapAllocator_pushBack {
// pushBack: appends an 8-byte element to an array, growing the buffer through the container allocator first
// when it is full. Written after the Havok 2014.1.0 SDK headers (hkArray, hkArrayUtil, hkMemoryAllocator); private
// stand-ins until include/ has them.

// src: Havok 2014.1.0 SDK, Common/Base/Memory/Allocator/hkMemoryAllocator.h
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // the allocator of container buffers

inline hkMemoryAllocator& ContainerAllocator()
{
    return hkContainerHeapAllocator_s_alloc;
}

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArrayUtil.h and .inl (the plain-data overload)
struct hkArrayUtil
{
    template <class T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
            t[i] = tcopy;
    }
};

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and .inl
template <class T>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void pushBack(const T& t);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

void hkArrayUtil_reserveMore(hkMemoryAllocator& a, void* array, int sizeElem);   // hkArrayUtil::_reserveMore

template <class T>
void hkArray<T>::pushBack(const T& e)
{
    if (m_size == getCapacity())
        hkArrayUtil_reserveMore(ContainerAllocator(), this, sizeof(T));
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, e);
    m_size++;
}

template void hkArray<uint64_t>::pushBack(const uint64_t& t);
}   // namespace ns_hkArray_hkResourceContainer_hkContainerHeapAllocator_pushBack

// @f4 0x141efb120  Havok/common/base/container/array/hkarray.h:345
namespace ns_hkArray_hkResourceHandle_hkContainerHeapAllocator_pushBack {
// pushBack: appends an 8-byte element to an array, growing the buffer through the container allocator first
// when it is full. Written after the Havok 2014.1.0 SDK headers (hkArray, hkArrayUtil, hkMemoryAllocator); private
// stand-ins until include/ has them.

// src: Havok 2014.1.0 SDK, Common/Base/Memory/Allocator/hkMemoryAllocator.h
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // the allocator of container buffers

inline hkMemoryAllocator& ContainerAllocator()
{
    return hkContainerHeapAllocator_s_alloc;
}

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArrayUtil.h and .inl (the plain-data overload)
struct hkArrayUtil
{
    template <class T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
            t[i] = tcopy;
    }
};

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and .inl
template <class T>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void pushBack(const T& t);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

void hkArrayUtil_reserveMore(hkMemoryAllocator& a, void* array, int sizeElem);   // hkArrayUtil::_reserveMore

template <class T>
void hkArray<T>::pushBack(const T& e)
{
    if (m_size == getCapacity())
        hkArrayUtil_reserveMore(ContainerAllocator(), this, sizeof(T));
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, e);
    m_size++;
}

template void hkArray<uint64_t>::pushBack(const uint64_t& t);
}   // namespace ns_hkArray_hkResourceHandle_hkContainerHeapAllocator_pushBack

// @f4 0x141efb180  Havok/common/base/container/array/hkarray.h:345
namespace ns_hkArray_pushBack_hkMemoryResourceContainer {

class hkMemoryAllocator
{
public:
	virtual void Unknown00();
};

class hkContainerHeapAllocator : public hkMemoryAllocator
{
};


extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;
extern hkContainerTempAllocator hkContainerTempAllocator_s_alloc;

class hkMemoryResourceContainer : public hkReferencedObject
{
};

template <typename T>
class hkRefPtr
{
public:
	T* m_pntr;

	hkRefPtr& operator=(const hkRefPtr& rhs)
	{
		if (rhs.m_pntr != 0)
			rhs.m_pntr->addReference();
		m_pntr = rhs.m_pntr;
		return *this;
	}
};

class hkArrayUtil
{
public:
	static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	void pushBack(const T& t);
};

// src: PC_PDB_2019 0x141efb180
template <typename T, typename A>
void hkArray<T, A>::pushBack(const T& e)
{
	if (m_size == (m_capacityAndFlags & 0x3FFFFFFF))
		hkArrayUtil::_reserveMore(hkContainerHeapAllocator_s_alloc, this, sizeof(T));
	T* p = &m_data[m_size];
	if (p)
		*p = e;
	++m_size;
}

template class hkArray<hkRefPtr<hkMemoryResourceContainer>, hkContainerHeapAllocator>;
}   // namespace ns_hkArray_pushBack_hkMemoryResourceContainer

// @f4 0x141efb210  Havok/common/base/container/array/hkarray.h:345
namespace ns_hkArray_pushBack_hkMemoryResourceHandle {

class hkMemoryAllocator
{
public:
	virtual void Unknown00();
};

class hkContainerHeapAllocator : public hkMemoryAllocator
{
};


extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;
extern hkContainerTempAllocator hkContainerTempAllocator_s_alloc;

class hkMemoryResourceHandle : public hkReferencedObject
{
};

template <typename T>
class hkRefPtr
{
public:
	T* m_pntr;

	hkRefPtr& operator=(const hkRefPtr& rhs)
	{
		if (rhs.m_pntr != 0)
			rhs.m_pntr->addReference();
		m_pntr = rhs.m_pntr;
		return *this;
	}
};

class hkArrayUtil
{
public:
	static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	void pushBack(const T& t);
};

// src: PC_PDB_2019 0x141efb210
template <typename T, typename A>
void hkArray<T, A>::pushBack(const T& e)
{
	if (m_size == (m_capacityAndFlags & 0x3FFFFFFF))
		hkArrayUtil::_reserveMore(hkContainerHeapAllocator_s_alloc, this, sizeof(T));
	T* p = &m_data[m_size];
	if (p)
		*p = e;
	++m_size;
}

template class hkArray<hkRefPtr<hkMemoryResourceHandle>, hkContainerHeapAllocator>;
}   // namespace ns_hkArray_pushBack_hkMemoryResourceHandle

// @f4 0x141efb330  Havok/common/base/container/array/hkarray.inl:202
#pragma push_macro("HK_FORCE_INLINE")
namespace ns_hkArrayBase_hkRefPtr_hkMemoryResourceContainer_removeAt {
#define HK_FORCE_INLINE __forceinline


// src: PC_PDB_2019 (hkMemoryResourceContainer)
class hkMemoryResourceContainer : public hkReferencedObject
{
};

// src: Havok (hkArrayUtil::destruct)
namespace hkArrayUtil
{
    template <typename T>
    HK_FORCE_INLINE void destruct(T* t, int n)
    {
        for (int i = 0; i < n; ++i)
            t[i].~T();
    }
}

// src: Havok (hkMemUtil::memCpyOneAligned: copy one element in aligned words)
namespace hkMemUtil
{
    template <int ELEMENTSIZE, int ALIGNMENT>
    HK_FORCE_INLINE void memCpyOneAligned(void* dst, const void* src)
    {
        int i = 0;
        do {
            reinterpret_cast<__int64*>(dst)[i] = reinterpret_cast<const __int64*>(src)[i];
        } while (++i < int(ELEMENTSIZE / sizeof(__int64)));
    }
}

// src: PC_PDB_2019 (hkArrayBase<T>)
template <typename T>
class hkArrayBase
{
public:
    void removeAt(int index);

    T*  m_data;              // 00
    int m_size;              // 08
    int m_capacityAndFlags;  // 0c
};

// src: PC_PDB_2019 0x141efb330
template <typename T>
void hkArrayBase<T>::removeAt(int index)
{
    hkArrayUtil::destruct<T>(m_data + index, 1);
    m_size--;
    if (m_size != index)
        hkMemUtil::memCpyOneAligned<sizeof(T), 8>(m_data + index, m_data + m_size);
}

template void hkArrayBase<hkRefPtr<hkMemoryResourceContainer> >::removeAt(int index);
}   // namespace ns_hkArrayBase_hkRefPtr_hkMemoryResourceContainer_removeAt
#pragma pop_macro("HK_FORCE_INLINE")

// @f4 0x141efb490  Havok/common/base/container/array/hkarray.inl:215
namespace ns_hkArrayBase_hkRefPtr_hkMemoryResourceHandle_removeAtAndCopy {
class hkMemoryResourceHandle;


template <class T>
struct hkRefPtr
{
    ~hkRefPtr() throw()
    {
        if (m_pntr)
            m_pntr->removeReference();
    }
    hkReferencedObject* m_pntr;
};

template <class T>
class hkArrayBase
{
public:
    void removeAtAndCopy(int index);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// src: PC_PDB_2019 0x141efb490
template <>
void hkArrayBase<hkRefPtr<hkMemoryResourceHandle> >::removeAtAndCopy(int index)
{
    hkRefPtr<hkMemoryResourceHandle>* data = m_data;
    data[index].~hkRefPtr();
    data[index].m_pntr = 0;
    --m_size;
    const uint64_t* src = (const uint64_t*)(m_data + index + 1);
    uint64_t* dst = (uint64_t*)(m_data + index);
    int i = 0;
    for (int n = (m_size - index) * 8; n > 0; n -= 8)
    {
        dst[i] = src[i];
        ++i;
    }
}
}   // namespace ns_hkArrayBase_hkRefPtr_hkMemoryResourceHandle_removeAtAndCopy

// @f4 0x141efb550  Havok/common/base/container/array/hkarray.h:346
namespace ns_hkArray_hkResourceHandle_Link_hkContainerHeapAllocator_reserve {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);
};
extern hkMemoryAllocator hkContainerTempAllocator_s_alloc;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // hkContainerHeapAllocator::s_alloc
struct hkResult { hkResult() {} hkResult(int e) : m_enum(e) {} int m_enum; };
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};
struct hkContainerHeapAllocator { static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; } };   // hkContainerTempAllocator::s_alloc
template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T> {
public:
    hkResult reserve(int size);
    hkResult reserveImpl(int n) {
        const int cap = this->getCapacity();
        if (cap < n) {
            int cc = (n < 2 * cap) ? 2 * cap : n;
            return hkArrayUtil::_reserve(Allocator::get(), this, cc, sizeof(T));
        }
        return hkResult(0);
    }
    ~hkArray() {
        this->m_size = 0;
        releaseMemory();
    }
    void releaseMemory() {
        if ((this->m_capacityAndFlags & hkArrayBase<T>::DONT_DEALLOCATE_FLAG) == 0)
            Allocator::get().bufFree(this->m_data, this->getCapacity() * sizeof(T));
        this->m_data = 0;
        this->m_capacityAndFlags = hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }
};
class hkResourceHandle { public: struct Link { uint64_t a, b, c, d; }; };

// src: PC_PDB_2019 0x141efb550
template <>
hkResult hkArray<hkResourceHandle::Link, hkContainerHeapAllocator>::reserve(int size) {
    return reserveImpl(size);
}
}   // namespace ns_hkArray_hkResourceHandle_Link_hkContainerHeapAllocator_reserve
