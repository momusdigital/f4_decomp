// Functions of bscore/BSCRC32 in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <new>
#include <cctype>
#include <ctype.h>
#include <cstdint>
#include <windows.h>
#include <stdint.h>
#include <string.h>

// @f4 0x141b10450  bscore/BSCRC32.cpp:19
namespace ns_BSCRC32_GetCRCTable {
extern void* uiCRCTable[];

void BSCRC32_GetCRCTable(void** apCRCTable)
{
	*apCRCTable = uiCRCTable;
}
}   // namespace ns_BSCRC32_GetCRCTable

// @f4 0x141b10470  bscore/BSCRC32.cpp:71
namespace ns_BSCRC32_GenerateCRC_char_ForceCaseMode {
extern "C" const unsigned int uiCRCTable[256];

// src: PC_PDB_2019 0x141b10470
namespace BSCRC32
{
enum ForceCaseMode
{
    FORCE_CASE_NONE = 0,
    FORCE_CASE_LOWER = 1,
    FORCE_CASE_UPPER = 2
};

unsigned int GenerateCRC(unsigned int& aiCRC, const char* __restrict apString, ForceCaseMode eForceCase, unsigned int aInitialValue)
{
    unsigned int len = 0;
    unsigned int crc = aInitialValue;

    if (apString)
    {
        int c;
        switch (eForceCase)
        {
        case FORCE_CASE_LOWER:
            while ((c = *apString) != 0)
            {
                ++apString;
                int ch = tolower(c);
                ++len;
                crc = uiCRCTable[(ch ^ crc) & 0xff] ^ (crc >> 8);
            }
            break;
        case FORCE_CASE_UPPER:
            while ((c = *apString) != 0)
            {
                ++apString;
                int ch = toupper(c);
                ++len;
                crc = uiCRCTable[(ch ^ crc) & 0xff] ^ (crc >> 8);
            }
            break;
        default:
            while ((c = *apString) != 0)
            {
                ++apString;
                ++len;
                crc = uiCRCTable[(c ^ crc) & 0xff] ^ (crc >> 8);
            }
            break;
        }
    }

    aiCRC = crc;
    return len;
}
}
}   // namespace ns_BSCRC32_GenerateCRC_char_ForceCaseMode

// @f4 0x141b10580  bscore/BSCRC32.cpp:122
namespace ns_BSCRC32_GenerateCRC_char_uint64_ForceCaseMode {
extern "C" unsigned int uiCRCTable[256];   // uiCRCTable

namespace BSCRC32 {
enum ForceCaseMode {
    kForceCaseNone = 0,
    kForceCaseLower = 1,
    kForceCaseUpper = 2
};

unsigned int GenerateCRC(unsigned int& aiCRC, const char* __restrict apString, unsigned __int64 auiNBytes,
                         ForceCaseMode eForceCase, unsigned int aInitialValue);

// src: PC_PDB_2019 0x141b10580
unsigned int GenerateCRC(unsigned int& aiCRC, const char* __restrict apString, unsigned __int64 auiNBytes,
                         ForceCaseMode eForceCase, unsigned int aInitialValue)
{
    unsigned int uiCRC = aInitialValue;
    unsigned int uiCount = 0;
    switch (eForceCase) {
    case kForceCaseLower:
        while (auiNBytes) {
            --auiNBytes;
            int c = *apString++;
            if (!c)
                break;
            c = tolower(c);
            ++uiCount;
            uiCRC = uiCRCTable[(c ^ uiCRC) & 0xFF] ^ (uiCRC >> 8);
        }
        break;
    case kForceCaseUpper:
        while (auiNBytes) {
            --auiNBytes;
            int c = *apString++;
            if (!c)
                break;
            c = toupper(c);
            ++uiCount;
            uiCRC = uiCRCTable[(c ^ uiCRC) & 0xFF] ^ (uiCRC >> 8);
        }
        break;
    default:
        while (auiNBytes) {
            --auiNBytes;
            int c = *apString++;
            if (!c)
                break;
            ++uiCount;
            uiCRC = uiCRCTable[(c ^ uiCRC) & 0xFF] ^ (uiCRC >> 8);
        }
        break;
    }
    aiCRC = uiCRC;
    return uiCount;
}
}  // namespace BSCRC32
}   // namespace ns_BSCRC32_GenerateCRC_char_uint64_ForceCaseMode

