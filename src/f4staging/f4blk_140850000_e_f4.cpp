// src/f4staging/f4blk_140850000_e_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSPathingLocation.h"
#include "BSTArray.h"
#include <intrin.h>
#include "NiPoint3.h"

// @f4 0x14085eb20
namespace f4m_14085eb20 {
class CombatNavmeshSearch; class CombatPathBuilder; class CombatNavmeshSearchNode; class BSFastNavmeshEdgeHandle;
class NiPoint3 {
public:
    float x,y,z;
    NiPoint3() {}
    NiPoint3(const NiPoint3& point) : x(point.x), y(point.y), z(point.z) {}
};
struct NiPoint2 { float x,y; };
template<class T> struct RequestPointer { T* pObject; };
void FUN_141b10fd0(BSTArrayHeapAllocator*);
void FUN_141b10d00(BSTArrayBase*);
template<class T> class RequestArray {
public:
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
    RequestArray() { FUN_141b10fd0(&allocator); FUN_141b10d00(&base); }
};
struct BSPathingStart { BSPathingLocation Location; float Tangent; };
struct BSPathingGoal {
    NiPoint3 TargetPoint;
    float fTargetAngleTolerance;
    BSPathingLocation Location;
    float fZDelta, fGoalRadius, fNormalizedSpeedAtGoal;
};
class BSPathingAvoidNodeArray;
struct BSPathingSearchAreaRestrictions { NiPoint3 Center; float fRadius; };
struct BSPathingRestrictions { RequestPointer<BSPathingAvoidNodeArray> spAvoidNodeArray; BSPathingSearchAreaRestrictions AreaRestrictions; };
struct BSPathingSearchParameters { float fPreferredCostFactor, fTangentSmoothingFactor; unsigned short uiRetryCount, uiFlags; };
class BSPathingLockData;
struct BSPathingActorAttributes { float fRadius, fHeight, fFloatHeight; RequestPointer<BSPathingLockData> spLockData; unsigned int uiData; unsigned char ucTraversalFlags; };
struct RequestSmallArrayAllocator {
    union { void* pHeap; unsigned int inlineActor; } data;
    unsigned int capacity;
};
struct RequestSmallArray { RequestSmallArrayAllocator allocator; BSTArrayBase base; };
struct MovementActorAvoidanceParameters { RequestSmallArray Actors; unsigned int uiFlags; };
struct MeanderSettingsData { enum MeanderType { NONE=0 } eType; NiPoint2 AmplitudeRange, WavelengthRange; };
class IMovementParameters;
struct BSIntrusiveRefCounted { unsigned int m_refCount; };
class BSPathingRequest : public BSIntrusiveRefCounted {
public:
    virtual ~BSPathingRequest();
    BSPathingStart Start;
    BSPathingGoal Goal;
    BSPathingRestrictions Restrictions;
    BSPathingSearchParameters SearchParameters;
    BSPathingActorAttributes ActorAttributes;
    MovementActorAvoidanceParameters ActorAvoidanceParameters;
    RequestPointer<IMovementParameters> spDefaultParameters;
    MeanderSettingsData MeanderSettings;
    RequestArray<BSPathingStart> OptionalStartArray;
    bool bShouldMotionCorrectStartIdle, bRequiresPathStartIdle, bDisablePathEndIdle;
};

class CombatPathingRequest : public BSPathingRequest {
public:
 bool QuerySearchFlag(CombatNavmeshSearch* search) const {
  typedef bool (*Query)(const CombatPathingRequest*,CombatNavmeshSearch*);
  return reinterpret_cast<Query>((*reinterpret_cast<void* const* const*>(this))[8])(this,search);
 }
};
struct BSTSmartPointerIntrusiveRefCount {};
template<class T,class P> class BSTSmartPointer { public: T* pObject; T& operator*() const { return *pObject; } T* operator->() const { return pObject; } };

extern NiPoint3 DAT_145c08da0;
template<class T,class E> class AStarNode;

class AStarSearchBase : public BSIntrusiveRefCounted {};
struct BSTObjectArenaHeapAlloc {};
template<class T,class Alloc,unsigned int N> class BSTObjectArena : public Alloc {
public: struct Page; Page* pHead; Page** ppTail; Page* pCurr; Page* pAvail; char* pCurrAddPos;char* pCurrHeadPos;unsigned int Size;
};
template<class T,class E,unsigned int N> class AStarNodeHeap { public: BSTObjectArena<AStarNode<T,E>,BSTObjectArenaHeapAlloc,N> Arena; };
class SearchTreePolicy : public BSTObjectArenaHeapAlloc { public: struct Node;unsigned int uiActiveEntry,uiAllocatedSize;Node* pRoot;Node* pAvailNodes; };
struct SearchTreeTraits {};
class SearchTree : public SearchTreeTraits,public SearchTreePolicy {};
template<class T,class E> class AStarQueue { public: float fMaxFitness; AStarNode<T,E>* Buckets[20]; };
class BSPrecisionTimer { public: __int64 iStartTime,iTargetTime; };
class SearchSmallArray { public: unsigned int uiCapacity; union { void* heap; AStarNode<CombatNavmeshSearchNode,BSFastNavmeshEdgeHandle>* entries[3]; } storage; unsigned int size; };
template<class T,class E,int N> class AStarSearch : public AStarSearchBase {
public:
 virtual ~AStarSearch();
 AStarNodeHeap<T,E,512> NodeHeap;
 SearchTree AStarNodeMap;
 AStarQueue<T,E> SearchQueue;
 AStarNode<T,E>* pBestNodeSoFar;AStarNode<T,E>* pLastSearchedNode;AStarNode<T,E>* pStartAStarNode;
 BSPrecisionTimer SearchTimer;
 SearchSmallArray ConnectedNodes;
 bool bIsRunningInTasklet;
};
template<class T> class SearchArray { public: BSTArrayHeapAllocator allocator;BSTArrayBase base; };
class CombatNavmeshSearch : public AStarSearch<CombatNavmeshSearchNode,BSFastNavmeshEdgeHandle,3> {
public:
 enum STATE { STATE_DEFAULT=0 };
 CombatPathBuilder* pBuilder;
 BSTSmartPointer<CombatPathingRequest,BSTSmartPointerIntrusiveRefCount> spRequest;
 SearchArray<CombatNavmeshSearchNode> NodeArray;
 SearchArray<BSFastNavmeshEdgeHandle> LinkArray;
 SearchArray<CombatNavmeshSearchNode> WaypointArray;
 const AStarNode<CombatNavmeshSearchNode,BSFastNavmeshEdgeHandle>* pAlternateGoalNode;
 STATE eState;
 CombatNavmeshSearch(CombatPathBuilder*,const BSTSmartPointer<CombatPathingRequest,BSTSmartPointerIntrusiveRefCount>&);
};
class CombatPathingGoalPolicy {
public: CombatNavmeshSearch* pSearch;CombatPathingGoalPolicy():pSearch(0) {} void Setup(CombatNavmeshSearch* search) { pSearch=search; }
};
class CombatPathingGoalPolicyRetreat : public CombatPathingGoalPolicy {
public: NiPoint3 Location;float fMinDistance;CombatPathingGoalPolicyRetreat():Location(DAT_145c08da0),fMinDistance(0) {}
};
class CombatPathingSearchPolicy { public: CombatNavmeshSearch* pSearch;CombatPathingSearchPolicy():pSearch(0) {} };
class CombatPathingSearchPolicyStandard : public CombatPathingSearchPolicy {
public:
 CombatPathingRequest* pRequest;
 bool bBackwardSearch,bLargeActor,bCanWalk,bCanSwim,bCanFloat;
 CombatPathingSearchPolicyStandard():pRequest(0),bBackwardSearch(false),bLargeActor(false),bCanWalk(true),bCanSwim(false),bCanFloat(false) {}
 void Setup(CombatNavmeshSearch*);
};
class BSNavmesh;
struct BSFastNavmeshTriHandle { BSNavmesh* pNavMesh;unsigned short usTriangle; };
struct BSFastNavmeshTriLocation : BSFastNavmeshTriHandle { NiPoint3 Location; };
class CombatPathingGoalPolicyLocation : public CombatPathingGoalPolicy { public: BSFastNavmeshTriLocation Goal; };
class CombatPathingGoalPolicyStandard : public CombatPathingGoalPolicyLocation {};
class NiRefObject {
public: virtual ~NiRefObject();virtual void DeleteThis();long m_uiRefCount;
 void DecRefCount() { unsigned int newRefCount=_InterlockedDecrement(&m_uiRefCount);if(newRefCount==0) DeleteThis(); }
};
class CombatObject : public NiRefObject {};
class CombatTargetLocationSearch : public CombatObject {};
template<class T> class NiPointer {
public:
 T* pObject;
 NiPointer():pObject(0) {}
 ~NiPointer() { T* object=pObject;if(object) object->DecRefCount(); }
};
class CombatPathingGoalPolicyFindTargetLocation : public CombatPathingGoalPolicyStandard {
public:
 NiPointer<CombatTargetLocationSearch> spTargetLocationSearch;
 void Setup(CombatNavmeshSearch*);
};
class CombatTunnelPathController { public: static float CalculateTunnelCost(const CombatPathingRequest&); };
template<class Base> class CombatPathingSearchPolicyTunnel : public Base {
public:
 float fTunnelCost;bool bTunneled;
 CombatPathingSearchPolicyTunnel():fTunnelCost(0),bTunneled(false) {}
 void Setup(CombatNavmeshSearch* search) { Base::Setup(search);CombatNavmeshSearch* owner=this->pSearch;
  fTunnelCost=CombatTunnelPathController::CalculateTunnelCost(*owner->spRequest);bTunneled=false; }
};class CombatChargingSearchData : public CombatObject {};
class CombatPath {
public: enum SPEED { SPEED_CHARGE=5 };static float GetNormalizedSpeed(SPEED);
};
class CombatPathingGoalPolicyCharge : public CombatPathingGoalPolicyFindTargetLocation {
public:
 NiPointer<CombatChargingSearchData> spSearchData;
 void Setup(CombatNavmeshSearch* search) {
  CombatPathingGoalPolicyFindTargetLocation::Setup(search);
  pSearch->spRequest->Goal.Location.uiClientData &= 0xf3;
  pSearch->spRequest->Goal.fNormalizedSpeedAtGoal=CombatPath::GetNormalizedSpeed(CombatPath::SPEED_CHARGE);
 }
};
struct ChargeMapTraits {};struct ChargeHashPolicy {};
class ChargeMapKernel : public ChargeMapTraits,public ChargeHashPolicy {
public:
 unsigned int uiSize,uiFree,uiLastFree;void* pTerminator;
 ChargeMapKernel(void* terminator):pTerminator(terminator) { uiSize=0;uiFree=0;uiLastFree=0; }
};
struct ChargeMapAllocator {};
class ChargeScatterTable : public ChargeMapKernel,public ChargeMapAllocator {
public: void* pTable;ChargeScatterTable(void* terminator):ChargeMapKernel(terminator),pTable(0) {}
};
struct ChargeHashMapTraits {};
class ChargeNodeMap : public ChargeHashMapTraits,public ChargeScatterTable {
public: ChargeNodeMap(void* terminator):ChargeScatterTable(terminator) {}
};
extern unsigned int DAT_14374dd40;
class CombatPathingSearchPolicyCharge : public CombatPathingSearchPolicyStandard {
public:
 NiPointer<CombatTargetLocationSearch> spTargetLocationSearch;
 NiPointer<CombatChargingSearchData> spSearchData;
 ChargeNodeMap NodeMap;
 CombatPathingSearchPolicyCharge():NodeMap(&DAT_14374dd40) {}
 void Setup(CombatNavmeshSearch*);
};template<class Goal,class Policy> class CombatNavmeshSearchT : public CombatNavmeshSearch,public Goal,public Policy {
public:
 CombatNavmeshSearchT(CombatPathBuilder*,const BSTSmartPointer<CombatPathingRequest,BSTSmartPointerIntrusiveRefCount>&);
 virtual ~CombatNavmeshSearchT();
};
static_assert(sizeof(CombatNavmeshSearch)==464,"search layout");
static_assert(sizeof(CombatPathingGoalPolicyCharge)==56,"charge goal layout");
static_assert(sizeof(CombatPathingSearchPolicyCharge)==88,"charge policy layout");
// src: PC_PDB_2019 0x14085eb20
template<>
CombatNavmeshSearchT<CombatPathingGoalPolicyCharge,CombatPathingSearchPolicyCharge>::CombatNavmeshSearchT(CombatPathBuilder* builder,const BSTSmartPointer<CombatPathingRequest,BSTSmartPointerIntrusiveRefCount>& request):CombatNavmeshSearch(builder,request)
{
 if(!spRequest.pObject->QuerySearchFlag(this)) eState=static_cast<STATE>(2);
 CombatPathingGoalPolicyCharge::Setup(this);
 CombatPathingSearchPolicyCharge::Setup(this);
}
}   // namespace f4m_14085eb20

