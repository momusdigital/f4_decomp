#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT4_SPECIAL_MEMBERS
#include "f4_common.h"
#include <intrin.h>
#include <string.h>
#include <xmmintrin.h>
#include "NiAVObject.h"
#include "NiPoint3.h"
#include "NiPoint3A.h"
#include "NiPoint4.h"
#include "NiMatrix3.h"
#include "NiTransform.h"
#include "NiRefObject.h"
#include "BSUntypedPointerHandle_21_5.h"
#include "BSPointerHandle.h"
#include "OBJ_REFR.h"
#include "NiPointer.h"
#include "shared/HandleManager.h"
#include "TESForm.h"
#include "types/LOADED_REF_DATA.h"
#include "types/BGSLoadGameSubBuffer.h"

class NiNode;
class TESObjectCELL;
class BGSArtObject;
class BGSArtObjectCloneTask;
class ReferenceEffectController;
class TESBoundObject;

// src: PC_PDB_2019 class layouts and virtual calls through the primary bases.

#include "BSHandleRefObject.h"


class TESBoundObject : public TESForm
{
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
  public:
    virtual void unknown250();
    virtual void unknown258();
    virtual void unknown260();
    virtual void unknown268();
    virtual void unknown270();
    virtual void unknown278();
    virtual void unknown280();
    virtual void unknown288();
    virtual void unknown290();
    virtual void unknown298();
    virtual void unknown2a0();
    virtual void unknown2a8();
    virtual void unknown2b0();
    virtual void unknown2b8();
    virtual void unknown2c0();
    virtual void unknown2c8();
    virtual void unknown2d0();
    virtual void unknown2d8();
    virtual void unknown2e0();
    virtual void unknown2e8();
    virtual void unknown2f0();
    virtual void unknown2f8();
    virtual void unknown300();
    virtual void unknown308();
    virtual void unknown310();
    virtual void unknown318();
    virtual void unknown320();
    virtual void unknown328();
    virtual void unknown330();
    virtual void unknown338();
    virtual void unknown340();
    virtual void unknown348();
    virtual void unknown350();
    virtual void unknown358();
    virtual void unknown360();
    virtual void unknown368();
    virtual void unknown370();
    virtual void unknown378();
    virtual void unknown380();
    virtual void unknown388();
    virtual void unknown390();
    virtual void unknown398();
    virtual void unknown3a0();
    virtual void unknown3a8();
    virtual void unknown3b0();
    virtual void unknown3b8();
    virtual void unknown3c0();
    virtual void unknown3c8();
    virtual void unknown3d0();
    virtual void unknown3d8();
    virtual void unknown3e0();
    virtual void unknown3e8();
    virtual void unknown3f0();
    virtual void unknown3f8();
    virtual void unknown400();
    virtual void unknown408();
    virtual void unknown410();
    virtual void unknown418();
    virtual void unknown420();
    virtual void unknown428();
    virtual void unknown430();
    virtual void unknown438();
    virtual void unknown440();
    virtual void unknown448();
    virtual void unknown450();
    virtual NiAVObject* Get3D() const;
    virtual NiAVObject* Get3D(bool ab3D) const;
    virtual void unknown468();
    virtual bool Is3rdPersonVisible() const;
    virtual void unknown478();
    virtual void unknown480();
    virtual void unknown488();
    virtual void unknown490();
    virtual void unknown498();
    virtual void unknown4a0();
    virtual void unknown4a8();
    virtual void unknown4b0();
    virtual void unknown4b8();
    virtual void unknown4c0();
    virtual void unknown4c8();
    virtual void unknown4d0();
    virtual void unknown4d8();
    virtual void unknown4e0();
    virtual void unknown4e8();
    virtual void unknown4f0();
    virtual void unknown4f8();
    virtual void unknown500();
    virtual void unknown508();
    virtual void unknown510();
    virtual void unknown518();
    virtual void unknown520();
    virtual void unknown528();
    virtual void unknown530();
    virtual void unknown538();
    virtual void unknown540();
    virtual void unknown548();
    virtual void unknown550();
    virtual void unknown558();
    virtual void unknown560();
    virtual void unknown568();
    virtual void unknown570();
    virtual void unknown578();
    virtual void unknown580();
    virtual void unknown588();
    virtual void unknown590();
    virtual void unknown598();
    virtual void unknown5a0();
    virtual void unknown5a8();
    virtual void unknown5b0();
    virtual void unknown5b8();
    virtual void unknown5c0();
    virtual void unknown5c8();
    virtual void unknown5d0();
    virtual void unknown5d8();
    virtual void unknown5e0();
    virtual void unknown5e8();
    virtual void unknown5f0();
    virtual void unknown5f8();
    virtual bool IsDead(bool abDead) const;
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
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    TESObjectCELL* pParentCell;
    OBJ_REFR data;
    LOADED_REF_DATA* pLoadedData;
    uint64_t pInventoryList;
    uint64_t spExtraList_pPtr;
    unsigned short usRefScale;
    unsigned char eModelState;
    bool bPredestroyed;
    unsigned int unk10c;
};

