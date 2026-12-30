// Functions of bshavok/bhkWorld in the original source (src: PDB 1.10.155).
#define BSTARRAY_SPECIAL_MEMBERS
#define HKVOLATILE_SPECIAL_MEMBERS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "BSTArray.h"
#include "BSTAlignedHeapArrayAllocatorBase.h"
#include <new>
#include "hknpCollisionTypes.h"
#include "types/hkCommand.h"
#include "types/hknpApiCommand.h"
#include "types/hknpSetBodyMassCommand.h"
#include "shared/BSTScatterTableHeapAllocator.h"

// @f4 0x141d741b0  bshavok/bhkWorld.cpp:3030
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("HKVOLATILE_SPECIAL_MEMBERS")
// src: PC_PDB_2019 0x141d741b0
#define HKVOLATILE_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS

extern __declspec(thread) unsigned int etMemContextS;
extern __declspec(thread) unsigned int DeferredPhysicsWorld_ThreadIdx;
struct AllocationContextScope {
    unsigned saved;
    explicit AllocationContextScope(unsigned id) : saved(etMemContextS) { etMemContextS=id; }
    ~AllocationContextScope() { etMemContextS=saved; }
};
class hknpWorld : public hkReferencedObject { hkUint8 other[1728]; };
class hknpBSWorld : public hknpWorld { hkUint8 worldFields[96]; };
struct hknpSetBodyTransformCommand : hknpApiCommand {
    int m_activationBehavior;
    hkTransformf m_transform;
};
struct hknpSetBodyPositionCommand : hknpApiCommand {
    int m_activationBehavior;
    hkVector4f m_position;
};
struct hknpSetBodyVelocityCommand : hknpApiCommand {
    hkVector4f m_linVelocity,m_angVelocity;
};
class hknpScaledConvexShapeBase : public hknpShape { hkUint8 scaleFields[48]; };
class hknpScaledConvexShape : public hknpScaledConvexShapeBase { hkUint8 m_mutationSignals[16]; };
namespace DeferredPhysicsWorld {
    struct hknpBSScaleConvexShapeCommand : hknpApiCommand {
        hkVector4f m_scale;
        hkRefPtr<hknpScaledConvexShape> spScaledConvexShape;
        int m_scaleMode;
    };
    template<class T> struct __declspec(align(16)) Command {
        T NPCommand;
        hknpBSWorld* pPhysicsWorld;
        Command(const T& src,hknpBSWorld* world) : NPCommand(src), pPhysicsWorld(world) {}
    };
}
template<int N> struct BSTAlignedHeapArrayAllocator {
    class Allocator;
    struct AllocatorFunctor : BSTArrayBase::IAllocatorFunctor {
        explicit AllocatorFunctor(BSTAlignedHeapArrayAllocatorBase* a) : pAllocator(a) {}
        virtual bool Allocate(unsigned,unsigned) const;
        virtual bool Reallocate(unsigned,unsigned,unsigned,unsigned,unsigned) const;
        virtual void Deallocate() const;
        BSTAlignedHeapArrayAllocatorBase* pAllocator;
    };
};
typedef BSTAlignedHeapArrayAllocator<16>::Allocator CommandAllocator;
template<class T,class Alloc> class BSTArray : public BSTAlignedHeapArrayAllocatorBase, public BSTArrayBase {
public:
    __forceinline unsigned Add(T&& item) {
        BSTAlignedHeapArrayAllocator<16>::AllocatorFunctor f(this);
        unsigned i=AddUninitialized(f,this->iAllocSize,sizeof(T));
        T* slot=static_cast<T*>(this->pBuffer)+i;
        if (slot) new (slot) T(static_cast<T&&>(item));
        return i;
    }
};
typedef DeferredPhysicsWorld::Command<hknpSetBodyTransformCommand> TransformCmd;
template<> unsigned BSTArray<TransformCmd,CommandAllocator>::Add(TransformCmd&&);
namespace BSCRC32 { void GenerateCRC(unsigned&,unsigned __int64,unsigned); }
template<class K,class V> struct BSTSetKeyValuePolicy { K key; };
template<class T> struct BSTScatterTableDefaultHashPolicy {};
template<class K,class V,template<class,class> class Policy> struct BSTScatterTableEntry : Policy<K,V> {
    BSTScatterTableEntry* pNext;
};
template<class K,class V,template<class,class> class Policy,class Hash,class Alloc,unsigned N>
struct BSTScatterTableTraits {
    typedef BSTScatterTableEntry<K,V,Policy> Entry;
    typedef K Key;
};
typedef BSTScatterTableEntry<hknpBSWorld*,hknpBSWorld*,BSTSetKeyValuePolicy> WorldEntry;
typedef BSTScatterTableTraits<hknpBSWorld*,hknpBSWorld*,BSTSetKeyValuePolicy,
    BSTScatterTableDefaultHashPolicy<hknpBSWorld*>,BSTScatterTableHeapAllocator<WorldEntry>,8> WorldTraits;
