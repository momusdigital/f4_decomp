#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
inline bool BSSpinLock::TryLock()
{
 unsigned int thread=GetCurrentThreadId();
 bool acquired;
 if(owningThread==thread) {
  _InterlockedIncrement((long*)&lockCount);
  acquired=true;
 }else {
  acquired=_InterlockedCompareExchange((long*)&lockCount,1,0)==0;
  if(acquired) { owningThread=thread;_mm_mfence(); }
 }
 return acquired;
}
class BSActorPathingMessage {
public:
 unsigned char message[24];
 BSActorPathingMessage& operator=(const BSActorPathingMessage&);
};
template<unsigned int N> class BSTSmallArrayHeapAllocator {
public:
 unsigned int capacity;
 union { void* heap; unsigned char local[N]; };
 inline void* GetData() { return capacity&0x80000000?local:heap; }
};
template<class T,class A> class BSTArray:public A,public BSTArrayBase {
public:
 inline T& operator[](unsigned int index) {return static_cast<T*>(this->GetData())[index];}
 void Remove(unsigned int,unsigned int);
};
class BSActorPathingMessageQueue {
public:
 unsigned char inherited[8];
 BSTArray<BSActorPathingMessage,BSTSmallArrayHeapAllocator<24> > MessagesA;
 BSSpinLock MessagesALock;
 bool TryPop(BSActorPathingMessage&);
};
// src: PC_PDB_2019 0x1424a4760
bool BSActorPathingMessageQueue::TryPop(BSActorPathingMessage& arMessage)
{
 bool result=MessagesALock.TryLock();
 if(result) {
  result=MessagesA.size!=0;
  if(result) {
   arMessage=MessagesA[0];
   MessagesA.Remove(0,1);
  }
  MessagesALock.Unlock();
 }
 return result;
}
