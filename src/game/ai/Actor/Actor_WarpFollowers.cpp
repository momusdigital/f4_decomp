#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#include "f4_common.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "NiPoint3.h"
#include "NiPointer.h"
#include "OBJ_REFR.h"
#include "AITimer.h"
#include "ActorPackage.h"
#include "BSPointerHandle.h"
#include "BSSimpleList.h"
#include "Setting.h"
#include "BSFixedString.h"
#include "IMovementInterface.h"
#include <intrin.h>
#include <math.h>
#include "shared/BSPathingLockData.h"

// src: PC_PDB_2019 0x1400030d0, 0x140003110: the engine's global allocation and release over its memory manager.
inline void* operator new(size_t apSize)
{
    return MemoryManager::Instance().Allocate(apSize, 0, false);
}

inline void operator delete(void* apPtr)
{
    MemoryManager::Instance().Deallocate(apPtr, false);
}

class BSPathingCell;
class BGSListForm;
class CachedValues;
struct HighProcessData;
struct MiddleHighProcessData;
struct MiddleLowProcessData;
struct ObjectstoAcquire;
class TESBoundObject;
class TESObjectREFR;

// src: PC_PDB_2019 (class AIProcess: the layout of the shared AIProcess.h, plus the inline cached-values accessor)
class AIProcess
{
public:
    // Q14: inline accessor (our name); read through it, the null-process case is not jump-threaded, as in GetRadius
    CachedValues* GetCachedValues() const { return pCachedValues; }

    MiddleLowProcessData* pMiddleLow;   // 0x0
    MiddleHighProcessData* pMiddleHigh;   // 0x8
    HighProcessData* pHigh;   // 0x10
    ActorPackage CurrentPackage;   // 0x18
    float fHourLastProcessed;   // 0x48
    float fTimeAdjustmentsMade;   // 0x4c
    unsigned int iDateLastProcessed;   // 0x50
    CachedValues* pCachedValues;   // 0x58
    int iNumberItemsActivate;   // 0x60
    BSSimpleList<ObjectstoAcquire*> ObjectList;   // 0x68
    BSSimpleList<TESObjectREFR*> GenericLocationsList;   // 0x78
    ObjectstoAcquire* pAcquireObject;   // 0x88
    ObjectstoAcquire* pSavedAcquireObject;   // 0x90
    float fEssentialDownTimer;   // 0x98
    float fDeathTime;   // 0x9c
    float fTrackedDamage;   // 0xa0
    TESBoundObject* pItemBeingUsed;   // 0xa8
    AITimer fCombatDelayTimer;   // 0xb0
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21,5> > hFollowTarget;   // 0xb8
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21,5> > hTarget;   // 0xbc
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21,5> > hGenericLocation;   // 0xc0
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21,5> > hGenericSecondLocation;   // 0xc4
    BGSListForm* pTargetFormList;   // 0xc8
    unsigned int CurrentSpeakingTopicID;   // 0xd0
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21,5> > hPatrolLocation;   // 0xd4
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21,5> > hIdleTarget;   // 0xd8
    short sFormListNumb;   // 0xdc
    unsigned char ucLowProcessFlags;   // 0xde
    unsigned char ucProcessLevel;   // 0xdf
    bool bSkippedTimeStampForPathing;   // 0xe0
    bool bIgnoringCombat;   // 0xe1
    bool bEndAlarmOnActor;   // 0xe2
    bool bEscortingPlayer;   // 0xe3
    bool bUpdateEditorDeadModel;   // 0xe4
    bool bEditorDeadActive;   // 0xe5
    bool InitializingPosition;   // 0xe6
};

class BSPathingRequest;
class BSPathingSolution;
class MovementControllerNPC;
class NiAVObject;
class PathingRequest;
class TESObjectCELL;
class TESWorldSpace;
template <class T, class TAllocator> class BSTArray;

// src: PDB 1.10.155 (struct BSIntrusiveRefCounted: the member, IncRef and DecRef)
struct BSIntrusiveRefCounted
{
    unsigned int IncRef() { return _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    unsigned int DecRef() { return _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)); }

    unsigned int uiRefCount;   // 0x0
};

// src: PDB 1.10.155 (struct template BSTSmartPointerIntrusiveRefCount: Acquire and Release)
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static T* Acquire(T* apPtr)
    {
        if (apPtr) apPtr->IncRef();
        return apPtr;
    }

    static void Release(T* apPtr)
    {
        if (apPtr && apPtr->DecRef() == 0)
            delete apPtr;
    }
};

