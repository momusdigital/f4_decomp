// Functions of game/ai/combat/Hazard in the original source (src: PDB 1.10.155).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSExtraData.h"
#include "BSTArray.h"
#include "NiPoint3.h"
#include <xmmintrin.h>
#include <math.h>
#include "TESForm.h"
#include "NiRefObject.h"
#include <intrin.h>
#include "BSTEventSink.h"
#include "BSSpinLock.h"
#include "IAnimationGraphManagerHolder.h"
#include "IKeywordFormBase.h"
#include "ActorValueOwner.h"
#include "BSPointerHandle.h"
#include "Setting.h"
#include "MemoryManager.h"
#include "BSTEventSource.h"
#include "shared/BGSEquipIndex.h"
#include "shared/BGSObjectInstance.h"
#include "BSFixedString.h"
#include "shared/HandleManager.h"
#include "types/ActorCause.h"
#include "types/BGSAnimationSequencer.h"
#include "types/BGSDialogueBranch.h"
#include "types/BGSLocation.h"
#include "types/BGSOutfit.h"
#include "types/BGSScene.h"
#include "types/BSFaceGenNiNode.h"
#include "types/BSAnimationGraphEvent.h"
#include "BSTSingletonSDM.h"
#include "types/DialogueResponse.h"

// @f4 0x140fbcf20  game/ai/ProcessLists.h:413
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS")
namespace ns_ProcessLists_ForHighProcessArray_FindTargetsHighProcessVisitor {
#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x140fbd510 (function name, parameter and local names)
// src: PC_PDB_2019 0x140003110: the engine's global release over its memory manager.
inline void operator delete(void* apPtr)
{
    MemoryManager::Instance().Deallocate(apPtr, false);
}

// src: PDB 1.10.155 (class, struct, member, method, parameter, enumeration and layout of the stand-in types;
// untouched ranges are gaps named by their offset)

class BGSEquipSlot;
class ExtraDataList;
class HandleManager;
class TESActorBase;
class TESObjectCELL;
class TESTopicInfo;
class TargetEntry;
class TrapData;
class TrapEntry;
struct BSActiveGraphIfInactiveEvent;
enum BIPED_OBJECT;
enum IO_TASK_PRIORITY;
enum ITEM_REMOVE_REASON;
enum RESET_3D_FLAGS;
namespace BGSInventoryListEvent
{
    struct Event;
}
namespace ActorValueEvents
{
    struct ActorValueChangedEvent;
}
namespace BGSInventoryItem
{
    class Stack;
}
template <class T0, template <class> class T1> class BSTSmartPointer;
template <class T0> struct BSTSmartPointerIntrusiveRefCount;
class MagicCaster;
class MagicTarget;
class NiAVObject;
class TESPackage;

// src: PDB 1.10.155 (enumerations MagicSystem::CastingSource and MagicSystem::CastingType)
namespace MagicSystem
{
    enum CastingSource
    {
        LEFT_HAND = 0,
        RIGHT_HAND = 1,
        OTHER = 2,
        INSTANT = 3,
        CASTING_SOURCE_COUNT = 4
    };

    enum CastingType
    {
        CONSTANT_EFFECT = 0,
        FIRE_AND_FORGET = 1,
        CONCENTRATION = 2,
        CASTING_COUNT = 3
    };
}

// src: PDB 1.10.155 (base NiPoint3, the conversion to __m128, the constructor from __m128, the subtraction operator;
// the size, 0x10): a private stand-in for the flag-only NiPoint3A header, which lacks the operator this row uses
class __declspec(align(16)) NiPoint3A : public NiPoint3
{
public:
    NiPoint3A() {}
    NiPoint3A(const __m128& aRhs) { _mm_store_ps(reinterpret_cast<float*>(this), aRhs); }

    operator __m128() const { return _mm_load_ps(reinterpret_cast<const float*>(this)); }

    NiPoint3A operator-(const NiPoint3A& pt) const { return NiPoint3A(_mm_sub_ps(*this, pt)); }
};

// src: PDB 1.10.155 (members Angle, Location and pObjectReference; the size, 0x30): a private stand-in for the
// flag-only OBJ_REFR header, which carries the kit's NiPoint3A
struct OBJ_REFR
{
    NiPoint3A Angle;
    NiPoint3A Location;
    class TESBoundObject* pObjectReference;
};

// src: PDB 1.10.155 (member, the default and copy constructors, the destructor, the assignment from a pointer,
// the dereference, getPtr, the comparison with a pointer and the conversion, Acquire and Release)
template <class TObject>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(const NiPointer& arPtr) : m_pObject(arPtr.m_pObject) { m_pObject = Acquire(arPtr.m_pObject); }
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

