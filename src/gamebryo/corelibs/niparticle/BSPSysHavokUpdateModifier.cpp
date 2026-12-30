// Functions of gamebryo/corelibs/niparticle/BSPSysHavokUpdateModifier in the original source (src: PDB 1.10.155).
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiObject.h"
#include <stddef.h>
#include <intrin.h>
#include <stdint.h>
#include <atomic>
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "BSFixedString.h"
#include <new>
#include "BSTArray.h"
#include "Setting.h"
#include "shared/OwnedRef.h"
#include "NiPointer.h"
#include "shared/NiBinaryStream.h"
#include "shared/NiColorA.h"
#include "types/NiNode.h"
#include "types/BSFadeNode.h"
#include "types/BSMultiBoundNode.h"
#include "types/BSGeometry.h"
#include "types/BSTriShape.h"
#include "types/BSDynamicTriShape.h"
#include "types/BSSegmentedTriShape.h"
#include "types/BSSubIndexTriShape.h"
#include "types/NiGeometry.h"
#include "types/BSLines.h"
#include "types/NiCloningProcess.h"
#include "types/NiPSysModifier.h"
#include "types/NiPSysMeshUpdateModifier.h"
#include "types/NiCamera.h"
#include "types/NiRTTI.h"
#include "types/NiPSysRotationModifier.h"
#include "types/BSPSysHavokUpdateModifier.h"

// @f4 0x141c605d0  gamebryo/corelibs/niparticle/BSPSysHavokUpdateModifier.cpp:151
uint64_t NiPSysMeshUpdateModifier_CopyMembers();
class DispatchInterface_2c {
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
    virtual void ReservedSlot11() = 0;
    virtual void ReservedSlot12() = 0;
    virtual void ReservedSlot13() = 0;
    virtual void ReservedSlot14() = 0;
    virtual void ReservedSlot15() = 0;
    virtual void ReservedSlot16() = 0;
    virtual void ReservedSlot17() = 0;
    virtual void ReservedSlot18() = 0;
    virtual void ReservedSlot19() = 0;
    virtual void ReservedSlot20() = 0;
    virtual void ReservedSlot21() = 0;
    virtual void ReservedSlot22() = 0;
    virtual void ReservedSlot23() = 0;
    virtual void ReservedSlot24() = 0;
    virtual void ReservedSlot25() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class DispatchInterface_56 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};

uint64_t BSPSysHavokUpdateModifier_CopyMembers(uint64_t self, uint64_t apDest, uint64_t arCloning)
{
    const uint64_t callResult241 = NiPSysMeshUpdateModifier_CopyMembers();
    const uint64_t value291 = *reinterpret_cast<const uint64_t*>(self + 0x50);
    if (!(value291 == 0)) {
        const uint64_t value381 = *reinterpret_cast<const uint64_t*>(value291);
        const uint64_t callResult441 = reinterpret_cast<DispatchInterface_2c*>(value291)->Invoke(arCloning);
        const uint64_t value501 = *reinterpret_cast<const uint64_t*>(apDest + 0x50);
        if (!(value501 == callResult441)) {
            if (!(callResult441 == 0)) {
                _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At8*>(callResult441)->value);
            }
            *reinterpret_cast<uint64_t*>(apDest + 0x50) = callResult441;
            if (!(value501 == 0)) {
                const uint32_t atomicValue771 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value501)->value));
                if (!(atomicValue771 != 0)) {
                    const uint64_t value831 = *reinterpret_cast<const uint64_t*>(value501);
                    const uint64_t callResult861 = reinterpret_cast<DispatchInterface_56*>(value501)->Invoke();
                    return callResult861;
                } else {
                    return callResult441;
                }
            } else {
                return callResult441;
            }
        } else {
            return callResult441;
        }
    } else {
        return callResult241;
    }
}

// @f4 0x141c60640  gamebryo/corelibs/niparticle/BSPSysHavokUpdateModifier.cpp:176
void NiStream_ReadLinkID(void*);
void NiPSysMeshUpdateModifier_LoadBinary(void*, void*);

void BSPSysHavokUpdateModifier_LoadBinary(void* apArg1, void* apArg2)
{
    NiPSysMeshUpdateModifier_LoadBinary(apArg1, apArg2);
    NiStream_ReadLinkID(apArg2);
}

// @f4 0x141c60670  gamebryo/corelibs/niparticle/BSPSysHavokUpdateModifier.cpp:185


struct LoadSource;

NiRefObject* NiStream_GetObjectFromLinkID(LoadSource* a_source);

class LoadedObject;

void NiPSysMeshUpdateModifier_LinkObject(LoadedObject* a_object, LoadSource* a_source);

// Loads the first part through NiPSysMeshUpdateModifier_LinkObject, then the object pointer at +0x50 from the source.
class LoadedObject
{
public:
	void BSPSysHavokUpdateModifier_LinkObject(LoadSource* a_source);

	void*                  unk00;     // 00
	void*                  unk08;     // 08
	void*                  unk10;     // 10
	void*                  unk18;     // 18
	void*                  unk20;     // 20
	void*                  unk28;     // 28
	void*                  unk30;     // 30
	void*                  unk38;     // 38
	void*                  unk40;     // 40
	void*                  unk48;     // 48
	NiPointer<NiRefObject> m_object;  // 50
};

void LoadedObject::BSPSysHavokUpdateModifier_LinkObject(LoadSource* a_source)
{
	NiPSysMeshUpdateModifier_LinkObject(this, a_source);
	m_object = NiStream_GetObjectFromLinkID(a_source);
}

// @f4 0x141c606d0  gamebryo/corelibs/niparticle/BSPSysHavokUpdateModifier.cpp:195
namespace ns_BSPSysHavokUpdateModifier_RegisterStreamables {
struct Event;

struct NiPSysRotationModifier
{
    virtual void unk00();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void unk03();
    virtual void unk04();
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
    virtual void Handle(Event* event); // slot 29
};

struct BSPSysHavokUpdateModifier
{
    bool BSPSysHavokUpdateModifier_RegisterStreamables(Event* event);
    bool NiPSysMeshUpdateModifier_RegisterStreamables(Event* event); // the base class handler

