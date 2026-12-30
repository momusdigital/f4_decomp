// Functions of gamebryo/corelibs/niparticle/NiParticleSystem in the original source (src: PDB 1.10.155).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"
#include <new>
#include <stdint.h>
#include "BSFixedString.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include <xmmintrin.h>
#include <emmintrin.h>
#include "shared/OwnedRef.h"
#include "NiPointer.h"
#include "shared/RefCounted.h"
#include "fields/NiParticleSystem.h"
#include "types/NiCloningProcess.h"
#include "types/NiCamera.h"
#include "types/NiExtraDataContainer.h"
#include "types/NiNode.h"
#include "types/NiCollisionObject.h"
#include "types/BSDynamicTriShape.h"
#include "types/BSFadeNode.h"
#include "types/BSLines.h"
#include "types/BSMultiBoundNode.h"
#include "types/BSSegmentedTriShape.h"
#include "types/BSSubIndexTriShape.h"
#include "types/BSTriShape.h"
#include "NiTransform.h"
#include "types/NiTimeController.h"

// @f4 0x141c56ec0  gamebryo/corelibs/niparticle/NiParticleSystem.cpp:402
namespace ns_NiParticleSystem_CreateClone {
extern char MemoryManager_Instance_cbuffer;      // the memory manager
extern int MemoryManager_Instance_uiinitFence;       // its initialization state (2 = ready)
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context

void MemoryManager_UpdateInitState(void* manager, int* state) throw();

class MemoryManager
{
public:
    void* Allocate(size_t size, uint32_t alignment, bool aligned) throw();
};

struct ScopedMemoryContext
{
    explicit ScopedMemoryContext(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext() throw() { etMemContextS = saved; }

    uint32_t saved;
};


// neutral stand-in: NiParticleSystem (ctor 0x141c57f20)
class NiParticleSystem
{
public:
    NiParticleSystem() throw();

    static void* operator new(size_t size) throw()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return ((MemoryManager*)&MemoryManager_Instance_cbuffer)->Allocate(size, 0x10, true);
    }

    void NiParticleSystem_CopyMembers(NiParticleSystem* clone, NiCloningProcess& cloning) throw();   // CopyMembers
    NiParticleSystem* NiParticleSystem_CreateClone(NiCloningProcess& cloning);                      // CreateClone

    char data[0x1a0];
};

NiParticleSystem* NiParticleSystem::NiParticleSystem_CreateClone(NiCloningProcess& kCloning)
{
    ScopedMemoryContext context(0x3e);
    NiParticleSystem* clone = new NiParticleSystem;
    NiParticleSystem_CopyMembers(clone, kCloning);
    return clone;
}
}   // namespace ns_NiParticleSystem_CreateClone

// @f4 0x141c571a0  gamebryo/corelibs/niparticle/NiParticleSystem.cpp:472
namespace ns_NiParticleSystem_LoadBinary {

struct NiBinaryStream {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Seek();
    virtual void GetPosition();
    virtual void GetBufferInfo();
    virtual size_t Read(void* data, uint32_t size);

    size_t m_uiAbsoluteCurrentPos;
};

struct NiStream {
    char unknown[0x398];
    NiBinaryStream* m_pkIstr;
};

struct NiParticleSystem {
    char unknown0[0x70];
    NiTransform transform;
    char unknown1[0xee];
    bool resetTransform;

    void LoadBinary(NiStream& stream);
};

void NiParticles_LoadBinary(NiParticleSystem* system, NiStream* stream);
void NiTransform_MakeIdentity(NiTransform* transform);
void NiStream_ReadMultipleLinkIDs(NiStream* stream);

void NiParticleSystem::LoadBinary(NiStream& kStream)
{
    NiParticles_LoadBinary(this, &kStream);
    uint8_t bWorldSpace;
    NiBinaryStream* input = kStream.m_pkIstr;
    input->m_uiAbsoluteCurrentPos += input->Read(&bWorldSpace, sizeof(bWorldSpace));
    resetTransform = bWorldSpace != 0;
    if (resetTransform) {
        NiTransform_MakeIdentity(&transform);
    }
    NiStream_ReadMultipleLinkIDs(&kStream);
}
}   // namespace ns_NiParticleSystem_LoadBinary

// @f4 0x141c57430  gamebryo/corelibs/niparticle/NiParticleSystem.cpp:501
class BinaryStream;
class ParticleModifier {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual bool RegisterStreamables(BinaryStream* stream);
};

struct ParticleModifierEntry {
    ParticleModifierEntry* next;
    ParticleModifierEntry* prev;
    ParticleModifier* modifier;
};

struct ModifierList {
    ParticleModifierEntry* head;
    ParticleModifierEntry* GetHeadPos() const { return head; }
    ParticleModifier* const& GetNext(ParticleModifierEntry*& pos) const
    {
        ParticleModifier* const& element = pos->modifier;
        pos = pos->next;
        return element;
    }
};

struct ParticleSystem {
    char base[0x170];
    ModifierList modifiers;
};

extern bool NiParticles_RegisterStreamables(ParticleSystem*, BinaryStream*);
bool NiParticleSystem_RegisterStreamables(ParticleSystem* system, BinaryStream* stream)
{
    if (!NiParticles_RegisterStreamables(system, stream))
        return false;

    ParticleModifierEntry* pos = system->modifiers.GetHeadPos();
    while (pos)
    {
        ParticleModifier* modifier = system->modifiers.GetNext(pos);
        modifier->RegisterStreamables(stream);
    }
    return true;
}

// @f4 0x141c57490  gamebryo/corelibs/niparticle/NiParticleSystem.cpp:518
struct Stream;
struct Serializer;

// Updates the writer before it is serialized.  src: reasoned name
extern "C" void NiParticles_SaveBinary(void* self);

// The stream's virtual table: the writer entry at 0x30.  src: reasoned name
struct StreamVTable {
    void* pad000[0x30 / 8];
    uint64_t (*write)(Stream* stream, const void* data, uint32_t size);  // 0x30
};

// The stream the object state is written to.  src: reasoned name
struct Stream {
    StreamVTable* vtable;  // 0x00
    uint64_t count;        // 0x08
};

// The serializer's virtual table: the child visitor at 0x58.  src: reasoned name
struct SerializerVTable {
    void* pad000[0x58 / 8];
    void (*visit)(Serializer* self, void* child);  // 0x58
};

// What the writer is attached to: its vtable, the state flag at 0x19e, the value at 0x180,
// the child list at 0x170 and the stream at 0x3a0.  src: reasoned name
struct Writer {
    void* vtable;      // 0x00
    uint8_t pad008[0x168];
    void* children;    // 0x170
    uint32_t pad178;   // 0x178
    uint32_t pad17c;   // 0x17c
    uint32_t value;    // 0x180
    uint8_t pad184[0x1a];
    uint8_t flag;      // 0x19e
};

// The owner of the stream: the vtable plus the stream at 0x3a0.  src: reasoned name
struct Serializer {
    SerializerVTable* vtable;  // 0x00
    uint8_t pad008[0x398];
    Stream* stream;            // 0x3a0
};

// A child list node: the next node at +0 and the child pointer at +0x10.  src: reasoned name
struct ChildNode {
    ChildNode* next;  // 0x00
    uint8_t pad008[8];
    void* child;      // 0x10
};

// Writes the writer's flag and value, then asks the serializer to visit every child.
// src: reasoned name
void NiParticleSystem_SaveBinary(Writer* self, Serializer* serializer)
{
    NiParticles_SaveBinary(self);

    uint8_t flag = self->flag;
    Stream* stream = serializer->stream;
    stream->count += stream->vtable->write(stream, &flag, 1);

    uint32_t value = self->value;
    stream = serializer->stream;
    stream->count += stream->vtable->write(stream, &value, 4);

    ChildNode* node = (ChildNode*)self->children;
    while (node != NULL) {
        void*& child = node->child;
        node = node->next;
        serializer->vtable->visit(serializer, child);
    }
}

