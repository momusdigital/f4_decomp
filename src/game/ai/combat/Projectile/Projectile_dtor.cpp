#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "TESForm.h"
#include "NiRefObject.h"
#include "BSTEventSink.h"
#include "IAnimationGraphManagerHolder.h"
#include "IKeywordFormBase.h"
#include "ActorValueOwner.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include "NiPoint3.h"
#include "MemoryManager.h"
#include <new>
#include <intrin.h>
#include <xmmintrin.h>
#include "shared/BGSEquipIndex.h"
#include "ActorState.h"

// src: PC_PDB_2019 0x140003110: the engine's global release over its memory manager.
inline void operator delete(void* apPtr)
{
    MemoryManager::Instance().Deallocate(apPtr, false);
}

// src: PC_PDB_2019 0x140fc9df0 (function name and the locals)
// src: PDB 1.10.155 (class, struct, member, enumeration and layout of the stand-in types; untouched ranges are gaps named by their offset)

class Actor;
class ActorCause;
class BGSLocation;
class BGSObjectInstance;
class BGSOutfit;
class BGSScene;
class BSAnimationGraphManager;
class BSFixedString;
class BSMagicShaderParticles;
class BSSoundHandle;
class EffectSetting;
class ExtraDataList;
class MagicItem;
class NiAVObject;
class NiLight;
class NiNode;
class AIProcess;
class BSMagicShaderParticles;
class CombatThreatMap;
class ShadowSceneNode;
class TESDataHandler;
class VATS;
class PlayerCharacter;
class Projectile;
class QueuedFile;
class TESTopicInfo;
class BGSAnimationSequencer;
class TESPackage;
class DialogueResponse;
class BGSDialogueBranch;
class BGSExplosion;
class BGSSoundDescriptorForm;
class TESObjectLIGH;
class BGSImpactDataSet;
class BGSTextureSet;
class BGSCollisionLayer;
class BGSProjectile;
class TrapData;
class TrapEntry;
class TargetEntry;
class BGSEquipSlot;
// src: PDB 1.10.155 (class, nested Stack)
class BGSInventoryItem
{
public:
    class Stack;
};
class MagicCaster;
class MagicTarget;
class TESActorBase;
class BSFaceGenNiNode;
enum BIPED_OBJECT {};
enum RESET_3D_FLAGS {};
enum ITEM_REMOVE_REASON {};
namespace ActorValueEvents
{
    struct ActorValueChangedEvent;
}
class ShadowSceneNode;
class TBO_InstanceData;
class TESAmmo;
class TESBoundObject;
class TESCell;
class TESFaction;
class TESForm;
class TESObjectCELL;
class TESObjectWEAP;
class bhkNPCollisionObject;
class hknpShape;
struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
struct BGSInventoryListEvent_Event;
namespace BGSInventoryListEvent
{
    struct Event;
}
namespace MagicSystem
{
    enum CastingSource
    {
    };
}
namespace BGSBodyPartDefs
{
    enum LIMB_ENUM
    {
    };
}
struct LOADED_REF_DATA;
class BGSInventoryList;

// src: PDB 1.10.155 (enumeration)
enum FLY_STATE
{
    FLY_STATE_NONE = 0,
    FLY_STATE_TAKEOFF = 1,
    FLY_STATE_CRUISING = 2,
    FLY_STATE_HOVERING = 3,
    FLY_STATE_LANDING = 4,
    FLY_STATE_PERCHING = 5,
    FLY_STATE_ACTION = 6
};

// src: PDB 1.10.155 (member, the constructors, the destructor, the copy assignment, the conversion, the dereference,
// getPtr, the comparisons, Acquire and Release); the bodies as the game's own copies have them
template <class TObject>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(const NiPointer& arPtr) : m_pObject(arPtr.m_pObject) { m_pObject = Acquire(arPtr.m_pObject); }
    NiPointer(TObject* apObject) : m_pObject(apObject) { m_pObject = Acquire(apObject); }
    ~NiPointer() { Release(m_pObject); }

    NiPointer& operator=(TObject* apObject)
    {
        if (m_pObject != apObject)
        {
            TObject* pOldObject = m_pObject;
            m_pObject = Acquire(apObject);
            Release(pOldObject);
        }
        return *this;
    }

    NiPointer& operator=(const NiPointer& arPtr)
    {
        if (m_pObject != arPtr.m_pObject)
        {
            TObject* pOldObject = m_pObject;
            m_pObject = Acquire(arPtr.m_pObject);
            Release(pOldObject);
        }
        return *this;
    }

    operator TObject*() const { return m_pObject; }
    TObject* operator->() const { return m_pObject; }
    TObject* getPtr() const { return m_pObject; }
    bool operator==(TObject* apObject) const { return m_pObject == apObject; }
    bool operator!=(TObject* apObject) const { return m_pObject != apObject; }

