// Functions of gamebryo/corelibs/nimain/NiAmbientLight in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>
#include "MemoryManager.h"
#include <new>
#include <stdint.h>

// @f4 0x141bcfae0  gamebryo/corelibs/nimain/NiAmbientLight.cpp:29
namespace ns_NiAmbientLight_CreateClone {
// The per-thread allocation context id.  src: reasoned name
extern __declspec(thread) uint32_t etMemContextS;

// The engine's heap.  src: reasoned name
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state) throw();
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned) throw();

// The base part of the object; its constructor is the shared one.  src: reasoned name
struct ObjectBase {
    void** vtable;
    char unknown008[0x168];
};

void NiLight_ctor(ObjectBase* base) throw();

// src: RTTI NiAmbientLight
extern void* NiAmbientLight_vftable[];

// src: RTTI NiAmbientLight
struct NiAmbientLight : ObjectBase {
    NiAmbientLight()
    {
        NiLight_ctor(this);
        vtable = NiAmbientLight_vftable;
    }
};

// Sets the thread's allocation context for a scope.  src: reasoned name
struct ContextScope {
    uint32_t saved;
    explicit ContextScope(uint32_t id) : saved(etMemContextS) { etMemContextS = id; }
    ~ContextScope() { etMemContextS = saved; }
};

// src: reasoned name
struct ObjectStream;
void NiLight_CopyMembers(ObjectStream* stream, NiAmbientLight* object, void* arg) throw();

// Creates a NiAmbientLight with the thread context set to 0x3b and loads it from the stream.
NiAmbientLight* NiAmbientLight_CreateClone(ObjectStream* stream, void* kCloning)
{
    ContextScope scope(0x3b);
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(NiAmbientLight), 0x10, true);
    NiAmbientLight* object = memory ? new (memory) NiAmbientLight() : nullptr;
    NiLight_CopyMembers(stream, object, kCloning);
    return object;
}
}   // namespace ns_NiAmbientLight_CreateClone

// @f4 0x141bcfbc0  gamebryo/corelibs/nimain/NiAmbientLight.cpp:44
void NiLight_LoadBinary();

void NiAmbientLight_LoadBinary(void)
{
    NiLight_LoadBinary();
    return;
}

// @f4 0x141bcfbd0  gamebryo/corelibs/nimain/NiAmbientLight.cpp:49
void NiLight_LinkObject();

void NiAmbientLight_LinkObject(void)
{
    NiLight_LinkObject();
    return;
}

// @f4 0x141bcfbe0  gamebryo/corelibs/nimain/NiAmbientLight.cpp:57
void NiLight_RegisterStreamables();

void NiAmbientLight_RegisterStreamables(void)
{
    NiLight_RegisterStreamables();
    return;
}

// @f4 0x141bcfbf0  gamebryo/corelibs/nimain/NiAmbientLight.cpp:65
void NiLight_SaveBinary();

void NiAmbientLight_SaveBinary(void)
{
    NiLight_SaveBinary();
    return;
}

// @f4 0x141bcfc00  gamebryo/corelibs/nimain/NiAmbientLight.cpp:70
void NiLight_IsEqual();

void NiAmbientLight_IsEqual(void)
{
    NiLight_IsEqual();
    return;
}

// @f4 0x141bcfc10  gamebryo/corelibs/nimain/NiAmbientLight.cpp:41
namespace ns_NiAmbientLight_CreateObject {
// The per-thread allocation context id.  src: reasoned name
extern __declspec(thread) uint32_t etMemContextS;

// The engine's heap.  src: reasoned name
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state) throw();
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned) throw();

// The object's base part; its constructor is the shared one.  src: reasoned name
struct ObjectBase {
    void** vtable;
    char unknown008[0x168];
};

void NiLight_ctor(ObjectBase* base) throw();

// src: RTTI NiAmbientLight
extern void* NiAmbientLight_vftable[];

// src: RTTI NiAmbientLight
struct NiAmbientLight : ObjectBase {
    NiAmbientLight()
    {
        NiLight_ctor(this);
        vtable = NiAmbientLight_vftable;
    }
};

// Sets the thread's allocation context for a scope.  src: reasoned name
struct ContextScope {
    uint32_t saved;
    explicit ContextScope(uint32_t id) : saved(etMemContextS) { etMemContextS = id; }
    ~ContextScope() { etMemContextS = saved; }
};

// Creates a NiAmbientLight (16-byte aligned) with the thread context set to 0x3b.
NiAmbientLight* NiAmbientLight_CreateObject()
{
    ContextScope scope(0x3b);
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(NiAmbientLight), 0x10, true);
    if (memory)
        return new (memory) NiAmbientLight();
    return nullptr;
}
}   // namespace ns_NiAmbientLight_CreateObject

// @f4 0x141bcfcc0  gamebryo/corelibs/nimain/NiAmbientLight.cpp:23
namespace ns_NiAmbientLight_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const NiAmbientLight_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* NiAmbientLight_ctor();
};
// Base class constructor.
void NiLight_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::NiAmbientLight_ctor()
{
    NiLight_ctor(this);
    vftable = NiAmbientLight_vftable;
    return this;
}
}   // namespace ns_NiAmbientLight_ctor

// @f4 0x141bcfd10
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, unsigned char);
void MemoryManager_UpdateInitState(void*, void*);
void NiLight_dtor(void*, int);

void* NiAmbientLight_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    NiLight_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 1);
    }
    return apArg1;
}

// @f4 0x141bcfd70  gamebryo/corelibs/nimain/NiAmbientLight.h:23
namespace ns_NiAmbientLight_GetRTTI {
struct NiRTTI;
extern const NiRTTI NiAmbientLight_ms_RTTI;

class NiAmbientLight {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiAmbientLight::GetRTTI() const
{
    return &NiAmbientLight_ms_RTTI;
}
}   // namespace ns_NiAmbientLight_GetRTTI

// @f4 0x142aefdc0  gamebryo/corelibs/nimain/NiAmbientLight.cpp:19
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiAmbientLight_ms_RTTI;
extern TypeInfo NiLight_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiAmbientLight type by name.  src: STRING "NiAmbientLight"
void init_NiAmbientLight_ms_RTTI()
{
    NiRTTI_ctor(&NiAmbientLight_ms_RTTI, "NiAmbientLight", &NiLight_ms_RTTI);
}
