// Functions of gamebryo/corelibs/nianimation/BSMultiTargetTreadTransfController in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include "MemoryManager.h"
#include <string.h>
#include <new>
#include <stddef.h>
#include <intrin.h>
#include "NiMatrix3.h"
#include "shared/FixedString.h"
#include "types/BSBlendTreadTransfInterpolator.h"
#include "types/BSMultiTargetTreadTransfController.h"
#include "types/NiRTTI.h"
#include "NiAVObject.h"
#include "shared/NiQuaternion.h"
#include "types/NiInterpolator.h"
#include "NiObjectNET.h"
#include "types/NiTimeController.h"
#include "types/NiBlendInterpolator.h"

// @f4 0x141c1a730  gamebryo/corelibs/nianimation/BSMultiTargetTreadTransfController.cpp:73
void NiInterpController_LoadBinary();

void BSMultiTargetTreadTransfController_LoadBinary(void)
{
    NiInterpController_LoadBinary();
    return;
}

// @f4 0x141c1a740  gamebryo/corelibs/nianimation/BSMultiTargetTreadTransfController.cpp:82
void NiInterpController_LinkObject();

void BSMultiTargetTreadTransfController_LinkObject(void)
{
    NiInterpController_LinkObject();
    return;
}

// @f4 0x141c1a750  gamebryo/corelibs/nianimation/BSMultiTargetTreadTransfController.cpp:92
void NiInterpController_RegisterStreamables();

void BSMultiTargetTreadTransfController_RegisterStreamables(void)
{
    NiInterpController_RegisterStreamables();
    return;
}

// @f4 0x141c1a760  gamebryo/corelibs/nianimation/BSMultiTargetTreadTransfController.cpp:103
void NiInterpController_SaveBinary();

void BSMultiTargetTreadTransfController_SaveBinary(void)
{
    NiInterpController_SaveBinary();
    return;
}

// @f4 0x141c1a770  gamebryo/corelibs/nianimation/BSMultiTargetTreadTransfController.cpp:113
void NiInterpController_IsEqual();

void BSMultiTargetTreadTransfController_IsEqual(void)
{
    NiInterpController_IsEqual();
    return;
}

// @f4 0x141c1a840  gamebryo/corelibs/nianimation/BSMultiTargetTreadTransfController.cpp:124
namespace ns_BSMultiTargetTreadTransfController_CreateClone {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state) throw();

static inline void* HeapAllocate(size_t size) {
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer.Allocate(size, 0, false);
}

extern __declspec(thread) uint32_t etMemContextS;

struct ContextSave {
    explicit ContextSave(uint32_t context) : old(etMemContextS) { etMemContextS = context; }
    void Restore() { etMemContextS = old; }
    uint32_t old;
};

class NiObjectCopyInfo;

class NiTimeController_NiInterpController_ctor {
public:
    NiTimeController_NiInterpController_ctor() throw();
    virtual void Unk00();
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
};

class BSBlendTreadTransfInterpolator;
class BSMultiTargetTreadTransfController : public NiTimeController_NiInterpController_ctor {
public:
    static void* operator new(size_t size) { return HeapAllocate(size); }
    static void operator delete(void*) {}
    BSMultiTargetTreadTransfController() : targets(0), targetCount(0), transforms(0), transformCount(0) {}
    virtual ~BSMultiTargetTreadTransfController() {}
    BSBlendTreadTransfInterpolator* targets;
    uint16_t targetCount;
    void* transforms;
    uint16_t transformCount;
};

void NiInterpController_CopyMembers(BSMultiTargetTreadTransfController* source, BSMultiTargetTreadTransfController* clone, NiObjectCopyInfo* info);

BSMultiTargetTreadTransfController* BSMultiTargetTreadTransfController_CreateClone(BSMultiTargetTreadTransfController* source, NiObjectCopyInfo* kCloning)
{
    ContextSave context(0x74);
    BSMultiTargetTreadTransfController* clone = new BSMultiTargetTreadTransfController();
    NiInterpController_CopyMembers(source, clone, kCloning);
    context.Restore();
    return clone;
}
}   // namespace ns_BSMultiTargetTreadTransfController_CreateClone

