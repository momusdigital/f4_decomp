#include "f4_common.h"
#include <intrin.h>
template<int N>class ActorMovementMessageMap {public:struct RawMessageHandlerWrapperType {char Buffer[24];};};
template<class T>struct BSTFreeListElem {unsigned char RawElem[sizeof(T)];BSTFreeListElem* pNext;BSTFreeListElem():pNext(0){}};
template<class T>class BSTFreeList {public:
 virtual ~BSTFreeList();unsigned uiLock;BSTFreeListElem<T>* pFree;
 BSTFreeList():uiLock(0),pFree(0){}
 void Lock(){while(_InterlockedCompareExchange(reinterpret_cast<long*>(&uiLock),1,0)!=0){} _mm_mfence();}
 void Unlock(){_mm_mfence();_InterlockedCompareExchange(reinterpret_cast<long*>(&uiLock),0,1);}
};
template<class T,int N>class BSTStaticFreeList:public BSTFreeList<T>{public:BSTFreeListElem<T> Elems[N];BSTStaticFreeList();virtual ~BSTStaticFreeList();};
// src: PC_PDB_2019 0x140de1700
template<> BSTStaticFreeList<ActorMovementMessageMap<16>::RawMessageHandlerWrapperType,16>::BSTStaticFreeList(){
 pFree=Elems;
 Lock();
 BSTFreeListElem<ActorMovementMessageMap<16>::RawMessageHandlerWrapperType>* entry=Elems;
 for(int i=1;i<16;++i){entry->pNext=entry+1;++entry;}
 entry->pNext=0;
 Unlock();
}

