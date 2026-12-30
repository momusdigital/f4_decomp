#define NIPOINT4_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#include "f4_common.h"
#include <math.h>
#include <xmmintrin.h>
#include <emmintrin.h>
#include "shared/HandleManager.h"
#include "TESForm.h"
#include "types/BGSKeyword.h"
namespace TransformMath {
static inline __m128 SplatX(__m128 v) { return _mm_shuffle_ps(v, v, _MM_SHUFFLE(0,0,0,0)); }
static inline __m128 SplatY(__m128 v) { return _mm_shuffle_ps(v, v, _MM_SHUFFLE(1,1,1,1)); }
static inline __m128 SplatZ(__m128 v) { return _mm_shuffle_ps(v, v, _MM_SHUFFLE(2,2,2,2)); }
static inline __m128 SplatW(__m128 v) { return _mm_shuffle_ps(v, v, _MM_SHUFFLE(3,3,3,3)); }
static inline __m128 Recip(__m128 v) { return _mm_div_ps(_mm_set1_ps(1.0f), v); }
static inline __m128 Neg(__m128 v) { return _mm_sub_ps(_mm_setzero_ps(), v); }
}

#include "NiRefObject.h"
#include "NiPointer.h"
#include "NiPoint3.h"
#include "NiPoint3A.h"
#include "NiPoint4.h"
#include "NiMatrix3.h"
#include "NiTransform.h"
#include "BSTArray_inst.h"
#include "BSPointerHandle.h"
#include "BSTSingletonImplicit.h"
#include "TESObjectREFR.h"
#include "Actor.h"

class NiNode;
class BGSProjectile;
class TBO_InstanceData;
class TESBoundObject;
class hknpBSWorld;
class TaskQueueInterface;

// Partial scene object layout through its transform and flags.
class NiAVObject : public NiRefObject
{
public:
    uint64_t padding10[3];
    NiNode* m_pkParent;
    NiTransform m_kLocal;
    NiTransform m_kWorld;
    NiTransform m_kPreviousWorld;
    NiPoint4 kWorldBound;
    uint64_t m_spCollisionObject_m_pObject;
    uint64_t uiFlags;
};

class NiNode : public NiAVObject
{
};

class PlayerCharacter : public Actor
{
};

// Partial body layout through the layer index.
class hknpBody
{
public:
    uint64_t padding00[8];
    uint32_t uiFlags;
    uint16_t unk44;
    uint16_t usLayer;
};

struct hknpMotionPropertiesId
{
    enum Preset
    {
        STATIC = 0,
        DYNAMIC = 1,
        KEYFRAMED = 2
    };
};

class bhkNPCollisionObject : public NiRefObject
{
public:
    virtual void VSlot002(); virtual void VSlot003(); virtual void VSlot004(); virtual void VSlot005(); virtual void VSlot006();
    virtual void VSlot007(); virtual void VSlot008(); virtual void VSlot009(); virtual void VSlot010(); virtual void VSlot011();
    virtual void VSlot012(); virtual void VSlot013(); virtual void VSlot014(); virtual void VSlot015(); virtual void VSlot016();
    virtual void VSlot017(); virtual void VSlot018(); virtual void VSlot019(); virtual void VSlot020(); virtual void VSlot021();
    virtual void VSlot022(); virtual void VSlot023(); virtual void VSlot024(); virtual void VSlot025(); virtual void VSlot026();
    virtual void VSlot027(); virtual void VSlot028(); virtual void VSlot029(); virtual void VSlot030(); virtual void VSlot031();
    virtual void VSlot032(); virtual void VSlot033(); virtual void VSlot034(); virtual void VSlot035(); virtual void VSlot036();
    virtual void VSlot037(); virtual void VSlot038(); virtual void VSlot039();
    virtual void SetSceneGraphObject(NiAVObject* apSceneObject);   // slot 40 (+0x140)
    virtual void VSlot041(); virtual void VSlot042(); virtual void VSlot043(); virtual void VSlot044(); virtual void VSlot045();
    virtual void VSlot046();
    virtual void VSlot047();   // slot 47 (+0x178)

