#include "f4_common.h"
#include "Setting.h"
#include <string>
#include <stdio.h>
#include "types/FutBinaryFileC.h"

extern char MemoryManager_Instance_cbuffer[];          // cbuffer
extern unsigned int MemoryManager_Instance_uiinitFence;    // uiinitFence

class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }
    void* Allocate(size_t uiSize, unsigned int uiAlignment, bool bAligned);
    void Deallocate(void* pMemory, bool bAligned);

protected:
    static void UpdateInitState(char* pBuffer, unsigned int* pFence);
};
enum MEM_CONTEXT
{
};

// Files the thread's allocations under one memory context while it lives.  src: PC_PDB_2019 0x1400078e0 (constructor)
class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT eContext, bool bUnknown, const char* pFile, int iLine)
        : eOldContext(static_cast<MEM_CONTEXT>(etMemContextS))
    {
        etMemContextS = eContext;
    }
    ~AutoMemContext() { etMemContextS = eOldContext; }

    MEM_CONTEXT eOldContext;
};

inline void operator delete(void* memory)
{
    MemoryManager::GetSingleton().Deallocate(memory, false);
}

namespace BSResource { class Stream; }
struct BSTSmartPointerIntrusiveRefCount;
template<class T, class Manager> class BSTSmartPointer;
typedef BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> StreamPtr;
class BSResourceNiBinaryStream;


class BSResourceFaceGenBinaryFile : public FutBinaryFileC
{
public:
    explicit BSResourceFaceGenBinaryFile(const std::string&);
    virtual ~BSResourceFaceGenBinaryFile() { close(); }
    virtual void close();
    bool openForRead(const std::string&, const StreamPtr&);
private:
    BSResourceNiBinaryStream* stream; // name inferred
};

namespace BSFaceGenDB {
namespace TRI {
    struct DBTraits { struct ArgsType; };
    class TriData
    {
    public:
        TriData(BSResourceFaceGenBinaryFile&, const char*, const DBTraits::ArgsType&);
    };
}

namespace {
// src: PC_PDB_2019 0x140672f10
TRI::TriData* CreateTRIData(StreamPtr& arspStream, const char* apNameText,
                            const std::string& arID, const TRI::DBTraits::ArgsType& arArgs)
{
    AutoMemContext context(static_cast<MEM_CONTEXT>(77), false, 0, 0);
    TRI::TriData* result = 0;
    BSResourceFaceGenBinaryFile facegenFile(arID);
    if (facegenFile.openForRead(apNameText, arspStream)) {
        void* memory = MemoryManager::GetSingleton().Allocate(96, 0, false);
        result = new (memory) TRI::TriData(facegenFile, apNameText, arArgs);
    }
    return result;
}
}
}
