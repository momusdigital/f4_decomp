#include <math.h>
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS
#include "f4_common.h"
#include "ActorValueOwner.h"
#include "NiAVObject.h"
#include "NiPoint3A.h"
#include "OBJ_REFR.h"
#include "BSFixedString.h"
#include "BSSimpleList.h"
#include "BSExtraData.h"
#include "BSHandleRefObject.h"
#include <intrin.h>
#include "NiPointer.h"
#include <DirectXMath.h>

class TESObjectREFR;
class Actor;
class Explosion;
class TESForm;
class TESImageSpaceModifier;
class ActorCause;
class MagicCaster;
class HandleManager;
class HitData;
class ActorValueInfo;
class SpellItem;

template<int V0, int V1> class BSUntypedPointerHandle;
template<> class BSUntypedPointerHandle<21,5>
{
public:
    BSUntypedPointerHandle() {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& other) : iBits(other.iBits) {}
    static const BSUntypedPointerHandle hNull;
    unsigned int iBits;
};

template<class THandleTarget, class THandleBase> class BSPointerHandle : public THandleBase
{
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& other) { this->iBits = other.iBits; }
    BSPointerHandle(const THandleBase& other) { this->iBits = other.iBits; }
};

struct hknpBodyId
{
    unsigned int id;
};

template<class Handle> class BSPointerHandleManager;
template<>
class BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >
{
public:
    class Entry
    {
    public:
        bool IsValid(unsigned int aiAge) const { return IsInUse() && QAge() == aiAge; }
        unsigned int QAge() const { return iHandleEntryBits & 0x3e00000; }
        int IsInUse() const { return iHandleEntryBits & 0x4000000; }

        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template<class T, class TManager>
class BSPointerHandleManagerInterface
{
public:
    // proven body, kept copy 0x14000ac90 (TESObjectREFR); the same body is kept at 0x140023870 (Actor)
    // @f4-second-body 0x140023870
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21,5> >& handle, NiPointer<T>& result)
    {
        const unsigned int bits = handle.iBits;
        if (!(bits)) {
            result = nullptr;
        } else {
            const unsigned int index = bits & 0x1fffff;
            const int age = bits & 0x3e00000;
            const BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
            BSHandleRefObject* object = entry.spPointer;
            result = static_cast<T*>(object);
            if (!(entry.iHandleEntryBits & 0x4000000) || (entry.iHandleEntryBits & 0x3e00000) != age
                || (result->m_uiRefCount >> 11) != index)
                result = nullptr;
        }
        return result != nullptr;
    }
};

template<class TInterface> class BSPointerHandleSmartPointer;
template<class T>
class BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<T, HandleManager> > : public NiPointer<T>
{
public:
    BSPointerHandleSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21,5> > handle) : NiPointer<T>()
    {
        BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(handle, *this);
    }
    T* get() const { return this->m_pObject; }
};

class TESForm
{
public:
    virtual ~TESForm();
    uint64_t SourceFiles_pArray;
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
    unsigned char unknown01b[5];
    unsigned int GetFormID() const { return iFormID; }
};

class TESBoundObject : public TESForm
{
public:
    unsigned char unknown020[0x90];
    SpellItem* pSpell;
    unsigned char unknown0b8[0x18];
    TESImageSpaceModifier* pImageSpaceModifier;
    unsigned char unknown0d8[0x5c];
    unsigned int uiDataFlags;
    unsigned char unknown138[4];
    bool IsSkipLOS() const { return (uiDataFlags >> 4) & 1; }
    unsigned int GetPushType() const { return (uiDataFlags >> 2) & 3; }
};

class TESImageSpaceModifier
{
};

namespace MagicSystem
{
    enum CastingSource
    {
        CastingSource0 = 0,
        CastingSource1 = 1,
        CastingSource2 = 2,
        CastingSource3 = 3
    };
}

class MagicCaster
{
public:
    virtual ~MagicCaster();
    virtual void Update();
    virtual void CastSpellImmediate(SpellItem* pSpell, bool bNoHitEffectArt, TESObjectREFR* pTarget, float fEffectiveness, bool bHostileEffectivenessOnly, float fMagnitudeOverride, Actor* pBlameActor);
};

class NonActorMagicCaster
{
public:
    unsigned char unknown000[0x18];
    MagicCaster magicCaster;
};