    const hknpBody* GetBody() const;

    NiAVObject* pSceneObject;
};

class bhkWorld
{
public:
    static bool SetMotion(NiAVObject* apObject, hknpMotionPropertiesId::Preset aePreset, bool abRecurse, bool abForce, bool abActivate);
};

class TaskQueueInterface
{
public:
    void QueueNodeAttach(NiAVObject* __restrict apObject, NiNode* __restrict apParent, bool abUpdate, bool abSkipTransform);
};

class ExtraDataList
{
public:
    void AddAttachedArrow3D(NiPointer<NiAVObject>& arspArrow, BGSProjectile* apProjectile);
};

class BGSKeywordForm
{
public:
    virtual ~BGSKeywordForm();
    virtual bool HasKeyword(const BGSKeyword* apKeyword, const TBO_InstanceData* apData) const;
};


class BGSDefaultObjectManager
{
public:
    TESForm* pObjectA[323]; // Partial table through the keyword used for ammunition recovery.
};

// Partial ammunition record through the keyword form and flags.
class TESAmmo
{
public:
    uint64_t padding000[39];
    BGSKeywordForm Keywords;
    uint64_t padding140[5];
    uint32_t data_uiHealth;
    uint8_t ucFlags;
};

class BGSEntryPoint
{
public:
    enum ENTRY_POINT
    {
        ENTRY_POINT_MOD_AMMO_RECOVERY = 0x15
    };
    static bool HandleEntryPoint(ENTRY_POINT aeEntryPoint, Actor* apPerkOwner, ...);
};

namespace BSRandom
{
    unsigned int UnsignedInt(unsigned int auiMax);
}

template <class T>
static inline bool IsEmpty(const BSTArray<T, BSTArrayHeapAllocator>& array)
{
    return array.size == 0;
}

template <class T>
static inline T& Last(BSTArray<T, BSTArrayHeapAllocator>& array)
{
    return static_cast<T*>(array.QBuffer())[array.size - 1];
}

template <class HandleType> class BSPointerHandleManager;
template <> class BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >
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
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// src: 0x14000ab60 and 0x14000ac90. A stale handle is invalidated only in the mutable overload.
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle,
                                NiPointer<T>& spSmartPointerOut)
    {
        if (aHandle.iBits)
        {
            const unsigned int uiEntryIndex = aHandle.iBits & 0x1fffff;
            const unsigned int uiEntryAge = aHandle.iBits & 0x3e00000;
            const BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiEntryIndex];
            spSmartPointerOut = static_cast<T*>(static_cast<BSHandleRefObject*>(rEntry.spPointer));
            if (!rEntry.IsValid(uiEntryAge) || (spSmartPointerOut->m_uiRefCount >> 11) != uiEntryIndex)
                spSmartPointerOut = 0;
        }
        else
        {
            spSmartPointerOut = 0;
        }
        return spSmartPointerOut != 0;
    }
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle,
                                NiPointer<T>& spSmartPointerOut)
    {
        if (aHandle.iBits)
        {
            const unsigned int uiEntryIndex = aHandle.iBits & 0x1fffff;
            const unsigned int uiEntryAge = aHandle.iBits & 0x3e00000;
            const BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiEntryIndex];
            spSmartPointerOut = static_cast<T*>(static_cast<BSHandleRefObject*>(rEntry.spPointer));
            if (!rEntry.IsValid(uiEntryAge) || (spSmartPointerOut->m_uiRefCount >> 11) != uiEntryIndex)
            {
                aHandle.iBits = 0;
                spSmartPointerOut = 0;
            }
        }
        else
        {
            spSmartPointerOut = 0;
        }
        return spSmartPointerOut != 0;
    }
};