    operator TObject*() const { return m_pObject; }
    TObject* operator->() const { return m_pObject; }
    TObject* getPtr() const { return m_pObject; }
    bool operator!=(TObject* pObject) const { return m_pObject != pObject; }
    bool operator==(TObject* pObject) const { return m_pObject == pObject; }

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

// src: PDB 1.10.155 (base NiRefObject, IncRefCount, DecRefCount and QHandleEntryIndex with their bodies as the
// game's copies have them): a private stand-in for the flag-only BSHandleRefObject header, which lacks
// QHandleEntryIndex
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

// BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries (src: PDB 1.10.155), the handle table: one
// instance of a class-template static the shared map does not name, read through its placeholder
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// src: PDB 1.10.155 (class template; static member GetSmartPointer with its parameters, the const-reference
// overload, with the body of the game's own copy of this instance); src: PC_PDB_2019 0x140023870
template <class T, class TManager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
    {
        if (aHandle.iBits != 0)
        {
            const unsigned int uiEntryIndex = aHandle.iBits & ((1 << 21) - 1);
            const unsigned int uiEntryAge = aHandle.iBits & (((1 << 5) - 1) << 21);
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

class Actor;

// src: PDB 1.10.155 (base NiPointer<Actor>)
template <class TManager>
class BSPointerHandleSmartPointer : public NiPointer<Actor>
{
public:
    BSPointerHandleSmartPointer() {}
};

// src: PDB 1.10.155 (class template BSTArray over the kit's allocator and base: operator[]; the size, 0x18): a
// private stand-in for the flag-only BSTArray instance header, which declares no members
template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    T& operator[](unsigned int aiIndex) { return this->QBuffer()[aiIndex]; }
    const T& operator[](unsigned int aiIndex) const { return static_cast<const T*>(this->QBuffer())[aiIndex]; }
};


// src: PDB 1.10.155 (class and members at their offsets, the size, 0x18)
class MagicTarget
{
public:
    struct AddTargetData;
    struct SpellDispelData;

    virtual ~MagicTarget();
    virtual bool AddTarget(MagicTarget::AddTargetData& arData);
    virtual class TESObjectREFR* GetTargetStatsObject();
    virtual bool MagicTargetIsActor();
    virtual void IsInvulnerable();
    virtual void InvalidateCommandedActorEffect(class ActiveEffect* apEffect);
    virtual void CanAddActiveEffect();
    virtual void GetActiveEffectList();
    virtual float CheckResistance(const class MagicItem*, const class EffectItem*, const class TESBoundObject*) const;
    virtual void EffectActiveStatusChanged(class ActiveEffect* apEffect);
    virtual void EffectRemoved(class ActiveEffect* apEffect);
    virtual bool CheckAbsorb(class Actor*, const class MagicItem*, const class EffectItem*);
    virtual void unknown060();

    bool IsSpellTarget(class MagicItem* apSpell);

    SpellDispelData* pPostUpdateDispelList;
    unsigned char ucFlags;
    unsigned char unknown011[0x7];
};

// src: PDB 1.10.155 (bases, the destructor, virtual slots 74 to 140 (overload groups in descending slot order), methods Get3D and SetLocationOnReference with their parameters, the members used at their offsets, the size, 0x110, gaps named by their offset): a private stand-in for the flag-only TESObjectREFR header, which carries no virtual list
class TESObjectREFR : public TESForm, public BSHandleRefObject, public BSTEventSink<BSActiveGraphIfInactiveEvent>, public BSTEventSink<BSAnimationGraphEvent>, public BSTEventSink<BGSInventoryListEvent::Event>, public IAnimationGraphManagerHolder, public IKeywordFormBase, public ActorValueOwner, public BSTEventSource<ActorValueEvents::ActorValueChangedEvent>
{
public:
    struct RemoveItemData;


    virtual ~TESObjectREFR();
    virtual void Predestroy();
    virtual void PreModelLoaderQueueing();
    virtual bool GetEditorLocation(NiPoint3& arOriginalLocation, NiPoint3& arOriginalAngle, TESForm*& arpLocationForm, TESForm* apLocationForm);
    virtual BGSLocation* GetEditorLocation() const;
    virtual bool IsTalking() const;
    virtual void ForceEditorLocation(BGSLocation* apLocation);
    virtual void Update3DPosition(bool abWarp);
    virtual void UpdateSoundCallBack(bool abEndSceneAction);
    virtual bool SetDialoguewithPlayer(bool abFlag, bool, TESTopicInfo* apTopicInfo);
    virtual void AddDynamicIdleCRC(unsigned int auiCRC);
    virtual void GetPreviousDynamicIdleCRCS(unsigned int* apCRCA, unsigned int auiRequestSize) const;
    virtual bool GetFullLODRef() const;
    virtual void SetFullLODRef(bool abVal);
    virtual BGSAnimationSequencer* GetSequencer() const;
    virtual bool QCanUpdateSync() const;
    virtual bool GetAllowPromoteToPersistent() const;
    virtual bool DoesFloat() const;
    virtual TESPackage* CheckForCurrentAliasPackage();
    virtual BGSScene* GetCurrentScene() const;
    virtual void SetCurrentScene(BGSScene* apScene);
    virtual bool UpdateInDialogue(DialogueResponse* apResponse, bool);
    virtual BGSDialogueBranch* GetExclusiveBranch() const;
    virtual void SetExclusiveBranch(BGSDialogueBranch* apExclusiveBranch);
    virtual void StopCurrentDialogue(bool aForce);
    virtual void FadeCurrentDialogue();
    virtual void PauseCurrentDialogue();
    virtual void ResumeCurrentDialogue();
    virtual void SetActorCause(ActorCause* apActorCause);
    virtual ActorCause* GetActorCause() const;
    virtual float GetActorWidthOrRefDiameter() const;
    virtual float GetActorHeightOrRefBound() const;
    virtual NiPoint3 GetStartingAngle();
    virtual NiPoint3 GetStartingLocation();
    virtual void SetStartingPosition(const NiPoint3& aposition);
    virtual void UpdateRefLight(float afDelta);
    virtual BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > RemoveItem(TESObjectREFR::RemoveItemData& arData);
    virtual void AddWornOutfitImpl(BGSOutfit* apOutfit, bool);
    virtual bool AddWornItem(TESBoundObject* apObject, BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> aspExtra, int aiNumber, bool abForceEquip, BGSEquipIndex aEquipIndex);
    virtual void DoTrap(TrapEntry*, TargetEntry*);
    virtual void DoTrap(TrapData&);
    virtual void SetEquipStateLocked(TESBoundObject* apObject, bool abLock);
    virtual void SendContainerChangedEvent(const TESObjectREFR* apOldContainer, const TESObjectREFR* apNewContainer, const TESBoundObject* apBaseObject, int aiCount, unsigned int auiReferenceFormID, unsigned short ausUniqueID) const;
    virtual void UnequipArmorFromSlot(BIPED_OBJECT, bool);
    virtual void RemoveAllObjectsWorn();
    virtual void PostRemoveWornObject(const BGSObjectInstance&, const BGSEquipSlot*);
    virtual void Set3DUpdateFlag(RESET_3D_FLAGS);
    virtual void ClearAll3DUpdateFlags();
    virtual float AdjustItemWeight(TESBoundObject&, const BGSInventoryItem::Stack&, float, bool*);
    virtual void AddObjecttoContainer(TESBoundObject* apObj, BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> aspExtra, int aicount, TESObjectREFR* apOldContainer, ITEM_REMOVE_REASON);
    virtual NiPoint3 GetLookingAtLocation() const;
    virtual MagicCaster* GetMagicCaster(MagicSystem::CastingSource);
    virtual MagicTarget* GetMagicTarget();
    virtual bool IsChild() const;
    virtual TESActorBase* GetTemplateActorBase();
    virtual void SetTemplateActorBase(TESActorBase*);
    virtual BSFaceGenNiNode* GetFaceNodeSkinned();
    virtual BSFaceGenNiNode* GetFaceNode();
    virtual bool ClampToGround();
    virtual bool DetachHavok(NiAVObject* ap3d);
    virtual void InitHavok();
    virtual NiAVObject* Load3D(bool abBackgroundLoading);
    virtual void Release3DRelatedData();
    virtual void Set3D(NiAVObject* apObject, bool abQueue3DTasks);
    virtual bool ShouldBackgroundClone() const;
    virtual bool IsReadyForAttach(const IO_TASK_PRIORITY&) const;
    virtual NiAVObject* Get3D() const;
    virtual NiAVObject* Get3D(bool abFirstPerson) const;

    TESObjectCELL* pParentCell;
    OBJ_REFR data;
    unsigned char unknown0f0[0x20];
};

// src: PDB 1.10.155 (bases TESObjectREFR and MagicTarget, member GetHostileToActor with its parameter, the
// size, 0x490; untouched ranges are gaps named by their offset): a private stand-in for the flag-only Actor
// header, which declares no members
class Actor : public TESObjectREFR, public MagicTarget
{
public:
    bool GetHostileToActor(Actor* apTarget);

    unsigned char unknown128[0x368];
};

// src: PDB 1.10.155 (class MagicCaster, virtual slot 2 CastSpellImmediate with its parameters, the size, 0x48)
class MagicCaster
{
public:
    virtual ~MagicCaster();
    virtual void Update(float afDeltaTime);
    virtual void CastSpellImmediate(class MagicItem* apItem, bool abForce, class TESObjectREFR* apTarget, float afMagnitude, bool abSomething, float afSomething, class Actor* apCasterActor);

    unsigned char unknown008[0x40];
};


// src: PDB 1.10.155 (class ExtraMagicCaster, bases BSExtraData and MagicCaster, the default constructor, the
// size, 0x60)
class ExtraMagicCaster : public BSExtraData, public MagicCaster
{
public:
    ExtraMagicCaster();
};

// src: PDB 1.10.155 (class NonActorMagicCaster, base ExtraMagicCaster, members pCasterObject and hBlameActor,
// the default constructor, the destructor, virtual CastSpellImmediate with its parameters, the size, 0x70)
class NonActorMagicCaster : public ExtraMagicCaster
{
public:
    NonActorMagicCaster() : pCasterObject(0) {}
    virtual ~NonActorMagicCaster();
    virtual void CastSpellImmediate(MagicItem* apItem, bool abForce, TESObjectREFR* apTarget, float afMagnitude, bool abSomething, float afSomething, Actor* apCasterActor);

    TESObjectREFR* pCasterObject;
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hBlameActor;
    unsigned char unknown06c[0x4];
};

// src: PDB 1.10.155 (class MagicItem, base TESForm, virtual slots 74 to 105 by their offsets, GetCastingType,
// the size, 0xd0; untouched ranges are gaps named by their offset)
class MagicItem : public TESForm
{
public:
    virtual ~MagicItem();
    virtual void IsBoundAnimObject();
    virtual void GetWaterType();
    virtual void IsAutoCalc();
    virtual void SetAutoCalc();
    virtual void unknown270();
    virtual void UnClone3D();
    virtual void IsMarker();
    virtual void IsOcclusionMarker();
    virtual void unknown290();
    virtual void IncRef();
    virtual void DecRef();
    virtual void LoadGraphics();
    virtual void CreateInstanceData();
    virtual void GetBaseInstanceData();
    virtual void GetAttachedMarkersVisible();
    virtual void SetAttachedMarkersVisible();
    virtual void QSupportsCountPerInstance();
    virtual void SetObjectVoiceType();
    virtual void GetObjectVoiceType();
    virtual void GetSoundForTag();
    virtual void unknown2f0();
    virtual void unknown2f8();
    virtual void GetActivateText();
    virtual void CalculateDoFavor();
    virtual void HandleRemoveItemFromContainer();
    virtual void OnRemove3D();
    virtual void OnCheckModels();
    virtual void OnCopyReference();
    virtual void OnFinishScale();
    virtual void GetSpellType();
    virtual void SetCastingType();
    virtual MagicSystem::CastingType GetCastingType() const = 0;

    unsigned char IsInvulnerable[0xb0];
};

// src: PDB 1.10.155 (struct BGSHazardData and members, the size, 0x48)
struct BGSHazardData
{
    unsigned int uiLimit;
    float fRadius;
    float fLifetime;
    float fImageSpaceRadius;
    float fTargetInterval;
    unsigned int uiFlags;
    MagicItem* pSpell;
    class TESObjectLIGH* pLight;
    class BGSImpactDataSet* pImpactDataSet;
    class BGSSoundDescriptorForm* pSound;
    float fFullEffectRadius;
    float fTaperWeight;
    float fTaperCurve;
};

// src: PDB 1.10.155 (enumeration BGSHazard::BGSHazardFlags, the methods GetData, IsFlagSet and the three accessors, the member Data at 0xc0)
class BGSHazard
{
public:
    enum BGSHazardFlags
    {
        PC_ONLY = 1,
        INHERIT_DURATION = 2,
        ALIGN_TO_NORMAL = 4,
        INHERIT_RADIUS = 8,
        DROP_TO_GROUND = 0x10,
        TAPER_EFFECTIVENESS = 0x20
    };

    BGSHazardData* GetData();
    bool IsFlagSet(BGSHazardFlags aeFlag) { return (GetData()->uiFlags & aeFlag) != 0; }
    float QFullEffectRadius() const { return Data.fFullEffectRadius; }
    float QTaperWeight() const { return Data.fTaperWeight; }
    float QTaperCurve() const { return Data.fTaperCurve; }

    unsigned char unknown000[0xc0];
    BGSHazardData Data;
};

// src: PDB 1.10.155 (class Hazard, base TESObjectREFR, members fRadius, fRadiusSquared is the visitor's, fMagnitude,
// pHazard and uiFlags at their offsets, the size, 0x150; untouched ranges are gaps named by their offset): a private
// stand-in, the kit ships no Hazard header
class Hazard : public TESObjectREFR
{
public:
    unsigned char unknown110[0x18];
    float fRadius;
    float fMagnitude;
    BGSHazard* pHazard;
    unsigned char unknown138[0x10];
    unsigned int uiFlags;

    BGSHazard* QHazardBase() const { return pHazard; }
};

// src: PDB 1.10.155 (class MagicFormulas, static member CalcActiveEffectMagnitude with its parameters)
class MagicFormulas
{
public:
    static float CalcActiveEffectMagnitude(float afEffectMagnitude, float afMeasuredValue, float afTaperThreshold, float afTaperWeight, float afTaperCurve);
};

struct PositionPlayerEvent;



// src: PDB 1.10.155 (class ProcessLists, bases BSTEventSink<PositionPlayerEvent> and
// BSTSingletonSDM<ProcessLists,BSTSingletonSDMOpStaticBuffer>, member ForHighProcessArray with its parameter,
// member HighActorHandleArray at its offset, the size, 0x218; untouched ranges are gaps named by their offset)
class ProcessLists : public BSTEventSink<PositionPlayerEvent>, public BSTSingletonSDM<ProcessLists, BSTSingletonSDMOpStaticBuffer>
{
public:
    template <class TVisitor>
    void ForHighProcessArray(TVisitor& aVisitor) const;

    unsigned char unknown010[0x30];
    BSTArray<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >, BSTArrayHeapAllocator> HighActorHandleArray;
    unsigned char unknown058[0x1c0];
};

// the game setting fBSUnitsPerFoot: a SettingT global the shared map names
extern SettingT<GameSettingCollection> fBSUnitsPerFoot;

// src: PDB 1.10.155 (class FindTargetsHighProcessVisitor and members, the constructor with its parameter, operator())
class FindTargetsHighProcessVisitor
{
public:
    FindTargetsHighProcessVisitor(Hazard* apHazard);
    bool operator()(const BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >& hActor)
    {
    BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Actor, HandleManager> > spactor;
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(hActor, spactor);
    if (!spactor)
        return true;
    if (spactor.getPtr() != pSourceActor)
    {
    if (!pSourceActor || spactor->GetHostileToActor(pSourceActor))
    {
    NiPoint3A kDiff = pHazard->data.Location - spactor->data.Location;  // Q14: the location difference, kept for the bytes (the PDB lists no such local; without it the target DIFFERS)
    float fDistanceSquared = kDiff.x * kDiff.x + kDiff.y * kDiff.y + kDiff.z * kDiff.z;
    if (fDistanceSquared <= fRadiusSquared)
    {
    MagicItem* pSpell = pHazard->pHazard->Data.pSpell;  // Q14: the hazard spell, kept for the bytes (the PDB lists no such local; without it the target DIFFERS)
    if (pSpell && (pSpell->GetCastingType() == MagicSystem::CONCENTRATION || !spactor->IsSpellTarget(pSpell)))
    {
    NonActorMagicCaster nonActorCaster;
    MagicCaster* pCaster = pSourceActor ? pSourceActor->GetMagicCaster(MagicSystem::INSTANT) : &nonActorCaster;  // Q14: the caster to use, kept for the bytes (the PDB lists no such local; without it the target DIFFERS)
    float fMagnitude = 1.0f;
    if (pHazard->QHazardBase()->IsFlagSet(BGSHazard::TAPER_EFFECTIVENESS))
    {
        fMagnitude = MagicFormulas::CalcActiveEffectMagnitude(1.0f, fRadius - sqrtf(fDistanceSquared), fRadius - pHazard->QHazardBase()->QFullEffectRadius() * fBSUnitsPerFoot.uValue.f, pHazard->QHazardBase()->QTaperWeight(), pHazard->QHazardBase()->QTaperCurve());
    }
    pCaster->CastSpellImmediate(pSpell, false, spactor.getPtr(), fMagnitude, false, pHazard->fMagnitude, 0);
    }
    }
    }
    }
    return true;
    }

    Actor* pSourceActor;
    Hazard* pHazard;
    float fRadius;
    float fRadiusSquared;
};

// src: PC_PDB_2019 0x140fbcf20
template <>
void ProcessLists::ForHighProcessArray<FindTargetsHighProcessVisitor>(FindTargetsHighProcessVisitor& aVisitor) const
{
    for (unsigned int uiIndex = 0; uiIndex < HighActorHandleArray.size; ++uiIndex)
        aVisitor(HighActorHandleArray[uiIndex]);
}
}   // namespace ns_ProcessLists_ForHighProcessArray_FindTargetsHighProcessVisitor
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS")

// @f4 0x140fbd510  game/ai/combat/Hazard.cpp:780
#pragma push_macro("BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS")
namespace ns_FindTargetsHighProcessVisitor_operator_call {
#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x140fbd510 (function name, parameter and local names)
// src: PC_PDB_2019 0x140003110: the engine's global release over its memory manager.
inline void operator delete(void* apPtr)
{
    MemoryManager::Instance().Deallocate(apPtr, false);
}

// src: PDB 1.10.155 (class, struct, member, method, parameter, enumeration and layout of the stand-in types;
// untouched ranges are gaps named by their offset)

class BGSEquipSlot;
class ExtraDataList;
class TESActorBase;
class TESObjectCELL;
class TESTopicInfo;
class TargetEntry;
class TrapData;
class TrapEntry;
struct BSActiveGraphIfInactiveEvent;
enum BIPED_OBJECT;
enum IO_TASK_PRIORITY;
enum ITEM_REMOVE_REASON;
enum RESET_3D_FLAGS;
namespace BGSInventoryListEvent
{
    struct Event;
}
namespace ActorValueEvents
{
    struct ActorValueChangedEvent;
}
namespace BGSInventoryItem
{
    class Stack;
}
template <class T0, template <class> class T1> class BSTSmartPointer;
template <class T0> struct BSTSmartPointerIntrusiveRefCount;
class MagicCaster;
class MagicTarget;
class NiAVObject;
class TESPackage;

// src: PDB 1.10.155 (enumerations MagicSystem::CastingSource and MagicSystem::CastingType)
namespace MagicSystem
{
    enum CastingSource
    {
        LEFT_HAND = 0,
        RIGHT_HAND = 1,
        OTHER = 2,
        INSTANT = 3,
        CASTING_SOURCE_COUNT = 4
    };

