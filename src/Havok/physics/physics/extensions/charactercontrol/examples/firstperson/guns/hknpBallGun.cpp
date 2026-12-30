// Functions of Havok/physics/physics/extensions/charactercontrol/examples/firstperson/guns/hknpBallGun in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include <cstdint>
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include "shared/GameObject.h"
#include "shared/Handler.h"
#include "shared/ThreadData.h"
#include "shared/hkObj.h"
#include "havok_base.h"
#include "hknpCollisionTypes.h"
#include "types/hknpActivationMode.h"

// @f4 0x141f8b310  Havok/physics/physics/extensions/charactercontrol/examples/firstperson/guns/hknpBallGun.cpp:189
extern "C" void hknpWorld_removeBodies(void*, void*, int, int);

struct hknpWorld
{
};

struct hknpBodyQueue
{
    int* m0;
    int m8;
    int mc;
    uint8_t pad10[4];
    int m14;
};

struct hknpBallBody
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5(int, hknpWorld*);
};

struct hknpBallGun
{
    void reset(hknpWorld* world);

    uint8_t pad0[0x28];
    hknpBallBody** m_listeners_m_data;
    int m_listeners_m_size;
    uint8_t pad34[0x3c];
    hknpBodyQueue* m_addedBodyIds;
};

void hknpBallGun::reset(hknpWorld* world)
{
    hknpBodyQueue* queue = m_addedBodyIds;
    if (queue->m14 == 0)
        return;

    int bodyId;
    do
    {
        bodyId = queue->m0[queue->mc];
        ++queue->mc;
        if (queue->mc == queue->m8)
            queue->mc = 0;
        --queue->m14;

        int lastBody = m_listeners_m_size - 1;
        int64_t bodyIndex = lastBody;
        if (lastBody >= 0)
        {
            do
            {
                hknpBallBody* body = m_listeners_m_data[bodyIndex];
                body->vf5(bodyId, world);
                --bodyIndex;
            } while (bodyIndex >= 0);
        }

        hknpWorld_removeBodies(world, &bodyId, 1, hknpActivationMode::ACTIVATE);
        queue = m_addedBodyIds;
    } while (queue->m14 != 0);
}

// @f4 0x141f8b3c0  Havok/common/base/memory/router/hkMemoryRouter.h:320
namespace ns_hkAllocateChunk_hknpBodyId {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

extern uint32_t hkMemoryRouter_s_memoryRouter;

class hkMemoryAllocator
{
public:
    virtual void unknown000();
    virtual int* blockAlloc(int size);
};

struct ThreadLocalStorage
{
    uint8_t unknown000[0x58];
    hkMemoryAllocator* Pool_staminaPair_pPrev;
};

int* hkAllocateChunk_hknpBodyId(int numberOfObjects, int cl)
{
    ThreadLocalStorage* storage = (ThreadLocalStorage*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    return storage->Pool_staminaPair_pPrev->blockAlloc(numberOfObjects * 4);
}
}   // namespace ns_hkAllocateChunk_hknpBodyId

// @f4 0x141f8b3f0  Havok/common/base/memory/router/hkMemoryRouter.h:327
namespace ns_hkDeallocateChunk_hknpBodyId {
extern uint32_t hkMemoryRouter_s_memoryRouter;

class hkMemoryAllocator
{
public:
    virtual void unknown000();
    virtual void blockAlloc();
    virtual void blockFree(int* address, uint32_t size);
};

struct ThreadData
{
    uint8_t unknown000[0x58];
    hkMemoryAllocator* allocator;
};

void hkDeallocateChunk_hknpBodyId(int* ptr, int numberOfObjects, int cl)
{
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    hkMemoryAllocator* allocator = data->allocator;
    allocator->blockFree(ptr, numberOfObjects * 4);
}
}   // namespace ns_hkDeallocateChunk_hknpBodyId

// @f4 0x141f8b430  Havok/common/base/container/queue/hkqueue.inl:16
namespace ns_hkQueue_hknpBodyId_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
};


Object* hkQueue_hknpBodyId_ctor(Object* apArg1)
{
    apArg1->m0 = 0;
    apArg1->m8 = 0;
    apArg1->m10 = 0;
    return apArg1;
}
}   // namespace ns_hkQueue_hknpBodyId_ctor

// @f4 0x141f8b450
class hknpFirstPersonGun {
public:
    struct SweepSphereOut {
        SweepSphereOut();
    };
};

