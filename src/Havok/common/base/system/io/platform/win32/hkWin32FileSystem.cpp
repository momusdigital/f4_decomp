// Functions of Havok/common/base/system/io/platform/win32/hkWin32FileSystem in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <windows.h>
#include "shared/ByteBuffer.h"
#include "shared/GameObject.h"
#include "shared/Handler.h"
#include "shared/ThreadData.h"
#include "shared/hkObj.h"
#include "havok_base.h"

// @f4 0x1416dcfe0  Havok/common/base/system/io/platform/win32/hkWin32FileSystem.cpp:126
namespace ns_hkWin32FileSystem_openReader {
struct Data {
    void* payload;
    uint32_t unk08;
    int32_t code;
    uint8_t blockFree[0x80];
};

struct Context;
struct Object;

struct Container {
    Object* object;
};

class hkMemoryAllocator {
public:
    virtual void unk00();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void bufFree(void* data, uint32_t code);
};

extern hkMemoryAllocator hkContainerTempAllocator_s_alloc;

void hkStringBuf_ctor_char(Data* data, void* source);
void s_convertFileNameToNative(Data* data);
void* hkStdioStreamReader_open(void* ptr);
Object* hkFileSystem_handleFlags(Context* context, void* allocated, uint32_t flags);

Container* hkWin32FileSystem_openReader(Context* context, Container* container, void* name, uint32_t flags)
{
    Data sb;
    hkStringBuf_ctor_char(&sb, name);
    s_convertFileNameToNative(&sb);
    Object* object = hkFileSystem_handleFlags(context, hkStdioStreamReader_open(sb.payload), flags & 0xFFFFFFFEu);
    int32_t code = sb.code;
    sb.unk08 = 0;
    container->object = object;
    if (code >= 0)
    {
        hkMemoryAllocator* manager = &hkContainerTempAllocator_s_alloc;
        manager->bufFree(sb.payload, static_cast<uint32_t>(code) & 0x3fffffffu);
    }
    return container;
}
}   // namespace ns_hkWin32FileSystem_openReader

// @f4 0x1416dd130  Havok/common/base/system/io/platform/win32/hkWin32FileSystem.cpp:144
namespace ns_hkWin32FileSystem_remove {
struct Object;
struct hkMemoryAllocator;

struct Object
{
    void* m0;
};

struct hkMemoryAllocator
{
    virtual void vf0();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void* bufFree(void*, int);
};

struct StackObj20
{
    void* m0;
    int m8;
    int mc;
};

struct StackObj30
{
    void* m0;
    int m8;
    int mc;
    char m10[0x80];
};

extern "C" unsigned char hkContainerTempAllocator_s_alloc[];
extern "C" void hkStringBuf_ctor_char(void*);
extern "C" void s_convertFileNameToNative(void*);
extern "C" Object* hkUtf8_WideFromUtf8_ctor(void*, void*);
extern "C" __declspec(dllimport) int __stdcall DeleteFileW(void*);

int hkWin32FileSystem_remove()
{
    StackObj30 sb;
    StackObj20 wide;
    hkStringBuf_ctor_char(&sb);
    s_convertFileNameToNative(&sb);
    Object* result3 = hkUtf8_WideFromUtf8_ctor(&wide, sb.m0);
    int result4 = DeleteFileW(result3->m0);
    wide.m8 = 0;
    int result5 = result4 == 0;
    if (wide.mc >= 0)
    {
        ((hkMemoryAllocator*)hkContainerTempAllocator_s_alloc)->bufFree(wide.m0, (wide.mc & 0x3fffffff) + (wide.mc & 0x3fffffff));
    }
    wide.m0 = 0;
    wide.mc = (int32_t)0x80000000;
    sb.m8 = 0;
    if (sb.mc >= 0)
    {
        ((hkMemoryAllocator*)hkContainerTempAllocator_s_alloc)->bufFree(sb.m0, sb.mc & 0x3fffffff);
    }
    return result5;
}
}   // namespace ns_hkWin32FileSystem_remove

