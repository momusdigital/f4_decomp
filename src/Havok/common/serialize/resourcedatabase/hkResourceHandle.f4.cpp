// Functions of Havok/common/serialize/resourcedatabase/hkResourceHandle in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include <intrin.h>
#include <new>
#include "hkPlanarPrelude.h"
#include "shared/hkSignal.h"
#include "shared/hkStringMapOperations.h"
#include "shared/hkTypeIsClass.h"
#include "shared/hkTypeIsPod.h"
#include "havok_base.h"
#include "shared/hknpConstraintIdDiscriminant.h"
#include "shared/hknpBodyIdDiscriminant.h"
#include "hknpCollisionTypes.h"
#include "shared/hkCachedHashMap.h"
#include "types/hkResourceHandle.h"
#include "types/hkResourceMap.h"
#include "types/hkResourceBase.h"
#include "types/hkResourceContainer.h"

// @f4 0x141ef7c80  Havok/common/serialize/resourcedatabase/hkResourceHandle.cpp:21
namespace ns_hkMemoryResourceHandle_ctor_hkFinishLoadedObjectFlag {
// src: PC_PDB_2019 0x141ef7c80 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)


class hkResourceHandle
{
public:
    virtual ~hkResourceHandle();

    uint8_t pad08[0x8];
};


class hkMemoryResourceHandle : public hkResourceHandle
{
public:
    hkMemoryResourceHandle(hkFinishLoadedObjectFlag);

    uint8_t m_variant[0x8];   // 10 hkRefVariant
    hkStringPtr m_name;   // 18
    uint8_t m_references[0x10];   // 20 hkArray<hkMemoryResourceHandle::ExternalLink,hkContainerHeapAllocator>
};

hkMemoryResourceHandle::hkMemoryResourceHandle(hkFinishLoadedObjectFlag flag)
    : m_name(flag)
{
}
}   // namespace ns_hkMemoryResourceHandle_ctor_hkFinishLoadedObjectFlag

// @f4 0x141ef7cb0  Havok/common/serialize/resourcedatabase/hkResourceHandle.cpp:26
#pragma push_macro("HK_FORCE_INLINE")
namespace ns_hkMemoryResourceHandle_dtor {
// Havok's forced inlining.  src: modding community (Havok headers)
#define HK_FORCE_INLINE __forceinline

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Havok's allocator interface.  src: modding community (Buffout 4 PDB)
class hkMemoryAllocator {
public:
    // Slot order: src: reasoned (blockAlloc is slot 1)
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* block, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* buffer, int numBytes);
};
// hkContainerHeapAllocator::s_alloc  // src: reasoned (the allocator hkArray grows through)
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
// The thread-local slot of the thread's memory router.  src: reasoned
extern unsigned long hkMemoryRouter_s_memoryRouter;
// Stack blocks for n elements, in 128-byte steps.  src: modding community (Havok headers)
template <class T>
HK_FORCE_INLINE T* hkAllocateStack(int n)
{
    return (hkMemoryRouter::getInstance().stack().fastBlockAlloc((n * (int)sizeof(T) + 127) & ~127));
}
template <class T>
HK_FORCE_INLINE void hkDeallocateStack(T* p, int n)
{
    hkMemoryRouter::getInstance().stack().fastBlockFree(p, (n * (int)sizeof(T) + 127) & ~127);
}




template <class T> struct hkIsPodType { typedef hkTypeIsClass type; };

template <typename TYPE, TYPE INVALID_VALUE, typename DISCRIMINANT>
struct hkIsPodType<hkHandle<TYPE, INVALID_VALUE, DISCRIMINANT> > { typedef hkTypeIsPod type; };

// src: modding community (Havok headers)
typedef hkHandle<unsigned int, 0x7fffffff, hknpConstraintIdDiscriminant> hknpConstraintId;





class hkResourceBase : public hkReferencedObject {
};
class hkResourceHandle : public hkResourceBase {
};
// A resource handle kept in memory.  src: PC_PDB_2019 0x141ef7cb0 (class, field names and types)
class hkMemoryResourceHandle : public hkResourceHandle {
public:
    // src: PC_PDB_2019 (bound name)
    virtual ~hkMemoryResourceHandle();

