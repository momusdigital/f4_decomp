#include "shared/AStarNode.h"
#include "BSIntrusiveRefCounted.h"
#include "shared/AStarSearchBase.h"
#include "shared/BSFastNavmeshTriHandle.h"
namespace BSCRC32 {void GenerateCRC(unsigned int&,unsigned int,unsigned int);}
extern unsigned char BSTScatterTableKernel_deadbeef_CombatNavmeshSearchNode;
template<class K,class V> struct BSTScatterTableDefaultKVStorage {K Key;V Value;};
template<class K,class V,template<class,class>class Storage> struct BSTScatterTableEntry:public Storage<K,V> {BSTScatterTableEntry* pNext;};
template<class K> struct BSTScatterTableDefaultHashPolicy {};
template<class E> struct BSTScatterTableHeapAllocator {};
class ScrapHeap;
template<class E> struct BSTScatterTableScrapAllocator {ScrapHeap* pThreadScrapHeap;};
template<class K,class V,template<class,class>class Storage,class Hash,class Allocator,unsigned Alignment> struct BSTScatterTableTraits {
    typedef K KeyType;typedef V ValueType;typedef BSTScatterTableEntry<K,V,Storage> Entry;typedef Hash HashPolicy;typedef Allocator AllocatorType;
};
template<class Traits> class BSTScatterTableKernel:public Traits,public Traits::HashPolicy {
public:
    typedef typename Traits::Entry Entry;
    typedef typename Traits::KeyType Key;
    typedef typename Traits::ValueType Value;
    struct NoOpPreviousValueFunctor {};
    BSTScatterTableKernel():uiSize(0),uiFree(0),uiLastFree(0),pTerminator(reinterpret_cast<Entry*>(&BSTScatterTableKernel_deadbeef_CombatNavmeshSearchNode)){}
    unsigned int uiSize,uiFree,uiLastFree;
    Entry* pTerminator;
    template<class F> bool SetAt(Entry*,unsigned int,const Key&,const Value&,F&);
};
template<class Traits> class BSTScatterTableBase:public BSTScatterTableKernel<Traits>,public Traits::AllocatorType {
public:
    typedef typename Traits::Entry Entry;
    typedef typename Traits::KeyType Key;
    typedef typename Traits::ValueType Value;
    Entry* pTable;
    BSTScatterTableBase():pTable(0){}
    struct iterator {
        Entry* pCurrent;Entry* pEnd;
        iterator(Entry* current,Entry* end):pCurrent(current),pEnd(end){SkipEmpty();}
        void SkipEmpty(){while(pCurrent<pEnd && !pCurrent->pNext)++pCurrent;}
        iterator& operator++(){++pCurrent;SkipEmpty();return *this;}
        bool operator!=(const iterator& other)const{return pCurrent!=other.pCurrent;}
        Entry& operator*()const{return *pCurrent;}
    };
    iterator begin()const{Entry* first=0;Entry* last=0;if(pTable){first=pTable;last=pTable+this->uiSize;}return iterator(first,last);}
    iterator end()const{Entry* last=0;if(pTable)last=pTable+this->uiSize;return iterator(last,last);}
    unsigned int size()const{return this->uiSize-this->uiFree;}
    void insert(Key key,Value value){
        unsigned int hash;BSCRC32::GenerateCRC(hash,static_cast<unsigned short>(key),0);
        typename BSTScatterTableKernel<Traits>::NoOpPreviousValueFunctor previous;
        while(!this->SetAt(pTable,hash,key,value,previous))Rehash();
    }
protected:explicit BSTScatterTableBase(unsigned int count);
private:void Rehash();
};
template<class K,class V,template<class,class>class Storage,template<class>class Hash,template<class>class Alloc,unsigned Alignment> class BSTScatterTable:public BSTScatterTableBase<BSTScatterTableTraits<K,V,Storage,Hash<K>,Alloc<BSTScatterTableEntry<K,V,Storage> >,Alignment> > {
    typedef BSTScatterTableBase<BSTScatterTableTraits<K,V,Storage,Hash<K>,Alloc<BSTScatterTableEntry<K,V,Storage> >,Alignment> > Base;
public:BSTScatterTable():Base(){} explicit BSTScatterTable(unsigned int count):Base(count) {}
};
template<class K,class V> class BSTDefaultScatterTable:public BSTScatterTable<K,V,::BSTScatterTableDefaultKVStorage,::BSTScatterTableDefaultHashPolicy,::BSTScatterTableHeapAllocator,8> {
    typedef BSTScatterTable<K,V,::BSTScatterTableDefaultKVStorage,::BSTScatterTableDefaultHashPolicy,::BSTScatterTableHeapAllocator,8> Base;
public:BSTDefaultScatterTable():Base(){} explicit BSTDefaultScatterTable(unsigned int count):Base(count) {}
};
template<class K,class V> class BSTDefaultScrapScatterTable:public BSTScatterTable<K,V,::BSTScatterTableDefaultKVStorage,::BSTScatterTableDefaultHashPolicy,::BSTScatterTableScrapAllocator,8> {};
template<class K,class V,class T> struct BSTHashMapTraits {typedef T Table;};
template<class Traits> class BSTHashMapBase:public Traits,public Traits::Table {
public:BSTHashMapBase():Traits::Table(){} explicit BSTHashMapBase(unsigned int count):Traits::Table(count) {}
};
template<class K,class V,template<class,class>class TablePolicy=BSTDefaultScatterTable> class BSTHashMap:public BSTHashMapBase<BSTHashMapTraits<K,V,TablePolicy<K,V> > > {
    typedef BSTHashMapBase<BSTHashMapTraits<K,V,TablePolicy<K,V> > > Base;
public:BSTHashMap():Base(){} explicit BSTHashMap(unsigned int count):Base(count) {}
};
template<class K,class V> class BSTScrapHashMap:public BSTHashMapBase<BSTHashMapTraits<K,V,BSTDefaultScrapScatterTable<K,V> > > {};

