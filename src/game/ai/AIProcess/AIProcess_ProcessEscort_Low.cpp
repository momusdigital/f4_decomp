#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#include "f4_common.h"
#include "MagicTarget.h"
#include "MemoryManager.h"
#include "NiRefObject.h"
#include "BSPointerHandle.h"
#include "BSUntypedPointerHandle_21_5.h"
#include "BSTArray.h"
#include "NiPoint3.h"
#include "OBJ_REFR.h"
#include "ActorPackage.h"
#include "AITimer.h"
#include "BSSimpleList.h"
#include <intrin.h>
#include <math.h>
#include <new>
#include "shared/BSPathingRequest.h"
#include "BSHandleRefObject.h"
#include "ActorState.h"
#include "types/ActorMover.h"

// src: PC_PDB_2019 0x1400030d0: the engine's global allocation over its memory manager.
inline void* operator new(size_t aSize)
{
    return MemoryManager::Instance().Allocate(aSize, 0, false);
}

// src: PC_PDB_2019 0x140003110: the engine's global release over its memory manager.
inline void operator delete(void* apPtr)
{
    MemoryManager::Instance().Deallocate(apPtr, false);
}

// src: PC_PDB_2019 0x140e30a70 (function name, parameter and locals)
// src: PDB 1.10.155 (class, struct, member, method, parameter and enumeration names, bases, layouts, virtual slots
// and template arguments of the stand-in types; template parameter names (T, TObject, TManager, TUntyped, Manager,
// TElement, TAllocator) are ours; bytes no member names are gaps named by their offset)

class HandleManager;
class Actor;
class BGSScene;
class PackageLocation;
class PackageTarget;
class TESPackage;
class DialoguePackage;
class Pathing;
class BSPathingAvoidNodeArray;
class BSNavmeshInfo;
class BSPathingCell;
class TESObjectCELL;
class TESWorldSpace;
class BGSObjectInstance;
class TESBoundObject;
class BSPathingLocation;
struct LOADED_REF_DATA;
class BGSInventoryList;
class ExtraDataList;
struct MiddleLowProcessData;
struct MiddleHighProcessData
{
    unsigned char unknown000[0x68];
    TESPackage* pRunOncePackage;
};
struct HighProcessData;
struct ObjectstoAcquire;
class BGSListForm;
class CachedValues;
class TESContainer;
class TESObjectSTAT;
class TBO_InstanceData;
template <class T, unsigned int ItemCount>
class BSTSmallArray;

// src: PDB 1.10.155 (enumeration ACHR_ID)
enum ENUM_FORM_ID
{
    ACHR_ID = 0x41
};

// src: PDB 1.10.155 (enumeration SIT_SLEEP_STATE, the enumerator the code compares against)
enum SIT_SLEEP_STATE
{
    SIT_SLEEP_NORMAL = 0,
    SIT_SLEEP_WANT_TO_SIT = 1,
    SIT_SLEEP_WAITING_FOR_SIT_ANIM = 2,
    SIT_SLEEP_IS_SITTING = 3,
    SIT_SLEEP_WANT_TO_STAND = 4,
    SIT_SLEEP_WANT_TO_SLEEP = 5,
    SIT_SLEEP_WAITING_FOR_SLEEP_ANIM = 6,
    SIT_SLEEP_IS_SLEEPING = 7,
    SIT_SLEEP_WANT_TO_WAKE = 8,
    SIT_SLEEP_COUNT = 9
};


// src: PDB 1.10.155 (member, the constructors, the destructor, the assignment from a pointer, the conversion,
// operator->, operator* and getPtr, Acquire and Release with their parameters)
#include "NiPointer.h"

// src: PDB 1.10.155 (struct BSIntrusiveRefCounted: IncRef and DecRef)
struct BSIntrusiveRefCounted
{
    unsigned int IncRef() { return _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    unsigned int DecRef() { return _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)); }

    unsigned int uiRefCount;
};

// src: PDB 1.10.155 (Acquire and Release with their parameters): the count is the object's reference-counted base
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

