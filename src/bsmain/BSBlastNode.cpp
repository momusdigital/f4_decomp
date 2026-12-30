// Functions of bsmain/BSBlastNode in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <string.h>
#include "MemoryManager.h"
#include <intrin.h>
#include "BSFixedString.h"
#include <new>

// @f4 0x141cc0340  bsmain/BSBlastNode.cpp:33
namespace ns_BSBlastNode_CreateClone {
class BSBlastNode;
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void* MemoryManager_Allocate(void* self, uint64_t size, uint32_t align, uint8_t flag);
extern "C" void BSRangeNode_ctor(void* self);
extern "C" void BSRangeNode_CopyMembers(void* self, void* node, void* arg);
extern "C" void* BSBlastNode_vftable;
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" uint8_t MemoryManager_Instance_cbuffer;

extern "C" void* BSBlastNode_CreateClone(BSBlastNode* self, void* arCloneData)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* node = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x150, 0x10, 1);
    if (node != nullptr) {
        BSRangeNode_ctor(node);
        *reinterpret_cast<void**>(node) = &BSBlastNode_vftable;
    } else {
        node = nullptr;
    }
    BSRangeNode_CopyMembers(self, node, arCloneData);
    return node;
}
}   // namespace ns_BSBlastNode_CreateClone

// @f4 0x141cc03e0  bsmain/BSBlastNode.cpp:75
void BSRangeNode_LoadBinary();

void BSBlastNode_LoadBinary(void)
{
    BSRangeNode_LoadBinary();
    return;
}

// @f4 0x141cc03f0  bsmain/BSBlastNode.cpp:84
void BSRangeNode_LinkObject();

void BSBlastNode_LinkObject(void)
{
    BSRangeNode_LinkObject();
    return;
}

// @f4 0x141cc0400  bsmain/BSBlastNode.cpp:96
namespace ns_BSBlastNode_RegisterStreamables {
class NiStream;

// Blast scene node.  src: RTTI (owner class)
struct BSBlastNode
{
    bool RegisterStreamables(NiStream& stream);
};

bool BSRangeNode_RegisterStreamables(BSBlastNode* node, NiStream& stream);

// Registers the node with the stream; it has no extra objects of its own.
bool BSBlastNode::RegisterStreamables(NiStream& arStream)
{
    if (!BSRangeNode_RegisterStreamables(this, arStream))
        return false;
    return true;
}
}   // namespace ns_BSBlastNode_RegisterStreamables

// @f4 0x141cc0420  bsmain/BSBlastNode.cpp:110
void BSRangeNode_SaveBinary();

void BSBlastNode_SaveBinary(void)
{
    BSRangeNode_SaveBinary();
    return;
}

// @f4 0x141cc0430  bsmain/BSBlastNode.cpp:120
void BSRangeNode_IsEqual();

void BSBlastNode_IsEqual(void)
{
    BSRangeNode_IsEqual();
    return;
}

// @f4 0x141cc0440  bsmain/BSBlastNode.cpp:131
namespace ns_BSBlastNode_CreateObject {
struct NiObject;

struct NiObject
{
	void** pVtable;
};

extern unsigned int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern void* BSBlastNode_vftable[];
void MemoryManager_UpdateInitState(void*, void*);
void BSRangeNode_ctor(NiObject*);

NiObject* BSBlastNode_CreateObject()
{
	if (MemoryManager_Instance_uiinitFence != 2)
	{
	MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	}
	NiObject* r1 = static_cast<NiObject*>(MemoryManager_Instance_cbuffer.Allocate(0x150, 0x10, true));
	if (r1)
	{
	BSRangeNode_ctor(r1);
	r1->pVtable = BSBlastNode_vftable;
	return r1;
	}
	return r1;
}
}   // namespace ns_BSBlastNode_CreateObject

// @f4 0x141cc04b0  bsmain/BSBlastNode.cpp:134
// Same code as 0x14019c020 (matched). Original name unknown.
void BSBlastNode_CreateObject();

void CreateNS_BSBlastNode_Create(void)
{
    BSBlastNode_CreateObject();
    return;
}

// @f4 0x141cc04c0  bsmain/BSBlastNode.h:43
namespace ns_BSBlastNode_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const BSBlastNode_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* BSBlastNode_ctor();
};
// Base class constructor.
void BSRangeNode_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::BSBlastNode_ctor()
{
    BSRangeNode_ctor(this);
    vftable = BSBlastNode_vftable;
    return this;
}
}   // namespace ns_BSBlastNode_ctor

// @f4 0x141cc0500
namespace ns_BSBlastNode_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, unsigned char);
void MemoryManager_UpdateInitState(void*, void*);
void BSNiNode_dtor(void*, int);

void* BSBlastNode_scalar_deleting_dtor(void* apArg1, int apArg2)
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
}   // namespace ns_BSBlastNode_scalar_deleting_dtor

// @f4 0x141cc0560  bsmain/BSBlastNode.h:37
namespace ns_BSBlastNode_GetRTTI {
struct NiRTTI;
extern const NiRTTI BSBlastNode_ms_RTTI;

class BSBlastNode {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* BSBlastNode::GetRTTI() const
{
    return &BSBlastNode_ms_RTTI;
}
}   // namespace ns_BSBlastNode_GetRTTI

// @f4 0x142af4880  bsmain/BSBlastNode.cpp:23
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSBlastNode_ms_RTTI;
extern TypeInfo BSRangeNode_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSBlastNode type by name.  src: STRING "BSBlastNode"
void init_BSBlastNode_ms_RTTI()
{
    NiRTTI_ctor(&BSBlastNode_ms_RTTI, "BSBlastNode", &BSRangeNode_ms_RTTI);
}
