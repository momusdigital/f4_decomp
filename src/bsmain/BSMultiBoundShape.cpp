// Functions of bsmain/BSMultiBoundShape in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include <cstdint>
#include "NiObject.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include "NiRefObject.h"

// @f4 0x141cc2bb0  bsmain/BSMultiBoundShape.cpp:88
void NiObject_LoadBinary();

void BSMultiBoundShape_LoadBinary(void)
{
    NiObject_LoadBinary();
    return;
}

// @f4 0x141cc2bc0  bsmain/BSMultiBoundShape.cpp:97
void NiObject_LinkObject();

void BSMultiBoundShape_LinkObject(void)
{
    NiObject_LinkObject();
    return;
}

// @f4 0x141cc2bd0  bsmain/BSMultiBoundShape.cpp:109
namespace ns_BSMultiBoundShape_RegisterStreamables {
struct BSMultiBoundShape
{
    bool BSMultiBoundShape_RegisterStreamables();
    bool NiObject_RegisterStreamables(); // the base class test
};

// Forwards to the base class test.
bool BSMultiBoundShape::BSMultiBoundShape_RegisterStreamables()
{
    return NiObject_RegisterStreamables() != false;
}
}   // namespace ns_BSMultiBoundShape_RegisterStreamables

// @f4 0x141cc2bf0  bsmain/BSMultiBoundShape.cpp:123
void NiObject_SaveBinary();

void BSMultiBoundShape_SaveBinary(void)
{
    NiObject_SaveBinary();
    return;
}

// @f4 0x141cc2c00  bsmain/BSMultiBoundShape.cpp:133
void NiObject_IsEqual();

void BSMultiBoundShape_IsEqual(void)
{
    NiObject_IsEqual();
    return;
}

// @f4 0x141cc2c10  bsmain/BSMultiBoundShape.cpp:63
class BSMultiBoundShape;

BSMultiBoundShape* BSMultiBoundShape_CreateClone(BSMultiBoundShape* self)
{
    return self;
}

// @f4 0x141cc2c20  bsmain/BSMultiBoundShape.cpp:73
namespace ns_BSMultiBoundShape_CopyMembers {
struct BSMultiBoundShape;
struct Arg1;

struct BSMultiBoundShape
{
	char pad00[0x10];
	unsigned int kCullResult;
    void CopyMembers(Arg1* apArg1);
};

struct Arg1
{
	char pad00[0x10];
	unsigned int u10;
};

void NiObject_CopyMembers();

void BSMultiBoundShape::CopyMembers(Arg1* pDest)
{
	NiObject_CopyMembers();
	unsigned int u102 = kCullResult;
	pDest->u10 = u102;
}
}   // namespace ns_BSMultiBoundShape_CopyMembers

// @f4 0x141cc2c50  bsmain/BSMultiBoundShape.cpp:44
namespace ns_BSMultiBoundShape_ctor {
// The constructor of BSMultiBoundShape: builds the base part, sets its own vtable and clears the 32-bit value at +0x10.
// src: RTTI (the vtable it stores)

// The base part. Its out-of-line constructor (0x141b94ee0, which also sets the base's vtable) has no bound name yet, so
// this stand-in only forwards to it.
class __declspec(novtable) Base {
public:
    Base() { NiObject_ctor(); }
    virtual ~Base();

    void NiObject_ctor();  // the base part's constructor body

    uint64_t unk08;  // 08
};

// src: RTTI
class BSMultiBoundShape : public Base {
public:
    BSMultiBoundShape();
    virtual ~BSMultiBoundShape();

    uint32_t value;  // 10
};

BSMultiBoundShape::BSMultiBoundShape() : value(0)
{
}
}   // namespace ns_BSMultiBoundShape_ctor

// @f4 0x141cc2c80  bsmain/BSMultiBoundShape.cpp:49
class BSMultiBoundShape;

bool BSMultiBoundShape_GetPointWithin(const BSMultiBoundShape*)
{
    return false;
}

// @f4 0x141cc2c90  bsmain/BSMultiBoundShape.cpp:51
class BSMultiBoundShape;

void BSMultiBoundShape_SetCenter(BSMultiBoundShape*)
{
}

