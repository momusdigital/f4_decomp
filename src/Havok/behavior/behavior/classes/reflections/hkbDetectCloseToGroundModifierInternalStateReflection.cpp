// Functions of Havok/behavior/behavior/classes/reflections/hkbDetectCloseToGroundModifierInternalStateReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include "shared/GameObject.h"
#include "shared/Handler.h"
#include "shared/ThreadData.h"
#include "shared/hkObj.h"

// @f4 0x141de1a60  Havok/behavior/behavior/classes/reflections/hkbDetectCloseToGroundModifierInternalStateReflection.cpp:66
namespace ns_finishLoadedObjecthkbDetectCloseToGroundModifierInternalState {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t hkbDetectCloseToGroundModifierInternalState_vftable;

void finishLoadedObjecthkbDetectCloseToGroundModifierInternalState(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &hkbDetectCloseToGroundModifierInternalState_vftable;
    }
}
}   // namespace ns_finishLoadedObjecthkbDetectCloseToGroundModifierInternalState

// @f4 0x141de1a80  Havok/behavior/behavior/classes/reflections/hkbDetectCloseToGroundModifierInternalStateReflection.cpp:72
namespace ns_cleanupLoadedObjecthkbDetectCloseToGroundModifierInternalState {
// Same code as 0x14174c600 (matched). Original name unknown.

struct hkbDetectCloseToGroundModifierInternalState;

struct hkbDetectCloseToGroundModifierInternalState
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbDetectCloseToGroundModifierInternalState(hkbDetectCloseToGroundModifierInternalState* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkbDetectCloseToGroundModifierInternalState

// @f4 0x141de1a90  Havok/behavior/behavior/classes/reflections/hkbDetectCloseToGroundModifierInternalStateReflection.cpp:76
extern unsigned char hkbDetectCloseToGroundModifierInternalState_vftable[];

void* getVtablehkbDetectCloseToGroundModifierInternalState()
{
    return hkbDetectCloseToGroundModifierInternalState_vftable;
}

// @f4 0x141de1aa0  Havok/behavior/behavior/modifier/detectclosetoground/hkbDetectCloseToGroundModifierInternalState.h:29
namespace ns_hkbDetectCloseToGroundModifierInternalState_ctor_hkFinishLoadedObjectFlag {
struct hkbDetectCloseToGroundModifierInternalState;

struct hkbDetectCloseToGroundModifierInternalState
{
    void* m0; // +0x0
};

extern unsigned char hkbDetectCloseToGroundModifierInternalState_vftable[];

hkbDetectCloseToGroundModifierInternalState* hkbDetectCloseToGroundModifierInternalState_ctor_hkFinishLoadedObjectFlag(hkbDetectCloseToGroundModifierInternalState* apArg1)
{
    apArg1->m0 = hkbDetectCloseToGroundModifierInternalState_vftable;
    return apArg1;
}
}   // namespace ns_hkbDetectCloseToGroundModifierInternalState_ctor_hkFinishLoadedObjectFlag

// @f4 0x141de1ab0
namespace ns_hkbDetectCloseToGroundModifierInternalState_dtor {
struct hkbDetectCloseToGroundModifierInternalState;

struct hkbDetectCloseToGroundModifierInternalState
{
    void* m0; // +0x0
};

extern unsigned char hkBaseObject_vftable[];

void* hkbDetectCloseToGroundModifierInternalState_dtor(hkbDetectCloseToGroundModifierInternalState* apArg1)
{
    apArg1->m0 = hkBaseObject_vftable;
    return hkBaseObject_vftable;
}
}   // namespace ns_hkbDetectCloseToGroundModifierInternalState_dtor

// @f4 0x141de1ac0  Havok/behavior/behavior/modifier/detectclosetoground/hkbDetectCloseToGroundModifierInternalState.h:24
class hkbDetectCloseToGroundModifierInternalState {
public:
    static void * operator new(unsigned __int64, void *);
};

void * hkbDetectCloseToGroundModifierInternalState::operator new(unsigned __int64, void * arg1)
{
    return arg1;
}

// @f4 0x141de1ad0  Havok/behavior/behavior/modifier/detectclosetoground/hkbDetectCloseToGroundModifierInternalState.h:24
namespace ns_hkbDetectCloseToGroundModifierInternalState_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkbDetectCloseToGroundModifierInternalState_operator_delete(GameObject* p, uint64_t nbytes)
{
    uint16_t stored = p->storedIndex;
    if (stored != 0xffff)
        nbytes = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(p, (unsigned int)nbytes);
}
}   // namespace ns_hkbDetectCloseToGroundModifierInternalState_operator_delete

// @f4 0x141de1b20
namespace ns_hkbDetectCloseToGroundModifierInternalState_scalar_deleting_dtor {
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
}   // namespace ns_hkbDetectCloseToGroundModifierInternalState_scalar_deleting_dtor

// @f4 0x142afb3f0  Havok/behavior/behavior/classes/reflections/hkbDetectCloseToGroundModifierInternalStateReflection.cpp:56
extern unsigned char hkbDetectCloseToGroundModifierInternalStateClass_Members[];
extern unsigned char hkReferencedObjectClass_2[];
extern unsigned char hkbDetectCloseToGroundModifierInternalStateClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkbDetectCloseToGroundModifierInternalStateClass()
{
    hkClass_ctor(hkbDetectCloseToGroundModifierInternalStateClass, "hkbDetectCloseToGroundModifierInternalState", hkReferencedObjectClass_2, 24, 0, 0, 0, 0, hkbDetectCloseToGroundModifierInternalStateClass_Members, 1, 0, 0, 0, 0);
}

// @f4 0x142afb460  Havok/behavior/behavior/classes/reflections/hkbDetectCloseToGroundModifierInternalStateReflection.cpp:98
namespace ns_init_hkbDetectCloseToGroundModifierInternalStateTypeInfo {
extern const char* hkbDetectCloseToGroundModifierInternalStateTypeInfo;
extern const char* hkbDetectCloseToGroundModifierInternalStateTypeInfo_m_scopedName;
extern void* hkbDetectCloseToGroundModifierInternalStateTypeInfo_m_finishLoadedObjectFunction;
extern void* hkbDetectCloseToGroundModifierInternalStateTypeInfo_m_cleanupLoadedObjectFunction;
extern void* hkbDetectCloseToGroundModifierInternalStateTypeInfo_m_vtable;
extern unsigned __int64 hkbDetectCloseToGroundModifierInternalStateTypeInfo_m_size;
void* getVtablehkbDetectCloseToGroundModifierInternalState();
void finishLoadedObjecthkbDetectCloseToGroundModifierInternalState(void* apObject);
void cleanupLoadedObjecthkbDetectCloseToGroundModifierInternalState(void* apObject);

void init_hkbDetectCloseToGroundModifierInternalStateTypeInfo()
{
	void* pType = getVtablehkbDetectCloseToGroundModifierInternalState();
	hkbDetectCloseToGroundModifierInternalStateTypeInfo = "hkbDetectCloseToGroundModifierInternalState";
	hkbDetectCloseToGroundModifierInternalStateTypeInfo_m_scopedName = "!hkbDetectCloseToGroundModifierInternalState";
	hkbDetectCloseToGroundModifierInternalStateTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkbDetectCloseToGroundModifierInternalState;
	hkbDetectCloseToGroundModifierInternalStateTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkbDetectCloseToGroundModifierInternalState;
	hkbDetectCloseToGroundModifierInternalStateTypeInfo_m_vtable = pType;
	hkbDetectCloseToGroundModifierInternalStateTypeInfo_m_size = 0x18;
}
}   // namespace ns_init_hkbDetectCloseToGroundModifierInternalStateTypeInfo