// src: PDB 1.10.155 (class template BSTSmartPointer: the constructors, the destructor, the assignments, the conversion,
// operator-> and the member)
template <class T, template <class> class RefCountPolicy>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(T* apPtr) : pPtr(apPtr) { RefCountPolicy<T>::Acquire(apPtr); }
    BSTSmartPointer(const BSTSmartPointer& arOther) : pPtr(arOther.pPtr) { RefCountPolicy<T>::Acquire(arOther.pPtr); }
    ~BSTSmartPointer() { RefCountPolicy<T>::Release(pPtr); }

    BSTSmartPointer& operator=(const BSTSmartPointer& arOther)
    {
        if (arOther.pPtr != pPtr)
        {
            T* pOldObject = pPtr;
            pPtr = RefCountPolicy<T>::Acquire(arOther.pPtr);
            RefCountPolicy<T>::Release(pOldObject);
        }
        return *this;
    }

    BSTSmartPointer& operator=(T* apPtr)
    {
        if (pPtr != apPtr)
        {
            T* pOldObject = pPtr;
            pPtr = RefCountPolicy<T>::Acquire(apPtr);
            RefCountPolicy<T>::Release(pOldObject);
        }
        return *this;
    }

    T* operator->() const { return pPtr; }
    operator T*() const { return pPtr; }
    T* getPtr() const { return pPtr; }

    T* pPtr;   // 0x0
};

// src: PDB 1.10.155 (struct template BSPathfindingTemporary: the constructor and the destructor over its base)
template <class T>
struct BSPathfindingTemporary : public T
{
    BSPathfindingTemporary()
    {
        _InterlockedIncrement(reinterpret_cast<long*>(&this->uiRefCount));
    }
    virtual ~BSPathfindingTemporary()
    {
        _InterlockedDecrement(reinterpret_cast<long*>(&this->uiRefCount));
    }
};

// src: PDB 1.10.155 (class TESForm: virtual slots 0 to 73, the members, the size 0x20; the flag accessors are the
// inline members the game inlines)
class TESForm
{
public:
    virtual ~TESForm();
    virtual void unresolved_vfunc_1(); virtual void unresolved_vfunc_2(); virtual void unresolved_vfunc_3(); virtual void unresolved_vfunc_4(); virtual void unresolved_vfunc_5();
    virtual void unresolved_vfunc_6(); virtual void unresolved_vfunc_7(); virtual void unresolved_vfunc_8(); virtual void unresolved_vfunc_9(); virtual void unresolved_vfunc_10();
    virtual void unresolved_vfunc_11(); virtual void unresolved_vfunc_12(); virtual void unresolved_vfunc_13(); virtual void unresolved_vfunc_14(); virtual void unresolved_vfunc_15();
    virtual void unresolved_vfunc_16(); virtual void unresolved_vfunc_17(); virtual void unresolved_vfunc_18(); virtual void unresolved_vfunc_19(); virtual void unresolved_vfunc_20();
    virtual void unresolved_vfunc_21(); virtual void unresolved_vfunc_22(); virtual void unresolved_vfunc_23(); virtual void unresolved_vfunc_24(); virtual void unresolved_vfunc_25();
    virtual void unresolved_vfunc_26(); virtual void unresolved_vfunc_27(); virtual void unresolved_vfunc_28(); virtual void unresolved_vfunc_29(); virtual void unresolved_vfunc_30();
    virtual void unresolved_vfunc_31(); virtual void unresolved_vfunc_32(); virtual void unresolved_vfunc_33(); virtual void unresolved_vfunc_34(); virtual void unresolved_vfunc_35();
    virtual void unresolved_vfunc_36(); virtual void unresolved_vfunc_37(); virtual void unresolved_vfunc_38(); virtual void unresolved_vfunc_39(); virtual void unresolved_vfunc_40();
    virtual void unresolved_vfunc_41(); virtual void unresolved_vfunc_42(); virtual void unresolved_vfunc_43(); virtual void unresolved_vfunc_44(); virtual void unresolved_vfunc_45();
    virtual void unresolved_vfunc_46(); virtual void unresolved_vfunc_47(); virtual void unresolved_vfunc_48(); virtual void unresolved_vfunc_49(); virtual void unresolved_vfunc_50();
    virtual void unresolved_vfunc_51(); virtual void unresolved_vfunc_52(); virtual void unresolved_vfunc_53(); virtual void unresolved_vfunc_54(); virtual void unresolved_vfunc_55();
    virtual void unresolved_vfunc_56(); virtual void unresolved_vfunc_57(); virtual void unresolved_vfunc_58(); virtual void unresolved_vfunc_59(); virtual void unresolved_vfunc_60();
    virtual void unresolved_vfunc_61(); virtual void unresolved_vfunc_62(); virtual void unresolved_vfunc_63(); virtual void unresolved_vfunc_64(); virtual void unresolved_vfunc_65();
    virtual void unresolved_vfunc_66(); virtual void unresolved_vfunc_67(); virtual void unresolved_vfunc_68(); virtual void unresolved_vfunc_69(); virtual void unresolved_vfunc_70();
    virtual void unresolved_vfunc_71(); virtual void unresolved_vfunc_72(); virtual void unresolved_vfunc_73();