// @f4 0x141cc2ca0  bsmain/BSMultiBoundShape.cpp:53
class BSMultiBoundShape;

bool BSMultiBoundShape_MoveToWorld(const BSMultiBoundShape*)
{
    return true;
}

// @f4 0x141cc2cb0  bsmain/BSMultiBoundShape.cpp:166
namespace ns_BSMultiBoundShape_VisibleAgainstActiveOccluders {
class NiPlane
{
public:
    NiPoint3 normal;  // 00
    float constant;   // 0C
};

class NiFrustumPlanes
{
public:
    NiPlane cullingPlanes[6];  // 00
    uint32_t activePlanes;     // 60
};

class NiCamera : public NiObject
{
public:
    uint64_t m_kName_pData;            // 10
    uint64_t m_spControllers_m_pObject;            // 18
    uint64_t pExtra;            // 20
    uint64_t m_pkParent;            // 28
    uint64_t unk30;            // 30
    uint64_t unk38;            // 38
    uint64_t unk40;            // 40
    uint64_t unk48;            // 48
    uint64_t unk50;            // 50
    uint64_t unk58;            // 58
    uint64_t unk60;            // 60
    uint64_t unk68;            // 68
    uint64_t unk70;            // 70
    uint64_t unk78;            // 78
    uint64_t unk80;            // 80
    uint64_t unk88;            // 88
    uint64_t unk90;            // 90
    uint64_t unk98;            // 98
    NiPoint3 worldTranslate;   // A0
};

class NiCullingProcess
{
public:
    virtual ~NiCullingProcess();

    uint64_t unk08;               // 08
    uint64_t m_pkVisibleSet;               // 10
    NiCamera* camera;             // 18
    uint64_t unk20;               // 20
    uint64_t unk28;               // 28
    uint64_t unk30;               // 30
    uint32_t unk38;               // 38
    NiFrustumPlanes frustumPlanes;  // 3C
    uint64_t unkA0;               // A0
    uint64_t unkA8;               // A8
    uint64_t unkB0;               // B0
    uint64_t unkB8;               // B8
    uint64_t unkC0;               // C0
    uint64_t unkC8;               // C8
    uint64_t unkD0;               // D0
    uint64_t unkD8;               // D8
    uint64_t unkE0;               // E0
    uint64_t unkE8;               // E8
    uint64_t unkF0;               // F0
    uint64_t unkF8;               // F8
    uint64_t unk100;              // 100
    uint64_t unk108;              // 108
    uint64_t unk110;              // 110
    uint64_t unk118;              // 118
    uint64_t unk120;              // 120
    uint64_t unk128;              // 128
    uint64_t unk130;              // 130
    uint64_t unk138;              // 138
    uint64_t unk140;              // 140
    uint64_t unk148;              // 148
    uint64_t unk150;              // 150
    int32_t cullMode;             // 158
};

class BSOcclusionShape : public NiObject
{
public:
    virtual bool GetIsPlane();  // src: reasoned name (BSOcclusionPlane returns true)
    virtual bool GetIsBox();

    uint64_t unk10;          // 10
    uint64_t unk18;          // 18
    uint64_t unk20;          // 20
    uint64_t unk28;          // 28
    uint64_t unk30;          // 30
    uint64_t unk38;          // 38
    uint64_t unk40;          // 40
    uint64_t unk48;          // 48
    uint32_t frustumState;   // 50
};

class BSOcclusionPlane : public BSOcclusionShape
{
public:
    bool WithinAdjustedFrustum(const NiPoint3& viewPoint);
    const NiFrustumPlanes& GetFrustumPlanes(const NiPoint3& viewPoint);
};

class BSOcclusionBox : public BSOcclusionShape
{
public:
    bool WithinFrustum(const NiCamera& camera, const NiFrustumPlanes& planes);
    bool UpdateFrustumPlanes(const NiCamera& camera);

