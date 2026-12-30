// hkMonitorStreamAnalyzer: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class hkBool;
struct hkMonitorStreamFrameInfo;
class hkOstream;

class hkMonitorStreamAnalyzer
{
public:
    void resetNumThreads(int, int);
    void reset();
    void writeStatistics(hkOstream &, int);
    void writeRawStatistics(hkOstream &);
    static void *makeStatisticsTreeForSingleFrame(const char *, const char *, const hkMonitorStreamFrameInfo &, const char *, bool);
    static void mergeTreesForCombinedThreadSummary(void *, void *, int, int, float);
    static int findMaxTimerNameIndent(void *, int, int, bool);
    static void traverseCompleteTreeToFindTotalCallCounts(void *, unsigned int);
    void *makeStatisticsTreeForMultipleFrames(int, hkBool);
    static void gatherRawStreamTimerValues(const char *, const char *, const hkMonitorStreamFrameInfo &, const char **, int, float *);

    __declspec(align(8)) uint8_t m_frameInfos[0x10];   // hkArray<hkArray<hkMonitorStreamFrameInfo,hkContainerHeapAllocator>,hkContainerHeapAllocato, 0x0
    __declspec(align(8)) uint8_t m_data[0x10];   // hkArray<char,hkContainerDebugAllocator>, 0x10
    int m_numThreads;   // 0x20
    int m_numSpus;   // 0x24
    const char *m_nodeIdForFrameOverview;   // 0x28

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    hkBool captureFrameDetails(const char *, const char *, hkMonitorStreamFrameInfo &);
};   // 0x30
