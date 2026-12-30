// Functions of game/ai/PlayerCharacter in the original source (src: PDB 1.10.155).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiBound.h"
#include "hkPlanarPrelude.h"
#include "TESForm.h"
#include "BSHandleRefObject.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include "NiTransform.h"
#include "OBJ_REFR.h"
#include "NiPointer.h"
#include "hknpCollisionTypes.h"
#include "types/NiRTTI.h"
#include "types/NiCamera.h"
#include "types/TESObjectCELL.h"

// @f4 0x140ea55b0  game/ai/PlayerCharacter.cpp:7673
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
namespace ns_PlayerCharacter_HasLOSToTarget {
#define NIPOINT3COPY_SPECIAL_MEMBERS

class NiNode;

template <class T>
class NiTArray
{
public:
    virtual ~NiTArray();

    T* m_pBase;                 // 0x08
    unsigned short m_usMaxSize; // 0x10
    unsigned short m_usSize;    // 0x12
    unsigned short m_usESize;   // 0x14
    unsigned short m_usGrowBy;  // 0x16
};

class NiObject : public NiRefObject
{
public:
    virtual const NiRTTI* GetRTTI() const;
    // overloads: declared in reverse so that the const form takes the lower slot
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
};

class NiAVObject : public NiObject
{
public:
    NiNode* m_pParent;          // 0x10
    uint64_t m_spControllers_m_pObject;
    uint64_t pExtra;
    uint64_t m_pkParent;
    NiTransform m_kLocal;       // 0x30
};

class NiNode : public NiAVObject
{
public:
    NiAVObject* GetAt(unsigned int i) const { return m_kChildren.m_pBase[i]; }
    NiAVObject* GetAtChecked(unsigned int i) const
    {
        if (m_kChildren.m_usSize <= i)
            return 0;
        return GetAt(i);
    }

    uint8_t unk70[0xb0];        // 0x70
    NiTArray<NiPointer<NiAVObject> > m_kChildren;   // 0x120
    uint64_t unk138;
};

class SceneGraph : public NiNode
{
public:
    NiCamera* pCamera;          // 0x140
};


bool NodeInFrustum(NiAVObject*, NiCamera*);
bool BoundInFrustum(const NiBound&, NiCamera*);

class CFilter
{
public:
    CFilter(unsigned int iV) { uiFilter = iV; }
    CFilter(unsigned int aeLayer, unsigned int aiGroup, unsigned int aePart) { uiFilter = aeLayer | (aiGroup << 16) | (aePart << 8); }
    unsigned int GetGroup() const { return (uiFilter >> 16) & 0xffff; }

    unsigned int uiFilter;
};

class hknpWorld : public hkReferencedObject
{
};

class hknpBSWorld : public hknpWorld
{
};

struct hkcdRay;
inline void hkcdRay_setDirection(const hkVector4f& direction, const hkSimdFloat32& fraction, hkcdRay* __restrict ray);

struct hkcdRay
{
    void setEndPoints(const hkVector4f& start, const hkVector4f& end, const hkSimdFloat32& fraction)
    {
        hkVector4f dir;
        dir.setSub(end, start);
        hkcdRay_setDirection(dir, fraction, this);
        m_origin = start;
    }

