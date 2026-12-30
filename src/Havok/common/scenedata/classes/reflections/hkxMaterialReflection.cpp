// Functions of Havok/common/scenedata/classes/reflections/hkxMaterialReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include <intrin.h>
#include <stdint.h>
#include <cstdint>
#include "shared/GameObject.h"
#include "shared/Handler.h"
#include "shared/ThreadData.h"
#include "shared/ValueBuffer.h"
#include "shared/hkRefObj.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "types/hkClass.h"
#include "types/hkClassEnum.h"
#include "types/hkCustomAttributes.h"

// @f4 0x141a97be0  Havok/common/scenedata/classes/reflections/hkxMaterialReflection.cpp:175
// Empty stub: returns immediately without touching any state.
void finishLoadedObjecthkxMaterialTextureStage() {
}

// @f4 0x141a97bf0  Havok/common/scenedata/classes/reflections/hkxMaterialReflection.cpp:181
namespace ns_cleanupLoadedObjecthkxMaterialTextureStage {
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
}   // namespace ns_cleanupLoadedObjecthkxMaterialTextureStage

// @f4 0x141a97c60  Havok/common/scenedata/classes/reflections/hkxMaterialReflection.cpp:227
// Empty stub: returns immediately without touching any state.
void finishLoadedObjecthkxMaterialProperty() {
}

// @f4 0x141a97c70  Havok/common/scenedata/classes/reflections/hkxMaterialReflection.cpp:233
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthkxMaterialProperty() {
}

// @f4 0x141a97c80  Havok/common/scenedata/classes/reflections/hkxMaterialReflection.cpp:320
extern void* hkxMaterial_vftable;

void hkStringPtr_ctor_hkFinishLoadedObjectFlag(void* ptr);

void finishLoadedObjecthkxMaterial(void* self)
{
    if (self != 0)
    {
        *(void**)self = &hkxMaterial_vftable;
        hkStringPtr_ctor_hkFinishLoadedObjectFlag((char*)self + 0x20);
    }
}

