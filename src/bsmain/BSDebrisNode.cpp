// Functions of bsmain/BSDebrisNode in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <string.h>
#include "MemoryManager.h"
#include <intrin.h>
#include "BSFixedString.h"
#include <new>

// @f4 0x141cc0570  bsmain/BSDebrisNode.cpp:33
namespace ns_BSDebrisNode_CreateClone {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void* MemoryManager_Allocate(void* self, uint32_t size, uint32_t align, bool flag);
extern "C" void BSRangeNode_ctor(void* self);
extern "C" void BSRangeNode_CopyMembers(void* self, void* node, void* arg);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void* MemoryManager_Instance_cbuffer;
extern "C" void* BSDebrisNode_vftable;

struct BSDebrisNode {
    void* vtable;
};

extern "C" void* BSDebrisNode_CreateClone(BSDebrisNode* self, void* arCloneData)
{
    if (MemoryManager_Instance_uiinitFence != 2U) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* mem = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x150, 0x10, true);
    BSDebrisNode* node;
    if (mem != nullptr) {
        BSRangeNode_ctor(mem);
        *reinterpret_cast<void**>(mem) = &BSDebrisNode_vftable;
        node = static_cast<BSDebrisNode*>(mem);
    } else {
        node = nullptr;
    }
    BSRangeNode_CopyMembers(self, node, arCloneData);
    return node;
}
}   // namespace ns_BSDebrisNode_CreateClone

// @f4 0x141cc0610  bsmain/BSDebrisNode.cpp:75
void BSRangeNode_LoadBinary();

void BSDebrisNode_LoadBinary(void)
{
    BSRangeNode_LoadBinary();
    return;
}

// @f4 0x141cc0620  bsmain/BSDebrisNode.cpp:84
void BSRangeNode_LinkObject();

void BSDebrisNode_LinkObject(void)
{
    BSRangeNode_LinkObject();
    return;
}

// @f4 0x141cc0630  bsmain/BSDebrisNode.cpp:96
unsigned char BSRangeNode_RegisterStreamables();

bool BSDebrisNode_RegisterStreamables()
{
    unsigned char result = BSRangeNode_RegisterStreamables();
    return result != 0;
}

// @f4 0x141cc0650  bsmain/BSDebrisNode.cpp:110
void BSRangeNode_SaveBinary();

void BSDebrisNode_SaveBinary(void)
{
    BSRangeNode_SaveBinary();
    return;
}

// @f4 0x141cc0660  bsmain/BSDebrisNode.cpp:120
void BSRangeNode_IsEqual();

void BSDebrisNode_IsEqual(void)
{
    BSRangeNode_IsEqual();
    return;
}

// @f4 0x141cc0670  bsmain/BSDebrisNode.cpp:131
namespace ns_BSDebrisNode_CreateObject {
struct NiObject;

struct NiObject
{
	void** pVtable;
};

extern unsigned int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern void* BSDebrisNode_vftable[];
void MemoryManager_UpdateInitState(void*, void*);
void BSRangeNode_ctor(NiObject*);

NiObject* BSDebrisNode_CreateObject()
{
	if (MemoryManager_Instance_uiinitFence != 2)
	{
	MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	}
	NiObject* r1 = static_cast<NiObject*>(MemoryManager_Instance_cbuffer.Allocate(0x150, 0x10, true));
	if (r1)
	{
	BSRangeNode_ctor(r1);
	r1->pVtable = BSDebrisNode_vftable;
	return r1;
	}
	return r1;
}
}   // namespace ns_BSDebrisNode_CreateObject

// @f4 0x141cc06e0  bsmain/BSDebrisNode.cpp:134
// Same code as 0x14019c020 (matched). Original name unknown.
void BSDebrisNode_CreateObject();

void CreateNS_BSDebrisNode_Create(void)
{
    BSDebrisNode_CreateObject();
    return;
}

// @f4 0x141cc06f0  bsmain/BSDebrisNode.h:42
namespace ns_BSDebrisNode_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const BSDebrisNode_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* BSDebrisNode_ctor();
};
// Base class constructor.
void BSRangeNode_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::BSDebrisNode_ctor()
{
    BSRangeNode_ctor(this);
    vftable = BSDebrisNode_vftable;
    return this;
}
}   // namespace ns_BSDebrisNode_ctor

// @f4 0x141cc0730
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, unsigned char);
void MemoryManager_UpdateInitState(void*, void*);
void BSNiNode_dtor(void*, int);

void* BSDebrisNode_scalar_deleting_dtor(void* apArg1, int apArg2)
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

// @f4 0x141cc0790  bsmain/BSDebrisNode.h:36
namespace ns_BSDebrisNode_GetRTTI {
struct NiRTTI;
extern const NiRTTI BSDebrisNode_ms_RTTI;

class BSDebrisNode {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* BSDebrisNode::GetRTTI() const
{
    return &BSDebrisNode_ms_RTTI;
}
}   // namespace ns_BSDebrisNode_GetRTTI

// @f4 0x142af48a0  bsmain/BSDebrisNode.cpp:23
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSDebrisNode_ms_RTTI;
extern TypeInfo BSRangeNode_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSDebrisNode type by name.  src: STRING "BSDebrisNode"
void init_BSDebrisNode_ms_RTTI()
{
    NiRTTI_ctor(&BSDebrisNode_ms_RTTI, "BSDebrisNode", &BSRangeNode_ms_RTTI);
}