    uint8_t             unk00[0x50];
    NiPSysRotationModifier* listener; // 0x50
};

// Runs the base handler and, when it accepts, passes the event to the listener.
bool BSPSysHavokUpdateModifier::BSPSysHavokUpdateModifier_RegisterStreamables(Event* arStream)
{
    bool handled = NiPSysMeshUpdateModifier_RegisterStreamables(arStream);
    if (handled && listener)
    {
        listener->Handle(arStream);
    }
    return handled;
}
}   // namespace ns_BSPSysHavokUpdateModifier_RegisterStreamables

// @f4 0x141c60720  gamebryo/corelibs/niparticle/BSPSysHavokUpdateModifier.cpp:207
namespace ns_BSPSysHavokUpdateModifier_SaveBinary {
// Writes a Havok update modifier: its base class's data, then a link to its modifier.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class NiRTTI;
class NiSwitchNode;
class NiTriStrips;
class NiTriBasedGeom;
class NiTriShape;
class NiParticles;
class NiParticleSystem;
class NiLight;
class bhkNiCollisionObject;
class bhkBlendCollisionObject;
class bhkRigidBody;
class bhkLimitedHingeConstraint;
class bhkNPCollisionObject;
class NiStream;



// Gamebryo's object stream: virtual slots 00-0B and the output stream after CommonLibF4 NiStream.h (overloads are
// declared in reverse, the order Visual C++ gives their slots).
class NiStream
{
public:
    virtual ~NiStream();
    virtual bool Load(const char* fileName);
    virtual bool Load(char* buffer, uint64_t bufferSize);
    virtual bool Load(NiBinaryStream* input);
    virtual bool Save(const char* fileName);
    virtual bool Save(char*& buffer, uint64_t& bufferSize);
    virtual bool Save(NiBinaryStream* output);
    virtual bool RegisterFixedString(const BSFixedString& string);
    virtual bool RegisterSaveObject(NiObject* object);
    virtual void ChangeObject(NiObject* newObject);
    virtual uint32_t GetLinkIDFromObject(const NiObject* object) const;
    virtual void SaveLinkID(const NiObject* object);

    unsigned char unknown008[0x398];
    NiBinaryStream* ostr;        // src: CommonLibF4 NiStream.h
};

// src: RTTI (NiPSysMeshUpdateModifier)
class NiPSysMeshUpdateModifier : public NiObject
{
public:
    void SaveBinary(NiStream& stream);   // NiPSysMeshUpdateModifier::SaveBinary, the base class's own
};

// src: RTTI (NiPSysModifier)
class NiPSysModifier : public NiObject
{
};

// src: RTTI (BSPSysHavokUpdateModifier); the field as the NIF format names it (NifTools nif.xml).
class BSPSysHavokUpdateModifier : public NiPSysMeshUpdateModifier
{
public:
    void SaveBinary(NiStream& stream);

    unsigned char unknown010[0x40];
    NiPSysModifier* modifier;
};

void BSPSysHavokUpdateModifier::SaveBinary(NiStream& arStream)
{
    NiPSysMeshUpdateModifier::SaveBinary(arStream);
    arStream.SaveLinkID(modifier);
}
}   // namespace ns_BSPSysHavokUpdateModifier_SaveBinary

// @f4 0x141c60760  gamebryo/corelibs/niparticle/BSPSysHavokUpdateModifier.cpp:217




// Equal when the mesh-update part is equal and both modifiers reference the same rotation modifier, or reference
// none at all, or their rotation modifiers are equal themselves.
// src: PC_PDB_2019 0x141c60760
bool BSPSysHavokUpdateModifier::IsEqual(NiObject* apObject)
{
    BSPSysHavokUpdateModifier* pkObject = (BSPSysHavokUpdateModifier*)apObject;

    bool bEqual = NiPSysMeshUpdateModifier::IsEqual(apObject);
    if (bEqual)
        bEqual &= ((!spRotationModifier && !pkObject->spRotationModifier) ||
                   (spRotationModifier && pkObject->spRotationModifier &&
                    spRotationModifier->IsEqual(pkObject->spRotationModifier)));
    return bEqual;
}

// @f4 0x141c608c0  gamebryo/corelibs/niparticle/BSPSysHavokUpdateModifier.cpp:23
namespace ns_BSPSysHavokUpdateModifier_ctor {
struct BSPSysHavokUpdateModifier;

struct BSPSysHavokUpdateModifier
{
	void** pVtable;
	char pad08[0x40];
	unsigned __int64 pCollisionObjectHandler;
	unsigned __int64 spRotationModifier;
};

extern char BSPSysHavokUpdateModifier_HavokUpdateModTagS[];
extern void* BSPSysHavokUpdateModifier_vftable[];
unsigned __int64 BSFixedString_QString(void*);
void NiPSysMeshUpdateModifier_ctor(BSPSysHavokUpdateModifier*, unsigned __int64);

BSPSysHavokUpdateModifier* BSPSysHavokUpdateModifier_ctor(BSPSysHavokUpdateModifier* apThis)
{
	unsigned __int64 string = BSFixedString_QString(BSPSysHavokUpdateModifier_HavokUpdateModTagS);
	NiPSysMeshUpdateModifier_ctor(apThis, string);
	apThis->pVtable = BSPSysHavokUpdateModifier_vftable;
	apThis->pCollisionObjectHandler = 0;
	apThis->spRotationModifier = 0;
	return apThis;
}
}   // namespace ns_BSPSysHavokUpdateModifier_ctor