protected:
    TObject* Acquire(TObject* apObject)
    {
        if (apObject)
            apObject->IncRefCount();
        return apObject;
    }

    void Release(TObject* apObject)
    {
        if (apObject)
            apObject->DecRefCount();
    }

    TObject* m_pObject;
};

// src: PDB 1.10.155 (member, IncRef and DecRef)
struct BSIntrusiveRefCounted
{
    unsigned int IncRef() { return _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    unsigned int DecRef() { return _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)); }

    unsigned int uiRefCount;
};

// src: PDB 1.10.155 (class, base; the size, 0x28)
class ExtraDataList : public BSIntrusiveRefCounted
{
public:
    uint8_t unknown004[0x24];
};

// src: PDB 1.10.155 (class, base at its offset, virtual destructor; the size, 0x10)
class TBO_InstanceData : public BSIntrusiveRefCounted
{
public:
    virtual ~TBO_InstanceData();
};

// src: PDB 1.10.155 (Acquire and Release with their parameters)
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static T* Acquire(T* apPtr)
    {
        if (apPtr) const_cast<BSIntrusiveRefCounted*>(apPtr)->IncRef();
        return apPtr;
    }

    static void Release(T* apPtr)
    {
        if (apPtr && const_cast<BSIntrusiveRefCounted*>(static_cast<const BSIntrusiveRefCounted*>(apPtr))->DecRef() == 0)
            delete apPtr;
    }
};

// src: PDB 1.10.155 (member, the constructors, the destructor, the assignment)
template <class T, template <class> class RefCountPolicy>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(const BSTSmartPointer& arspOther) : pPtr(arspOther.pPtr) { RefCountPolicy<T>::Acquire(arspOther.pPtr); }
    BSTSmartPointer(T* apPtr) : pPtr(apPtr) { RefCountPolicy<T>::Acquire(apPtr); }
    ~BSTSmartPointer() { RefCountPolicy<T>::Release(pPtr); }

    const BSTSmartPointer& operator=(T* apPtr)
    {
        T* pOldPtr = pPtr;
        if (apPtr != pOldPtr)
        {
            RefCountPolicy<T>::Acquire(apPtr);
            pPtr = apPtr;
            RefCountPolicy<T>::Release(pOldPtr);
        }
        return *this;
    }

    T* pPtr;
};

// src: PDB 1.10.155 (class template over the kit's allocator and base: operator[])
template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    ~BSTArray();

    T& operator[](unsigned int auiIndex) { return this->QBuffer()[auiIndex]; }
    unsigned int QSize() const { return size; }
};

// src: PDB 1.10.155 (class template, member, the destructor, the event sink and its source list)
template <class TEvent>
class BSTEventSource
{
public:
    BSSpinLock mLock;
    BSTArray<BSTEventSink<TEvent>*, BSTArrayHeapAllocator> pSinksA;
    BSTArray<BSTEventSink<TEvent>*, BSTArrayHeapAllocator> pPendingRegistersA;
    BSTArray<BSTEventSink<TEvent>*, BSTArrayHeapAllocator> pPendingUnregistersA;
    unsigned char cNotifying;
    unsigned char unknown051[0x7];
};

class HandleManager;

// src: PDB 1.10.155 (base over the shared NiRefObject, IncRefCount, DecRefCount and QHandleEntryIndex): the low ten
// bits of the count are the references, the bits from eleven up the object's handle entry; a private stand-in because
// the shared header declares no QHandleEntryIndex
class BSHandleRefObject : public NiRefObject
{
public:
    virtual ~BSHandleRefObject();

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount)); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3ff) == 0)
            DeleteThis();
    }
    unsigned int QHandleEntryIndex() const { return m_uiRefCount >> 11; }
};

// src: PDB 1.10.155 (the class template: its member, IsBitwiseNull, QIndex and QAge, the copy constructor)
template <int iIndexBits, int iAgeBits>
class BSUntypedPointerHandle
{
public:
    bool IsBitwiseNull() const { return iBits == 0; }
    unsigned int QIndex() const { return iBits & ((1 << iIndexBits) - 1); }
    unsigned int QAge() const { return iBits & (((1 << iAgeBits) - 1) << iIndexBits); }

    unsigned int iBits;
};

// src: PDB 1.10.155 (the class template, its nested class Entry: the members, IsValid, QAge and IsInUse)
template <class TUntyped>
class BSPointerHandleManager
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

// The handle table (src: PDB 1.10.155), read through its placeholder because the checker binds only placeholders.
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// src: PDB 1.10.155 (the class template, the copy constructor)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle(const BSPointerHandle& arOther) : Handle(arOther) {}
};