    // A named link to another resource.  src: PC_PDB_2019 (class name)
    struct ExternalLink {
        hkStringPtr m_memberName;            // +00
        hkStringPtr m_externalId;            // +08
    };

    hkRefVariant m_variant;                  // +10
    hkStringPtr m_name;                      // +18
    hkArray<ExternalLink> m_references;      // +20
};

// The members release their links, name and object.  src: PC_PDB_2019 0x141ef7cb0
hkMemoryResourceHandle::~hkMemoryResourceHandle()
{
}
}   // namespace ns_hkMemoryResourceHandle_dtor
#pragma pop_macro("HK_FORCE_INLINE")

// @f4 0x141ef7eb0  Havok/common/serialize/resourcedatabase/hkResourceHandle.cpp:78
namespace ns_hkMemoryResourceHandle_removeExternalLink {
// hkMemoryResourceHandle::removeExternalLink  // src: PC_PDB_2019 0x141ef7eb0
// Drops the external link whose member name is memberName from the reference list.


namespace hkString  // src: PDB 1.10.155
{
    int strCmp(const char* a, const char* b);
}

namespace hkMemUtil  // src: PDB 1.10.155
{
    template <unsigned int NBYTES> struct TypeFromAlign;
    template <> struct TypeFromAlign<4> { typedef __int32 type; };
    template <> struct TypeFromAlign<8> { typedef __int64 type; };

    // Copies one array element as ELEMENT_SIZE / sizeof(CopyType) aligned words.
    template <unsigned int ELEMENT_SIZE, unsigned int ELEMENT_ALIGN>
    inline void memCpyOneAligned(void* dst, const void* src)
    {
        typedef typename TypeFromAlign<ELEMENT_ALIGN>::type CopyType;
        unsigned int i = 0;
        do
        {
            ((CopyType*)dst)[i] = ((const CopyType*)src)[i];
        } while (++i < ELEMENT_SIZE / sizeof(CopyType));
    }
}

class hkReferencedObject;
struct hkMemoryResourceHandle  // src: PDB 1.10.155
{
    struct ExternalLink
    {
        hkStringPtr m_memberName;   // 0x00
        hkStringPtr m_externalId;   // 0x08
    };

    struct LinkArray
    {
        ExternalLink* m_data;       // 0x00
        int m_size;                 // 0x08
        int m_capacityAndFlags;     // 0x0c

        void removeAt(int index)
        {
            m_data[index].~ExternalLink();
            --m_size;
            if (m_size != index)
            {
                hkMemUtil::memCpyOneAligned<sizeof(ExternalLink), 8>(m_data + index, m_data + m_size);
            }
        }
    };

    char m_resourceBase[0x08];      // 0x00 rest of hkResourceHandle
    hkReferencedObject* m_variant;                // 0x10 hkRefVariant
    hkStringPtr m_name;             // 0x18
    LinkArray m_references;         // 0x20

    virtual void removeExternalLink(char const* memberName);
};

void hkMemoryResourceHandle::removeExternalLink(char const* memberName)
{
    for (int index = 0; index < m_references.m_size; ++index)
    {
        if (hkString::strCmp(m_references.m_data[index].m_memberName.cString(), memberName) == 0)
        {
            m_references.removeAt(index);
            return;
        }
    }
}
}   // namespace ns_hkMemoryResourceHandle_removeExternalLink

// @f4 0x141ef8250  Havok/common/serialize/resourcedatabase/hkResourceHandle.cpp:31

class hkMemoryResourceHandle : public hkResourceHandle {
public:
    virtual void clearExternalLinks();

private:
    struct ExternalLink {
        hkStringPtr m_memberName;
        hkStringPtr m_externalId;
    };

    hkReferencedObject* m_object;
    hkStringPtr m_name;
    hkArray<ExternalLink> m_externalLinks;
};

// src: PC_PDB_2019 0x141ef8250
void hkMemoryResourceHandle::clearExternalLinks()
{
    m_externalLinks.clear();
}

