// Functions of gamebryo/corelibs/nimain/NiGeometry in the original source (src: PDB 1.10.155).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <stdint.h>
#include <stddef.h>
#include "NiTransform.h"
#include <xmmintrin.h>
#include <string.h>
#include <cstdint>
#include <new>
#include "shared/BSFixedStringIBSTCreatorIProcedureEntry.h"
#include "shared/HashMap.h"
#include "NiObject.h"
#include "shared/Part.h"
#include "shared/HashEntry.h"
#include "shared/HashTable.h"
#include "fields/NiGeometry.h"
#include "types/NiStream.h"
#include "types/BSDynamicTriShape.h"
#include "types/BSFadeNode.h"
#include "types/BSGeometry.h"
#include "types/BSLines.h"
#include "types/BSMultiBoundNode.h"
#include "types/BSSegmentedTriShape.h"
#include "types/BSSubIndexTriShape.h"
#include "types/NiSkinInstance.h"
#include "shared/NiBinaryStream.h"
#include "types/BSTriShape.h"
#include "types/NiRTTI.h"
#include "types/NiGeometry.h"
#include "types/NiShadeProperty.h"

// @f4 0x141bc69c0  gamebryo/corelibs/nimain/NiGeometry.cpp:284
namespace ns_NiGeometry_CopyMembers {
// src: PC_PDB_2019 0x141bc69c0 (declaration types; members are read and written at byte offsets)

uint8_t* NiObject_CreateSharedClone(uint8_t*, uint8_t*);
void NiAVObject_CopyMembers(uint8_t*, uint8_t*, uint8_t*);

void NiGeometry_CopyMembers(uint8_t* self, uint8_t* pkDest, uint8_t* kCloning)
{
    uint8_t* v0;
    uint8_t* v1;
    uint64_t t0;
    uint8_t* createSharedClone;
    uint64_t t2;
    int32_t interlockedDecrement;
    uint64_t t4;
    uint64_t t5;
    uint8_t* createSharedClone2;
    ((void (*)(uint8_t*, uint64_t))*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)(pkDest) + 0x1e0))(pkDest, *(uint64_t *)&((fields::NiGeometry *)self)->m_spModelData_m_pObject);
    NiAVObject_CopyMembers(self, pkDest, kCloning);
    t0 = *(uint64_t*)(self + 0x128);
    if ((t0 != (uint64_t)0)) {
        createSharedClone = NiObject_CreateSharedClone((uint8_t*)t0, kCloning);
        t2 = *(uint64_t*)(pkDest + 0x128);
        if ((t2 != (uint64_t)createSharedClone)) {
            if (((uint64_t)createSharedClone != (uint64_t)0)) {
                _InterlockedIncrement((long*)(createSharedClone + 0x8));
                v0 = createSharedClone;
            } else {
                v0 = 0;
            }
            *(uint64_t*)(pkDest + 0x128) = (uint64_t)v0;
            if ((t2 != (uint64_t)0)) {
                interlockedDecrement = _InterlockedDecrement((long*)((uint8_t*)(uint8_t*)t2 + 0x8));
                if ((interlockedDecrement == 0)) {
                    ((void (*)())*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)t2) + 0x8))();
                }
            }
        }
    }
    t4 = *(uint64_t*)(self + 0x120);
    if ((t4 != (uint64_t)0)) {
        t5 = *(uint64_t*)(pkDest);
        createSharedClone2 = NiObject_CreateSharedClone((uint8_t*)t4, kCloning);
        ((void (*)(uint8_t*, uint8_t*))*(uint8_t**)((uint8_t*)(uint8_t*)t5 + 0x150))(pkDest, createSharedClone2);
        v1 = (uint8_t*)t5;
    } else {
        v1 = self;
    }
}
}   // namespace ns_NiGeometry_CopyMembers

// @f4 0x141bc6a80  gamebryo/corelibs/nimain/NiGeometry.cpp:365
namespace ns_NiGeometry_LoadBinary {
// src: PC_PDB_2019 0x141bc6a80 (declaration types; members are read and written at byte offsets)

void BSFixedString_ctor(uint8_t*);
void BSFixedString_dtor(uint8_t*);
void NiAVObject_LoadBinary(uint8_t*, uint8_t*);
void NiStream_LoadFixedString(uint8_t*, uint8_t*);
void NiStream_ReadLinkID(uint8_t*);

void NiGeometry_LoadBinary(uint8_t* self, uint8_t* kStream)
{
    uint8_t m_uiActiveMaterial_notused[4];
    uint64_t kName[1];
    uint8_t bDefaultMaterialDirtyFlag;
    uint32_t uiNumMaterials;
    uint8_t uiMaterialExtraData[4];
    uint64_t v0;
    uint64_t v1;
    uint32_t v2;
    uint64_t v3;
    uint32_t v4;
    uint64_t t0;
    uint64_t t1;
    uint64_t r2;
    uint8_t* t3;
    uint64_t t4;
    uint64_t t5;
    uint64_t r6;
    uint64_t t7;
    uint64_t t8;
    uint64_t r9;
    uint64_t t10;
    uint64_t t11;
    uint64_t r12;
    NiAVObject_LoadBinary(self, kStream);
    NiStream_ReadLinkID(kStream);
    NiStream_ReadLinkID(kStream);
    t0 = *(uint64_t*)(kStream + 0x398);
    uiNumMaterials = 0;
    t1 = *(uint64_t*)((uint8_t*)(uint8_t*)t0);
    r2 = ((uint64_t (*)(uint64_t, uint8_t*, uint32_t))*(uint8_t**)((uint8_t*)(uint8_t*)t1 + 0x28))(t0, (uint8_t*)&uiNumMaterials, (0 + 4));
    t3 = *(uint8_t**)((uint8_t*)(uint8_t*)t1 + 0x28);
    *(uint64_t*)((uint8_t*)(uint8_t*)t0 + 0x8) = (*(uint64_t*)((uint8_t*)(uint8_t*)t0 + 0x8) + r2);
    if ((uiNumMaterials > 0)) {
        v0 = r2;
        v1 = t0;
        v2 = 0;
        do {
            BSFixedString_ctor(((uint8_t*)kName));
            NiStream_LoadFixedString(kStream, ((uint8_t*)kName));
            t4 = *(uint64_t*)(kStream + 0x398);
            t5 = *(uint64_t*)((uint8_t*)(uint8_t*)t4);
            r6 = ((uint64_t (*)(uint64_t, uint8_t*, uint32_t))*(uint8_t**)((uint8_t*)(uint8_t*)t5 + 0x28))(t4, (uiMaterialExtraData), 4);
            *(uint64_t*)((uint8_t*)(uint8_t*)t4 + 0x8) = (*(uint64_t*)((uint8_t*)(uint8_t*)t4 + 0x8) + r6);
            BSFixedString_dtor(((uint8_t*)kName));
            v1 = t4;
            v2 = (v2 + 1);
        } while ((v2 < uiNumMaterials));
        v3 = v1;
        v4 = v2;
    } else {
        v3 = t0;
        v4 = 0;
    }
    t7 = *(uint64_t*)(kStream + 0x398);
    t8 = *(uint64_t*)((uint8_t*)(uint8_t*)t7);
    r9 = ((uint64_t (*)(uint64_t, uint8_t*, uint32_t))*(uint8_t**)((uint8_t*)(uint8_t*)t8 + 0x28))(t7, (m_uiActiveMaterial_notused), 4);
    *(uint64_t*)((uint8_t*)(uint8_t*)t7 + 0x8) = (*(uint64_t*)((uint8_t*)(uint8_t*)t7 + 0x8) + r9);
    t10 = *(uint64_t*)(kStream + 0x398);
    bDefaultMaterialDirtyFlag = (uint8_t)0x0;
    t11 = *(uint64_t*)((uint8_t*)(uint8_t*)t10);
    r12 = ((uint64_t (*)(uint64_t, uint8_t*, uint32_t))*(uint8_t**)((uint8_t*)(uint8_t*)t11 + 0x28))(t10, (uint8_t*)&bDefaultMaterialDirtyFlag, 1);
    *(uint64_t*)((uint8_t*)(uint8_t*)t10 + 0x8) = (*(uint64_t*)((uint8_t*)(uint8_t*)t10 + 0x8) + r12);
    NiStream_ReadLinkID(kStream);
    NiStream_ReadLinkID(kStream);
}
}   // namespace ns_NiGeometry_LoadBinary

// @f4 0x141bc6b80  gamebryo/corelibs/nimain/NiGeometry.cpp:399
namespace ns_NiGeometry_LinkObject {
struct NiGeometry;
struct Object2;
struct NiGeometryData;
struct NiSkinInstance;
struct NiRefObject;
struct Object6;

struct NiGeometry
{
    Object6* m0; // +0x0
    uint8_t pad8[0x120];
    NiRefObject* m128; // +0x128
    NiGeometryData* m_spModelData; // +0x130
    NiSkinInstance* m_spSkinInstance; // +0x138
};

struct Object2
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};

struct NiGeometryData
{
    virtual void vf0();
    virtual void* DeleteThis();
    int m_uiRefCount; // +0x8
};

