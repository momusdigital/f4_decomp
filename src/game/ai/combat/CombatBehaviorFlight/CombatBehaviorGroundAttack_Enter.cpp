// src: PC_PDB_2019 0x1411503c0
// CombatBehaviorGroundAttack::Enter
// Unit: Game/AI/Combat/CombatBehaviorFlight.cpp (CombatBehaviorFlight.obj)
//
// Entering the ground attack a flying creature makes on its target: while the two flight guards
// allow it, take the attacker and the target (each the combat controller's cached pointer when it
// has one, otherwise resolved from its actor handle into a smart pointer held for the length of the
// step) and build a landing path to the target's world location, along the attacker's heading and
// at the optimal range of its weapon.  The target itself and every other high process actor (the
// player included) get an avoid node around them so the landing keeps clear of them, then the path
// is started and the attacker's own actions are disabled for the length of the behaviour.
#include "f4_common.h"
#include "NiRefObject.h"
#include "AITimer.h"
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "NiPoint3.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include <intrin.h>
#include "types/BGSSaveGameBuffer.h"
#include "types/BGSLoadGameBuffer.h"
#include "BSHandleRefObject.h"
#include "types/BGSWorldLocation.h"

inline void* operator new(size_t, void* apWhere) { return apWhere; }
inline void operator delete(void*, void*) { }



// src: PC_PDB_2019 NiPointer<T>  (gamebryo/corelibs/nimain/nismartpointer.h)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) { }

    // A pointer that adopts a reference its caller has already counted.
    enum AdoptReference { ADOPT_REFERENCE };

    NiPointer(T* apObject, AdoptReference) : m_pObject(apObject) { }

    NiPointer(const NiPointer& arPointer) : m_pObject(arPointer.m_pObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }

    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    NiPointer& operator=(T* apObject)
    {
        T* pOldObject = m_pObject;
        if (pOldObject != apObject)
        {
            if (apObject)
                apObject->IncRefCount();

            m_pObject = apObject;

            if (pOldObject)
                pOldObject->DecRefCount();
        }
        return *this;
    }

    // The owner of a pointer that is still needed after the assignment re-reads it in both arms:
    // the interlocked counts are barriers, so the value cannot be carried across them.
    template <class U, class S>
    void AssignThen(T* apObject, U*& arpOut, S& arSource)
    {
        T* pOldObject = m_pObject;
        if (pOldObject != apObject)
        {
            if (apObject)
            {
                apObject->IncRefCount();
                arpOut = arSource.pActor;
            }

            m_pObject = apObject;

            if (pOldObject)
            {
                pOldObject->DecRefCount();
                arpOut = arSource.pActor;
            }
        }
    }

    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

class Actor;