    uint8_t unknown008[0x8];
    unsigned int iFormFlags;   // 0x10
    unsigned int iFormID;      // 0x14
    uint8_t unknown018[0x2];
    unsigned char cFormType;   // 0x1a
    uint8_t unknown01b[0x5];

    bool GetDisabled() const { return (iFormFlags >> 11) & 1; }
    bool GetDeleted() const { return (iFormFlags >> 5) & 1; }
};

// src: PDB 1.10.155 (class TESObjectREFR: base, virtual slots 74 to 192 with the Get3D overload group in descending slot
// order, the member at its offset, the size 0x110; untouched ranges are gaps named by their offset)
class TESObjectREFR : public TESForm
{
public:
    virtual ~TESObjectREFR();
    virtual void unresolved_vfunc_74(); virtual void unresolved_vfunc_75(); virtual void unresolved_vfunc_76(); virtual void unresolved_vfunc_77(); virtual void unresolved_vfunc_78();
    virtual void unresolved_vfunc_79(); virtual void unresolved_vfunc_80(); virtual void unresolved_vfunc_81(); virtual void unresolved_vfunc_82(); virtual void unresolved_vfunc_83();
    virtual void unresolved_vfunc_84(); virtual void unresolved_vfunc_85(); virtual void unresolved_vfunc_86(); virtual void unresolved_vfunc_87(); virtual void unresolved_vfunc_88();
    virtual void unresolved_vfunc_89(); virtual void unresolved_vfunc_90(); virtual void unresolved_vfunc_91(); virtual void unresolved_vfunc_92(); virtual void unresolved_vfunc_93();
    virtual void unresolved_vfunc_94(); virtual void unresolved_vfunc_95(); virtual void unresolved_vfunc_96(); virtual void unresolved_vfunc_97(); virtual void unresolved_vfunc_98();
    virtual void unresolved_vfunc_99(); virtual void unresolved_vfunc_100(); virtual void unresolved_vfunc_101(); virtual void unresolved_vfunc_102(); virtual void unresolved_vfunc_103();
    virtual void unresolved_vfunc_104(); virtual void unresolved_vfunc_105(); virtual void unresolved_vfunc_106(); virtual void unresolved_vfunc_107(); virtual void unresolved_vfunc_108();
    virtual void unresolved_vfunc_109(); virtual void unresolved_vfunc_110(); virtual void unresolved_vfunc_111(); virtual void unresolved_vfunc_112(); virtual void unresolved_vfunc_113();
    virtual void unresolved_vfunc_114(); virtual void unresolved_vfunc_115(); virtual void unresolved_vfunc_116(); virtual void unresolved_vfunc_117(); virtual void unresolved_vfunc_118();
    virtual void unresolved_vfunc_119(); virtual void unresolved_vfunc_120(); virtual void unresolved_vfunc_121(); virtual void unresolved_vfunc_122(); virtual void unresolved_vfunc_123();
    virtual void unresolved_vfunc_124(); virtual void unresolved_vfunc_125(); virtual void unresolved_vfunc_126(); virtual void unresolved_vfunc_127(); virtual void unresolved_vfunc_128();
    virtual void unresolved_vfunc_129(); virtual void unresolved_vfunc_130(); virtual void unresolved_vfunc_131(); virtual void unresolved_vfunc_132(); virtual void unresolved_vfunc_133();
    virtual void unresolved_vfunc_134(); virtual void unresolved_vfunc_135(); virtual void unresolved_vfunc_136(); virtual void unresolved_vfunc_137(); virtual void unresolved_vfunc_138();
    virtual NiAVObject* Get3D() const;
    virtual NiAVObject* Get3D(bool abLoaded) const;
    virtual void unresolved_vfunc_141(); virtual void unresolved_vfunc_142(); virtual void unresolved_vfunc_143(); virtual void unresolved_vfunc_144(); virtual void unresolved_vfunc_145();
    virtual void unresolved_vfunc_146(); virtual void unresolved_vfunc_147(); virtual void unresolved_vfunc_148(); virtual void unresolved_vfunc_149(); virtual void unresolved_vfunc_150();
    virtual void unresolved_vfunc_151(); virtual void unresolved_vfunc_152(); virtual void unresolved_vfunc_153(); virtual void unresolved_vfunc_154(); virtual void unresolved_vfunc_155();
    virtual void unresolved_vfunc_156(); virtual void unresolved_vfunc_157(); virtual void unresolved_vfunc_158(); virtual void unresolved_vfunc_159(); virtual void unresolved_vfunc_160();
    virtual void unresolved_vfunc_161(); virtual void unresolved_vfunc_162(); virtual void unresolved_vfunc_163(); virtual void unresolved_vfunc_164(); virtual void unresolved_vfunc_165();
    virtual void unresolved_vfunc_166(); virtual void unresolved_vfunc_167(); virtual void unresolved_vfunc_168(); virtual void unresolved_vfunc_169(); virtual void unresolved_vfunc_170();
    virtual void unresolved_vfunc_171(); virtual void unresolved_vfunc_172(); virtual void unresolved_vfunc_173(); virtual void unresolved_vfunc_174(); virtual void unresolved_vfunc_175();
    virtual void unresolved_vfunc_176(); virtual void unresolved_vfunc_177(); virtual void unresolved_vfunc_178(); virtual void unresolved_vfunc_179(); virtual void unresolved_vfunc_180();
    virtual void unresolved_vfunc_181(); virtual void unresolved_vfunc_182(); virtual void unresolved_vfunc_183(); virtual void unresolved_vfunc_184(); virtual void unresolved_vfunc_185();
    virtual void unresolved_vfunc_186(); virtual void unresolved_vfunc_187(); virtual void unresolved_vfunc_188(); virtual void unresolved_vfunc_189(); virtual void unresolved_vfunc_190();
    virtual void unresolved_vfunc_191();
    virtual bool IsDead(bool abDead) const;   // slot 192 (+0x600)

