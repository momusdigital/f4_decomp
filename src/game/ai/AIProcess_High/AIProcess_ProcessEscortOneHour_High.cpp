#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiRefObject.h"
#include "NiPointer.h"
#include "NiPoint3.h"
#include "NiPoint3A.h"
#include "OBJ_REFR.h"
#include "TESForm.h"
#include "BSHandleRefObject.h"
#include "BSIntrusiveRefCounted.h"
#include "BSUntypedPointerHandle_21_5.h"
#include "BSSpinLock.h"
#include "AITimer.h"
#include "MemoryManager.h"
#include "shared/HandleManager.h"
#include "shared/TESPackageData.h"
#include "types/BGSListForm.h"
#include "types/ActorPackageData.h"
#include "types/CachedValues.h"

// src: PC_PDB_2019 0x140003110: the engine's global release over its memory manager
inline void operator delete(void* apPtr)
{
    MemoryManager::Instance().Deallocate(apPtr, false);
}

class Actor;
class PlayerCharacter;
class TESBoundObject;
class TESObjectCELL;
class TESWorldSpace;
class TESContainer;
class TESObjectSTAT;
class BSPathingAvoidNodeArray;
struct MiddleLowProcessData;
struct MiddleHighProcessData;
template <class T, int N> class BSTSmallArray;

class TESPackage;

// src: PDB 1.10.155 (the class template BSPointerHandle: base, the default and copy constructors); a private stand-in
// because the shared header declares no constructors, and the by-value handle argument in this unit needs the copy one
template <class TObject, class THandle>
class BSPointerHandle : public THandle
{
public:
    BSPointerHandle() : THandle() {}
    BSPointerHandle(const BSPointerHandle& arOther) : THandle(arOther) {}
};

// src: PDB 1.10.155 (class, the members at their offsets; the size, 0x30); a private stand-in because the shared
// header's handle member needs the private handle type above
class ActorPackage
{
public:
    BSSpinLock PackageLock;   // 0x0
    TESPackage* pPackage;   // 0x8
    ActorPackageData* pData;   // 0x10
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21,5> > hTarget;   // 0x18
    int iCurrentProcedureIndex;   // 0x1c
    float fPackageStartTime;   // 0x20
    unsigned int iModifiedPackageFlag;   // 0x24
    unsigned short iModifiedInterruptFlag;   // 0x28
    unsigned char ucActorPackageFlags;   // 0x2a
    unsigned char ucPreferredSpeed;   // 0x2b
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;
// src: PDB 1.10.155 (enumeration PACKAGE_OBJECT_TYPE, the values the code compares against)
enum PACKAGE_OBJECT_TYPE
{
    POTYPE_WEAP = 0xb,
    POTYPE_CLOT = 0x10,
    POTYPE_WEAP_RANGED = 0x14
};

// src: PDB 1.10.155 (enumeration PACKAGE_TYPE, the value the code compares against)
enum PACKAGE_TYPE
{
    PTYPE_FOLLOW = 1
};

// src: PDB 1.10.155 (the class template, its nested class Entry: the members, IsValid, QAge and IsInUse with their
// parameters); the bodies as the game's own copies of the 21 / 5 instance (0x14000af40, 0x14000afc0, 0x14000aee0) have them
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
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// src: PDB 1.10.155 (the interface: GetSmartPointer and its parameters)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& aHandle,
                                NiPointer<TESObjectREFR>& spSmartPointerOut);
};

