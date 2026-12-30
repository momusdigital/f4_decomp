// src: PC_PDB_2019 0x1426e4710
#include "f4_common.h"
#include "MemoryManager.h"
#include <stdlib.h>
#include <new>
#include "types/ScrapHeap.h"

extern __declspec(thread) uint32_t etMemContextS;

struct MemoryContextScope {
    MemoryContextScope(uint32_t c) : uiPrevious(etMemContextS) { etMemContextS = c; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }
    uint32_t uiPrevious;
};

namespace BSStorageDefs {
enum ErrorCode {
    kErrorCode_None = 0
};
}

// src: PC_PDB_2019 (class name)
class BSFixedString {
public:
    BSFixedString(const char* apString);
    ~BSFixedString();
    BSFixedString& operator=(const char* apString);
    BSFixedString& operator=(const BSFixedString& arOther);

    void* pData;
};


// src: PC_PDB_2019 (class name)
class BSStorage {
public:
    virtual ~BSStorage();
    virtual void GetSize();
    virtual void GetPosition();
    virtual void Seek();
    virtual BSStorageDefs::ErrorCode Read(uint64_t auiSize, void* apBuffer) const;

    template <class T>
    BSStorageDefs::ErrorCode ReadData(T& aData) const
    {
        T kTemp;
        BSStorageDefs::ErrorCode eResult = Read(sizeof(T), &kTemp);
        if (eResult == BSStorageDefs::kErrorCode_None) {
            aData = kTemp;
        }
        return eResult;
    }

    uint32_t uiRefCount;
    void* upStreamBuffer;
    bool UseStreamBuffer;
};

// The function-static empty string, its guard word, the "" literal and the atexit destructor thunk.
extern BSFixedString BSFixedString_QEmptyString_empty;
extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern const char str_empty[];
void atexit_BSFixedString_QEmptyString_empty();

namespace BSScript {
class ObjectBindPolicy {
public:
    static bool ReadString(const BSStorage& akStorage, BSFixedString& arsStr);
};

// src: PC_PDB_2019 0x1426e4710
bool ObjectBindPolicy::ReadString(const BSStorage& akStorage, BSFixedString& arsStr)
{
    unsigned short usLength = 0;
    bool bResult = akStorage.ReadData(usLength) == BSStorageDefs::kErrorCode_None;
    if (bResult && usLength) {
        MemoryContextScope kScope(0x16);
        char* pBuffer = (char*)MemoryManager::Instance().GetThreadScrapHeap()->Allocate(usLength + 1, 8);
        bResult = akStorage.Read(usLength, pBuffer) == BSStorageDefs::kErrorCode_None;
        pBuffer[usLength] = 0;
        arsStr = pBuffer;
        MemoryManager::Instance().GetThreadScrapHeap()->Deallocate(pBuffer);
    } else {
        if (!(BSFixedString_QEmptyString_local_static_guard & 1)) {
            BSFixedString_QEmptyString_local_static_guard |= 1;
            new (&BSFixedString_QEmptyString_empty) BSFixedString(str_empty);
            atexit(atexit_BSFixedString_QEmptyString_empty);
        }
        arsStr = BSFixedString_QEmptyString_empty;
    }
    return bResult;
}
}
