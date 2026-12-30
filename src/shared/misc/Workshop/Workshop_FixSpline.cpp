#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include "NiPoint3A.h"
#include "NiMatrix3.h"
#include "NiTransform.h"
#include "TESForm.h"
#include "Workshop_ExtraData.h"
#include "BSTSmartPointer_ExtraDataList_BSTSmartPointerIntrusiveRefCoun_02fcbc.h"
#include "BSPointerHandle.h"
#include "hkPlanarPrelude.h"
#include "hknpCollisionTypes.h"
#include "types/BGSKeyword.h"

class NiAVObject;
class TESObjectCELL;
class bhkWorld;
class hknpBSWorld;

enum EXTRA_FLAGS_ENUM
{
    EXTRA_FLAG_POWER_CONNECTOR_FIXED = 0x40
};

extern BSUntypedPointerHandle<21, 5> BSUntypedPointerHandle_21_5_hNull;   // hNull

class bhkWorld
{
public:
    unsigned char unknown000[0x60];
    hkRefPtr<hknpBSWorld> spWorldNP;
};

class TESObjectCELL
{
public:
    bhkWorld* GetHavokWorld();
};

class ExtraDataList
{
public:
    bool GetBendableSplineInfo(float* af0, float* af1, NiPoint3* akHalfExtents, bool* ab0) const;
    void SetExtraFlag(EXTRA_FLAGS_ENUM aeFlag, bool abValue);
};

class NiAVObject
{
public:
    const NiTransform& GetWorldTransform() const { return m_kWorld; }
    unsigned char unknown000[0x70];
    NiTransform m_kWorld;
    unsigned char unknown0b0[0x70];
};

class ActorValueOwner
{
public:
    virtual void unknown0();
    virtual float GetActorValue(void* apAV) const;
};
class IKeywordFormBase
{
public:
    virtual void unknown0();
    virtual bool HasKeyword(const BGSKeyword* apKeyword, const void* apUnused) const;
};
class TESObjectREFR : public TESForm
{
public:
    virtual void Predestroy();
    virtual void PreModelLoaderQueueing();
    virtual void unknown260();
    virtual void unknown268();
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
    virtual void unknown380();
    virtual void unknown388();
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
    virtual NiAVObject* Get3D() const;
    virtual NiAVObject* Get3D(char ab0) const;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetHandle();
    unsigned char unknown020[0x30];
    IKeywordFormBase kwFormBase;
    ActorValueOwner avOwner;
    unsigned char unknown060[0x58];
    TESObjectCELL* pParentCell;
    unsigned char unknown0c0[0x40];
    BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> spExtraList;
    unsigned char unknown108[0x8];
};

class lambda_7c2ec60caa6c4cd46aa73dd0e48fa526
{
public:
    lambda_7c2ec60caa6c4cd46aa73dd0e48fa526(const hknpBSWorld* &phkWorld, TESObjectREFR &arWire) : phkWorld(phkWorld), arWire(arWire) {}
    inline TESObjectREFR* operator()(const NiPoint3& kPoint) const;
    const hknpBSWorld* &phkWorld;
    TESObjectREFR &arWire;
};


namespace TESHavokUtilities
{
    TESObjectREFR* FindBodyIdRef(const hknpBSWorld& arWorld, hknpBodyId aId);
}
class ActorValueInfo;
class ActorValue
{
public:
    static ActorValue& QInstance();
    void* pPad[0x80];
    ActorValueInfo* pValue;
};

extern const BGSKeyword* PowerUtils_PowerConnectionKeyword_pForm;
class hknpWorld
{
public:
    void getClosestPoints(const void* aq, const void* ax, void* ac) const;
};
class hknpAllHitsCollector
{
public:
    void* vtbl;
    unsigned int flags;
    void* pHits;
    int numHits;
    int cap;
    unsigned char buf[9 * 0x60];
};
inline TESObjectREFR* lambda_7c2ec60caa6c4cd46aa73dd0e48fa526::operator()(const NiPoint3& kPoint) const
{
    hknpAllHitsCollector collector;
    collector.numHits = 0;
    float query[16];
    query[0] = kPoint.x;
    query[1] = (&kPoint.y)[0];
    query[2] = kPoint.z;
    query[3] = 1.0f;
    reinterpret_cast<const hknpWorld*>(phkWorld)->getClosestPoints(query, query + 4, &collector);
    TESObjectREFR* pResult = 0;
    for (int i = 0; i < collector.numHits; ++i)
    {
        hknpBodyId bid = reinterpret_cast<hknpBodyId*>(reinterpret_cast<char*>(collector.pHits) + i * 0x60 + 0x40)[0];
        TESObjectREFR* pRef = TESHavokUtilities::FindBodyIdRef(*phkWorld, bid);
        if (!pRef)
            continue;
        if (pRef->avOwner.GetActorValue(ActorValue::QInstance().pValue) != 0.0f)
            continue;
        if (!pRef->kwFormBase.HasKeyword(PowerUtils_PowerConnectionKeyword_pForm, 0))
            continue;
        if (arWire.spExtraList.pPtr == pRef->spExtraList.pPtr)
            continue;
        if (pRef->spExtraList.pPtr)
            pRef->spExtraList.pPtr->SetExtraFlag(EXTRA_FLAG_POWER_CONNECTOR_FIXED, true);
        pResult = pRef;
        break;
    }
    return pResult;
}