// @f4 0x141c1a930  gamebryo/corelibs/nianimation/BSMultiTargetTreadTransfController.cpp:34
namespace ns_BSMultiTargetTreadTransfController_ctor {
struct BSMultiTargetTreadTransfController
{
	void** pVtable;
	char pad08[0x40];
	unsigned __int64 BlendInterpsA;
	unsigned short usNumInterps;
	char pad52[0x6];
	unsigned __int64 pLinksA;
	unsigned short usNumLinks;
};
extern void* BSMultiTargetTreadTransfController_vftable[];
void NiInterpController_ctor(BSMultiTargetTreadTransfController* apThis);

BSMultiTargetTreadTransfController* BSMultiTargetTreadTransfController_ctor(BSMultiTargetTreadTransfController* apThis)
{
	NiInterpController_ctor(apThis);
	apThis->pVtable = BSMultiTargetTreadTransfController_vftable;
	apThis->BlendInterpsA = 0;
	apThis->usNumInterps = 0;
	apThis->pLinksA = 0;
	apThis->usNumLinks = 0;
	return apThis;
}
}   // namespace ns_BSMultiTargetTreadTransfController_ctor

// @f4 0x141c1a970  gamebryo/corelibs/nianimation/BSMultiTargetTreadTransfController.cpp:39
namespace ns_BSMultiTargetTreadTransfController_ctor_ushort {
struct Object2;

struct BSMultiTargetTreadTransfController {
    void* vtable;
    uint8_t unk08[0x48 - 0x08];
    BSBlendTreadTransfInterpolator* BlendInterpsA;
    uint16_t usNumInterps;
    uint8_t unk52[0x58 - 0x52];
    void* pLinksA;
    uint16_t usNumLinks;
};
void NiInterpController_ctor(Object2*);
void BSMultiTargetTreadTransfController_AllocateStorage(BSMultiTargetTreadTransfController* self, uint16_t a, uint16_t b);

extern char BSMultiTargetTreadTransfController_vftable;

BSMultiTargetTreadTransfController* BSMultiTargetTreadTransfController_ctor_ushort(BSMultiTargetTreadTransfController* self, uint16_t ausCount, uint16_t ausLinkCount, uint16_t third)
{
    NiInterpController_ctor((Object2*)self);
    self->vtable = &BSMultiTargetTreadTransfController_vftable;
    self->BlendInterpsA = 0;
    self->usNumInterps = 0;
    self->pLinksA = 0;
    self->usNumLinks = 0;
    BSMultiTargetTreadTransfController_AllocateStorage(self, ausCount, ausLinkCount);
    return self;
}
}   // namespace ns_BSMultiTargetTreadTransfController_ctor_ushort

// @f4 0x141c1a9e0  gamebryo/corelibs/nianimation/BSMultiTargetTreadTransfController.cpp:47
namespace ns_BSMultiTargetTreadTransfController_dtor {
extern "C" {
extern const unsigned char BSMultiTargetTreadTransfController_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;
void MemoryManager_Deallocate(void* buffer, void* block, bool zero);
void MemoryManager_UpdateInitState(void* buffer, unsigned* state);
void NiFree_NiMemoryDefines(void* block);
void NiTimeController_dtor(void* controller);
}

struct AllocHeader
{
    unsigned refCount;
    unsigned reserved;
};

struct BSBlendTreadTransfInterpolator
{
    virtual void Release(int mode) = 0;  // src: PDB 1.10.155
};

struct BSMultiTargetTreadTransfController
{
    unsigned char pad0[0x48];
    BSBlendTreadTransfInterpolator* BlendInterpsA;  // src: PDB 1.10.155
    unsigned short usNumInterps;                    // src: PDB 1.10.155
    unsigned char pad1[6];
    void** pLinksA;                                 // src: PDB 1.10.155
    unsigned short usNumLinks;                      // src: PDB 1.10.155
};

// BSMultiTargetTreadTransfController::~BSMultiTargetTreadTransfController  // src: PC_PDB_2019 0x141c1a9e0
void BSMultiTargetTreadTransfController_dtor(BSMultiTargetTreadTransfController* controller)
{
    *(void**)controller = (void*)BSMultiTargetTreadTransfController_vftable;

    BSBlendTreadTransfInterpolator* blend = controller->BlendInterpsA;
    if (blend)
    {
        if (((AllocHeader*)blend)[-1].refCount != 0)
        {
            blend->Release(3);
        }
        else
        {
            AllocHeader* header = &((AllocHeader*)blend)[-1];
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, header, false);
        }
    }