// src: PDB 1.10.155 (class template, the constructors, the destructor, GetPtr and the dereference)
template <class T, template <class> class RefCountPolicy>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(const BSTSmartPointer& arspOther) : pPtr(arspOther.pPtr) { RefCountPolicy<T>::Acquire(arspOther.pPtr); }
    BSTSmartPointer(T* apPtr) : pPtr(apPtr) { RefCountPolicy<T>::Acquire(apPtr); }
    ~BSTSmartPointer() { RefCountPolicy<T>::Release(pPtr); }

    T* GetPtr() const { return pPtr; }
    T* operator->() const { return pPtr; }
    T& operator*() const { return *pPtr; }

    T* pPtr;
};

// src: PDB 1.10.155 (class over the kit's allocator and base: operator[])
template <class TElement, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    TElement& operator[](unsigned int auiIndex) { return this->QBuffer()[auiIndex]; }
};

// src: PDB 1.10.155 (the class template, its nested class Entry: the members, IsValid, QAge and IsInUse); the
// bodies as the game's own copies of the 21 / 5 instance have them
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

// src: PDB 1.10.155 (the interface: GetSmartPointer and its parameters); GetSmartPointer as the engine's header
// defines it, with the bodies of the game's own copies of this instance (0x14000ab60 and 0x14000ac90): the handle's
// entry gives the object, kept only while the entry is in use, of the handle's age, and still names that entry; the
// non-const overload also clears a stale handle
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    typedef T ObjectType;
    typedef BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > H;

    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
    {
        if (aHandle.iBits != 0)
        {
            const unsigned int uiEntryIndex = aHandle.iBits & 0x1fffff;
            const unsigned int uiEntryAge = aHandle.iBits & 0x3e00000;
            const BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rentry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiEntryIndex];
            spSmartPointerOut = static_cast<T*>(static_cast<BSHandleRefObject*>(rentry.spPointer));
            if (!rentry.IsValid(uiEntryAge) || (spSmartPointerOut->m_uiRefCount >> 11) != uiEntryIndex)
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
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
    {
        if (aHandle.iBits != 0)
        {
            const unsigned int uiEntryIndex = aHandle.iBits & 0x1fffff;
            const unsigned int uiEntryAge = aHandle.iBits & 0x3e00000;
            const BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rentry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiEntryIndex];
            spSmartPointerOut = (static_cast<BSHandleRefObject*>(rentry.spPointer));
            if (!rentry.IsValid(uiEntryAge) || (spSmartPointerOut->m_uiRefCount >> 11) != uiEntryIndex)
                spSmartPointerOut = 0;
        }
        else
        {
            spSmartPointerOut = 0;
        }
        return spSmartPointerOut != 0;
    }
};

// src: PDB 1.10.155 (base, the constructors from a handle and their parameter)
template <class TManagerInterface>
class BSPointerHandleSmartPointer : public NiPointer<typename TManagerInterface::ObjectType>
{
public:
    typedef typename TManagerInterface::ObjectType ObjectType;
    typedef typename TManagerInterface::H H;

    BSPointerHandleSmartPointer(H& ahHandle) { TManagerInterface::GetSmartPointer(ahHandle, *this); }
    BSPointerHandleSmartPointer(const H& ahHandle) { TManagerInterface::GetSmartPointer(ahHandle, *this); }
};

// src: PDB 1.10.155 (the virtual destructor, members; the size, 0x20); its other slots by their offset
class TESForm
{
public:
    virtual ~TESForm();
    virtual void unknownVirtual008();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void unknown028();
    virtual void unknown030();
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
    virtual bool IsHeadingMarker() const;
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
    virtual void unknown190();
    virtual void unknown198();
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

    Actor* IsActor();
    void* TESForm_GetFormComponent_2(unsigned int componentId);

    uint8_t unknown008[0x8];
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
    uint8_t unknown01b[0x5];
};



