// Functions of bsshader/BSLeafAnimNode in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include "NiPoint3.h"
#include <stdint.h>
#include "MemoryManager.h"
#include <math.h>
#include "shared/DispatchObject.h"

// @f4 0x1427d38b0  bsshader/BSLeafAnimNode.cpp:152
namespace ns_BSLeafAnimNode_CreateClone {
class MemoryManager;
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once
extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class NiCloningProcess;

// src: RTTI (.?AVBSLeafAnimNode@@); the fields this function copies
struct BSLeafAnimNode {
    uint8_t unk00[8];
};

void* BSLeafAnimNode_ctor(void* memory);   // the constructor; returns the object
void BSFadeNode_CopyMembers(BSLeafAnimNode* object, BSLeafAnimNode* clone, NiCloningProcess& process);  // copies the members

// src: RTTI (slot 26 of BSLeafAnimNode's vtable) and Gamebryo (CreateClone): a new BSLeafAnimNode on the engine heap (0x1e0 bytes, 16-byte aligned) with the base members copied.
BSLeafAnimNode* CreateClone(BSLeafAnimNode* object, NiCloningProcess& arCloneData)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x1e0, 0x10, true);
    BSLeafAnimNode* clone = memory ? static_cast<BSLeafAnimNode*>(BSLeafAnimNode_ctor(memory)) : 0;
    BSFadeNode_CopyMembers(object, clone, arCloneData);
    return clone;
}
}   // namespace ns_BSLeafAnimNode_CreateClone

// @f4 0x1427d3940  bsshader/BSLeafAnimNode.cpp:163
namespace ns_BSLeafAnimNode_CopyMembers {
void BSFadeNode_CopyMembers();

void BSLeafAnimNode_CopyMembers(void)
{
    BSFadeNode_CopyMembers();
    return;
}
}   // namespace ns_BSLeafAnimNode_CopyMembers

// @f4 0x1427d3950  bsshader/BSLeafAnimNode.cpp:72
void NiNode_LoadBinary();

void BSLeafAnimNode_LoadBinary(void)
{
    NiNode_LoadBinary();
    return;
}

// @f4 0x1427d3960  bsshader/BSLeafAnimNode.cpp:81
void NiNode_LinkObject();

void BSLeafAnimNode_LinkObject(void)
{
    NiNode_LinkObject();
    return;
}

// @f4 0x1427d3970  bsshader/BSLeafAnimNode.cpp:93
unsigned char NiNode_RegisterStreamables();

bool BSLeafAnimNode_RegisterStreamables()
{
    unsigned char result = NiNode_RegisterStreamables();
    return result != 0;
}

// @f4 0x1427d3990  bsshader/BSLeafAnimNode.cpp:105
void NiNode_SaveBinary();

void BSLeafAnimNode_SaveBinary(void)
{
    NiNode_SaveBinary();
    return;
}

// @f4 0x1427d39a0  bsshader/BSLeafAnimNode.cpp:116
void NiNode_IsEqual();

void BSLeafAnimNode_IsEqual(void)
{
    NiNode_IsEqual();
    return;
}

// @f4 0x1427d39b0  bsshader/BSLeafAnimNode.cpp:62
namespace ns_BSLeafAnimNode_CreateObject {
struct MemoryManager;
class BSLeafAnimNode;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
BSLeafAnimNode* BSLeafAnimNode_ctor(BSLeafAnimNode* node);

BSLeafAnimNode* BSLeafAnimNode_CreateObject()
{
    const size_t nodeSize = 0x1e0;
    const uint32_t nodeAlignment = 16;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    BSLeafAnimNode* node = static_cast<BSLeafAnimNode*>(
        MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, nodeSize, nodeAlignment, true));
    if (node)
        node = BSLeafAnimNode_ctor(node);
    return node;
}
}   // namespace ns_BSLeafAnimNode_CreateObject