    for (unsigned short i = 0; i < controller->usNumLinks; ++i)
    {
        void* link = controller->pLinksA[i];
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, link, false);
    }
    NiFree_NiMemoryDefines(controller->pLinksA);

    NiTimeController_dtor(controller);
}
}   // namespace ns_BSMultiTargetTreadTransfController_dtor

// @f4 0x141c1aac0  gamebryo/corelibs/nianimation/BSMultiTargetTreadTransfController.cpp:403


BSBlendTreadTransfInterpolator* BSMultiTargetTreadTransfController_GetBlendInterpolator(BSMultiTargetTreadTransfController* table, uint16_t index)
{
    uint64_t scaled = (uint64_t)index * 5;
    return (BSBlendTreadTransfInterpolator*)((uint8_t*)table->BlendInterpsA + scaled * 16);
}

// @f4 0x141c1aae0  gamebryo/corelibs/nianimation/BSMultiTargetTreadTransfController.cpp:414
uint64_t BSMultiTargetTreadTransfController_GetInterpolatorTarget(uint64_t self, uint64_t ausIndex)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(self + 0x58);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(value1 + (static_cast<uint64_t>(static_cast<uint32_t>(static_cast<uint16_t>(ausIndex))) * 8));
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(value2 + 0x8);
    return value3;
}

// @f4 0x141c1ab00  gamebryo/corelibs/nianimation/BSMultiTargetTreadTransfController.cpp:425
namespace ns_BSMultiTargetTreadTransfController_SetInterpolatorTarget_BSTreadTransfInterpolator {
struct LinkAVObj
{
    uint16_t usBlendIdx;
    uint8_t unknown002[6];
    void* pTarget;
    void* pLink;
};


struct BSMultiTargetTreadTransfController
{
    uint8_t unknown000[0x58];
    LinkAVObj** pLinksA;
    void SetInterpolatorTarget(uint16_t index, NiAVObject* source, uint16_t value, void* context);
};

void BSMultiTargetTreadTransfController::SetInterpolatorTarget(uint16_t ausIndex, NiAVObject* apTarget, uint16_t ausBlendIdx, void* apLink)
{
    pLinksA[ausIndex]->pTarget = apTarget;
    pLinksA[ausIndex]->pLink = apLink;
    pLinksA[ausIndex]->usBlendIdx = ausBlendIdx;
    if (apTarget != nullptr)
    {
        apTarget->m_uFlags |= 0x80;
    }
}
}   // namespace ns_BSMultiTargetTreadTransfController_SetInterpolatorTarget_BSTreadTransfInterpolator

// @f4 0x141c1ab50  gamebryo/corelibs/nianimation/BSMultiTargetTreadTransfController.cpp:441
void BSMultiTargetTreadTransfController_SetInterpolatorTarget(uint64_t self, uint64_t ausIndex, uint64_t apTarget)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(self + 0x58);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(value1 + (static_cast<uint64_t>(static_cast<uint32_t>(static_cast<uint16_t>(ausIndex))) * 8));
    *reinterpret_cast<uint64_t*>(value2 + 0x8) = apTarget;
    if (apTarget == 0) {
        return;
    }
    *reinterpret_cast<uint64_t*>(apTarget + 0x108) = (*reinterpret_cast<const uint64_t*>(apTarget + 0x108) | 0x80);
    return;
}

// @f4 0x141c1ab80  gamebryo/corelibs/nianimation/BSMultiTargetTreadTransfController.cpp:455
namespace ns_BSMultiTargetTreadTransfController_GetInterpolatorTargetIndex {
class NiAVObject;
struct LinkAVObj
{
    uint8_t m_auGap00[8];
    void*   pTarget;
};

struct BSMultiTargetTreadTransfController
{
    uint8_t m_auGap00[0x58];
    LinkAVObj** pLinksA;
    uint16_t usNumLinks;
    uint16_t GetInterpolatorTargetIndex(NiAVObject* key);
};

extern "C" uint16_t NiInterpController_INVALID_INDEX;

uint16_t BSMultiTargetTreadTransfController::GetInterpolatorTargetIndex(NiAVObject* apTarget)
{
    for (uint16_t i = 0; i < usNumLinks; ++i)
    {
        LinkAVObj** arr = pLinksA;
        LinkAVObj* e = arr[i];
        if (e->pTarget == apTarget)
            return i;
    }
    return NiInterpController_INVALID_INDEX;
}
}   // namespace ns_BSMultiTargetTreadTransfController_GetInterpolatorTargetIndex