// The form's own interface: only the entry this behaviour calls is named, the ones before it keep
// their slots.
class TESForm
{
public:
    virtual ~TESForm();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void Unk_005();
    virtual void Unk_006();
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
    virtual void Unk_050();
    virtual void Unk_051();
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
    virtual void Unk_074();
    virtual void Unk_075();
    virtual void Unk_076();
    virtual void Unk_077();
    virtual void Unk_078();
    virtual void Unk_079();
    virtual void Unk_080();
    virtual void Unk_081();
    virtual void Unk_082();
    virtual void Unk_083();
    virtual void Unk_084();
    virtual void Unk_085();
    virtual void Unk_086();
    virtual void Unk_087();
    virtual void Unk_088();
    virtual void Unk_089();
    virtual void Unk_090();
    virtual void Unk_091();
    virtual void Unk_092();
    virtual void Unk_093();
    virtual void Unk_094();
    virtual void Unk_095();
    virtual void Unk_096();
    virtual void Unk_097();
    virtual void Unk_098();
    virtual void Unk_099();
    virtual void Unk_100();
    virtual void Unk_101();
    virtual void Unk_102();
    virtual void Unk_103();
    virtual void Unk_104();
    virtual void Unk_105();
    virtual void Unk_106();
    virtual void Unk_107();
    virtual void Unk_108();
    virtual void Unk_109();
    virtual void Unk_110();
    virtual void Unk_111();
    virtual void Unk_112();
    virtual void Unk_113();
    virtual void Unk_114();
    virtual void Unk_115();
    virtual void Unk_116();
    virtual void Unk_117();
    virtual void Unk_118();
    virtual void Unk_119();
    virtual void Unk_120();
    virtual void Unk_121();
    virtual void Unk_122();
    virtual void Unk_123();
    virtual void Unk_124();
    virtual void Unk_125();
    virtual void Unk_126();
    virtual void Unk_127();
    virtual void Unk_128();
    virtual void Unk_129();
    virtual void Unk_130();
    virtual void Unk_131();
    virtual void Unk_132();
    virtual void Unk_133();
    virtual void Unk_134();
    virtual void Unk_135();
    virtual void Unk_136();
    virtual void Unk_137();
    virtual void Unk_138();
    virtual void Unk_139();
    virtual void Unk_140();
    virtual void Unk_141();
    virtual void Unk_142();
    virtual void Unk_143();
    virtual void Unk_144();
    virtual void Unk_145();
    virtual void Unk_146();
    virtual void Unk_147();
    virtual void Unk_148();
    virtual void Unk_149();
    virtual void Unk_150();
    virtual void Unk_151();
    virtual void Unk_152();
    virtual void Unk_153();
    virtual void Unk_154();
    virtual void Unk_155();
    virtual void Unk_156();
    virtual void Unk_157();
    virtual void Unk_158();
    virtual void Unk_159();
    virtual void Unk_160();
    virtual void Unk_161();
    virtual void Unk_162();
    virtual void Unk_163();
    virtual void Unk_164();
    virtual void Unk_165();
    virtual void Unk_166();
    virtual void Unk_167();
    virtual void Unk_168();
    virtual void Unk_169();
    virtual void Unk_170();
    virtual void Unk_171();
    virtual void Unk_172();
    virtual void Unk_173();
    virtual void Unk_174();
    virtual void Unk_175();
    virtual void Unk_176();
    virtual void Unk_177();
    virtual void Unk_178();
    virtual void Unk_179();
    virtual void Unk_180();
    virtual void Unk_181();
    virtual void Unk_182();
    virtual void Unk_183();
    virtual void Unk_184();
    virtual void Unk_185();
    virtual void Unk_186();
    virtual void Unk_187();
    virtual void Unk_188();
    virtual void Unk_189();
    virtual void Unk_190();
    virtual void Unk_191();
    virtual void Unk_192();
    virtual void Unk_193();
    virtual void Unk_194();
    virtual void Unk_195();
    virtual void Unk_196();
    virtual void Unk_197();
    virtual void Unk_198();

    uint64_t SourceFiles_pArray;
    uint64_t unk010;
    uint64_t unk018;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    BGSWorldLocation GetWorldLocation() const;            // 0x14040bcb0

    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t pSinksA_pBuffer;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t pPendingRegistersA_pBuffer;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t pPendingUnregistersA_pBuffer;
    uint64_t unk0a0;
    uint64_t unk0a8;
    uint64_t unk0b0;
    uint64_t pParentCell;
    uint64_t unk0c0;
    uint64_t unk0c8;
    NiPoint3 Position;                   // +0x0d0  the reference's own location
    unsigned int unk0dc;
};

class MagicTarget
{
public:
    virtual ~MagicTarget();

    uint64_t pPostUpdateDispelList;
    uint64_t unk010;
};

class IMovementState
{
public:
    virtual ~IMovementState();
};

// src: PC_PDB_2019 ActorState  (game/ai/actorstate.h)
class ActorState : public IMovementState
{
public:
    unsigned int nMoveMode : 14;
    unsigned int nFlyState : 3;
    unsigned int nLifeState : 4;
    unsigned int nKnockState : 4;
    unsigned int nMeleeAttackState : 3;
    unsigned int bTalkingToPlayer : 1;
    unsigned int bForceRun : 1;
    unsigned int bForceSneak : 1;
    unsigned int bHeadTracking : 1;

    unsigned int uiStateFlags;
};

class Actor : public TESObjectREFR, public MagicTarget, public ActorState
{
public:
    virtual float GetHeading();                           // the actor's facing, vtable +0x638

    float GetRadius() const;                              // 0x140d864d0
};

class PlayerCharacter : public Actor
{
};

// The player, kept by the game in a pointer of its own.
extern PlayerCharacter* pPlayer_2;