// src: PDB 1.10.155 (the interface: GetSmartPointer and its parameters); GetSmartPointer as the engine's header
// defines it, with the body of the game's own copy of this instance: the handle's entry gives the object, kept only
// while the entry is in use, of the handle's age, and still names that entry. The copy's own bytes are the game's:
// this text is proven at that copy before it is carried here.
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
    {
        if (!aHandle.IsBitwiseNull())
        {
            const unsigned int uiEntryIndex = aHandle.QIndex();
            const unsigned int uiEntryAge = aHandle.QAge();
            const BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rentry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiEntryIndex];
            spSmartPointerOut = static_cast<T*>(rentry.spPointer.getPtr());
            if (!rentry.IsValid(uiEntryAge) || spSmartPointerOut->QHandleEntryIndex() != uiEntryIndex)
                spSmartPointerOut = 0;
        }
        else
        {
            spSmartPointerOut = 0;
        }
        return spSmartPointerOut != 0;
    }
};

// src: PDB 1.10.155 (the base, the constructor from the handle)
template <class Manager>
class BSPointerHandleSmartPointer : public NiPointer<TESObjectREFR>
{
public:
    BSPointerHandleSmartPointer(const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& ahHandle)
    {
        Manager::GetSmartPointer(ahHandle, *this);
    }
};

// src: PDB 1.10.155 (class template, member, GetBit)
template <class T, class TOwner>
class NiTFlags
{
public:
    bool GetBit(unsigned int aMask) const { return (Flags & aMask) != 0; }

    unsigned int Flags;
};

// src: PDB 1.10.155 (class, base)
class NiAVObject : public NiRefObject
{
};

// src: PDB 1.10.155 (class, base)
class NiLight : public NiAVObject
{
};

// src: PDB 1.10.155 (class, base)
class NiNode : public NiAVObject
{
};

// src: PDB 1.10.155 (class, base; the size, 0x30)
class bhkNPCollisionObject : public NiRefObject
{
public:
    uint8_t unknown010[0x20];
};

// src: PDB 1.10.155 (class, members, the reference count at its offset, DecRefCount)
class IOTask
{
public:
    virtual ~IOTask();

    void DecRefCount()
    {
        if (_InterlockedDecrement(reinterpret_cast<long*>(&iRefCount)) == 0)
            delete this;
    }

    uint8_t unknown008[0x28];
    int iRefCount;
    uint8_t unknown034[0xc];
};

// src: PDB 1.10.155 (class, base; the size, 0x60)
class QueuedFile : public IOTask
{
public:
    uint8_t unknown040[0x20];
};

// src: PDB 1.10.155 (class, members, IncRefCount and DecRefCount; the size, 0x18)
class ActorCause
{
public:
    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&iRefCount)); }
    void DecRefCount();

    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hActor;
    NiPoint3 kOrigin;
    int iActorCauseID;
    int iRefCount;
};

// src: PDB 1.10.155 (enumeration: the values this function uses)
enum MEM_CONTEXT
{
    MC_HAVOK_SYSTEM = 0x32,
    MC_GAME_PROJECTILE = 0x6a
};

// etMemContextS (src: PDB 1.10.155), the thread's present memory context; a thread-local the shared map does not name
extern __declspec(thread) MEM_CONTEXT etMemContextS;

// src: PDB 1.10.155 (member, the constructor, the destructor, Enter, Leave and their parameters): the thread's memory
// context is set for the scope and the old one put back at its end
class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT memContext, bool overridable, const char* apFile, int aiLine)
    {
        Enter(memContext, overridable, apFile, aiLine);
    }
    ~AutoMemContext() { Leave(); }

    void Enter(MEM_CONTEXT memContext, bool, const char*, int)
    {
        iOldMemContext = etMemContextS;
        etMemContextS = memContext;
    }
    void Leave() { etMemContextS = iOldMemContext; }

private:
    MEM_CONTEXT iOldMemContext;
};

// src: PDB 1.10.155 (class, members, Remove and the destructor)
class BSMagicShaderParticles
{
public:
    void Remove();
    ~BSMagicShaderParticles();
};

// src: PDB 1.10.155 (class, SetPlantedExplosive)
class AIProcess
{
public:
    void SetPlantedExplosive(bool abPlanted);
};

// src: PDB 1.10.155 (class, base, the members at their offsets)
class NiPoint3A : public NiPoint3
{
public:
    NiPoint3A() {}
    NiPoint3A(const NiPoint3A& arRhs) { x = arRhs.x; y = arRhs.y; z = arRhs.z; }
    NiPoint3A(const NiPoint3& arRhs) { x = arRhs.x; y = arRhs.y; z = arRhs.z; }
    NiPoint3A(const __m128& aRhs) { *this = aRhs; }

