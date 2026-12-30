// Functions of gamebryo/corelibs/nianimation/NiBlendTransformInterpolator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint3.h"
#include <stddef.h>
#include <stdint.h>
#include "MemoryManager.h"
#include <intrin.h>
#include "shared/ConstructedObject.h"
#include "NiObjectNET.h"
#include "types/NiBlendInterpolator.h"

// @f4 0x141c24620  gamebryo/corelibs/nianimation/NiBlendTransformInterpolator.cpp:287
namespace ns_NiBlendTransformInterpolator_CreateClone {
extern "C" {
extern __declspec(thread) uint32_t etMemContextS;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern void* NiBlendTransformInterpolator_vftable[];
void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
void* __fastcall MemoryManager_Allocate(void* mgr, uint64_t size, uint32_t align, bool aligned);
void NiBlendInterpolator_ctor(void* mem);
void NiBlendInterpolator_CopyMembers(void* self, void* prop, void* arg);
}

struct Tls {
    uint32_t prev;
    Tls(uint32_t v) : prev(etMemContextS) {
        etMemContextS = v;
    }
    ~Tls() {
        etMemContextS = prev;
    }
};

struct Obj {
    void* vtbl;
};

// Allocates a property under guarded TLS mode and attaches it to the target object.
// src: RTTI
void* CreateGuardedProperty(void* self, void* kCloning) {
    Tls guard(0x74);
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    Obj* obj = (Obj*)MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x48, 0, false);
    if (obj) {
        NiBlendInterpolator_ctor(obj);
        obj->vtbl = NiBlendTransformInterpolator_vftable;
    } else {
        obj = 0;
    }
    NiBlendInterpolator_CopyMembers(self, obj, kCloning);
    return obj;
}
}   // namespace ns_NiBlendTransformInterpolator_CreateClone

// @f4 0x141c24700  gamebryo/corelibs/nianimation/NiBlendTransformInterpolator.cpp:310
void NiBlendInterpolator_LoadBinary();

void NiBlendTransformInterpolator_LoadBinary(void)
{
    NiBlendInterpolator_LoadBinary();
    return;
}

// @f4 0x141c24710  gamebryo/corelibs/nianimation/NiBlendTransformInterpolator.cpp:315
void NiBlendInterpolator_LinkObject();

void NiBlendTransformInterpolator_LinkObject(void)
{
    NiBlendInterpolator_LinkObject();
    return;
}

// @f4 0x141c24720  gamebryo/corelibs/nianimation/NiBlendTransformInterpolator.cpp:320
void NiBlendInterpolator_RegisterStreamables();

void NiBlendTransformInterpolator_RegisterStreamables(void)
{
    NiBlendInterpolator_RegisterStreamables();
    return;
}

// @f4 0x141c24730  gamebryo/corelibs/nianimation/NiBlendTransformInterpolator.cpp:325
void NiBlendInterpolator_SaveBinary();

void NiBlendTransformInterpolator_SaveBinary(void)
{
    NiBlendInterpolator_SaveBinary();
    return;
}

// @f4 0x141c24740  gamebryo/corelibs/nianimation/NiBlendTransformInterpolator.cpp:330
unsigned char NiBlendInterpolator_IsEqual();

bool NiBlendTransformInterpolator_IsEqual()
{
    unsigned char result = NiBlendInterpolator_IsEqual();
    return result != 0;
}

// @f4 0x141c24760  gamebryo/corelibs/nianimation/NiBlendTransformInterpolator.cpp:307
namespace ns_NiBlendTransformInterpolator_CreateObject {
class NiBlendInterpolator
{
public:
    virtual void vm00();
};

class NiBlendTransformInterpolator
{
public:
    virtual void vm00();
};

// Per-thread heap guard: .tls + 0x9c0 (template VA 0x146a8c9c0).
extern __declspec(thread) int etMemContextS[1];

extern unsigned char MemoryManager_Instance_cbuffer;
extern unsigned int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(void* heap, unsigned int* state);
void* MemoryManager_Allocate(void* heap, unsigned int size, unsigned int align, unsigned int flags);
void NiBlendInterpolator_ctor(void* self);

// The saved guard value kept in a holder object.
struct Holder
{
    int saved;
};

NiBlendTransformInterpolator* NiBlendTransformInterpolator_CreateObject()
{
    Holder holder;
    holder.saved = etMemContextS[0];
    etMemContextS[0] = 0x74;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void* mem = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x48, 0, 0);
    if (mem != 0)
    {
        NiBlendInterpolator_ctor(mem);
        ((NiBlendTransformInterpolator*)mem)
            ->NiBlendTransformInterpolator::NiBlendTransformInterpolator();
        etMemContextS[0] = holder.saved;
        return (NiBlendTransformInterpolator*)mem;
    }
    etMemContextS[0] = holder.saved;
    return 0;
}
}   // namespace ns_NiBlendTransformInterpolator_CreateObject