struct NiSkinInstance
{
    virtual void vf0();
    virtual void* DeleteThis();
    int m_uiRefCount; // +0x8
};

struct NiRefObject
{
    virtual void vf0();
    virtual void* DeleteThis();
    int m_uiRefCount; // +0x8
};

struct Object6
{
    uint8_t pad0[0x150];
    void* m150; // +0x150
};


void* NiAVObject_LinkObject(void*, void*);
Object2* NiStream_GetObjectFromLinkID(void*);

void NiGeometry_LinkObject(NiGeometry* apArg1, void* kStream)
{
    NiAVObject_LinkObject(apArg1, kStream);
    Object2* result2 = NiStream_GetObjectFromLinkID(kStream);
    if (apArg1->m_spModelData != (void*)result2)
    {
        NiGeometryData* value4 = apArg1->m_spModelData;
        if (result2 != 0)
        {
            void* value3 = apArg1->m_spModelData;
            _InterlockedIncrement((long*)&result2->m8);
            value4 = (NiGeometryData*)value3;
        }
        apArg1->m_spModelData = (NiGeometryData*)result2;
        if (value4 != 0)
        {
            long count0 = _InterlockedDecrement((long*)&value4->m_uiRefCount);
            if (count0 == 0)
            {
                value4->DeleteThis();
            }
        }
    }
    Object2* result4 = NiStream_GetObjectFromLinkID(kStream);
    if (apArg1->m_spSkinInstance != (void*)result4)
    {
        NiSkinInstance* value8 = apArg1->m_spSkinInstance;
        if (result4 != 0)
        {
            void* value7 = apArg1->m_spSkinInstance;
            _InterlockedIncrement((long*)&result4->m8);
            value8 = (NiSkinInstance*)value7;
        }
        apArg1->m_spSkinInstance = (NiSkinInstance*)result4;
        if (value8 != 0)
        {
            if (_InterlockedDecrement((long*)&value8->m_uiRefCount) == 0)
            {
                value8->DeleteThis();
            }
        }
    }
    Object2* result6 = NiStream_GetObjectFromLinkID(kStream);
    if (apArg1->m128 != (void*)result6)
    {
        NiRefObject* value12 = apArg1->m128;
        if (result6 != 0)
        {
            void* value11 = apArg1->m128;
            _InterlockedIncrement((long*)&result6->m8);
            value12 = (NiRefObject*)value11;
        }
        apArg1->m128 = (NiRefObject*)result6;
        if (value12 != 0)
        {
            if (_InterlockedDecrement((long*)&value12->m_uiRefCount) == 0)
            {
                value12->DeleteThis();
            }
        }
    }
    Object6* value14 = apArg1->m0;
    Object2* result8 = NiStream_GetObjectFromLinkID(kStream);
    ((void (*)(void*, Object2*))value14->m150)(apArg1, result8);
}
}   // namespace ns_NiGeometry_LinkObject

// @f4 0x141bc6c70  gamebryo/corelibs/nimain/NiGeometry.cpp:418
namespace ns_NiGeometry_RegisterStreamables {
// Registers the geometry and then its skin instance, geometry data, effect state and property state with the
// stream.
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

// The base class's own registration (NiAVObject::RegisterStreamables).
class NiAVObject : public NiObject
{
public:
    bool NiAVObject_RegisterStreamables(NiStream& stream);
};

// src: RTTI (NiGeometry); its four object fields named by their RTTI types or roles.
class NiGeometry : public NiAVObject
{
public:
    bool NiGeometry_RegisterStreamables(NiStream& stream);

    unsigned char unknown010[0x110];
    NiObject* propertyState;
    NiObject* effectState;
    NiObject* skinInstance;
    NiObject* geometryData;
};

bool NiGeometry::NiGeometry_RegisterStreamables(NiStream& kStream)
{
    if (!NiAVObject::NiAVObject_RegisterStreamables(kStream))
        return false;
    skinInstance->RegisterStreamables(kStream);
    if (geometryData)
        geometryData->RegisterStreamables(kStream);
    if (effectState)
        effectState->RegisterStreamables(kStream);
    if (propertyState)
        propertyState->RegisterStreamables(kStream);
    return true;
}
}   // namespace ns_NiGeometry_RegisterStreamables

// @f4 0x141bc6d10  gamebryo/corelibs/nimain/NiGeometry.cpp:442
namespace ns_NiGeometry_SaveBinary {


class NiStream {
public:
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
    virtual void SaveLinkID(const NiObject* pkObject);   // slot 11

    uint8_t unknown08[0x3a0 - 8];
    NiBinaryStream* output;
};

class NiAVObject {
public:
    virtual void v0();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void v3();
    virtual void v4();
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
    virtual void SaveBinary(NiStream& kStream);
    uint8_t pad08[0x120 - 8];
};

template <class T>
inline void NiStreamSaveBinary(NiStream& kStream, const T& value)
{
    kStream.output->Write(&value, sizeof(T));
}

class NiGeometry : public NiAVObject {
public:
    virtual void SaveBinary(NiStream& kStream);

    NiObject* spProperties[2];   // 0x120
    NiObject* m_spModelData;     // 0x130
    NiObject* m_spSkinInstance;  // 0x138
};

// src: PC_PDB_2019 0x141bc6d10
void NiGeometry::SaveBinary(NiStream& kStream)
{
    NiAVObject::SaveBinary(kStream);
    kStream.SaveLinkID(m_spModelData);
    kStream.SaveLinkID(m_spSkinInstance);
    unsigned int uiNumMaterials = 0;
    NiStreamSaveBinary(kStream, uiNumMaterials);
    NiStreamSaveBinary(kStream, 0u);
    bool bDefaultMaterialDirtyFlag = false;
    NiStreamSaveBinary(kStream, bDefaultMaterialDirtyFlag);
    kStream.SaveLinkID(spProperties[1]);
    kStream.SaveLinkID(spProperties[0]);
}
}   // namespace ns_NiGeometry_SaveBinary

// @f4 0x141bc6df0  gamebryo/corelibs/nimain/NiGeometry.cpp:461
namespace ns_NiGeometry_IsEqual {
// src: modding community (Gamebryo NiObject: IsEqual is vtable slot 31)
class NiGeometryPart {
public:
    virtual ~NiGeometryPart();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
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
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk30();
    virtual bool IsEqual(NiGeometryPart* other);
};

// src: RTTI (.?AVNiGeometry@@); fields from this function, names from the modding community (Gamebryo)
class NiTimeController;
class NiExtraDataContainer;
class NiNode;
class NiCollisionObject;
class NiGeometry {
public:
    virtual ~NiGeometry();

    void* unk008;
    void* m_kName_pData;
    NiTimeController* m_spControllers_m_pObject;
    NiExtraDataContainer* pExtra;
    NiNode* m_pkParent;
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
    NiCollisionObject* m_spCollisionObject_m_pObject;
    void* m_uFlags_Flags;
    void* uiUserData;
    void* unk118;
    void* unk120;
    void* unk128;
    NiGeometryPart* modelData;     // 130
    NiGeometryPart* skinInstance;  // 138
};

bool NiAVObject_IsEqual(NiGeometry* geometry, NiGeometry* other);  // NiAVObject::IsEqual

// src: modding community (NiObject::IsEqual, slot 31, overridden by NiGeometry) and RTTI. Equal when the object base is
// equal, both or neither are skinned (with equal skins), and the model data is equal.
bool IsEqual(NiGeometry* geometry, NiGeometry* pkObject)
{
    if (!NiAVObject_IsEqual(geometry, pkObject)) {
        return false;
    }
    NiGeometryPart* otherSkin = pkObject->skinInstance;
    NiGeometryPart* skin = geometry->skinInstance;
    bool otherUnskinned = otherSkin == 0;
    bool unskinned = skin == 0;
    if (unskinned != otherUnskinned) {
        return false;
    }
    if (geometry->skinInstance && !geometry->skinInstance->IsEqual(pkObject->skinInstance)) {
        return false;
    }
    return geometry->modelData->IsEqual(pkObject->modelData);
}
}   // namespace ns_NiGeometry_IsEqual

// @f4 0x141bc6e80  gamebryo/corelibs/nimain/NiGeometry.cpp:93
namespace ns_NiGeometry_dtor {
extern "C" void NiAVObject_dtor(void* self);
extern "C" void* NiGeometry_vftable;

struct RefCounted_141bc6e80 {
    uint8_t unk00[8];
    volatile long refCount;
};

class NiGeometryData;
struct NiGeometry {
    uint8_t unk00[0x130];
    void* m_spModelData;
    NiSkinInstance* m_spSkinInstance;
};

static inline void DecRef_141bc6e80(void* ptr)
{
    if (ptr != nullptr) {
        RefCounted_141bc6e80* rc = reinterpret_cast<RefCounted_141bc6e80*>(ptr);
        long old = _InterlockedDecrement(&rc->refCount);
        if (old == 0) {
            void** vtbl = *reinterpret_cast<void***>(ptr);
            reinterpret_cast<void(*)(void*)>(vtbl[1])(ptr);
        }
    }
}

extern "C" void NiGeometry_dtor(NiGeometry* self)
{
    *reinterpret_cast<void**>(self) = &NiGeometry_vftable;
    void** slot = &self->m_spModelData;
    void* p = *slot;
    if (p != nullptr) {
        *slot = nullptr;
        DecRef_141bc6e80(p);
    }
    DecRef_141bc6e80(self->m_spSkinInstance);
    DecRef_141bc6e80(*slot);
    int i = 1;
    do {
        slot -= 1;
        DecRef_141bc6e80(*slot);
        --i;
    } while (i >= 0);
    NiAVObject_dtor(self);
}
}   // namespace ns_NiGeometry_dtor

