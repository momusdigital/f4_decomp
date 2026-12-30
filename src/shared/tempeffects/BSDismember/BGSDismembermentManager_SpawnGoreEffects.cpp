// BGSDismembermentManager::SpawnGoreEffects: after a cut, finds the gore node of the severed body part, builds the gore
// transform, drops a skinned weapon from the limb, spawns the dismember explosion and generic debris, hands the limb node
// to the actor's process (or, for an exploded limb, queues the limb for release and explodes it), then spawns the blood
// spray particles with their decal emitters on the gore node and on the limb.
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT4_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include "NiPoint4.h"
#include "NiMatrix3.h"
#include "NiTransform.h"
#include "NiRefObject.h"
#include "NiPointer.h"
#include "BSHandleRefObject.h"
#include "BSFixedString.h"
#include "TESForm.h"
#include "BSPointerHandle.h"
#include "OBJ_REFR.h"
#include <xmmintrin.h>
#include <emmintrin.h>

#include <DirectXMath.h>
#include "shared/HandleManager.h"
#include "AIProcess.h"
#include "ACTOR_CRITICAL_STAGE.h"

// src: PC_PDB_2019 0x1402ae970 (function name, parameters and locals)
// src: PDB 1.10.155 (class, struct, member, method, parameter and enumeration names, bases, layouts, virtual slots
// and template arguments of the stand-in types; bytes with no member names are gaps named by their offset)

class TESObjectCELL;
class TESRace;
class BGSExplosion;
class BGSMaterialType;
class BGSImpactDataSet;
class BSShaderTextureSet;
class ActorValueInfo;
class MagicItem;
class EffectItem;
class MagicCaster;
class NiNode;
class Actor;

namespace BGSBodyPartDefs
{
    enum LIMB_ENUM
    {
        LIMB_NONE = -1
    };
    enum CAUSE_OF_DEATH
    {
        CAUSE_NONE = -1
    };
}

// src: PDB 1.10.155 (class NiAVObject: the parent and the world transform at their offsets, GetObjectByName)
class NiAVObject : public NiRefObject
{
public:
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
    virtual void UpdateControllers();
    virtual void PerformOp();
    virtual void AttachProperty();
    virtual void SetMaterialNeedsUpdate();
    virtual void SetDefaultMaterialNeedsUpdateFlag();
    virtual void SetAppCulled();
    virtual NiAVObject* GetObjectByName(const BSFixedString& arName);

    uint8_t gap010[0x18];
    NiNode* m_pkParent;  // 28
    NiTransform m_kLocal;  // 30
    NiTransform m_kWorld;  // 70
};

class NiNode : public NiAVObject
{
public:
    virtual void SetSelectiveUpdateFlags();
    virtual void UpdateDownwardPass();
    virtual void UpdateSelectedDownwardPass();
    virtual void UpdateRigidDownwardPass();
    virtual void UpdateWorldBound();
    virtual void UpdateWorldData();
    virtual void UpdateTransformAndBounds();
    virtual void UpdateTransforms();
    virtual void PreAttachUpdate();
    virtual void PostAttachUpdate();
    virtual void OnVisible();
    virtual void AttachChild();
    virtual void InsertChildAt();
    virtual void unknown1E0();
    virtual void DetachChild(NiAVObject* apChild);
};

// src: PDB 1.10.155 (class NiObjectGarbage, Add)
class NiObjectGarbage
{
public:
    static bool Add(const NiPointer<NiRefObject>& arspObject);
};

// src: PDB 1.10.155 (class BSUtilities, GetObjectByName)
class BSUtilities
{
public:
    static NiAVObject* GetObjectByName(NiAVObject* apRoot, const BSFixedString& arName, bool abTryCaseSensitive, bool abSearchChildren);
};

// src: PDB 1.10.155 (class TESModel: the model path, GetModel)
class TESModel
{
public:
    virtual ~TESModel();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void unknown028();
    virtual void unknown030();
    virtual const char* GetModel();

    BSFixedString cModel;  // 08
    uint8_t gap010[0x20];
};

// src: PDB 1.10.155 (class BGSImpactData: bases, the decal texture set at its offset)
class BGSImpactData : public TESForm, public TESModel
{
public:
    uint8_t IsTriShape[0x18];
    BSShaderTextureSet* pDecalTextureSet;  // 68
};