// @f4 0x141c57540  gamebryo/corelibs/niparticle/NiParticleSystem.cpp:534
namespace ns_NiParticleSystem_IsEqual {
// src: modding community (Gamebryo NiPSysModifier: a NiObject, IsEqual is vtable slot 31; its name at +0x10)
class NiPSysModifier {
public:
    virtual void Slot00();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void Slot03();
    virtual void Slot04();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual void IsGeometry();
    virtual void IsTriStrips();
    virtual void IsTriShape();
    virtual void IsDynamicTriShape();
    virtual void IsSegmentedTriShape();
    virtual void IsSubIndexTriShape();
    virtual void IsNiGeometry();
    virtual void IsNiTriBasedGeom();
    virtual void IsNiTriShape();
    virtual void IsParticlesGeom();
    virtual void IsParticleSystem();
    virtual void IsLinesGeom();
    virtual void IsLight();
    virtual void IsBhkNiCollisionObject();
    virtual void IsBhkBlendCollisionObject();
    virtual void IsBhkRigidBody();
    virtual void IsBhkLimitedHingeConstraint();
    virtual void IsbhkNPCollisionObject();
    virtual void CreateClone();
    virtual void LoadBinary();
    virtual void LinkObject();
    virtual void RegisterStreamables();
    virtual void SaveBinary();
    virtual bool IsEqual(NiPSysModifier* other);  // slot 31

    void* unk08;
    const char* name;  // 10 (a pooled string: equal names share one pointer)
};

// src: modding community (Gamebryo NiTPointerList node: next, previous, element)
struct PSysModifierNode {
    PSysModifierNode* next;      // 00
    PSysModifierNode* previous;  // 08
    NiPSysModifier* element;     // 10
};

// src: modding community (Gamebryo NiTPointerList::GetNext: the element at the position, then step to the next node)
inline NiPSysModifier* const& GetNext(PSysModifierNode*& position)
{
    NiPSysModifier* const& element = position->element;
    position = position->next;
    return element;
}

// src: RTTI (.?AVNiParticleSystem@@); fields from this function, names from the modding community (Gamebryo)
struct ParticleSystemView {
    void* vtable;
    void* unk008;
    void* unk010;
    void* unk018;
    void* unk020;
    void* unk028;
    void* unk030;
    void* unk038;
    void* unk040;
    void* unk048;
    void* unk050;
    void* unk058;
    void* unk060;
    void* unk068;
    void* unk070;
    void* unk078;
    void* unk080;
    void* unk088;
    void* unk090;
    void* unk098;
    void* unk0A0;
    void* unk0A8;
    void* unk0B0;
    void* unk0B8;
    void* unk0C0;
    void* unk0C8;
    void* unk0D0;
    void* unk0D8;
    void* unk0E0;
    void* unk0E8;
    void* unk0F0;
    void* unk0F8;
    void* unk100;
    void* unk108;
    void* unk110;
    void* unk118;
    void* unk120;
    void* unk128;
    void* unk130;
    void* unk138;
    void* unk140;
    void* unk148;
    void* unk150;
    void* unk158;
    void* unk160;
    void* unk168;
    PSysModifierNode* modifiers;  // 170
    void* unk178;
    void* unk180;
    void* unk188;
    void* unk190;
    uint8_t unk198[5];
    bool worldSpace;              // 19D
    bool unk19E;                  // 19E
};

bool NiParticles_IsEqual(ParticleSystemView* system, ParticleSystemView* other);  // the base class's IsEqual

// src: modding community (Gamebryo NiParticleSystem::GetModifierByName, inlined)
inline NiPSysModifier* GetModifierByName(ParticleSystemView* system, const char* const& name)
{
    PSysModifierNode* position = system->modifiers;
    while (position) {
        NiPSysModifier* modifier = GetNext(position);
        if (modifier && modifier->name == name) {
            return modifier;
        }
    }
    return 0;
}

// src: modding community (NiObject::IsEqual, slot 31, overridden by NiParticleSystem) and RTTI. Equal when the base
// part, two flags and every modifier (against the other's modifier of the same name) are equal.
bool IsEqual(ParticleSystemView* system, ParticleSystemView* pkObject)
{
    if (!NiParticles_IsEqual(system, pkObject) || system->unk19E != pkObject->unk19E || system->worldSpace != pkObject->worldSpace) {
        return false;
    }
    PSysModifierNode* position = system->modifiers;
    while (position) {
        NiPSysModifier* modifier = GetNext(position);
        if (!modifier->IsEqual(GetModifierByName(pkObject, modifier->name))) {
            return false;
        }
    }
    return true;
}
}   // namespace ns_NiParticleSystem_IsEqual

// @f4 0x141c577b0  gamebryo/corelibs/niparticle/NiParticleSystem.cpp:85
extern uint8_t NiParticleSystem_vftable[];
void NiParticles_ctor_NiParticlesData();

uint64_t * NiParticleSystem_ctor_NiPSysData(uint64_t *self,uint64_t pkData,uint8_t bWorldSpace)

{
  NiParticles_ctor_NiParticlesData();
  *self = (uint64_t)NiParticleSystem_vftable;
  *(uint32_t *)(self + 0x30) = 0;
  self[0x2e] = 0;
  self[0x2f] = 0;
  *(uint16_t *)((int64_t)self + 0x19c) = 0;
  *(uint32_t *)(self + 0x31) = 0x3f800000;
  *(uint32_t *)&((fields::NiParticleSystem *)self)->fLODLastEmitScale = 0x3f800000;
  *(uint32_t *)(self + 0x32) = 0x3f800000;
  *(uint32_t *)&((fields::NiParticleSystem *)self)->fEmitScale = 0x3f800000;
  *(uint32_t *)(self + 0x33) = 0xff7fffff;
  *(uint8_t *)&((fields::NiParticleSystem *)self)->m_bWorldSpace = bWorldSpace;
  return self;
}

// @f4 0x141c57840  gamebryo/corelibs/niparticle/NiParticleSystem.cpp:89
namespace ns_NiParticleSystem_UpdateSystem {
struct NiParticleSystem;

struct NiParticleSystem
{
    virtual void vf0();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void vf3();
    virtual void vf4();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual void IsGeometry();
    virtual void IsTriStrips();
    virtual void IsTriShape();
    virtual void IsDynamicTriShape();
    virtual void IsSegmentedTriShape();
    virtual void IsSubIndexTriShape();
    virtual void IsNiGeometry();
    virtual void IsNiTriBasedGeom();
    virtual void IsNiTriShape();
    virtual void IsParticlesGeom();
    virtual void IsParticleSystem();
    virtual void IsLinesGeom();
    virtual void IsLight();
    virtual void IsBhkNiCollisionObject();
    virtual void IsBhkBlendCollisionObject();
    virtual void IsBhkRigidBody();
    virtual void IsBhkLimitedHingeConstraint();
    virtual void IsbhkNPCollisionObject();
    virtual void CreateClone();
    virtual void LoadBinary();
    virtual void LinkObject();
    virtual void RegisterStreamables();
    virtual void SaveBinary();
    virtual void IsEqual();
    virtual void ProcessClone();
    virtual void PostLinkObject();
    virtual void StreamCanSkip();
    virtual void GetStreamableRTTI();
    virtual void GetBlockAllocationSize();
    virtual void GetGroup();
    virtual void SetGroup();
    virtual void IsNiControllerManager();
    virtual void UpdateControllers();
    virtual void PerformOp();
    virtual void AttachProperty();
    virtual void SetMaterialNeedsUpdate();
    virtual void SetDefaultMaterialNeedsUpdateFlag();
    virtual void SetAppCulled();
    virtual void GetObjectByName();
    virtual void SetSelectiveUpdateFlags();
    virtual void UpdateDownwardPass();
    virtual void UpdateSelectedDownwardPass();
    virtual void UpdateRigidDownwardPass();
    virtual void UpdateWorldBound();
    virtual void UpdateWorldData();
    virtual void UpdateTransformAndBounds();
    virtual void UpdateTransforms();
    virtual void PreAttachUpdate();
    virtual void PostAttachUpdate();
    virtual void OnVisible();
    virtual void UpdatePropertyControllers();
    virtual void GetSegmentData();
    virtual void SetSegmentData();
    virtual void GetCustomIndexBuffer();
    virtual void IsBSCombinedTriShape();
    virtual void IsBSMergeInstancedTriShape();
    virtual void IsMultiIndexTriShape();
    virtual void GetRenderableTris();
    virtual void UpdateSystem();
    virtual void Do_UpdateSystem();
};


void NiParticleSystem_UpdateSystem(NiParticleSystem* apArg1)
{
    apArg1->Do_UpdateSystem();
}
}   // namespace ns_NiParticleSystem_UpdateSystem

