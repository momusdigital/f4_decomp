// Functions of Havok/common/base/system/io/socket/hkSocket in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include <emmintrin.h>
#include <xmmintrin.h>
#include <intrin.h>
#include "shared/GameObject.h"
#include "shared/Handler.h"
#include "shared/ThreadData.h"
#include "shared/hkObj.h"
#include "types/hkSocket.h"

// @f4 0x1419976d0  Havok/common/base/system/io/socket/hkSocket.cpp:215
typedef void (*Callback1V)(uint64_t);
extern uint64_t hkSocket_s_platformGetAddressString;

void hkSocket_getAddress(uint64_t self,uint64_t hostOut,uint32_t *portOut)
{
  ((Callback1V)(hkSocket_s_platformGetAddressString))((uint64_t)(hostOut));
  *portOut = 0xffffffff;
  return;
}

// @f4 0x141997780  Havok/common/base/system/io/socket/hkSocket.cpp:172
namespace ns_hkSocket_ReaderAdapter_read {
struct hkSocket {
    virtual void unk00();
    virtual void unk08();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual void isOk();
    virtual void close();
    virtual int read(void* buffer, int count);
};

struct ReaderAdapter {
    uint64_t unk00;
    uint64_t unk08;
    hkSocket* m_socket;
};

int hkSocket_ReaderAdapter_read(ReaderAdapter* stream, void* buf, int nbytes)
{
    int written = 0;
    if (nbytes > 0) {
        do {
            int result = stream->m_socket->read((char*)buf + written, nbytes - written);
            written += result;
            if (result == 0)
                return written;
        } while (written < nbytes);
    }
    return nbytes;
}
}   // namespace ns_hkSocket_ReaderAdapter_read

// @f4 0x141997800  Havok/common/base/system/io/socket/hkSocket.cpp:188
namespace ns_hkSocket_ReaderAdapter_isOk {
struct Object;
struct hkSocket;

struct Object
{
    uint8_t pad0[0x10];
    hkSocket* m10; // +0x10
};

struct hkSocket
{
    virtual void vf0();
    virtual void vf1();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual void isOk(void*);
};


void* hkSocket_ReaderAdapter_isOk(Object* apArg1, void* apArg2)
{
    apArg1->m10->isOk(apArg2);
    return apArg2;
}
}   // namespace ns_hkSocket_ReaderAdapter_isOk

// @f4 0x141997830  Havok/common/base/system/io/socket/hkSocket.cpp:193
namespace ns_hkSocket_WriterAdapter_write {
struct hkSocket {
    virtual void unk00();
    virtual void unk08();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual void isOk();
    virtual void close();
    virtual void unk30();
    virtual int read(void* buffer, int count);
};

struct WriterAdapter {
    uint64_t unk00;
    uint64_t unk08;
    hkSocket* m_socket;
};

int hkSocket_WriterAdapter_write(WriterAdapter* stream, char* buf, int nbytes)
{
    int total = 0;
    if (nbytes > 0) {
        do {
            int read = stream->m_socket->read(buf + total, nbytes - total);
            total += read;
            if (read == 0)
                return total;
        } while (total < nbytes);
    }
    return nbytes;
}
}   // namespace ns_hkSocket_WriterAdapter_write

// @f4 0x1419978b0  Havok/common/base/system/io/socket/hkSocket.cpp:210
namespace ns_hkSocket_WriterAdapter_isOk {
struct Object;
struct hkSocket;

struct Object
{
    uint8_t pad0[0x10];
    hkSocket* m10; // +0x10
};

struct hkSocket
{
    virtual void vf0();
    virtual void vf1();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual void isOk(void*);
};


void* hkSocket_WriterAdapter_isOk(Object* apArg1, void* apArg2)
{
    apArg1->m10->isOk(apArg2);
    return apArg2;
}
}   // namespace ns_hkSocket_WriterAdapter_isOk

// @f4 0x1419978e0  Havok/common/base/system/io/socket/hkSocket.cpp:145
namespace ns_hkSocketCreate {
typedef uint64_t (*Callback2R)(uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);
extern void hkBsdSocket_ctor(uint64_t, uint64_t);

void hkSocketCreate(void)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
  value1 = ((Callback2R)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0x48));
  if (value1 == 0) {
    return;
  }
  hkBsdSocket_ctor((uint64_t)(value1), (uint64_t)(0xffffffffffffffff));
  return;
}
}   // namespace ns_hkSocketCreate

// @f4 0x1419979a0  Havok/common/base/system/io/platform/bsd/hkBsdSocket.h:17
namespace ns_hkBsdSocket_operator_new {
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

void hkBsdSocket_operator_new(unsigned long long nbytes)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(nbytes));
}
}   // namespace ns_hkBsdSocket_operator_new

// @f4 0x1419979d0  Havok/common/base/system/io/socket/hkSocket.h:100
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkSocket_ReaderAdapter_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}

// @f4 0x141997a20  Havok/common/base/system/io/socket/hkSocket.h:111
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkSocket_WriterAdapter_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}

// @f4 0x141997a70  Havok/common/base/system/io/socket/hkSocket.h:33
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkSocket_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}

// @f4 0x141997ac0
namespace ns_hkSocket_ReaderAdapter_scalar_deleting_dtor {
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
        uint32_t allocSize = (sz == 0xffff) ? 0x18 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkSocket_ReaderAdapter_scalar_deleting_dtor

// @f4 0x141997b20
namespace ns_hkSocket_WriterAdapter_scalar_deleting_dtor {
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
        uint32_t allocSize = (sz == 0xffff) ? 0x18 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkSocket_WriterAdapter_scalar_deleting_dtor

// @f4 0x141997b80
namespace ns_hkSocket_scalar_deleting_dtor {
extern void* hkBaseObject_vftable;
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern void* imp_TlsGetValue;

struct hkMemoryAllocator
{
    virtual void unk00();
    virtual void blockAlloc();
    virtual void blockFree(void* object, uint32_t size);
};

struct ThreadData
{
    char pad00[0x58];
    hkMemoryAllocator* allocator58;
};

struct hkSocket
{
    void* vtable00;
    char pad08[0x2];
    uint16_t size0a;
    char pad0c[0x4];
    void* vtable10;
    char pad18[0x10];
    void* vtable28;
};

hkSocket* hkSocket_scalar_deleting_dtor(hkSocket* object, uint8_t flags)
{
    void* vtable = &hkBaseObject_vftable;
    object->vtable28 = vtable;
    object->vtable10 = vtable;
    object->vtable00 = vtable;

    if (flags & 1)
    {
        uint32_t size = 0x40;
        if (object->size0a != 0xffff)
            size = object->size0a;

        ThreadData* threadData = (ThreadData*)((void* (*)(DWORD))imp_TlsGetValue)(hkMemoryRouter_s_memoryRouter);
        hkMemoryAllocator* allocator = threadData->allocator58;
        allocator->blockFree(object, size);
    }

    return object;
}
}   // namespace ns_hkSocket_scalar_deleting_dtor

// @f4 0x141997bf0  Havok/common/base/system/io/socket/hkSocket.h:56
namespace ns_hkSocket_asyncSelect {
struct Object;

struct Object
{
    int m0; // +0x0
};


Object* hkSocket_asyncSelect(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 1;
    return apArg2;
}
}   // namespace ns_hkSocket_asyncSelect

// @f4 0x141997c00  Havok/common/base/system/io/socket/hkSocket.h:59

// The base socket cannot be read from.
// src: PC_PDB_2019 0x141997c00
bool hkSocket::canRead()
{
    return false;
}