    enum CastingType
    {
        CONSTANT_EFFECT = 0,
        FIRE_AND_FORGET = 1,
        CONCENTRATION = 2,
        CASTING_COUNT = 3
    };
}

// src: PDB 1.10.155 (base NiPoint3, the conversion to __m128, the constructor from __m128, the subtraction operator;
// the size, 0x10): a private stand-in for the flag-only NiPoint3A header, which lacks the operator this row uses
class __declspec(align(16)) NiPoint3A : public NiPoint3
{
public:
    NiPoint3A() {}
    NiPoint3A(const __m128& aRhs) { _mm_store_ps(reinterpret_cast<float*>(this), aRhs); }

    operator __m128() const { return _mm_load_ps(reinterpret_cast<const float*>(this)); }

    NiPoint3A operator-(const NiPoint3A& pt) const { return NiPoint3A(_mm_sub_ps(*this, pt)); }
};

// src: PDB 1.10.155 (members Angle, Location and pObjectReference; the size, 0x30): a private stand-in for the
// flag-only OBJ_REFR header, which carries the kit's NiPoint3A
struct OBJ_REFR
{
    NiPoint3A Angle;
    NiPoint3A Location;
    class TESBoundObject* pObjectReference;
};

// src: PDB 1.10.155 (member, the default and copy constructors, the destructor, the assignment from a pointer,
// the dereference, getPtr, the comparison with a pointer and the conversion, Acquire and Release)
template <class TObject>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(const NiPointer& arPtr) : m_pObject(arPtr.m_pObject) { m_pObject = Acquire(arPtr.m_pObject); }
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