// src: PDB 1.10.155 (bases, GetCurrentScene in slot 92, IsDead in slot 192, GetDistanceSqFromReference and
// InitDefaultWorn with their parameters, the members at their offsets; the size, 0x110); its other slots by
// their offset
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    float GetDistanceSqFromReference(const TESObjectREFR* apRef, bool abDisabled, bool abSameSpace, bool abDiffZHeight) const;
    bool HasObjectId(unsigned int aId, bool abSkipRefHandleCheck) const;
    unsigned int GetInventoryObjectCount(const TESBoundObject* apObject) const;
    // TESObjectREFR::HasContainer (src: PDB 1.10.155): the shared map has no name at this address.
    TESContainer* HasContainer() const;
    void InitDefaultWorn(bool abInitialWorn, bool abIdentical);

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
    virtual BGSScene* GetCurrentScene() const;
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
    virtual void unknown458();
    virtual void unknown460();
    virtual void unknown468();
    virtual void unknown470();
    virtual void unknown478();
    virtual void unknown480();
    virtual void unknown488();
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
    virtual void unknown5A0();
    virtual void unknown5A8();
    virtual void unknown5B0();
    virtual void unknown5B8();
    virtual void unknown5C0();
    virtual void unknown5C8();
    virtual void unknown5D0();
    virtual void unknown5D8();
    virtual void unknown5E0();
    virtual void unknown5E8();
    virtual void unknown5F0();
    virtual void unknown5F8();
    virtual bool IsDead(bool) const;
        virtual void unknown608();
    virtual void unknown610();
    virtual void unknown618();
    virtual void unknown620();
    virtual void unknown628();

    uint8_t unknown030[0x88];
    TESObjectCELL* pParentCell;   // 0xb8
    OBJ_REFR data;                // 0xc0
    LOADED_REF_DATA* pLoadedData; // 0xf0
    BGSInventoryList* pInventoryList; // 0xf8
    BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> spExtraList; // 0x100
    unsigned short usRefScale;    // 0x108
    unsigned char eModelState;    // 0x10a
    bool bPredestroyed;           // 0x10b
    uint8_t unknown10c[0x4];
};

// src: PDB 1.10.155 (bases, DropObject in slot 235, the non-virtual methods with their parameters; the size, 0x490); its other slots in the primary
// vtable by their offset, the other bytes gaps named by their offset
class Actor : public TESObjectREFR, public MagicTarget, public ActorState
{
public:
    const NiPoint3& GetLocationOnActor() const;
    TESBoundObject* GetObjectBeingEscorted(unsigned int* apuiRefID);
    void PutItemInReference(TESBoundObject* apObject, TESObjectREFR* apRef, int aiNumber, unsigned int);
    bool SetPathfindingGoal(const NiPoint3& aGoalLocation, TESObjectCELL* apCell, TESWorldSpace* apWorldSpace, float afTargetRadius,
                            BSPathingAvoidNodeArray* apAvoidNodes);
    // Actor::IsPathingComplete (src: PDB 1.10.155): the shared map has no name at this address.
    ActorMover* GetCurrentActorMover() const;
    bool IsPathingComplete() const;

        virtual void unknown630();
    virtual void unknown638();
    virtual void unknown640();
    virtual void unknown648();
    virtual void unknown650();
    virtual void unknown658();
    virtual void unknown660();
    virtual void unknown668();
    virtual void unknown670();
    virtual void unknown678();
    virtual void unknown680();
    virtual void unknown688();
    virtual void unknown690();
    virtual void unknown698();
    virtual void unknown6A0();
    virtual void unknown6A8();
    virtual void unknown6B0();
    virtual void unknown6B8();
    virtual void unknown6C0();
    virtual void unknown6C8();
    virtual void unknown6D0();
    virtual void unknown6D8();
    virtual void unknown6E0();
    virtual void unknown6E8();
    virtual void unknown6F0();
    virtual void unknown6F8();
    virtual void unknown700();
    virtual void unknown708();
    virtual void unknown710();
    virtual void unknown718();
    virtual void unknown720();
    virtual void unknown728();
    virtual void unknown730();
    virtual void unknown738();
    virtual void unknown740();
    virtual void unknown748();
    virtual void unknown750();
    virtual BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > DropObject(const BGSObjectInstance& arObject,
                                                                                    BSTSmallArray<unsigned int, 4>*,
                                                                                    int aiNumber, const NiPoint3* apPoint,
                                                                                    const NiPoint3* apRotate);
    virtual void unknown760();
    virtual void unknown768();
    virtual void unknown770();
    virtual void unknown778();
    virtual void unknown780();
    virtual void unknown788();
    virtual void unknown790();
    virtual void unknown798();
    virtual void unknown7A0();
    virtual void unknown7a8();
    virtual void unknown7b0();
    virtual void unknown7b8();
    virtual void unknown7c0();
    virtual void unknown7c8();