// @f4 0x141c1abc0  gamebryo/corelibs/nianimation/BSMultiTargetTreadTransfController.cpp:475
namespace ns_BSMultiTargetTreadTransfController_AddInterpolatorTarget {
extern uint16_t NiInterpController_INVALID_INDEX;


struct LinkAVObj
{
    uint16_t id;
    uint16_t pad02[3];
    NiAVObject* target;
    uint64_t value;
};

struct BSMultiTargetTreadTransfController
{
    uint8_t pad[0x58];
    LinkAVObj** slots;
    uint16_t count;

    uint16_t BSMultiTargetTreadTransfController_AddInterpolatorTarget(NiAVObject* target, uint16_t id, uint64_t value);
};

uint16_t BSMultiTargetTreadTransfController::BSMultiTargetTreadTransfController_AddInterpolatorTarget(NiAVObject* apTarget, uint16_t ausBlendIdx, uint64_t apLink)
{
    uint16_t i = 0;
    while ((int)i < (int)count)
    {
        if (!slots[i]->target)
        {
            slots[i]->value = apLink;
            slots[i]->id = ausBlendIdx;
            slots[i]->target = apTarget;
            apTarget->m_uFlags |= 0x80;
            return i;
        }
        ++i;
    }
    return NiInterpController_INVALID_INDEX;
}
}   // namespace ns_BSMultiTargetTreadTransfController_AddInterpolatorTarget

// @f4 0x141c1ac70  gamebryo/corelibs/nianimation/BSMultiTargetTreadTransfController.cpp:170
namespace ns_BSMultiTargetTreadTransfController_Update {
struct NiPoint3 {
  float x, y, z;
  NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
  NiPoint3(const NiPoint3 &p) : x(p.x), y(p.y), z(p.z) {}
  NiPoint3 operator*(float v) const { return NiPoint3(x * v, y * v, z * v); }
  NiPoint3 &operator*=(float s) {
    x *= s;
    y *= s;
    z *= s;
    return *this;
  }
  NiPoint3 &operator+=(const NiPoint3 &p) {
    x += p.x;
    y += p.y;
    z += p.z;
    return *this;
  }
  void operator=(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
  }
};
extern const NiPoint3 NiQuatTransform_INVALID_TRANSLATE;
extern const NiQuaternion NiQuatTransform_INVALID_ROTATE;
extern const float NiQuatTransform_INVALID_SCALE;
struct NiAVObject {
  char sceneGraphData[0x30];
  NiMatrix3 rotate;
  NiPoint3 translate;
  float scale;
  char worldState[0x98];
  unsigned __int64 flags;
  bool selective() const { return (flags & 2) != 0; }
};
struct NiQuatTransform {
  NiPoint3 translate;
  NiQuaternion rotate;
  float scale;
  NiQuatTransform()
      : translate(NiQuatTransform_INVALID_TRANSLATE), rotate(NiQuatTransform_INVALID_ROTATE), scale(NiQuatTransform_INVALID_SCALE) {}
};
struct BSBlendTreadTransfInterpolator;
struct BlendMethods {
  void *interpolationMethods[40];
  bool (*update)(BSBlendTreadTransfInterpolator *, float, NiAVObject *,
                 NiQuatTransform *);
};
struct BSBlendTreadTransfInterpolator {
  BlendMethods *methods;
  char blendState[0x40];
  float weight, blendTime;
};

struct LinkAVObj {
  unsigned short usBlendIdx;
  NiAVObject *pTarget;
  NiQuatTransform *pLink;
};
struct BSMultiTargetTreadTransfController {
  char objectState[0x10];
  unsigned short flags;
  char controllerState[0x36];
  BSBlendTreadTransfInterpolator *interpolators;
  unsigned short interpolatorCount;
  LinkAVObj **bindings;
  unsigned short bindingCount;
  bool active() const { return ((flags >> 3) & 1) != 0; }
  void Update(const float &time);
};
void BSMultiTargetTreadTransfController::Update(const float &UpdateData) {
  if (!active())
    return;
  NiQuatTransform kTransform;
  for (int i = 0; i < interpolatorCount; ++i) {
    if (!interpolators[i].methods->update(&interpolators[i], UpdateData, 0, &kTransform))
      continue;
    float t = interpolators[i].weight;
    for (unsigned short j = 0; j < bindingCount; ++j) {
      LinkAVObj &binding = *bindings[j];
      if (i != binding.usBlendIdx || !binding.pTarget ||
          !binding.pTarget->selective())
        continue;
      const NiQuatTransform *ends = binding.pLink;
      const NiPoint3 &start = ends[0].translate;
      const NiPoint3 &finish = ends[1].translate;
      const NiQuaternion startRot = binding.pLink[0].rotate;
      const NiQuaternion endRot = binding.pLink[1].rotate;
      float u = 1.0f - t;
      NiPoint3 position = start;
      position *= u;
      position += finish * t;
      NiQuaternion curRot;
      curRot.Slerp(u, endRot, startRot);
      bindings[j]->pTarget->translate = position;
      curRot.ToRotation(bindings[j]->pTarget->rotate);
    }
  }
}
}   // namespace ns_BSMultiTargetTreadTransfController_Update