// @f4 0x141c60910  gamebryo/corelibs/niparticle/BSPSysHavokUpdateModifier.cpp:28
namespace ns_BSPSysHavokUpdateModifier_dtor {
uint64_t NiTNewInterface_NiPointer_NiAVObject_Deallocate(uint64_t);
uint64_t NiPSysModifier_dtor(uint64_t);
class NiRefObject {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t DeleteThis() = 0;
};
class ICollisionObjectHandler {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};

extern unsigned char BSPSysHavokUpdateModifier_vftable[];
extern unsigned char NiTArray_vftable_NiAVObject_NiTNewInterface[];

uint64_t BSPSysHavokUpdateModifier_dtor(uint64_t self)
{
    *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(BSPSysHavokUpdateModifier_vftable);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(self + 0x48);
    if (value2 == 0) {
        const uint64_t value3 = *reinterpret_cast<const uint64_t*>(self + 0x50);
        if (value3 == 0) {
            const uint64_t value4 = *reinterpret_cast<const uint64_t*>(self + 0x38);
            *reinterpret_cast<uint64_t*>(self + 0x30) = reinterpret_cast<uintptr_t>(NiTArray_vftable_NiAVObject_NiTNewInterface);
            const uint64_t callResult1 = NiTNewInterface_NiPointer_NiAVObject_Deallocate(value4);
            return NiPSysModifier_dtor(self);
        }
        const uint32_t atomicValue4 = static_cast<uint32_t>(reinterpret_cast<std::atomic<uint32_t>*>(value3 + 0x8)->fetch_sub(1) - 1);
        if (atomicValue4 != 0) {
            const uint64_t value5 = *reinterpret_cast<const uint64_t*>(self + 0x38);
            *reinterpret_cast<uint64_t*>(self + 0x30) = reinterpret_cast<uintptr_t>(NiTArray_vftable_NiAVObject_NiTNewInterface);
            const uint64_t callResult1 = NiTNewInterface_NiPointer_NiAVObject_Deallocate(value5);
            return NiPSysModifier_dtor(self);
        }
        const uint64_t value5 = *reinterpret_cast<const uint64_t*>(value3);
        const uint64_t callResult1 = reinterpret_cast<NiRefObject*>(value3)->DeleteThis();
        const uint64_t value7 = *reinterpret_cast<const uint64_t*>(self + 0x38);
        *reinterpret_cast<uint64_t*>(self + 0x30) = reinterpret_cast<uintptr_t>(NiTArray_vftable_NiAVObject_NiTNewInterface);
        const uint64_t callResult2 = NiTNewInterface_NiPointer_NiAVObject_Deallocate(value7);
        return NiPSysModifier_dtor(self);
    }
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(value2);
    const uint64_t callResult1 = reinterpret_cast<ICollisionObjectHandler*>(value2)->Invoke(1);
    *reinterpret_cast<uint64_t*>(self + 0x48) = 0;
    const uint64_t value6 = *reinterpret_cast<const uint64_t*>(self + 0x50);
    if (value6 == 0) {
        const uint64_t value7 = *reinterpret_cast<const uint64_t*>(self + 0x38);
        *reinterpret_cast<uint64_t*>(self + 0x30) = reinterpret_cast<uintptr_t>(NiTArray_vftable_NiAVObject_NiTNewInterface);
        const uint64_t callResult2 = NiTNewInterface_NiPointer_NiAVObject_Deallocate(value7);
        return NiPSysModifier_dtor(self);
    }
    const uint32_t atomicValue7 = static_cast<uint32_t>(reinterpret_cast<std::atomic<uint32_t>*>(value6 + 0x8)->fetch_sub(1) - 1);
    if (atomicValue7 != 0) {
        const uint64_t value8 = *reinterpret_cast<const uint64_t*>(self + 0x38);
        *reinterpret_cast<uint64_t*>(self + 0x30) = reinterpret_cast<uintptr_t>(NiTArray_vftable_NiAVObject_NiTNewInterface);
        const uint64_t callResult2 = NiTNewInterface_NiPointer_NiAVObject_Deallocate(value8);
        return NiPSysModifier_dtor(self);
    }
    const uint64_t value8 = *reinterpret_cast<const uint64_t*>(value6);
    const uint64_t callResult2 = reinterpret_cast<NiRefObject*>(value6)->DeleteThis();
    const uint64_t value10 = *reinterpret_cast<const uint64_t*>(self + 0x38);
    *reinterpret_cast<uint64_t*>(self + 0x30) = reinterpret_cast<uintptr_t>(NiTArray_vftable_NiAVObject_NiTNewInterface);
    NiTNewInterface_NiPointer_NiAVObject_Deallocate(value10);
    return NiPSysModifier_dtor(self);
}
}   // namespace ns_BSPSysHavokUpdateModifier_dtor

// @f4 0x141c60980  gamebryo/corelibs/niparticle/BSPSysHavokUpdateModifier.cpp:57
class DispatchInterface_26 {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};

void BSPSysHavokUpdateModifier_SetCollisionObjectHandler(uint64_t self, uint64_t apHandler)
{
    const uint64_t value131 = *reinterpret_cast<const uint64_t*>(self + 0x48);
    if (!(value131 == apHandler)) {
        if (!(value131 == 0)) {
            const uint64_t value301 = *reinterpret_cast<const uint64_t*>(value131);
            reinterpret_cast<DispatchInterface_26*>(value131)->Invoke(1);
        }
        *reinterpret_cast<uint64_t*>(self + 0x48) = apHandler;
    }
}

