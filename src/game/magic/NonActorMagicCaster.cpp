// Functions of game/magic/NonActorMagicCaster in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include "TESObjectREFR.h"
#include <intrin.h>
#include "BSTArray.h"
#include "shared/HandleEntry.h"
#include "shared/HandleRefObject.h"
#include "shared/ManagedObject.h"
#include "BSExtraData.h"
#include "NiAVObject.h"
#include "Actor.h"
#include "shared/HandleManager.h"
#include "MagicTarget.h"
#include "types/MagicCaster.h"
#include "types/ExtraMagicCaster.h"
#include "types/BGSSaveGameBuffer.h"
#include "types/BGSSaveFormBuffer.h"
#include "types/NiNode.h"

// @f4 0x140c772b0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_NonActorMagicCaster_lambda_3917b636_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool NonActorMagicCaster_lambda_3917b636_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_NonActorMagicCaster_lambda_3917b636_operator_call

// @f4 0x140c77300  bsmain/BSQueuedResourceCollection.h:251
namespace ns_NonActorMagicCaster_lambda_4b841932_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool NonActorMagicCaster_lambda_4b841932_operator_call(void* context, ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_NonActorMagicCaster_lambda_4b841932_operator_call

// @f4 0x140c77350  game/magic/NonActorMagicCaster.cpp:160
namespace ns_NonActorMagicCaster_dtor {
extern "C" void NonActorMagicCaster_Manager_Remove(void* a1, void* a2);
extern "C" void ExtraMagicCaster_dtor(void* a1);

extern char NonActorMagicCaster_vftable;
extern void* BSTSingletonSDMBase_pinstanceS_NonActorMagicCaster;

struct NonActorMagicCaster {
    virtual void update() {}

    char pad0[0x10];
    void* field_18;
    char pad1[0x40];
    TESObjectREFR* pCasterObject;

    ~NonActorMagicCaster();
};

// src: RTTI
NonActorMagicCaster::~NonActorMagicCaster() {
    field_18 = &NonActorMagicCaster_vftable;
    NonActorMagicCaster_Manager_Remove(BSTSingletonSDMBase_pinstanceS_NonActorMagicCaster, pCasterObject);
    ExtraMagicCaster_dtor(this);
}
}   // namespace ns_NonActorMagicCaster_dtor

// @f4 0x140c773a0  game/magic/NonActorMagicCaster.cpp:179
namespace ns_NonActorMagicCaster_CastSpellImmediate {
// src: PC_PDB_2019 0x140c773a0

class MagicItem;
class Actor;

class ActorObj {
public:
    char pad[0x28];
    uint32_t uiFlags;
};

struct CasterHandle {
    uint32_t value;
};

extern "C" {
    void BSPointerHandleManagerInterface_Actor_HandleManager_CreateHandle(CasterHandle* out, Actor*);

    extern uint32_t BSUntypedPointerHandle_21_5_hNull;
}

class MagicCaster {
public:
    virtual void casterV0();
    virtual void casterV1();
    virtual void CastSpellImmediate(MagicItem*, bool, TESObjectREFR*, float, bool, float, Actor*);
    virtual void casterV3();
    virtual void casterV4();
    virtual void casterV5();
    virtual void casterV6();
    virtual void casterV7();
    virtual void casterV8();
    virtual void casterV9();
    virtual void casterV10();
    virtual void casterV11();
    virtual TESObjectREFR* GetCasterObject();
    void PrepareCastingSounds(MagicItem*);
    void PlayReleaseSound(MagicItem*);
    char pad[0x48];
};

class MagicItem {
public:
    virtual void v0();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void v5();
    virtual void v6();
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
    virtual void v50();
    virtual void v51();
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
    virtual void IsBoundAnimObject();
    virtual void GetWaterType();
    virtual void IsAutoCalc();
    virtual void SetAutoCalc();
    virtual void v78();
    virtual void UnClone3D();
    virtual void IsMarker();
    virtual void IsOcclusionMarker();
    virtual void v82();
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
    virtual void v94();
    virtual void v95();
    virtual void GetActivateText();
    virtual void CalculateDoFavor();
    virtual void HandleRemoveItemFromContainer();
    virtual void OnRemove3D();
    virtual void OnCheckModels();
    virtual void OnCopyReference();
    virtual void OnFinishScale();
    virtual void GetSpellType();
    virtual void SetCastingType();
    virtual int getEffectTypeB();
    virtual void SetDelivery();
    virtual int getEffectTypeA();
    char pad[0x10];
};

class NonActorMagicCaster : public MagicCaster {
public:
    class Manager {
    public:
        void Add(TESObjectREFR*);
    };
    virtual void CastSpellImmediate(MagicItem*, bool, TESObjectREFR*, float, bool, float, Actor*);
    uint32_t hBlameActor;
};

extern NonActorMagicCaster::Manager* BSTSingletonSDMBase_pinstanceS_NonActorMagicCaster;

void NonActorMagicCaster::CastSpellImmediate(MagicItem* apSpell, bool abLoadCast, TESObjectREFR* apDesiredTarget,
                                             float afEffectivenessMult, bool abAdjustOnlyHostileEffectiveness,
                                             float afMagnitudeOverride, Actor* apBlameActor)
{
    uint32_t handle;
    if (apBlameActor && !(((ActorObj*)apBlameActor)->uiFlags & 0x3ff))
        handle = BSUntypedPointerHandle_21_5_hNull;
    else {
        CasterHandle tmp;
        BSPointerHandleManagerInterface_Actor_HandleManager_CreateHandle(&tmp, apBlameActor);
        handle = tmp.value;
    }
    hBlameActor = handle;

    MagicCaster::CastSpellImmediate(apSpell, abLoadCast, apDesiredTarget, afEffectivenessMult,
                                    abAdjustOnlyHostileEffectiveness, afMagnitudeOverride, apBlameActor);

    if (this->GetCasterObject()) {
        this->PrepareCastingSounds(apSpell);
        this->PlayReleaseSound(apSpell);
        if (((MagicItem*)apSpell)->getEffectTypeA() == 2 && ((MagicItem*)apSpell)->getEffectTypeB() == 2)
        {
            NonActorMagicCaster::Manager* manager = BSTSingletonSDMBase_pinstanceS_NonActorMagicCaster;
            manager->Add(this->GetCasterObject());
        }
    }
}
}   // namespace ns_NonActorMagicCaster_CastSpellImmediate

// @f4 0x140c774c0  game/magic/NonActorMagicCaster.cpp:239
namespace ns_NonActorMagicCaster_GetCasterAsActor {
template <int V0, int V1>
class BSUntypedPointerHandle
{
public:
    unsigned int iBits;   // 0x0
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {};


template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(NULL) {}
    void Release() const
    {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }

    T* m_pObject;   // 0x0
};


template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const BSPointerHandle<T>& aHandle, NiPointer<T>& spSmartPointerOut) throw();
};