// src: PDB 1.10.155 (the reference: bases, members at their offsets, the methods with their parameters; size 0x110)
class LOADED_REF_DATA;
class BGSInventoryList;
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    virtual void UnnamedSlot074();   // +0x250
    virtual void UnnamedSlot075();   // +0x258
    virtual void UnnamedSlot076();   // +0x260
    virtual void UnnamedSlot077();   // +0x268
    virtual void UnnamedSlot078();   // +0x270
    virtual void UnnamedSlot079();   // +0x278
    virtual void UnnamedSlot080();   // +0x280
    virtual void UnnamedSlot081();   // +0x288
    virtual void UnnamedSlot082();   // +0x290
    virtual void UnnamedSlot083();   // +0x298
    virtual void UnnamedSlot084();   // +0x2a0
    virtual void UnnamedSlot085();   // +0x2a8
    virtual void UnnamedSlot086();   // +0x2b0
    virtual void UnnamedSlot087();   // +0x2b8
    virtual void UnnamedSlot088();   // +0x2c0
    virtual void UnnamedSlot089();   // +0x2c8
    virtual void UnnamedSlot090();   // +0x2d0
    virtual void UnnamedSlot091();   // +0x2d8
    virtual void UnnamedSlot092();   // +0x2e0
    virtual void UnnamedSlot093();   // +0x2e8
    virtual void UnnamedSlot094();   // +0x2f0
    virtual void UnnamedSlot095();   // +0x2f8
    virtual void UnnamedSlot096();   // +0x300
    virtual void UnnamedSlot097();   // +0x308
    virtual void UnnamedSlot098();   // +0x310
    virtual void UnnamedSlot099();   // +0x318
    virtual void UnnamedSlot100();   // +0x320
    virtual void UnnamedSlot101();   // +0x328
    virtual void UnnamedSlot102();   // +0x330
    virtual void UnnamedSlot103();   // +0x338
    virtual void UnnamedSlot104();   // +0x340
    virtual void UnnamedSlot105();   // +0x348
    virtual void UnnamedSlot106();   // +0x350
    virtual void UnnamedSlot107();   // +0x358
    virtual void UnnamedSlot108();   // +0x360
    virtual void UnnamedSlot109();   // +0x368
    virtual void UnnamedSlot110();   // +0x370
    virtual void UnnamedSlot111();   // +0x378
    virtual void UnnamedSlot112();   // +0x380
    virtual void UnnamedSlot113();   // +0x388
    virtual void UnnamedSlot114();   // +0x390
    virtual void UnnamedSlot115();   // +0x398
    virtual void UnnamedSlot116();   // +0x3a0
    virtual void UnnamedSlot117();   // +0x3a8
    virtual void UnnamedSlot118();   // +0x3b0
    virtual void UnnamedSlot119();   // +0x3b8
    virtual void UnnamedSlot120();   // +0x3c0
    virtual void UnnamedSlot121();   // +0x3c8
    virtual void UnnamedSlot122();   // +0x3d0
    virtual void UnnamedSlot123();   // +0x3d8
    virtual void UnnamedSlot124();   // +0x3e0
    virtual void UnnamedSlot125();   // +0x3e8
    virtual void UnnamedSlot126();   // +0x3f0
    virtual void UnnamedSlot127();   // +0x3f8
    virtual void UnnamedSlot128();   // +0x400
    virtual void UnnamedSlot129();   // +0x408
    virtual void UnnamedSlot130();   // +0x410
    virtual void UnnamedSlot131();   // +0x418
    virtual void UnnamedSlot132();   // +0x420
    virtual void UnnamedSlot133();   // +0x428
    virtual void UnnamedSlot134();   // +0x430
    virtual void UnnamedSlot135();   // +0x438
    virtual void UnnamedSlot136();   // +0x440
    virtual void UnnamedSlot137();   // +0x448
    virtual void UnnamedSlot138();   // +0x450
    virtual void UnnamedSlot139();   // +0x458
    virtual void UnnamedSlot140();   // +0x460
    virtual void UnnamedSlot141();   // +0x468
    virtual void UnnamedSlot142();   // +0x470
    virtual void UnnamedSlot143();   // +0x478
    virtual void UnnamedSlot144();   // +0x480
    virtual void UnnamedSlot145();   // +0x488
    virtual void UnnamedSlot146();   // +0x490
    virtual void UnnamedSlot147();   // +0x498
    virtual void UnnamedSlot148();   // +0x4a0
    virtual void UnnamedSlot149();   // +0x4a8
    virtual void UnnamedSlot150();   // +0x4b0
    virtual void UnnamedSlot151();   // +0x4b8
    virtual void UnnamedSlot152();   // +0x4c0
    virtual void UnnamedSlot153();   // +0x4c8
    virtual void UnnamedSlot154();   // +0x4d0
    virtual void UnnamedSlot155();   // +0x4d8
    virtual void UnnamedSlot156();   // +0x4e0
    virtual void UnnamedSlot157();   // +0x4e8
    virtual void UnnamedSlot158();   // +0x4f0
    virtual void UnnamedSlot159();   // +0x4f8
    virtual void UnnamedSlot160();   // +0x500
    virtual void UnnamedSlot161();   // +0x508
    virtual void UnnamedSlot162();   // +0x510
    virtual void UnnamedSlot163();   // +0x518
    virtual void UnnamedSlot164();   // +0x520
    virtual void UnnamedSlot165();   // +0x528
    virtual void UnnamedSlot166();   // +0x530
    virtual void UnnamedSlot167();   // +0x538
    virtual void UnnamedSlot168();   // +0x540
    virtual void UnnamedSlot169();   // +0x548
    virtual void UnnamedSlot170();   // +0x550
    virtual void UnnamedSlot171();   // +0x558
    virtual void UnnamedSlot172();   // +0x560
    virtual void UnnamedSlot173();   // +0x568
    virtual void UnnamedSlot174();   // +0x570
    virtual void UnnamedSlot175();   // +0x578
    virtual void UnnamedSlot176();   // +0x580
    virtual void UnnamedSlot177();   // +0x588
    virtual void UnnamedSlot178();   // +0x590
    virtual void UnnamedSlot179();   // +0x598
    virtual void UnnamedSlot180();   // +0x5a0
    virtual void UnnamedSlot181();   // +0x5a8
    virtual void UnnamedSlot182();   // +0x5b0
    virtual void UnnamedSlot183();   // +0x5b8
    virtual void UnnamedSlot184();   // +0x5c0
    virtual void UnnamedSlot185();   // +0x5c8
    virtual void UnnamedSlot186();   // +0x5d0
    virtual void UnnamedSlot187();   // +0x5d8
    virtual void UnnamedSlot188();   // +0x5e0
    virtual void UnnamedSlot189();   // +0x5e8
    virtual void UnnamedSlot190();   // +0x5f0
    virtual void UnnamedSlot191();   // +0x5f8
    virtual void UnnamedSlot192();   // +0x600
    virtual void UnnamedSlot193();   // +0x608
    virtual void UnnamedSlot194();   // +0x610
    virtual void UnnamedSlot195();   // +0x618
    virtual void UnnamedSlot196();   // +0x620
    virtual void UnnamedSlot197();   // +0x628
    virtual void UnnamedSlot198();   // +0x630
    virtual void UnnamedSlot199();   // +0x638
    virtual void UnnamedSlot200();   // +0x640
    virtual void UnnamedSlot201();   // +0x648
    virtual void UnnamedSlot202();   // +0x650
    virtual void UnnamedSlot203();   // +0x658
    virtual void UnnamedSlot204();   // +0x660
    virtual void UnnamedSlot205();   // +0x668
    virtual void UnnamedSlot206();   // +0x670
    virtual void UnnamedSlot207();   // +0x678
    virtual void UnnamedSlot208();   // +0x680
    virtual void UnnamedSlot209();   // +0x688
    virtual void UnnamedSlot210();   // +0x690
    virtual void UnnamedSlot211();   // +0x698
    virtual void UnnamedSlot212();   // +0x6a0
    virtual void UnnamedSlot213();   // +0x6a8
    virtual void UnnamedSlot214();   // +0x6b0
    virtual void UnnamedSlot215();   // +0x6b8
    virtual void UnnamedSlot216();   // +0x6c0
    virtual void UnnamedSlot217();   // +0x6c8
    virtual void UnnamedSlot218();   // +0x6d0
    virtual void UnnamedSlot219();   // +0x6d8
    virtual void UnnamedSlot220();   // +0x6e0
    virtual void UnnamedSlot221();   // +0x6e8
    virtual void UnnamedSlot222();   // +0x6f0
    virtual void UnnamedSlot223();   // +0x6f8
    virtual void UnnamedSlot224();   // +0x700
    virtual void UnnamedSlot225();   // +0x708
    virtual void UnnamedSlot226();   // +0x710
    virtual void UnnamedSlot227();   // +0x718
    virtual void UnnamedSlot228();   // +0x720
    virtual void UnnamedSlot229();   // +0x728
    virtual void UnnamedSlot230();   // +0x730
    virtual void UnnamedSlot231();   // +0x738
    virtual void UnnamedSlot232();   // +0x740
    virtual void UnnamedSlot233();   // +0x748
    virtual void UnnamedSlot234();   // +0x750
    virtual ObjectRefHandle DropObject(const class BGSObjectInstance& arObject, BSTSmallArray<unsigned int, 4>* apStackData,
                                       int aiNumber, const NiPoint3* apPoint, const NiPoint3* apRotate);   // +0x758

    // the form-type test, written as the engine's inline IsActor
    Actor* IsActor();

    bool HasObjectId(unsigned int aId, bool abSkipRefHandleCheck) const;
    unsigned int GetInventoryObjectCount(const TESBoundObject* apObject) const;
    void InitDefaultWorn(bool abInitialWorn, bool abIdentical);
    float GetDistanceSqFromReference(const TESObjectREFR* apRef, bool abDisabled, bool abSameSpace, bool abDiffZHeight) const;
    // TESObjectREFR::HasContainer (src: PDB 1.10.155): the shared map has no name at this address
    TESContainer* HasContainer() const;

    uint64_t unk030, unk038, unk040, unk048, unk050, unk058, unk060, unk068, unk070, unk078, unk080, unk088, unk090,
        unk098, unk0a0, unk0a8, unk0b0;
    TESObjectCELL* pParentCell;   // 0xb8
    OBJ_REFR data;                // 0xc0
    LOADED_REF_DATA* pLoadedData;            // 0xf0
    BGSInventoryList* pInventoryList;         // 0xf8
    void* spExtraList;            // 0x100
    unsigned short usRefScale;    // 0x108
    unsigned char eModelState;    // 0x10a
    bool bPredestroyed;           // 0x10b
};