    operator __m128() const { return *this; }
    NiPoint3A operator-(const NiPoint3A& pt) const { return NiPoint3A(_mm_sub_ps(*this, pt)); }
    float SqrLength() const
    {
        __m128 kSqr = _mm_mul_ps(*this, *this);
        kSqr = _mm_add_ps(kSqr, _mm_shuffle_ps(kSqr, kSqr, 0x99));
        kSqr = _mm_add_ps(kSqr, _mm_shuffle_ps(kSqr, kSqr, 0x55));
        return _mm_cvtss_f32(kSqr);
    }

    unsigned char pad_000c[0x4];
};

// src: PDB 1.10.155 (class, members)
struct __declspec(align(16)) OBJ_REFR
{
    NiPoint3A Angle;
    NiPoint3A Location;
    TESBoundObject* pObjectReference;
};

// src: PDB 1.10.155 (class, base, members, the size)
class TESObjectCELL : public TESForm
{
public:
    uint8_t unknown020[0x20];
    unsigned short sCellFlags;
    uint8_t unknown042[0xae];
};

// src: PDB 1.10.155 (class, base, virtual slots 74 to 142 in the PDB's order, overload groups in descending slot
// order, the bases up to 0xb8, the members; the size, 0x110)
class TESObjectREFR : public TESForm, public BSHandleRefObject, public BSTEventSink<BSActiveGraphIfInactiveEvent>,
    public BSTEventSink<BSAnimationGraphEvent>, public BSTEventSink<BGSInventoryListEvent::Event>,
    public IAnimationGraphManagerHolder, public IKeywordFormBase, public ActorValueOwner,
    public BSTEventSource<ActorValueEvents::ActorValueChangedEvent>
{
public:
    struct RemoveItemData;

    virtual float GetBaseActorValue(const ActorValueInfo&) const;

    virtual void Predestroy();
    virtual void PreModelLoaderQueueing();
    virtual bool GetEditorLocation(NiPoint3&, NiPoint3&, TESForm*&, TESForm*);
    virtual BGSLocation* GetEditorLocation() const;
    virtual bool IsTalking() const;
    virtual void ForceEditorLocation(BGSLocation*);
    virtual void Update3DPosition(bool);
    virtual void UpdateSoundCallBack(bool);
    virtual bool SetDialoguewithPlayer(bool, bool, TESTopicInfo*);
    virtual void AddDynamicIdleCRC(unsigned int);
    virtual void GetPreviousDynamicIdleCRCS(unsigned int*, unsigned int) const;
    virtual bool GetFullLODRef() const;
    virtual void SetFullLODRef(bool);
    virtual BGSAnimationSequencer* GetSequencer() const;
    virtual bool QCanUpdateSync() const;
    virtual bool GetAllowPromoteToPersistent() const;
    virtual bool DoesFloat() const;
    virtual TESPackage* CheckForCurrentAliasPackage();
    virtual BGSScene* GetCurrentScene() const;
    virtual void SetCurrentScene(BGSScene*);
    virtual bool UpdateInDialogue(DialogueResponse*, bool);
    virtual BGSDialogueBranch* GetExclusiveBranch() const;
    virtual void SetExclusiveBranch(BGSDialogueBranch*);
    virtual void StopCurrentDialogue(bool);
    virtual void FadeCurrentDialogue();
    virtual void PauseCurrentDialogue();
    virtual void ResumeCurrentDialogue();
    virtual void SetActorCause(ActorCause*);
    virtual ActorCause* GetActorCause() const;
    virtual float GetActorWidthOrRefDiameter() const;
    virtual float GetActorHeightOrRefBound() const;
    virtual NiPoint3 GetStartingAngle();
    virtual NiPoint3 GetStartingLocation();
    virtual void SetStartingPosition(const NiPoint3&);
    virtual void UpdateRefLight(float);
    virtual BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > RemoveItem(RemoveItemData&);
    virtual void AddWornOutfitImpl(BGSOutfit*, bool);
    virtual bool AddWornItem(TESBoundObject*, BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount>, int, bool, BGSEquipIndex);
    virtual void DoTrap(TrapData&);
    virtual void DoTrap(TrapEntry*, TargetEntry*);
    virtual void SetEquipStateLocked(TESBoundObject*, bool);
    virtual void SendContainerChangedEvent(const TESObjectREFR*, const TESObjectREFR*, const TESBoundObject*, int, unsigned int, unsigned short) const;
    virtual void UnequipArmorFromSlot(BIPED_OBJECT, bool);
    virtual void RemoveAllObjectsWorn();
    virtual void PostRemoveWornObject(const BGSObjectInstance&, const BGSEquipSlot*);
    virtual void Set3DUpdateFlag(RESET_3D_FLAGS);
    virtual void ClearAll3DUpdateFlags();
    virtual float AdjustItemWeight(TESBoundObject&, const BGSInventoryItem::Stack&, float, bool*);
    virtual void AddObjecttoContainer(TESBoundObject*, BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount>, int, TESObjectREFR*, ITEM_REMOVE_REASON);
    virtual NiPoint3 GetLookingAtLocation() const;
    virtual MagicCaster* GetMagicCaster(MagicSystem::CastingSource);
    virtual MagicTarget* GetMagicTarget();
    virtual bool IsChild() const;
    virtual TESActorBase* GetTemplateActorBase();
    virtual void SetTemplateActorBase(TESActorBase*);
    virtual BSFaceGenNiNode* GetFaceNodeSkinned();
    virtual BSFaceGenNiNode* GetFaceNode();
    virtual bool ClampToGround();
    virtual bool DetachHavok(NiAVObject*);
    virtual void InitHavok();
    virtual NiAVObject* Load3D(bool);
    virtual void Release3DRelatedData();
    virtual void Set3D(NiAVObject*, bool);

protected:
    virtual ~TESObjectREFR();

public:
    static void operator delete(void* ptr) { MemoryManager::Instance().Deallocate(ptr, true); }

    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetHandle();
    // TESObjectREFR::GetOwnerAsFaction (src: PDB 1.10.155): the shared map has no name at this address.
    TESFaction* TESObjectREFR_GetOwnerAsFaction() const;

    TESObjectCELL* pParentCell;
    OBJ_REFR data;
    LOADED_REF_DATA* pLoadedData;
    BGSInventoryList* pInventoryList;
    BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> spExtraList;
    unsigned short usRefScale;
    unsigned char eModelState;
    bool bPredestroyed;
    uint8_t unknown10c[0x4];
};