// @f4 0x141a97cb0  Havok/common/scenedata/classes/reflections/hkxMaterialReflection.cpp:326
namespace ns_cleanupLoadedObjecthkxMaterial {
struct hkxMaterial;

struct hkxMaterial
{
    virtual void vf0(int);
};


void cleanupLoadedObjecthkxMaterial(hkxMaterial* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkxMaterial

// @f4 0x141a97cc0  Havok/common/scenedata/classes/reflections/hkxMaterialReflection.cpp:330
namespace ns_getVtablehkxMaterial {
extern "C" void hkStringPtr_ctor_hkFinishLoadedObjectFlag(void* self, int flag);
extern "C" char hkxMaterial_vftable;

struct hkObj
{
    void* m_vtable;
    char m_pad[0x20];
    char m_rest[0xb0];
};

// src: PC_PDB_2019 0x141a97cc0
void* getVtablehkxMaterial()
{
    hkObj u;
    u.m_vtable = &hkxMaterial_vftable;
    hkStringPtr_ctor_hkFinishLoadedObjectFlag((char*)&u + 0x20, 0);
    return u.m_vtable;
}
}   // namespace ns_getVtablehkxMaterial

// @f4 0x141a97d00  Havok/common/base/container/array/hkArrayUtil.inl:66
namespace ns_hkArrayUtil_destruct_hkxMaterial_TextureStage {
// hkArrayUtil_destruct_hkxMaterial_TextureStage: destroys a run of 16-byte entries that each hold a reference-counted object pointer, from the last
// to the first, releasing each reference (the out-of-line copy of the SDK's hkArrayUtil::destruct for such entries).
// Written after the Havok 2014.1.0 SDK headers (hkArrayUtil, hkRefPtr, hkReferencedObject, hkBaseObject), whose
// HK_FORCE_INLINE is __forceinline on this compiler; private stand-ins of those classes until include/ has them.


// src: Havok 2014.1.0 SDK, Common/Base/Object/hkReferencedObject.h and .inl



// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArrayUtil.h and .inl (the class-type overload)
struct hkArrayUtil
{
    template <class T>
    static void hkArrayUtil_destruct_hkxMaterial_TextureStage(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
            t[i].~T();
    }
};

struct Entry
{
    hkRefPtr<hkReferencedObject> object;
    uint8_t unknown008[0x8];
};

template void hkArrayUtil::hkArrayUtil_destruct_hkxMaterial_TextureStage<Entry>(Entry* t, int n);
}   // namespace ns_hkArrayUtil_destruct_hkxMaterial_TextureStage

// @f4 0x141a97d80  Havok/common/base/container/array/hkArrayUtil.inl:66
namespace ns_hkArrayUtil_destruct_hkRefPtr_hkxMaterial {
// hkArrayUtil_destruct_hkRefPtr_hkxMaterial: destroys a run of reference-counted object pointers from the last to the first, releasing each
// reference (the out-of-line copy of the SDK's hkArrayUtil::destruct for hkRefPtr elements).
// Written after the Havok 2014.1.0 SDK headers (hkArrayUtil, hkRefPtr, hkReferencedObject, hkBaseObject), whose
// HK_FORCE_INLINE is __forceinline on this compiler; private stand-ins of those classes until include/ has them.


// src: Havok 2014.1.0 SDK, Common/Base/Object/hkReferencedObject.h and .inl



// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArrayUtil.h and .inl (the class-type overload)
struct hkArrayUtil
{
    template <class T>
    static void hkArrayUtil_destruct_hkRefPtr_hkxMaterial(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
            t[i].~T();
    }
};

template void hkArrayUtil::hkArrayUtil_destruct_hkRefPtr_hkxMaterial<hkRefPtr<hkReferencedObject> >(hkRefPtr<hkReferencedObject>* t, int n);
}   // namespace ns_hkArrayUtil_destruct_hkRefPtr_hkxMaterial

// @f4 0x141a97ee0  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hkxMaterial_Property_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x140060630 (twin 0x141a97ee0)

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
}   // namespace ns_hkArray_hkxMaterial_Property_hkContainerHeapAllocator_dtor

// @f4 0x141a97f40  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hkxMaterial_TextureStage_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x141a97f40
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

class hkReferencedObject
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void getClassType();
	virtual void DeleteThis() const;

	union
	{
		mutable volatile long m_memSizeAndRefCount;
		struct
		{
			unsigned short m_refCount;
			unsigned short m_memSize;
		};
	};

	void removeReference() const
	{
		if (m_memSize == 0)
			return;
		for (;;)
		{
			long old = m_memSizeAndRefCount;
			long value = (long)((((unsigned int)old - 1) ^ (unsigned int)old) & 0xFFFF) ^ old;
			if (_InterlockedCompareExchange(&m_memSizeAndRefCount, value, old) == old)
			{
				if ((unsigned short)value == 0)
					DeleteThis();
				break;
			}
		}
	}
};

struct Elem
{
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

// src: PC_PDB_2019 0x141a97f40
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
}   // namespace ns_hkArray_hkxMaterial_TextureStage_hkContainerHeapAllocator_dtor

// @f4 0x141a98010  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hkRefPtr_hkxMaterial_hkContainerHeapAllocator_dtor {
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

class hkxMaterial : public hkReferencedObject
{
};

// src: PC_PDB_2019 0x141a98010
template <>
hkArray<hkRefPtr<hkxMaterial>, hkContainerHeapAllocator>::~hkArray()
{
    clearAndDeallocate();
}
}   // namespace ns_hkArray_hkRefPtr_hkxMaterial_hkContainerHeapAllocator_dtor

// @f4 0x141a98110
namespace ns_hkxMaterial_TextureStage_dtor {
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
}   // namespace ns_hkxMaterial_TextureStage_dtor

// @f4 0x141a981b0  Havok/common/scenedata/material/hkxMaterial.h:114
namespace ns_hkxMaterial_TextureStage_operator_delete {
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

void hkxMaterial_TextureStage_operator_delete(void* p, uint64_t __formal)
{
    hkReferencedObject::operator delete(p, __formal);
}
}   // namespace ns_hkxMaterial_TextureStage_operator_delete

