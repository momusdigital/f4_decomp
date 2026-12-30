// src/f4staging/f4blk_140fd0000_5_f4_mnipoint3copy.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSSoundHandle.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "NiObject.h"
#include "OBJ_REFR.h"
#include <math.h>
#include <intrin.h>

// @f4 0x140fd55f0
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
namespace f4m_140fd55f0 {
#define NIPOINT3COPY_SPECIAL_MEMBERS

class NiNode;
class NiRTTI;
class NiExtraDataContainer;
class NiCollisionObject;
class TESObjectCELL;
class TESBoundObject;
class LOADED_REF_DATA;
class BGSInventoryList;
class ExtraDataList;
class BSFixedString;
class bhkNPCollisionObject;
class NiLight;
class ActorCause;
class BGSExplosion;
class MagicItem;
class EffectSetting;
class QueuedFile;
class TESObjectWEAP;
class TESAmmo;
class TBO_InstanceData;
class BSActiveGraphIfInactiveEvent;
class BSAnimationGraphEvent;
namespace BGSInventoryListEvent { class Event; }
namespace ActorValueEvents { class ActorValueChangedEvent; }


class NiPoint4
{
public:
    NiPoint4& operator=(const NiPoint4& kPt)
    {
        Set(kPt.x, kPt.y, kPt.z, kPt.w);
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

class __declspec(align(16)) NiMatrix3
{
public:
    NiMatrix3& operator=(const NiMatrix3& arMat)
    {
        for (int i = 0; i < 3; ++i)
            entry[i] = arMat.entry[i];
        return *this;
    }
    void FromEulerAnglesZXY(float fZ, float fX, float fY);

    NiPoint4 entry[3];
};

struct NiTransform
{
    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};

struct NiBound { NiPoint3 m_kCenter; float m_fRadius; };

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    unsigned int m_uiRefCount;
};

class NiTimeController;

class NiObjectNET : public NiObject
{
public:
    const char* m_kName;
    NiTimeController* m_spControllers;
    NiExtraDataContainer* m_pExtraData;
};

template <class T, class Owner>
struct NiTFlags
{
    T flags;
};

class NiAVObject : public NiObjectNET
{
public:
    NiNode* m_pkParent;
    NiTransform m_kLocal;
    NiTransform m_kWorld;
    NiBound m_kWorldBound;
    NiTransform m_kPreviousWorld;
    NiCollisionObject* m_spCollisionObject;
    NiTFlags<uint64_t, NiAVObject> m_uFlags;
};

class NiTimeController
{
public:
    static void StartAnimations(NiObjectNET* apObj);
};

template <class T>
class NiPointer
{
public:
    NiPointer(T* apObject = 0) : m_pObject(apObject) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            T* pOld = m_pObject;
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

class BSIntrusiveRefCounted
{
public:
    unsigned int uiRefCount;  // +08 in a class with a vtable
};

struct BSTSmartPointerIntrusiveRefCount
{
    template <class T>
    static void Release(T* apObject)
    {
        if (_InterlockedDecrement((long*)&apObject->uiRefCount) == 0)
            delete apObject;
    }
};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer()
    {
        T* pObject = pPtr;
        if (pObject)
            RefManager::Release(pObject);
    }

