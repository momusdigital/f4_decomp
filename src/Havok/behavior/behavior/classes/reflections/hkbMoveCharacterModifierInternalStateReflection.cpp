// Functions of Havok/behavior/behavior/classes/reflections/hkbMoveCharacterModifierInternalStateReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include <intrin.h>
#include <stdint.h>
#include "shared/GameObject.h"
#include "shared/Handler.h"
#include "shared/ThreadData.h"
#include "shared/hkObj.h"

// @f4 0x141de5ae0  Havok/behavior/behavior/classes/reflections/hkbMoveCharacterModifierInternalStateReflection.cpp:66
namespace ns_finishLoadedObjecthkbMoveCharacterModifierInternalState {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t hkbMoveCharacterModifierInternalState_vftable;

void finishLoadedObjecthkbMoveCharacterModifierInternalState(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &hkbMoveCharacterModifierInternalState_vftable;
    }
}
}   // namespace ns_finishLoadedObjecthkbMoveCharacterModifierInternalState

// @f4 0x141de5b00  Havok/behavior/behavior/classes/reflections/hkbMoveCharacterModifierInternalStateReflection.cpp:72
namespace ns_cleanupLoadedObjecthkbMoveCharacterModifierInternalState {
// Same code as 0x14174c600 (matched). Original name unknown.

struct hkbMoveCharacterModifierInternalState;

struct hkbMoveCharacterModifierInternalState
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbMoveCharacterModifierInternalState(hkbMoveCharacterModifierInternalState* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkbMoveCharacterModifierInternalState

// @f4 0x141de5b10  Havok/behavior/behavior/classes/reflections/hkbMoveCharacterModifierInternalStateReflection.cpp:76
extern unsigned char hkbMoveCharacterModifierInternalState_vftable[];

void* getVtablehkbMoveCharacterModifierInternalState()
{
    return hkbMoveCharacterModifierInternalState_vftable;
}

// @f4 0x141de5b20  Havok/behavior/behavior/modifier/movecharacter/hkbMoveCharacterModifierInternalState.h:29
namespace ns_hkbMoveCharacterModifierInternalState_ctor_hkFinishLoadedObjectFlag {
struct hkbMoveCharacterModifierInternalState;

struct hkbMoveCharacterModifierInternalState
{
    void* m0; // +0x0
};

extern unsigned char hkbMoveCharacterModifierInternalState_vftable[];

hkbMoveCharacterModifierInternalState* hkbMoveCharacterModifierInternalState_ctor_hkFinishLoadedObjectFlag(hkbMoveCharacterModifierInternalState* apArg1)
{
    apArg1->m0 = hkbMoveCharacterModifierInternalState_vftable;
    return apArg1;
}
}   // namespace ns_hkbMoveCharacterModifierInternalState_ctor_hkFinishLoadedObjectFlag

// @f4 0x141de5b30
namespace ns_hkbMoveCharacterModifierInternalState_dtor {
struct hkbMoveCharacterModifierInternalState;

struct hkbMoveCharacterModifierInternalState
{
    void* m0; // +0x0
};

extern unsigned char hkBaseObject_vftable[];

void* hkbMoveCharacterModifierInternalState_dtor(hkbMoveCharacterModifierInternalState* apArg1)
{
    apArg1->m0 = hkBaseObject_vftable;
    return hkBaseObject_vftable;
}
}   // namespace ns_hkbMoveCharacterModifierInternalState_dtor

// @f4 0x141de5b40  Havok/behavior/behavior/modifier/movecharacter/hkbMoveCharacterModifierInternalState.h:24
class hkbMoveCharacterModifierInternalState {
public:
    static void * operator new(unsigned __int64, void *);
};

void * hkbMoveCharacterModifierInternalState::operator new(unsigned __int64, void * arg1)
{
    return arg1;
}

// @f4 0x141de5b50  Havok/behavior/behavior/modifier/movecharacter/hkbMoveCharacterModifierInternalState.h:24
namespace ns_hkbMoveCharacterModifierInternalState_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkbMoveCharacterModifierInternalState_operator_delete(GameObject* p, uint64_t nbytes)
{
    uint16_t stored = p->storedIndex;
    if (stored != 0xffff)
        nbytes = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(p, (unsigned int)nbytes);
}
}   // namespace ns_hkbMoveCharacterModifierInternalState_operator_delete

// @f4 0x141de5ba0
namespace ns_hkbMoveCharacterModifierInternalState_scalar_deleting_dtor {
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
}   // namespace ns_hkbMoveCharacterModifierInternalState_scalar_deleting_dtor

// @f4 0x142afe220  Havok/behavior/behavior/classes/reflections/hkbMoveCharacterModifierInternalStateReflection.cpp:56
extern unsigned char hkbMoveCharacterModifierInternalStateClass_Members[];
extern unsigned char hkReferencedObjectClass_2[];
extern unsigned char hkbMoveCharacterModifierInternalStateClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkbMoveCharacterModifierInternalStateClass()
{
    hkClass_ctor(hkbMoveCharacterModifierInternalStateClass, "hkbMoveCharacterModifierInternalState", hkReferencedObjectClass_2, 24, 0, 0, 0, 0, hkbMoveCharacterModifierInternalStateClass_Members, 1, 0, 0, 0, 0);
}

// @f4 0x142afe290  Havok/behavior/behavior/classes/reflections/hkbMoveCharacterModifierInternalStateReflection.cpp:98
namespace ns_init_hkbMoveCharacterModifierInternalStateTypeInfo {
extern const char* hkbMoveCharacterModifierInternalStateTypeInfo;
extern const char* hkbMoveCharacterModifierInternalStateTypeInfo_m_scopedName;
extern void* hkbMoveCharacterModifierInternalStateTypeInfo_m_finishLoadedObjectFunction;
extern void* hkbMoveCharacterModifierInternalStateTypeInfo_m_cleanupLoadedObjectFunction;
extern void* hkbMoveCharacterModifierInternalStateTypeInfo_m_vtable;
extern unsigned __int64 hkbMoveCharacterModifierInternalStateTypeInfo_m_size;
void* getVtablehkbMoveCharacterModifierInternalState();
void finishLoadedObjecthkbMoveCharacterModifierInternalState(void* apObject);
void cleanupLoadedObjecthkbMoveCharacterModifierInternalState(void* apObject);

void init_hkbMoveCharacterModifierInternalStateTypeInfo()
{
	void* pType = getVtablehkbMoveCharacterModifierInternalState();
	hkbMoveCharacterModifierInternalStateTypeInfo = "hkbMoveCharacterModifierInternalState";
	hkbMoveCharacterModifierInternalStateTypeInfo_m_scopedName = "!hkbMoveCharacterModifierInternalState";
	hkbMoveCharacterModifierInternalStateTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkbMoveCharacterModifierInternalState;
	hkbMoveCharacterModifierInternalStateTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkbMoveCharacterModifierInternalState;
	hkbMoveCharacterModifierInternalStateTypeInfo_m_vtable = pType;
	hkbMoveCharacterModifierInternalStateTypeInfo_m_size = 0x18;
}
}   // namespace ns_init_hkbMoveCharacterModifierInternalStateTypeInfo
