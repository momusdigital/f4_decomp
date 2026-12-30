// Functions of gamebryo/corelibs/nimain/BSGeometry in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint3.h"
#include <intrin.h>
#include "MemoryManager.h"
#include <stdint.h>
#include "NiRefObject.h"
#include <xmmintrin.h>
#include "shared/NiBinaryStream.h"
#include "BSFixedString.h"
#include "NiObject.h"
#include "NiObjectNET.h"
#include "NiPointer.h"
#include "fields/BSGeometry.h"
#include "types/NiCamera.h"
#include "types/NiRTTI.h"
#include "types/NiNode.h"
#include "types/NiSwitchNode.h"
#include "types/BSFadeNode.h"
#include "types/BSMultiBoundNode.h"
#include "types/NiTriStrips.h"
#include "types/BSTriShape.h"
#include "types/BSDynamicTriShape.h"
#include "types/BSSegmentedTriShape.h"
#include "types/BSSubIndexTriShape.h"
#include "types/NiGeometry.h"
#include "types/NiTriBasedGeom.h"
#include "types/NiTriShape.h"
#include "types/NiParticles.h"
#include "types/NiParticleSystem.h"
#include "types/BSLines.h"
#include "types/bhkNPCollisionObject.h"
#include "types/NiCloningProcess.h"
#include "types/NiStream.h"
#include "types/NiObjectGroup.h"
#include "types/NiControllerManager.h"
#include "types/NiAlphaProperty.h"
#include "types/NiCullingProcess.h"
#include "types/NiUpdateData.h"
#include "types/NiProperty.h"
#include "types/NiShadeProperty.h"

// @f4 0x141bb0890  gamebryo/corelibs/nimain/BSGeometry.cpp:244
// src: PC_PDB_2019 0x141bb0890 (declaration types; members are read and written at byte offsets)

uint8_t* NiObject_CreateSharedClone(uint8_t*, uint8_t*);
void NiAVObject_CopyMembers(uint8_t*, uint8_t*, uint8_t*);

void BSGeometry_CopyMembers(uint8_t* self, uint8_t* pkDest, uint8_t* kCloning)
{
    uint8_t* v0;
    uint64_t t0;
    uint8_t* createSharedClone;
    uint64_t t2;
    int32_t interlockedDecrement;
    uint64_t t4;
    uint64_t t5;
    uint8_t* createSharedClone2;
    float t7;
    NiAVObject_CopyMembers(self, pkDest, kCloning);
    *(uint64_t *)&((fields::BSGeometry *)pkDest)->uiVertexDesc = *(uint64_t *)&((fields::BSGeometry *)self)->uiVertexDesc;
    t0 = *(uint64_t*)(self + 0x138);
    if ((t0 != (uint64_t)0)) {
        createSharedClone = NiObject_CreateSharedClone((uint8_t*)t0, kCloning);
        t2 = *(uint64_t*)(pkDest + 0x138);
        if ((t2 != (uint64_t)createSharedClone)) {
            if (((uint64_t)createSharedClone != (uint64_t)0)) {
                _InterlockedIncrement((long*)(createSharedClone + 0x8));
                v0 = createSharedClone;
            } else {
                v0 = 0;
            }
            *(uint64_t*)(pkDest + 0x138) = (uint64_t)v0;
            if ((t2 != (uint64_t)0)) {
                interlockedDecrement = _InterlockedDecrement((long*)((uint8_t*)(uint8_t*)t2 + 0x8));
                if ((interlockedDecrement == 0)) {
                    ((void (*)())*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)t2) + 0x8))();
                }
            }
        }
    }
    t4 = *(uint64_t*)(self + 0x130);
    if ((t4 != (uint64_t)0)) {
        t5 = *(uint64_t*)(pkDest);
        createSharedClone2 = NiObject_CreateSharedClone((uint8_t*)t4, kCloning);
        ((void (*)(uint8_t*, uint8_t*))*(uint8_t**)((uint8_t*)(uint8_t*)t5 + 0x150))(pkDest, createSharedClone2);
    }
    t7 = *(float *)&((fields::BSGeometry *)self)->kModelBound_m_iRadiusAsInt;
    *(uint32_t *)&((fields::BSGeometry *)pkDest)->kModelBound_m_kCenter_x = *(uint32_t *)&((fields::BSGeometry *)self)->kModelBound_m_kCenter_x;
    *(uint32_t *)&((fields::BSGeometry *)pkDest)->kModelBound_m_kCenter_y = *(uint32_t *)&((fields::BSGeometry *)self)->kModelBound_m_kCenter_y;
    *(uint32_t *)&((fields::BSGeometry *)pkDest)->kModelBound_m_kCenter_z = *(uint32_t *)&((fields::BSGeometry *)self)->kModelBound_m_kCenter_z;
    ((float*)(pkDest + 0x12c))[0] = t7;
}

// @f4 0x141bb0980  gamebryo/corelibs/nimain/BSGeometry.cpp:350
uint64_t NiAVObject_LoadBinary();
uint64_t NiBound_LoadBinary(uint64_t, uint64_t);
uint64_t NiStream_ReadLinkID(uint64_t);
class DispatchInterface141bb0980_56 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};

uint64_t BSGeometry_LoadBinary(uint64_t self, uint64_t kStream)
{
    NiAVObject_LoadBinary();
    NiBound_LoadBinary(self + 0x120, kStream);
    NiStream_ReadLinkID(kStream);
    NiStream_ReadLinkID(kStream);
    NiStream_ReadLinkID(kStream);
    const uint64_t value6 = *reinterpret_cast<const uint64_t*>(kStream + 0x398);
    const uint64_t callResult6 = reinterpret_cast<DispatchInterface141bb0980_56*>(value6)->Invoke(self + 0x150, 8);
    *reinterpret_cast<uint64_t*>(value6 + 0x8) = (*reinterpret_cast<const uint64_t*>(value6 + 0x8) + callResult6);
    return callResult6;
}

// @f4 0x141bb09f0  gamebryo/corelibs/nimain/BSGeometry.cpp:364
namespace ns_BSGeometry_LinkObject {
inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }

class BSGeometry;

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
    virtual void ProcessClone();
    virtual void PostLinkObject();
    virtual void StreamCanSkip();
    virtual void GetStreamableRTTI();
    virtual void GetBlockAllocationSize();
    virtual void GetGroup();
    virtual void SetGroup();
    virtual void IsNiControllerManager();
    virtual void Type();
    virtual void Update();
    virtual void AttachTo(BSGeometry* apGeometry);
    volatile long m_uiRefCount;     // 0x08
};

namespace BSSkin { class Instance : public NiObject {}; }

class NiStream
{
public:
    NiObject* GetObjectFromLinkID();
    virtual void Slot0();
    unsigned int uiStreamVersion;   // 0x08
};

class NiAVObject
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
    virtual void LinkObject(NiStream& kStream);
    char pad08[0x138 - 0x08];
};

class BSGeometry : public NiAVObject
{
public:
    NiObject* spProperty;           // 0x138
    void SetSkinInstance(BSSkin::Instance* apInstance);
    virtual void LinkObject(NiStream& kStream);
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
    virtual void SetProperty(NiObject* apProperty);
};