// @f4 0x141c57bc0  gamebryo/corelibs/niparticle/NiParticleSystem.cpp:244
namespace ns_NiParticleSystem_InitializeNewParticle {
class NiPoint3;
class NiParticlesData
{
public:
    virtual void unknown000();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void unknown018();
    virtual void unknown020();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual void IsGeometry();
    virtual void IsTriStrips();
    virtual void IsTriShape();
    virtual void IsDynamicTriShape();
    virtual void IsSegmentedTriShape();
    virtual void IsSubIndexTriShape();
    virtual void IsNiGeometry();
    virtual void IsNiTriBasedGeom();
    virtual void IsNiTriShape();
    virtual void IsParticlesGeom();
    virtual void IsParticleSystem();
    virtual void IsLinesGeom();
    virtual void IsLight();
    virtual void IsBhkNiCollisionObject();
    virtual void IsBhkBlendCollisionObject();
    virtual void IsBhkRigidBody();
    virtual void IsBhkLimitedHingeConstraint();
    virtual void IsbhkNPCollisionObject();
    virtual void CreateClone();
    virtual void LoadBinary();
    virtual void LinkObject();
    virtual void RegisterStreamables();
    virtual void SaveBinary();
    virtual void IsEqual();
    virtual void ProcessClone();
    virtual void PostLinkObject();
    virtual void StreamCanSkip();
    virtual void GetStreamableRTTI();
    virtual void GetBlockAllocationSize();
    virtual void GetGroup();
    virtual void SetGroup();
    virtual void IsNiControllerManager();
    virtual void SetActiveVertexCount();
    virtual void GetActiveVertexCount(NiParticlesData* node, uint16_t kind, void* context);
};

struct ListNode
{
    ListNode* next;
    uint8_t DeleteThis[0x8];
    NiParticlesData* node;
};

struct NiParticleSystem
{
    uint8_t unknown000[0x160];
    NiParticlesData* m_spModelData;
    uint8_t unknown168[0x8];
    ListNode* m_kModifierList_m_pkHead;
    void InitializeNewParticle(uint16_t kind, NiPoint3* context);
};

void NiParticleSystem::InitializeNewParticle(uint16_t usNewParticle, NiPoint3* apVerts)
{
    NiParticlesData* m_spModelData = this->m_spModelData;
    ListNode* current = m_kModifierList_m_pkHead;
    while (current)
    {
        NiParticlesData** slot = &current->node;
        ListNode* next = current->next;
        (*slot)->GetActiveVertexCount(m_spModelData, usNewParticle, apVerts);
        current = next;
    }
}
}   // namespace ns_NiParticleSystem_InitializeNewParticle

// @f4 0x141c57c30  gamebryo/corelibs/niparticle/NiParticleSystem.cpp:259
uint64_t NiParticleSystem_UpdateSystemTransform(uint64_t, uint64_t);
uint64_t BSGeometry_UpdateDownwardPass(uint64_t, uint64_t, uint32_t);

uint64_t NiParticleSystem_UpdateDownwardPass(uint64_t self, uint64_t UpdateData, uint32_t uFlags)
{
    const uint32_t value181 = *reinterpret_cast<const uint32_t*>(UpdateData + 0x10);
    if (!((static_cast<uint8_t>((value181 >> 1)) & 1) == 0)) {
        *reinterpret_cast<uint32_t*>(UpdateData + 0x10) = (value181 | (1u << 16));
    } else {
        NiParticleSystem_UpdateSystemTransform(self, UpdateData);
        BSGeometry_UpdateDownwardPass(self, UpdateData, uFlags);
    }
    const uint64_t value661 = *reinterpret_cast<const uint64_t*>(self + 0x138);
    if (!(value661 == 0)) {
        const uint64_t value881 = *reinterpret_cast<const uint64_t*>(value661 + 0x30);
        if (!((value881 & 0x4000000000000000ULL) <= 0)) {
            *reinterpret_cast<uint32_t*>(UpdateData + 0x10) = (*reinterpret_cast<const uint32_t*>(UpdateData + 0x10) | 0x200000);
        }
    }
    return value661;
}

// @f4 0x141c57cb0  gamebryo/corelibs/niparticle/NiParticleSystem.cpp:279
namespace ns_NiParticleSystem_UpdateSelectedDownwardPass {
// The particle system's selective downward update. When the update data's bit 1 is set, only its bit 16 is set;
// otherwise the system's transform is updated first when the object's flag bit 2 asks for it, then the geometry's
// own pass runs. Either way, a shader property with the effect-lighting flag sets the update data's bit 21.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.


// src: PDB 1.10.155 (type, member and method names)
class NiUpdateData
{
public:
    bool GetFlag(uint32_t bit) const
    {
        return ((Flags >> bit) & 1) != 0;
    }

    void SetFlag(uint32_t bit, bool value)
    {
        if (value) {
            Flags |= 1u << bit;
        } else {
            Flags &= ~(1u << bit);
        }
    }

    float fTime;            // 00
    uint8_t unknown004[0x4];
    NiCamera* pCamera;      // 08
    uint32_t Flags;         // 10
    uint32_t RenderObjects; // 14
    uint32_t FadeNodeDepth; // 18
};

// src: CommonLibF4 NiFlags.h
template <class Integral, class Owner>
class NiTFlags
{
public:
    bool TestBit(uint32_t bit) const
    {
        return ((flags >> bit) & 1) != 0;
    }

    Integral flags;  // 00
};

// src: RTTI (NiProperty)
class NiProperty
{
public:
    virtual ~NiProperty();
};

// src: RTTI (BSShaderProperty); the member and the flag's name from the PDB 1.10.155
class BSShaderProperty : public NiProperty
{
public:
    enum EShaderPropertyFlag
    {
        BSSP_FLAG_EFFECT_LIGHTING = 0x3E
    };

    uint8_t unknown008[0x28];
    uint64_t ulFlags;  // 30
};

// src: CommonLibF4 NiSmartPointer.h (NiPointer: one pointer)
template <class T>
class NiPointer
{
public:
    T* get() const
    {
        return _ptr;
    }

    T* _ptr;
};

// src: RTTI (NiAVObject), flags after CommonLibF4 NiAVObject.h
class NiAVObject
{
public:
    virtual ~NiAVObject();

    uint8_t unknown008[0x100];
    NiTFlags<uint64_t, NiAVObject> flags;  // 108
};

// src: RTTI (BSGeometry); the shader property in the second property slot (PDB 1.10.155: spProperties)
class BSGeometry : public NiAVObject
{
public:
    void UpdateSelectedDownwardPass(NiUpdateData& updateData, uint32_t updateFlags);  // BSGeometry::UpdateSelectedDownwardPass (src: PDB 1.10.155)

    uint8_t unknown110[0x20];
    NiPointer<NiProperty> spProperties[2];  // 130
};

// src: RTTI (NiParticles)
class NiParticles : public BSGeometry
{
};

// src: RTTI (NiParticleSystem)
class NiParticleSystem : public NiParticles
{
public:
    void NiParticleSystem_UpdateSystemTransform(NiUpdateData& updateData);  // NiParticleSystem::UpdateSystemTransform (src: PDB 1.10.155)

    void UpdateSelectedDownwardPass(NiUpdateData& updateData, uint32_t updateFlags);
};

// src: PDB 1.10.155 (function name; slot 49 of NiParticleSystem's vtable in the shared symbol map)
void NiParticleSystem::UpdateSelectedDownwardPass(NiUpdateData& UpdateData, uint32_t uFlags)
{
    if (UpdateData.GetFlag(1)) {
        UpdateData.SetFlag(16, true);
    } else {
        if (flags.TestBit(2)) {
            NiParticleSystem_UpdateSystemTransform(UpdateData);
        }
        BSGeometry::UpdateSelectedDownwardPass(UpdateData, uFlags);
    }
    BSShaderProperty* shaderProperty = static_cast<BSShaderProperty*>(spProperties[1].get());
    if (shaderProperty && (shaderProperty->ulFlags & (1ull << BSShaderProperty::BSSP_FLAG_EFFECT_LIGHTING)) > 0) {
        UpdateData.Flags |= 0x200000;
    }
}
}   // namespace ns_NiParticleSystem_UpdateSelectedDownwardPass

// @f4 0x141c57d40  gamebryo/corelibs/niparticle/NiParticleSystem.cpp:303
namespace ns_NiParticleSystem_UpdateRigidDownwardPass {

class NiUpdateData {
public:
    bool TestFlag(unsigned int uiBit) const { return ((Flags >> uiBit) & 1) != 0; }