// @f4 0x141c60a00  gamebryo/corelibs/niparticle/BSPSysHavokUpdateModifier.cpp:110
namespace ns_BSPSysHavokUpdateModifier_Update {
// src: modding community (Gamebryo NiUpdateData: time, culler, flags)
struct NiUpdateData {
    float time;        // 00
    uint32_t unk04;
    NiCamera* culler;      // 08
    uint64_t flags;    // 10
    uint32_t FadeNodeDepth;    // 18
};

// src: RTTI (.?AVNiAVObject@@) seen through its vtable slot 48, Update(NiUpdateData&, flags) (reasoned); a separate
// stand-in name because another function of this file declares NiAVObject with a different slot list.
class NiAVObject {
public:
    virtual ~NiAVObject();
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
    virtual void UpdateControllers();
    virtual void PerformOp();
    virtual void AttachProperty();
    virtual void SetMaterialNeedsUpdate();
    virtual void SetDefaultMaterialNeedsUpdateFlag();
    virtual void SetAppCulled();
    virtual void GetObjectByName();
    virtual void SetSelectiveUpdateFlags();
    virtual void Update(NiUpdateData& data, uint32_t flags);
};

// src: reasoned layout. The node holding the particle meshes (its child array storage at +0x128, NiNode's).
struct HavokParticleMeshNode {
    void* unk000;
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
    NiAVObject** children;  // 128
};

// src: reasoned layout. One particle of a particle system (32 bytes).
struct ParticleRecord {
    float unk00;
    float unk04;
    float unk08;
    float age;         // 0C
    float unk10;
    float lastUpdate;  // 14
    float unk18;
    float unk1C;
};

// src: reasoned layout. The mesh particle data the modifier updates.
struct ParticleData {
    void* unk00;
    void* unk08;
    uint32_t unk10;
    uint16_t activeCount;       // 14
    uint16_t unk16;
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
    ParticleRecord* particles;  // 90
    void* unk098;
    void* unk0A0;
    void* unk0A8;
    HavokParticleMeshNode* meshes;   // B0
};

class BSPSysHavokUpdateModifier;

// src: RTTI (slot 40 of BSPSysHavokUpdateModifier's vtable) and a reasoned name. Updates every active particle's mesh
// for the particle's age and stamps the particle with the current time.
bool Update(BSPSysHavokUpdateModifier* modifier, float afTime, ParticleData* apData)
{
    for (uint16_t i = 0; i < apData->activeCount; ++i) {
        ParticleRecord* particle = &apData->particles[i];
        NiAVObject* mesh = apData->meshes->children[i];
        NiUpdateData updateData;
        updateData.time = particle->age;
        updateData.culler = 0;
        updateData.flags = 1;
        updateData.FadeNodeDepth = 0;
        mesh->Update(updateData, 0);
        particle->lastUpdate = afTime;
    }
    return true;
}
}   // namespace ns_BSPSysHavokUpdateModifier_Update

