// Functions of game/ai/AIProcess in the original source (src: PDB 1.10.155).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "IKeywordFormBase.h"
#include "ActorValueOwner.h"
#include "AITimer.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "BSSimpleList.h"
#include "BSTArray.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include "BSScrapArray.h"
#include "MemoryManager.h"
#include "NiPoint3.h"
#include "Setting.h"
#include "Actor.h"
#include "AIProcess.h"
#include <new>
#include "shared/BGSEquipIndex.h"
#include "shared/IProcedureTreeExecState.h"
#include "shared/BGSPackageDataList.h"
#include "NiAVObject.h"
#include "BSHandleRefObject.h"
#include "NiPointer.h"
#include "shared/HandleManager.h"
#include "shared/BGSObjectInstance.h"
#include "NiPoint3A.h"
#include "BSTArray_inst.h"
#include "BSTEventSink.h"
#include "BSTEventSource.h"
#include "IAnimationGraphManagerHolder.h"
#include "OBJ_REFR.h"
#include "types/IVisitProcedures.h"
#include "types/ActorPackageData.h"
#include "types/MiddleLowProcessData.h"
#include "types/MiddleHighProcessData.h"
#include "types/HighProcessData.h"
#include "types/TESPackage.h"
#include "types/ExtraDataList.h"
#include "types/BGSEquipSlot.h"
#include "types/EquippedItemData.h"
#include "types/BSAnimationGraphEvent.h"
#include "types/BGSKeyword.h"
#include "types/TESObjectCELL.h"
#include "types/PackageTarget.h"
#include "types/PackageLocation.h"
#include "BSReadWriteLock.h"

// @f4 0x140e28af0  game/ai/AIProcess.cpp:444
namespace ns_AIProcess_VisitProcedureTree {
// The thread's current memory context.
extern __declspec(thread) uint32_t etMemContextS;

class TESQuest;
class BGSProcessContext;


class IProcedureTreeItem
{
public:
    virtual ~IProcedureTreeItem();                                                // 00
    virtual void Copy(const IProcedureTreeItem* source, void* owner);              // 08
    virtual void InitItem();                                                      // 10
    virtual void Load(void* file);                                                // 18
    virtual void Process(BGSProcessContext& context) const = 0;                   // 20
    virtual void ValidateItem() const;                                            // 28
    virtual void GetChildren() const;                                             // 30
    virtual IProcedureTreeExecState* CreateExecState() const = 0;                 // 38
    virtual bool GetSucceedsPackage() const;                                      // 40
};

class TESCustomPackageData
{
public:
    const IProcedureTreeItem* GetProcedureTree() const;
};

class TESPackage
{
public:
    TESCustomPackageData* GetCustomPackageData() const;

    char pad00[0x70];
    TESQuest* ownerQuest;  // 70
};


class CustomActorPackageData : public ActorPackageData
{
public:
    BGSPackageDataList packageData;  // 08
};

class ActorPackage
{
public:
    IProcedureTreeExecState* GetProcedureExecState() const;
    void SetProcedureExecState(IProcedureTreeExecState* state);
    void ResetFlagsFromBasePackage();

    BSSpinLock packageLock;          // 00
    TESPackage* package;             // 08
    CustomActorPackageData* data;    // 10
};

class BGSProcessParams
{
public:
    BGSProcessParams(Actor& actor, ActorPackage& package, TESQuest* quest, BGSPackageDataList& packageData,
                     bool resetFlags, IVisitProcedures& visitor, float timeDelta, bool succeeded, bool initOnly);

    Actor* actor;                 // 00
    TESQuest* quest;              // 08
    BGSPackageDataList* data;     // 10
    ActorPackage* package;        // 18
    IVisitProcedures* visitor;    // 20
    float timeDelta;              // 28
    uint32_t level;               // 2c
    bool succeeded;               // 30
    bool resetFlags;              // 31
    bool reprocess;               // 32
    bool done;                    // 33
    bool initOnly;                // 34
};

class BGSProcessContext
{
public:
    BGSProcessContext(BGSProcessParams& params, IProcedureTreeExecState* execState, bool succeedsPackage) :
        params(&params), execState(execState), nodeDone(false), nodeSucceeded(false), succeedsPackage(succeedsPackage)
    {
    }

    BGSProcessParams* params;            // 00
    IProcedureTreeExecState* execState;  // 08
    bool nodeDone;                       // 10
    bool nodeSucceeded;                  // 11
    bool succeedsPackage;                // 12
};

class MemoryContextScope
{
public:
    explicit MemoryContextScope(uint32_t context) : previous(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = previous; }

private:
    uint32_t previous;
};

class AIProcess
{
public:
    bool VisitProcedureTree(Actor& actor, ActorPackage& package, IVisitProcedures& visitor, float timeDelta,
                            bool resetFlags, bool succeeded, bool initOnly);
    ActorPackage* GetActorPackageThatIsRunning();
};

// src: PC_PDB_2019 0x140e28af0
bool AIProcess::VisitProcedureTree(Actor& arActor, ActorPackage& arActorPack, IVisitProcedures& arVisitor, float afSeconds,
                                   bool abEvaluateConditions, bool abPackageDone, bool abLoadIntoFurniture)
{
    MemoryContextScope scope(0x70);
    arActorPack.packageLock.Lock();
    bool result = false;
    TESPackage* basePackage = arActorPack.package;
    if (basePackage) {
        TESCustomPackageData* customData = basePackage->GetCustomPackageData();
        if (customData) {
            const IProcedureTreeItem* tree = customData->GetProcedureTree();
            if (tree && arActorPack.data) {
                BGSPackageDataList& packageData = arActorPack.data->packageData;
                IProcedureTreeExecState* execState = arActorPack.GetProcedureExecState();
                if (!execState) {
                    execState = tree->CreateExecState();
                    arActorPack.SetProcedureExecState(execState);
                }
                if (abEvaluateConditions) {
                    arActorPack.ResetFlagsFromBasePackage();
                }
                BGSProcessParams processParams(arActor, arActorPack, basePackage->ownerQuest, packageData, abEvaluateConditions, arVisitor,
                                        afSeconds, abPackageDone, abLoadIntoFurniture);
                BGSProcessContext processContext(processParams, execState, tree->GetSucceedsPackage());
                uint32_t passes = 0;
                bool running;
                do {
                    processParams.reprocess = false;
                    tree->Process(processContext);
                    ++passes;
                    running = GetActorPackageThatIsRunning() == &arActorPack;
                } while (processParams.reprocess && passes < 20 && running);
                result = running && processParams.succeeded;
            }
        }
    }
    arActorPack.packageLock.Unlock();
    return result;
}
}   // namespace ns_AIProcess_VisitProcedureTree

// @f4 0x140e28d10  game/ai/AIProcess.cpp:515
namespace ns_AIProcess_InitActorAnimPose {
// The thread's current memory context id (a field of the thread-local block).
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for a scope.  Reasoned name.
struct MemoryContextScope
{
	MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
	~MemoryContextScope() { etMemContextS = saved; }

	uint32_t saved;
};

class Actor;

// src: PC_PDB_2019 (FLY_STATE)
enum FLY_STATE
{
	FLY_STATE_NONE = 0,
	FLY_STATE_TAKEOFF = 1,
	FLY_STATE_CRUISING = 2
};

// src: PC_PDB_2019 (TESPackage; PACKAGE_DATA.cPackType at 0x24)
class TESPackage
{
public:
	char cFormHeader[0x24];  // TESForm part, not used here
	char cPackType;          // 24
};

// src: PC_PDB_2019 (class ActorPackage: lock, package, ..., the package flags copied from the base package)
class ActorPackage
{
public:
	BSSpinLock PackageLock;        // 00
	TESPackage* pPackage;          // 08
	char unk10[0x24 - 0x10];
	unsigned int uiPackageFlags;   // 24

	bool IsPackageFlagSet(unsigned int auiFlag) const { return (uiPackageFlags >> auiFlag) & 1; }
};

// src: PC_PDB_2019 (IVisitProcedures, BGSVisitProceduresInitActorAnimPose)
class IVisitProcedures
{
public:
	virtual bool VisitProcedure(void* apProcedure);
};

class BGSVisitProceduresInitActorAnimPose : public IVisitProcedures
{
public:
	virtual bool VisitProcedure(void* apProcedure);
};

// src: PC_PDB_2019 (ActorState; slot 34 sets the pose-state bits, reasoned name)
class ActorState
{
public:
	virtual ~ActorState();
		virtual void VirtualSlot01();
		virtual void VirtualSlot02();
		virtual void VirtualSlot03();
		virtual void VirtualSlot04();
		virtual void VirtualSlot05();
		virtual void VirtualSlot06();
		virtual void VirtualSlot07();
		virtual void VirtualSlot08();
		virtual void VirtualSlot09();
		virtual void VirtualSlot10();
		virtual void VirtualSlot11();
		virtual void VirtualSlot12();
		virtual void VirtualSlot13();
		virtual void VirtualSlot14();
		virtual void VirtualSlot15();
		virtual void VirtualSlot16();
		virtual void VirtualSlot17();
		virtual void VirtualSlot18();
		virtual void VirtualSlot19();
		virtual void VirtualSlot20();
		virtual void VirtualSlot21();
		virtual void VirtualSlot22();
		virtual void VirtualSlot23();
		virtual void VirtualSlot24();
		virtual void VirtualSlot25();
		virtual void VirtualSlot26();
		virtual void VirtualSlot27();
		virtual void VirtualSlot28();
		virtual void VirtualSlot29();
		virtual void VirtualSlot30();
		virtual void VirtualSlot31();
		virtual void VirtualSlot32();
		virtual void VirtualSlot33();
		virtual void SetPoseState(unsigned int auiState);

	unsigned int uiFlags1;            // 08
	unsigned int bFlag0 : 1;          // 0C
	unsigned int uiPoseState : 3;
};

// src: PC_PDB_2019 (Actor; vtable slots 140 = TESObjectREFR::Get3D, 206 = PutActorOnMountQuick)
class ActorBase
{
public:
	virtual ~ActorBase();
		virtual void VirtualSlot01();
		virtual void VirtualSlot02();
		virtual void VirtualSlot03();
		virtual void VirtualSlot04();
		virtual void VirtualSlot05();
		virtual void VirtualSlot06();
		virtual void VirtualSlot07();
		virtual void VirtualSlot08();
		virtual void VirtualSlot09();
		virtual void VirtualSlot10();
		virtual void VirtualSlot11();
		virtual void VirtualSlot12();
		virtual void VirtualSlot13();
		virtual void VirtualSlot14();
		virtual void VirtualSlot15();
		virtual void VirtualSlot16();
		virtual void VirtualSlot17();
		virtual void VirtualSlot18();
		virtual void VirtualSlot19();
		virtual void VirtualSlot20();
		virtual void VirtualSlot21();
		virtual void VirtualSlot22();
		virtual void VirtualSlot23();
		virtual void VirtualSlot24();
		virtual void VirtualSlot25();
		virtual void VirtualSlot26();
		virtual void VirtualSlot27();
		virtual void VirtualSlot28();
		virtual void VirtualSlot29();
		virtual void VirtualSlot30();
		virtual void VirtualSlot31();
		virtual void VirtualSlot32();
		virtual void VirtualSlot33();
		virtual void VirtualSlot34();
		virtual void VirtualSlot35();
		virtual void VirtualSlot36();
		virtual void VirtualSlot37();
		virtual void VirtualSlot38();
		virtual void VirtualSlot39();
		virtual void VirtualSlot40();
		virtual void VirtualSlot41();
		virtual void VirtualSlot42();
		virtual void VirtualSlot43();
		virtual void VirtualSlot44();
		virtual void VirtualSlot45();
		virtual void VirtualSlot46();
		virtual void VirtualSlot47();
		virtual void VirtualSlot48();
		virtual void VirtualSlot49();
		virtual void VirtualSlot50();
		virtual void VirtualSlot51();
		virtual void VirtualSlot52();
		virtual void VirtualSlot53();
		virtual void VirtualSlot54();
		virtual void VirtualSlot55();
		virtual void VirtualSlot56();
		virtual void VirtualSlot57();
		virtual void VirtualSlot58();
		virtual void VirtualSlot59();
		virtual void VirtualSlot60();
		virtual void VirtualSlot61();
		virtual void VirtualSlot62();
		virtual void VirtualSlot63();
		virtual void VirtualSlot64();
		virtual void VirtualSlot65();
		virtual void VirtualSlot66();
		virtual void VirtualSlot67();
		virtual void VirtualSlot68();
		virtual void VirtualSlot69();
		virtual void VirtualSlot70();
		virtual void VirtualSlot71();
		virtual void VirtualSlot72();
		virtual void VirtualSlot73();
		virtual void VirtualSlot74();
		virtual void VirtualSlot75();
		virtual void VirtualSlot76();
		virtual void VirtualSlot77();
		virtual void VirtualSlot78();
		virtual void VirtualSlot79();
		virtual void VirtualSlot80();
		virtual void VirtualSlot81();
		virtual void VirtualSlot82();
		virtual void VirtualSlot83();
		virtual void VirtualSlot84();
		virtual void VirtualSlot85();
		virtual void VirtualSlot86();
		virtual void VirtualSlot87();
		virtual void VirtualSlot88();
		virtual void VirtualSlot89();
		virtual void VirtualSlot90();
		virtual void VirtualSlot91();
		virtual void VirtualSlot92();
		virtual void VirtualSlot93();
		virtual void VirtualSlot94();
		virtual void VirtualSlot95();
		virtual void VirtualSlot96();
		virtual void VirtualSlot97();
		virtual void VirtualSlot98();
		virtual void VirtualSlot99();
		virtual void VirtualSlot100();
		virtual void VirtualSlot101();
		virtual void VirtualSlot102();
		virtual void VirtualSlot103();
		virtual void VirtualSlot104();
		virtual void VirtualSlot105();
		virtual void VirtualSlot106();
		virtual void VirtualSlot107();
		virtual void VirtualSlot108();
		virtual void VirtualSlot109();
		virtual void VirtualSlot110();
		virtual void VirtualSlot111();
		virtual void VirtualSlot112();
		virtual void VirtualSlot113();
		virtual void VirtualSlot114();
		virtual void VirtualSlot115();
		virtual void VirtualSlot116();
		virtual void VirtualSlot117();
		virtual void VirtualSlot118();
		virtual void VirtualSlot119();
		virtual void VirtualSlot120();
		virtual void VirtualSlot121();
		virtual void VirtualSlot122();
		virtual void VirtualSlot123();
		virtual void VirtualSlot124();
		virtual void VirtualSlot125();
		virtual void VirtualSlot126();
		virtual void VirtualSlot127();
		virtual void VirtualSlot128();
		virtual void VirtualSlot129();
		virtual void VirtualSlot130();
		virtual void VirtualSlot131();
		virtual void VirtualSlot132();
		virtual void VirtualSlot133();
		virtual void VirtualSlot134();
		virtual void VirtualSlot135();
		virtual void VirtualSlot136();
		virtual void VirtualSlot137();
		virtual void VirtualSlot138();
		virtual void VirtualSlot139();
		virtual NiAVObject* Get3D() const;
		virtual void VirtualSlot141();
		virtual void VirtualSlot142();
		virtual void VirtualSlot143();
		virtual void VirtualSlot144();
		virtual void VirtualSlot145();
		virtual void VirtualSlot146();
		virtual void VirtualSlot147();
		virtual void VirtualSlot148();
		virtual void VirtualSlot149();
		virtual void VirtualSlot150();
		virtual void VirtualSlot151();
		virtual void VirtualSlot152();
		virtual void VirtualSlot153();
		virtual void VirtualSlot154();
		virtual void VirtualSlot155();
		virtual void VirtualSlot156();
		virtual void VirtualSlot157();
		virtual void VirtualSlot158();
		virtual void VirtualSlot159();
		virtual void VirtualSlot160();
		virtual void VirtualSlot161();
		virtual void VirtualSlot162();
		virtual void VirtualSlot163();
		virtual void VirtualSlot164();
		virtual void VirtualSlot165();
		virtual void VirtualSlot166();
		virtual void VirtualSlot167();
		virtual void VirtualSlot168();
		virtual void VirtualSlot169();
		virtual void VirtualSlot170();
		virtual void VirtualSlot171();
		virtual void VirtualSlot172();
		virtual void VirtualSlot173();
		virtual void VirtualSlot174();
		virtual void VirtualSlot175();
		virtual void VirtualSlot176();
		virtual void VirtualSlot177();
		virtual void VirtualSlot178();
		virtual void VirtualSlot179();
		virtual void VirtualSlot180();
		virtual void VirtualSlot181();
		virtual void VirtualSlot182();
		virtual void VirtualSlot183();
		virtual void VirtualSlot184();
		virtual void VirtualSlot185();
		virtual void VirtualSlot186();
		virtual void VirtualSlot187();
		virtual void VirtualSlot188();
		virtual void VirtualSlot189();
		virtual void VirtualSlot190();
		virtual void VirtualSlot191();
		virtual void VirtualSlot192();
		virtual void VirtualSlot193();
		virtual void VirtualSlot194();
		virtual void VirtualSlot195();
		virtual void VirtualSlot196();
		virtual void VirtualSlot197();
		virtual void VirtualSlot198();
		virtual void VirtualSlot199();
		virtual void VirtualSlot200();
		virtual void VirtualSlot201();
		virtual void VirtualSlot202();
		virtual void VirtualSlot203();
		virtual void VirtualSlot204();
		virtual void VirtualSlot205();
		virtual bool PutActorOnMountQuick();