    float fTime;
    NiCamera* pCamera;
    unsigned int Flags;
    unsigned int RenderObjects;
    unsigned int FadeNodeDepth;
};

class NiAVObject {
public:
    virtual ~NiAVObject();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();
    virtual void VirtualSlot30();
    virtual void VirtualSlot31();
    virtual void VirtualSlot32();
    virtual void VirtualSlot33();
    virtual void VirtualSlot34();
    virtual void VirtualSlot35();
    virtual void VirtualSlot36();
    virtual void VirtualSlot37();
    virtual void VirtualSlot38();
    virtual void VirtualSlot39();
    virtual void VirtualSlot40();
    virtual void VirtualSlot41();
    virtual void VirtualSlot42();
    virtual void VirtualSlot43();
    virtual void VirtualSlot44();

    bool TestFlag(unsigned int uiBit) const { return ((m_uFlags >> uiBit) & 1) != 0; }

    void* pUnknown08;
    void* pUnknown10;
    NiTimeController* pUnknown18;
    NiExtraDataContainer* pUnknown20;
    NiNode* m_pkParent;
    float m_kLocal[16];
    float m_kWorld[16];
    float m_kWorldBound[4];
    float m_kPreviousWorld[16];
    NiCollisionObject* m_spCollisionObject;
    unsigned __int64 m_uFlags;
    unsigned __int64 uiUserData;
    float fFadeAmount;
    unsigned char eMultType;
    unsigned char cMeshLODFadingLevel;
    unsigned char ucCurrentMeshLODLevel;
    unsigned char ucPreviousMeshLODLevel;
};

class BSShaderProperty {
public:
    void* pUnknown00;
    void* pUnknown08;
    void* pUnknown10;
    NiTimeController* pUnknown18;
    NiExtraDataContainer* pUnknown20;
    void* pUnknown28;
    unsigned __int64 uiShaderFlags;
};

class BSGeometry : public NiAVObject {
public:
    virtual void UpdateRigidDownwardPass(NiUpdateData& UpdateData, unsigned int uFlags);

    float kModelBound[4];
    void* pUnknown130;
    BSShaderProperty* spShaderProperty;
};

class NiParticles : public BSGeometry {
};

class NiParticleSystem : public NiParticles {
public:
    virtual void UpdateRigidDownwardPass(NiUpdateData& UpdateData, unsigned int uFlags);

protected:
    void UpdateSystemTransform(NiUpdateData& UpdateData);
};

// src: PC_PDB_2019 0x141c57d40
void NiParticleSystem::UpdateRigidDownwardPass(NiUpdateData& UpdateData, unsigned int uFlags)
{
    if (UpdateData.TestFlag(1)) {
        UpdateData.Flags |= 0x10000;
        return;
    }

    if (TestFlag(2))
        UpdateSystemTransform(UpdateData);

    BSGeometry::UpdateRigidDownwardPass(UpdateData, uFlags);

    BSShaderProperty* pProperty = spShaderProperty;
    if (pProperty && (pProperty->uiShaderFlags & 0x4000000000000000ULL) > 0)
        UpdateData.Flags |= 0x200000;
}
}   // namespace ns_NiParticleSystem_UpdateRigidDownwardPass

// @f4 0x141c57de0  gamebryo/corelibs/niparticle/NiParticleSystem.cpp:356
namespace ns_NiParticleSystem_SetSelectiveUpdateFlags {
// Gamebryo scene graph object; only the flag word this function touches.
class NiParticleSystem
{
public:
    enum
    {
        SELECTIVE_UPDATE = 0x2,
        SELECTIVE_UPDATE_TRANSFORMS = 0x4,
        SELECTIVE_UPDATE_PROPERTY_CONTROLLER = 0x8,
        SELECTIVE_UPDATE_RIGID = 0x10
    };

    virtual void SetSelectiveUpdateFlags(bool& bSelectiveUpdate, bool bSelectiveUpdateTransforms, bool& bRigid);

    void SetBit(bool bVal, unsigned long long uMask)
    {
        if (bVal)
            m_uFlags |= uMask;
        else
            m_uFlags &= ~uMask;
    }

    char m_pad[0x100];
    unsigned long long m_uFlags;  // +0x108
};

// src: Gamebryo NiAVObject virtual SetSelectiveUpdateFlags (NiParticleSystem override, RTTI slot 47).
// Particle systems always update selectively and are never rigid.
void NiParticleSystem::SetSelectiveUpdateFlags(bool& bSelectiveUpdate, bool bSelectiveUpdateTransforms, bool& bRigid)
{
    bSelectiveUpdate = true;
    bRigid = false;
    SetBit(bSelectiveUpdate, SELECTIVE_UPDATE);
    m_uFlags |= SELECTIVE_UPDATE_TRANSFORMS | SELECTIVE_UPDATE_PROPERTY_CONTROLLER;
    SetBit(bRigid, SELECTIVE_UPDATE_RIGID);
}
}   // namespace ns_NiParticleSystem_SetSelectiveUpdateFlags

// @f4 0x141c57e40  gamebryo/corelibs/niparticle/NiParticleSystem.cpp:347
class NiParticleSystem;

void NiParticleSystem_UpdateWorldData(NiParticleSystem*)
{
}

// @f4 0x141c57e50  gamebryo/corelibs/niparticle/NiParticleSystem.cpp:444
namespace ns_NiParticleSystem_ProcessClone {
class NiCloningProcess;

class NiObject
{
public:
    virtual void Slot0();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void Slot3();
    virtual void Slot4();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual void IsGeometry();
    virtual void IsTriStrips();
    virtual void IsTriShape();
    virtual void IsDynamicTriShape();
    virtual void IsSegmentedTriShape();
    virtual void IsSubIndexTriShape();
    virtual void IsNiGeometry();
    virtual void IsNiTriBasedGeom();
    virtual void IsNiTriShape();
    virtual void IsParticlesGeom();
    virtual void IsParticleSystem();
    virtual void IsLinesGeom();
    virtual void IsLight();
    virtual void IsBhkNiCollisionObject();
    virtual void IsBhkBlendCollisionObject();
    virtual void IsBhkRigidBody();
    virtual void IsBhkLimitedHingeConstraint();
    virtual void IsbhkNPCollisionObject();
    virtual void CreateClone();
    virtual void LoadBinary();
    virtual void LinkObject();
    virtual void RegisterStreamables();
    virtual void SaveBinary();
    virtual void IsEqual();
    virtual void ProcessClone(NiCloningProcess& kCloning);
};

class NiPSysModifier : public NiObject
{
};

class BSGeometry : public NiObject
{
public:
    virtual void ProcessClone(NiCloningProcess& kCloning);
    char pad08[0x160 - 0x8];
    NiObject* pModelData;               // 0x160
    char pad168[0x8];
};

struct CloneEntry
{
    void* key;                          // 0x00
    NiObject* value;                    // 0x08
    CloneEntry* next;         // 0x10
};

class NiCloningProcess
{
public:
    char pad00[0xc];
    uint32_t capacity;                  // 0x0C
    char pad10[0x8];
    CloneEntry* sentinel;     // 0x18
    char pad20[0x8];
    CloneEntry* entries;      // 0x28
};

void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);

static inline CloneEntry* Find(NiCloningProcess* map, CloneEntry* entries, uint32_t hash, void* key)
{
    CloneEntry* result = 0;
    if (entries)
    {
        CloneEntry* entry = &entries[hash & (map->capacity - 1)];
        if (entry && entry->next)
        {
            do
            {
                if (entry->key == key)
                {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != map->sentinel);
        }
    }
    return result;
}

static inline bool GetAt(NiCloningProcess* map, void* key, NiObject*& value)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, key, 0);
    CloneEntry* entry = Find(map, map->entries, hash, key);
    if (!entry)
        return false;
    value = entry->value;
    return true;
}


typedef void* NiTListIterator;

template <class T>
class NiTListItem
{
public:
    NiTListItem* m_pkNext;              // 0x00
    NiTListItem* m_pkPrev;              // 0x08
    T m_element;                        // 0x10
};

template <class T>
class NiTPointerList
{
public:
    NiTListIterator GetHeadPos() const { return m_pkHead; }
    T& GetNext(NiTListIterator& kPos) const
    {
        T& element = ((NiTListItem<T>*)kPos)->m_element;
        kPos = ((NiTListItem<T>*)kPos)->m_pkNext;
        return element;
    }

    NiTListItem<T>* m_pkHead;           // 0x00
    NiTListItem<T>* m_pkTail;           // 0x08
    uint32_t m_uiCount;                 // 0x10
};

class NiParticleSystem : public BSGeometry
{
public:
    virtual void ProcessClone(NiCloningProcess& kCloning);

    NiTPointerList<NiPointer<NiPSysModifier> > m_kModifierList;   // 0x170
};