    hkVector4f m_origin;
    hkVector4f m_direction;
    hkVector4f m_invDirection;
};

// Q14: Havok's set-max reciprocal, comparing against the caller's zero vector
inline void hkVector4f_setReciprocalSetMax(hkQuadFloat32& self, const hkVector4f& a, const hkVector4f& zero)
{
    const hkQuadFloat32 equalsZero = _mm_cmpeq_ps(a.m_quad, zero.m_quad);
    hkVector4f aNonZero = a;
    hkQuadFloat32 e;
    hkVector4_AdvancedInterface::unrollf_setReciprocal<HK_ACC_23_BIT, HK_DIV_IGNORE>::apply(e, aNonZero);
    hkQuadFloat32 huge = _mm_set_ps1(3.40282e+38f);
    const __m128i mask = _mm_slli_epi32(_mm_srli_epi32(_mm_castps_si128(a.m_quad), 31), 31);
    huge = _mm_xor_ps(huge, _mm_castsi128_ps(mask));
    self = _mm_or_ps(_mm_and_ps(equalsZero, huge), _mm_andnot_ps(equalsZero, e));
}

// Q14: the ray direction set-up; one zero vector serves all three comparisons (it decides their operand order)
inline void hkcdRay_setDirection(const hkVector4f& direction, const hkSimdFloat32& fraction, hkcdRay* __restrict ray)
{
    hkVector4f zero;
    zero.setZero();
    hkVector4f dir;
    dir.setXYZ_W(direction, fraction);
    dir.zeroIfTrue(dir.equal(zero));
    hkVector4f invDirection;
    hkVector4f_setReciprocalSetMax(invDirection.m_quad, dir, zero);
    invDirection.setInt24W(dir.greaterEqual(zero).getMask<hkVector4ComparisonMask::MASK_XYZ>());
    ray->m_direction = dir;
    ray->m_invDirection = invDirection;
}



class hknpCollisionFilter;
struct hknpRayCastQuery
{
    hknpRayCastQuery()
    {
        materialId = hknpMaterialId(hknpMaterialId::InvalidValue);
        uiFilterInfo = 0;
        uiUnknown10 = 0;
        pUnknown00 = 0;
        ucUnknown18 = 0;
        uiUnknown50 = 0;
    }

    hknpCollisionFilter* pUnknown00;
    hknpMaterialId materialId;
    hkUint32 uiFilterInfo;
    hkUint64 uiUnknown10;
    hkUint8 ucUnknown18;
    hkcdRay m_ray;
    hkUint32 uiUnknown50;
};

struct hknpCollisionQueryType
{
    enum Enum { Unknown0 = 0 };
};

struct hknpCollisionResult
{
    struct BodyInfo
    {
        void reset()
        {
            bodyId = hknpBodyId(hknpBodyId::InvalidValue);
            uiUnknown08 = 0xffffffff;
            materialId = hknpMaterialId(hknpMaterialId::InvalidValue);
            uiUnknown0C = 0;
            uiUnknown10 = 0;
        }

        hknpBodyId bodyId;
        hknpMaterialId materialId;
        hkUint32 uiUnknown08;
        hkUint32 uiUnknown0C;
        hkUint64 uiUnknown10;
    };

    hknpCollisionResult() { clear(); }

    void clear()
    {
        m_queryType = hknpCollisionQueryType::Unknown0;
        m_position.setZero();
        m_normal.setZero();
        m_fraction = 3.40282e+38f;
        m_queryBodyInfo.reset();
        m_hitBodyInfo.reset();
        m_hitResult = 0;
    }

    hkVector4f m_position;
    hkVector4f m_normal;
    hkPadSpu<float> m_fraction;
    BodyInfo m_queryBodyInfo;
    BodyInfo m_hitBodyInfo;
    hknpCollisionQueryType::Enum m_queryType;
    hkPadSpu<hkUint32> m_hitResult;
};

struct hknpRayCastQueryResult : public hknpCollisionResult
{
};

class hknpCollisionQueryCollector : public hkBaseObject
{
public:
    virtual ~hknpCollisionQueryCollector() {}

    hkUint32 uiHints;
    hkSimdReal earlyOutHitFraction;
};

class hknpClosestHitCollector : public hknpCollisionQueryCollector
{
public:
    virtual ~hknpClosestHitCollector() {}

    hknpCollisionResult hit;
    bool hasHitFlag;
};

class Actor;

class SpecificItemCollector : public hknpClosestHitCollector
{
public:
    SpecificItemCollector(Actor*);
    virtual ~SpecificItemCollector() {}

    CFilter filter;
    hkUint32 uiUnknown94;
};

class bhkPickData
{
public:
    enum COLLECTOR_TYPE
    {
        COLLECTOR_CLOSEST = 1, COLLECTOR_UNKNOWN3 = 3
    };

    bhkPickData() : CustomCollideLayers(0), pnpCollector(0), eCollectorType(COLLECTOR_UNKNOWN3),
        IncrementPickTime(true), AllowFailedPicks(true), bPickFailed(false) {}

