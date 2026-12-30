// Functions of game/ai/BSSimpleScaleController in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include "NiObject.h"
#include "NiRefObject.h"
#include <stdint.h>
#include "BSTArray.h"
#include "types/NiRTTI.h"

// @f4 0x140e919a0  game/ai/BSSimpleScaleController.cpp:75
namespace ns_BSSimpleScaleController_CreateClone {
extern char MemoryManager_Instance_cbuffer;      // the memory manager
extern int MemoryManager_Instance_uiinitFence;       // its initialization state (2 = ready)

void MemoryManager_UpdateInitState(void* manager, int* state);

// Stand-in for NiTimeController (src: RTTI); its default constructor is NiTimeController_ctor.
class NiTimeController_ctor_
{
public:
    NiTimeController_ctor_() throw();
    virtual ~NiTimeController_ctor_();

    char pad08[0x8];
    uint16_t flag0 : 1;
    uint16_t flag1 : 2;
    uint16_t flag3 : 1;
    uint16_t rest : 12;
    char pad12[0x48 - 0x12];
};

// src: RTTI (class name)
class BSSimpleScaleController : public NiTimeController_ctor_
{
public:
    BSSimpleScaleController() throw();
    virtual ~BSSimpleScaleController();

    static void* operator new(size_t size) throw()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return ((MemoryManager*)&MemoryManager_Instance_cbuffer)->Allocate(size, 0, false);
    }

    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void Slot4();
    virtual void Slot5();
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
    virtual BSSimpleScaleController* CreateClone(void* context);

    uint32_t value48;               // 0x48
    uint32_t value4c;               // 0x4c
    uint32_t value50;               // 0x50
    char pad54[4];
};

void NiTimeController_CopyMembers(BSSimpleScaleController* source, BSSimpleScaleController* clone, void* context);

BSSimpleScaleController::BSSimpleScaleController() throw()
{
    value48 = 0;
    value4c = 0;
    value50 = 0;
    flag0 = 1;
    flag3 = 0;
}

BSSimpleScaleController* BSSimpleScaleController::CreateClone(void* kCloning)
{
    BSSimpleScaleController* clone = new BSSimpleScaleController();
    clone->value48 = value48;
    clone->value4c = value4c;
    NiTimeController_CopyMembers(this, clone, kCloning);
    return clone;
}
}   // namespace ns_BSSimpleScaleController_CreateClone

// @f4 0x140e91a80  game/ai/BSSimpleScaleController.cpp:30
uint64_t NiTimeController_ctor(uint64_t);

extern unsigned char BSSimpleScaleController_vftable[];

uint64_t BSSimpleScaleController_ctor(uint64_t self)
{
    NiTimeController_ctor(self);
    *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(BSSimpleScaleController_vftable);
    *reinterpret_cast<uint64_t*>(self + 0x48) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint32_t*>(self + 0x50) = 0;
    const uint16_t value381 = *reinterpret_cast<const uint16_t*>(self + 0x10);
    *reinterpret_cast<uint16_t*>(self + 0x10) = static_cast<uint16_t>(((((static_cast<uint64_t>(static_cast<uint32_t>(value381)) & 0xffffffffffff0000ULL) | (static_cast<uint16_t>(static_cast<uint32_t>(value381)) & static_cast<uint16_t>(0xfff7))) & 0xffffffffffff0000ULL) | (static_cast<uint16_t>(((static_cast<uint64_t>(static_cast<uint32_t>(value381)) & 0xffffffffffff0000ULL) | (static_cast<uint16_t>(static_cast<uint32_t>(value381)) & static_cast<uint16_t>(0xfff7)))) | 1)));
    return self;
}

// @f4 0x140e91b70  game/ai/BSSimpleScaleController.cpp:66
namespace ns_BSSimpleScaleController_TargetIsRequiredType {
struct Node;

struct NiObjectNET
{
    virtual void unknown000();
    virtual void DeleteThis();
    virtual Node* GetRTTI();
};

struct BSSimpleScaleController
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

bool BSSimpleScaleController_TargetIsRequiredType(const BSSimpleScaleController* object)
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
}   // namespace ns_BSSimpleScaleController_TargetIsRequiredType

// @f4 0x140e91bb0
namespace ns_BSSimpleScaleController_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void NiTimeController_dtor(void* object);

