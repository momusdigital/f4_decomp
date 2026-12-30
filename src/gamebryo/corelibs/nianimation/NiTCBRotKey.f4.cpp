// Functions of gamebryo/corelibs/nianimation/NiTCBRotKey in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "shared/NiBinaryStream.h"

// @f4 0x141c54100  gamebryo/corelibs/nianimation/NiTCBRotKey.cpp:199
namespace ns_NiTCBRotKey_CreateFromStream {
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
    NiQuaternion() {}
    NiQuaternion(float w, float x, float y, float z);
    float m_fW, m_fX, m_fY, m_fZ;
};

class NiRotKey : public NiAnimationKey {
public:
    NiRotKey() : m_quat(0.0f, 0.0f, 0.0f, 0.0f) {}
protected:
    void LoadBinary(NiStream& stream);
public:
    NiQuaternion m_quat;
};

class NiTCBRotKey : public NiRotKey {
protected:
    static NiAnimationKey* CreateFromStream(NiStream& stream, unsigned int uiNumKeys);
public:
    float m_fTension;
    float m_fContinuity;
    float m_fBias;
    NiQuaternion m_A;
    NiQuaternion m_B;
};

// src: PC_PDB_2019 0x141c54100
NiAnimationKey* NiTCBRotKey::CreateFromStream(NiStream& stream, unsigned int uiNumKeys)
{
    NiTCBRotKey* pkTCBKeys = new NiTCBRotKey[uiNumKeys];
    for (unsigned int ui = 0; ui < uiNumKeys; ui++) {
        pkTCBKeys[ui].NiRotKey::LoadBinary(stream);
        NiStreamLoadBinary(stream, pkTCBKeys[ui].m_fTension);
        NiStreamLoadBinary(stream, pkTCBKeys[ui].m_fContinuity);
        NiStreamLoadBinary(stream, pkTCBKeys[ui].m_fBias);
    }
    return pkTCBKeys;
}
}   // namespace ns_NiTCBRotKey_CreateFromStream

// @f4 0x141c544b0  gamebryo/corelibs/nianimation/NiTCBRotKey.cpp:67
namespace ns_NiTCBRotKey_CreateArray {
// src: PC_PDB_2019 0x141c544b0

extern uint32_t MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(char* manager, uint32_t* initFence);
void* MemoryManager_Allocate(char* manager, size_t size, uint32_t alignment, bool aligned);

class NiMemObject {
public:
    static void* operator new[](size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
    }
};

class NiQuaternion {
public:
    float m_fW, m_fX, m_fY, m_fZ;
    NiQuaternion() {}
    NiQuaternion(float w, float x, float y, float z);
};

class NiAnimationKey : public NiMemObject {
public:
    float m_fTime;
    NiAnimationKey() : m_fTime(-1.0f) {}
    ~NiAnimationKey() {}
};

class NiRotKey : public NiAnimationKey {
public:
    NiQuaternion m_quat;
    NiRotKey() : m_quat(0.0f, 0.0f, 0.0f, 0.0f) {}
};

class NiTCBRotKey : public NiRotKey {
public:
    float m_fTension;
    float m_fContinuity;
    float m_fBias;
    NiQuaternion m_A;
    NiQuaternion m_B;
    NiTCBRotKey() {}
    static NiAnimationKey* CreateArray(unsigned int uiNumKeys);
};

NiAnimationKey* NiTCBRotKey::CreateArray(unsigned int uiNumKeys)
{
    return new NiTCBRotKey[uiNumKeys];
}
}   // namespace ns_NiTCBRotKey_CreateArray

// @f4 0x141c545e0  gamebryo/corelibs/nianimation/NiTCBRotKey.cpp:151
namespace ns_NiTCBRotKey_Insert {
class MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned int MemoryManager_Instance_uiinitFence;

class MemoryManager {
protected:
    static void UpdateInitState(char* storage, unsigned int* state);

public:
    static MemoryManager& GetSingleton() {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Instance_cbuffer;
    }

    void* Allocate(size_t bytes, unsigned int alignment, bool aligned);
    void Deallocate(void* memory, bool aligned);
};

class NiQuaternion {
public:
    NiQuaternion() {}
    NiQuaternion(float w, float x, float y, float z);

private:
    float m_w;
    float m_x;
    float m_y;
    float m_z;
};

class NiAnimationKey {
public:
    enum KeyType { NOINTERP, LINKEY, BEZKEY, TCBKEY, EULERKEY, STEPKEY };

    NiAnimationKey() : m_time(-1.0f) {}
    ~NiAnimationKey() {}

    static void* operator new[](size_t bytes) {
        return MemoryManager::GetSingleton().Allocate(bytes, 0, false);
    }

    static void operator delete[](void* memory) {
        MemoryManager::GetSingleton().Deallocate(memory, false);
    }

    static bool OkayToInsert(float time, const NiAnimationKey* keys, unsigned int count,
        unsigned int& index, unsigned char keySize);

protected:
    float m_time;
};

class NiRotKey : public NiAnimationKey {
protected:
    NiRotKey() : m_rotation(0.0f, 0.0f, 0.0f, 0.0f) {}

    static NiQuaternion GenInterpDefault(float time, NiRotKey* keys, KeyType type,
        unsigned int count, unsigned char keySize);

    NiQuaternion m_rotation;
};

class NiTCBRotKey : public NiRotKey {
protected:
    static bool Insert(float time, NiAnimationKey*& keys, unsigned int& count);
    static void FillDerivedVals(NiAnimationKey* keys, unsigned int count, unsigned char keySize);

private:
    float m_tension;
    float m_continuity;
    float m_bias;
    NiQuaternion m_inTangent;
    NiQuaternion m_outTangent;
};

// src: PC_PDB_2019 0x141c545e0
bool NiTCBRotKey::Insert(float fTime, NiAnimationKey*& keys, unsigned int& uiNumKeys) {
    NiTCBRotKey* oldKeys = static_cast<NiTCBRotKey*>(keys);
    const unsigned char keySize = sizeof(NiTCBRotKey);
    unsigned int index;
    if (OkayToInsert(fTime, oldKeys, uiNumKeys, index, keySize)) {
        NiTCBRotKey* newKeys = new NiTCBRotKey[uiNumKeys + 1];
        memcpy_s(newKeys, (uiNumKeys + 1) * keySize, oldKeys, index * sizeof(NiTCBRotKey));
        if (uiNumKeys > index) {
            const unsigned int suffixBytes = (uiNumKeys - index) * keySize;
            memcpy_s(newKeys + (index + 1), suffixBytes, oldKeys + index, suffixBytes);
        }

        NiQuaternion kQ = GenInterpDefault(fTime, oldKeys, TCBKEY, uiNumKeys, keySize);
        NiTCBRotKey& insertedKey = newKeys[index];
        insertedKey.m_time = fTime;
        insertedKey.m_rotation = kQ;
        insertedKey.m_tension = 0.0f;
        insertedKey.m_continuity = 0.0f;
        insertedKey.m_bias = 0.0f;

        ++uiNumKeys;
        delete[] oldKeys;
        keys = newKeys;
        FillDerivedVals(newKeys, uiNumKeys, keySize);
        return true;
    }
    return false;
}
}   // namespace ns_NiTCBRotKey_Insert