// TESObjectREFR virtual slots following the TESForm entries.
class TESObjectREFRVirtuals : public TESObjectREFR
{
public:
    virtual void VSlot074();
    virtual void VSlot075();
    virtual void VSlot076();
    virtual void VSlot077();
    virtual void VSlot078();
    virtual void VSlot079();
    virtual void VSlot080();
    virtual void VSlot081();
    virtual void VSlot082();
    virtual void VSlot083();
    virtual void VSlot084();
    virtual void VSlot085();
    virtual void VSlot086();
    virtual void VSlot087();
    virtual void VSlot088();
    virtual void VSlot089();
    virtual void VSlot090();
    virtual void VSlot091();
    virtual void VSlot092();
    virtual void VSlot093();
    virtual void VSlot094();
    virtual void VSlot095();
    virtual void VSlot096();
    virtual void VSlot097();
    virtual void VSlot098();
    virtual void VSlot099();
    virtual void VSlot100();
    virtual void VSlot101();
    virtual void VSlot102();
    virtual void VSlot103();
    virtual void VSlot104();
    virtual void VSlot105();
    virtual void VSlot106();
    virtual void VSlot107();
    virtual void VSlot108();
    virtual void VSlot109();
    virtual void VSlot110();
    virtual void VSlot111();
    virtual void VSlot112();
    virtual void VSlot113();
    virtual void VSlot114();
    virtual void VSlot115();
    virtual void VSlot116();
    virtual void VSlot117();
    virtual void VSlot118();
    virtual void VSlot119();
    virtual void VSlot120();
    virtual void VSlot121();
    virtual void AddObjectToContainer(TESBoundObject* apObj, const BSTSmartPointer<ExtraDataList, ::BSTSmartPointerIntrusiveRefCount>& arExtra, int aiCount, TESObjectREFR* apOldContainer, unsigned int aeReason);   // slot 122 (+0x3d0)
    virtual void VSlot123();
    virtual void VSlot124();
    virtual void VSlot125();
    virtual bool IsDead() const;   // slot 126 (+0x3f0)
    virtual void VSlot127();
    virtual void VSlot128();
    virtual void VSlot129();
    virtual void VSlot130();
    virtual void VSlot131();
    virtual void VSlot132();
    virtual void VSlot133();
    virtual void VSlot134();
    virtual void VSlot135();
    virtual void VSlot136(bool abArg1, bool abArg2);   // slot 136 (+0x440)
    virtual void VSlot137();
    virtual void VSlot138();
    virtual void VSlot139();
    virtual NiAVObject* Get3D() const;   // slot 140 (+0x460)

};

// The second bit disables movement to the impact point.
struct GlobalFlags
{
    uint64_t padding000[108];

    uint32_t bFlag0 : 1;
    uint32_t bNoImpactMove : 1;
};

extern GlobalFlags* pSaveLoadGame;
extern const BSUntypedPointerHandle<21, 5> BSUntypedPointerHandle_21_5_hNull;
extern TESObjectREFR* TESObjectREFR_pPlayerRefr;
extern NiPointer<PlayerCharacter> pPlayer;
extern unsigned int iArrowInventoryChance_uValue_str;
extern float fCombatMissileStickDepth_uValue_str;
extern TaskQueueInterface* TaskQueueInterface_pInstance;
extern __declspec(thread) bool bhkAutoWorldMark_UseEmptyMarks;

bool Actor_GetEssential(const TESObjectREFRVirtuals* apActor, bool abCheckProtected);   // Actor::GetEssential
void TESObjectREFR_SetLocationOnReference(TESObjectREFR* apRef, const NiPoint3& arLocation);   // TESObjectREFR::SetLocationOnReference
void BSVisit_TraverseScenegraphNPCollision_lambda_818033a2(NiAVObject* apObject, const unsigned int& arLayer);   // BSVisit::TraverseScenegraphNPCollision with the layer setter
hknpBSWorld* bhkNPCollisionObject_GetWorld(bhkNPCollisionObject* apCollisionObject);   // bhkNPCollisionObject::AccessWorld
void hknpBSWorld_markForWrite(hknpBSWorld* apWorld);
void hknpBSWorld_unmarkForWrite(hknpBSWorld* apWorld);
void hknpBSWorld_unmarkForRead(hknpBSWorld* apWorld);