// @f4 0x141c60ab0  gamebryo/corelibs/niparticle/BSPSysHavokUpdateModifier.cpp:76
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_BSPSysHavokUpdateModifier_Initialize {
#define NIPOINT3_SPECIAL_MEMBERS

class NiRTTI;
class NiSwitchNode;
class BSMultiBoundNode;
class NiCloningProcess;
class NiStream;
class NiNode;
class NiPSysData;
class NiParticleSystem;
class NiQuaternion;
class NiTimeController;
class NiCollisionObject;
class NiExtraDataContainer;

template<class T> class NiPointer
{
public:
    T* m_pObject;
};

class __declspec(align(16)) NiPoint4
{
public:
    NiPoint4& operator=(const NiPoint4& arPoint)
    {
        Set(arPoint.x, arPoint.y, arPoint.z, arPoint.w);
        return *this;
    }
    void Set(float fX, float fY, float fZ, float fW)
    {
        x = fX;
        y = fY;
        z = fZ;
        w = fW;
    }
    float x, y, z, w;
};

class NiMatrix3
{
public:
    NiMatrix3& operator=(const NiMatrix3& arMat)
    {
        for (int i = 0; i < 3; ++i)
            m_pEntry[i] = arMat.m_pEntry[i];
        return *this;
    }
    NiPoint4 m_pEntry[3];
};

class NiTransform { public: NiMatrix3 m_Rotate; NiPoint3 m_Translate; float m_fScale; };
class __declspec(align(16)) NiBound { public: NiPoint3 m_kCenter; float m_fRadius; };

class NiObjectNET : public NiObject
{
public:
    BSFixedString m_kName;
    NiPointer<NiTimeController> m_spControllers;
    NiExtraDataContainer* pExtra;
};

class NiAVObject : public NiObjectNET
{
public:
    NiNode* m_pkParent;
    NiTransform m_kLocal;
    NiTransform m_kWorld;
    NiBound m_kWorldBound;
    NiTransform m_kPreviousWorld;
    NiPointer<NiCollisionObject> m_spCollisionObject;
    uint64_t m_uFlags;
    uint64_t uiUserData;
    float fFadeAmount;
    unsigned char eMultType, cMeshLODFadingLevel, ucCurrentMeshLODLevel, ucPreviousMeshLODLevel;
};

template<class T> class NiTObjectArray
{
public:
    virtual ~NiTObjectArray();
    T* m_pBase;
    unsigned short m_usMaxSize, m_usSize, m_usESize, m_usGrowBy;
};

class NiNode : public NiAVObject
{
public:
    NiTObjectArray<NiPointer<NiAVObject> > m_kChildren;
};

class NiParticleInfo
{
public:
    NiPoint3 velocity;  // name is a guess: passed on as the linear velocity
    float uiUnknown0C;  // meaning unknown
    float uiUnknown10;  // meaning unknown
    float uiUnknown14;  // meaning unknown
    unsigned short uiUnknown18; // meaning unknown
    unsigned short uiUnknown1A; // meaning unknown
    unsigned short uiUnknown1C;   // meaning unknown
    unsigned short uiUnknown1E;   // meaning unknown
};

class NiParticlesData : public NiObject
{
public:
    bool uiUnknown10; // meaning unknown
    unsigned short uiUnknown12; // meaning unknown
    unsigned short uiUnknown14; // meaning unknown
    NiBound uiUnknown18; // meaning unknown
    NiQuaternion* uiUnknown30; // meaning unknown
    void* uiUnknown38; // meaning unknown
    void* uiUnknown40; // meaning unknown
    void* uiUnknown48; // meaning unknown
    void* uiUnknown50; // meaning unknown
    float* uiUnknown58; // meaning unknown
    NiPoint3* rotationAxes; // name is a guess: scaled by m_pfRotationSpeeds into the angular velocity
    NiColorA* uiUnknown68; // meaning unknown
    unsigned char* uiUnknown70; // meaning unknown
    unsigned int uiUnknown78; // meaning unknown
    float uiUnknown7C; // meaning unknown
    float uiUnknown80; // meaning unknown
    float uiUnknown84; // meaning unknown
    float uiUnknown88; // meaning unknown
    unsigned short uiUnknown8C; // meaning unknown
};

class NiPSysData : public NiParticlesData
{
public:
    NiParticleInfo* m_pkParticleInfo;
    float* m_pfRotationSpeeds;
    unsigned short m_usNumAddedParticles, m_usAddedParticlesBase;
};

class NiMeshPSysData : public NiPSysData
{
public:
    NiPointer<NiNode> m_spParticleMeshes;
};

class NiPSysModifier : public NiObject
{
public:
    virtual bool Update(float, NiPSysData*, NiPoint3*, NiPoint3*, NiColorA*);
    virtual void Initialize(NiPSysData*, unsigned short, NiPoint3*);
    BSFixedString m_kName;
    unsigned int m_uiOrder;
    NiParticleSystem* m_pkTarget;
    bool m_bActive;
};

class NiPSysRotationModifier : public NiPSysModifier {};

class NiPSysMeshUpdateModifier : public NiPSysModifier
{
public:
    virtual void Initialize(NiPSysData*, unsigned short, NiPoint3*);
    NiTObjectArray<NiPointer<NiAVObject> > m_kMeshes;
};

class BSPSysHavokUpdateModifier : public NiPSysMeshUpdateModifier
{
public:
    class ICollisionObjectHandler
    {
    public:
        virtual void UnknownVirtual00();
        virtual void UnknownVirtual08(NiAVObject*, const NiPoint3&, const NiPoint3&);
    };
    ICollisionObjectHandler* pCollisionObjectHandler;
    NiPointer<NiPSysRotationModifier> spRotationModifier;
    virtual void Initialize(NiPSysData*, unsigned short, NiPoint3*);
};

extern NiMatrix3 NiMatrix3_IDENTITY;
extern NiPoint3 NiPoint3_ZERO;

// src: PC_PDB_2019 0x141c60ab0
void BSPSysHavokUpdateModifier::Initialize(NiPSysData* apData, unsigned short ausNewParticle, NiPoint3* apVerts)
{
    NiPSysMeshUpdateModifier::Initialize(apData, ausNewParticle, apVerts);
    NiAVObject* mesh = static_cast<NiMeshPSysData*>(apData)->m_spParticleMeshes.m_pObject->m_kChildren.m_pBase[ausNewParticle].m_pObject;
    const NiPoint3& velocity = apData->m_pkParticleInfo[ausNewParticle].velocity;
    mesh->m_kLocal.m_Translate = apVerts[ausNewParticle];
    mesh->m_kLocal.m_Rotate = NiMatrix3_IDENTITY;
    NiPoint3 linearVelocity;
    linearVelocity.x = velocity.x;
    linearVelocity.y = velocity.y;
    linearVelocity.z = velocity.z;
    if (spRotationModifier.m_pObject)
        spRotationModifier.m_pObject->Initialize(apData, ausNewParticle, apVerts);
    NiPoint3 angularVelocity;
    if (apData->rotationAxes && apData->m_pfRotationSpeeds)
    {
        const NiPoint3& axis = apData->rotationAxes[ausNewParticle];
        float speed = apData->m_pfRotationSpeeds[ausNewParticle];
        angularVelocity = NiPoint3(speed * axis.x, speed * axis.y, speed * axis.z);
    }
    else
    {
        angularVelocity.x = NiPoint3_ZERO.x;
        angularVelocity.y = NiPoint3_ZERO.y;
        angularVelocity.z = NiPoint3_ZERO.z;
    }
    if (pCollisionObjectHandler)
        pCollisionObjectHandler->UnknownVirtual08(mesh, linearVelocity, angularVelocity);
}
}   // namespace ns_BSPSysHavokUpdateModifier_Initialize
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x141c60cb0  gamebryo/corelibs/niparticle/BSPSysHavokUpdateModifier.cpp:235
namespace ns_BSPSysHavokUpdateModifier_PostLinkObject {
struct Target;

struct NiPSysRotationModifier
{
    virtual void unk00(); virtual void DeleteThis(); virtual void GetRTTI(); virtual void unk03();
    virtual void unk04(); virtual void IsSwitchNode(); virtual void IsFadeNode(); virtual void IsMultiBoundNode();
    virtual void IsGeometry(); virtual void IsTriStrips(); virtual void IsTriShape(); virtual void IsDynamicTriShape();
    virtual void IsSegmentedTriShape(); virtual void IsSubIndexTriShape(); virtual void IsNiGeometry(); virtual void IsNiTriBasedGeom();
    virtual void IsNiTriShape(); virtual void IsParticlesGeom(); virtual void IsParticleSystem(); virtual void IsLinesGeom();
    virtual void IsLight(); virtual void IsBhkNiCollisionObject(); virtual void IsBhkBlendCollisionObject(); virtual void IsBhkRigidBody();
    virtual void IsBhkLimitedHingeConstraint(); virtual void IsbhkNPCollisionObject(); virtual void CreateClone(); virtual void LoadBinary();
    virtual void LinkObject(); virtual void RegisterStreamables(); virtual void SaveBinary(); virtual void IsEqual();
    virtual void ProcessClone(); virtual void PostLinkObject(); virtual void StreamCanSkip(); virtual void GetStreamableRTTI();
    virtual void GetBlockAllocationSize(); virtual void GetGroup(); virtual void SetGroup(); virtual void IsNiControllerManager();
    virtual void Update(); virtual void Initialize(); virtual void HandleReset(); virtual void SetActive();
    virtual void Notify(Target* target); // slot 44
};

struct BSPSysHavokUpdateModifier
{
    void BSPSysHavokUpdateModifier_PostLinkObject();
    void NiPSysMeshUpdateModifier_PostLinkObject(); // the base class update

    uint8_t             unk00[0x20];
    Target*   target;   // 0x20
    uint8_t             Update[0x28];
    NiPSysRotationModifier* listener; // 0x50
};

// Runs the base update, then notifies the listener about the target.
void BSPSysHavokUpdateModifier::BSPSysHavokUpdateModifier_PostLinkObject()
{
    NiPSysMeshUpdateModifier_PostLinkObject();
    if (listener)
    {
        listener->Notify(target);
    }
}
}   // namespace ns_BSPSysHavokUpdateModifier_PostLinkObject

