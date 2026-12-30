// Functions of gamebryo/corelibs/nimain/NiAdditionalGeometryData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiRefObject.h"
#include <new>
#include "MemoryManager.h"
#include "NiObject.h"

// @f4 0x141bd91b0  gamebryo/corelibs/nimain/NiAdditionalGeometryData.cpp:929
namespace ns_NiAdditionalGeometryData_CreateObject {
// The game's heap.  src: PC_PDB_2019 (class name)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: PC_PDB_2019 0x141b0f450
    static void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
    // MemoryManager::Allocate  // src: PC_PDB_2019 0x141b0efd0
    void* Allocate(size_t size, uint32_t alignment, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager MemoryManager_Instance_cbuffer;
// Its init state (2 when ready).  src: reasoned
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager::MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

// The thread's current memory context (which pool new allocations are counted against).  src: reasoned
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for its lifetime.  src: reasoned
struct MemoryContextScope {
    explicit MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }
    uint32_t saved;
};

// The base of Gamebryo's streamable objects: a vtable and a reference count.  src: RTTI
class NiObject {
public:
    virtual ~NiObject();
protected:
    // NiObject::NiObject  // src: PC_PDB_2019 0x141b94ee0
    NiObject();
    uint32_t refCount;
};

// src: RTTI
class NiAdditionalGeometryData : public NiObject {
public:
    NiAdditionalGeometryData() { DataBlock_m_uiDataBlockSize = 0; DataBlock_m_pucDataBlock = 0; field030 = 0; DataBlock_m_bIsTempData = 0; field010 = 0; m_pkDataStreamEntries = 0; }
    static NiObject* CreateObject();

    void* field010;  // src: reasoned (+0x10)
    void* m_pkDataStreamEntries;  // src: reasoned (+0x18)
    uint32_t DataBlock_m_uiDataBlockSize;  // src: reasoned (+0x20)
    uint32_t unk024;  // src: reasoned (not set by the constructor)
    void* DataBlock_m_pucDataBlock;  // src: reasoned (+0x28)
    uint16_t field030;  // src: reasoned (+0x30)
    uint8_t DataBlock_m_bIsTempData;  // src: reasoned (+0x32)
    uint8_t unk033;  // src: reasoned (not set by the constructor)
    uint32_t unk034;  // src: reasoned (not set by the constructor)
};

// Makes an empty object for the stream loader.  src: PC_PDB_2019 0x141bd91b0
NiObject* NiAdditionalGeometryData::CreateObject()
{
    MemoryContextScope context(0x3B);
    void* memory = GetMemoryManager().Allocate(sizeof(NiAdditionalGeometryData), 0, false);
    if (memory) {
        return new (memory) NiAdditionalGeometryData;
    }
    return 0;
}
}   // namespace ns_NiAdditionalGeometryData_CreateObject

// @f4 0x141bd94d0  gamebryo/corelibs/nimain/NiAdditionalGeometryData.cpp:833
namespace ns_NiAdditionalGeometryData_SetDataStreamCount {
extern "C" char MemoryManager_Instance_cbuffer[];
extern "C" unsigned int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(char* buffer, unsigned int* initFence);

inline MemoryManager& GeometryMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
}



class NiAdditionalGeometryData : public NiObject
{
public:
    void SetDataStreamCount(unsigned int uiCount);

private:
    class NiAGDDataStream
    {
    public:
        NiAGDDataStream()
        {
            // Q14: Clear the descriptor before setting its default access value.
            m_ucStreamType = 0;
            memset(&m_ucAccess, 0, sizeof(m_ucAccess));
            m_ucComponentCount = 0;
            m_ucDataBlock = 0;
            m_uiStride = m_uiOffset = 0;
            m_ucAccess = 2;
        }

        static void* operator new[](size_t size)
        {
            return GeometryMemoryManager().Allocate(size, 0, false);
        }

        static void operator delete[](void* memory)
        {
            GeometryMemoryManager().Deallocate(memory, false);
        }

    private:
        unsigned char m_ucAccess;
        unsigned char m_ucStreamType;
        unsigned char m_ucComponentCount;
        unsigned char m_ucDataBlock;
        unsigned int m_uiStride;
        unsigned int m_uiOffset;
    };

    unsigned int m_uiRevID;
    unsigned short m_usVertexCount;
    unsigned char m_uiDataStreamCount;
    bool bIsBSPackedAGD;
    NiAGDDataStream* m_pkDataStreamEntries;
};

// src: PC_PDB_2019 0x141bd94d0
void NiAdditionalGeometryData::SetDataStreamCount(unsigned int uiCount)
{
    NiAGDDataStream* oldEntries = m_pkDataStreamEntries;
    m_pkDataStreamEntries = new NiAGDDataStream[uiCount];
    if (oldEntries)
    {
        memcpy(m_pkDataStreamEntries, oldEntries, m_uiDataStreamCount * sizeof(NiAGDDataStream));
        delete[] oldEntries;
    }
    m_uiDataStreamCount = static_cast<unsigned char>(uiCount);
}
}   // namespace ns_NiAdditionalGeometryData_SetDataStreamCount
