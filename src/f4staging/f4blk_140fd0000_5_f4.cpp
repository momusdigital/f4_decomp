// src/f4staging/f4blk_140fd0000_5_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSoundHandle.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>

// @f4 0x140fd5070
namespace f4m_140fd5070 {
class HandleManager;
class TESFileArray;
class TESObjectCELL;
class bhkNPCollisionObject;
class NiLight;
class NiNode;
class NiAVObject;
class QueuedFile;
class BGSExplosion;
class EffectSetting;
class BSMagicShaderParticles;
class TESAmmo;
class TBO_InstanceData;
class Projectile;
class TESObjectREFR;
class Actor;

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteObject();  // name is a guess (slot 1, called when the count reaches zero)

    unsigned int uiRefCount;    // +08 name is a guess
};

// The low 10 bits of the count are references, the rest are handle data.
class BSHandleRefObject : public NiRefObject
{
public:
    void IncRefCount() { _InterlockedIncrement((long*)&uiRefCount); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement((long*)&uiRefCount) & 0x3FF) == 0)
            DeleteObject();
    }
};

template <class T>
class NiPointer
{
public:
    T* m_pObject;

    NiPointer() : m_pObject(0) {}
    NiPointer(T* apObject) : m_pObject(apObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    ~NiPointer()
    {
        T* pObject = m_pObject;
        if (pObject)
            pObject->DecRefCount();
    }
    NiPointer& operator=(T* const& apObject)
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
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }
};

class __declspec(align(16)) NiPoint3A : public NiPoint3
{
};

class __declspec(align(16)) NiPoint4
{
public:
    float x;
    float y;
    float z;
    float w;
};

class NiMatrix3
{
public:
    NiPoint4 m_pEntry[3];
};

class NiTransform
{
public:
    NiMatrix3 m_Rotate;      // +00
    NiPoint3 m_Translate;    // +30
    float m_fScale;          // +3C
};

template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    enum
    {
        INDEX_MASK = (1u << INDEX_BITS) - 1,
        AGE_MASK = ((1u << AGE_BITS) - 1) << INDEX_BITS,
        IN_USE_BIT = 1u << (INDEX_BITS + AGE_BITS)
    };

    uint32_t uiHandle;   // name is a guess
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
public:
    template <class U>
    BSPointerHandle(const BSPointerHandle<U, Handle>& arHandle) : Handle(arHandle) {}
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
};

template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink();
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

class BSActiveGraphIfInactiveEvent;
class BSAnimationGraphEvent;
namespace BGSInventoryListEvent { class Event; }
namespace ActorValueEvents { class ActorValueChangedEvent; }

struct TESFileContainer { const TESFileArray* pSourceFiles; };  // member name inferred

class TESForm
{
public:
    virtual ~TESForm();
    // Placeholders for TESForm virtual slots this function does not use (keep the slot offsets).
    virtual void UnknownVirtual008(), UnknownVirtual010(), UnknownVirtual018(), UnknownVirtual020(), UnknownVirtual028(), UnknownVirtual030();
    virtual void UnknownVirtual038(), UnknownVirtual040(), UnknownVirtual048(), UnknownVirtual050(), UnknownVirtual058(), UnknownVirtual060();
    virtual void UnknownVirtual068(), UnknownVirtual070(), UnknownVirtual078(), UnknownVirtual080(), UnknownVirtual088(), UnknownVirtual090();
    virtual void UnknownVirtual098(), UnknownVirtual0A0(), UnknownVirtual0A8(), UnknownVirtual0B0(), UnknownVirtual0B8(), UnknownVirtual0C0();
    virtual void UnknownVirtual0C8(), UnknownVirtual0D0(), UnknownVirtual0D8(), UnknownVirtual0E0(), UnknownVirtual0E8(), UnknownVirtual0F0();
    virtual void UnknownVirtual0F8(), UnknownVirtual100(), UnknownVirtual108(), UnknownVirtual110(), UnknownVirtual118(), UnknownVirtual120();
    virtual void UnknownVirtual128(), UnknownVirtual130(), UnknownVirtual138(), UnknownVirtual140(), UnknownVirtual148(), UnknownVirtual150();
    virtual void UnknownVirtual158(), UnknownVirtual160(), UnknownVirtual168(), UnknownVirtual170(), UnknownVirtual178(), UnknownVirtual180();
    virtual void UnknownVirtual188(), UnknownVirtual190(), UnknownVirtual198(), UnknownVirtual1A0(), UnknownVirtual1A8(), UnknownVirtual1B0();
    virtual void UnknownVirtual1B8(), UnknownVirtual1C0(), UnknownVirtual1C8(), UnknownVirtual1D0(), UnknownVirtual1D8(), UnknownVirtual1E0();
    virtual void UnknownVirtual1E8(), UnknownVirtual1F0(), UnknownVirtual1F8(), UnknownVirtual200(), UnknownVirtual208(), UnknownVirtual210();
    virtual void UnknownVirtual218(), UnknownVirtual220(), UnknownVirtual228(), UnknownVirtual230(), UnknownVirtual238(), UnknownVirtual240();
    virtual void UnknownVirtual248();