// @f4 0x141a981f0  Havok/common/scenedata/material/hkxMaterial.h:27
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkxMaterial_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}

// @f4 0x141a98240
namespace ns_hkRefPtr_hkxMaterial_scalar_deleting_dtor {
// src: PC_PDB_2019 0x141a98240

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
}   // namespace ns_hkRefPtr_hkxMaterial_scalar_deleting_dtor

// @f4 0x141a982b0
namespace ns_hkxMaterial_TextureStage_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long hkMemoryRouter_s_memoryRouter;     // hkMemoryRouter::s_memoryRouter (TLS index)




struct TextureStage
{
    ~TextureStage()
    {
        if (m_texture)
            m_texture->removeReference();
        m_texture = 0;
    }

    void operator delete(void* p, size_t nbytes)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, (int)nbytes);
    }

    // src: PC_PDB_2019 0x141a982b0
    void* hkxMaterial_TextureStage_scalar_deleting_dtor(uint32_t flags);

    hkReferencedObject* m_texture;  // 0x00
    int m_usageHint;                // 0x08
    int m_tcoordChannel;            // 0x0c
};

void* TextureStage::hkxMaterial_TextureStage_scalar_deleting_dtor(uint32_t flags)
{
    this->~TextureStage();
    if (flags & 1)
        operator delete(this, sizeof(*this));
    return this;
}
}   // namespace ns_hkxMaterial_TextureStage_scalar_deleting_dtor

// @f4 0x141a98340
namespace ns_hkxMaterial_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
extern unsigned long hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)
class hkMemoryRouter {
public:
    static hkMemoryRouter& getInstance() { return *static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter)); }
    hkMemoryAllocator& heap() { return *m_heap; }
    uint64_t unk00;
    uint64_t m_stack_m_impl;
    uint64_t unk10;
    uint64_t m_stack_m_cur;
    uint64_t m_stack_m_end;
    uint64_t m_stack_m_firstNonLifoEnd;
    uint64_t m_stack_m_cachedEmptySlab;
    uint64_t m_stack_m_slabAllocator;
    uint64_t m_stack_m_largeAllocator;
    uint64_t m_stack_m_internalAllocator;
    uint64_t m_temp;
    hkMemoryAllocator* m_heap;   // 58
};
class hkReferencedObject : public hkBaseObject {
public:
    virtual ~hkReferencedObject() {}
    uint16_t m_referenceCount;
    uint16_t m_memSizeAndFlags;   // 0a
    uint32_t pad0c;
};
class hkxMaterial : public hkReferencedObject {
public:
    virtual ~hkxMaterial();
    uint8_t m_state[0xd0];
    static void operator delete(void* p, size_t nbytes) {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, b->m_memSizeAndFlags == 0xffff ? static_cast<int>(nbytes) : b->m_memSizeAndFlags);
    }
    void* hkxMaterial_scalar_deleting_dtor(unsigned int flags);   // scalar deleting destructor (unnamed)
};

// unnamed vector deleting destructor of hkxMaterial (sizeof == 0xe0)
void* hkxMaterial::hkxMaterial_scalar_deleting_dtor(unsigned int flags) {
    this->hkxMaterial::~hkxMaterial();
    if (flags & 1)
        hkxMaterial::operator delete(this, sizeof(hkxMaterial));
    return this;
}
}   // namespace ns_hkxMaterial_scalar_deleting_dtor

// @f4 0x141a983a0  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hkxMaterial_Property_clearAndDeallocate {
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

void hkArrayBase_hkxMaterial_Property_clearAndDeallocate(ValueBuffer* buffer, hkMemoryAllocator* alloc)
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
}   // namespace ns_hkArrayBase_hkxMaterial_Property_clearAndDeallocate

// @f4 0x141a98400  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hkxMaterial_TextureStage_clearAndDeallocate {
// src: PC_PDB_2019 0x141a98400
// hkArrayBase<hkxMaterial::TextureStage>::_clearAndDeallocate
// Destroys the elements of the array, releases its storage through the allocator
// and leaves the array empty with the "do not deallocate" flag set.

typedef unsigned int hkUint32;