// @f4 0x14085ecf0
namespace f4m_14085ecf0 {
struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefManager>
class BSTSmartPointer
{
public:
    T* operator->() const { return pPtr; }

    T* pPtr;
};

class CombatNavmeshSearch;
class CombatPathBuilder;

class CombatPathingRequest
{
public:
    virtual ~CombatPathingRequest();
    virtual void v08();
    virtual void v10();
    virtual void v18();
    virtual void v20();
    virtual void v28();
    virtual void v30();
    virtual void v38();
    virtual bool CanSearch(CombatNavmeshSearch* apSearch) const = 0;

    uint64_t unk08;
    NiPoint3 kStartLocation;
    uint32_t unk1C;
    uint32_t unk20;
    uint32_t unk24;
    uint32_t unk28;
    uint32_t unk2C;
    uint32_t unk30;
    uint32_t unk34;
    uint32_t unk38;
    uint32_t unk3C;
    uint32_t unk40;
    uint32_t unk44;
    uint32_t unk48;
    uint32_t unk4C;
    uint32_t unk50;
    uint32_t unk54;
    NiPoint3 kGoalLocation;
};

struct CombatPathingFlags
{
    uint8_t unk00;
    uint8_t unk01;
    uint8_t unk02;
    uint8_t unk03;
    uint8_t unk04;
    uint8_t unk05;
    uint8_t unk06;
    uint8_t unk07;
    uint8_t unk08;
    uint8_t unk09;
    uint8_t unk0A;
    uint8_t unk0B;
    uint8_t unk0C;
    uint8_t unk0D;
    uint8_t unk0E;
    uint8_t unk0F;
    uint8_t unk10;
    uint8_t unk11;
    uint8_t unk12;
    uint8_t unk13;
    uint8_t unk14;
    uint8_t unk15;
    uint8_t unk16;
    uint8_t unk17;
    uint8_t unk18;
    uint8_t unk19;
    uint8_t unk1A;
    uint8_t unk1B;
    uint8_t unk1C;
    uint8_t unk1D;
    uint8_t unk1E;
    uint8_t unk1F;
    uint8_t unk20;
    uint8_t unk21;
    uint8_t unk22;
    uint8_t unk23;
    uint8_t unk24;
    uint8_t unk25;
    uint8_t unk26;
    uint8_t unk27;
    uint8_t unk28;
    uint8_t unk29;
    uint8_t unk2A;
    uint8_t unk2B;
    uint8_t unk2C;
    uint8_t unk2D;
    uint8_t unk2E;
    uint8_t unk2F;
    uint8_t unk30;
    uint8_t unk31;
    uint8_t unk32;
    uint8_t unk33;
    uint8_t unk34;
    uint8_t unk35;
    uint8_t unk36;
    uint8_t unk37;
    uint8_t unk38;
    uint8_t unk39;
    uint8_t unk3A;
    uint8_t unk3B;
    uint8_t unk3C;
    uint8_t unk3D;
    uint8_t unk3E;
    uint8_t unk3F;
    uint8_t unk40;
    uint8_t unk41;
    uint8_t unk42;
    uint8_t unk43;
    uint8_t unk44;
    uint8_t unk45;
    uint8_t unk46;
    uint8_t unk47;
    uint8_t unk48;
    uint8_t unk49;
    uint8_t unk4A;
    uint8_t unk4B;
    uint8_t unk4C;
    uint8_t unk4D;
    uint8_t unk4E;
    uint8_t unk4F;
    uint8_t unk50;
    uint8_t unk51;
    uint8_t unk52;
    uint8_t unk53;
    uint8_t unk54;
    uint8_t unk55;
    uint8_t unk56;
    uint8_t unk57;
    uint8_t unk58;
    uint8_t unk59;
    uint8_t unk5A;
    uint8_t unk5B;
    uint8_t unk5C;
    uint8_t unk5D;
    uint8_t unk5E;
    uint8_t unk5F;
    uint8_t unk60;
    uint8_t unk61;
    uint8_t unk62;
    uint8_t unk63;
    uint8_t unk64;
    uint8_t unk65;
    uint8_t unk66;
    uint8_t unk67;
    uint8_t unk68;
    uint8_t unk69;
    uint8_t unk6A;
    uint8_t unk6B;
    uint8_t unk6C;
    uint8_t unk6D;
    uint8_t unk6E;
    uint8_t unk6F;
    uint8_t unk70;
    uint8_t unk71;
    uint8_t unk72;
    uint8_t unk73;
    uint8_t unk74;
    uint8_t unk75;
    uint8_t unk76;
    uint8_t unk77;
    uint8_t unk78;
    uint8_t unk79;
    uint8_t unk7A;
    uint8_t unk7B;
    uint8_t unk7C;
    uint8_t unk7D;
    uint8_t unk7E;
    uint8_t unk7F;
    uint8_t unk80;
    uint8_t unk81;
    uint8_t unk82;
    uint8_t unk83;
    uint8_t unk84;
    uint8_t unk85;
    uint8_t unk86;
    uint8_t unk87;
    uint8_t unk88;
    uint8_t unk89;
    uint8_t unk8A;
    uint8_t unk8B;
    uint8_t unk8C;
    uint8_t unk8D;
    uint8_t unk8E;
    uint8_t unk8F;
    uint8_t unk90;
    uint8_t unk91;
    uint8_t unk92;
    uint8_t unk93;
    uint8_t unk94;
    uint8_t unk95;
    uint8_t unk96;
    uint8_t unk97;
    uint8_t unk98;
    uint8_t unk99;
    uint8_t unk9A;
    uint8_t unk9B;
    uint8_t unk9C;
    uint8_t unk9D;
    uint8_t unk9E;
    uint8_t unk9F;
    uint8_t unkA0;
    uint8_t unkA1;
    uint8_t unkA2;
    uint8_t unkA3;
    uint8_t unkA4;
    uint8_t unkA5;
    uint8_t unkA6;
    uint8_t unkA7;
    uint8_t unkA8;
    uint8_t unkA9;
    uint8_t unkAA;
    uint8_t unkAB;
    uint8_t unkAC;
    bool bSearchStarted;
};

struct CombatPathingContext
{
    uint64_t unk00;
    uint64_t unk08;
    CombatPathingFlags* pFlags;
};

class CombatNavmeshSearch
{
public:
    CombatNavmeshSearch(CombatPathBuilder* apBuilder, const BSTSmartPointer<CombatPathingRequest, BSTSmartPointerIntrusiveRefCount>& arspRequest);
    virtual ~CombatNavmeshSearch();

    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0A0;
    uint64_t unk0A8;
    uint64_t unk0B0;
    uint64_t unk0B8;
    uint64_t unk0C0;
    uint64_t unk0C8;
    uint64_t unk0D0;
    uint64_t unk0D8;
    uint64_t unk0E0;
    uint64_t unk0E8;
    uint64_t unk0F0;
    uint64_t unk0F8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    CombatPathingContext* pContext;
    BSTSmartPointer<CombatPathingRequest, BSTSmartPointerIntrusiveRefCount> spRequest;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1A0;
    uint64_t unk1A8;
    uint64_t unk1B0;
    uint64_t unk1B8;
    uint64_t unk1C0;
    int32_t eSearchState;
    uint32_t unk1CC;
};

class CombatPathingGoalPolicyWithdraw
{
public:
    CombatPathingGoalPolicyWithdraw() : pSearch(0) {}