// src: PDB 1.10.155 (class, base, virtual destructor, member)
class MagicTarget
{
public:
    virtual ~MagicTarget();

    uint8_t unknown008[0x10];
};


// src: PDB 1.10.155 (class, bases, the nested enumeration BOOL_FLAGS, GetFlag and GetGhost, the flag member at its
// offset; the size, 0x490)
class Actor : public TESObjectREFR, public MagicTarget, public ActorState
{
public:
    enum BOOL_FLAGS
    {
        BOOL_SCENE_PACKAGE = 0,
        BOOL_IS_A_MOUNT = 1,
        BOOL_IS_MOUNT_POINT_CLEAR = 2,
        BOOL_IS_GETTING_ONOFF_MOUNT = 3,
        BOOL_IN_RANDOM_SCENE = 4,
        BOOL_NO_BLEEDOUT_RECOVERY = 5,
        BOOL_IN_BLEEDOUT_ANIMATION = 6,
        BOOL_CAN_DO_FAVOR = 7,
        BOOL_SHOULD_ANIMGRAPH_UPDATE = 8,
        BOOL_CAN_SPEAK_TO_ESSENTIAL_DOWN = 9,
        BOOL_BRIBED_BY_PLAYER = 10,
        BOOL_ANGRY_WITH_PLAYER = 11,
        BOOL_TRESPASSING = 12,
        BOOL_CAN_SPEAK = 13,
        BOOL_IN_KILL_MOVE = 14,
        BOOL_ATTACK_ON_SIGHT = 15,
        BOOL_IS_COMMANDED_ACTOR = 0x10,
        BOOL_FORCE_ONE_ANIMGRAPH_UPDATE = 0x11,
        BOOL_ESSENTIAL = 0x12,
        BOOL_PROTECTED = 0x13,
        BOOL_ATTACKING_DISABLED = 0x14,
        BOOL_CASTING_DISABLED = 0x15,
        BOOL_SCENE_HEADTRACK_ROTATION = 0x16,
        BOOL_FORCE_INC_MIN_BONE_UPDATE = 0x17,
        BOOL_CRIME_SEARCH = 0x18,
        BOOL_MOVING_INTO_LOADED_AREA = 0x19,
        BOOL_DO_NOT_SHOW_0N_STEALTH_METER = 0x1a,
        BOOL_MOVEMENT_BLOCKED = 0x1b,
        BOOL_ALLOW_INSTANT_FURNITURE_POP_IN_PLAYER_CELL = 0x1c,
        BOOL_FORCE_ANIMGRAPH_UPDATE = 0x1d,
        BOOL_CHECK_ADD_EFFECT_DUAL_CAST = 0x1e,
        BOOL_UNDERWATER = 0x1f
    };

    bool GetFlag(BOOL_FLAGS aeVal) const { return (uiFlags & (1 << aeVal)) != 0; }
    bool GetGhost() const;

    uint8_t unknown138[0x198];
    NiTFlags<unsigned int, Actor> m_uFlags;
    uint8_t unknown2d4[0x2c];
    AIProcess* pCurrentProcess;
    uint8_t unknown308[0x134];
    unsigned int uiFlags;
    unsigned int uiMoreFlags;
    uint8_t unknown444[0x490 - 0x444];
};