// @f4 0x1416dd1f0  Havok/common/base/system/io/platform/win32/hkWin32FileSystem.cpp:149
namespace ns_hkWin32FileSystem_mkdir {
struct StackObj20
{
    void* m0;
    int m8;
    int mc;
};

struct StackObj30
{
    void* m0;
    int m8;
    int mc;
    char m10[0x80];
};

struct Object;
struct hkMemoryAllocator;

struct Object
{
    void* m0;
};

struct hkMemoryAllocator
{
    virtual void vf0();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void bufFree(void*, int);
};

extern unsigned char hkContainerTempAllocator_s_alloc[];
extern "C" __declspec(dllimport) int __stdcall CreateDirectoryW(void*, int);
void s_convertFileNameToNative(void*);
void hkStringBuf_ctor_char(void*);
Object* hkUtf8_WideFromUtf8_ctor(void*, void*);

int hkWin32FileSystem_mkdir()
{
    StackObj30 sb;
    StackObj20 tmp2;
    hkStringBuf_ctor_char(&sb);
    s_convertFileNameToNative(&sb);
    Object* result3 = hkUtf8_WideFromUtf8_ctor(&tmp2, sb.m0);
    int result4 = CreateDirectoryW(result3->m0, 0) == 0;
    tmp2.m8 = 0;
    if (tmp2.mc >= 0)
    {
        ((hkMemoryAllocator*)hkContainerTempAllocator_s_alloc)->bufFree(tmp2.m0, (tmp2.mc & 0x3fffffff) + (tmp2.mc & 0x3fffffff));
    }
    tmp2.m0 = 0;
    tmp2.mc = 0x80000000;
    sb.m8 = 0;
    if (sb.mc >= 0)
    {
        ((hkMemoryAllocator*)hkContainerTempAllocator_s_alloc)->bufFree(sb.m0, sb.mc & 0x3fffffff);
    }
    return result4;
}
}   // namespace ns_hkWin32FileSystem_mkdir

// @f4 0x1416dd520  Havok/common/base/system/io/platform/win32/hkWin32FileSystem.cpp:265
namespace ns_hkWin32FileSystem_createIterator {
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern const char Win32Impl_vftable;
extern "C" void* (*imp_TlsGetValue)(uint32_t index);

struct ThreadContext {
    uint8_t unk00[0x58];
    void* allocator;
};

struct AllocatorVtable {
    void* unk00;
    void* (*unk08)(void* allocator, uint32_t size);
};

struct Allocator {
    AllocatorVtable* vtable;
};

struct Win32Impl {
    void* vtable;
    uint32_t status;
    uint8_t unk0c[4];
    void* owner;
    void* m_top_m_stringAndFlag;
    void* m_wildcard_m_stringAndFlag;
    void* m_handle;
};

void hkStringPtr_ctor_char(void* dest, const void* source);

void* hkWin32FileSystem_createIterator(void* owner, Win32Impl** out, const void* top, const void* wildcard)
{
    ThreadContext* context = (ThreadContext*)imp_TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Allocator* allocator = (Allocator*)context->allocator;
    Win32Impl* impl = (Win32Impl*)allocator->vtable->unk08(allocator, 0x30);

    if (impl)
    {
        impl->status = 0xffff0001;
        impl->vtable = (void*)&Win32Impl_vftable;
        impl->owner = owner;
        hkStringPtr_ctor_char(&impl->m_top_m_stringAndFlag, top);
        hkStringPtr_ctor_char(&impl->m_wildcard_m_stringAndFlag, wildcard);
        impl->m_handle = 0;
        *out = impl;
    }
    else
    {
        *out = 0;
    }

    return out;
}
}   // namespace ns_hkWin32FileSystem_createIterator

// @f4 0x1416dd5d0  Havok/common/base/system/io/platform/win32/hkWin32FileSystem.cpp:85
void hkStringBuf_replace(void*, unsigned char, unsigned char, int);

void s_convertFileNameToNative(void* apArg1)
{
    hkStringBuf_replace(apArg1, 0x2f, 0x5c, 1);
}

// @f4 0x1416dd5f0  Havok/common/base/system/io/platform/win32/hkWin32FileSystem.cpp:102
uint64_t s_combineHiLoDwords(uint32_t high, uint32_t low)
{
    return ((uint64_t)high << 32) + low;
}