// src: PC_PDB_2019 0x141bb09f0
void BSGeometry::LinkObject(NiStream& kStream)
{
    NiAVObject::LinkObject(kStream);
    NiObject* skin = kStream.GetObjectFromLinkID();
    if (kStream.uiStreamVersion >= 0x70)
        SetSkinInstance(static_cast<BSSkin::Instance*>(skin));
    NiObject* spNew = kStream.GetObjectFromLinkID();
    if (spNew)
    {
        spNew->AttachTo(this);
        NiObject* old = spProperty;
        if (old != spNew)
        {
            _InterlockedIncrement(&spNew->m_uiRefCount);
            spProperty = spNew;
            if (old && AtomicDecrement(&old->m_uiRefCount) == 0)
                old->DeleteThis();
        }
    }
    SetProperty(kStream.GetObjectFromLinkID());
}
}   // namespace ns_BSGeometry_LinkObject

// @f4 0x141bb0aa0  gamebryo/corelibs/nimain/BSGeometry.cpp:391
namespace ns_BSGeometry_RegisterStreamables {
// Registers the geometry with the stream: its base class's objects, then its skin instance, shader property and
// effect state when present.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class NiRTTI;
class NiNode;
class NiSwitchNode;
class BSFadeNode;
class BSMultiBoundNode;
class BSGeometry;
class NiTriStrips;
class BSTriShape;
class BSDynamicTriShape;
class BSSegmentedTriShape;
class BSSubIndexTriShape;
class NiGeometry;
class NiTriBasedGeom;
class NiTriShape;
class NiParticles;
class NiParticleSystem;
class BSLines;
class NiLight;
class bhkNiCollisionObject;
class bhkBlendCollisionObject;
class bhkRigidBody;
class bhkLimitedHingeConstraint;
class bhkNPCollisionObject;
class NiCloningProcess;
class NiStream;

// Gamebryo's base object: its virtual slots 00-1F after CommonLibF4 NiObject.h and NiRefObject.h.
class NiObject
{
public:
    virtual ~NiObject();
    virtual void DeleteThis();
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
    virtual NiObject* CreateClone(NiCloningProcess& cloneData);
    virtual void LoadBinary(NiStream& stream);
    virtual void LinkObject(NiStream& stream);
    virtual bool RegisterStreamables(NiStream& stream);
    virtual void SaveBinary(NiStream& stream);
    virtual bool IsEqual(NiObject* object);

    unsigned char unknown008[0x8];
};

class NiAVObject : public NiObject
{
public:
    bool NiAVObject_RegisterStreamables(NiStream& stream);   // NiAVObject::RegisterStreamables, the base class's own
};

// src: RTTI (BSGeometry); fields after F4SE BSGeometry.h.
class BSGeometry : public NiAVObject
{
public:
    bool BSGeometry_RegisterStreamables(NiStream& stream);

    unsigned char unknown010[0x120];
    NiObject* effectState;
    NiObject* shaderProperty;
    NiObject* skinInstance;
};

bool BSGeometry::BSGeometry_RegisterStreamables(NiStream& kStream)
{
    if (!NiAVObject::NiAVObject_RegisterStreamables(kStream))
        return false;
    if (skinInstance)
        skinInstance->RegisterStreamables(kStream);
    if (shaderProperty)
        shaderProperty->RegisterStreamables(kStream);
    if (effectState)
        effectState->RegisterStreamables(kStream);
    return true;
}
}   // namespace ns_BSGeometry_RegisterStreamables

// @f4 0x141bb0b20  gamebryo/corelibs/nimain/BSGeometry.cpp:416
uint64_t NiAVObject_SaveBinary();
uint64_t NiBound_SaveBinary(uint64_t, uint64_t);
class DispatchInterface141bb0b20_31 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};
class DispatchInterface141bb0b20_41 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};
class DispatchInterface141bb0b20_51 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};
class DispatchInterface141bb0b20_6e {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};

uint64_t BSGeometry_SaveBinary(uint64_t self, uint64_t kStream)
{
    NiAVObject_SaveBinary();
    NiBound_SaveBinary(self + 0x120, kStream);
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(self + 0x140);
    reinterpret_cast<DispatchInterface141bb0b20_31*>(kStream)->Invoke(value4);
    const uint64_t value7 = *reinterpret_cast<const uint64_t*>(self + 0x138);
    reinterpret_cast<DispatchInterface141bb0b20_41*>(kStream)->Invoke(value7);
    const uint64_t value10 = *reinterpret_cast<const uint64_t*>(self + 0x130);
    reinterpret_cast<DispatchInterface141bb0b20_51*>(kStream)->Invoke(value10);
    const uint64_t value12 = *reinterpret_cast<const uint64_t*>(kStream + 0x3a0);
    const uint64_t callResult6 = reinterpret_cast<DispatchInterface141bb0b20_6e*>(value12)->Invoke(self + 0x150, 8);
    *reinterpret_cast<uint64_t*>(value12 + 0x8) = (*reinterpret_cast<const uint64_t*>(value12 + 0x8) + callResult6);
    return callResult6;
}

// @f4 0x141bb0bb0  gamebryo/corelibs/nimain/BSGeometry.cpp:430
class BSGeometry;

bool BSGeometry_IsEqual(const BSGeometry*)
{
    return false;
}

// @f4 0x141bb0bc0  gamebryo/corelibs/nimain/BSGeometry.cpp:61
namespace ns_BSGeometry_ctor {
// src: PC_PDB_2019 0x141bb0bc0

extern float NiPoint3_ZERO;
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;


class NiAVObject
{
public:
	virtual void vf000();
	unsigned long long unk8;
	unsigned long long unk10;
	unsigned long long unk18;
	unsigned long long unk20;
	unsigned long long unk28;
	unsigned long long unk30;
	unsigned long long unk38;
	unsigned long long unk40;
	unsigned long long unk48;
	unsigned long long unk50;
	unsigned long long unk58;
	unsigned long long unk60;
	unsigned long long unk68;
	unsigned long long unk70;
	unsigned long long unk78;
	unsigned long long unk80;
	unsigned long long unk88;
	unsigned long long unk90;
	unsigned long long unk98;
	unsigned long long unka0;
	unsigned long long unka8;
	unsigned long long unkb0;
	unsigned long long unkb8;
	unsigned long long unkc0;
	unsigned long long unkc8;
	unsigned long long unkd0;
	unsigned long long unkd8;
	unsigned long long unke0;
	unsigned long long unke8;
	unsigned long long unkf0;
	unsigned long long unkf8;
	unsigned long long unk100;
	unsigned long long unk108;
	unsigned long long unk110;
	unsigned long long unk118;

protected:
	NiAVObject();
};

struct NiBound
{
	float center0;
	float center1;
	float center2;
	float radius;
};

template <class T> class NiPointer
{
public:
	T* m_pObject;
};

class BSGeometry : public NiAVObject
{
public:
	BSGeometry();