// src: PDB 1.10.155 (base; the size, 0xe10)
class PlayerCharacter : public Actor
{
public:
    uint8_t unknown490[0xe10 - 0x490];
};

// src: PDB 1.10.155 (class, base, member)
class TESBoundObject : public TESForm
{
public:
    uint8_t unknown020[0x48];
};

// src: PDB 1.10.155 (struct, members)
struct BGSProjectileData
{
    unsigned int iFlags;
    float fGravity;
    float fSpeed;
    float fRange;
    TESObjectLIGH* pLight;
    TESObjectLIGH* pMuzzleFlashLight;
    float fExplosionProximity;
    float fExplosionTimer;
    BGSExplosion* pExplosionType;
    BGSSoundDescriptorForm* pActiveSoundLoop;
    float fMuzzleFlashDuration;
    float fFadeOutTime;
    float fForce;
    uint8_t unknown044[0x4];
    BGSSoundDescriptorForm* pCountdownSound;
    BGSSoundDescriptorForm* pDeactivateSound;
    TESObjectWEAP* pDefaultWeaponSource;
    float fConeSpread;
    float fCollisionRadius;
    float fLifetime;
    float fRelaunchInterval;
    BGSTextureSet* pDecalData;
    BGSCollisionLayer* pCollisionLayer;
    BGSProjectile* pVATSProjectile;
    unsigned char ucTracerFrequency;
    uint8_t unknown089[0x7];
};

// src: PDB 1.10.155 (class, base, member at its offset; the size, 0x188)
class BGSProjectile : public TESBoundObject
{
public:
    uint8_t unknown068[0x58];
    BGSProjectileData Data;
    uint8_t unknown150[0x38];
};

// src: PDB 1.10.155 (class, members, the constructor)
class BGSObjectInstance
{
public:
    BGSObjectInstance(TESForm* apObject, TBO_InstanceData* apInstanceData);

    TESForm* pObject;
    BSTSmartPointer<TBO_InstanceData, BSTSmartPointerIntrusiveRefCount> spInstanceData;
};

// src: PDB 1.10.155 (class template, base, the constructors)
template <class T>
class BGSObjectInstanceT : public BGSObjectInstance
{
public:
    BGSObjectInstanceT(const BGSObjectInstance& arObjectInstance);
    BGSObjectInstanceT(T* apObject, TBO_InstanceData* apInstanceData);
};

// src: PDB 1.10.155 (class, nested enumeration ENTRY_POINT with its enumerators, HandleEntryPoint)
class BGSEntryPoint
{
public:
    enum ENTRY_POINT
    {
        MOD_BREATH_TIMER = 0,
        CALCULATE_CRITICAL_HIT_CHANCE = 1,
        CALCULATE_CRITICAL_HIT_DAMAGE_MULT = 2,
        CALCULATE_MINE_EXPLODE_CHANCE = 3
    };

    static bool HandleEntryPoint(ENTRY_POINT aeEntryPoint, Actor* apPerkOwner, ...);
};

namespace BSRandom
{
    // src: PDB 1.10.155 (function UnsignedInt)
    unsigned int UnsignedInt(unsigned int auiMax);
}

// src: PDB 1.10.155 (class, members)
class BSSoundHandle
{
public:
    // BSSoundHandle::Stop (src: PDB 1.10.155): the shared map has no name at this address.
    bool Stop();

    unsigned int iSoundID;
    bool bAssumeSuccess;
    unsigned char eState;
    unsigned char unknown006[0x2];
};

// src: PDB 1.10.155 (class, members; the size, 0x40)
struct __declspec(align(16)) NiTransform
{
    uint8_t unknown000[0x40];
};

namespace BSModelDB
{
    struct DBTraits;
}

namespace BSResource
{
    // src: PDB 1.10.155 (class, base)
    struct EntryBase
    {
    };

    // src: PDB 1.10.155 (class template, base)
    template <class T, class TArgs>
    class Entry : public EntryBase
    {
    };

    // src: PDB 1.10.155 (struct template, nested CArgs)
    template <class TDBTraits, class TDB>
    struct EntryDBTraits
    {
        struct CArgs
        {
        };
    };

    // src: PDB 1.10.155 (class template, Push)
    template <class TEntry>
    class EntryQueue
    {
    public:
        void Push(TEntry* apEntry);

        uint8_t unknown000[0x18];
    };

    // src: PDB 1.10.155 (struct template, members, Push)
    template <class TEntry, unsigned int BucketCount>
    struct EntryBucketQueue
    {
        void PushAbsolute(TEntry* apEntry, unsigned int auiAbsoluteStep)
        {
            unsigned int uiIndex = auiAbsoluteStep & (BucketCount - 1);
            Buckets[uiIndex].Push(apEntry);
        }