class MagicItem;

namespace MagicSystem {
enum CannotCastReason : int;
}



class NonActorMagicCaster : public ExtraMagicCaster
{
public:
    virtual Actor* GetCasterAsActor() const;

    TESObjectREFR* pCasterObject;        // 0x60
    BSPointerHandle<Actor> hBlameActor;  // 0x68
};

// src: PC_PDB_2019 0x140c774c0
Actor* NonActorMagicCaster::GetCasterAsActor() const
{
    NiPointer<Actor> spblameActor;
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(hBlameActor, spblameActor);
    spblameActor.Release();
    return spblameActor.m_pObject;
}
}   // namespace ns_NonActorMagicCaster_GetCasterAsActor

// @f4 0x140c77510  game/magic/NonActorMagicCaster.cpp:249
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
    virtual void s11();
    virtual void s12();
};


void NonActorMagicCaster_GetCasterObjectReference(__int64 self)
{
    (*(__int64*)((char*)((__int64)(self))));
    ((vc0*)((__int64)(self)))->s12();
    return;
}

// @f4 0x140c77520  game/magic/NonActorMagicCaster.cpp:205
namespace ns_NonActorMagicCaster_SaveGame {
template <int V0, int V1>
class BSUntypedPointerHandle
{
public:
    unsigned int iBits;   // 0x0
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {};


template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(NULL) {}

    T* m_pObject;   // 0x0
};


template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(BSPointerHandle<T>& aHandle, NiPointer<T>& spSmartPointerOut) throw();
};



class MagicItem;

namespace MagicSystem {
enum CannotCastReason : int;
enum CastingSource : int;
}

