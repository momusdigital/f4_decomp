// Functions of Havok/behavior/behavior/classes/reflections/hkbCharacterControllerModifierInternalStateReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include <intrin.h>
#include <stdint.h>
#include "shared/GameObject.h"
#include "shared/Handler.h"
#include "shared/ThreadData.h"
#include "shared/hkObj.h"

// @f4 0x141de0aa0  Havok/behavior/behavior/classes/reflections/hkbCharacterControllerModifierInternalStateReflection.cpp:61
namespace ns_hkbCharacterControllerModifierInternalState_staticClass {
extern unsigned char hkbCharacterControllerModifierInternalStateClass[];

void* hkbCharacterControllerModifierInternalState_staticClass()
{
    return hkbCharacterControllerModifierInternalStateClass;
}
}   // namespace ns_hkbCharacterControllerModifierInternalState_staticClass

// @f4 0x141de0ab0  Havok/behavior/behavior/classes/reflections/hkbCharacterControllerModifierInternalStateReflection.cpp:68
extern uint8_t hkbCharacterControllerModifierInternalState_vftable;

void finishLoadedObjecthkbCharacterControllerModifierInternalState(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &hkbCharacterControllerModifierInternalState_vftable;
    }
}

// @f4 0x141de0ad0  Havok/behavior/behavior/classes/reflections/hkbCharacterControllerModifierInternalStateReflection.cpp:74
namespace ns_cleanupLoadedObjecthkbCharacterControllerModifierInternalState {
struct hkbCharacterControllerModifierInternalState;

struct hkbCharacterControllerModifierInternalState
{
    virtual void vf0(int);
};


void cleanupLoadedObjecthkbCharacterControllerModifierInternalState(hkbCharacterControllerModifierInternalState* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkbCharacterControllerModifierInternalState

// @f4 0x141de0ae0  Havok/behavior/behavior/classes/reflections/hkbCharacterControllerModifierInternalStateReflection.cpp:78
namespace ns_getVtablehkbCharacterControllerModifierInternalState {
extern unsigned char hkbCharacterControllerModifierInternalState_vftable[];

void* getVtablehkbCharacterControllerModifierInternalState()
{
    return hkbCharacterControllerModifierInternalState_vftable;
}
}   // namespace ns_getVtablehkbCharacterControllerModifierInternalState

// @f4 0x141de0af0  Havok/behavior/behavior/modifier/charactercontroller/hkbCharacterControllerModifierInternalState.h:29
namespace ns_hkbCharacterControllerModifierInternalState_ctor_hkFinishLoadedObjectFlag {
struct hkbCharacterControllerModifierInternalState;

struct hkbCharacterControllerModifierInternalState
{
    void* m0; // +0x0
};

extern unsigned char hkbCharacterControllerModifierInternalState_vftable[];

hkbCharacterControllerModifierInternalState* hkbCharacterControllerModifierInternalState_ctor_hkFinishLoadedObjectFlag(hkbCharacterControllerModifierInternalState* apArg1)
{
    apArg1->m0 = hkbCharacterControllerModifierInternalState_vftable;
    return apArg1;
}
}   // namespace ns_hkbCharacterControllerModifierInternalState_ctor_hkFinishLoadedObjectFlag

// @f4 0x141de0b00
namespace ns_hkbCharacterControllerModifierInternalState_dtor {
struct hkbCharacterControllerModifierInternalState;

struct hkbCharacterControllerModifierInternalState
{
    void* m0; // +0x0
};

extern unsigned char hkBaseObject_vftable[];

void* hkbCharacterControllerModifierInternalState_dtor(hkbCharacterControllerModifierInternalState* apArg1)
{
    apArg1->m0 = hkBaseObject_vftable;
    return hkBaseObject_vftable;
}
}   // namespace ns_hkbCharacterControllerModifierInternalState_dtor

// @f4 0x141de0b10  Havok/behavior/behavior/modifier/charactercontroller/hkbCharacterControllerModifierInternalState.h:24
// src: PC_PDB_2019 0x141de0b10  static void* hkbCharacterControllerModifierInternalState::operator new(unsigned __int64, void* p)
void* hkbCharacterControllerModifierInternalState_operator_new(unsigned __int64 size, void* p)
{
    return p;
}

// @f4 0x141de0b20  Havok/behavior/behavior/modifier/charactercontroller/hkbCharacterControllerModifierInternalState.h:24
namespace ns_hkbCharacterControllerModifierInternalState_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkbCharacterControllerModifierInternalState_operator_delete(GameObject* p, uint64_t nbytes)
{
    uint16_t stored = p->storedIndex;
    if (stored != 0xffff)
        nbytes = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(p, (unsigned int)nbytes);
}
}   // namespace ns_hkbCharacterControllerModifierInternalState_operator_delete

// @f4 0x141de0b70
namespace ns_hkbCharacterControllerModifierInternalState_scalar_deleting_dtor {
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
        uint32_t allocSize = (sz == 0xffff) ? 0x30 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkbCharacterControllerModifierInternalState_scalar_deleting_dtor

// @f4 0x142afa370  Havok/behavior/behavior/classes/reflections/hkbCharacterControllerModifierInternalStateReflection.cpp:58
namespace ns_init_hkbCharacterControllerModifierInternalStateClass {
struct hkClassMember;

// src: modding community (Havok hkClass)
struct LocalHkClass
{
    void hkClass_ctor(const char* className, const LocalHkClass* parent, int32_t objectSize, const void* interfaces,
                       int32_t numInterfaces, const void* enums, int32_t numEnums, const hkClassMember* members,
                       int32_t numMembers, const void* defaults, const void* attributes, uint32_t flags, int32_t version); // constructor