// @f4 0x141ef8310  Havok/common/serialize/resourcedatabase/hkResourceHandle.cpp:252
namespace ns_hkMemoryResourceContainer_ctor_hkFinishLoadedObjectFlag {

template <class T>
struct hkArray
{
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};


class hkMemoryResourceContainer;

class hkResourceContainer
{
public:
    virtual ~hkResourceContainer();
    unsigned long long m_unknown08;
};

class hkMemoryResourceContainer : public hkResourceContainer
{
public:
    hkMemoryResourceContainer(hkFinishLoadedObjectFlag flag);

    hkStringPtr m_name;
    hkMemoryResourceContainer* m_parent;
    hkArray<unsigned long long> m_resourceHandles;
    hkArray<hkMemoryResourceContainer*> m_children;
};

// src: PC_PDB_2019 0x141ef8310
hkMemoryResourceContainer::hkMemoryResourceContainer(hkFinishLoadedObjectFlag flag)
    : m_name(flag)
{
    if (flag.m_finishing)
    {
        for (int i = 0; i < m_children.m_size; ++i)
        {
            m_children.m_data[i]->m_parent = this;
        }
    }
}
}   // namespace ns_hkMemoryResourceContainer_ctor_hkFinishLoadedObjectFlag

// @f4 0x141ef8370  Havok/common/serialize/resourcedatabase/hkResourceHandle.cpp:264
namespace ns_hkMemoryResourceContainer_dtor {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkContainerHeapAllocator {
    static hkMemoryAllocator& get() {
        return hkContainerHeapAllocator_s_alloc;
    }
};


class hkBaseObject {
public:
    virtual ~hkBaseObject() {}
    virtual void vfunc1() {}
    virtual void getClassType() {}
    virtual void deleteThis() {}

    union {
        volatile long m_refCountAndFlags;
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
    };
    uint32_t pad0C;

    void removeReference() {
        if (m_memSizeAndFlags != 0) {
            long oldVal;
            long newVal;
            do {
                oldVal = m_refCountAndFlags;
                newVal = (oldVal & ~0xffff) | ((oldVal - 1) & 0xffff);
            } while (_InterlockedCompareExchange(&m_refCountAndFlags, newVal, oldVal) != oldVal);
            if (static_cast<uint16_t>(newVal) == 0) {
                deleteThis();
            }
        }
    }
};

template <class T>
class hkRefPtr {
public:
    T* m_pntr;

    void release() {
        if (m_pntr) {
            m_pntr->removeReference();
        }
        m_pntr = 0;
    }
};

template <class T, class Allocator>
class hkArray {
public:
    enum {
        CAPACITY_MASK = 0x3fffffff,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void deallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0) {
            Allocator::get().bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * static_cast<int>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }
};

class hkMemoryResourceHandle : public hkBaseObject {};

class hkMemoryResourceContainer : public hkBaseObject {
public:
    hkStringPtr m_name;
    hkMemoryResourceContainer* m_parent;
    hkArray<hkRefPtr<hkMemoryResourceHandle>, hkContainerHeapAllocator> m_resourceHandles;
    hkArray<hkRefPtr<hkMemoryResourceContainer>, hkContainerHeapAllocator> m_children;

    virtual ~hkMemoryResourceContainer();
};

// src: PC_PDB_2019 0x141ef8370
hkMemoryResourceContainer::~hkMemoryResourceContainer() {
    hkRefPtr<hkMemoryResourceContainer>* children = m_children.m_data;
    for (int i = m_children.m_size - 1; i >= 0; --i) {
        children[i].release();
    }
    m_children.deallocate();

    hkRefPtr<hkMemoryResourceHandle>* handles = m_resourceHandles.m_data;
    for (int i = m_resourceHandles.m_size - 1; i >= 0; --i) {
        handles[i].release();
    }
    m_resourceHandles.deallocate();
}
}   // namespace ns_hkMemoryResourceContainer_dtor

