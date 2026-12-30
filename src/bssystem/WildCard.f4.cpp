// Functions of bssystem/WildCard in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <string.h>

// @f4 0x141b46780  bssystem/WildCard.cpp:197
namespace ns_WildCard_MatchAll {
// src: PC_PDB_2019 (class name)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t GetSize() const { return size; }
    const T& operator[](uint32_t index) const { return static_cast<const T*>(this->data)[index]; }
};

// src: PC_PDB_2019 (class name)
class MemoryManager {
public:
    // Scratch memory released when the buffer goes out of scope.  src: PC_PDB_2019 (class name)
    class AutoScrapBuffer {
    public:
        AutoScrapBuffer(uint64_t size, uint64_t alignment);
        ~AutoScrapBuffer();

        void* GetPtr() const { return pData; }

        void* pData;
    };
};

// src: PC_PDB_2019 (namespace name)
namespace WildCard {
    bool MatchAny(const char* apString, const char* apPattern, unsigned int aFlags);
    bool MatchAll(const BSTArray<const char*, BSTArrayHeapAllocator>& arStringArray, const char* apPattern, unsigned int aFlags);
}

// Splits the pattern at '&' and requires every part to match at least one string.
// src: PC_PDB_2019 0x141b46780
bool WildCard::MatchAll(const BSTArray<const char*, BSTArrayHeapAllocator>& arStringArray, const char* apPattern, unsigned int aFlags)
{
    bool bFail = false;
    MemoryManager::AutoScrapBuffer buffer(strlen(apPattern) + 1, 8);
    char* pPart = static_cast<char*>(buffer.GetPtr());
    pPart[0] = '\0';
    unsigned int uiLength = 0;

    while (apPattern && *apPattern && !bFail) {
        if (*apPattern == '&') {
            bool bMatch = false;
            for (unsigned int i = 0; !bMatch && i < arStringArray.GetSize(); ++i) {
                bMatch = MatchAny(arStringArray[i], pPart, aFlags);
            }
            bFail = !bMatch;
            pPart[0] = '\0';
            uiLength = 0;
            ++apPattern;
        } else {
            pPart[uiLength++] = *apPattern;
            pPart[uiLength] = '\0';
            ++apPattern;
            if (!*apPattern) {
                bool bMatch = false;
                for (unsigned int i = 0; !bMatch && i < arStringArray.GetSize(); ++i) {
                    bMatch = MatchAny(arStringArray[i], pPart, aFlags);
                }
                bFail = !bMatch;
            }
        }
    }
    return !bFail;
}
}   // namespace ns_WildCard_MatchAll

// @f4 0x141b46ab0  bssystem/WildCard.cpp:297
namespace ns_WildCard_Match {
class MemoryManager {
public:
    class AutoScrapBuffer {
    public:
        AutoScrapBuffer(size_t size, size_t alignment);
        ~AutoScrapBuffer();
        void* pBuffer; // Name inferred: the constructor stores the scrap heap allocation here.
    };
};

namespace WildCard {
void MakeString(char* dest, const char* source, size_t size, unsigned int flags);
int RecMatch(const char* string, const char* pattern, unsigned int flags);

// src: PC_PDB_2019 0x141b46ab0
bool Match(const char* apString, const char* apPattern, unsigned int aFlags)
{
    const size_t stringSize = strlen(apString) + 1;
    const size_t patternSize = strlen(apPattern) + 1;
    MemoryManager::AutoScrapBuffer buffer(stringSize + patternSize, 8);
    char* string = static_cast<char*>(buffer.pBuffer);
    char* pattern = string + stringSize;
    MakeString(string, apString, stringSize, aFlags);
    MakeString(pattern, apPattern, patternSize, aFlags);
    return RecMatch(string, pattern, aFlags) == 1;
}
}
}   // namespace ns_WildCard_Match
