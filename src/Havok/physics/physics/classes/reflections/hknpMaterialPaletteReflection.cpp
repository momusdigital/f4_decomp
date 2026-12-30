// Functions of Havok/physics/physics/classes/reflections/hknpMaterialPaletteReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <new>
#include <stdint.h>
#include "shared/GameObject.h"
#include "shared/Handler.h"
#include "shared/ThreadData.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141e066e0  Havok/physics/physics/classes/reflections/hknpMaterialPaletteReflection.cpp:63
namespace ns_hknpMaterialPalette_staticClass {
extern unsigned char hknpMaterialPaletteClass[];

void* hknpMaterialPalette_staticClass()
{
    return hknpMaterialPaletteClass;
}
}   // namespace ns_hknpMaterialPalette_staticClass

// @f4 0x141e066f0  Havok/physics/physics/classes/reflections/hknpMaterialPaletteReflection.cpp:70
extern uint8_t hknpMaterialPalette_vftable;

void finishLoadedObjecthknpMaterialPalette(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &hknpMaterialPalette_vftable;
    }
}

// @f4 0x141e06710  Havok/physics/physics/classes/reflections/hknpMaterialPaletteReflection.cpp:76
namespace ns_cleanupLoadedObjecthknpMaterialPalette {
struct hknpMaterialPalette;

struct hknpMaterialPalette
{
    virtual void vf0(int);
};


void cleanupLoadedObjecthknpMaterialPalette(hknpMaterialPalette* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthknpMaterialPalette

// @f4 0x141e06720  Havok/physics/physics/classes/reflections/hknpMaterialPaletteReflection.cpp:80
namespace ns_getVtablehknpMaterialPalette {
extern unsigned char hknpMaterialPalette_vftable[];

void* getVtablehknpMaterialPalette()
{
    return hknpMaterialPalette_vftable;
}
}   // namespace ns_getVtablehknpMaterialPalette

// @f4 0x141e068f0
namespace ns_hknpMaterialPalette_dtor {
// src: Havok (hkMemoryAllocator)
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes) throw();
};

// hkContainerHeapAllocator::s_alloc
class hkContainerHeapAllocatorImpl : public hkMemoryAllocator
{
public:
    virtual ~hkContainerHeapAllocatorImpl();
};
extern hkContainerHeapAllocatorImpl hkContainerHeapAllocator_s_alloc;

// src: Havok (hkContainerHeapAllocator)
struct hkContainerHeapAllocator
{
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};




// src: Havok (hkArrayUtil::destruct)
namespace hkArrayUtil
{
    template <class T>
    __forceinline void destruct(T* t, int numElements)
    {
        for (int i = numElements - 1; i >= 0; --i)
            t[i].~T();
    }
}

// src: Havok (hkArray layout and flags)
template <class T, class Allocator>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3fffffff,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    __forceinline ~hkArray() { clearAndDeallocate(); }

    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    __forceinline void releaseMemory()
    {
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
            Allocator::get().bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(T));
    }

    __forceinline void clearAndDeallocate()
    {
        clear();
        releaseMemory();
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};


class hknpMaterial : public hkReferencedObject
{
};

// src: Havok (hknpMaterialDescriptor, 24 bytes)
struct hknpMaterialDescriptor
{
    hkStringPtr m_name;                   // 00
    hkRefPtr<hknpMaterial> m_material;    // 08
    unsigned short m_materialId;          // 10
};

// src: PC_PDB_2019 (class hknpMaterialPalette, 32 bytes)
class __declspec(novtable) hknpMaterialPalette : public hkReferencedObject
{
public:
    virtual ~hknpMaterialPalette() throw();

    hkArray<hknpMaterialDescriptor, hkContainerHeapAllocator> m_entries;  // 10
};

// src: PC_PDB_2019 0x141e068f0
hknpMaterialPalette::~hknpMaterialPalette() throw()
{
}
}   // namespace ns_hknpMaterialPalette_dtor

// @f4 0x141e069e0  Havok/physics/physics/dynamics/material/hknpMaterialPalette.h:26
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hknpMaterialPalette_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}

// @f4 0x141e06a30
namespace ns_hknpMaterialPalette_scalar_deleting_dtor {
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);




extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;




extern void hknpMaterialPalette_dtor(hkReferencedObject* self);

void* hknpMaterialPalette_scalar_deleting_dtor(hkReferencedObject* self, unsigned int flags)
{
    hknpMaterialPalette_dtor(self);
    if (flags & 1)
    {
        hkReferencedObject::operator delete(self, 0x20);
    }
    return self;
}
}   // namespace ns_hknpMaterialPalette_scalar_deleting_dtor

// @f4 0x142b114a0  Havok/physics/physics/classes/reflections/hknpMaterialPaletteReflection.cpp:60
namespace ns_init_hknpMaterialPaletteClass {
extern unsigned char hknpMaterialPalette_Members[];
extern unsigned char hkReferencedObjectClass_2[];
extern unsigned char hknpMaterialPaletteClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hknpMaterialPaletteClass()
{
    hkClass_ctor(hknpMaterialPaletteClass, "hknpMaterialPalette", hkReferencedObjectClass_2, 32, 0, 0, 0, 0, hknpMaterialPalette_Members, 1, 0, 0, 0, 0);
}
}   // namespace ns_init_hknpMaterialPaletteClass

// @f4 0x142b11510  Havok/physics/physics/classes/reflections/hknpMaterialPaletteReflection.cpp:102
extern const char* hknpMaterialPaletteTypeInfo;
extern const char* hknpMaterialPaletteTypeInfo_m_scopedName;
extern void* hknpMaterialPaletteTypeInfo_m_finishLoadedObjectFunction;
extern void* hknpMaterialPaletteTypeInfo_m_cleanupLoadedObjectFunction;
extern void* hknpMaterialPaletteTypeInfo_m_vtable;
extern unsigned __int64 hknpMaterialPaletteTypeInfo_m_size;
void* getVtablehknpMaterialPalette();
void finishLoadedObjecthknpMaterialPalette(void* apObject);
void cleanupLoadedObjecthknpMaterialPalette(void* apObject);

void init_hknpMaterialPaletteTypeInfo()
{
	void* pType = getVtablehknpMaterialPalette();
	hknpMaterialPaletteTypeInfo = "hknpMaterialPalette";
	hknpMaterialPaletteTypeInfo_m_scopedName = "!hknpMaterialPalette";
	hknpMaterialPaletteTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthknpMaterialPalette;
	hknpMaterialPaletteTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthknpMaterialPalette;
	hknpMaterialPaletteTypeInfo_m_vtable = pType;
	hknpMaterialPaletteTypeInfo_m_size = 0x20;
}