class bhkWorld;
class TESObjectCELL
{
public:
    bhkWorld* GetHavokWorld();
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    virtual ~TESObjectREFR();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknownVirtual030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknownVirtual060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual void unknown0a0();
    virtual void unknown0a8();
    virtual void unknown0b0();
    virtual void unknown0b8();
    virtual void unknown0c0();
    virtual void unknown0c8();
    virtual void unknown0d0();
    virtual void unknown0d8();
    virtual void unknown0e0();
    virtual void unknown0e8();
    virtual void unknownVirtual0f0();
    virtual void unknown0f8();
    virtual void unknown100();
    virtual void unknown108();
    virtual void unknown110();
    virtual void unknown118();
    virtual void unknown120();
    virtual void unknown128();
    virtual void unknown130();
    virtual void unknown138();
    virtual void unknown140();
    virtual void unknown148();
    virtual void unknown150();
    virtual void unknown158();
    virtual void unknown160();
    virtual void unknown168();
    virtual void unknown170();
    virtual void unknown178();
    virtual void unknown180();
    virtual void unknown188();
    virtual void unknown190();
    virtual void unknown198();
    virtual void unknown1a0();
    virtual void unknown1a8();
    virtual void unknown1b0();
    virtual void unknown1b8();
    virtual void unknown1c0();
    virtual void unknown1c8();
    virtual void unknown1d0();
    virtual void unknown1d8();
    virtual void unknown1e0();
    virtual void unknown1e8();
    virtual void unknown1f0();
    virtual void unknown1f8();
    virtual void unknown200();
    virtual void unknown208();
    virtual void unknown210();
    virtual void unknown218();
    virtual void unknown220();
    virtual void unknown228();
    virtual void unknown230();
    virtual void unknown238();
    virtual void unknown240();
    virtual void unknown248();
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
    virtual void SetActorCause(ActorCause* pActorCause);
    virtual ActorCause* GetActorCause() const;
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
    virtual MagicCaster* GetMagicCaster(MagicSystem::CastingSource source);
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
    virtual NiAVObject* Get3D(bool value) const;
    virtual void unknown468();
    virtual void unknown470();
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
    virtual bool IsDead(char bNotEssential) const;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21,5> > GetHandle();
    void DamageObject(float fDamage, bool bFlag);
    BSExtraData* GetExtraData(unsigned char cType) const;
    using BSHandleRefObject::IncRefCount;
    using BSHandleRefObject::DecRefCount;
    bool IsBit11() const { return (iFormFlags >> 11) & 1; }
    bool IsBit23() const { return (iFormFlags >> 23) & 1; }
    bool IsBit24() const { return (iFormFlags >> 24) & 1; }
    unsigned char unknown030[0x28];
    ActorValueOwner avOwner;
    unsigned char unknown060[0x58];
    TESObjectCELL* pParentCell;
    OBJ_REFR data;
    unsigned char unknown0f0[0x20];
private:
    // Static player reference pointer read by Explosion.
    friend class Explosion;
    static TESObjectREFR* pPlayerRefr;
};

class ActorCause
{
public:
        BSPointerHandle<Actor, BSUntypedPointerHandle<21,5> > GetActorHandle() const { return hActor; }
    BSPointerHandle<Actor, BSUntypedPointerHandle<21,5> > hActor;
    unsigned char unknown004[0x1c];
};

class Actor : public TESObjectREFR
{
public:
    void ClearLastHitData();
    void HitMe(const HitData& hitData);
    unsigned char unknown110[0x380];
};

class HitData
{
public:
    HitData();
    ~HitData();
    void InitializeExplosionData(Actor* pAggressor, Actor* pTarget, Explosion& explosion, float fPower);
    unsigned char unknown000[0x90];
    float fHealthDamage;
    unsigned char unknown094[0x4c];
};

template<class T> struct BSTSmartPointerIntrusiveRefCount;
template<class T, template<class> class TTraits>
class BSTSmartPointer
{
public:
    ~BSTSmartPointer()
    {
        T* pObject = m_pObject;
        if (pObject && _InterlockedDecrement(reinterpret_cast<long*>(&pObject->m_uiRefCount)) == 0)
            delete pObject;
    }
    T* m_pObject;
};

class TBO_InstanceData : public NiRefObject
{
};

class BGSObjectInstance
{
public:
    BGSObjectInstance(const BGSObjectInstance& other);
    ~BGSObjectInstance() {}
    TESForm* pObject;
    BSTSmartPointer<TBO_InstanceData, BSTSmartPointerIntrusiveRefCount> spInstanceData;
};

class TESObjectWEAP;

template<class TInstanceForm> class BGSObjectInstanceT : public BGSObjectInstance
{
};

class ScrapHeap;
class BSTObjectArenaScrapAllocBase
{
public:
    BSTObjectArenaScrapAllocBase();
    ScrapHeap* pArena;
};

