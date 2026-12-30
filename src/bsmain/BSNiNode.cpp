// Functions of bsmain/BSNiNode in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSFixedString.h"
#include "MemoryManager.h"
#include <string.h>
#include <intrin.h>
#include <stdint.h>
#include "NiRefObject.h"
#include "shared/DispatchObject.h"
#include "NiObject.h"
#include "NiPointer.h"
#include "NiObjectNET.h"
#include "NiAVObject.h"
#include "types/NiTimeController.h"
#include "types/NiExtraDataContainer.h"
#include "types/NiNode.h"
#include "types/BSNiNode.h"
#include "types/NiRTTI.h"

// @f4 0x141cd4660  bsmain/BSNiNode.cpp:128
namespace ns_BSNiNode_CreateClone {
class BSNiNode;
// Engine globals and helpers used by this function.
extern "C" {
    extern int   MemoryManager_Instance_uiinitFence;
    extern char  MemoryManager_Instance_cbuffer;
    extern char  BSNiNode_vftable;   // ??_7BSNiNode@@6B@  (src: RTTI)
    void  MemoryManager_UpdateInitState(void* guard, int* state);
    void* MemoryManager_Allocate(void* allocator, unsigned int size, unsigned int align, bool flag);
    void  NiNode_ctor(void* object, int arg);
    void  NiNode_CopyMembers(void* self, void* child, void* arg);
}

// The node begins with its virtual-table pointer.  src: RTTI (??_7BSNiNode@@6B@)
struct BSNiNodeHeader {
    void* vtable;
};

// Vtable shape used for the virtual call at +0x198 (slot 51).  src: RTTI
struct NiNode {
    virtual void slot0() {}
    virtual void DeleteThis() {}
    virtual void GetRTTI() {}
    virtual void slot3() {}
    virtual void slot4() {}
    virtual void IsSwitchNode() {}
    virtual void IsFadeNode() {}
    virtual void IsMultiBoundNode() {}
    virtual void IsGeometry() {}
    virtual void IsTriStrips() {}
    virtual void IsTriShape() {}
    virtual void IsDynamicTriShape() {}
    virtual void IsSegmentedTriShape() {}
    virtual void IsSubIndexTriShape() {}
    virtual void IsNiGeometry() {}
    virtual void IsNiTriBasedGeom() {}
    virtual void IsNiTriShape() {}
    virtual void IsParticlesGeom() {}
    virtual void IsParticleSystem() {}
    virtual void IsLinesGeom() {}
    virtual void IsLight() {}
    virtual void IsBhkNiCollisionObject() {}
    virtual void IsBhkBlendCollisionObject() {}
    virtual void IsBhkRigidBody() {}
    virtual void IsBhkLimitedHingeConstraint() {}
    virtual void IsbhkNPCollisionObject() {}
    virtual void CreateClone() {}
    virtual void LoadBinary() {}
    virtual void LinkObject() {}
    virtual void RegisterStreamables() {}
    virtual void SaveBinary() {}
    virtual void IsEqual() {}
    virtual void ProcessClone() {}
    virtual void PostLinkObject() {}
    virtual void StreamCanSkip() {}
    virtual void GetStreamableRTTI() {}
    virtual void GetBlockAllocationSize() {}
    virtual void GetGroup() {}
    virtual void SetGroup() {}
    virtual void IsNiControllerManager() {}
    virtual void UpdateControllers() {}
    virtual void PerformOp() {}
    virtual void AttachProperty() {}
    virtual void SetMaterialNeedsUpdate() {}
    virtual void SetDefaultMaterialNeedsUpdateFlag() {}
    virtual void SetAppCulled() {}
    virtual void GetObjectByName() {}
    virtual void SetSelectiveUpdateFlags() {}
    virtual void UpdateDownwardPass() {}
    virtual void UpdateSelectedDownwardPass() {}
    virtual void UpdateRigidDownwardPass() {}
    virtual void UpdateWorldBound() {}
};

// BSNiNode virtual slot 26: allocate a node, initialise it and attach it.
// src: RTTI (BSNiNode vtable slot 26)
void* BSNiNode_CreateClone(BSNiNode* self, void* arCloneData) {
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    void* mem = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x140, 0x10, true);
    void* node;
    if (mem) {
        NiNode_ctor(mem, 0);
        ((BSNiNodeHeader*)mem)->vtable = &BSNiNode_vftable;
        node = mem;
    } else {
        node = 0;
    }

