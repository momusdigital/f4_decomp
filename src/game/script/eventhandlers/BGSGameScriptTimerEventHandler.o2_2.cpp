// Functions of game/script/eventhandlers/BGSGameScriptTimerEventHandler in the original source (src: PDB 1.10.155).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <stdlib.h>
#include <new>
#include "MemoryManager.h"
#include "BSIntrusiveRefCounted.h"
#include "types/Calendar.h"

// @f4 0x14146d670  game/script/eventhandlers/BGSGameScriptTimerEventHandler.cpp:522
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_GameScript_TimerEventHandler_WaitLatent {
// TimerEventHandler::WaitLatent: AutoMemContext(0x12) over the TLS memory context, a BSAutoLock over WaitTimerLock and
// a BSTPriorityQueue push, with the hand-written noneVar static (BSScript_Variable_QNoneValue_noneVar / guard BSScript_Variable_QNoneValue_local_static_guard / atexit stub
// atexit_BSScript_Variable_QNoneValue_noneVar) on the "no wait" path.
#define BSTARRAY_SPECIAL_MEMBERS

extern __declspec(thread) int etMemContextS;   // the thread's memory context

// inline TLS memory-context guard (same form as verified 0x14005c1d0)
struct AutoMemContext
{
    AutoMemContext(int aiContext) : iOld(etMemContextS) { etMemContextS = aiContext; }
    ~AutoMemContext() { etMemContextS = iOld; }
    int iOld;
};


struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer(T* apObject) : pPtr(apObject)
    {
        if (pPtr)
            _InterlockedIncrement(reinterpret_cast<long*>(const_cast<unsigned int*>(&pPtr->uiRefCount)));
    }
    BSTSmartPointer(const BSTSmartPointer& arOther) : pPtr(arOther.pPtr)
    {
        if (pPtr)
            _InterlockedIncrement(reinterpret_cast<long*>(const_cast<unsigned int*>(&pPtr->uiRefCount)));
    }
    ~BSTSmartPointer()
    {
        T* pObject = pPtr;
        if (pObject && _InterlockedDecrement(reinterpret_cast<long*>(const_cast<unsigned int*>(&pObject->uiRefCount))) == 0)
            delete pObject;
    }
    T* pPtr;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    uint32_t Add(const T& arItem)
    {
        uint32_t uiIndex = AddUninitialized(BSTArrayAllocatorFunctor<Allocator>(this), this->capacity, sizeof(T));
        if (uiIndex != (uint32_t)-1)
        {
            T* pItem = static_cast<T*>(this->data) + uiIndex;
            if (pItem)
                new (pItem) T(arItem);
        }
        return uiIndex;
    }
};

template <class T>
class GreaterThanOperator
{
};

template <class T, class Compare, class Allocator>
class BSTBinaryHeap : public BSTArray<T, Allocator>
{
public:
    bool Push(const T& arItem)
    {
        uint32_t uiIndex = this->Add(arItem);
        bool bResult = uiIndex != (uint32_t)-1;
        if (bResult)
            MoveUp(uiIndex);
        return bResult;
    }

protected:
    unsigned int MoveUp(unsigned int auiIndex);
};

class BSTDefaultBinaryHeap;

template <class T, class Compare, class Heap = BSTDefaultBinaryHeap>
class BSTPriorityQueue : public BSTBinaryHeap<T, Compare, BSTArrayHeapAllocator>
{
};

namespace BSScript
{
    namespace ErrorLogger
    {
        enum Severity
        {
            kError = 2
        };
    }

    class TypeInfo
    {
    public:
        enum RawType
        {
            kNone
        };

        TypeInfo(RawType eType) { uiData = 0; eRawType = eType; }

        union
        {
            RawType eRawType;
            uint64_t uiData;
        };
    };

    class Variable
    {
    public:
        Variable() : kType(TypeInfo::kNone) { kValue.i = 0; }
        ~Variable() { Cleanup(); }

        TypeInfo kType;
        union
        {
            int64_t i;
        } kValue;

    private:
        void Cleanup();
    };

    class IVirtualMachine : public BSIntrusiveRefCounted
    {
    public:
        virtual ~IVirtualMachine();
        virtual void Unknown01(); virtual void Unknown02(); virtual void Unknown03(); virtual void Unknown04();
        virtual void Unknown05(); virtual void Unknown06(); virtual void Unknown07(); virtual void Unknown08();
        virtual void Unknown09(); virtual void Unknown10(); virtual void Unknown11(); virtual void Unknown12();
        virtual void Unknown13(); virtual void Unknown14(); virtual void Unknown15(); virtual void Unknown16();
        virtual void Unknown17(); virtual void Unknown18(); virtual void Unknown19(); virtual void Unknown20();
        virtual void Unknown21(); virtual void Unknown22(); virtual void Unknown23(); virtual void Unknown24();
        virtual void Unknown25(); virtual void Unknown26(); virtual void Unknown27(); virtual void Unknown28();
        virtual void Unknown29(); virtual void Unknown30(); virtual void Unknown31(); virtual void Unknown32();
        virtual void Unknown33(); virtual void Unknown34(); virtual void Unknown35(); virtual void Unknown36();
        virtual void Unknown37(); virtual void Unknown38(); virtual void Unknown39(); virtual void Unknown40();
        virtual void Unknown41(); virtual void Unknown42(); virtual void Unknown43(); virtual void Unknown44();
        virtual void Unknown45(); virtual void Unknown46(); virtual void Unknown47(); virtual void Unknown48();
        // src: modding community (slot 0x31)
        virtual void ReturnFromLatent(uint32_t uiStackID, const Variable& kValue);
    };
}