// @f4 0x141bc6f30  gamebryo/corelibs/nimain/NiGeometry.cpp:684
namespace ns_NiGeometry_UpdateDownwardPass {
// Updates the geometry downward as any object does, then refreshes it when bit 0 of the update data's flags is set.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

// src: RTTI (NiUpdateData); the flags field is named by its offset
class NiUpdateData
{
public:
    unsigned char unknown000[0x10];
    uint32_t Flags;   // 010
};

// src: RTTI (NiAVObject)
class NiAVObject
{
public:
    virtual ~NiAVObject();
    void NiAVObject_UpdateDownwardPass(NiUpdateData& data, uint32_t flags);   // NiAVObject's UpdateDownwardPass (src: CommonLibF4 NiAVObject.h, slot 30)
};

// src: RTTI (NiGeometry)
class NiGeometry : public NiAVObject
{
public:
    void NiGeometry_UpdateDownwardPass(NiUpdateData& data, uint32_t flags);   // NiGeometry's UpdateDownwardPass
    void NiGeometry_UpdatePropertyControllers(NiUpdateData& data);                   // refreshes the geometry for the update
};

void NiGeometry::NiGeometry_UpdateDownwardPass(NiUpdateData& UpdateData, uint32_t uFlags)
{
    NiAVObject::NiAVObject_UpdateDownwardPass(UpdateData, uFlags);
    if (UpdateData.Flags & 1)
        NiGeometry_UpdatePropertyControllers(UpdateData);
}
}   // namespace ns_NiGeometry_UpdateDownwardPass

// @f4 0x141bc6f70  gamebryo/corelibs/nimain/NiGeometry.cpp:691
namespace ns_NiGeometry_UpdateSelectedDownwardPass {
// Updates a geometry in a selective downward pass: its base class's update, then, when flag bit 3 is set, its own
// follow-up step.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class NiUpdateData;

class NiAVObject
{
public:
    bool TestFlag(uint32_t bit) const { return ((flags >> bit) & 1) != 0; }
    void NiAVObject_UpdateSelectedDownwardPass(NiUpdateData& data, uint32_t mode);   // NiAVObject::UpdateSelectedDownwardPass

    unsigned char unknown000[0x108];
    uint64_t flags;                      // src: CommonLibF4 NiAVObject.h
};

// src: RTTI (NiGeometry)
class NiGeometry : public NiAVObject
{
public:
    void NiGeometry_UpdateSelectedDownwardPass(NiUpdateData& data, uint32_t mode);
    void NiGeometry_UpdatePropertyControllers(NiUpdateData& data);
};

void NiGeometry::NiGeometry_UpdateSelectedDownwardPass(NiUpdateData& UpdateData, uint32_t uFlags)
{
    NiAVObject::NiAVObject_UpdateSelectedDownwardPass(UpdateData, uFlags);
    if (TestFlag(3))
        NiGeometry_UpdatePropertyControllers(UpdateData);
}
}   // namespace ns_NiGeometry_UpdateSelectedDownwardPass

// @f4 0x141bc6fb0  gamebryo/corelibs/nimain/NiGeometry.cpp:698
namespace ns_NiGeometry_UpdateRigidDownwardPass {
struct NiGeometry {
    char base[0x108];
    unsigned char flags;
};

void NiAVObject_UpdateSelectedDownwardPass(NiGeometry* geometry, NiStream* stream);
unsigned char NiGeometry_UpdatePropertyControllers(NiGeometry* geometry, NiStream* stream);

unsigned char NiGeometry_UpdateRigidDownwardPass(NiGeometry* geometry, NiStream* UpdateData) {
    NiAVObject_UpdateSelectedDownwardPass(geometry, UpdateData);
    const unsigned char dataFlags = geometry->flags >> 3;
    if (dataFlags & 1) {
        return NiGeometry_UpdatePropertyControllers(geometry, UpdateData);
    }
    return dataFlags;
}
}   // namespace ns_NiGeometry_UpdateRigidDownwardPass

// @f4 0x141bc6ff0  gamebryo/corelibs/nimain/NiGeometry.cpp:705
namespace ns_NiGeometry_UpdatePropertyControllers {
struct NiGeometry;
class NiProperty;
class Type2_120;

struct NiGeometry
{
	char pad00[0x108];
	unsigned __int64 m_uFlags;
	char pad110[0x10];
	Type2_120* p120;
	NiProperty* p128;
    void UpdatePropertyControllers(unsigned __int64 auiArg1);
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

class Type2_120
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

void NiGeometry::UpdatePropertyControllers(unsigned __int64 UpdateData)
{
	if (((unsigned char)(m_uFlags >> 0x2e) & 1))
	{
	NiProperty* p1282 = p128;
	if (p1282)
	{
	if (p1282->m_spControllers)
	{
	p1282->Update();
	}
	}
	Type2_120* p1202 = p120;
	if (p1202)
	{
	if (p1202->u18)
	{
	p1202->Update(UpdateData);
	}
	}
	}
}
}   // namespace ns_NiGeometry_UpdatePropertyControllers

// @f4 0x141bc7060  gamebryo/corelibs/nimain/NiGeometry.cpp:729
namespace ns_NiGeometry_GetRenderableTris {
class NiGeometry;

int NiGeometry_GetRenderableTris(const NiGeometry*)
{
    return 0;
}
}   // namespace ns_NiGeometry_GetRenderableTris

// @f4 0x141bc7070  gamebryo/corelibs/nimain/NiGeometry.cpp:109
namespace ns_NiGeometry_SetModelData {
// src: modding community (Gamebryo NiUpdateData: time, culler, flags)
struct GeometryUpdateData {
    float time;        // 00
    uint32_t unk04;
    void* culler;      // 08
    uint64_t flags;    // 10
    uint32_t unk18;    // 18
};

// src: reasoned. The object at +0x100 that is told about the new data; vtable slot 41 takes an update record.
class NiCollisionObject {
public:
    virtual ~NiCollisionObject();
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
    virtual void SetSceneGraphObject();
    virtual void Update(GeometryUpdateData& data);
};

// src: modding community (Gamebryo NiGeometryData: reference counted, DeleteThis is vtable slot 1)
class NiGeometryData {
public:
    virtual ~NiGeometryData();
    virtual void DeleteThis();

