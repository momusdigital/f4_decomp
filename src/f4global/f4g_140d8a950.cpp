#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSExtraData.h"
#include "NiPoint3.h"
#include "MemoryManager.h"
#include "Setting.h"
#include "NiRefObject.h"
#include "CHUNK_ID.h"
#include "ENUM_FORM_ID.h"
#include "BSTEventSink.h"
#include "IAnimationGraphManagerHolder.h"
#include "IKeywordFormBase.h"
#include "ActorValueOwner.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <math.h>
#include "NiPointer.h"

// src: PC_PDB_2019 0x140003110: the engine's global release over its memory manager.
inline void operator delete(void* apPtr)
{
    MemoryManager::Instance().Deallocate(apPtr, false);
}

// src: PC_PDB_2019 0x140d70ba0 (function name, the parameters abFlag, abForceGreet and apTopicInfo, the locals spfurniture and spmount)
// src: PDB 1.10.155 (class, struct, member, method, parameter and enumeration names, bases, layouts, virtual slots
// and template arguments of the stand-in types; template parameter names (T0, I0, ...) are ours; bytes no
// member names are gaps named by their offset; TESObjectREFR and Actor are private stand-ins (flag-only) because
// the kit headers carry no virtual list)

enum ACTOR_LIFE_STATE;
enum ACTOR_LOS_LOCATION;
class AIProcess;
class ActiveEffectList;
class Actor;
struct ActorCPMEvent;
class ActorCause;
struct ActorMotionFeedbackData;
struct ActorMotionFeedbackOutput;
class ActorValueInfo;
class AlchemyItem;
class BGSAnimationSequencer;
struct BGSBehaviorRootData;
class BGSDecalGroup;
class BGSDialogueBranch;
class BGSEquipIndex;
class BGSEquipSlot;
class BGSKeyword;
// src: PC_PDB_2019 0x141b10930, 0x141b10bf0 (LockForRead, UnlockRead); src: PDB 1.10.155 (its members): a private
// stand-in because the shared header declares no lock methods
class BSReadWriteLock
{
public:
    void LockForRead();
    void UnlockRead();

    unsigned int uiWriterThread;
    unsigned int uiLock;
};

class BGSLoadFormBuffer;
class BGSLocation;
class BGSObjectInstance;
class BGSOutfit;
class BGSSaveFormBuffer;
class BGSScene;
enum BIPED_OBJECT;
struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
class BSAnimationGraphManager;
struct BSAnimationUpdateData;
enum BSEventNotifyControl;
class BSFaceGenNiNode;
class BSFixedString;
struct BSMovementDataChangedEvent;
class BSPathingLocation;
class BSPathingRequest;
struct BSSubGraphActivationUpdate;
class BSTransformDeltaEvent;
class BShkbAnimationGraph;
class BipedAnim;
class CombatController;
class CombatGroup;
class DialogueResponse;
class Explosion;
class ExtraDataList;
class HandleManager;
class IMovementParameters;
class INISettingCollection;
enum IO_TASK_PRIORITY;
enum ITEM_REMOVE_REASON;
class MagicCaster;
class MagicItem;
class MagicTarget;
class MovementControllerNPC;
class MovementMessageActorCollision;
class MovementMessageNewPath;
class MovementMessageUpdateRequestImmediate;
class NiAVObject;
class NiNode;
class NiPoint3;
class NiPoint3A;
class NiTransform;
enum POWER_ATTACK_TYPE;
class PackageLocation;
class PerkEntryVisitor;
class Projectile;
enum RESET_3D_FLAGS;
enum SIT_SLEEP_STATE;
class TBO_InstanceData;
class TESActorBase;
class TESBoundObject;
class TESContainer;
class TESFaction;
class TESForm;
class TESModel;
class TESObjectCELL;
class TESObjectREFR;
class TESObjectWEAP;
class TESPackage;
class TESRace;
class TESTopicInfo;
class TargetEntry;
class TrapData;
class TrapEntry;
class bhkCharacterController;
class bhkCharacterMoveFinishEvent;
class bhkCharacterStateChangeEvent;
class bhkNonSupportContactEvent;
class hkVector4f;
struct hknpBodyId;
namespace ActorValueEvents
{
    struct ActorValueChangedEvent;
}
namespace BGSInventoryListEvent
{
    struct Event;
}
namespace MagicSystem
{
    enum CannotCastReason;
    enum CastingSource;
}
namespace Movement
{
    struct MaxSpeeds;
}
namespace PerkValueEvents
{
    struct PerkEntryUpdatedEvent;
    struct PerkValueChangedEvent;
}
template <class T0> class BGSObjectInstanceT;
template <class T0, class TSecond> class BSPointerHandle;
template <class T0, class TSecond> class BSPointerHandleManagerInterface;
template <class T0> class BSPointerHandleSmartPointer;
template <class T0> class BSScrapArray;
template <int I0> class BSStaticStringT;
template <class T0> class BSTEventSource;
template <class T0, int I1> class BSTSmallArray;
template <class T0, template <class> class TSecond> class BSTSmartPointer;
template <class T0> struct BSTSmartPointerIntrusiveRefCount;
template <int I0, int I1> class BSUntypedPointerHandle;
template <class T0> class SettingT;
class IMovementState;
class MovementHandlerOutputDataSmallDelta;
class MovementTweenerOutputData;

// src: PDB 1.10.155 (enumerator, with its value)
enum MEM_CONTEXT
{
    MC_AI_DIALOGUE = 0x72
};

// etMemContextS (src: PDB 1.10.155), the thread's present memory context; a thread-local the shared map does not name
// DAT_146a8c9c0 is declared by the shared Setting header (src: PDB 1.10.155)

// src: PDB 1.10.155 (member, the constructor, the destructor, Enter, Leave and their parameters)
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
        iOldMemContext = static_cast<MEM_CONTEXT>(DAT_146a8c9c0);
        DAT_146a8c9c0 = memContext;
    }
    void Leave() { DAT_146a8c9c0 = iOldMemContext; }

private:
    MEM_CONTEXT iOldMemContext;
};

// src: PDB 1.10.155 (IncRef and DecRef)
struct BSIntrusiveRefCounted
{
    unsigned int IncRef() { return _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    unsigned int DecRef() { return _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)); }

    unsigned int uiRefCount;
};

// src: PDB 1.10.155 (Acquire and Release with their parameter)
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static T* Acquire(T* apPtr)
    {
        if (apPtr) const_cast<BSIntrusiveRefCounted*>(static_cast<const BSIntrusiveRefCounted*>(apPtr))->IncRef();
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
    ~BSTSmartPointer() { RefCountPolicy<T>::Release(pPtr); }

    const BSTSmartPointer& operator=(const BSTSmartPointer& arspOther)
    {
        if (arspOther.pPtr != pPtr)
        {
            T* pOldPtr = pPtr;
            pPtr = arspOther.pPtr;
            RefCountPolicy<T>::Acquire(pPtr);
            RefCountPolicy<T>::Release(pOldPtr);
        }
        return *this;
    }

    T* GetPtr() const { return pPtr; }
    T* operator->() const { return pPtr; }

    T* pPtr;
};

