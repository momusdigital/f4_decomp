// Functions of game/ai/Actor_Combat in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "NiPoint3.h"
#include "BSTArray.h"
#include "TESForm.h"
#include "NiRefObject.h"
#include "BSHandleRefObject.h"
#include "shared/HandleManager.h"

// @f4 0x140dfcc00  game/ai/Actor_Combat.cpp:790
namespace ns_Actor_GetAttackReach {
class Actor;
// Actor::GetAttackReach: the actor's melee reach with a weapon (the race's unarmed weapon when none), scaled.

class TESRace;
class TESObjectWEAP;

class TBO_InstanceData
{
public:
    virtual ~TBO_InstanceData();

    volatile long iRefCount;    // 08
};

class TESObjectWEAP_InstanceData : public TBO_InstanceData
{
public:
    float QReach() const { return *reinterpret_cast<const float*>(reinterpret_cast<const char*>(this) + 0xcc); }
};

class TESObjectWEAP
{
public:
    float QReach() const { return *reinterpret_cast<const float*>(reinterpret_cast<const char*>(this) + 0x264); }
};

class BGSObjectInstance
{
public:
    BGSObjectInstance(const BGSObjectInstance& arOther);
    BGSObjectInstance(TESForm* apObject, TBO_InstanceData* apInstanceData);
    ~BGSObjectInstance()
    {
        TBO_InstanceData* pData = pInstanceData;
        if (pData && _InterlockedDecrement(&pData->iRefCount) == 0)
            delete pData;
    }

    TESForm* pObject;                   // 00
    TBO_InstanceData* pInstanceData;    // 08
};

template <class T>
class BGSObjectInstanceT : public BGSObjectInstance
{
public:
    BGSObjectInstanceT(TESForm* apObject, TBO_InstanceData* apInstanceData) : BGSObjectInstance(apObject, apInstanceData) {}

    T* QObject() const { return reinterpret_cast<T*>(pObject); }
};

class TESRace
{
public:
    TESObjectWEAP* QUnarmedWeapon() const { return *reinterpret_cast<TESObjectWEAP* const*>(reinterpret_cast<const char*>(this) + 0x5f8); }
};

extern TESObjectWEAP* pDefaultUnarmedWeapon;    // the default unarmed weapon
extern class Actor* TESObjectREFR_pPlayerRefr;      // the player
extern float fCombatBashReach_uValue_str;
extern float fVATSMeleeReachMult_uValue_str;

struct VATSState
{
    uint64_t uiUnk00[8];
    int iMode;                          // 40
};
extern VATSState* BSTSingletonSDMBase_pinstanceS_VATS;

class CombatFormulas
{
public:
    static float CalcWeaponReach(float afReach);
};

class TESObjectREFR
{
public:
    virtual void Unk000();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void Unk028();
    virtual void Unk030();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void Load();
    virtual void LoadPartial();
    virtual void LoadEdit();
    virtual void CreateDuplicateForm();
    virtual void AddChange();
    virtual void RemoveChange();
    virtual void FindInFileFast();
    virtual void CheckSaveGame();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void InitLoadGame();
    virtual void FinishLoadGame();
    virtual void Revert();
    virtual void InitItemImpl();
    virtual void GetRevertFile();
    virtual void GetDescriptionOwnerFile();
    virtual void GetSavedFormType();
    virtual void GetFormDetailedString();
    virtual void GetKnown();
    virtual void GetRandomAnim();
    virtual void GetPlayable();
    virtual void IsHeadingMarker();
    virtual void IsHeadtrackMarker();
    virtual void GetDangerous();
    virtual void QHasCurrents();
    virtual void GetObstacle();
    virtual void QIsLODLandObject();
    virtual void GetOnLocalMap();
    virtual void GetMustUpdate();
    virtual void SetOnLocalMap();
    virtual void GetIgnoredBySandbox();
    virtual void SetDelete();
    virtual void SetAltered();
    virtual void SaveObjectBound();
    virtual void LoadObjectBound();
    virtual void SavePreviewTransform();
    virtual void LoadPreviewTransform();
    virtual void IsBoundObject();
    virtual void IsObject();
    virtual void IsMagicItem();
    virtual void IsWater();
    virtual void Unk190();
    virtual void Unk198();
    virtual void GetRefCount();
    virtual void GetTextForParsedSubTag();
    virtual void Copy();
    virtual void BelongsInGroup();
    virtual void CreateGroupData();
    virtual void GetFormEditorIDLength();
    virtual void GetFormEditorID();
    virtual void SetFormEditorID();
    virtual void IsParentForm();
    virtual void IsParentFormTree();
    virtual void IsFormTypeChild();
    virtual void LoopingActivate();
    virtual void Activate();
    virtual void SetFormID();
    virtual void GetObjectTypeName();
    virtual void QAvailableInGame();
    virtual void GetObjectTemplate();
    virtual void GetPreviewTransform();
    virtual void GetSoundTagComponent();
    virtual void GetFilledSlots();
    virtual void GetFilledSlotsImpl();
    virtual void GetDesirability();
    virtual void Predestroy();
    virtual void PreModelLoaderQueueing();
    virtual void Unk260();
    virtual void Unk268();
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
    virtual void Unk380();
    virtual void Unk388();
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
    virtual void Unk458();
    virtual void Unk460();
    virtual void GetFullyLoaded3D();
    virtual void Is3rdPersonVisible();
    virtual void PopulateGraphProjectsToLoad();
    virtual void GetTESModel();
    virtual TESRace* GetVisualsRace() const;