class AIProcess;

// The game's body of the look-up (proven equal to its kept copy); it also clears a stale handle.
// @f4-second-body 0x14000ab60
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<TESObjectREFR>& arspSmartPointerOut)
{
    if (arHandle.iBits)
    {
        const unsigned int uiEntryIndex = arHandle.iBits & 0x1fffff;
        const unsigned int uiEntryAge = arHandle.iBits & 0x3e00000;
        const BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiEntryIndex];
        arspSmartPointerOut = static_cast<TESObjectREFR*>(static_cast<BSHandleRefObject*>(rEntry.spPointer));
        if (!rEntry.IsValid(uiEntryAge) || (arspSmartPointerOut->m_uiRefCount >> 11) != uiEntryIndex)
        {
            arHandle.iBits = 0;
            arspSmartPointerOut = 0;
        }
    }
    else
    {
        arspSmartPointerOut = 0;
    }
    return arspSmartPointerOut != 0;
}
// src: PDB 1.10.155 (the actor: base, pCurrentProcess at its offset, the methods with their parameters)
class Actor : public TESObjectREFR
{
public:
    TESBoundObject* GetObjectBeingEscorted(unsigned int* apuiRefID);
    void PutItemInReference(TESBoundObject* apObject, TESObjectREFR* apRef, int aiNumber, unsigned int auiRefID);
    bool SetPathfindingGoal(const NiPoint3& aGoalLocation, TESObjectCELL* apCell, TESWorldSpace* apWorldSpace, float afTargetRadius,
                            BSPathingAvoidNodeArray* apAvoidNodes);
    void StopMoving(float afDelta);
    // Actor::IsPathingComplete (src: PDB 1.10.155): the shared map has no name at this address
    bool IsPathingComplete() const;