class MagicCaster
{
public:
    virtual ~MagicCaster();
    virtual void Update(float afDelta);
    virtual void CastSpellImmediate(MagicItem*, bool, TESObjectREFR*, float, bool, float, Actor*);
    virtual MagicTarget* FindTouchTarget();
    virtual void RequestCastImpl();
    virtual bool StartChargeImpl();
    virtual void StartReadyImpl();
    virtual void StartCastImpl();
    virtual void FinishCastImpl();
    virtual void InterruptCastImpl(bool);
    virtual void SpellCast(bool, unsigned int, MagicItem*);
    virtual bool CheckCast(MagicItem*, bool, float*, MagicSystem::CannotCastReason*, bool);
    virtual TESObjectREFR* GetCasterStatsObject() const;
    virtual Actor* GetCasterAsActor() const;
    virtual TESObjectREFR* GetCasterObjectReference(Actor**) const;
    virtual NiNode* GetMagicNode();
    virtual void ClearMagicNode();
    virtual void SetCurrentSpellImpl(MagicItem*);
    virtual void SelectSpellImpl();
    virtual void DeselectSpellImpl();
    virtual void SetSkipCheckCast();
    virtual void SetCastingTimerForCharge();
    virtual MagicSystem::CastingSource GetCastingSource() const;
    virtual bool GetIsDualCasting() const;
    virtual void SetDualCasting(bool);
    virtual void SaveGame(BGSSaveFormBuffer*);   // slot 25

    char pad08[0x40];
};


class NonActorMagicCaster : public ExtraMagicCaster
{
public:
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);

    TESObjectREFR* pCasterObject;        // 0x60
    BSPointerHandle<Actor> hBlameActor;  // 0x68
};

// src: PC_PDB_2019 0x140c77520
void NonActorMagicCaster::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer)
{
    MagicCaster::SaveGame(apSaveGameBuffer);
    apSaveGameBuffer->SaveFormID(pCasterObject, 0);
    BSPointerHandle<Actor> hblameActor = hBlameActor;
    NiPointer<Actor> spblameActor;
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(hblameActor, spblameActor);
    Actor* pblameActor = spblameActor.m_pObject;
    apSaveGameBuffer->SaveFormID(pblameActor, 0);
    if (pblameActor) {
        pblameActor->DecRefCount();
    }
}
}   // namespace ns_NonActorMagicCaster_SaveGame

// @f4 0x140c775b0  game/magic/NonActorMagicCaster.cpp:215
namespace ns_NonActorMagicCaster_LoadGame {
template <int V0, int V1>
class BSUntypedPointerHandle
{
public:
    unsigned int iBits;   // 0x0
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {};

class MagicItem;
class TESForm
{
public:
    static ::TESForm* GetFormByNumericID(unsigned int aiSearchID);
};

class BGSLoadGameBuffer
{
public:
    bool LoadFormID(unsigned int& aiFormID);
    template <class T, class Handle>
    bool LoadFormID(BSPointerHandle<T, Handle>& arhHandle);
};

class BGSLoadFormBuffer : public BGSLoadGameBuffer {};

class MagicTarget;
class NiNode;

namespace MagicSystem {
enum CannotCastReason : int;
enum CastingSource : int;
enum CastingType { CONSTANT_EFFECT, FIRE_AND_FORGET, CONCENTRATION, CASTING_COUNT };

enum Delivery { SELF, TOUCH, AIMED, TARGET_ACTOR, TARGET_LOCATION, DELIVERY_COUNT };
}

// MagicItem::GetCastingType, slot 105, and MagicItem::GetDelivery, slot 107.
inline MagicSystem::CastingType GetCastingType(MagicItem* apSpell) { return (*reinterpret_cast<MagicSystem::CastingType (***)(MagicItem*)>(apSpell))[105](apSpell); }
inline MagicSystem::Delivery GetDelivery(MagicItem* apSpell) { return (*reinterpret_cast<MagicSystem::Delivery (***)(MagicItem*)>(apSpell))[107](apSpell); }

class MagicCaster
{
public:
    virtual ~MagicCaster();
    virtual void Update(float afDelta);
    virtual void CastSpellImmediate(MagicItem*, bool, TESObjectREFR*, float, bool, float, Actor*);
    virtual MagicTarget* FindTouchTarget();
    virtual void RequestCastImpl();
    virtual bool StartChargeImpl();
    virtual void StartReadyImpl();
    virtual void StartCastImpl();
    virtual void FinishCastImpl();
    virtual void InterruptCastImpl(bool);
    virtual void SpellCast(bool, unsigned int, MagicItem*);
    virtual bool CheckCast(MagicItem*, bool, float*, MagicSystem::CannotCastReason*, bool);
    virtual TESObjectREFR* GetCasterStatsObject() const;
    virtual Actor* GetCasterAsActor() const;
    virtual TESObjectREFR* GetCasterObjectReference(Actor**) const;
    virtual NiNode* GetMagicNode();
    virtual void ClearMagicNode();
    virtual void SetCurrentSpellImpl(MagicItem*);
    virtual void SelectSpellImpl();
    virtual void DeselectSpellImpl();
    virtual void SetSkipCheckCast();
    virtual void SetCastingTimerForCharge();
    virtual MagicSystem::CastingSource GetCastingSource() const;
    virtual bool GetIsDualCasting() const;
    virtual void SetDualCasting(bool);
    virtual void SaveGame(BGSSaveFormBuffer*);
    virtual void LoadGame(BGSLoadFormBuffer*);   // slot 26