// src: PDB 1.10.155 (class BSTArray over the kit's allocator and base: the constructor, the destructor and Clear with its parameter)
template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    BSTArray() {}
    ~BSTArray() { Clear(true); }

    void Clear(bool abFreeMemory)
    {
        T* pElement = static_cast<T*>(this->QBuffer());
        if (pElement)
        {
            const unsigned int uiCount = size;
            for (unsigned int uiElement = 0; uiElement < uiCount; ++uiElement)
            {
                pElement->~T();
                ++pElement;
            }
            if (abFreeMemory) this->Deallocate();
            size = 0;
        }
    }
};

// src: PDB 1.10.155 (class BGSInventoryItem, nested class Stack: base, members spNextStack, spExtra, uiCount and usFlags; the size, 0x28)
class BGSInventoryItem
{
public:
    class Stack : public BSIntrusiveRefCounted
    {
    public:
        virtual ~Stack();

        BSTSmartPointer<Stack, BSTSmartPointerIntrusiveRefCount> spNextStack;   // 10
        BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> spExtra;   // 18
        unsigned int uiCount;   // 20
        unsigned short usFlags;   // 24
        uint8_t unknown026[0x2];
    };

    const Stack* GetStackAt(unsigned int auiIndex) const;
    TBO_InstanceData* GetInstanceData(unsigned int auiIndex) const;

    TESBoundObject* pObject;   // 00
    BSTSmartPointer<Stack, BSTSmartPointerIntrusiveRefCount> spStackData;   // 08
};


// src: PDB 1.10.155 (members, the size, 0x58)
template <class TEvent>
class BSTEventSource
{
public:
    BSSpinLock mLock;
    BSTArray<BSTEventSink<TEvent>*, BSTArrayHeapAllocator> pSinksA;
    BSTArray<BSTEventSink<TEvent>*, BSTArrayHeapAllocator> pPendingRegistersA;
    BSTArray<BSTEventSink<TEvent>*, BSTArrayHeapAllocator> pPendingUnregistersA;
    unsigned char cNotifying;
};

namespace BSStringPool
{
    class Entry;
}

// src: PDB 1.10.155 (members, the constructors, the destructor, the assignment)
class BSFixedString
{
public:
    BSFixedString();
    BSFixedString(const char* apString);
    ~BSFixedString();

    BSFixedString& operator=(const BSFixedString& arString);

    BSStringPool::Entry* pData;
};

// src: PDB 1.10.155 (member, the size, 0x18)
struct MovementHandlerOutputDataLargeDelta
{
    BSTArray<BSFixedString, BSTArrayHeapAllocator> EventsA;
};

class TESWorldSpace;
struct MovementMessage;
struct OptWarpToMessage;

// src: PDB 1.10.155 (the destructor)
class IMovementInterface
{
public:
    virtual ~IMovementInterface();
};

// src: PDB 1.10.155 (the destructor)
class IMovementControllerRegisterInterface : public IMovementInterface
{
public:
    virtual ~IMovementControllerRegisterInterface();
};

// src: PDB 1.10.155 (base, size, the virtual functions up to PostUpdateSmallDelta)
class MovementControllerAI : public IMovementControllerRegisterInterface, public BSIntrusiveRefCounted
{
public:
    virtual ~MovementControllerAI();
    virtual bool RegisterInterface(const BSFixedString& arName, IMovementInterface& arInterface);
    virtual IMovementInterface* GetInterface(const BSFixedString& arName);
    virtual const IMovementInterface* GetInterface(const BSFixedString& arName) const;
    virtual void UnregisterInterface(const BSFixedString& arName);
    virtual const IMovementState& QCurrentState() const;
    virtual void Init();
    virtual void UpdateSmallDelta(float afDelta, MovementHandlerOutputDataSmallDelta& arOutputData, MovementTweenerOutputData& arTweenerData);
    virtual void UpdateLargeDelta(float afTime, MovementHandlerOutputDataLargeDelta& aRetData);
    virtual void PreUpdateSmallDelta();
    virtual void PostUpdateSmallDelta();

    unsigned char unknown010[0x110];
};

// src: PDB 1.10.155 (base, the destructor)
class IMovementMessageInterface : public IMovementInterface
{
public:
    virtual ~IMovementMessageInterface();
};

// src: PDB 1.10.155 (base, the destructor)
class IMovementMotionDrivenControl : public IMovementInterface
{
public:
    virtual ~IMovementMotionDrivenControl();
};

// src: PDB 1.10.155 (base, the destructor)
class IMovementSelectIdle : public IMovementInterface
{
public:
    virtual ~IMovementSelectIdle();
};

// src: PDB 1.10.155 (base, the destructor)
class IMovementDirectControl : public IMovementInterface
{
public:
    virtual ~IMovementDirectControl();
};

// src: PDB 1.10.155 (base, the destructor)
class IMovementPlannerDirectControl : public IMovementInterface
{
public:
    virtual ~IMovementPlannerDirectControl();
};

// src: PDB 1.10.155 (base, the destructor)
class IMovementQueryAnimDeltas : public IMovementInterface
{
public:
    virtual ~IMovementQueryAnimDeltas();
};

// src: PDB 1.10.155 (bases, size, members, the destructor, GetControlsDriven)
class MovementControllerNPC : public MovementControllerAI, public IMovementMessageInterface, public IMovementMotionDrivenControl, public IMovementSelectIdle, public IMovementDirectControl, public IMovementPlannerDirectControl, public IMovementQueryAnimDeltas
{
public:
    virtual ~MovementControllerNPC();
    bool GetControlsDriven() const;
    void SetSprinting(bool abSprinting);

    BSSpinLock MessageLock;
    BSTArray<BSTSmartPointer<MovementMessage, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator> spMessagesA;
    BSTArray<OptWarpToMessage, BSTArrayHeapAllocator> WarpToMessagesA;
    unsigned char unknown188[0x20];
};

// src: PDB 1.10.155 (QueueLowMovementMessage with its parameter)
class ProcessLists
{
public:
    void QueueLowMovementMessage(Actor& arActor);
};

// The ProcessLists instance pointer, read at its use (src: PDB 1.10.155: pinstanceS in QInstancePtr)
extern ProcessLists* DAT_1458cee98;

// src: PDB 1.10.155 (struct, members Angle, Location and pObjectReference; the size, 0x30)
struct OBJ_REFR
{
    uint8_t unknown000[0x20];
    TESBoundObject* pObjectReference;   // 20
    uint8_t unknown028[0x8];
};

class BGSLoadFormBuffer;
class BGSPreviewTransform;
class BGSSaveFormBuffer;
class BGSSoundTagComponent;
class BSFixedString;
class TESFile;
struct FORM;
struct FORM_GROUP;
namespace BGSMod { namespace Template { class Items; } }
template <class TScatterKey, class TScatterValue> struct BSTDefaultScatterTable;
template <class TMapKey, class TMapValue, template <class, class> class TMapAllocator> class BSTHashMap;

// src: PDB 1.10.155 (the destructor, virtual slots 1 to 6 (overload groups in descending slot order), the size, 0x8)
class BaseFormComponent
{
public:
    virtual ~BaseFormComponent();
    virtual unsigned int GetFormComponentType() const;
    virtual void InitializeDataComponent() = 0;
    virtual void ClearDataComponent() = 0;
    virtual void InitComponent(TESForm*);
    virtual void CopyComponent(BaseFormComponent*);
    virtual void CopyComponent(BaseFormComponent*, TESForm*);
};

// src: PDB 1.10.155 (base, the destructor, the constructors, the copy assignment, virtual slots 7 to 73 (overload groups in descending slot order), the overrides declared, parameter names, static members, the size, 0x20, gaps named by their offset)
class TESForm : public BaseFormComponent
{
public:
    struct AllFormsByEditorID;
    struct InitItemFunctor;