// @f4 0x141ef8500  Havok/common/serialize/resourcedatabase/hkResourceHandle.cpp:269
namespace ns_hkMemoryResourceContainer_createResource {
class hkClass;

class hkMemoryResourceHandle : public hkReferencedObject {
public:
    char pad[0x20];
    hkMemoryResourceHandle();
    virtual void vfn_20() {}
    virtual void vfn_28() {}
    virtual void setName(const char* name) {}
    virtual void vfn_38() {}
    virtual void vfn_40() {}
    virtual void setObject(void* obj, const hkClass* klass) {}
};

struct ResContainer_ef8500 {
    char pad_00[0x20];
    hkArray<hkRefPtr<hkMemoryResourceHandle>, hkContainerHeapAllocator> m_handles;

    hkMemoryResourceHandle* addObject(const char* name, void* obj, const hkClass* klass);
};

hkMemoryResourceHandle* ResContainer_ef8500::addObject(const char* name, void* object, const hkClass* klass) {
    hkMemoryResourceHandle* h = new hkMemoryResourceHandle();
    h->setName(name);
    h->setObject(object, klass);
    m_handles.pushBack(hkRefPtr<hkMemoryResourceHandle>(h));
    h->removeReference();
    return h;
}
}   // namespace ns_hkMemoryResourceContainer_createResource

// @f4 0x141ef8a20  Havok/common/serialize/resourcedatabase/hkResourceHandle.cpp:341
namespace ns_hkMemoryResourceContainer_createContainer {
// hkMemoryResourceContainer::createContainer
// src: PDB 1.10.155 0x141ef8a20


extern unsigned long hkMemoryRouter_s_memoryRouter;
extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

class hkMemoryResourceContainer : public hkReferencedObject
{
    public:
        hkMemoryResourceContainer(const char* name);

        // The class vtable slots above the lookup used below.
        virtual void* getResource(const char* name);
        virtual void addResource(const char* name, void* resource);
        virtual void removeResource(const char* name);
        virtual int getResourceCount() const;
        virtual const char* getName() const;
        virtual void setName(const char* name);
        virtual void* getResourceByIndex(int index);
        virtual void clearResources();
        virtual hkReferencedObject* getParent() const;
        virtual void setParent(hkMemoryResourceContainer* parent);

        virtual hkMemoryResourceContainer* findChild(const char* name, int flags);

        hkMemoryResourceContainer* createContainer(const char* name);

        struct ChildList
        {
            hkRefPtr<hkMemoryResourceContainer>* m_data;
            int m_size;
            int m_capacityAndFlags;
        };

    protected:
        const char* m_name;                     // 0x10
        hkMemoryResourceContainer* m_parent;    // 0x18
        void* m_resource;                       // 0x20
        void* m_userData;                       // 0x28
        ChildList m_children;                   // 0x30
};

static __forceinline void appendChild(hkMemoryResourceContainer::ChildList& list,
                                      const hkRefPtr<hkMemoryResourceContainer>& ref)
{
    if (list.m_size == (list.m_capacityAndFlags & 0x3FFFFFFF))
        hkArrayUtil::_reserveMore(hkContainerHeapAllocator_s_alloc, &list, sizeof(hkRefPtr<hkMemoryResourceContainer>));

    hkRefPtr<hkMemoryResourceContainer>* slot = list.m_data + list.m_size;
    if (slot)
        new (slot) hkRefPtr<hkMemoryResourceContainer>(ref);
    ++list.m_size;
}

hkMemoryResourceContainer* hkMemoryResourceContainer::createContainer(const char* name)
{
    hkMemoryResourceContainer* existing = findChild(name, 0);
    if (existing)
        return existing;

    hkMemoryRouter* router = static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    void* memory = router->heap().blockAlloc(sizeof(hkMemoryResourceContainer));
    hkMemoryResourceContainer* container =
        memory ? new (memory) hkMemoryResourceContainer(name) : 0;

    appendChild(m_children, container);

    container->m_parent = this;
    container->removeReference();
    return container;
}
}   // namespace ns_hkMemoryResourceContainer_createContainer