    uint8_t unknown020[0xa0];
    OBJ_REFR data;   // 0xc0
    uint8_t unknown0f0[0x20];
};

// src: PDB 1.10.155 (class MovementControllerNPC: base, virtual slots 0 to 3 with the GetInterface overload group in
// descending slot order, the size 0x1a8; untouched ranges are gaps named by their offset)
class MovementControllerNPC : public BSIntrusiveRefCounted
{
public:
    virtual ~MovementControllerNPC();
    virtual bool RegisterInterface(const BSFixedString& arInterface, IMovementInterface& aInterface);
    virtual IMovementInterface* GetInterface(const BSFixedString& arInterface);
    virtual const IMovementInterface* GetInterface(const BSFixedString& arInterface) const;

    uint8_t unknown00c[0x19c];
};

// src: PDB 1.10.155 (class Actor: base, the members used at their offsets, the size 0x490; untouched ranges are gaps
// named by their offset)
template <class T>
class BSScrapArray;

class Actor : public TESObjectREFR
{
public:
    void WarpFollowers(const NiPoint3& aLocation, float afAngle, float afPitch, TESObjectCELL* apCell, TESWorldSpace* apWorldspace, bool abUseFollowerSpacing, bool abMoveFollowersEvenIfVisible);
    bool CollectFollowers(BSScrapArray<Actor*>& arOutFollowers);
    float CalculateCachedRadius() const;
    float ComputeOffsetForFollowers(const BSScrapArray<Actor*>& arFollowers, float afDistanceBetweenFollowers);
    bool IsWaiting();
    float GetRadius() const;
    int GetProcessLevel() const { return pCurrentProcess ? pCurrentProcess->ucProcessLevel : -1; }
    void WarpTo(const NiPoint3& arPos, float fHeading, float fPitch, TESObjectCELL* apInterior, TESWorldSpace* apWorld, bool abUpdateData, bool abFromMount, bool abIgnorePlayerFollowerWarpRestrictions);

    uint8_t unknown110[0x1f0];
    AIProcess* pCurrentProcess;   // 0x300
    uint8_t unknown308[0x10];
    BSTSmartPointer<MovementControllerNPC, BSTSmartPointerIntrusiveRefCount> spMovementController;   // 0x318
    uint8_t unknown320[0x164];
    unsigned int nVisFlags : 4;   // 0x484
    uint8_t unknown488[0x8];
};