// @f4 0x141c60cf0  gamebryo/corelibs/niparticle/BSPSysHavokUpdateModifier.cpp:161
namespace ns_BSPSysHavokUpdateModifier_ProcessClone {
uint64_t NiPSysMeshUpdateModifier_ProcessClone();
class NiPSysModifier {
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
    virtual void ReservedSlot11() = 0;
    virtual void ReservedSlot12() = 0;
    virtual void ReservedSlot13() = 0;
    virtual void ReservedSlot14() = 0;
    virtual void ReservedSlot15() = 0;
    virtual void ReservedSlot16() = 0;
    virtual void ReservedSlot17() = 0;
    virtual void ReservedSlot18() = 0;
    virtual void ReservedSlot19() = 0;
    virtual void ReservedSlot20() = 0;
    virtual void ReservedSlot21() = 0;
    virtual void ReservedSlot22() = 0;
    virtual void ReservedSlot23() = 0;
    virtual void ReservedSlot24() = 0;
    virtual void ReservedSlot25() = 0;
    virtual void ReservedSlot26() = 0;
    virtual void ReservedSlot27() = 0;
    virtual void ReservedSlot28() = 0;
    virtual void ReservedSlot29() = 0;
    virtual void ReservedSlot30() = 0;
    virtual void ReservedSlot31() = 0;
    virtual uint64_t ProcessClone(uint64_t) = 0;
};

uint64_t BSPSysHavokUpdateModifier_ProcessClone(uint64_t self, uint64_t arCloning)
{
    const uint64_t callResult1 = NiPSysMeshUpdateModifier_ProcessClone();
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(self + 0x50);
    if (value2 == 0) {
        return callResult1;
    }
    const uint64_t callResult2 = reinterpret_cast<NiPSysModifier*>(value2)->ProcessClone(arCloning);
    return callResult2;
}
}   // namespace ns_BSPSysHavokUpdateModifier_ProcessClone

// @f4 0x141c60d30  gamebryo/corelibs/niparticle/BSPSysHavokUpdateModifier.cpp:35
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
    virtual void s11();
    virtual void s12();
    virtual void s13();
    virtual void s14();
    virtual void s15();
    virtual void s16();
    virtual void s17();
    virtual void s18();
    virtual void s19();
    virtual void s20();
    virtual void s21();
    virtual void s22();
    virtual void s23();
    virtual void s24();
    virtual void s25();
    virtual __int64 s26(__int64);
};
struct vc1 {
    virtual void s0();
    virtual void s1();
};

struct SmartPtr {
    __int64 m_p; // +0x0
    __forceinline operator bool() const { return m_p != 0; }
    __forceinline vc1* operator->() const { return (vc1*)m_p; }
};

extern unsigned char BSTScatterTableKernel_deadbeef_NiObject_BSTScatterTableHeapAllocator_256[];
extern unsigned char BSTScatterTableKernel_deadbeef_NiObject_bool_256[];
extern unsigned char NiObjectNET_ms_cAppendCharacter[];
extern unsigned char NiObjectNET_ms_eCopyType[];
void BSTScatterTableBase_dtor_NiObject_BSTScatterTableHeapAllocator_256(__int64);
void BSTScatterTableBase_dtor_NiObject_bool_256(__int64);
void NiPSysMeshUpdateModifier_SetMeshAt(__int64, int, __int64, __int64);

void BSPSysHavokUpdateModifier_CopyUpdateModifier(__int64 self, __int64 arMeshModifier)
{
    unsigned int v1008;
    struct { __int64 q[15]; } lframe;

    __int64 v1009;
    __int64 v1010;
    __int64 v1011;
    __int64 v1012;

    unsigned int v1015;
    unsigned int v1014;
    unsigned int v1016;
    __int64 v1017;
    unsigned int v1018;
    __int64 v1020;
    __int64 v1019;
    __int64 v1021;
    __int64 v1022;
    __int64 v1027;
    __int64 v1036;
    unsigned int v1037;
    __int64 v1038;
    __int64 v1039;
    __declspec(align(16)) SmartPtr v_lh2;
    __int64 v1070;

    __int64 v1084;

    v1008 = (unsigned int)(*(unsigned short*)((char*)((__int64)(arMeshModifier)) + 0x42));
    v1009 = (unsigned int)((unsigned int)0);
    v1010 = (__int64)((__int64)BSTScatterTableKernel_deadbeef_NiObject_BSTScatterTableHeapAllocator_256);
    *(__int64*)((char*)((__int64)&lframe) + 24) = (__int64)(v1010);
    *(__int64*)((char*)((__int64)&lframe) + 12) = (__int64)(v1009);
    *(int*)((char*)((__int64)&lframe) + 20) = (int)((unsigned int)(v1009));
    v1011 = (__int64)((__int64)BSTScatterTableKernel_deadbeef_NiObject_bool_256);
    v1012 = (__int64)((__int64)(arMeshModifier));
    *(__int64*)((char*)((__int64)&lframe) + 72) = (__int64)(v1011);
    v1014 = (unsigned int)((int)(*(int*)NiObjectNET_ms_eCopyType));
    *(__int64*)((char*)((__int64)&lframe) + 40) = (__int64)(v1009);
    *(int*)((char*)((__int64)&lframe) + 96) = (int)(v1014);
    v1015 = (unsigned int)((unsigned char)(*NiObjectNET_ms_cAppendCharacter));
    *(__int64*)((char*)((__int64)&lframe) + 60) = (__int64)(v1009);
    *(int*)((char*)((__int64)&lframe) + 68) = (int)((unsigned int)(v1009));
    *(__int64*)((char*)((__int64)&lframe) + 88) = (__int64)(v1009);
    *(int*)((char*)((__int64)&lframe) + 112) = (int)((int)0x3f800000u);
    *(unsigned char*)((char*)((__int64)&lframe) + 100) = (unsigned char)((unsigned char)(v1015));
    *(int*)((char*)((__int64)&lframe) + 108) = (int)((int)1065353216);
    *(int*)((char*)((__int64)&lframe) + 104) = (int)((int)1065353216);
    v1016 = (unsigned int)((unsigned int)(v1009));
    if (v1008 != (unsigned int)0) {
        v1017 = (unsigned int)((unsigned int)(v1009));
        do {
            v1018 = (unsigned int)(*(unsigned short*)((char*)(v1012) + 66));
            if (v1016 < v1018) {
                v1019 = (__int64)(*(__int64*)((char*)(v1012) + 56));
                v1020 = (__int64)(*(__int64*)((char*)(v1017) + v1019));
                if (v1020 != (__int64)0) {
                    v1021 = (__int64)(*(__int64*)((char*)(v1020)));
                    v1022 = (__int64)((__int64)&lframe);
                    v1027 = (__int64)((vc0*)(v1020))->s26((__int64)(v1022));
                    v1036 = (__int64)((__int64)&v_lh2);
                    v1037 = (unsigned int)(v1016);
                    v1038 = (__int64)(((__int64)((__int64)(self))));
                    v1039 = (__int64)(v1027);
                    v_lh2.m_p = v1009;
                    NiPSysMeshUpdateModifier_SetMeshAt((__int64)(v1038), (int)((unsigned int)(v1037)), (__int64)(v1039), (__int64)&v_lh2);
                    if (v_lh2) {
                        long cnt = _InterlockedDecrement((long*)((char*)v_lh2.operator->() + 8));
                        if (cnt == 0) {
                            v_lh2.operator->()->s1();
                        }
                    }
                }
            }
            v1016 = (unsigned int)(v1016 + (unsigned int)1);
            v1017 = (__int64)(v1017 + (__int64)8);
        } while (v1008 > v1016);
    }
    v1070 = (__int64)((__int64)&lframe + (__int64)56);
    BSTScatterTableBase_dtor_NiObject_bool_256((__int64)(v1070));
    v1084 = (__int64)((__int64)&lframe + (__int64)8);
    BSTScatterTableBase_dtor_NiObject_BSTScatterTableHeapAllocator_256((__int64)(v1084));
    return;
}