// src: PC_PDB_2019 BSUntypedPointerHandle<21,5>  (bscore/bspointerhandlemanager.h)
template <unsigned int FREE_LIST_BITS, unsigned int AGE_SHIFT>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() { }
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : iBits(arHandle.iBits) { }
    BSUntypedPointerHandle& operator=(const BSUntypedPointerHandle& arHandle)
    {
        iBits = arHandle.iBits;
        return *this;
    }

    unsigned int iBits;
};

template <class T, class H>
class BSPointerHandle : public H
{
public:
    BSPointerHandle() { }
    BSPointerHandle(const BSPointerHandle& arHandle) : H(arHandle) { }
    BSPointerHandle& operator=(const BSPointerHandle& arHandle)
    {
        H::operator=(arHandle);
        return *this;
    }
};

class HandleManager;

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;

template <class T, class M>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle,
                                NiPointer<T>& arspOut);
};

// The same resolve under the placeholder name the pack resolves by address, for the one holder the
// resolve does not publish: it only reads the handle it is given and writes the smart pointer it is
// handed.
__declspec(noalias) bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(const ActorHandle& arHandle, NiPointer<Actor>& arspOut);

// The null actor handle (BSUntypedPointerHandle<21,5>::hNull).
extern const ActorHandle BSUntypedPointerHandle_21_5_hNull;

// src: PC_PDB_2019 CombatFlagsT<T>  (game/ai/combat/combatdefs.h)
template <class T>
class CombatFlagsT
{
public:
    CombatFlagsT(const T& arFlags) : Flags(arFlags) { }

    T Flags;
};


// src: PC_PDB_2019 CombatObject  (game/ai/combat/combatobject.h)
class CombatObject : public NiRefObject
{
public:
    virtual int GetObjectType() const;
    virtual void SaveGame(BGSSaveGameBuffer* apBuffer) const;
    virtual void LoadGame(BGSLoadGameBuffer* apBuffer);
    virtual void Update();
    virtual void Queue();
};

// src: PC_PDB_2019 BSPathingAvoidNode  (bspathfinding/bspathingavoidnode.h)
class BSPathingAvoidNode
{
public:
    // The node shapes; only the first one (one point and a radius) is used here.
    enum AVOID_NODE_TYPE
    {
        AVOID_NODE_TYPE_POINT = 0,
        AVOID_NODE_TYPE_SEGMENT = 1
    };

    BSPathingAvoidNode(const NiPoint3& arPoint, float afRadius, float afCost, AVOID_NODE_TYPE aeType)
        : Point1(arPoint), fRadius(afRadius), fCost(afCost), eType(aeType)
    {
    }

    NiPoint3 Point1;
    NiPoint3 Point2;
    float fRadius;
    float fCost;
    AVOID_NODE_TYPE eType;
};

// src: PC_PDB_2019 CombatPath  (game/ai/combat/combatpath.h)
class CombatPath : public CombatObject
{
public:
    virtual void Start();                                         // 0x1411d91a0

    void AddAvoidNode(const BSPathingAvoidNode& arNode);          // 0x1411da540
};


// The element count and the inline block of a BSTSmallArray: the count's low 31 bits are the
// capacity, the top bit says the block is the array's own storage.  src: RTTI (class key)
class BSTSmallArrayHeapAllocatorCore
{
public:
    void Deallocate();                                                             // 0x141b11be0

    unsigned int uiCapacity : 31;
    unsigned int bLocal : 1;
    unsigned int uiPad;
};

template <unsigned int N>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore
{
public:
    BSTSmallArrayHeapAllocator()
    {
        uiCapacity = 0;
        bLocal = 1;
    }

    void* QBuffer() { return bLocal ? aLocal : pHeap; }

    union
    {
        void* pHeap;
        char aLocal[N];
    };
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    ~BSTArray()
    {
        if (this->bLocal || this->pHeap != 0)
        {
            this->Deallocate();
            size = 0;
        }
    }

    template <class U> uint32_t Add(U aItem);

    uint32_t QSize() const { return size; }

    T* QBuffer() { return static_cast<T*>(Allocator::QBuffer()); }

    T& operator[](uint32_t auiIndex) { return QBuffer()[auiIndex]; }
};

// src: PC_PDB_2019 BSTSmallArray<T,N>  (bscore/bstarray.h)
template <class T, unsigned int N>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<N * sizeof(T)> >
{
};