    volatile long refCount;  // 08
};

// src: RTTI (.?AVNiGeometry@@) seen through the members this function sets; a separate stand-in name because another
// function of this file declares NiGeometry for its comparison.
class NiTimeController;
class NiExtraDataContainer;
class NiNode;
struct NiGeometry {
    void* unk000;
    void* unk008;
    void* m_kName;
    NiTimeController* m_spControllers;
    NiExtraDataContainer* pExtra;
    NiNode* m_pkParent;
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
    NiCollisionObject* m_spCollisionObject;  // 100
    void* m_uFlags;
    void* uiUserData;
    void* unk118;
    void* unk120;
    void* unk128;
    NiGeometryData* m_spModelData;       // 130
};

// src: modding community (NiGeometry::SetModelData, slot 60) and RTTI. Takes the new model data: refreshes the
// listener first, then holds a reference on the data and drops the old one.
void SetModelData(NiGeometry* geometry, NiGeometryData* pkModelData)
{
    if (!pkModelData) {
        return;
    }
    if (geometry->m_spCollisionObject) {
        GeometryUpdateData UpdateData;
        UpdateData.time = 0.0f;
        UpdateData.culler = 0;
        UpdateData.flags = 0;
        UpdateData.unk18 = 0;
        geometry->m_spCollisionObject->Update(UpdateData);
    }
    NiGeometryData* old = geometry->m_spModelData;
    if (old != pkModelData) {
        _InterlockedIncrement(&pkModelData->refCount);
        geometry->m_spModelData = pkModelData;
        if (old && _InterlockedDecrement(&old->refCount) == 0) {
            old->DeleteThis();
        }
    }
}
}   // namespace ns_NiGeometry_SetModelData

// @f4 0x141bc7100  gamebryo/corelibs/nimain/NiGeometry.cpp:171
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_NiGeometry_ApplyTransform {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS

// Q14: Weight X before Y in the first column and Y before X in the other two.
template <int first, int second>
static inline __m128 rotateRow(const __m128 &row, const __m128 *world) {
    NiMatrix3 weighted;
    _mm_store_ps(weighted.m_pEntry[first].m_pt,
                 _mm_mul_ps(world[first], _mm_shuffle_ps(row, row, 0x55 * first)));
    _mm_store_ps(weighted.m_pEntry[second].m_pt,
                 _mm_mul_ps(world[second], _mm_shuffle_ps(row, row, 0x55 * second)));
    _mm_store_ps(weighted.m_pEntry[2].m_pt,
                 _mm_mul_ps(world[2], _mm_shuffle_ps(row, row, 0xaa)));
    return _mm_add_ps(_mm_add_ps(_mm_load_ps(weighted.m_pEntry[0].m_pt),
                                 _mm_load_ps(weighted.m_pEntry[1].m_pt)),
                      _mm_load_ps(weighted.m_pEntry[2].m_pt));
}

static inline NiMatrix3 multiply(const NiMatrix3& a, const NiMatrix3& b) {
    __m128 left[3], right[3];
    NiMatrix3 result;
    left[0] = _mm_load_ps(a.m_pEntry[0].m_pt);
    left[2] = _mm_load_ps(a.m_pEntry[2].m_pt);
    left[1] = _mm_load_ps(a.m_pEntry[1].m_pt);
    right[0] = _mm_load_ps(b.m_pEntry[0].m_pt);
    right[1] = _mm_load_ps(b.m_pEntry[1].m_pt);
    right[0] = rotateRow<0, 1>(right[0], left);
    right[2] = _mm_load_ps(b.m_pEntry[2].m_pt);
    right[1] = rotateRow<1, 0>(right[1], left);
    right[2] = rotateRow<1, 0>(right[2], left);
    _mm_store_ps(result.m_pEntry[0].m_pt, right[0]);
    _mm_store_ps(result.m_pEntry[1].m_pt, right[1]);
    _mm_store_ps(result.m_pEntry[2].m_pt, right[2]);
    return result;
}

static inline NiPoint3 transposeMultiply(const NiMatrix3& a, const NiPoint3& v) {
    NiPoint3 out;
    float y = v.y;
    float x = v.x;
    float z = v.z;
    out.y = a.m_pEntry[1].m_pt[0] * x + a.m_pEntry[1].m_pt[1] * y + a.m_pEntry[1].m_pt[2] * z;
    out.z = a.m_pEntry[2].m_pt[0] * x + a.m_pEntry[2].m_pt[1] * y + a.m_pEntry[2].m_pt[2] * z;
    out.x = a.m_pEntry[0].m_pt[0] * x + a.m_pEntry[0].m_pt[1] * y + a.m_pEntry[0].m_pt[2] * z;
    return out;
}

struct NiBound {
    NiPoint3 center;
    float radius;
    void ComputeFromData(int count, const NiPoint3* vertices);
};

struct NiGeometryData;
struct GeometryDataVTable {
    void* inherited[41];
    unsigned short (*activeVertices)(NiGeometryData*);
};
struct NiGeometryData {
    GeometryDataVTable* functions;
    unsigned char objectAndFlags[0x18];
    NiBound bound;
    NiPoint3* vertices;
    NiPoint3* normals;
};

struct NiGeometry {
    unsigned char objectNET[0x30];
    NiTransform local;
    NiTransform world;
    NiBound worldBound;
    unsigned char sceneAndGeometryState[0x70];
    NiGeometryData* modelData;

    void ApplyTransform(const NiMatrix3& rotation, const NiPoint3& translation, bool relative);
};

void NiGeometry::ApplyTransform(const NiMatrix3& kMat, const NiPoint3& kTrn,
                               bool bOnLeft) {
    unsigned short count = modelData->functions->activeVertices(modelData);
    NiPoint3* vertices = modelData->vertices;
    NiPoint3* normals = modelData->normals;
    if (bOnLeft) {
        NiMatrix3 kM1 = local.m_Rotate.TransposeTimes(multiply(kMat, local.m_Rotate));
        NiPoint3 displacement = (kTrn - local.m_Translate) + kMat * local.m_Translate;
        NiPoint3 offset;
        offset.y = local.m_Rotate.m_pEntry[1].v.x * displacement.x +
                   local.m_Rotate.m_pEntry[1].v.y * displacement.y +
                   local.m_Rotate.m_pEntry[1].v.z * displacement.z;
        offset.z = local.m_Rotate.m_pEntry[2].v.x * displacement.x +
                   local.m_Rotate.m_pEntry[2].v.y * displacement.y +
                   local.m_Rotate.m_pEntry[2].v.z * displacement.z;
        const float reciprocal = 1.0f / local.m_fScale;
        offset.x = local.m_Rotate.m_pEntry[0].v.x * displacement.x +
                   local.m_Rotate.m_pEntry[0].v.y * displacement.y +
                   local.m_Rotate.m_pEntry[0].v.z * displacement.z;
        offset = offset * reciprocal;
        if (vertices) {
            for (unsigned short i = 0; i < count; ++i) {
                vertices[i] = kM1 * vertices[i];
                vertices[i] += offset;
            }
        }
        if (normals) {
            NiMatrix3 inverse;
            kM1.Inverse(inverse);
            for (unsigned short i = 0; i < count; ++i) {
                normals[i] = transposeMultiply(inverse, normals[i]);
            }
        }
    } else {
        if (vertices) {
            for (unsigned short i = 0; i < count; ++i) {
                vertices[i] = kMat * vertices[i];
                vertices[i] += kTrn;
            }
        }
        if (normals) {
            NiMatrix3 inverse;
            kMat.Inverse(inverse);
            for (unsigned short i = 0; i < count; ++i) {
                normals[i] = transposeMultiply(inverse, normals[i]);
            }
        }
    }
    modelData->bound.ComputeFromData(count, vertices);
}
}   // namespace ns_NiGeometry_ApplyTransform
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x141bc77f0  gamebryo/corelibs/nimain/NiGeometry.cpp:126
namespace ns_NiGeometry_CalculateNormals {
struct NiGeometryData {
    virtual void a0();
    virtual void a1();
    virtual void a2();
    virtual void a3();
    virtual void a4();
    virtual void a5();
    virtual void a6();
    virtual void a7();
    virtual void a8();
    virtual void a9();
    virtual void a10();
    virtual void a11();
    virtual void a12();
    virtual void a13();
    virtual void a14();
    virtual void a15();
    virtual void a16();
    virtual void a17();
    virtual void a18();
    virtual void a19();
    virtual void a20();
    virtual void a21();
    virtual void a22();
    virtual void a23();
    virtual void a24();
    virtual void a25();
    virtual void a26();
    virtual void a27();
    virtual void a28();
    virtual void a29();
    virtual void a30();
    virtual void a31();
    virtual void a32();
    virtual void a33();
    virtual void a34();
    virtual void a35();
    virtual void a36();
    virtual void a37();
    virtual void a38();
    virtual void a39();
    virtual void a40();
    virtual void a41();
    virtual void a42();
    virtual void a43();
    virtual void target();
};
struct NiGeometry {
    char m_pad[0x130];
    NiGeometryData* m_spModelData;
};

void NiGeometry_CalculateNormals(NiGeometry* self) { self->m_spModelData->target(); }
}   // namespace ns_NiGeometry_CalculateNormals

// @f4 0x141bc7810  gamebryo/corelibs/nimain/NiGeometry.cpp:256
namespace ns_NiGeometry_CalculateConsistency {
class EntryBase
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
    virtual void Start();
    virtual void Stop();
    virtual void Update();
    virtual void SetTarget();
    virtual void IsTransformController();
    virtual bool IsVertexController();
};

struct NiTimeController : EntryBase
{
    uint8_t DeleteThis[0x38];
    NiTimeController* m_spNext;
};

class NiGeometryData;
struct NiGeometry
{
    uint8_t unknown000[0x18];
    NiTimeController* m_spControllers;
    uint8_t unknown020[0x110];
    NiGeometryData* m_spModelData;
};

void NiGeometryData_SetConsistency(void* target, int value);

void NiGeometry_CalculateConsistency(NiGeometry* object)
{
    int value = 0x4000;
    NiTimeController* current = object->m_spControllers;
    while (current)
    {
        if (current->IsVertexController())
        {
            value = 0;
            break;
        }
        current = current->m_spNext;
    }
    NiGeometryData_SetConsistency(object->m_spModelData, value);
}
}   // namespace ns_NiGeometry_CalculateConsistency