	char cRefrData[0x120];
};

class Actor : public ActorBase, public ActorState
{
public:
	bool ShouldBeRagdolled() const;
	bool DoesFly() const;  // Actor::DoesFly
	void StartFlight(FLY_STATE aeState);
	bool IsOnMount() const;
};

namespace BGSAnimationSystemUtils
{
	bool InitializeActorInstant(Actor& arActor, bool abForce);
}

// The game settings/flags block whose bit 1 at 0x360 blocks auto take-off.
struct FlightSettings
{
	char cUnknown[0x360];
	bool IsFlagSet(unsigned int auiFlag) const { return (uiFlags >> auiFlag) & 1; }

	unsigned int uiFlags;  // 360
};
extern FlightSettings* pSaveLoadGame;
extern float appTimer_fDelta;

// src: PC_PDB_2019 (AIProcess)
class AIProcess
{
public:
	void InitActorAnimPose(Actor* apActor);

	TESPackage* GetRunOncePackage();  // AIProcess::GetRunOncePackage
	ActorPackage* GetActorPackageThatIsRunning();
	bool CanProcessPackage(Actor* apActor, TESPackage* apPackage) const;
	bool VisitProcedureTree(Actor& arActor, ActorPackage& arPackage, IVisitProcedures& arVisitor, float afTime, bool abFirst,
		bool abSecond, bool abThird);

	MiddleLowProcessData* pMiddleLow;             // 00
	MiddleHighProcessData* pMiddleHigh;            // 08
	HighProcessData* pHigh;                  // 10
	ActorPackage CurrentPackage;  // 18
};

inline bool IsFlyingPackageType(int aiType)
{
	return aiType == 26 || aiType == 39;
}

// src: PC_PDB_2019 0x140e28d10
void AIProcess::InitActorAnimPose(Actor* apActor)
{
	if (pMiddleHigh && apActor && !apActor->ShouldBeRagdolled())
	{
		MemoryContextScope scope(0x70);
		TESPackage* pPackage = GetRunOncePackage();
		if (!pPackage)
		{
			pPackage = CurrentPackage.pPackage;
		}
		ActorPackage* pRunning = GetActorPackageThatIsRunning();
		if (pPackage && pRunning && CanProcessPackage(apActor, pPackage))
		{
			if (apActor->DoesFly() && IsFlyingPackageType(pPackage->cPackType) && apActor->Get3D() &&
				!pSaveLoadGame->IsFlagSet(1))
			{
				apActor->StartFlight(FLY_STATE_CRUISING);
			}
			BGSVisitProceduresInitActorAnimPose initAnimPoseVisitor;
			VisitProcedureTree(*apActor, *pRunning, initAnimPoseVisitor, appTimer_fDelta, true, false, !pRunning->IsPackageFlagSet(12));
		}
		if (apActor->IsOnMount())
		{
			apActor->PutActorOnMountQuick();
		}
		if (pRunning && pRunning->IsPackageFlagSet(23))
		{
			const unsigned int uiOldState = apActor->uiPoseState;
			apActor->SetPoseState(2);
			BGSAnimationSystemUtils::InitializeActorInstant(*apActor, true);
			if (apActor->uiPoseState != 3)
			{
				apActor->SetPoseState(uiOldState);
			}
		}
	}
}
}   // namespace ns_AIProcess_InitActorAnimPose

// @f4 0x140e29f90  game/ai/AIProcess.cpp:1228
namespace ns_AIProcess_CreateFollowforEscort {
template <uint32_t INDEX_BITS, uint32_t AGE_BITS>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() : iHandle(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : iHandle(arHandle.iHandle) {}

    uint32_t iHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& arHandle) : Handle(arHandle) {}
};

class TESForm
{
public:
    virtual ~TESForm();

    uint64_t SourceFiles_pArray;
    uint32_t iFormFlags;
    uint32_t formID;
    uint16_t sInGameFormFlags;
    uint8_t formType;
    uint8_t unk1b[5];
};


class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};



template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    __declspec(noalias) static bool GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& aspObject);
    static BSPointerHandle<T> GetHandle(T* apObject);
};

enum PTYPE
{
    PTYPE_FOLLOW = 1
};

enum PACK_TARG_TYPE
{
    PACK_TARG_REFERENCE = 0
};


class PackageTarget
{
public:
    void SetTargType(PACK_TARG_TYPE aeType);
    void SetTargReference(TESObjectREFR* apRef);
    void SetTargValue(int aiValue);
    int GetTargValue() const;
};

class TESPackage : public TESForm
{
public:
    static TESPackage* CreatePackage(PTYPE aeType);
    void SetPackType(PTYPE aeType);
    void SetPackageLocation(const PackageLocation* apLocation);
    void SetPackageTarget(PackageTarget* apTarget);
    void CopyAllFlags(TESPackage* apSource);
    int GetEscortFollowDistance();

    uint32_t iPackFlags;
    char pad24[0x38 - 0x24];
    PackageLocation* pPackLoc;
    PackageTarget* pPackTarget;
    char pad48[0xc0 - 0x48];
    int iProcedureType;
};

class ActorPackage
{
public:
    char pad00[8];
    TESPackage* pPackage;
    char pad10[0x30 - 0x10];
};

class Actor;

class AIProcess
{
public:
    void SavePackageToExtraData(Actor* apActor);
    void SetTarget_MiddleHigh(Actor* apActor, BSPointerHandle<TESObjectREFR> ahTarget);
    void SetTarget(Actor* apActor, BSPointerHandle<TESObjectREFR> ahTarget)
    {
        if (pMiddleHigh)
            SetTarget_MiddleHigh(apActor, ahTarget);
        else
            hTarget = ahTarget;
    }
    void CreateFollowforEscort(Actor* apActor, TESPackage* apEscort);

    MiddleLowProcessData* pMiddleLow;
    MiddleHighProcessData* pMiddleHigh;
    HighProcessData* pHigh;
    ActorPackage CurrentPackage;
    float fHourLastProcessed;
    float fTimeAdjustmentsMade;
    uint32_t iDateLastProcessed;
    char pad54[0xbc - 0x54];
    BSPointerHandle<TESObjectREFR> hTarget;
};

class Actor : public TESObjectREFR
{
public:
    virtual void Actor_v001();
    virtual void Actor_v002();
    virtual void Actor_v003();
    virtual void Actor_v004();
    virtual void Actor_v005();
    virtual void Actor_v006();
    virtual void Actor_v007();
    virtual void Actor_v008();
    virtual void Actor_v009();
    virtual void Actor_v00a();
    virtual void Actor_v00b();
    virtual void Actor_v00c();
    virtual void Actor_v00d();
    virtual void Actor_v00e();
    virtual void Actor_v00f();
    virtual void Actor_v010();
    virtual void Actor_v011();
    virtual void Actor_v012();
    virtual void Actor_v013();
    virtual void Actor_v014();
    virtual void Actor_v015();
    virtual void Actor_v016();
    virtual void Actor_v017();
    virtual void Actor_v018();
    virtual void Actor_v019();
    virtual void Actor_v01a();
    virtual void Actor_v01b();
    virtual void Actor_v01c();
    virtual void Actor_v01d();
    virtual void Actor_v01e();
    virtual void Actor_v01f();
    virtual void Actor_v020();
    virtual void Actor_v021();
    virtual void Actor_v022();
    virtual void Actor_v023();
    virtual void Actor_v024();
    virtual void Actor_v025();
    virtual void Actor_v026();
    virtual void Actor_v027();
    virtual void Actor_v028();
    virtual void Actor_v029();
    virtual void Actor_v02a();
    virtual void Actor_v02b();
    virtual void Actor_v02c();
    virtual void Actor_v02d();
    virtual void Actor_v02e();
    virtual void Actor_v02f();
    virtual void Actor_v030();
    virtual void Actor_v031();
    virtual void Actor_v032();
    virtual void Actor_v033();
    virtual void Actor_v034();
    virtual void Actor_v035();
    virtual void Actor_v036();
    virtual void Actor_v037();
    virtual void Actor_v038();
    virtual void Actor_v039();
    virtual void Actor_v03a();
    virtual void Actor_v03b();
    virtual void Actor_v03c();
    virtual void Actor_v03d();
    virtual void Actor_v03e();
    virtual void Actor_v03f();
    virtual void Actor_v040();
    virtual void Actor_v041();
    virtual void Actor_v042();
    virtual void Actor_v043();
    virtual void Actor_v044();
    virtual void Actor_v045();
    virtual void Actor_v046();
    virtual void Actor_v047();
    virtual void Actor_v048();
    virtual void Actor_v049();
    virtual void Actor_v04a();
    virtual void Actor_v04b();
    virtual void Actor_v04c();
    virtual void Actor_v04d();
    virtual void Actor_v04e();
    virtual void Actor_v04f();
    virtual void Actor_v050();
    virtual void Actor_v051();
    virtual void Actor_v052();
    virtual void Actor_v053();
    virtual void Actor_v054();
    virtual void Actor_v055();
    virtual void Actor_v056();
    virtual void Actor_v057();
    virtual void Actor_v058();
    virtual void Actor_v059();
    virtual void Actor_v05a();
    virtual void Actor_v05b();
    virtual void Actor_v05c();
    virtual void Actor_v05d();
    virtual void Actor_v05e();
    virtual void Actor_v05f();
    virtual void Actor_v060();
    virtual void Actor_v061();
    virtual void Actor_v062();
    virtual void Actor_v063();
    virtual void Actor_v064();
    virtual void Actor_v065();
    virtual void Actor_v066();
    virtual void Actor_v067();
    virtual void Actor_v068();
    virtual void Actor_v069();
    virtual void Actor_v06a();
    virtual void Actor_v06b();
    virtual void Actor_v06c();
    virtual void Actor_v06d();
    virtual void Actor_v06e();
    virtual void Actor_v06f();
    virtual void Actor_v070();
    virtual void Actor_v071();
    virtual void Actor_v072();
    virtual void Actor_v073();
    virtual void Actor_v074();
    virtual void Actor_v075();
    virtual void Actor_v076();
    virtual void Actor_v077();
    virtual void Actor_v078();
    virtual void Actor_v079();
    virtual void Actor_v07a();
    virtual void Actor_v07b();
    virtual void Actor_v07c();
    virtual void Actor_v07d();
    virtual void Actor_v07e();
    virtual void Actor_v07f();
    virtual void Actor_v080();
    virtual void Actor_v081();
    virtual void Actor_v082();
    virtual void Actor_v083();
    virtual void Actor_v084();
    virtual void Actor_v085();
    virtual void Actor_v086();
    virtual void Actor_v087();
    virtual void Actor_v088();
    virtual void Actor_v089();
    virtual void Actor_v08a();
    virtual void Actor_v08b();
    virtual void Actor_v08c();
    virtual void Actor_v08d();
    virtual void Actor_v08e();
    virtual void Actor_v08f();
    virtual void Actor_v090();
    virtual void Actor_v091();
    virtual void Actor_v092();
    virtual void Actor_v093();
    virtual void Actor_v094();
    virtual void Actor_v095();
    virtual void Actor_v096();
    virtual void Actor_v097();
    virtual void Actor_v098();
    virtual void Actor_v099();
    virtual void Actor_v09a();
    virtual void Actor_v09b();
    virtual void Actor_v09c();
    virtual void Actor_v09d();
    virtual void Actor_v09e();
    virtual void Actor_v09f();
    virtual void Actor_v0a0();
    virtual void Actor_v0a1();
    virtual void Actor_v0a2();
    virtual void Actor_v0a3();
    virtual void Actor_v0a4();
    virtual void Actor_v0a5();
    virtual void Actor_v0a6();
    virtual void Actor_v0a7();
    virtual void Actor_v0a8();
    virtual void Actor_v0a9();
    virtual void Actor_v0aa();
    virtual void Actor_v0ab();
    virtual void Actor_v0ac();
    virtual void Actor_v0ad();
    virtual void Actor_v0ae();
    virtual void Actor_v0af();
    virtual void Actor_v0b0();
    virtual void Actor_v0b1();
    virtual void Actor_v0b2();
    virtual void Actor_v0b3();
    virtual void Actor_v0b4();
    virtual void Actor_v0b5();
    virtual void Actor_v0b6();
    virtual void Actor_v0b7();
    virtual void Actor_v0b8();
    virtual void Actor_v0b9();
    virtual void Actor_v0ba();
    virtual void Actor_v0bb();
    virtual void Actor_v0bc();
    virtual void Actor_v0bd();
    virtual void Actor_v0be();
    virtual void Actor_v0bf();
    virtual void Actor_v0c0();
    virtual void Actor_v0c1();
    virtual void Actor_v0c2();
    virtual void Actor_v0c3();
    virtual void Actor_v0c4();
    virtual void Actor_v0c5();
    virtual void Actor_v0c6();
    virtual void Actor_v0c7();
    virtual void Actor_v0c8();
    virtual void Actor_v0c9();
    virtual void Actor_v0ca();
    virtual void Actor_v0cb();
    virtual void Actor_v0cc();
    virtual void Actor_v0cd();
    virtual void Actor_v0ce();
    virtual void Actor_v0cf();
    virtual void Actor_v0d0();
    virtual void Actor_v0d1();
    virtual void Actor_v0d2();
    virtual void Actor_v0d3();
    virtual void Actor_v0d4();
    virtual void Actor_v0d5();
    virtual void Actor_v0d6();
    virtual void Actor_v0d7();
    virtual void Actor_v0d8();
    virtual void Actor_v0d9();
    virtual void Actor_v0da();
    virtual void Actor_v0db();
    virtual void Actor_v0dc();
    virtual void Actor_v0dd();
    virtual void Actor_v0de();
    virtual void Actor_v0df();
    virtual void Actor_v0e0();
    virtual void Actor_v0e1();
    virtual void Actor_v0e2();
    virtual void Actor_v0e3();
    virtual void Actor_v0e4();
    virtual void Actor_v0e5();
    virtual void Actor_v0e6();
    virtual void Actor_v0e7();
    virtual void Actor_v0e8();
    virtual void Actor_v0e9();
    virtual void Actor_v0ea();
    virtual void Actor_v0eb();
    virtual void Actor_v0ec();
    virtual void Actor_v0ed();
    virtual void Actor_v0ee();
    virtual void Actor_v0ef();
    virtual void Actor_v0f0();
    virtual void Actor_v0f1();
    virtual void Actor_v0f2();
    virtual void Actor_v0f3();
    virtual void Actor_v0f4();
    virtual void Actor_v0f5();
    virtual void Actor_v0f6();
    virtual void Actor_v0f7();
    virtual void Actor_v0f8();
    virtual void StandUp();
    virtual void PutCreatedPackage(TESPackage* apPackage, bool abTempPackage, bool abCreatedPackage, bool abSomething);