// src: PDB 1.10.155 (class PlayerCharacter: base, the method, the flag byte at its offset, the size 0xe10; untouched
// ranges are gaps named by their offset)
class PlayerCharacter : public Actor
{
public:
    bool IsSleepingorResting();

    uint8_t unknown490[0x96c];
    bool bInsideMemoryHUDMode : 1;            // 0xdfc bit 0
    bool bXPSyncedWithHUDNotification : 1;    // 0xdfc bit 1
    bool bTravelUseDoor : 1;                  // 0xdfc bit 2
    bool bTransporting : 1;                   // 0xdfc bit 3
    bool bOverAutoAimTarget : 1;              // 0xdfc bit 4
    bool bShowQuestItemsInInventory : 1;      // 0xdfc bit 5
    bool bHostileDetection : 1;               // 0xdfc bit 6
    bool bEscaping : 1;                       // 0xdfc bit 7
    uint8_t unknown0dfd[0x13];
};

// src: PDB 1.10.155 (class CachedValues: the enumeration Flags, the members used at their offsets, the size 0x60)
class CachedValues
{
public:
    enum Flags
    {
        CVF_RADIUS = 1,
        CVF_WIDTH = 2,
        CVF_LENGTH = 4,
        CVF_DPS = 8,
        CVF_MEDICINE_EFFECTIVENESS_MULT = 0x10,
        CVF_EYE_LEVEL = 0x200,
        CVF_CONDITION_PREVENTS_RUN = 0x4000,
        CVF_FORWARD_LENGTH = 0x8000,
        CVF_ACTOR_IS_GHOST = 0x100000,
        CVF_HEALTH_DAMAGED = 0x200000,
        CVF_ACTION_POINTS_DAMAGED = 0x400000,
        CVF_STAMINA_DAMAGED = 0x800000,
        CVF_RADS_DAMAGED = 0x1000000,
        CVF_OWNER_IS_NPC = 0x2000000,
        CVF_OWNER_IS_UNDEAD = 0x4000000,
        CVF_OWNER_IS_IN_COMBATANT_FACTION = 0x8000000
    };

    // Q14: our name for the inline flag test the game's GetRadius (0x140d864d0) compiles to; the PDB name is not known
    bool IsDirty(Flags aFlag) const { return (iFlags & aFlag) != aFlag; }

    float fCachedRadius;   // 0x0
    uint8_t unknown004[0x28];
    unsigned int iFlags;   // 0x2c
    uint8_t unknown030[0x30];
};

class BSPathingStreamRead;
class BSPathingStreamWrite;
class BSPathingNumericIDVisitor;
class BSPathingSpace;
class bhkWorld;

// src: PDB 1.10.155 (class BSPathingCell: base, virtual slots 0 to 11, the size 0x10)
class BSPathingCell : public BSIntrusiveRefCounted
{
public:
    virtual ~BSPathingCell();
    virtual unsigned int GetType() const = 0;
    virtual void Write(BSPathingStreamWrite& arStream) const = 0;
    virtual void Read(BSPathingStreamRead& arStream) = 0;
    virtual void FixupNumericID(BSPathingNumericIDVisitor& arVisitor) = 0;
    virtual bool IsEqual(const BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount>& arCell) const = 0;
    virtual void GetSpace(BSTSmartPointer<BSPathingSpace, BSTSmartPointerIntrusiveRefCount>& arSpace) const = 0;
    virtual bhkWorld* GetBhkWorld() const = 0;
    virtual bool QValid() const = 0;
    virtual bool QAttached() const = 0;
    virtual bool QLoaded() const = 0;
    virtual bool IsInSameSpace(const BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount>& arCell) const = 0;
};

class BSNavmeshInfo;

// src: PDB 1.10.155 (class BSPathingLocation: the constructors, the destructor, the assignment, GetCell with its
// parameter, the members at their offsets, the size 0x30)
class BSPathingLocation
{
public:
    BSPathingLocation();
    ~BSPathingLocation();
    BSPathingLocation& operator=(const BSPathingLocation& arLocation);
    const BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount>& GetCell() const;

    NiPoint3 Location;   // 0x0
    const BSNavmeshInfo* pNavMesh;   // 0x10
    const BSTArray<const BSNavmeshInfo*, BSTArrayHeapAllocator>* pNavMeshes;   // 0x18
    BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount> spCell;   // 0x20
    unsigned short usTriangle;   // 0x28
    unsigned char uiFlags;       // 0x2a
    unsigned char uiClientData;  // 0x2b
};