	NiBound kModelBound;  // 120
	NiPointer<NiRefObject> spProperties[2];  // 130
	NiPointer<NiRefObject> spSkinInstance;  // 140
	void* pRendererData;  // 148
	unsigned long long uiVertexDesc;  // 150
	unsigned char ucType;  // 158
	bool bRegistered;  // 159
};

BSGeometry::BSGeometry()
{
	kModelBound.center0 = NiPoint3_ZERO;
	kModelBound.center1 = NiPoint3_ZERO_y;
	kModelBound.center2 = NiPoint3_ZERO_z;
	float& radius = kModelBound.radius;
	radius = 0;
	spProperties[0].m_pObject = 0;
	NiRefObject*& second = spProperties[1].m_pObject;
	second = 0;
	spSkinInstance.m_pObject = 0;
	pRendererData = 0;
	uiVertexDesc = 0;
	ucType = 0;
	bRegistered = false;
	NiRefObject* p1 = spProperties[1].m_pObject;
	if (p1) {
		spProperties[1].m_pObject = 0;
		p1->DecRefCount();
	}
	NiRefObject* p0 = spProperties[0].m_pObject;
	if (p0) {
		spProperties[0].m_pObject = 0;
		p0->DecRefCount();
	}
}
}   // namespace ns_BSGeometry_ctor

// @f4 0x141bb0d20  gamebryo/corelibs/nimain/BSGeometry.cpp:100
// Stand-in for BSGeometry.
struct Geometry141bb0d20 {
    char pad000[0x108];
    uint64_t flags;      // 108
    char pad110[0x30];
    void* skinInstance;  // 140

    void BSGeometry_SetSelectiveUpdateFlags(bool* first, bool* second, bool* third);
};
// NiAVObject's implementation of this slot.
void NiAVObject_SetSelectiveUpdateFlags(Geometry141bb0d20* object, bool* first, bool* second, bool* third);

// src: RTTI - BSGeometry, virtual function slot 47: the base behaviour, then for skinned geometry set flag bits
// 4 and 2, *first = true and *third = false.
void Geometry141bb0d20::BSGeometry_SetSelectiveUpdateFlags(bool* first, bool* second, bool* third)
{
    NiAVObject_SetSelectiveUpdateFlags(this, first, second, third);
    if (skinInstance != NULL)
    {
        flags |= 4;
        *first = true;
        flags |= 2;
        *third = false;
    }
}

// @f4 0x141bb0d80  gamebryo/corelibs/nimain/BSGeometry.cpp:119
struct ParticleTraversal {
    char base[0x10];
    uint32_t flags;
    uint32_t count;
};

struct ParticleProperty {
    char base[0x30];
    uint64_t flags;
};

class ParticleObject {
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
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot40();
    virtual void Slot41();
    virtual void Slot42();
    virtual void Slot43();
    virtual void Slot44();
    virtual void Slot45();
    virtual void Slot46();
    virtual void Slot47();
    virtual void Slot48();
    virtual void Slot49();
    virtual void Slot50();
    virtual void Slot51();
    virtual void Slot52();
    virtual void Slot53();
    virtual void Slot54();
    virtual void Slot55();
    virtual void Slot56();
    virtual void Slot57();
    virtual void Traverse(ParticleTraversal* traversal);

    char base[0x130];
    ParticleProperty* property;
};

extern void NiAVObject_UpdateDownwardPass(ParticleObject*, ParticleTraversal*);

void BSGeometry_UpdateDownwardPass(ParticleObject* object, ParticleTraversal* traversal)
{
    ++traversal->count;
    NiAVObject_UpdateDownwardPass(object, traversal);

    if (traversal->flags & 1)
        object->Traverse(traversal);

    ParticleProperty* property = object->property;
    if (property && (property->flags & (UINT64_C(1) << 62)) > 0)
        traversal->flags |= 0x200000;
}

// @f4 0x141bb0df0  gamebryo/corelibs/nimain/BSGeometry.cpp:133
namespace ns_BSGeometry_UpdateSelectedDownwardPass {
// src: PC_PDB_2019 0x141bb0df0
// Partial layouts; virtual declarations preserve the inherited slot order.
class BSGeometry;
class NiLight;
class bhkNiCollisionObject;
class bhkBlendCollisionObject;
class bhkRigidBody;
class bhkLimitedHingeConstraint;
class PerformOpFunc;


template <class T, class Owner>
class NiTFlags {
public:
    bool GetBit(T mask) const { return (Flags & mask) != 0; }
    T Flags;
};

template <class T>
class NiPointer {
public:
    T* m_pObject;
};



class NiAVObject : public NiObjectNET {
public:
    virtual void UpdateControllers(NiUpdateData&);
    virtual void PerformOp(PerformOpFunc&);
    virtual void AttachProperty(NiAlphaProperty*);
    virtual void SetMaterialNeedsUpdate(bool);
    virtual void SetDefaultMaterialNeedsUpdateFlag(bool);
    virtual void SetAppCulled(bool);
    virtual NiAVObject* GetObjectByName(const BSFixedString&);
    virtual void SetSelectiveUpdateFlags(bool&, bool, bool&);
    virtual void UpdateDownwardPass(NiUpdateData&, unsigned int);
    virtual void UpdateSelectedDownwardPass(NiUpdateData&, unsigned int);
    virtual void UpdateRigidDownwardPass(NiUpdateData&, unsigned int);
    virtual void UpdateWorldBound();
    virtual void UpdateWorldData(NiUpdateData*);
    virtual void UpdateTransformAndBounds(NiUpdateData&);
    virtual void UpdateTransforms(NiUpdateData&);
    virtual void PreAttachUpdate(NiNode*, NiUpdateData&);
    virtual void PostAttachUpdate();
    virtual void OnVisible(NiCullingProcess&);

    unsigned char parentThroughCollisionObject[0xe0];
    NiTFlags<uint64_t, NiAVObject> m_uFlags;
    unsigned char userDataThroughLODLevels[0x10];
};

class BSShaderProperty : public NiShadeProperty {
public:
    enum EShaderPropertyFlag { BSSP_FLAG_EFFECT_LIGHTING = 62 };
    float fAlpha;
    int iLastRenderPassState;
    uint64_t ulFlags;
};

class BSGeometry : public NiAVObject {
public:
    virtual void UpdateSelectedDownwardPass(NiUpdateData& UpdateData, unsigned int uFlags);
    virtual void UpdatePropertyControllers(NiUpdateData& UpdateData);
    unsigned char modelBound[0x10];
    NiPointer<NiProperty> spProperties[2];
};

void BSGeometry::UpdateSelectedDownwardPass(NiUpdateData& UpdateData, unsigned int uFlags)
{
    ++UpdateData.RenderObjects;
    NiAVObject::UpdateSelectedDownwardPass(UpdateData, uFlags);
    if (m_uFlags.GetBit(8))
        UpdatePropertyControllers(UpdateData);

    BSShaderProperty* shader = static_cast<BSShaderProperty*>(spProperties[1].m_pObject);
    if (shader && (shader->ulFlags & (uint64_t(1) << BSShaderProperty::BSSP_FLAG_EFFECT_LIGHTING)) > 0)
        UpdateData.Flags |= 0x200000;
}
}   // namespace ns_BSGeometry_UpdateSelectedDownwardPass