    uint8_t GetIgnoredBySandbox[0x490 - 0x138];
};

// src: PDB 1.10.155 (base; the size, 0x68)
class TESBoundObject : public TESForm
{
public:
    uint8_t InitComponent[0x48];
};

// src: PDB 1.10.155 (base; the size, 0xe8)
class TESObjectSTAT : public TESBoundObject
{
public:
    uint8_t AddChange[0x80];
};

// src: PDB 1.10.155 (base, the virtual destructor; the size, 0x10)
class TBO_InstanceData : public BSIntrusiveRefCounted
{
public:
    virtual ~TBO_InstanceData();

    uint8_t unknown00c[0x4];
};

// src: PC_PDB_2019 0x1402f7b50 (the constructor and its parameters); src: PDB 1.10.155 (members; the size, 0x10)
class BGSObjectInstance
{
public:
    // the instance data defaults to none: the PDB keeps no local for the dropped object's instance, it is built by
    // the conversion in the DropObject call
    BGSObjectInstance(TESForm* apObject, TBO_InstanceData* apInstanceData = 0);

    TESForm* pObject;
    BSTSmartPointer<TBO_InstanceData, BSTSmartPointerIntrusiveRefCount> spInstanceData;
};

// src: PDB 1.10.155 (IsActor, at its game copies 0x1400439a0 and 0x140024320)
inline Actor* TESForm::IsActor()
{
    return cFormType == ACHR_ID ? static_cast<Actor*>(this) : 0;
}

// src: PDB 1.10.155 (class, GetLocReference; the size, 0x20)
class PackageLocation
{
public:
    TESObjectREFR* GetLocReference() const;

    uint8_t unknown000[0x20];
};

// src: PDB 1.10.155 (class, GetTargReference; the size, 0x18); GetTargReference is private in the PDB's decoration
class PackageTarget
{
    friend class AIProcess;

    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetTargReference() const;

public:
    unsigned char eTargType;
    uint8_t unknown001[0x7];
    uint8_t unknown008[0x8];
    int iValue; // 0x10
    uint8_t unknown014[0x4];
};

// src: PDB 1.10.155 (struct, the members; the size, 0xc)
struct PACKAGE_DATA
{
    unsigned int iPackFlags;
    char cPackType;
    char cInterruptOverrideType;
    unsigned char ucMaxSpeed;
    unsigned short iFOBehaviorFlags;
    unsigned short iPackageSpecificFlags;
};

class TESPackageData;

