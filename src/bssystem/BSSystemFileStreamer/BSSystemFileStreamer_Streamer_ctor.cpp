#include "f4_common.h"
#include "BSFixedString.h"
template<class K,class V>struct BSTScatterTableDefaultKVStorage;
template<class K>struct BSTScatterTableDefaultHashPolicy {};
template<class T>struct BSTScatterTableHeapAllocator {};
template<class K,class V,template<class,class>class Storage>struct BSTScatterTableEntry;
template<class K,class V,template<class,class>class Storage,class Hash,class Allocator,int Count>struct BSTScatterTableTraits {
    typedef K Key;typedef Allocator Alloc;typedef BSTScatterTableEntry<K,V,Storage> Entry;
};
template<class Traits>class BSTScatterTableKernel:public Traits,public BSTScatterTableDefaultHashPolicy<typename Traits::Key> {
public:
    unsigned int uiSize,uiFree,uiLastFree;typename Traits::Entry* pTerminator;
    BSTScatterTableKernel(void* sentinel):uiSize(0),uiFree(0),uiLastFree(0),pTerminator(reinterpret_cast<typename Traits::Entry*>(sentinel)){}
};
template<class Traits>class BSTScatterTableBase:public BSTScatterTableKernel<Traits>,public Traits::Alloc {
public:
    typename Traits::Entry* pTable;
    BSTScatterTableBase(void* sentinel):BSTScatterTableKernel<Traits>(sentinel),pTable(0){}
};
template<class K,class V,template<class,class>class Storage,template<class>class Hash,template<class>class Allocator,int Count>class BSTScatterTable:public BSTScatterTableBase<BSTScatterTableTraits<K,V,Storage,Hash<K>,Allocator<BSTScatterTableEntry<K,V,Storage> >,Count> > {
    typedef BSTScatterTableBase<BSTScatterTableTraits<K,V,Storage,Hash<K>,Allocator<BSTScatterTableEntry<K,V,Storage> >,Count> > Base;
public:BSTScatterTable(void* sentinel):Base(sentinel){}
};
template<class K,class V>class BSTDefaultScatterTable:public BSTScatterTable<K,V,BSTScatterTableDefaultKVStorage,::BSTScatterTableDefaultHashPolicy,::BSTScatterTableHeapAllocator,8> {
    typedef BSTScatterTable<K,V,BSTScatterTableDefaultKVStorage,::BSTScatterTableDefaultHashPolicy,::BSTScatterTableHeapAllocator,8> Base;
public:BSTDefaultScatterTable(void* sentinel):Base(sentinel){}
};
template<class K,class V,class Table>class BSTHashMapTraits {public:typedef Table TableType;};
template<class Traits>class BSTHashMapBase:public Traits,public Traits::TableType {
    typedef typename Traits::TableType TableBaseType;
public:BSTHashMapBase(void* sentinel):TableBaseType(sentinel){}
};
template<class K,class V,template<class,class>class Table>class BSTHashMap:public BSTHashMapBase<BSTHashMapTraits<K,V,Table<K,V> > > {
    typedef BSTHashMapBase<BSTHashMapTraits<K,V,Table<K,V> > > Base;
public:BSTHashMap(void* sentinel):Base(sentinel){}
};
#include "BSTArray.h"
#include <windows.h>
extern unsigned int BSTScatterTableKernel_deadbeef_BSFixedString_uint;
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator*);
void BSTArrayBase_ctor(BSTArrayBase*);
template<class A>class ArrayAllocatorInit:public A{public:ArrayAllocatorInit(){BSTArrayHeapAllocator_ctor(this);}};
class ArrayCountInit:public BSTArrayBase{public:ArrayCountInit(){BSTArrayBase_ctor(this);}};
template<class T,class A>class BSTArray:public ArrayAllocatorInit<A>,public ArrayCountInit{};
template<class T>class BSTSingletonImplicit{};
template<class T>class BSTAtomicValue{public:T value;BSTAtomicValue(T v):value(v){}};
class BSReadWriteLock{public:unsigned int uiWriterThread;volatile unsigned int uiLock;BSReadWriteLock();};
class BSCriticalSection{public:CRITICAL_SECTION CriticalSection;BSCriticalSection(){InitializeCriticalSection(&CriticalSection);}};
class BSThread{public:virtual ~BSThread();BSCriticalSection CriticalSection;void* m_ThreadHandle;void* m_ParentHandle;unsigned int m_ThreadID,m_ParentID;volatile bool bThreadIsActive;BSThread();};
class BSEventFlag{public:void* hEvent;BSEventFlag(bool initial=false){hEvent=CreateEventA(0,false,initial,0);}};
namespace BSTLocklessQueue{template<class T,unsigned int N,unsigned int A>class ObjMultiProdCons;template<class T,unsigned int N>class ObjSingleProdCons;template<class T,unsigned int N>class PtrSingleProdCons;}
namespace BSSystemFileStreamer{
struct Entry;struct ControlRequest;struct PhysicalRequest;
class Streamer:public BSTSingletonImplicit<Streamer>{
public:
 virtual ~Streamer();
 class StreamerThread:public BSThread{public:virtual ~StreamerThread();Streamer* pThis;volatile bool bRunning;StreamerThread():pThis(0),bRunning(false){}};
 class ControlThread:public StreamerThread{public:virtual ~ControlThread();};
 class PhysicalReadThread:public StreamerThread{public:virtual ~PhysicalReadThread();};
 BSTHashMap<BSFixedString,unsigned int,BSTDefaultScatterTable> RegisteredPaths;
 BSTArray<unsigned __int64,BSTArrayHeapAllocator> FileVersionA;
 BSReadWriteLock FileVersionProtect;ControlThread Control;PhysicalReadThread PhysicalRead;
 BSEventFlag ControlHasWork,PhysicalHasWork,ControlEndPhase;
 BSCriticalSection RegisterProtect,EnableProtect,SignalWaitLock;
 unsigned __int64 ServicedFromCache,Misses;BSTAtomicValue<unsigned __int64> PinHits,PinMisses;
 volatile unsigned __int64 uiUncacheRequestID,uiUncachedHandledID;
 BSTLocklessQueue::ObjMultiProdCons<ControlRequest,8192,0>* pControlRequestQueue;
 BSTLocklessQueue::ObjSingleProdCons<PhysicalRequest,4>* pPhysicalRequestQueue;
 BSTLocklessQueue::PtrSingleProdCons<Entry,8192>* pCompletedPhysicalQueue;
 Entry* Entries;Entry** CacheTable;Entry* pAlloc;Entry* pAllocEnd;Entry* pTombstone;Entry** ppTombstoneSlot;Entry* pOldestEntry;Entry* pOldestHot;
 void* pPageMemAddr;char* pPageMemAlloc;char* pPageMemEnd;ControlRequest* pActiveControl;ControlRequest* pPrioTree;ControlRequest* pLowestPrio;ControlRequest* pFileTree;
 unsigned int uiCurrentID,ThreadEventTls,HotEntryCount;volatile bool bRun,bEnabled,bSignaledForWait;
 Streamer();
};
// src: PC_PDB_2019 0x141b4a180
Streamer::Streamer():RegisteredPaths(&BSTScatterTableKernel_deadbeef_BSFixedString_uint),ControlEndPhase(true),ServicedFromCache(0),Misses(0),PinHits(0),PinMisses(0),uiUncacheRequestID(0),uiUncachedHandledID(0),pControlRequestQueue(0),pPhysicalRequestQueue(0),pCompletedPhysicalQueue(0),Entries(0),CacheTable(0),pAlloc(0),pAllocEnd(0),pTombstone(0),ppTombstoneSlot(&pTombstone),pOldestEntry(0),pOldestHot(0),pPageMemAddr(0),pPageMemAlloc(0),pPageMemEnd(0),pActiveControl(0),pPrioTree(0),pLowestPrio(0),pFileTree(0),uiCurrentID(0),ThreadEventTls(TlsAlloc()),HotEntryCount(0),bRun(false),bEnabled(false),bSignaledForWait(false){Control.pThis=this;PhysicalRead.pThis=this;}
}
