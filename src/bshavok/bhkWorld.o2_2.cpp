// Functions of bshavok/bhkWorld in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "havok_base.h"

// @f4 0x141d6fcc0  bshavok/bhkWorld.cpp:1332
namespace BSClothUtils {
struct BSTransformSet;
}

namespace BSClothJobs {
void SolveClothJob(void* apData);
}

namespace BSJobs {
enum SyncType {
    SYNC_NONE,
    SYNC_FENCE,
    SYNC_BARRIER
};

class JobList {
public:
    void AddJob(void (*apFunc)(void*), void* apData, const char* apName);
    void InsertSyncPoint(SyncType aeType);
    void* pJob;
};
}

struct hkMonitorStream {
    char* m_start;
    char* m_end;
    char* m_capacity;
    char* m_capacityMinus16;
};

struct ClothTransformArray {
    BSClothUtils::BSTransformSet** m_data;
    int m_size;
};

struct ClothInstance {
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    ClothTransformArray TransformSets;
};

struct ClothEntry {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    ClothInstance* pInstance;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
};

extern unsigned long hkMonitorStream_m_instance;
extern unsigned int bhkWorld_uiNumClothStepsS;
extern int BSClothJobs_ClothJobA_m_size;
extern ClothEntry* BSClothJobs_ClothJobA;
extern const char str_Et[];

struct hkMonitorTimerCommand {
    const char* m_commandAndMonitor;
    uint32_t m_time0;
    uint32_t m_time1;
    void setTime() { m_time0 = (uint32_t)__rdtsc(); }
};

static inline void MonitorTimer(hkMonitorStream* apStream, const char* apName)
{
    if (apStream->m_end < apStream->m_capacityMinus16) {
        hkMonitorTimerCommand* pCommand = (hkMonitorTimerCommand*)apStream->m_end;
        pCommand->m_commandAndMonitor = apName;
        pCommand->setTime();
        apStream->m_end = (char*)(pCommand + 1);
    }
}

class bhkWorld {
public:
    void BuildClothJobsForStep(BSJobs::JobList* apJobList, bool (*apFilter)(BSClothUtils::BSTransformSet*));
};

// src: PC_PDB_2019 0x141d6fcc0
void bhkWorld::BuildClothJobsForStep(BSJobs::JobList* apJobList, bool (*apFilter)(BSClothUtils::BSTransformSet*))
{
    hkMonitorStream* pStream = (hkMonitorStream*)TlsGetValue(hkMonitorStream_m_instance);
    MonitorTimer(pStream, "TtbhkWorld::BuildClothJobsForStep");
    if (apJobList) {
        for (unsigned int iIteration = 0; iIteration < bhkWorld_uiNumClothStepsS; ++iIteration) {
            for (int i = 0; i < BSClothJobs_ClothJobA_m_size; ++i) {
                ClothInstance* pInstance = BSClothJobs_ClothJobA[i].pInstance;
                BSClothUtils::BSTransformSet* pSet = pInstance->TransformSets.m_size ? pInstance->TransformSets.m_data[0] : nullptr;
                if (!apFilter || apFilter(pSet)) {
                    apJobList->AddJob(BSClothJobs::SolveClothJob, (void*)(int64_t)i, nullptr);
                }
            }
            if (iIteration < bhkWorld_uiNumClothStepsS - 1) {
                apJobList->InsertSyncPoint(BSJobs::SYNC_FENCE);
                apJobList->InsertSyncPoint(BSJobs::SYNC_BARRIER);
            }
        }
    }
    MonitorTimer(pStream, str_Et);
}