// @f4 0x141bc7870  gamebryo/corelibs/nimain/NiGeometry.cpp:298
namespace ns_NiGeometry_ProcessClone {
class NiCloningProcess;
class NiObject;
class NiAVObject;
class bhkBlendCollisionObject;
class bhkLimitedHingeConstraint;
class bhkNiCollisionObject;
class bhkNPCollisionObject;
class bhkRigidBody;
class NiControllerManager;
class NiGeometry;
class NiLight;
class NiNode;
class NiObjectGroup;
class NiParticles;
class NiParticleSystem;
class NiStream;
class NiSwitchNode;
class NiTriBasedGeom;
class NiTriShape;
class NiTriStrips;
struct NiRTTI;

class NiObject {
public:
  virtual ~NiObject();
  virtual void DeleteThis();
  virtual const NiRTTI *GetRTTI() const;
  virtual NiNode *IsNode();
  virtual const NiNode *IsNode() const;
  virtual NiSwitchNode *IsSwitchNode();
  virtual BSFadeNode *IsFadeNode();
  virtual BSMultiBoundNode *IsMultiBoundNode();
  virtual BSGeometry *IsGeometry();
  virtual NiTriStrips *IsTriStrips();
  virtual BSTriShape *IsTriShape();
  virtual BSDynamicTriShape *IsDynamicTriShape();
  virtual BSSegmentedTriShape *IsSegmentedTriShape();
  virtual BSSubIndexTriShape *IsSubIndexTriShape();
  virtual NiGeometry *IsNiGeometry();
  virtual NiTriBasedGeom *IsNiTriBasedGeom();
  virtual NiTriShape *IsNiTriShape();
  virtual NiParticles *IsParticlesGeom();
  virtual NiParticleSystem *IsParticleSystem();
  virtual BSLines *IsLinesGeom();
  virtual NiLight *IsLight();
  virtual bhkNiCollisionObject *IsBhkNiCollisionObject();
  virtual bhkBlendCollisionObject *IsBhkBlendCollisionObject();
  virtual bhkRigidBody *IsBhkRigidBody() const;
  virtual bhkLimitedHingeConstraint *IsBhkLimitedHingeConstraint();
  virtual bhkNPCollisionObject *IsbhkNPCollisionObject();
  virtual NiObject *CreateClone(NiCloningProcess &a_cloneData);
  virtual void LoadBinary(NiStream &a_stream);
  virtual void LinkObject(NiStream &a_stream);
  virtual bool RegisterStreamables(NiStream &a_stream);
  virtual void SaveBinary(NiStream &a_stream);
  virtual bool IsEqual(NiObject *a_object);
  virtual void ProcessClone(NiCloningProcess &);
  long m_uiRefCount;
};

extern void BSCRC32_GenerateCRC_uint64(unsigned int &aiCRC, unsigned __int64 auiData,
                          unsigned int aInitialValue);
extern void NiAVObject_ProcessClone(NiAVObject *self, NiCloningProcess &kCloning);
class NiCloningProcess {
public:
  struct Node {
    NiObject *key;
    NiObject *value;
    Node *next;
  };
  void *allocator;
  unsigned flags, capacity, freeCount, lastFree;
  Node *sentinel;
  void *allocStorage;
  Node *entries;

  Node *Find(NiObject *const &key) const {
    unsigned hash;
    BSCRC32_GenerateCRC_uint64(hash, reinterpret_cast<unsigned __int64>(key), 0);
    Node *found = 0;
    if (entries) {
      Node *node = entries + (hash & (capacity - 1));
      if (node && node->next) {
        do {
          if (node->key == key) {
            found = node;
            break;
          }
          node = node->next;
        } while (node && node != sentinel);
      }
    }
    return found;
  }
  bool Lookup(NiObject *const &key, NiObject *&value) const {
    Node *found = Find(key);
    bool exists = found != 0;
    if (exists)
      value = found->value;
    return exists;
  }
};

class NiAVObject : public NiObject {
  char sceneState[272];
};
class NiSkinInstance : public NiObject {};
template <class T> class NiPointer {
public:
  T *m_pObject;
  void operator=(T *value) {
    T *old = m_pObject;
    if (old != value) {
      if (value)
        _InterlockedIncrement(&value->m_uiRefCount);
      m_pObject = value;
      if (old && !_InterlockedDecrement(&old->m_uiRefCount))
        old->DeleteThis();
    }
  }
};

class NiGeometry : public NiAVObject {
public:
  NiPointer<class NiProperty> spProperties[2];
  NiPointer<class NiGeometryData> m_spModelData;
  NiPointer<NiSkinInstance> m_spSkinInstance;
  void *pRendererData;
  virtual void ProcessClone(NiCloningProcess &kCloning);
};

// src: PC_PDB_2019 0x141bc7870
void NiGeometry::ProcessClone(NiCloningProcess &kCloning) {
  NiAVObject_ProcessClone(this, kCloning);
  NiObject *pkClone = 0;
  kCloning.Lookup(this, pkClone);
  NiGeometry *pkGeom = static_cast<NiGeometry *>(pkClone);
  if (m_spSkinInstance.m_pObject) {
    if (kCloning.Lookup(m_spSkinInstance.m_pObject, pkClone))
      pkGeom->m_spSkinInstance = static_cast<NiSkinInstance *>(pkClone);
    else {
      pkGeom->m_spSkinInstance = static_cast<NiSkinInstance *>(
          m_spSkinInstance.m_pObject->CreateClone(kCloning));
      m_spSkinInstance.m_pObject->ProcessClone(kCloning);
    }
  }
}
}   // namespace ns_NiGeometry_ProcessClone

// @f4 0x141bc7a00  gamebryo/corelibs/nimain/NiGeometry.cpp:329
namespace ns_NiGeometry_PostLinkObject {
struct GeometryProperty {
    char base[0x18];
    void* reference;
};

struct NiGeometry {
    char base[0x108];
    uint64_t m_uFlags;
    char reserved[0x10];
    GeometryProperty* primaryProperty;
    GeometryProperty* secondaryProperty;
};

struct BinaryStream;
extern void NiObjectNET_PostLinkObject(NiGeometry*, BinaryStream*);

void NiGeometry_PostLinkObject(NiGeometry* geometry, BinaryStream* kStream)
{
    NiObjectNET_PostLinkObject(geometry, kStream);

    const uint64_t propertyFlag = UINT64_C(1) << 46;
    if (geometry->secondaryProperty && geometry->secondaryProperty->reference)
        geometry->m_uFlags |= propertyFlag;
    if (geometry->primaryProperty && geometry->primaryProperty->reference)
        geometry->m_uFlags |= propertyFlag;
}
}   // namespace ns_NiGeometry_PostLinkObject

// @f4 0x141bc7a60  gamebryo/corelibs/nimain/NiGeometry.cpp:237
namespace ns_NiGeometry_SetSelectiveUpdateFlags {
// Sets the selective-update flags of a geometry: its base class's part, then, when it has geometry data, sets
// flag bits 2 and 1 and reports an update that is not rigid.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class NiAVObject
{
public:
    void SetSelectiveUpdateFlags(bool& update, bool transforms, bool& rigid);   // NiAVObject::SetSelectiveUpdateFlags

    unsigned char unknown000[0x108];
    uint64_t flags;                      // src: CommonLibF4 NiAVObject.h
};


// src: RTTI (NiGeometry); geometryData named by its RTTI type (NiGeometryData).
class NiGeometry : public NiAVObject
{
public:
    void SetSelectiveUpdateFlags(bool& update, bool transforms, bool& rigid);

    unsigned char unknown110[0x28];
    NiObject* geometryData;
};

void NiGeometry::SetSelectiveUpdateFlags(bool& bSelectiveUpdate, bool bSelectiveUpdateTransforms, bool& bRigid)
{
    NiAVObject::SetSelectiveUpdateFlags(bSelectiveUpdate, bSelectiveUpdateTransforms, bRigid);
    if (geometryData)
    {
        flags |= 4;
        bSelectiveUpdate = true;
        flags |= 2;
        bRigid = false;
    }
}
}   // namespace ns_NiGeometry_SetSelectiveUpdateFlags

// @f4 0x141bc85e0  gamebryo/corelibs/nimain/NiGeometry.cpp:666
namespace ns_NiGeometry_CreateWorldNormals {
// src: PC_PDB_2019 0x141bc85e0 (declaration types; members are read and written at byte offsets)

extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t MemoryManager_Instance_uiinitFence[];
void MemoryManager_UpdateInitState(uint8_t*, uint8_t*);
uint8_t* MemoryManager_Allocate(uint8_t*, uint64_t, uint32_t, bool);
void NiMatrix3_TransformVectors(uint8_t*, uint16_t, uint8_t*, uint8_t*);

struct Point3Slot {
    float x, y, z;
    static void* operator new[](size_t sz)
    {
        if (*(uint32_t*)MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, MemoryManager_Instance_uiinitFence);
        return MemoryManager_Allocate(MemoryManager_Instance_cbuffer, sz, 0, false);
    }
};

uint8_t* NiGeometry_CreateWorldNormals(uint8_t* self)
{
    uint16_t n = *(uint16_t*)(*(uint8_t* *)&((fields::NiGeometry *)self)->m_spModelData_m_pObject + 0x10);
    if (n == 0)
        return 0;
    Point3Slot* p = new Point3Slot[n];
    uint8_t* d = *(uint8_t* *)&((fields::NiGeometry *)self)->m_spModelData_m_pObject;
    NiMatrix3_TransformVectors(self + 0x70, *(uint16_t*)(d + 0x10), *(uint8_t**)(d + 0x38), (uint8_t*)p);
    return (uint8_t*)p;
}
}   // namespace ns_NiGeometry_CreateWorldNormals

// @f4 0x141bc8690  gamebryo/corelibs/nimain/NiGeometry.cpp:73
namespace ns_NiGeometry_ctor {
inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    volatile long m_uiRefCount;
};

template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    NiPointer& operator=(T* pObject)
    {
        T* pOld = m_pObject;
        if (pOld != pObject)
        {
            if (pObject) _InterlockedIncrement((long*)&pObject->m_uiRefCount);
            m_pObject = pObject;
            if (pOld && AtomicDecrement(&pOld->m_uiRefCount) == 0) pOld->DeleteThis();
        }
        return *this;
    }
    T* m_pObject;
};