// src: PDB 1.10.155 (class BGSImpactDataSet, GetImpactData)
class BGSImpactDataSet
{
public:
    BGSImpactData* GetImpactData(const BGSMaterialType* apMaterial);
};

// src: PDB 1.10.155 (class BGSBodyPart: the target bone name at its offset)
class BGSBodyPart
{
public:
    uint8_t unknown000[0x48];
    BSFixedString sTargetBone;  // 48
};

// src: PDB 1.10.155 (class BGSBodyPartData, GetBodyPart)
class BGSBodyPartData
{
public:
    BGSBodyPart* GetBodyPart(BGSBodyPartDefs::LIMB_ENUM aeLimb) const;
};

// src: PDB 1.10.155 (class BGSDebris, SpawnDebris)
class BGSDebris
{
public:
    void SpawnDebris(TESObjectCELL* apCell, const NiPoint3& arPos, unsigned int auiCount, float afScale, TESObjectREFR* apRef) const;
};

// src: PDB 1.10.155 (class TESRace: the dismemberment members)
class TESRace
{
public:
    BGSDebris* GetDismemberGenericDebris(BGSBodyPart* apPart);
    unsigned char GetDismemberGenericDebrisCount(BGSBodyPart* apPart);
    float GetDismemberGenericDebrisScale(BGSBodyPart* apPart) const;
    BGSExplosion* GetDismemberExplosion(BGSBodyPart* apPart);
    BGSImpactDataSet* GetDismemberImpactDataSet(BGSBodyPart* apPart);
    BGSImpactDataSet* GetExplosionImpactDataSet(BGSBodyPart* apPart);
    unsigned char GetDismemberDecalCount(BGSBodyPart* apPart);
    unsigned char GetExplosionDecalCount(BGSBodyPart* apPart);
};

// src: PDB 1.10.155 (the biped holder: the skinned weapon flag at its offset)
struct BipedAnimData
{
    uint8_t unknown000[0xe78];
    bool bWeaponSkinned;  // e78
};
struct BipedAnimHolder
{
    BipedAnimData* pBiped;
};

// src: PDB 1.10.155 (bases, the destructor, virtual slots named where the PDB names them, the members at their
// offsets, the size, 0x110; a private copy of the flag-only kit header, counted debt)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    virtual ~TESObjectREFR();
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
    virtual void unknown2A0();
    virtual void unknown2A8();
    virtual void unknown2B0();
    virtual void unknown2B8();
    virtual void unknown2C0();
    virtual void unknown2C8();
    virtual void unknown2D0();
    virtual void unknown2D8();
    virtual void unknown2E0();
    virtual void unknown2E8();
    virtual void unknown2F0();
    virtual void unknown2F8();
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
    virtual void unknown3A0();
    virtual void unknown3A8();
    virtual void unknown3B0();
    virtual void unknown3B8();
    virtual void unknown3C0();
    virtual void unknown3C8();
    virtual void unknown3D0();
    virtual void unknown3D8();
    virtual void unknown3E0();
    virtual void unknown3E8();
    virtual void unknown3F0();
    virtual void unknown3F8();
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
    virtual void unknown460();
    virtual void unknown468();
    virtual void unknown470();
    virtual void unknown478();
    virtual void unknown480();
    virtual TESRace* unknown488();
    virtual void unknown490();
    virtual void unknown498();
    virtual void unknown4A0();
    virtual void unknown4A8();
    virtual void unknown4B0();
    virtual void unknown4B8();
    virtual void unknown4C0();
    virtual void unknown4C8();
    virtual void unknown4D0();
    virtual void unknown4D8();
    virtual void unknown4E0();
    virtual void unknown4E8();
    virtual void unknown4F0();
    virtual void unknown4F8();
    virtual void unknown500();
    virtual void unknown508();
    virtual BipedAnimHolder* unknown510();
    float GetScale() const;
    TESObjectCELL* GetParentCell() const { return pParentCell; }

    uint8_t unknown030[0x88];
    TESObjectCELL* pParentCell;  // b8
    OBJ_REFR data;  // c0
    uint8_t unknown0f0[0x20];
};