// @f4 0x141c1af30  gamebryo/corelibs/nianimation/BSMultiTargetTreadTransfController.cpp:228
// BSMultiTargetTreadTransfController::GetInterpolatorCount  // src: PDB 1.10.155
// Only the fields needed by this accessor are declared; the NiInterpController
// base occupies the first 0x48 bytes.

unsigned int BSMultiTargetTreadTransfController_GetInterpolatorCount(BSMultiTargetTreadTransfController* self)
{
    return self->usNumInterps;
}

// @f4 0x141c1af40  gamebryo/corelibs/nianimation/BSMultiTargetTreadTransfController.cpp:238
uint64_t BSFixedString_QString(uint64_t, uint64_t, uint64_t, uint64_t);

uint64_t BSMultiTargetTreadTransfController_GetInterpolatorID(uint64_t self, uint64_t ausIndex, uint64_t arg3, uint64_t arg4)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(self + 0x58);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(value1 + (static_cast<uint64_t>(static_cast<uint32_t>(static_cast<uint16_t>(ausIndex))) * 8));
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(value2 + 0x8);
    return BSFixedString_QString((value3 + 16), ausIndex, arg3, arg4);
}

// @f4 0x141c1af60  gamebryo/corelibs/nianimation/BSMultiTargetTreadTransfController.cpp:249
namespace ns_BSMultiTargetTreadTransfController_GetInterpolatorIndex {
struct StringEntry;

struct NamedObject
{
    void* vtable;
    uint32_t references;
    FixedString name;
};

struct ObjectSlot
{
    void* slotOwner;
    NamedObject* object;
};

extern uint16_t NiInterpController_INVALID_INDEX;
const char* BSFixedString_QString(const FixedString* name);

struct BSMultiTargetTreadTransfController
{
    struct SlotArray
    {
        ObjectSlot** entries;
        uint16_t count;
    };

    const SlotArray& Slots() const
    {
        return *reinterpret_cast<const SlotArray*>(reinterpret_cast<const char*>(this) + 0x58);
    }

    uint16_t BSMultiTargetTreadTransfController_GetInterpolatorIndex(const char* name) const;
};

uint16_t BSMultiTargetTreadTransfController::BSMultiTargetTreadTransfController_GetInterpolatorIndex(const char* pcID) const
{
    if (!pcID)
    {
        return NiInterpController_INVALID_INDEX;
    }

    for (uint16_t index = 0; index < Slots().count; ++index)
    {
        const NamedObject* object = Slots().entries[index]->object;
        if (object && strcmp(BSFixedString_QString(&object->name), pcID) == 0)
        {
            return index;
        }
    }
    return NiInterpController_INVALID_INDEX;
}
}   // namespace ns_BSMultiTargetTreadTransfController_GetInterpolatorIndex

