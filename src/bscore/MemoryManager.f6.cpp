// Functions of bscore/MemoryManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include "BSTSingletonImplicit.h"

// @f4 0x141b0eb00  bscore/MemoryManager.cpp:1994
class IMemoryHeap;

namespace MemoryManagement
{
    struct PMPEvent
    {
        enum Stage
        {
            kStage_Begin = 0,
            kStage_End = 1
        };

        PMPEvent(Stage aeStage);

        Stage eStage;
    };

    class PMPEventSource;
}

template <class Event>
class BSTEventSource
{
public:
    void Notify(const Event& arEvent);
};


namespace MemoryManagement
{
    class PMPEventSource : public BSTEventSource<PMPEvent>, public BSTSingletonImplicit<PMPEventSource>
    {
    };
}

// MemoryManager::ProcessMemoryProblemImpl (protected, not in the shared header)
unsigned int MemoryManager_ProcessMemoryProblemImpl(MemoryManager* apManager, IMemoryHeap* apHeap, int aiMemoryPass, bool* apbAllowSystemAllocs);

extern __declspec(thread) int uiinPMPCount;            // nesting depth of memory-problem processing on this thread
extern __declspec(thread) unsigned int uipassNumber;   // memory pass reached on this thread

// src: PC_PDB_2019 0x141b0eb00 (MemoryManager::ProcessMemoryProblem; MemoryManager.h does not declare it)
unsigned int MemoryManager_ProcessMemoryProblem(MemoryManager* apManager, IMemoryHeap* apHeap, int aiMemoryPass, bool* apbAllowSystemAllocs, unsigned __int64 aDesiredSize)
{
    int iPass;
    BSTSingletonImplicit<MemoryManagement::PMPEventSource>::QInstance().Notify(MemoryManagement::PMPEvent(MemoryManagement::PMPEvent::kStage_Begin));
    uiinPMPCount++;
    if (uiinPMPCount == 1)
        iPass = aiMemoryPass;
    else
        iPass = uipassNumber;
    uipassNumber = MemoryManager_ProcessMemoryProblemImpl(apManager, apHeap, iPass, apbAllowSystemAllocs);
    uiinPMPCount--;
    BSTSingletonImplicit<MemoryManagement::PMPEventSource>::QInstance().Notify(MemoryManagement::PMPEvent(MemoryManagement::PMPEvent::kStage_End));
    return uipassNumber;
}
