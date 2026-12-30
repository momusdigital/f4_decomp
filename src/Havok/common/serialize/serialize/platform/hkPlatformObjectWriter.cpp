// Functions of Havok/common/serialize/serialize/platform/hkPlatformObjectWriter in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <windows.h>
#include "shared/GameObject.h"
#include "shared/Handler.h"
#include "shared/HkReferencedObject.h"
#include "shared/ThreadData.h"
#include "shared/hkObj.h"
#include "havok_base.h"
#include "types/hkStructureLayout.h"
#include "types/hkPlatformObjectWriter.h"

// @f4 0x141934e00  Havok/common/serialize/serialize/platform/hkPlatformObjectWriter.cpp:16
namespace ns_hkPlatformObjectWriter_Cache_ctor {
// src: PC_PDB_2019 0x141934e00 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)


struct hkPointerMap_void_const_void_hkContainerHeapAllo_3f5
{
    hkPointerMap_void_const_void_hkContainerHeapAllo_3f5() : unk00(0), unk08(0), unk0C((uint32_t)0xffffffff) {}

    uint64_t unk00;   // 00
    uint32_t unk08;   // 08
    uint32_t unk0C;   // 0C
};

struct hkPointerMap_hkClass_const_int_hkContainerHeapAl_e676
{
    hkPointerMap_hkClass_const_int_hkContainerHeapAl_e676() : unk00(0), unk08(0), unk0C((uint32_t)0xffffffff) {}

    uint64_t unk00;   // 00
    uint32_t unk08;   // 08
    uint32_t unk0C;   // 0C
};

struct hkArray_void_hkContainerHeapAllocator
{
    hkArray_void_hkContainerHeapAllocator() : unk00(0), unk08(0), unk0C((uint32_t)0x80000000) {}

    uint64_t unk00;   // 00
    uint32_t unk08;   // 08
    uint32_t unk0C;   // 0C
};

namespace hkPlatformObjectWriter {
class Cache : public hkReferencedObject
{
public:
    Cache();

    hkPointerMap_void_const_void_hkContainerHeapAllo_3f5 m_platformClassFromHostClass;   // 10 hkPointerMap<void const *,void *,hkContainerHeapAllocator>
    hkPointerMap_hkClass_const_int_hkContainerHeapAl_e676 m_platformClassComputed;   // 20 hkPointerMap<hkClass const *,int,hkContainerHeapAllocator>
    hkArray_void_hkContainerHeapAllocator m_allocations;   // 30 hkArray<void *,hkContainerHeapAllocator>
};
}


hkPlatformObjectWriter::Cache::Cache()
    : m_platformClassFromHostClass(), m_platformClassComputed(), m_allocations()
{
}
}   // namespace ns_hkPlatformObjectWriter_Cache_ctor

// @f4 0x141934f30  Havok/common/serialize/serialize/platform/hkPlatformObjectWriter.cpp:28
namespace ns_hkPlatformObjectWriter_Cache_get {
// Havok 2014.1: hkObjectCopier.h
class hkObjectCopier
{
	public:
		enum ObjectCopierFlagBits
		{
			FLAG_NONE = 0,
			FLAG_APPLY_DEFAULT_IF_SERIALIZE_IGNORED = 1,
			FLAG_RESPECT_SERIALIZE_IGNORED = 2
		};
		typedef hkFlags<ObjectCopierFlagBits, hkUint32> ObjectCopierFlags;
};

class hkTypeInfoRegistry;

// Havok 2014.1: hkDeepCopier.h
namespace hkDeepCopier
{
	typedef hkPointerMap<const void*, void*> CopyFromOriginal;

	void* __cdecl deepCopy( const void* dataIn, const hkClass& klassIn, CopyFromOriginal* copyFromOriginal,
		hkVtableClassRegistry* vtableClassRegistry = 0, hkTypeInfoRegistry* loadedObjectRegistry = 0,
		hkObjectCopier::ObjectCopierFlags flags = hkObjectCopier::FLAG_NONE );
}

// Havok 2014.1: hkStructureLayout.h
class hkStructureLayout
{
	public:
		void computeMemberOffsetsInplace( hkClass& klass, hkPointerMap<const hkClass*, int>& classesDone, hkBool32 recurse = true ) const;
};

// hkClass reflection data for hkClass itself (hkClassClass)
extern "C" const hkClass hkClassClass;

// Havok 2014.1: hkPlatformObjectWriter.h
class hkPlatformObjectWriter
{
	public:
		class Cache : public hkReferencedObject
		{
			public:
				virtual ~Cache();