// @f4 0x1416dd610  Havok/common/base/system/io/platform/win32/hkWin32FileSystem.cpp:107
uint64_t s_convertWindowsFiletimeToUnixTime(uint32_t high, uint32_t low)
{
    uint64_t value = ((uint64_t)high << 32) + 0xfe624e212ac18000ull + low;
    return value * 100;
}

// @f4 0x1416dd800  Havok/common/base/system/io/platform/win32/hkWin32FileSystem.cpp:206
extern uint8_t Win32Impl_vftable[];
extern void hkStringPtr_ctor_char(uint64_t, uint64_t);

uint64_t * Win32Impl_ctor(uint64_t *self,uint64_t fs,uint64_t top,uint64_t wildcard)
{
  self[2] = fs;
  *(uint32_t *)(self + 1) = 0xffff0001;
  *self = reinterpret_cast<uint64_t>(Win32Impl_vftable);
  hkStringPtr_ctor_char((uint64_t)(self + 3), (uint64_t)(top));
  hkStringPtr_ctor_char((uint64_t)(self + 4), (uint64_t)(wildcard));
  self[5] = 0;
  return self;
}

// @f4 0x1416dd860  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_wchar_t_hkContainerTempAllocator_dtor {

class hkContainerTempAllocator
{
public:
	virtual void Unknown00();
	virtual void blockAlloc();
	virtual void blockFree();
	virtual void bufAlloc();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerTempAllocator hkContainerTempAllocator_s_alloc;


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

// src: PC_PDB_2019 0x1416dd860
template <typename T, typename A>
hkArray<T, A>::~hkArray()
{
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerTempAllocator& alloc = hkContainerTempAllocator_s_alloc;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * 2);
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

// src: PC_PDB_2019 0x1416dd860
template <typename T, typename A>
void hkArray<T, A>::clearAndDeallocate()
{
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerTempAllocator& alloc = hkContainerTempAllocator_s_alloc;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * 2);
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

template hkArray<wchar_t, hkContainerTempAllocator>::~hkArray();
}   // namespace ns_hkArray_wchar_t_hkContainerTempAllocator_dtor

// @f4 0x1416dd8e0
namespace ns_hkUtf8_Utf8FromWide_dtor {
// addr: 0x1416dd8e0
// src: reasoned from disassembly

class hkMemoryAllocator {
public:
    virtual void unk00();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void bufFree(void* block, uint32_t bytes);
};

extern hkMemoryAllocator hkContainerTempAllocator_s_alloc;

void hkUtf8_Utf8FromWide_dtor(ByteBuffer* buffer)
{
    int32_t count = buffer->count;
    buffer->field08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff);
        hkMemoryAllocator* allocator = &hkContainerTempAllocator_s_alloc;
        allocator->bufFree(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace ns_hkUtf8_Utf8FromWide_dtor

// @f4 0x1416dd940
namespace ns_hkUtf8_WideFromUtf8_dtor {
// src: PC_PDB_2019 0x1416dd940
class hkContainerTempAllocator
{
public:
	virtual void Unknown00();
	virtual void blockAlloc();
	virtual void blockFree();
	virtual void bufAlloc();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerTempAllocator hkContainerTempAllocator_s_alloc;

namespace hkUtf8
{
	class WideFromUtf8
	{
	public:
		void* m_data;
		int m_size;
		int m_capacityAndFlags;

		~WideFromUtf8();
	};
}

hkUtf8::WideFromUtf8::~WideFromUtf8()
{
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerTempAllocator& alloc = hkContainerTempAllocator_s_alloc;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * 2);
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}
}   // namespace ns_hkUtf8_WideFromUtf8_dtor

// @f4 0x1416dd9a0  Havok/common/base/system/io/platform/win32/hkWin32FileSystem.cpp:250
namespace ns_Win32Impl_dtor {
struct Win32Impl
{
    const void* vtable;
    uint64_t unk08;
    uint64_t m_fs;
    uint64_t m_top;
    uint64_t m_wildcard;
    void* m_handle;
};

extern const char Win32Impl_vftable;
extern const char hkBaseObject_vftable;
extern void (*imp_FindClose)(void* handle);

void hkStringPtr_dtor(void* object);

void Win32Impl_dtor(Win32Impl* object)
{
    object->vtable = &Win32Impl_vftable;

    void* handle = object->m_handle;
    if (handle != 0 && handle != INVALID_HANDLE_VALUE)
        imp_FindClose(handle);

    hkStringPtr_dtor(&object->m_wildcard);
    hkStringPtr_dtor(&object->m_top);

    object->vtable = &hkBaseObject_vftable;
}
}   // namespace ns_Win32Impl_dtor

// @f4 0x1416dd9f0  Havok/common/base/system/io/filesystem/hkFileSystem.h:180
namespace ns_hkFileSystem_Iterator_Impl_operator_new {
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

void hkFileSystem_Iterator_Impl_operator_new(unsigned long long nbytes)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(nbytes));
}
}   // namespace ns_hkFileSystem_Iterator_Impl_operator_new