// @f4 0x141bb0e60  gamebryo/corelibs/nimain/BSGeometry.cpp:148
namespace ns_BSGeometry_UpdateRigidDownwardPass {
// src: PC_PDB_2019 0x141bb0e60
// Partial layouts; virtual declarations preserve the inherited slot order.
class BSGeometry;
class NiLight;
class bhkNiCollisionObject;
class bhkBlendCollisionObject;
class bhkRigidBody;
class bhkLimitedHingeConstraint;
class PerformOpFunc;


template <class T, class Owner>
class NiTFlags {
public:
    bool GetBit(T mask) const { return (Flags & mask) != 0; }
    T Flags;
};

template <class T>
class NiPointer {
public:
    T* m_pObject;
};



class NiAVObject : public NiObjectNET {
public:
    virtual void UpdateControllers(NiUpdateData&);
    virtual void PerformOp(PerformOpFunc&);
    virtual void AttachProperty(NiAlphaProperty*);
    virtual void SetMaterialNeedsUpdate(bool);
    virtual void SetDefaultMaterialNeedsUpdateFlag(bool);
    virtual void SetAppCulled(bool);
    virtual NiAVObject* GetObjectByName(const BSFixedString&);
    virtual void SetSelectiveUpdateFlags(bool&, bool, bool&);
    virtual void UpdateDownwardPass(NiUpdateData&, unsigned int);
    virtual void UpdateSelectedDownwardPass(NiUpdateData&, unsigned int);
    virtual void UpdateRigidDownwardPass(NiUpdateData&, unsigned int);
    virtual void UpdateWorldBound();
    virtual void UpdateWorldData(NiUpdateData*);
    virtual void UpdateTransformAndBounds(NiUpdateData&);
    virtual void UpdateTransforms(NiUpdateData&);
    virtual void PreAttachUpdate(NiNode*, NiUpdateData&);
    virtual void PostAttachUpdate();
    virtual void OnVisible(NiCullingProcess&);

    uint64_t m_pkParent; uint64_t field30; uint64_t field38; uint64_t field40; uint64_t field48; uint64_t field50; uint64_t field58; uint64_t field60; uint64_t field68; uint64_t field70; uint64_t field78; uint64_t field80; uint64_t field88; uint64_t field90; uint64_t field98; uint64_t fielda0; uint64_t fielda8; uint64_t fieldb0; uint64_t fieldb8; uint64_t fieldc0; uint64_t fieldc8; uint64_t fieldd0; uint64_t fieldd8; uint64_t fielde0; uint64_t fielde8; uint64_t fieldf0; uint64_t fieldf8; uint64_t field100;
    NiTFlags<uint64_t, NiAVObject> m_uFlags;
    uint64_t field110,field118;
};

class BSShaderProperty : public NiShadeProperty {
public:
    enum EShaderPropertyFlag { BSSP_FLAG_EFFECT_LIGHTING = 62 };
    float fAlpha;
    int iLastRenderPassState;
    uint64_t ulFlags;
};

class BSGeometry : public NiAVObject {
public:
    virtual void UpdateRigidDownwardPass(NiUpdateData& UpdateData, unsigned int uFlags);
    virtual void UpdatePropertyControllers(NiUpdateData& UpdateData);
    struct Bound {float x,y,z,radius;} modelBound;
    NiPointer<NiProperty> spProperties[2];
};

void BSGeometry::UpdateRigidDownwardPass(NiUpdateData& UpdateData, unsigned int uFlags)
{
    ++UpdateData.RenderObjects;
    NiAVObject::UpdateSelectedDownwardPass(UpdateData, uFlags);
    if (m_uFlags.GetBit(8))
        UpdatePropertyControllers(UpdateData);

    BSShaderProperty* shader = static_cast<BSShaderProperty*>(spProperties[1].m_pObject);
    if (shader && (shader->ulFlags & (uint64_t(1) << BSShaderProperty::BSSP_FLAG_EFFECT_LIGHTING)) > 0)
        UpdateData.Flags |= 0x200000;
}
}   // namespace ns_BSGeometry_UpdateRigidDownwardPass

// @f4 0x141bb0ed0  gamebryo/corelibs/nimain/BSGeometry.cpp:173
namespace ns_BSGeometry_UpdatePropertyControllers {
struct BSGeometry;
class NiProperty;
class Type2_130;

struct BSGeometry
{
	char pad00[0x108];
	unsigned __int64 m_uFlags;
	char pad110[0x20];
	Type2_130* p130;
	NiProperty* p138;
};

class NiProperty
{

public:
	virtual void V0();
	virtual void DeleteThis();
	virtual void GetRTTI();
	virtual void V3();
	virtual void V4();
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
	virtual void Type();
	virtual void Update();
	char pad08[0x10];
	unsigned __int64 m_spControllers;
};

class Type2_130
{

public:
	virtual void V0();
	virtual void DeleteThis();
	virtual void GetRTTI();
	virtual void V3();
	virtual void V4();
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
	virtual void Type();
	virtual void Update(unsigned __int64);
	char pad08[0x10];
	unsigned __int64 u18;
};

void BSGeometry_UpdatePropertyControllers(BSGeometry* apThis, unsigned __int64 UpdateData)
{
	if (((unsigned char)(apThis->m_uFlags >> 0x2e) & 1))
	{
	NiProperty* p1382 = apThis->p138;
	if (p1382)
	{
	if (p1382->m_spControllers)
	{
	p1382->Update();
	}
	}
	Type2_130* p1302 = apThis->p130;
	if (p1302)
	{
	if (p1302->u18)
	{
	p1302->Update(UpdateData);
	}
	}
	}
}
}   // namespace ns_BSGeometry_UpdatePropertyControllers

// @f4 0x141bb1240  gamebryo/corelibs/nimain/BSGeometry.cpp:259
namespace ns_BSGeometry_ProcessClone {
class NiObject;
class NiCloningProcess;
class BSGeometry;

namespace BSCRC32 {
    void GenerateCRC(unsigned int& arCRC, unsigned __int64 auiData, unsigned int auiSeed);
}

// The engine's hash map (BSTScatterTable): buckets of { key, value, next }, chains end at a sentinel.
// src: PC_PDB_2019 (class name).  Reasoned layout of the members used here.
template <class K, class V>
class BSTHashMap {
public:
    struct Entry {
        K key;
        V value;
        Entry* pNext;
    };

    bool GetAt(K akKey, V& arValue) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, reinterpret_cast<unsigned __int64>(akKey), 0);
        Entry* pFound = nullptr;
        if (pEntries) {
            Entry* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            const bool bHasChain = pEntry && pEntry->pNext;
            if (bHasChain) {
                do {
                    if (pEntry->key == akKey) {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pSentinel);
            }
        }
        const bool bFound = pFound != nullptr;
        if (bFound) {
            arValue = pFound->value;
        }
        return bFound;
    }

    uint64_t uiUnk00;
    unsigned int uiSize;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiLastFree;
    Entry* pSentinel;
    void* pAllocator;
    Entry* pEntries;
};

// src: PC_PDB_2019 (class and member names)
class NiCloningProcess {
public:
    BSTHashMap<NiObject*, NiObject*> m_kCloneMap;
};