class GameVM
{
public:
    unsigned int GetCurrentVMTime() const;
};


extern BSScript::Variable BSScript_Variable_QNoneValue_noneVar;
extern uint32_t BSScript_Variable_QNoneValue_local_static_guard;
extern "C" void atexit_BSScript_Variable_QNoneValue_noneVar();

namespace GameScript
{
    namespace Internal
    {
        class ScriptTimer;
    }

    // src: PC_PDB_2019 (class GameScript::TimerEventHandler, 0xa8 bytes)
    class TimerEventHandler
    {
    public:
        struct WaitingTimer
        {
            WaitingTimer(unsigned int auiTargetTime, unsigned int auiStackID, BSScript::IVirtualMachine* apVM)
                : uiTargetTime(auiTargetTime), uiStackID(auiStackID), spVM(apVM)
            {
            }

            unsigned int uiTargetTime;                              // 00 (field names are guesses)
            unsigned int uiStackID;                                 // 04
            BSTSmartPointer<BSScript::IVirtualMachine> spVM;        // 08
        };

        virtual ~TimerEventHandler();

        void WaitLatent(float afTimeInSeconds, unsigned int auiStackID, BSScript::IVirtualMachine* apVM) throw();

        char cSingletonBase;                                                         // 08 BSTSingletonSDM
        GameVM& rGameVM;                                                             // 10
        BSTSmartPointer<BSScript::IVirtualMachine> pVM;                              // 18
        BSSpinLock WaitTimerLock;                                                    // 20
        BSTPriorityQueue<WaitingTimer, GreaterThanOperator<WaitingTimer> > WaitingTimers;            // 28
        BSTPriorityQueue<WaitingTimer, GreaterThanOperator<WaitingTimer> > MenuModeWaitingTimers;    // 40
        BSTPriorityQueue<WaitingTimer, GreaterThanOperator<WaitingTimer> > GameTimeWaitingTimers;    // 58
    };

    // src: PC_PDB_2019 0x14146d670
    void TimerEventHandler::WaitLatent(float afTimeInSeconds, unsigned int auiStackID, BSScript::IVirtualMachine* apVM) throw()
    {
        AutoMemContext kContext(0x12);
        if (afTimeInSeconds > 0.0f)
        {
            unsigned int uiWaitTime = (unsigned int)(afTimeInSeconds * 1000.0f);
            unsigned int uiTargetTime = rGameVM.GetCurrentVMTime() + (uiWaitTime < 86400000 ? uiWaitTime : 86400000);
            BSAutoLock<BSSpinLock> kLock(WaitTimerLock);
            WaitingTimers.Push(WaitingTimer(uiTargetTime, auiStackID, apVM));
        }
        else
        {
            if (!(BSScript_Variable_QNoneValue_local_static_guard & 1))
            {
                BSScript_Variable_QNoneValue_local_static_guard |= 1;
                ::new (&BSScript_Variable_QNoneValue_noneVar) BSScript::Variable;
                atexit(atexit_BSScript_Variable_QNoneValue_noneVar);
            }
            apVM->ReturnFromLatent(auiStackID, BSScript_Variable_QNoneValue_noneVar);
        }
    }
}
}   // namespace ns_GameScript_TimerEventHandler_WaitLatent
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x14146d820  game/script/eventhandlers/BGSGameScriptTimerEventHandler.cpp:542
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_GameScript_TimerEventHandler_WaitMenuModeLatent {
// TimerEventHandler::WaitMenuModeLatent: AutoMemContext(0x12) over the TLS memory context, a BSAutoLock over WaitTimerLock and
// a BSTPriorityQueue push, with the hand-written noneVar static (BSScript_Variable_QNoneValue_noneVar / guard BSScript_Variable_QNoneValue_local_static_guard / atexit stub
// atexit_BSScript_Variable_QNoneValue_noneVar) on the "no wait" path.
#define BSTARRAY_SPECIAL_MEMBERS

extern __declspec(thread) int etMemContextS;   // the thread's memory context

// inline TLS memory-context guard (same form as verified 0x14005c1d0)
struct AutoMemContext
{
    AutoMemContext(int aiContext) : iOld(etMemContextS) { etMemContextS = aiContext; }
    ~AutoMemContext() { etMemContextS = iOld; }
    int iOld;
};


struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer(T* apObject) : pPtr(apObject)
    {
        if (pPtr)
            _InterlockedIncrement(reinterpret_cast<long*>(const_cast<unsigned int*>(&pPtr->uiRefCount)));
    }
    BSTSmartPointer(const BSTSmartPointer& arOther) : pPtr(arOther.pPtr)
    {
        if (pPtr)
            _InterlockedIncrement(reinterpret_cast<long*>(const_cast<unsigned int*>(&pPtr->uiRefCount)));
    }
    ~BSTSmartPointer()
    {
        T* pObject = pPtr;
        if (pObject && _InterlockedDecrement(reinterpret_cast<long*>(const_cast<unsigned int*>(&pObject->uiRefCount))) == 0)
            delete pObject;
    }
    T* pPtr;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    uint32_t Add(const T& arItem)
    {
        uint32_t uiIndex = AddUninitialized(BSTArrayAllocatorFunctor<Allocator>(this), this->capacity, sizeof(T));
        if (uiIndex != (uint32_t)-1)
        {
            T* pItem = static_cast<T*>(this->data) + uiIndex;
            if (pItem)
                new (pItem) T(arItem);
        }
        return uiIndex;
    }
};

template <class T>
class GreaterThanOperator
{
};