				hkClass* get( const hkClass* klass, const hkStructureLayout& layout );

				hkPointerMap<const void*, void*> m_platformClassFromHostClass;
				hkPointerMap<const hkClass*, int> m_platformClassComputed;
				hkArray<void*> m_allocations;
		};
};

// src: PC_PDB_2019 0x141934f30
hkClass* hkPlatformObjectWriter::Cache::get( const hkClass* klass, const hkStructureLayout& layout )
{
	void* platformClass;
	if ( m_platformClassFromHostClass.get( klass, &platformClass ) == HK_SUCCESS )
	{
		return static_cast<hkClass*>( platformClass );
	}
	hkClass* k = static_cast<hkClass*>( hkDeepCopier::deepCopy( klass, hkClassClass, &m_platformClassFromHostClass ) );
	m_allocations.pushBack( k );
	layout.computeMemberOffsetsInplace( *k, m_platformClassComputed, true );
	return k;
}
}   // namespace ns_hkPlatformObjectWriter_Cache_get

// @f4 0x141935140  Havok/common/serialize/serialize/platform/hkPlatformObjectWriter.cpp:66
namespace ns_hkPlatformObjectWriter_dtor {
struct hkPlatformObjectWriter;

class hkObjectCopier;
struct hkPlatformObjectWriter
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    hkObjectCopier* m_copier; // +0x10
    void* m_cache; // +0x18
};

extern unsigned char hkBaseObject_vftable[];
extern unsigned char hkPlatformObjectWriter_vftable[];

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

void* hkPlatformObjectWriter_dtor(hkPlatformObjectWriter* apArg1)
{
    apArg1->m0 = hkPlatformObjectWriter_vftable;
    HkRemoveReference(apArg1->m_copier);
    if (apArg1->m_cache != 0)
    {
        HkRemoveReference(apArg1->m_cache);
    }
    apArg1->m0 = hkBaseObject_vftable;
    return hkBaseObject_vftable;
}
}   // namespace ns_hkPlatformObjectWriter_dtor

// @f4 0x141935400  Havok/common/serialize/serialize/platform/hkPlatformObjectWriter.cpp:114
namespace ns_hkPlatformObjectWriter_writeRaw {
// A one-word status value; zero means success.
struct hkResult
{
    int m_enum;
};


class hkPlatformObjectWriter
{
public:
    virtual void vf0();
    virtual void vf1();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual void writeObject();
    hkResult* writeRaw(hkResult* result, hkStreamWriter* writer, void const* data, int dataLen);
};

// src: PC_PDB_2019 0x141935400
hkResult* hkPlatformObjectWriter::writeRaw(hkResult* result, hkStreamWriter* writer, void const* data, int dataLen)
{
    result->m_enum = writer->write(data, dataLen) != dataLen;
    return result;
}
}   // namespace ns_hkPlatformObjectWriter_writeRaw

// @f4 0x141935440  Havok/common/serialize/serialize/platform/hkPlatformObjectWriter.cpp:121
// src: PC_PDB_2019 0x141935440


// Havok's object copier: it owns the layout the serializers ask it for.
class hkObjectCopier
{
public:
    unsigned char unknown_00[0x14]; // 0x00: copier state
    hkStructureLayout m_layout;     // 0x14
};


// The layout rules the writer's copier carries.
hkStructureLayout const& hkPlatformObjectWriter::getLayout() const
{
    return m_copier->m_layout;
}

// @f4 0x141935450
namespace ns_hkObjectWriter_ctor {
struct hkObjectWriter;

struct hkObjectWriter
{
    void* m0; // +0x0
    unsigned int m_memSizeAndRefCount; // +0x8
};

extern unsigned char hkObjectWriter_vftable[];

hkObjectWriter* hkObjectWriter_ctor(hkObjectWriter* apArg1)
{
    apArg1->m_memSizeAndRefCount = 0xffff0001;
    apArg1->m0 = hkObjectWriter_vftable;
    return apArg1;
}
}   // namespace ns_hkObjectWriter_ctor