    float GetScale() const;
};

class ActorState
{
public:
    virtual ~ActorState();

    uint32_t uiFlags1;                  // 08
    uint32_t uiFlags2;                  // 0C
};

class Actor : public TESObjectREFR
{
public:
    float GetAttackReach(const BGSObjectInstanceT<TESObjectWEAP>& arWeapon) const;

    TESObjectWEAP* GetUnarmedWeapon() const
    {
        TESObjectWEAP* pWeapon = GetVisualsRace()->QUnarmedWeapon();
        return pWeapon ? pWeapon : pDefaultUnarmedWeapon;
    }

    const ActorState* QActorState() const { return reinterpret_cast<const ActorState*>(reinterpret_cast<const char*>(this) + 0x128); }
};

// src: PC_PDB_2019 0x140dfcc00
float Actor::GetAttackReach(const BGSObjectInstanceT<TESObjectWEAP>& arWeapon) const
{
    float fReach;
    if ((QActorState()->uiFlags1 & 0x0E000000) == 0x0C000000)
    {
        fReach = fCombatBashReach_uValue_str;
    }
    else
    {
        BGSObjectInstanceT<TESObjectWEAP> kWeapon(arWeapon.pObject
            ? arWeapon
            : BGSObjectInstanceT<TESObjectWEAP>((TESForm*)GetUnarmedWeapon(), 0));
        fReach = CombatFormulas::CalcWeaponReach(kWeapon.pInstanceData
            ? static_cast<TESObjectWEAP_InstanceData*>(kWeapon.pInstanceData)->QReach()
            : kWeapon.QObject()->QReach());
    }
    fReach *= GetScale();
    if (this == TESObjectREFR_pPlayerRefr && BSTSingletonSDMBase_pinstanceS_VATS->iMode == 1)
        fReach *= fVATSMeleeReachMult_uValue_str;
    return fReach;
}
}   // namespace ns_Actor_GetAttackReach

// @f4 0x140dfe2c0  game/ai/Actor_Combat.cpp:3121
namespace ns_Actor_CalculateCachedOwnerIsInCombatantFaction {



class TESObjectREFR : public TESForm, public BSHandleRefObject {};

class Actor;
template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
    uint32_t value;
};

template <class T> class NiPointer;

template <class T, class Handle = BSUntypedPointerHandle<21, 5> > class BSPointerHandle {
public:
    BSPointerHandle(const BSPointerHandle& other) : handle(other.handle) {}
    NiPointer<T> get() const;
private:
    Handle handle;
};

template <class T> class NiPointer {
public:
    NiPointer() : ptr(0) {}
    ~NiPointer() { if (ptr) ptr->DecRefCount(); }
    T* get() const { return ptr; }
private:
    T* ptr;
};

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(const BSPointerHandle<T>& handle, NiPointer<T>& result);
};

template <class T, class Handle>
NiPointer<T> BSPointerHandle<T, Handle>::get() const {
    NiPointer<T> result;
    BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(*this, result);
    return result;
}