// The thread-local flag bypasses the world access calls.
class WorldWriteLocker
{
public:
    WorldWriteLocker(hknpBSWorld* apWorld)
    {
        pWorld = apWorld;
        iMode = 1;
        if (!bhkAutoWorldMark_UseEmptyMarks)
        {
            if (pWorld)
                hknpBSWorld_markForWrite(pWorld);
        }
        else
        {
            pWorld = 0;
            iMode = 2;
        }
    }
    ~WorldWriteLocker()
    {
        if (pWorld)
        {
            if (iMode == 0)
                hknpBSWorld_unmarkForRead(pWorld);
            else
                hknpBSWorld_unmarkForWrite(pWorld);
        }
    }

    hknpBSWorld* pWorld;
    int iMode;
};

inline __m128 LoadRotationRow(const NiMatrix3& m, unsigned int i) { return _mm_load_ps(m.m_pEntry[i].m_pt); }
inline void StoreRotationRow(NiMatrix3& m, unsigned int i, const __m128& v) { _mm_store_ps(m.m_pEntry[i].m_pt, v); }

inline __m128 LoadTranslationAndScale(const NiTransform& t) { return _mm_load_ps(&t.m_Translate.x); }
inline void StoreTranslationAndScale(NiTransform& t, const __m128& v) { _mm_store_ps(&t.m_Translate.x, v); }

// Transpose the orthogonal rotation, then apply it to the negated translation at inverse scale.
inline void InvertTransform(const NiTransform& arSource, NiTransform& arDest)
{
    using namespace TransformMath;
    __m128 r0 = LoadRotationRow(arSource.m_Rotate, 0);
    __m128 r1 = LoadRotationRow(arSource.m_Rotate, 1);
    __m128 r2 = LoadRotationRow(arSource.m_Rotate, 2);
    __m128 r3 = _mm_set_ps(1.0f, 0.0f, 0.0f, 0.0f);
    __m128 kT0 = _mm_shuffle_ps(r0, r1, 0x44);
    __m128 kT2 = _mm_shuffle_ps(r0, r1, 0xEE);
    __m128 kT1 = _mm_shuffle_ps(r2, r3, 0x44);
    __m128 translationScale = LoadTranslationAndScale(arSource);
    __m128 kT3 = _mm_shuffle_ps(r2, r3, 0xEE);
    r0 = _mm_shuffle_ps(kT0, kT1, 0x88);
    r1 = _mm_shuffle_ps(kT0, kT1, 0xDD);
    r2 = _mm_shuffle_ps(kT2, kT3, 0x88);
    __m128 inverseScale = Recip(SplatW(translationScale));
    __m128 negativeTranslation = Neg(translationScale);
    __m128 kT = _mm_add_ps(
        _mm_add_ps(_mm_mul_ps(SplatX(negativeTranslation), r0), _mm_mul_ps(SplatY(negativeTranslation), r1)),
        _mm_mul_ps(SplatZ(negativeTranslation), r2));
    kT = _mm_mul_ps(kT, inverseScale);
    // Swap X and W to replace the scale without disturbing XYZ.
    kT = _mm_shuffle_ps(kT, kT, 0x27);
    kT = _mm_move_ss(kT, inverseScale);
    kT = _mm_shuffle_ps(kT, kT, 0x27);
    StoreRotationRow(arDest.m_Rotate, 0, r0);
    StoreRotationRow(arDest.m_Rotate, 1, r1);
    StoreRotationRow(arDest.m_Rotate, 2, r2);
    StoreTranslationAndScale(arDest, kT);
}

enum ImpactResult
{
    IMPACT_RESULT_NONE,
    IMPACT_RESULT_DESTROY,
    IMPACT_RESULT_BOUNCE,
    IMPACT_RESULT_IMPALE,
    IMPACT_RESULT_STICK
};

class Projectile : public TESObjectREFRVirtuals
{
public:
    struct ImpactData
    {
        void FindClosestBone();