struct BSTObjectArenaScrapAlloc : public BSTObjectArenaScrapAllocBase
{
    void* Allocate(unsigned int uiSize) const;
};

template<class TTreeKey, class TTreeValue, class TTreeEntry, class TTreeAllocator, int TreeCapacity, int TreePolicyFlags> class BSTBTreePolicy : public TTreeAllocator
{
public:
    struct Node
    {
        unsigned int keys[8];
        Node* children[9];
        uint32_t count;
        unsigned int unknown06c[5];
    };
    ~BSTBTreePolicy();
    bool SetAtImpl(const TTreeKey& key, const TTreeValue& value);
    bool QContains(const TTreeKey& value) const
    {
        Node* node = pRoot;
        while (node)
        {
            unsigned int count = node->count;
            unsigned int low = 0;
            unsigned int high = count;
            while (low < high)
            {
                unsigned int mid = (low + high) / 2;
                if (value.id <= node->keys[mid])
                    high = mid;
                else
                    low = mid + 1;
            }
            if (high < count && node->keys[high] == value.id)
                return true;
            node = node->children[high];
        }
        return false;
    }
    unsigned int unknown008;
    unsigned int unknown00c;
    Node* pRoot;
    void* unknown018;
};

template<class TScrapValue> class BSTScrapSet
{
public:
    struct Entry
    {
        TScrapValue key;
        TScrapValue value;
    };
    typedef BSTBTreePolicy<TScrapValue, TScrapValue, Entry, BSTObjectArenaScrapAlloc, 128, 0> Policy;
    BSTScrapSet()
    {
        policy.unknown008 = 0;
        policy.unknown00c = 8;
        policy.pRoot = 0;
        policy.unknown018 = 0;
        typename Policy::Node* node = static_cast<typename Policy::Node*>(policy.Allocate(0x80));
        node->count = 0;
        node->children[0] = 0;
        policy.pRoot = node;
    }
    bool Contains(TScrapValue value) const { return policy.QContains(value); }
    void Insert(TScrapValue value) { policy.SetAtImpl(value, value); }
private:
    Policy policy;
};

class hknpBSWorld
{
};

class bhkWorld
{
public:
    unsigned char unknown000[0x60];
    hknpBSWorld* pWorld;
};

class bhkNPCollisionObject
{
public:
    static bhkNPCollisionObject* Getbhk(const hknpBSWorld* pWorld, const hknpBodyId& bodyId);
    unsigned char unknown000[0x10];
    NiAVObject* pObject;
};

namespace TESHavokUtilities
{
    TESObjectREFR* FindBodyIdRef(const hknpBSWorld& world, hknpBodyId bodyId);
}

class ExtraObjectBreakable : public BSExtraData
{
public:
    bool DamageBodyHealth(float fDamage, const TESObjectREFR& target, NiAVObject& object);
};

class CombatFormulas
{
public:
    static float CalcExplosionPower(float fInner, float fOuter, float fDistance);
    static bool CheckKnockdown(ActorValueOwner* pOwner, int iValue);
};

class ImageSpaceModifierInstanceForm
{
public:
    static ImageSpaceModifierInstanceForm* Trigger(TESImageSpaceModifier* pModifier, float fStrength, NiAVObject* pObject);
};

enum PLAYER_ACTION
{
    PLAYER_ACTION0 = 0,
    PLAYER_ACTION9 = 9
};

class PlayerCharacter
{
public:
    void AddPlayerAction(PLAYER_ACTION eAction, TESObjectREFR* pTarget);
};

namespace TESObjectREFR_Events
{
    void SendHit(const NiPointer<TESObjectREFR>& target, const NiPointer<TESObjectREFR>& cause, unsigned int uiSource, unsigned int uiProjectile, const BSFixedString& name);
}

extern NiPointer<PlayerCharacter> pPlayer;
extern unsigned int hPlayer_2;
extern TESForm* IgnoreExplosionKnockdownAV_DO_pForm;
extern const __m128 DirectX_g_XMInfinity;   // infinity in every lane

class hknpClosestUniqueBodyIdHitCollector
{
public:
    struct Hit
    {
        unsigned char unknown000[0x40];
        hknpBodyId bodyId;
        unsigned char unknown044[0x1c];
        hknpBodyId GetBodyId() const { return bodyId; }
    };
    virtual ~hknpClosestUniqueBodyIdHitCollector();
    virtual void unknown008();
    virtual void reset();
    virtual void addHit();
    virtual void hasHit();
    virtual int GetNumHits();
    virtual const Hit* GetHits() const;
    unsigned char unknown038[0x408];
};

