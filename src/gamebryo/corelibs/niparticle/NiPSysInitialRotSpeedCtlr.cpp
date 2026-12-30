// Functions of gamebryo/corelibs/niparticle/NiPSysInitialRotSpeedCtlr in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "shared/DispatchObject.h"
#include "fields/NiPSysRotationModifier.h"
#include "NiObject.h"
#include "types/NiCloningProcess.h"
#include "types/NiRTTI.h"

// @f4 0x141c746a0  gamebryo/corelibs/niparticle/NiPSysInitialRotSpeedCtlr.cpp:61
namespace ns_NiPSysInitialRotSpeedCtlr_CreateClone {
class NiCloningProcess;
// NiPSysInitialRotSpeedCtlr::CreateClone (vtable slot 26): makes a new controller on the game
// heap (memory context 0x3E) and copies the float-controller members into it.

extern __declspec(thread) uint32_t etMemContextS;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, unsigned int size, unsigned int alignment, bool aligned);
void NiPSysModifierFloatCtlr_ctor(void* self);
void NiPSysModifierFloatCtlr_CopyMembers(void* self, void* clone, void* cloning);

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
extern void* NiPSysInitialRotSpeedCtlr_vftable;  // NiPSysInitialRotSpeedCtlr vtable


struct ContextSave_NiPSysInitialRotSpeedCtlr_CreateClone
{
	explicit ContextSave_NiPSysInitialRotSpeedCtlr_CreateClone(uint32_t a_context) : old(etMemContextS) { etMemContextS = a_context; }
	void Restore() { etMemContextS = old; }
	uint32_t old;
};

struct NiPSysInitialRotSpeedCtlr
{
	void* vtbl;
	char pad08[0x60 - 8];
};

NiObject* NiPSysInitialRotSpeedCtlr_CreateClone(NiPSysInitialRotSpeedCtlr* self, NiCloningProcess& kCloning)
{
	ContextSave_NiPSysInitialRotSpeedCtlr_CreateClone save(0x3E);
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(NiPSysInitialRotSpeedCtlr), 0, false);
	NiPSysInitialRotSpeedCtlr* clone;
	if (memory) {
		NiPSysModifierFloatCtlr_ctor(memory);
		clone = (NiPSysInitialRotSpeedCtlr*)memory;
		clone->vtbl = &NiPSysInitialRotSpeedCtlr_vftable;
	} else
		clone = 0;
	NiPSysModifierFloatCtlr_CopyMembers(self, clone, &kCloning);
	save.Restore();
	return (NiObject*)clone;
}
}   // namespace ns_NiPSysInitialRotSpeedCtlr_CreateClone

// @f4 0x141c74780  gamebryo/corelibs/niparticle/NiPSysInitialRotSpeedCtlr.cpp:76
void NiPSysModifierFloatCtlr_LoadBinary();

void NiPSysInitialRotSpeedCtlr_LoadBinary(void)
{
    NiPSysModifierFloatCtlr_LoadBinary();
    return;
}

// @f4 0x141c74790  gamebryo/corelibs/niparticle/NiPSysInitialRotSpeedCtlr.cpp:81
void NiPSysModifierFloatCtlr_LinkObject();

void NiPSysInitialRotSpeedCtlr_LinkObject(void)
{
    NiPSysModifierFloatCtlr_LinkObject();
    return;
}

// @f4 0x141c747a0  gamebryo/corelibs/niparticle/NiPSysInitialRotSpeedCtlr.cpp:86
void NiPSysModifierFloatCtlr_RegisterStreamables();

void NiPSysInitialRotSpeedCtlr_RegisterStreamables(void)
{
    NiPSysModifierFloatCtlr_RegisterStreamables();
    return;
}

// @f4 0x141c747b0  gamebryo/corelibs/niparticle/NiPSysInitialRotSpeedCtlr.cpp:91
void NiPSysModifierFloatCtlr_SaveBinary();

void NiPSysInitialRotSpeedCtlr_SaveBinary(void)
{
    NiPSysModifierFloatCtlr_SaveBinary();
    return;
}

// @f4 0x141c747c0  gamebryo/corelibs/niparticle/NiPSysInitialRotSpeedCtlr.cpp:96
// src: PC_PDB_2019 0x141c747c0

class NiPSysInitialRotSpeedCtlr
{
public:
    virtual bool IsEqual(NiObject* pkObject);
};

// src: reasoned from the inherited equality check
extern "C" bool NiPSysModifierFloatCtlr_IsEqual(NiPSysInitialRotSpeedCtlr* controller, NiObject* pkObject);

// src: PC_PDB_2019 0x141c747c0
bool NiPSysInitialRotSpeedCtlr::IsEqual(NiObject* pkObject)
{
    return NiPSysModifierFloatCtlr_IsEqual(this, pkObject);
}

