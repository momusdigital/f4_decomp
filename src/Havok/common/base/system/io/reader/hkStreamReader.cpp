// Functions of Havok/common/base/system/io/reader/hkStreamReader in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "types/hkStreamReader.h"

// @f4 0x1416dcf50  Havok/common/base/system/io/reader/hkStreamReader.cpp:12

int hkStreamReader::skip(int nbytes)
{
    int remaining = nbytes;
    if (nbytes != 0)
    {
        uint8_t buf[0x200];
        while (remaining != 0)
        {
            int chunk = remaining;
            if (chunk > 0x200)
                chunk = 0x200;
            int read = this->read(buf, chunk);
            if (read == 0)
                break;
            remaining -= read;
        }
    }
    return nbytes - remaining;
}

// @f4 0x1416dcfd0  Havok/common/base/system/io/reader/hkStreamReader.cpp:29
int hkStreamReader_peek()
{
    return 0;
}