// src: PDB 1.10.155 (base, the non-virtual members this function calls, the members at their offsets, the size, 0x490;
// a private copy of the flag-only kit header, counted debt)
class Actor : public TESObjectREFR
{
public:
    BGSBodyPartData* GetBodyPartData() const;
    void SetupDismembermentGoreTransform(const BGSBodyPart& arBodyPart, const NiAVObject& arNode, float afCutOffset, NiTransform& arTransform);
    bool HasBlood();
    BGSMaterialType* GetBloodImpactMaterial(BGSBodyPartDefs::LIMB_ENUM aeLimb);
    void ExplodeLimb(BGSBodyPartDefs::LIMB_ENUM aeLimb, NiAVObject* apNode, const NiTransform& arTransform);
    void SpawnExplosionSpecialDebris3D(BGSBodyPartDefs::LIMB_ENUM aeLimb, NiAVObject* apNode, NiPointer<NiNode>& arspLimb);

    uint8_t StreamCanSkip[0x1f0];
    AIProcess* pCurrentProcess;  // 300
    uint8_t unknown308[0x70];
    int eCriticalStage;  // 378
    uint8_t unknown37c[0x114];
};

// src: PDB 1.10.155 (struct SpawnExplosionData: the members at their offsets, the size, 0x90)
struct SpawnExplosionData
{
    SpawnExplosionData()
        : pExplosionBase(0), pCell(0), pOwnerRef(0), pExplodedRef(0), pSpawnRef(0), pSpell(0), pEffect(0), pCaster(0), fScale(1.0f)
    {
    }

    BGSExplosion* pExplosionBase;  // 00
    TESObjectCELL* pCell;  // 08
    TESObjectREFR* pOwnerRef;  // 10
    TESObjectREFR* pExplodedRef;  // 18
    TESObjectREFR* pSpawnRef;  // 20
    MagicItem* pSpell;  // 28
    EffectItem* pEffect;  // 30
    MagicCaster* pCaster;  // 38
    NiPoint3 Origin;  // 40
    NiMatrix3 Rotation;  // 50
    float fScale;  // 80
};

// src: PDB 1.10.155 (class Explosion, SpawnExplosion)
class Explosion
{
public:
    static Explosion* SpawnExplosion(SpawnExplosionData& arData);
};

class BGSDecalEmitter;

// src: PDB 1.10.155 (class BSTempEffectParticle: the decal emitter at its offset, Spawn, SetDecalImpactData)
class BSTempEffectParticle
{
public:
    static BSTempEffectParticle* Spawn(TESObjectCELL* apCell, float afLifetime, const char* apModelName, const NiMatrix3& arRotation, const NiPoint3& arPosition, float afScale, unsigned int auiFlags, NiAVObject* apTarget);
    void SetDecalImpactData(BGSImpactData* apImpactData);

    uint8_t unknown000[0xe8];
    BGSDecalEmitter* pDecalEmitter;  // e8
};

// src: PDB 1.10.155 (class BGSDecalEmitter: the constructor, the size, 0x18)
class BGSDecalEmitter
{
public:
    BGSDecalEmitter(BSTempEffectParticle* apParticle, BGSImpactData* apImpactData, int aiDecalCount);

    BSTempEffectParticle* pParticle;  // 00
    BGSImpactData* pImpactData;  // 08
    int iDecalCount;  // 10
};

// src: PDB 1.10.155 (struct DISMEMBERMENT_CREATION_DATA: the members at their offsets, the size, 0xa0)
struct DISMEMBERMENT_CREATION_DATA
{
    NiTransform ReferencePose;  // 00
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hActor;  // 40
    NiPointer<NiNode> spModelRoot;  // 48
    NiPointer<NiNode> spDismemberBone;  // 50
    NiPointer<BSShaderTextureSet> spDismemberTexSet;  // 58
    NiPointer<BSShaderTextureSet> spMeatCollarTexSet;  // 60
    uint8_t DismemberObject[0x10];  // 68 (BGSObjectInstance)
    const ActorValueInfo* pDismemberLocation;  // 78
    float fCutOffset;  // 80
    float fCutRadius;  // 84
    float fTessellationFactor;  // 88
    BGSBodyPartDefs::LIMB_ENUM eLimb;  // 8c
    BGSBodyPartDefs::CAUSE_OF_DEATH eDismemberCause;  // 90
    unsigned int uiSeg;  // 94
    bool bAlreadyDismembered;  // 98
    bool bBodyBloodSpray;  // 99
    bool bSpawnEffects;  // 9a
    bool bExplode;  // 9b
    bool bBloodyMess;  // 9c
    bool bModelSwapDismemberment;  // 9d
    bool bNoBodyStump;  // 9e
    bool bFindFirstValidChildBone;  // 9f
};