        NiPoint3A kLocation;
        NiPoint3A kNormal;
        BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hCollidee;
        uint32_t unk24;
        NiPointer<bhkNPCollisionObject> spCollisionObject;
        uint64_t padding30[2];
        NiNode* pClosestBone;
        uint64_t padding48[3];
    };

    void Kill();
    void TurnOffParticles(bool abNow);
    BGSProjectile* GetProjectileBase() const;

protected:
    void Sync3DWithReference(bool abForce, bool abWorld, NiAVObject* apObject);

public:
    BSTArray<ImpactData, BSTArrayHeapAllocator> ImpactsA;
    uint64_t unk128;
    NiTransform kFollowTransform;
    NiPointer<bhkNPCollisionObject> spCollisionObject;
    uint64_t spDroppedRefr_m_pObject;
    NiPoint3 kVelocity;
    uint32_t Velocity_x;
    uint64_t padding190[3];
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hShooter;
    uint32_t hDesiredTarget_iBits;
    uint64_t padding1b0[19];
    TESAmmo* pAmmoSource;
    uint64_t padding250[2];
    uint64_t uiProjectileFlags;
    uint64_t unk268;
};

class MissileProjectile : public Projectile
{
protected:
    void MakeClutter(bhkNPCollisionObject* apCollisionObject);
    bool ProcessBounce();
    void ProcessStick();

public:
    NiMatrix3 DismemberedLimbRotation;
    NiPoint3 DismemberedLimbOffset;
    NiPointer<bhkNPCollisionObject> spModelCollision;
    ImpactResult eImpactResult;
    bool bWaitingToInitialize3D;
    bool bDeferProcessImpale;
};

static_assert(sizeof(Projectile::ImpactData) == 0x60, "Impact record stride");
static_assert(sizeof(MissileProjectile) == 0x2c0, "Missile projectile layout");