    bool IsInSittingSleepingState(bool abCheckGetUp);
    void AddFollower(Actor* apFollower, float afDistance);

    char pad30[0x300 - 0x30];
    AIProcess* pCurrentProcess;
};

extern TESObjectREFR* pPlayer_2;
extern char AIProcess_cCurrentGameDay;
extern float AIProcess_fCurrentGameHour;
extern uint32_t AIProcess_eCurrentGameMonth;
extern uint32_t AIProcess_iCurrentGameYear;

void AIProcess::CreateFollowforEscort(Actor* apActor, TESPackage* apEscort)
{
    NiPointer<TESObjectREFR> sptarget;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hTarget, sptarget);
    if (sptarget)
    {
        Actor* pTarget = sptarget->formType == 0x41 ? (Actor*)(TESObjectREFR*)sptarget : 0;
        if (pTarget != apActor && pTarget && pTarget != pPlayer_2)
        {
            if (apActor->IsInSittingSleepingState(false))
                apActor->StandUp();
            TESPackage* pPackage = TESPackage::CreatePackage(PTYPE_FOLLOW);
            pPackage->SetPackType(PTYPE_FOLLOW);
            pPackage->iPackFlags |= 6;
            pPackage->SetPackageLocation(CurrentPackage.pPackage->pPackLoc);
            PackageLocation* pLocation = pPackage->pPackLoc;
            pLocation->SetRadius(apEscort->GetEscortFollowDistance());
            pPackage->SetPackageTarget(CurrentPackage.pPackage->pPackTarget);
            pPackage->iProcedureType = 6;
            pPackage->pPackTarget->SetTargType(PACK_TARG_REFERENCE);
            pPackage->pPackTarget->SetTargReference(apActor);
            PackageTarget* pPackTarget = pPackage->pPackTarget;
            pPackTarget->SetTargValue(apEscort->pPackTarget->GetTargValue());
            pPackage->CopyAllFlags(apEscort);
            AIProcess* pProcess = pTarget->pCurrentProcess;
            pProcess->fHourLastProcessed = AIProcess_fCurrentGameHour;
            pProcess->fTimeAdjustmentsMade = 0.0f;
            pProcess->iDateLastProcessed = ((AIProcess_iCurrentGameYear << 4 | AIProcess_eCurrentGameMonth) << 9) | AIProcess_cCurrentGameDay;
            pProcess->SavePackageToExtraData(pTarget);
            apActor->AddFollower(pTarget, (float)apEscort->GetEscortFollowDistance());
            pTarget->PutCreatedPackage(pPackage, false, true, false);
            pProcess->SetTarget(apActor, BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetHandle(apActor));
        }
    }
}
}   // namespace ns_AIProcess_CreateFollowforEscort

// @f4 0x140e2bb90  game/ai/AIProcess.cpp:2357
namespace ns_AIProcess_SavePackageToExtraData {
// src: PC_PDB_2019 0x140e2bb90
// AIProcess::SavePackageToExtraData(Actor* apMob)

class Actor;
class ActorPackageData;
class TESObjectREFR;

extern "C" {
bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(const void* handle, void* out);
void ExtraDataList_SetPackageExtra(void* extra, TESPackage* package, int flags, struct PackageHandle handle,
                   bool first, bool second, bool third);
ActorPackageData* ExtraDataList_GetActorPackageData(void* extra);
void ExtraDataList_SetActorPackageData(void* extra, ActorPackageData* data);
bool TESPackage_GetIsCreated(TESPackage* package);
void ActorPackage_StealInstanceData(void* package);
}

class HandleRefObject {
public:
    void** vtable;
    volatile long refCount;
};

class TESObjectREFR {
public:
    char pad0[0x20];
    HandleRefObject handleRef;
};

class NiPointerTESObjectREFR {
public:
    NiPointerTESObjectREFR() : ptr(0) {}
    ~NiPointerTESObjectREFR() {
        TESObjectREFR* object = ptr;
        if (!object) return;
        HandleRefObject* ref = &object->handleRef;
        long previous = _InterlockedExchangeAdd(&ref->refCount, -1);
        --previous;
        if ((previous & 0x3ff) == 0)
            ((void (*)(HandleRefObject*))ref->vtable[1])(ref);
    }
    TESObjectREFR* ptr;
};

struct PackageHandle {
    unsigned int bits;
    PackageHandle() {}
    PackageHandle(const PackageHandle& other) : bits(other.bits) {}
};

class ActorPackageData {
public:
    virtual void SaveData(int) = 0;
};


class ActorPackage {
public:
    char pad0[8];
    TESPackage* package;
    ActorPackageData* data;
    char pad1[4];
    int flags;
    char pad2[16];
};


class Actor {
public:
    virtual void slot00() = 0;
    virtual void GetFormComponentType() = 0;
    virtual void InitializeDataComponent() = 0;
    virtual void ClearDataComponent() = 0;
    virtual void InitComponent() = 0;
    virtual void slot05() = 0;
    virtual void slot06() = 0;
    virtual void InitializeData() = 0;
    virtual void ClearData() = 0;
    virtual void Load() = 0;
    virtual void LoadPartial() = 0;
    virtual void LoadEdit() = 0;
    virtual void CreateDuplicateForm() = 0;
    virtual void ProcessPackageUpdate(unsigned int) = 0;
    char pad0[0x100 - 8];
    ExtraDataList* extraDataList;
};

class AIProcess {
public:
    char pad0[0x18];
    ActorPackage CurrentPackage;
    char pad1[0xbc - 0x48];
    PackageHandle hTarget;
    char pad2[0xde - 0xc0];
    unsigned char ucLowProcessFlags;
    char pad3[9];

    void SavePackageToExtraData(Actor* apMob);
};

void AIProcess::SavePackageToExtraData(Actor* apMob)
{
    if (!CurrentPackage.package || TESPackage_GetIsCreated(CurrentPackage.package))
        return;

    NiPointerTESObjectREFR sptarget;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(&hTarget, &sptarget);

    const unsigned char flags = ucLowProcessFlags;
    ExtraDataList_SetPackageExtra(apMob->extraDataList, CurrentPackage.package, CurrentPackage.flags, hTarget,
                  (flags >> 1) & 1, flags & 1, (flags >> 5) & 1);

    apMob->ProcessPackageUpdate(0x80000000u);

    ActorPackageData* data = CurrentPackage.data;
    if (data) {
        ActorPackage_StealInstanceData(&CurrentPackage);
        ActorPackageData* saved = ExtraDataList_GetActorPackageData(apMob->extraDataList);
        if (saved)
            saved->SaveData(1);
        ExtraDataList_SetActorPackageData(apMob->extraDataList, data);
    }
}
}   // namespace ns_AIProcess_SavePackageToExtraData

// @f4 0x140e2bf70  game/ai/AIProcess.cpp:2484
namespace ns_AIProcess_GetEquippedItem_BGSEquipSlot {
class TBO_InstanceData {
public:
    virtual ~TBO_InstanceData();
    long DecRef() { return _InterlockedDecrement(&refCount); }
private:
    volatile long refCount;
};

class BGSObjectInstance {
public:
    BGSObjectInstance(TESForm* object = nullptr, TBO_InstanceData* data = nullptr);
    BGSObjectInstance(const BGSObjectInstance& other);
    ~BGSObjectInstance() {
        TBO_InstanceData* data = instanceData;
        if (data && data->DecRef() == 0)
            delete data;
    }
private:
    TESForm* object;
    TBO_InstanceData* instanceData;
};

struct EquippedItem {
    BGSObjectInstance item;
    BGSEquipSlot* equipSlot;
    uint32_t equipIndex;
    EquippedItemData* equippedData;
};

template <class T>
class BSTArray : private BSTArrayHeapAllocator, public BSTArrayBase {
public:
    const T* GetData() const { return static_cast<const T*>(data); }
    const T& operator[](uint32_t index) const { return static_cast<const T*>(data)[index]; }
};

struct MiddleHighProcessData {
    unsigned char otherData[0x280];
    BSSpinLock equippedItemsLock;
    BSTArray<EquippedItem> equippedItems;
};

class MiddleLowProcessData;
class AIProcess {
public:
    BGSObjectInstance GetEquippedItem(const BGSEquipSlot* slot) const;
private:
    BSSpinLock* AIProcess_GetEquippedItemArrayLock() const;
    MiddleLowProcessData* lowProcess;
    MiddleHighProcessData* middleHigh;
};

// src: PC_PDB_2019 0x140e2bf70
BGSObjectInstance AIProcess::GetEquippedItem(const BGSEquipSlot* apSlot) const
{
    BSAutoLock<BSSpinLock> lock(AIProcess_GetEquippedItemArrayLock());
    MiddleHighProcessData* process = middleHigh;
    uint32_t match;
    if (process) {
        const uint32_t count = process->equippedItems.size;
        match = uint32_t(-1);
        for (uint32_t index = 0; index < count; ++index) {
            if (match != uint32_t(-1))
                break;
            const BGSEquipSlot* candidateSlot = process->equippedItems[index].equipSlot;
            if (candidateSlot->CheckForSlotConflict(apSlot))
                match = index;
        }
    } else {
        match = uint32_t(-1);
    }
    return match != uint32_t(-1) ? (middleHigh->equippedItems.GetData() + match)->item : BGSObjectInstance();
}
}   // namespace ns_AIProcess_GetEquippedItem_BGSEquipSlot

// @f4 0x140e2c100  game/ai/AIProcess.cpp:2496
namespace ns_AIProcess_GetEquippedItem_BGSEquipIndex {
// src: PC_PDB_2019 0x140e2c100

class AIProcess;

// the lock guarding the process's equipped-item array (null when there is none)
extern "C" BSSpinLock* AIProcess_GetEquippedItemArrayLock(const AIProcess* apProcess);



class EquippedItemData : public NiRefObject
{
};

class TESForm;
class TBO_InstanceData;
class BGSObjectInstance
{
public:
    BGSObjectInstance& operator=(const BGSObjectInstance& arInstance);

    TESForm* pObject;
    TBO_InstanceData* spInstanceData;
};

struct BGSEquipIndex
{
    bool operator==(const BGSEquipIndex& arIndex) const { return uiIndex == arIndex.uiIndex; }

    unsigned int uiIndex;
};

class EquippedItem
{
public:
    __forceinline EquippedItem& operator=(const EquippedItem& arItem)
    {
        Item = arItem.Item;
        pEquipSlot = arItem.pEquipSlot;
        EquipIndex = arItem.EquipIndex;
        spData = arItem.spData;
        return *this;
    }

    BGSObjectInstance Item;              // +0x00
    const BGSEquipSlot* pEquipSlot;      // +0x10
    BGSEquipIndex EquipIndex;            // +0x18
    NiPointer<EquippedItemData> spData;  // +0x20
};

class EquippedItemArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    EquippedItem& operator[](unsigned int auiIndex) const { return static_cast<EquippedItem*>(data)[auiIndex]; }

    template <class F>
    unsigned int find_if(const F& arFunctor) const
    {
        unsigned int uiIndex = 0xFFFFFFFF;
        const EquippedItemArray& rItems = *this;
        for (unsigned int i = 0; i < rItems.size && uiIndex == 0xFFFFFFFF; ++i) {
            const EquippedItem& rItem = rItems[i];
            if (arFunctor(rItem))
                uiIndex = i;
        }
        return uiIndex;
    }
};

struct EquipIndexMatches
{
    EquipIndexMatches(const BGSEquipIndex& arIndex) : rIndex(arIndex) {}
    bool operator()(const EquippedItem& arItem) const { return arItem.EquipIndex == rIndex; }
    const BGSEquipIndex& rIndex;
};

class MiddleHighProcessData
{
public:
    char pad00[0x288];
    EquippedItemArray EquippedItems;     // +0x288
};

class MiddleLowProcessData;
class AIProcess
{
public:
    bool GetEquippedItem(BGSEquipIndex aEquipIndex, EquippedItem& arItem) const;

    MiddleLowProcessData* pMiddleLow;
    MiddleHighProcessData* pMiddleHigh;  // +0x08
};

bool AIProcess::GetEquippedItem(BGSEquipIndex aEquipIndex, EquippedItem& arItem) const
{
    BSAutoLock<BSSpinLock> lock(AIProcess_GetEquippedItemArrayLock(this));
    MiddleHighProcessData* pData = pMiddleHigh;
    unsigned int uiIndex = pData ? pData->EquippedItems.find_if(EquipIndexMatches(aEquipIndex)) : 0xFFFFFFFF;
    if (pData) {
        if (uiIndex != 0xFFFFFFFF)
            arItem = pMiddleHigh->EquippedItems[uiIndex];
    }
    return uiIndex != 0xFFFFFFFF;
}
}   // namespace ns_AIProcess_GetEquippedItem_BGSEquipIndex

