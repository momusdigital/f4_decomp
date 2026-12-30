// Functions of Havok/geometry/internal/datastructures/statictree/hkcdStaticTree in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141802fb0  Havok/geometry/internal/datastructures/statictree/hkcdStaticTree.cpp:17
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
// src: rebuilt from the listing and PDB layouts (no SDK source for hkcdStaticTree::Codec3Axis is on disk)
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS
#endif

namespace hkcdStaticTree {
    struct Codec3Axis
    {
        static void pack(hkAabb const & parent, hkAabb const & child, hkcdStaticTree::Codec3Axis & nodeOut);
        static void unpack(hkAabb const & parent, hkcdStaticTree::Codec3Axis const & child, hkAabb & aabbOut);
        unsigned char m_xyz[3];
    };
}

void hkcdStaticTree::Codec3Axis::pack(hkAabb const & parent, hkAabb const & child, hkcdStaticTree::Codec3Axis & nodeOut)
{
    nodeOut.m_xyz[0] = 0;
    nodeOut.m_xyz[1] = 0;
    nodeOut.m_xyz[2] = 0;
    for (int i = 0; i < 3; i++)
    {
        while ((nodeOut.m_xyz[i] & 0xf0) < 0xf0)
        {
            const unsigned char base = nodeOut.m_xyz[i];
            nodeOut.m_xyz[i] = base + 0x10;
            hkAabb unpacked;
            unpack(parent, nodeOut, unpacked);
            if (!(*(const float*)((const char*)&child.m_min + i*4) >= *(const float*)((const char*)&unpacked.m_min + i*4)))
            {
                nodeOut.m_xyz[i] = base;
                break;
            }
        }
        while ((nodeOut.m_xyz[i] & 0xf) < 0xf)
        {
            const unsigned char base = nodeOut.m_xyz[i];
            nodeOut.m_xyz[i] = base + 1;
            hkAabb unpacked;
            unpack(parent, nodeOut, unpacked);
            if (*(const float*)((const char*)&child.m_max + i*4) > *(const float*)((const char*)&unpacked.m_max + i*4))
            {
                nodeOut.m_xyz[i] = base;
                break;
            }
        }
    }
}
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
