// Functions of bsmain/BSDamageStage in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <string.h>
#include "MemoryManager.h"
#include <intrin.h>
#include "BSFixedString.h"
#include <new>
#include "types/NiRTTI.h"

// @f4 0x141cc07a0  bsmain/BSDamageStage.cpp:32
namespace ns_BSDamageStage_CreateClone {
struct NiObject;

struct NiObject
{
	void** pVtable;
};

extern unsigned int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern void* BSDamageStage_vftable[];
void MemoryManager_UpdateInitState(void*, void*);
void BSRangeNode_ctor(NiObject*);
void BSRangeNode_CopyMembers(unsigned __int64, NiObject*, unsigned __int64);

NiObject* BSDamageStage_CreateClone(unsigned __int64 auiArg0, unsigned __int64 arCloneData)
{
	if (MemoryManager_Instance_uiinitFence != 2)
	{
	MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	}
	NiObject* r1 = static_cast<NiObject*>(MemoryManager_Instance_cbuffer.Allocate(0x150, 0x10, true));
	NiObject* v0;
	if (r1)
	{
	BSRangeNode_ctor(r1);
	r1->pVtable = BSDamageStage_vftable;
	v0 = r1;
	}
	else
	{
	v0 = 0;
	}
	BSRangeNode_CopyMembers(auiArg0, v0, arCloneData);
	return v0;
}
}   // namespace ns_BSDamageStage_CreateClone

// @f4 0x141cc0840  bsmain/BSDamageStage.cpp:76
void BSRangeNode_LoadBinary();

void BSDamageStage_LoadBinary(void)
{
    BSRangeNode_LoadBinary();
    return;
}

// @f4 0x141cc0850  bsmain/BSDamageStage.cpp:85
void BSRangeNode_LinkObject();

void BSDamageStage_LinkObject(void)
{
    BSRangeNode_LinkObject();
    return;
}

// @f4 0x141cc0860  bsmain/BSDamageStage.cpp:97
unsigned char BSRangeNode_RegisterStreamables();

bool BSDamageStage_RegisterStreamables()
{
    unsigned char result = BSRangeNode_RegisterStreamables();
    return result != 0;
}

// @f4 0x141cc0880  bsmain/BSDamageStage.cpp:111
void BSRangeNode_SaveBinary();

void BSDamageStage_SaveBinary(void)
{
    BSRangeNode_SaveBinary();
    return;
}

// @f4 0x141cc0890  bsmain/BSDamageStage.cpp:121
void BSRangeNode_IsEqual();

void BSDamageStage_IsEqual(void)
{
    BSRangeNode_IsEqual();
    return;
}

// @f4 0x141cc08a0  bsmain/BSDamageStage.cpp:132
namespace ns_BSDamageStage_CreateObject {
struct NiObject;

struct NiObject
{
	void** pVtable;
};

extern unsigned int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern void* BSDamageStage_vftable[];
void MemoryManager_UpdateInitState(void*, void*);
void BSRangeNode_ctor(NiObject*);

NiObject* BSDamageStage_CreateObject()
{
	if (MemoryManager_Instance_uiinitFence != 2)
	{
	MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	}
	NiObject* r1 = static_cast<NiObject*>(MemoryManager_Instance_cbuffer.Allocate(0x150, 0x10, true));
	if (r1)
	{
	BSRangeNode_ctor(r1);
	r1->pVtable = BSDamageStage_vftable;
	return r1;
	}
	return r1;
}
}   // namespace ns_BSDamageStage_CreateObject

// @f4 0x141cc0910  bsmain/BSDamageStage.cpp:142
namespace ns_BSDamageStage_UpdateDownwardPass {
void NiNode_UpdateDownwardPass(void* object);

struct BSDamageStage {
    char unk000[0x108];
    unsigned char flags;  // 108
};

// src: reasoned; NiNode_UpdateDownwardPass unless bit 0 of the flags is set. Name unknown.
void BSDamageStage_UpdateDownwardPass(BSDamageStage* object)
{
    if (!(object->flags & 1)) {
        NiNode_UpdateDownwardPass(object);
    }
}
}   // namespace ns_BSDamageStage_UpdateDownwardPass

// @f4 0x141cc0930  bsmain/BSDamageStage.cpp:151
struct Record
{
    unsigned __int64 field00, field08, field10, field18, field20, field28, field30, field38, field40, field48, field50, field58, field60, field68, field70, field78, field80, field88, field90, field98, fielda0, fielda8, fieldb0, fieldb8, fieldc0, fieldc8, fieldd0, fieldd8, fielde0, fielde8, fieldf0, fieldf8, field100;
    unsigned char flags;
};
extern void NiNode_UpdateSelectedDownwardPass(Record* record, void* context, unsigned int mode);

// src: reasoned - forwards the update when flag bit zero is clear.
void UpdateWhenFirstFlagClear(Record* record, void* context, unsigned int mode)
{
    if (!(record->flags & 1))
        NiNode_UpdateSelectedDownwardPass(record, context, mode);
}

// @f4 0x141cc0950  bsmain/BSDamageStage.cpp:160
namespace ns_BSDamageStage_UpdateRigidDownwardPass {
void NiNode_UpdateRigidDownwardPass(void* object);

struct BSDamageStage {
    char unk000[0x108];
    unsigned char flags;  // 108
};

// src: reasoned; NiNode_UpdateRigidDownwardPass unless bit 0 of the flags is set. Name unknown.
void BSDamageStage_UpdateRigidDownwardPass(BSDamageStage* object)
{
    if (!(object->flags & 1)) {
        NiNode_UpdateRigidDownwardPass(object);
    }
}
}   // namespace ns_BSDamageStage_UpdateRigidDownwardPass

// @f4 0x141cc0970  bsmain/BSDamageStage.cpp:135
void BSDamageStage_CreateObject();

void CreateNS_BSDamageStage_Create(void)
{
    BSDamageStage_CreateObject();
    return;
}

// @f4 0x141cc0980  bsmain/BSDamageStage.h:44
namespace ns_BSDamageStage_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const BSDamageStage_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* BSDamageStage_ctor();
};
// Base class constructor.
void BSRangeNode_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::BSDamageStage_ctor()
{
    BSRangeNode_ctor(this);
    vftable = BSDamageStage_vftable;
    return this;
}
}   // namespace ns_BSDamageStage_ctor

// @f4 0x141cc09c0
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, unsigned char);
void MemoryManager_UpdateInitState(void*, void*);
void BSNiNode_dtor(void*, int);

void* BSDamageStage_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSNiNode_dtor(apArg1, apArg2);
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

// @f4 0x141cc0a20  bsmain/BSDamageStage.h:38
namespace ns_BSDamageStage_GetRTTI {
extern const NiRTTI BSDamageStage_ms_RTTI;

class BSDamageStage {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* BSDamageStage::GetRTTI() const
{
    return &BSDamageStage_ms_RTTI;
}
}   // namespace ns_BSDamageStage_GetRTTI

// @f4 0x142af48c0  bsmain/BSDamageStage.cpp:22
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSDamageStage_ms_RTTI;
extern TypeInfo BSRangeNode_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSDamageStage type by name.  src: STRING "BSDamageStage"
void init_BSDamageStage_ms_RTTI()
{
    NiRTTI_ctor(&BSDamageStage_ms_RTTI, "BSDamageStage", &BSRangeNode_ms_RTTI);
}