    uint64_t unk110, unk118, unk120, unk128, unk130, unk138, unk140, unk148, unk150, unk158, unk160, unk168, unk170,
        unk178, unk180, unk188, unk190, unk198, unk1a0, unk1a8, unk1b0, unk1b8, unk1c0, unk1c8, unk1d0, unk1d8, unk1e0,
        unk1e8, unk1f0, unk1f8, unk200, unk208, unk210, unk218, unk220, unk228, unk230, unk238, unk240, unk248, unk250,
        unk258, unk260, unk268, unk270, unk278, unk280, unk288, unk290, unk298, unk2a0, unk2a8, unk2b0, unk2b8, unk2c0,
        unk2c8, unk2d0, unk2d8, unk2e0, unk2e8, unk2f0, unk2f8;
    AIProcess* pCurrentProcess;   // 0x300
};

inline Actor* TESObjectREFR::IsActor()
{
    return cFormType == 0x41 ? static_cast<Actor*>(this) : nullptr;
}

class PlayerCharacter : public Actor
{
};

// src: PDB 1.10.155 (cell flags at their offset)
class TESObjectCELL : public TESForm
{
public:
    uint64_t unk020, unk028, unk030, unk038;
    unsigned short sCellFlags;   // 0x40
};

// src: PDB 1.10.155 (class, the methods with their parameters)
class PackageLocation
{
public:
    TESObjectREFR* GetLocReference() const;
};