// @f4 0x141ef8cd0  Havok/common/serialize/resourcedatabase/hkResourceHandle.cpp:399
namespace ns_hkMemoryResourceContainer_parentTo {
// hkResourceBase, hkResourceContainer, hkMemoryResourceContainer: // src: PDB 1.10.155


class hkMemoryResourceHandle : public hkResourceBase {};


class hkMemoryResourceContainer : public hkResourceContainer {
public:
    virtual hkResult parentTo(hkResourceContainer* newParent);

protected:
    hkStringPtr m_name;
    hkMemoryResourceContainer* m_parent;
    hkArray<hkRefPtr<hkMemoryResourceHandle>, hkContainerHeapAllocator> m_resourceHandles;
    hkArray<hkRefPtr<hkMemoryResourceContainer>, hkContainerHeapAllocator> m_children;
};

// hkError::messageWarning is not yet bound in the shared symbol map.
extern int __cdecl hkError_messageWarning(int id, const char* description, const char* file, int line);

// src: PC_PDB_2019 0x141ef8cd0
hkResult hkMemoryResourceContainer::parentTo(hkResourceContainer* newParent)
{
    for (hkResourceContainer* parent = newParent; parent != 0; parent = parent->getParent()) {
        if (parent == this) {
            {
                char assertBuf[512];
                hkErrStream ostr(assertBuf, sizeof(assertBuf));
                ostr << "Cannot parent '" << m_name << "' to '"
                     << static_cast<hkMemoryResourceContainer*>(newParent)->m_name
                     << "' as this would create a circular dependency ";
                hkError_messageWarning(0xabba4554, assertBuf, "ResourceDatabase\\hkResourceHandle.cpp", 408);
            }
            return HK_FAILURE;
        }
    }

    addReference();
    int childIdx = m_parent->m_children.indexOf(this);
    m_parent->m_children.removeAtAndCopy(childIdx);

    hkMemoryResourceContainer* newParentMem = static_cast<hkMemoryResourceContainer*>(newParent);
    newParentMem->m_children.pushBack(this);
    m_parent = newParentMem;
    removeReference();

    return HK_SUCCESS;
}
}   // namespace ns_hkMemoryResourceContainer_parentTo

// @f4 0x141ef90c0  Havok/common/serialize/resourcedatabase/hkResourceHandle.cpp:430
namespace ns_hkContainerResourceMap_ctor {
// src: PC_PDB_2019 0x141ef90c0
extern "C" void* hkContainerTempAllocator_s_alloc[];
extern "C" void* hkContainerHeapAllocator_s_alloc[];



template <typename K, typename V>
class hkCachedHashMap {
public:
    unsigned long long m_fields[3];
    hkCachedHashMap(K ops);
    void insert(unsigned long long key, unsigned long long val);
};



template <typename T, typename Alloc = hkContainerHeapAllocator>
class hkArray {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    hkArray() : m_data(0), m_size(0), m_capacityAndFlags((int)0x80000000) {}
    __forceinline ~hkArray() {
        m_size = 0;
        if (m_capacityAndFlags >= 0) {
            ((hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3fffffff) * (int)sizeof(T));
        }
        m_data = 0;
        m_capacityAndFlags = (int)0x80000000;
    }
};


class hkResourceContainer {
public:
    void findAllResourceRecursively(hkArray<hkResourceHandle*, hkContainerHeapAllocator>& out);
};

class hkContainerResourceMap {
public:
    hkCachedHashMap<hkStringMapOperations, hkContainerHeapAllocator> m_map;

    hkContainerResourceMap(hkResourceContainer* container);
    virtual ~hkContainerResourceMap() {}
};

hkContainerResourceMap::hkContainerResourceMap(hkResourceContainer* container)
    : m_map(hkStringMapOperations()) {
    hkArray<hkResourceHandle*> handles;
    container->findAllResourceRecursively(handles);
    for (int i = 0; i < handles.m_size; ++i) {
        hkResourceHandle* h = handles.m_data[i];
        hkStringBuf buffer;
        const char* name = h->getName(buffer);
        m_map.insert((unsigned long long)name, (unsigned long long)h);
    }
}
}   // namespace ns_hkContainerResourceMap_ctor