// src: PC_PDB_2019 FindLandingAvoidActorsFunctor  (game/ai/combat/combatbehaviorflight.cpp)
struct FindLandingAvoidActorsFunctor
{
    BSTSmallArray<Actor*, 128> Array;
};

// src: PC_PDB_2019 ProcessLists  (game/ai/processlists.h)
class ProcessLists
{
public:
    template <class T> void ForHighProcessArray(T& arFunctor) const;               // 0x141156890
};

// ProcessLists::pinstanceS, the process list singleton (a static of its own unit, so it keeps its
// placeholder name).  src: PC_PDB_2019 0x1458cee98
extern ProcessLists* BSTSingletonSDMBase_pinstanceS_ProcessLists;

// src: PC_PDB_2019 CombatDisableActionController  (game/ai/combat/combatbehaviormisc.h)
class CombatDisableActionController : public CombatObject
{
public:
    CombatDisableActionController(Actor* apActor);      // 0x14116f990

    ActorHandle hActor;                                 // +0x10
};

class CombatBehaviorStack
{
public:
    unsigned char* pBuffer;
    unsigned int uiBufferSize;
    unsigned int uiSize;
};

// src: PC_PDB_2019 BSTTuple<T1,T2>  (bscore/bsttuple.h)
template <class T1, class T2>
class BSTTuple
{
public:
    T1 First;
    T2 Second;
};

class CombatBehaviorTreeNode;
class CombatBehaviorController;

// src: PC_PDB_2019 CombatBehaviorThread  (game/ai/combat/combatbehaviorthread.h)
class CombatBehaviorThread
{
public:
    class ObjectPtr
    {
    public:
        CombatBehaviorThread* pThread;
        unsigned int uiStackIndex;
    };

    static CombatBehaviorThread* GetCurrentThread();

    void SetFailed(bool abFailed);      // 0x1410c7fd0
    void Ascend();                      // 0x1410c7be0