class NiProperty : public NiRefObject {};
class NiGeometryData : public NiRefObject {};

class NiAVObject_ctor_
{
public:
    virtual ~NiAVObject_ctor_();
    char pad[0x118];
    NiAVObject_ctor_() throw();
};

// src: PC_PDB_2019 0x141bc8690
class NiGeometry : public NiAVObject_ctor_
{
public:
    NiGeometry() throw();
    NiPointer<NiProperty> spProperties[2];   // 0x120
    NiPointer<NiGeometryData> m_spModelData; // 0x130
    NiPointer<NiSkinInstance> m_spSkinInstance; // 0x138
    void* pRendererData;                     // 0x140
};

NiGeometry::NiGeometry() throw() : pRendererData(0)
{
    spProperties[1] = 0;
    spProperties[0] = 0;
}
}   // namespace ns_NiGeometry_ctor

// @f4 0x141bc8930  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_NiGeometry_VertexDist_NiGeometry {
// The value stored under a table key.  src: reasoned name
struct LookupValue {
    uint32_t m_value0;
    uint32_t m_value1;
    uint32_t m_value2;
};

// One 0x18-byte entry of the table's bucket chains: the key, the value it maps
// to and the next entry of the same chain.  src: reasoned name
struct HashEntry {
    uint32_t m_key;        // 0x00
    LookupValue m_value;   // 0x04
    HashEntry* m_next;     // 0x10
};

// The table walked by the lookup: the bucket count and the end of every chain.
// src: reasoned name
struct HashTable {
    uint32_t m_unknown00;    // 0x00
    uint32_t m_bucketCount;  // 0x04
    uint8_t m_unknown08[8];  // 0x08
    HashEntry* m_chainEnd;   // 0x10
};

// Finds the entry with the key inside the bucket the hash selects and copies
// its value to the caller's output when one exists.  src: reasoned name
bool FindEntry(HashTable* table, HashEntry* apTable, uint32_t auiHashValue,
               const uint32_t* aKey, LookupValue* aValue)
{
    HashEntry* result = 0;
    if (apTable != 0) {
        HashEntry* entry = &apTable[(table->m_bucketCount - 1) & auiHashValue];
        if (entry != 0 && entry->m_next != 0) {
            uint32_t lookupKey = *aKey;
            do {
                if (entry->m_key == lookupKey) {
                    result = entry;
                    break;
                }
                entry = entry->m_next;
            } while (entry != 0 && entry != table->m_chainEnd);
        }
    }
    bool found = result != 0;
    if (found) {
        *aValue = result->m_value;
    }
    return found;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_NiGeometry_VertexDist_NiGeometry

// @f4 0x141bc89a0  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_NiGeometry {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void BSTScatterTableBase_KillTable_NiGeometry(uint8_t* self, void (*aFunctor)(void*, void*), bool abFreeMemory) {
    uint8_t* table = *reinterpret_cast<uint8_t**>(self + 0x20);
    if (table != nullptr) {
        uint32_t i = *reinterpret_cast<const uint32_t*>(self + 4);
        while (i != 0) {
            --i;
            if (*reinterpret_cast<void* const*>(table + 16) != nullptr) {
                aFunctor(table, table + 4);
                *reinterpret_cast<void**>(table + 16) = nullptr;
            }
            table += 24;
        }
        if (abFreeMemory) {
            HeapFree(*reinterpret_cast<void**>(self + 0x20));
            *reinterpret_cast<uint32_t*>(self + 4) = 0;
            *reinterpret_cast<void**>(self + 0x20) = nullptr;
        }
    } else {
        *reinterpret_cast<uint32_t*>(self + 4) = 0;
    }
    uint32_t cap = *reinterpret_cast<const uint32_t*>(self + 4);
    *reinterpret_cast<uint32_t*>(self + 8) = cap;
    *reinterpret_cast<uint32_t*>(self + 0xc) = cap;
}
}   // namespace ns_BSTScatterTableBase_KillTable_NiGeometry

// @f4 0x141bc8a60  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_NiGeometry_VertexDist_NoOpPreviousValueFunctor {
struct VertexDist {
    uint32_t iVertexDest;
    uint32_t iVertexDest2;
    uint32_t fDistance;
};

struct Entry {
    uint32_t key;
    VertexDist value;
    Entry* next;
};

struct Table {
    uint32_t field_00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t field_0c;
    Entry* sentinel;
};

Entry* BSTScatterTableKernel_GetNewEntry_NiGeometry(Table* table, Entry* entries);
void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, int flags);

inline void Fill(Entry* entry, Entry* next, const uint32_t* key, const VertexDist* value)
{
    entry->key = *key;
    entry->value = *value;
    entry->next = next;
}

inline Entry* Find(Table* table, Entry* start, const uint32_t* key)
{
    Entry* entry = start;
    do {
        if (entry->key == *key) {
            return entry;
        }
        entry = entry->next;
    } while (entry != table->sentinel);
    return 0;
}

// Inserts or updates an entry in a chained scatter table.
bool BSTScatterTableKernel_SetAt_NiGeometry_VertexDist_NoOpPreviousValueFunctor(Table* table, Entry* entries, uint32_t auiHashValue, const uint32_t* aKey, const VertexDist* aValue)
{
    bool inserted = false;
    if (entries) {
        Entry* slot = &entries[size_t(auiHashValue) & (table->capacity - 1)];
        if (!slot->next) {
            Fill(slot, table->sentinel, aKey, aValue);
            --table->freeCount;
            inserted = true;
        } else {
            Entry* found = Find(table, slot, aKey);
            if (found) {
                found->value = *aValue;
                inserted = true;
            } else {
                Entry* fresh = BSTScatterTableKernel_GetNewEntry_NiGeometry(table, entries);
                if (fresh) {
                    uint32_t occupantHash;
                    BSCRC32_GenerateCRC_2(&occupantHash, slot->key, 0);
                    Entry* home = &entries[size_t(occupantHash) & (table->capacity - 1)];
                    if (slot == home) {
                        Fill(fresh, slot->next, aKey, aValue);
                        slot->next = fresh;
                    } else {
                        while (home->next != slot) {
                            home = home->next;
                        }
                        memcpy_s(fresh, sizeof(*fresh), slot, sizeof(*slot));
                        home->next = fresh;
                        Fill(slot, table->sentinel, aKey, aValue);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_NiGeometry_VertexDist_NoOpPreviousValueFunctor

// @f4 0x141bc8c00  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_uint_NiGeometry_VertexDist_BSTScatterTableKernel {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void BSCRC32_GenerateCRC_2(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt_NiGeometry_VertexDist_NoOpPreviousValueFunctor(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash_NiGeometry(Object* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl_uint_NiGeometry_VertexDist_BSTScatterTableKernel(Object* object, uint32_t* aKey, void* aValue, void* arPreviousValue)
{
    Key key;
    BSCRC32_GenerateCRC_2(&key, *aKey, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt_NiGeometry_VertexDist_NoOpPreviousValueFunctor(object, object->field_20, value, aKey, aValue, arPreviousValue))
        BSTScatterTableBase_Rehash_NiGeometry(object);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_uint_NiGeometry_VertexDist_BSTScatterTableKernel

// @f4 0x141bc8e60  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_NiGeometry {
extern "C" {
void BSTScatterTableKernel_NoOpFunctor_NiGeometry(void* entry, void* val);
void MemoryManager_UpdateInitState(void* a, void* b);
void MemoryManager_Deallocate(void* a, void* b, uint64_t c);
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint32_t MemoryManager_Instance_cbuffer;
}

void BSTScatterTableBase_dtor_NiGeometry(uint8_t* self)
{
    uint8_t* entries = *reinterpret_cast<uint8_t**>(self + 0x20);
    if (entries) {
        uint32_t count = *reinterpret_cast<uint32_t*>(self + 4);
        while (count) {
            --count;
            if (*reinterpret_cast<void**>(entries + 16)) {
                BSTScatterTableKernel_NoOpFunctor_NiGeometry(entries, entries + 4);
                *reinterpret_cast<void**>(entries + 16) = nullptr;
            }
            entries += 24;
        }
        void* buf = *reinterpret_cast<void**>(self + 0x20);
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, buf, 0);
        *reinterpret_cast<uint64_t*>(self + 4) = 0;
        *reinterpret_cast<void**>(self + 0x20) = nullptr;
        *reinterpret_cast<uint32_t*>(self + 0xc) = 0;
    } else {
        *reinterpret_cast<uint64_t*>(self + 4) = 0;
        *reinterpret_cast<uint32_t*>(self + 0xc) = 0;
    }
}
}   // namespace ns_BSTScatterTableBase_dtor_NiGeometry

// @f4 0x141bc8f90  gamebryo/corelibs/nimain/nismartpointer.h:155
namespace ns_NiPointer_NiGeometryData_operator_assign {
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct NiRefObject {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long m_uiRefCount;                       // 0x08
};

struct RefCell42a {
    NiRefObject* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* NiPointer_NiGeometryData_operator_assign(RefCell42a* self, NiRefObject* apObject)
{
    NiRefObject* prev = self->held;

    if (prev != apObject) {
        if (apObject != NULL) {
            _InterlockedIncrement(&apObject->m_uiRefCount);
        }
        self->held = apObject;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->m_uiRefCount) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(apObject));
            }
        }
    }

    return self;
}
}   // namespace ns_NiPointer_NiGeometryData_operator_assign

// @f4 0x141bc8fd0  gamebryo/corelibs/nimain/nismartpointer.h:155
namespace ns_NiPointer_NiSkinInstance_operator_assign {
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct NiRefObject {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long m_uiRefCount;                       // 0x08
};

struct RefCell42a {
    NiRefObject* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* NiPointer_NiSkinInstance_operator_assign(RefCell42a* self, NiRefObject* apObject)
{
    NiRefObject* prev = self->held;

    if (prev != apObject) {
        if (apObject != NULL) {
            _InterlockedIncrement(&apObject->m_uiRefCount);
        }
        self->held = apObject;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->m_uiRefCount) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(apObject));
            }
        }
    }

    return self;
}
}   // namespace ns_NiPointer_NiSkinInstance_operator_assign

