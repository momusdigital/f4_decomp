// Functions of bsmain/BSPSysSubTexModifier in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include "NiObject.h"
#include "NiPoint3.h"
#include <stdint.h>
#include <intrin.h>
#include <stddef.h>
#include <string.h>
#include "Setting.h"
#include <stdlib.h>
#include "types/NiRTTI.h"
#include "types/BSPSysSubTexModifier.h"

// @f4 0x141cfdb20  bsmain/BSPSysSubTexModifier.cpp:103
struct CopyableRecord
{
    char base[0x30];
    int values[7];
};

void NiPSysModifier_CopyMembers(CopyableRecord* source, CopyableRecord* dest);

// src: reasoned name (base copy, then copies its seven own values)
void BSPSysSubTexModifier_CopyMembers(CopyableRecord* source, CopyableRecord* dest)
{
    NiPSysModifier_CopyMembers(source, dest);
    dest->values[0] = source->values[0];
    dest->values[1] = source->values[1];
    dest->values[2] = source->values[2];
    dest->values[3] = source->values[3];
    dest->values[4] = source->values[4];
    dest->values[5] = source->values[5];
    dest->values[6] = source->values[6];
}

// @f4 0x141cfdb70  bsmain/BSPSysSubTexModifier.cpp:120
extern "C" void NiPSysModifier_LoadBinary(void* self);


struct Vtbl {
    uint8_t unk00[0x28];
    void* (__fastcall* fn28)(void* self, void* dest, uint32_t size);
};

struct NiBinaryStream {
    Vtbl* vtable;
    uint64_t m_uiAbsoluteCurrentPos;
};

struct NiStream {
    uint8_t unk00[0x398];
    NiBinaryStream* m_pkIstr;
};

extern "C" void BSPSysSubTexModifier_LoadBinary(BSPSysSubTexModifier* self, NiStream& ctx)
{
    NiPSysModifier_LoadBinary(self);
    NiBinaryStream* obj = ctx.m_pkIstr;
    void* r = obj->vtable->fn28(obj, &self->fStartFrame, 4);
    obj->m_uiAbsoluteCurrentPos += reinterpret_cast<uint64_t>(r);
    obj = ctx.m_pkIstr;
    r = obj->vtable->fn28(obj, &self->fStartFrameFudge, 4);
    obj->m_uiAbsoluteCurrentPos += reinterpret_cast<uint64_t>(r);
    obj = ctx.m_pkIstr;
    r = obj->vtable->fn28(obj, &self->fEndFrame, 4);
    obj->m_uiAbsoluteCurrentPos += reinterpret_cast<uint64_t>(r);
    obj = ctx.m_pkIstr;
    r = obj->vtable->fn28(obj, &self->fLoopStartFrame, 4);
    obj->m_uiAbsoluteCurrentPos += reinterpret_cast<uint64_t>(r);
    obj = ctx.m_pkIstr;
    r = obj->vtable->fn28(obj, &self->fLoopStartFrameFudge, 4);
    obj->m_uiAbsoluteCurrentPos += reinterpret_cast<uint64_t>(r);
    obj = ctx.m_pkIstr;
    r = obj->vtable->fn28(obj, &self->fFrameCount, 4);
    obj->m_uiAbsoluteCurrentPos += reinterpret_cast<uint64_t>(r);
    obj = ctx.m_pkIstr;
    r = obj->vtable->fn28(obj, &self->fFrameCountFudge, 4);
    obj->m_uiAbsoluteCurrentPos += reinterpret_cast<uint64_t>(r);
}

// @f4 0x141cfdc80  bsmain/BSPSysSubTexModifier.cpp:133
void NiPSysModifier_LinkObject();

void BSPSysSubTexModifier_LinkObject(void)
{
    NiPSysModifier_LinkObject();
    return;
}

// @f4 0x141cfdc90  bsmain/BSPSysSubTexModifier.cpp:138
extern "C" bool NiPSysModifier_RegisterStreamables(void* self, void* stream);
// src: PC_PDB_2019 0x141cfdc90
bool BSPSysSubTexModifier_RegisterStreamables(void* self, void* stream) { return NiPSysModifier_RegisterStreamables(self, stream); }