// Every Havok reference counted object stores its memory size and its reference count
// in one 32-bit word: the size in the high half, the count in the low half.
class hkReferencedObject
{
public:
    hkReferencedObject() : m_memSizeAndRefCount(0xFFFF0001) {}
    virtual ~hkReferencedObject() {}

    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;

    void removeReference() const;

protected:
    virtual void deleteThisReferencedObject() const;

private:
    mutable hkUint32 m_memSizeAndRefCount;
};

__forceinline void hkReferencedObject::removeReference() const
{
    if (((m_memSizeAndRefCount >> 16) & 0xFFFF) == 0)
    {
        return;
    }

    hkUint32 oldValue;
    hkUint32 newValue;
    do
    {
        oldValue = m_memSizeAndRefCount;
        newValue = (oldValue & 0xFFFF0000) | (((oldValue & 0xFFFF) - 1) & 0xFFFF);
    } while ((hkUint32)_InterlockedCompareExchange((long*)&m_memSizeAndRefCount, (long)newValue, (long)oldValue) != oldValue);

    if ((newValue & 0xFFFF) == 0)
    {
        deleteThisReferencedObject();
    }
}

// Owning pointer to a reference counted object.
template <typename T>
class hkRefPtr
{
public:
    __forceinline hkRefPtr() : m_ptr(0) {}

    __forceinline ~hkRefPtr()
    {
        removeReference();
        m_ptr = 0;
    }

private:
    __forceinline void removeReference() const
    {
        if (m_ptr)
        {
            m_ptr->removeReference();
        }
    }

    T* m_ptr;
};

namespace hkxMaterial
{
    // One texture stage of a material: a reference to its texture plus usage tags.
    struct TextureStage
    {
        hkRefPtr<hkReferencedObject> m_texture;
        hkUint32 m_usage;
        hkUint32 m_padding;
    };
}


class hkArrayUtil
{
public:
    template <typename T>
    static __forceinline void destruct(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
        {
            t[i].~T();
        }
    }
};

template <typename T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF,
        FLAG_MASK = 0xC0000000,
        DONT_DEALLOCATE_FLAG = (int)0x80000000
    };

    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    void _clearAndDeallocate(hkMemoryAllocator& allocator);

    __forceinline int getCapacity() const
    {
        return m_capacityAndFlags & CAPACITY_MASK;
    }

protected:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <typename T>
void hkArrayBase<T>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
    clear();

    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
    {
        int numBytes = getCapacity() * (int)sizeof(T);
        alloc.bufFree(m_data, numBytes);
    }

    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}

template void hkArrayBase<hkxMaterial::TextureStage>::_clearAndDeallocate(hkMemoryAllocator& allocator);
}   // namespace ns_hkArrayBase_hkxMaterial_TextureStage_clearAndDeallocate

// @f4 0x141a984d0  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hkRefPtr_hkxMaterial_clearAndDeallocate {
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

    void _clearAndDeallocate(hkMemoryAllocator& alloc);
};

// src: PC_PDB_2019 0x141a984d0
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
}   // namespace ns_hkArrayBase_hkRefPtr_hkxMaterial_clearAndDeallocate

// @f4 0x141a985b0  Havok/common/base/container/array/hkarray.inl:90
namespace ns_hkArrayBase_hkxMaterial_TextureStage_clear {

namespace hkxMaterial
{
	struct TextureStage
	{
		hkReferencedObject* m_ptr;
		char m_pad[8];

		~TextureStage()
		{
			if (m_ptr != 0)
				m_ptr->removeReference();
			m_ptr = 0;
		}
	};
}

template <typename T>
class hkArrayBase
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	void clear();
};

// src: PC_PDB_2019 0x141a985b0
template <typename T>
void hkArrayBase<T>::clear()
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
}

template class hkArrayBase<hkxMaterial::TextureStage>;
}   // namespace ns_hkArrayBase_hkxMaterial_TextureStage_clear

// @f4 0x141a98660  Havok/common/base/container/array/hkarray.inl:90
namespace ns_hkArrayBase_hkRefPtr_hkxMaterial_clear {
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

// src: PC_PDB_2019 0x141a98660
void hkArrayBase::clear() {
    hkRefPtr* p = m_data;
    for (int i = m_size - 1; i >= 0; --i) {
        p[i].~hkRefPtr();
    }
    m_size = 0;
}
}   // namespace ns_hkArrayBase_hkRefPtr_hkxMaterial_clear