// src: RTTI (BSSimpleScaleController, vtable slot 0 is its scalar deleting destructor)
class BSSimpleScaleController
{
public:
	virtual ~BSSimpleScaleController() { NiTimeController_dtor(this); }

	void* BSSimpleScaleController_scalar_deleting_dtor(unsigned int flags);
};

void* BSSimpleScaleController::BSSimpleScaleController_scalar_deleting_dtor(unsigned int flags)
{
	this->BSSimpleScaleController::~BSSimpleScaleController();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BSSimpleScaleController_scalar_deleting_dtor

// @f4 0x140e91c20  game/ai/BSSimpleScaleController.h:37
namespace ns_BSSimpleScaleController_GetRTTI {
extern const NiRTTI BSSimpleScaleController_ms_RTTI;

class BSSimpleScaleController {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* BSSimpleScaleController::GetRTTI() const
{
    return &BSSimpleScaleController_ms_RTTI;
}
}   // namespace ns_BSSimpleScaleController_GetRTTI

// @f4 0x140e91c30  gamebryo/corelibs/nimain/NiTimeController.inl:99
struct C {
    long long unk00;
    long long unk08;
    long long unk10;
    long long unk18;
    unsigned char pad20;
    unsigned char pad21;
    unsigned char pad22;
    unsigned char pad23;
    float unk24;
};

float NiTimeController_GetStartTime(C* self)
{
    return self->unk24;
}

// @f4 0x140e91c40  gamebryo/corelibs/nimain/NiTimeController.inl:16
void NiTimeController_SetAnimType(uint64_t self, uint64_t eType)
{
    *reinterpret_cast<uint16_t*>(self + 0x10) = (*reinterpret_cast<const uint16_t*>(self + 0x10) & static_cast<uint16_t>(0xfffe));
    *reinterpret_cast<uint16_t*>(self + 0x10) = (*reinterpret_cast<const uint16_t*>(self + 0x10) | static_cast<uint16_t>(eType));
    const uint16_t value3 = *reinterpret_cast<const uint16_t*>(self + 0x10);
    if (!(static_cast<uint32_t>(eType) != 0)) {
        *reinterpret_cast<uint16_t*>(self + 0x10) = (static_cast<uint16_t>(static_cast<uint32_t>(value3)) | 8);
        return;
    }
    *reinterpret_cast<uint16_t*>(self + 0x10) = (static_cast<uint16_t>(static_cast<uint32_t>(value3)) & static_cast<uint16_t>(0xfff7));
    return;
}

// @f4 0x140e91c70  gamebryo/corelibs/nimain/niflags.h:33
// Merges bits into the 16-bit field at the start of the object: the masked-out
// bits of the third argument keep their old value, the second argument is shifted
// in by the fourth.
// src: reasoned name

class BitFieldMerge
{
public:
    BitFieldMerge* Merge(unsigned short value, unsigned short clear, unsigned char shift);

    unsigned short m_field;   // +0x00
};

BitFieldMerge* BitFieldMerge::Merge(unsigned short value, unsigned short clear, unsigned char shift)
{
    m_field = (unsigned short)((m_field & ~clear) | (value << shift));
    return this;
}

// @f4 0x140e91c90  gamebryo/corelibs/nimain/NiTimeController.h:48
struct NiTimeController {
    char unk00[0x10];
    unsigned short m_uFlags;  // 10
    NiTimeController* SetField(unsigned short value, unsigned short mask, unsigned char shift);
};

// src: reasoned; replaces the masked bits of the +0x10 flags with value << shift, returning the object. Name unknown.
NiTimeController* NiTimeController::SetField(unsigned short value, unsigned short mask, unsigned char shift)
{
    m_uFlags = (value << shift) | (m_uFlags & ~mask);
    return this;
}

// @f4 0x142aa9650  game/ai/BSSimpleScaleController.cpp:26
extern "C" {
void NiRTTI_ctor(void* a, const char* name, void* c);
extern uint8_t BSSimpleScaleController_ms_RTTI;
extern uint8_t NiTimeController_ms_RTTI;
}

// src: string BSSimpleScaleController; registers this Gamebryo type.
void RegisterType_BSSimpleScaleController()
{
    NiRTTI_ctor(&BSSimpleScaleController_ms_RTTI, "BSSimpleScaleController", &NiTimeController_ms_RTTI);
}
