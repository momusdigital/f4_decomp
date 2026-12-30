#include "f4_common.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include <intrin.h>
#include "BSIntrusiveRefCounted.h"
#include "shared/BSTMessageQueue.h"

struct BSTSmartPointerIntrusiveRefCount;   // src: PC_PDB_2019 class layout BSTSmartPointer
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {   // src: PC_PDB_2019 class layout BSTSmartPointer (one pointer)
public:
    T* operator->() const { return pPtr; }   // src: reasoned
    T* pPtr;
};


// src: PC_PDB_2019 BSTScrapSet<unsigned int> (the B-tree map policy it is built on)
struct BSTObjectArenaScrapAlloc;
template <class T> class BSTScrapSet;
template <class Key, class Value, class Entry, class Alloc, unsigned int N, unsigned int M>
class BSTBTreePolicy {
public:
    bool SetAtImpl(const Key& akKey, const Value& akValue);   // shared symbol map
};
template <class T>
class BSTScrapSet {
public:
    struct Entry;
    typedef BSTBTreePolicy<T, T, Entry, BSTObjectArenaScrapAlloc, 128, 0> Map_t;   // src: reasoned (the map's policy type)
    bool Insert(T aValue) { return reinterpret_cast<Map_t*>(this)->SetAtImpl(aValue, aValue); }   // src: reasoned (a set stores the key as its own value); Q14: the set's map sits at offset 0 and is reached through its policy type
};

namespace BSScript {
    class ErrorLogger;
    class IMemoryPagePolicy;
    class IProfilePolicy;
    class StackFrame;

    // src: PC_PDB_2019 BSScript::TypeInfo
    class TypeInfo {
    public:
        unsigned __int64 uData;
    };
    // src: PC_PDB_2019 BSScript::Variable
    class Variable {
    public:
        TypeInfo VarType;
        unsigned __int64 uiValue;
    };

    namespace Internal { class IFuncCallQuery; }

    // src: PC_PDB_2019 BSScript::Stack (members up to uiStackID)
    class Stack : public BSIntrusiveRefCounted {
    public:
        struct MemoryPageData;
        enum State {};
        enum FreezeState {};
        void DumpDebugInfo(const BSTSmartPointer<Internal::IFuncCallQuery>& akFuncQuery, ErrorLogger& akErrorLogger) const;   // shared symbol map

        IMemoryPagePolicy& rkPolicy;
        IProfilePolicy* pProfilePolicy;
        BSTArray<MemoryPageData, BSTSmallArrayHeapAllocator<48> > kPages;
        unsigned int uiFrames;
        StackFrame* pTop;
        State eState;
        FreezeState eFreezeState;
        Variable kReturnValue;
        unsigned int uiStackID;
    };

    namespace Internal {
        // src: PC_PDB_2019 BSScript::Internal::FunctionMessage
        struct FunctionMessage {
            enum Type { kNone = 0, kCall = 1 };   // src: reasoned (1 = a call still waiting to run)
            Type eType;
            BSTSmartPointer<Stack> pStack;
            BSTSmartPointer<IFuncCallQuery> pFuncQuery;
        };
    }
}

namespace BSContainer {
    enum ForEachResult { kStop = 0, kContinue = 1 };   // src: PC_PDB_2019 BSContainer::ForEachResult (enumerator names src: reasoned)
}


// src: PC_PDB_2019 BSTCommonMessageQueue<T>
template <class T>
class BSTCommonMessageQueue : public BSTMessageQueue<T> {
public:
    bool TryLock() const   // src: reasoned (take the lock word 0 -> 1)
    {
        return _InterlockedCompareExchange(reinterpret_cast<long*>(const_cast<unsigned int*>(&uiLock)), 1, 0) == 0;
    }

    void Unlock() const   // src: reasoned (give the lock word back 1 -> 0)
    {
        _mm_mfence();
        _InterlockedCompareExchange(reinterpret_cast<long*>(const_cast<unsigned int*>(&uiLock)), 0, 1);
    }

    unsigned int uiLock;
};

template <class T> class BSTFreeList;
// src: PC_PDB_2019 BSTFreeListElem<T>
template <class T>
struct BSTFreeListElem {
    unsigned char RawElem[sizeof(T)];
    BSTFreeListElem* pNext;
};

// src: PC_PDB_2019 BSTCommonLLMessageQueue<T>
template <class T>
class BSTCommonLLMessageQueue : public BSTCommonMessageQueue<T> {
public:
    template <class F>
    void ForEach(F& akFunctor) const;

    BSTFreeList<T>* pFreeList;
    BSTFreeListElem<T>* pHead;
    BSTFreeListElem<T>** ppTail;
};

namespace BSScript {
    namespace Internal {
        namespace {
            // src: PC_PDB_2019 BSScript::Internal::`anonymous-namespace'::DumpEmptyWaitingCallsFunctor
            class DumpEmptyWaitingCallsFunctor {
            public:
                // src: PC_PDB_2019 0x14275e2d0 (inline here)
                BSContainer::ForEachResult operator()(const FunctionMessage& akMessage)
                {
                    if (akMessage.eType == FunctionMessage::kCall && akMessage.pStack->uiFrames == 0) {
                        rkStacksAlreadyDumped.Insert(akMessage.pStack->uiStackID);
                        akMessage.pStack->DumpDebugInfo(akMessage.pFuncQuery, rkErrorLogger);
                    }
                    return BSContainer::kContinue;
                }

                BSTScrapSet<unsigned int>& rkStacksAlreadyDumped;
                ErrorLogger& rkErrorLogger;
            };
        }
    }
}

// src: PC_PDB_2019 0x142750970
template <class T>
template <class F>
void BSTCommonLLMessageQueue<T>::ForEach(F& akFunctor) const
{
    bool bLocked = false;
    while (!bLocked) {
        bLocked = this->TryLock();
        if (bLocked) {
            _mm_mfence();
            for (BSTFreeListElem<T>* pElem = pHead; pElem; pElem = pElem->pNext) {
                if (akFunctor(*reinterpret_cast<const T*>(pElem->RawElem)) == BSContainer::kStop) {
                    break;
                }
            }
            this->Unlock();        }
    }

}

// the instance at this address
template void BSTCommonLLMessageQueue<BSScript::Internal::FunctionMessage>::ForEach<BSScript::Internal::DumpEmptyWaitingCallsFunctor>(BSScript::Internal::DumpEmptyWaitingCallsFunctor&) const;