// @f4 0x141a98710  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_hkxMaterial_Property_hkContainerHeapAllocator_clearAndDeallocate {
// src: PC_PDB_2019 0x140060630 (twin 0x141a98710)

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
}   // namespace ns_hkArray_hkxMaterial_Property_hkContainerHeapAllocator_clearAndDeallocate

// @f4 0x141a98770  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_hkxMaterial {
// src: PC_PDB_2019 0x141a98770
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

class hkReferencedObject
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void getClassType();
	virtual void DeleteThis() const;

	union
	{
		mutable volatile long m_memSizeAndRefCount;
		struct
		{
			unsigned short m_refCount;
			unsigned short m_memSize;
		};
	};

	void removeReference() const
	{
		if (m_memSize == 0)
			return;
		for (;;)
		{
			long old = m_memSizeAndRefCount;
			long value = (long)((((unsigned int)old - 1) ^ (unsigned int)old) & 0xFFFF) ^ old;
			if (_InterlockedCompareExchange(&m_memSizeAndRefCount, value, old) == old)
			{
				if ((unsigned short)value == 0)
					DeleteThis();
				break;
			}
		}
	}
};

struct Elem
{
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

// src: PC_PDB_2019 0x141a98770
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
}   // namespace ns_hkArray_clearAndDeallocate_hkxMaterial

// @f4 0x141a98840  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_hkRefPtr_hkxMaterial_hkContainerHeapAllocator_clearAndDeallocate {
struct hkMemoryAllocator;

struct hkMemoryAllocatorVtbl
{
    void* slots[4];
    void (*bufFree)(hkMemoryAllocator* self, void* p, int numBytes);   // 0x20
};

struct hkMemoryAllocator
{
    hkMemoryAllocatorVtbl* vtbl;
    void bufFree(void* p, int numBytes) { vtbl->bufFree(this, p, numBytes); }
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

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

class hkxMaterial : public hkReferencedObject
{
};

struct hkRefPtr_hkxMaterial
{
    ~hkRefPtr_hkxMaterial()
    {
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = 0;
    }
    hkxMaterial* m_pntr;
};

struct hkArray_hkRefPtr_hkxMaterial
{
    enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };

    void hkArray_hkRefPtr_hkxMaterial_hkContainerHeapAllocator_clearAndDeallocate();

    hkRefPtr_hkxMaterial* m_data;   // 0x00
    int m_size;                     // 0x08
    int m_capacityAndFlags;         // 0x0C
};

void hkArray_hkRefPtr_hkxMaterial::hkArray_hkRefPtr_hkxMaterial_hkContainerHeapAllocator_clearAndDeallocate()
{
    hkRefPtr_hkxMaterial* data = m_data;
    for (int i = m_size - 1; i >= 0; --i)
        data[i].~hkRefPtr_hkxMaterial();
    m_size = 0;
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        hkContainerHeapAllocator_s_alloc.bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(hkRefPtr_hkxMaterial));
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}
}   // namespace ns_hkArray_hkRefPtr_hkxMaterial_hkContainerHeapAllocator_clearAndDeallocate

// @f4 0x142ae9d20  Havok/common/scenedata/classes/reflections/hkxMaterialReflection.cpp:265
extern uint64_t hkxMaterialUVMappingAlgorithmEnum;
extern uint64_t hkxMaterial_Members_11_m_enum;
extern uint64_t hkxMaterialTransparencyEnum;
extern uint64_t hkxMaterial_Members_14_m_enum;

// src: REASONED; Copies two static values in order.
void init_hkxMaterial_Members() {
    hkxMaterial_Members_11_m_enum = hkxMaterialUVMappingAlgorithmEnum;
    hkxMaterial_Members_14_m_enum = hkxMaterialTransparencyEnum;
}

