#include "f4_common.h"
#include "Setting.h"
#include <string>

namespace BSResource { class Stream; }
namespace BSFaceGenDB { namespace FG { class CoordData; } }

struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class Base>
class BSTSmartPointer {
public:
    const BSTSmartPointer& operator=(T* apRhs);

    T* pPtr;
};

// Files the allocations made while it lives under one memory context (reasoned name).
class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }

    uint32_t uiPrevious;
};

extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;

class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }

    void Deallocate(void* apMemory, bool abAligned);

protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apFence);
};

// The game's global delete hands the block back to the memory manager.
inline void operator delete(void* apMemory) throw()
{
    MemoryManager::GetSingleton().Deallocate(apMemory, false);
}

// BSFaceGenDB::`anonymous namespace'::CreateData<CoordData> (name not bound in the symbols).
BSFaceGenDB::FG::CoordData* BSFaceGenDB_CreateData_BSFaceGenDB_FG_CoordData(BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount>& arspStream, const char* apNameText, std::string& arMagic);

namespace BSFaceGenDB {
namespace FG {
struct DBTraits {
    static void Create(BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount>& arspStream, char const* apNameText, bool, BSTSmartPointer<BSFaceGenDB::FG::CoordData, BSTSmartPointerIntrusiveRefCount>& arspCoordData);
};

// src: PC_PDB_2019 0x14066bfa0
void DBTraits::Create(BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount>& arspStream, char const* apNameText, bool, BSTSmartPointer<BSFaceGenDB::FG::CoordData, BSTSmartPointerIntrusiveRefCount>& arspCoordData)
{
    MemoryContextScope kContext(0x4f);
    std::string kMagic("FRFG0001");
    arspCoordData = BSFaceGenDB_CreateData_BSFaceGenDB_FG_CoordData(arspStream, apNameText, kMagic);
}
}
}