// src: PC_PDB_2019 0x140fc5870
void MissileProjectile::ProcessStick()
{
    const bool bNoImpactMove = pSaveLoadGame->bNoImpactMove;
    NiPointer<NiAVObject> spprojectile3D = Get3D();
    if (spprojectile3D && !IsEmpty(ImpactsA))
    {
        ImpactData& rimpact = Last(ImpactsA);
        if (!rimpact.spCollisionObject)
        {
            if (!bWaitingToInitialize3D && !(rimpact.hCollidee == BSUntypedPointerHandle_21_5_hNull))
                Kill();
        }
        else
        {
            const hknpBody* pbody = rimpact.spCollisionObject->GetBody();
            NiPointer<TESObjectREFR> spcollidee;
            BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(rimpact.hCollidee, spcollidee);
            TESObjectREFRVirtuals* pactor = 0;
            if (spcollidee)
                pactor = (spcollidee->cFormType == 0x41)
                    ? static_cast<TESObjectREFRVirtuals*>(static_cast<TESObjectREFR*>(spcollidee)) : nullptr;
            if (pactor)
            {
                TurnOffParticles(false);
                spprojectile3D->uiFlags |= 0x400;
                if (!pactor->IsDead() && !Actor_GetEssential(pactor, false))
                {
                    TESAmmo* pammo = pAmmoSource;
                    // Only playable ammunition is eligible for recovery.
                    if (pammo && (static_cast<uint8_t>(~(pammo->ucFlags >> 1)) & 1))
                    {
                        BGSKeywordForm& rform = pammo->Keywords;
                        BGSDefaultObjectManager& rdom = BSTSingletonImplicit<BGSDefaultObjectManager>::QInstance();
                        if (!rform.HasKeyword(reinterpret_cast<BGSKeyword*>(rdom.pObjectA[322]), 0))
                        {
                            float fchance = static_cast<float>(iArrowInventoryChance_uValue_str);
                            NiPointer<TESObjectREFR> spshooter;
                            BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(
                                static_cast<const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > >(hShooter), spshooter);
                            if (spshooter && spshooter == TESObjectREFR_pPlayerRefr)
                                BGSEntryPoint::HandleEntryPoint(BGSEntryPoint::ENTRY_POINT_MOD_AMMO_RECOVERY, pPlayer, &fchance);
                            if (static_cast<float>(BSRandom::UnsignedInt(100)) < fchance)
                            {
                                BSTSmartPointer<ExtraDataList, ::BSTSmartPointerIntrusiveRefCount> spextra;
                                spextra.pPtr = 0;
                                pactor->AddObjectToContainer(reinterpret_cast<TESBoundObject*>(pAmmoSource), spextra, 1, 0, 0);
                            }
                        }
                    }
                    if (!rimpact.pClosestBone)
                        rimpact.FindClosestBone();
                    if (NiNode* pBone = rimpact.pClosestBone)
                    {
                        // Express the impact point and projectile orientation in the bone frame.
                        NiTransform invWorldParentTransf;
                        invWorldParentTransf.m_fScale = 1.0f;
                        InvertTransform(pBone->m_kWorld, invWorldParentTransf);
                        NiTransform childWorldTransf;
                        childWorldTransf.m_Translate = rimpact.kLocation + kVelocity * fCombatMissileStickDepth_uValue_str;
                        // The scene object and the new stack-local child transform have disjoint storage.
                        const NiTransform* __restrict projectileWorld = &spprojectile3D->m_kWorld;
                        childWorldTransf.m_Rotate = projectileWorld->m_Rotate;
                        childWorldTransf.m_fScale = projectileWorld->m_fScale;
                        NiTransform childLocalTransf;
                        childLocalTransf = invWorldParentTransf * childWorldTransf;
                        VSlot136(false, true);
                        TaskQueueInterface_pInstance->QueueNodeAttach(spprojectile3D, rimpact.pClosestBone, true, false);
                        spprojectile3D->m_kLocal.m_Translate = childLocalTransf.m_Translate;
                        spprojectile3D->m_kLocal.m_Rotate = childLocalTransf.m_Rotate;
                        spprojectile3D->m_kLocal.m_fScale = fabsf(childLocalTransf.m_fScale);
                        ExtraDataList* pextra = pactor->spExtraList.pPtr;
                        pextra->AddAttachedArrow3D(spprojectile3D, GetProjectileBase());
                        pactor->AddChange(static_cast<int>(0x80000000));
                    }
                }
                Kill();
            }
            else if (pbody)
            {
                if (spCollisionObject)
                {
                    spCollisionObject->VSlot047();
                    spCollisionObject->SetSceneGraphObject(0);
                }
                spCollisionObject = spModelCollision;
                if (spCollisionObject)
                {
                    spCollisionObject->SetSceneGraphObject(spprojectile3D);
                    MakeClutter(spCollisionObject);
                }
                if (!bNoImpactMove)
                    TESObjectREFR_SetLocationOnReference(this, rimpact.kLocation + kVelocity * fCombatMissileStickDepth_uValue_str);
                Sync3DWithReference(false, false, 0);
                WorldWriteLocker kLocker(spCollisionObject ? bhkNPCollisionObject_GetWorld(spCollisionObject) : 0);
                if (pbody->uiFlags & 1)
                {
                    bhkWorld::SetMotion(spprojectile3D, hknpMotionPropertiesId::STATIC, false, false, true);
                }
                else
                {
                    bhkWorld::SetMotion(spprojectile3D, hknpMotionPropertiesId::KEYFRAMED, false, false, true);
                    uiProjectileFlags |= 0x80;
                    // A moving target needs the relative transform to carry the projectile with it.
                    NiAVObject* ptarget = rimpact.spCollisionObject->pSceneObject;
                    if (!bNoImpactMove && ptarget)
                    {
                        NiTransform targetInvert;
                        targetInvert.m_fScale = 1.0f;
                        InvertTransform(ptarget->m_kWorld, targetInvert);
                        kFollowTransform = targetInvert * spprojectile3D->m_kWorld;
                    }
                    unsigned int uiLayer = pbody->usLayer;
                    BSVisit_TraverseScenegraphNPCollision_lambda_818033a2(spprojectile3D, uiLayer);
                }
            }
            else
            {
                ProcessBounce();
            }
        }
    }
}