// @f4 0x141c60e60  gamebryo/corelibs/niparticle/BSPSysHavokUpdateModifier.cpp:171
// Same code as 0x14019c020 (matched). Original name unknown.
void BSPSysHavokUpdateModifier_CreateObject();

void CreateNS_BSPSysHavokUpdateModifier_Create(void)
{
    BSPSysHavokUpdateModifier_CreateObject();
    return;
}

// @f4 0x141c60ea0
namespace ns_NiPSysMeshUpdateModifier_dtor {
struct NiPSysMeshUpdateModifier;

struct NiPSysMeshUpdateModifier
{
	char pad00[0x30];
	void** pVtable30;
	unsigned __int64 m_kMeshes_m_pBase;
};

extern void* NiTArray_vftable_NiAVObject_NiTNewInterface[];
void NiTNewInterface_NiPointer_NiAVObject_Deallocate(unsigned __int64);
void NiPSysModifier_dtor(NiPSysMeshUpdateModifier*);

void NiPSysMeshUpdateModifier_dtor(NiPSysMeshUpdateModifier* apThis)
{
	apThis->pVtable30 = NiTArray_vftable_NiAVObject_NiTNewInterface;
	NiTNewInterface_NiPointer_NiAVObject_Deallocate(apThis->m_kMeshes_m_pBase);
	NiPSysModifier_dtor(apThis);
}
}   // namespace ns_NiPSysMeshUpdateModifier_dtor

// @f4 0x141c60ed0  gamebryo/corelibs/nimain/nismartpointer.h:143
// src: REASONED; Retains the new reference before releasing the old one.
OwnedRef** NiPointer_NiPSysRotationModifier_operator_assign_BSPSysHavokUpdateModifier(OwnedRef** destination, OwnedRef* const* source) {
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

// @f4 0x141c60f10  gamebryo/corelibs/nimain/nismartpointer.h:155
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
RefCell42a* NiPointer_NiPSysRotationModifier_operator_assign_BSPSysHavokUpdateModifier_2(RefCell42a* self, RefCounted42a* next)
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

// @f4 0x141c60f70
namespace ns_BSPSysHavokUpdateModifier_scalar_deleting_dtor {
// The modifier's virtual table and the pointer array's virtual table.
extern const void* const BSPSysHavokUpdateModifier_vftable[];
extern const void* const NiTArray_vftable_NiAVObject_NiTNewInterface[];

extern int MemoryManager_Instance_uiinitFence;
extern uint64_t MemoryManager_Instance_cbuffer;

struct ICollisionObjectHandler
{
    virtual ~ICollisionObjectHandler();
};

struct NiPSysRotationModifier
{
    virtual void unk00();
    virtual void DeleteThis();

    long m_uiRefCount;      // 0x08
};

void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void MemoryManager_Deallocate(uint64_t* heap, void* object, int mode);

// src: RTTI (class name; this is its virtual function slot 0)
class BSPSysHavokUpdateModifier
{
public:
    const void* const* vtable;  // 0x00
    uint64_t unk08, unk10, unk18, unk20, unk28;
    const void* const* unk30;
    void* m_kMeshes_m_pBase;
    uint64_t unk40;
    ICollisionObjectHandler* pCollisionObjectHandler;
    NiPSysRotationModifier* spRotationModifier_m_pObject;

    void* BSPSysHavokUpdateModifier_scalar_deleting_dtor(uint32_t flags);
};

void NiTNewInterface_NiPointer_NiAVObject_Deallocate(void* array);
void NiPSysModifier_dtor(BSPSysHavokUpdateModifier* object);

void* BSPSysHavokUpdateModifier::BSPSysHavokUpdateModifier_scalar_deleting_dtor(uint32_t flags)
{
    vtable = BSPSysHavokUpdateModifier_vftable;

    if (pCollisionObjectHandler) {
        delete pCollisionObjectHandler;
        pCollisionObjectHandler = 0;
    }

    NiPSysRotationModifier* handle = spRotationModifier_m_pObject;
    if (handle && _InterlockedDecrement(&handle->m_uiRefCount) == 0)
        handle->DeleteThis();

    unk30 = NiTArray_vftable_NiAVObject_NiTNewInterface;
    NiTNewInterface_NiPointer_NiAVObject_Deallocate(m_kMeshes_m_pBase);
    NiPSysModifier_dtor(this);

    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, 0);
    }
    return this;
}
}   // namespace ns_BSPSysHavokUpdateModifier_scalar_deleting_dtor