    uint8_t unk00[0x50];
};

extern LocalHkClass             hkbCharacterControllerModifierInternalStateClass;
extern const LocalHkClass       hkReferencedObjectClass_2; // the parent class
extern const hkClassMember hkbCharacterControllerModifierInternalStateClass_Members[3];

// Static initialiser: the class description of hkbCharacterControllerModifierInternalState.
void init_hkbCharacterControllerModifierInternalStateClass()
{
    hkbCharacterControllerModifierInternalStateClass.hkClass_ctor("hkbCharacterControllerModifierInternalState", &hkReferencedObjectClass_2, 0x30, NULL, 0, NULL, 0, hkbCharacterControllerModifierInternalStateClass_Members, 3, NULL, NULL, 0, 0);
}
}   // namespace ns_init_hkbCharacterControllerModifierInternalStateClass

// @f4 0x142afa3e0  Havok/behavior/behavior/classes/reflections/hkbCharacterControllerModifierInternalStateReflection.cpp:100
extern const char* hkbCharacterControllerModifierInternalStateTypeInfo;
extern const char* hkbCharacterControllerModifierInternalStateTypeInfo_m_scopedName;
extern void* hkbCharacterControllerModifierInternalStateTypeInfo_m_finishLoadedObjectFunction;
extern void* hkbCharacterControllerModifierInternalStateTypeInfo_m_cleanupLoadedObjectFunction;
extern void* hkbCharacterControllerModifierInternalStateTypeInfo_m_vtable;
extern unsigned __int64 hkbCharacterControllerModifierInternalStateTypeInfo_m_size;
void* getVtablehkbCharacterControllerModifierInternalState();
void finishLoadedObjecthkbCharacterControllerModifierInternalState(void* apObject);
void cleanupLoadedObjecthkbCharacterControllerModifierInternalState(void* apObject);

void init_hkbCharacterControllerModifierInternalStateTypeInfo()
{
	void* pType = getVtablehkbCharacterControllerModifierInternalState();
	hkbCharacterControllerModifierInternalStateTypeInfo = "hkbCharacterControllerModifierInternalState";
	hkbCharacterControllerModifierInternalStateTypeInfo_m_scopedName = "!hkbCharacterControllerModifierInternalState";
	hkbCharacterControllerModifierInternalStateTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkbCharacterControllerModifierInternalState;
	hkbCharacterControllerModifierInternalStateTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkbCharacterControllerModifierInternalState;
	hkbCharacterControllerModifierInternalStateTypeInfo_m_vtable = pType;
	hkbCharacterControllerModifierInternalStateTypeInfo_m_size = 0x30;
}