// @f4 0x141c747d0  gamebryo/corelibs/niparticle/NiPSysInitialRotSpeedCtlr.cpp:73
namespace ns_NiPSysInitialRotSpeedCtlr_CreateObject {
struct MemoryManager
{
    static MemoryManager& GetSingleton();
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t      MemoryManager_Instance_uiinitFence; // 2 once the heap is initialised

void  MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state) throw();
void* MemoryManager_Allocate(MemoryManager* manager, uint64_t size, uint32_t alignment, bool aligned) throw();
void  MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}

extern __declspec(thread) uint32_t etMemContextS; // the calling thread's current memory context

// Sets the thread's memory context for a scope.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : previous(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = previous; }

    uint32_t previous;
};

struct NiPSysInitialRotSpeedCtlr;

void NiPSysModifierFloatCtlr_ctor(NiPSysInitialRotSpeedCtlr* controller) throw(); // base class constructor

// src: RTTI
struct NiPSysInitialRotSpeedCtlr
{
    // The base class constructor has no name to call it by yet, so this constructor only installs the vtable.
    NiPSysInitialRotSpeedCtlr() {}
    virtual void unk00();

    uint8_t unk08[0x58];
};

// Creates a controller in memory context 0x3E.
NiPSysInitialRotSpeedCtlr* NiPSysInitialRotSpeedCtlr_CreateObject()
{
    MemoryContextScope scope(0x3E);
    NiPSysInitialRotSpeedCtlr* controller =
        static_cast<NiPSysInitialRotSpeedCtlr*>(MemoryManager_Allocate(&MemoryManager::GetSingleton(), sizeof(NiPSysInitialRotSpeedCtlr), 0, false));
    if (controller)
    {
        NiPSysModifierFloatCtlr_ctor(controller);
        controller->NiPSysInitialRotSpeedCtlr::NiPSysInitialRotSpeedCtlr();
        return controller;
    }
    return NULL;
}
}   // namespace ns_NiPSysInitialRotSpeedCtlr_CreateObject

// @f4 0x141c74880  gamebryo/corelibs/niparticle/NiPSysInitialRotSpeedCtlr.cpp:25
namespace ns_NiPSysInitialRotSpeedCtlr_ctor_char {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const NiPSysInitialRotSpeedCtlr_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* NiPSysInitialRotSpeedCtlr_ctor_char();
};
// Base class constructor.
void NiPSysModifierFloatCtlr_ctor_char(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::NiPSysInitialRotSpeedCtlr_ctor_char()
{
    NiPSysModifierFloatCtlr_ctor_char(this);
    vftable = NiPSysInitialRotSpeedCtlr_vftable;
    return this;
}
}   // namespace ns_NiPSysInitialRotSpeedCtlr_ctor_char

// @f4 0x141c748b0  gamebryo/corelibs/niparticle/NiPSysInitialRotSpeedCtlr.cpp:29
extern const char NiPSysInitialRotSpeedCtlr_vftable[];
void NiPSysModifierFloatCtlr_ctor(DispatchObject* self);

DispatchObject* NiPSysInitialRotSpeedCtlr_ctor(DispatchObject* self)
{
    NiPSysModifierFloatCtlr_ctor(self);
    self->dispatch = NiPSysInitialRotSpeedCtlr_vftable;
    return self;
}

// @f4 0x141c748e0  gamebryo/corelibs/niparticle/NiPSysInitialRotSpeedCtlr.cpp:34
extern "C" extern const void* NiPSysRotationModifier_ms_RTTI[];

struct RTTI {
    uint64_t unk00;
    RTTI* base;
};

struct Item {
    virtual ~Item();
    virtual void fn08();
    virtual RTTI* GetRTTI();
    uint64_t unk08;
    uint64_t unk10;
};

struct Node {
    Node* next;
    uint64_t unk08;
    Item* item;
};

struct Arg2 {
    uint64_t unk00[46];
    Node* head;
};

struct Host {
    uint64_t unk00[10];
    uint64_t unk50;
};

extern "C" bool NiPSysModifierCtlr_InterpTargetIsCorrectType(Host* self, Arg2* arg2);

bool NiPSysInitialRotSpeedCtlr_InterpTargetIsCorrectType(Host* self, Arg2* pkTarget) {
    if (!NiPSysModifierCtlr_InterpTargetIsCorrectType(self, pkTarget)) {
        return false;
    }
    for (Node* n = pkTarget->head; n; ) {
        Item** pItem = &n->item;
        n = n->next;
        Item* item = *pItem;
        if (item && item->unk10 == self->unk50) {
            for (RTTI* r = item->GetRTTI(); r; r = r->base) {
                if (r == (RTTI*)NiPSysRotationModifier_ms_RTTI) {
                    return true;
                }
            }
            return false;
        }
    }
    return false;
}