// @f4 0x1416dda20  Havok/common/base/system/io/filesystem/hkFileSystem.h:180
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkFileSystem_Iterator_Impl_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}

// @f4 0x1416ddaa0
namespace ns_hkFileSystem_Iterator_Impl_scalar_deleting_dtor {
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
}   // namespace ns_hkFileSystem_Iterator_Impl_scalar_deleting_dtor

// @f4 0x1416ddb00
namespace ns_Win32Impl_scalar_deleting_dtor {
extern "C" __declspec(dllimport) int __stdcall FindClose(void*);extern void* Win32Impl_vftable[];struct Part{void* field0;void hkStringPtr_dtor();};
extern unsigned hkMemoryRouter_s_memoryRouter;extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned);
struct hkMemoryAllocator{virtual void v0();virtual void blockAlloc();virtual void Notify(void*,unsigned);};struct ThreadData{void* field0;void* field8;void* field10;void* field18;void* field20;void* field28;void* field30;void* field38;void* field40;void* field48;void* field50;hkMemoryAllocator* callback;};extern void* hkBaseObject_vftable[];struct Win32Impl{void* vtable;unsigned short field08,size;unsigned field0c;void* field10;Part a;Part b;void* handle;Win32Impl* Win32Impl_scalar_deleting_dtor(unsigned);};Win32Impl* Win32Impl::Win32Impl_scalar_deleting_dtor(unsigned flags){vtable=Win32Impl_vftable;if((size_t)handle-1<=(size_t)-3)FindClose(handle);b.hkStringPtr_dtor();a.hkStringPtr_dtor();vtable=hkBaseObject_vftable;if(flags&1){unsigned bytes=size==0xffff?0x30:size;ThreadData* thread=(ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);thread->callback->Notify(this,bytes);}return this;}
}   // namespace ns_Win32Impl_scalar_deleting_dtor

// @f4 0x1416ddb90  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_wchar_t_clearAndDeallocate {
typedef unsigned short Element;

struct hkMemoryAllocator
{
    virtual void slot0();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void ReturnMemory(void*, unsigned);
};
struct Array
{
    Element* data;
    int count;
    unsigned capacity;
    void hkArrayBase_wchar_t_clearAndDeallocate(hkMemoryAllocator* allocator);
};
// src: New Vegas Havok array clear and deallocate reference.
void Array::hkArrayBase_wchar_t_clearAndDeallocate(hkMemoryAllocator* alloc)
{
    count = 0;
    if ((capacity & 0x80000000) == 0)
        alloc->ReturnMemory(data, (capacity & 0x3fffffff) * 2);
    data = 0;
    capacity = 0x80000000;
}
}   // namespace ns_hkArrayBase_wchar_t_clearAndDeallocate

// @f4 0x1416ddef0  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_wchar_t_hkContainerTempAllocator_clearAndDeallocate {
extern "C" extern const void* hkContainerTempAllocator_s_alloc[];

struct hkArray48 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

void hkArray_wchar_t_hkContainerTempAllocator_clearAndDeallocate(hkArray48* self) {
    self->m_size = 0;
    if (self->m_capacityAndFlags >= 0) {
        hkMemoryAllocator* alloc = (hkMemoryAllocator*)hkContainerTempAllocator_s_alloc;
        alloc->bufFree(self->m_data, (self->m_capacityAndFlags & 0x3fffffff) * 2);
    }
    self->m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
}
}   // namespace ns_hkArray_wchar_t_hkContainerTempAllocator_clearAndDeallocate