template <class T, class Compare, class Allocator>
class BSTBinaryHeap : public BSTArray<T, Allocator>
{
public:
    bool Push(const T& arItem)
    {
        uint32_t uiIndex = this->Add(arItem);
        bool bResult = uiIndex != (uint32_t)-1;
        if (bResult)
            MoveUp(uiIndex);
        return bResult;
    }

protected:
    unsigned int MoveUp(unsigned int auiIndex);
};

class BSTDefaultBinaryHeap;

template <class T, class Compare, class Heap = BSTDefaultBinaryHeap>
class BSTPriorityQueue : public BSTBinaryHeap<T, Compare, BSTArrayHeapAllocator>
{
};

namespace BSScript
{
    namespace ErrorLogger
    {
        enum Severity
        {
            kError = 2
        };
    }

    class TypeInfo
    {
    public:
        enum RawType
        {
            kNone
        };

        TypeInfo(RawType eType) { uiData = 0; eRawType = eType; }

        union
        {
            RawType eRawType;
            uint64_t uiData;
        };
    };

    class Variable
    {
    public:
        Variable() : kType(TypeInfo::kNone) { kValue.i = 0; }
        ~Variable() { Cleanup(); }

        TypeInfo kType;
        union
        {
            int64_t i;
        } kValue;

    private:
        void Cleanup();
    };

    class IVirtualMachine : public BSIntrusiveRefCounted
    {
    public:
        virtual ~IVirtualMachine();
        virtual void Unknown01(); virtual void Unknown02(); virtual void Unknown03(); virtual void Unknown04();
        virtual void Unknown05(); virtual void Unknown06(); virtual void Unknown07(); virtual void Unknown08();
        virtual void Unknown09(); virtual void Unknown10(); virtual void Unknown11(); virtual void Unknown12();
        virtual void Unknown13(); virtual void Unknown14(); virtual void Unknown15(); virtual void Unknown16();
        virtual void Unknown17(); virtual void Unknown18(); virtual void Unknown19(); virtual void Unknown20();
        virtual void Unknown21(); virtual void Unknown22(); virtual void Unknown23(); virtual void Unknown24();
        virtual void Unknown25(); virtual void Unknown26(); virtual void Unknown27(); virtual void Unknown28();
        virtual void Unknown29(); virtual void Unknown30(); virtual void Unknown31(); virtual void Unknown32();
        virtual void Unknown33(); virtual void Unknown34(); virtual void Unknown35(); virtual void Unknown36();
        virtual void Unknown37(); virtual void Unknown38(); virtual void Unknown39(); virtual void Unknown40();
        virtual void Unknown41(); virtual void Unknown42(); virtual void Unknown43(); virtual void Unknown44();
        virtual void Unknown45(); virtual void Unknown46(); virtual void Unknown47(); virtual void Unknown48();
        // src: modding community (slot 0x31)
        virtual void ReturnFromLatent(uint32_t uiStackID, const Variable& kValue);
    };
}

class GameVM
{
public:
    unsigned int GetCurrentVMMenuModeTime() const;
};


extern BSScript::Variable BSScript_Variable_QNoneValue_noneVar;
extern uint32_t BSScript_Variable_QNoneValue_local_static_guard;
extern "C" void atexit_BSScript_Variable_QNoneValue_noneVar();

namespace GameScript
{
    namespace Internal
    {
        class ScriptTimer;
    }

    // src: PC_PDB_2019 (class GameScript::TimerEventHandler, 0xa8 bytes)
    class TimerEventHandler
    {
    public:
        struct WaitingTimer
        {
            WaitingTimer(unsigned int auiTargetTime, unsigned int auiStackID, BSScript::IVirtualMachine* apVM)
                : uiTargetTime(auiTargetTime), uiStackID(auiStackID), spVM(apVM)
            {
            }

            unsigned int uiTargetTime;                              // 00 (field names are guesses)
            unsigned int uiStackID;                                 // 04
            BSTSmartPointer<BSScript::IVirtualMachine> spVM;        // 08
        };

        virtual ~TimerEventHandler();

        void WaitMenuModeLatent(float afTimeInSeconds, unsigned int auiStackID, BSScript::IVirtualMachine* apVM) throw();

        char cSingletonBase;                                                         // 08 BSTSingletonSDM
        GameVM& rGameVM;                                                             // 10
        BSTSmartPointer<BSScript::IVirtualMachine> pVM;                              // 18
        BSSpinLock WaitTimerLock;                                                    // 20
        BSTPriorityQueue<WaitingTimer, GreaterThanOperator<WaitingTimer> > WaitingTimers;            // 28
        BSTPriorityQueue<WaitingTimer, GreaterThanOperator<WaitingTimer> > MenuModeWaitingTimers;    // 40
        BSTPriorityQueue<WaitingTimer, GreaterThanOperator<WaitingTimer> > GameTimeWaitingTimers;    // 58
    };

