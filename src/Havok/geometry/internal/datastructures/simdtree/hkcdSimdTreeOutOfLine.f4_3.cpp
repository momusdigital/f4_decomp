// Functions of Havok/geometry/internal/datastructures/simdtree/hkcdSimdTreeOutOfLine in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x14186ec10  Havok/geometry/internal/datastructures/simdtree/hkcdSimdTreeOutOfLine.cpp:82
// src: PC_PDB_2019 0x14186ec10 (hkcdSimdTreeUtils::BufferedQuery::~BufferedQuery, Havok/Geometry/Internal/DataStructures/SimdTree/hkcdSimdTreeOutOfLine.cpp)
// Checks both lane stacks' overflow guards, then hands the pairs still buffered to the collector.




namespace hkcdSimdTree
{
    // src: PC_PDB_2019 (hkcdSimdTree::PairCollector)
    struct PairCollector
    {
        virtual ~PairCollector();
        virtual void addPairs(const unsigned int* pairsA, const unsigned int* pairsB, int numPairs);
    };
}

namespace hkcdSimdTreeUtils
{
    // src: PC_PDB_2019 (hkcdSimdTreeUtils::BufferedQuery)
    struct BufferedQuery
    {
        enum { STACK_GUARD = 0xcf213844 };

        ~BufferedQuery();

        unsigned int m_lanes[2][256];               // 000
        hkcdSimdTree::PairCollector* m_collector;   // 800
        int m_size;                                 // 808
    };

    BufferedQuery::~BufferedQuery()
    {
        if (!(m_lanes[0][255] == STACK_GUARD))
        {
            char assertBuf[512];
            hkErrStream ostr(assertBuf, sizeof(assertBuf));
            ostr << "Stack overflow";
            if (hkError::messageError(0xca3f6c0f, assertBuf, "DataStructures\\SimdTree\\hkcdSimdTreeOutOfLine.cpp", 83))
                __debugbreak();
        }
        if (!(m_lanes[1][255] == STACK_GUARD))
        {
            char assertBuf[512];
            hkErrStream ostr(assertBuf, sizeof(assertBuf));
            ostr << "Stack overflow";
            if (hkError::messageError(0xca3f6c0f, assertBuf, "DataStructures\\SimdTree\\hkcdSimdTreeOutOfLine.cpp", 84))
                __debugbreak();
        }
        if (m_size > 0)
        {
            m_collector->addPairs(m_lanes[0], m_lanes[1], m_size);
            m_size = 0;
        }
    }
}