    hknpRayCastQuery npCastQuery;
    hknpRayCastQueryResult npResult;
    hkRefPtr<const hknpBSWorld> spCastWorld;
    unsigned __int64 CustomCollideLayers;
    hknpCollisionQueryCollector* pnpCollector;
    COLLECTOR_TYPE eCollectorType;
    bool IncrementPickTime;
    bool AllowFailedPicks;
    bool bPickFailed;
};

// The Havok world scale (a data global with no name in the shared map).
extern float fBS2HkScaleSC_PlayerCharacter;

// Q14: the pick's start and end, converted to Havok units, as the pick data's own setter does
inline void SetPickStartEnd(bhkPickData& arPickData, const NiPoint3& arStart, const NiPoint3& arEnd)
{
    hkQuadFloat32Union start;
    hkQuadFloat32Union end;
    end.r[0] = arEnd.x * fBS2HkScaleSC_PlayerCharacter;
    end.r[1] = arEnd.y * fBS2HkScaleSC_PlayerCharacter;
    end.r[2] = arEnd.z * fBS2HkScaleSC_PlayerCharacter;
    end.r[3] = 0.0f;
    start.r[0] = arStart.x * fBS2HkScaleSC_PlayerCharacter;
    start.r[1] = arStart.y * fBS2HkScaleSC_PlayerCharacter;
    start.r[2] = arStart.z * fBS2HkScaleSC_PlayerCharacter;
    start.r[3] = 0.0f;
    hkVector4f hkStart;
    hkVector4f hkEnd;
    hkStart.m_quad = start.q;
    hkEnd.m_quad = end.q;
    arPickData.npCastQuery.m_ray.setEndPoints(hkStart, hkEnd, hkSimdFloat32::getConstant<HK_QUADREAL_1>());
}
class TES
{
public:
    NiAVObject* Pick(bhkPickData&);
};

extern TES* tes;

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    // slots 74 to 148 (signatures of the slots this code does not call are left out)
    virtual void Predestroy();
    virtual void PreModelLoaderQueueing();
    virtual void GetEditorLocation2();
    virtual void GetEditorLocation1();
    virtual void IsTalking();
    virtual void ForceEditorLocation();
    virtual void Update3DPosition();
    virtual void UpdateSoundCallBack();
    virtual void SetDialoguewithPlayer();
    virtual void AddDynamicIdleCRC();
    virtual void GetPreviousDynamicIdleCRCS();
    virtual void GetFullLODRef();
    virtual void SetFullLODRef();
    virtual void GetSequencer();
    virtual void QCanUpdateSync();
    virtual void GetAllowPromoteToPersistent();
    virtual void DoesFloat();
    virtual void CheckForCurrentAliasPackage();
    virtual void GetCurrentScene();
    virtual void SetCurrentScene();
    virtual void UpdateInDialogue();
    virtual void GetExclusiveBranch();
    virtual void SetExclusiveBranch();
    virtual void StopCurrentDialogue();
    virtual void FadeCurrentDialogue();
    virtual void PauseCurrentDialogue();
    virtual void ResumeCurrentDialogue();
    virtual void SetActorCause();
    virtual void GetActorCause();
    virtual void GetActorWidthOrRefDiameter();
    virtual void GetActorHeightOrRefBound();
    virtual void GetStartingAngle();
    virtual void GetStartingLocation();
    virtual void SetStartingPosition();
    virtual void UpdateRefLight();
    virtual void RemoveItem();
    virtual void AddWornOutfitImpl();
    virtual void AddWornItem();
    virtual void DoTrap2();
    virtual void DoTrap1();
    virtual void SetEquipStateLocked();
    virtual void SendContainerChangedEvent();
    virtual void UnequipArmorFromSlot();
    virtual void RemoveAllObjectsWorn();
    virtual void PostRemoveWornObject();
    virtual void Set3DUpdateFlag();
    virtual void ClearAll3DUpdateFlags();
    virtual void AdjustItemWeight();
    virtual void AddObjecttoContainer();
    virtual void GetLookingAtLocation();
    virtual void GetMagicCaster();
    virtual void GetMagicTarget();
    virtual void IsChild();
    virtual void GetTemplateActorBase();
    virtual void SetTemplateActorBase();
    virtual void GetFaceNodeSkinned();
    virtual void GetFaceNode();
    virtual void ClampToGround();
    virtual void DetachHavok();
    virtual void InitHavok();
    virtual void Load3D();
    virtual void Release3DRelatedData();
    virtual void Set3D();
    virtual void ShouldBackgroundClone();
    virtual void IsReadyForAttach();
    // overloads: declared in reverse so that VC++ 2012 puts Get3D() in slot 140
    virtual NiAVObject* Get3D() const;
    virtual NiAVObject* Get3D(bool abFirstPerson) const;
    virtual void GetFullyLoaded3D();
    virtual void Is3rdPersonVisible();
    virtual void PopulateGraphProjectsToLoad();
    virtual void GetTESModel();
    virtual void GetVisualsRace();
    virtual void GetPhysicsTransform();
    virtual NiPoint3 GetBoundMin() const;
    virtual NiPoint3 GetBoundMax() const;