    // src: PC_PDB_2019 0x14146d820
    void TimerEventHandler::WaitMenuModeLatent(float afTimeInSeconds, unsigned int auiStackID, BSScript::IVirtualMachine* apVM) throw()
    {
        AutoMemContext kContext(0x12);
        if (afTimeInSeconds > 0.0f)
        {
            unsigned int uiWaitTime = (unsigned int)(afTimeInSeconds * 1000.0f);
            unsigned int uiTargetTime = rGameVM.GetCurrentVMMenuModeTime() + (uiWaitTime < 86400000 ? uiWaitTime : 86400000);
            BSAutoLock<BSSpinLock> kLock(WaitTimerLock);
            MenuModeWaitingTimers.Push(WaitingTimer(uiTargetTime, auiStackID, apVM));
        }
        else
        {
            if (!(BSScript_Variable_QNoneValue_local_static_guard & 1))
            {
                BSScript_Variable_QNoneValue_local_static_guard |= 1;
                ::new (&BSScript_Variable_QNoneValue_noneVar) BSScript::Variable;
                atexit(atexit_BSScript_Variable_QNoneValue_noneVar);
            }
            apVM->ReturnFromLatent(auiStackID, BSScript_Variable_QNoneValue_noneVar);
        }
    }
}
}   // namespace ns_GameScript_TimerEventHandler_WaitMenuModeLatent
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x14146d9d0  game/script/eventhandlers/BGSGameScriptTimerEventHandler.cpp:562
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_GameScript_TimerEventHandler_WaitGameTimeLatent {
// TimerEventHandler::WaitGameTimeLatent: AutoMemContext(0x12) over the TLS memory context, a BSAutoLock over WaitTimerLock and
// a BSTPriorityQueue push, with the hand-written noneVar static (BSScript_Variable_QNoneValue_noneVar / guard BSScript_Variable_QNoneValue_local_static_guard / atexit stub
// atexit_BSScript_Variable_QNoneValue_noneVar) on the "no wait" path.
#define BSTARRAY_SPECIAL_MEMBERS

extern __declspec(thread) int etMemContextS;   // the thread's memory context

// inline TLS memory-context guard (same form as verified 0x14005c1d0)
struct AutoMemContext
{
    AutoMemContext(int aiContext) : iOld(etMemContextS) { etMemContextS = aiContext; }
    ~AutoMemContext() { etMemContextS = iOld; }
    int iOld;
};


struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer(T* apObject) : pPtr(apObject)
    {
        if (pPtr)
            _InterlockedIncrement(reinterpret_cast<long*>(const_cast<unsigned int*>(&pPtr->uiRefCount)));
    }
    BSTSmartPointer(const BSTSmartPointer& arOther) : pPtr(arOther.pPtr)
    {
        if (pPtr)
            _InterlockedIncrement(reinterpret_cast<long*>(const_cast<unsigned int*>(&pPtr->uiRefCount)));
    }
    ~BSTSmartPointer()
    {
        T* pObject = pPtr;
        if (pObject && _InterlockedDecrement(reinterpret_cast<long*>(const_cast<unsigned int*>(&pObject->uiRefCount))) == 0)
            delete pObject;
    }
    T* pPtr;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    uint32_t Add(const T& arItem)
    {
        uint32_t uiIndex = AddUninitialized(BSTArrayAllocatorFunctor<Allocator>(this), this->capacity, sizeof(T));
        if (uiIndex != (uint32_t)-1)
        {
            T* pItem = static_cast<T*>(this->data) + uiIndex;
            if (pItem)
                new (pItem) T(arItem);
        }
        return uiIndex;
    }
};

template <class T>
class GreaterThanOperator
{
};

template <class T, class Compare, class Allocator>
class BSTBinaryHeap : public BSTArray<T, Allocator>
{
public:
    bool Push(const T& arItem)
    {
        uint32_t uiIndex = this->Add(arItem);
        bool bResult = uiIndex != (uint32_t)-1;
        if (bResult)
            MoveUp(uiIndex);
        return bResult;
    }

protected:
    unsigned int MoveUp(unsigned int auiIndex);
};

class BSTDefaultBinaryHeap;

template <class T, class Compare, class Heap = BSTDefaultBinaryHeap>
class BSTPriorityQueue : public BSTBinaryHeap<T, Compare, BSTArrayHeapAllocator>
{
};

namespace BSScript
{
    namespace ErrorLogger
    {
        enum Severity
        {
            kError = 2
        };
    }

    class TypeInfo
    {
    public:
        enum RawType
        {
            kNone
        };

        TypeInfo(RawType eType) { uiData = 0; eRawType = eType; }

        union
        {
            RawType eRawType;
            uint64_t uiData;
        };
    };

    class Variable
    {
    public:
        Variable() : kType(TypeInfo::kNone) { kValue.i = 0; }
        ~Variable() { Cleanup(); }

        TypeInfo kType;
        union
        {
            int64_t i;
        } kValue;

    private:
        void Cleanup();
    };

    class IVirtualMachine : public BSIntrusiveRefCounted
    {
    public:
        virtual ~IVirtualMachine();
        virtual void Unknown01(); virtual void Unknown02(); virtual void Unknown03(); virtual void Unknown04();
        virtual void Unknown05(); virtual void Unknown06(); virtual void Unknown07(); virtual void Unknown08();
        virtual void Unknown09(); virtual void Unknown10(); virtual void Unknown11(); virtual void Unknown12();
        virtual void Unknown13(); virtual void Unknown14(); virtual void Unknown15(); virtual void Unknown16();
        virtual void Unknown17(); virtual void Unknown18(); virtual void Unknown19(); virtual void Unknown20();
        virtual void Unknown21(); virtual void Unknown22(); virtual void Unknown23(); virtual void Unknown24();
        virtual void Unknown25(); virtual void Unknown26(); virtual void Unknown27(); virtual void Unknown28();
        virtual void Unknown29(); virtual void Unknown30(); virtual void Unknown31(); virtual void Unknown32();
        virtual void Unknown33(); virtual void Unknown34(); virtual void Unknown35(); virtual void Unknown36();
        virtual void Unknown37(); virtual void Unknown38(); virtual void Unknown39(); virtual void Unknown40();
        virtual void Unknown41(); virtual void Unknown42(); virtual void Unknown43(); virtual void Unknown44();
        virtual void Unknown45(); virtual void Unknown46(); virtual void Unknown47(); virtual void Unknown48();
        // src: modding community (slot 0x31)
        virtual void ReturnFromLatent(uint32_t uiStackID, const Variable& kValue);
    };
}