    char pad08[0x20];
    MagicItem* pCurrentSpell;   // 0x28
    char pad30[0x18];
};

// The MagicCaster base sits at 0x18.
class ExtraMagicCaster : public BSExtraData, public MagicCaster {};

class NonActorMagicCaster : public ExtraMagicCaster
{
public:
    class Manager
    {
    public:
        static Manager& QInstance();
        void Add(TESObjectREFR* apCaster);
    };

    virtual void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);

    TESObjectREFR* pCasterObject;        // 0x60
    BSPointerHandle<Actor> hBlameActor;  // 0x68
};

extern NonActorMagicCaster::Manager* DAT_145a6ab60;   // the Manager singleton

inline NonActorMagicCaster::Manager& NonActorMagicCaster::Manager::QInstance() { return *DAT_145a6ab60; }

// src: PC_PDB_2019 0x140c775b0
void NonActorMagicCaster::LoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
{
    MagicCaster::LoadGame(apLoadGameBuffer);
    unsigned int iformID = 0;
    apLoadGameBuffer->LoadFormID(iformID);
    pCasterObject = dynamic_cast<TESObjectREFR*>(TESForm::GetFormByNumericID(iformID));
    apLoadGameBuffer->LoadFormID(hBlameActor);
    MagicItem* pspell = pCurrentSpell;
    if (pspell && GetDelivery(pspell) == MagicSystem::AIMED && GetCastingType(pspell) == MagicSystem::CONCENTRATION && GetCasterStatsObject()) {
        Manager::QInstance().Add(GetCasterStatsObject());
    }
}
}   // namespace ns_NonActorMagicCaster_LoadGame

// @f4 0x140c77680  game/magic/NonActorMagicCaster.cpp:229
// addr: 0x140c77680
// src: PC_PDB_2019 0x140c77680
// src: public symbol name, PC_PDB_2019 0x140c77680

// NiNode
class LocalNiNode;

// BSFixedString
struct LocalBSFixedString
{
    const char* pData;
};

// NiAVObject
class LocalNiAVObject
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual LocalNiNode* IsNode();
};

// BSUtilities::GetObjectByName
LocalNiAVObject* BSUtilities_GetObjectByName(LocalNiAVObject* apRoot, const LocalBSFixedString& arName, bool abTestScenegraph, bool abDefer);

// TESObjectREFR
class LocalTESObjectREFR
{
public:
    // virtual at table offset 0x460
    LocalNiAVObject* Get3D()
    {
        typedef LocalNiAVObject* (*Get3DFn)(LocalTESObjectREFR*);
        return ((Get3DFn)vtbl[140])(this);
    }

    void** vtbl;
};

// name of the magic node
extern LocalBSFixedString FixedStrings_strProjectileNode;

// NonActorMagicCaster
class LocalNonActorMagicCaster
{
public:
    char pad00[0x48];
    LocalTESObjectREFR* pCasterObject;

    // GetMagicNode
    LocalNiNode* NonActorMagicCaster_GetMagicNode();
};

LocalNiNode* LocalNonActorMagicCaster::NonActorMagicCaster_GetMagicNode()
{
    if (pCasterObject && pCasterObject->Get3D())
    {
        bool bTest = true;
        LocalNiAVObject* pObj = BSUtilities_GetObjectByName(pCasterObject->Get3D(), FixedStrings_strProjectileNode, bTest, bTest);
        if (pObj)
            return pObj->IsNode();
    }
    return 0;
}