// @f4 0x140e2c220  game/ai/AIProcess.cpp:2509
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
namespace ns_AIProcess_GetItemsInSlot {
#define BSTARRAYHEAP_SPECIAL_MEMBERS
// src: PC_PDB_2019 0x140e2c220 (function name)
// src: PDB 1.10.155 (class, base, member, method, parameter and enumerator names, layouts)

// Private stand-ins until include/ has the types.

// The heap allocator's accessor, which BSTArray.h declares, with the body of the game's own copy (0x140011fe0); the
// game's code inlines it.// The const accessor with the body of the game's own copy (0x1400248f0), also inlined by the game's code.// src: PDB 1.10.155 (the array over the shared BSTArray.h base types: the index operator and Add)
template <class T, class BlockAllocator>
class BSTArray : protected BlockAllocator, public BSTArrayBase
{
public:
    const T& operator[](unsigned int aiPos) const { return static_cast<const T*>(this->QBuffer())[aiPos]; }

    unsigned int Add(const T& arItem);   // 0x140011500 (the scrap array's instance)
};

// src: PDB 1.10.155 (the scrap array over the same base)
template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
};

// src: PDB 1.10.155 (the Find template over the array and its parameters); the body is the game's own copy of this
// instance (0x140e326e0)
template <class T, class Matcher, class BlockAllocator, class Wanted>
unsigned int Find(const BSTArray<T, BlockAllocator>& arArray, const Wanted& arValue, unsigned int aiStartIndex,
                  const Matcher& arFunctor)
{
    unsigned int uiFound = static_cast<unsigned int>(-1);
    unsigned int uiSize = arArray.size;
    for (unsigned int i = aiStartIndex; i < uiSize && uiFound == static_cast<unsigned int>(-1); ++i)
    {
        if (arFunctor(arArray[i], arValue))
            uiFound = i;
    }
    return uiFound;
}

// src: PDB 1.10.155 (the memory context this function uses, with its literal value)
enum MEM_CONTEXT
{
    MC_AI_PROCESS = 0x70
};

// etMemContextS (src: PDB 1.10.155), the thread's present memory context; a thread-local the shared map does not name
extern __declspec(thread) MEM_CONTEXT etMemContextS;

// src: PDB 1.10.155 (member, the constructor, the destructor, Enter, Leave and their parameters): the thread's memory
// context is set for the scope and the old one put back at its end; the other arguments do not change the code (brief
// 026's verified form, 0x141c95bc0)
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






// src: PDB 1.10.155 (members, QEquipSlot; the copy is the compiler's; the size, 0x28)
class EquippedItem
{
public:
    const BGSEquipSlot* QEquipSlot() const { return pEquipSlot; }

    BGSObjectInstance Item;
    const BGSEquipSlot* pEquipSlot;
    BGSEquipIndex EquipIndex;
    NiPointer<EquippedItemData> spData;
};

// src: PDB 1.10.155 (the file-local functor and its call operator over a slot): an equipped item whose slot conflicts
// with the given one
namespace
{
struct SearchEquippedItemsFunctor
{
    bool operator()(const EquippedItem& arItem, const BGSEquipSlot* apSlot) const
    {
        return arItem.QEquipSlot()->CheckForSlotConflict(apSlot);
    }
};
}

// src: PDB 1.10.155 (members; the size, 0x4c0)
class MiddleHighProcessData
{
public:
    uint8_t unknown000[0x280];
    BSSpinLock EquippedItemsLock;
    BSTArray<EquippedItem, BSTArrayHeapAllocator> EquippedItems;
    uint8_t unknown2a0[0x220];
};


// src: PDB 1.10.155 (members, GetEquippedItemArrayLock, GetItemsInSlot and its parameters; the size, 0xe8)
class AIProcess
{
public:
    BSSpinLock* GetEquippedItemArrayLock() const;   // GetEquippedItemArrayLock: the game calls it out of line here
    void GetItemsInSlot(const BGSEquipSlot* apSlot, BSScrapArray<EquippedItem>& arReturnArray) const;

private:
    MiddleLowProcessData* pMiddleLow;
    MiddleHighProcessData* pMiddleHigh;
    uint8_t unknown010[0xd8];
};

// Adds every equipped item whose slot conflicts with the given slot to the return array, under the equipped items' lock.
void AIProcess::GetItemsInSlot(const BGSEquipSlot* apSlot, BSScrapArray<EquippedItem>& arReturnArray) const
{
    if (pMiddleHigh)
    {
        BSAutoLock<BSSpinLock> locker(GetEquippedItemArrayLock());
        unsigned int uiIndex = Find(pMiddleHigh->EquippedItems, apSlot, 0, SearchEquippedItemsFunctor());
        while (uiIndex != static_cast<unsigned int>(-1))
        {
            AutoMemContext memContext(MC_AI_PROCESS, false, __FILE__, __LINE__);
            arReturnArray.Add(pMiddleHigh->EquippedItems[uiIndex]);
            uiIndex = Find(pMiddleHigh->EquippedItems, apSlot, uiIndex + 1, SearchEquippedItemsFunctor());
        }
    }
}
}   // namespace ns_AIProcess_GetItemsInSlot
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")

// @f4 0x140e2c630  game/ai/AIProcess.cpp:2556
namespace ns_AIProcess_ClearEquippedItem {
// src: PC_PDB_2019 0x140e2c630

class AIProcess;

extern "C" BSSpinLock* AIProcess_GetEquippedItemArrayLock(const AIProcess* apProcess);


class BSIntrusiveRefCounted
{
public:
    unsigned int DecRef() const { return _InterlockedDecrement(&lRefCount); }

    mutable volatile long lRefCount;
};

class TBO_InstanceData : public BSIntrusiveRefCounted
{
public:
    virtual ~TBO_InstanceData();
};

template <class T>
class BSTSmartPointer
{
public:
    ~BSTSmartPointer()
    {
        T* pOld = pPtr;
        if (pOld && pOld->DecRef() == 0)
            delete pOld;
    }

    T* pPtr;
};

class BGSObjectInstance
{
public:
    BGSObjectInstance(TESForm* apObject, TBO_InstanceData* apInstanceData);
    BGSObjectInstance(const BGSObjectInstance& arInstance);

    TESForm* pObject;
    BSTSmartPointer<TBO_InstanceData> spInstanceData;
};


class EquippedWeaponData : public EquippedItemData
{
public:
    void ReleaseSounds(bool abFade);
};

template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    T* m_pObject;
};


extern "C" const BGSEquipIndex BGSEquipIndex_DEFAULT;

class EquippedItem
{
public:
    EquippedItem(const BGSObjectInstance& arItem, const BGSEquipSlot* apSlot, BGSEquipIndex aIndex)
        : Item(arItem), pEquipSlot(apSlot), EquipIndex(aIndex) {}

    bool Matches(const EquippedItem& arItem) const
    {
        return Item.pObject == arItem.Item.pObject &&
            (!arItem.pEquipSlot || pEquipSlot->CheckForSlotConflict(arItem.pEquipSlot));
    }

    BGSObjectInstance Item;
    const BGSEquipSlot* pEquipSlot;
    BGSEquipIndex EquipIndex;
    NiPointer<EquippedItemData> spData;
};

static __forceinline EquippedItem MakeMatchItem(TESForm* apItem, const BGSEquipSlot* apSlot)
{
    const BGSObjectInstance item(apItem, 0);
    return EquippedItem(item, apSlot, BGSEquipIndex_DEFAULT);
}

struct EquippedItemMatches
{
    explicit EquippedItemMatches(const EquippedItem& arItem) : rItem(arItem) {}
    bool operator()(const EquippedItem& arItem) const { return arItem.Matches(rItem); }

    const EquippedItem& rItem;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    static size_t ItemOffset(unsigned int auiIndex) { return sizeof(T) * auiIndex; }

    T& ItemAtOffset(size_t itemOffset) const
    {
        return *reinterpret_cast<T*>(static_cast<char*>(this->data) + itemOffset);
    }
    void Remove(unsigned int auiIndex, unsigned int auiCount);

    template <class Predicate>
    unsigned int find_if(const Predicate& arMatches, unsigned int auiStart = 0, size_t startOffset = 0) const
    {
        unsigned int uiIndex = 0xFFFFFFFF;
        const BSTArray& rItems = *this;
        const unsigned int uiSize = rItems.size;
        unsigned int i = auiStart;
        size_t itemOffset = startOffset;
        for (; i < uiSize && uiIndex == 0xFFFFFFFF; ++i, itemOffset += sizeof(T)) {
            if (arMatches(rItems.ItemAtOffset(itemOffset)))
                uiIndex = i;
        }
        return uiIndex;
    }
};

class MiddleHighProcessData
{
public:
    char pad00[0x288];
    BSTArray<EquippedItem, BSTArrayHeapAllocator> EquippedItems;
};

struct InventoryEvent
{
    unsigned int uiType;
    BGSEquipIndex EquipIndex;
};

extern "C" void AIProcess_NotifyInventoryEvent(AIProcess* apProcess, const InventoryEvent& arEvent);

class MiddleLowProcessData;
class AIProcess
{
public:
    void ClearEquippedItem(Actor* apActor, TESForm* apItem, const BGSEquipSlot* apSlot);

    MiddleLowProcessData* pMiddleLow;
    MiddleHighProcessData* pMiddleHigh;
};

void AIProcess::ClearEquippedItem(Actor*, TESForm* apItem, const BGSEquipSlot* apSlot)
{
    if (pMiddleHigh) {
        const EquippedItem matchItem = MakeMatchItem(apItem, apSlot);
        BSAutoLock<BSSpinLock> lock(AIProcess_GetEquippedItemArrayLock(this));

        unsigned int uiIndex = pMiddleHigh->EquippedItems.find_if(EquippedItemMatches(matchItem));
        while (uiIndex != 0xFFFFFFFF) {
            const BSTArray<EquippedItem, BSTArrayHeapAllocator>& rItems = pMiddleHigh->EquippedItems;
            EquippedItem& rItem = static_cast<EquippedItem*>(rItems.data)[uiIndex];
            const size_t itemOffset = rItems.ItemOffset(uiIndex);
            const unsigned char kWeaponFormType = 0x2B;
            if (rItem.Item.pObject->cFormType == kWeaponFormType) {
                static_cast<EquippedWeaponData*>(rItem.spData.m_pObject)->ReleaseSounds(false);
                const InventoryEvent event = {0, rItem.EquipIndex};
                AIProcess_NotifyInventoryEvent(this, event);
            }
            pMiddleHigh->EquippedItems.Remove(uiIndex, 1);
            uiIndex = pMiddleHigh->EquippedItems.find_if(EquippedItemMatches(matchItem), uiIndex, itemOffset);
        }
    }
}
}   // namespace ns_AIProcess_ClearEquippedItem

// @f4 0x140e2c880  game/ai/AIProcess.cpp:2579
namespace ns_AIProcess_ClearEquippedItems {

// Reference counting the engine's scene objects use; the last release calls DeleteThis.
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    volatile long m_uiRefCount;
};

template <class T>
class NiPointer
{
public:
    ~NiPointer()
    {
        T* pObject = m_pObject;
        if (pObject && _InterlockedDecrement(&pObject->m_uiRefCount) == 0)
        {
            pObject->DeleteThis();
        }
    }

    T* m_pObject;
};

// Reference counting for plain engine objects; the last release deletes the object.
class BSIntrusiveRefCounted
{
public:
    virtual ~BSIntrusiveRefCounted();

    volatile long uiRefCount;
};

template <class T>
class BSTSmartPointer
{
public:
    ~BSTSmartPointer()
    {
    T * pReleased = pObject;
    if (pReleased)
    {
        const auto t735 = _InterlockedDecrement(& pReleased->uiRefCount);
        if (t735 == 0)
        {
            delete pReleased;
        }
    }
}

    T* pObject;
};

class TBO_InstanceData : public BSIntrusiveRefCounted
{
};

class EquippedItemData : public NiRefObject
{
};

class EquippedWeaponData : public EquippedItemData
{
public:
    void ReleaseSounds(bool abImmediate);
};

// The base object of an equipped item; only the form type byte is read here.
class TESFileArray;
struct TESForm
{
    void* pVtable;                  // +0x00
    TESFileArray* SourceFiles;             // +0x08
    uint32_t iFormFlags;           // +0x10
    uint32_t iFormID;              // +0x14
    uint16_t sInGameFormFlags;         // +0x18
    uint8_t cFormType;             // +0x1a
};

// One entry of the equipped item list (40 bytes).
struct EquippedItem
{
    TESForm* pObject;                        // +0x00
    BSTSmartPointer<TBO_InstanceData> spInstance;   // +0x08
    uint64_t uiEquipSlot;                           // +0x10
    uint32_t uiStackID;                             // +0x18
    NiPointer<EquippedItemData> spData;             // +0x20
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        explicit const_iterator(T* apEntry) : pEntry(apEntry) {}
        ~const_iterator() {}

        bool operator!=(const const_iterator& arOther) const { return pEntry != arOther.pEntry; }
        T& operator*() const { return *pEntry; }
        const_iterator& operator++()
        {
            ++pEntry;
            return *this;
        }

    protected:
        T* pEntry;
    };

    class iterator : public const_iterator
    {
    public:
        explicit iterator(T* apEntry) : const_iterator(apEntry) {}
        ~iterator() {}
    };
    iterator begin() { return iterator(size == 0 ? 0 : static_cast<T*>(this->data)); }
    iterator end() { return iterator(size == 0 ? 0 : static_cast<T*>(this->data) + size); }

    void Clear()
    {
    if (this->data)
    {
        const auto t912 = this->data;
        DestructItems(static_cast < T * >(t912), size);
        this->Deallocate();
        size = 0;
    }
}

private:
    static void DestructItems(T* apItems, uint32_t auiCount)
    {
        for (uint32_t i = 0; i < auiCount; ++i)
        {
            apItems[i].~T();
        }
    }
};

struct MiddleHighProcessData
{
    uint8_t aDataBeforeEquippedItems[0x280];                        // +0x000, not used here
    BSSpinLock EquippedItemsLock;                                   // +0x280
    BSTArray<EquippedItem, BSTArrayHeapAllocator> EquippedItems;    // +0x288
};

// What changed in the actor's inventory.
struct InventoryEvent
{
    uint32_t eType;     // +0x00
    uint32_t uiStackID; // +0x04
};

class MiddleLowProcessData;
class AIProcess
{
public:
    void ClearEquippedItems(Actor* apActor);

    BSSpinLock* AIProcess_GetEquippedItemArrayLock();                            // the equipped item list's lock
    void AIProcess_NotifyInventoryEvent(const InventoryEvent& arEvent);      // NotifyInventoryEvent

    MiddleLowProcessData* pMiddleLow;                       // +0x00
    MiddleHighProcessData* pMiddleHigh;     // +0x08
};

enum
{
    kFormType_Weapon = 0x2b
};

// src: PC_PDB_2019 0x140e2c880
void AIProcess::ClearEquippedItems(Actor* apActor)
{
    if (pMiddleHigh == nullptr)
    {
        return;
    }
    BSAutoLock < BSSpinLock > kLock(AIProcess_GetEquippedItemArrayLock());
    BSTArray < EquippedItem, BSTArrayHeapAllocator > & rItems = pMiddleHigh->EquippedItems;
    for (BSTArray < EquippedItem, BSTArrayHeapAllocator >::iterator it = rItems.begin(), end = rItems.end(); it != end; ++ it)
    {
        EquippedItem & rItem = * it;
        const auto ucType = rItem.pObject->cFormType;
        if (kFormType_Weapon == ucType)
        {
            static_cast < EquippedWeaponData * >(rItem.spData.m_pObject)->ReleaseSounds(false);
            InventoryEvent kEvent;
            kEvent.uiStackID = rItem.uiStackID;
            kEvent.eType = 0;
            AIProcess_NotifyInventoryEvent(kEvent);
        }
    }
    pMiddleHigh->EquippedItems.Clear();
}
}   // namespace ns_AIProcess_ClearEquippedItems