// Calendar::pinstanceS
extern Calendar* BSTSingletonSDMBase_pinstanceS_Calendar;

class GameVM
{
public:
    unsigned int GetCurrentVMTime() const;
};


extern BSScript::Variable BSScript_Variable_QNoneValue_noneVar;
extern uint32_t BSScript_Variable_QNoneValue_local_static_guard;
extern "C" void atexit_BSScript_Variable_QNoneValue_noneVar();

namespace GameScript
{
    namespace Internal
    {
        class ScriptTimer;
    }

    // src: PC_PDB_2019 (class GameScript::TimerEventHandler, 0xa8 bytes)
    class TimerEventHandler
    {
    public:
        struct WaitingTimer
        {
            WaitingTimer(unsigned int auiTargetTime, unsigned int auiStackID, BSScript::IVirtualMachine* apVM)
                : uiTargetTime(auiTargetTime), uiStackID(auiStackID), spVM(apVM)
            {
            }

            unsigned int uiTargetTime;                              // 00 (field names are guesses)
            unsigned int uiStackID;                                 // 04
            BSTSmartPointer<BSScript::IVirtualMachine> spVM;        // 08
        };

        virtual ~TimerEventHandler();

        void WaitGameTimeLatent(float afTimeInHours, unsigned int auiStackID, BSScript::IVirtualMachine* apVM) throw();

        char cSingletonBase;                                                         // 08 BSTSingletonSDM
        GameVM& rGameVM;                                                             // 10
        BSTSmartPointer<BSScript::IVirtualMachine> pVM;                              // 18
        BSSpinLock WaitTimerLock;                                                    // 20
        BSTPriorityQueue<WaitingTimer, GreaterThanOperator<WaitingTimer> > WaitingTimers;            // 28
        BSTPriorityQueue<WaitingTimer, GreaterThanOperator<WaitingTimer> > MenuModeWaitingTimers;    // 40
        BSTPriorityQueue<WaitingTimer, GreaterThanOperator<WaitingTimer> > GameTimeWaitingTimers;    // 58
    };

    // src: PC_PDB_2019 0x14146d9d0
    void TimerEventHandler::WaitGameTimeLatent(float afTimeInHours, unsigned int auiStackID, BSScript::IVirtualMachine* apVM) throw()
    {
        AutoMemContext kContext(0x12);
        if (afTimeInHours > 0.0f)
        {
            unsigned int uiTargetTime = (unsigned int)((BSTSingletonSDMBase_pinstanceS_Calendar->GetDaysPassedExact() + afTimeInHours * (1.0f / 24.0f)) * 1000.0f);
            BSAutoLock<BSSpinLock> kLock(WaitTimerLock);
            GameTimeWaitingTimers.Push(WaitingTimer(uiTargetTime, auiStackID, apVM));
        }
        else
        {
            if (!(BSScript_Variable_QNoneValue_local_static_guard & 1))
            {
                BSScript_Variable_QNoneValue_local_static_guard |= 1;
                ::new (&BSScript_Variable_QNoneValue_noneVar) BSScript::Variable;
                atexit(atexit_BSScript_Variable_QNoneValue_noneVar);
            }
            apVM->ReturnFromLatent(auiStackID, BSScript_Variable_QNoneValue_noneVar);
        }
    }
}
}   // namespace ns_GameScript_TimerEventHandler_WaitGameTimeLatent
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x14146db90  game/script/eventhandlers/BGSGameScriptTimerEventHandler.cpp:582
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_GameScript_TimerEventHandler_StartTimer {
// TimerEventHandler::StartTimer: restarts the object's timer with this ID in the timer queue, or queues a new one.
#define BSTARRAY_SPECIAL_MEMBERS

extern __declspec(thread) int etMemContextS;   // the thread's memory context

// inline TLS memory-context guard (same form as verified 0x14005c1d0)
struct AutoMemContext
{
    AutoMemContext(int aiContext) : iOld(etMemContextS) { etMemContextS = aiContext; }
    ~AutoMemContext() { etMemContextS = iOld; }
    int iOld;
};

struct BSIntrusiveRefCounted
{
    BSIntrusiveRefCounted() : uiRefCount(0) {}

    void IncRef() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    unsigned int DecRef() { return _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)); }

    unsigned int uiRefCount;
};