// @f4 0x140c776f0  game/magic/NonActorMagicCaster.cpp:73
namespace ns_NonActorMagicCaster_Manager_ctor {
// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_ctor(void* allocator);

// An array on the heap.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSTArray {
    BSTArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Makes the one object of a class reachable through a global.  src: modding community (Buffout 4 PDB, name); layout src:
// reasoned
template <class T, T** Instance>
struct BSTSingletonSDM {
    BSTSingletonSDM() { *Instance = static_cast<T*>(this); }
};

namespace NonActorMagicCaster {

class Manager;
// The one Manager.  src: reasoned (.data)
extern Manager* BSTSingletonSDMBase_pinstanceS_NonActorMagicCaster;

// Keeps the magic casters of objects that are not actors.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class Manager : public BSTSingletonSDM<Manager, &BSTSingletonSDMBase_pinstanceS_NonActorMagicCaster> {
public:
    Manager();

    uint64_t unknown00;
    BSTArray casters;
};

// src: modding community (Buffout 4 PDB)
Manager::Manager()
{
}
}
}   // namespace ns_NonActorMagicCaster_Manager_ctor

// @f4 0x140c77ad0  game/magic/NonActorMagicCaster.cpp:167
class MagicItem;

namespace MagicSystem {
enum CannotCastReason : int;
}



class NonActorMagicCaster : public ExtraMagicCaster
{
public:
protected:
    virtual TESObjectREFR* GetCasterStatsObject() const;

    TESObjectREFR* pCasterObject;   // 0x60
};

// src: PC_PDB_2019 0x140c77ad0
TESObjectREFR* NonActorMagicCaster::GetCasterStatsObject() const
{
    return pCasterObject;
}

// @f4 0x140c77ae0  game/magic/NonActorMagicCaster.cpp:198
namespace ns_NonActorMagicCaster_FinishCastImpl {
class MagicItem;

namespace MagicSystem {
enum CannotCastReason : int;
}



class NonActorMagicCaster : public ExtraMagicCaster
{
public:
    class Manager
    {
    public:
        static Manager& QInstance();
        void Remove(TESObjectREFR* apCaster);
    };

protected:
    virtual void FinishCastImpl();
};

extern NonActorMagicCaster::Manager* DAT_145a6ab60;   // the Manager singleton

inline NonActorMagicCaster::Manager& NonActorMagicCaster::Manager::QInstance() { return *DAT_145a6ab60; }

// src: PC_PDB_2019 0x140c77ae0
void NonActorMagicCaster::FinishCastImpl()
{
    Manager::QInstance().Remove(GetCasterStatsObject());
}
}   // namespace ns_NonActorMagicCaster_FinishCastImpl

// @f4 0x140c77b10  game/magic/NonActorMagicCaster.cpp:43
struct Vtbl {
    uint8_t unk00[0x348];
    int (__fastcall* fn348)(void* self);
    uint8_t unk350[0x8];
    int (__fastcall* fn358)(void* self);
};

struct Obj {
    Vtbl* vtable;
};

extern "C" bool SpellRequiresUpdate(Obj* self)
{
    if (self->vtable->fn358(self) == 2) {
        if (self->vtable->fn348(self) == 2) {
            return true;
        }
    }
    return false;
}

// @f4 0x140c77d50  bsmain/BSQueuedResourceCollection.h:216
namespace ns_NonActorMagicCaster_lambda_05b114fb_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool NonActorMagicCaster_lambda_05b114fb_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_NonActorMagicCaster_lambda_05b114fb_operator_call

// @f4 0x140c77dd0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_NonActorMagicCaster_lambda_1bd1d248_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool NonActorMagicCaster_lambda_1bd1d248_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_NonActorMagicCaster_lambda_1bd1d248_operator_call

// @f4 0x140c77e50  bsmain/BSQueuedResourceCollection.h:216
namespace ns_NonActorMagicCaster_lambda_b587ea4e_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool NonActorMagicCaster_lambda_b587ea4e_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_NonActorMagicCaster_lambda_b587ea4e_operator_call

