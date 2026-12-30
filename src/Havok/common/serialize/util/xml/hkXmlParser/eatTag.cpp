#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "types/hkStreamReader.h"


// the array insertion of this translation unit is defined in the library, not expanded here
template<> void hkArrayBase<char>::_insertAt(hkMemoryAllocator& alloc, int i, const char* a, int numElems);

// src: PC_PDB_2019 0x141944f10
// hkXmlParser: consumes the stream up to and including the '>' that closes the current tag,
// appending the consumed text (without the '>') to tag when given; buf holds bufSize peeked bytes.
void eatTag(char* buf, int bufSize, int bufCapacity, hkStreamReader* sb, hkArray<char, hkContainerHeapAllocator>* tag)
{
    int count = 0;  // Q14: declared once outside the loop and reset below, so the reset shares the loop-top zero
    for (;;)
    {
        for (int i = 0; i < bufSize; ++i)
        {
            if (buf[i] == '>')
                break;
            ++count;
        }
        if (tag)
            tag->insertAt(tag->getSize(), buf, count);
        if (count == bufSize)
        {
            // no '>' in this buffer: consume all of it and peek the next chunk
            sb->skip(bufSize);
            bufSize = sb->peek(buf, bufCapacity);
            if (bufSize == 0)
                return;
            count = 0;  // Q14: reset at the end of the branch rather than at the loop top (loop layout)
        }
        else
        {
            sb->skip(count + 1);
            return;
        }
    }
}