// src: PDB 1.10.155 (the handle manager interface, GetSmartPointer)
template <class T, class TManager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
};

// src: PDB 1.10.155 (BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::Entry, size 0x10; members iHandleEntryBits,
// spPointer; IsValid / QAge / IsInUse)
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

// src: PC_PDB_2019 0x14000ac90 (the body, as the matched MagicCaster::DoExplosion reads it; out of line in the game)
template <class T, class TManager>
bool BSPointerHandleManagerInterface<T, TManager>::GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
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

// src: PDB 1.10.155 (class BGSDismembermentManager)
class BGSDismembermentManager
{
public:
    void SpawnGoreEffects(const DISMEMBERMENT_CREATION_DATA& arInput, NiPointer<NiNode>& aspLimb, NiPointer<NiNode>& aspPrevLimb);
};

extern const NiTransform NiTransform_IDENTITY;  // the identity transform (src: PDB 1.10.155)
extern const BSFixedString FixedStrings_strWeapon;  // the weapon node name (src: PDB 1.10.155)
extern const float DEG_1_BSDismember;  // pi / 180, this file's copy (set at startup by 0x1429bfcf0)
static const float DEG_90_BSDismember = DEG_1_BSDismember * 90.0f;  // DEG_90 (src: PDB 1.10.155; set at startup by 0x1429bfd10)

// src: PC_PDB_2019 0x1402bf470, 0x14013e380 (NiMatrix3::MakeYRotation and NiMatrix3::operator*)
// Q14: stand-in bodies for the two matrix members the game inlines here (the rotation through DirectXMath, as its kept
// copy reads; the product row by row)
// Q14: DirectXMath's XMMatrixRotationY, written out (its rows stored by MakeYRotation in the order the inlined copy
// here stores them)
inline DirectX::XMMATRIX YRotationMatrix(float fAngle)
{
    float SinAngle;
    float CosAngle;
    DirectX::XMScalarSinCos(&SinAngle, &CosAngle, fAngle);
    DirectX::XMVECTOR vSin = _mm_set_ss(SinAngle);
    DirectX::XMVECTOR vCos = _mm_set_ss(CosAngle);
    vSin = _mm_shuffle_ps(vSin, vCos, _MM_SHUFFLE(3, 0, 3, 0));
    DirectX::XMMATRIX M;
    M.r[2] = vSin;
    M.r[1] = DirectX::g_XMIdentityR1;
    vSin = _mm_shuffle_ps(vSin, vSin, _MM_SHUFFLE(3, 0, 1, 2));
    vSin = _mm_mul_ps(vSin, DirectX::g_XMNegateZ);
    M.r[0] = vSin;
    M.r[3] = DirectX::g_XMIdentityR3;
    return M;
}

void NiMatrix3::MakeYRotation(float fAngle)
{
    DirectX::XMMATRIX kRotation = YRotationMatrix(-fAngle);
    DirectX::XMVECTOR vId = _mm_load_ps(&DirectX::g_XMIdentityR1.f[0]);
    _mm_store_ps(m_pEntry[1].m_pt, vId);
    _mm_store_ps(m_pEntry[2].m_pt, kRotation.r[2]);
    _mm_store_ps(m_pEntry[0].m_pt, kRotation.r[0]);
}

