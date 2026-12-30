#include "hkPlanarPrelude.h"
#include "havok_base.h"

// src: PC_PDB_2019 0x14175cee0
hkBool32 hkStringBuf::replace(const char *from, const char *to, ReplaceType rtype) {
    const int fromLength = hkString::strLen(from);
    const int toLength = hkString::strLen(to);
    hkBool32 replaced = false;
    if (toLength > fromLength) {
        hkStringBuf tmpStr(*this);
        clear();
        int copied = 0;
        int pos = tmpStr.indexOf(from);
        while (pos >= 0) {
            replaced = true;
            append(tmpStr.cString() + copied, pos - copied);
            append(to, toLength);
            copied = pos + fromLength;
            if (rtype == REPLACE_ONE)
                break;
            pos = tmpStr.indexOf(from, copied);
        }
        append(tmpStr.cString() + copied, tmpStr.getLength() - copied);
    } else {
        char *buffer = m_string.begin();
        int read = 0;
        int written = 0;
        int pos = indexOf(from);
        while (pos != -1) {
            while (read < pos)
                buffer[written++] = buffer[read++];
            for (int i = 0; i < toLength; ++i)
                buffer[written++] = to[i];
            read += fromLength;
            if (rtype == REPLACE_ONE)
                break;
            pos = indexOf(from, pos + fromLength);
        }
        while (read < getLength())
            buffer[written++] = buffer[read++];
        buffer[written] = 0;
        setLength(written);
    }
    return replaced;
}
