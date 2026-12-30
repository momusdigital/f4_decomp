#include "BSTArray.h"
#include "types/ActiveEffect.h"
namespace BSContainer {enum ForEachResult {Stop,Continue};}
class MagicItem;
struct BSTSmartPointerIntrusiveRefCount;
template<class T,class P=BSTSmartPointerIntrusiveRefCount>class BSTSmartPointer {T* pPtr;public:T* get()const{return pPtr;}};
template<class T>class BSTArrayConstIterator {
 const T* item;
public:BSTArrayConstIterator():item(0){}explicit BSTArrayConstIterator(const T* p):item(p){}
 const T& operator*()const{return *item;}bool operator!=(const T* end)const{return item!=end;}
 BSTArrayConstIterator& operator++(){++item;return *this;}
};
template<class T,class A=BSTArrayHeapAllocator>class BSTArray:public A,public BSTArrayBase {
public:BSTArrayConstIterator<T> begin()const{if(size==0)return BSTArrayConstIterator<T>();return BSTArrayConstIterator<T>(static_cast<const T*>(this->data));}
 const T* end()const{if(size==0)return 0;return static_cast<const T*>(this->data)+size;}
  template<class F>BSContainer::ForEachResult ForEach(const F& functor) {
  BSTArrayConstIterator<T> current=begin();const T* finish=end();
  BSContainer::ForEachResult result=BSContainer::Continue;
  for(;current!=finish;++current){result=functor(*current);if(result!=BSContainer::Continue)break;}
  return result;
 }
};
// Reasoned name and captures for MagicTarget.cpp's lambda_88b924a527baae1bef60a24c38e8a3c8.
struct StopAtMatchingSpell {
 MagicItem* const& spell;BSContainer::ForEachResult& result;
 BSContainer::ForEachResult operator()(const BSTSmartPointer<ActiveEffect>& entry)const {
  ActiveEffect* effect=entry.get();
  if(effect&&effect->pSpell==spell)result=BSContainer::Stop;
  return result;
 }
};
class ActiveEffectList {
public:BSTArray<BSTSmartPointer<ActiveEffect>,BSTArrayHeapAllocator> DataA;unsigned char ucIterating;
 template<class F>void ForEach(const F& arFunctor);
};
// src: PC_PDB_2019 0x140c70640
template<>void ActiveEffectList::ForEach<StopAtMatchingSpell>(const StopAtMatchingSpell& arFunctor) {
 ++ucIterating;
 DataA.ForEach(arFunctor);
 --ucIterating;
}