// src: PC_PDB_2019 (class name).  Only the slots this function calls are named (RTTI casts).
class NiObject {
public:
    virtual ~NiObject();
    virtual void DeleteThis();
    virtual void VirtualFunction02();
    virtual void VirtualFunction03();
    virtual NiNode* IsNode();               // slot 4
    virtual void VirtualFunction05();
    virtual void VirtualFunction06();
    virtual void VirtualFunction07();
    virtual BSGeometry* IsGeometry();       // slot 8
    virtual void VirtualFunction09();
    virtual void VirtualFunction10();
    virtual void VirtualFunction11();
    virtual void VirtualFunction12();
    virtual void VirtualFunction13();
    virtual void VirtualFunction14();
    virtual void VirtualFunction15();
    virtual void VirtualFunction16();
    virtual void VirtualFunction17();
    virtual void VirtualFunction18();
    virtual void VirtualFunction19();
    virtual void VirtualFunction20();
    virtual void VirtualFunction21();
    virtual void VirtualFunction22();
    virtual void VirtualFunction23();
    virtual void VirtualFunction24();
    virtual void VirtualFunction25();
    virtual NiObject* CreateClone(NiCloningProcess& kCloning);   // slot 26
    virtual void VirtualFunction27();
    virtual void VirtualFunction28();
    virtual void VirtualFunction29();
    virtual void VirtualFunction30();
    virtual void VirtualFunction31();
    virtual void ProcessClone(NiCloningProcess& kCloning);   // slot 32
    virtual void VirtualFunction33();
    virtual void VirtualFunction34();
    virtual void VirtualFunction35();
    virtual void VirtualFunction36();
    virtual void VirtualFunction37();
    virtual void VirtualFunction38();
    virtual void VirtualFunction39();
    virtual void VirtualFunction40();
    virtual void VirtualFunction41();
    virtual void PostLinkObject(NiObject* apObject);   // slot 42 (reasoned name)

    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    void DecRefCount()
    {
        if (_InterlockedDecrement(&m_uiRefCount) == 0) {
            DeleteThis();
        }
    }

    volatile long m_uiRefCount;
};

// src: PC_PDB_2019 (class name)
template <class T>
class NiPointer {
public:
    NiPointer(T* pObject = nullptr) : m_pObject(pObject)
    {
        if (m_pObject) {
            m_pObject->IncRefCount();
        }
    }
    ~NiPointer()
    {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }
    NiPointer& operator=(const NiPointer& kPtr)
    {
        if (m_pObject != kPtr.m_pObject) {
            if (kPtr.m_pObject) {
                kPtr.m_pObject->IncRefCount();
            }
            T* pOld = m_pObject;
            m_pObject = kPtr.m_pObject;
            if (pOld) {
                pOld->DecRefCount();
            }
        }
        return *this;
    }

    T* m_pObject;
};

namespace BSSkin {
    class Instance : public NiObject {
    };
}

class NiProperty : public NiObject {
};

// src: PC_PDB_2019 (class name)
class NiAVObject : public NiObject {
public:
    void ProcessClone(NiCloningProcess& kCloning);
};

// src: PC_PDB_2019 (class and member names)
class BSGeometry : public NiAVObject {
public:
    void ProcessClone(NiCloningProcess& kCloning);
    void SetSkinInstance(BSSkin::Instance* apSkinInstance);

    uint8_t unk10[0x130 - 0x10];
    NiPointer<NiProperty> spProperties[2];
    NiPointer<BSSkin::Instance> spSkinInstance;
};

// src: PC_PDB_2019 0x141bb1240
void BSGeometry::ProcessClone(NiCloningProcess& kCloning)
{
    NiAVObject::ProcessClone(kCloning);

    NiObject* pkClone = nullptr;
    kCloning.m_kCloneMap.GetAt(this, pkClone);
    BSGeometry* pkDest = static_cast<BSGeometry*>(pkClone);

    BSSkin::Instance* pkSkin = spSkinInstance.m_pObject;
    if (pkSkin) {
        NiObject* pkSkinClone = nullptr;
        if (kCloning.m_kCloneMap.GetAt(pkSkin, pkSkinClone)) {
            pkDest->SetSkinInstance(static_cast<BSSkin::Instance*>(pkSkinClone));
        } else {
            pkDest->SetSkinInstance(static_cast<BSSkin::Instance*>(spSkinInstance.m_pObject->CreateClone(kCloning)));
            spSkinInstance.m_pObject->ProcessClone(kCloning);
        }
    }

    if (pkDest->spProperties[1].m_pObject) {
        pkDest->spProperties[1].m_pObject->PostLinkObject(this);
    }
}
}   // namespace ns_BSGeometry_ProcessClone

// @f4 0x141bb13a0  gamebryo/corelibs/nimain/BSGeometry.cpp:294
namespace ns_BSGeometry_PostLinkObject {
struct GeometryData;

struct GeometryProperty
{
    const void* dispatch;
    uint32_t references;
    uint32_t propertyFlags;
    const void* controller;
    const void* renderData;
};

struct NiStream
{
    const void* dispatch;
    uint32_t m_BSStreamHeader_uiVersion;
};

struct BSGeometry
{
    uint8_t sceneObjectState[0x108];
    uint64_t flags;
    uintptr_t rendererState;
    uintptr_t vertexDescription;
    uintptr_t boundsState;
    uintptr_t geometryState;
    GeometryProperty* properties[2];
    GeometryData* legacyData;

    void PostLinkObject(NiStream& stream);
};

void NiObjectNET_PostLinkObject(BSGeometry* geometry, NiStream& stream);
void BSGeometry_SetSkinInstance(BSGeometry* geometry, GeometryData* data);

void BSGeometry::PostLinkObject(NiStream& kStream)
{
    NiObjectNET_PostLinkObject(this, kStream);
    if (legacyData && kStream.m_BSStreamHeader_uiVersion < 0x70)
        BSGeometry_SetSkinInstance(this, 0);

    const uint64_t hasPropertyRenderData = 1ULL << 46;
    GeometryProperty* property = properties[1];
    if (property && property->renderData)
        flags |= hasPropertyRenderData;
    property = properties[0];
    if (property && property->renderData)
        flags |= hasPropertyRenderData;
}
}   // namespace ns_BSGeometry_PostLinkObject

// @f4 0x141bb1420  gamebryo/corelibs/nimain/BSGeometry.cpp:166
namespace ns_BSGeometry_UpdateTransforms {
class BSGeometry;


class BSGeometry
{

public:
	virtual void V0();
	virtual void DeleteThis();
	virtual void GetRTTI();
	virtual void V3();
	virtual void V4();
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
};

void NiAVObject_UpdateTransforms();

void BSGeometry_UpdateTransforms(BSGeometry* apThis, NiUpdateData& arData)
{
	++arData.RenderObjects;
	NiAVObject_UpdateTransforms();
	apThis->UpdateWorldBound();
}
}   // namespace ns_BSGeometry_UpdateTransforms

// @f4 0x141bb1450  gamebryo/corelibs/nimain/BSGeometry.cpp:532
uint64_t NiAVObject_UpdateWorldData();

void BSGeometry_UpdateWorldData(uint64_t self)
{
    NiAVObject_UpdateWorldData();
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(self + 0x138);
    if (value2 == 0) {
        return;
    }
    *reinterpret_cast<uint64_t*>(value2 + 0x30) = (*reinterpret_cast<const uint64_t*>(value2 + 0x30) | 0x8000000000ULL);
    return;
}

// @f4 0x141bb1490  gamebryo/corelibs/nimain/BSGeometry.cpp:513
class BSGeometry;

BSGeometry* BSGeometry_IsGeometry(BSGeometry* self)
{
    return self;
}

// @f4 0x141bb14a0  gamebryo/corelibs/nimain/BSGeometry.cpp:517
class BSGeometry;

int BSGeometry_IsBSCombinedTriShape(const BSGeometry*)
{
    return 0;
}