    TESFileContainer SourceFiles;     // +08
    unsigned int iFormFlags;          // +10
    unsigned int iFormID;             // +14
    unsigned short sInGameFormFlags;  // +18
    unsigned char cFormType;          // +1A

    unsigned int GetFormID() const { return iFormID; }
};

class TESBoundObject : public TESForm {};

// Collision layer indices; the names are the game's own layer name strings, in their order.
enum COL_LAYER
{
    L_TRIGGER = 12,
    L_PROJECTILEZONE = 23,
    L_GASTRAP = 24
};

class TESDescription
{
public:
    virtual ~TESDescription();

    unsigned int uiFileOffset;        // +08
    unsigned int uiChunkOffset;       // +0C
    uint64_t DescriptionText;         // +10 BGSLocalizedStringDL, not used here
};

// Layout from the constructor and Load (0x1404a6c00, 0x1404a6d00).
class BGSCollisionLayer : public TESForm, public TESDescription
{
public:
    COL_LAYER eCollisionIdx;          // +38 read by BGSProjectile::GetCollisionLayer
    unsigned int uiUnknown3C;         // meaning unknown
    unsigned int uiFlags;             // +40 name is a guess
};

// Only the member this function reads. +138 is the layer that BGSProjectile::GetCollisionLayer reads.
class BGSProjectile : public TESBoundObject
{
public:
    uint64_t uiUnknown020;            // meaning unknown
    uint64_t uiUnknown028;            // meaning unknown
    uint64_t uiUnknown030;            // meaning unknown
    uint64_t uiUnknown038;            // meaning unknown
    uint64_t uiUnknown040;            // meaning unknown
    uint64_t uiUnknown048;            // meaning unknown
    uint64_t uiUnknown050;            // meaning unknown
    uint64_t uiUnknown058;            // meaning unknown
    uint64_t uiUnknown060;            // meaning unknown
    uint64_t uiUnknown068;            // meaning unknown
    uint64_t uiUnknown070;            // meaning unknown
    uint64_t uiUnknown078;            // meaning unknown
    uint64_t uiUnknown080;            // meaning unknown
    uint64_t uiUnknown088;            // meaning unknown
    uint64_t uiUnknown090;            // meaning unknown
    uint64_t uiUnknown098;            // meaning unknown
    uint64_t uiUnknown0A0;            // meaning unknown
    uint64_t uiUnknown0A8;            // meaning unknown
    uint64_t uiUnknown0B0;            // meaning unknown
    uint64_t uiUnknown0B8;            // meaning unknown
    uint64_t uiUnknown0C0;            // meaning unknown
    uint64_t uiUnknown0C8;            // meaning unknown
    uint64_t uiUnknown0D0;            // meaning unknown
    uint64_t uiUnknown0D8;            // meaning unknown
    uint64_t uiUnknown0E0;            // meaning unknown
    uint64_t uiUnknown0E8;            // meaning unknown
    uint64_t uiUnknown0F0;            // meaning unknown
    uint64_t uiUnknown0F8;            // meaning unknown
    uint64_t uiUnknown100;            // meaning unknown
    uint64_t uiUnknown108;            // meaning unknown
    uint64_t uiUnknown110;            // meaning unknown
    uint64_t uiUnknown118;            // meaning unknown
    uint64_t uiUnknown120;            // meaning unknown
    uint64_t uiUnknown128;            // meaning unknown
    uint64_t uiUnknown130;            // meaning unknown
    BGSCollisionLayer* pCollisionLayer;  // +138 name is a guess
};

