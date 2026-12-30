#define BSTARRAYHEAP_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSFixedString.h"
#include <intrin.h>
#include "BSNonReentrantSpinLock.h"

// BSJobs::JobListLocal::JOB_SIGNAL, JOB_SYNCHRONIZE and JOB_LIST_DONE (src: PDB 1.10.155): .data globals with
// no names in the shared map, read through their addresses.
extern int BSJobs_JobListLocal_JOB_SIGNAL;
extern int BSJobs_JobListLocal_JOB_SYNCHRONIZE;
extern int BSJobs_JobListLocal_JOB_LIST_DONE;

extern "C"
{
    __declspec(dllimport) int __stdcall SetEvent(void* hEvent);
}


// src: PC_PDB_2019 0x141b50e60 (function name and parameters)
// src: PDB 1.10.155 (class, struct, member, method, parameter and layout names of the stand-in types; the template
// parameter name T0 is ours; bytes no member names are gaps named by their offset)

// src: PDB 1.10.155 (the class template, from its instances BSTAtomicValue<__int64> and BSTAtomicValue<unsigned int>,
// the constructor, parameter names, members at their offsets, the sizes, 0x8 and 0x4)
template <class T0>
class BSTAtomicValue
{
public:
    BSTAtomicValue(T0 aValue) : Value(aValue) {}

    T0 Get() const { return Value; }
    T0 CAS(T0 auiExpect, T0 auiNew);
    T0 Decrement();

    T0 Value;
};

// src: PDB 1.10.155 (kept copy 0x1403d8950)
template <>
inline unsigned int BSTAtomicValue<unsigned int>::CAS(unsigned int auiExpect, unsigned int auiNew)
{
    return _InterlockedCompareExchange((long*)&Value, (long)auiNew, (long)auiExpect);
}

// src: PDB 1.10.155 (kept copy 0x141b52cf0)
template <>
inline __int64 BSTAtomicValue<__int64>::CAS(__int64 auiExpect, __int64 auiNew)
{
    return _InterlockedCompareExchange64((long long*)&Value, (long long)auiNew, (long long)auiExpect);
}

// src: PDB 1.10.155 (kept copy 0x141b52ea0)
template <>
inline __int64 BSTAtomicValue<__int64>::Decrement()
{
    return _InterlockedDecrement64((long long*)&Value);
}

// src: PDB 1.10.155 (the class template over the kit's allocator and base: the element access)
template <class T, class TAllocator>
class BSTArray : public TAllocator, public BSTArrayBase
{
public:
    unsigned int QSize() const { return size; }

    T& operator[](unsigned int auiIndex) { return static_cast<T*>(this->QBuffer())[auiIndex]; }
    const T& operator[](unsigned int auiIndex) const { return this->QBuffer()[auiIndex]; }
};

// src: PDB 1.10.155 (the destructor, the constructor, parameter names, members at their offsets, the size, 0x8)
class BSEventFlag
{
public:
    BSEventFlag(bool abManual, bool abInitialState, const char* apName);
    ~BSEventFlag();

    void Signal() const { SetEvent(hEvent); }

    void* hEvent;
};


namespace BSJobs
{
    class JobList;
    class JobListLocal;
}

namespace BSJobs
{
    // src: PDB 1.10.155 (the constructors, parameter names, members at their offsets, the size, 0x20)
    struct ThreadJobListState
    {
        ThreadJobListState(int aVersion, bool abSingleThreaded);
        ThreadJobListState(bool abSingleThreaded);

        ::BSJobs::JobListLocal* pJobList;
        int Version;
        unsigned int SignalIndex;
        unsigned int LastJobIndex;
        unsigned int NextJobIndex;
        bool bSingleThreaded;
        unsigned char Priority;
        unsigned char unknown01a[6];
    };
}

// src: PDB 1.10.155 (the destructor, the constructor, parameter names, members at their offsets, the size, 0xd0)
namespace BSJobs
{
    class JobListLocal
    {
    public:
        struct JobInstance
        {
            void (*Function)(void*);
            void* pData;
            const char* pName;
        };

        int RunJobsInternal(unsigned int auiThreadNum, ::BSJobs::ThreadJobListState& arState, bool abSingleJob);

        JobListLocal(const BSFixedString& arName, unsigned char aPriority, unsigned int aNumThreads, unsigned int auiMaxJobs, unsigned int auiMaxSyncs, BSEventFlag* apEventFlag, bool abFavorSecondaryIfAvailable);
        ~JobListLocal();