// @f4 0x141c1b020  gamebryo/corelibs/nianimation/BSMultiTargetTreadTransfController.cpp:273
namespace ns_BSMultiTargetTreadTransfController_GetInterpolatorIndexFx {
struct NiAVObject
{
	char pad00[0x10];
	uint64_t m_kName;              // 0x10
};

struct LinkAVObj
{
	char pad00[8];
	NiAVObject* target;  // 0x08
};

struct BSMultiTargetTreadTransfController
{
	char pad00[0x50];
	uint16_t usNumInterps;            // 0x50
	char pad52[6];
	LinkAVObj** pLinksA; // 0x58

	uint16_t BSMultiTargetTreadTransfController_GetInterpolatorIndexFx(const uint64_t* key);
};

extern uint16_t NiInterpController_INVALID_INDEX;   // invalid index

uint16_t BSMultiTargetTreadTransfController::BSMultiTargetTreadTransfController_GetInterpolatorIndexFx(const uint64_t* arName)
{
	for (uint16_t i = 0; (int)i < (int)usNumInterps; ++i)
	{
		NiAVObject* t = pLinksA[i]->target;
		if (t && t->m_kName == *arName)
			return i;
	}
	return NiInterpController_INVALID_INDEX;
}
}   // namespace ns_BSMultiTargetTreadTransfController_GetInterpolatorIndexFx

// @f4 0x141c1b080  gamebryo/corelibs/nianimation/BSMultiTargetTreadTransfController.cpp:291


NiInterpolator* BSMultiTargetTreadTransfController_GetInterpolator(const BSMultiTargetTreadTransfController* table, uint16_t index)
{
    uint64_t scaled = (uint64_t)index * 5;
    return (NiInterpolator*)((uint8_t*)table->BlendInterpsA + scaled * 16);
}

// @f4 0x141c1b0a0  gamebryo/corelibs/nianimation/BSMultiTargetTreadTransfController.cpp:296
// Does nothing (an empty override or callback).
void BSMultiTargetTreadTransfController_SetInterpolator()
{
}

// @f4 0x141c1b0b0  gamebryo/corelibs/nianimation/BSMultiTargetTreadTransfController.cpp:319
namespace ns_BSMultiTargetTreadTransfController_GuaranteeTimeRange {
// src: reasoned. One interpolator held inline by the controller (80 bytes); vtable slot 53 updates it with the time
// and weight the controller was given.
class NiInterpolator;
class BSBlendTreadTransfInterpolator {
public:
    virtual ~BSBlendTreadTransfInterpolator();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void Unk03();
    virtual void Unk04();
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
    virtual void Unk40();
    virtual void Unk41();
    virtual void Unk42();
    virtual void Unk43();
    virtual void Unk44();
    virtual void Unk45();
    virtual void IsBoolValueSupported();
    virtual void IsFloatValueSupported();
    virtual void IsQuaternionValueSupported();
    virtual void IsPoint3ValueSupported();
    virtual void IsColorAValueSupported();
    virtual void IsTransformValueSupported();
    virtual void Collapse();
    virtual void Update(float time, float weight);

    void* unk08;
    void* unk10;
    void* unk18;
    void* m_pkInterpArray;
    NiInterpolator* m_pkSingleInterpolator;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
};

// src: RTTI (.?AVBSMultiTargetTreadTransfController@@); fields from this function
class BSMultiTargetTreadTransfController {
public:
    virtual ~BSMultiTargetTreadTransfController();

    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    NiObjectNET* m_pkTarget;
    NiTimeController* m_spNext_m_pObject;
    BSBlendTreadTransfInterpolator* interpolators;  // 48
    uint16_t interpolatorCount;  // 50
};

// src: RTTI (slot 61 of BSMultiTargetTreadTransfController's vtable) and a reasoned name. Passes the update on to every interpolator it holds.
void UpdateInterpolators(BSMultiTargetTreadTransfController* controller, float afStartTime, float afEndTime)
{
    for (uint16_t i = 0; i < controller->interpolatorCount; ++i) {
        controller->interpolators[i].Update(afStartTime, afEndTime);
    }
}
}   // namespace ns_BSMultiTargetTreadTransfController_GuaranteeTimeRange

// @f4 0x141c1b130  gamebryo/corelibs/nianimation/BSMultiTargetTreadTransfController.cpp:334


NiBlendInterpolator* BSMultiTargetTreadTransfController_CreateBlendInterpolator(const BSMultiTargetTreadTransfController* table, uint16_t index)
{
    uint64_t scaled = (uint64_t)index * 5;
    return (NiBlendInterpolator*)((uint8_t*)table->BlendInterpsA + scaled * 16);
}