    TESForm(const TESForm&);
    TESForm();
    TESForm& operator=(const TESForm&);

    virtual ~TESForm();
    virtual void InitializeData();
    virtual void ClearData();
    virtual bool Load(TESFile*);
    virtual bool LoadPartial(TESFile*);
    virtual bool LoadEdit(TESFile* apFile);
    virtual TESForm* CreateDuplicateForm(bool abCreateEditorID, BSTHashMap<TESForm*, TESForm*, BSTDefaultScatterTable>* apCopyMap);
    virtual bool AddChange(int aiChangeFlags);
    virtual void RemoveChange(int aiChangeFlags);
    virtual bool FindInFileFast(TESFile*);
    virtual bool CheckSaveGame(BGSSaveFormBuffer*) const;
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);
    virtual void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);
    virtual void InitLoadGame(BGSLoadFormBuffer*);
    virtual void FinishLoadGame(BGSLoadFormBuffer*);
    virtual void Revert(BGSLoadFormBuffer*);
    virtual void InitItemImpl();
    virtual TESFile* GetRevertFile() const;
    void SetHasSpokenFlag(bool abSpoke);
    virtual TESFile* GetDescriptionOwnerFile() const;
    virtual ENUM_FORM_ID GetSavedFormType() const;
    virtual void GetFormDetailedString(char* apDest, unsigned int auiSize) const;
    virtual bool GetKnown() const;
    virtual bool GetRandomAnim() const;
    virtual bool GetPlayable(const TBO_InstanceData*) const;
    virtual bool IsHeadingMarker() const;
    virtual bool IsHeadtrackMarker() const;
    virtual bool GetDangerous() const;
    virtual bool QHasCurrents() const;
    virtual bool GetObstacle() const;
    virtual bool QIsLODLandObject() const;
    virtual bool GetOnLocalMap() const;
    virtual bool GetMustUpdate() const;
    virtual void SetOnLocalMap(bool abVal);
    virtual bool GetIgnoredBySandbox() const;
    virtual void SetDelete(bool abDeleted);
    virtual void SetAltered(bool abAltered);
    virtual void SaveObjectBound();
    virtual void LoadObjectBound(TESFile*);
    virtual void SavePreviewTransform(CHUNK_ID);
    virtual void LoadPreviewTransform(TESFile*);
    virtual bool IsBoundObject() const;
    virtual bool IsObject() const;
    virtual bool IsMagicItem() const;
    virtual bool IsWater() const;
    virtual TESObjectREFR* IsReference();
    virtual const TESObjectREFR* IsReference() const;
    virtual unsigned int GetRefCount() const;
    virtual const char* GetTextForParsedSubTag(const BSFixedString& aSubTag) const;
    virtual void Copy(TESForm* apCopy);
    virtual bool BelongsInGroup(FORM*, bool, bool);
    virtual void CreateGroupData(FORM* apOutGroupFORM, FORM_GROUP* apParentGroup);
    virtual unsigned int GetFormEditorIDLength() const;
    virtual const char* GetFormEditorID() const;
    virtual bool SetFormEditorID(const char*);
    virtual bool IsParentForm();
    virtual bool IsParentFormTree();
    virtual bool IsFormTypeChild(unsigned char);
    virtual bool LoopingActivate(TESObjectREFR* apItemActivated, TESObjectREFR* apActionRef);
    virtual bool Activate(TESObjectREFR*, TESObjectREFR*, TESBoundObject*, int);
    virtual void SetFormID(unsigned int aiID, bool abUpdateFile);
    virtual const char* GetObjectTypeName() const;
    virtual bool QAvailableInGame() const;
    virtual BGSMod::Template::Items* GetObjectTemplate();
    virtual BGSPreviewTransform* GetPreviewTransform();
    virtual BGSSoundTagComponent* GetSoundTagComponent();
    virtual unsigned int GetFilledSlots() const;
    virtual unsigned int GetFilledSlotsImpl() const;
    virtual float GetDesirability(TBO_InstanceData*, const TESForm*) const;
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();

    static TESForm::InitItemFunctor InitItemFunc;
    static bool bFormIDsBashed;
    static BSReadWriteLock AllFormsMapLock;
    static BSTHashMap<unsigned int, TESForm*, BSTDefaultScatterTable>* pAllForms;
    static BSReadWriteLock AllFormsEditorIDMapLock;
    static TESForm::AllFormsByEditorID* pAllFormsByEditorID;
    static unsigned int iTotalFormCount;
    static const unsigned int uiTypeID;
    static void* pFormBuffer;
    static unsigned int iBufferSize;
    static bool bOptimizingESM;

    unsigned char unknown008[0x18];
};

// src: PDB 1.10.155 (base over the shared NiRefObject, IncRefCount, DecRefCount and QHandleEntryIndex): the low ten bits
// of the count are the references, the bits from eleven up the object's handle entry; a private stand-in because the
// shared header declares no QHandleEntryIndex
class BSHandleRefObject : public NiRefObject
{
public:
    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount)); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3ff) == 0)
            DeleteThis();
    }
    unsigned int QHandleEntryIndex() const { return m_uiRefCount >> 11; }
};

// src: PDB 1.10.155 (the class template: its member, IsBitwiseNull, QIndex and QAge); the bodies as the game's own copies
// of the 21 / 5 instance (0x14000aec0, 0x14000aff0, 0x14000afb0) have them
template <int iIndexBits, int iAgeBits>
class BSUntypedPointerHandle
{
public:
    bool IsBitwiseNull() const { return iBits == 0; }
    unsigned int QIndex() const { return iBits & ((1 << iIndexBits) - 1); }
    unsigned int QAge() const { return iBits & (((1 << iAgeBits) - 1) << iIndexBits); }

    unsigned int iBits;
};

// src: PDB 1.10.155 (the class template and its base)
template <class T, class TUntyped>
class BSPointerHandle : public TUntyped
{
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& ahThat) : TUntyped(ahThat) {}
    BSPointerHandle(const TUntyped& ahThat) : TUntyped(ahThat) {}
};

// src: PDB 1.10.155 (bases, the destructor, the constructors, the copy assignment, virtual slots 74 to 197 (overload groups in descending slot order), the overrides declared, parameter names, static members, the size, 0x110, gaps named by their offset)
class TESObjectREFR : public TESForm, public BSHandleRefObject, public BSTEventSink<BSActiveGraphIfInactiveEvent>, public BSTEventSink<BSAnimationGraphEvent>, public BSTEventSink<BGSInventoryListEvent::Event>, public IAnimationGraphManagerHolder, public IKeywordFormBase, public ActorValueOwner, public BSTEventSource<ActorValueEvents::ActorValueChangedEvent>
{
public:
    struct RemoveItemData;

