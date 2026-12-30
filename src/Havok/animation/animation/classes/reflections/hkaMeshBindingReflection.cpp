// Functions of Havok/animation/animation/classes/reflections/hkaMeshBindingReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x1419b39a0  Havok/animation/animation/classes/reflections/hkaMeshBindingReflection.cpp:69
void finishLoadedObjecthkaMeshBindingMapping()
{
}

// @f4 0x1419b39b0  Havok/animation/animation/classes/reflections/hkaMeshBindingReflection.cpp:75
namespace ns_cleanupLoadedObjecthkaMeshBindingMapping {
// src: PC_PDB_2019 0x1419b39b0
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
extern hkContainerTempAllocator hkContainerTempAllocator_s_alloc;

class Unnamed;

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

// src: PC_PDB_2019 0x1419b39b0
template <typename T, typename A>
hkArray<T, A>::~hkArray()
{
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * 2);
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

// src: PC_PDB_2019 0x1419b39b0
template <typename T, typename A>
void hkArray<T, A>::clearAndDeallocate()
{
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * 2);
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

template void hkArray<Unnamed, hkContainerHeapAllocator>::clearAndDeallocate();
}   // namespace ns_cleanupLoadedObjecthkaMeshBindingMapping

// @f4 0x1419b3a20  Havok/animation/animation/classes/reflections/hkaMeshBindingReflection.cpp:128
// Same code as 0x1414d8440 (matched). Original name unknown.

void hkaMeshBinding_ctor(void* apThis);

void finishLoadedObjecthkaMeshBinding(void* apThis)
{
	if (apThis)
		hkaMeshBinding_ctor(apThis);
}