// @f4 0x140e2ce60  game/ai/AIProcess.cpp:861
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_AIProcess_GetLocationForPackage {
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS

class BGSKeyword;
// GetLinkedRef takes the reference first and the keyword second.
extern TESObjectREFR *TESObjectREFR_GetLinkedRef(const TESObjectREFR *self, BGSKeyword *apKeyword);
enum PACK_LOC_TYPE { kReference = 0, kObject = 4, kObjectType = 5, kLinkedReference = 6 };
enum PACKAGE_OBJECT_TYPE { kAnyObject = 0 };

class PackageLocation {
public:
  PACK_LOC_TYPE GetLocType() const;
  TESObjectREFR *GetLocReference() const;
  bool IsLocationGeneric();
  PACKAGE_OBJECT_TYPE GetLocObjectType() const;
};
extern TESForm *PackageLocation_GetLocObject(const PackageLocation *);
class TESPackageData;
class TESPackage : public TESForm {
public:
  struct PACKAGE_DATA {
    unsigned iPackFlags;
    char packageOptions[8];
  } PackData;
  TESPackageData* pPackData;
  PackageLocation *pPackLoc;
  PackageLocation *GetPackageSecondLocation();
  bool HasPackageFlag(unsigned bit) const { return ((PackData.iPackFlags >> bit) & 1) != 0; }
  bool GetAcquireRadius(Actor *, float &);
};

class TESDataHandler {
public:
  void EnumReferencesCloseToPoint(TESObjectCELL *, const NiPoint3 &, float, const NiPoint3 &, float,
                                  bool (*)(TESObjectREFR *, __int64), __int64);
};
extern TESDataHandler *BSTSingletonSDMBase_pinstanceS_TESDataHandler;
extern SettingT<GameSettingCollection> fAIAcquireObjectDistance;
extern bool EvaluateGenericLocation(TESObjectREFR *, __int64);
typedef BSSimpleList<TESObjectREFR *> LocationList;
struct LocationNode : LocationList {
  explicit LocationNode(TESObjectREFR *item) {
    m_item = item;
    m_pkNext = 0;
  }
};
extern void BSSimpleList_TESObjectREFR_dtor(LocationList *);
template <class T> class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
  ~BSScrapArray() {
    if (data) {
      Deallocate();
      size = 0;
    }
  }
  T &operator[](unsigned i) { return static_cast<T *>(data)[i]; }
};

struct GenericLocationResults {
  Actor *pActor;
  PACKAGE_OBJECT_TYPE type;
  BSScrapArray<TESObjectREFR *> locations;
  TESForm *pObject;
  TESObjectREFR *pReference;
  GenericLocationResults() : pActor(0), type(kAnyObject), pObject(0), pReference(0) {}
};

namespace PackageLocationList {
static inline bool Empty(const LocationList &list) {
  return !list.m_pkNext && !list.m_item;
}
static __forceinline void Push(LocationList &list, TESObjectREFR *const &item) {
  TESObjectREFR *newItem = item;
  if (list.m_item) {
    void *memory = MemoryManager::Instance().Allocate(sizeof(LocationList), 0, false);
    LocationList *node = new (memory) LocationNode(list.m_item);
    node->m_pkNext = list.m_pkNext;
    list.m_pkNext = node;
    newItem = item;
  }
  list.m_item = newItem;
}
static __forceinline TESObjectREFR *Pop(LocationList &list) {
  TESObjectREFR *locationRef = list.m_item;
  LocationList *next = list.m_pkNext;
  if (next) {
    list.m_pkNext = next->m_pkNext;
    list.m_item = next->m_item;
    next->m_pkNext = 0;
    BSSimpleList_TESObjectREFR_dtor(next);
    MemoryManager::Instance().Deallocate(next, false);
  } else {
    list.m_item = 0;
  }
  return locationRef;
}
} // namespace PackageLocationList

// AIProcess::GetLocationForPackage reads both process fields through the first
// argument. Pass it explicitly because the shared class declares only data.
// src: PC_PDB_2019 0x140e2ce60
TESObjectREFR *GetLocationForPackage(AIProcess *process, Actor *apActor, TESPackage *apPackage,
                                     bool abSecondLoc) {
  TESObjectREFR *locationRef = 0;
  PackageLocation *location =
      abSecondLoc ? apPackage->GetPackageSecondLocation() : apPackage->pPackLoc;
  if (location) {
    if (location->GetLocType() == kReference)
      locationRef = location->GetLocReference();
    if (location->GetLocType() == kLinkedReference) {
      locationRef = TESObjectREFR_GetLinkedRef(apActor, 0);
    } else if (location->IsLocationGeneric()) {
      if (process->pMiddleHigh || apPackage->HasPackageFlag(2)) {
        if (PackageLocationList::Empty(process->GenericLocationsList)) {
          TESObjectCELL *cell = apActor->pParentCell;
          const NiPoint3 &pointA = apActor->data.Location;
          NiPoint3 pointB;
          pointB.x = pointA.x;
          pointB.y = pointA.y;
          pointB.z = pointA.z;
          GenericLocationResults results;
          results.pActor = apActor;
          PACK_LOC_TYPE type = location->GetLocType();
          if (type == kObject) {
            results.pObject = PackageLocation_GetLocObject(location);
            results.type = kAnyObject;
          } else if (type == kObjectType) {
            results.type = location->GetLocObjectType();
          }
          float facquireDist = 0;
          if (!apPackage || !apPackage->GetAcquireRadius(apActor, facquireDist))
            facquireDist = fAIAcquireObjectDistance.uValue.f;
          BSTSingletonSDMBase_pinstanceS_TESDataHandler->EnumReferencesCloseToPoint(cell, pointB, facquireDist, pointA,
                                                    facquireDist, EvaluateGenericLocation,
                                                    reinterpret_cast<__int64>(&results));
          for (unsigned i = 0; i < results.locations.size; ++i) {
            TESObjectREFR *&item = results.locations[i];
            if (item) {
              PackageLocationList::Push(process->GenericLocationsList, item);
            }
          }
        }
        if (!PackageLocationList::Empty(process->GenericLocationsList))
          locationRef = PackageLocationList::Pop(process->GenericLocationsList);
      }
    }
  }
  return locationRef;
}
}   // namespace ns_AIProcess_GetLocationForPackage
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x140e2d800  game/ai/AIProcess.cpp:3726
namespace ns_AIProcess_UpdateMiddleLow {
struct Owner;
struct Point { float x, y, z; };
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    void DecRefCount()
    {
        if (((uint32_t)_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    long m_uiRefCount;
};

class BSHandleRefObject : public NiRefObject
{
public:
    uint32_t GetHandleIndex() const { return (uint32_t)m_uiRefCount >> 11; }
};

template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer() { if (m_pObject) m_pObject->DecRefCount(); }
    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            T* pold = m_pObject;
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pold)
                pold->DecRefCount();
        }
        return *this;
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};


class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

template <uint32_t INDEX_BITS, uint32_t AGE_BITS>
class BSUntypedPointerHandle
{
public:
    enum
    {
        INDEX_MASK = (1u << INDEX_BITS) - 1,
        AGE_MASK = ((1u << AGE_BITS) - 1) << INDEX_BITS,
        ACTIVE_BIT = 1u << (INDEX_BITS + AGE_BITS)
    };

    BSUntypedPointerHandle() : uiHandle(0) {}

    uint32_t uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};


struct BSHandleEntry
{
    uint32_t uiBits;
    NiPointer<BSHandleRefObject> spPointer;
};

extern BSHandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& aspSmartPointerOut)
    {
        const uint32_t uiHandle = ahHandle.uiHandle;
        if (uiHandle)
        {
            const uint32_t uiIndex = uiHandle & BSPointerHandle<T>::INDEX_MASK;
            const uint32_t uiAge = uiHandle & BSPointerHandle<T>::AGE_MASK;
            BSHandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
            aspSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
            if (!(rEntry.uiBits & BSPointerHandle<T>::ACTIVE_BIT)
                || (rEntry.uiBits & BSPointerHandle<T>::AGE_MASK) != uiAge
                || (aspSmartPointerOut->GetHandleIndex()) != uiIndex)
            {
                ahHandle.uiHandle = 0;
                aspSmartPointerOut = 0;
            }
        }
        else
        {
            aspSmartPointerOut = 0;
        }
        return aspSmartPointerOut != 0;
    }
};

template class BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>;