// @f4 0x141c61080  gamebryo/corelibs/niparticle/BSPSysHavokUpdateModifier.h:26
namespace ns_BSPSysHavokUpdateModifier_GetRTTI {
extern const NiRTTI BSPSysHavokUpdateModifier_ms_RTTI;

class BSPSysHavokUpdateModifier {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* BSPSysHavokUpdateModifier::GetRTTI() const
{
    return &BSPSysHavokUpdateModifier_ms_RTTI;
}
}   // namespace ns_BSPSysHavokUpdateModifier_GetRTTI

// @f4 0x141c61090  gamebryo/corelibs/nimain/NiParticlesData.inl:58
struct C {
    long long unk00;
    long long unk08;
    long long unk10;
    long long unk18;
    long long unk20;
    long long unk28;
    long long unk30;
    long long unk38;
    long long unk40;
    long long unk48;
    long long unk50;
    long long unk58;
    void* unk60;
};

void* NiParticlesData_GetRotationAxes(C* self)
{
    return self->unk60;
}

// @f4 0x141c610a0  gamebryo/corelibs/niparticle/NiPSysData.inl:26
namespace ns_NiPSysData_GetRotationSpeeds {
struct NiPSysData {
    uint8_t pad0[0x98];
    void* m_pfRotationSpeeds;
    void* GetRotationSpeeds();
};

void* NiPSysData::GetRotationSpeeds()
{
    return m_pfRotationSpeeds;
}
}   // namespace ns_NiPSysData_GetRotationSpeeds

// @f4 0x141c610b0  gamebryo/corelibs/niparticle/NiParticleInfo.h:58
struct NiParticleInfo {
    void* f000; int f008;
    float m_fAge;
    float QAge();
};

// src: reasoned - float accessor at offset 0xc
float NiParticleInfo::QAge()
{
    return m_fAge;
}

// @f4 0x141c610c0  gamebryo/corelibs/niparticle/NiParticleInfo.h:41
void* NiParticleInfo_QVelocity(void* value)
{
    return value;
}

// @f4 0x141c610d0  gamebryo/corelibs/nimain/nismartpointer.h:82
namespace ns_NiPointer_NiPSysRotationModifier_Release {
// NiPointer_NiPSysRotationModifier_Release: drops one reference to the given object and lets it delete itself (virtual function 1) at zero.
// src: reasoned (name unknown)

class NiPSysRotationModifier {
public:
    virtual void Unk00();
    virtual void DeleteThis();  // 08

        volatile long refCount;  // 08
};

struct Object {
    uint64_t unk00;  // 00

    void NiPointer_NiPSysRotationModifier_Release(NiPSysRotationModifier* a_object);
};

void Object::NiPointer_NiPSysRotationModifier_Release(NiPSysRotationModifier* apObject)
{
    if (apObject && _InterlockedDecrement(&apObject->refCount) == 0) {
        apObject->DeleteThis();
    }
}
}   // namespace ns_NiPointer_NiPSysRotationModifier_Release

// @f4 0x141c610f0  gamebryo/corelibs/niparticle/NiParticleInfo.h:74
namespace ns_NiParticleInfo_SetLastUpdate {
struct NiParticleInfo {
    void* f000; void* f008; int f010;
    float m_fLastUpdate;
    void SetLastUpdate(float value);
};

// src: reasoned - float accessor at offset 0x14
void NiParticleInfo::SetLastUpdate(float aLastUpdate)
{
    m_fLastUpdate = aLastUpdate;
}
}   // namespace ns_NiParticleInfo_SetLastUpdate

// @f4 0x142af25c0  gamebryo/corelibs/niparticle/BSPSysHavokUpdateModifier.cpp:18
namespace ns_init_BSPSysHavokUpdateModifier_HavokUpdateModTagS {
class BSFixedString;

extern BSFixedString BSPSysHavokUpdateModifier_HavokUpdateModTagS;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_BSPSysHavokUpdateModifier_HavokUpdateModTagS();

// src: The initializer's string literal supplies the name.
void InitializeBSPSysHavokUpdateModifierFixedString()
{
    BSFixedString_ctor_char(&BSPSysHavokUpdateModifier_HavokUpdateModTagS, "BSPSysHavokUpdateModifier");
    atexit_atonexit(atexit_BSPSysHavokUpdateModifier_HavokUpdateModTagS);
}
}   // namespace ns_init_BSPSysHavokUpdateModifier_HavokUpdateModTagS

// @f4 0x142af25f0  gamebryo/corelibs/niparticle/BSPSysHavokUpdateModifier.cpp:16
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSPSysHavokUpdateModifier_ms_RTTI;
extern TypeInfo NiPSysMeshUpdateModifier_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSPSysHavokUpdateModifier type by name.  src: STRING "BSPSysHavokUpdateModifier"
void init_BSPSysHavokUpdateModifier_ms_RTTI()
{
    NiRTTI_ctor(&BSPSysHavokUpdateModifier_ms_RTTI, "BSPSysHavokUpdateModifier", &NiPSysMeshUpdateModifier_ms_RTTI);
}

// @f4 0x142bfe280
namespace ns_atexit_BSPSysHavokUpdateModifier_HavokUpdateModTagS {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BSPSysHavokUpdateModifier_HavokUpdateModTagS;
void BSFixedString_dtor(void *object);

void atexit_BSPSysHavokUpdateModifier_HavokUpdateModTagS() { BSFixedString_dtor(&BSPSysHavokUpdateModifier_HavokUpdateModTagS); }
}   // namespace ns_atexit_BSPSysHavokUpdateModifier_HavokUpdateModTagS
