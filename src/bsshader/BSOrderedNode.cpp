// Functions of bsshader/BSOrderedNode in the original source (src: PDB 1.10.155).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiBound.h"
#include <intrin.h>
#include <stdint.h>
#include "BSFixedString.h"
#include "NiObject.h"
#include "NiPoint3.h"
#include "NiPoint4.h"
#include "NiMatrix3.h"
#include "NiTransform.h"
#include "NiRefObject.h"
#include <xmmintrin.h>
#include "NiObjectNET.h"
#include "types/NiCollisionObject.h"

// @f4 0x1428be6d0  bsshader/BSOrderedNode.cpp:133
namespace ns_BSOrderedNode_CopyMembers {
struct BSOrderedNode;
struct Arg1;

struct BSOrderedNode
{
	char pad00[0x140];
	unsigned int u140;
	unsigned int u144;
	unsigned int u148;
	float StaticBound_m_fRadius;
	unsigned char bHasStaticBound;
    void CopyMembers(Arg1* apArg1);
};

struct Arg1
{
	char pad00[0x140];
	unsigned int u140;
	unsigned int u144;
	unsigned int u148;
	float f14c;
	unsigned char u150;
};

void BSNiNode_CopyMembers();

void BSOrderedNode::CopyMembers(Arg1* apDest)
{
	BSNiNode_CopyMembers();
	float f14c2 = StaticBound_m_fRadius;
	apDest->u140 = u140;
	apDest->u144 = u144;
	apDest->u148 = u148;
	apDest->f14c = f14c2;
	unsigned char u1502 = bHasStaticBound;
	apDest->u150 = (unsigned char)u1502;
}
}   // namespace ns_BSOrderedNode_CopyMembers

// @f4 0x1428be7f0  bsshader/BSOrderedNode.cpp:165
void NiNode_LinkObject();

void BSOrderedNode_LinkObject(void)
{
    NiNode_LinkObject();
    return;
}

// @f4 0x1428be800  bsshader/BSOrderedNode.cpp:171
unsigned char NiNode_RegisterStreamables();

bool BSOrderedNode_RegisterStreamables()
{
    unsigned char result = NiNode_RegisterStreamables();
    return result != 0;
}

// @f4 0x1428be820  bsshader/BSOrderedNode.cpp:181
extern "C" void NiNode_SaveBinary(void* self, void* arg);
extern "C" void NiBound_SaveBinary(void* self, void* arg);

struct Cls {
    uint8_t unk00[0x140];
    uint8_t field140[0x10];
    uint8_t field150[0x250];
};

struct Cls_arg {
    uint8_t unk00[0x3a0];
    void* field3a0;
};

extern "C" void BSOrderedNode_SaveBinary(Cls* self, Cls_arg* arg)
{
    NiNode_SaveBinary(self, arg);
    NiBound_SaveBinary(self->field140, arg);
    void* obj = arg->field3a0;
    void** vtable = *reinterpret_cast<void***>(obj);
    typedef uint64_t(__fastcall* Fn)(void*, void*, uint32_t);
    uint64_t result = reinterpret_cast<Fn>(vtable[6])(obj, self->field150, 1);
    *reinterpret_cast<uint64_t*>(reinterpret_cast<uint8_t*>(obj) + 8) += result;
}

// @f4 0x1428beb80  bsshader/BSOrderedNode.cpp:66
namespace ns_BSOrderedNode_OnVisible {
class NiCullingProcess;
class NiAVObject
{
public:
    virtual void av00();
    char unk08[0xa8];
    NiBound kWorldBound;
};
class NiNode : public NiAVObject
{
public:
    virtual void OnVisible(NiCullingProcess& arCuller);
};
class BSNiNode : public NiNode
{
public:
    char unk[0x30];
};
class NiCullingProcess
{
public:
    virtual void cv00();
    virtual void cv01();
    virtual void cv02();
    virtual void cv03();
    virtual void cv04();
    virtual void cv05();
    virtual void cv06();
    virtual void cv07();
    virtual void cv08();
    virtual void cv09();
    virtual void cv0a();
    virtual void cv0b();
    virtual void cv0c();
    virtual void cv0d();
    virtual void cv0e();
    virtual void cv0f();
    virtual void cv10();
    virtual void cv11();
    virtual void cv12();
    virtual void cv13();
    virtual void cv14();
    virtual void cv15();
    virtual void cv16();
    virtual void cv17();
    virtual void cv18();
    virtual void cv19();
    virtual void cv1a();
    virtual void cv1b();
    virtual void cv1c();
    virtual void cv1d();
    virtual void cv1e();
    virtual void cv1f();
    virtual void cv20();
    virtual void cv21();
    virtual void cv22();
    virtual void cv23();
    virtual void cv24();
    virtual void cv25();
    virtual void cv26();
    virtual void cv27();
    virtual void cv28();
    virtual void cv29();
    virtual void cv2a();
    virtual void BeginVisit(const NiBound* apBound, unsigned int auiFlags);
    virtual void EndVisit();
    char unk08[0x188];
    NiCullingProcess* pSubProcess;
    char unk198[0x80];
    NiBound* pCurBound;
    int iIndex;
    unsigned char ucFlagA;
    unsigned char ucFlagB;
};
class BSOrderedNode : public BSNiNode
{
public:
    char unk[0x38];
    virtual void OnVisible(NiCullingProcess& arCuller);
};
// src: PC_PDB_2019 0x1428beb80
void BSOrderedNode::OnVisible(NiCullingProcess& arCuller)
{
    NiCullingProcess* pSub = arCuller.pSubProcess;
    if (pSub)
    {
        pSub->BeginVisit(&kWorldBound, 0);
    }
    else
    {
        arCuller.iIndex = -1;
        arCuller.ucFlagA = 0;
        arCuller.ucFlagB = 1;
        arCuller.pCurBound = &kWorldBound;
    }
    NiNode::OnVisible(arCuller);
    if (pSub)
        pSub->EndVisit();
    else
        arCuller.ucFlagB = 0;
}
}   // namespace ns_BSOrderedNode_OnVisible