typedef TESObjectREFR Reference;
typedef NiPointer<TESObjectREFR> RefPtr;
typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> RefHandles;
struct Actor {
    virtual void V00(); virtual void GetFormComponentType(); virtual void InitializeDataComponent(); virtual void ClearDataComponent(); virtual void InitComponent(); virtual void V05(); virtual void V06(); virtual void InitializeData();
    virtual void ClearData(); virtual void Load(); virtual void LoadPartial(); virtual void LoadEdit(); virtual void CreateDuplicateForm(); virtual void AddChange(); virtual void RemoveChange(); virtual void FindInFileFast();
    virtual void CheckSaveGame(); virtual void SaveGame(); virtual void LoadGame(); virtual void InitLoadGame(); virtual void FinishLoadGame(); virtual void Revert(); virtual void InitItemImpl(); virtual void GetRevertFile();
    virtual void GetDescriptionOwnerFile(); virtual void GetSavedFormType(); virtual void GetFormDetailedString(); virtual void GetKnown(); virtual void GetRandomAnim(); virtual void GetPlayable(); virtual void IsHeadingMarker(); virtual void IsHeadtrackMarker();
    virtual void GetDangerous(); virtual void QHasCurrents(); virtual void GetObstacle(); virtual void QIsLODLandObject(); virtual void GetOnLocalMap(); virtual void GetMustUpdate(); virtual void SetOnLocalMap(); virtual void GetIgnoredBySandbox();
    virtual void SetDelete(); virtual void SetAltered(); virtual void SaveObjectBound(); virtual void LoadObjectBound(); virtual void SavePreviewTransform(); virtual void LoadPreviewTransform(); virtual void IsBoundObject(); virtual void IsObject();
    virtual void IsMagicItem(); virtual void IsWater(); virtual void V32(); virtual void V33(); virtual void GetRefCount(); virtual void GetTextForParsedSubTag(); virtual void Copy(); virtual void BelongsInGroup();
    virtual void CreateGroupData(); virtual void GetFormEditorIDLength(); virtual void GetFormEditorID(); virtual void SetFormEditorID(); virtual void IsParentForm(); virtual void IsParentFormTree(); virtual void IsFormTypeChild(); virtual void LoopingActivate();
    virtual void Activate(); virtual void SetFormID(); virtual void GetObjectTypeName(); virtual void QAvailableInGame(); virtual void GetObjectTemplate(); virtual void GetPreviewTransform(); virtual void GetSoundTagComponent(); virtual void GetFilledSlots();
    virtual void GetFilledSlotsImpl(); virtual void GetDesirability(); virtual void Predestroy(); virtual void PreModelLoaderQueueing(); virtual void V4C(); virtual void V4D(); virtual void IsTalking(); virtual void ForceEditorLocation();
    virtual void Update3DPosition(); virtual void UpdateSoundCallBack(); virtual void SetDialoguewithPlayer(); virtual void AddDynamicIdleCRC(); virtual void GetPreviousDynamicIdleCRCS(); virtual void GetFullLODRef(); virtual void SetFullLODRef(); virtual void GetSequencer();
    virtual void QCanUpdateSync(); virtual void GetAllowPromoteToPersistent(); virtual void DoesFloat(); virtual void CheckForCurrentAliasPackage(); virtual void GetCurrentScene(); virtual void SetCurrentScene(); virtual void UpdateInDialogue(); virtual void GetExclusiveBranch();
    virtual void SetExclusiveBranch(); virtual void StopCurrentDialogue(); virtual void FadeCurrentDialogue(); virtual void PauseCurrentDialogue(); virtual void ResumeCurrentDialogue(); virtual void SetActorCause(); virtual void GetActorCause(); virtual void GetActorWidthOrRefDiameter();
    virtual void GetActorHeightOrRefBound();
    virtual Point* GetRotation(Point*);
};
struct TESPackage {
    virtual void V00(); virtual void GetFormComponentType(); virtual void InitializeDataComponent(); virtual void ClearDataComponent(); virtual void InitComponent(); virtual void V05(); virtual void V06(); virtual void InitializeData();
    virtual void ClearData(); virtual void Load(); virtual void LoadPartial(); virtual void LoadEdit(); virtual void CreateDuplicateForm(); virtual void AddChange(); virtual void RemoveChange(); virtual void FindInFileFast();
    virtual void CheckSaveGame(); virtual void SaveGame(); virtual void LoadGame(); virtual void InitLoadGame(); virtual void FinishLoadGame(); virtual void Revert(); virtual void InitItemImpl(); virtual void GetRevertFile();
    virtual void GetDescriptionOwnerFile(); virtual void GetSavedFormType(); virtual void GetFormDetailedString(); virtual void GetKnown(); virtual void GetRandomAnim(); virtual void GetPlayable(); virtual void IsHeadingMarker(); virtual void IsHeadtrackMarker();
    virtual void GetDangerous(); virtual void QHasCurrents(); virtual void GetObstacle(); virtual void QIsLODLandObject(); virtual void GetOnLocalMap(); virtual void GetMustUpdate(); virtual void SetOnLocalMap(); virtual void GetIgnoredBySandbox();
    virtual void SetDelete(); virtual void SetAltered(); virtual void SaveObjectBound(); virtual void LoadObjectBound(); virtual void SavePreviewTransform(); virtual void LoadPreviewTransform(); virtual void IsBoundObject(); virtual void IsObject();
    virtual void IsMagicItem(); virtual void IsWater(); virtual void V32(); virtual void V33(); virtual void GetRefCount(); virtual void GetTextForParsedSubTag(); virtual void Copy(); virtual void BelongsInGroup();
    virtual void CreateGroupData(); virtual void GetFormEditorIDLength(); virtual void GetFormEditorID(); virtual void SetFormEditorID(); virtual void IsParentForm(); virtual void IsParentFormTree(); virtual void IsFormTypeChild(); virtual void LoopingActivate();
    virtual void Activate(); virtual void SetFormID(); virtual void GetObjectTypeName(); virtual void QAvailableInGame(); virtual void GetObjectTemplate(); virtual void GetPreviewTransform(); virtual void GetSoundTagComponent(); virtual void GetFilledSlots();
    virtual void GetFilledSlotsImpl(); virtual void GetDesirability();
    virtual bool AtDestination(Actor*,int,float,bool);
    virtual bool CanUse(Reference*,Actor*,void*,float,bool);
};
struct TESForm {
    virtual void V00(); virtual void GetFormComponentType(); virtual void InitializeDataComponent(); virtual void ClearDataComponent(); virtual void InitComponent(); virtual void V05(); virtual void V06(); virtual void InitializeData();
    virtual void ClearData(); virtual void Load(); virtual void LoadPartial(); virtual void LoadEdit(); virtual void CreateDuplicateForm(); virtual void AddChange(); virtual void RemoveChange(); virtual void FindInFileFast();
    virtual void CheckSaveGame(); virtual void SaveGame(); virtual void LoadGame(); virtual void InitLoadGame(); virtual void FinishLoadGame(); virtual void Revert(); virtual void InitItemImpl(); virtual void GetRevertFile();
    virtual void GetDescriptionOwnerFile(); virtual void GetSavedFormType(); virtual void GetFormDetailedString(); virtual void GetKnown(); virtual void GetRandomAnim(); virtual void GetPlayable();
    virtual bool UsesHeading();
};
struct PackageNode {
    void* value; PackageNode* next;
    bool IsEmpty() const { return !next && !value; }
};
struct ReferenceCounter {
    virtual void Destroy();
    virtual void DeleteThis();
    long count;
};
template<class T> static T& Field(void* object, size_t offset) {
    return *reinterpret_cast<T*>(static_cast<char*>(object)+offset);
}
struct AIProcess {
    MiddleLowProcessData* pMiddleLow;
    MiddleHighProcessData* pMiddleHigh;
    HighProcessData* pHigh;
    void* CurrentPackage_PackageLock;
    TESPackage* CurrentPackage_pPackage;
    char timing[0x10];
    float CurrentPackage_fPackageStartTime;
    char evaluation[0x24];
    int iNumberItemsActivate;
    PackageNode ObjectList;
    void UpdateMiddleLow(Actor* actor);
};
extern Reference* pPlayer_2;
extern void* BSTSingletonSDMBase_pinstanceS_Calendar;
extern int iNumberActorsAllowedToFollowPlayer_uValue_str;
extern float fAIEscortWaitDistanceInterior_uValue_str, fAIEscortWaitDistanceExterior_uValue_str, appTimer_fDelta;
extern float AIProcess_fCurrentGameHour;
extern int AIProcess_eCurrentGameMonth, AIProcess_iCurrentGameYear;
extern char AIProcess_cCurrentGameDay;
extern const int* Procedure_Action[];
Owner* ReleaseOwner(Owner*, unsigned);
extern int AIProcess_GetProcedureIndexRunning(AIProcess*);
extern bool AIProcess_CheckforNewPackage(AIProcess*,Actor*,bool);
extern void AIProcess_ClearCurrentDataforProcess(AIProcess*,Actor*);
extern void Actor_AlertAccompanyToPackageChange(Actor*);
extern void AIProcess_SetLocationForPackage(AIProcess*,Actor*,int);
extern void AIProcess_ResetTarget(AIProcess*,Actor*);
extern bool AIProcess_CanProcessPackage(AIProcess*,Actor*,TESPackage*);
extern Reference* PackageLocation_GetLocReference(void*);
extern int PackageLocation_GetLocType(void*);
extern bool Actor_IsPathing(Actor*);
extern bool Actor_IsWaitingOnPath(Actor*);
extern void TESForm_GetFormByNumericID(int);
extern float Calendar_GetHour(void*);
extern unsigned char Calendar_GetDay(void*);
extern float TESPackage_GetPackageRadiusActorToLocation(TESPackage*,Actor*,int);
extern void* TESPackage_GetLocationWorld(TESPackage*,Actor*);
extern void* TESPackage_GetLocationCell(TESPackage*,Actor*);
extern Point* TESPackage_GetLocationCoord(TESPackage*,Point*,Actor*);
extern void Actor_SetPathfindingGoal_NiPoint3(Actor*,Point*,void*,void*,float,void*);
extern int Actor_GetProcessLevel(Actor*);
extern void Actor_SetHeading_float(Actor*,float);
extern void AIProcess_AddToProcedureIndexRunning(AIProcess*,Actor*,int32_t);
extern void AIProcess_ProcessUseItem_Low_Generic(AIProcess*,Actor*);
extern void Actor_EndInterruptPackage(Actor*,int);
extern void* TESPackage_GetPackageSecondLocation(TESPackage*);
extern void AIProcess_ProcessActivate_Low(AIProcess*,Actor*,bool);
extern void AIProcess_SetTargetForPackage(AIProcess*,Actor*);
extern void AIProcess_CreateFollowforEscort(AIProcess*,Actor*,TESPackage*);
extern void AIProcess_ProcessNotify(AIProcess*,Actor*);
extern void AIProcess_ProcessFlee(AIProcess*,Actor*);
extern void AIProcess_ProcessFleeNonCombat_Low(AIProcess*,Actor*);
extern void AIProcess_ProcessAmbushWait_Low(AIProcess*,Actor*);
extern void AIProcess_ProcessAcquire_Low(AIProcess*,Actor*);
extern void AIProcess_ProcessAlarm_Low(AIProcess*,Actor*);
extern void AIProcess_ProcessPursue_MiddleHigh(AIProcess*,Actor*,unsigned);
extern void AIProcess_ProcessPursue_Low(AIProcess*,Actor*,unsigned);
extern void AIProcess_ProcessFollow_Low(AIProcess*,Actor*);
extern void AIProcess_ProcessMovementBlocked(AIProcess*,Actor*);
extern bool PlayerCharacter_IsPlayerFollower(Reference*,Actor*);
extern int PlayerCharacter_GetNumberOfFollowers(Reference*);
extern void TESPackage_SetWaiting(TESPackage*,int);
extern int PackageTarget_GetTargValue(void*);
extern float TESObjectREFR_GetDistanceSqFromReference(Actor*,Reference*,void*,void*,bool);
extern void AIProcess_ProcessEscort_Low(AIProcess*,Actor*);
extern void AIProcess_ProcessGuard(AIProcess*,Actor*);
extern void AIProcess_ProcessCustom(AIProcess*,Actor*,bool,bool,float);
extern int Actor_GetCurrentProcessType(Actor*);
extern void AIProcess_PackageDone(AIProcess*,Actor*,TESPackage*);
extern bool TESPackage_GetOncePerDay(TESPackage*);
extern bool TESPackage_GetIsCreated(TESPackage*);
extern void Actor_SetRunOnceExtraPackage(Actor*,TESPackage*,unsigned char);
extern void BSSimpleList_ObjectstoAcquire_Remove(PackageNode*,void**,void*,void*);
extern void AIProcess_SetProcedureIndexRunning(AIProcess*,int);

static bool AtDestination(TESPackage* package,Actor* actor) {
    return package->AtDestination(actor,0,-1.0f,false);
}
static bool UsesHeading(Reference* target) {
    if (!target) return false;
    return Field<TESForm*>(target,0xe0)->UsesHeading();
}
static bool HasLocationType3(TESPackage* package) {
    void* location=Field<void*>(package,0x38);
    return location && PackageLocation_GetLocType(location)==3;
}
static int Procedure(AIProcess* process,TESPackage* package) {
    int type=Field<int>(package,0xc0);
    return Procedure_Action[type][(AIProcess_GetProcedureIndexRunning(process))];
}
static void ResetMovement(Actor* actor) {
    void* state=Field<void*>(actor,0x300);
    Field<float>(state,0x48)=AIProcess_fCurrentGameHour;
    Field<int>(state,0x4c)=0;
    Field<unsigned int>(state,0x50)=((AIProcess_iCurrentGameYear<<4|AIProcess_eCurrentGameMonth)<<9)|AIProcess_cCurrentGameDay;
}

static bool EnsureObject(AIProcess* process,Actor* actor,RefPtr& object) {
    if (!object) {
        AIProcess_SetTargetForPackage(process,actor);
        RefHandles::GetSmartPointer(Field<BSPointerHandle<TESObjectREFR> >(process,0xbc),object);
    }
    return object!=0;
}

void AIProcess::UpdateMiddleLow(Actor* actor) {
    if (!actor) return;
    if ((Field<uint32_t>(actor,0x130)&0x1e0000)!=0x60000) {
    bool changed=false;
    if (AIProcess_CheckforNewPackage(this,actor,false)) {
        changed=true;
        AIProcess_ClearCurrentDataforProcess(this,actor);
        Actor_AlertAccompanyToPackageChange(actor);
        AIProcess_SetLocationForPackage(this,actor,0);
    }
    TESPackage* package=CurrentPackage_pPackage;
    if (package && Field<int>(package,0xc0)!=-1 && !(Field<unsigned char>(package,0x22)&1)) {
        AIProcess_ResetTarget(this,actor);
        void* location=Field<void*>(CurrentPackage_pPackage,0x38);
        RefPtr object;
        RefHandles::GetSmartPointer(Field<BSPointerHandle<TESObjectREFR> >(this,0xbc),object);
        RefPtr spgenericloc;
        RefHandles::GetSmartPointer(Field<BSPointerHandle<TESObjectREFR> >(this,0xc0),spgenericloc);
        if (AIProcess_CanProcessPackage(this,actor,CurrentPackage_pPackage)) {
            switch (Procedure(this,CurrentPackage_pPackage)) {
            case 0: {
                Reference* target=0;
                Point points[2];
                if (location) target=PackageLocation_GetLocReference(location);
                if (!target) target=spgenericloc;
                if (!AtDestination(CurrentPackage_pPackage,actor) && !Actor_IsPathing(actor)) {
                    TESForm_GetFormByNumericID(0x3a);
                    Calendar_GetHour(BSTSingletonSDMBase_pinstanceS_Calendar);
                    float range=TESPackage_GetPackageRadiusActorToLocation((&CurrentPackage_pPackage)[0],actor,0);
                    TESPackage* current=CurrentPackage_pPackage;
                    if (Field<unsigned char>(current,0x24)==5) range=0;
                    void* world=TESPackage_GetLocationWorld(current,actor);
                    void* cell=TESPackage_GetLocationCell(current,actor);
                    Actor_SetPathfindingGoal_NiPoint3(actor,TESPackage_GetLocationCoord(current,&points[0],actor),cell,world,range,0);
                }
                if (Actor_GetProcessLevel(actor)==2 && AtDestination(CurrentPackage_pPackage,actor)) {
                    if (UsesHeading(target) || HasLocationType3(CurrentPackage_pPackage)) {
                        Actor_SetHeading_float(actor,target ? Field<float>(target,0xc8) : actor->GetRotation(&points[1])->z);
                    }
                    AIProcess_AddToProcedureIndexRunning(this,actor,1);
                }
                break;
            }
            case 0x1b: case 0x31: AIProcess_ProcessUseItem_Low_Generic(this,actor); break;
            case 0xb: Actor_EndInterruptPackage(actor,0); break;
            case 0x30:
                if (object) {
                    Reference* form=Field<unsigned char>(object,0x1a)==0x41 ? object.m_pObject : 0;
                    if (form) {
                        if (TESPackage_GetPackageSecondLocation(CurrentPackage_pPackage) && !CurrentPackage_pPackage->CanUse(form,actor,0,-1.0f,true)) break;
                        AIProcess_ProcessActivate_Low(this,actor,true);
                    }
                }
                break;
            case 2: AIProcess_ProcessActivate_Low(this,actor,true); break;
            case 0x10:
                if (EnsureObject(this,actor,object) && object.m_pObject!=pPlayer_2) AIProcess_CreateFollowforEscort(this,actor,package);
                AIProcess_AddToProcedureIndexRunning(this,actor,1);
                break;
            case 0x28: AIProcess_AddToProcedureIndexRunning(this,actor,2); break;
            case 0x19: AIProcess_ProcessNotify(this,actor); break;
            case 9: AIProcess_ProcessFlee(this,actor); break;
            case 0x21: AIProcess_ProcessFleeNonCombat_Low(this,actor); break;
            case 0x1d: AIProcess_ProcessAmbushWait_Low(this,actor); break;
            case 0xd: AIProcess_ProcessActivate_Low(this,actor,false); break;
            case 3: AIProcess_ProcessAcquire_Low(this,actor); break;
            case 8: AIProcess_ProcessAlarm_Low(this,actor); break;
            case 0xe:
                if (pMiddleHigh) AIProcess_ProcessPursue_MiddleHigh(this,actor,0);
                else AIProcess_ProcessPursue_Low(this,actor,0);
                break;
            case 1:
                if (Field<int>(CurrentPackage_pPackage,0xc0)==0x18) AIProcess_AddToProcedureIndexRunning(this,actor,-1);
                break;
            case 6: case 0x1a: AIProcess_ProcessFollow_Low(this,actor); break;
            case 0x32: AIProcess_ProcessMovementBlocked(this,actor); break;
            case 0xc:
                if (!EnsureObject(this,actor,object)) { AIProcess_AddToProcedureIndexRunning(this,actor,1); break; }
                if (!(bool)((Field<unsigned>(object.m_pObject,0x10)>>5)&1)) {
                    if (Field<unsigned char>(package,0x22)&1) {
                        if (PlayerCharacter_IsPlayerFollower(pPlayer_2,actor)) break;
                        int limit=iNumberActorsAllowedToFollowPlayer_uValue_str;
                        if (PlayerCharacter_GetNumberOfFollowers(pPlayer_2)<limit) TESPackage_SetWaiting(package,0);
                        break;
                    }
                    unsigned char type=Field<unsigned char>(package,0x24);
                    if (type!=0x1c) {
                        float limit;
                        float distance;
                        if (type==1) {
                            limit=(float)PackageTarget_GetTargValue(Field<void*>(package,0x40));
                            distance=TESObjectREFR_GetDistanceSqFromReference(actor,object,0,0,true);
                            limit*=limit;
                        } else {
                            PackageTarget_GetTargValue(Field<void*>((&CurrentPackage_pPackage)[0],0x40));
                            void* extra=Field<void*>(actor,0xb8);
                            limit=(extra && (Field<unsigned char>(extra,0x40)&1)) ? fAIEscortWaitDistanceInterior_uValue_str : fAIEscortWaitDistanceExterior_uValue_str;
                            distance=TESObjectREFR_GetDistanceSqFromReference(actor,object,0,0,true);
                            limit=limit*limit*0.25f;
                        }
                        if (distance>limit) break;
                    }
                }
            case 0x26: case 0x35: AIProcess_AddToProcedureIndexRunning(this,actor,1); break;
            case 7: AIProcess_ProcessEscort_Low(this,actor); break;
            case 0x2e: AIProcess_ProcessGuard(this,actor); break;
            case 0x34: AIProcess_ProcessCustom(this,actor,changed,false,appTimer_fDelta); break;
            case 0x37: AIProcess_ProcessCustom(this,actor,changed,true,appTimer_fDelta); break;
            }
        }
        if (Actor_GetCurrentProcessType(actor)==2 && CurrentPackage_pPackage && Procedure(this,CurrentPackage_pPackage)==0x37) {
            if (!(Field<unsigned char>(this,0xde)&0x20)) {
                AIProcess_PackageDone(this,actor,CurrentPackage_pPackage);
                Field<unsigned char>(this,0xde)|=0x20;
            }
            TESPackage* current=CurrentPackage_pPackage;
            Field<unsigned char>(this,0xde)&=~4;
            if (current && Field<int>(current,0xc0)==0 && !AtDestination(current,actor)) {
                AIProcess_AddToProcedureIndexRunning(this,actor,-1);
                return;
            }
            if (CurrentPackage_pPackage && TESPackage_GetOncePerDay(CurrentPackage_pPackage)) {
                TESPackage* owned=CurrentPackage_pPackage;
                Actor_SetRunOnceExtraPackage(actor,owned,Calendar_GetDay(BSTSingletonSDMBase_pinstanceS_Calendar));
            }
            if (CurrentPackage_pPackage && TESPackage_GetIsCreated(CurrentPackage_pPackage))
                Actor_EndInterruptPackage(actor,0);
            Owner*& owner=Field<Owner*>(this,0x88);
            if (owner) ReleaseOwner(owner,1);
            owner=0;
            while (!ObjectList.IsEmpty()) {
                void* pobj=ObjectList.value;
                if (pobj) ReleaseOwner(static_cast<Owner*>(pobj),1);
                BSSimpleList_ObjectstoAcquire_Remove(&ObjectList,&pobj,0,0);
            }
            TESPackage* previous=CurrentPackage_pPackage;
            if (previous && !Field<int>(previous,0x58)) {
                AIProcess_CheckforNewPackage(this,actor,true);
                if (previous!=CurrentPackage_pPackage) AIProcess_SetProcedureIndexRunning(this,0);
            }
        }
    }
    if (!Actor_IsWaitingOnPath(actor)) ResetMovement(actor);
    } else ResetMovement(actor);
}
}   // namespace ns_AIProcess_UpdateMiddleLow