template<class Traits> class BSTScatterTableKernel {
public:
    typedef typename Traits::Entry Entry;
    typedef typename Traits::Key Key;
    unsigned pad,uiSize,uiFree,uiLastFree;
    Entry* pTerminator;
    struct NoOpPreviousValueFunctor {
        void operator()(const Key&) {}
    };
    template<class Prev> inline int SetAtIfNotPresent(Entry* apTable, unsigned auiHashValue, const Key& aKey, const Key& aValue, Prev& arPreviousValueHandler) {
        if (!apTable) return 0;
        Entry* sentinel = reinterpret_cast<Entry*>(&pTerminator);
        Entry* slot = &apTable[auiHashValue & (uiSize - 1)];
        if (slot->pNext == 0) {
            slot->key = aKey;
            slot->pNext = sentinel;
            --uiFree;
            return 1;
        }
        Entry* prev = 0;
        Entry* cur = slot;
        while (cur && cur != sentinel) {
            if (cur->key == aKey) {
                arPreviousValueHandler(cur->key);
                return 2;
            }
            prev = cur;
            cur = cur->pNext;
        }
        while (uiLastFree > 0) {
            --uiLastFree;
            if (apTable[uiLastFree].pNext == 0) {
                Entry* freeEntry = &apTable[uiLastFree];
                freeEntry->key = aValue;
                freeEntry->pNext = prev ? prev->pNext : sentinel;
                if (prev) prev->pNext = freeEntry;
                else slot->pNext = freeEntry;
                --uiFree;
                return 1;
            }
        }
        if (!uiFree) return 0;
        for (unsigned idx = uiSize; idx > 0; --idx) {
            if (apTable[idx - 1].pNext == 0) {
                Entry* freeEntry = &apTable[idx - 1];
                freeEntry->key = aValue;
                freeEntry->pNext = prev ? prev->pNext : sentinel;
                if (prev) prev->pNext = freeEntry;
                else slot->pNext = freeEntry;
                --uiFree;
                return 1;
            }
        }
        return 0;
    }
};
template<class Traits> class BSTScatterTableBase : public BSTScatterTableKernel<Traits> {
    void Rehash();
    hkUint8 allocator[8];
    typename Traits::Entry* pTable;
public:
    __forceinline bool Insert(const typename Traits::Key& key) {
        unsigned hash;
        BSCRC32::GenerateCRC(hash,reinterpret_cast<unsigned __int64>(key),0);
        return InsertHashed(hash,key);
    }
    __forceinline bool InsertHashed(unsigned hash,const typename Traits::Key& key) {
        typename BSTScatterTableKernel<Traits>::NoOpPreviousValueFunctor op;
        int result;
        while (!(result=this->SetAtIfNotPresent(pTable,hash,key,key,op))) Rehash();
        return result==1;
    }
};
template<class K,template<class> class Hash> class BSTSet {
    hkUint8 traits[8];
    BSTScatterTableBase<WorldTraits> table;
public:
    __forceinline bool Insert(const K& key) { return table.Insert(key); }
};
namespace DeferredPhysicsWorld {
    struct ThreadLocalCommands {
        BSTArray<TransformCmd,CommandAllocator> SetBodyTransformCmdA;
        BSTArray<Command<hknpSetBodyVelocityCommand>,CommandAllocator> SetBodyVelocityCmdA;
        BSTArray<Command<hknpSetBodyMassCommand>,CommandAllocator> SetBodyMassCmdA;
        BSTArray<Command<hknpSetBodyPositionCommand>,CommandAllocator> SetBodyPosCmdA;
        BSTArray<Command<hknpBSScaleConvexShapeCommand>,CommandAllocator> ScaleCvxShapeCmdA;
        BSTSet<hknpBSWorld*,BSTScatterTableDefaultHashPolicy> CommandPhysicsWorldSet;
    };
    static_assert(sizeof(ThreadLocalCommands)==168 && sizeof(hknpBSWorld)==1840,"deferred queue");
    static_assert(sizeof(hkCommand)==6 && sizeof(hknpApiCommand)==12 && sizeof(TransformCmd)==96,"command");
    static_assert(sizeof(Command<hknpSetBodyVelocityCommand>)==64 && sizeof(Command<hknpSetBodyPositionCommand>)==48,"vector commands");
    static_assert(sizeof(Command<hknpSetBodyMassCommand>)==32 && sizeof(Command<hknpBSScaleConvexShapeCommand>)==64,"shape commands");
}
extern DeferredPhysicsWorld::ThreadLocalCommands* DeferredPhysicsWorld_CommandA;
namespace DeferredPhysicsWorld {
static __forceinline void Enqueue(const hknpApiCommand& arNPCommand,hknpBSWorld* apPhysicsWorld) {
    switch (arNPCommand.m_secondaryType) {
    case 6:
        DeferredPhysicsWorld_CommandA[DeferredPhysicsWorld_ThreadIdx].SetBodyTransformCmdA.Add(
            Command<hknpSetBodyTransformCommand>(static_cast<const hknpSetBodyTransformCommand&>(arNPCommand),apPhysicsWorld));
        return;
    case 7:
        DeferredPhysicsWorld_CommandA[DeferredPhysicsWorld_ThreadIdx].SetBodyPosCmdA.Add(
            Command<hknpSetBodyPositionCommand>(static_cast<const hknpSetBodyPositionCommand&>(arNPCommand),apPhysicsWorld));
        return;
    case 9:
        DeferredPhysicsWorld_CommandA[DeferredPhysicsWorld_ThreadIdx].SetBodyVelocityCmdA.Add(
            Command<hknpSetBodyVelocityCommand>(static_cast<const hknpSetBodyVelocityCommand&>(arNPCommand),apPhysicsWorld));
        return;
    case 18:
        DeferredPhysicsWorld_CommandA[DeferredPhysicsWorld_ThreadIdx].SetBodyMassCmdA.Add(
            Command<hknpSetBodyMassCommand>(static_cast<const hknpSetBodyMassCommand&>(arNPCommand),apPhysicsWorld));
        return;
    case 44:
        DeferredPhysicsWorld_CommandA[DeferredPhysicsWorld_ThreadIdx].ScaleCvxShapeCmdA.Add(
            Command<hknpBSScaleConvexShapeCommand>(static_cast<const hknpBSScaleConvexShapeCommand&>(arNPCommand),apPhysicsWorld));
        return;
    }
}
void AddCommand(const hknpApiCommand& arNPCommand,hknpBSWorld* apPhysicsWorld)
{
    AllocationContextScope scope(0x32);
    Enqueue(arNPCommand,apPhysicsWorld);
    if (DeferredPhysicsWorld_CommandA[DeferredPhysicsWorld_ThreadIdx].CommandPhysicsWorldSet.Insert(apPhysicsWorld))
        apPhysicsWorld->addReference();
}
}
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("HKVOLATILE_SPECIAL_MEMBERS")