// @f4 0x1428bec30  bsshader/BSOrderedNode.cpp:111
namespace ns_BSOrderedNode_UpdateDownwardPass {
void NiNode_UpdateDownwardPass(void*);
void BSOrderedNode_UpdateOrderedBound(void*);

void BSOrderedNode_UpdateDownwardPass(void* apArg1)
{
    NiNode_UpdateDownwardPass(apArg1);
    BSOrderedNode_UpdateOrderedBound(apArg1);
}
}   // namespace ns_BSOrderedNode_UpdateDownwardPass

// @f4 0x1428bec60  bsshader/BSOrderedNode.cpp:121
void NiNode_UpdateSelectedDownwardPass(void*);
void BSOrderedNode_UpdateOrderedBound(void*);

void BSOrderedNode_UpdateSelectedDownwardPass(void* apArg1)
{
    NiNode_UpdateSelectedDownwardPass(apArg1);
    BSOrderedNode_UpdateOrderedBound(apArg1);
}

// @f4 0x1428bec90  bsshader/BSOrderedNode.cpp:94
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
namespace ns_BSOrderedNode_UpdateOrderedBound {
#define NIPOINT3COPY_SPECIAL_MEMBERS

class NiBound {
public:
    // Q14: Passes StaticBound.m_fRadius and m_kWorld.m_fScale as separate scalar arguments
    // so the radius load schedules before the center stores and the scale multiply stays after.
    void SetCenterAndScaledRadius(const NiPoint3& akCenter, float afRadius, float afScale)
    {
        m_kCenter = akCenter;
        m_fRadius = afRadius * afScale;
    }

    NiPoint3 m_kCenter;
    union {
        float m_fRadius;
        int m_iRadiusAsInt;
    };
};


class NiNode;

class NiAVObject : public NiObjectNET {
public:
    bool GetFixedBound() const { return ((m_uFlags >> 13) & 1) != 0; }

    NiNode* m_pkParent;
    NiTransform m_kLocal;
    NiTransform m_kWorld;
    NiBound m_kWorldBound;
    NiTransform m_kPreviousWorld;
    NiCollisionObject* m_spCollisionObject;
    unsigned __int64 m_uFlags;
    unsigned __int64 uiUserData;
    float fFadeAmount;
    unsigned char eMultType;
    unsigned char cMeshLODFadingLevel;
    unsigned char ucCurrentMeshLODLevel;
    unsigned char ucPreviousMeshLODLevel;
};

class NiNode : public NiAVObject {
public:
    void* m_pkChildrenData;
    unsigned int m_uiChildrenCapacity;
    unsigned int m_uiChildrenSize;
    unsigned int DirtyState;
    float fMeshLODFadeAmount;
};

class BSNiNode : public NiNode {
};

class BSOrderedNode : public BSNiNode {
protected:
    void UpdateOrderedBound();

public:
    NiBound StaticBound;
    bool bHasStaticBound;
};

// Q14: Inlined NiTransform::operator*(const NiPoint3&) using 16-byte aligned SIMD temporaries
// (shared NiPoint3A.h lacks align(16) and _mm_load_ps/_mm_store_ps operators, and NiTransform.h
// declares operator*(const NiPoint3&) out of line).
struct __declspec(align(16)) BSOrderedNode_AlignedPoint3 : public NiPoint3 {
    BSOrderedNode_AlignedPoint3(const NiPoint3& akPt) { x = akPt.x; y = akPt.y; z = akPt.z; }
    BSOrderedNode_AlignedPoint3(float afX, float afY, float afZ) { x = afX; y = afY; z = afZ; }
    BSOrderedNode_AlignedPoint3(const __m128& akVec) { _mm_store_ps(&x, akVec); }

