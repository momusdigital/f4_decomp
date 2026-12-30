// Functions of bsmain/BSTextureStreamer in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <stddef.h>
#include <type_traits>
#include <string.h>
#include <new>
#include "BSTArray.h"
#include "BSFixedString.h"
#include <intrin.h>
#include <cstdint>
#include "shared/BSTSmallIndexScatterTableUtil.h"

// @f4 0x141cb1ed0  bsmain/bstextureindex.h:140
namespace ns_BSTextureIndex_Index_ctor {
extern "C" void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator*);
extern "C" void BSTArrayBase_ctor(BSTArrayBase*);
class ArrayAllocatorConstructor:public BSTArrayHeapAllocator {public:ArrayAllocatorConstructor(){BSTArrayHeapAllocator_ctor(this);}};
class ArrayBaseConstructor:public BSTArrayBase {public:ArrayBaseConstructor(){BSTArrayBase_ctor(this);}};
template<class T,class Allocator>class BSTArray:public ArrayAllocatorConstructor,public ArrayBaseConstructor {};
class BSTSmartPointerIntrusiveRefCount;
template<class T,class RefPolicy>class BSTSmartPointer {public:T* pPtr;};
namespace BSResource {
 class Stream;
 struct FileID {unsigned int uiFile,uiExt;FileID():uiFile(0),uiExt(0){}};
 struct ID:FileID {unsigned int uiDir;ID():uiDir(0){}};
}
class BSReadWriteLock {
public:unsigned int uiWriterThread;
 // bscore/bsreadwritelock.h:33 PC_PDB_2019 measured volatile lock word.
 volatile unsigned int uiLock;
 BSReadWriteLock();
};
extern unsigned int BSTSmallIndexScatterTableUtil_uiInvalidTableA[2];
template<class T,class Access>struct BSTSmallIndexScatterTableTraits {typedef Access AccessType;};
template<class Traits>class BSTSmallIndexScatterTable:public BSTSmallIndexScatterTableUtil,public Traits::AccessType {
public:unsigned int* pTableA;unsigned int uiSize,uiMask,uiAvail,uiLastFree;
 BSTSmallIndexScatterTable():pTableA(BSTSmallIndexScatterTableUtil_uiInvalidTableA),uiSize(2),uiMask(1),uiAvail(0),uiLastFree(0){}
};
namespace BSBTreeFile {
 class MemoryPager {public:unsigned int uiPageSize;bool AcquireRoot(void*&,unsigned __int64&,unsigned int&);};
 template<class Key,unsigned int PageSize>struct PageBasics {
  static unsigned int& Header(void* page){return static_cast<unsigned int*>(page)[PageSize/sizeof(unsigned int)-1];}
 };
 template<class Desc,class Key,unsigned int PageSize>struct PGFSEDL:PageBasics<Key,PageSize> {};
 template<class Pager,class Policy,unsigned int CacheSize>class BPTree:public Policy {
 public:
  class PagePtr {public:union{void* pV;};PagePtr():pV(0){}};
  Pager* pFPol;PagePtr pRoot;unsigned __int64 uiRootPageIndex;unsigned int uiActive,uiDepth;
  BPTree(Pager* pager):pFPol(pager),uiRootPageIndex(0),uiActive(0),uiDepth(0){
   void* root=0;unsigned int created=0;
   bool acquired=pFPol->AcquireRoot(root,uiRootPageIndex,created);
   pRoot.pV=root;
   if(created)Policy::Header(root)=0x80000000u;
   uiDepth+=acquired;
  }
 };
}
namespace BSTextureStreamer {class Pager:public BSBTreeFile::MemoryPager {};template<class T>struct NativeDesc;}
namespace BSGraphics {struct TextureHeader;}
namespace BSTextureIndex {
 template<class Pager,class Header>class Index {
 public:
  struct NameIDAccess {};
  BSTSmallIndexScatterTable<BSTSmallIndexScatterTableTraits<BSResource::ID*,NameIDAccess> > NameTable;
  BSTArray<BSTSmartPointer<BSResource::Stream,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator> DataFileA;
  BSResource::ID DataFileNameIDA[256];
  BSBTreeFile::BPTree<Pager,BSBTreeFile::PGFSEDL<BSTextureStreamer::NativeDesc<Header>,BSResource::ID,4096>,16> Tr;
  BSReadWriteLock RWLock;
  Index(Pager* apPager);
 };
}
// src: PC_PDB_2019 0x141cb1ed0
template<>BSTextureIndex::Index<BSTextureStreamer::Pager,BSGraphics::TextureHeader>::Index(BSTextureStreamer::Pager* apPager):Tr(apPager){}
static_assert(sizeof(BSTextureIndex::Index<BSTextureStreamer::Pager,BSGraphics::TextureHeader>)==3168,"Index layout");
}   // namespace ns_BSTextureIndex_Index_ctor