struct BSTSmartPointerIntrusiveRefCount
{
    template <class T>
    static void Acquire(T* apObject) { apObject->IncRef(); }
    template <class T>
    static void Release(T* apObject)
    {
        if (apObject->DecRef() == 0)
            delete apObject;
    }
};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(T* apObject) : pPtr(apObject)
    {
        if (pPtr)
            RefManager::Acquire(pPtr);
    }
    BSTSmartPointer(const BSTSmartPointer& arOther) : pPtr(arOther.pPtr)
    {
        if (arOther.pPtr)
            RefManager::Acquire(arOther.pPtr);
    }
    ~BSTSmartPointer()
    {
        T* pObject = pPtr;
        if (pObject)
            RefManager::Release(pObject);
    }

    BSTSmartPointer& operator=(const BSTSmartPointer& arRhs)
    {
        if (pPtr != arRhs.pPtr)
        {
            T* pOld = pPtr;
            T* pNew = arRhs.pPtr;
            if (pNew)
                RefManager::Acquire(pNew);
            pPtr = pNew;
            if (pOld)
                RefManager::Release(pOld);
        }
        return *this;
    }

    BSTSmartPointer& operator=(T* apObject)
    {
        if (pPtr != apObject)
        {
            T* pOld = pPtr;
            if (apObject)
                RefManager::Acquire(apObject);
            pPtr = apObject;
            if (pOld)
                RefManager::Release(pOld);
        }
        return *this;
    }

    bool operator==(const BSTSmartPointer& arRhs) const { return pPtr == arRhs.pPtr; }
    T* operator->() const { return pPtr; }
    operator bool() const { return pPtr != 0; }

    T* pPtr;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    uint32_t QSize() const { return size; }
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(this->data)[auiIndex]; }

    uint32_t Add(const T& arItem)
    {
        uint32_t uiIndex = AddUninitialized(BSTArrayAllocatorFunctor<Allocator>(this), this->capacity, sizeof(T));
        if (uiIndex != (uint32_t)-1)
        {
            T* pItem = static_cast<T*>(this->data) + uiIndex;
            if (pItem)
                new (pItem) T(arItem);
        }
        return uiIndex;
    }

    template <class Predicate>
    uint32_t FindIf(Predicate aPredicate) const
    {
        bool bFound = false;
        uint32_t uiIndex = (uint32_t)-1;
        for (uint32_t i = 0; i < size && uiIndex == (uint32_t)-1; ++i)
        {
            bool bMatch = aPredicate(static_cast<const T*>(this->data)[i]);
            bFound = bFound || bMatch;
            if (bFound && bMatch)
                uiIndex = i;
        }
        return uiIndex;
    }

    uint32_t Find(const T& arItem) const
    {
        uint32_t uiIndex = (uint32_t)-1;
        for (uint32_t i = 0; i < size && uiIndex == (uint32_t)-1; ++i)
        {
            if (static_cast<const T*>(this->data)[i] == arItem)
                uiIndex = i;
        }
        return uiIndex;
    }
};

template <class T, class Compare, class Allocator>
class BSTBinaryHeap : public BSTArray<T, Allocator>
{
public:
    bool Push(const T& arItem)
    {
        uint32_t uiIndex = this->Add(arItem);
        bool bResult = uiIndex != (uint32_t)-1;
        if (bResult)
            MoveUp(uiIndex);
        return bResult;
    }

    // re-sorts an item whose key changed
    void Update(const T& arItem)
    {
        uint32_t uiIndex = this->Find(arItem);
        if (uiIndex < this->QSize())
        {
            if (MoveUp(uiIndex) == uiIndex)
                MoveDown(uiIndex);
        }
    }

protected:
    unsigned int MoveUp(unsigned int auiIndex);
    unsigned int MoveDown(unsigned int auiIndex);
};

class BSTDefaultBinaryHeap;

template <class T, class Compare, class Heap = BSTDefaultBinaryHeap>
class BSTPriorityQueue : public BSTBinaryHeap<T, Compare, BSTArrayHeapAllocator>
{
};

namespace BSScript
{
    class IVirtualMachine;

    class Object
    {
    public:
        ~Object();

        static void* operator new(size_t auiSize) { return MemoryManager::Instance().Allocate(auiSize, 0, false); }
        static void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }

        void IncRef();
        unsigned int DecRef();
    };
}

class GameVM
{
public:
    unsigned int GetCurrentVMTime() const;
};

namespace GameScript
{
    namespace Internal
    {
        // a script's running timer
        class ScriptTimer : public BSIntrusiveRefCounted
        {
        public:
            ScriptTimer(unsigned int auiTargetTime, unsigned int auiTimerID, const BSTSmartPointer<BSScript::Object>& aspObject)
                : uiTargetTime(auiTargetTime), uiTimerID(auiTimerID), spObject(aspObject)
            {
            }
            static void* operator new(size_t auiSize) { return MemoryManager::Instance().Allocate(auiSize, 0, false); }
            static void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }

            unsigned int uiTargetTime;                  // 04
            unsigned int uiTimerID;                     // 08
            BSTSmartPointer<BSScript::Object> spObject; // 10
        };
    }

    // matches the timer of one object and timer ID
    struct ScriptTimerMatch
    {
        ScriptTimerMatch(BSScript::Object* apObject, unsigned int auiTimerID) : pObject(apObject), uiTimerID(auiTimerID) {}
        bool operator()(const BSTSmartPointer<Internal::ScriptTimer>& arspTimer) const
        {
            return arspTimer->spObject.pPtr == pObject && arspTimer->uiTimerID == uiTimerID;
        }

        BSScript::Object* pObject;
        unsigned int uiTimerID;
    };

    // src: PC_PDB_2019 (class GameScript::TimerEventHandler, 0xa8 bytes)
    class TimerEventHandler
    {
    public:
        struct WaitingTimer
        {
            unsigned int uiTargetTime;
            unsigned int uiStackID;
            BSTSmartPointer<BSScript::IVirtualMachine> spVM;
        };

        struct ScriptTimerCompare
        {
        };

        typedef BSTPriorityQueue<BSTSmartPointer<Internal::ScriptTimer>, ScriptTimerCompare> ScriptTimerQueue;

        virtual ~TimerEventHandler();

        void StartTimer(float afTimeInSeconds, unsigned int auiTimerID, const BSTSmartPointer<BSScript::Object>& apObject) throw();

        char cSingletonBase;                                        // 08 BSTSingletonSDM
        GameVM& rGameVM;                                            // 10
        BSTSmartPointer<BSScript::IVirtualMachine> pVM;             // 18
        BSSpinLock WaitTimerLock;                                   // 20
        BSTArray<WaitingTimer, BSTArrayHeapAllocator> WaitingTimers;            // 28
        BSTArray<WaitingTimer, BSTArrayHeapAllocator> MenuModeWaitingTimers;    // 40
        BSTArray<WaitingTimer, BSTArrayHeapAllocator> GameTimeWaitingTimers;    // 58
        BSSpinLock TimerLock;                                       // 70
        ScriptTimerQueue TimerQueue;                                // 78
        ScriptTimerQueue TimerGameTimeQueue;                        // 90
    };

    // src: PC_PDB_2019 0x14146db90
    void TimerEventHandler::StartTimer(float afTimeInSeconds, unsigned int auiTimerID, const BSTSmartPointer<BSScript::Object>& apObject) throw()
    {
        AutoMemContext kContext(0x12);
        if (apObject)
        {
            unsigned int uiDelay = 33;
            if (afTimeInSeconds > 0.0f)
            {
                unsigned int uiWaitTime = (unsigned int)(afTimeInSeconds * 1000.0f);
                unsigned int uiClamped = uiWaitTime < 86400000 ? uiWaitTime : 86400000;
                uiDelay = uiClamped > uiDelay ? uiClamped : uiDelay;
            }
            BSAutoLock<BSSpinLock> kLock(TimerLock);
            BSTSmartPointer<Internal::ScriptTimer> spTimer;
            uint32_t uiIndex = TimerQueue.FindIf(ScriptTimerMatch(apObject.pPtr, auiTimerID));
            bool bFound = uiIndex != (uint32_t)-1;
            if (bFound)
            {
                spTimer = TimerQueue[uiIndex];
                spTimer->uiTargetTime = rGameVM.GetCurrentVMTime() + uiDelay;
                TimerQueue.Update(spTimer);
            }
            else
            {
                spTimer = new Internal::ScriptTimer(rGameVM.GetCurrentVMTime() + uiDelay, auiTimerID, apObject);
            }
            if (!bFound)
                TimerQueue.Push(spTimer);
        }
    }
}
}   // namespace ns_GameScript_TimerEventHandler_StartTimer
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x14146dfc0  game/script/eventhandlers/BGSGameScriptTimerEventHandler.cpp:644
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_GameScript_TimerEventHandler_StartGameTimeTimer {
// TimerEventHandler::StartGameTimeTimer: restarts the object's game-time timer with this ID, or queues a new one.
#define BSTARRAY_SPECIAL_MEMBERS

extern __declspec(thread) int etMemContextS;   // the thread's memory context

// inline TLS memory-context guard (same form as verified 0x14005c1d0)
struct AutoMemContext
{
    AutoMemContext(int aiContext) : iOld(etMemContextS) { etMemContextS = aiContext; }
    ~AutoMemContext() { etMemContextS = iOld; }
    int iOld;
};

struct BSIntrusiveRefCounted
{
    BSIntrusiveRefCounted() : uiRefCount(0) {}

    void IncRef() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    unsigned int DecRef() { return _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)); }

    unsigned int uiRefCount;
};

struct BSTSmartPointerIntrusiveRefCount
{
    template <class T>
    static void Acquire(T* apObject) { apObject->IncRef(); }
    template <class T>
    static void Release(T* apObject)
    {
        if (apObject->DecRef() == 0)
            delete apObject;
    }
};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(T* apObject) : pPtr(apObject)
    {
        if (pPtr)
            RefManager::Acquire(pPtr);
    }
    BSTSmartPointer(const BSTSmartPointer& arOther) : pPtr(arOther.pPtr)
    {
        if (arOther.pPtr)
            RefManager::Acquire(arOther.pPtr);
    }
    ~BSTSmartPointer()
    {
        T* pObject = pPtr;
        if (pObject)
            RefManager::Release(pObject);
    }

    BSTSmartPointer& operator=(const BSTSmartPointer& arRhs)
    {
        if (pPtr != arRhs.pPtr)
        {
            T* pOld = pPtr;
            T* pNew = arRhs.pPtr;
            if (pNew)
                RefManager::Acquire(pNew);
            pPtr = pNew;
            if (pOld)
                RefManager::Release(pOld);
        }
        return *this;
    }

    BSTSmartPointer& operator=(T* apObject)
    {
        if (pPtr != apObject)
        {
            T* pOld = pPtr;
            if (apObject)
                RefManager::Acquire(apObject);
            pPtr = apObject;
            if (pOld)
                RefManager::Release(pOld);
        }
        return *this;
    }

    bool operator==(const BSTSmartPointer& arRhs) const { return pPtr == arRhs.pPtr; }
    T* operator->() const { return pPtr; }
    operator bool() const { return pPtr != 0; }

    T* pPtr;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    uint32_t QSize() const { return size; }
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(this->data)[auiIndex]; }

    uint32_t Add(const T& arItem)
    {
        uint32_t uiIndex = AddUninitialized(BSTArrayAllocatorFunctor<Allocator>(this), this->capacity, sizeof(T));
        if (uiIndex != (uint32_t)-1)
        {
            T* pItem = static_cast<T*>(this->data) + uiIndex;
            if (pItem)
                new (pItem) T(arItem);
        }
        return uiIndex;
    }

    template <class Predicate>
    uint32_t FindIf(Predicate aPredicate) const
    {
        bool bFound = false;
        uint32_t uiIndex = (uint32_t)-1;
        for (uint32_t i = 0; i < size && uiIndex == (uint32_t)-1; ++i)
        {
            bool bMatch = aPredicate(static_cast<const T*>(this->data)[i]);
            bFound = bFound || bMatch;
            if (bFound && bMatch)
                uiIndex = i;
        }
        return uiIndex;
    }

    uint32_t Find(const T& arItem) const
    {
        uint32_t uiIndex = (uint32_t)-1;
        for (uint32_t i = 0; i < size && uiIndex == (uint32_t)-1; ++i)
        {
            if (static_cast<const T*>(this->data)[i] == arItem)
                uiIndex = i;
        }
        return uiIndex;
    }
};