// src: PC_PDB_2019 0x141f8b450
hknpFirstPersonGun::SweepSphereOut::SweepSphereOut() {
}

// @f4 0x141f8b460  Havok/common/base/container/queue/hkqueue.inl:34
namespace ns_hkQueue_hknpBodyId_dtor {
struct Object
{
    void* data;
    uint32_t size;
};

struct TlsHolder
{
    char unk00[0x58];
    void* unk58;
};

struct Vtable
{
    void* pad00;
    void* pad08;
    void (*unk10)(void* self, void* data, uint32_t bytes);
};

extern DWORD hkMemoryRouter_s_memoryRouter;

void hkQueue_hknpBodyId_dtor(Object* array)
{
    uint32_t count = array->size;
    if (count == 0)
        return;

    void* data = array->data;
    TlsHolder* holder = (TlsHolder*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    void* target = holder->unk58;
    Vtable* vt = *(Vtable**)target;
    vt->unk10(target, data, count * 4);
}
}   // namespace ns_hkQueue_hknpBodyId_dtor

// @f4 0x141f8b4b0  Havok/common/base/container/queue/hkqueue.h:22
namespace ns_hkQueue_hknpBodyId_operator_new {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hkQueue_hknpBodyId_operator_new(void)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
                     ((Callback2V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0x18));
  return;
}
}   // namespace ns_hkQueue_hknpBodyId_operator_new

// @f4 0x141f8b4e0  Havok/common/base/container/queue/hkqueue.h:22
namespace ns_hkQueue_hknpBodyId_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);



extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;


void hkQueue_hknpBodyId_operator_delete(void* p)
{
    if (p)
    {
        hkMemoryRouter& router = hkMemoryRouter::getInstance();
        router.heap().blockFree(p, 0x18);
    }
}
}   // namespace ns_hkQueue_hknpBodyId_operator_delete

// @f4 0x141f8b520  Havok/physics/physics/extensions/charactercontrol/examples/firstperson/guns/hknpBallGun.h:22
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hknpBallGun_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}

// @f4 0x141f8b590
namespace ns_hkQueue_hknpBodyId_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkQueue_hknpBodyId_dtor(void* self);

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
    hkQueue_hknpBodyId_dtor(self);
    if ((flags & 1) && self) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, 0x18);
    }
    return self;
}
}   // namespace ns_hkQueue_hknpBodyId_scalar_deleting_dtor

// @f4 0x141f8b5e0
namespace ns_hknpBallGun_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hknpBallGun_dtor(void* self);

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
    hknpBallGun_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x90 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hknpBallGun_scalar_deleting_dtor

// @f4 0x141f8b670  Havok/common/base/container/queue/hkqueue.inl:154
// Havok 2014.1 hknpTypes.h
struct hknpBodyIdBaseDiscriminant;


// Havok 2014.1 hkQueue.h / hkQueue.inl

template <typename T>
class hkQueue
{
public:
	void setCapacity(int n);
	void enqueue(const T& element);

private:
	inline void increaseCapacity()
	{
		if (m_capacity == 0)
		{
			setCapacity(8);
		}
		else
		{
			setCapacity(m_capacity * 2);
		}
	}

	T* m_data;
	int m_capacity;
	int m_head;
	int m_tail;
	int m_elementsInUse;
};

// src: PC_PDB_2019 0x141f8b670
template <>
void hkQueue<hknpBodyId>::enqueue(const hknpBodyId& element)
{
	if (m_elementsInUse >= m_capacity)
	{
		increaseCapacity();
	}

	if (m_tail == m_capacity)
	{
		m_tail = 0;
	}

	m_data[m_tail++] = element;

	m_elementsInUse++;
}

// @f4 0x141f8b710  Havok/physics/physics/extensions/charactercontrol/examples/firstperson/guns/hknpFirstPersonGun.h:94
// Empty stub: returns immediately without touching any state.
void hknpFirstPersonGun_initGun() {
}

// @f4 0x141f8b720  Havok/common/base/container/queue/hkqueue.inl:42
namespace ns_hkQueue_hknpBodyId_isEmpty {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x14];
    int m14; // +0x14
};

struct Object2
{
    unsigned char m0; // +0x0
};


Object2* hkQueue_hknpBodyId_isEmpty(Object* apArg1, Object2* apArg2)
{
    apArg2->m0 = (apArg1->m14 == 0);
    return apArg2;
}
}   // namespace ns_hkQueue_hknpBodyId_isEmpty