    T* pPtr;
};

class BSAnimationGraphManager : public BSIntrusiveRefCounted
{
public:
    virtual ~BSAnimationGraphManager();
};

class TESFileArray;
struct TESFileContainer { const TESFileArray* pSourceFiles; };

class TESForm
{
public:
    virtual ~TESForm();
    // Placeholders for virtual slots this function does not use (keep the slot offsets).
    virtual void UnknownVirtual008();
    virtual void UnknownVirtual010();
    virtual void UnknownVirtual018();
    virtual void UnknownVirtual020();
    virtual void UnknownVirtual028();
    virtual void UnknownVirtual030();
    virtual void UnknownVirtual038();
    virtual void UnknownVirtual040();
    virtual void UnknownVirtual048();
    virtual void UnknownVirtual050();
    virtual void UnknownVirtual058();
    virtual void UnknownVirtual060();
    virtual void UnknownVirtual068();
    virtual void UnknownVirtual070();
    virtual void UnknownVirtual078();
    virtual void UnknownVirtual080();
    virtual void UnknownVirtual088();
    virtual void UnknownVirtual090();
    virtual void UnknownVirtual098();
    virtual void UnknownVirtual0A0();
    virtual void UnknownVirtual0A8();
    virtual void UnknownVirtual0B0();
    virtual void UnknownVirtual0B8();
    virtual void UnknownVirtual0C0();
    virtual void UnknownVirtual0C8();
    virtual void UnknownVirtual0D0();
    virtual void UnknownVirtual0D8();
    virtual void UnknownVirtual0E0();
    virtual void UnknownVirtual0E8();
    virtual void UnknownVirtual0F0();
    virtual void UnknownVirtual0F8();
    virtual void UnknownVirtual100();
    virtual void UnknownVirtual108();
    virtual void UnknownVirtual110();
    virtual void UnknownVirtual118();
    virtual void UnknownVirtual120();
    virtual void UnknownVirtual128();
    virtual void UnknownVirtual130();
    virtual void UnknownVirtual138();
    virtual void UnknownVirtual140();
    virtual void UnknownVirtual148();
    virtual void UnknownVirtual150();
    virtual void UnknownVirtual158();
    virtual void UnknownVirtual160();
    virtual void UnknownVirtual168();
    virtual void UnknownVirtual170();
    virtual void UnknownVirtual178();
    virtual void UnknownVirtual180();
    virtual void UnknownVirtual188();
    virtual void UnknownVirtual190();
    virtual void UnknownVirtual198();
    virtual void UnknownVirtual1A0();
    virtual void UnknownVirtual1A8();
    virtual void UnknownVirtual1B0();
    virtual void UnknownVirtual1B8();
    virtual void UnknownVirtual1C0();
    virtual void UnknownVirtual1C8();
    virtual void UnknownVirtual1D0();
    virtual void UnknownVirtual1D8();
    virtual void UnknownVirtual1E0();
    virtual void UnknownVirtual1E8();
    virtual void UnknownVirtual1F0();
    virtual void UnknownVirtual1F8();
    virtual void UnknownVirtual200();
    virtual void UnknownVirtual208();
    virtual void UnknownVirtual210();
    virtual void UnknownVirtual218();
    virtual void UnknownVirtual220();
    virtual void UnknownVirtual228();
    virtual void UnknownVirtual230();
    virtual void UnknownVirtual238();
    virtual void UnknownVirtual240();
    virtual void UnknownVirtual248();
    virtual void UnknownVirtual250();
    virtual void UnknownVirtual258();
    virtual void UnknownVirtual260();
    virtual void UnknownVirtual268();
    virtual void UnknownVirtual270();
    virtual void UnknownVirtual278();
    virtual void UnknownVirtual280();
    virtual void UnknownVirtual288();
    virtual void UnknownVirtual290();
    virtual void UnknownVirtual298();
    virtual void UnknownVirtual2A0();
    virtual void UnknownVirtual2A8();
    virtual void UnknownVirtual2B0();
    virtual void UnknownVirtual2B8();
    virtual void UnknownVirtual2C0();
    virtual void UnknownVirtual2C8();
    virtual void UnknownVirtual2D0();
    virtual void UnknownVirtual2D8();
    virtual void UnknownVirtual2E0();
    virtual void UnknownVirtual2E8();
    virtual void UnknownVirtual2F0();
    virtual void UnknownVirtual2F8();
    virtual void UnknownVirtual300();
    virtual void UnknownVirtual308();
    virtual void UnknownVirtual310();
    virtual void UnknownVirtual318();
    virtual void UnknownVirtual320();
    virtual void UnknownVirtual328();
    virtual void UnknownVirtual330();
    virtual void UnknownVirtual338();
    virtual void UnknownVirtual340();
    virtual void UnknownVirtual348();
    virtual void UnknownVirtual350();
    virtual void UnknownVirtual358();
    virtual void UnknownVirtual360();
    virtual void UnknownVirtual368();
    virtual void UnknownVirtual370();
    virtual void UnknownVirtual378();
    virtual void UnknownVirtual380();
    virtual void UnknownVirtual388();
    virtual void UnknownVirtual390();
    virtual void UnknownVirtual398();
    virtual void UnknownVirtual3A0();
    virtual void UnknownVirtual3A8();
    virtual void UnknownVirtual3B0();
    virtual void UnknownVirtual3B8();
    virtual void UnknownVirtual3C0();
    virtual void UnknownVirtual3C8();
    virtual void UnknownVirtual3D0();
    virtual void UnknownVirtual3D8();
    virtual void UnknownVirtual3E0();
    virtual void UnknownVirtual3E8();
    virtual void UnknownVirtual3F0();
    virtual void UnknownVirtual3F8();
    virtual void UnknownVirtual400();
    virtual void UnknownVirtual408();
    virtual void UnknownVirtual410();
    virtual void UnknownVirtual418();
    virtual void UnknownVirtual420();
    virtual void UnknownVirtual428();
    virtual void UnknownVirtual430();
    virtual void UnknownVirtual438();
    virtual void UnknownVirtual440();
    virtual void UnknownVirtual448();
    virtual void UnknownVirtual450();
    virtual void UnknownVirtual458();
    virtual NiAVObject* Get3D() const;

