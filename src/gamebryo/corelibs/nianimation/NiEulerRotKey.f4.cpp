// Functions of gamebryo/corelibs/nianimation/NiEulerRotKey in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "shared/NiBinaryStream.h"
#include "types/MemoryManager.h"

// @f4 0x141c4d610  gamebryo/corelibs/nianimation/NiEulerRotKey.cpp:276
namespace ns_NiEulerRotKey_CreateFromStream {
extern "C" char MemoryManager_Instance_cbuffer[];
extern "C" unsigned int MemoryManager_Instance_uiinitFence;

class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }
    void* Allocate(size_t stSize, unsigned int uiAlignment, bool bAligned);
protected:
    static void UpdateInitState(char* pInstance, unsigned int* puiState);
};


class NiStream {
public:
    virtual ~NiStream();
    char pad08[0x390];
    NiBinaryStream* m_pkIstr;
    NiBinaryStream* m_pkOstr;
};

template <class T>
inline void NiStreamLoadBinary(NiStream& stream, T& value)
{
    stream.m_pkIstr->Read(&value, sizeof(T));
}

class NiAnimationKey {
public:
    enum KeyType { NOINTERP, LINKEY, BEZKEY, TCBKEY, EULERKEY, STEPKEY, NUMKEYTYPES };
    NiAnimationKey() : m_fTime(-1.0f) {}
    ~NiAnimationKey() {}
    static void* operator new[](size_t stSize) { return MemoryManager::GetSingleton().Allocate(stSize, 0, false); }
    static void operator delete[](void* pvMem);
    float m_fTime;
};

class NiQuaternion {
public:
    NiQuaternion(float w, float x, float y, float z);
    float m_fW, m_fX, m_fY, m_fZ;
};

class NiRotKey : public NiAnimationKey {
public:
    NiRotKey() : m_quat(0.0f, 0.0f, 0.0f, 0.0f) {}
    NiQuaternion m_quat;
};

class NiFloatKey;

class NiEulerRotKey : public NiRotKey {
public:
    NiEulerRotKey()
    {
        m_uiNumKeys[0] = 0; m_uiNumKeys[1] = 0; m_uiNumKeys[2] = 0;
        m_apkKeys[0] = 0; m_apkKeys[1] = 0; m_apkKeys[2] = 0;
        m_eType[0] = NOINTERP; m_eType[1] = NOINTERP; m_eType[2] = NOINTERP;
        m_uiLastIdx[0] = 0; m_uiLastIdx[1] = 0; m_uiLastIdx[2] = 0;
        m_ucSizes[0] = 0; m_ucSizes[1] = 0; m_ucSizes[2] = 0;
    }
protected:
    void LoadBinary(NiStream& stream);
    static NiAnimationKey* CreateFromStream(NiStream& stream, unsigned int uiNumKeys);
public:
    unsigned int m_uiNumKeys[3];
    NiAnimationKey::KeyType m_eType[3];
    unsigned char m_ucSizes[3];
    NiFloatKey* m_apkKeys[3];
    unsigned int m_uiLastIdx[3];
};

// src: PC_PDB_2019 0x141c4d610
NiAnimationKey* NiEulerRotKey::CreateFromStream(NiStream& stream, unsigned int uiNumKeys)
{
    NiEulerRotKey* pkEulerKeys = new NiEulerRotKey[uiNumKeys];
    for (unsigned int ui = 0; ui < uiNumKeys; ui++) {
        pkEulerKeys[ui].LoadBinary(stream);
    }
    return pkEulerKeys;
}
}   // namespace ns_NiEulerRotKey_CreateFromStream

// @f4 0x141c4db10  gamebryo/corelibs/nianimation/NiEulerRotKey.cpp:189
// src: PC_PDB_2019 0x141c4db10
// NiEulerRotKey::CreateArray -- allocate and construct an array of Euler rotation keys.

struct NiEulerRotKey;


extern "C" {
extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;
extern void NiQuaternion_ctor(void* quat, float x, float y, float z, float w);
}

class NiAnimationKey {
public:
    float m_fTime;
};

struct NiEulerRotKey : NiAnimationKey {
protected:
    static NiAnimationKey* CreateArray(unsigned int uiNumKeys);

public:
    float m_afQuat[4];
    unsigned int m_uiNumKeys[3];
    unsigned int m_eType[3];
    unsigned char m_ucSizes[3];
    void* m_apkKeys[3];
    unsigned int m_uiLastIdx[3];

    __forceinline NiEulerRotKey();
    inline ~NiEulerRotKey() {}

    inline void* operator new[](size_t size);
};

static_assert(sizeof(NiEulerRotKey) == 0x58, "key size");

void* NiEulerRotKey::operator new[](size_t size)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager::UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return ((MemoryManager*)MemoryManager_Instance_cbuffer)->Allocate(size, 0, false);
}

NiEulerRotKey::NiEulerRotKey()
{
    m_fTime = -1.0f;
    NiQuaternion_ctor(m_afQuat, 0.0f, 0.0f, 0.0f, 0.0f);
    m_uiNumKeys[0] = 0;
    m_uiNumKeys[1] = 0;
    m_uiNumKeys[2] = 0;
    m_eType[0] = 0;
    m_apkKeys[0] = 0;
    m_apkKeys[1] = 0;
    m_apkKeys[2] = 0;
    m_eType[1] = 0;
    m_eType[2] = 0;
    m_uiLastIdx[0] = 0;
    m_uiLastIdx[1] = 0;
    m_uiLastIdx[2] = 0;
    m_ucSizes[0] = 0;
    m_ucSizes[1] = 0;
    m_ucSizes[2] = 0;
}

NiAnimationKey* NiEulerRotKey::CreateArray(unsigned int uiNumKeys)
{
    return new NiEulerRotKey[uiNumKeys];
}