// @f4 0x141cfdca0  bsmain/BSPSysSubTexModifier.cpp:143
namespace ns_BSPSysSubTexModifier_SaveBinary {
typedef uint64_t (*StoredCallback1)(uint64_t, uint64_t, uint64_t);
typedef uint64_t (*StoredCallback2)(uint64_t, uint64_t, uint64_t);
typedef uint64_t (*StoredCallback3)(uint64_t, uint64_t, uint64_t);
typedef uint64_t (*StoredCallback4)(uint64_t, uint64_t, uint64_t);
typedef uint64_t (*StoredCallback5)(uint64_t, uint64_t, uint64_t);
typedef uint64_t (*StoredCallback6)(uint64_t, uint64_t, uint64_t);
typedef uint64_t (*StoredCallback7)(uint64_t, uint64_t, uint64_t);
void NiPSysModifier_SaveBinary();

void BSPSysSubTexModifier_SaveBinary(int64_t self,int64_t kStream)

{

  int64_t *value1;

  int64_t value2;

  NiPSysModifier_SaveBinary();

  value1 = *(int64_t **)(kStream + 0x3a0);

  value2 = (*reinterpret_cast<const StoredCallback1*>((*value1 + 0x30)))((uint64_t)(value1), (uint64_t)(self + 0x30), (uint64_t)(4));

  value1[1] = value1[1] + value2;

  value1 = *(int64_t **)(kStream + 0x3a0);

  value2 = (*reinterpret_cast<const StoredCallback2*>((*value1 + 0x30)))((uint64_t)(value1), (uint64_t)(self + 0x34), (uint64_t)(4));

  value1[1] = value1[1] + value2;

  value1 = *(int64_t **)(kStream + 0x3a0);

  value2 = (*reinterpret_cast<const StoredCallback3*>((*value1 + 0x30)))((uint64_t)(value1), (uint64_t)(self + 0x38), (uint64_t)(4));

  value1[1] = value1[1] + value2;

  value1 = *(int64_t **)(kStream + 0x3a0);

  value2 = (*reinterpret_cast<const StoredCallback4*>((*value1 + 0x30)))((uint64_t)(value1), (uint64_t)(self + 0x3c), (uint64_t)(4));

  value1[1] = value1[1] + value2;

  value1 = *(int64_t **)(kStream + 0x3a0);

  value2 = (*reinterpret_cast<const StoredCallback5*>((*value1 + 0x30)))((uint64_t)(value1), (uint64_t)(self + 0x40), (uint64_t)(4));

  value1[1] = value1[1] + value2;

  value1 = *(int64_t **)(kStream + 0x3a0);

  value2 = (*reinterpret_cast<const StoredCallback6*>((*value1 + 0x30)))((uint64_t)(value1), (uint64_t)(self + 0x44), (uint64_t)(4));

  value1[1] = value1[1] + value2;

  value1 = *(int64_t **)(kStream + 0x3a0);

  value2 = (*reinterpret_cast<const StoredCallback7*>((*value1 + 0x30)))((uint64_t)(value1), (uint64_t)(self + 0x48), (uint64_t)(4));

  value1[1] = value1[1] + value2;

  return;

}
}   // namespace ns_BSPSysSubTexModifier_SaveBinary

// @f4 0x141cfde40  bsmain/BSPSysSubTexModifier.cpp:117
namespace ns_BSPSysSubTexModifier_CreateObject {
extern "C" uint8_t MemoryManager_Instance_cbuffer;
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void* BSPSysSubTexModifier_vftable[];
extern "C" void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
extern "C" void* MemoryManager_Allocate(void* mgr, size_t size, uint32_t align, bool zero);
extern "C" void NiPSysModifier_ctor(void* obj);
extern "C" __declspec(thread) uint32_t etMemContextS;

struct AutoTag {
    uint32_t prev;
    AutoTag(uint32_t v) {
        prev = etMemContextS;
        etMemContextS = v;
    }
    ~AutoTag() {
        etMemContextS = prev;
    }
};

struct CreatedObj {
    void* vtbl;
};

static inline void* GetMemMgr() {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return &MemoryManager_Instance_cbuffer;
}

// Allocates and initializes a BSPSysSubTexModifier instance under TLS tag 0x3b.
// src: reasoned name
void* Create_BSPSysSubTexModifier()
{
    AutoTag guard(0x3b);
    CreatedObj* obj = (CreatedObj*)MemoryManager_Allocate(GetMemMgr(), 0x50, 0, false);
    if (obj) {
        NiPSysModifier_ctor(obj);
        obj->vtbl = BSPSysSubTexModifier_vftable;
        return obj;
    }
    return 0;
}
}   // namespace ns_BSPSysSubTexModifier_CreateObject

