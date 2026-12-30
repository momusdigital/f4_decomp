#include "f4_common.h"

namespace Scaleform
{
    typedef unsigned __int64 UInt64;

    namespace Alg { namespace ByteUtil
    {
        inline UInt64 SwapOrder(UInt64 v)
        {
            return (v >> 56) |
                   ((v & UInt64(0x00FF000000000000ULL)) >> 40) |
                   ((v & UInt64(0x0000FF0000000000ULL)) >> 24) |
                   ((v & UInt64(0x000000FF00000000ULL)) >> 8) |
                   ((v & UInt64(0x00000000FF000000ULL)) << 8) |
                   ((v & UInt64(0x0000000000FF0000ULL)) << 24) |
                   ((v & UInt64(0x000000000000FF00ULL)) << 40) |
                   (v << 56);
        }

        // src: PC_PDB_2019 0x1422a4a70
        double SwapOrder(double p)
        {
            union
            {
                double d;
                UInt64 v;
            } u;
            u.d = p;
            u.v = SwapOrder(u.v);
            return u.d;
        }
    } }
}