    TESObjectREFR(BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> aspExtra);
    TESObjectREFR();
    TESObjectREFR(const TESObjectREFR&);
    TESObjectREFR& operator=(const TESObjectREFR&);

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
    virtual NiAVObject* GetFullyLoaded3D() const;
    virtual bool Is3rdPersonVisible() const;
    virtual bool PopulateGraphProjectsToLoad(const NiAVObject* ap3D, BSScrapArray<BSStaticStringT<260> >& arProjectFilenameA) const;
    virtual TESModel* GetTESModel() const;
    virtual TESRace* GetVisualsRace() const;
    virtual void GetPhysicsTransform(NiTransform& arOutTransform) const;
    virtual NiPoint3 GetBoundMin() const;
    virtual NiPoint3 GetBoundMax() const;
    virtual bool GetBehaviorRootNameOverrides(BSScrapArray<BSFixedString>&) const;
    virtual bool GetBehaviorRootNameReplacement(BSFixedString&) const;
    virtual bool GetBehaviorRootData(bool, BSScrapArray<BGSBehaviorRootData>& arBehaviorRootA) const;
    virtual void OnHeadInitialized();
protected:
    virtual bool InitNonNPCAnimation(NiNode& arNodeForAnim);
    virtual bool CheckAndFixSkinAndBoneOrder(NiNode& arNodeToTest);
public:
    virtual void ModifyAnimationUpdateData(BSAnimationUpdateData&);
    virtual bool ShouldSaveAnimationOnUnloading() const;
    virtual bool ShouldSaveAnimationOnSaving() const;
    virtual bool ShouldPerformRevert() const;
    virtual void UpdateAnimation(float afDelta);
    virtual void CollectPickNodes();
    virtual const BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount>& GetBiped() const;
    virtual const BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount>& GetBiped(bool abFirstPerson) const;
    virtual const BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount>& GetCurrentBiped() const;
    virtual void SetBiped(const BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount>& aspBiped);
    virtual void AttachWeapon(const BGSObjectInstanceT<TESObjectWEAP>& arWeapon, BGSEquipIndex aEquipIndex);
    virtual void RemoveWeapon(const BGSObjectInstanceT<TESObjectWEAP>&, BGSEquipIndex, bool);
    virtual void CreateInventoryList(const TESContainer* apContainer);
    virtual void DestroyInventoryList();
    virtual void SetRunsInLow(bool);
    virtual void SetObjectReference(TESBoundObject* apObject);
    virtual void MoveHavok(bool abForceRec);
    virtual void GetLinearVelocity(NiPoint3& arVelocity) const;
    virtual void ApplyMovementDelta(float afTimeDelta, const NiPoint3A& arDelta, const NiPoint3& arAngleDelta);
    virtual void SetActionComplete(bool);
    virtual void SetMovementComplete(bool);
    virtual void Disable();
    virtual void ResetInventory(bool abLeveledOnly);
    virtual NiAVObject* GetCurrent3D() const;
    virtual Explosion* IsExplosion();
    virtual const Explosion* IsExplosion() const;
    virtual Projectile* IsProjectile();
    virtual const Projectile* IsProjectile() const;
    virtual bool OnAddCellPerformQueueReference(TESObjectCELL&) const;
    virtual void DoMoveToHigh();
    virtual void TryMoveToMiddleLow();
    virtual bool TryChangeSkyCellActorsProcessLevel();
    virtual void SetDisplayGeometry(bool);
    virtual void TryUpdateActorLastSeenTime();
    virtual void SaveGameTest();
    virtual TESObjectCELL* GetSaveParentCell() const;
    virtual void SetParentCell(TESObjectCELL* apCell);
    virtual bool IsDead(bool) const;
    virtual bool ProcessInWater(hknpBodyId aBodyId, float afWaterHeight, float afDeltaTime);
    virtual bool ApplyCurrent(float, const hkVector4f&, const hkVector4f&);
    virtual BGSDecalGroup* GetDecalGroup() const;
protected:
    virtual void InitDefaultWornImpl(bool abWeapon, bool abAllowChanges);
public:
    virtual bool HasKeywordHelper(const BGSKeyword* apKeyword, const TBO_InstanceData* apData) const;
    virtual bool HasKeyword(const BGSKeyword* apKeyword, const TBO_InstanceData* apData) const;
    virtual void CollectAllKeywords(BSScrapArray<BGSKeyword const*>& arOutKeywordA, const TBO_InstanceData* apData) const;
    virtual BSEventNotifyControl ProcessEvent(const BGSInventoryListEvent::Event& arEvtC, BSTEventSource<BGSInventoryListEvent::Event>*);
    virtual BSEventNotifyControl ProcessEvent(const BSAnimationGraphEvent& arEvtC, BSTEventSource<BSAnimationGraphEvent>*);
    virtual BSEventNotifyControl ProcessEvent(const BSActiveGraphIfInactiveEvent&, BSTEventSource<BSActiveGraphIfInactiveEvent>*);
    virtual bool ConstructAnimationGraph(BSTSmartPointer<BShkbAnimationGraph, BSTSmartPointerIntrusiveRefCount>& aspAnimGraph);
    virtual bool SetAnimationGraphManagerImpl(const BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount>& arspAnimGraphMgr);
    virtual bool GetAnimationGraphManagerImpl(BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount>& arspAnimGraphMgr) const;

    static SettingT<INISettingCollection> bPrimitivesOn;
    static const unsigned int uiTypeID;
    static TESObjectREFR* pBackgroundLoadingRef;
    static NiAVObject* pBackgroundLoading3D;
    static TESObjectREFR* pPlayerRefr;

    TESTopicInfo* GetTopicInfoForPlayerGreeting();
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetHandle();

    TESObjectCELL* pParentCell;   // 0xb8
    OBJ_REFR data;   // c0
    uint8_t unknown0f0[0x110 - 0xf0];
    TESWorldSpace* GetWorldSpace() const;
};

// src: PDB 1.10.155 (class template, member Flags and GetBit with its parameter)
template <class TFlagValue, class TOwner>
class NiTFlags
{
public:
    bool GetBit(unsigned int auiBit) const { return (Flags & auiBit) != 0; }

    TFlagValue Flags;
};

// src: PDB 1.10.155 (enumeration INTERACTING_STATE, the enumerators the code tests)
enum INTERACTING_STATE
{
    IS_NOT_INTERACTING = 0,
    IS_WAITING_TO_INTERACT = 1,
    IS_INTERACTING = 2,
    IS_WAITING_TO_STOP_INTERACTING = 3
};

namespace EffectArchetypes
{
    enum ArchetypeID;
}

// src: PDB 1.10.155 (base, UpdateLowMovement with its parameter, members at their offsets, the size, 0x490)
class Actor : public TESObjectREFR
{
public:
    virtual void unknown630();
    virtual float unknown638();
    virtual void unknown640();
    virtual void unknown648();
    virtual void unknown650();
    virtual void unknown658();
    virtual void unknown660();
    virtual bool unknown668();
    virtual bool unknown670();
    virtual void unknown678();
    virtual void unknown680();
    virtual void unknown688();
    virtual void unknown690();
    virtual void unknown698();
    virtual void unknown6a0();
    virtual bool unknown6a8();
    virtual void unknown6b0();
    virtual unsigned int unknown6b8();
    virtual void unknown6c0();
    virtual void unknown6c8();
    virtual void unknown6d0();
    virtual void unknown6d8();
    virtual void unknown6e0();
    virtual void unknown6e8();
    virtual void unknown6f0();
    virtual bool unknown6f8();
    virtual void unknown700();
    virtual bool unknown708();
    virtual void unknown710();
    virtual void unknown718();
    virtual void unknown720();
    virtual float unknown728();
    virtual void unknown730();
    virtual void unknown738();
    virtual bool unknown740();
    virtual float unknown748();
    virtual bool unknown750();
    virtual BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > unknown758();
    virtual void unknown760();
    virtual void unknown768();
    virtual void unknown770();
    virtual bool unknown778();
    virtual unsigned int unknown780();
    virtual bool unknown788();
    virtual CombatGroup* unknown790();
    virtual void unknown798();
    virtual bool unknown7a0();
    virtual bool unknown7a8();
    virtual void unknown7b0();
    virtual Actor* unknown7b8();
    virtual void unknown7c0();
    virtual void InitiateGetUpPackage();
    virtual bool SetDialoguewithPlayer(bool abFlag, bool abForceGreet, TESTopicInfo* apTopicInfo);
    void QueueAttachDogObject(ENUM_FORM_ID aeType, NiAVObject* apObject, TESBoundObject* apBound);

