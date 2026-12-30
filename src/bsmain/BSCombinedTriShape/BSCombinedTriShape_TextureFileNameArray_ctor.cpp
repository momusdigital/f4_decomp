#include "f4_common.h"
#include "MemoryManager.h"


extern "C" MemoryManager MemoryManager_Instance_cbuffer;
extern "C" int MemoryManager_Instance_uiinitFence;
extern "C" void MemoryManager_UpdateInitState(void* apManager, int* apiState);

// The engine's array allocation front end (inlined into its callers).
// src: PC_PDB_2019 0x1400030f0 (operator new[])
inline void* operator new[](size_t auiSize)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer.Allocate(auiSize, 0, false);
}

// src: PC_PDB_2019 (BSFixedString), 8 bytes
class BSFixedString {
public:
    BSFixedString() throw();
    ~BSFixedString() throw();

    void* pData;        // +0x00
};

// src: PC_PDB_2019 (BSIntrusiveRefCounted)
class BSIntrusiveRefCounted {
public:
    BSIntrusiveRefCounted() : m_uiRefCount(0) {}

    uint32_t m_uiRefCount;      // +0x00
    uint32_t m_pad04;           // +0x04
};

class BSCombinedTriShape {
public:
    // src: PC_PDB_2019 (BSCombinedTriShape::TextureFileNameArray), 16 bytes
    class TextureFileNameArray : public BSIntrusiveRefCounted {
    public:
        TextureFileNameArray(unsigned int auiCount);

    private:
        BSFixedString* pData;       // +0x08
    };
};

// The element array carries the compiler's array-new cookie (the element count
// at block[0]) because BSFixedString has a destructor.
// src: PC_PDB_2019 0x141d01550
BSCombinedTriShape::TextureFileNameArray::TextureFileNameArray(unsigned int auiCount)
{
    pData = new BSFixedString[auiCount];
}