// @f4 0x140e2ee10  game/ai/AIProcess.cpp:1762
namespace ns_AIProcess_ProcessFollow_Low {
class TESWorldSpace;







class BSActiveGraphIfInactiveEvent;
namespace BGSInventoryListEvent { class Event; }
namespace ActorValueEvents { class ActorValueChangedEvent; }
class TESObjectCELL;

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
    TESWorldSpace* GetWorldspace();
    float GetDistanceSqFromReference(const TESObjectREFR*, bool, bool, bool) const;
    TESObjectCELL* pParentCell;                  // +B8
    OBJ_REFR data;                               // +C0
};
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    enum
    {
        INDEX_MASK = (1u << IndexBits) - 1,
        AGE_MASK = ((1u << AgeBits) - 1) << IndexBits,
        IN_USE_BIT = 1u << (IndexBits + AgeBits)
    };

    uint32_t uiHandle;   // name is a guess
};

template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H {};

struct HandleEntry
{
    uint32_t uiBits;             // +0x00 age bits and the in-use bit, as in a handle
    BSHandleRefObject* pObject;  // +0x08
};

extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];  // the handle table of HandleManager

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // Inline in the engine header; the game keeps an out-of-line copy of it per type.
    static bool GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& aspObject)
    {
        typedef BSUntypedPointerHandle<21, 5> Handle;
        uint32_t uiHandle = ahHandle.uiHandle;
        if (uiHandle)
        {
            uint32_t uiIndex = uiHandle & Handle::INDEX_MASK;
            uint32_t uiAge = uiHandle & Handle::AGE_MASK;
            HandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
            aspObject = static_cast<T*>(rEntry.pObject);
            // The handle index is kept in the upper bits of the object's reference count.
            if (!(rEntry.uiBits & Handle::IN_USE_BIT) || (rEntry.uiBits & Handle::AGE_MASK) != uiAge
                || (static_cast<uint32_t>(aspObject->m_uiRefCount) >> 11) != uiIndex)
            {
                ahHandle.uiHandle = 0;
                aspObject = 0;
            }
        }
        else
        {
            aspObject = 0;
        }
        return aspObject != 0;
    }
};

class BSPathingAvoidNodeArray;
class Actor : public TESObjectREFR
{
public:
    bool SetPathfindingGoal(const NiPoint3&, TESObjectCELL*, TESWorldSpace*, float, BSPathingAvoidNodeArray*);
};
class PlayerCharacter
{
public:
    bool IsPlayerFollower(Actor*);
    int GetNumberOfFollowers();
};


// TESPackage::Load restores the trailing fields individually.
struct PACKAGE_DATA
{
    unsigned int packageFlags; // inferred
    char packageType; // inferred
    unsigned char uiUnknown05; // meaning unknown
    unsigned char uiUnknown06; // meaning unknown
    unsigned short uiUnknown08; // meaning unknown
    unsigned short uiUnknown0A; // meaning unknown
};

class TESPackage : public TESForm
{
public:
    virtual bool IsActorAtLocation(Actor*, bool, float, bool);
    bool GetIsCreated();
    void SetWaiting(bool);
    float GetPackageRadiusActorToRefTarget(Actor*, bool);
    PACKAGE_DATA PackData;
    class TESPackageData* pPackData;
    class PackageLocation* pPackLoc;
};
class ActorPackage
{
public:
    void Clear(Actor&);
    BSSpinLock PackageLock;
    TESPackage* pPackage;
    class ActorPackageData* pData;
    BSPointerHandle<TESObjectREFR> hTarget;
    int iCurrentProcedureIndex;
    float fPackageStartTime;
    unsigned int iModifiedPackageFlag;
    unsigned short iModifiedInterruptFlag;
    unsigned char ucActorPackageFlags, ucPreferredSpeed;
};

class AIProcess
{
public:
    bool SetTargetForPackage(Actor*);
    void AddToProcedureIndexRunning(Actor*, int);
    void ClearCurrentDataforProcess(Actor*);
    bool CheckforNewPackage(Actor*, bool);
private:
    void ProcessFollow_Low(Actor* apActor);

    class MiddleLowProcessData* pMiddleLow;
    class MiddleHighProcessData* pMiddleHigh;
    class HighProcessData* pHigh;
    ActorPackage CurrentPackage;
    float fHourLastProcessed, fTimeAdjustmentsMade;
    unsigned int iDateLastProcessed;
    class CachedValues* pCachedValues;
    int iNumberItemsActivate;
    BSSimpleList<class ObjectstoAcquire*> ObjectList;
    BSSimpleList<TESObjectREFR*> GenericLocationsList;
    ObjectstoAcquire* pAcquireObject;
    ObjectstoAcquire* pSavedAcquireObject;
    float fEssentialDownTimer, fDeathTime, fTrackedDamage;
    class TESBoundObject* pItemBeingUsed;
    AITimer fCombatDelayTimer;
    BSPointerHandle<TESObjectREFR> hFollowTarget, hTarget;
};

extern bool Actor_IsPathing(Actor*);
extern PlayerCharacter* pPlayer_2;
extern int iNumberActorsAllowedToFollowPlayer_uValue_str;
extern const float real_bf800000;

// src: PC_PDB_2019 0x140e2ee10
void AIProcess::ProcessFollow_Low(Actor* apActor)
{
    if (CurrentPackage.pPackage && ((CurrentPackage.pPackage->PackData.packageFlags >> 16) & 1))
    {
        if (pPlayer_2->IsPlayerFollower(apActor))
            return;
        int followerLimit = iNumberActorsAllowedToFollowPlayer_uValue_str;
        if (pPlayer_2->GetNumberOfFollowers() >= followerLimit)
            return;
        CurrentPackage.pPackage->SetWaiting(false);
    }
    NiPointer<TESObjectREFR> sptarget;
    typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> RefHandles;
    RefHandles::GetSmartPointer(hTarget, sptarget);
    if (!sptarget)
    {
        SetTargetForPackage(apActor);
        RefHandles::GetSmartPointer(hTarget, sptarget);
    }
    if (!sptarget || (CurrentPackage.pPackage->pPackLoc &&
        CurrentPackage.pPackage->IsActorAtLocation(apActor, false, real_bf800000, false) &&
        CurrentPackage.pPackage->PackData.packageType == 1))
    {
        AddToProcedureIndexRunning(apActor, 1);
        if (CurrentPackage.pPackage->GetIsCreated())
        {
            ClearCurrentDataforProcess(apActor);
            CurrentPackage.Clear(*apActor);
            CheckforNewPackage(apActor, false);
        }
    }
    else
    {
        float radius = CurrentPackage.pPackage->GetPackageRadiusActorToRefTarget(apActor, false);
        bool sameWorld = true;
        TESWorldSpace* actorWorld = apActor->GetWorldspace();
        if (actorWorld != sptarget->GetWorldspace())
            sameWorld = false;
        if (!Actor_IsPathing(apActor) && sptarget &&
            (!sameWorld || apActor->GetDistanceSqFromReference(sptarget, false, false, true) > radius * radius))
        {
            TESObjectCELL* cell = sptarget->pParentCell;
            apActor->SetPathfindingGoal(sptarget->data.Location, cell,
                                        sptarget->GetWorldspace(), radius, 0);
        }
    }
}
}   // namespace ns_AIProcess_ProcessFollow_Low

// @f4 0x140e2fa20  game/ai/AIProcess.cpp:4022
namespace ns_AIProcess_ProcessFleeNonCombat_Low {
class TESForm {
public:
    virtual ~TESForm();

private:
    uint8_t formData[0x18];
};

class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

protected:
    long refCount;
};

class BSHandleRefObject : public NiRefObject {
public:
    uint32_t GetRefCount() const { return refCount & 0x3ff; }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0)
            DeleteThis();
    }
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {};

template <class T>
class NiPointer {
public:
    NiPointer() : ptr(nullptr) {}
    NiPointer& operator=(NiPointer&& other)
    {
        if (this != &other) {
            if (ptr)
                ptr->DecRefCount();
            ptr = other.ptr;
            other.ptr = nullptr;
        }
        return *this;
    }
    ~NiPointer()
    {
        if (ptr)
            ptr->DecRefCount();
    }
    T* get() const { return ptr; }

private:
    T* ptr;
};

template <unsigned IndexBits, unsigned AgeBits>
class BSUntypedPointerHandle {
private:
    uint32_t value;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5>>
class BSPointerHandle : public Handle {
public:
    BSPointerHandle(const BSPointerHandle& other) : Handle(other) {}
};

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T>& handle, NiPointer<T>& result);
    static BSPointerHandle<T> CreateHandle(T* object);

    static BSPointerHandle<T> GetHandle(T* object);
};

typedef BSPointerHandle<TESObjectREFR> ObjectRefHandle;
extern "C" const ObjectRefHandle BSUntypedPointerHandle_21_5_hNull;
typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> ObjectRefHandleManager;

template <>
inline ObjectRefHandle ObjectRefHandleManager::GetHandle(TESObjectREFR* object)
{
    if (object && !object->GetRefCount())
        return BSUntypedPointerHandle_21_5_hNull;
    return CreateHandle(object);
}

class PackageTarget {
public:
    int GetTargValue() const;
};

class TESPackage {
public:
    PackageTarget* GetPackageTarget() const { return packageTarget; }

private:
    uint8_t packageData[0x40];
    PackageTarget* packageTarget;
};

class AIProcess {
public:
    bool SetTargetForPackage(Actor* actor);

private:
    void ProcessFleeNonCombat_Low(Actor* actor);
    TESObjectREFR* GetLocationForPackage(Actor* actor, TESPackage* package, bool useCurrentLocation);

    uint8_t beforeCurrentPackage[0x20];
    TESPackage* currentPackage;
    uint8_t beforeFleeHandles[0xbc - 0x28];
    ObjectRefHandle fleeTarget;
    ObjectRefHandle fleeLocation;
};

extern "C" TESPackage* AIProcess_GetRunOncePackage_AIProcess_MiddleHigh_2(AIProcess* process);

// src: offline symbol metadata
void AIProcess::ProcessFleeNonCombat_Low(Actor* apActor)
{
    TESPackage* package = AIProcess_GetRunOncePackage_AIProcess_MiddleHigh_2(this);
    if (!package)
        package = currentPackage;

    NiPointer<TESObjectREFR> target;
    {
        NiPointer<TESObjectREFR> sptarget;
        ObjectRefHandleManager::GetSmartPointer(fleeTarget, sptarget);
        if (!sptarget.get()) {
            SetTargetForPackage(apActor);
            ObjectRefHandleManager::GetSmartPointer(fleeTarget, sptarget);
        }
        target = static_cast<NiPointer<TESObjectREFR>&&>(sptarget);
    }

    if (currentPackage) {
        TESObjectREFR* location = GetLocationForPackage(apActor, currentPackage, false);
        fleeLocation = ObjectRefHandleManager::GetHandle(location);
    }

    if (PackageTarget* packageTarget = package->GetPackageTarget())
        packageTarget->GetTargValue();
}
}   // namespace ns_AIProcess_ProcessFleeNonCombat_Low

// @f4 0x140e310d0  game/ai/AIProcess.cpp:3011
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_AIProcess_ProcessGuardStartTravelToLocation {
#define NIPOINT3_SPECIAL_MEMBERS

class Actor;
class BSPathingAvoidNodeArray;
class TESWorldSpace;

template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle {
    uint32_t handle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5>>
class BSPointerHandle : private Handle {};


class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    TESObjectREFR* GetLinkedRef(BGSKeyword* keyword);
    TESWorldSpace* GetWorldspace();

    char precedingParentCell[0xb8 - 0x30];
    TESObjectCELL* pParentCell;
    NiPoint3 angle;
    uint32_t referenceFlags;
    NiPoint3 location;
    char followingLocation[0x110 - 0xdc];
};

template <class T>
class NiPointer {
public:
    NiPointer() : object(0) {}
    ~NiPointer()
    {
        if (object)
            object->DecRefCount();
    }

    T* get() const { return object; }

private:
    T* object;
};

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static __declspec(noalias) bool GetSmartPointer(BSPointerHandle<T>& handle, NiPointer<T>& pointer);
};

struct PathingRequestFlags {
    unsigned char pathFlags[3];
    unsigned char useExactGoal : 1;
    unsigned char allowPartialPath : 1;
};

class BSPathingRequest {
public:
    virtual void Destroy(unsigned int flags);

    void IncRef() { _InterlockedIncrement(&refCount); }
    void DecRef()
    {
        if (_InterlockedDecrement(&refCount) == 0)
            Destroy(1);
    }

    long refCount;
    char precedingFlags[0x80 - 0x0c];
    PathingRequestFlags flags;
};

class PathingRequest : public BSPathingRequest {
public:
    PathingRequest();

    static __forceinline void* operator new(size_t size) throw()
    {
        return MemoryManager::Instance().Allocate(size, 0, false);
    }

    static void operator delete(void* memory)
    {
        MemoryManager::Instance().Deallocate(memory, false);
    }

private:
    char followingFlags[0x140 - sizeof(BSPathingRequest)];
};

struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer(T* object) : ptr(object) { Acquire(); }
    ~BSTSmartPointer()
    {
        if (ptr)
            ptr->DecRef();
    }

    T* operator->() const { return ptr; }
    T* get() const { return ptr; }

private:
    void Acquire()
    {
        if (ptr)
            ptr->IncRef();
    }

    T* ptr;
};

typedef BSTSmartPointer<BSPathingRequest> PathRequestPtr;