        static const unsigned int SyncResubmitedC;
        static const unsigned int NUM_DONE_GUARDS;
        static BSNonReentrantSpinLock RegisterLock;
        static BSTArray<::BSJobs::JobList*, BSTArrayHeapAllocator> JobListA;

        BSTArray<::BSJobs::JobListLocal::JobInstance, BSTArrayHeapAllocator> JobA;
        BSTArray<BSTAtomicValue<__int64>, BSTArrayHeapAllocator> SignalJobCountA;
        BSTArray<BSTAtomicValue<__int64>, BSTArrayHeapAllocator> SignalJobCountAStatic;
        BSTArray<BSTAtomicValue<unsigned int>, BSTArrayHeapAllocator> StalledJobCountA;
        BSFixedString Name;
        BSEventFlag ThreadSignOffEvent;
        BSTAtomicValue<__int64> lDoneGuards[4];
        BSTAtomicValue<__int64> CurrentJob;
        BSTAtomicValue<__int64> lNumThreadsSignedUp;
        BSTAtomicValue<__int64> lVersion;
        BSTAtomicValue<__int64>* lpWaitForGuard;
        BSEventFlag* pEventFlag;
        unsigned int NumSyncs;
        unsigned int LastSignalJob;
        unsigned int CurrentDoneGuard;
        unsigned int UsedThreads;
        unsigned int Flags;
        unsigned char OverallPriority;

    private:
        static int JOB_SIGNAL;
        static int JOB_SYNCHRONIZE;
        static int JOB_LIST_DONE;
    };

}

// src: PC_PDB_2019 0x141b50e60
int ::BSJobs::JobListLocal::RunJobsInternal(unsigned int auiThreadNum, ::BSJobs::ThreadJobListState& arState, bool abSingleJob)
{
    if (arState.Version != (int)lVersion.Get())
        return 0x20;

    int iResult = 0;
    bool bDone = false;
    arState.NextJobIndex = (unsigned int)CurrentJob.Get();
    while (!bDone && arState.LastJobIndex <= arState.NextJobIndex)
    {
        bool bRunJob = true;
        void* pData = JobA[arState.LastJobIndex].pData;
        if (pData == (void*)&BSJobs_JobListLocal_JOB_SIGNAL)
        {
            ++arState.SignalIndex;
        }
        else if (pData == (void*)&BSJobs_JobListLocal_JOB_SYNCHRONIZE)
        {
            for (;;)
            {
                unsigned int uiSignal = arState.SignalIndex - 1;
                BSTAtomicValue<unsigned int>& stalled = StalledJobCountA[uiSignal];
                unsigned int uiStalled = stalled.Get() & 0x7fffffff;
                if (SignalJobCountA[uiSignal].Get() == 0)
                {
                    unsigned int uiOld = stalled.CAS(uiStalled, uiStalled | 0x80000000);
                    if ((int)uiOld < 0)
                        break;
                    if (uiOld == uiStalled)
                    {
                        if (uiStalled != 0)
                        {
                            iResult |= 0x10;
                            bDone = true;
                        }
                        break;
                    }
                }
                else if (stalled.CAS(uiStalled, uiStalled + 1) == uiStalled)
                {
                    iResult |= 4;
                    bDone = true;
                    bRunJob = false;
                    break;
                }
            }
        }
        else if (pData == (void*)&BSJobs_JobListLocal_JOB_LIST_DONE)
        {
            iResult |= 2;
            bDone = true;
            bRunJob = false;
        }

        if (bRunJob)
        {
            if (arState.LastJobIndex == arState.NextJobIndex &&
                CurrentJob.CAS(arState.NextJobIndex, arState.NextJobIndex + 1) == arState.NextJobIndex)
            {
                JobA[arState.LastJobIndex].Function(JobA[arState.LastJobIndex].pData);
                bDone |= abSingleJob;
                iResult |= 1;
                if (SignalJobCountA[arState.SignalIndex].Decrement() == 0 && arState.SignalIndex == SignalJobCountA.QSize() - 1)
                {
                    if (pEventFlag)
                        pEventFlag->Signal();
                    lDoneGuards[CurrentDoneGuard].Decrement();
                    iResult |= 2;
                    bDone = true;
                }
            }
            ++arState.LastJobIndex;
        }
        arState.NextJobIndex = (unsigned int)CurrentJob.Get();
    }
    return iResult;
}