class TESObjectWEAP : public TESForm {};
class MagicItem : public TESForm {};

struct OBJ_REFR
{
    NiPoint3A Angle;                  // +00 guess
    NiPoint3A Location;               // +10 guess
    TESBoundObject* pObjectReference; // +20 name is a guess (the base object)
};

class ActorCause
{
public:
    BSPointerHandle<Actor> hActor;
    NiPoint3 kOrigin;
    int iActorCauseID;
    int iRefCount;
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
    // Placeholders for TESObjectREFR virtual slots this function does not use (keep the slot offsets).
    virtual void UnknownVirtual250(), UnknownVirtual258(), UnknownVirtual260(), UnknownVirtual268(), UnknownVirtual270(), UnknownVirtual278();
    virtual void UnknownVirtual280(), UnknownVirtual288(), UnknownVirtual290(), UnknownVirtual298(), UnknownVirtual2A0(), UnknownVirtual2A8();
    virtual void UnknownVirtual2B0(), UnknownVirtual2B8(), UnknownVirtual2C0(), UnknownVirtual2C8(), UnknownVirtual2D0(), UnknownVirtual2D8();
    virtual void UnknownVirtual2E0(), UnknownVirtual2E8(), UnknownVirtual2F0(), UnknownVirtual2F8(), UnknownVirtual300(), UnknownVirtual308();
    virtual void UnknownVirtual310(), UnknownVirtual318(), UnknownVirtual320(), UnknownVirtual328();
    virtual ActorCause* GetActorCause() const;  // name is a guess (returns spActorCause in Projectile)
    virtual void UnknownVirtual338(), UnknownVirtual340(), UnknownVirtual348(), UnknownVirtual350(), UnknownVirtual358(), UnknownVirtual360();
    virtual void UnknownVirtual368(), UnknownVirtual370(), UnknownVirtual378(), UnknownVirtual380(), UnknownVirtual388(), UnknownVirtual390();
    virtual void UnknownVirtual398(), UnknownVirtual3A0(), UnknownVirtual3A8(), UnknownVirtual3B0(), UnknownVirtual3B8(), UnknownVirtual3C0();
    virtual void UnknownVirtual3C8(), UnknownVirtual3D0(), UnknownVirtual3D8(), UnknownVirtual3E0(), UnknownVirtual3E8(), UnknownVirtual3F0();
    virtual void UnknownVirtual3F8(), UnknownVirtual400(), UnknownVirtual408(), UnknownVirtual410(), UnknownVirtual418(), UnknownVirtual420();
    virtual void UnknownVirtual428(), UnknownVirtual430(), UnknownVirtual438(), UnknownVirtual440(), UnknownVirtual448(), UnknownVirtual450();
    virtual void UnknownVirtual458(), UnknownVirtual460(), UnknownVirtual468(), UnknownVirtual470(), UnknownVirtual478(), UnknownVirtual480();
    virtual void UnknownVirtual488(), UnknownVirtual490(), UnknownVirtual498(), UnknownVirtual4A0(), UnknownVirtual4A8(), UnknownVirtual4B0();
    virtual void UnknownVirtual4B8(), UnknownVirtual4C0(), UnknownVirtual4C8(), UnknownVirtual4D0(), UnknownVirtual4D8(), UnknownVirtual4E0();
    virtual void UnknownVirtual4E8(), UnknownVirtual4F0(), UnknownVirtual4F8(), UnknownVirtual500(), UnknownVirtual508(), UnknownVirtual510();
    virtual void UnknownVirtual518(), UnknownVirtual520(), UnknownVirtual528(), UnknownVirtual530(), UnknownVirtual538(), UnknownVirtual540();
    virtual void UnknownVirtual548(), UnknownVirtual550(), UnknownVirtual558(), UnknownVirtual560(), UnknownVirtual568(), UnknownVirtual570();
    virtual void UnknownVirtual578(), UnknownVirtual580(), UnknownVirtual588(), UnknownVirtual590(), UnknownVirtual598(), UnknownVirtual5A0();
    virtual void UnknownVirtual5A8();
    virtual Projectile* IsProjectile();  // name is a guess (null here, this in Projectile)
    virtual void UnknownVirtual5B8(), UnknownVirtual5C0(), UnknownVirtual5C8(), UnknownVirtual5D0(), UnknownVirtual5D8(), UnknownVirtual5E0();
    virtual void UnknownVirtual5E8(), UnknownVirtual5F0(), UnknownVirtual5F8(), UnknownVirtual600(), UnknownVirtual608(), UnknownVirtual610();
    virtual void UnknownVirtual618(), UnknownVirtual620(), UnknownVirtual628();