class Actor : public TESObjectREFR {
public:
    TESObjectCELL* GetEditorLocationInteriorCell();
    TESWorldSpace* GetEditorLocationWorld();
    bool IsImmobile() const;
    void BuildRequest(const PathRequestPtr& request, const NiPoint3& point,
                      TESObjectCELL* cell, TESWorldSpace* world, float radius,
                      BSPathingAvoidNodeArray* avoid, bool useAvoid);
    void BuildRequest(const PathRequestPtr& request, TESObjectREFR* target, float radius)
    {
        TESObjectCELL* cell = target->pParentCell;
        BuildRequest(request, target->location, cell, target->GetWorldspace(), radius, 0, false);
    }
    bool SetPathfindingGoal(const PathRequestPtr& request);

    char precedingEditorLocation[0x2d8 - 0x110];
    NiPoint3 EditorLocCoord;
};

enum PACK_LOC_TYPE {
    kNearSelf = 2,
    kAtEditorLocation = 3,
    kLinkedReference = 6
};

class PackageLocation {
public:
    PACK_LOC_TYPE GetLocType() const;
    TESObjectREFR* GetLocReference() const;
};


class TESPackage {
public:
    unsigned int GetLocationRadius(Actor* actor);

    char precedingLocation[0x38];
    PackageLocation* pLocation;
    PackageTarget* pTarget;
};

class IAIWorldLocation {
public:
    virtual ~IAIWorldLocation();
    virtual void Clone();
    virtual void RecycleChildren();
    virtual void IsInSameSpaceAs();
    virtual void GetRefDistanceSqFrom();
    virtual void IsRefAt();
    virtual void GetOrientation();
    virtual const NiPoint3& GetPosition() const;
    virtual TESObjectCELL* GetCell() const;
    virtual TESWorldSpace* GetWorldSpace() const;
    virtual void GetOuterBoundRadius();
    virtual float GetRadius() const;
};

class GuardActorPackageData {
public:
    enum GUARD_STATE {
        kTraveling = 1
    };

    char precedingState[8];
    GUARD_STATE eState;
    char precedingWarnFromLoc[0x38 - 0x0c];
    const IAIWorldLocation* pWarnFromLoc;
};

struct ActorPackage {
    char precedingPackage[8];
    TESPackage* pPackage;
    char followingPackage[0x20];
};

class AIProcess {
    void ProcessGuardStartTravelToLocation(Actor* apActor, GuardActorPackageData* apData);

    char precedingCurrentPackage[0x18];
    ActorPackage CurrentPackage;
    char precedingTarget[0xbc - 0x48];
    BSPointerHandle<TESObjectREFR> hTarget;
    BSPointerHandle<TESObjectREFR> hGenericLocation;
};

extern "C" TESPackage* AIProcess_GetRunOncePackage_AIProcess_MiddleHigh_2(AIProcess* process);
extern "C" const float real_41f00000;
extern "C" const float real_3f000000;
extern "C" const float real_41700000;
extern __declspec(thread) uint32_t etMemContextS;

class MemoryContextScope {
public:
    explicit MemoryContextScope(uint32_t context) : previous(etMemContextS)
    {
        etMemContextS = context;
    }

    ~MemoryContextScope() { etMemContextS = previous; }

private:
    uint32_t previous;
};

inline void CopyPosition(NiPoint3& destination, const NiPoint3& source)
{
    destination.x = source.x;
    destination.y = source.y;
    destination.z = source.z;
}

// src: PC_PDB_2019 0x140e310d0
void AIProcess::ProcessGuardStartTravelToLocation(Actor* apActor, GuardActorPackageData* apData)
{
    NiPoint3 location;
    TESObjectREFR* target = 0;
    TESObjectCELL* cell = static_cast<TESObjectCELL*>(static_cast<void*>(target));
    TESWorldSpace* world = 0;
    float radius;

    TESPackage* package = AIProcess_GetRunOncePackage_AIProcess_MiddleHigh_2(this);
    if (!package)
        package = CurrentPackage.pPackage;

    const IAIWorldLocation* warnFrom = apData->pWarnFromLoc;
    if (warnFrom) {
        CopyPosition(location, warnFrom->GetPosition());
        cell = warnFrom->GetCell();
        world = warnFrom->GetWorldSpace();
        radius = warnFrom->GetRadius();
    } else {
        PackageLocation* packageLocation = package->pLocation;
        PackageTarget* packageTarget = package->pTarget;
        if (packageLocation && packageLocation->GetLocType() == kAtEditorLocation) {
            location = NiPoint3(apActor->EditorLocCoord.x, apActor->EditorLocCoord.y, apActor->EditorLocCoord.z);
            cell = apActor->GetEditorLocationInteriorCell();
            world = apActor->GetEditorLocationWorld();
        } else {
            if (packageLocation) {
                if (packageLocation->GetLocType() == kNearSelf) {
                    target = apActor;
                } else if (packageLocation->GetLocType() == kLinkedReference) {
                    target = apActor->GetLinkedRef(0);
                } else {
                    NiPointer<TESObjectREFR> spgenericloc;
                    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hGenericLocation, spgenericloc);
                    target = packageLocation->GetLocReference();
                    TESObjectREFR* genericLocation = spgenericloc.get();
                    if (!target && !AIProcess_GetRunOncePackage_AIProcess_MiddleHigh_2(this))
                        target = genericLocation;
                }
            }

            if (!target) {
                NiPointer<TESObjectREFR> sptarget;
                BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hTarget, sptarget);
                target = sptarget.get();
            }
        }

        if (packageLocation) {
            radius = static_cast<float>(package->GetLocationRadius(apActor));
        } else if (packageTarget) {
            radius = static_cast<float>(packageTarget->GetTargValue());
        } else {
            radius = real_41f00000;
        }
    }

    radius *= real_3f000000;
    radius = radius > real_41700000 ? radius : real_41700000;
    if (!apActor->IsImmobile()) {
        if (target) {
            MemoryContextScope context(0x4a);
            BSTSmartPointer<PathingRequest> request(new PathingRequest);
            apActor->BuildRequest(request.get(), target, radius);
            PathingRequestFlags& rFlags = request->flags;
            rFlags.useExactGoal = false;
            rFlags.allowPartialPath = true;
            apActor->SetPathfindingGoal(request.get());
            apData->eState = GuardActorPackageData::kTraveling;
        } else if (cell || world) {
            MemoryContextScope context(0x4a);
            BSTSmartPointer<PathingRequest> request(new PathingRequest);
            apActor->BuildRequest(request.get(), location, cell, world, radius, 0, false);
            PathingRequestFlags& rFlags = request->flags;
            rFlags.useExactGoal = false;
            rFlags.allowPartialPath = true;
            apActor->SetPathfindingGoal(request.get());
            apData->eState = GuardActorPackageData::kTraveling;
        }
    } else {
        apData->eState = GuardActorPackageData::kTraveling;
    }
}
}   // namespace ns_AIProcess_ProcessGuardStartTravelToLocation
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x140e330d0  shared/tesforms/world/TESObjectREFR.h:709
// TESObjectREFR_ForEachInteraction_lambda_643ddb6f: finds the holder for a key (TESObjectREFR_GetInteractionExtra) and, when there is one, hands the value to its table
// (BSTArray_ForEach_lambda_643ddb6f) under the global spin lock in ExtraInteraction_Lock. The shared BSSpinLock (scoped lock and unlock after
// CommonLibF4's BSAutoLock); the holder and its table are private stand-ins in own words.

void BSSpinLock_Lock(BSSpinLock* lock, const char* id);   // BSSpinLock::Lock

class AutoLock
{
public:
    AutoLock(BSSpinLock& lock) : lock(&lock)
    {
        BSSpinLock_Lock(this->lock, 0);
    }

    ~AutoLock()
    {
        if (lock)
        {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0)
            {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            }
            else
            {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

private:
    BSSpinLock* lock;
};

extern BSSpinLock ExtraInteraction_Lock;

struct HolderTable
{
    void BSTArray_ForEach_lambda_643ddb6f(void* const& value);

    uint8_t unknown000[0x8];
};

struct ExtraInteraction
{
    uint8_t unknown000[0x18];
    HolderTable InteractionsA;
};

ExtraInteraction* TESObjectREFR_GetInteractionExtra(void* key);

void TESObjectREFR_ForEachInteraction_lambda_643ddb6f(void* key, void* value)
{
    ExtraInteraction* holder = TESObjectREFR_GetInteractionExtra(key);
    if (holder)
    {
        AutoLock guard(ExtraInteraction_Lock);
        holder->InteractionsA.BSTArray_ForEach_lambda_643ddb6f(value);
    }
}

// @f4 0x140e33140  shared/tesforms/world/TESObjectREFR.h:1004
namespace ns_TESObjectREFR_ForEachInventoryItem_AIProcessPriv_AddIfHelper {
struct Manager;
struct Inner {
    char pad_00[0x20];
};
struct BGSInventoryList {
    char pad_00[0x58];
    Inner DataA;
    BSReadWriteLock RWLock;
};
struct Pair {
    void* first;
    void* second;
};
struct TESObjectREFR {
    char pad_00[0xf8];
    BGSInventoryList* pInventoryList;
    void ForEachInventoryItem(void* value, bool skip);
};

void BSReadWriteLock_LockForRead(BSReadWriteLock* lock);
void BSReadWriteLock_UnlockRead(BSReadWriteLock* lock);
void BSTArray_ForEach_AIProcessPriv(Inner* target, void* value);
Manager* TESObjectREFR_HasContainer();
void* BGSInventoryItem_GetScratchItem();
void TESContainer_ForEachContainerObject_lambda_f9601594(Manager* manager, Pair* pair);

// Scoped hold of a lock for the duration of a block.
struct LockHold {
    BSReadWriteLock* lock;
    LockHold(BSReadWriteLock* target) {
        lock = target;
        BSReadWriteLock_LockForRead(lock);
    }
    ~LockHold() {
        if (lock) BSReadWriteLock_UnlockRead(lock);
    }
};

// Applies a value to the owner's sub-object under its lock, or forwards it to a manager.
void TESObjectREFR::ForEachInventoryItem(void* arFunctor, bool abSkipIfOriginalContainer) {
    BGSInventoryList* owner = pInventoryList;
    if (owner) {
        LockHold hold(&owner->RWLock);
        BSTArray_ForEach_AIProcessPriv(&owner->DataA, arFunctor);
    } else if (!abSkipIfOriginalContainer) {
        Manager* manager = TESObjectREFR_HasContainer();
        if (manager) {
            Pair pair;
            pair.first = BGSInventoryItem_GetScratchItem();
            pair.second = arFunctor;
            TESContainer_ForEachContainerObject_lambda_f9601594(manager, &pair);
        }
    }
}
}   // namespace ns_TESObjectREFR_ForEachInventoryItem_AIProcessPriv_AddIfHelper

// @f4 0x140e331d0  shared/tesforms/world/TESObjectREFR.h:1004
namespace ns_TESObjectREFR_ForEachInventoryItem_BuildMultiTargetObjectListFunctor {
struct Manager;
struct Inner {
    char pad_00[0x20];
};
struct BGSInventoryList {
    char pad_00[0x58];
    Inner DataA;
    BSReadWriteLock RWLock;
};
struct Pair {
    void* first;
    void* second;
};
struct TESObjectREFR {
    char pad_00[0xf8];
    BGSInventoryList* pInventoryList;
    void ForEachInventoryItem(void* value, bool skip);
};

void BSReadWriteLock_LockForRead(BSReadWriteLock* lock);
void BSReadWriteLock_UnlockRead(BSReadWriteLock* lock);
void BSTArray_ForEach_BuildMultiTargetObjectListFunctor(Inner* target, void* value);
Manager* TESObjectREFR_HasContainer();
void* BGSInventoryItem_GetScratchItem();
void TESContainer_ForEachContainerObject_lambda_d139ecb7(Manager* manager, Pair* pair);

// Scoped hold of a lock for the duration of a block.
struct LockHold {
    BSReadWriteLock* lock;
    LockHold(BSReadWriteLock* target) {
        lock = target;
        BSReadWriteLock_LockForRead(lock);
    }
    ~LockHold() {
        if (lock) BSReadWriteLock_UnlockRead(lock);
    }
};

// Applies a value to the owner's sub-object under its lock, or forwards it to a manager.
void TESObjectREFR::ForEachInventoryItem(void* arFunctor, bool abSkipIfOriginalContainer) {
    BGSInventoryList* owner = pInventoryList;
    if (owner) {
        LockHold hold(&owner->RWLock);
        BSTArray_ForEach_BuildMultiTargetObjectListFunctor(&owner->DataA, arFunctor);
    } else if (!abSkipIfOriginalContainer) {
        Manager* manager = TESObjectREFR_HasContainer();
        if (manager) {
            Pair pair;
            pair.first = BGSInventoryItem_GetScratchItem();
            pair.second = arFunctor;
            TESContainer_ForEachContainerObject_lambda_d139ecb7(manager, &pair);
        }
    }
}
}   // namespace ns_TESObjectREFR_ForEachInventoryItem_BuildMultiTargetObjectListFunctor

// @f4 0x140e33260  shared/tesforms/world/TESObjectREFR.h:1004
namespace ns_TESObjectREFR_ForEachInventoryItem_EvaluateInventoryFunctor {
struct Manager;
struct Inner {
    char pad_00[0x20];
};
struct BGSInventoryList {
    char pad_00[0x58];
    Inner DataA;
    BSReadWriteLock RWLock;
};
struct Pair {
    void* first;
    void* second;
};
struct TESObjectREFR {
    char pad_00[0xf8];
    BGSInventoryList* pInventoryList;
    void ForEachInventoryItem(void* value, bool skip);
};

void BSReadWriteLock_LockForRead(BSReadWriteLock* lock);
void BSReadWriteLock_UnlockRead(BSReadWriteLock* lock);
void BSTArray_ForEach_EvaluateInventoryFunctor(Inner* target, void* value);
Manager* TESObjectREFR_HasContainer();
void* BGSInventoryItem_GetScratchItem();
void TESContainer_ForEachContainerObject_lambda_207bcdb4(Manager* manager, Pair* pair);

// Scoped hold of a lock for the duration of a block.
struct LockHold {
    BSReadWriteLock* lock;
    LockHold(BSReadWriteLock* target) {
        lock = target;
        BSReadWriteLock_LockForRead(lock);
    }
    ~LockHold() {
        if (lock) BSReadWriteLock_UnlockRead(lock);
    }
};

// Applies a value to the owner's sub-object under its lock, or forwards it to a manager.
void TESObjectREFR::ForEachInventoryItem(void* arFunctor, bool abSkipIfOriginalContainer) {
    BGSInventoryList* owner = pInventoryList;
    if (owner) {
        LockHold hold(&owner->RWLock);
        BSTArray_ForEach_EvaluateInventoryFunctor(&owner->DataA, arFunctor);
    } else if (!abSkipIfOriginalContainer) {
        Manager* manager = TESObjectREFR_HasContainer();
        if (manager) {
            Pair pair;
            pair.first = BGSInventoryItem_GetScratchItem();
            pair.second = arFunctor;
            TESContainer_ForEachContainerObject_lambda_207bcdb4(manager, &pair);
        }
    }
}
}   // namespace ns_TESObjectREFR_ForEachInventoryItem_EvaluateInventoryFunctor