// src: PDB 1.10.155 (class BSPathingStart: SetLocation with its parameter, the members at their offsets, the size 0x38)
class BSPathingStart
{
public:
    void SetLocation(const BSPathingLocation& arLocation)
    {
        unsigned char ucClientData = Location.uiClientData;
        Location = arLocation;
        Location.uiClientData = ucClientData;
    }

    BSPathingLocation Location;   // 0x0
    float Tangent;                // 0x30
};

// src: PDB 1.10.155 (class BSPathingGoal: SetLocation with its parameter, the members at their offsets, the size 0x50)
class BSPathingGoal
{
public:
    void SetLocation(const BSPathingLocation& arLocation)
    {
        unsigned char ucClientData = Location.uiClientData;
        Location = arLocation;
        Location.uiClientData = ucClientData;
    }

    NiPoint3 TargetPoint;              // 0x0
    float fTargetAngleTolerance;       // 0xc
    BSPathingLocation Location;        // 0x10
    float fZDelta;                     // 0x40
    float fGoalRadius;                 // 0x44
    float fNormalizedSpeedAtGoal;      // 0x48
    uint8_t unknown04c[0x4];
};

// src: PDB 1.10.155 (class BSPathingSearchParameters: the enumeration FLAGS, QFlag, SetFlag and ClearFlag with their
// parameters, the members at their offsets, the size 0xc)
class BSPathingSearchParameters
{
public:
    enum FLAGS
    {
        ALLOW_INCOMPLETE_PATH = 1,
        GO_DIRECT_IF_PATHING_FAILS = 2,
        IGNORE_SMOOTHING_IF_FAILS = 4,
        USE_PREFERRED_PATH = 8,
        REQUIRES_HAVOK = 0x10,
        AVOID_PREFERRED_PATH = 0x20,
        MUST_QUEUE = 0x40,
        CAN_SHORTCUT = 0x80,
        ALLOW_UNATTACHED_CELL = 0x100,
        PROCESS_SYNCHRONOUSLY = 0x200,
        RESOLVE_GOAL_TO_CLOSEST = 0x400
    };

    bool QFlag(FLAGS aFlag) const { return (uiFlags & aFlag) != 0; }
    void SetFlag(FLAGS aFlag) { uiFlags |= aFlag; }
    void ClearFlag(FLAGS aFlag) { uiFlags &= ~aFlag; }

    float fPreferredCostFactor;        // 0x0
    float fTangentSmoothingFactor;     // 0x4
    unsigned short uiRetryCount;       // 0x8
    unsigned short uiFlags;            // 0xa
};

// src: PDB 1.10.155 (class BSPathingActorAttributes: the enumeration LOCK_HANDLING_TYPE, SetLockHandlingType with its
// parameter, the members at their offsets, the size 0x20)
class BSPathingActorAttributes
{
public:
    enum LOCK_HANDLING_TYPE
    {
        LOCK_HANDLING_IGNORE = 4,
        LOCK_HANDLING_CANT_OPEN = 8,
        LOCK_HANDLING_USE_LOCK_DATA = 12,
        LOCK_HANDLING_MASK = 12
    };

    void SetLockHandlingType(LOCK_HANDLING_TYPE aeType) { uiData = (uiData & ~LOCK_HANDLING_MASK) | aeType; }

    float fRadius;       // 0x0
    float fHeight;       // 0x4
    float fFloatHeight;  // 0x8
    uint8_t unknown00c[0x4];
    BSTSmartPointer<BSPathingLockData, BSTSmartPointerIntrusiveRefCount> spLockData;   // 0x10
    unsigned int uiData;               // 0x18
    unsigned char ucTraversalFlags;    // 0x1c
    uint8_t unknown01d[0x3];
};

// src: PDB 1.10.155 (class BSPathingRequest: base, virtual slots 0 to 7, SetAllowIncompletePath with its parameter, the
// members at their offsets, the size 0x140; untouched ranges are gaps named by their offset)
class BSPathingRequest : public BSIntrusiveRefCounted
{
public:
    BSPathingRequest();
    virtual ~BSPathingRequest();
    virtual unsigned int GetType() const;
    virtual void CopyTo(BSPathingRequest* apRequest) const;
    virtual void Write(BSPathingStreamWrite& arStream) const;
    virtual void Read(BSPathingStreamRead& arStream);
    virtual void CheckValid() const;
    virtual void PrintDebugText(void* apDebugText) const;
    virtual bool UpdateRequest();