// src: PC_PDB_2019 0x141c57e50
void NiParticleSystem::ProcessClone(NiCloningProcess& kCloning)
{
    BSGeometry::ProcessClone(kCloning);
    NiObject* pkClone = 0;
    GetAt(&kCloning, this, pkClone);
    NiTListIterator kIter = m_kModifierList.GetHeadPos();
    while (kIter)
    {
        NiPSysModifier* pkModifier = m_kModifierList.GetNext(kIter);
        pkModifier->ProcessClone(kCloning);
    }
    pModelData->ProcessClone(kCloning);
}
}   // namespace ns_NiParticleSystem_ProcessClone

// @f4 0x141c57f20  gamebryo/corelibs/niparticle/NiParticleSystem.cpp:54
extern uint8_t NiParticleSystem_vftable[];
void NiParticles_ctor();

uint64_t * NiParticleSystem_ctor(uint64_t *self)

{
  NiParticles_ctor();
  *self = (uint64_t)NiParticleSystem_vftable;
  *(uint32_t *)(self + 0x30) = 0;
  self[0x2e] = 0;
  self[0x2f] = 0;
  *(uint16_t *)((int64_t)self + 0x19c) = 0;
  *(uint32_t *)(self + 0x31) = 0x3f800000;
  *(uint32_t *)&((fields::NiParticleSystem *)self)->fLODLastEmitScale = 0x3f800000;
  *(uint32_t *)(self + 0x32) = 0x3f800000;
  *(uint32_t *)&((fields::NiParticleSystem *)self)->fEmitScale = 0x3f800000;
  *(uint32_t *)(self + 0x33) = 0xff7fffff;
  *(uint8_t *)&((fields::NiParticleSystem *)self)->m_bWorldSpace = 1;
  return self;
}

// @f4 0x141c580a0  gamebryo/corelibs/niparticle/NiParticleSystem.cpp:177
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
namespace ns_NiParticleSystem_PerformSystemReset {
// src: fnv_decomp niparticlesystem.cpp:209 + PC_PDB_2019 0x141c580a0
// src: Gamebryo 2.6 CoreLibs/NiMain/NiBound.inl:46, CoreLibs/NiMain/NiRTTI.h:90-102
// src: CommonLibF4 (names) RE/NetImmerse/NiObject.h, RE/NetImmerse/NiTimeController.h
#define NIPOINT3COPY_SPECIAL_MEMBERS

class bhkBlendCollisionObject;
class bhkLimitedHingeConstraint;
class bhkNiCollisionObject;
class bhkNPCollisionObject;
class bhkRigidBody;
class BSGeometry;
class NiBlendInterpolator;
class NiCloningProcess;
class NiControllerManager;
class NiFixedString;
class NiGeometry;
class NiInterpolator;
class NiLight;
class NiNode;
class NiObjectGroup;
class NiObjectNET;
class NiParticles;
class NiParticleSystem;
class NiStream;
class NiSwitchNode;
class NiTriBasedGeom;
class NiTriShape;
class NiTriStrips;
class NiUpdateData;

class NiRTTI
{
public:
    const char* m_pcName;
    const NiRTTI* m_pkBaseRTTI;
};

template<class T>
class NiPointer
{
public:
    T* m_pObject;
    operator T*() const { return m_pObject; }
};

class NiObject : public NiRefObject
{
public:
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
    virtual NiSwitchNode* IsSwitchNode();
    virtual BSFadeNode* IsFadeNode();
    virtual BSMultiBoundNode* IsMultiBoundNode();
    virtual BSGeometry* IsGeometry();
    virtual NiTriStrips* IsTriStrips();
    virtual BSTriShape* IsTriShape();
    virtual BSDynamicTriShape* IsDynamicTriShape();
    virtual BSSegmentedTriShape* IsSegmentedTriShape();
    virtual BSSubIndexTriShape* IsSubIndexTriShape();
    virtual NiGeometry* IsNiGeometry();
    virtual NiTriBasedGeom* IsNiTriBasedGeom();
    virtual NiTriShape* IsNiTriShape();
    virtual NiParticles* IsParticlesGeom();
    virtual NiParticleSystem* IsParticleSystem();
    virtual BSLines* IsLinesGeom();
    virtual NiLight* IsLight();
    virtual bhkNiCollisionObject* IsBhkNiCollisionObject();
    virtual bhkBlendCollisionObject* IsBhkBlendCollisionObject();
    virtual bhkRigidBody* IsBhkRigidBody() const;
    virtual bhkLimitedHingeConstraint* IsBhkLimitedHingeConstraint();
    virtual bhkNPCollisionObject* IsbhkNPCollisionObject();
    virtual NiObject* CreateClone(NiCloningProcess& kCloning);
    virtual void LoadBinary(NiStream& kStream);
    virtual void LinkObject(NiStream& kStream);
    virtual bool RegisterStreamables(NiStream& kStream);
    virtual void SaveBinary(NiStream& kStream);
    virtual bool IsEqual(NiObject* pkObject);
    virtual void ProcessClone(NiCloningProcess& kCloning);
    virtual void PostLinkObject(NiStream& kStream);
    virtual bool StreamCanSkip();
    virtual const NiRTTI* GetStreamableRTTI() const;
    virtual unsigned int GetBlockAllocationSize() const;
    virtual NiObjectGroup* GetGroup() const;
    virtual void SetGroup(NiObjectGroup* pkGroup);
    virtual NiControllerManager* IsNiControllerManager();

    bool IsKindOf(const NiRTTI* pkRTTI) const
    {
        for (const NiRTTI* pkTmp = GetRTTI(); pkTmp; pkTmp = pkTmp->m_pkBaseRTTI)
        {
            if (pkTmp == pkRTTI)
                return true;
        }
        return false;
    }

    NiObject* DynamicCast(const NiRTTI* pkRTTI) const
    {
        return IsKindOf(pkRTTI) ? (NiObject*)this : 0;
    }

    static NiObject* DynamicCast(const NiRTTI* pkRTTI, const NiObject* pkObject)
    {
        if (!pkObject)
            return 0;
        return pkObject->DynamicCast(pkRTTI);
    }
};

class NiBound
{
public:
    NiPoint3 m_kCenter;
    float m_fRadius;

    inline void SetCenterAndRadius(const NiPoint3& kCenter, float fRadius)
    {
        m_kCenter = kCenter;
        m_fRadius = fRadius;
    }
};

class NiParticlesData : public NiObject
{
public:
    virtual void SetActiveVertexCount(unsigned short usActive);
    virtual unsigned short GetActiveVertexCount();
    virtual void RemoveParticle(unsigned short usParticle);
    virtual void CalculateNormals();

    unsigned char m_pad10[0x80];
};

class NiPSysData : public NiParticlesData
{
public:
    virtual unsigned short AddParticle();
    virtual void ResolveAddedParticles();

    unsigned char m_pad90[0x10];
    unsigned short m_usNumAddedParticles;
    unsigned short m_usAddedParticlesBase;
};

class NiPSysModifier : public NiObject
{
public:
    virtual bool Update(float fTime, NiPSysData* pkData, NiPoint3* pkPos, NiPoint3* pkVel, void* pkColor);
    virtual void Initialize(NiPSysData* pkData, unsigned short usNewParticle, NiPoint3* pkPos);
    virtual void HandleReset();
};

class NiTimeController : public NiObject
{
public:
    virtual void Start(float fTime);
    virtual void Stop();
    virtual void Update(NiUpdateData& kUpdateData);
    virtual void SetTarget(NiObjectNET* pkTarget);
    virtual bool IsTransformController() const;
    virtual bool IsVertexController() const;
    virtual float ComputeScaledTime(float fTime);
    virtual void OnPreDisplay();
    virtual bool IsStreamable() const;
    virtual bool TargetIsRequiredType() const;