// @f4 0x141cb40f0  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_Stream {
struct BSTSmartPointerBSResource_StreamBSTSmartPointerIntrusiveRefCount;  // BSTSmartPointer<BSResource::Stream,BSTSmartPointerIntrusiveRefCount>

// BSTArray<BSTSmartPointer<BSResource::Stream,BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>
struct BSTSmartPointerBSResource_StreamBSTSmartPointerIntrusiveRefCountArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTSmartPointerBSResource_StreamBSTSmartPointerIntrusiveRefCountArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(BSTSmartPointer<BSResource::Stream,BSTSmartPointerIntrusiveRefCount>) */);
}
}   // namespace ns_BSTArray_AddUninitialized_Stream

// @f4 0x141cb98b0  bsmain/BSTextureStreamer.cpp:1846
// Atomic decrement that keeps the new count in a named local (as the engine's DecRefCount does).
inline long AtomicDecrement(volatile long* value)
{
    long count = _InterlockedDecrement(value);
    return count;
}


extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long ms);
extern "C" __declspec(dllimport) int __stdcall SetEvent(void* event);

struct RefObject
{
    virtual ~RefObject();
    virtual void DeleteThis();
    volatile long refCount;
};

struct Request
{
    char pad00[0x78];
    char name[8];
};

struct ObjectPtr
{
    RefObject* ptr;
    ObjectPtr& operator=(RefObject* p) throw()
    {
        RefObject* old = ptr;
        if (old != p)
        {
            if (p)
                _InterlockedIncrement(&p->refCount);
            ptr = p;
            if (old && AtomicDecrement(&old->refCount) == 0)
                old->DeleteThis();
        }
        return *this;
    }
};

struct Item
{
    char pad00[0xb0];
    uint64_t result;
    char pad0b8[0x10];
    ObjectPtr object;
    char name[8];
    uint64_t userData;
    char pad0e0[8];
    uint32_t type;
    uint32_t priority;
    char pad0f0[4];
    uint32_t state;
    char pad0f8[0xc];
    uint32_t count;
    char pad108[2];
    bool cancelled;
    char pad10b;
    bool active;
    bool finished;
};

struct Manager
{
    char pad00[0x88080];
    char queue[0x8200];
    char pool[0x8b20];
    void* event;
};

Item* BSTLocklessQueue_PtrMultiProdCons_Next_TextureRequest(void* pool);
struct Spin
{
    uint32_t n;
    Spin() throw() : n(0) {}
    void Yield() throw() { if (n < 10000) { ++n; Sleep(0); } else Sleep(1); }
};

inline Item* AcquireItem(void* pool)
{
    Spin spin;
    Item* item = BSTLocklessQueue_PtrMultiProdCons_Next_TextureRequest(pool);
    while (!item)
    {
        spin.Yield();
        item = BSTLocklessQueue_PtrMultiProdCons_Next_TextureRequest(pool);
    }
    return item;
}
inline Item* AcquireItem2(void* pool)
{
    Item* item;
    uint32_t spins = 0;
    while ((item = BSTLocklessQueue_PtrMultiProdCons_Next_TextureRequest(pool)) == 0)
    {
        if (spins < 10000) { ++spins; Sleep(0); }
        else Sleep(1);
    }
    return item;
}

void BSFixedString_operator_assign(void* dst, const void* src);
void BSTextureStreamer_NativeDesc_BSGraphics_TextureHeader_operator_assign(Item* item, Request* request);
void BSTLocklessQueue_PtrMultiProdCons_Add_TextureRequest(void* queue, Item* item);

bool BSTextureStreamer_Manager_RequestLoadForArraySlice(Manager* self, RefObject* object, Request* request,
                   uint32_t type, uint32_t priority, uint64_t userData)
{
    Spin spin;
    Item* item = BSTLocklessQueue_PtrMultiProdCons_Next_TextureRequest(self->pool);
    while (!item)
    {
        spin.Yield();
        item = BSTLocklessQueue_PtrMultiProdCons_Next_TextureRequest(self->pool);
    }
    BSFixedString_operator_assign(item->name, request->name);
    BSTextureStreamer_NativeDesc_BSGraphics_TextureHeader_operator_assign(item, request);
    item->result = 0;
    item->object = object;
    item->type = type;
    item->priority = priority;
    item->state = 0;
    item->count = 1;
    item->cancelled = false;
    item->userData = userData;
    item->active = true;
    item->finished = false;
    BSTLocklessQueue_PtrMultiProdCons_Add_TextureRequest(self->queue, item);
    SetEvent(self->event);
    return true;
}