// @f4 0x141b106b0  bscore/BSCRC32.cpp:170
namespace ns_BSCRC32_GenerateCRC_char_uint64 {
extern unsigned int uiCRCTable[];
namespace BSCRC32 {
    unsigned int GenerateCRC(unsigned int&,const char*,uint64_t,const char*,unsigned int);
}
// src: PC_PDB_2019 0x141b106b0
unsigned int BSCRC32::GenerateCRC(unsigned int& aiCRC,const char* apString,uint64_t auiNBytes,const char* apRemappingTable,unsigned int aInitialValue) {
    unsigned int count=0;
    unsigned int currentCRC=aInitialValue;
    if(auiNBytes) {
        do {
            unsigned int mapped=apRemappingTable[*apString];
            --auiNBytes;
            ++apString;
            if(mapped==0) break;
            unsigned int shifted=currentCRC>>8;
            size_t tableIndex=mapped;
            tableIndex^=currentCRC;
            ++count;
            currentCRC=uiCRCTable[tableIndex & 0xff]^shifted;
        } while(auiNBytes);
    }
    aiCRC=currentCRC;
    return count;
}
}   // namespace ns_BSCRC32_GenerateCRC_char_uint64

// @f4 0x141b10740  bscore/BSCRC32.cpp:192
namespace ns_BSCRC32_GenerateCRC {
extern const unsigned int uiCRCTable[256];   // uiCRCTable

// src: PC_PDB_2019
class BSCRC32 {
public:
    static void GenerateCRC(unsigned int& aiCRC, const void* apData, unsigned int aiByteCount, unsigned int aInitialValue);
};

// src: PC_PDB_2019 0x141b10740
void BSCRC32::GenerateCRC(unsigned int& aiCRC, const void* apData, unsigned int aiByteCount, unsigned int aInitialValue)
{
    const char* data = static_cast<const char*>(apData);
    unsigned int crc = aInitialValue;
    while (aiByteCount--) {
        char byte = *data++;
        crc = uiCRCTable[(crc ^ byte) & 0xff] ^ (crc >> 8);
    }
    aiCRC = crc;
}
}   // namespace ns_BSCRC32_GenerateCRC

// @f4 0x141b107a0  bscore/BSCRC32.cpp:210
// src: PC_PDB_2019 0x141b107a0

extern "C" extern const uint32_t uiCRCTable[];

void BSCRC32_GenerateCRC_2(uint32_t& out, uint32_t val, uint32_t seed) {
    uint32_t c = seed;
    for (int i = 0; i < 4; ++i) {
        c = uiCRCTable[(c ^ val) & 0xff] ^ (c >> 8);
        val >>= 8;
    }
    out = c;
}

// @f4 0x141b10830  bscore/BSCRC32.cpp:229
namespace ns_BSCRC32_GenerateCRC_uint64 {
namespace BSCRC32 {
extern const uint32_t uiCRCTable[256];   // uiCRCTable
void GenerateCRC(unsigned int& aiCRC, unsigned __int64 auiData, unsigned int aInitialValue);
}

// src: PC_PDB_2019 0x141b10830
// CRC-32 of the eight bytes of a 64-bit value, continuing from aInitialValue.
void BSCRC32::GenerateCRC(unsigned int& aiCRC, unsigned __int64 auiData, unsigned int aInitialValue)
{
    uint64_t crc = aInitialValue;
    for (int i = 0; i < 7; ++i) {
        crc = uiCRCTable[(crc ^ auiData) & 0xff] ^ (crc >> 8);
        auiData >>= 8;
    }
    uint32_t index = static_cast<uint32_t>((crc ^ auiData) & 0xff);
    aiCRC = uiCRCTable[index] ^ static_cast<uint32_t>(crc >> 8);
}
}   // namespace ns_BSCRC32_GenerateCRC_uint64