    unsigned short m_uFlags;
    float m_fFrequency;
    float m_fPhase;
    float m_fLoKeyTime;
    float m_fHiKeyTime;
    float m_fStartTime;
    float m_fLastTime;
    float m_fWeightedLastTime;
    float m_fScaledTime;
    NiObjectNET* m_pkTarget;
    NiPointer<NiTimeController> m_spNext;
};

class NiInterpController : public NiTimeController
{
public:
    virtual unsigned short GetInterpolatorCount() const;
    virtual const char* GetInterpolatorID(unsigned short usIndex) const;
    virtual unsigned short GetInterpolatorIndex(const char* pcID) const;
    virtual unsigned short GetInterpolatorIndexFx(const NiFixedString& kID) const;
    virtual NiInterpolator* GetInterpolator(unsigned short usIndex) const;
    virtual void SetInterpolator(NiInterpolator* pkInterpolator, unsigned short usIndex);
    virtual void ResetTimeExtrema();
    virtual const char* GetCtlrID() const;
    virtual NiInterpolator* CreatePoseInterpolator(unsigned short usIndex);
    virtual void SynchronizePoseInterpolator(NiInterpolator* pkInterp, unsigned short usIndex);
    virtual NiBlendInterpolator* CreateBlendInterpolator(unsigned short usIndex, bool bManagerControlled, bool bAccumulateAnimations, float fWeightThreshold, unsigned char ucArraySize);
    virtual void GuaranteeTimeRange(float fStartTime, float fEndTime);
    virtual bool InterpolatorIsCorrectType(NiInterpolator* pkInterpolator, unsigned short usIndex) const;
};

class NiSingleInterpController : public NiInterpController
{
public:
    virtual bool TargetIsRequired(NiObjectNET* pkObject) const;
};

class NiPSysModifierCtlr : public NiSingleInterpController
{
public:
    virtual void HandleReset();
};

template<class T>
class NiTListItem
{
public:
    NiTListItem* m_pkNext;
    NiTListItem* m_pkPrev;
    T m_element;
};

template<class T>
class NiTPointerList
{
public:
    NiTListItem<T>* m_pkHead;
    NiTListItem<T>* m_pkTail;
    unsigned int m_uiCount;

    NiTListItem<T>* GetHeadPos() const { return m_pkHead; }
    const T& GetNext(NiTListItem<T>*& kPos) const
    {
        const T& kElement = kPos->m_element;
        kPos = kPos->m_pkNext;
        return kElement;
    }
};

extern const NiPoint3 NiPoint3_ZERO;  // NiPoint3::ZERO
extern const NiRTTI NiPSysModifierCtlr_ms_RTTI;    // NiPSysModifierCtlr::ms_RTTI

class NiObjectNET : public NiObject
{
public:
    unsigned char m_pad10[0x08];
    NiPointer<NiTimeController> m_spControllers;  // +0x18
    unsigned char m_pad20[0x08];
};

class NiAVObject : public NiObjectNET
{
public:
    unsigned char m_pad28[0xF8];
};

class BSGeometry : public NiAVObject
{
public:
    NiBound kModelBound;                          // +0x120
    unsigned char m_pad130[0x30];
};

class NiParticles : public BSGeometry
{
public:
    NiPointer<NiParticlesData> m_spModelData;     // +0x160
    unsigned char m_pad168[0x08];
};

class NiParticleSystem : public NiParticles
{
protected:
    void PerformSystemReset();

public:
    NiTPointerList<NiPointer<NiPSysModifier> > m_kModifierList; // +0x170
    unsigned char m_pad188[0x10];
    float m_fLastTime;                            // +0x198
};

void NiParticleSystem::PerformSystemReset()
{
    NiPSysData* pkData = static_cast<NiPSysData*>(m_spModelData.m_pObject);
    pkData->SetActiveVertexCount(0);
    pkData->m_usNumAddedParticles = 0;
    pkData->m_usAddedParticlesBase = 0;
    m_fLastTime = -3.402823466e+38f;
    kModelBound.SetCenterAndRadius(NiPoint3_ZERO, 0.0f);

    NiTListItem<NiPointer<NiPSysModifier> >* kPos = m_kModifierList.GetHeadPos();
    while (kPos)
    {
        NiPSysModifier* pkMod = m_kModifierList.GetNext(kPos);
        pkMod->HandleReset();
    }

    for (NiTimeController* pkCtlr = m_spControllers; pkCtlr; pkCtlr = pkCtlr->m_spNext)
    {
        NiPSysModifierCtlr* pkModCtlr = (NiPSysModifierCtlr*)NiObject::DynamicCast(&NiPSysModifierCtlr_ms_RTTI, pkCtlr);
        if (pkModCtlr)
        {
            pkModCtlr->HandleReset();
        }
    }
}
}   // namespace ns_NiParticleSystem_PerformSystemReset
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")

// @f4 0x141c581b0  gamebryo/corelibs/niparticle/NiParticleSystem.cpp:327
namespace ns_NiParticleSystem_UpdateSystemTransform {
class NiUpdateData;
class NiNode;


struct NiPoint4 {
    float x, y, z, w;

    NiPoint4& operator=(const NiPoint4& other)
    {
        Set(other.x, other.y, other.z, other.w);
        return *this;
    }

    void Set(float newX, float newY, float newZ, float newW)
    {
        x = newX;
        y = newY;
        z = newZ;
        w = newW;
    }
};

class NiMatrix3 {
public:
    NiMatrix3& operator=(const NiMatrix3& matrix)
    {
        for (unsigned int row = 0; row < 3; ++row)
            m_rows[row] = matrix.m_rows[row];
        return *this;
    }

private:
    NiPoint4 m_rows[3];
};

struct NiTransform {
    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};

extern const NiPoint3 NiPoint3_ZERO; // NiPoint3::ZERO
extern const NiMatrix3 NiMatrix3_IDENTITY; // NiMatrix3::IDENTITY

class NiAVObject {
public:
    virtual ~NiAVObject();
    const NiTransform& GetWorldTransform() const { return m_kWorld; }

protected:
    unsigned char objectState[0x20];
    NiNode* m_pkParent;
    NiTransform m_kLocal;
    NiTransform m_kWorld;
    unsigned char worldState[0x70];
};

class NiNode : public NiAVObject {};

class BSGeometry : public NiAVObject {
public:
    virtual void UpdateWorldData(NiUpdateData* update);

private:
    unsigned char geometryState[0x48];
};

class NiParticles : public BSGeometry {
private:
    unsigned short particleSettings[4];
};

class NiParticleSystem : public NiParticles {
protected:
    void UpdateSystemTransform(NiUpdateData& update);

private:
    unsigned char modifierList[0x18];
    float fLODEmitScale;
    float fLODLastEmitScale;
    float fLODSizeScale;
    float fEmitScale;
    float m_fLastTime;
    bool m_bResetSystem;
    bool m_bDynamicBounds;
    bool m_bWorldSpace;
};

static_assert(sizeof(NiAVObject) == 0x120, "NiAVObject layout");
static_assert(sizeof(NiParticles) == 0x170, "NiParticles layout");
static_assert(sizeof(NiParticleSystem) == 0x1A0, "NiParticleSystem layout");

// src: PC_PDB_2019 0x141c581b0
void NiParticleSystem::UpdateSystemTransform(NiUpdateData& arUpdateData)
{
    if (m_bWorldSpace) {
        m_kWorld.m_Translate = NiPoint3_ZERO;
        m_kWorld.m_Rotate = NiMatrix3_IDENTITY;
        m_kWorld.m_fScale = (m_pkParent ? m_pkParent->GetWorldTransform().m_fScale : 1.0f) * m_kLocal.m_fScale;
    } else {
        BSGeometry::UpdateWorldData(&arUpdateData);
    }
}
}   // namespace ns_NiParticleSystem_UpdateSystemTransform

// @f4 0x141c582f0  gamebryo/corelibs/niparticle/NiParticleSystem.cpp:469
void NiParticleSystem_CreateObject();

void CreateNS_NiParticleSystem_Create(void)
{
    NiParticleSystem_CreateObject();
    return;
}

// @f4 0x141c58300  gamebryo/corelibs/nimain/nismartpointer.h:106

struct Holder {
    RefCounted* ptr;
};

Holder* NiPointer_NiPSysModifier_ctor(Holder* holder, RefCounted* p) {
    holder->ptr = p;
    if (p)
        _InterlockedIncrement(&p->refCount);
    return holder;
}

// @f4 0x141c58320  gamebryo/corelibs/nimain/nitlistbase.inl:19
// src: RTTI
struct Foo
{
    unsigned long long a;
    unsigned long long b;
    unsigned int c;
};

Foo* NiTListBase_ctor(Foo* self)
{
    self->c = 0;
    self->a = 0;
    self->b = 0;
    return self;
}

// @f4 0x141c58330
namespace ns_NiTPointerList_NiPointer_NiPSysModifier_ctor {
struct Object
{
	unsigned __int64 u0;
	unsigned __int64 u8;
	unsigned int u10;
};


Object* NiTPointerList_NiPointer_NiPSysModifier_ctor(Object* apThis)
{
	apThis->u10 = 0;
	apThis->u0 = 0;
	apThis->u8 = 0;
	return apThis;
}
}   // namespace ns_NiTPointerList_NiPointer_NiPSysModifier_ctor