// @f4 0x141c24810  gamebryo/corelibs/nianimation/NiBlendTransformInterpolator.cpp:31
// Base constructor of the object.
void NiBlendInterpolator_ctor_bool(ConstructedObject* object);

extern const char NiBlendTransformInterpolator_vftable;

// Constructor: builds the base part, then installs this class's vtable.
ConstructedObject* NiBlendTransformInterpolator_ctor_bool(ConstructedObject* object)
{
    NiBlendInterpolator_ctor_bool(object);
    object->vtable = &NiBlendTransformInterpolator_vftable;
    return object;
}

// @f4 0x141c24840  gamebryo/corelibs/nianimation/NiBlendTransformInterpolator.cpp:264
namespace ns_NiBlendTransformInterpolator_Update_NiQuatTransform {
class NiObjectNET;
struct NiQuatTransform;

// src: RTTI (.?AVNiBlendTransformInterpolator@@, a NiBlendInterpolator); fields from this function, names from the modding community (Gamebryo)
struct NiBlendTransformInterpolator {
    void* vtable;
    void* unk08;
    float m_fLastTime;          // 10
    uint16_t unk14;
    uint16_t unk16;
    uint16_t unk18;
    uint8_t m_ucInterpCount;     // 1A
};

bool NiBlendTransformInterpolator_StoreSingleValue(NiBlendTransformInterpolator* interpolator, float time, NiObjectNET* target, NiQuatTransform& value);  // StoreSingleValue
void NiBlendInterpolator_ComputeNormalizedWeights(NiBlendTransformInterpolator* interpolator);                                                  // NiBlendInterpolator::ComputeNormalizedWeights
bool NiBlendTransformInterpolator_BlendValues(NiBlendTransformInterpolator* interpolator, float time, NiObjectNET* target, NiQuatTransform& value);  // BlendValues

// src: modding community (NiInterpolator::Update, slot 40, overridden by NiBlendTransformInterpolator) and RTTI. One interpolator
// stores its value directly; several are weighted and blended; the time is remembered either way.
bool Update(NiBlendTransformInterpolator* interpolator, float fTime, NiObjectNET* pkInterpTarget, NiQuatTransform& kValue)
{
    bool result = false;
    if (interpolator->m_ucInterpCount == 1) {
        result = NiBlendTransformInterpolator_StoreSingleValue(interpolator, fTime, pkInterpTarget, kValue);
    } else if (interpolator->m_ucInterpCount > 0) {
        NiBlendInterpolator_ComputeNormalizedWeights(interpolator);
        result = NiBlendTransformInterpolator_BlendValues(interpolator, fTime, pkInterpTarget, kValue);
    }
    interpolator->m_fLastTime = fTime;
    return result;
}
}   // namespace ns_NiBlendTransformInterpolator_Update_NiQuatTransform

// @f4 0x141c248c0  gamebryo/corelibs/nianimation/NiBlendTransformInterpolator.cpp:39
class NiBlendTransformInterpolator;

bool NiBlendTransformInterpolator_IsTransformValueSupported(const NiBlendTransformInterpolator*)
{
    return true;
}

// @f4 0x141c248d0  gamebryo/corelibs/nianimation/NiBlendTransformInterpolator.cpp:291
void NiBlendInterpolator_CopyMembers();

void NiBlendTransformInterpolator_CreateCloneInPlace(void)
{
    NiBlendInterpolator_CopyMembers();
    return;
}

// @f4 0x141c248e0  gamebryo/corelibs/nianimation/NiBlendTransformInterpolator.cpp:35
namespace ns_NiBlendTransformInterpolator_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const NiBlendTransformInterpolator_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* NiBlendTransformInterpolator_ctor();
};
// Base class constructor.
void NiBlendInterpolator_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::NiBlendTransformInterpolator_ctor()
{
    NiBlendInterpolator_ctor(this);
    vftable = NiBlendTransformInterpolator_vftable;
    return this;
}
}   // namespace ns_NiBlendTransformInterpolator_ctor

// @f4 0x141c24910  gamebryo/corelibs/nianimation/NiBlendTransformInterpolator.cpp:45
// NiBlendTransformInterpolator_InterpolatorIsCorrectType: calls virtual function 51 of the given object (this object is not used).
// src: reasoned (name unknown)
class Inner {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
    virtual void Unk0D();
    virtual void Unk0E();
    virtual void Unk0F();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk1A();
    virtual void Unk1B();
    virtual void Unk1C();
    virtual void Unk1D();
    virtual void Unk1E();
    virtual void Unk1F();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk2A();
    virtual void Unk2B();
    virtual void Unk2C();
    virtual void Unk2D();
    virtual void Unk2E();
    virtual void Unk2F();
    virtual void Unk30();
    virtual void Unk31();
    virtual void Unk32();
    virtual void Unk33();  // 198
};