    TESObjectCELL* pParentCell;       // +B8
    OBJ_REFR data;                    // +C0
    uint64_t pLoadedData;             // +F0 LOADED_REF_DATA*, not used here
    uint64_t pInventoryList;          // +F8 BGSInventoryList*, not used here
    uint64_t spExtraList;             // +100 BSTSmartPointer<ExtraDataList>, not used here
    unsigned short usRefScale;        // +108
    unsigned char eModelState;        // +10A
    bool bPredestroyed;               // +10B
};

// One slot of the global reference handle table (names are guesses).
struct HandleEntry
{
    uint32_t uiBits;             // +0x00 age bits and the in-use bit, as in a handle
    BSHandleRefObject* pObject;  // +0x08
};

extern HandleEntry DAT_1438cd030[];  // the handle table of HandleManager

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // Inline in the engine header; the game keeps an out-of-line copy of it per type.
    static bool GetSmartPointer(const BSPointerHandle<T>& ahHandle, NiPointer<T>& aspObject)
    {
        typedef BSUntypedPointerHandle<21, 5> Handle;
        uint32_t uiHandle = ahHandle.uiHandle;
        if (uiHandle)
        {
            uint32_t uiIndex = uiHandle & Handle::INDEX_MASK;
            uint32_t uiAge = uiHandle & Handle::AGE_MASK;
            HandleEntry& rEntry = DAT_1438cd030[uiIndex];
            aspObject = static_cast<T*>(rEntry.pObject);
            // The handle index is kept in the upper bits of the object's reference count.
            if (!(rEntry.uiBits & Handle::IN_USE_BIT) || (rEntry.uiBits & Handle::AGE_MASK) != uiAge
                || (static_cast<uint32_t>(aspObject->uiRefCount) >> 11) != uiIndex)
                aspObject = 0;
        }
        else
        {
            aspObject = 0;
        }
        return aspObject != 0;
    }
};

extern const BSPointerHandle<TESObjectREFR> DAT_1438cce04;   // the invalid reference handle

class BSFixedString
{
public:
    static const BSFixedString& QEmptyString();

    const char* pData;  // name is a guess
};

namespace TESObjectREFR_Events
{
void SendHit(const NiPointer<TESObjectREFR>& arspTarget, const NiPointer<TESObjectREFR>& arspCause,
             unsigned int auiSourceFormID, unsigned int auiProjectileFormID, const BSFixedString& arMaterialName);
}

class TESTrapListener
{
public:
    static bool CheckTargetValid(TESObjectREFR* apTarget, TESObjectREFR* apTrap);
};

namespace MagicSystem { enum CastingSource { CS_LEFT_HAND = 0 }; }      // enumerator name is a guess
namespace BGSBodyPartDefs { enum LIMB_ENUM { LIMB_NONE = -1 }; }        // enumerator name is a guess

class BGSObjectInstance
{
public:
    TESForm* pObject;                 // +00
    uint64_t spInstanceData;          // +08 BSTSmartPointer<TBO_InstanceData>, not used here
};

template <class T>
class BGSObjectInstanceT : public BGSObjectInstance
{
};

class Projectile : public TESObjectREFR
{
public:
    struct ImpactData;

    // Placeholders for Projectile virtual slots this function does not use (keep the slot offsets).
    virtual void UnknownVirtual630(), UnknownVirtual638(), UnknownVirtual640(), UnknownVirtual648(), UnknownVirtual650(), UnknownVirtual658();
    virtual void UnknownVirtual660(), UnknownVirtual668(), UnknownVirtual670(), UnknownVirtual678(), UnknownVirtual680(), UnknownVirtual688();
    virtual void UnknownVirtual690(), UnknownVirtual698(), UnknownVirtual6A0(), UnknownVirtual6A8(), UnknownVirtual6B0(), UnknownVirtual6B8();
    virtual void UnknownVirtual6C0(), UnknownVirtual6C8(), UnknownVirtual6D0(), UnknownVirtual6D8(), UnknownVirtual6E0(), UnknownVirtual6E8();
    virtual void UnknownVirtual6F0(), UnknownVirtual6F8(), UnknownVirtual700(), UnknownVirtual708(), UnknownVirtual710(), UnknownVirtual718();
    virtual void UnknownVirtual720(), UnknownVirtual728();
    virtual void OnEnterTrigger();  // name from the GrenadeProjectile override