// @f4 0x141ef9410  Havok/common/base/container/array/hkArrayUtil.inl:66
namespace ns_hkArrayUtil_destruct_hkMemoryResourceHandle_ExternalLink {

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;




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

// src: PC_PDB_2019 0x0x
template <typename T>
void hkArrayUtil::destruct(T* t, int n, hkTrait::TraitBool<0>)
{
	for (int i = n - 1; i >= 0; --i)
		t[i].~T();
}

struct Elem
{
	hkStringPtr m_a;
	hkStringPtr m_b;

	~Elem() {}
};

template void hkArrayUtil::destruct<Elem>(Elem* p, int n, hkTrait::TraitBool<0> aTrait);
}   // namespace ns_hkArrayUtil_destruct_hkMemoryResourceHandle_ExternalLink

// @f4 0x141ef99b0  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_dtor_hkMemoryResourceHandle {
// src: PC_PDB_2019 0x141ef99b0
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


namespace hkMemoryResourceHandle
{
	struct ExternalLink
	{
	public:
		hkStringPtr m_name;
		hkStringPtr m_value;

		~ExternalLink() {}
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
	void clearAndDeallocate();
};

// src: PC_PDB_2019 0x141ef99b0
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

// src: PC_PDB_2019 0x141ef99b0
template <typename T, typename A>
void hkArray<T, A>::clearAndDeallocate()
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

template hkArray<hkMemoryResourceHandle::ExternalLink, hkContainerHeapAllocator>::~hkArray();
}   // namespace ns_hkArray_dtor_hkMemoryResourceHandle

// @f4 0x141efa4b0  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hkMemoryResourceHandle_ExternalLink_clearAndDeallocate {

class hkStringPtr
{
public:
    ~hkStringPtr();
    const char* m_stringAndFlag;
};

struct hkMemoryResourceHandle
{
    struct ExternalLink
    {
        hkStringPtr m_memberName;
        hkStringPtr m_externalId;
    };
};

template <class T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };

    void _clearAndDeallocate(hkMemoryAllocator& alloc);

    T* m_data;                  // 0x00
    int m_size;                 // 0x08
    int m_capacityAndFlags;     // 0x0C
};

// src: PC_PDB_2019 0x141efa4b0
template <>
void hkArrayBase<hkMemoryResourceHandle::ExternalLink>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
    hkMemoryResourceHandle::ExternalLink* data = m_data;
    for (int i = m_size - 1; i >= 0; --i)
        data[i].~ExternalLink();
    m_size = 0;
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        alloc.bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(hkMemoryResourceHandle::ExternalLink));
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}
}   // namespace ns_hkArrayBase_hkMemoryResourceHandle_ExternalLink_clearAndDeallocate

// @f4 0x141efa9d0  Havok/common/base/container/array/hkarray.inl:90
namespace ns_hkArrayBase_hkMemoryResourceHandle_ExternalLink_clear {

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
    // src: PC_PDB_2019 0x141efa9d0
    void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

namespace hkMemoryResourceHandle { struct ExternalLink
{
    hkStringPtr m_string00;
    hkStringPtr m_string08;
};
}

template void hkArrayBase<hkMemoryResourceHandle::ExternalLink>::clear();
}   // namespace ns_hkArrayBase_hkMemoryResourceHandle_ExternalLink_clear

// @f4 0x141efac00  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_ExternalLink {
// src: PC_PDB_2019 0x141efac00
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


namespace hkMemoryResourceHandle
{
	struct ExternalLink
	{
	public:
		hkStringPtr m_name;
		hkStringPtr m_value;

		~ExternalLink() {}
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
	void clearAndDeallocate();
};

// src: PC_PDB_2019 0x141efac00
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

// src: PC_PDB_2019 0x141efac00
template <typename T, typename A>
void hkArray<T, A>::clearAndDeallocate()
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

template void hkArray<hkMemoryResourceHandle::ExternalLink, hkContainerHeapAllocator>::clearAndDeallocate();
}   // namespace ns_hkArray_clearAndDeallocate_ExternalLink