// @f4 0x141c1b150  gamebryo/corelibs/nianimation/BSMultiTargetTreadTransfController.cpp:344
// Does nothing (an empty override or callback).
void BSMultiTargetTreadTransfController_SynchronizePoseInterpolator()
{
}

// @f4 0x141c1b160  gamebryo/corelibs/nianimation/BSMultiTargetTreadTransfController.cpp:356
// Virtual slot 58 of BSMultiTargetTreadTransfController: a stub that always
// reports zero. It reads no state and takes no effective argument.
int BSMultiTargetTreadTransfController_CreatePoseInterpolator()
{
    return 0;
}

// @f4 0x141c1b170  gamebryo/corelibs/nianimation/BSMultiTargetTreadTransfController.cpp:366
namespace ns_BSMultiTargetTreadTransfController_ReAllocateStorage {
// src: PC_PDB_2019 (Gamebryo memory)
void NiFree(void* apMemory);


// src: PC_PDB_2019 (BSMultiTargetTreadTransfController : NiInterpController)
class BSMultiTargetTreadTransfController
{
public:
    class LinkAVObj;

    void ReAllocateStorage(unsigned short ausCount, unsigned short ausLinkCount);

protected:
    void AllocateStorage(unsigned short ausCount, unsigned short ausLinkCount);

public:
    char unk00[0x48];
    BSBlendTreadTransfInterpolator* BlendInterpsA;      // 48
    unsigned short usNumInterps;                        // 50
    LinkAVObj** pLinksA;                                // 58
    unsigned short usNumLinks;                          // 60
};

// src: PC_PDB_2019 0x141c1b170
void BSMultiTargetTreadTransfController::ReAllocateStorage(unsigned short ausCount, unsigned short ausLinkCount)
{
    unsigned short usOldCount = usNumInterps;
    if (usOldCount < ausCount) {
        LinkAVObj** pOldLinks = pLinksA;
        delete[] BlendInterpsA;
        BlendInterpsA = 0;
        pLinksA = 0;
        AllocateStorage(ausCount, ausLinkCount);
        for (unsigned short i = 0; i < usOldCount; ++i)
            pLinksA[i] = pOldLinks[i];
        NiFree(pOldLinks);
    }
}
}   // namespace ns_BSMultiTargetTreadTransfController_ReAllocateStorage

// @f4 0x141c1b3e0  gamebryo/corelibs/nianimation/BSMultiTargetTreadTransfController.cpp:219
namespace ns_BSMultiTargetTreadTransfController_TargetIsRequiredType {
struct Node;

struct NiObjectNET
{
    virtual void unknown000();
    virtual void DeleteThis();
    virtual Node* GetRTTI();
};

struct BSMultiTargetTreadTransfController
{
    uint8_t unknown000[0x38];
    NiObjectNET* m_pkTarget;
};

struct Node
{
    uint8_t unknown000[0x08];
    Node* unknown008;
};

extern Node NiAVObject_ms_RTTI;

bool BSMultiTargetTreadTransfController_TargetIsRequiredType(const BSMultiTargetTreadTransfController* object)
{
    NiObjectNET* child = object->m_pkTarget;
    if (child == nullptr)
        return false;
    Node* node = child->GetRTTI();
    if (node == nullptr)
        return false;
    do
    {
        if (node == &NiAVObject_ms_RTTI)
            return true;
        node = node->unknown008;
    } while (node != nullptr);
    return false;
}
}   // namespace ns_BSMultiTargetTreadTransfController_TargetIsRequiredType

// @f4 0x141c1b430  gamebryo/corelibs/nianimation/BSMultiTargetTreadTransfController.cpp:309
namespace ns_BSMultiTargetTreadTransfController_InterpolatorIsCorrectType {

struct BSMultiTargetTreadTransfController {
    uint64_t unk00;  // 00

    void BSMultiTargetTreadTransfController_InterpolatorIsCorrectType(NiInterpolator* a_object);
};

void BSMultiTargetTreadTransfController::BSMultiTargetTreadTransfController_InterpolatorIsCorrectType(NiInterpolator* apInterpolator)
{
    apInterpolator->IsTransformValueSupported();
}
}   // namespace ns_BSMultiTargetTreadTransfController_InterpolatorIsCorrectType