    TESPackage* GetCurrentPackage() const;
    bool IsOnMount() const;
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > GetMountHandle() const;
    void ClearPath();
    void InterruptCast(bool abInterrupt);
    void DispelAlteredStates(EffectArchetypes::ArchetypeID aeArchetype);
    bool IsInSittingSleepingState(bool abFlag);
    void SetFaceToArchetypeExpression();
    bool StartGreetingPlayer(TESTopicInfo* apTopicInfo, bool abForceGreet);

    uint8_t unknown110[0x24];
    unsigned int unknown134a : 18;
    unsigned int nInteractingState : 2;
    unsigned int unknown134b : 12;
    uint8_t unknown138[0x2d0 - 0x138];
    NiTFlags<unsigned int, Actor> m_uFlags;   // 2d0
    uint8_t unknown2d4[0x300 - 0x2d4];
    AIProcess* pCurrentProcess;   // 300
    uint8_t unknown308[0x8];
    BGSKeyword* pSpeakingAnimArchType;   // 310
    BSTSmartPointer<MovementControllerNPC, BSTSmartPointerIntrusiveRefCount> spMovementController;   // 318
    uint8_t unknown320[0x8];
    CombatController* pCombatController;   // 328
    uint8_t unknown330[0x490 - 0x330];
};




// src: PDB 1.10.155 (enumeration PTYPE, the enumerator the code tests)
enum PTYPE
{
    PTYPE_ALARM = 0x15
};

// src: PDB 1.10.155 (members iPackFlags and cPackType; the size, 0xc)
struct PACKAGE_DATA
{
    unsigned int iPackFlags;
    char cPackType;
    char cInterruptOverrideType;
    unsigned char ucMaxSpeed;
    uint8_t unknown007;
    unsigned short iFOBehaviorFlags;
    unsigned short iPackageSpecificFlags;
};

// src: PDB 1.10.155 (base TESForm, member PackData; the size, 0xc8)
class TESPackage : public TESForm
{
public:
    PACKAGE_DATA PackData;   // 20
    uint8_t unknown02c[0xc8 - 0x2c];
};

// src: PDB 1.10.155 (class, GetTESPackage; the size, 0x30)
class ActorPackage
{
public:
    TESPackage* GetTESPackage() const { return pPackage; }

    uint8_t unknown000[0x8];
    TESPackage* pPackage;   // 08
    uint8_t unknown010[0x30 - 0x10];
};

// src: PDB 1.10.155 (class AIProcess: GetCurrentFurniture): the shared map bears only a placeholder-kind name at this address
unsigned int* AIProcess_GetCurrentFurnitureHandle(void* apProcess, unsigned int* apOutHandle);

// src: PC_PDB_2019 0x140e3aaf0 (ClearQueueofGreetings); src: PDB 1.10.155 (the members and methods used; the size, 0xe8)
class AIProcess
{
public:
    void ClearQueueofGreetings();
    void SetCurrentRetrieveTarget(TESForm* apForm, Actor* apActor);
    void QueuePlayerActivation(bool abForceGreet, TESTopicInfo* apTopicInfo);
    void SetTalkingtoPC(bool abTalking);
    TESTopicInfo* FUN_140e3ceb0() const;   // AIProcess::GetLastGreeting (src: PDB 1.10.155)
    float GetAwarePlayerTimer() const;
    void ModAwarePlayerTimer(float afTime);
    void SetAwarePlayerTimer(float afTime);
    void FUN_140e3ced0(TESTopicInfo* apTopicInfo);   // AIProcess::SetLastGreeting (src: PDB 1.10.155)
    void ClearDialogHeadTrackTarget(Actor* apActor, bool abClear);
    void SetDialogHeadTrackTarget(Actor* apActor, TESObjectREFR* apTarget);
    bool CheckforNewPackage(Actor* apActor, bool abForce);
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetCurrentFurniture() const
    {
        BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > handle;
        AIProcess_GetCurrentFurnitureHandle(const_cast<AIProcess*>(this), &handle.iBits);
        return handle;
    }

    uint8_t unknown000[0x18];
    ActorPackage CurrentPackage;   // 18
    uint8_t unknown048[0xe8 - 0x48];
};

// src: PDB 1.10.155 (class, ShutdownCombat; the size, 0xc8)
class CombatController
{
public:
    void ShutdownCombat();

    uint8_t unknown000[0xc8];
};

// src: PDB 1.10.155 (class, base TESForm; the size, 0x68)
class TESBoundObject : public TESForm
{
public:
    NiPoint3 FUN_1403250f0() const;   // TESBoundObject::GetBoundMin (src: PDB 1.10.155)
    NiPoint3 FUN_140325130() const;   // TESBoundObject::GetBoundMax (src: PDB 1.10.155)

    uint8_t unknown020[0x48];
};

// src: PC_PDB_2019 0x140315130 (QMustExitToTalk); src: PDB 1.10.155 (class, base TESBoundObject)
class TESFurniture : public TESBoundObject
{
public:
    bool QMustExitToTalk();
};

// src: PDB 1.10.155 (enumeration DIALOGUE_TYPE, the enumerator the code passes)
enum DIALOGUE_TYPE
{
    DT_MISCELLANEOUS = 7
};

// src: PDB 1.10.155 (enumeration DIALOGUE_SUBTYPE, the enumerators the code passes)
enum DIALOGUE_SUBTYPE
{
    DST_MISC_HELLO = 0x58,
    DST_MISC_GREETING = 0x76
};

// src: PDB 1.10.155 (enumeration ACTOR_ACTION_TYPE, the enumerator the code passes)
enum ACTOR_ACTION_TYPE
{
    ACTOR_ACTION_OUTSIDE_DIALOGUE = 2
};

class BGSDialogueBranch;
class BGSKeyword;
class TESQuest;

// src: PDB 1.10.155 (struct QUEST_DATA, member ucPriority; the size, 0x8)
struct QUEST_DATA
{
    float fQuestDelayTime;
    unsigned short usFlags;
    unsigned char ucPriority;
    unsigned char ucQuestType;
};

// src: PDB 1.10.155 (class, member data; the size, 0x2f0)
class TESQuest : public TESForm
{
public:
    uint8_t unknown000[0xf0];
    QUEST_DATA data;   // f0
    uint8_t unknown0f8[0x2f0 - 0xf8];
};

// src: PDB 1.10.155 (class, member pOwnerQuest; the size, 0x78)
class TESTopic : public TESForm
{
public:
    uint8_t unknown020[0x20];
    TESQuest* pOwnerQuest;   // 40
    uint8_t unknown048[0x78 - 0x48];
};

// src: PDB 1.10.155 (class, member pParentTopic; the size, 0x50)
class TESTopicInfo : public TESForm
{
public:
    uint8_t unknown000[0x20];
    TESTopic* pParentTopic;   // 20
    uint8_t unknown028[0x50 - 0x28];
};