// @f4 0x141935470
namespace ns_hkObjectWriter_dtor {
struct hkObjectWriter;

struct hkObjectWriter
{
    void* m0; // +0x0
};

extern unsigned char hkBaseObject_vftable[];

void* hkObjectWriter_dtor(hkObjectWriter* apArg1)
{
    apArg1->m0 = hkBaseObject_vftable;
    return hkBaseObject_vftable;
}
}   // namespace ns_hkObjectWriter_dtor

// @f4 0x141935480  Havok/common/serialize/serialize/platform/hkPlatformObjectWriter.h:26
namespace ns_hkPlatformObjectWriter_Cache_operator_new {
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

void hkPlatformObjectWriter_Cache_operator_new(unsigned long long nbytes)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(nbytes));
}
}   // namespace ns_hkPlatformObjectWriter_Cache_operator_new

// @f4 0x1419354b0  Havok/common/serialize/copier/hkObjectCopier.h:26
namespace ns_hkObjectCopier_operator_new {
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

void hkObjectCopier_operator_new(unsigned long long nbytes)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(nbytes));
}
}   // namespace ns_hkObjectCopier_operator_new

// @f4 0x1419354e0  Havok/common/serialize/serialize/platform/hkPlatformObjectWriter.h:26
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkPlatformObjectWriter_Cache_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}

// @f4 0x141935530  Havok/common/serialize/serialize/hkObjectWriter.h:18
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkObjectWriter_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}

// @f4 0x141935580  Havok/common/serialize/serialize/platform/hkPlatformObjectWriter.h:40
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkPlatformObjectWriter_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}

// @f4 0x1419355d0
namespace ns_hkPlatformObjectWriter_Cache_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkPlatformObjectWriter_Cache_dtor(void* self);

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
    hkPlatformObjectWriter_Cache_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x40 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkPlatformObjectWriter_Cache_scalar_deleting_dtor

// @f4 0x141935630
namespace ns_hkObjectWriter_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
extern unsigned long hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkObjectWriter : public hkReferencedObject {
public:
    virtual ~hkObjectWriter() {}
    void* hkObjectWriter_scalar_deleting_dtor(unsigned int flags);
};

// src: PC_PDB_2019 0x141935630 (hkObjectWriter::`vector deleting destructor')
void* hkObjectWriter::hkObjectWriter_scalar_deleting_dtor(unsigned int flags) {
    this->hkObjectWriter::~hkObjectWriter();
    if (flags & 1)
        hkObjectWriter::operator delete(this, sizeof(hkObjectWriter));
    return this;
}
}   // namespace ns_hkObjectWriter_scalar_deleting_dtor

// @f4 0x141935690
namespace ns_hkPlatformObjectWriter_scalar_deleting_dtor {
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);




extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;




extern void hkPlatformObjectWriter_dtor(hkReferencedObject* self);

void* hkPlatformObjectWriter_scalar_deleting_dtor(hkReferencedObject* self, unsigned int flags)
{
    hkPlatformObjectWriter_dtor(self);
    if (flags & 1)
    {
        hkReferencedObject::operator delete(self, 0x20);
    }
    return self;
}
}   // namespace ns_hkPlatformObjectWriter_scalar_deleting_dtor

// @f4 0x1419356f0  Havok/common/base/container/pointermap/hkpointermap.h:191
namespace ns_hkPointerMap_void_void_hkContainerHeapAllocator_get {
typedef unsigned __int64 hkUlong;







template<typename K, typename V, typename Allocator>
class hkPointerMap
{
public:
    // Looks key up; on success stores its value in out.
    // src: PC_PDB_2019 0x1419356f0
    hkResult get(K key, V* out) const
    {
        hkUlong tmp;
        if (m_map.get(hkUlong(key), &tmp) == HK_SUCCESS)
        {
            *out = V(tmp);
            return HK_SUCCESS;
        }
        return HK_FAILURE;
    }

    hkMap<hkUlong, hkUlong, hkMapOperations<hkUlong>, Allocator> m_map;
};

typedef const void* ConstVoidPtr;
typedef void* VoidPtr;

template hkResult hkPointerMap<ConstVoidPtr, VoidPtr, hkContainerHeapAllocator>::get(ConstVoidPtr key, VoidPtr* out) const;
}   // namespace ns_hkPointerMap_void_void_hkContainerHeapAllocator_get