    void SetAllowIncompletePath(bool abAllow)
    {
        if (abAllow)
            SearchParameters.SetFlag(BSPathingSearchParameters::ALLOW_INCOMPLETE_PATH);
        else
            SearchParameters.ClearFlag(BSPathingSearchParameters::ALLOW_INCOMPLETE_PATH);
    }

    BSPathingStart Start;                     // 0x10
    BSPathingGoal Goal;                       // 0x48
    uint8_t unknown098[0x18];
    BSPathingSearchParameters SearchParameters;   // 0xb0
    BSPathingActorAttributes ActorAttributes;     // 0xc0
    uint8_t unknown0e0[0x60];
};

// src: PDB 1.10.155 (class PathingRequest: base, the constructor, the destructor)
class PathingRequest : public BSPathingRequest
{
public:
    PathingRequest();
    virtual ~PathingRequest();
};

// src: PDB 1.10.155 (class BSPathingSolution: base, the constructor, the destructor, FindClosestPointOnVirtualPath and
// FindPointOnVirtualPath with their parameters, the size 0xb0; untouched ranges are gaps named by their offset)
class BSPathingSolution : public BSIntrusiveRefCounted
{
public:
    BSPathingSolution();
    ~BSPathingSolution();
    bool FindClosestPointOnVirtualPath(BSPathingLocation& arLocation, BSPathingLocation& arRetClosestPoint, float& arfRetParameter);
    bool FindPointOnVirtualPath(float afCurrentParameter, float afDist, bool abForward, float& arfOutNewParameter, BSPathingLocation& arOutLocation) const;

    uint8_t unknown004[0xac];
};

// src: PDB 1.10.155 (class BSPathing: BuildPath with its parameters)
class BSPathing
{
public:
    bool BuildPath(const BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount>& aspRequest, const BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount>& aspSolution);
};

// src: PDB 1.10.155 (class Pathing: base, MakePathingLocation with its parameters, the size 0xd8; untouched ranges are
// gaps named by their offset)
class Pathing : public BSPathing
{
public:
    BSPathingLocation MakePathingLocation(const NiPoint3& arLocation, TESObjectCELL* apCell, TESWorldSpace* apWorldSpace);

    uint8_t unknown000[0xd8];
};

// src: PDB 1.10.155 (class IMovementQueryPathingState: base, virtual slots 1 to 2, the size 0x8)
class IMovementQueryPathingState : public IMovementInterface
{
public:
    virtual ~IMovementQueryPathingState();
    virtual bool GetCurrentRequest(BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount>& aspRequest) const = 0;
    virtual bool GetCurrentPath(BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount>& aspSolution) const = 0;
};

// src: PDB 1.10.155 (class template BSTArray: bases, InitialReserve with its parameter, operator[] and the destructor)
template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    T& operator[](unsigned int auiIndex) { return static_cast<T*>(this->QBuffer())[auiIndex]; }
    const T& operator[](unsigned int auiIndex) const { return this->QBuffer()[auiIndex]; }

    bool InitialReserve(unsigned int auiCount)
    {
        return BSTArrayBase::InitialReserve(BSTArrayAllocatorFunctor<TAllocator>(this), auiCount, sizeof(T));
    }

    ~BSTArray()
    {
        if (this->QBuffer())
        {
            this->Deallocate();
            this->size = 0;
        }
    }
};

// src: PDB 1.10.155 (class template BSScrapArray: base)
template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
};

extern NiPointer<PlayerCharacter> pPlayer_2;   // pPlayer
extern Pathing* BSTSingletonSDMBase_pinstanceS_Pathing;   // Pathing singleton instance
extern BSFixedString IMovementQueryPathingState_TypeString;   // IMovementQueryPathingState::TypeString
extern SettingT<GameSettingCollection> fFollowerSpacingAtTeleportDoors;

