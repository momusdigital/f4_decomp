#include "f4_common.h"
#include "BSTEventSource.h"
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include "Setting.h"
#include <intrin.h>
#include <string.h>
#include "shared/BSTAtomicValue.h"
#include "shared/BSPrecisionTimer.h"
#include "NiPointer.h"
#include "shared/BSTaskManagerTaskCycleComleteEvent.h"

extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

// src: PC_PDB_2019 0x141ca2a40 (function name)
// src: PDB 1.10.155 0x141ca2a40 (function name, parameters)
// src: PDB 1.10.155 (class, struct, member, method, parameter and enumeration names, bases, layouts, virtual slots
// and template arguments of the stand-in types; template parameter names (T0) are ours; bytes no member names are
// gaps named by their offset)


// src: PDB 1.10.155 (enumeration MEM_CONTEXT, the enumerator the code sets)
enum MEM_CONTEXT
{
    MC_FILE_DBOVERHEAD = 14
};

// src: PDB 1.10.155 (member, the constructor, the destructor, Enter, Leave and their parameters): the thread's memory
// context is set for the scope and the old one put back at its end; the other arguments do not change the code
class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT memContext, bool overridable, const char* apFile, int aiLine)
    {
        Enter(memContext, overridable, apFile, aiLine);
    }
    ~AutoMemContext() { Leave(); }

    void Enter(MEM_CONTEXT memContext, bool, const char*, int)
    {
        iOldMemContext = static_cast<MEM_CONTEXT>(etMemContextS);
        etMemContextS = memContext;
    }
    void Leave() { etMemContextS = iOldMemContext; }

    MEM_CONTEXT iOldMemContext;
};


// src: PDB 1.10.155 (the constructor, members at their offsets, the size, 0x4)
class BSSafeSleep
{
public:
    BSSafeSleep() : uiCounter(0) {}

    void Sleep()
    {
        if (uiCounter < 10000)
        {
            ++uiCounter;
            ::Sleep(0);
        }
        else
        {
            ::Sleep(1);
        }
    }

    unsigned int uiCounter;
};

// src: PDB 1.10.155 (enumeration BS_TASK_STATE)
enum BS_TASK_STATE
{
    BS_TASK_STATE_PENDING = 0,
    BS_TASK_STATE_QUEUED = 1,
    BS_TASK_STATE_MOVING = 2,
    BS_TASK_STATE_RUNNING = 3,
    BS_TASK_STATE_FINISHED = 4,
    BS_TASK_STATE_COMPLETED = 5,
    BS_TASK_STATE_CANCELED = 6,
    BS_TASK_STATE_POST_PROCESSING = 7,
    BS_TASK_STATE_FORCE_DWORD = 0x7fffffff
};

// src: PDB 1.10.155 (enumeration IO_TASK_PRIORITY)
enum IO_TASK_PRIORITY
{
    IO_TASK_PRIORITY_CRITICAL = 0,
    IO_TASK_PRIORITY_VERY_HIGH = 1,
    IO_TASK_PRIORITY_HIGH = 2,
    IO_TASK_PRIORITY_MID = 3,
    IO_TASK_PRIORITY_LOW = 4,
    IO_TASK_PRIORITY_VERY_LOW = 5,
    IO_TASK_PRIORITY_COUNT = 6,
    IO_TASK_PRIORITY_INVALID = 7,
    IO_TASK_PRIORITY_HIGHEST = 0,
    IO_TASK_PRIORITY_LOWEST = 5
};

// src: PDB 1.10.155 (the destructor, the constructors, the copy assignment, virtual slots 1 to 9 (overload
// groups in descending slot order), parameter names, members at their offsets, static members, the size, 0x40)
class IOTask
{
public:
    IOTask(const IOTask&);
    IOTask(IO_TASK_PRIORITY aePriority, bool abPausable);
    IOTask& operator=(const IOTask&);

    virtual ~IOTask();
    virtual bool GetDescription(char* apDescription, unsigned int aiSize) const;
    virtual void Run();
    virtual void Finish() = 0;
    virtual void Cancel(BS_TASK_STATE, void*);
    virtual bool Process();
    virtual void PostProcess();
    virtual void Requeue(IO_TASK_PRIORITY aeNewPriority);
    virtual void GenerateKey();
    virtual bool TryCompleteTask();

    void IncRefCount() { _InterlockedIncrement((long*)&iRefCount); }
    void DecRefCount()
    {
        int ires1 = _InterlockedDecrement((long*)&iRefCount);
        if (!ires1) delete this;
    }
    unsigned int GetKey() const { return (unsigned int)iKey; }
    BS_TASK_STATE GetState() const { return eState; }
    bool GetTaskCanceled() const { return eState == BS_TASK_STATE_CANCELED; }
    bool SwitchState(BS_TASK_STATE aCurrentState, BS_TASK_STATE aNewState)
    {
        return _InterlockedCompareExchange((long*)&eState, (long)aNewState, (long)aCurrentState) == (long)aCurrentState;
    }
    unsigned char GetPriority() const { return (unsigned char)(iKey >> 56); }

