// Functions of bsanimation/BSSubBehaviorGraphSingleton in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "BSFixedString.h"
#include "BSTArray.h"
#include "hkPlanarPrelude.h"
#include "shared/BSTScatterTableDefaultKVStorage.h"
#include "shared/BSTScatterTableEntry.h"
#include "shared/BSTScatterTableHeapAllocator.h"
#include "types/hkbAnimationBindingWithTriggers.h"
#include "types/LoadedBehavior.h"

// @f4 0x141713d30
class hkbStateMachine;
class hkbBehaviorGraph;
class BShkbGlobalTransitionData : public hkReferencedObject {};
struct BSTSmartPointerHavokRefCount {
    template<class T> static void Release(T* pointer) { pointer->removeReference(); }
};
template<class T,class RefPolicy> class BSTSmartPointer {
public:
    ~BSTSmartPointer() { if(pointer) RefPolicy::Release(pointer); }
    T* pointer;
};
typedef BSTSmartPointer<hkbAnimationBindingWithTriggers,BSTSmartPointerHavokRefCount> AnimationPointer;
void BSTScatterTableKernel_NoOpFunctor_hkbAnimationBindingWithTriggers(const BSFixedString&,const AnimationPointer&);
template<class Key> struct BSTScatterTableDefaultHashPolicy {};
template<class Key,class Value,class Storage,class Hash,class Allocator,unsigned int Alignment> struct BSTScatterTableTraits {};
template<class Key,class Value> struct ScatterTraitsFor {
    typedef BSTScatterTableDefaultKVStorage Storage;
    typedef BSTScatterTableTraits<Key,Value,Storage,BSTScatterTableDefaultHashPolicy<Key>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key,Value,Storage> >,8> Type;
};
template<class Traits> class BSTScatterTableBase {
protected:
    ~BSTScatterTableBase();
    unsigned char tableState[40];
private:
    template<class F> void KillTable(F& callback,bool freeMemory);
};
typedef ScatterTraitsFor<BSFixedString,AnimationPointer>::Type AnimationTraits;
template<> inline BSTScatterTableBase<AnimationTraits>::~BSTScatterTableBase() { KillTable(BSTScatterTableKernel_NoOpFunctor_hkbAnimationBindingWithTriggers,true); }
template<class Key,class Value> struct ScatterStorage : BSTScatterTableBase<typename ScatterTraitsFor<Key,Value>::Type> {};
template<class Key,class Value> struct BehaviorMap {
    unsigned char traits[8];
    ScatterStorage<Key,Value> table;
};
template<unsigned int Bytes> class BSTSmallArrayHeapAllocator {
public:
    unsigned int capacity;
    union { void* heap; unsigned char local[Bytes]; } storage;
};
void BSTArrayBase_dtor(BSTArrayBase*);
template<class T,class Allocator> class BSTArray : public Allocator {
public:
    void Clear(bool freeMemory);
    ~BSTArray() { Clear(true); BSTArrayBase_dtor(&base); }
    BSTArrayBase base;
};
struct SharedBehaviorGraphData {
    ~SharedBehaviorGraphData();
    BehaviorMap<BSFixedString,AnimationPointer> AnimationBindingMap;
    BehaviorMap<BSFixedString,int> mNameToEventID,mNameToVariableID,mNameToCharacterPropertyID;
    hkbBehaviorGraph* pRootSubGraph;
    BSTArray<LoadedBehavior,BSTSmallArrayHeapAllocator<8> > LoadedSubBehaviorA;
    BehaviorMap<unsigned short,hkbStateMachine*> StateMachineTemplateMap;
    BSTSmartPointer<BShkbGlobalTransitionData,BSTSmartPointerHavokRefCount> spGlobalTransitionData;
};
// src: PC_PDB_2019 0x141713d30
SharedBehaviorGraphData::~SharedBehaviorGraphData() {}