class Actor : public TESObjectREFR
{
  public:
    bool IsKnockedOut() const;
};

template <class HandleType> class BSPointerHandleManager;
template <> class BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>
{
  public:
    class Entry
    {
      public:
        bool IsValid(unsigned int aiAge) const { return IsInUse() && QAge() == aiAge; }
        unsigned int QAge() const { return iHandleEntryBits & 0x3e00000; }
        unsigned int IsInUse() const { return iHandleEntryBits & 0x4000000; }
        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template <class TObject, class THandleManager> class BSPointerHandleManagerInterface
{
  public:
    typedef TObject ObjectType;
    // Clear the input handle if the table entry is stale.
    // @f4-second-body 0x14000ab60
    static bool GetSmartPointer(BSPointerHandle<TObject, BSUntypedPointerHandle<21, 5>>& arHandle,
                                NiPointer<TObject>& arspSmartPointerOut)
    {
        if (arHandle.iBits)
        {
            const unsigned int uiEntryIndex = arHandle.iBits & 0x1fffff;
            const unsigned int uiEntryAge = arHandle.iBits & 0x3e00000;
            const BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiEntryIndex];
            arspSmartPointerOut = static_cast<TObject*>(static_cast<BSHandleRefObject*>(rEntry.spPointer));
            if (!rEntry.IsValid(uiEntryAge) || (arspSmartPointerOut->m_uiRefCount >> 11) != uiEntryIndex)
            {
                arHandle.iBits = 0;
                arspSmartPointerOut = 0;
            }
        }
        else
        {
            arspSmartPointerOut = 0;
        }
        return arspSmartPointerOut != 0;
    }
};

template <class TManagerInterface>
class BSPointerHandleSmartPointer : public NiPointer<typename TManagerInterface::ObjectType>
{
  public:
    BSPointerHandleSmartPointer(
        BSPointerHandle<typename TManagerInterface::ObjectType, BSUntypedPointerHandle<21, 5>>& ahHandle)
    {
        TManagerInterface::GetSmartPointer(ahHandle, *this);
    }
};

template <class TElement> class NiTArray
{
  public:
    virtual ~NiTArray();
    unsigned int GetSize() const { return m_usSize; }
    TElement& operator[](unsigned int auiIndex) { return m_pBase[auiIndex]; }
    const TElement& operator[](unsigned int auiIndex) const { return m_pBase[auiIndex]; }
    TElement* m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
    unsigned short m_usESize;
    unsigned short m_usGrowBy;
};

class NiNode : public NiAVObject
{
  public:
    unsigned int GetArrayCount() const { return m_kChildren.GetSize(); }
    NiAVObject* GetAt(unsigned int auiIndex) const { return m_kChildren[auiIndex]; }
    NiAVObject* GetAtChecked(unsigned int auiIndex) const
    {
        return GetArrayCount() <= auiIndex ? 0 : GetAt(auiIndex);
    }
    NiTArray<NiPointer<NiAVObject>> m_kChildren;
};

class ReferenceEffectController
{
  public:
    virtual ~ReferenceEffectController();
    virtual void HandleEvent();
    virtual void GetElapsedTime();
    virtual void GetScale();
    virtual void SwitchAttachedRoot();
    virtual const NiPoint3& GetSourcePosition() const;
    virtual bool GetUseSourcePosition() const;
    virtual void GetNoInitialFlare();
    virtual void GetEffectPersists();
    virtual void GetGoryVisuals();
    virtual void RemoveHitEffect();
    virtual void GetTargetReference();
    virtual void GetHitEffectArt();
    virtual void GetHitEffectShader();
    virtual void GetManagerHandlesSaveLoad();
    virtual void GetAttachRoot();
    virtual void GetParticleAttachExtent();
    virtual void GetUseParticleAttachExtent();
    virtual void GetDoParticles();
    virtual void GetParticlesUseLocalSpace();
    virtual void GetUseRootWorldRotate();
    virtual void GetIsRootActor();
    virtual void GetClearWhenCellIsUnloaded();
    virtual void EffectShouldFaceTarget();
    virtual void GetFacingTarget();
    virtual void GetShaderUseParentCell();
    virtual bool EffectAttachesToCamera() const;
    virtual bool EffectRotatesWithCamera() const;
};

class RefAttachTechniqueInput
{
  public:
    uint64_t unk00;
    uint64_t spRoot_m_pObject;
    uint64_t spAttaching_m_pObject;
    uint64_t unk18;
    uint64_t pObject;
    uint64_t pRace;
    uint64_t pHavokWorld;
    uint64_t unk38;
    uint64_t TechniqueSuffix_pData;
};


class BSUtilities
{
  public:
    static void GetRotationZToVectorTranspose(const NiPoint3A& kVector, NiMatrix3& kRotation);
};

namespace BSVisit
{
enum BSVisitControl
{
    kVisitContinue
};
BSVisitControl TraverseScenegraphAVObjects(NiAVObject* pkObject, void* kFunctor);
} // namespace BSVisit

namespace
{
struct SetAlwaysDrawFunctor
{
};
} // namespace

class ReferenceEffect
{
  public:
    virtual ~ReferenceEffect();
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
    virtual void Initialize();
    virtual void Attach();
    virtual void Detach();
    virtual void Update();
    virtual void Get3D();
    virtual void GetManagerHandlesSaveLoad();
    virtual void GetClearWhenCellIsUnloaded();
    virtual void GetType();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void FinishLoadGame();
    virtual void IsInterfaceEffect();
    virtual void SetInterfaceEffect();
    virtual void GetStackable();
    virtual void GetStackableMatch();
    virtual void Push();
    virtual void Pop();
    virtual void HandleDeferredDeleteImpl();
    virtual void Init();
    virtual void Suspend();
    virtual void Resume();
    virtual void Update3D();
    virtual void ClearTarget();
    virtual void UpdateParentCell(NiAVObject* pkObject);
    virtual void UpdatePosition();
    virtual void GetAttachRoot();
    virtual void GetAttached();
    virtual void DetachImpl();
    static void GetAimVectorEndpoint(TESObjectREFR* pkReference, NiPoint3& kPoint);
    uint64_t unk08;
    uint64_t unk10;
    uint64_t pCell;
    uint64_t unk20;
    uint64_t unk28;
    ReferenceEffectController* pController;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> hTarget;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> hAimAtTarget;
    uint64_t unk40;
};

class ModelReferenceEffect : public ReferenceEffect
{
  public:
    virtual void UpdateParentCell(NiAVObject* pkObject);
    virtual void UpdatePosition();
    uint64_t unk48;
    uint64_t spAnimationGraphManager_pPtr;
    uint64_t spLoadingTask_m_pObject;
    uint64_t unk60;
    RefAttachTechniqueInput HitEffectArtData;
    BGSLoadGameSubBuffer LoadedDataSubBuffer;
    BGSArtObject* pArtObject;
    NiPointer<BGSArtObjectCloneTask> spCloneTask;
    NiPointer<NiAVObject> spArtObject3D;
    unsigned int uiFlags;

  protected:
    // Q14: inline reads of the flag bits
    bool QDisabled() const { return (uiFlags & 1) != 0; }
    bool QThirdPerson() const { return (uiFlags >> 1) & 1; }
    void SwitchFirstThirdPerson();
};

// TESObjectREFR::pPlayerRefr (static)
extern TESObjectREFR* TESObjectREFR_pPlayerRefr;
extern NiPointer<NiNode> Main_spWorldRoot;
extern float real_c2800000;
namespace DirectX
{
struct XMVECTORF32
{
    union {
        float f[4];
        __m128 v;
    };
    operator __m128() const { return v; }
};
extern const XMVECTORF32 g_XMIdentityR3;
} // namespace DirectX

// Read and write the four aligned lanes of a rotation column.
static __m128 LoadRow(const NiPoint4& kRow)
{
    return *reinterpret_cast<const __m128*>(&kRow);
}

static void StoreRow(__m128 kRow, NiPoint4& kDest)
{
    *reinterpret_cast<__m128*>(&kDest) = kRow;
}

// src: PC_PDB_2019 0x140c74e90
void ModelReferenceEffect::UpdatePosition()
{
    BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>> ptargethandle(hTarget);
    NiPoint3 ptfrom;
    NiMatrix3 rot;
    NiPoint3 ptto;
    NiMatrix3 inv;
    if (ptargethandle)
    {
        if (ptargethandle == TESObjectREFR_pPlayerRefr)
        {
            bool bThirdPersonVisible = ptargethandle->Is3rdPersonVisible();
            if (bThirdPersonVisible != QThirdPerson())
                SwitchFirstThirdPerson();
            if (bThirdPersonVisible)
                uiFlags |= 2;
            else
                uiFlags &= ~2;
        }
        if (!QDisabled())
        {
            NiAVObject* pkTarget3D = ptargethandle->Get3D(!QThirdPerson());
            Actor* pkTargetActor = ptargethandle->cFormType == 0x41
                                       ? static_cast<Actor*>(static_cast<TESObjectREFR*>(ptargethandle))
                                       : 0;
            UpdateParentCell(spArtObject3D);
            if (pkTarget3D)
            {
                NiPoint3 kSourcePoint; // Q14: keep the source point separate from the two aim endpoints.
                bool bUseAimLocation = false;
                if (pkTargetActor && (ptargethandle->IsDead(false) || pkTargetActor->IsKnockedOut()))
                {
                    bUseAimLocation = true;
                    NiNode* pkNode = pkTarget3D->IsNode();
                    if (pkNode && pkNode->GetArrayCount() > 0)
                    {
                        NiAVObject* pkChild = pkNode->GetAt(0);
                        if (pkChild)
                        {
                            pkNode = pkChild->IsNode();
                            if (pkNode && pkNode->GetArrayCount() > 0)
                            {
                                pkChild = pkNode->GetAt(0);
                                if (pkChild)
                                {
                                    pkNode = pkChild->IsNode();
                                    if (pkNode && NiPoint3::ZERO != pkNode->m_kLocal.m_Translate)
                                        bUseAimLocation = false;
                                }
                            }
                        }
                    }
                    kSourcePoint = pkTarget3D->m_kWorld.m_Translate;
                    if (bUseAimLocation)
                        kSourcePoint.z += real_c2800000;
                }
                else
                {
                    if (pController && pController->GetUseSourcePosition())
                    {
                        kSourcePoint = pController->GetSourcePosition();
                    }
                    else
                    {
                        if (ptargethandle->data.pObjectReference &&
                            ptargethandle->data.pObjectReference->cFormType == 0x20)
                        {
                            kSourcePoint.x = pkTarget3D->m_kWorldBound.m_kCenter.x;
                            kSourcePoint.y = pkTarget3D->m_kWorldBound.m_kCenter.y;
                        }
                        else
                        {
                            kSourcePoint.x = pkTarget3D->m_kWorld.m_Translate.x;
                            kSourcePoint.y = pkTarget3D->m_kWorld.m_Translate.y;
                        }
                        kSourcePoint.z = pkTarget3D->m_kWorld.m_Translate.z;
                    }
                }
                if (spArtObject3D)
                {
                    spArtObject3D->m_kLocal.m_Translate = kSourcePoint;
                    spArtObject3D->m_kLocal.m_Rotate = pkTarget3D->m_kLocal.m_Rotate;
                }
            }
        }
    }
    if (spArtObject3D && spArtObject3D->m_pkParent)
    {
        BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>> spaimAtTarget(
            hAimAtTarget);
        if (spaimAtTarget)
        {
            ReferenceEffect::GetAimVectorEndpoint(ptargethandle, ptfrom);
            ReferenceEffect::GetAimVectorEndpoint(spaimAtTarget, ptto);
            BSUtilities::GetRotationZToVectorTranspose(ptto - ptfrom, rot);
            if (!spArtObject3D->m_pkParent->m_kWorld.m_Rotate.Inverse(inv))
            {
                __m128 kZero = _mm_setzero_ps();
                StoreRow(kZero, inv.m_pEntry[0]);
                StoreRow(kZero, inv.m_pEntry[1]);
                StoreRow(kZero, inv.m_pEntry[2]);
            }
            {
                // Q14: expand the product by columns and keep the Y terms separate.
                __m128 m0 = _mm_load_ps(rot.m_pEntry[0].m_pt);
                __m128 r0 = LoadRow(inv.m_pEntry[0]);
                __m128 r2 = *reinterpret_cast<const __m128*>(&inv.m_pEntry[2]);
                __m128 y0 = _mm_shuffle_ps(m0, m0, 0x55);
                __m128 m1 = _mm_load_ps(rot.m_pEntry[1].m_pt);
                y0 = _mm_mul_ps(y0, _mm_load_ps(inv.m_pEntry[1].m_pt));
                NiMatrix3 kResult;
                _mm_store_ps(kResult.m_pEntry[0].m_pt,
                             _mm_add_ps(_mm_add_ps(y0, _mm_mul_ps(_mm_shuffle_ps(m0, m0, 0x00), r0)),
                                        _mm_mul_ps(_mm_shuffle_ps(m0, m0, 0xaa), r2)));
                __m128 m2 = _mm_load_ps(rot.m_pEntry[2].m_pt);
                __m128 x1 = _mm_mul_ps(_mm_shuffle_ps(m1, m1, 0x00), r0);
                __m128 y1 = _mm_mul_ps(_mm_shuffle_ps(m1, m1, 0x55), _mm_load_ps(inv.m_pEntry[1].m_pt));
                _mm_store_ps(kResult.m_pEntry[1].m_pt,
                             _mm_add_ps(_mm_add_ps(y1, x1), _mm_mul_ps(_mm_shuffle_ps(m1, m1, 0xaa), r2)));
                __m128 y2 = _mm_shuffle_ps(m2, m2, 0x55);
                y2 = _mm_mul_ps(y2, _mm_load_ps(inv.m_pEntry[1].m_pt));
                _mm_store_ps(kResult.m_pEntry[2].m_pt,
                             _mm_add_ps(_mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(m2, m2, 0x00), r0), y2),
                                        _mm_mul_ps(_mm_shuffle_ps(m2, m2, 0xaa), r2)));
                spArtObject3D->m_kLocal.m_Rotate = kResult;
            }
        }
        else if (pController && pController->EffectAttachesToCamera())
        {
            NiAVObject* pkParent = spArtObject3D->m_pkParent;
            NiMatrix3 inv;
            // Q14: transpose the parent rotation in two shuffle stages.
            const NiMatrix3& parentRotation = pkParent->m_kWorld.m_Rotate;
            __m128 kRow0 = LoadRow(parentRotation.m_pEntry[0]);
            __m128 kRow1 = LoadRow(parentRotation.m_pEntry[1]);
            __m128 kRow2 = LoadRow(parentRotation.m_pEntry[2]);
            __m128 kTemp1 = _mm_shuffle_ps(kRow0, kRow1, 0x44);
            __m128 kTemp3 = _mm_shuffle_ps(kRow0, kRow1, 0xEE);
            __m128 kTemp2 = _mm_shuffle_ps(kRow2, DirectX::g_XMIdentityR3, 0x44);
            __m128 kTemp4 = _mm_shuffle_ps(kRow2, DirectX::g_XMIdentityR3, 0xEE);
            StoreRow(_mm_shuffle_ps(kTemp1, kTemp2, 0x88), inv.m_pEntry[0]);
            StoreRow(_mm_shuffle_ps(kTemp1, kTemp2, 0xDD), inv.m_pEntry[1]);
            StoreRow(_mm_shuffle_ps(kTemp3, kTemp4, 0x88), inv.m_pEntry[2]);
            spArtObject3D->m_kLocal.m_Translate =
                inv * (Main_spWorldRoot->GetAtChecked(0)->m_kWorld.m_Translate - pkParent->m_kWorld.m_Translate);
            if (pController->EffectRotatesWithCamera())
            {
                // Q14: read the last camera column by reference and keep the X and Z products separate.
                const NiMatrix3& cameraRotation = Main_spWorldRoot->GetAtChecked(0)->m_kWorld.m_Rotate;
                __m128 m0 = LoadRow(cameraRotation.m_pEntry[0]);
                __m128 r0 = _mm_load_ps(inv.m_pEntry[0].m_pt);
                __m128 r2 = *reinterpret_cast<const __m128*>(&inv.m_pEntry[2]);
                __m128 x0 = _mm_shuffle_ps(m0, m0, 0x00);
                __m128 y0 = _mm_shuffle_ps(m0, m0, 0x55);
                __m128 z0 = _mm_shuffle_ps(m0, m0, 0xaa);
                __m128 m1 = _mm_load_ps(cameraRotation.m_pEntry[1].m_pt);
                x0 = _mm_mul_ps(x0, r0);
                y0 = _mm_mul_ps(y0, LoadRow(inv.m_pEntry[1]));
                z0 = _mm_mul_ps(z0, r2);
                NiMatrix3 kResult;
                _mm_store_ps(kResult.m_pEntry[0].m_pt, _mm_add_ps(_mm_add_ps(y0, x0), z0));
                __m128 z1 = _mm_shuffle_ps(m1, m1, 0xaa);
                const __m128& m2 = *reinterpret_cast<const __m128*>(&cameraRotation.m_pEntry[2]);
                __m128 x1 = _mm_mul_ps(_mm_shuffle_ps(m1, m1, 0x00), r0);
                z1 = _mm_mul_ps(z1, r2);
                _mm_store_ps(
                    kResult.m_pEntry[1].m_pt,
                    _mm_add_ps(_mm_add_ps(x1, _mm_mul_ps(_mm_shuffle_ps(m1, m1, 0x55), LoadRow(inv.m_pEntry[1]))),
                               z1));
                __m128 y2 = _mm_shuffle_ps(m2, m2, 0x55);
                __m128 z2 = _mm_shuffle_ps(m2, m2, 0xaa);
                __m128 x2 = _mm_mul_ps(_mm_shuffle_ps(m2, m2, 0x00), r0);
                y2 = _mm_mul_ps(y2, LoadRow(inv.m_pEntry[1]));
                z2 = _mm_mul_ps(z2, r2);
                _mm_store_ps(kResult.m_pEntry[2].m_pt, _mm_add_ps(_mm_add_ps(y2, x2), z2));
                inv = kResult;
            }
            spArtObject3D->m_kLocal.m_Rotate = inv;
            SetAlwaysDrawFunctor functor;
            BSVisit::TraverseScenegraphAVObjects(spArtObject3D, &functor);
        }
    }
}