    bool IsMarker() const;
    float GetScale() const;
    static TESObjectREFR* FindReferenceFor3D(NiAVObject*);

    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t pSinksA_pBuffer;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t pPendingRegistersA_pBuffer;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t pPendingUnregistersA_pBuffer;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    TESObjectCELL* pParentCell;   // 0xb8
    OBJ_REFR data;                // 0xc0
};


enum DETECTION_PRIORITY { DETECTION_PRIORITY_UNKNOWN3 = 3 };

class Actor : public TESObjectREFR
{
public:
    CFilter GetCollisionFilter() const;
    bool RequestLOS(Actor* apTarget, DETECTION_PRIORITY aePriority);
};

class PlayerCharacter : public Actor
{
public:
    bool HasLOSToTarget(TESObjectREFR* apTargetRef, bool& arbPickPerformed);
};

// The scene graph that holds the main camera (a data global with no name in the shared map).
extern NiPointer<SceneGraph> Main_spWorldRoot;


// src: PC_PDB_2019 0x140ea55b0
bool PlayerCharacter::HasLOSToTarget(TESObjectREFR* apTargetRef, bool& arbPickPerformed)
{
    arbPickPerformed = false;
    bool bLOS = false;
    if (apTargetRef) {
        NiAVObject* pCameraNode = Main_spWorldRoot->GetAtChecked(0);
        NiCamera* pCamera = Main_spWorldRoot->pCamera;

        NiNode* pTargetNode = apTargetRef->Get3D() ? apTargetRef->Get3D()->IsNode() : 0;
        if (pTargetNode) {
            arbPickPerformed = NodeInFrustum(pTargetNode, pCamera);
        } else if (apTargetRef->IsMarker()) {
            NiBound kBound;
            kBound.m_kCenter = apTargetRef->data.Location;
            kBound.m_fRadius = 1.0f;
            arbPickPerformed = BoundInFrustum(kBound, pCamera);
        }

        if (arbPickPerformed) {
            Actor* pTargetActor = apTargetRef->cFormType == 0x41 ? static_cast<Actor*>(apTargetRef) : 0;
            NiPoint3 kCameraPos = pCameraNode->m_kLocal.m_Translate;
            bhkPickData kpickRes;
            kpickRes.npResult.m_fraction = 3.40282e+38f;
            SpecificItemCollector kcollector(pTargetActor);
            kpickRes.pnpCollector = &kcollector;
            kpickRes.eCollectorType = bhkPickData::COLLECTOR_CLOSEST;
            CFilter icolFilter = GetCollisionFilter();
            kpickRes.npCastQuery.uiFilterInfo = CFilter(41, icolFilter.GetGroup(), 0).uiFilter;

            float fHeight = (apTargetRef->GetBoundMax().z - apTargetRef->GetBoundMin().z) * apTargetRef->GetScale();
            NiPoint3 temp = apTargetRef->data.Location;
            float fZ = temp.z;
            float fzs[3];
            fzs[0] = fHeight * 0.75f + fZ;
            fzs[1] = fHeight * 0.5f + fZ;
            fzs[2] = fHeight * 0.25f + fZ;

            for (int i = 0; i < 3; ++i) {
                if (bLOS)
                    break;
                temp.z = fzs[i];
                SetPickStartEnd(kpickRes, kCameraPos, temp);
                NiAVObject* pPicked = tes->Pick(kpickRes);
                NiPointer<TESObjectREFR> spRef(TESObjectREFR::FindReferenceFor3D(pPicked));
                bLOS = !pPicked || spRef == apTargetRef;
            }

            if (!bLOS && pTargetActor)
                bLOS = RequestLOS(pTargetActor, DETECTION_PRIORITY_UNKNOWN3);
        }
    }
    return bLOS;
}
}   // namespace ns_PlayerCharacter_HasLOSToTarget
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