    static const int MAX_REF_COUNT;
    static volatile int iTotalIOTaskCount;
    static volatile int iStaticCounter;
    static volatile int iStaticOffset;

    unsigned __int64 iKey;
    IOTask* pLeft;
    IOTask* pRight;
    IOTask** ppRoot;
    unsigned __int64 uiParentAndBlack;
    volatile int iRefCount;
    BS_TASK_STATE eState;
    const bool bPausable;
};


// src: PDB 1.10.155 (enumeration BSTaskManagerWaitAction)
enum BSTaskManagerWaitAction
{
    BSTM_WA_CANCEL_TASK = 0,
    BSTM_WA_WAIT_TASK = 1,
    BSTM_WA_PAUSE_MANAGER = 2,
    BSTM_WA_RESUME_MANAGER = 3
};


// src: PDB 1.10.155 (struct IOManagerScheduleAccess, the size, 0x1)
struct IOManagerScheduleAccess
{
    static IOTask* QParent(const IOTask* apNode);
    static IOTask* QLeftChild(const IOTask* apNode);
    static IOTask* QRightChild(const IOTask* apNode);

    static const unsigned __int64 uiBlackBitMaskC;
    static const unsigned __int64 uiMaxKeyValueC;
};

// src: PDB 1.10.155 (class template BSTIntrusiveRBTree<IOTask,unsigned __int64,IOManagerScheduleAccess>, the size, 0x1)
template <class T0, class TA, class TB>
class BSTIntrusiveRBTree : protected TB
{
public:
    struct LeftRight;
    friend class IOManager;

    static void Insert(IOTask*& arpTreeRoot, IOTask* apInsertNode, IOTask*& arpCurrent);
    static void Remove(IOTask* apNode);

private:
    template <class TDirection>
    static IOTask* Iterate(IOTask* apNode);
};

// src: PDB 1.10.155 (class, member, Lock and Unlock with their bodies equal to the game's copies)
class BSNonReentrantSpinLock
{
public:
    void Lock()
    {
        BSSafeSleep sleeper;
        while (_InterlockedCompareExchange((long*)&uiLock, 1, 0) != 0)
        {
            sleeper.Sleep();
        }
        _mm_mfence();
    }

    void Unlock()
    {
        _mm_mfence();
        _InterlockedExchange((long*)&uiLock, 0);
    }

    unsigned int uiLock;
};

// src: PDB 1.10.155 (class from its instance BSTLocklessQueue::PtrMultiProdCons<IOTask,512,1>, member Next; template
// parameter names (T0, I0, I1) are ours; the size, 0x1200)
class BSTLocklessQueue
{
public:
    template <class T0, unsigned int I0, unsigned int I1>
    class PtrMultiProdCons
    {
    public:
        T0* Next();

        unsigned char unknown000[0x1200];
    };
};

class IOManagerThread;
class IOSystemTask;

// src: PDB 1.10.155 (bases, the destructor, the constructor, the members used, at their offsets, the size, 0x1480,
// gaps named by their offset)
class IOManager : public BSTEventSource<enum BSTaskManagerWaitAction>, public BSTEventSource<BSTaskManagerTaskCycleComleteEvent>
{
public:
    struct DBEntry;

    // src: PDB 1.10.155 (the destructor, the constructor, static members, the members used, at their offsets,
    // the size, 0x1280, gaps named by their offset)
    class ProcessQueue
    {
    public:
        ProcessQueue();
        ~ProcessQueue();

        void Pop(NiPointer<IOTask>& aspTask);

private:
        void ConsumeAdds();

        unsigned int PopIndexQueue(unsigned int auiQueueIndex)
        {
            unsigned int uiIndex = IndexQueueA[auiQueueIndex][0];
            if (uiIndex != 0xffffffff)
            {
                unsigned int uiNext = LinkA[uiIndex];
                if (uiNext == 0xffffffff)
                {
                    IndexQueueA[auiQueueIndex][1] = uiNext;
                }
                IndexQueueA[auiQueueIndex][0] = uiNext;
            }
            return uiIndex;
        }

        void PushIndexQueue(unsigned int auiQueueIndex, unsigned int auiIndex)
        {
            unsigned int uiTail = IndexQueueA[auiQueueIndex][1];
            if (uiTail == 0xffffffff)
            {
                IndexQueueA[auiQueueIndex][0] = auiIndex;
            }
            else
            {
                LinkA[uiTail] = auiIndex;
            }
            IndexQueueA[auiQueueIndex][1] = auiIndex;
            LinkA[auiIndex] = 0xffffffff;
        }

public:

        static const unsigned int uiQueueCapacityC;
        static const unsigned int uiInvalidLinkC;
        static const unsigned int uiIndexQueueCountC;
        static const unsigned int uiAvailQueueIndexC = 6;

        BSTLocklessQueue::PtrMultiProdCons<IOTask, 512, 1> AddQueue;
        unsigned int IndexQueueA[7][2];
        void* pMemoryRoot;
        IOTask** TaskA;
        unsigned int* LinkA;
        BSNonReentrantSpinLock Lock;
        unsigned int uiTableSize;
        unsigned int uiTableAlloc;
        volatile unsigned int uiCount;
        unsigned char unknown1260[0x20];
    };

    IOManager();

    virtual ~IOManager();

    void GetFirstGreaterEqual(NiPointer<IOTask>& arspTask, unsigned __int64 aiKey);
    unsigned __int64 GetBestTask(NiPointer<IOTask>& arspTask, unsigned __int64 aMinKey);
    unsigned __int64 GetMaxKeyValue() const;
    bool ScheduleTask(IOTask* apTask);
    bool UpdateQueue();

private:
    bool UnscheduleTask(IOTask* apTask);

public:

    unsigned char unknown0b8[0x48];
    IOManager::ProcessQueue PostProcessQueue;
    unsigned char unknown1380[0x40];
    IOManagerThread* pThread;
    volatile int* pBucketCounts;
    IOTask* pSchedRoot;
    IOTask* pSchedLowest;
    IOSystemTask* pSystemTasks;
    unsigned int (*pGetExternalCountCallback)(void);
    void (*pUpdateQueueCallback)(void);
    bool (*pUpdateSecondaryQueueCallback)(void);
    void (*pLoadQueuedPriorityCallback)(float);
    void (*pLoadQueuedPriorityStartedCallback)(void);
    void (*pPauseCallback)(void);
    void (*pResumeCallback)(void);
    unsigned int iIOManagerThreadID;
    IO_TASK_PRIORITY eLoadingQueuedPriority;
    const unsigned int uiNumTaskBuckets;
    volatile unsigned int uiBucketCountTotal;
    volatile unsigned int uiQueuedCount;
    BSTAtomicValue<unsigned int> Ctrl;
    bool bTasksPaused;
    unsigned char unknown1439[0x47];
};

// src: PC_PDB_2019 0x141ca2a40
void IOManager::ProcessQueue::ConsumeAdds()
{
    while (IOTask* pTask = AddQueue.Next())
    {
        BSAutoLock<BSNonReentrantSpinLock> autoLock(Lock);
        unsigned int uiQueueIndex = pTask->GetPriority(); // the task's queue index, read again after the queue pops and the table growth below (the PDB lists no such local)
        unsigned int uiIndex = PopIndexQueue(uiAvailQueueIndexC);
        if (uiIndex == 0xffffffff)
        {
            uiIndex = uiTableAlloc;
            if (uiIndex != uiTableSize)
            {
                uiTableAlloc = uiIndex + 1;
            }
            else
            {
                AutoMemContext memContext(MC_FILE_DBOVERHEAD, false, __FILE__, __LINE__);
                unsigned int uiNewTableSize = uiTableSize ? uiTableSize * 2 : 512;
                void* pNewMemoryRoot =
                    MemoryManager::Instance().Allocate(uiNewTableSize * (sizeof(IOTask*) + sizeof(unsigned int)), 0, false);
                unsigned int* pNewLinkA =
                    reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(pNewMemoryRoot) + uiNewTableSize * sizeof(IOTask*));
                if (pMemoryRoot)
                {
                    unsigned int uiTaskBytes = uiTableSize * sizeof(IOTask*); // Q14: the stored task table's byte size, kept for the bytes (679 B with it and the link size, 680 B without both; the PDB lists no such local)
                    unsigned int uiLinkBytes = uiTableSize * sizeof(unsigned int); // Q14: the stored link table's byte size, kept for the bytes (679 B with it and the task size, 680 B without both; the PDB lists no such local)
                    memcpy_s(pNewMemoryRoot, uiTaskBytes, TaskA, uiTaskBytes);
                    memcpy_s(pNewLinkA, uiLinkBytes, LinkA, uiLinkBytes);
                    void* pOldMemoryRoot = pMemoryRoot; // Q14: the old memory root handed to the deallocation, kept for the bytes (679 B with it, 676 B without; the PDB lists no such local)
                    MemoryManager::Instance().Deallocate(pOldMemoryRoot, false);
                }
                uiIndex = uiTableSize;
                LinkA = pNewLinkA;
                pMemoryRoot = pNewMemoryRoot;
                TaskA = static_cast<IOTask**>(pNewMemoryRoot);
                uiTableSize = uiNewTableSize;
                uiTableAlloc = uiIndex + 1;
            }
        }
        PushIndexQueue(uiQueueIndex, uiIndex);
        TaskA[uiIndex] = pTask;
    }
}