// @f4 0x1427d3a10  bsshader/BSLeafAnimNode.cpp:32
namespace ns_BSLeafAnimNode_ctor {
extern "C" void BSFadeNode_ctor(void* self);
extern "C" float BSRandom_FloatTwoPi();
extern "C" void* BSLeafAnimNode_vftable;
extern "C" float fDefaultLeafAmplitudeRef_uValue_str;
extern "C" float fDefaultLeafFrequency_uValue_str;

struct BSLeafAnimNode {
    void* vtable;
    uint8_t unk08[0x1b8];
    uint32_t fSqrDistanceToCamera;
    float fLeafAmplitudeRefr;
    float fLeafFrequency;
    float fRunningTime;
    uint32_t fPreviousTimer;
};

extern "C" BSLeafAnimNode* BSLeafAnimNode_ctor(BSLeafAnimNode* self)
{
    BSFadeNode_ctor(self);
    self->vtable = &BSLeafAnimNode_vftable;
    self->fSqrDistanceToCamera = 0;
    self->fLeafAmplitudeRefr = fDefaultLeafAmplitudeRef_uValue_str;
    self->fLeafFrequency = fDefaultLeafFrequency_uValue_str;
    self->fPreviousTimer = 0;
    float f = BSRandom_FloatTwoPi();
    self->fRunningTime = f;
    return self;
}
}   // namespace ns_BSLeafAnimNode_ctor

// @f4 0x1427d3a80  bsshader/BSLeafAnimNode.cpp:49
namespace ns_BSLeafAnimNode_ctor_NiNode {
extern "C" void BSFadeNode_ctor_NiNode(void* self);
extern "C" float BSRandom_FloatTwoPi();
extern "C" void* BSLeafAnimNode_vftable;
extern "C" float fDefaultLeafAmplitudeRef_uValue_str;
extern "C" float fDefaultLeafFrequency_uValue_str;

struct BSLeafAnimNode {
    void* vtable;
    uint8_t unk08[0x1b8];
    uint32_t fSqrDistanceToCamera;
    float fLeafAmplitudeRefr;
    float fLeafFrequency;
    float fRunningTime;
    uint32_t fPreviousTimer;
};

extern "C" BSLeafAnimNode* BSLeafAnimNode_ctor_NiNode(BSLeafAnimNode* self)
{
    BSFadeNode_ctor_NiNode(self);
    self->vtable = &BSLeafAnimNode_vftable;
    self->fSqrDistanceToCamera = 0;
    self->fLeafAmplitudeRefr = fDefaultLeafAmplitudeRef_uValue_str;
    self->fLeafFrequency = fDefaultLeafFrequency_uValue_str;
    self->fPreviousTimer = 0;
    float f = BSRandom_FloatTwoPi();
    self->fRunningTime = f;
    return self;
}
}   // namespace ns_BSLeafAnimNode_ctor_NiNode

// @f4 0x1427d3af0  bsshader/BSLeafAnimNode.cpp:54
extern const char BSLeafAnimNode_vftable[];
void BSFadeNode_dtor(DispatchObject* self);

void BSLeafAnimNode_dtor(DispatchObject* self)
{
    self->dispatch = BSLeafAnimNode_vftable;
    BSFadeNode_dtor(self);
}

// @f4 0x1427d3b10  bsshader/BSLeafAnimNode.cpp:126
// src: modding community (NiPoint3, NiBound: center and radius)
struct LeafAnimPoint3 {
    float x;
    float y;
    float z;
};

struct LeafAnimBound {
    LeafAnimPoint3 center;
    float radius;
};

// src: reasoned layout from this function: the camera (world position at +0xA0, a radius at +0x194)
struct LeafAnimCamera {
    uint8_t unk000[0xa0];
    LeafAnimPoint3 worldPosition;  // A0
    uint8_t unk0AC[0x194 - 0xac];
    float radius;  // 194
};

// src: modding community (NiUpdateData-style argument: its camera at +0x18, a flag at +0x11C)
struct LeafAnimUpdateData {
    uint8_t unk000[0x18];
    LeafAnimCamera* camera;  // 18
    uint8_t unk020[0x11c - 0x20];
    bool animate;            // 11C
};

extern bool BSFadeNode_bFadeEnabled;  // leaf animation enabled
extern int BSFadeNode_iFadeCounter;   // the value the node takes after an update

// src: RTTI (.?AVBSLeafAnimNode@@, a NiNode); fields from this function
struct LeafAnimNodeView {
    uint8_t unk000[0x1b0];
    int unk1B0;  // 1B0
};

void BSFadeNode_ComputeFadeAmount(LeafAnimNodeView* node, const LeafAnimBound* bound, float* amount);  // how strongly the camera affects the node
void BSFadeNode_DetermineMeshLODLevel(LeafAnimNodeView* node, float amount);                             // applies it
void BSFadeNode_OnVisible_NiCullingProcess(LeafAnimNodeView* node, LeafAnimUpdateData* data);         // the base class's version of this slot

