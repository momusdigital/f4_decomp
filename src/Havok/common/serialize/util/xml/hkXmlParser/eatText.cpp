#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "types/hkStreamReader.h"


// Compiled out of line in the game (its unit inlines only marked functions).
template <>
void hkArrayBase<char>::_insertAt(hkMemoryAllocator& alloc, int index, const char* p, int numtoinsert);

// src: PC_PDB_2019 0x141944fc0
// Appends the text up to the next '<' to text, refilling buf from the stream as it is used up.
void eatText(char* buf, int bufSize, int bufCapacity, hkStreamReader* sb, hkArray<char>& text)
{
    int count = 0;
    for (;;)
    {
        for (int i = 0; i < bufSize; ++i)
        {
            if (buf[i] == '<')
                break;
            ++count;
        }
        text._insertAt(hkContainerHeapAllocator::s_alloc, text.getSize(), buf, count);
        if (count == bufSize)
        {
            sb->skip(bufSize);
            bufSize = sb->peek(buf, bufCapacity);
            if (bufSize == 0)
                return;
            count = 0;
        }
        else
        {
            sb->skip(count);
            return;
        }
    }
}