// Vector length with an infinite result masked to zero.
inline __m128 LengthXM(const NiPoint3A& arPoint)
{
    __m128 length = DirectX::XMVector3Length(_mm_load_ps(&arPoint.x));
    return _mm_and_ps(_mm_cmpneq_ps(length, DirectX_g_XMInfinity), length);
}

class Explosion : public TESObjectREFR
{
public:
    struct ExplosionTarget
    {
        BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21,5> > hRef;
        unsigned int uiFlags;
        float fDistanceSquared;
        bool IsBit1() const { return (uiFlags >> 1) & 1; }
        bool IsProcessed() const { return (uiFlags >> 2) & 1; }
    };
    void ProcessTargets(); // src: PC_PDB_2019 0x140fad9b0
    Actor* GetOwnerActor() const;
    float GetDamage();
    void PushActor(Actor* pActor, float fPower);
    static bool RunLOSPick(const Explosion* pExplosion, const NiPoint3A& location, TESObjectREFR* pTarget, const NiPoint3A& targetLocation, const NiPoint3A& closestNormal, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21,5> > hitHandle);
    bool IsNoHit() const { return (uiFlags >> 7) & 1; }
    hknpClosestUniqueBodyIdHitCollector Collector;
    unsigned char unknown520[0x18];
    float fInnerRadius;
    float fOuterRadius;
    float fImageSpaceRadius;
    float fDamageMult;
    BSSimpleList<ExplosionTarget*> TargetList;
    unsigned char unknown558[0x38];
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21,5> > hOwner;
    unsigned char unknown594[0x14];
    NonActorMagicCaster* pCaster;
    BGSObjectInstanceT<TESObjectWEAP> WeaponSource;
    unsigned char unknown5c0[0x20];
    NiPoint3A ClosestPointNormal;
    unsigned char unknown5f0[8];
    unsigned int uiFlags;
    unsigned char unknown5fc[4];
};

// src: PC_PDB_2019 0x140fad9b0