// @f4 0x141bb14b0  gamebryo/corelibs/nimain/BSGeometry.cpp:521
class BSGeometry;

int BSGeometry_IsBSMergeInstancedTriShape(const BSGeometry*)
{
    return 0;
}

// @f4 0x141bb14c0  gamebryo/corelibs/nimain/BSGeometry.cpp:90
namespace ns_BSGeometry_SetSkinInstance {


class NiPoint4 {
public:
    NiPoint4& operator=(const NiPoint4& arPt)
    {
        Set(arPt.x, arPt.y, arPt.z, arPt.w);
        return *this;
    }
    void Set(float fX, float fY, float fZ, float fW)
    {
        x = fX;
        y = fY;
        z = fZ;
        w = fW;
    }

    float x;
    float y;
    float z;
    float w;
};

class NiMatrix3 {
public:
    NiPoint4 entry[3];
};

class NiTransform {
public:
    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};

namespace BSSkin {
class Instance : public NiRefObject {};
}

class BSGeometry {
public:
    void SetSkinInstance(BSSkin::Instance* apSkinInstance);

    void* vtable;
    uint8_t objectData[0x28];
    NiTransform m_kLocal;
    uint8_t avObjectData[0xd0];
    NiPointer<BSSkin::Instance> spSkinInstance;
};

// NiTransform::IDENTITY
extern const NiTransform NiTransform_IDENTITY;

// Sets the skin instance; a skinned geometry's local transform is the identity.  src: PC_PDB_2019 0x141bb14c0
void BSGeometry::SetSkinInstance(BSSkin::Instance* apSkinInstance)
{
    spSkinInstance = apSkinInstance;
    if (spSkinInstance)
        m_kLocal = NiTransform_IDENTITY;
}
}   // namespace ns_BSGeometry_SetSkinInstance

// @f4 0x141bb15e0  gamebryo/corelibs/nimain/BSGeometry.cpp:442
// The object whose two slots are updated.  src: reasoned name
struct HandleHolder {
    char pad00[0x148];
    void* handle;   // +0x148
    void* source;   // +0x150
};

// Stores the handle and, when present, the pointer it carries.  src: reasoned name
void BSGeometry_SetRendererData(HandleHolder* self, void* handle)
{
    self->handle = handle;

    if (handle != NULL)
        self->source = *reinterpret_cast<void**>(handle);
}

// @f4 0x141bb1600  gamebryo/corelibs/nimain/BSGeometry.cpp:460
// Reasoned: sets the value at 0x150 and mirrors it into the optional slot at 0x148.
struct BSGeometry_SetVertexDesc_Object
{
    void BSGeometry_SetVertexDesc(void* value);

    uint8_t unk000[0x148];
    void**  mirror; // 0x148
    void*   value;  // 0x150
};

void BSGeometry_SetVertexDesc_Object::BSGeometry_SetVertexDesc(void* v)
{
    void** m = mirror;
    value = v;
    if (m)
        *m = v;
}

// @f4 0x141bb1620  gamebryo/corelibs/nimain/BSGeometry.cpp:475
struct Obj {
    char pad[0x148];
    void** primary;
    void* fallback;
};

void* BSGeometry_GetVertexDesc(Obj* self)
{
    if (self->primary)
        return *self->primary;
    return self->fallback;
}

// @f4 0x141bb1640  gamebryo/corelibs/nimain/BSGeometry.cpp:43
namespace ns_BSGeometry_ctor_uint64 {
// src: PC_PDB_2019 0x141bb1640 (declaration types; members are read and written at byte offsets)

extern float NiPoint3_ZERO;
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;
extern uint8_t BSGeometry_vftable[];
uint8_t* NiAVObject_ctor(uint8_t*);

struct Vol_138_uint64_t
{
    uint8_t pad0[0x138];
    uint64_t volatile f;
};

uint64_t BSGeometry_ctor_uint64(uint64_t self, uint64_t apRendererData, uint64_t auiVertexDesc)
{
    uint64_t t0;
    int32_t interlockedDecrement;
    uint64_t t2;
    int32_t interlockedDecrement2;
    NiAVObject_ctor((uint8_t*)self);
    *(uint64_t*)((uint8_t*)(uint8_t*)self) = (uint64_t)BSGeometry_vftable;
    *(float*)((uint8_t*)(uint8_t*)self + 0x120) = NiPoint3_ZERO;
    *(float*)((uint8_t*)(uint8_t*)self + 0x124) = NiPoint3_ZERO_y;
    ((float*)((uint8_t*)(uint8_t*)self + 0x128))[0] = NiPoint3_ZERO_z;
    *(uint32_t*)((uint8_t*)(uint8_t*)self + 0x12c) = 0;
    *(uint64_t*)((uint8_t*)(uint8_t*)self + 0x130) = (uint64_t)0;
    ((Vol_138_uint64_t*)((uint8_t*)(uint8_t*)self))->f = (uint64_t)0;
    *(uint64_t*)((uint8_t*)(uint8_t*)self + 0x140) = (uint64_t)0;
    *(uint64_t*)((uint8_t*)(uint8_t*)self + 0x148) = apRendererData;
    *(uint64_t*)((uint8_t*)(uint8_t*)self + 0x150) = auiVertexDesc;
    ((uint8_t*)((uint8_t*)(uint8_t*)self + 0x159))[0] = (uint8_t)0x0;
    t0 = ((Vol_138_uint64_t*)((uint8_t*)(uint8_t*)self))->f;
    if ((t0 != (uint64_t)0)) {
        ((Vol_138_uint64_t*)((uint8_t*)(uint8_t*)self))->f = (uint64_t)0;
        interlockedDecrement = _InterlockedDecrement((long*)((uint8_t*)(uint8_t*)t0 + 0x8));
        if ((interlockedDecrement == 0)) {
            ((void (*)(uint64_t))*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)t0) + 0x8))(t0);
        }
    }
    t2 = *(uint64_t*)((uint8_t*)(uint8_t*)self + 0x130);
    if ((t2 != (uint64_t)0)) {
        *(uint64_t*)((uint8_t*)(uint8_t*)self + 0x130) = (uint64_t)0;
        interlockedDecrement2 = _InterlockedDecrement((long*)((uint8_t*)(uint8_t*)t2 + 0x8));
        if ((interlockedDecrement2 == 0)) {
            ((void (*)(uint64_t))*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)t2) + 0x8))(t2);
        }
    }
    return self;
}
}   // namespace ns_BSGeometry_ctor_uint64