// @f4 0x140c77ee0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_NonActorMagicCaster_lambda_b5409008_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool NonActorMagicCaster_lambda_b5409008_operator_call(void* context, ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_NonActorMagicCaster_lambda_b5409008_operator_call

// @f4 0x140c77f30  bsmain/BSQueuedResourceCollection.h:251
namespace ns_NonActorMagicCaster_lambda_b5409008_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool NonActorMagicCaster_lambda_b5409008_helper_func_cdecl(ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_NonActorMagicCaster_lambda_b5409008_helper_func_cdecl

// @f4 0x140c77fb0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_NonActorMagicCaster_lambda_93dd8150_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool NonActorMagicCaster_lambda_93dd8150_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_NonActorMagicCaster_lambda_93dd8150_operator_call

// @f4 0x140c77fd0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_NonActorMagicCaster_lambda_93dd8150_helper_func_cdecl {
struct EventSource;
struct EventSink;

extern EventSource* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool NonActorMagicCaster_lambda_93dd8150_helper_func_cdecl(EventSink* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_NonActorMagicCaster_lambda_93dd8150_helper_func_cdecl

// @f4 0x140c78020  bsmain/BSQueuedResourceCollection.h:251
namespace ns_NonActorMagicCaster_lambda_792b6fa5_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool NonActorMagicCaster_lambda_792b6fa5_operator_call(void* context, ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_NonActorMagicCaster_lambda_792b6fa5_operator_call

// @f4 0x140c78070  bsmain/BSQueuedResourceCollection.h:251
namespace ns_NonActorMagicCaster_lambda_792b6fa5_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool NonActorMagicCaster_lambda_792b6fa5_helper_func_cdecl(ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_NonActorMagicCaster_lambda_792b6fa5_helper_func_cdecl

// @f4 0x140c78150  bscore/BSTArray.h:614
namespace ns_BSTArray_ConditionalRemove_lambda_ada12217 {
struct FormIDArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t* begin() { return size == 0 ? 0 : static_cast<uint32_t*>(data); }
    uint32_t* end() { return size == 0 ? 0 : static_cast<uint32_t*>(data) + size; }
};

class FormIDArrayIterator
{
public:
    FormIDArrayIterator(uint32_t* ptr) : ptr(ptr) {}
    FormIDArrayIterator(FormIDArray& array) : ptr(array.end()) {}
    ~FormIDArrayIterator() {}

    bool operator!=(const FormIDArrayIterator& other) const { return ptr != other.ptr; }
    FormIDArrayIterator& operator++()
    {
        ++ptr;
        return *this;
    }

    uint32_t* ptr;
};

int NonActorMagicCaster_lambda_ada12217_operator_call(void* context, uint32_t* item, int flags);

// src: reasoned name (visits each element until the visitor stops returning 1)
void VisitArrayElements(FormIDArray* items, void* aFunctor)
{
    FormIDArrayIterator it = items->begin();
    int result = 1;
    for (; it != FormIDArrayIterator(*items) && result == 1; ++it) {
        result = NonActorMagicCaster_lambda_ada12217_operator_call(aFunctor, it.ptr, 0);
    }
}
}   // namespace ns_BSTArray_ConditionalRemove_lambda_ada12217

// @f4 0x142a97450  bscore/bscoremath.h:47
namespace ns_init_DEG_15_NonActorMagicCaster {
extern float DEG_1_NonActorMagicCaster;
extern float real_41700000;
extern float DEG_15_NonActorMagicCaster;

void init_DEG_15_NonActorMagicCaster()
{
	DEG_15_NonActorMagicCaster = real_41700000 * DEG_1_NonActorMagicCaster;
}
}   // namespace ns_init_DEG_15_NonActorMagicCaster

// @f4 0x142a97470  bscore/bscoremath.h:44
namespace ns_init_DEG_1_NonActorMagicCaster {
extern float DEG_TO_RAD_NonActorMagicCaster;
extern float DEG_1_NonActorMagicCaster;

void init_DEG_1_NonActorMagicCaster()
{
    DEG_1_NonActorMagicCaster = DEG_TO_RAD_NonActorMagicCaster;
}
}   // namespace ns_init_DEG_1_NonActorMagicCaster

// @f4 0x142a97490  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_NonActorMagicCaster[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_NonActorMagicCaster()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_NonActorMagicCaster, 0);
}

// @f4 0x142a974a0  game/magic/NonActorMagicCaster.cpp:66
extern int ListDataLock_uiLockCount;

void init_ListDataLock()
{
    ListDataLock_uiLockCount = 0;
}

// @f4 0x142a974b0  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_NonActorMagicCaster {
extern float fHk2BSScaleSC_NonActorMagicCaster;
extern float fBS2HkScaleSC_NonActorMagicCaster;

float init_bhkConvert_fBS2HkScaleSC_NonActorMagicCaster()
{
    fBS2HkScaleSC_NonActorMagicCaster = 1.0f / fHk2BSScaleSC_NonActorMagicCaster;
    return 1.0f / fHk2BSScaleSC_NonActorMagicCaster;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_NonActorMagicCaster

// @f4 0x142a974d0  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_NonActorMagicCaster {
extern float DEG_15_NonActorMagicCaster;
extern float fMaxAngleToConsiderForwardC_NonActorMagicCaster;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_NonActorMagicCaster()
{
    fMaxAngleToConsiderForwardC_NonActorMagicCaster = DEG_15_NonActorMagicCaster;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_NonActorMagicCaster

// @f4 0x142a974f0  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_NonActorMagicCaster {
extern float DEG_1_NonActorMagicCaster;
extern float fSmallAngleS_NonActorMagicCaster;

void init_Movement_Constants_fSmallAngleS_NonActorMagicCaster()
{
    fSmallAngleS_NonActorMagicCaster = DEG_1_NonActorMagicCaster;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_NonActorMagicCaster

// @f4 0x142a97510  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_NonActorMagicCaster {
extern float DEG_1_NonActorMagicCaster;
extern float fSmallAngleSpeedS_NonActorMagicCaster;

void init_Movement_Constants_fSmallAngleSpeedS_NonActorMagicCaster()
{
    fSmallAngleSpeedS_NonActorMagicCaster = DEG_1_NonActorMagicCaster;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_NonActorMagicCaster

// @f4 0x142a97530  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_NonActorMagicCaster {
extern float fBS2HkScaleSC_NonActorMagicCaster;
extern float vBS2HkScaleSC_NonActorMagicCaster;
extern float vBS2HkScaleSC_m128_f32_1_NonActorMagicCaster;
extern float vBS2HkScaleSC_m128_f32_2_NonActorMagicCaster;

void init_bhkConvert_vBS2HkScaleSC_NonActorMagicCaster()
{
	vBS2HkScaleSC_NonActorMagicCaster = fBS2HkScaleSC_NonActorMagicCaster;
	vBS2HkScaleSC_m128_f32_1_NonActorMagicCaster = fBS2HkScaleSC_NonActorMagicCaster;
	vBS2HkScaleSC_m128_f32_2_NonActorMagicCaster = fBS2HkScaleSC_NonActorMagicCaster;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_NonActorMagicCaster

// @f4 0x142a97560  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_NonActorMagicCaster {
extern const float fHk2BSScaleSC_NonActorMagicCaster;
extern float vHk2BSScaleSC_NonActorMagicCaster;
extern float vHk2BSScaleSC_m128_f32_1_NonActorMagicCaster;
extern float vHk2BSScaleSC_m128_f32_2_NonActorMagicCaster;

// Static initializer: sets three global floats to the same constant.
void init_bhkConvert_vHk2BSScaleSC_NonActorMagicCaster()
{
    vHk2BSScaleSC_NonActorMagicCaster = fHk2BSScaleSC_NonActorMagicCaster;
    vHk2BSScaleSC_m128_f32_1_NonActorMagicCaster = fHk2BSScaleSC_NonActorMagicCaster;
    vHk2BSScaleSC_m128_f32_2_NonActorMagicCaster = fHk2BSScaleSC_NonActorMagicCaster;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_NonActorMagicCaster

// @f4 0x142bd5950
// The handle table: 0x200000 entries ending at 0x1458cd038.
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[0x200000];

// At exit: release every entry of the handle table, last to first.
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_NonActorMagicCaster()
{
    int32_t i = 0x200000 - 1;
    HandleEntry* entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject + 0x200000;
    for (; i >= 0; --i)
    {
        --entry;
        HandleRefObject* object = entry->object;
        if (object != NULL && (_InterlockedDecrement(&object->refCount) & 0x3ff) == 0)
        {
            object->DeleteThis();
        }
    }
}
