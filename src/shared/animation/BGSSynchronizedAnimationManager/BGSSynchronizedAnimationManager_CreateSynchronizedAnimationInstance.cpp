#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <new>
// src: PC_PDB_2019 0x140810900
extern int MemoryManager_Instance_uiinitFence;struct Heap{void MemoryManager_UpdateInitState(int*);void*MemoryManager_Allocate(size_t,unsigned,bool);};extern Heap MemoryManager_Instance_cbuffer;
inline void*operator new(size_t n){if(MemoryManager_Instance_uiinitFence!=2)MemoryManager_Instance_cbuffer.MemoryManager_UpdateInitState(&MemoryManager_Instance_uiinitFence);return MemoryManager_Instance_cbuffer.MemoryManager_Allocate(n,0,false);}
class BSReadWriteLock{public:unsigned owner,state;void LockForWrite();void UnlockWrite();void Lock(){LockForWrite();}void Unlock(){UnlockWrite();}};
class BGSSynchronizedAnimationInstance{public:virtual void Destroy(unsigned);long refs;unsigned fieldc;void*f10;void*f18;void*f20;void*f28;void*f30;void*f38;void*f40;void*f48;void*f50;void*f58;void*f60;void*f68;void*f70;void*f78;void*f80;void*f88;void*f90;void*f98;void*fa0;void*fa8;void*fb0;void*fb8; BGSSynchronizedAnimationInstance(unsigned);};
struct BSTSmartPointerIntrusiveRefCount{};template<class T,class P>class BSTSmartPointer{public:T*p;BSTSmartPointer(const BSTSmartPointer&other):p(other.p){if(other.p)_InterlockedIncrement(&other.p->refs);}BSTSmartPointer&operator=(T*next){T*old=p;if(next!=old){if(next)_InterlockedIncrement(&next->refs);p=next;if(old&&_InterlockedDecrement(&old->refs)==0)old->Destroy(1);}return*this;}};
typedef BSTSmartPointer<BGSSynchronizedAnimationInstance,BSTSmartPointerIntrusiveRefCount>InstancePtr;
struct ArrayStorage:BSTArrayHeapAllocator,BSTArrayBase{};
class BGSSynchronizedAnimationManager{public:void*f0;void*f8;void*f10;ArrayStorage CurrentSynchAnimA;BSReadWriteLock SynchAnimALock;void CreateSynchronizedAnimationInstance(InstancePtr&,unsigned);};
void BGSSynchronizedAnimationManager::CreateSynchronizedAnimationInstance(InstancePtr&arspAnimationInstance,unsigned auiNumCharactersInScene){BSAutoLock<BSReadWriteLock>guard(SynchAnimALock);arspAnimationInstance=new BGSSynchronizedAnimationInstance(auiNumCharactersInScene);ArrayStorage&array=CurrentSynchAnimA;BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>allocator(&array);unsigned index=array.AddUninitialized(allocator,array.capacity,sizeof(InstancePtr));if(index!=~0u){InstancePtr*slot=(InstancePtr*)array.data+index;if(slot)new(slot)InstancePtr(arspAnimationInstance);}}
