#include "f4_common.h"
#include <functional>
#include <memory>
#include "shared/DynamicMemoryManagementPol.h"
#include "shared/BSStorage.h"

extern char MemoryManager_Instance_cbuffer[];          // the memory manager's storage
extern unsigned int MemoryManager_Instance_uiinitFence;    // its initialisation fence

// src: PC_PDB_2019 (MemoryManager)
class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return *(MemoryManager*)MemoryManager_Instance_cbuffer;
    }

    void Deallocate(void* apMemory, bool abAligned);

protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apFence);
};

// The game's array delete goes to the memory manager.
inline void operator delete[](void* apMemory)
{
    MemoryManager::GetSingleton().Deallocate(apMemory, false);
}


// src: PC_PDB_2019 (BSStringT<char, -1, DynamicMemoryManagementPol>, reduced)
template <class CharT, int MaxLen, class MemoryPolicy>
class BSStringT
{
public:
    ~BSStringT()
    {
        CharT* pOld = pString;
        if (pOld)
        {
            MemoryManager::GetSingleton().Deallocate(pOld, false);
            pString = 0;
        }
    }

    CharT* pString;         // 00
    unsigned short sLen;    // 08
    unsigned short sMaxLen; // 0a
};


namespace BSPlatform
{
enum BNetResult
{
};

// src: PC_PDB_2019 (BSPlatform::BSAsyncRequestBase, reduced: its destructor is not inlined here)
class BSAsyncRequestBase
{
public:
    virtual ~BSAsyncRequestBase();

    void* kObserver[5];         // 08 bnet::_impl::Observer<Observable<AsyncOperation, BNetError>>
    const char* sName;          // 30 BSFixedString
    uint64_t uiRequestID;       // 38
};

// src: PC_PDB_2019 (BSPlatform::BSAsyncRequest<Callback>)
template <class Callback>
class BSAsyncRequest : public BSAsyncRequestBase
{
public:
    virtual ~BSAsyncRequest();

    Callback kCallback;         // 40
};

// src: PC_PDB_2019 (BSPlatform::BSDownloadRequest)
class __declspec(novtable) BSDownloadRequest : public BSAsyncRequest<std::function<void(BNetResult, unsigned __int64, const char*)> >
{
public:
    virtual ~BSDownloadRequest();

    std::unique_ptr<unsigned char[]> upBuffer;                       // 60
    unsigned __int64 uiBufferSize;                                   // 68
    unsigned __int64 uiDownloadSize;                                 // 70
    std::unique_ptr<BSStorage> upStorageOut;                         // 78
    BSStringT<char, -1, DynamicMemoryManagementPol> sFileName;       // 80
};

// src: PC_PDB_2019 0x1425e6610
BSDownloadRequest::~BSDownloadRequest()
{
}
}   // namespace BSPlatform
