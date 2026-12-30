// Functions of Havok/common/serialize/packfile/binary/hkPackfileHeader in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "types/hkStreamReader.h"

// @f4 0x1417f4bf0  Havok/common/serialize/packfile/binary/hkPackfileHeader.cpp:40
// src: PC_PDB_2019 0x1417f4bf0 (declaration types; members are read and written at byte offsets)

uint8_t* hkPackfileHeader_getSectionHeader(uint8_t* self, uint8_t* packfileData, int32_t i)
{
    uint32_t v0;
    uint32_t v1;
    uint32_t v2;
    if ((*(uint32_t*)(packfileData + 0x14) == 0)) {
        return (uint8_t*)0;
    } else {
        if (((int32_t)*(uint32_t*)(packfileData + 0xc) > 9)) {
            if (((int32_t)*(uint32_t*)(packfileData + 0xc) <= 0xb)) {
                v0 = (uint32_t)*(uint16_t*)(packfileData + 0x3e);
            } else {
                v0 = 0;
            }
            v1 = v0;
        } else {
            v1 = 0;
        }
        if (((int32_t)*(uint32_t*)(packfileData + 0xc) <= 0xa)) {
            v2 = 0x30;
        } else {
            v2 = ((*(uint32_t*)(packfileData + 0xc) == 0xb) ? 0x40 : 0);
        }
        return (uint8_t*)((((uint64_t)(int64_t)((int32_t)v2 * i) + (uint64_t)0x40) + (uint64_t)packfileData) + (uint64_t)(int64_t)(int32_t)v1);
    }
}

// @f4 0x1417f4c50  Havok/common/serialize/packfile/binary/hkPackfileHeader.cpp:90
void hkPackfileHeader_getSectionHeader();

void hkPackfileHeader_getSectionHeader_2(void)
{
    hkPackfileHeader_getSectionHeader();
    return;
}

// @f4 0x1417f4c60  Havok/common/serialize/packfile/binary/hkPackfileHeader.cpp:95
namespace ns_hkPackfileHeader_readPredicates {

class hkPackfileHeader
{
public:
    int m_magic[2];
    int m_userTag;
    int m_fileVersion;
    unsigned char m_layoutRules[4];
    int m_numSections;
    int m_contentsSectionIndex;
    int m_contentsSectionOffset;
    int m_contentsClassNameSectionIndex;
    int m_contentsClassNameSectionOffset;
    char m_contentsVersion[16];
    int m_flags;
    unsigned short m_maxpredicate;
    unsigned short m_predicateArraySizePlusPadding;

    hkResult readPredicates(hkStreamReader* stream, hkArray<unsigned short, hkContainerHeapAllocator>& predicates) const;
};

// src: PC_PDB_2019 0x1417f4c60
hkResult hkPackfileHeader::readPredicates(hkStreamReader* stream, hkArray<unsigned short, hkContainerHeapAllocator>& predicates) const
{
    if (m_fileVersion >= 10)
    {
        if (m_predicateArraySizePlusPadding)
        {
            int maxPredicates = m_predicateArraySizePlusPadding / 2;
            predicates.reserve(maxPredicates);
            unsigned short* buf = predicates.begin();
            stream->read(buf, m_predicateArraySizePlusPadding);

            int count = 0;
            while (count < maxPredicates && buf[count] != 0)
            {
                count++;
            }
            predicates.setSize(count);
        }
        return HK_SUCCESS;
    }
    return HK_FAILURE;
}
}   // namespace ns_hkPackfileHeader_readPredicates

// @f4 0x1417f4d90  Havok/common/serialize/packfile/binary/hkPackfileHeader.cpp:17
namespace ns_hkPackfileHeader_readHeader {
void hkString_memSet(void* dst, int value, int numBytes);  // fills numBytes bytes of dst with value


class hkPackfileHeader
{
public:
    hkPackfileHeader()
    {
        hkString_memSet(this, -1, sizeof(*this));
        m_magic[0] = 0x57e0e057;
        m_magic[1] = 0x10c0c010;
        m_contentsVersion[0] = 0;
        m_flags = 0;
    }

    static hkResult readHeader(hkStreamReader* stream, hkPackfileHeader& out);

    hkInt32 m_magic[2];
    hkInt32 m_userTag;
    hkInt32 m_fileVersion;
    hkUint8 m_layoutRules[4];
    hkInt32 m_numSections;
    hkInt32 m_contentsSectionIndex;
    hkInt32 m_contentsSectionOffset;
    hkInt32 m_contentsClassNameSectionIndex;
    hkInt32 m_contentsClassNameSectionOffset;
    char m_contentsVersion[16];
    hkInt32 m_flags;
    hkUint16 m_maxpredicate;
    hkUint16 m_predicateArraySizePlusPadding;
};

// Reads a packfile header and checks its magic; old 2013.2 files get their predicate fields cleared.
// src: PC_PDB_2019 0x1417f4d90
hkResult hkPackfileHeader::readHeader(hkStreamReader* stream, hkPackfileHeader& out)
{
    if (stream->read(&out, sizeof(hkPackfileHeader)) < (int)sizeof(hkPackfileHeader))
    {
        return HK_FAILURE;
    }
    hkPackfileHeader validHeader;
    if (out.m_magic[0] != validHeader.m_magic[0] || out.m_magic[1] != validHeader.m_magic[1])
    {
        return HK_FAILURE;
    }
    if (hkString::strNcmp(out.m_contentsVersion, "hk_2013.2", 9) == 0 && out.m_fileVersion == 11 &&
        out.m_predicateArraySizePlusPadding == 0xffff && out.m_maxpredicate == 0xffff)
    {
        out.m_maxpredicate = 0;
        out.m_predicateArraySizePlusPadding = 0;
    }
    return HK_SUCCESS;
}
}   // namespace ns_hkPackfileHeader_readHeader