// src: PDB 1.10.155 (class, the methods with their parameters)
class PackageTarget
{
public:
    int GetTargValue() const;
    PACKAGE_OBJECT_TYPE GetTargObjectType() const;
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


// src: PDB 1.10.155 (base, IsActorAtLocation in slot 74, the methods with their parameters, the members at their offsets)
class TESPackage : public TESForm
{
public:
    virtual bool IsActorAtLocation(Actor* apActor, bool abIgnoreDistance, float afExtraRadius, bool abInFurniture);

    bool GetIsCreated();
    TESWorldSpace* GetLocationWorld(Actor* apActor);
    // TESPackage::GetLocationCell (src: PDB 1.10.155): the shared map has no name at this address
    TESObjectCELL* GetLocationCell(Actor* apActor);
    const NiPoint3 GetLocationCoord(Actor* apActor);
    int GetInitialTargetCount();
    float GetPackageRadiusActorToRefTarget(Actor* apActor, bool abFlag);

    PACKAGE_DATA PackData;        // 0x20
    unsigned int unk02c;
    TESPackageData* pPackData;    // 0x30
    PackageLocation* pPackLoc;    // 0x38
    PackageTarget* pPackTarg;     // 0x40
};

// src: PDB 1.10.155 (class, the virtual destructor)
class TBO_InstanceData : public BSIntrusiveRefCounted
{
public:
    virtual ~TBO_InstanceData();
};

// src: PDB 1.10.155 (Release with its parameter): the count is the object's reference-counted base
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static void Release(T* apPtr)
    {
        if (apPtr && const_cast<BSIntrusiveRefCounted*>(static_cast<const BSIntrusiveRefCounted*>(apPtr))->DecRef() == 0)
            delete apPtr;
    }
};

// src: PDB 1.10.155 (class template, the destructor, the member)
template <class T, template <class> class RefCountPolicy>
class BSTSmartPointer
{
public:
    ~BSTSmartPointer() { RefCountPolicy<T>::Release(pPtr); }

    T* pPtr;
};

// src: PDB 1.10.155 (base; the destructor)
class ExtraDataList : public BSIntrusiveRefCounted
{
public:
    ~ExtraDataList();
};

// src: PC_PDB_2019 0x1402f7b50 (the constructor and its parameters); src: PDB 1.10.155 (members; the size, 0x10)
class BGSObjectInstance
{
public:
    BGSObjectInstance(TESForm* apObject, TBO_InstanceData* apInstanceData);

    TESForm* pObject;
    BSTSmartPointer<TBO_InstanceData, BSTSmartPointerIntrusiveRefCount> spInstanceData;
};

// src: PDB 1.10.155 (struct, the members at their offsets; the size, 0x28)
struct ObjectstoAcquire
{
    ObjectRefHandle hRef;      // 0x0
    TESBoundObject* pObject;   // 0x8
    int iamount;               // 0x10
    int iWantValue;            // 0x14
    BSTSmartPointer<const ExtraDataList, BSTSmartPointerIntrusiveRefCount> spExtra;   // 0x18
    int eType;                 // 0x20
    bool bSteal;               // 0x24
    bool bKill;                // 0x25
};

// src: PDB 1.10.155 (the list node: IsEmpty and Remove with their parameters)
template <class T>
class BSSimpleList
{
public:
    bool IsEmpty() const { return m_pkNext == 0 && m_item == 0; }
    void Remove(const T& arItem, void (*apDeleteFunc)(BSSimpleList<T>*, void*), void* apData);

    T m_item;
    BSSimpleList<T>* m_pkNext;
};