// @f4 0x142ae9d40  Havok/common/scenedata/classes/reflections/hkxMaterialReflection.cpp:310
extern unsigned char hkxMaterialEnums[];
extern unsigned char hkxMaterial_Default[];
extern unsigned char hkxMaterial_Members[];
extern unsigned char hkxAttributeHolderClass[];
extern unsigned char hkxMaterialClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, void*, int64_t, int, uint32_t);

void init_hkxMaterialClass()
{
    hkClass_ctor(hkxMaterialClass, "hkxMaterial", hkxAttributeHolderClass, 224, 0, 0, hkxMaterialEnums, 4, hkxMaterial_Members, 17, hkxMaterial_Default, 0, 0, 5);
}

// @f4 0x142ae9dc0  Havok/common/scenedata/classes/reflections/hkxMaterialReflection.cpp:217
extern const char hkxMaterial_PropertyClass_Members[];
extern unsigned char hkxMaterialPropertyClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, const char*, uint32_t, int64_t, int64_t, int, int);

void init_hkxMaterialPropertyClass()
{
    hkClass_ctor(hkxMaterialPropertyClass, "hkxMaterialProperty", 0, 8, 0, 0, 0, 0, hkxMaterial_PropertyClass_Members, 2, 0, 0, 0, 0);
}

// @f4 0x142ae9e20  Havok/common/scenedata/classes/reflections/hkxMaterialReflection.cpp:165
namespace ns_init_hkxMaterialTextureStageClass {
struct hkClassMember;

extern hkClass hkxMaterialTextureStageClass;
extern hkClassMember hkxMaterial_TextureStageClass_Members;
extern const uint8_t hkxMaterialTextureStage_Default[];

void hkClass_ctor(hkClass* type, const char* name, const hkClass* parent, int objectSize, const hkClass** interfaces,
                   int interfaceCount, const hkClassEnum* enums, int enumCount, const hkClassMember* members,
                   int memberCount, const void* defaults, const hkCustomAttributes* attributes, uint32_t flags,
                   uint32_t version);

// Static initializer: builds the reflection class of hkxMaterialTextureStage.
void init_hkxMaterialTextureStageClass()
{
    hkClass_ctor(&hkxMaterialTextureStageClass, "hkxMaterialTextureStage", 0, 0x10, 0, 0, 0, 0, &hkxMaterial_TextureStageClass_Members, 3, hkxMaterialTextureStage_Default, 0, 0,
                  1);
}
}   // namespace ns_init_hkxMaterialTextureStageClass

// @f4 0x142ae9e90  Havok/common/scenedata/classes/reflections/hkxMaterialReflection.cpp:352
extern const void* hkxMaterialTypeInfo;
extern const void* hkxMaterialTypeInfo_m_scopedName;
extern void (*hkxMaterialTypeInfo_m_finishLoadedObjectFunction)();
extern void (*hkxMaterialTypeInfo_m_cleanupLoadedObjectFunction)();
extern void* hkxMaterialTypeInfo_m_vtable;
extern unsigned __int64 hkxMaterialTypeInfo_m_size;
extern char str_hkxMaterial[];
extern char str_hkxMaterial_2[];
void* getVtablehkxMaterial();
void finishLoadedObjecthkxMaterial();
void cleanupLoadedObjecthkxMaterial();

void init_hkxMaterialTypeInfo()
{
	void* pResult = getVtablehkxMaterial();
	hkxMaterialTypeInfo = str_hkxMaterial;
	hkxMaterialTypeInfo_m_scopedName = str_hkxMaterial_2;
	hkxMaterialTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkxMaterial;
	hkxMaterialTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkxMaterial;
	hkxMaterialTypeInfo_m_vtable = pResult;
	hkxMaterialTypeInfo_m_size = 0xe0;
}

// @f4 0x142ae9ef0  Havok/common/scenedata/classes/reflections/hkxMaterialReflection.cpp:127
extern uint64_t hkxMaterialTextureTypeEnum;
extern uint64_t hkxMaterial_TextureStageClass_Members_1_m_enum;

void init_hkxMaterial_TextureStageClass_Members()
{
    hkxMaterial_TextureStageClass_Members_1_m_enum = hkxMaterialTextureTypeEnum;
}