    NiNode_CopyMembers(self, node, arCloneData);
    ((NiNode*)node)->UpdateWorldBound();
    return node;
}
}   // namespace ns_BSNiNode_CreateClone

// @f4 0x141cd4700  bsmain/BSNiNode.cpp:143
namespace ns_BSNiNode_CopyMembers {
void NiNode_CopyMembers();

void BSNiNode_CopyMembers(void)
{
    NiNode_CopyMembers();
    return;
}
}   // namespace ns_BSNiNode_CopyMembers

// @f4 0x141cd4710  bsmain/BSNiNode.cpp:25
namespace ns_BSNiNode_ctor {
struct BSNiNode;

struct BSNiNode
{
	void** pVtable;
};

extern void* BSNiNode_vftable[];
void NiNode_ctor(BSNiNode*, unsigned int);

BSNiNode* BSNiNode_ctor(BSNiNode* apThis)
{
	NiNode_ctor(apThis, 0);
	apThis->pVtable = BSNiNode_vftable;
	return apThis;
}
}   // namespace ns_BSNiNode_ctor

// @f4 0x141cd4a20  bsmain/BSNiNode.cpp:118
extern const char BSNiNode_vftable[];
void NiNode_dtor(DispatchObject* self);

void BSNiNode_dtor(DispatchObject* self)
{
    self->dispatch = BSNiNode_vftable;
    NiNode_dtor(self);
}

// @f4 0x141cd4a40  bsmain/BSNiNode.cpp:153
const char* BSFixedString_QString(const BSFixedString* name);

// src: PC_PDB_2019 0x141cd4a40
void BSNiNode::SetNewName(NiNode* apNode, const char* apAppend)
{
    const char* name = BSFixedString_QString(&apNode->m_kName);
    size_t nameLength;
    if (name) nameLength = static_cast<unsigned int>(strlen(name)); else nameLength = 0;
    size_t size = nameLength + strlen(apAppend) + 1;
    char* newName = static_cast<char*>(MemoryManager::Instance().Allocate(size, 0, false));
    if (name) strcpy_s(newName, size, name);
    strcat_s(newName, size, apAppend);
}

// @f4 0x141cd4b00
namespace ns_BSNiNode_scalar_deleting_dtor {
extern const void* const BSNiNode_vftable[];
void NiNode_dtor(void* object);
extern unsigned char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI BSNiNode; REASONED; destroys the object and conditionally releases its storage.
void* DeleteBSNiNode(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = BSNiNode_vftable;
    NiNode_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, true);
    }
    return object;
}
}   // namespace ns_BSNiNode_scalar_deleting_dtor

// @f4 0x141cd4b60  bsmain/BSNiNode.h:31
namespace ns_BSNiNode_GetRTTI {
extern const NiRTTI BSNiNode_ms_RTTI;

class BSNiNode {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* BSNiNode::GetRTTI() const
{
    return &BSNiNode_ms_RTTI;
}
}   // namespace ns_BSNiNode_GetRTTI

// @f4 0x142af4ce0  bsmain/BSNiNode.cpp:17
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSNiNode_ms_RTTI;
extern TypeInfo NiNode_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSNiNode type by name.  src: STRING "BSNiNode"
void init_BSNiNode_ms_RTTI()
{
    NiRTTI_ctor(&BSNiNode_ms_RTTI, "BSNiNode", &NiNode_ms_RTTI);
}