// @f4 0x141bb1730  gamebryo/corelibs/nisystem/nibinaryloadsave.h:36
namespace ns_NiBinaryStreamLoad_unsigned_int64 {

// Raw-byte stream helpers.  src: modding community (Buffout 4 PDB)
template <class T>
void NiBinaryStreamSave(NiBinaryStream& stream, T* values, uint32_t count)
{
    uint32_t elementSize = sizeof(T);
    stream.Write(values, count * elementSize);
}

template <class T>
void NiBinaryStreamLoad(NiBinaryStream& is, T* apValue, uint32_t auiNumEls)
{
    is.Read(apValue, auiNumEls * sizeof(T));
}

template <class T>
void NiStreamSaveBinary(NiStream& stream, T* values, uint32_t count)
{
    NiBinaryStreamSave(*stream.output, values, count);
}

template <class T>
void NiStreamLoadBinary(NiStream& stream, T* values, uint32_t count)
{
    NiBinaryStreamLoad(*stream.input, values, count);
}

template <class T>
void NiStreamSaveBinary(NiStream& stream, T& value)
{
    NiBinaryStreamSave(*stream.output, &value, 1);
}

template <class T>
void NiStreamLoadBinary(NiStream& stream, T& value)
{
    NiBinaryStreamLoad(*stream.input, &value, 1);
}

// Reads count values as raw bytes.  src: modding community (Buffout 4 PDB)
template <>
void NiBinaryStreamLoad<uint64_t>(NiBinaryStream& stream, uint64_t* values, uint32_t count)
{
    stream.Read(values, count * sizeof(uint64_t));
}
}   // namespace ns_NiBinaryStreamLoad_unsigned_int64

// @f4 0x141bb1750  gamebryo/corelibs/nisystem/nibinaryloadsave.h:92
namespace ns_NiBinaryStreamSave_unsigned_int64 {
// permuter: matched under flags: /O2 /GS- /MD /GR /fp:fast

struct NiBinaryStream {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Seek();
    virtual void GetPosition();
    virtual void GetBufferInfo();
    virtual void DoRead();
    virtual uint64_t Write(const void* buffer, uint32_t bytes);

    uint64_t currentPos;
};

void NiBinaryStreamSave_unsigned_int64(NiBinaryStream* __restrict os, const uint64_t* pValue, unsigned int uiNumEls) {
    auto pVtbl = *(uint64_t**)os;
auto result = ((uint64_t (__fastcall*)(NiBinaryStream*, const void*, uint64_t))pVtbl[0x6])(os, pValue, 8u * uiNumEls);
os->currentPos += result;
}
}   // namespace ns_NiBinaryStreamSave_unsigned_int64

// @f4 0x141bb1780  gamebryo/corelibs/nimain/NiStream.inl:22
// NiStreamLoadBinary_unsigned_int64: writes 8 bytes from the given buffer to the stream at +0x398 (its virtual function 5) and moves the
// stream's position on by what was written.
// src: reasoned (name unknown)

class Stream {
public:
    virtual void   Unk00();
    virtual void   Unk01();
    virtual void   Unk02();
    virtual void   Unk03();
    virtual void   Unk04();
    virtual size_t Write(const void* a_data, uint32_t a_size);  // 28

    uint64_t position;  // 08
};

struct Object {
    void NiStreamLoadBinary_unsigned_int64(const void* a_data);

    uint64_t unk000;  // 000
    uint64_t unk008;  // 008
    uint64_t unk010;  // 010
    uint64_t unk018;  // 018
    uint64_t unk020;  // 020
    uint64_t unk028;  // 028
    uint64_t unk030;  // 030
    uint64_t unk038;  // 038
    uint64_t unk040;  // 040
    uint64_t unk048;  // 048
    uint64_t unk050;  // 050
    uint64_t unk058;  // 058
    uint64_t unk060;  // 060
    uint64_t unk068;  // 068
    uint64_t unk070;  // 070
    uint64_t unk078;  // 078
    uint64_t unk080;  // 080
    uint64_t unk088;  // 088
    uint64_t unk090;  // 090
    uint64_t unk098;  // 098
    uint64_t unk0A0;  // 0A0
    uint64_t unk0A8;  // 0A8
    uint64_t unk0B0;  // 0B0
    uint64_t unk0B8;  // 0B8
    uint64_t unk0C0;  // 0C0
    uint64_t unk0C8;  // 0C8
    uint64_t unk0D0;  // 0D0
    uint64_t unk0D8;  // 0D8
    uint64_t unk0E0;  // 0E0
    uint64_t unk0E8;  // 0E8
    uint64_t unk0F0;  // 0F0
    uint64_t unk0F8;  // 0F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t unk188;  // 188
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint64_t unk1A0;  // 1A0
    uint64_t unk1A8;  // 1A8
    uint64_t unk1B0;  // 1B0
    uint64_t unk1B8;  // 1B8
    uint64_t unk1C0;  // 1C0
    uint64_t unk1C8;  // 1C8
    uint64_t unk1D0;  // 1D0
    uint64_t unk1D8;  // 1D8
    uint64_t unk1E0;  // 1E0
    uint64_t unk1E8;  // 1E8
    uint64_t unk1F0;  // 1F0
    uint64_t unk1F8;  // 1F8
    uint64_t unk200;  // 200
    uint64_t unk208;  // 208
    uint64_t unk210;  // 210
    uint64_t unk218;  // 218
    uint64_t unk220;  // 220
    uint64_t unk228;  // 228
    uint64_t unk230;  // 230
    uint64_t unk238;  // 238
    uint64_t unk240;  // 240
    uint64_t unk248;  // 248
    uint64_t unk250;  // 250
    uint64_t unk258;  // 258
    uint64_t unk260;  // 260
    uint64_t unk268;  // 268
    uint64_t unk270;  // 270
    uint64_t unk278;  // 278
    uint64_t unk280;  // 280
    uint64_t unk288;  // 288
    uint64_t unk290;  // 290
    uint64_t unk298;  // 298
    uint64_t unk2A0;  // 2A0
    uint64_t unk2A8;  // 2A8
    uint64_t unk2B0;  // 2B0
    uint64_t unk2B8;  // 2B8
    uint64_t unk2C0;  // 2C0
    uint64_t unk2C8;  // 2C8
    uint64_t unk2D0;  // 2D0
    uint64_t unk2D8;  // 2D8
    uint64_t unk2E0;  // 2E0
    uint64_t unk2E8;  // 2E8
    uint64_t unk2F0;  // 2F0
    uint64_t unk2F8;  // 2F8
    uint64_t unk300;  // 300
    uint64_t unk308;  // 308
    uint64_t unk310;  // 310
    uint64_t unk318;  // 318
    uint64_t unk320;  // 320
    uint64_t unk328;  // 328
    uint64_t unk330;  // 330
    uint64_t unk338;  // 338
    uint64_t unk340;  // 340
    uint64_t unk348;  // 348
    uint64_t unk350;  // 350
    uint64_t unk358;  // 358
    uint64_t unk360;  // 360
    uint64_t unk368;  // 368
    uint64_t unk370;  // 370
    uint64_t unk378;  // 378
    uint64_t unk380;  // 380
    uint64_t unk388;  // 388
    uint64_t unk390;  // 390
    Stream* stream;  // 398
};

void Object::NiStreamLoadBinary_unsigned_int64(const void* a_data)
{
    Stream* s = stream;
    s->position += s->Write(a_data, 8);
}