// @f4 0x141cfdef0  bsmain/BSPSysSubTexModifier.cpp:36
namespace ns_BSPSysSubTexModifier_ctor_char {
extern "C" void* BSFixedString_ctor_char(void* self, const char* str);
extern "C" void BSFixedString_dtor(void* self);
extern "C" void NiPSysModifier_ctor_BSFixedString(void* self, void* name, uint32_t flags);
extern "C" uint8_t BSPSysSubTexModifier_vftable[];

struct BSPSysSubTexModifier {
    void* vftable;
    uint8_t unk08[0x28];
    float fStartFrame;
    float fStartFrameFudge;
    float fEndFrame;
    float fLoopStartFrame;
    float fLoopStartFrameFudge;
    float fFrameCount;
    float fFrameCountFudge;
};

extern "C" BSPSysSubTexModifier* BSPSysSubTexModifier_ctor_char(BSPSysSubTexModifier* self, const char* pcName, float afStartFrame, float afStartFrameFudge,
                                        float afEndFrame, float afLoopStartFrame, float afLoopStartFrameFudge, float afFrameCount, float afFrameCountFudge)
{
    uint8_t buf[8];
    void* str = BSFixedString_ctor_char(buf, pcName);
    NiPSysModifier_ctor_BSFixedString(self, str, 0xbb8);
    BSFixedString_dtor(buf);
    self->vftable = BSPSysSubTexModifier_vftable;
    self->fStartFrame = afStartFrame;
    self->fStartFrameFudge = afStartFrameFudge;
    self->fEndFrame = afEndFrame;
    self->fLoopStartFrame = afLoopStartFrame;
    self->fLoopStartFrameFudge = afLoopStartFrameFudge;
    self->fFrameCount = afFrameCount;
    self->fFrameCountFudge = afFrameCountFudge;
    return self;
}
}   // namespace ns_BSPSysSubTexModifier_ctor_char

// @f4 0x141cfe0d0  bsmain/BSPSysSubTexModifier.cpp:43
namespace ns_BSPSysSubTexModifier_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const BSPSysSubTexModifier_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* BSPSysSubTexModifier_ctor();
};
// Base class constructor.
void NiPSysModifier_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::BSPSysSubTexModifier_ctor()
{
    NiPSysModifier_ctor(this);
    vftable = BSPSysSubTexModifier_vftable;
    return this;
}
}   // namespace ns_BSPSysSubTexModifier_ctor

// @f4 0x141cfe100  bsmain/BSPSysSubTexModifier.cpp:117
// Same code as 0x14019c020 (matched). Original name unknown.
void BSPSysSubTexModifier_CreateObject();

void CreateNS_BSPSysSubTexModifier_Create(void)
{
    BSPSysSubTexModifier_CreateObject();
    return;
}

// @f4 0x141cfe120
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void NiPSysModifier_dtor(void*, int);

void* BSPSysSubTexModifier_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    NiPSysModifier_dtor(apArg1, apArg2);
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

// @f4 0x141cfe180  bsmain/BSPSysSubTexModifier.h:30
namespace ns_BSPSysSubTexModifier_GetRTTI {
extern const NiRTTI BSPSysSubTexModifier_ms_RTTI;

class BSPSysSubTexModifier {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* BSPSysSubTexModifier::GetRTTI() const
{
    return &BSPSysSubTexModifier_ms_RTTI;
}
}   // namespace ns_BSPSysSubTexModifier_GetRTTI

// @f4 0x142af59a0  bsmain/BSPSysSubTexModifier.cpp:21
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSPSysSubTexModifier_ms_RTTI;
extern TypeInfo NiPSysModifier_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSPSysSubTexModifier type by name.  src: STRING "BSPSysSubTexModifier"
void init_BSPSysSubTexModifier_ms_RTTI()
{
    NiRTTI_ctor(&BSPSysSubTexModifier_ms_RTTI, "BSPSysSubTexModifier", &NiPSysModifier_ms_RTTI);
}