// @f4 0x1419b3a40  Havok/animation/animation/classes/reflections/hkaMeshBindingReflection.cpp:134
namespace ns_cleanupLoadedObjecthkaMeshBinding {
// Same code as 0x14174c600 (matched). Original name unknown.

struct hkaMeshBinding;

struct hkaMeshBinding
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkaMeshBinding(hkaMeshBinding* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkaMeshBinding

// @f4 0x1419b3a50  Havok/animation/animation/classes/reflections/hkaMeshBindingReflection.cpp:138
extern "C" void* hkaMeshBinding_ctor(void* object, int flags);  // src: PC_PDB_2019 0x141a69cc0

void* getVtablehkaMeshBinding()  // src: PC_PDB_2019 0x1419b3a50
{
    struct MeshBindingBuffer
    {
        void* vtablePtr;
        char reserved[0x40];
    };

    MeshBindingBuffer instance;
    hkaMeshBinding_ctor(&instance, 0);
    return instance.vtablePtr;
}

// @f4 0x1419b3a80
namespace ns_hkaMeshBinding_Mapping_dtor {
// src: PC_PDB_2019 0x1419b3a80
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
extern hkContainerTempAllocator hkContainerTempAllocator_s_alloc;

class Unnamed;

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

// src: PC_PDB_2019 0x1419b3a80
template <typename T, typename A>
hkArray<T, A>::~hkArray()
{
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * 2);
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

// src: PC_PDB_2019 0x1419b3a80
template <typename T, typename A>
void hkArray<T, A>::clearAndDeallocate()
{
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * 2);
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

template void hkArray<Unnamed, hkContainerHeapAllocator>::clearAndDeallocate();
}   // namespace ns_hkaMeshBinding_Mapping_dtor

// @f4 0x1419b3b00  Havok/animation/animation/deform/skinning/hkaMeshBinding.h:36
namespace ns_hkaMeshBinding_Mapping_operator_delete {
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

void hkaMeshBinding_Mapping_operator_delete(void* p, uint64_t __formal)
{
    hkReferencedObject::operator delete(p, __formal);
}
}   // namespace ns_hkaMeshBinding_Mapping_operator_delete

// @f4 0x1419b3b40
namespace ns_hkaMeshBinding_Mapping_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t index);

extern uint32_t hkMemoryRouter_s_memoryRouter;

class hkMemoryAllocator
{
public:
    virtual void* blockAlloc(int bytes);
    virtual void blockFree(void* block, int bytes);
    virtual void* bufAlloc(int& bytes);
    virtual void* bufRealloc(void* block, int oldBytes, int& newBytes);
    virtual void bufFree(void* block, int bytes);
    static hkMemoryAllocator& get();
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
inline hkMemoryAllocator& hkMemoryAllocator::get() { return hkContainerHeapAllocator_s_alloc; }



struct hkArrayShort
{
    ~hkArrayShort()
    {
        m_size = 0;
        if (m_capacityAndFlags >= 0)
            hkMemoryAllocator::get().bufFree(m_data, (m_capacityAndFlags & 0x3fffffff) * (int)sizeof(short));
        m_data = 0;
        m_capacityAndFlags = 0x80000000;
    }
    short* m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct Mapping
{
    ~Mapping() {}
    void operator delete(void* p, size_t)
    {
        if (p) hkMemoryRouter::getInstance().heap().blockFree(p, 0x10);
    }
    hkArrayShort m_mapping;
    void* hkaMeshBinding_Mapping_scalar_deleting_dtor(uint32_t flags);
};

// src: PC_PDB_2019 0x1419b3b40
void* Mapping::hkaMeshBinding_Mapping_scalar_deleting_dtor(uint32_t flags)
{
    this->~Mapping();
    if (flags & 1)
        operator delete(this, sizeof(*this));
    return this;
}
}   // namespace ns_hkaMeshBinding_Mapping_scalar_deleting_dtor

// @f4 0x142ae4ab0  Havok/animation/animation/classes/reflections/hkaMeshBindingReflection.cpp:118
extern unsigned char hkaMeshBindingClass_Members[];
extern unsigned char hkReferencedObjectClass_2[];
extern unsigned char hkaMeshBindingClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hkaMeshBindingClass()
{
    hkClass_ctor(hkaMeshBindingClass, "hkaMeshBinding", hkReferencedObjectClass_2, 80, 0, 0, 0, 0, hkaMeshBindingClass_Members, 6, 0, 0, 0, 3);
}

// @f4 0x142ae4b20  Havok/animation/animation/classes/reflections/hkaMeshBindingReflection.cpp:59
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;

extern hkClass hkaMeshBindingMappingClass;
extern hkClassMember const hkaMeshBinding_MappingClass_Members[];

// Constructs an hkClass in place (Havok reflection: name, parent, size, interfaces, enums, members, defaults,
// attributes, flags, version).
void hkClass_ctor(hkClass* cls, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                   const hkClass* const* implementedInterfaces, int numImplementedInterfaces,
                   const hkClassEnum* declaredEnums, int numDeclaredEnums,
                   const hkClassMember* declaredMembers, int numDeclaredMembers,
                   const void* defaults, const hkCustomAttributes* attributes, uint32_t flags, uint32_t version);

// src: string in the exe ("hkaMeshBindingMapping"); named like the bound hkClassInit_ siblings
void hkClassInit_hkaMeshBindingMapping()
{
    hkClass_ctor(&hkaMeshBindingMappingClass, "hkaMeshBindingMapping", 0, 0x10, 0, 0, 0, 0, hkaMeshBinding_MappingClass_Members, 1, 0, 0, 0, 0);
}

// @f4 0x142ae4b80  Havok/animation/animation/classes/reflections/hkaMeshBindingReflection.cpp:160
namespace ns_init_hkaMeshBindingTypeInfo {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

void* getVtablehkaMeshBinding();
void finishLoadedObjecthkaMeshBinding();
void cleanupLoadedObjecthkaMeshBinding();

extern const char* hkaMeshBindingTypeInfo;
extern const char* hkaMeshBindingTypeInfo_m_scopedName;
extern void (*hkaMeshBindingTypeInfo_m_finishLoadedObjectFunction)();
extern void (*hkaMeshBindingTypeInfo_m_cleanupLoadedObjectFunction)();
extern void* hkaMeshBindingTypeInfo_m_vtable;
extern uint64_t hkaMeshBindingTypeInfo_m_size;

void init_hkaMeshBindingTypeInfo()
{
    void* parent = getVtablehkaMeshBinding();
    hkaMeshBindingTypeInfo_m_size = 0x50;
    hkaMeshBindingTypeInfo = "hkaMeshBinding";
    hkaMeshBindingTypeInfo_m_scopedName = "!hkaMeshBinding";
    hkaMeshBindingTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkaMeshBinding;
    hkaMeshBindingTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkaMeshBinding;
    hkaMeshBindingTypeInfo_m_vtable = parent;
}
}   // namespace ns_init_hkaMeshBindingTypeInfo
