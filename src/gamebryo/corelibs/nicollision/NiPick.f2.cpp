// Functions of gamebryo/corelibs/nicollision/NiPick in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x141bdba60  gamebryo/corelibs/nicollision/NiPick.cpp:125
class NiPick {
public:
    class Record {
    public:
        uint8_t unk00[0x20];
        float m_fDistance;
    };

    class Results {
    public:
        virtual ~Results();

        Record** m_pBase;
        uint16_t m_usMaxSize;
        uint16_t m_usSize;
        uint16_t m_usESize;
        uint16_t m_usGrowBy;
        uint32_t m_uiValidResults;

        void SetAt(uint32_t uiIndex, Record* pRecord) {
            if (uiIndex >= m_usSize) {
                m_usSize = static_cast<uint16_t>(uiIndex + 1);
                if (pRecord) {
                    ++m_usESize;
                }
            } else {
                if (pRecord) {
                    if (!m_pBase[uiIndex]) {
                        ++m_usESize;
                    }
                } else {
                    if (m_pBase[uiIndex]) {
                        --m_usESize;
                    }
                }
            }
            m_pBase[uiIndex] = pRecord;
        }

        void FindClosest();
    };
};

void NiPick::Results::FindClosest() {
    if (m_uiValidResults == 0) {
        return;
    }
    uint32_t bestIdx = 0;
    Record* first = m_pBase[0];
    Record* best = first;
    for (uint32_t i = 1; i < m_uiValidResults; ++i) {
        Record* cur = m_pBase[i];
        bool bCloser = cur->m_fDistance < best->m_fDistance;
        best = bCloser ? cur : best;
        bestIdx = bCloser ? i : bestIdx;
    }
    SetAt(bestIdx, first);
    SetAt(0, best);
    m_uiValidResults = 1;
}
