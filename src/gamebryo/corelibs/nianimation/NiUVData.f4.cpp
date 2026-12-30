// Functions of gamebryo/corelibs/nianimation/NiUVData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"
#include "types/NiFloatKey.h"

// @f4 0x141c475f0  gamebryo/corelibs/nianimation/NiUVData.cpp:260
namespace ns_NiUVData_CreateObject {
extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;

class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }

    void* Allocate(size_t size, unsigned int alignment, bool aligned);
protected:
    static void UpdateInitState(char* buffer, unsigned int* fence);
};

// Inferred name for the thread's allocation context guard.
class MemoryContextScope
{
public:
    explicit MemoryContextScope(uint32_t context) : previous(etMemContextS)
    {
        etMemContextS = context;
    }
    ~MemoryContextScope() { etMemContextS = previous; }
private:
    uint32_t previous;
};

class NiRefObject
{
public:
    virtual ~NiRefObject();
    static void* operator new(size_t size)
    {
        return MemoryManager::GetSingleton().Allocate(size, 0, false);
    }
private:
    unsigned int m_uiRefCount;
};

class NiObject : public NiRefObject
{
protected:
    NiObject();
};


class NiAnimationKey
{
public:
    enum KeyType { NOINTERP };
};

class NiUVData : public NiObject
{
public:
    static NiObject* CreateObject();
protected:
    NiUVData();
    unsigned int m_uiNumUOffsetKeys;
    NiFloatKey* m_pkUOffsetKeys;
    NiAnimationKey::KeyType m_eUOffsetType;
    unsigned int m_uiNumVOffsetKeys;
    NiFloatKey* m_pkVOffsetKeys;
    NiAnimationKey::KeyType m_eVOffsetType;
    unsigned int m_uiNumUTilingKeys;
    NiFloatKey* m_pkUTilingKeys;
    NiAnimationKey::KeyType m_eUTilingType;
    unsigned int m_uiNumVTilingKeys;
    NiFloatKey* m_pkVTilingKeys;
    NiAnimationKey::KeyType m_eVTilingType;
    float m_fLastUOffset;
    float m_fLastVOffset;
    float m_fLastUTiling;
    float m_fLastVTiling;
    unsigned char m_ucUOffsetSize;
    unsigned char m_ucVOffsetSize;
    unsigned char m_ucUTilingSize;
    unsigned char m_ucVTilingSize;
};

inline NiUVData::NiUVData()
{
    m_uiNumUOffsetKeys = 0;
    m_pkUOffsetKeys = 0;
    m_eUOffsetType = NiAnimationKey::NOINTERP;
    m_uiNumVOffsetKeys = 0;
    m_pkVOffsetKeys = 0;
    m_eVOffsetType = NiAnimationKey::NOINTERP;
    m_uiNumUTilingKeys = 0;
    m_pkUTilingKeys = 0;
    m_eUTilingType = NiAnimationKey::NOINTERP;
    m_uiNumVTilingKeys = 0;
    m_pkVTilingKeys = 0;
    m_eVTilingType = NiAnimationKey::NOINTERP;
    m_fLastUOffset = 0.0f;
    m_fLastVOffset = 0.0f;
    m_fLastUTiling = 1.0f;
    m_fLastVTiling = 1.0f;
    m_ucUOffsetSize = 0;
    m_ucVOffsetSize = 0;
    m_ucUTilingSize = 0;
    m_ucVTilingSize = 0;
}

// src: PC_PDB_2019 0x141c475f0
NiObject* NiUVData::CreateObject()
{
    MemoryContextScope context(0x74);
    return new NiUVData;
}
}   // namespace ns_NiUVData_CreateObject