struct Object {
    uint64_t unk00;  // 00

    void NiBlendTransformInterpolator_InterpolatorIsCorrectType(Inner* a_object);
};

void Object::NiBlendTransformInterpolator_InterpolatorIsCorrectType(Inner* a_object)
{
    a_object->Unk33();
}

// @f4 0x141c24f60  gamebryo/corelibs/nianimation/NiBlendTransformInterpolator.cpp:307
// Same code as 0x14019c020 (matched). Original name unknown.
void NiBlendTransformInterpolator_CreateObject();

void CreateNS_NiBlendTransformInterpolator_Create(void)
{
    NiBlendTransformInterpolator_CreateObject();
    return;
}

// @f4 0x141c24f70
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void NiBlendInterpolator_dtor(void*, int);

void* NiBlendTransformInterpolator_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    NiBlendInterpolator_dtor(apArg1, apArg2);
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

// @f4 0x141c25000  gamebryo/corelibs/nianimation/NiBlendTransformInterpolator.h:28
namespace ns_NiBlendTransformInterpolator_GetRTTI {
struct NiRTTI;
extern const NiRTTI NiBlendTransformInterpolator_ms_RTTI;

class NiBlendTransformInterpolator {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiBlendTransformInterpolator::GetRTTI() const
{
    return &NiBlendTransformInterpolator_ms_RTTI;
}
}   // namespace ns_NiBlendTransformInterpolator_GetRTTI

// @f4 0x141c25060  gamebryo/corelibs/nimain/NiQuaternion.inl:124
struct NiQuaternion
{
    float m_fW;
    float m_fX;
    float m_fY;
    float m_fZ;
    void SetValues(float x, float y, float z, float w);
};

void NiQuaternion::SetValues(float x, float y, float z, float w)
{
    m_fW = x;
    m_fX = y;
    m_fZ = w;
    m_fY = z;
}

// @f4 0x141c25080  gamebryo/corelibs/nianimation/NiBlendTransformInterpolator.h:58
namespace ns_NiBlendTransformInterpolator_Update {
// src: PC_PDB_2019 0x141c25080

class NiInterpolator
{
public:
    virtual bool Update(float fTime, NiObjectNET* pkInterpTarget, float& kValue);
};


class NiBlendTransformInterpolator : public NiBlendInterpolator
{
public:
    virtual bool Update(float fTime, NiObjectNET* pkInterpTarget, NiPoint3& kValue);
};

// src: PC_PDB_2019 0x141c25080
bool NiBlendTransformInterpolator::Update(float fTime, NiObjectNET* pkInterpTarget, NiPoint3& fValue)
{
    return NiInterpolator::Update(fTime, pkInterpTarget, fValue.x);
}
}   // namespace ns_NiBlendTransformInterpolator_Update

// @f4 0x141c25090  gamebryo/corelibs/nianimation/NiBlendTransformInterpolator.h:60
void NiInterpolator_Update_NiColorA();

void NiBlendTransformInterpolator_Update_NiColorA(void)
{
    NiInterpolator_Update_NiColorA();
    return;
}

// @f4 0x141c250a0  gamebryo/corelibs/nianimation/NiBlendTransformInterpolator.h:59
void NiInterpolator_Update_NiPoint3();

void NiBlendTransformInterpolator_Update_NiPoint3(void)
{
    NiInterpolator_Update_NiPoint3();
    return;
}

// @f4 0x141c250b0  gamebryo/corelibs/nianimation/NiBlendTransformInterpolator.h:61
void NiInterpolator_Update_NiQuaternion();

void NiBlendTransformInterpolator_Update_NiQuaternion(void)
{
    NiInterpolator_Update_NiQuaternion();
    return;
}

// @f4 0x141c250c0  gamebryo/corelibs/nianimation/NiBlendTransformInterpolator.h:57
void NiInterpolator_Update_bool();

void NiBlendTransformInterpolator_Update_bool(void)
{
    NiInterpolator_Update_bool();
    return;
}

// @f4 0x142af0ba0  gamebryo/corelibs/nianimation/NiBlendTransformInterpolator.cpp:20
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiBlendTransformInterpolator_ms_RTTI;
extern TypeInfo NiBlendInterpolator_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiBlendTransformInterpolator type by name.  src: STRING "NiBlendTransformInterpolator"
void init_NiBlendTransformInterpolator_ms_RTTI()
{
    NiRTTI_ctor(&NiBlendTransformInterpolator_ms_RTTI, "NiBlendTransformInterpolator", &NiBlendInterpolator_ms_RTTI);
}