NiMatrix3 NiMatrix3::operator*(const NiMatrix3& mat) const
{
    NiMatrix3 result;
    // Q14: the padded rows read as four-lane rows; each result row takes the first term, then the other two are added to it
    const __m128* kLeft = reinterpret_cast<const __m128*>(m_pEntry);
    const __m128* kRight = reinterpret_cast<const __m128*>(mat.m_pEntry);
    _mm_store_ps(result.m_pEntry[0].m_pt, _mm_mul_ps(_mm_shuffle_ps(kRight[0], kRight[0], 0x00), kLeft[0]));
    _mm_store_ps(result.m_pEntry[0].m_pt, _mm_add_ps(_mm_add_ps(_mm_load_ps(result.m_pEntry[0].m_pt),
        _mm_mul_ps(_mm_shuffle_ps(kRight[0], kRight[0], 0x55), kLeft[1])),
        _mm_mul_ps(_mm_shuffle_ps(kRight[0], kRight[0], 0xaa), kLeft[2])));
    _mm_store_ps(result.m_pEntry[1].m_pt, _mm_mul_ps(_mm_shuffle_ps(kRight[1], kRight[1], 0x00), kLeft[0]));
    _mm_store_ps(result.m_pEntry[1].m_pt, _mm_add_ps(_mm_add_ps(_mm_load_ps(result.m_pEntry[1].m_pt),
        _mm_mul_ps(_mm_shuffle_ps(kRight[1], kRight[1], 0x55), kLeft[1])),
        _mm_mul_ps(_mm_shuffle_ps(kRight[1], kRight[1], 0xaa), kLeft[2])));
    _mm_store_ps(result.m_pEntry[2].m_pt, _mm_mul_ps(_mm_shuffle_ps(kRight[2], kRight[2], 0x00), kLeft[0]));
    _mm_store_ps(result.m_pEntry[2].m_pt, _mm_add_ps(_mm_add_ps(_mm_load_ps(result.m_pEntry[2].m_pt),
        _mm_mul_ps(_mm_shuffle_ps(kRight[2], kRight[2], 0x55), kLeft[1])),
        _mm_mul_ps(_mm_shuffle_ps(kRight[2], kRight[2], 0xaa), kLeft[2])));
    return result;
}