// src: PC_PDB_2019 0x1407fa8e0 (GetRunningQuestTopicInfo); src: PDB 1.10.155 (class)
class BGSStoryTeller
{
public:
    TESTopicInfo* GetRunningQuestTopicInfo(DIALOGUE_TYPE aeType, DIALOGUE_SUBTYPE aeSubtype, TESObjectREFR* apRef1, TESObjectREFR* apRef2, TESTopic* apTopic, BGSDialogueBranch* apBranch, BGSKeyword* apKeyword);
};

// src: PC_PDB_2019 0x140ca3110 (GetActorIsInDialogue), 0x140ca29a0 (Initialize); src: PDB 1.10.155 (class)
class MenuTopicManager
{
public:
    TESObjectREFR* GetActorIsInDialogue();
    bool Initialize(TESObjectREFR* apSpeaker, bool abForceGreet, TESTopicInfo* apTopicInfo, bool abLast);
};

// src: PDB 1.10.155 (class, member m_uFlags; the size, 0xe8)
class BGSScene : public TESForm
{
public:
    void EvaluateOutsideActorAction(const TESObjectREFR* apRef, ACTOR_ACTION_TYPE aeAction, bool abForce);

    uint8_t unknown020[0x8];
    NiTFlags<unsigned int, BGSScene> m_uFlags;   // 28
    uint8_t unknown02c[0xe8 - 0x2c];
};

// src: PC_PDB_2019 0x1412b9d30 (CloseMenu); src: PDB 1.10.155 (namespace)
namespace DialogueMenuUtils
{
    void CloseMenu();
}

// src: PDB 1.10.155 (enumeration EffectArchetypes::ArchetypeID, the value the code passes)
namespace EffectArchetypes
{
    enum ArchetypeID
    {
        ARCHETYPE_NONE = -1
    };
}

// src: PC_PDB_2019 0x140eb2070 (AttemptYield); src: PDB 1.10.155 (class, base Actor)
class PlayerCharacter : public Actor
{
public:
    unsigned int AttemptYield(bool abYield);
};

// The singleton instance pointers the code reads, through their placeholders (src: PDB 1.10.155)
extern MenuTopicManager* DAT_1458ceb30;   // MenuTopicManager::QInstancePtr (src: PDB 1.10.155)
extern PlayerCharacter* DAT_145aa4388;   // the player (src: PDB 1.10.155)
extern BGSStoryTeller* DAT_1458d0778;   // BGSStoryTeller::QInstancePtr (src: PDB 1.10.155)
extern const float DAT_14371b510;
extern const float DAT_14371b528;

// src: PDB 1.10.155 (the class template, its nested class Entry: the members, IsValid, QAge and IsInUse); the bodies as
// the game's own copies of the 21 / 5 instance (0x14000af40, 0x14000afc0, 0x14000aee0) have them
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

        unsigned int iHandleEntryBits;          // 00
        NiPointer<BSHandleRefObject> spPointer;  // 08
    };
};

// BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries (src: PDB 1.10.155), the handle table: one
// instance of a class-template static the shared map does not name, read through its placeholder
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry DAT_1438cd030[];

// src: PDB 1.10.155 (the class template, GetSmartPointer in the const-handle overload the code calls, and its parameters);
// GetSmartPointer as the engine's header defines it, with the body of the game's own copy of this instance
// (0x14000ac90; the Actor instance's copy is 0x140023870): the handle's entry gives the object, kept only while the
// entry is in use, of the handle's age, and still names that entry
template <class T, class TManager>
class BSPointerHandleManagerInterface
{
public:
    typedef T ObjectType;
    typedef BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > H;