    TESFileContainer SourceFiles;     // +08
    unsigned int iFormFlags;          // +10
    unsigned int iFormID;             // +14
    unsigned short sInGameFormFlags;  // +18
    unsigned char cFormType;          // +1A
};

class BSHandleRefObject : public NiRefObject
{
public:
    void IncRefCount() { _InterlockedIncrement((long*)&m_uiRefCount); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement((long*)&m_uiRefCount) & 0x3FF) == 0)
            DeleteThis();
    }
};

template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink();
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
};

template <class Event>
class BSTEventSource
{
public:
    BSSpinLock mLock;
    BSTArray<BSTEventSink<Event>*> pSinksA;
    BSTArray<BSTEventSink<Event>*> pPendingRegistersA;
    BSTArray<BSTEventSink<Event>*> pPendingUnregistersA;
    unsigned char cNotifying;
};

class IAnimationGraphManagerHolder
{
public:
    virtual ~IAnimationGraphManagerHolder();
    virtual bool NotifyAnimationGraphImpl(const BSFixedString& arEventName);
    virtual void EventSuccessfullyProcessed();
    virtual void SetNotifyOnLoad(bool abValue);
    virtual bool GetAnimationGraphManagerImpl(BSTSmartPointer<BSAnimationGraphManager>& arspGraphManager) const;
};

class IKeywordFormBase
{
public:
    virtual ~IKeywordFormBase();
};

class ActorValueOwner
{
public:
    virtual ~ActorValueOwner();
};


class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>,
                      public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder,
                      public IKeywordFormBase,
                      public ActorValueOwner,
                      public BSTEventSource<ActorValueEvents::ActorValueChangedEvent>
{
public:
    static bool HasAddonFlags(NiNode* apNode);
    static bool AddMasterParticleAddonNodes(NiNode* apNode, bool abForce);

    TESObjectCELL* pParentCell;                                          // +B8
    OBJ_REFR data;                                                       // +C0
    LOADED_REF_DATA* pLoadedData;                                        // +F0
    BGSInventoryList* pInventoryList;                                    // +F8
    BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> spExtraList;  // +100
    unsigned short usRefScale;                                           // +108
    unsigned char eModelState;                                           // +10A
    bool bPredestroyed;                                                  // +10B
};

template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    unsigned int uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};

template <class T>
struct BGSObjectInstanceT
{
    T* pObject;
    TBO_InstanceData* pInstanceData;
};

namespace MagicSystem { enum CastingSource { kLeftHand }; }
namespace BGSBodyPartDefs { enum LIMB_ENUM { kTorso }; }
struct BGSEquipIndex { unsigned int iIndex; };

class BSMagicShaderParticles;

struct BGSProjectileData
{
    unsigned int iFlags;
    float fGravity;
    float fSpeed;
};

// Only the projectile data block is needed here; its base forms fill the first 0xC0 bytes.
class BGSProjectile
{
public:
    char BaseForms[0xC0];
    BGSProjectileData data;  // +C0
};

enum ACTOR_LOS_LOCATION
{
    LOS_LOCATION_EYE,
    LOS_LOCATION_HEAD,
    LOS_LOCATION_TORSO,
    LOS_LOCATION_FEET,
};

struct HandleEntry
{
    unsigned int uiBits;         // age bits and the in-use bit, as in a handle
    BSHandleRefObject* pObject;
};

