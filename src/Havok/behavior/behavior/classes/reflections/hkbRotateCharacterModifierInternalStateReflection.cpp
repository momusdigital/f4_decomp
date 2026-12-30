// Functions of Havok/behavior/behavior/classes/reflections/hkbRotateCharacterModifierInternalStateReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <cstdint>
#include <intrin.h>
#include "shared/GameObject.h"
#include "shared/Handler.h"
#include "shared/ThreadData.h"
#include "shared/hkObj.h"

// @f4 0x141de6210  Havok/behavior/behavior/classes/reflections/hkbRotateCharacterModifierInternalStateReflection.cpp:66
namespace ns_finishLoadedObjecthkbRotateCharacterModifierInternalState {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t hkbRotateCharacterModifierInternalState_vftable;

void finishLoadedObjecthkbRotateCharacterModifierInternalState(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &hkbRotateCharacterModifierInternalState_vftable;
    }
}
}   // namespace ns_finishLoadedObjecthkbRotateCharacterModifierInternalState

// @f4 0x141de6230  Havok/behavior/behavior/classes/reflections/hkbRotateCharacterModifierInternalStateReflection.cpp:72
namespace ns_cleanupLoadedObjecthkbRotateCharacterModifierInternalState {
// Same code as 0x14174c600 (matched). Original name unknown.

struct hkbRotateCharacterModifierInternalState;

struct hkbRotateCharacterModifierInternalState
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbRotateCharacterModifierInternalState(hkbRotateCharacterModifierInternalState* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkbRotateCharacterModifierInternalState

// @f4 0x141de6240  Havok/behavior/behavior/classes/reflections/hkbRotateCharacterModifierInternalStateReflection.cpp:76
extern unsigned char hkbRotateCharacterModifierInternalState_vftable[];

void* getVtablehkbRotateCharacterModifierInternalState()
{
    return hkbRotateCharacterModifierInternalState_vftable;
}

// @f4 0x141de6250  Havok/behavior/behavior/modifier/rotatecharacter/hkbRotateCharacterModifierInternalState.h:29
namespace ns_hkbRotateCharacterModifierInternalState_ctor_hkFinishLoadedObjectFlag {
struct hkbRotateCharacterModifierInternalState;

struct hkbRotateCharacterModifierInternalState
{
    void* m0; // +0x0
};

extern unsigned char hkbRotateCharacterModifierInternalState_vftable[];

hkbRotateCharacterModifierInternalState* hkbRotateCharacterModifierInternalState_ctor_hkFinishLoadedObjectFlag(hkbRotateCharacterModifierInternalState* apArg1)
{
    apArg1->m0 = hkbRotateCharacterModifierInternalState_vftable;
    return apArg1;
}
}   // namespace ns_hkbRotateCharacterModifierInternalState_ctor_hkFinishLoadedObjectFlag

// @f4 0x141de6260
namespace ns_hkbRotateCharacterModifierInternalState_dtor {
struct hkbRotateCharacterModifierInternalState;

struct hkbRotateCharacterModifierInternalState
{
    void* m0; // +0x0
};

extern unsigned char hkBaseObject_vftable[];

void* hkbRotateCharacterModifierInternalState_dtor(hkbRotateCharacterModifierInternalState* apArg1)
{
    apArg1->m0 = hkBaseObject_vftable;
    return hkBaseObject_vftable;
}
}   // namespace ns_hkbRotateCharacterModifierInternalState_dtor

// @f4 0x141de6270  Havok/behavior/behavior/modifier/rotatecharacter/hkbRotateCharacterModifierInternalState.h:24
class hkbRotateCharacterModifierInternalState {
public:
    static void * operator new(unsigned __int64, void *);
};

void * hkbRotateCharacterModifierInternalState::operator new(unsigned __int64, void * arg1)
{
    return arg1;
}

// @f4 0x141de6280  Havok/behavior/behavior/modifier/rotatecharacter/hkbRotateCharacterModifierInternalState.h:24
namespace ns_hkbRotateCharacterModifierInternalState_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkbRotateCharacterModifierInternalState_operator_delete(GameObject* p, uint64_t nbytes)
{
    uint16_t stored = p->storedIndex;
    if (stored != 0xffff)
        nbytes = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(p, (unsigned int)nbytes);
}
}   // namespace ns_hkbRotateCharacterModifierInternalState_operator_delete

// @f4 0x141de62d0
namespace ns_hkbRotateCharacterModifierInternalState_scalar_deleting_dtor {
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
}   // namespace ns_hkbRotateCharacterModifierInternalState_scalar_deleting_dtor

// @f4 0x142afebf0  Havok/behavior/behavior/classes/reflections/hkbRotateCharacterModifierInternalStateReflection.cpp:56
extern unsigned char hkbRotateCharacterModifierInternalStateClass_Members[];
extern unsigned char hkReferencedObjectClass_2[];
extern unsigned char hkbRotateCharacterModifierInternalStateClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkbRotateCharacterModifierInternalStateClass()
{
    hkClass_ctor(hkbRotateCharacterModifierInternalStateClass, "hkbRotateCharacterModifierInternalState", hkReferencedObjectClass_2, 24, 0, 0, 0, 0, hkbRotateCharacterModifierInternalStateClass_Members, 1, 0, 0, 0, 0);
}

// @f4 0x142afec60  Havok/behavior/behavior/classes/reflections/hkbRotateCharacterModifierInternalStateReflection.cpp:98
namespace ns_init_hkbRotateCharacterModifierInternalStateTypeInfo {
extern const char* hkbRotateCharacterModifierInternalStateTypeInfo;
extern const char* hkbRotateCharacterModifierInternalStateTypeInfo_m_scopedName;
extern void* hkbRotateCharacterModifierInternalStateTypeInfo_m_finishLoadedObjectFunction;
extern void* hkbRotateCharacterModifierInternalStateTypeInfo_m_cleanupLoadedObjectFunction;
extern void* hkbRotateCharacterModifierInternalStateTypeInfo_m_vtable;
extern unsigned __int64 hkbRotateCharacterModifierInternalStateTypeInfo_m_size;
void* getVtablehkbRotateCharacterModifierInternalState();
void finishLoadedObjecthkbRotateCharacterModifierInternalState(void* apObject);
void cleanupLoadedObjecthkbRotateCharacterModifierInternalState(void* apObject);

void init_hkbRotateCharacterModifierInternalStateTypeInfo()
{
	void* pType = getVtablehkbRotateCharacterModifierInternalState();
	hkbRotateCharacterModifierInternalStateTypeInfo = "hkbRotateCharacterModifierInternalState";
	hkbRotateCharacterModifierInternalStateTypeInfo_m_scopedName = "!hkbRotateCharacterModifierInternalState";
	hkbRotateCharacterModifierInternalStateTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkbRotateCharacterModifierInternalState;
	hkbRotateCharacterModifierInternalStateTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkbRotateCharacterModifierInternalState;
	hkbRotateCharacterModifierInternalStateTypeInfo_m_vtable = pType;
	hkbRotateCharacterModifierInternalStateTypeInfo_m_size = 0x18;
}
}   // namespace ns_init_hkbRotateCharacterModifierInternalStateTypeInfo