    static bool GetSmartPointer(const H& aHandle, NiPointer<T>& spSmartPointerOut)
    {
        if (!aHandle.IsBitwiseNull())
        {
            const unsigned int uiEntryIndex = aHandle.QIndex();
            const unsigned int uiEntryAge = aHandle.QAge();
            const BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rentry = DAT_1438cd030[uiEntryIndex];
            spSmartPointerOut = static_cast<T*>(static_cast<BSHandleRefObject*>(rentry.spPointer));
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

// src: PDB 1.10.155 (base, the constructors from a handle and their parameters)
template <class TManagerInterface>
class BSPointerHandleSmartPointer : public NiPointer<typename TManagerInterface::ObjectType>
{
public:
    typedef typename TManagerInterface::ObjectType ObjectType;
    typedef typename TManagerInterface::H H;

    BSPointerHandleSmartPointer(H& ahHandle) { TManagerInterface::GetSmartPointer(ahHandle, *this); }
    BSPointerHandleSmartPointer(const H& ahHandle) { TManagerInterface::GetSmartPointer(ahHandle, *this); }
};

// src: PDB 1.10.155 (Actor::GetCurrentPackage)
inline TESPackage* Actor::GetCurrentPackage() const { return pCurrentProcess->CurrentPackage.GetTESPackage(); }



// src: PDB 1.10.155 (class, the union member v and m_pt; the size, 0x10)
class NiPoint4
{
public:
    struct NiPoint4Struct
    {
        float x;
        float y;
        float z;
        float w;
    };

    NiPoint4() {}
    NiPoint4(const NiPoint4& arRhs) { Set(arRhs.v.x, arRhs.v.y, arRhs.v.z, arRhs.v.w); }

    void Set(float fX, float fY, float fZ, float fW)
    {
        v.x = fX;
        v.y = fY;
        v.z = fZ;
        v.w = fW;
    }

    const NiPoint4& operator=(const NiPoint4& arRhs)
    {
        Set(arRhs.v.x, arRhs.v.y, arRhs.v.z, arRhs.v.w);
        return *this;
    }


    union
    {
        NiPoint4Struct v;
        float m_pt[4];
        __m128 vec;
    };
};

// src: PDB 1.10.155 (class, member m_pEntry and FromEulerAnglesXYZ with its parameters; the size, 0x30)
class NiMatrix3
{
public:
    NiMatrix3(const NiMatrix3& aRhs)
    {
        _mm_store_ps(m_pEntry[0].m_pt, _mm_load_ps(aRhs.m_pEntry[0].m_pt));
        _mm_store_ps(m_pEntry[1].m_pt, _mm_load_ps(aRhs.m_pEntry[1].m_pt));
        _mm_store_ps(m_pEntry[2].m_pt, _mm_load_ps(aRhs.m_pEntry[2].m_pt));
    }

    void FromEulerAnglesXYZ(float afX, float afY, float afZ);


    NiPoint4 m_pEntry[3];   // 00
};

// src: PDB 1.10.155 (class, members m_Rotate, m_Translate and m_fScale; the size, 0x40)
class NiTransform
{
public:
    NiMatrix3 m_Rotate;   // 00
    NiPoint3 m_Translate;   // 30
    float m_fScale;   // 3c
};

// src: PDB 1.10.155 (class, the centre and radius, the default constructor)
class NiBound
{
public:
    NiBound()
    {
        m_kCenter = NiPoint3::ZERO;
        m_iRadiusAsInt = 0;
    }



    NiPoint3 m_kCenter;   // 0x0
    union
    {
        float m_fRadius;      // 0xc
        int m_iRadiusAsInt;   // 0xc
    };
};

class NiCloningProcess;
class NiTimeController;

// src: PDB 1.10.155 (class NiObject: virtual slots 0 to 39, Clone and its parameters; the size, 0x10)
class NiObject : public NiRefObject
{
public:
    virtual ~NiObject();
    virtual void unknown010();
    virtual const NiNode* unknown018() const;
    virtual NiNode* IsNode();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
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
    virtual NiObject* CreateClone(NiCloningProcess& arProcess);
    virtual void unknown0d8();
    virtual void unknown0e0();
    virtual void unknown0e8();
    virtual void unknown0f0();
    virtual void unknown0f8();
    virtual void unknown100();
    virtual void unknown108();
    virtual void unknown110();
    virtual void unknown118();
    virtual void* unknown120();
    virtual void unknown128();
    virtual void unknown130();
    virtual void unknown138();

    NiObject* Clone();
};

class NiExtraData;

// src: PDB 1.10.155 (class, members m_kName, m_spControllers and pExtra, GetExtraData with its parameter; the size, 0x28)
class NiObjectNET : public NiObject
{
public:
    NiExtraData* GetExtraData(const BSFixedString& arName) const;

    BSFixedString m_kName;   // 10
    NiPointer<NiTimeController> m_spControllers;   // 18
    void* pExtra;   // 20
};

// src: PDB 1.10.155 (class, base NiObject, member m_kName; the size, 0x18)
class NiExtraData : public NiObject
{
public:
    BSFixedString m_kName;   // 10
};

// src: PDB 1.10.155 (class, members m_kLocal, m_kWorld, m_kWorldBound and m_kPreviousWorld; virtual slots 40 to 57; the size, 0x120)
class NiAVObject : public NiObjectNET
{
public:
    virtual void unknown140();
    virtual void unknown148();
    virtual void unknown150();
    virtual void unknown158();
    virtual void unknown160();
    virtual void unknown168();
    virtual NiAVObject* unknown170();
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

    uint8_t unknown028[0x8];
    NiTransform m_kLocal;   // 30
    NiTransform m_kWorld;   // 70
    NiBound m_kWorldBound;   // b0
    NiTransform m_kPreviousWorld;   // c0
    uint8_t unknown100[0x120 - 0x100];
};

// src: PDB 1.10.155 (class, AttachChild with its parameters; virtual slot 58; the size, 0x140)
class NiNode : public NiAVObject
{
public:
    virtual void AttachChild(NiAVObject* apChild, bool abFirstChild);

    uint8_t unknown120[0x140 - 0x120];
};

// src: PC_PDB_2019 0x141c93980 (GetObjectByName); src: PDB 1.10.155 (class)
class BSUtilities
{
public:
    static NiAVObject* GetObjectByName(NiAVObject* apObject, const BSFixedString& arName, bool abExactMatch, bool abRecurse);
};

// src: PC_PDB_2019 0x141d710a0 (KillHavok); src: PDB 1.10.155 (class)
class bhkWorld
{
public:
    static bool KillHavok(NiAVObject* apObject, bool abForce);
};

// src: PDB 1.10.155 (namespace BSConnectPoint, class Parent: base, members ParentName and Name, FindOrCreateNode with its parameters; the size, 0x38)
namespace BSConnectPoint
{
    // src: PDB 1.10.155 (class Parent: base, members ParentName and Name, FindOrCreateNode with its parameters; the size, 0x38)
    class Parent : public BSIntrusiveRefCounted
    {
    public:
        NiNode* FindOrCreateNode(NiNode* apNode, const char* apName, NiNode* apBone, void (*apCallback)(NiAVObject*, NiNode*)) const;

        BSFixedString ParentName;   // 08
        BSFixedString Name;   // 10
        uint8_t unknown018[0x38 - 0x18];
    };

    // src: PDB 1.10.155 (class Parents: base NiExtraData, member pParentA, FindMatch with its parameters; the size, 0x30)
    class Parents : public NiExtraData
    {
    public:
        BSTSmartPointer<Parent, BSTSmartPointerIntrusiveRefCount> FindMatch(const BSFixedString& arName, const char* apSubName) const;

        BSTArray<BSTSmartPointer<Parent, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator> pParentA;   // 18
    };
}

// src: PDB 1.10.155 (enumeration ENUM_LOD_MULT, the enumerator the code sets)
enum ENUM_LOD_MULT
{
    LOD_MULT_NONE = 0
};

class BSModelDBHandleListHeadPlaceholder;
namespace BSModelDB
{
    class HandleListHead;

    // src: PDB 1.10.155 (struct DBTraits::ArgsType, members and bit fields; the size, 0xc)
    struct DBTraits
    {
        struct ArgsType
        {
            ENUM_LOD_MULT eLODFadeMult;   // 00
            unsigned int uiLoadLevel;   // 04
            bool bPrepareAfterLoad : 1;   // 08 bit 0
            bool bFaceGenModel : 1;   // bit 1
            bool bUseErrorMarker : 1;   // bit 2
            bool bPerformProcess : 1;   // bit 3
            bool bCreateFadeNode : 1;   // bit 4
            bool bLoadTextures : 1;   // bit 5
            bool unknown08_6 : 1;
            bool unknown08_7 : 1;
        };
    };
}

// src: PDB 1.10.155 (class, virtual slots 0 to 17, PostAttach3D with its parameters; the size, 0x10)
class TBO_InstanceData
{
public:
    virtual ~TBO_InstanceData();
    virtual void* unknown008() const;
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void* unknown028() const;
    virtual void unknown030();
    virtual void unknown038();
    virtual void* unknown040() const;
    virtual void unknown048();
    virtual void unknown050();
    virtual void* unknown058() const;
    virtual void unknown060();
    virtual void unknown068();
    virtual float unknown070() const;
    virtual int unknown078() const;
    virtual unsigned int unknown080() const;
    virtual void PostAttach3D(NiAVObject* apObject, TESObjectREFR* apRef) const;

    uint8_t unknown000[0x10];
};

// src: PDB 1.10.155 (the read-lock policy: its two static members)
template <class T>
struct BSAutoLockReadLockPolicy
{
    static void Lock(T& arLock) { arLock.LockForRead(); }
    static void Unlock(T& arLock) { arLock.UnlockRead(); }
};

// src: PDB 1.10.155 (class, LoadAndAttach3D with its parameters)
class BGSObjectInstanceExtra : public BSExtraData
{
public:
    unsigned int LoadAndAttach3D(NiNode* apNode, const BSModelDB::DBTraits::ArgsType& arArgs, TESObjectREFR* apRef, BSModelDB::HandleListHead* apHead, bool abFlag1, const TBO_InstanceData* apInstanceData, bool abFlag2) const;
};

// src: PDB 1.10.155 (class, members pHead, ppTail and pFlags, GetExtraData with its parameter; the size, 0x18)
class BaseExtraList
{
public:
    BSExtraData* GetExtraData(unsigned char aucType) const;

    BSExtraData* pHead;   // 00
    BSExtraData** ppTail;   // 08
    unsigned char* pFlags;   // 10
};

// src: PDB 1.10.155 (class, base BSIntrusiveRefCounted, members ExtraData and ExtraRWLock; the size, 0x28)
class ExtraDataList : public BSIntrusiveRefCounted
{
public:
    BaseExtraList ExtraData;   // 08
    BSReadWriteLock ExtraRWLock;   // 20
};

namespace InventoryInterface
{
    // src: PDB 1.10.155 (class Handle, member uiID, the constructor from a handle and a bound object, the conversion)
    class Handle
    {
    public:
        Handle(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahHandle, TESBoundObject* apObject);
        ~Handle();

        operator const unsigned int&() const { return uiID; }

        unsigned int uiID;   // 00
    };
}

// src: PC_PDB_2019 0x1401a3650 (RequestInventoryItem); src: PDB 1.10.155 (class)
class BGSInventoryInterface
{
public:
    const BGSInventoryItem* RequestInventoryItem(const unsigned int& arHandleID) const;
};

// src: PC_PDB_2019 0x140d589f0 (QueueNodeAttach); src: PDB 1.10.155 (class)
class TaskQueueInterface
{
public:
    void QueueNodeAttach(NiAVObject* __restrict apChildNode, NiNode* __restrict apNewParetNode, bool abFirstAvailable, bool abUpdateProperties);   // ?QueueNodeAttach@TaskQueueInterface@@QEAAXPEIAVNiAVObject@@PEIAVNiNode@@_N2@Z
};

// The dog-nose and mouth-point fixed strings and the singleton pointers the code reads, through their placeholders (src: PDB 1.10.155)
extern BSFixedString DAT_1458d54a0;   // FixedStrings::strDogNose (src: PDB 1.10.155)
extern BSFixedString DAT_146542bc0;   // BSConnectPoint::Parents::TagS (src: PDB 1.10.155)
extern const float DAT_145ac66e0;   // DEG_1 (src: PDB 1.10.155)
extern NiMatrix3 DAT_143848810;   // NiMatrix3::IDENTITY (src: PDB 1.10.155)
class GameSettingCollection;
extern SettingT<GameSettingCollection> DAT_1436ea388;   // fDogmeatAttachWEAPRotX (src: PDB 1.10.155)
extern SettingT<GameSettingCollection> DAT_1436ea3a0;   // fDogmeatAttachWEAPRotY (src: PDB 1.10.155)
extern SettingT<GameSettingCollection> DAT_1436ea3b8;   // fDogmeatAttachWEAPRotZ (src: PDB 1.10.155)
extern BGSInventoryInterface* DAT_1458d4980;   // BGSInventoryInterface::QInstancePtr::pinstanceS (src: PDB 1.10.155)
extern TaskQueueInterface* DAT_145ac64f0;   // TaskQueueInterface::pInstance (src: PDB 1.10.155)

// src: PC_PDB_2019 0x140d8a950 (function name, the parameters aeType, apObject and apBound, the locals rot, hitem, bound, mouthpointC, pmouthPoint, max, min and args)
void Actor::QueueAttachDogObject(ENUM_FORM_ID aeType, NiAVObject* apObject, TESBoundObject* apBound)
{
    NiAVObject* pNoseObject = BSUtilities::GetObjectByName(Get3D(), DAT_1458d54a0, true, true);
    if (!pNoseObject)
        return;

    NiNode* pRootNode = pNoseObject->IsNode();
    if (!pRootNode)
        return;

    NiPointer<NiAVObject> spDogObject(static_cast<NiAVObject*>(apObject->Clone()));

    NiBound bound = apObject->m_kWorldBound;
    bhkWorld::KillHavok(spDogObject, true);

    NiMatrix3 rot = DAT_143848810;
    NiPoint3 translate = NiPoint3::ZERO;

    NiExtraData* pExtraData = apObject ? apObject->GetExtraData(DAT_146542bc0) : 0;
    NiPointer<NiNode> spMouthNode;   // declared here, at its first use below
    if (pExtraData)
    {
        BSFixedString mouthpointC("P-MouthPoint");
        BSTSmartPointer<BSConnectPoint::Parent, BSTSmartPointerIntrusiveRefCount> pmouthPoint = static_cast<BSConnectPoint::Parents*>(pExtraData)->FindMatch(mouthpointC, 0);
        if (pmouthPoint.pPtr)
        {
            NiNode* pMouth = pmouthPoint->FindOrCreateNode(spDogObject->IsNode(), 0, 0, 0);
            if (pMouth)
                spMouthNode = pMouth;
        }
    }

    if (!spMouthNode)
    {
        translate.x = -5.0f;
        translate.y = 5.0f;
        NiPoint3 kAngles = NiPoint3::ZERO;

        if (aeType != static_cast<ENUM_FORM_ID>(0x2b))   // WEAP_ID (src: PDB 1.10.155); bound-settings arm first, as measured
        {
            if (apBound)
            {
                NiPoint3 min = apBound->FUN_1403250f0();
                NiPoint3 max = apBound->FUN_140325130();
                 float fDiffX = max.x - min.x;
                float fDiffY = max.y - min.y;
                float fDiffZ = max.z - min.z; 

                if ( fDiffX > fDiffY && fDiffX > fDiffZ )
                    kAngles.y = 90.0f;
                else if ( fDiffY > fDiffX && fDiffY > fDiffZ )
                    kAngles.x = -90.0f;
                else
                    translate.z = -( bound.m_fRadius * 0.4f );
            }
        }
        else
        {
            kAngles.x = DAT_1436ea388.uValue.f;
            kAngles.y = DAT_1436ea3a0.uValue.f;
             kAngles.z = DAT_1436ea3b8.uValue.f;
            translate.z = -(bound.m_fRadius * 0.4f); 
        }

         if (kAngles != NiPoint3::ZERO)
        {
            float fDegToRad = DAT_145ac66e0;   // Q14: the degree-to-radian factor, kept for the bytes (the PDB lists no such local); 1444 B with it (exact), 1449 B without
            rot.FromEulerAnglesXYZ(kAngles.x * fDegToRad, kAngles.y * fDegToRad, kAngles.z * fDegToRad);
        } 
    }

    spDogObject->m_kLocal.m_Translate = translate;
    spDogObject->m_kLocal.m_Rotate = rot;
    spDogObject->m_kLocal.m_fScale = static_cast<float>(fabs(1.0)); 

    InventoryInterface::Handle hitem(GetHandle(), apBound);
    const BGSInventoryItem* pItem = DAT_1458d4980->RequestInventoryItem(hitem);
    if (pItem)
    {
        const BGSInventoryItem::Stack* pStack = pItem->GetStackAt(0);
         BGSObjectInstanceExtra* pInstanceExtra = 0;
        ExtraDataList* pExtraList = pStack->spExtra.pPtr; 
        {
            BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> readLock(pExtraList->ExtraRWLock);
            pInstanceExtra = static_cast<BGSObjectInstanceExtra*>(pExtraList->ExtraData.GetExtraData(0x35));
        }

        if (pInstanceExtra)
        {
            BSModelDB::DBTraits::ArgsType args;
            args.eLODFadeMult = LOD_MULT_NONE;
            args.uiLoadLevel = 0;
            args.bPrepareAfterLoad = true;
            args.bFaceGenModel = false;
            args.bUseErrorMarker = true;
            args.bPerformProcess = true;
            args.bCreateFadeNode = false;
            args.bLoadTextures = true;

            pInstanceExtra->LoadAndAttach3D(spDogObject->IsNode(), args, this, 0, false, 0, false);

            TBO_InstanceData* pInstanceData = pItem->GetInstanceData(0);
            if (pInstanceData)
                pInstanceData->PostAttach3D(spDogObject, this);
        }
    }

    if (spMouthNode)
    {
        spMouthNode->AttachChild(spDogObject, true);
        spDogObject = spMouthNode;
    }

    DAT_145ac64f0->QueueNodeAttach(spDogObject, pRootNode, true, false);

    if (pCurrentProcess)
        pCurrentProcess->SetCurrentRetrieveTarget(apBound, this);
}