// @f4 0x141c58340
namespace ns_NiTPointerListBase_ctor {
struct Object
{
	unsigned __int64 u0;
	unsigned __int64 u8;
	unsigned int u10;
};


Object* NiTPointerListBase_ctor(Object* apThis)
{
	apThis->u10 = 0;
	apThis->u0 = 0;
	apThis->u8 = 0;
	return apThis;
}
}   // namespace ns_NiTPointerListBase_ctor

// @f4 0x141c58350  gamebryo/corelibs/nimain/nismartpointer.h:119
namespace ns_NiPointer_NiPSysModifier_dtor {
struct NiRefObject
{
	virtual void* Dtor(unsigned int auiFlags);
	virtual void DeleteThis();
	long m_uiRefCount;
};

void NiPointer_NiPSysModifier_dtor(NiRefObject** apObject)
{
	NiRefObject* pObject = *apObject;
	if (pObject && _InterlockedDecrement(&pObject->m_uiRefCount) == 0)
		pObject->DeleteThis();
}
}   // namespace ns_NiPointer_NiPSysModifier_dtor

// @f4 0x141c58370  gamebryo/corelibs/nimain/nitlistbase.inl:27
// Does nothing (an empty override or callback).
void NiTListBase_dtor()
{
}

// @f4 0x141c58380
void NiTPointerListBase_RemoveAll_NiPSysModifier();

void NiTPointerList_NiPointer_NiPSysModifier_dtor(void)
{
    NiTPointerListBase_RemoveAll_NiPSysModifier();
    return;
}

// @f4 0x141c58390  gamebryo/corelibs/nimain/nitpointerlistbase.inl:33
void NiTPointerListBase_RemoveAll_NiPSysModifier();

void NiTPointerListBase_dtor_NiPointer(void)
{
    NiTPointerListBase_RemoveAll_NiPSysModifier();
    return;
}

// @f4 0x141c583a0
namespace ns_NiParticleSystem_dtor {
// NiParticleSystem_dtor: runs NiTPointerListBase_RemoveAll_NiPSysModifier on its part at +0x170, then NiParticles_dtor on itself.
// src: reasoned (name unknown)
struct Inner {
    uint64_t unk00;  // 00

    void NiTPointerListBase_RemoveAll_NiPSysModifier();
};

struct NiParticleSystem {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t m_kName;  // 10
    uint64_t m_spControllers;  // 18
    uint64_t pExtra;  // 20
    uint64_t m_pkParent;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t m_spCollisionObject;  // 100
    uint64_t m_uFlags;  // 108
    uint64_t uiUserData;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t spSkinInstance;  // 140
    uint64_t pRendererData;  // 148
    uint64_t uiVertexDesc;  // 150
    uint64_t unk158;  // 158
    uint64_t m_spModelData;  // 160
    uint64_t unk168;  // 168
    Inner part;  // 170

    void NiParticles_dtor();
    void NiParticleSystem_dtor();
};

void NiParticleSystem::NiParticleSystem_dtor()
{
    part.NiTPointerListBase_RemoveAll_NiPSysModifier();
    NiParticles_dtor();
}
}   // namespace ns_NiParticleSystem_dtor

// @f4 0x141c583d0  gamebryo/corelibs/nimain/nismartpointer.h:143
// src: REASONED; Retains the new reference before releasing the old one.
OwnedRef** NiPointer_NiPSysModifier_operator_assign_NiParticleSystem(OwnedRef** destination, OwnedRef* const* source) {
    auto next = *source;
    auto previous = *destination;
    if (previous != next) {
        if (next) {
            _InterlockedIncrement(&next->referenceCount);
        }
        *destination = next;
        if (previous && _InterlockedDecrement(&previous->referenceCount) == 0) {
            previous->OnLastReference();
        }
    }
    return destination;
}

// @f4 0x141c58410  gamebryo/corelibs/nimain/nismartpointer.h:155
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct RefCounted42a {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long count;                       // 0x08
};

struct RefCell42a {
    RefCounted42a* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* NiPointer_NiPSysModifier_operator_assign_NiParticleSystem_2(RefCell42a* self, RefCounted42a* next)
{
    RefCounted42a* prev = self->held;

    if (prev != next) {
        if (next != NULL) {
            _InterlockedIncrement(&next->count);
        }
        self->held = next;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->count) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(next));
            }
        }
    }

    return self;
}

// @f4 0x141c58450
namespace ns_NiParticleSystem_scalar_deleting_dtor {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

struct ParticleSystemBase_NiParticles_dtor {
    ~ParticleSystemBase_NiParticles_dtor() throw();
    char reserved[0x170];
};

struct ParticleState_NiTPointerListBase_RemoveAll_NiPSysModifier {
    ~ParticleState_NiTPointerListBase_RemoveAll_NiPSysModifier() throw();
    char reserved[8];
};

// src: RTTI
struct NiParticleSystem : ParticleSystemBase_NiParticles_dtor {
    static void operator delete(void* memory) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(memory, true);
    }

    void* NiParticleSystem_scalar_deleting_dtor(unsigned int flags);
    ParticleState_NiTPointerListBase_RemoveAll_NiPSysModifier state;
};

void* NiParticleSystem::NiParticleSystem_scalar_deleting_dtor(unsigned int flags) {
    this->NiParticleSystem::~NiParticleSystem();
    if (flags & 1) {
        operator delete(this);
    }
    return this;
}
}   // namespace ns_NiParticleSystem_scalar_deleting_dtor

// @f4 0x141c584d0  gamebryo/corelibs/nimain/nitpointerlistbase.inl:209
namespace ns_NiTPointerListBase_AddHead_NiPSysModifier {
uint64_t BSPointerAllocator_Allocate(uint64_t);
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class NiRefObject {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t DeleteThis() = 0;
};

struct ObservedLayout1 {
    uint64_t field0;
    uint64_t field8;
    uint32_t field10;
};

uint64_t NiTPointerListBase_AddHead_NiPSysModifier(ObservedLayout1* typed1, uint64_t element)
{
    const uint64_t callResult301 = BSPointerAllocator_Allocate((reinterpret_cast<uintptr_t>(typed1) + 16));
    const uint64_t value381 = *reinterpret_cast<const uint64_t*>(callResult301 + 0x10);
    const uint64_t value421 = *reinterpret_cast<const uint64_t*>(element);
    if (!(value381 == value421)) {
        if (!(value421 == 0)) {
            _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At8*>(value421)->value);
        }
        *reinterpret_cast<uint64_t*>(callResult301 + 0x10) = value421;
        if (!(value381 == 0)) {
            const uint32_t atomicValue681 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value381)->value));
            if (!(atomicValue681 != 0)) {
                const uint64_t value741 = *reinterpret_cast<const uint64_t*>(value381);
                reinterpret_cast<NiRefObject*>(value381)->DeleteThis();
            }
        }
    }
    *reinterpret_cast<uint64_t*>(callResult301 + 0x8) = 0;
    const uint64_t value881 = typed1->field0;
    *reinterpret_cast<uint64_t*>(callResult301) = value881;
    const uint64_t value941 = typed1->field0;
    if (!(value941 == 0)) {
        *reinterpret_cast<uint64_t*>(value941 + 0x8) = callResult301;
    } else {
        typed1->field8 = callResult301;
    }
    typed1->field10 = (typed1->field10 + 1);
    typed1->field0 = callResult301;
    return value941;
}
}   // namespace ns_NiTPointerListBase_AddHead_NiPSysModifier

// @f4 0x141c585f0  gamebryo/corelibs/nimain/nitpointerlistbase.inl:220
namespace ns_NiTPointerListBase_AddTail_NiPSysModifier {
struct NiPSysModifier {
    virtual void slot0();
    virtual void DeleteThis();
    long m_uiRefCount;
};

struct ListNode {
    ListNode* next;
    ListNode* previous;
    NiPSysModifier* item;
};

struct List {
    ListNode* head;
    ListNode* tail;
    unsigned int count;
};

extern ListNode* BSPointerAllocator_Allocate(unsigned int* pool);

// Appends a node holding a counted reference to the list.
void NiTPointerListBase_AddTail_NiPSysModifier(List* list, NiPSysModifier** element)
{
    ListNode* node = BSPointerAllocator_Allocate(&list->count);
    NiPSysModifier* old = node->item;
    NiPSysModifier* item = *element;
    if (old != item) {
        if (item) {
            _InterlockedIncrement(&item->m_uiRefCount);
        }
        node->item = item;
        if (old) {
            unsigned int newRefCount = _InterlockedDecrement(&old->m_uiRefCount);
            if (newRefCount == 0) {
                old->DeleteThis();
            }
        }
    }
    node->next = 0;
    node->previous = list->tail;
    if (list->tail) {
        list->tail->next = node;
    } else {
        list->head = node;
    }
    ++list->count;
    list->tail = node;
}
}   // namespace ns_NiTPointerListBase_AddTail_NiPSysModifier