// @f4 0x141c1b450  gamebryo/corelibs/nianimation/BSMultiTargetTreadTransfController.cpp:66
void BSMultiTargetTreadTransfController_CreateObject();

void CreateNS_BSMultiTargetTreadTransfController_Create(void)
{
    BSMultiTargetTreadTransfController_CreateObject();
    return;
}

// @f4 0x141c1b460  gamebryo/corelibs/nianimation/BSMultiTargetTreadTransfController.h:88
namespace ns_BSMultiTargetTreadTransfController_LinkAVObj_ctor {
struct LinkAVObj
{
	unsigned short usBlendIdx;
	char pad02[0x6];
	unsigned __int64 pTarget;
	unsigned __int64 pLink;
};


LinkAVObj* BSMultiTargetTreadTransfController_LinkAVObj_ctor(LinkAVObj* apThis)
{
	apThis->usBlendIdx = 0;
	apThis->pTarget = 0;
	apThis->pLink = 0;
	return apThis;
}
}   // namespace ns_BSMultiTargetTreadTransfController_LinkAVObj_ctor

// @f4 0x141c1b480
namespace ns_BSBlendTreadTransfInterpolator_vector_deleting_dtor {
typedef uint64_t code_t(...);


extern uint64_t MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSBlendTreadTransfInterpolator_dtor(uint64_t *a1);
void BSBlendTreadTransfInterpolator_dtor(void);

void * BSBlendTreadTransfInterpolator_vector_deleting_dtor(void *a1,uint32_t a2)
{
  int i1;
  void *pv2;

  if ((a2 & 2) != 0) {
    i1 = *(int *)((int64_t)a1 + -8);
    pv2 = (void *)((int64_t)i1 * 0x50 + (int64_t)a1);
    while (i1 = i1 + -1, i1 >= 0) {
      pv2 = (void *)((int64_t)pv2 + -0x50);
      BSBlendTreadTransfInterpolator_dtor((uint64_t *)(pv2));
    }
    if ((a2 & 1) != 0) {
      if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer,&MemoryManager_Instance_uiinitFence);
      }
      MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer,(void *)((int64_t)a1 + -8),0);
    }
    return (void *)((int64_t)a1 + -8);
  }
  BSBlendTreadTransfInterpolator_dtor(static_cast<uint64_t *>(a1));
  if ((a2 & 1) != 0) {
    if (MemoryManager_Instance_uiinitFence != 2) {
      MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer,&MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer,a1,0);
  }
  return a1;
}
}   // namespace ns_BSBlendTreadTransfInterpolator_vector_deleting_dtor

// @f4 0x141c1b570
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSMultiTargetTreadTransfController_dtor(void*, int);

void* BSMultiTargetTreadTransfController_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSMultiTargetTreadTransfController_dtor(apArg1, apArg2);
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

// @f4 0x141c1b5d0  gamebryo/corelibs/nianimation/BSMultiTargetTreadTransfController.h:36
namespace ns_BSMultiTargetTreadTransfController_GetRTTI {
extern const NiRTTI BSMultiTargetTreadTransfController_ms_RTTI;

class BSMultiTargetTreadTransfController {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* BSMultiTargetTreadTransfController::GetRTTI() const
{
    return &BSMultiTargetTreadTransfController_ms_RTTI;
}
}   // namespace ns_BSMultiTargetTreadTransfController_GetRTTI

// @f4 0x141c1b5e0  gamebryo/corelibs/nianimation/BSBlendTreadTransfInterpolator.h:48

// src: reasoned - float accessor at offset 0x48
float BSBlendTreadTransfInterpolator::QCurrLerp()
{
    return fCurrLerp;
}

// @f4 0x142af0850  gamebryo/corelibs/nianimation/BSMultiTargetTreadTransfController.cpp:26
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSMultiTargetTreadTransfController_ms_RTTI;
extern TypeInfo NiInterpController_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSMultiTargetTreadTransfController type by name.  src: STRING "BSMultiTargetTreadTransfController"
void init_BSMultiTargetTreadTransfController_ms_RTTI()
{
    NiRTTI_ctor(&BSMultiTargetTreadTransfController_ms_RTTI, "BSMultiTargetTreadTransfController", &NiInterpController_ms_RTTI);
}