inline NiPoint3A MulPt(const NiMatrix3& m, NiPoint3 pt)
{
    NiPoint3A res;
    res.x = (m.m_pEntry[1].v.x * pt.y + m.m_pEntry[0].v.x * pt.x) + m.m_pEntry[2].v.x * pt.z;
    res.y = (m.m_pEntry[1].v.y * pt.y + m.m_pEntry[0].v.y * pt.x) + m.m_pEntry[2].v.y * pt.z;
    res.z = (m.m_pEntry[1].v.z * pt.y + m.m_pEntry[0].v.z * pt.x) + m.m_pEntry[2].v.z * pt.z;
    return res;
}
inline NiPoint3A NiTransform::operator*(const NiPoint3& kPoint) const
{
    __declspec(align(16)) NiPoint3A kTranslate = m_Translate;
    __declspec(align(16)) NiPoint3A kResult = MulPt(m_Rotate, kPoint);
    kTranslate += NiPoint3A(_mm_mul_ps(_mm_set1_ps(m_fScale), _mm_load_ps(&kResult.x)));
    return NiPoint3A(_mm_load_ps(&kTranslate.x));
}
// Q14: the transform copied as four 16-byte rows, the translation row carrying the scale
inline void CopyRows(NiTransform& kDest, const NiTransform& kSrc)
{
    _mm_store_ps(kDest.m_Rotate.m_pEntry[0].m_pt, _mm_load_ps(kSrc.m_Rotate.m_pEntry[0].m_pt));
    _mm_store_ps(&kDest.m_Translate.x, _mm_load_ps(&kSrc.m_Translate.x));
    _mm_store_ps(kDest.m_Rotate.m_pEntry[2].m_pt, _mm_load_ps(kSrc.m_Rotate.m_pEntry[2].m_pt));
    _mm_store_ps(kDest.m_Rotate.m_pEntry[1].m_pt, _mm_load_ps(kSrc.m_Rotate.m_pEntry[1].m_pt));
}

namespace Workshop
{
// src: PC_PDB_2019 0x140219120
struct Box_p3D
{
    NiAVObject* v;
};

void FixSpline(ExtraData& arExtra, TESObjectREFR& arWire, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& arhEndpoint1, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& arhEndpoint2)
{
    Box_p3D p3D;
    p3D.v = arWire.Get3D();
    if (!p3D.v)
        return;
    if (!arWire.pParentCell)
        return;
    bhkWorld* pBhkWorld = (&arWire.pParentCell)[0]->GetHavokWorld();
    if (pBhkWorld) {
      const hknpBSWorld* phkWorld = pBhkWorld->spWorldNP;
      if (!phkWorld)
          return;

      NiPoint3 halfExtents;
      arWire.spExtraList.pPtr->GetBendableSplineInfo(0, 0, &halfExtents, 0);
      NiTransform wireTransform;
      wireTransform.m_fScale = 1.0f;
      CopyRows(wireTransform, p3D.v->GetWorldTransform());
      NiPoint3 wireStart = wireTransform * NiPoint3(-halfExtents.x, -halfExtents.y, -halfExtents.z);
      NiPoint3 wireEnd = wireTransform * halfExtents;
      lambda_7c2ec60caa6c4cd46aa73dd0e48fa526 _findUnlinkedPowerConnector(phkWorld, arWire);

      TESObjectREFR* pStartConnector = _findUnlinkedPowerConnector(wireStart);
      union { TESObjectREFR* pEndConnector; unsigned char pad_1[16]; }; pEndConnector = _findUnlinkedPowerConnector(wireEnd);
      if ( pStartConnector && pEndConnector )
          arExtra.GetPowerGrid(*pStartConnector);
      if ( pEndConnector && pStartConnector )
          arExtra.GetPowerGrid(*pEndConnector);
      if ( !pStartConnector && !pEndConnector )
          return;
      if (arhEndpoint1 == BSUntypedPointerHandle_21_5_hNull)
      {
          if (pStartConnector)
          {
              arhEndpoint1 = pStartConnector->GetHandle();
              pStartConnector = 0;
          }
          else
          {
              arhEndpoint1 = pEndConnector->GetHandle();
              pEndConnector = 0;
          }
      }
      if (arhEndpoint2 == BSUntypedPointerHandle_21_5_hNull)
      {
          if (pStartConnector)
              arhEndpoint2 = pStartConnector->GetHandle();
          else if (pEndConnector)
              arhEndpoint2 = pEndConnector->GetHandle();
      }
      arWire.spExtraList.pPtr->SetExtraFlag(EXTRA_FLAG_POWER_CONNECTOR_FIXED, true);
      arWire.AddChange(0x80000000);
      return;
    }
}
}