        void Push(TEntry* apEntry, unsigned int auiStepDelay)
        {
            PushAbsolute(apEntry, uiStep + auiStepDelay);
        }

        EntryQueue<TEntry> Buckets[BucketCount];
        volatile unsigned int uiStep;
    };

    // src: PDB 1.10.155 (class, ReleaseEntryAction)
    class EntryDBBaseUtil
    {
    public:
        static bool ReleaseEntryAction(EntryBase* apEntry);
    };

    // src: PDB 1.10.155 (class template, member at its offset, Release)
    template <class TTraits>
    class EntryDBBase
    {
    public:
        void Release(Entry<NiPointer<NiNode>, typename TTraits::CArgs>* apEntry)
        {
            if (EntryDBBaseUtil::ReleaseEntryAction(apEntry))
                ReleaseQueue.Push(apEntry, 511);
        }

        uint8_t unknown000[0x88600];
        EntryBucketQueue<Entry<NiPointer<NiNode>, typename TTraits::CArgs>, 512> ReleaseQueue;
    };

    // src: PDB 1.10.155 (class, base at its offset)
    class IEntryDB
    {
    public:
        virtual ~IEntryDB();

        uint8_t unknown008[0xf8];
    };

    // src: PDB 1.10.155 (class template, bases)
    template <class TDBTraits>
    class EntryDB : public IEntryDB, public EntryDBBase<EntryDBTraits<TDBTraits, EntryDB<TDBTraits> > >
    {
    };

    // src: PDB 1.10.155 (class template, member, the destructor)
    template <class TEntry, class TDB>
    class RHandleType
    {
    public:
        static void Release(TEntry* apEntry)
        {
            if (apEntry)
                BSTSingletonSDMBase_pinstanceS_BSModelDB->Release(apEntry);
        }

        ~RHandleType() { Release(pEntry); }

        TEntry* pEntry;
    };
}

// The model database singleton's instance pointer, read at its use through its placeholder because the checker binds
// only placeholders (src: PDB 1.10.155).
extern BSResource::EntryDB<BSModelDB::DBTraits>* BSTSingletonSDMBase_pinstanceS_BSModelDB;

// src: PDB 1.10.155 (class, members, SetFirstProjectile and SetLastProjectile, the projectiles at their offsets)
class VATS
{
public:
    void SetFirstProjectile(const NiPointer<Projectile>& aspProjectile);
    void SetLastProjectile(const NiPointer<Projectile>& aspProjectile);

    uint8_t unknown000[0x58];
    NiPointer<Projectile> spFirstProjectile;
    NiPointer<Projectile> spLastProjectile;
};

// src: PDB 1.10.155 (class, the member at its offset; the size, 0x1018)
class TESDataHandler
{
public:
    uint8_t unknown000[0x100d];
    bool bClearingData;
    uint8_t unknown100e[0xa];
};

// src: PDB 1.10.155 (class, RemoveThreat)
class CombatThreatMap
{
public:
    void RemoveThreat(TESForm* apForm);
};

// src: PDB 1.10.155 (struct, the shadow scene nodes)
struct BSShaderManager_State
{
    ShadowSceneNode* pShadowSceneNode[5];
};

// src: PDB 1.10.155 (class, RemoveLight)
class ShadowSceneNode
{
public:
    void RemoveLight(NiLight* apLight);
};

// The singletons' instance pointers and the shader manager state, read at their uses through their placeholders
// because the checker binds only placeholders (src: PDB 1.10.155).
extern VATS* BSTSingletonSDMBase_pinstanceS_VATS;
extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_TESDataHandler;
extern CombatThreatMap* BSTSingletonSDMBase_pinstanceS_CombatThreatMap;
extern BSShaderManager_State BSShaderManager_St;

// src: PDB 1.10.155 (class, member at its offset)
class ProcessLists
{
public:
    uint8_t unknown000[0x40];
    BSTArray<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >, BSTArrayHeapAllocator> HighActorHandleArray;
};

// The singleton's instance pointer, read at its use through its placeholder because the checker binds only placeholders:
// the zero-initialised function-local static pinstanceS of the singleton base's QInstancePtr (src: PDB 1.10.155), which
// the game reads where the code asks for the process lists.
extern ProcessLists* BSTSingletonSDMBase_pinstanceS_ProcessLists;

// a .data global with no name in the shared map: the player (pPlayer, src: PDB 1.10.155)
extern NiPointer<PlayerCharacter> pPlayer_2;

// a .data global with no name in the shared map: the player reference (pPlayerRefr, src: PDB 1.10.155)
extern TESObjectREFR* TESObjectREFR_pPlayerRefr;