    operator TObject*() const { return m_pObject; }
    TObject* operator->() const { return m_pObject; }
    TObject* getPtr() const { return m_pObject; }
    bool operator!=(TObject* pObject) const { return m_pObject != pObject; }
    bool operator==(TObject* pObject) const { return m_pObject == pObject; }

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

// src: PDB 1.10.155 (base NiRefObject, IncRefCount, DecRefCount and QHandleEntryIndex with their bodies as the
// game's copies have them): a private stand-in for the flag-only BSHandleRefObject header, which lacks
// QHandleEntryIndex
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

// BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries (src: PDB 1.10.155), the handle table: one
// instance of a class-template static the shared map does not name, read through its placeholder
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// src: PDB 1.10.155 (class template; static member GetSmartPointer with its parameters, the const-reference
// overload, with the body of the game's own copy of this instance); src: PC_PDB_2019 0x140023870
template <class T, class TManager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
    {
        if (aHandle.iBits != 0)
        {
            const unsigned int uiEntryIndex = aHandle.iBits & ((1 << 21) - 1);
            const unsigned int uiEntryAge = aHandle.iBits & (((1 << 5) - 1) << 21);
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

class Actor;

// src: PDB 1.10.155 (base NiPointer<Actor>)
template <class TManager>
class BSPointerHandleSmartPointer : public NiPointer<Actor>
{
public:
    BSPointerHandleSmartPointer() {}
};

// src: PDB 1.10.155 (class and members at their offsets, the size, 0x18)
class MagicTarget
{
public:
    struct AddTargetData;
    struct SpellDispelData;

    virtual ~MagicTarget();
    virtual bool AddTarget(MagicTarget::AddTargetData& arData);
    virtual class TESObjectREFR* GetTargetStatsObject();
    virtual bool MagicTargetIsActor();
    virtual void IsInvulnerable();
    virtual void InvalidateCommandedActorEffect(class ActiveEffect* apEffect);
    virtual void CanAddActiveEffect();
    virtual void GetActiveEffectList();
    virtual float CheckResistance(const class MagicItem*, const class EffectItem*, const class TESBoundObject*) const;
    virtual void EffectActiveStatusChanged(class ActiveEffect* apEffect);
    virtual void EffectRemoved(class ActiveEffect* apEffect);
    virtual bool CheckAbsorb(class Actor*, const class MagicItem*, const class EffectItem*);
    virtual void unknown060();

    bool IsSpellTarget(class MagicItem* apSpell);

    SpellDispelData* pPostUpdateDispelList;
    unsigned char ucFlags;
    unsigned char unknown011[0x7];
};

// src: PDB 1.10.155 (bases, the destructor, virtual slots 74 to 140 (overload groups in descending slot order), methods Get3D and SetLocationOnReference with their parameters, the members used at their offsets, the size, 0x110, gaps named by their offset): a private stand-in for the flag-only TESObjectREFR header, which carries no virtual list
class TESObjectREFR : public TESForm, public BSHandleRefObject, public BSTEventSink<BSActiveGraphIfInactiveEvent>, public BSTEventSink<BSAnimationGraphEvent>, public BSTEventSink<BGSInventoryListEvent::Event>, public IAnimationGraphManagerHolder, public IKeywordFormBase, public ActorValueOwner, public BSTEventSource<ActorValueEvents::ActorValueChangedEvent>
{
public:
    struct RemoveItemData;


    virtual ~TESObjectREFR();
    virtual void Predestroy();
    virtual void PreModelLoaderQueueing();
    virtual bool GetEditorLocation(NiPoint3& arOriginalLocation, NiPoint3& arOriginalAngle, TESForm*& arpLocationForm, TESForm* apLocationForm);
    virtual BGSLocation* GetEditorLocation() const;
    virtual bool IsTalking() const;
    virtual void ForceEditorLocation(BGSLocation* apLocation);
    virtual void Update3DPosition(bool abWarp);
    virtual void UpdateSoundCallBack(bool abEndSceneAction);
    virtual bool SetDialoguewithPlayer(bool abFlag, bool, TESTopicInfo* apTopicInfo);
    virtual void AddDynamicIdleCRC(unsigned int auiCRC);
    virtual void GetPreviousDynamicIdleCRCS(unsigned int* apCRCA, unsigned int auiRequestSize) const;
    virtual bool GetFullLODRef() const;
    virtual void SetFullLODRef(bool abVal);
    virtual BGSAnimationSequencer* GetSequencer() const;
    virtual bool QCanUpdateSync() const;
    virtual bool GetAllowPromoteToPersistent() const;
    virtual bool DoesFloat() const;
    virtual TESPackage* CheckForCurrentAliasPackage();
    virtual BGSScene* GetCurrentScene() const;
    virtual void SetCurrentScene(BGSScene* apScene);
    virtual bool UpdateInDialogue(DialogueResponse* apResponse, bool);
    virtual BGSDialogueBranch* GetExclusiveBranch() const;
    virtual void SetExclusiveBranch(BGSDialogueBranch* apExclusiveBranch);
    virtual void StopCurrentDialogue(bool aForce);
    virtual void FadeCurrentDialogue();
    virtual void PauseCurrentDialogue();
    virtual void ResumeCurrentDialogue();
    virtual void SetActorCause(ActorCause* apActorCause);
    virtual ActorCause* GetActorCause() const;
    virtual float GetActorWidthOrRefDiameter() const;
    virtual float GetActorHeightOrRefBound() const;
    virtual NiPoint3 GetStartingAngle();
    virtual NiPoint3 GetStartingLocation();
    virtual void SetStartingPosition(const NiPoint3& aposition);
    virtual void UpdateRefLight(float afDelta);
    virtual BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > RemoveItem(TESObjectREFR::RemoveItemData& arData);
    virtual void AddWornOutfitImpl(BGSOutfit* apOutfit, bool);
    virtual bool AddWornItem(TESBoundObject* apObject, BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> aspExtra, int aiNumber, bool abForceEquip, BGSEquipIndex aEquipIndex);
    virtual void DoTrap(TrapEntry*, TargetEntry*);
    virtual void DoTrap(TrapData&);
    virtual void SetEquipStateLocked(TESBoundObject* apObject, bool abLock);
    virtual void SendContainerChangedEvent(const TESObjectREFR* apOldContainer, const TESObjectREFR* apNewContainer, const TESBoundObject* apBaseObject, int aiCount, unsigned int auiReferenceFormID, unsigned short ausUniqueID) const;
    virtual void UnequipArmorFromSlot(BIPED_OBJECT, bool);
    virtual void RemoveAllObjectsWorn();
    virtual void PostRemoveWornObject(const BGSObjectInstance&, const BGSEquipSlot*);
    virtual void Set3DUpdateFlag(RESET_3D_FLAGS);
    virtual void ClearAll3DUpdateFlags();
    virtual float AdjustItemWeight(TESBoundObject&, const BGSInventoryItem::Stack&, float, bool*);
    virtual void AddObjecttoContainer(TESBoundObject* apObj, BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> aspExtra, int aicount, TESObjectREFR* apOldContainer, ITEM_REMOVE_REASON);
    virtual NiPoint3 GetLookingAtLocation() const;
    virtual MagicCaster* GetMagicCaster(MagicSystem::CastingSource);
    virtual MagicTarget* GetMagicTarget();
    virtual bool IsChild() const;
    virtual TESActorBase* GetTemplateActorBase();
    virtual void SetTemplateActorBase(TESActorBase*);
    virtual BSFaceGenNiNode* GetFaceNodeSkinned();
    virtual BSFaceGenNiNode* GetFaceNode();
    virtual bool ClampToGround();
    virtual bool DetachHavok(NiAVObject* ap3d);
    virtual void InitHavok();
    virtual NiAVObject* Load3D(bool abBackgroundLoading);
    virtual void Release3DRelatedData();
    virtual void Set3D(NiAVObject* apObject, bool abQueue3DTasks);
    virtual bool ShouldBackgroundClone() const;
    virtual bool IsReadyForAttach(const IO_TASK_PRIORITY&) const;
    virtual NiAVObject* Get3D() const;
    virtual NiAVObject* Get3D(bool abFirstPerson) const;

    TESObjectCELL* pParentCell;
    OBJ_REFR data;
    unsigned char unknown0f0[0x20];
};

// src: PDB 1.10.155 (bases TESObjectREFR and MagicTarget, member GetHostileToActor with its parameter, the
// size, 0x490; untouched ranges are gaps named by their offset): a private stand-in for the flag-only Actor
// header, which declares no members
class Actor : public TESObjectREFR, public MagicTarget
{
public:
    bool GetHostileToActor(Actor* apTarget);

    unsigned char unknown128[0x368];
};

// src: PDB 1.10.155 (class MagicCaster, virtual slot 2 CastSpellImmediate with its parameters, the size, 0x48)
class MagicCaster
{
public:
    virtual ~MagicCaster();
    virtual void Update(float afDeltaTime);
    virtual void CastSpellImmediate(class MagicItem* apItem, bool abForce, class TESObjectREFR* apTarget, float afMagnitude, bool abSomething, float afSomething, class Actor* apCasterActor);

    unsigned char unknown008[0x40];
};


// src: PDB 1.10.155 (class ExtraMagicCaster, bases BSExtraData and MagicCaster, the default constructor, the
// size, 0x60)
class ExtraMagicCaster : public BSExtraData, public MagicCaster
{
public:
    ExtraMagicCaster();
};

// src: PDB 1.10.155 (class NonActorMagicCaster, base ExtraMagicCaster, members pCasterObject and hBlameActor,
// the default constructor, the destructor, virtual CastSpellImmediate with its parameters, the size, 0x70)
class NonActorMagicCaster : public ExtraMagicCaster
{
public:
    NonActorMagicCaster() : pCasterObject(0) {}
    virtual ~NonActorMagicCaster();
    virtual void CastSpellImmediate(MagicItem* apItem, bool abForce, TESObjectREFR* apTarget, float afMagnitude, bool abSomething, float afSomething, Actor* apCasterActor);

    TESObjectREFR* pCasterObject;
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hBlameActor;
    unsigned char unknown06c[0x4];
};

// src: PDB 1.10.155 (class MagicItem, base TESForm, virtual slots 74 to 105 by their offsets, GetCastingType,
// the size, 0xd0; untouched ranges are gaps named by their offset)
class MagicItem : public TESForm
{
public:
    virtual ~MagicItem();
    virtual void IsBoundAnimObject();
    virtual void GetWaterType();
    virtual void IsAutoCalc();
    virtual void SetAutoCalc();
    virtual void unknown270();
    virtual void UnClone3D();
    virtual void IsMarker();
    virtual void IsOcclusionMarker();
    virtual void unknown290();
    virtual void IncRef();
    virtual void DecRef();
    virtual void LoadGraphics();
    virtual void CreateInstanceData();
    virtual void GetBaseInstanceData();
    virtual void GetAttachedMarkersVisible();
    virtual void SetAttachedMarkersVisible();
    virtual void QSupportsCountPerInstance();
    virtual void SetObjectVoiceType();
    virtual void GetObjectVoiceType();
    virtual void GetSoundForTag();
    virtual void unknown2f0();
    virtual void unknown2f8();
    virtual void GetActivateText();
    virtual void CalculateDoFavor();
    virtual void HandleRemoveItemFromContainer();
    virtual void OnRemove3D();
    virtual void OnCheckModels();
    virtual void OnCopyReference();
    virtual void OnFinishScale();
    virtual void GetSpellType();
    virtual void SetCastingType();
    virtual MagicSystem::CastingType GetCastingType() const = 0;

    unsigned char IsInvulnerable[0xb0];
};

// src: PDB 1.10.155 (struct BGSHazardData and members, the size, 0x48)
struct BGSHazardData
{
    unsigned int uiLimit;
    float fRadius;
    float fLifetime;
    float fImageSpaceRadius;
    float fTargetInterval;
    unsigned int uiFlags;
    MagicItem* pSpell;
    class TESObjectLIGH* pLight;
    class BGSImpactDataSet* pImpactDataSet;
    class BGSSoundDescriptorForm* pSound;
    float fFullEffectRadius;
    float fTaperWeight;
    float fTaperCurve;
};

// src: PDB 1.10.155 (enumeration BGSHazard::BGSHazardFlags, the methods GetData, IsFlagSet and the three accessors, the member Data at 0xc0)
class BGSHazard
{
public:
    enum BGSHazardFlags
    {
        PC_ONLY = 1,
        INHERIT_DURATION = 2,
        ALIGN_TO_NORMAL = 4,
        INHERIT_RADIUS = 8,
        DROP_TO_GROUND = 0x10,
        TAPER_EFFECTIVENESS = 0x20
    };

    BGSHazardData* GetData();
    bool IsFlagSet(BGSHazardFlags aeFlag) { return (GetData()->uiFlags & aeFlag) != 0; }
    float QFullEffectRadius() const { return Data.fFullEffectRadius; }
    float QTaperWeight() const { return Data.fTaperWeight; }
    float QTaperCurve() const { return Data.fTaperCurve; }

    unsigned char unknown000[0xc0];
    BGSHazardData Data;
};

// src: PDB 1.10.155 (class Hazard, base TESObjectREFR, members fRadius, fRadiusSquared is the visitor's, fMagnitude,
// pHazard and uiFlags at their offsets, the size, 0x150; untouched ranges are gaps named by their offset): a private
// stand-in, the kit ships no Hazard header
class Hazard : public TESObjectREFR
{
public:
    unsigned char unknown110[0x18];
    float fRadius;
    float fMagnitude;
    BGSHazard* pHazard;
    unsigned char unknown138[0x10];
    unsigned int uiFlags;

    BGSHazard* QHazardBase() const { return pHazard; }
};

// src: PDB 1.10.155 (class MagicFormulas, static member CalcActiveEffectMagnitude with its parameters)
class MagicFormulas
{
public:
    static float CalcActiveEffectMagnitude(float afEffectMagnitude, float afMeasuredValue, float afTaperThreshold, float afTaperWeight, float afTaperCurve);
};

// src: PDB 1.10.155 (class FindTargetsHighProcessVisitor and members, the constructor with its parameter, operator())
class FindTargetsHighProcessVisitor
{
public:
    FindTargetsHighProcessVisitor(Hazard* apHazard);
    bool operator()(const BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >& hActor);

    Actor* pSourceActor;
    Hazard* pHazard;
    float fRadius;
    float fRadiusSquared;
};

// the game setting fBSUnitsPerFoot: a SettingT global the shared map names
extern SettingT<GameSettingCollection> fBSUnitsPerFoot;

bool FindTargetsHighProcessVisitor::operator()(const BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >& hActor)
{
    BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Actor, HandleManager> > spactor;
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(hActor, spactor);
    if (!spactor)
        return true;
    if (spactor.getPtr() == pSourceActor)
        return true;
    if (pSourceActor && !spactor->GetHostileToActor(pSourceActor))
        return true;
    NiPoint3A kDiff = pHazard->data.Location - spactor->data.Location;  // Q14: the location difference, kept for the bytes (the PDB lists no such local; without it the target DIFFERS)
    float fDistanceSquared = kDiff.x * kDiff.x + kDiff.y * kDiff.y + kDiff.z * kDiff.z;
    if (fDistanceSquared > fRadiusSquared)
        return true;
    MagicItem* pSpell = pHazard->pHazard->Data.pSpell;  // Q14: the hazard spell, kept for the bytes (the PDB lists no such local; without it the target DIFFERS)
    if (!pSpell)
        return true;
    if (pSpell->GetCastingType() != MagicSystem::CONCENTRATION && spactor->IsSpellTarget(pSpell))
        return true;
    NonActorMagicCaster nonActorCaster;
    MagicCaster* pCaster = pSourceActor ? pSourceActor->GetMagicCaster(MagicSystem::INSTANT) : &nonActorCaster;  // Q14: the caster to use, kept for the bytes (the PDB lists no such local; without it the target DIFFERS)
    float fMagnitude = 1.0f;
    if (pHazard->QHazardBase()->IsFlagSet(BGSHazard::TAPER_EFFECTIVENESS))
    {
        fMagnitude = MagicFormulas::CalcActiveEffectMagnitude(1.0f, fRadius - sqrtf(fDistanceSquared), fRadius - pHazard->QHazardBase()->QFullEffectRadius() * fBSUnitsPerFoot.uValue.f, pHazard->QHazardBase()->QTaperWeight(), pHazard->QHazardBase()->QTaperCurve());
    }
    pCaster->CastSpellImmediate(pSpell, false, spactor.getPtr(), fMagnitude, false, pHazard->fMagnitude, 0);
    return true;
}
}   // namespace ns_FindTargetsHighProcessVisitor_operator_call
#pragma pop_macro("BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS")