    uint64_t unk58;                 // 58
    uint64_t unk60;                 // 60
    uint64_t unk68;                 // 68
    NiFrustumPlanes frustumPlanes;  // 70
    uint32_t unkD4;                 // D4
    uint64_t unkD8;                 // D8
    NiFrustumPlanes viewPlanes;     // E0
};

class BSMultiBoundShape : public NiObject
{
public:
    virtual void QType() = 0;
    virtual void QMultiBoundRadius() = 0;
    virtual void Unk42() = 0;
    virtual void Unk43() = 0;
    virtual bool WithinFrustum(const NiFrustumPlanes& planes) const = 0;
    virtual bool CompletelyWithinFrustum(const NiFrustumPlanes& planes) const = 0;

    bool VisibleAgainstActiveOccluders(const NiPoint3& akViewPoint, NiCullingProcess& akCuller, BSOcclusionShape* apOccluder);

    uint32_t cullResult;  // 10
};

// src: PC_PDB_2019 0x141cc2cb0
bool BSMultiBoundShape::VisibleAgainstActiveOccluders(const NiPoint3& akViewPoint, NiCullingProcess& akCuller, BSOcclusionShape* apOccluder)
{
    if (akCuller.cullMode == 1 || akCuller.cullMode == 3 || !apOccluder)
        return true;

    if (apOccluder->GetIsPlane()) {
        BSOcclusionPlane* plane = static_cast<BSOcclusionPlane*>(apOccluder);
        if (plane->frustumState == 0) {
            bool withinFrustum = plane->WithinAdjustedFrustum(akCuller.camera->worldTranslate);
            plane->frustumState = withinFrustum ? 1 : 3;
            if (!withinFrustum)
                return true;
        } else if (plane->frustumState != 1) {
            return true;
        }
        const NiFrustumPlanes& occluderPlanes = plane->GetFrustumPlanes(akViewPoint);
        if (CompletelyWithinFrustum(occluderPlanes)) {
            cullResult = 2;
            return false;
        }
    } else {
        BSOcclusionBox* box = static_cast<BSOcclusionBox*>(apOccluder);
        if (box->frustumState == 0) {
            bool withinFrustum = box->WithinFrustum(*akCuller.camera, akCuller.frustumPlanes);
            box->frustumState = withinFrustum ? 1 : 3;
            if (!withinFrustum)
                return true;
        } else if (box->frustumState != 1) {
            return true;
        }
        box->UpdateFrustumPlanes(*akCuller.camera);
        if (CompletelyWithinFrustum(box->frustumPlanes) && CompletelyWithinFrustum(box->viewPlanes)) {
            cullResult = 2;
            return false;
        }
    }
    return true;
}
}   // namespace ns_BSMultiBoundShape_VisibleAgainstActiveOccluders

// @f4 0x141cc2df0
extern volatile long NiRefObject_ms_uiObjects;


inline NiRefObject::~NiRefObject() {
    _InterlockedDecrement(&NiRefObject_ms_uiObjects);
}

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

NiRefObject* BSMultiBoundShape_scalar_deleting_dtor(NiRefObject* object,
                                           uint32_t deletionFlags) {
    object->NiRefObject::~NiRefObject();
    if (deletionFlags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}

// @f4 0x141cc2e70  bsmain/BSMultiBoundShape.h:52
namespace ns_BSMultiBoundShape_GetRTTI {
struct NiRTTI;
extern const NiRTTI BSMultiBoundShape_ms_RTTI;

class BSMultiBoundShape {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* BSMultiBoundShape::GetRTTI() const
{
    return &BSMultiBoundShape_ms_RTTI;
}
}   // namespace ns_BSMultiBoundShape_GetRTTI

// @f4 0x141cc2e80  bsmain/BSOcclusionShape.h:78
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
    int unk2c;
    int unk30;
    int unk34;
    int unk38;
    int unk3c;
    int unk40;
    int unk44;
    int unk48;
    int unk4c;
    int unk50;
};
int BSOcclusionShape_QCullResult(const UnknownRecord* record)
{
    return record->unk50;
}

// @f4 0x142af4960  bsmain/BSMultiBoundShape.cpp:29
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSMultiBoundShape_ms_RTTI;
extern TypeInfo NiObject_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSMultiBoundShape type by name.  src: STRING "BSMultiBoundShape"
void init_BSMultiBoundShape_ms_RTTI()
{
    NiRTTI_ctor(&BSMultiBoundShape_ms_RTTI, "BSMultiBoundShape", &NiObject_ms_RTTI);
}