extern "C" void BSTArrayBase_ctor(BSTArrayBase* array);
extern "C" void BSTArrayBase_dtor(BSTArrayBase* array);

class BSTSmallArrayHeapAllocatorCore {
protected:
    unsigned int capacity : 31;
    unsigned int localStorage : 1;
public:
    void Deallocate();
};

template <class T, unsigned int N>
class BSTSmallArrayHeapAllocator : protected BSTSmallArrayHeapAllocatorCore {
protected:
    union {
        T* heap;
        T storage[N];
    };
    BSTSmallArrayHeapAllocator() {
        capacity = 0;
        localStorage = true;
    }
    const T* GetData() const { return localStorage ? storage : heap; }
};

template <class T, unsigned int N>
class BSTSmallArray : private BSTSmallArrayHeapAllocator<T, N>, private BSTArrayBase {
public:
    BSTSmallArray() { BSTArrayBase_ctor(this); }
    ~BSTSmallArray() {
        if (this->GetData()) {
            this->Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }
    class const_iterator {
    public:
        explicit const_iterator(const T* current) : current(current) {}
        const T& operator*() const { return *current; }
        const_iterator& operator++() { ++current; return *this; }
        bool operator!=(const const_iterator& other) const { return current != other.current; }
    private:
        const T* current;
    };
    const_iterator begin() const {
        const T* entry;
        if (!size)
            entry = 0;
        else
            entry = this->GetData();
        return const_iterator(entry);
    }
    const_iterator end() const {
        const T* entry;
        if (!size)
            entry = 0;
        else
            entry = this->GetData() + size;
        return const_iterator(entry);
    }
};

class TESFaction {
    unsigned char beforeFactionFlags[0x58];
    uint32_t factionFlags;
public:
    bool IsCombatant() const { return (factionFlags >> 1) & 1; }
};

class CachedValues {
    unsigned char beforeCachedFlags[0x28];
    uint32_t cachedFlags;
    uint32_t validFlags;
public:
    void SetOwnerIsInCombatantFaction(bool combatant) {
        if (combatant)
            cachedFlags |= 8;
        else
            cachedFlags &= ~8u;
        validFlags |= 0x08000000u;
    }
};

class AIProcess {
    unsigned char beforeCachedValues[0x58];
public:
    CachedValues* cachedValues;
    CachedValues* GetCachedValues() const { return cachedValues; }
};

class Actor : public TESObjectREFR {
public:
    virtual bool CalculateCachedOwnerIsInCombatantFaction() const;
    BSPointerHandle<Actor> GetCommandingActor() const;
protected:
    void IntegrateFactionArrays(BSTSmallArray<TESFaction*, 128>& factions) const;
private:
    unsigned char beforeActorFlags[0x2a0];
    uint32_t actorFlags;
    unsigned char beforeProcess[0x2c];
    AIProcess* currentProcess;
    unsigned char beforeCommandFlags[0x136];
    uint8_t commandFlags;
    CachedValues* GetCachedValues() const {
        const AIProcess* process = currentProcess;
        return process ? process->GetCachedValues() : 0;
    }
    bool IsPlayerTeammate() const { return (actorFlags >> 26 & 1) != 0; }
};

class PlayerCharacter : public Actor {};
extern PlayerCharacter* pPlayer_2;

// src: PC_PDB_2019 0x140dfe2c0
bool Actor::CalculateCachedOwnerIsInCombatantFaction() const {
    bool combatant = false;
    const Actor* owner = this;
    if (IsPlayerTeammate()) {
        owner = pPlayer_2;
    } else if (commandFlags & 1) {
        owner = GetCommandingActor().get().get();
    }
    if (owner) {
        BSTSmallArray<TESFaction*, 128> factionsA;
        owner->IntegrateFactionArrays(factionsA);
        BSTSmallArray<TESFaction*, 128>::const_iterator faction = factionsA.begin();
        const BSTSmallArray<TESFaction*, 128>::const_iterator end = factionsA.end();
        if (faction != end) {
            do {
                combatant = (*faction)->IsCombatant();
                if (combatant)
                    break;
            } while (++faction != end);
        }
        CachedValues* cache = GetCachedValues();
        if (cache)
            cache->SetOwnerIsInCombatantFaction(combatant);
    }
    return combatant;
}
}   // namespace ns_Actor_CalculateCachedOwnerIsInCombatantFaction