    // Takes the withdraw locations from the search's request.
    void Setup(CombatNavmeshSearch* apSearch)
    {
        pSearch = apSearch;
        const CombatPathingRequest* pRequest = apSearch->spRequest.pPtr;
        kWithdrawFrom = pRequest->kStartLocation;
        kWithdrawTo = pRequest->kGoalLocation;
    }

    CombatNavmeshSearch* pSearch;
    NiPoint3 kWithdrawFrom;
    NiPoint3 kWithdrawTo;
    uint64_t unk20;
};

class CombatPathingSearchPolicyStandard
{
public:
    CombatPathingSearchPolicyStandard() : pSearch(0), pPath(0), bUnk10(false), bUnk11(false), bAllowPartial(true), bUnk13(false), bUnk14(false), iUnk18(0) {}

    void Setup(CombatNavmeshSearch* apSearch);

    CombatNavmeshSearch* pSearch;
    void* pPath;
    bool bUnk10;
    bool bUnk11;
    bool bAllowPartial;
    bool bUnk13;
    bool bUnk14;
    int32_t iUnk18;
};

class CombatPathingSearchPolicyWithdraw : public CombatPathingSearchPolicyStandard
{
};

template <class GoalPolicy, class SearchPolicy>
class CombatNavmeshSearchT : public CombatNavmeshSearch, public GoalPolicy, public SearchPolicy
{
public:
    CombatNavmeshSearchT(CombatPathBuilder* apBuilder, const BSTSmartPointer<CombatPathingRequest, BSTSmartPointerIntrusiveRefCount>& arspRequest);
    virtual ~CombatNavmeshSearchT();
};

// src: PC_PDB_2019 0x14085ecf0
template <>
CombatNavmeshSearchT<CombatPathingGoalPolicyWithdraw, CombatPathingSearchPolicyWithdraw>::CombatNavmeshSearchT(CombatPathBuilder* apBuilder, const BSTSmartPointer<CombatPathingRequest, BSTSmartPointerIntrusiveRefCount>& arspRequest)
    : CombatNavmeshSearch(apBuilder, arspRequest)
{
    if (!spRequest->CanSearch(this))
        eSearchState = 2;
    CombatPathingGoalPolicyWithdraw::Setup(this);
    pContext->pFlags->bSearchStarted = true;
    CombatPathingSearchPolicyWithdraw::Setup(this);
}
}   // namespace f4m_14085ecf0