// src: PDB 1.10.155 (the member at its offset)
struct HighProcessData
{
    uint64_t unk000, unk008, unk010, unk018, unk020, unk028, unk030, unk038, unk040, unk048, unk050, unk058, unk060, unk068, unk070, unk078, unk080, unk088, unk090, unk098, unk0a0, unk0a8, unk0b0, unk0b8, unk0c0, unk0c8, unk0d0, unk0d8, unk0e0, unk0e8, unk0f0, unk0f8, unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138, unk140, unk148, unk150, unk158, unk160, unk168, unk170, unk178, unk180, unk188, unk190, unk198, unk1a0, unk1a8, unk1b0, unk1b8, unk1c0, unk1c8, unk1d0, unk1d8, unk1e0, unk1e8, unk1f0, unk1f8, unk200, unk208, unk210, unk218, unk220, unk228, unk230, unk238, unk240, unk248, unk250, unk258, unk260, unk268, unk270, unk278, unk280, unk288, unk290, unk298, unk2a0, unk2a8, unk2b0, unk2b8, unk2c0, unk2c8, unk2d0, unk2d8, unk2e0, unk2e8, unk2f0, unk2f8, unk300, unk308, unk310, unk318, unk320, unk328, unk330, unk338, unk340, unk348, unk350, unk358, unk360, unk368, unk370, unk378, unk380, unk388, unk390, unk398, unk3a0, unk3a8, unk3b0, unk3b8, unk3c0, unk3c8, unk3d0, unk3d8, unk3e0, unk3e8, unk3f0, unk3f8, unk400, unk408, unk410, unk418, unk420, unk428, unk430, unk438, unk440, unk448, unk450, unk458, unk460, unk468, unk470, unk478, unk480, unk488, unk490, unk498, unk4a0, unk4a8, unk4b0, unk4b8, unk4c0, unk4c8, unk4d0, unk4d8, unk4e0, unk4e8, unk4f0, unk4f8, unk500, unk508, unk510, unk518, unk520, unk528, unk530, unk538, unk540, unk548, unk550, unk558, unk560, unk568, unk570;
    bool bActivateAnim;   // 0x578
};

// src: PDB 1.10.155 (class, methods with their parameters, the members at their offsets; the size, 0xe8)
class AIProcess
{
public:
    // AIProcess::GetPackageThatIsRunning (src: PDB 1.10.155): the shared map has no name at this address
    TESPackage* GetPackageThatIsRunning();
    bool SetTargetForPackage(Actor* apActor);
    void SetProcedureIndexRunning(int aiIndex);
    void AddToProcedureIndexRunning(Actor* apActor, int aiIndex);
    void SetTarget(Actor* apActor, ObjectRefHandle ahTarget);
    void SetCurrentActionComplete(bool abComplete);
    void ClearCurrentPackage(Actor& arActor);
    bool CheckforNewPackage(Actor* apActor, bool abFlag);

private:
    bool ProcessEscortOneHour_High(Actor* apActor);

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
    BSSimpleList<ObjectstoAcquire*> ObjectList;          // 0x68
    BSSimpleList<TESObjectREFR*> GenericLocationsList;   // 0x78
    ObjectstoAcquire* pAcquireObject;       // 0x88
    ObjectstoAcquire* pSavedAcquireObject;  // 0x90
    float fEssentialDownTimer;          // 0x98
    float fDeathTime;                   // 0x9c
    float fTrackedDamage;               // 0xa0
    TESBoundObject* pItemBeingUsed;     // 0xa8
    AITimer fCombatDelayTimer;          // 0xb0
    ObjectRefHandle hFollowTarget;      // 0xb8
    ObjectRefHandle hTarget;            // 0xbc
    ObjectRefHandle hGenericLocation;   // 0xc0
    ObjectRefHandle hGenericSecondLocation;   // 0xc4
    BGSListForm* pTargetFormList;       // 0xc8
    unsigned int CurrentSpeakingTopicID;   // 0xd0
    ObjectRefHandle hPatrolLocation;    // 0xd4
    ObjectRefHandle hIdleTarget;        // 0xd8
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
};

extern NiPointer<PlayerCharacter> pPlayer;
// the X marker (pXMarker, src: PDB 1.10.155), read through its placeholder
extern TESObjectSTAT* pXMarker;
// the escort wait distances (interior, and the exterior factor), read through their placeholders
extern float fAIEscortWaitDistanceInterior_uValue_str;
extern float fAIEscortWaitDistanceExterior_uValue_str;

typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> RefHandleInterface;

// the engine's inline bit-number test on a flag word
inline bool IsFlagBitSet(unsigned int auiFlags, unsigned int auiBit)
{
    return ((auiFlags >> auiBit) & 1) != 0;
}

