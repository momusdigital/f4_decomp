#include "f4_common.h"
#include "hkPlanarPrelude.h"

struct hkMonitorStreamAnalyzer
{
    struct Node
    {
        ~Node();
        char data[0xb0];
    };
};

namespace
{
    struct hkMonitorStreamAnalyzer_TimerCollector : hkMonitorStreamAnalyzer::Node
    {
    };
}

// src: PC_PDB_2019 0x141aa7570
template void hkArrayBase<hkMonitorStreamAnalyzer_TimerCollector>::_clearAndDeallocate(hkMemoryAllocator&);