// src: PC_PDB_2019 0x1402ae970
void BGSDismembermentManager::SpawnGoreEffects(const DISMEMBERMENT_CREATION_DATA& arInput, NiPointer<NiNode>& aspLimb, NiPointer<NiNode>& aspPrevLimb)
{
    NiPointer<TESObjectREFR> spactorhandle;
    // Q14: the actor handle passed as a reference handle (a copy of its bits)
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hRef;
    hRef.iBits = arInput.hActor.iBits;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hRef, spactorhandle);
    Actor* pActor = spactorhandle->cFormType == 0x41 ? static_cast<Actor*>(static_cast<TESObjectREFR*>(spactorhandle)) : 0;
    // Q14: the reference's own 3D, called directly
    NiAVObject* p3D = pActor->TESObjectREFR::Get3D();
    BGSBodyPartData* pBodyPartData = pActor->GetBodyPartData();
    BGSBodyPart* pBodyPart = pBodyPartData ? pBodyPartData->GetBodyPart(arInput.eLimb) : 0;
    TESRace* pRace = pActor->unknown488();
    NiAVObject* pGoreNode = 0;
    if (pBodyPart)
        pGoreNode = p3D->GetObjectByName(pBodyPart->sTargetBone);
    if (!pGoreNode)
        pGoreNode = arInput.spDismemberBone;

    // Q14: the engine's NiTransform constructor sets the scale to one; the shared header declares none
    NiTransform goreTransform;
    // Q14: the identity copied as four-lane rows
    _mm_store_ps(goreTransform.m_Rotate.m_pEntry[0].m_pt, _mm_load_ps(NiTransform_IDENTITY.m_Rotate.m_pEntry[0].m_pt));
    _mm_store_ps(goreTransform.m_Rotate.m_pEntry[1].m_pt, _mm_load_ps(NiTransform_IDENTITY.m_Rotate.m_pEntry[1].m_pt));
    _mm_store_ps(goreTransform.m_Rotate.m_pEntry[2].m_pt, _mm_load_ps(NiTransform_IDENTITY.m_Rotate.m_pEntry[2].m_pt));
    goreTransform.m_fScale = 1.0f;
    _mm_store_ps(&goreTransform.m_Translate.x, _mm_load_ps(&NiTransform_IDENTITY.m_Translate.x));
    if (pBodyPart && pGoreNode)
        pActor->SetupDismembermentGoreTransform(*pBodyPart, *pGoreNode, arInput.fCutOffset, goreTransform);

    if (!arInput.bExplode)
    {
        if (aspLimb)
        {
            NiAVObject* pWeapon = BSUtilities::GetObjectByName(aspLimb, FixedStrings_strWeapon, true, true);
            if (pWeapon && pWeapon != aspLimb && pWeapon->m_pkParent && !pActor->unknown510()->pBiped->bWeaponSkinned)
                pWeapon->m_pkParent->DetachChild(pWeapon);

            if (!arInput.bAlreadyDismembered && arInput.bSpawnEffects && pBodyPart && pGoreNode)
            {
                BGSDebris* pDebris = pRace->GetDismemberGenericDebris(pBodyPart);
                unsigned char ucDebrisCount = pRace->GetDismemberGenericDebrisCount(pBodyPart);
                BGSExplosion* pExplosion = pRace->GetDismemberExplosion(pBodyPart);
                if (pExplosion)
                {
                    SpawnExplosionData data;
                    data.pExplosionBase = pExplosion;
                    data.pCell = pActor->pParentCell;
                    data.Origin = goreTransform.m_Translate;
                    data.Rotation = goreTransform.m_Rotate;
                    Explosion::SpawnExplosion(data);
                }
                if (pDebris && ucDebrisCount > 0)
                {
                    float fDebrisScale = pRace->GetDismemberGenericDebrisScale(pBodyPart);
                    pDebris->SpawnDebris(pActor->GetParentCell(), goreTransform.m_Translate, ucDebrisCount, pActor->GetScale() * fDebrisScale, pActor);
                }
            }
            pActor->pCurrentProcess->StoreDismemberedLimbNode(arInput.eLimb, aspLimb ? aspLimb : aspPrevLimb);
        }
    }
    else if (pGoreNode)
    {
        if (aspLimb)
            NiObjectGarbage::Add(NiPointer<NiRefObject>(aspLimb));
        if (arInput.bSpawnEffects)
            pActor->ExplodeLimb(arInput.eLimb, pGoreNode, goreTransform);
        pActor->SpawnExplosionSpecialDebris3D(arInput.eLimb, pGoreNode, aspLimb);
    }

    if (!arInput.bAlreadyDismembered && arInput.bSpawnEffects && pBodyPart && pActor->HasBlood())
    {
        BGSMaterialType* pMaterial = pActor->GetBloodImpactMaterial(arInput.eLimb);
        BGSImpactDataSet* pImpactDataSet = !arInput.bExplode && aspLimb ? pRace->GetDismemberImpactDataSet(pBodyPart) : pRace->GetExplosionImpactDataSet(pBodyPart);
        BGSImpactData* pImpactData = pImpactDataSet ? pImpactDataSet->GetImpactData(pMaterial) : 0;
        TESModel* pModel = pImpactData;
        int iDecalCount = !arInput.bExplode && aspLimb ? pRace->GetDismemberDecalCount(pBodyPart) : pRace->GetExplosionDecalCount(pBodyPart);
        if (pModel && pModel->cModel.QLength() && pActor->eCriticalStage == ACS_NONE && pGoreNode)
        {
            if (arInput.bBodyBloodSpray)
            {
                NiMatrix3 particleRot;
                particleRot.MakeYRotation(-DEG_90_BSDismember);
                particleRot = pGoreNode->m_kWorld.m_Rotate * particleRot;
                BSTempEffectParticle* pParticle = BSTempEffectParticle::Spawn(pActor->GetParentCell(), 1.0f, pModel->GetModel(), particleRot, goreTransform.m_Translate, pActor->GetScale(), 7, pGoreNode);
                if (pParticle && pImpactData->pDecalTextureSet)
                {
                    pParticle->SetDecalImpactData(pImpactData);
                    pParticle->pDecalEmitter = new BGSDecalEmitter(pParticle, pImpactData, iDecalCount);
                }
            }
            if (!arInput.bExplode && aspLimb)
            {
                NiNode* pLimb = aspLimb;
                NiMatrix3 particleRot;
                particleRot.MakeYRotation(DEG_90_BSDismember);
                particleRot = pGoreNode->m_kWorld.m_Rotate * particleRot;
                BSTempEffectParticle* pParticle = BSTempEffectParticle::Spawn(pActor->GetParentCell(), 1.0f, pModel->GetModel(), particleRot, goreTransform.m_Translate, pActor->GetScale(), 7, pLimb);
                if (pParticle && pImpactData->pDecalTextureSet)
                {
                    pParticle->SetDecalImpactData(pImpactData);
                    pParticle->pDecalEmitter = new BGSDecalEmitter(pParticle, pImpactData, iDecalCount);
                }
            }
        }
    }
}