// @f4 0x141bb17b0  gamebryo/corelibs/nimain/NiStream.inl:48
namespace ns_NiStreamSaveBinary_unsigned_int64 {
// Reads and writes Gamebryo object files.  src: RTTI
class NiStream {
public:
    uint8_t pad000[0x398];
    NiBinaryStream* input;
    NiBinaryStream* output;
};

// Raw-byte stream helpers.  src: modding community (Buffout 4 PDB)
template <class T>
void NiBinaryStreamSave(NiBinaryStream& stream, T* values, uint32_t count)
{
    uint32_t elementSize = sizeof(T);
    stream.Write(values, count * elementSize);
}

template <class T>
void NiBinaryStreamLoad(NiBinaryStream& stream, T* values, uint32_t count)
{
    stream.Read(values, count * sizeof(T));
}

template <class T>
void NiStreamSaveBinary(NiStream& stream, T* values, uint32_t count)
{
    NiBinaryStreamSave(*stream.output, values, count);
}

template <class T>
void NiStreamLoadBinary(NiStream& stream, T* values, uint32_t count)
{
    NiBinaryStreamLoad(*stream.input, values, count);
}

template <class T>
void NiStreamSaveBinary(NiStream& stream, T& value)
{
    NiBinaryStreamSave(*stream.output, &value, 1);
}

template <class T>
void NiStreamLoadBinary(NiStream& stream, T& value)
{
    NiBinaryStreamLoad(*stream.input, &value, 1);
}

// Writes one value to the object file's output stream.  src: modding community (Buffout 4 PDB)
template <>
void NiStreamSaveBinary<uint64_t>(NiStream& stream, uint64_t& value)
{
    NiBinaryStreamSave(*stream.output, &value, 1);
}
}   // namespace ns_NiStreamSaveBinary_unsigned_int64

// @f4 0x141bb1830
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, unsigned char);
void MemoryManager_UpdateInitState(void*, void*);
void BSGeometry_dtor(void*, int);

void* BSGeometry_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSGeometry_dtor(apArg1, apArg2);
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

// @f4 0x141bb18a0  gamebryo/corelibs/nimain/BSGeometry.h:139
class ParticleData {
public:
    virtual void Reserved();
    virtual void Destroy();

    long referenceCount;
};

struct Particles {
    char base[0x130];
    ParticleData* data;
};

void BSGeometry_AttachProperty_NiAlphaProperty(Particles* particles, ParticleData* replacement)
{
    ParticleData* previous = particles->data;
    if (previous == replacement)
        return;

    if (replacement)
        _InterlockedIncrement(&replacement->referenceCount);

    particles->data = replacement;
    if (previous && _InterlockedDecrement(&previous->referenceCount) == 0)
        previous->Destroy();
}

// @f4 0x141bb18e0  gamebryo/corelibs/nimain/BSGeometry.h:98
class BSGeometry;

int BSGeometry_GetCustomIndexBuffer(const BSGeometry*)
{
    return 0;
}

// @f4 0x141bb18f0  gamebryo/corelibs/nimain/BSGeometry.h:72
namespace ns_BSGeometry_GetRTTI {
struct NiRTTI;
extern const NiRTTI BSGeometry_ms_RTTI;

class BSGeometry {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* BSGeometry::GetRTTI() const
{
    return &BSGeometry_ms_RTTI;
}
}   // namespace ns_BSGeometry_GetRTTI

// @f4 0x141bb1900  gamebryo/corelibs/nimain/BSGeometry.h:140
class BSGeometry;

int BSGeometry_GetRenderableTris(const BSGeometry*)
{
    return 0;
}

// @f4 0x141bb1910  gamebryo/corelibs/nimain/BSGeometry.h:96
class BSGeometry;

int BSGeometry_GetSegmentData(const BSGeometry*)
{
    return 0;
}

// @f4 0x141bb1920  gamebryo/corelibs/nimain/BSGeometry.h:112
class BSGeometry;

int BSGeometry_IsMultiIndexTriShape(const BSGeometry*)
{
    return 0;
}

// @f4 0x141bb1930  gamebryo/corelibs/nimain/NiAVObject.inl:194
// A game object whose header carries a packed bitfield at offset 0x108.
struct FlagHolder {
    char prefix[0x108];
    uint64_t flags;
};

// get_packed_flag_bit46: reads bit 46 of the packed flags word (src: reasoned name).
uint64_t get_packed_flag_bit46(const FlagHolder* holder)
{
    return (holder->flags >> 46) & 1;
}

// @f4 0x141bb1940  bsshader/BSShaderProperty.h:378
// name: set/clear bit at +0x30

// src: reasoned name (sets or clears one bit of a 64-bit flag word at offset 0x30)
void SetFlagBit64(void* object, uint32_t bit, bool set)
{
    uint64_t mask = static_cast<uint64_t>(1) << bit;
    if (set) {
        *(uint64_t*)((char*)object + 0x30) |= mask;
    } else {
        *(uint64_t*)((char*)object + 0x30) &= ~mask;
    }
}

// @f4 0x141bb1960  gamebryo/corelibs/nimain/NiAVObject.inl:199
uint64_t NiAVObject_SetHasPropController(uint64_t self, uint64_t abCtrlr)
{
    if (!(static_cast<uint8_t>(abCtrlr) == 0)) {
        *reinterpret_cast<uint64_t*>(self + 0x108) = (*reinterpret_cast<const uint64_t*>(self + 0x108) | 0x400000000000ULL);
        return 0x400000000000ULL;
    }
    *reinterpret_cast<uint64_t*>(self + 0x108) = (*reinterpret_cast<const uint64_t*>(self + 0x108) & 0xffffbfffffffffffULL);
    return 0xffffbfffffffffffULL;
}

// @f4 0x141bb1990  gamebryo/corelibs/nimain/BSGeometry.h:97
class BSGeometry;

void BSGeometry_SetSegmentData(BSGeometry*)
{
}

// @f4 0x141bb19a0  gamebryo/corelibs/nimain/NiBound.inl:86
namespace ns_NiBound_Update_BSGeometry {
struct __declspec(align(16)) NiPoint3Temp
{
    float x, y, z, w;
};

struct NiTransform
{
    float m[3][4];
    NiPoint3 translate;
    float scale;
};

class NiBound
{
public:
    void Update(const NiBound& bound, const NiTransform& xform);

    NiPoint3 center;
    float radius;
};

// src: PC_PDB_2019 0x141bb19a0
void NiBound::Update(const NiBound& bound, const NiTransform& xform)
{
    NiPoint3Temp t;
    t.x = bound.center.y * xform.m[1][0] + bound.center.x * xform.m[0][0] + bound.center.z * xform.m[2][0];
    t.y = bound.center.x * xform.m[0][1] + bound.center.y * xform.m[1][1] + bound.center.z * xform.m[2][1];
    t.z = bound.center.x * xform.m[0][2] + bound.center.y * xform.m[1][2] + bound.center.z * xform.m[2][2];
    __m128 r = _mm_mul_ps(_mm_load_ps(&t.x), _mm_set1_ps(xform.scale));
    center.x = _mm_cvtss_f32(r);
    center.y = _mm_cvtss_f32(_mm_shuffle_ps(r, r, 0x55));
    center.z = _mm_cvtss_f32(_mm_shuffle_ps(r, r, 0xaa));
    center.x += xform.translate.x;
    center.y += xform.translate.y;
    center.z += xform.translate.z;
    radius = bound.radius * xform.scale;
}
}   // namespace ns_NiBound_Update_BSGeometry

// @f4 0x142aef0d0  gamebryo/corelibs/nimain/BSGeometry.cpp:31
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSGeometry_ms_RTTI;
extern TypeInfo NiAVObject_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSGeometry type by name.  src: STRING "BSGeometry"
void init_BSGeometry_ms_RTTI()
{
    NiRTTI_ctor(&BSGeometry_ms_RTTI, "BSGeometry", &NiAVObject_ms_RTTI);
}