void Explosion::ProcessTargets()
{
    uiFlags |= 4;
    BSSimpleList<ExplosionTarget*>* pNode = &TargetList;
    if ((int)uiFlags < 0) Collector.GetNumHits(); else Collector.GetNumHits();

    BSTScrapSet<hknpBodyId> bodyDamageAppliedSet;

    for (; pNode && (pNode->m_pkNext || pNode->m_item); )
    {
        ExplosionTarget* pTarget = pNode->m_item;
        pNode = pNode->m_pkNext;
        if (pTarget && !pTarget->IsProcessed())
        {
        BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > sptargetRef(pTarget->hRef);
        if (sptargetRef && !sptargetRef->IsBit23() && !sptargetRef->IsBit11())
        {
            float fDistance;
            if (pTarget->fDistanceSquared != 3.402823466e+38f)
            {
                fDistance = sqrtf(pTarget->fDistanceSquared);
            }
            else
            {
                // NiPoint3A is 16-byte aligned in the engine.
                __declspec(align(16)) NiPoint3A kDelta = sptargetRef->data.Location - data.Location;
                fDistance = _mm_cvtss_f32(LengthXM(kDelta));
            }

            float fPower = CombatFormulas::CalcExplosionPower(fInnerRadius, fOuterRadius, fDistance);
            TESObjectREFR* pRef = sptargetRef;
            Actor* pActor = pRef->cFormType == 0x41 ? static_cast<Actor*>(pRef) : 0;
            bool bIsPlayer = pActor && pActor == TESObjectREFR::pPlayerRefr;
            if (bIsPlayer)
            {
                float fStrength;
                if (fImageSpaceRadius > 0.0f)
                    fStrength = CombatFormulas::CalcExplosionPower(0.0f, fImageSpaceRadius, fDistance);
                else
                    fStrength = 1.0f;
                if (fStrength > 0.0f)
                {
                    TESImageSpaceModifier* pImageSpace = data.pObjectReference->pImageSpaceModifier;
                    if (pImageSpace)
                        ImageSpaceModifierInstanceForm::Trigger(pImageSpace, fStrength, Get3D());
                }
            }

            if (fPower > 0.0f)
            {
                if (pActor)
                    pActor->ClearLastHitData();

                ActorCause* pActorCause = GetActorCause();
                BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Actor, HandleManager> > spactorCause(pActorCause ? pActorCause->GetActorHandle() : BSUntypedPointerHandle<21,5>::hNull);
                BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > sprefrCause(spactorCause ? spactorCause->GetHandle() : BSUntypedPointerHandle<21,5>::hNull);

                unsigned int uiSourceID;
                if (BGSObjectInstanceT<TESObjectWEAP>(WeaponSource).pObject)
                    uiSourceID = BGSObjectInstanceT<TESObjectWEAP>(WeaponSource).pObject->GetFormID();
                else
                    uiSourceID = data.pObjectReference->GetFormID();
                TESObjectREFR_Events::SendHit(sptargetRef, sprefrCause, uiSourceID, 0, BSFixedString::QEmptyString());

                if (sptargetRef->IsBit23() && hOwner.iBits == hPlayer_2)
                    pPlayer->AddPlayerAction(PLAYER_ACTION9, sptargetRef);

                if (pActor)
                {
                    if (data.pObjectReference->IsSkipLOS() || Explosion::RunLOSPick(this, data.Location, pActor, pActor->data.Location, ClosestPointNormal, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21,5> >()))
                    {
                        HitData hitData;
                        Actor* pOwnerActor = GetOwnerActor();
                        if (!IsNoHit())
                        {
                            hitData.InitializeExplosionData(pOwnerActor, pActor, *this, fPower);
                            pActor->HitMe(hitData);
                        }

                        SpellItem* pSpell = data.pObjectReference->pSpell;
                        if (pSpell)
                        {
                            MagicCaster* pMagicCaster;
                            if (pCaster)
                                pMagicCaster = &pCaster->magicCaster;
                            else if (pOwnerActor)
                                pMagicCaster = pOwnerActor->GetMagicCaster(MagicSystem::CastingSource3);
                            else
                                pMagicCaster = 0;
                            if (pMagicCaster)
                                pMagicCaster->CastSpellImmediate(pSpell, false, pActor, 1.0f, false, 0.0f, 0);
                        }

                        ActorValueInfo* pResistInfo = IgnoreExplosionKnockdownAV_DO_pForm && IgnoreExplosionKnockdownAV_DO_pForm->cFormType == 0x62 ? reinterpret_cast<ActorValueInfo*>(IgnoreExplosionKnockdownAV_DO_pForm) : 0;
                        if (!pActor->IsDead(true) && (!pResistInfo || pActor->avOwner.GetActorValue(*pResistInfo) == 0.0f))
                        {
                            bool bPush = false;
                            switch (data.pObjectReference->GetPushType())
                            {
                            case 1:
                                bPush = true;
                                break;
                            case 2:
                                bPush = CombatFormulas::CheckKnockdown(&pActor->avOwner, static_cast<int>(hitData.fHealthDamage));
                                break;
                            case 3:
                                bPush = !bIsPlayer;
                                break;
                            }
                            if (bPush)
                                PushActor(pActor, fPower);
                        }
                    }
                }
                else
                {
                    float fDamage = GetDamage() * fPower;
                    if (fDamage > 0.0f && sptargetRef->IsBit24())
                    {
                        if (data.pObjectReference->IsSkipLOS() || Explosion::RunLOSPick(this, data.Location, sptargetRef, sptargetRef->data.Location, ClosestPointNormal, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21,5> >()))
                        {
                            if (sptargetRef->IsBit24() || pTarget->IsBit1())
                                sptargetRef->SetActorCause(GetActorCause());
                            sptargetRef->DamageObject(fDamage, false);
                        }
                    }

                    ExtraObjectBreakable* pBreakable = static_cast<ExtraObjectBreakable*>(sptargetRef->GetExtraData(0xc6));
                    if (pBreakable && pParentCell)
                    {
                        bhkWorld* pbhkWorld = pParentCell->GetHavokWorld();
                        if (pbhkWorld)
                        {
                            hknpBSWorld* pWorld = pbhkWorld->pWorld;
                            if (pWorld)
                            {
                                for (int i = 0; i < Collector.GetNumHits(); ++i)
                                {
                                    const hknpClosestUniqueBodyIdHitCollector::Hit* pHit = &Collector.GetHits()[i];
                                    if (!bodyDamageAppliedSet.Contains(pHit->GetBodyId()))
                                    {
                                        bhkNPCollisionObject* pCollisionObject = bhkNPCollisionObject::Getbhk(pWorld, pHit->GetBodyId());
                                        TESObjectREFR* pBodyRef = TESHavokUtilities::FindBodyIdRef(*pWorld, pHit->GetBodyId());
                                        if (pCollisionObject && pCollisionObject->pObject && pBodyRef == sptargetRef)
                                        {
                                            pBreakable->DamageBodyHealth(fDamage, *sptargetRef, *pCollisionObject->pObject);
                                            bodyDamageAppliedSet.Insert(pHit->GetBodyId());
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }

        pTarget->uiFlags |= 4;
        }
    }
}