// src: PDB 1.10.155 (enumeration PACKAGE_PROCEDURE_TYPE)
enum PACKAGE_PROCEDURE_TYPE
{
    PACKAGE_PROCEDURE_NONE = -1,
    PACKAGE_PROCEDURE_EXPLORE_TRAVEL = 0,
    PACKAGE_PROCEDURE_EXPLORE_WANDER = 1,
    PACKAGE_PROCEDURE_EXPLORE_ACTIVATE = 2,
    PACKAGE_PROCEDURE_EXPLORE_ACQUIRE = 3,
    PACKAGE_PROCEDURE_SLEEP = 4,
    PACKAGE_PROCEDURE_EAT = 5,
    PACKAGE_PROCEDURE_FOLLOW_WITH_ESCORT = 6,
    PACKAGE_PROCEDURE_AMBUSH_FOLLOW = 7,
    PACKAGE_PROCEDURE_ESCORT_ACTOR = 8,
    PACKAGE_PROCEDURE_ESCORT_OBJECT = 9,
    PACKAGE_PROCEDURE_DIALOGUE = 10,
    PACKAGE_PROCEDURE_ALARM = 11,
    PACKAGE_PROCEDURE_ACTIVATE = 12,
    PACKAGE_PROCEDURE_GREET = 13,
    PACKAGE_PROCEDURE_OBSERVE_COMBAT = 14,
    PACKAGE_PROCEDURE_OBSERVE_DIALOGUE = 15,
    PACKAGE_PROCEDURE_TALK_TO_DEAD = 0x10,
    PACKAGE_PROCEDURE_FLEE = 0x11,
    PACKAGE_PROCEDURE_TRESPASS = 0x12,
    PACKAGE_PROCEDURE_GET_UP = 0x13,
    PACKAGE_PROCEDURE_EXPLORE_NPC = 0x14,
    PACKAGE_PROCEDURE_MOUNT = 0x15,
    PACKAGE_PROCEDURE_DISMOUNT = 0x16,
    PACKAGE_PROCEDURE_DO_NOTHING = 0x17,
    PACKAGE_PROCEDURE_EXPLORE_ACQUIRE_GENERIC = 0x18,
    PACKAGE_PROCEDURE_ACCOMPANY = 0x19,
    PACKAGE_PROCEDURE_USEITEMAT = 0x1a,
    PACKAGE_PROCEDURE_VAMPIRE_FEED = 0x1b,
    PACKAGE_PROCEDURE_AMBUSH = 0x1c,
    PACKAGE_PROCEDURE_SURFACE = 0x1d,
    PACKAGE_PROCEDURE_FLEE_NON_COMBAT = 0x1e,
    PACKAGE_PROCEDURE_SEARCH = 0x1f,
    PACKAGE_PROCEDURE_CLEAR_MOUNT_POSITION = 0x20,
    PACKAGE_PROCEDURE_WAIT_FOR_DIALOGUE = 0x21,
    PACKAGE_PROCEDURE_AVOID_REFERENCE = 0x22,
    PACKAGE_PROCEDURE_SANDBOX = 0x23,
    PACKAGE_PROCEDURE_PATROL = 0x24,
    PACKAGE_PROCEDURE_BUMP_REACTION = 0x25,
    PACKAGE_PROCEDURE_GRENADE_MINE_REACTION = 0x26,
    PACKAGE_PROCEDURE_GUARD = 0x27,
    PACKAGE_PROCEDURE_STEAL_WARN = 0x28,
    PACKAGE_PROCEDURE_PICKPOCKET_WARN = 0x29,
    PACKAGE_PROCEDURE_USEWEAPON = 0x2a,
    PACKAGE_PROCEDURE_FOLLOW_WITHOUT_ESCORT = 0x2b,
    PACKAGE_PROCEDURE_MOVEMENT_BLOCKED = 0x2c,
    PACKAGE_PROCEDURE_CANNIBAL = 0x2d,
    PACKAGE_PROCEDURE_CUSTOM = 0x2e,
    PACKAGE_PROCEDURE_LANDING = 0x2f,
    PACKAGE_PROCEDURE_KEEP_AN_EYE_ON = 0x30,
    PACKAGE_PROCEDURE_WARN_TO_LEAVE = 0x31,
    PACKAGE_PROCEDURE_CUSTOM_FLEE = 0x32,
    PACKAGE_PROCEDURE_CLEAR_POWER_ARMOR_EXIT = 0x33,
    PACKAGE_PROCEDURE_COUNT = 0x34
};

// src: PDB 1.10.155 (base, GetPackType, GetPackageTarget and SetNeverRun with their parameters, the members at
// their offsets; the size, 0xc8)
class TESPackage : public TESForm
{
public:
    virtual bool IsActorAtLocation(Actor* apActor, bool bignoredistance, float afExtraRadius, bool bInfurniture);
    const NiPoint3 GetLocationCoord(Actor* apActor);
    TESWorldSpace* GetLocationWorld(Actor* apActor);
    float GetPackageRadiusActorToRefTarget(Actor* apMobileObject, bool);
    int GetInitialTargetCount();
    // TESPackage::GetLocationCell (src: PDB 1.10.155): the shared map has no name at this address.
    TESObjectCELL* GetLocationCell(Actor* apActor);