// @f4 0x141bc90b0
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_NiGeometry {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

struct ResourceOwner
{
    void* dispatch;
    void* resourceState;
    void* resource;

    ResourceOwner* BSTScatterTableEntry_scalar_deleting_dtor_NiGeometry(uint32_t deletionFlags);
};

ResourceOwner* ResourceOwner::BSTScatterTableEntry_scalar_deleting_dtor_NiGeometry(uint32_t deletionFlags)
{
    resource = 0;
    if (deletionFlags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_NiGeometry

// @f4 0x141bc9100
namespace ns_NiGeometry_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, unsigned char);
void MemoryManager_UpdateInitState(void*, void*);
void NiGeometry_dtor(void*, int);

void* NiGeometry_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    NiGeometry_dtor(apArg1, apArg2);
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
}   // namespace ns_NiGeometry_scalar_deleting_dtor

// @f4 0x141bc9180  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_NiGeometry {
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_NiGeometry(ArrayAllocator*, uint32_t auiCount)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, auiCount * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_NiGeometry

// @f4 0x141bc9280  bscore/BSTScatterTable.h:1666

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_NiGeometry(void*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}

// @f4 0x141bc9370  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_NiGeometry_VertexDist_NiGeometry_2 {
// One entry of the hash map: key, value, chain link.
struct Entry {
    uint32_t key;            // 00
    void* value;             // 08
    Entry* next;    // 10 (null when the slot is empty)
};

// A BSTScatterTable keyed by uint32_t.
struct ScatterTable {
    char pad00[4];
    uint32_t capacity;          // 04
    char pad08[8];
    Entry* sentinel;   // 10 (end of chain)

    Entry* BSTScatterTableKernel_GetAt_NiGeometry(Entry* entries, uint32_t hash, const uint32_t& key);
};

// BSTScatterTable::find: the entry for `key` in the chain of its bucket, or null.
Entry* ScatterTable::BSTScatterTableKernel_GetAt_NiGeometry(Entry* apTable, uint32_t aHashValue, const uint32_t& aKey)
{
    Entry* result = NULL;
    if (apTable != NULL)
    {
        Entry* entry = &apTable[aHashValue & (capacity - 1)];
        if (entry != NULL && entry->next != NULL)
        {
            do
            {
                if (entry->key == aKey)
                {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry != NULL && entry != sentinel);
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_NiGeometry_VertexDist_NiGeometry_2

// @f4 0x141bc9400  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_NiGeometry {
struct VertexDist
{
    uint32_t a, b, c;
};

struct Entry
{
    uint32_t key;               // 0x00
    VertexDist value;      // 0x04
    Entry* next;      // 0x10
};

struct Table
{
    char pad00[4];
    uint32_t capacity;          // 0x04
    char pad08[8];
    Entry* sentinel;  // 0x10
    char pad18[8];
    Entry* entries;   // 0x20
};

void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);

static inline Entry* Find(Table* table, Entry* entries, uint32_t hash, const uint32_t* key)
{
    Entry* result = 0;
    if (entries)
    {
        Entry* entry = &entries[hash & (table->capacity - 1)];
        if (entry && entry->next)
        {
            do
            {
                if (entry->key == *key)
                {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }
    return result;
}

bool BSTScatterTableBase_GetAtImpl_NiGeometry(Table* table, const uint32_t* aKey, VertexDist* aValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *aKey, 0);
    Entry* entry = Find(table, table->entries, hash, aKey);
    bool found = entry != 0;
    if (found)
        *aValue = entry->value;
    return found;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_NiGeometry

// @f4 0x141bc94c0  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_NiGeometry {
// The same machine code as BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,IBSTCreator<IProcedure>*,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTStaticHashMapBase<BSFixedString,IBSTCreator<IProcedure>*,256,BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString,IBSTCreator<IProcedure>*,BSTScatterTableDefaultKVStorage>>,256>>::GetNewEntry(BSTScatterTableEntry<BSFixedString,IBSTCreator<IProcedure>*,BSTScatterTableDefaultKVStorage>*) (0x140011ca0); the declarations below are named after that copy's types.

// BSTScatterTableKernel for keys BSFixedString and values IBSTCreator<IProcedure>*: the counts of a hash table.
struct BSFixedStringIBSTCreatorIProcedureEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSFixedStringIBSTCreatorIProcedureEntry* BSTScatterTableKernel_GetNewEntry_NiGeometry(BSFixedStringIBSTCreatorIProcedureEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringIBSTCreatorIProcedureEntry* BSFixedStringIBSTCreatorIProcedureEntryKernel::BSTScatterTableKernel_GetNewEntry_NiGeometry(BSFixedStringIBSTCreatorIProcedureEntry* apTable)
{
    BSFixedStringIBSTCreatorIProcedureEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!apTable[freeIndex].next) {
                entry = &apTable[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_NiGeometry

// @f4 0x141bc9560  gamebryo/corelibs/nimain/NiGeometry.h:60
extern const NiRTTI NiGeometry_ms_RTTI;


// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiGeometry::GetRTTI() const
{
    return &NiGeometry_ms_RTTI;
}

// @f4 0x141bc9570  gamebryo/corelibs/nimain/NiGeometry.inl:103
namespace ns_NiGeometry_GetSkinInstance {
uintptr_t NiGeometry_GetSkinInstance(const void* record)
{
    const char* data = static_cast<const char*>(record);
    return *reinterpret_cast<const uintptr_t*>(data + 0x138);
}
}   // namespace ns_NiGeometry_GetSkinInstance

// @f4 0x141bc9580  gamebryo/corelibs/nimain/NiGeometry.inl:24
namespace ns_NiGeometry_GetVertexCount {
struct NiGeometryData {
    char unk00[0x10];
    unsigned short m_usVertices;  // 10
};

struct NiGeometry {
    char unk000[0x130];
    NiGeometryData* m_spModelData;  // 130
    unsigned short GetVertexCount() const;
};

// src: reasoned; the inner 16-bit value. Name unknown.
unsigned short NiGeometry::GetVertexCount() const
{
    return m_spModelData->m_usVertices;
}
}   // namespace ns_NiGeometry_GetVertexCount

// @f4 0x141bc9590  gamebryo/corelibs/nimain/NiGeometry.inl:29
namespace ns_NiGeometry_GetVertices {

struct NiGeometryData {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    Part part;  // 30
};

struct NiGeometry {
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
    NiGeometryData* inner;  // 130

    Part* NiGeometry_GetVertices();
};

Part* NiGeometry::NiGeometry_GetVertices()
{
    return &inner->part;
}
}   // namespace ns_NiGeometry_GetVertices

// @f4 0x141bc95a0  gamebryo/corelibs/nimain/NiGeometryData.h:219
namespace ns_NiGeometryData_GetVertices {
struct NiGeometryData {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint8_t unk30;
    void* GetVertices();
};

void* NiGeometryData::GetVertices() {
    return &unk30;
}
}   // namespace ns_NiGeometryData_GetVertices

// @f4 0x141bc95b0  bscore/BSTScatterTable.h:217
namespace ns_BSTScatterTableKernel_HashToEntry_BSTScatterTableTraits_NiGeometry_VertexDist_NiGeometry {
extern "C" uint64_t BSTScatterTableKernel_HashToEntry_BSTScatterTableTraits_NiGeometry_VertexDist_NiGeometry(void* rcx, uint64_t apTable, uint32_t auiHashValue) {
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);

    uint64_t mask = static_cast<uint64_t>(auiHashValue);
    uint64_t intermediate = static_cast<uint64_t>(val - 1) & mask;

    uint64_t offset = intermediate + (intermediate * 2);

    return apTable + (offset * 8);
}
}   // namespace ns_BSTScatterTableKernel_HashToEntry_BSTScatterTableTraits_NiGeometry_VertexDist_NiGeometry

// @f4 0x141bc95d0  bscore/BSTScatterTable.h:215
extern "C" uint64_t BSTScatterTableKernel_HashToEntry_BSTScatterTableTraits_NiGeometry_VertexDist_NiGeometry_2(void* rcx, uint64_t rdx, uint32_t r8) {
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);

    uint64_t mask = static_cast<uint64_t>(r8);
    uint64_t intermediate = static_cast<uint64_t>(val - 1) & mask;

    uint64_t offset = intermediate + (intermediate * 2);

    return rdx + (offset * 8);
}

// @f4 0x141bc95f0  bscore/BSTScatterTable.h:213
namespace ns_BSTScatterTableKernel_HashToIndex_NiGeometry {
// Maps an index onto this ring's live slot range (wrap size stored at +0x04).
unsigned int BSTScatterTableKernel_HashToIndex_NiGeometry(unsigned int* ring, unsigned int auiHashValue)
{
    return (ring[1] - 1) & auiHashValue;
}
}   // namespace ns_BSTScatterTableKernel_HashToIndex_NiGeometry

// @f4 0x141bc9600  bscore/BSTScatterTable.h:701
namespace ns_BSTScatterTableKernel_InitializeTable_NiGeometry {
// BSTScatterTableKernel_InitializeTable_NiGeometry: clears the pointer at +0x10 of each of the table's entries in the given block.
// src: reasoned (name unknown)

struct Entry {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    void*    value;  // 10
};
struct Table {
    uint32_t unk00;  // 00
    uint32_t count;  // 04

    void BSTScatterTableKernel_InitializeTable_NiGeometry(Entry* a_entries);
};

void Table::BSTScatterTableKernel_InitializeTable_NiGeometry(Entry* apTable)
{
    if (apTable) {
        for (uint32_t n = count; n; --n, ++apTable) {
            apTable->value = 0;
        }
    }
}
}   // namespace ns_BSTScatterTableKernel_InitializeTable_NiGeometry

// @f4 0x141bc9620  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_NiGeometry {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_NiGeometry()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_NiGeometry

// @f4 0x141bc9630  gamebryo/corelibs/nimain/NiGeometry.h:141
void *NiGeometry_QAlphaProperty(const void *object) {
  const char *bytes = static_cast<const char *>(object);
  return *reinterpret_cast<void *const *>(bytes + 0x120);
}

// @f4 0x141bc9640  bscore/BSTScatterTable.h:1615
namespace ns_BSTScatterTableDefaultKVStorage_unsigned_int_NiGeometry_VertexDist_QKey {
// Returns its argument unchanged.
void* BSTScatterTableDefaultKVStorage_unsigned_int_NiGeometry_VertexDist_QKey(void* object)
{
    return object;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_unsigned_int_NiGeometry_VertexDist_QKey

// @f4 0x141bc9650  bscore/BSTScatterTable.h:77
void* BSTScatterTableEntry_QKey_NiGeometry(void* value)
{
    return value;
}

// @f4 0x141bc9660  gamebryo/corelibs/nimain/NiGeometry.h:139
namespace ns_NiGeometry_QNiShadeProperty {
struct NiGeometry {
    char m_pad_0x0[0x128];
    void* m_value;
    void* QNiShadeProperty();
};

void* NiGeometry::QNiShadeProperty() { return m_value; }
}   // namespace ns_NiGeometry_QNiShadeProperty

// @f4 0x141bc9670  bscore/BSTScatterTable.h:163
namespace ns_BSTScatterTableKernel_QTerminatorAddr_NiGeometry {
extern char BSTScatterTableKernel_deadbeef_NiGeometry;

class BGSProcedureRangeExecState
{
public:
    const void* BSTScatterTableKernel_QTerminatorAddr_NiGeometry() const;
};

const void* BGSProcedureRangeExecState::BSTScatterTableKernel_QTerminatorAddr_NiGeometry() const
{
    return &BSTScatterTableKernel_deadbeef_NiGeometry;
}
}   // namespace ns_BSTScatterTableKernel_QTerminatorAddr_NiGeometry

// @f4 0x141bc9680  bscore/BSTScatterTable.h:1616
namespace ns_BSTScatterTableDefaultKVStorage_QValue_NiGeometry {
struct UnkObject {
    uint32_t unk00;
    uint8_t unk04;
};

void* BSTScatterTableDefaultKVStorage_QValue_NiGeometry(UnkObject* self) {
    return &self->unk04;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_QValue_NiGeometry

// @f4 0x141bc9690  bscore/BSTScatterTable.h:78
namespace ns_BSTScatterTableEntry_QValue_NiGeometry {
struct UnkObject {
    uint32_t unk00;
    uint8_t unk04;
};

void* BSTScatterTableEntry_QValue_NiGeometry(UnkObject* self) {
    return &self->unk04;
}
}   // namespace ns_BSTScatterTableEntry_QValue_NiGeometry

// @f4 0x141bc96a0  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_NiGeometry {
// Hash table grow: doubles the slot count (8 when empty), makes a new slot
// array, marks every slot empty, then re-inserts each used old slot and frees
// the old array.

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, size_t size, unsigned int alignment, bool aligned);
void MemoryManager_Deallocate(void* heap, void* memory, bool aligned);
void BSCRC32_GenerateCRC_2(unsigned int* hash, unsigned int key, unsigned int seed);

struct Entry_BSTScatterTableBase_Rehash_NiGeometry
{
    unsigned int key;
    unsigned int pad04;
    void* value;
    Entry_BSTScatterTableBase_Rehash_NiGeometry* next;
};

struct Table_BSTScatterTableBase_Rehash_NiGeometry
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    void* pad10;
    void* sentinel;
    Entry_BSTScatterTableBase_Rehash_NiGeometry* entries;
};

void BSTScatterTableKernel_SetAt_NiGeometry_VertexDist_BSTScatterTableHeapAllocator(Table_BSTScatterTableBase_Rehash_NiGeometry* table, Entry_BSTScatterTableBase_Rehash_NiGeometry* entries, unsigned int hash, Entry_BSTScatterTableBase_Rehash_NiGeometry* source);

void BSTScatterTableBase_Rehash_NiGeometry(Table_BSTScatterTableBase_Rehash_NiGeometry* table)
{
    unsigned int oldCapacity = table->capacity;
    Entry_BSTScatterTableBase_Rehash_NiGeometry* oldEntries = table->entries;
    unsigned int newCapacity = oldCapacity ? oldCapacity * 2 : 8;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    Entry_BSTScatterTableBase_Rehash_NiGeometry* entries = (Entry_BSTScatterTableBase_Rehash_NiGeometry*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, (size_t)newCapacity * sizeof(Entry_BSTScatterTableBase_Rehash_NiGeometry), 0, false);
    table->capacity = newCapacity;
    table->freeCount = newCapacity;
    table->entries = entries;
    table->freeIndex = newCapacity;

    if (entries)
    {
        for (unsigned int n = newCapacity; n; --n)
        {
            entries->next = 0;
            ++entries;
        }
    }

    if (oldEntries)
    {
        Entry_BSTScatterTableBase_Rehash_NiGeometry* e = oldEntries;
        while (oldCapacity)
        {
            --oldCapacity;
            if (e->next)
            {
                unsigned int hash;
                BSCRC32_GenerateCRC_2(&hash, e->key, 0);
                BSTScatterTableKernel_SetAt_NiGeometry_VertexDist_BSTScatterTableHeapAllocator(table, table->entries, hash, e);
            }
            ++e;
        }
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_NiGeometry

// @f4 0x141bc97e0  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_NiGeometry_VertexDist_BSTScatterTableHeapAllocator {


extern HashEntry* BSTScatterTableKernel_GetNewEntry_NiGeometry(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

bool BSTScatterTableKernel_SetAt_NiGeometry_VertexDist_BSTScatterTableHeapAllocator(HashTable* table, HashEntry* entries, uint32_t auiHashValue, const HashEntry* apEntry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(auiHashValue) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_NiGeometry(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_2(&residentHash, bucket->key, 0);
            HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), apEntry, sizeof(*apEntry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket)
                    home = home->next;
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
                bucket->next = table->chainEnd;
            }
        }
        inserted = true;
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_NiGeometry_VertexDist_BSTScatterTableHeapAllocator

// @f4 0x141bc9930  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_uint_NiGeometry_VertexDist_BSTScatterTableHeapAllocator {
void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_NiGeometry_VertexDist_NoOpPreviousValueFunctor(HashMap* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash_NiGeometry(HashMap* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_uint_NiGeometry_VertexDist_BSTScatterTableHeapAllocator(HashMap* map, const uint32_t* aKey, void* aValue)
{
    uint32_t hash = CalcHash(*aKey);
    bool existed;
    while (!BSTScatterTableKernel_SetAt_NiGeometry_VertexDist_NoOpPreviousValueFunctor(map, map->entries, hash, aKey, aValue, &existed))
    {
        BSTScatterTableBase_Rehash_NiGeometry(map);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_uint_NiGeometry_VertexDist_BSTScatterTableHeapAllocator

// @f4 0x142aefa60  gamebryo/corelibs/nimain/NiGeometry.cpp:40
namespace ns_init_NiGeometry_ms_RTTI {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiGeometry_ms_RTTI;
extern TypeInfo NiAVObject_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiGeometry type by name.  src: STRING "NiGeometry"
void init_NiGeometry_ms_RTTI()
{
    NiRTTI_ctor(&NiGeometry_ms_RTTI, "NiGeometry", &NiAVObject_ms_RTTI);
}
}   // namespace ns_init_NiGeometry_ms_RTTI