// src: RTTI (slot 57 of BSLeafAnimNode's vtable); the function's name is not known. When leaf animation is on and
// the update asks for it, feeds the camera's position and radius to the node's animation, then runs the base slot.
void BSLeafAnimNode_OnVisible(LeafAnimNodeView* node, LeafAnimUpdateData* data)
{
    if (BSFadeNode_bFadeEnabled && data->animate) {
        LeafAnimCamera* camera = data->camera;
        float amount = 0.0f;
        LeafAnimBound bound;
        bound.center = camera->worldPosition;
        bound.radius = camera->radius;
        BSFadeNode_ComputeFadeAmount(node, &bound, &amount);
        BSFadeNode_DetermineMeshLODLevel(node, amount);
        node->unk1B0 = BSFadeNode_iFadeCounter;
    }
    BSFadeNode_OnVisible_NiCullingProcess(node, data);
}

// @f4 0x1427d3bc0  bsshader/BSLeafAnimNode.cpp:168
extern float BSLeafAnimNode_fWindNoise;
struct Object {
    char pad00[0x1c4];
    float value;  // 1C4
};

// The value at +0x1c4 scaled by the global at 0x1438c4fd0.
float BSLeafAnimNode_GetAdjustedAmplitude(Object* object)
{
    return BSLeafAnimNode_fWindNoise * object->value;
}

// @f4 0x1427d3be0  bsshader/BSLeafAnimNode.cpp:65
namespace ns_CreateNS_BSLeafAnimNode_Create {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* pool, int* state);
void BSLeafAnimNode_ctor(void* object);

void CreateNS_BSLeafAnimNode_Create()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    void* slot = MemoryManager_Instance_cbuffer.Allocate(0x1e0, 0x10, true);
    if (slot != NULL)
        BSLeafAnimNode_ctor(slot);
}
}   // namespace ns_CreateNS_BSLeafAnimNode_Create

// @f4 0x1427d3c30
namespace ns_BSLeafAnimNode_scalar_deleting_dtor {
extern const void* const BSLeafAnimNode_vftable[];
void BSFadeNode_dtor(void* object);
extern unsigned char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI BSLeafAnimNode; REASONED; destroys the object and conditionally releases its storage.
void* DeleteBSLeafAnimNode(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = BSLeafAnimNode_vftable;
    BSFadeNode_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, true);
    }
    return object;
}
}   // namespace ns_BSLeafAnimNode_scalar_deleting_dtor

// @f4 0x1427d3c90  bsshader/BSLeafAnimNode.h:27
namespace ns_BSLeafAnimNode_GetRTTI {
struct NiRTTI;
extern const NiRTTI BSLeafAnimNode_ms_RTTI;

class BSLeafAnimNode {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* BSLeafAnimNode::GetRTTI() const
{
    return &BSLeafAnimNode_ms_RTTI;
}
}   // namespace ns_BSLeafAnimNode_GetRTTI

// @f4 0x1427d3ca0  bsshader/BSLeafAnimNode.h:40
namespace ns_BSLeafAnimNode_IsLeafAnimNode {
class BSLeafAnimNode;

BSLeafAnimNode* BSLeafAnimNode_IsLeafAnimNode(BSLeafAnimNode* self)
{
    return self;
}
}   // namespace ns_BSLeafAnimNode_IsLeafAnimNode

// @f4 0x1427d3cb0  bsshader/BSLeafAnimNode.h:39
class BSLeafAnimNode;

BSLeafAnimNode* BSLeafAnimNode_IsLeafAnimNode_2(BSLeafAnimNode* self)
{
    return self;
}

// @f4 0x142b4ab80  bsshader/BSLeafAnimNode.cpp:18
namespace ns_init_BSLeafAnimNode_ms_RTTI {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSLeafAnimNode_ms_RTTI;
extern TypeInfo NiNode_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSLeafAnimNode type by name.  src: STRING "BSLeafAnimNode"
void init_BSLeafAnimNode_ms_RTTI()
{
    NiRTTI_ctor(&BSLeafAnimNode_ms_RTTI, "BSLeafAnimNode", &NiNode_ms_RTTI);
}
}   // namespace ns_init_BSLeafAnimNode_ms_RTTI
