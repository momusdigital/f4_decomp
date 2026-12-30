// Functions of Havok/behavior/behavior/classes/reflections/hkbManualSelectorTransitionEffectInternalStateReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include <intrin.h>
#include <stdint.h>
#include "shared/GameObject.h"
#include "shared/Handler.h"
#include "shared/ThreadData.h"
#include "shared/hkObj.h"

// @f4 0x141de55a0  Havok/behavior/behavior/classes/reflections/hkbManualSelectorTransitionEffectInternalStateReflection.cpp:66
namespace ns_finishLoadedObjecthkbManualSelectorTransitionEffectInternalState {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t hkbManualSelectorTransitionEffectInternalState_vftable;

void finishLoadedObjecthkbManualSelectorTransitionEffectInternalState(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &hkbManualSelectorTransitionEffectInternalState_vftable;
    }
}
}   // namespace ns_finishLoadedObjecthkbManualSelectorTransitionEffectInternalState

// @f4 0x141de55c0  Havok/behavior/behavior/classes/reflections/hkbManualSelectorTransitionEffectInternalStateReflection.cpp:72
namespace ns_cleanupLoadedObjecthkbManualSelectorTransitionEffectInternalState {
// Same code as 0x14174c600 (matched). Original name unknown.

struct hkbManualSelectorTransitionEffectInternalState;

struct hkbManualSelectorTransitionEffectInternalState
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbManualSelectorTransitionEffectInternalState(hkbManualSelectorTransitionEffectInternalState* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkbManualSelectorTransitionEffectInternalState

// @f4 0x141de55d0  Havok/behavior/behavior/classes/reflections/hkbManualSelectorTransitionEffectInternalStateReflection.cpp:76
extern unsigned char hkbManualSelectorTransitionEffectInternalState_vftable[];

void* getVtablehkbManualSelectorTransitionEffectInternalState()
{
    return hkbManualSelectorTransitionEffectInternalState_vftable;
}

// @f4 0x141de55e0  Havok/behavior/behavior/transitioneffect/manualselector/hkbManualSelectorTransitionEffectInternalState.h:29
namespace ns_hkbManualSelectorTransitionEffectInternalState_ctor_hkFinishLoadedObjectFlag {
struct hkbManualSelectorTransitionEffectInternalState;

struct hkbManualSelectorTransitionEffectInternalState
{
    void* m0; // +0x0
};

extern unsigned char hkbManualSelectorTransitionEffectInternalState_vftable[];

hkbManualSelectorTransitionEffectInternalState* hkbManualSelectorTransitionEffectInternalState_ctor_hkFinishLoadedObjectFlag(hkbManualSelectorTransitionEffectInternalState* apArg1)
{
    apArg1->m0 = hkbManualSelectorTransitionEffectInternalState_vftable;
    return apArg1;
}
}   // namespace ns_hkbManualSelectorTransitionEffectInternalState_ctor_hkFinishLoadedObjectFlag

// @f4 0x141de55f0
namespace ns_hkbManualSelectorTransitionEffectInternalState_dtor {
struct hkbManualSelectorTransitionEffectInternalState;

struct hkbManualSelectorTransitionEffectInternalState
{
    void* m0; // +0x0
};

extern unsigned char hkBaseObject_vftable[];

void* hkbManualSelectorTransitionEffectInternalState_dtor(hkbManualSelectorTransitionEffectInternalState* apArg1)
{
    apArg1->m0 = hkBaseObject_vftable;
    return hkBaseObject_vftable;
}
}   // namespace ns_hkbManualSelectorTransitionEffectInternalState_dtor

// @f4 0x141de5600  Havok/behavior/behavior/transitioneffect/manualselector/hkbManualSelectorTransitionEffectInternalState.h:24
class hkbManualSelectorTransitionEffectInternalState {
public:
    static void * operator new(unsigned __int64, void *);
};

void * hkbManualSelectorTransitionEffectInternalState::operator new(unsigned __int64, void * arg1)
{
    return arg1;
}

// @f4 0x141de5610  Havok/behavior/behavior/transitioneffect/manualselector/hkbManualSelectorTransitionEffectInternalState.h:24
namespace ns_hkbManualSelectorTransitionEffectInternalState_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkbManualSelectorTransitionEffectInternalState_operator_delete(GameObject* p, uint64_t nbytes)
{
    uint16_t stored = p->storedIndex;
    if (stored != 0xffff)
        nbytes = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(p, (unsigned int)nbytes);
}
}   // namespace ns_hkbManualSelectorTransitionEffectInternalState_operator_delete

// @f4 0x141de5660
namespace ns_hkbManualSelectorTransitionEffectInternalState_scalar_deleting_dtor {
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
}   // namespace ns_hkbManualSelectorTransitionEffectInternalState_scalar_deleting_dtor

// @f4 0x142afdc70  Havok/behavior/behavior/classes/reflections/hkbManualSelectorTransitionEffectInternalStateReflection.cpp:56
void hkClass_ctor(void* record, const char* name, void* parent, uint32_t size, void* first, int firstCount, void* second, int secondCount, void* third, int thirdCount, void* fourth, void* fifth, int sixthCount, int flags);

extern char hkbManualSelectorTransitionEffectInternalStateClass;
extern char hkReferencedObjectClass_2;
extern char hkbManualSelectorTransitionEffectInternalStateClass_Members;

// Static initializer: registers the hkbManualSelectorTransitionEffectInternalState class description.
void init_hkbManualSelectorTransitionEffectInternalStateClass()
{
    hkClass_ctor(&hkbManualSelectorTransitionEffectInternalStateClass, "hkbManualSelectorTransitionEffectInternalState", &hkReferencedObjectClass_2, 0x18, 0, 0, 0, 0, &hkbManualSelectorTransitionEffectInternalStateClass_Members, 1, 0, 0, 0, 0);
}

// @f4 0x142afdce0  Havok/behavior/behavior/classes/reflections/hkbManualSelectorTransitionEffectInternalStateReflection.cpp:98
namespace ns_init_hkbManualSelectorTransitionEffectInternalStateTypeInfo {
extern const char* hkbManualSelectorTransitionEffectInternalStateTypeInfo;
extern const char* hkbManualSelectorTransitionEffectInternalStateTypeInfo_m_scopedName;
extern void* hkbManualSelectorTransitionEffectInternalStateTypeInfo_m_finishLoadedObjectFunction;
extern void* hkbManualSelectorTransitionEffectInternalStateTypeInfo_m_cleanupLoadedObjectFunction;
extern void* hkbManualSelectorTransitionEffectInternalStateTypeInfo_m_vtable;
extern unsigned __int64 hkbManualSelectorTransitionEffectInternalStateTypeInfo_m_size;
void* getVtablehkbManualSelectorTransitionEffectInternalState();
void finishLoadedObjecthkbManualSelectorTransitionEffectInternalState(void* apObject);
void cleanupLoadedObjecthkbManualSelectorTransitionEffectInternalState(void* apObject);

void init_hkbManualSelectorTransitionEffectInternalStateTypeInfo()
{
	void* pType = getVtablehkbManualSelectorTransitionEffectInternalState();
	hkbManualSelectorTransitionEffectInternalStateTypeInfo = "hkbManualSelectorTransitionEffectInternalState";
	hkbManualSelectorTransitionEffectInternalStateTypeInfo_m_scopedName = "!hkbManualSelectorTransitionEffectInternalState";
	hkbManualSelectorTransitionEffectInternalStateTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkbManualSelectorTransitionEffectInternalState;
	hkbManualSelectorTransitionEffectInternalStateTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkbManualSelectorTransitionEffectInternalState;
	hkbManualSelectorTransitionEffectInternalStateTypeInfo_m_vtable = pType;
	hkbManualSelectorTransitionEffectInternalStateTypeInfo_m_size = 0x18;
}
}   // namespace ns_init_hkbManualSelectorTransitionEffectInternalStateTypeInfo