// @f4 0x141c58680  gamebryo/corelibs/niparticle/NiPSysData.inl:61
struct UpdateTarget;

// Object with a deep virtual interface; only slot 40 is used here.
class ResettableObject
{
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
    virtual void SetTarget(UpdateTarget* target);

    void NiPSysData_ClearAllParticles();

    uint8_t pad08[0x98];
    uint32_t pendingCount : 16;  // 0xA0
    uint32_t pendingFlags : 16;
};

// Clears the target and the pending count and flags.
void ResettableObject::NiPSysData_ClearAllParticles()
{
    SetTarget(0);
    pendingCount = 0;
    pendingFlags = 0;
}

// @f4 0x141c586b0  gamebryo/corelibs/nimain/nitpointerlistbase.inl:50
namespace ns_NiTPointerListBase_DeleteItem_NiPSysModifier {

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

// An entry handed to the owner: a reference-counted pointer at +0x10.
struct ListEntry
{
	void* m_unk00;  // 00
	void* m_unk08;  // 08
	NiPointer<NiRefObject> m_object10;  // 10
};

// The owner's member at +0x10 that takes the entry (BSPointerAllocator_Deallocate).
struct EntryList
{
	void* m_head;  // 00

	void BSPointerAllocator_Deallocate(ListEntry* a_entry);
};

struct EntryListOwner
{
	void* m_unk00;  // 00
	void* m_unk08;  // 08
	EntryList m_list;  // 10

	void NiTPointerListBase_DeleteItem_NiPSysModifier(ListEntry* a_entry);
};

// Drops the entry's pointer at +0x10 (set to null, the old object released), then hands the entry to the list at
// +0x10.
void EntryListOwner::NiTPointerListBase_DeleteItem_NiPSysModifier(ListEntry* pkItem)
{
	NiRefObject* old = pkItem->m_object10.m_object;
	if (old) {
		pkItem->m_object10.m_object = 0;
		old->DecRefCount();
	}
	m_list.BSPointerAllocator_Deallocate(pkItem);
}
}   // namespace ns_NiTPointerListBase_DeleteItem_NiPSysModifier

// @f4 0x141c58760  gamebryo/corelibs/niparticle/NiParticleSystem.h:33
namespace ns_NiParticleSystem_GetRTTI {
struct NiRTTI;
extern const NiRTTI NiParticleSystem_ms_RTTI;

class NiParticleSystem {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiParticleSystem::GetRTTI() const
{
    return &NiParticleSystem_ms_RTTI;
}
}   // namespace ns_NiParticleSystem_GetRTTI

// @f4 0x141c58770  gamebryo/corelibs/nimain/nitpointerlistbase.inl:198
namespace ns_NiTPointerListBase_InsertBefore {
uint64_t BSPointerAllocator_Allocate(uint64_t);
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class NiRefObject {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t DeleteThis() = 0;
};

struct ObservedLayout1 {
    uint64_t field0;
    uint8_t unknown8[8];
    uint32_t field10;
};

uint64_t NiTPointerListBase_InsertBefore(ObservedLayout1* typed1, uint64_t kPos, uint64_t element)
{
    const uint64_t callResult311 = BSPointerAllocator_Allocate((reinterpret_cast<uintptr_t>(typed1) + 16));
    const uint64_t value361 = *reinterpret_cast<const uint64_t*>(callResult311 + 0x10);
    const uint64_t value431 = *reinterpret_cast<const uint64_t*>(element);
    if (!(value361 == value431)) {
        if (!(value431 == 0)) {
            _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At8*>(value431)->value);
        }
        *reinterpret_cast<uint64_t*>(callResult311 + 0x10) = value431;
        if (!(value361 == 0)) {
            const uint32_t atomicValue691 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value361)->value));
            if (!(atomicValue691 != 0)) {
                const uint64_t value751 = *reinterpret_cast<const uint64_t*>(value361);
                reinterpret_cast<NiRefObject*>(value361)->DeleteThis();
            }
        }
    }
    *reinterpret_cast<uint64_t*>(callResult311) = kPos;
    const uint64_t value841 = *reinterpret_cast<const uint64_t*>(kPos + 0x8);
    *reinterpret_cast<uint64_t*>(callResult311 + 0x8) = value841;
    const uint64_t value921 = *reinterpret_cast<const uint64_t*>(kPos + 0x8);
    if (!(value921 == 0)) {
        *reinterpret_cast<uint64_t*>(value921) = callResult311;
    } else {
        typed1->field0 = callResult311;
    }
    *reinterpret_cast<uint64_t*>(kPos + 0x8) = callResult311;
    typed1->field10 = (typed1->field10 + 1);
    return callResult311;
}
}   // namespace ns_NiTPointerListBase_InsertBefore

// @f4 0x141c58800  gamebryo/corelibs/niparticle/NiParticleSystem.h:48
class NiParticleSystem;

NiParticleSystem* NiParticleSystem_IsParticleSystem(NiParticleSystem* self)
{
    return self;
}

// @f4 0x141c58810  gamebryo/corelibs/nimain/nitpointerlistbase.inl:43
namespace ns_NiTPointerListBase_NewItem_NiPSysModifier {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

void* BSPointerAllocator_Allocate(void*) throw();

void NiTPointerListBase_NewItem_NiPSysModifier(Object* apArg1)
{
    BSPointerAllocator_Allocate(&apArg1->m10);
}
}   // namespace ns_NiTPointerListBase_NewItem_NiPSysModifier

// @f4 0x141c58820  gamebryo/corelibs/nimain/nismartpointer.h:82
namespace ns_NiPointer_NiPSysModifier_Release {
// NiPointer_NiPSysModifier_Release: drops one reference to the given object and lets it delete itself (virtual function 1) at zero.
// src: reasoned (name unknown)

class NiPSysModifier {
public:
    virtual void Unk00();
    virtual void DeleteThis();  // 08

        volatile long refCount;  // 08
};

struct Object {
    uint64_t unk00;  // 00

    void NiPointer_NiPSysModifier_Release(NiPSysModifier* a_object);
};

void Object::NiPointer_NiPSysModifier_Release(NiPSysModifier* apObject)
{
    if (apObject && _InterlockedDecrement(&apObject->refCount) == 0) {
        apObject->DeleteThis();
    }
}
}   // namespace ns_NiPointer_NiPSysModifier_Release

// @f4 0x141c58840  gamebryo/corelibs/nimain/nitpointerlistbase.inl:16
namespace ns_NiTPointerListBase_RemoveAll_NiPSysModifier {

struct NiTListItem
{
    NiTListItem* m_pkNext;    // +0x00
    NiTListItem* m_pkPrev;    // +0x08
    NiRefObject* m_spObject;  // +0x10
};

// Node storage of the list.
struct NiTListPool
{
    uint32_t m_uiCount;   // +0x00
};

struct NiTList
{
    NiTListItem* m_pkFirst;   // +0x00
    NiTListItem* m_pkLast;    // +0x08
    NiTListPool m_kPool;      // +0x10
};

extern void BSPointerAllocator_Deallocate(NiTListPool* pool, NiTListItem* item);

// src: reasoned name (list node storage)
void NiTPointerListBase_RemoveAll_NiPSysModifier(NiTList* list)
{
    NiTListItem* next = list->m_pkFirst;
    while (next)
    {
        NiTListItem* item = next;
        next = next->m_pkNext;

        if (item->m_spObject)
        {
            NiRefObject* object = item->m_spObject;
            item->m_spObject = 0;
            object->DecRefCount();
        }

        BSPointerAllocator_Deallocate(&list->m_kPool, item);
    }

    list->m_kPool.m_uiCount = 0;
    list->m_pkFirst = 0;
    list->m_pkLast = 0;
}
}   // namespace ns_NiTPointerListBase_RemoveAll_NiPSysModifier

// @f4 0x142af2390  gamebryo/corelibs/niparticle/NiParticleSystem.cpp:35
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiParticleSystem_ms_RTTI;
extern TypeInfo NiParticles_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiParticleSystem type by name.  src: STRING "NiParticleSystem"
void init_NiParticleSystem_ms_RTTI()
{
    NiRTTI_ctor(&NiParticleSystem_ms_RTTI, "NiParticleSystem", &NiParticles_ms_RTTI);
}
