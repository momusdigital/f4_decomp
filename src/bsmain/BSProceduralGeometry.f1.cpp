// Functions of bsmain/BSProceduralGeometry in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint3.h"

// @f4 0x141cdc9d0  bsmain/BSProceduralGeometry.cpp:882
namespace BSRandom
{
    // src: PC_PDB_2019 0x141b12d20
    unsigned int UnsignedInt(unsigned int min, unsigned int max);
}

// src: PC_PDB_2019
namespace BSProceduralGeometry
{
    namespace Lightning
    {
        class Instance
        {
        public:
            struct BranchInfo
            {
                int iParentIndex;
                unsigned short uiVertOffset;
                unsigned short usSubdivisions;
                unsigned short usNumBranches;
                unsigned short usDepth;
            };
        };

        // src: PC_PDB_2019 0x141cdc9d0
        void GetRandomBranchPos(const Instance::BranchInfo& arBranch, const NiPoint3* apVerts, NiPoint3& arPoint)
        {
            const unsigned int segment = BSRandom::UnsignedInt(0, 1u << (arBranch.usSubdivisions - 1));
            const unsigned int firstVertex = segment * 4;
            const NiPoint3& second = apVerts[firstVertex + 1];
            const NiPoint3& first = apVerts[firstVertex];
            NiPoint3 sum = { first.x + second.x, first.y + second.y, first.z + second.z };
            NiPoint3 midpoint;
            midpoint.y = sum.y * 0.5f;
            midpoint.z = sum.z * 0.5f;
            midpoint.x = sum.x * 0.5f;
            arPoint.y = midpoint.y;
            arPoint.z = midpoint.z;
            arPoint.x = midpoint.x;
        }
    }
}