// src: PC_PDB_2019 0x140e58840
bool AIProcess::ProcessEscortOneHour_High(Actor* apActor)
{
    TESPackage* pPackage = GetPackageThatIsRunning();
    if (!pPackage)
        return false;

    unsigned int id = 0;
    TESBoundObject* pEscortedObject = apActor->GetObjectBeingEscorted(&id);
    NiPointer<TESObjectREFR> sptarget;
    RefHandleInterface::GetSmartPointer(hTarget, sptarget);
    if (!pEscortedObject)
    {
        if (!sptarget || (!sptarget->IsActor() && !apActor->HasObjectId(sptarget->iFormID, false)))
        {
            SetTargetForPackage(apActor);
            RefHandleInterface::GetSmartPointer(hTarget, sptarget);
            if (!sptarget || (!sptarget->IsActor() && !apActor->HasObjectId(sptarget->iFormID, false)))
            {
                AddToProcedureIndexRunning(apActor, 1);
                apActor->IsPathingComplete();
                return false;
            }
        }
        if (pAcquireObject)
        {
            NiPointer<TESObjectREFR> spref;
            RefHandleInterface::GetSmartPointer(pAcquireObject->hRef, spref);
            if (spref == apActor && apActor->GetInventoryObjectCount(pAcquireObject->pObject))
                pEscortedObject = pAcquireObject->pObject;
        }
    }

    Actor* pTargetActor = 0;
    const NiPoint3A& kMyLocation = apActor->data.Location;
    if (sptarget)
    {
        pTargetActor = sptarget->IsActor();
        if (pTargetActor && pTargetActor != apActor)
        {
            TESPackage* pTargetPackage = pTargetActor->pCurrentProcess->CurrentPackage.pPackage;
            if (sptarget != pPlayer && (!pTargetPackage || (pTargetPackage->PackData.cPackType != PTYPE_FOLLOW && !pTargetPackage->GetIsCreated())))
            {
                SetProcedureIndexRunning(0);
                return false;
            }
        }
    }

    NiPoint3 kOffset = kMyLocation;
    if (pTargetActor)
    {
        // Q14: the difference is read back through the vector it is held in
        const __m128& rDiff = kMyLocation - sptarget->data.Location;
        kOffset = NiPoint3(rDiff.m128_f32[0], rDiff.m128_f32[1], rDiff.m128_f32[2]);
    }

    float fWaitDistance = 0.0f;

    if (pTargetActor)
    {
        int iTargValue = pPackage->pPackTarg->GetTargValue();
        if (iTargValue <= 0)
            iTargValue = 200;
        if (sptarget == pPlayer)
            fWaitDistance = static_cast<float>(iTargValue);
        else if (apActor->pParentCell && (apActor->pParentCell->sCellFlags & 1))
            fWaitDistance = fAIEscortWaitDistanceInterior_uValue_str;
        else
            fWaitDistance = static_cast<float>(iTargValue) * fAIEscortWaitDistanceExterior_uValue_str;
    }

    if (pPackage->pPackLoc && pPackage->IsActorAtLocation(apActor, false, -1.0f, false))
    {
        if (!pTargetActor)
        {
            PackageLocation* pPackLoc = pPackage->pPackLoc;
            PackageTarget* pPackTarg = pPackage->pPackTarg;
            if (pEscortedObject)
            {
                TESObjectREFR* pLocRef = pPackLoc->GetLocReference();
                NiPointer<TESObjectREFR> spgeneric;
                RefHandleInterface::GetSmartPointer(hGenericLocation, spgeneric);
                if (!pLocRef)
                    pLocRef = spgeneric;
                if (pLocRef && pLocRef->HasContainer())
                {
                    apActor->PutItemInReference(pEscortedObject, pLocRef, pPackage->GetInitialTargetCount(), id);
                    pHigh->bActivateAnim = false;
                }
                else
                {
                    const NiPoint3* pDropLocation = 0;
                    if (pPackLoc)
                    {
                        TESObjectREFR* pDropRef = pPackLoc->GetLocReference();
                        if (!pDropRef)
                            pDropRef = spgeneric;
                        if (pDropRef && (pDropRef->data.pObjectReference == reinterpret_cast<TESBoundObject*>(pXMarker) ||
                                         reinterpret_cast<TESForm*>(pDropRef->data.pObjectReference)->IsHeadingMarker()))
                            pDropLocation = &pDropRef->data.Location;
                    }
                    int iCount = pPackage->GetInitialTargetCount();
                    {
                        BGSObjectInstance kInst1(reinterpret_cast<TESForm*>(pEscortedObject), 0);
                        apActor->DropObject(kInst1, 0, iCount, pDropLocation, 0);
                    }
                    pHigh->bActivateAnim = false;
                }

                if (pPackTarg->GetTargObjectType() == POTYPE_WEAP ||
                    (pPackTarg->GetTargObjectType() >= POTYPE_CLOT && pPackTarg->GetTargObjectType() <= POTYPE_WEAP_RANGED))
                {
                    while (!ObjectList.IsEmpty())
                    {
                        pAcquireObject = ObjectList.m_item;
                        ObjectList.Remove(pAcquireObject, 0, 0);
                        SetTarget(apActor, pAcquireObject->hRef);
                        TESBoundObject* pItem = apActor->GetInventoryObjectCount(pAcquireObject->pObject) ? pAcquireObject->pObject : 0;
                        delete pAcquireObject;
                        pAcquireObject = 0;

                        if (pLocRef && pLocRef->HasContainer())
                        {
                            apActor->PutItemInReference(pItem, pLocRef, pPackage->GetInitialTargetCount(), id);
                        }
                        else
                        {
                            const NiPoint3* pDropLocation = 0;
                            if (pPackLoc)
                            {
                                TESObjectREFR* pDropRef = pPackLoc->GetLocReference();
                                if (!pDropRef)
                                    pDropRef = spgeneric;
                                if (pDropRef && (pDropRef->data.pObjectReference == reinterpret_cast<TESBoundObject*>(pXMarker) ||
                                                 reinterpret_cast<TESForm*>(pDropRef->data.pObjectReference)->IsHeadingMarker()))
                                    pDropLocation = &pDropRef->data.Location;
                            }
                            int iCnt2 = pPackage->GetInitialTargetCount();
                            BGSObjectInstance kInst2(reinterpret_cast<TESForm*>(pItem), 0);
                            apActor->DropObject(kInst2, 0, iCnt2, pDropLocation, 0);
                        }
                    }
                    // the current package's data only while a package is set, then its modified-flag bit
                    bool bInitialWorn = true;
                    ActorPackage* pActorPackage = CurrentPackage.pPackage ? &CurrentPackage : 0;
                    if (CurrentPackage.pPackage && IsFlagBitSet(pActorPackage->iModifiedPackageFlag, 21))
                        bInitialWorn = false;
                    apActor->InitDefaultWorn(bInitialWorn, true);
                }
                SetCurrentActionComplete(true);
            }
            AddToProcedureIndexRunning(apActor, 1);
        }
        else
        {
            // Q14: the game reads both offsets without ever setting them, so this test cannot fail
            NiPoint3 kMyOffset;
            NiPoint3 kTargetOffset;
            float ftargdistance = sqrtf(kOffset.x * kOffset.x + kOffset.y * kOffset.y + kOffset.z * kOffset.z);
            float fMydistance = kMyOffset.Length();
            if (!(ftargdistance > fWaitDistance) && !(fMydistance > kTargetOffset.Length()))
            {
                AddToProcedureIndexRunning(apActor, 1);
                if (pTargetActor->pCurrentProcess->GetPackageThatIsRunning())
                {
                    pTargetActor->pCurrentProcess->AddToProcedureIndexRunning(apActor, 1);
                    if (pTargetActor->pCurrentProcess->GetPackageThatIsRunning()->GetIsCreated())
                    {
                        pTargetActor->pCurrentProcess->ClearCurrentPackage(*pTargetActor);
                        SetCurrentActionComplete(true);
                        CheckforNewPackage(apActor, false);
                        return false;
                    }
                }
            }
        }
        apActor->IsPathingComplete();
    }
    else
    {
        float fRadius = pPackage->GetPackageRadiusActorToRefTarget(apActor, false);
        if (sptarget == pPlayer)
        {
            apActor->StopMoving(1.0f);
        }
        else if (!sptarget || !pTargetActor || apActor->GetDistanceSqFromReference(sptarget, false, false, true) > fRadius * fRadius)
        {
            apActor->SetPathfindingGoal(pPackage->GetLocationCoord(apActor), pPackage->GetLocationCell(apActor),
                                        pPackage->GetLocationWorld(apActor), fRadius, 0);
        }
    }
    return false;
}