// @f4 0x141f8b730  Havok/common/base/container/queue/hkqueue.inl:84
namespace ns_hkQueue_hknpBodyId_releaseMemory {
struct Object;
struct Object2;
struct hkMemoryAllocator;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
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
extern "C" __declspec(dllimport) Object2* __stdcall TlsGetValue(int);

void hkQueue_hknpBodyId_releaseMemory(Object* apArg1)
{
    int value3 = apArg1->m8;
    if (apArg1->m8 != 0)
    {
        int value = apArg1->m8;
        void* value2 = apArg1->m0;
        TlsGetValue(hkMemoryRouter_s_memoryRouter)->m58->blockFree(value2, value * 4);
        value3 = value;
    }
}
}   // namespace ns_hkQueue_hknpBodyId_releaseMemory

// @f4 0x141f8b780  Havok/common/base/container/queue/hkqueue.inl:94
namespace ns_hkQueue_hknpBodyId_setCapacity {
struct hkMemoryAllocator {
    virtual void Unk_00();
    virtual __int64 blockAlloc(int);
};
struct VObject2 {
    virtual void Unk_00();
    virtual void blockAlloc();
    virtual void blockFree(__int64, int);
};
typedef __int64 (*Callback)(int);

extern unsigned char imp_TlsGetValue[];
extern unsigned char hkMemoryRouter_s_memoryRouter[];
void hkString_memCpy(__int64, __int64, int);

void hkQueue_hknpBodyId_setCapacity(__int64 obj, int n)
{
    unsigned int value3;
    unsigned int value4;
    unsigned int value5;
    __int64 value6;
    __int64 value7;
    unsigned int value8;
    unsigned int value9;
    __int64 value10;
    unsigned int value11;
    __int64 value12;
    __int64 value13;
    unsigned int value14;
    unsigned int value15;
    unsigned int value16;
    unsigned int value17;
    __int64 value18;
    unsigned int value2 = *(int*)(obj + 8);
    if ((int)value2 < (int)(unsigned int)n) {
        value3 = *(int*)hkMemoryRouter_s_memoryRouter;
        value4 = value2 + value2;
        value5 = (int)value4 >= (int)(unsigned int)n ? value4 : n;
        value6 = ((hkMemoryAllocator*)*(__int64*)((char*)((Callback)*(__int64*)imp_TlsGetValue)((int)value3) + 0x58))->blockAlloc((int)(value5 << 2));
        if (value6 != 0) {
            value7 = *(__int64*)obj;
            if (value7 != 0) {
                value8 = *(int*)(obj + 0x14);
                if (value8 != 0) {
                    value9 = *(int*)(obj + 0x10);
                    value10 = *(int*)(obj + 0xc);
                    if ((int)value9 <= (int)(unsigned int)value10) {
                        value11 = *(int*)(obj + 8) - (unsigned int)value10;
                        hkString_memCpy(value6, value7 + (value10 << 2), value11 << 2);
                        value12 = *(__int64*)obj;
                        value13 = value6 + ((__int64)(int)value11 << 2);
                        value14 = value9 << 2;
                    } else {
                        value12 = value7 + (value10 << 2);
                        value14 = value8 << 2;
                        value13 = value6;
                    }
                    hkString_memCpy(value13, value12, value14);
                }
                value15 = *(int*)(obj + 0x14);
                *(int*)(obj + 0xc) = 0;
                *(int*)(obj + 0x10) = value15;
            }
        }
        value16 = *(int*)(obj + 8);
        if (value16 != 0) {
            value17 = *(int*)hkMemoryRouter_s_memoryRouter;
            value18 = *(__int64*)obj;
            ((VObject2*)*(__int64*)((char*)((Callback)*(__int64*)imp_TlsGetValue)((int)value17) + 0x58))->blockFree(value18, (int)(value16 << 2));
        }
        *(__int64*)obj = value6;
        *(int*)(obj + 8) = value5;
    }
}
}   // namespace ns_hkQueue_hknpBodyId_setCapacity

// @f4 0x141f8b890  Havok/physics/physics/extensions/charactercontrol/examples/firstperson/guns/hknpFirstPersonGun.h:100
// Empty stub: returns immediately without touching any state.
void hknpFirstPersonGun_stepGun() {
}