template <class T, class Compare, class Allocator>
class BSTBinaryHeap : public BSTArray<T, Allocator>
{
public:
    bool Push(const T& arItem)
    {
        uint32_t uiIndex = this->Add(arItem);
        bool bResult = uiIndex != (uint32_t)-1;
        if (bResult)
            MoveUp(uiIndex);
        return bResult;
    }

    // re-sorts an item whose key changed
    void Update(const T& arItem)
    {
        uint32_t uiIndex = this->Find(arItem);
        if (uiIndex < this->QSize())
        {
            if (MoveUp(uiIndex) == uiIndex)
                MoveDown(uiIndex);
        }
    }

protected:
    unsigned int MoveUp(unsigned int auiIndex);
    unsigned int MoveDown(unsigned int auiIndex);
};

class BSTDefaultBinaryHeap;

template <class T, class Compare, class Heap = BSTDefaultBinaryHeap>
class BSTPriorityQueue : public BSTBinaryHeap<T, Compare, BSTArrayHeapAllocator>
{
};

namespace BSScript
{
    class IVirtualMachine;

    class Object
    {
    public:
        ~Object();

        static void* operator new(size_t auiSize) { return MemoryManager::Instance().Allocate(auiSize, 0, false); }
        static void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }

        void IncRef();
        unsigned int DecRef();
    };
}

class GameVM
{
public:
    unsigned int GetCurrentVMGameTime() const;
};

namespace GameScript
{
    namespace Internal
    {
        // a script's running timer
        class ScriptTimer : public BSIntrusiveRefCounted
        {
        public:
            ScriptTimer(unsigned int auiTargetTime, unsigned int auiTimerID, const BSTSmartPointer<BSScript::Object>& aspObject)
                : uiTargetTime(auiTargetTime), uiTimerID(auiTimerID), spObject(aspObject)
            {
            }
            static void* operator new(size_t auiSize) { return MemoryManager::Instance().Allocate(auiSize, 0, false); }
            static void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }

            unsigned int uiTargetTime;                  // 04
            unsigned int uiTimerID;                     // 08
            BSTSmartPointer<BSScript::Object> spObject; // 10
        };
    }

    // matches the timer of one object and timer ID
    struct ScriptTimerMatch
    {
        ScriptTimerMatch(BSScript::Object* apObject, unsigned int auiTimerID) : pObject(apObject), uiTimerID(auiTimerID) {}
        bool operator()(const BSTSmartPointer<Internal::ScriptTimer>& arspTimer) const
        {
            return arspTimer->spObject.pPtr == pObject && arspTimer->uiTimerID == uiTimerID;
        }

        BSScript::Object* pObject;
        unsigned int uiTimerID;
    };

    // src: PC_PDB_2019 (class GameScript::TimerEventHandler, 0xa8 bytes)
    class TimerEventHandler
    {
    public:
        struct WaitingTimer
        {
            unsigned int uiTargetTime;
            unsigned int uiStackID;
            BSTSmartPointer<BSScript::IVirtualMachine> spVM;
        };

        struct ScriptTimerCompare
        {
        };

        typedef BSTPriorityQueue<BSTSmartPointer<Internal::ScriptTimer>, ScriptTimerCompare> ScriptTimerQueue;

        virtual ~TimerEventHandler();

        void StartGameTimeTimer(float afTimeInHours, unsigned int auiTimerID, const BSTSmartPointer<BSScript::Object>& apObject) throw();

        char cSingletonBase;                                        // 08 BSTSingletonSDM
        GameVM& rGameVM;                                            // 10
        BSTSmartPointer<BSScript::IVirtualMachine> pVM;             // 18
        BSSpinLock WaitTimerLock;                                   // 20
        BSTArray<WaitingTimer, BSTArrayHeapAllocator> WaitingTimers;            // 28
        BSTArray<WaitingTimer, BSTArrayHeapAllocator> MenuModeWaitingTimers;    // 40
        BSTArray<WaitingTimer, BSTArrayHeapAllocator> GameTimeWaitingTimers;    // 58
        BSSpinLock TimerLock;                                       // 70
        ScriptTimerQueue TimerQueue;                                // 78
        ScriptTimerQueue TimerGameTimeQueue;                        // 90
    };

    // src: PC_PDB_2019 0x14146dfc0
    void TimerEventHandler::StartGameTimeTimer(float afTimeInHours, unsigned int auiTimerID, const BSTSmartPointer<BSScript::Object>& apObject) throw()
    {
        AutoMemContext kContext(0x12);
        if (apObject)
        {
            float fHours = afTimeInHours > (1.0f / 30.0f) ? afTimeInHours : (1.0f / 30.0f);
            unsigned int uiDelay = (unsigned int)(fHours * (1.0f / 24.0f) * 1000.0f);
            BSAutoLock<BSSpinLock> kLock(TimerLock);
            BSTSmartPointer<Internal::ScriptTimer> spTimer;
            uint32_t uiIndex = TimerGameTimeQueue.FindIf(ScriptTimerMatch(apObject.pPtr, auiTimerID));
            bool bFound = uiIndex != (uint32_t)-1;
            if (bFound)
            {
                spTimer = TimerGameTimeQueue[uiIndex];
                spTimer->uiTargetTime = rGameVM.GetCurrentVMGameTime() + uiDelay;
                TimerGameTimeQueue.Update(spTimer);
            }
            else
            {
                spTimer = new Internal::ScriptTimer(rGameVM.GetCurrentVMGameTime() + uiDelay, auiTimerID, apObject);
            }
            if (!bFound)
                TimerGameTimeQueue.Push(spTimer);
        }
    }
}
}   // namespace ns_GameScript_TimerEventHandler_StartGameTimeTimer
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