    CombatBehaviorStack Stack;                                                      // +0x000
    BSTSmallArray<BSTTuple<const CombatBehaviorTreeNode*, unsigned int>, 16>
        StackFrameArray;                                                            // +0x010
    unsigned int uiStackPosition;                                                   // +0x120
    unsigned int unk124;
    ObjectPtr ContextPtr;                                                           // +0x128
    const CombatBehaviorTreeNode* pCurrentNode;                                     // +0x138
    const CombatBehaviorTreeNode* pPreviousNode;                                    // +0x140
    int eStatus;                                                                    // +0x148
    int eState;                                                                     // +0x14c
    CombatFlagsT<int> Flags;                                                        // +0x150
    unsigned int uiThreadID;                                                        // +0x154
    CombatBehaviorController* pController;                                          // +0x158
    CombatBehaviorThread* pParentThread;                                            // +0x160
    BSTSmallArray<CombatBehaviorThread*, 4> ChildThreadArray;                       // +0x168
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

inline CombatBehaviorThread* CombatBehaviorThread::GetCurrentThread()
{
    return CombatBehaviorController_pCurrentThread;
}

// src: PC_PDB_2019 CombatInventory  (game/ai/combat/combatinventory.h)
class CombatInventory
{
public:
    uint64_t InventoryData[54];                      // +0x000
    float fMaxRange;                                 // +0x1b0
    float fOptimalMinRange;                          // +0x1b4
    unsigned int fOptimalMaxRange;
    float fLandingAvoidRadius;                       // +0x1bc
};

// src: PC_PDB_2019 CombatController  (game/ai/combat/combatcontroller.h)
class CombatController
{
public:
    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t Map_pTerminator;
    uint64_t unk020;
    uint64_t Map_pTable;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t pCombatGroup;
    uint64_t pCombatState;
    CombatInventory* pCombatInventory;               // +0x050
    uint64_t pCombatBlackboard;
    CombatBehaviorController* pBehaviorController;   // +0x060
    ActorHandle hAttacker;                           // +0x068
    ActorHandle hTarget;                             // +0x06c
    ActorHandle hLastTarget;                         // +0x070
    unsigned int eCurrentStance;
    uint64_t unk078;
    uint64_t pCurrentCombatStyle;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t AimControllerArray_pBuffer;
    uint64_t unk0a0;
    uint64_t unk0a8;
    uint64_t pActiveAimController;
    uint64_t pCurrentAimController;
    uint64_t ViewControllerArray_pBuffer;
    uint64_t unk0c8;
    uint64_t unk0d0;
    uint64_t pActiveViewController;
    uint64_t CombatAreaArray_pBuffer;
    uint64_t unk0e8;
    uint64_t unk0f0;
    uint64_t pActiveCombatArea;
    uint64_t TargetSelectorArray_pBuffer;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t spDefaultTargetSelector_m_pObject;
    uint64_t pActiveTargetSelector;
    uint64_t CombatObjectArray_pBuffer;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t BehaviorTreeMap_pTerminator;
    uint64_t unk160;
    uint64_t BehaviorTreeMap_pTable;
    unsigned int uiCacheCount;                       // +0x170
    unsigned int unk174;
    NiPointer<Actor> spCachedAttacker;               // +0x178
    NiPointer<Actor> spCachedTarget;                 // +0x180
    bool bFirstUpdate;                               // +0x188
};

// src: PC_PDB_2019 CombatBehaviorController  (game/ai/combat/combatbehaviorcontroller.h)
class CombatBehaviorController
{
public:
    uint64_t ResourceMap[6];                     // +0x000
    uint64_t ThreadArray[3];                     // +0x030
    uint64_t CurrentThreadStack[3];              // +0x048
    CombatBehaviorThread* pDefaultThread;        // +0x060
    CombatController* pCombatController;         // +0x068
    unsigned int uiNextThreadID;                 // +0x070
};

// An actor named by the combat controller: its cached pointer, and the handle to resolve when
// there is none.
struct CombatActorRef
{
    Actor* pActor;
    ActorHandle hActor;
};

// An actor held for the length of a behaviour step: the smart pointer that keeps a resolved actor
// alive, and the pointer to use (the resolved one, or the controller's cached one).
struct CombatActorPtr
{
    NiPointer<Actor> spActor;
    Actor* pActor;
};


class CombatBehaviorAccessors
{
public:
    // src: PC_PDB_2019 0x140870280
    static void Fail()
    {
        CombatBehaviorThread* const pThread = CombatBehaviorThread::GetCurrentThread();
        pThread->SetFailed(true);
        pThread->Ascend();
    }
};

// The landing spots a landing path may aim for.
enum LANDING_TYPE
{
    LANDING_TYPE_NEAR = 0,
    LANDING_TYPE_MARKER = 1
};

class CombatPathUtilities
{
public:
    // src: PC_PDB_2019 0x1411f8800
    static CombatPath* CreateLandingPath(Actor* apActor, const BGSWorldLocation& arLocation,
                                         float afAngle, float afDistance,
                                         LANDING_TYPE aeType, CombatFlagsT<__int64> aFlags);
};

// The two flight guards every flight behaviour reads before it builds a path.
extern unsigned int CombatBehaviorTrackedFlightAction_uiActiveCount;
extern unsigned int CombatBehaviorTrackedFlightAction_CombatBehaviorLand_uiActiveCount;

class CombatBehaviorAction
{
};

template <class TContext, class TParent>
class CombatBehaviorContextChild : public TParent
{
};

template <class TContext>
class CombatBehaviorContextAction
    : public CombatBehaviorContextChild<TContext, CombatBehaviorAction>
{
};

class CombatBehaviorContextFlight;

template <class TAction>
class CombatBehaviorTrackedFlightAction
    : public CombatBehaviorContextAction<CombatBehaviorContextFlight>
{
};


// src: PC_PDB_2019 CombatBehaviorGroundAttack  (game/ai/combat/combatbehaviorflight.h)
class CombatBehaviorGroundAttack
    : public CombatBehaviorTrackedFlightAction<CombatBehaviorGroundAttack>
{
public:
    void Enter();

    NiPointer<CombatPath> spPath;                                           // +0x00
    NiPointer<CombatDisableActionController> spDisableActionController;     // +0x08
    AITimer WaitTimer;                                                      // +0x10
};

// src: PC_PDB_2019 0x1411503c0
void CombatBehaviorGroundAttack::Enter()
{
    if (CombatBehaviorTrackedFlightAction_uiActiveCount <= 1 && CombatBehaviorTrackedFlightAction_CombatBehaviorLand_uiActiveCount <= 1)
    {
        CombatBehaviorController* const pController =
            CombatBehaviorThread::GetCurrentThread()->pController;
        CombatController* const pCombatController = pController->pCombatController;
        const ActorHandle hContext = pCombatController->hAttacker;
        CombatActorRef kRef;
        kRef.pActor = pCombatController->spCachedAttacker.m_pObject;
        kRef.hActor = kRef.pActor ? BSUntypedPointerHandle_21_5_hNull : hContext;
        CombatActorPtr spattacker;
        Actor* pAttacker = kRef.pActor;
        if (kRef.hActor.iBits)
        {
            BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(
                kRef.hActor, spattacker.spActor);
            pAttacker = spattacker.spActor.m_pObject;
        }
        spattacker.pActor = pAttacker;

        CombatActorPtr sptarget;
        CombatController* const pTargetController =
            CombatBehaviorThread::GetCurrentThread()->pController->pCombatController;
        const ActorHandle hTargetContext = pTargetController->hTarget;
        Actor* const pCachedTarget = pTargetController->spCachedTarget.m_pObject;
        CombatActorRef kTargetRef;
        kTargetRef.hActor = pCachedTarget ? BSUntypedPointerHandle_21_5_hNull : hTargetContext;
        kTargetRef.pActor = pCachedTarget;
        if (kTargetRef.hActor.iBits)
        {
            BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(
                kTargetRef.hActor, sptarget.spActor);
            sptarget.pActor = sptarget.spActor.m_pObject;
        }
        else
        {
            sptarget.pActor = kTargetRef.pActor;
        }

        const CombatInventory* const pInventory = CombatBehaviorThread::GetCurrentThread()
                                                      ->pController->pCombatController
                                                      ->pCombatInventory;
        const float fDistance = pInventory->fOptimalMinRange;
        const float fAvoidRadius = pInventory->fLandingAvoidRadius;

        const float fRadius = pAttacker->GetRadius();
        const BGSWorldLocation targetWorldLoc = sptarget.pActor->GetWorldLocation();

        // The holder takes the new path and drops the old one; the attacker is read from its holder
        // again after each reference count, the state the counts leave the step's own pointer in.
        spPath.AssignThen(CombatPathUtilities::CreateLandingPath(pAttacker, targetWorldLoc,
                                                                pAttacker->GetHeading(), fDistance,
                                                                LANDING_TYPE_MARKER, 5),
                          pAttacker, spattacker);

        spPath->AddAvoidNode(BSPathingAvoidNode(targetWorldLoc.Point, fAvoidRadius, 1000.0f,
                                                BSPathingAvoidNode::AVOID_NODE_TYPE_POINT));

        FindLandingAvoidActorsFunctor functor;
        BSTSingletonSDMBase_pinstanceS_ProcessLists->ForHighProcessArray(functor);

        // The player is kept out of the way too: its reference is counted here, and the attacker is
        // read from its holder again after the count.
        PlayerCharacter* const pPlayer = pPlayer_2;
        if (pPlayer != 0)
        {
            pPlayer->IncRefCount();
            pAttacker = spattacker.pActor;
        }

        functor.Array.Add(
            NiPointer<PlayerCharacter>(pPlayer, NiPointer<PlayerCharacter>::ADOPT_REFERENCE));

        for (uint32_t i = 0; i < functor.Array.QSize(); ++i)
        {
            if (functor.Array[i] != pAttacker && functor.Array[i] != sptarget.pActor)
            {
                Actor* const pAvoidActor = functor.Array[i];
                __declspec(align(4)) BSPathingAvoidNode kNode(
                    pAvoidActor->Position, functor.Array[i]->GetRadius() + fRadius, 1000.0f,
                    BSPathingAvoidNode::AVOID_NODE_TYPE_POINT);
                spPath->AddAvoidNode(kNode);
            }
        }

        spPath->Start();

        void* const pStorage = MemoryManager::Instance().Allocate(
            sizeof(CombatDisableActionController), 0, false);

        spDisableActionController = pStorage != 0
            ? new (pStorage) CombatDisableActionController(pAttacker)
            : 0;
    }
    else
    {
        CombatBehaviorAccessors::Fail();
    }
}