#include "BSTArray.h"
#include <intrin.h>
class CombatNavmeshSearch; class CombatPathBuilder; class CombatNavmeshSearchNode; class BSFastNavmeshEdgeHandle;
class CombatPathingRequest {
public:
 bool QuerySearchFlag(CombatNavmeshSearch* search) const {
  typedef bool (*Query)(const CombatPathingRequest*,CombatNavmeshSearch*);
  return reinterpret_cast<Query>((*reinterpret_cast<void* const* const*>(this))[8])(this,search);
 }
};
struct BSTSmartPointerIntrusiveRefCount {};
template<class T,class P> class BSTSmartPointer { public: T* pObject; T& operator*() const { return *pObject; } T* operator->() const { return pObject; } };
class NiPoint3 { public: float x,y,z; NiPoint3() {} NiPoint3(const NiPoint3& p):x(p.x),y(p.y),z(p.z) {} };
extern NiPoint3 NiPoint3_ZERO;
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
public: NiPoint3 Location;float fMinDistance;CombatPathingGoalPolicyRetreat():Location(NiPoint3_ZERO),fMinDistance(0) {}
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
struct BSFastNavmeshTriLocation : BSFastNavmeshTriHandle { NiPoint3 Location; };
class CombatPathingGoalPolicyLocation : public CombatPathingGoalPolicy { public: BSFastNavmeshTriLocation Goal; };
class CombatPathingGoalPolicyStandard : public CombatPathingGoalPolicyLocation {};
class CombatAimController;class Actor;
template<class T>class NiPointer {public:T* pObject;NiPointer():pObject(0){}};
class CombatRange {public:float fMinRange,fMaxRange;CombatRange():fMinRange(0),fMaxRange(0){}};
class CombatPathingGoalPolicyFindAttackLocation:public CombatPathingGoalPolicyLocation {
public:
 NiPointer<CombatAimController> spAimController;
 CombatRange OptimalRange,MaximumRange;
 NiPointer<Actor> spAttacker,spTarget;
 NiPoint3 LOSLocationOffset,GoalLocation;
 BSTHashMap<unsigned int,CombatNavmeshSearchNode> NodeMap;
 CombatPathingGoalPolicyFindAttackLocation():LOSLocationOffset(NiPoint3_ZERO),GoalLocation(NiPoint3_ZERO){}
 void Setup(CombatNavmeshSearch*);
};
class CombatTunnelPathController { public: static float CalculateTunnelCost(const CombatPathingRequest&); };
template<class Base> class CombatPathingSearchPolicyTunnel : public Base {
public:
 float fTunnelCost;bool bTunneled;
 CombatPathingSearchPolicyTunnel():fTunnelCost(0),bTunneled(false) {}
 void Setup(CombatNavmeshSearch* search) { Base::Setup(search);CombatNavmeshSearch* owner=this->pSearch;
  fTunnelCost=CombatTunnelPathController::CalculateTunnelCost(*owner->spRequest);bTunneled=false; }
};template<class Goal,class Policy> class CombatNavmeshSearchT : public CombatNavmeshSearch,public Goal,public Policy {
public:
 CombatNavmeshSearchT(CombatPathBuilder*,const BSTSmartPointer<CombatPathingRequest,BSTSmartPointerIntrusiveRefCount>&);
 virtual ~CombatNavmeshSearchT();
};
static_assert(sizeof(CombatNavmeshSearch)==464,"search layout");
// src: PC_PDB_2019 0x14110d190
template<>
CombatNavmeshSearchT<CombatPathingGoalPolicyFindAttackLocation,CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard> >::CombatNavmeshSearchT(CombatPathBuilder* builder,const BSTSmartPointer<CombatPathingRequest,BSTSmartPointerIntrusiveRefCount>& request):CombatNavmeshSearch(builder,request)
{
 if(!spRequest.pObject->QuerySearchFlag(this)) eState=static_cast<STATE>(2);
 CombatPathingGoalPolicyFindAttackLocation::Setup(this);
 CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>::Setup(this);
}

static_assert(sizeof(CombatPathingGoalPolicyFindAttackLocation)==152,"Attack policy layout");
static_assert(sizeof(CombatNavmeshSearchT<CombatPathingGoalPolicyFindAttackLocation,CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard> >)==648,"Attack search layout");