extern HandleEntry DAT_1438cd030[];  // the handle table of the handle manager

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // @f4-second-body 0x14000ac90
    static bool GetSmartPointer(const BSPointerHandle<T>& ahHandle, NiPointer<T>& aspObject)
    {
        unsigned int uiHandle = ahHandle.uiHandle;
        if (uiHandle)
        {
            unsigned int uiIndex = uiHandle & 0x1fffff;
            unsigned int uiAge = uiHandle & 0x3e00000;
            HandleEntry& rEntry = DAT_1438cd030[uiIndex];
            aspObject = static_cast<T*>(rEntry.pObject);
            // The handle index is kept in the upper bits of the object's reference count.
            if (!(rEntry.uiBits & 0x4000000) || (rEntry.uiBits & 0x3e00000) != uiAge
                || (aspObject.m_pObject->m_uiRefCount >> 11) != uiIndex)
                aspObject = 0;
        }
        else
        {
            aspObject = 0;
        }
        return aspObject != 0;
    }
};

class HandleManager;

class CombatUtilities
{
public:
    static NiPoint3 GetAngleToProjectedTarget(NiPoint3 aStartPos, TESObjectREFR* apTarget, float afSpeed, float afGravity, ACTOR_LOS_LOCATION aeLocation);
};

extern const NiMatrix3 DAT_143848810;  // NiMatrix3::IDENTITY
extern const BSPointerHandle<TESObjectREFR> DAT_1438cce04;  // the null handle

class Projectile : public TESObjectREFR
{
public:
    struct ImpactData;

    // Placeholders for virtual slots this function does not use (keep the slot offsets).
    virtual void UnknownVirtual468();
    virtual void UnknownVirtual470();
    virtual void UnknownVirtual478();
    virtual void UnknownVirtual480();
    virtual void UnknownVirtual488();
    virtual void UnknownVirtual490();
    virtual void UnknownVirtual498();
    virtual void UnknownVirtual4A0();
    virtual void UnknownVirtual4A8();
    virtual void UnknownVirtual4B0();
    virtual void UnknownVirtual4B8();
    virtual void UnknownVirtual4C0();
    virtual void UnknownVirtual4C8();
    virtual void UnknownVirtual4D0();
    virtual void UnknownVirtual4D8();
    virtual void UnknownVirtual4E0();
    virtual void UnknownVirtual4E8();
    virtual void UnknownVirtual4F0();
    virtual void UnknownVirtual4F8();
    virtual void UnknownVirtual500();
    virtual void UnknownVirtual508();
    virtual void UnknownVirtual510();
    virtual void UnknownVirtual518();
    virtual void UnknownVirtual520();
    virtual void UnknownVirtual528();
    virtual void UnknownVirtual530();
    virtual void UnknownVirtual538();
    virtual void UnknownVirtual540();
    virtual void UnknownVirtual548();
    virtual void UnknownVirtual550();
    virtual void UnknownVirtual558();
    virtual void UnknownVirtual560();
    virtual void UnknownVirtual568();
    virtual void UnknownVirtual570();
    virtual void UnknownVirtual578();
    virtual void UnknownVirtual580();
    virtual void UnknownVirtual588();
    virtual void UnknownVirtual590();
    virtual void UnknownVirtual598();
    virtual void UnknownVirtual5A0();
    virtual void UnknownVirtual5A8();
    virtual void UnknownVirtual5B0();
    virtual void UnknownVirtual5B8();
    virtual void UnknownVirtual5C0();
    virtual void UnknownVirtual5C8();
    virtual void UnknownVirtual5D0();
    virtual void UnknownVirtual5D8();
    virtual void UnknownVirtual5E0();
    virtual void UnknownVirtual5E8();
    virtual void UnknownVirtual5F0();
    virtual void UnknownVirtual5F8();
    virtual void UnknownVirtual600();
    virtual void UnknownVirtual608();
    virtual void UnknownVirtual610();
    virtual void UnknownVirtual618();
    virtual void UnknownVirtual620();
    virtual void UnknownVirtual628();
    virtual void UnknownVirtual630();
    virtual void UnknownVirtual638();
    virtual void UnknownVirtual640();
    virtual void UnknownVirtual648();
    virtual void UnknownVirtual650();
    virtual void UnknownVirtual658();
    virtual void UnknownVirtual660();
    virtual void UnknownVirtual668();
    virtual void UnknownVirtual670();
    virtual void UnknownVirtual678();
    virtual void UnknownVirtual680();
    virtual void UnknownVirtual688();
    virtual void UnknownVirtual690();
    virtual void UnknownVirtual698();
    virtual float GetPowerSpeedMult() const;  // src: reasoned
    virtual void UnknownVirtual6A8();
    virtual void UnknownVirtual6B0();
    virtual void UnknownVirtual6B8();
    virtual void UnknownVirtual6C0();
    virtual float GetGravity() const;  // src: reasoned
    virtual void UnknownVirtual6D0();
    virtual void UnknownVirtual6D8();
    virtual void UnknownVirtual6E0();
    virtual void UnknownVirtual6E8();
    virtual void UnknownVirtual6F0();
    virtual void UnknownVirtual6F8();
    virtual void UnknownVirtual700();
    virtual void UnknownVirtual708();
    virtual void UnknownVirtual710();
    virtual void UnknownVirtual718();
    virtual void UnknownVirtual720();
    virtual void UnknownVirtual728();
    virtual void UnknownVirtual730();
    virtual void UnknownVirtual738();
    virtual void UnknownVirtual740();
    virtual bool ShouldUseDesiredTarget();  // src: reasoned

