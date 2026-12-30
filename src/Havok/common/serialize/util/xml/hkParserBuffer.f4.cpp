// Functions of Havok/common/serialize/util/xml/hkParserBuffer in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <intrin.h>
#include "types/hkStreamReader.h"

// @f4 0x141941900  Havok/common/serialize/util/xml/hkParserBuffer.cpp:13
#pragma push_macro("HK_FORCE_INLINE")
namespace ns_hkParserBuffer_ctor {
// src: PC_PDB_2019 0x141941900

#define HK_FORCE_INLINE __forceinline

typedef unsigned short hkUint16;
typedef unsigned int hkUint32;



class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
};

// hkContainerHeapAllocator::s_alloc
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;







class hkParserBuffer : public hkReferencedObject {
public:
    hkParserBuffer(hkStreamReader* reader);
    virtual ~hkParserBuffer();

    int m_bufferStart;
    int m_lexemeStart;
    char* m_pos;
    hkArray<char, hkContainerHeapAllocator> m_buffer;
    hkStreamReader* m_reader;
    int m_row;
    int m_col;
};

hkParserBuffer::hkParserBuffer(hkStreamReader* reader) : m_reader(reader)
{
    m_reader->addReference();
    m_buffer.setSize(1);
    m_buffer[0] = 0;
    m_buffer.setSizeUnchecked(0);
    m_pos = m_buffer.begin();
    m_bufferStart = 0;
    m_lexemeStart = 0;
    m_row = 0;
    m_col = 0;
}
}   // namespace ns_hkParserBuffer_ctor
#pragma pop_macro("HK_FORCE_INLINE")