    PACKAGE_DATA PackData;       // 0x20
    uint8_t unknown02c[0x4];
    TESPackageData* pPackData;   // 0x30
    PackageLocation* pPackLoc;   // 0x38
    PackageTarget* pPackTarg;    // 0x40
    uint8_t Load[0xc0 - 0x48];
    PACKAGE_PROCEDURE_TYPE ePROCEDURE_TYPE; // 0xc0
    unsigned int uiRefCount;     // 0xc4
};

class BSPathingStreamRead;
class BSPathingStreamWrite;
class IDebugText;

// src: PDB 1.10.155 (class, members, the constructor, the destructor, SetClientByteMasked and its parameters;
// the size, 0x30)
class BSPathingLocation
{
public:
    // src: PC_PDB_2019 0x142488de0
    BSPathingLocation(const BSPathingLocation& arLocation);
    // src: PC_PDB_2019 0x1424891c0
    ~BSPathingLocation();

    void SetClientByteMasked(unsigned char aiB, unsigned char aucMask)
    {
        uiClientData = (uiClientData & ~aucMask) | aiB;
    }

    NiPoint3 Location;
    uint8_t unknown00c[0x4];
    const BSNavmeshInfo* pNavMesh;
    const BSTArray<const BSNavmeshInfo*, BSTArrayHeapAllocator>* pNavMeshes;
    BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount> spCell;
    unsigned short usTriangle;
    unsigned char uiFlags;
    unsigned char uiClientData;
    uint8_t unknown02c[0x4];
};

// src: PDB 1.10.155 (class, MakePathingLocation and its parameters, ComputeLowPathDistance and its parameters)
class Pathing
{
public:
    BSPathingLocation MakePathingLocation(const Actor* apActor);
    BSPathingLocation MakePathingLocation(const NiPoint3& arLocation, TESObjectCELL* apCell, TESWorldSpace* apWorldSpace);
    bool ComputeLowPathDistance(BSPathingLocation& aStartLocation, BSPathingLocation& aGoalLocation, float* apReturnDistance);
};

// src: PDB 1.10.155 (enumeration ACQUIRE_TYPE)
enum ACQUIRE_TYPE
{
    ACQUIRE_TYPE_NONE = -1,
    ACQUIRE_TYPE_ALREADY_HELD = 0,
    ACQUIRE_TYPE_NOOWNED_GROUND = 1,
    ACQUIRE_TYPE_NOOWNED_CONTAINER = 2,
    ACQUIRE_TYPE_BUY_NPC = 3,
    ACQUIRE_TYPE_STEALGROUND = 4,
    ACQUIRE_TYPE_PICKPOCKET = 5,
    ACQUIRE_TYPE_KILL = 6,
    ACQUIRE_TYPE_COUNT = 7
};

// src: PDB 1.10.155 (struct, members; the size, 0x28)
struct ObjectstoAcquire
{
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hRef;
    uint8_t unknown004[0x4];
    TESBoundObject* pObject; // 0x8
    int iamount;             // 0x10
    int iWantValue;          // 0x14
    BSTSmartPointer<const ExtraDataList, BSTSmartPointerIntrusiveRefCount> spExtra; // 0x18
    ACQUIRE_TYPE eType;      // 0x20
    bool bSteal;             // 0x24
    bool bKill;              // 0x25
    uint8_t unknown026[0x2];
};

// src: PDB 1.10.155 (class, methods with their parameters, the members at their offsets; the size, 0xe8)
class AIProcess
{
public:
    // AIProcess::GetRunOncePackage (src: PDB 1.10.155): the shared map has no name at this address.
    TESPackage* GetRunOncePackage();
    bool SetTargetForPackage(Actor* apActor);
    // src: PC_PDB_2019 0x14042b0d0
    TESPackage* GetCurrentPackage() { return CurrentPackage.pPackage; }
    void AddToProcedureIndexRunning(Actor* apActor, int aiProcedureIndex);

private:
    bool CheckIfHasObject_LowOrMiddleHigh(Actor* apActor, int ainumb);
    void ProcessEscort_Low(Actor* apActor);

public:

    MiddleLowProcessData* pMiddleLow;   // 0x0
    MiddleHighProcessData* pMiddleHigh; // 0x8
    HighProcessData* pHigh;             // 0x10
    ActorPackage CurrentPackage;        // 0x18
    float fHourLastProcessed;           // 0x48
    float fTimeAdjustmentsMade;         // 0x4c
    unsigned int iDateLastProcessed;    // 0x50
    CachedValues* pCachedValues;        // 0x58
    int iNumberItemsActivate;           // 0x60
    BSSimpleList<ObjectstoAcquire*> ObjectList;   // 0x68
    BSSimpleList<TESObjectREFR*> GenericLocationsList;   // 0x78
    ObjectstoAcquire* pAcquireObject;   // 0x88
    ObjectstoAcquire* pSavedAcquireObject;   // 0x90
    float fEssentialDownTimer;          // 0x98
    float fDeathTime;                   // 0x9c
    float fTrackedDamage;               // 0xa0
    TESBoundObject* pItemBeingUsed;     // 0xa8
    AITimer fCombatDelayTimer;          // 0xb0
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hFollowTarget;   // 0xb8
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hTarget;         // 0xbc
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hGenericLocation; // 0xc0
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hGenericSecondLocation; // 0xc4
    BGSListForm* pTargetFormList;       // 0xc8
    unsigned int CurrentSpeakingTopicID; // 0xd0
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hPatrolLocation; // 0xd4
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hIdleTarget;     // 0xd8
    short sFormListNumb;                // 0xdc
    unsigned char ucLowProcessFlags;    // 0xde
    unsigned char ucProcessLevel;       // 0xdf
    bool bSkippedTimeStampForPathing;   // 0xe0
    bool bIgnoringCombat;               // 0xe1
    bool bEndAlarmOnActor;              // 0xe2
    bool bEscortingPlayer;              // 0xe3
    bool bUpdateEditorDeadModel;        // 0xe4
    bool bEditorDeadActive;             // 0xe5
    bool InitializingPosition;          // 0xe6
    uint8_t unknown0e7;
};

// the pathing singleton's instance pointer, read through its placeholder (src: PDB 1.10.155)
extern Pathing* BSTSingletonSDMBase_pinstanceS_Pathing;
// the heading-marker base object, read through its placeholder (pXMarker, src: PDB 1.10.155)
extern TESObjectSTAT* pXMarker;