// src: PC_PDB_2019 0x140d852d0
void Actor::WarpFollowers(const NiPoint3& aLocation, float afAngle, float afPitch, TESObjectCELL* apCell, TESWorldSpace* apWorldspace, bool abUseFollowerSpacing, bool abMoveFollowersEvenIfVisible)
{
    NiPoint3 location = aLocation;
    NiPoint3 direction(-sinf(afAngle), -cosf(afAngle), 0.0f);

    BSScrapArray<Actor*> followers;
    followers.InitialReserve(32);
    CollectFollowers(followers);
    unsigned int uiFollowerCount = followers.size;   // Q14: cached follower count, kept for the bytes (the PDB lists no such local)
    if (uiFollowerCount == 0)
        return;

    bool bIgnoreVisibility = abMoveFollowersEvenIfVisible || pPlayer_2->IsSleepingorResting();
    float fSpacing = abUseFollowerSpacing ? fFollowerSpacingAtTeleportDoors.Float() : 0.0f;

    float fRadius = GetRadius();

    BSPathfindingTemporary<BSPathingSolution> followPosSolution;
    BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> sppath;
    float fstartingParameter = 0.0f;
    bool bUsePath = false;
    BSTSmartPointer<MovementControllerNPC, BSTSmartPointerIntrusiveRefCount> spMovementControllerCopy = spMovementController;
    BSPathingLocation startLoc = BSTSingletonSDMBase_pinstanceS_Pathing->MakePathingLocation(data.Location, apCell, apWorldspace);

    if (spMovementControllerCopy)
    {
        IMovementQueryPathingState* pPathingState = static_cast<IMovementQueryPathingState*>(spMovementControllerCopy->GetInterface(IMovementQueryPathingState_TypeString));
        if (pPathingState && pPathingState->GetCurrentPath(sppath))
        {
            BSPathingLocation startingPathingLoc = BSTSingletonSDMBase_pinstanceS_Pathing->MakePathingLocation(aLocation, apCell, apWorldspace);
            BSPathingLocation ignoreOutLoc;
            if (!sppath->FindClosestPointOnVirtualPath(startingPathingLoc, ignoreOutLoc, fstartingParameter))
                sppath = 0;
        }
    }

    if (!sppath && GetProcessLevel() == 0)
    {
        float fOffset = ComputeOffsetForFollowers(followers, fSpacing);

        NiPoint3 adjustedLoc = location + direction * fOffset;

        BSPathfindingTemporary<PathingRequest> followPosRequest;
        followPosRequest.Start.SetLocation(startLoc);
        followPosRequest.ActorAttributes.SetLockHandlingType(BSPathingActorAttributes::LOCK_HANDLING_CANT_OPEN);
        followPosRequest.Goal.SetLocation(BSTSingletonSDMBase_pinstanceS_Pathing->MakePathingLocation(adjustedLoc, apCell, apWorldspace));
        followPosRequest.SetAllowIncompletePath(true);

        BSTSmartPointer<PathingRequest, BSTSmartPointerIntrusiveRefCount> spRequest(&followPosRequest);
        BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> sppathBack(&followPosSolution);
        if (BSTSingletonSDMBase_pinstanceS_Pathing->BuildPath(BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount>(spRequest), sppathBack))
        {
            sppath = sppathBack;
            fstartingParameter = 0.0f;
            bUsePath = true;
        }
    }

    for (int iFollowerIndex = 0; (unsigned int)iFollowerIndex < uiFollowerCount; ++iFollowerIndex)
    {
        Actor* follower = followers[iFollowerIndex];
        if (!follower)
            continue;
        if (follower->IsDead(false))
            continue;
        if (follower->GetDisabled() || follower->GetDeleted())
            continue;
        if (follower->IsWaiting())
            continue;
        if (pPlayer_2->bTravelUseDoor)
            continue;
        if (!bIgnoreVisibility && follower != pPlayer_2)
        {
            if (follower->Get3D() && (follower->nVisFlags & 7) == 7)
                continue;
        }
        if (!follower->pCurrentProcess)
            continue;

        float fFollowerRadius = follower->GetRadius();
        fRadius += fFollowerRadius * 2.0f + fSpacing;

        if (sppath)
        {
            BSPathingLocation farEnoughLoc;
            float fdummy;
            if (sppath->FindPointOnVirtualPath(fstartingParameter, fRadius, bUsePath, fdummy, farEnoughLoc))
            {
                if (farEnoughLoc.GetCell()->IsInSameSpace(startLoc.GetCell()))
                    location = farEnoughLoc.Location;
            }
        }

        follower->WarpTo(location, afAngle, afPitch, apCell, apWorldspace, follower != this, false, false);
        fRadius += fFollowerRadius;
    }
}

// src: PC_PDB_2019 0x140d864d0
// Q14: same-unit callee defined in the file, as in the original unit
float Actor::GetRadius() const
{
    CachedValues* pCachedValues = pCurrentProcess ? pCurrentProcess->GetCachedValues() : 0;
    if (pCachedValues && !pCachedValues->IsDirty(CachedValues::CVF_RADIUS))
        return pCachedValues->fCachedRadius;
    return CalculateCachedRadius();
}