// @f4 0x141c74980  gamebryo/corelibs/niparticle/NiPSysInitialRotSpeedCtlr.cpp:48
namespace ns_NiPSysInitialRotSpeedCtlr_GetTargetFloatValue {
struct Inner
{
    uint8_t unk00[0x30];
    uint32_t value; // 0x30
};

struct NiPSysInitialRotSpeedCtlr
{
    void NiPSysInitialRotSpeedCtlr_GetTargetFloatValue(uint32_t* value) const;

    uint8_t unk00[0x58];
    Inner* inner; // 0x58
};

// Copies the inner object's value out.
void NiPSysInitialRotSpeedCtlr::NiPSysInitialRotSpeedCtlr_GetTargetFloatValue(uint32_t* fValue) const
{
    *fValue = inner->value;
}
}   // namespace ns_NiPSysInitialRotSpeedCtlr_GetTargetFloatValue

// @f4 0x141c74990  gamebryo/corelibs/niparticle/NiPSysInitialRotSpeedCtlr.cpp:53
namespace ns_NiPSysInitialRotSpeedCtlr_SetTargetFloatValue {
// NiPSysInitialRotSpeedCtlr_SetTargetFloatValue: sets the float at +0x30 of the object held at +0x58.
// src: reasoned (name unknown)
struct Inner {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    float    value;  // 30
};

struct NiPSysInitialRotSpeedCtlr {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t m_pkTarget;  // 38
    uint64_t m_spNext;  // 40
    uint64_t m_spInterpolator;  // 48
    uint64_t m_kModifierName;  // 50
    Inner* inner;  // 58

    void NiPSysInitialRotSpeedCtlr_SetTargetFloatValue(float a_value);
};

void NiPSysInitialRotSpeedCtlr::NiPSysInitialRotSpeedCtlr_SetTargetFloatValue(float fValue)
{
    inner->value = fValue;
}
}   // namespace ns_NiPSysInitialRotSpeedCtlr_SetTargetFloatValue

// @f4 0x141c749a0  gamebryo/corelibs/niparticle/NiPSysInitialRotSpeedCtlr.cpp:73
void NiPSysInitialRotSpeedCtlr_CreateObject();

void CreateNS_NiPSysInitialRotSpeedCtlr_Create(void)
{
    NiPSysInitialRotSpeedCtlr_CreateObject();
    return;
}

// @f4 0x141c749b0
void NiPSysModifierCtlr_dtor();

void NiPSysInitialRotSpeedCtlr_dtor(void)
{
    NiPSysModifierCtlr_dtor();
    return;
}

// @f4 0x141c749c0
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void NiPSysModifierCtlr_dtor(void*, int);

void* NiPSysInitialRotSpeedCtlr_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    NiPSysModifierCtlr_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}

// @f4 0x141c74a30  gamebryo/corelibs/niparticle/NiPSysInitialRotSpeedCtlr.h:24
namespace ns_NiPSysInitialRotSpeedCtlr_GetRTTI {
extern const NiRTTI NiPSysInitialRotSpeedCtlr_ms_RTTI;

class NiPSysInitialRotSpeedCtlr {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiPSysInitialRotSpeedCtlr::GetRTTI() const
{
    return &NiPSysInitialRotSpeedCtlr_ms_RTTI;
}
}   // namespace ns_NiPSysInitialRotSpeedCtlr_GetRTTI

// @f4 0x141c74a40  gamebryo/corelibs/niparticle/NiPSysRotationModifier.inl:21
// movss dword ptr [rcx + 0x30], xmm1. // src: reasoned name

void NiPSysRotationModifier_SetInitialRotSpeed(void* self, float fInitialRotSpeed)
{
    ((fields::NiPSysRotationModifier *)self)->m_fInitialRotSpeed = fInitialRotSpeed;
}

// @f4 0x142af3940  gamebryo/corelibs/niparticle/NiPSysInitialRotSpeedCtlr.cpp:20
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiPSysInitialRotSpeedCtlr_ms_RTTI;
extern TypeInfo NiPSysModifierFloatCtlr_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiPSysInitialRotSpeedCtlr type by name.  src: STRING "NiPSysInitialRotSpeedCtlr"
void init_NiPSysInitialRotSpeedCtlr_ms_RTTI()
{
    NiRTTI_ctor(&NiPSysInitialRotSpeedCtlr_ms_RTTI, "NiPSysInitialRotSpeedCtlr", &NiPSysModifierFloatCtlr_ms_RTTI);
}