// src: PC_PDB_2019 0x140e30a70
static_assert(sizeof(AIProcess)==232, "process");
static_assert(offsetof(AIProcess,CurrentPackage)==0x18, "package");
static_assert(offsetof(AIProcess,pAcquireObject)==0x88, "acquisition");
static_assert(offsetof(AIProcess,hTarget)==0xbc, "target");
static_assert(offsetof(TESPackage,pPackLoc)==0x38, "location");
static_assert(offsetof(TESPackage,pPackTarg)==0x40, "package target");
static_assert(offsetof(TESForm,iFormID)==0x14, "form ID");
static_assert(offsetof(TESForm,cFormType)==0x1a, "form type");
static_assert(offsetof(TESObjectREFR,data)==0xc0, "reference data");
void AIProcess::ProcessEscort_Low(Actor* apActor)
{
    TESPackage* pPackage;
    if (TESPackage* pRunOncePackage = GetRunOncePackage())
        pPackage = pRunOncePackage;
    else
        pPackage = GetCurrentPackage();

    BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > sptarget(hTarget);
    if (!sptarget)
    {
        SetTargetForPackage(apActor);
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hTarget, sptarget);
    }

    int iInitialTargetCount = 0;
    unsigned int id = 0;
    TESBoundObject* pEscortedObject = apActor->GetObjectBeingEscorted(&id);
    if (!pEscortedObject &&
        (!sptarget || (!sptarget->IsActor() && !apActor->HasObjectId(sptarget->iFormID, false))))
    {
        SetTargetForPackage(apActor);
        if (!sptarget || (!sptarget->IsActor() && !apActor->HasObjectId(sptarget->iFormID, false)))
        {
            AddToProcedureIndexRunning(apActor, 1);
            return;
        }
    }

    BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > spacq(pAcquireObject->hRef);
    if (!pEscortedObject && pAcquireObject && spacq == apActor &&
        apActor->GetInventoryObjectCount(pAcquireObject->pObject) != 0)
        pEscortedObject = pAcquireObject->pObject;

    if (GetCurrentPackage()->pPackTarg)
        iInitialTargetCount = GetCurrentPackage()->GetInitialTargetCount();

    if (!(sptarget && sptarget->IsActor()) && !apActor->HasObjectId(sptarget->iFormID, false) &&
        !CheckIfHasObject_LowOrMiddleHigh(apActor, iInitialTargetCount))
    {
        AddToProcedureIndexRunning(apActor, 1);
        return;
    }

    if (GetCurrentPackage()->IsActorAtLocation(apActor, false, -1.0f, false))
    {
        if (!sptarget->IsActor())
        {
            if (pEscortedObject)
            {
                BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > spgenicloc(hGenericLocation);
                TESObjectREFR* pLocRef = pPackage->pPackLoc->GetLocReference();
                if (!pLocRef)
                    pLocRef = spgenicloc;

                if (pLocRef && pLocRef->HasContainer())
                {
                    apActor->PutItemInReference(pEscortedObject, pLocRef, pPackage->GetInitialTargetCount(), id);
                }
                else
                {
                    const NiPoint3* pDropLocation = 0;
                    PackageLocation* pPackLoc = pPackage->pPackLoc;
                    PackageTarget* pPackTarg = pPackage->pPackTarg;
                    if (pPackLoc)
                    {
                        TESObjectREFR* pGenericLocRef = pPackLoc->GetLocReference();
                        if (!pGenericLocRef)
                            pGenericLocRef = spgenicloc;
                        if (pGenericLocRef &&
                            (pGenericLocRef->data.pObjectReference == pXMarker ||
                             pGenericLocRef->data.pObjectReference->IsHeadingMarker()))
                            pDropLocation = &pGenericLocRef->data.Location;
                    }

                    int iDropCount = 1;
                    if (pPackTarg->GetTargReference().iBits == 0)
                        iDropCount = pPackage->GetInitialTargetCount();

                    apActor->DropObject(pEscortedObject, 0, iDropCount, pDropLocation, 0);
                }
            }
        }
        else
        {
            if (!GetCurrentPackage()->IsActorAtLocation(sptarget->IsActor(), false, -1.0f, false))
                return;
        }
        AddToProcedureIndexRunning(apActor, 1);
    }
    else
    {
        const int iRadius = static_cast<int>(GetCurrentPackage()->GetPackageRadiusActorToRefTarget(apActor, false));
        float fMydistance = 0.0f;
        float ftargdistance = 0.0f;
        Actor* pTargetActor = sptarget->IsActor();
        if (pTargetActor)
        {
            NiPoint3 destcoord = pPackage->GetLocationCoord(apActor);
            TESObjectCELL* pDestCell = pPackage->GetLocationCell(apActor);
            TESWorldSpace* pDestWorld = pPackage->GetLocationWorld(apActor);
            {
                BSPathingLocation pl1 = BSTSingletonSDMBase_pinstanceS_Pathing->MakePathingLocation(apActor);
                BSPathingLocation pl2 = BSTSingletonSDMBase_pinstanceS_Pathing->MakePathingLocation(destcoord, pDestCell, pDestWorld);
                BSTSingletonSDMBase_pinstanceS_Pathing->ComputeLowPathDistance(pl1, pl2, &fMydistance);
                BSPathingLocation pl3 = BSTSingletonSDMBase_pinstanceS_Pathing->MakePathingLocation(pTargetActor);
                BSTSingletonSDMBase_pinstanceS_Pathing->ComputeLowPathDistance(pl3, pl2, &ftargdistance);
            }
            if (apActor->GetDistanceSqFromReference(sptarget, false, false, true) >=
                    static_cast<float>(iRadius * iRadius) &&
                !(fMydistance > ftargdistance))
                return;
        }
        if (apActor->IsPathingComplete())
            apActor->SetPathfindingGoal(GetCurrentPackage()->GetLocationCoord(apActor),
                GetCurrentPackage()->GetLocationCell(apActor), GetCurrentPackage()->GetLocationWorld(apActor), -1.0f, 0);
    }
}