// src: PDB 1.10.155 (class, base, members at their offsets, the static flags; the size, 0x270)
class Projectile : public TESObjectREFR
{
public:
    class ImpactData;

    static const unsigned __int64 ACTIVE_IN_INVENTORY = 0x400;
    static const unsigned __int64 NO_PLAYER_PROXIMITY = 0x4000;

    virtual ~Projectile();
    void Set3D(NiAVObject* apObject3D, bool abBackgroundLoading);
    void RemoveImpacts();
    bool CheckExplosionProximity();
    bool GetMineReactsToTarget(Actor* apTarget, Actor* apShooterActor, TESFaction* apOwnerFaction);

    BSTArray<ImpactData, BSTArrayHeapAllocator> ImpactsA;
    NiTransform kFollowOffset;
    NiPointer<bhkNPCollisionObject> spCollisionObject;
    NiPointer<TESObjectREFR> spDroppedRefr;
    NiPoint3 MovementDirection;
    NiPoint3 Velocity;
    NiPointer<NiLight> spLight;
    NiPointer<ActorCause> spActorCause;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hShooter;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hDesiredTarget;
    BSSoundHandle hSndHandle;
    BSSoundHandle hSndCountdown;
    BGSExplosion* pExplosion;
    MagicItem* pSpell;
    MagicSystem::CastingSource eCastingSource;
    uint8_t unknown1d4[0x4];
    EffectSetting* pAVEffect;
    NiPointer<QueuedFile> spProjectileDBFiles;
    BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>, BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits> >::CArgs>, BSResource::EntryDB<BSModelDB::DBTraits> > hMuzzleFlashDBHandle;
    NiPointer<NiNode> spMuzzleFlashArt;
    BSMagicShaderParticles* pParticles;
    BGSBodyPartDefs::LIMB_ENUM eTargetLimb;
    uint8_t unknown204[0x4];
    NiPointer<NiAVObject> spTargetLimbObj;
    NiAVObject* pClonePoolKey;
    float fPower;
    float fSpeedMult;
    float fRange;
    float fAge;
    float fDamage;
    float fAlpha;
    float fExplosionTimer;
    float fBlinkTimer;
    BGSObjectInstanceT<TESObjectWEAP> WeaponSource;
    TESAmmo* pAmmoSource;
    BGSEquipIndex EquipIndex;
    float fDistanceMoved;
    float fMovementDelta;
    float fScale;
    unsigned __int64 uiFlags;
    bool bArtRequested;
    bool bAnimationsLoaded;
    uint8_t unknown26a[0x6];
};

// src: PDB 1.10.155 (nested class)
class Projectile::ImpactData
{
};

Projectile::~Projectile()
{
    AutoMemContext memContext(MC_HAVOK_SYSTEM, false, __FILE__, __LINE__);
    spCollisionObject = 0;
    etMemContextS = MC_GAME_PROJECTILE;
    if (pParticles)
    {
        pParticles->Remove();
        delete pParticles;
        pParticles = 0;
    }
    Projectile::Set3D(0, false);
    hSndCountdown.Stop();
    hSndHandle.Stop();
    if (BSTSingletonSDMBase_pinstanceS_VATS)
    {
        if (BSTSingletonSDMBase_pinstanceS_VATS->spFirstProjectile.getPtr() == this)
            BSTSingletonSDMBase_pinstanceS_VATS->SetFirstProjectile(NiPointer<Projectile>());
        if (BSTSingletonSDMBase_pinstanceS_VATS->spLastProjectile.getPtr() == this)
            BSTSingletonSDMBase_pinstanceS_VATS->SetLastProjectile(NiPointer<Projectile>());
    }
    BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > sptarget = BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >(hDesiredTarget);
    bool bActiveInInventory = (uiFlags & ACTIVE_IN_INVENTORY) != 0; // Q14: whether the projectile is active in inventory, kept for the bytes (the PDB lists no such local); 1034 B with it (the game's size), 1033 B without
    if (bActiveInInventory && sptarget)
    {
        Actor* pActor = sptarget->cFormType == 0x41 ? static_cast<Actor*>(sptarget.getPtr()) : 0;
        if (pActor && pActor->pCurrentProcess)
            pActor->pCurrentProcess->SetPlantedExplosive(false);
    }
    if (spLight)
    {
        BSShaderManager_St.pShadowSceneNode[0]->RemoveLight(spLight.getPtr());
        spLight = 0;
    }
    RemoveImpacts();
    if (!BSTSingletonSDMBase_pinstanceS_TESDataHandler->bClearingData)
        BSTSingletonSDMBase_pinstanceS_CombatThreatMap->RemoveThreat(this);
    spActorCause = 0;
    TESObjectREFR::Predestroy();
}