    BGSProjectile* GetProjectileBase() const { return static_cast<BGSProjectile*>(data.pObjectReference); }

protected:
    bool CheckTriggerBox(TESObjectREFR* apTarget, COL_LAYER aeCollisionLayer);

public:
    BSTArray<ImpactData> ImpactsA;                     // +110
    NiTransform kFollowOffset;                         // +130
    NiPointer<bhkNPCollisionObject> spCollisionObject; // +170
    NiPointer<TESObjectREFR> spDroppedRefr;            // +178
    NiPoint3 MovementDirection;                        // +180
    NiPoint3 Velocity;                                 // +18C
    NiPointer<NiLight> spLight;                        // +198
    NiPointer<ActorCause> spActorCause;                // +1A0
    BSPointerHandle<TESObjectREFR> hShooter;           // +1A8
    BSPointerHandle<TESObjectREFR> hDesiredTarget;     // +1AC
    BSSoundHandle hSndHandle;                          // +1B0
    BSSoundHandle hSndCountdown;                       // +1B8
    BGSExplosion* pExplosion;                          // +1C0
    MagicItem* pSpell;                                 // +1C8
    MagicSystem::CastingSource eCastingSource;         // +1D0
    EffectSetting* pAVEffect;                          // +1D8
    NiPointer<QueuedFile> spProjectileDBFiles;         // +1E0
    uint64_t hMuzzleFlashDBHandle;                     // +1E8 BSResource::RHandleType<...>, not used here
    NiPointer<NiNode> spMuzzleFlashArt;                // +1F0
    BSMagicShaderParticles* pParticles;                // +1F8
    BGSBodyPartDefs::LIMB_ENUM eTargetLimb;            // +200
    NiPointer<NiAVObject> spTargetLimbObj;             // +208
    NiAVObject* pClonePoolKey;                         // +210
    float fPower;                                      // +218
    float fSpeedMult;                                  // +21C
    float fRange;                                      // +220
    float fAge;                                        // +224
    float fDamage;                                     // +228
    float fAlpha;                                      // +22C
    float fExplosionTimer;                             // +230
    float fBlinkTimer;                                 // +234
    BGSObjectInstanceT<TESObjectWEAP> WeaponSource;    // +238
};

// src: PC_PDB_2019 0x140fd5070
bool Projectile::CheckTriggerBox(TESObjectREFR* apTarget, COL_LAYER aeCollisionLayer)
{
    bool bHit = false;
    if (apTarget)
    {
        // A projectile whose collision layer has flag bit 0 set always counts; other references only on
        // the trigger, projectile zone and gas trap layers.
        bool bCheck = false;
        Projectile* pProjectile = apTarget->IsProjectile();
        if (pProjectile && pProjectile->GetProjectileBase()->pCollisionLayer
            && (pProjectile->GetProjectileBase()->pCollisionLayer->uiFlags & 1))
        {
            pProjectile->OnEnterTrigger();
            bCheck = true;
        }
        else if (aeCollisionLayer == L_TRIGGER || aeCollisionLayer == L_PROJECTILEZONE || aeCollisionLayer == L_GASTRAP)
        {
            bCheck = true;
        }

        if (bCheck)
        {
            unsigned int uiSourceFormID = 0;
            if (TESTrapListener::CheckTargetValid(apTarget, this))
            {
                TESForm* pSource = WeaponSource.pObject ? WeaponSource.pObject : pSpell;
                if (pSource)
                    uiSourceFormID = pSource->GetFormID();

                ActorCause* pCause = GetActorCause();
                BSPointerHandle<TESObjectREFR> hrefrCause = pCause ? pCause->hActor : DAT_1438cce04;
                NiPointer<TESObjectREFR> spref;
                BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hrefrCause, spref);
                TESObjectREFR_Events::SendHit(apTarget, spref, uiSourceFormID, GetProjectileBase()->GetFormID(),
                                              BSFixedString::QEmptyString());
                bHit = true;
            }
        }
    }
    return bHit;
}
}   // namespace f4m_140fd5070