    BSOrderedNode_AlignedPoint3 operator+(const BSOrderedNode_AlignedPoint3& akOther) const
    {
        return BSOrderedNode_AlignedPoint3(_mm_add_ps(_mm_load_ps(&x), _mm_load_ps(&akOther.x)));
    }

    BSOrderedNode_AlignedPoint3 operator*(float afScale) const
    {
        return BSOrderedNode_AlignedPoint3(_mm_mul_ps(_mm_load_ps(&x), _mm_set_ps1(afScale)));
    }

    unsigned char pad_000c[0x4];
};

static inline BSOrderedNode_AlignedPoint3 TransformPointToWorld(const NiTransform& akWorld, const NiPoint3& akPoint)
{
    return BSOrderedNode_AlignedPoint3(
               akWorld.m_Rotate.m_pEntry[0].v.x * akPoint.x +
                   akWorld.m_Rotate.m_pEntry[1].v.x * akPoint.y +
                   akWorld.m_Rotate.m_pEntry[2].v.x * akPoint.z,
               akWorld.m_Rotate.m_pEntry[0].v.y * akPoint.x +
                   akWorld.m_Rotate.m_pEntry[1].v.y * akPoint.y +
                   akWorld.m_Rotate.m_pEntry[2].v.y * akPoint.z,
               akWorld.m_Rotate.m_pEntry[0].v.z * akPoint.x +
                   akWorld.m_Rotate.m_pEntry[1].v.z * akPoint.y +
                   akWorld.m_Rotate.m_pEntry[2].v.z * akPoint.z) *
               akWorld.m_fScale +
           BSOrderedNode_AlignedPoint3(akWorld.m_Translate);
}

// src: PC_PDB_2019 0x1428bec90
void BSOrderedNode::UpdateOrderedBound()
{
    if (!GetFixedBound() || !bHasStaticBound)
        return;

    m_kWorldBound.SetCenterAndScaledRadius(
        TransformPointToWorld(m_kWorld, StaticBound.m_kCenter),
        StaticBound.m_fRadius,
        m_kWorld.m_fScale);
}
}   // namespace ns_BSOrderedNode_UpdateOrderedBound
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")

// @f4 0x1428bede0  bsshader/BSOrderedNode.cpp:143
// Same code as 0x14019c020 (matched). Original name unknown.
void BSOrderedNode_CreateObject();

void CreateNS_BSOrderedNode_Create(void)
{
    BSOrderedNode_CreateObject();
    return;
}

// @f4 0x1428bedf0
extern const void* const BSOrderedNode_vftable[];
void BSNiNode_dtor(void* object);
extern unsigned char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI BSOrderedNode; REASONED; destroys the object and conditionally releases its storage.
void* DeleteBSOrderedNode(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = BSOrderedNode_vftable;
    BSNiNode_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, true);
    }
    return object;
}

// @f4 0x1428bee50  bsshader/BSOrderedNode.h:24
namespace ns_BSOrderedNode_GetRTTI {
class NiRTTI;
class BSOrderedNode;
extern const NiRTTI BSOrderedNode_ms_RTTI;

// src: RTTI identifies the receiver of BSOrderedNode_GetRTTI_2. The modding community identifies slot 2 as GetRTTI.
const NiRTTI* BSOrderedNode_GetRTTI(const BSOrderedNode*)
{
    return &BSOrderedNode_ms_RTTI;
}
}   // namespace ns_BSOrderedNode_GetRTTI

// @f4 0x1428bee60  bsmain/BSGeometryListCullingProcess.h:94
struct BSGeometryListCullingProcess;

struct BSGeometryListCullingProcess
{
	char pad00[0x218];
	unsigned __int64 pAlphaGroupBound;
	unsigned int uiAlphaGroupIndex;
	unsigned char bAlphaGroupZPrePass;
	unsigned char bGroupingAlphas;
    void StartGroupingAlphas(unsigned __int64 auiArg1, bool auiArg2);
};

void BSGeometryListCullingProcess::StartGroupingAlphas(unsigned __int64 auiArg1, bool auiArg2)
{
	uiAlphaGroupIndex = 0xffffffff;
	bGroupingAlphas = 1;
	pAlphaGroupBound = auiArg1;
	bAlphaGroupZPrePass = (unsigned char)auiArg2;
}

// @f4 0x142b4fa60  bsshader/BSOrderedNode.cpp:17
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSOrderedNode_ms_RTTI;
extern TypeInfo BSNiNode_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSOrderedNode type by name.  src: STRING "BSOrderedNode"
void init_BSOrderedNode_ms_RTTI()
{
    NiRTTI_ctor(&BSOrderedNode_ms_RTTI, "BSOrderedNode", &BSNiNode_ms_RTTI);
}