    NiAVObject* GetFireNode() const;
    void GetRotation(NiMatrix3& arRotation, NiAVObject* apFireNode);

    BSTArray<ImpactData> ImpactsA;                          // +110
    NiTransform kFollowOffset;                              // +130
    NiPointer<bhkNPCollisionObject> spCollisionObject;      // +170
    NiPointer<TESObjectREFR> spDroppedRefr;                 // +178
    NiPoint3 MovementDirection;                             // +180
    NiPoint3 Velocity;                                      // +18C
    NiPointer<NiLight> spLight;                             // +198
    NiPointer<ActorCause> spActorCause;                     // +1A0
    BSPointerHandle<TESObjectREFR> hShooter;                // +1A8
    BSPointerHandle<TESObjectREFR> hDesiredTarget;          // +1AC
    BSSoundHandle hSndHandle;                               // +1B0
    BSSoundHandle hSndCountdown;                            // +1B8
    BGSExplosion* pExplosion;                               // +1C0
    MagicItem* pSpell;                                      // +1C8
    MagicSystem::CastingSource eCastingSource;              // +1D0
    EffectSetting* pAVEffect;                               // +1D8
    NiPointer<QueuedFile> spProjectileDBFiles;              // +1E0
    void* hMuzzleFlashDBHandle;                             // +1E8 a model resource handle in the pdb
    NiPointer<NiNode> spMuzzleFlashArt;                     // +1F0
    BSMagicShaderParticles* pParticles;                     // +1F8
    BGSBodyPartDefs::LIMB_ENUM eTargetLimb;                 // +200
    NiPointer<NiAVObject> spTargetLimbObj;                  // +208
    NiAVObject* pClonePoolKey;                              // +210
    float fPower;                                           // +218
    float fSpeedMult;                                       // +21C
    float fRange;                                           // +220
    float fAge;                                             // +224
    float fDamage;                                          // +228
    float fAlpha;                                           // +22C
    float fExplosionTimer;                                  // +230
    float fBlinkTimer;                                      // +234
    BGSObjectInstanceT<TESObjectWEAP> WeaponSource;         // +238
    TESAmmo* pAmmoSource;                                   // +248
    BGSEquipIndex EquipIndex;                               // +250
    float fDistanceMoved;                                   // +254
    float fMovementDelta;                                   // +258
    float fScale;                                           // +25C
};

// src: PC_PDB_2019 0x140fd55f0
void Projectile::GetRotation(NiMatrix3& arRotation, NiAVObject* apFireNode)
{
    arRotation = DAT_143848810;

    if (hDesiredTarget.uiHandle != DAT_1438cce04.uiHandle && ShouldUseDesiredTarget())
    {
        NiPointer<TESObjectREFR> sptarget;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(BSPointerHandle<TESObjectREFR>(hDesiredTarget), sptarget);
        BGSProjectile* pProjectile = static_cast<BGSProjectile*>(static_cast<void*>(data.pObjectReference));
        float fSpeed = pProjectile->data.fSpeed;
        fSpeed = GetPowerSpeedMult() * fSpeed * fSpeedMult;
        NiPoint3 angle = CombatUtilities::GetAngleToProjectedTarget(data.Location, sptarget, fSpeed, GetGravity(), LOS_LOCATION_FEET);
        arRotation.FromEulerAnglesZXY(angle.z, angle.x, angle.y);
    }
    else
    {
        if (!apFireNode)
            apFireNode = GetFireNode();
        if (apFireNode)
            arRotation = apFireNode->m_kWorld.m_Rotate;
    }
}
}   // namespace f4m_140fd55f0
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
