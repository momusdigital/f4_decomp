// Functions of gamebryo/corelibs/nianimation/NiBezFloatKey in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include <new>
#include <string.h>
#include "shared/NiBinaryStream.h"

// @f4 0x141c4ad00  gamebryo/corelibs/nianimation/NiBezFloatKey.cpp:176
namespace ns_NiBezFloatKey_CreateFromStream {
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
    NiAnimationKey() : m_fTime(-1.0f) {}
    ~NiAnimationKey() {}
    static void* operator new[](size_t stSize) { return MemoryManager::GetSingleton().Allocate(stSize, 0, false); }
    static void operator delete[](void* pvMem);
    float m_fTime;
};

class NiFloatKey : public NiAnimationKey {
protected:
    void LoadBinary(NiStream& stream);
public:
    float m_fValue;
};

class NiBezFloatKey : public NiFloatKey {
protected:
    static NiAnimationKey* CreateFromStream(NiStream& stream, unsigned int uiNumKeys);
public:
    float m_fInTan;
    float m_fOutTan;
};

// src: PC_PDB_2019 0x141c4ad00
NiAnimationKey* NiBezFloatKey::CreateFromStream(NiStream& stream, unsigned int uiNumKeys)
{
    NiBezFloatKey* pkBezKeys = new NiBezFloatKey[uiNumKeys];
    for (unsigned int ui = 0; ui < uiNumKeys; ui++) {
        pkBezKeys[ui].LoadBinary(stream);
        NiStreamLoadBinary(stream, pkBezKeys[ui].m_fInTan);
        NiStreamLoadBinary(stream, pkBezKeys[ui].m_fOutTan);
    }
    return pkBezKeys;
}
}   // namespace ns_NiBezFloatKey_CreateFromStream

// @f4 0x141c4afd0  gamebryo/corelibs/nianimation/NiBezFloatKey.cpp:80
extern "C" {
    extern uint32_t MemoryManager_Instance_uiinitFence;
    extern uint8_t MemoryManager_Instance_cbuffer[];
    void MemoryManager_UpdateInitState(void* mm, uint32_t* flag);
}

struct Elem {
    void* operator new[](size_t bytes)
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return ((MemoryManager*)MemoryManager_Instance_cbuffer)->Allocate(bytes, 0, false);
    }

    void operator delete[](void*) {}

    uint32_t value;
    uint32_t pad[3];

    Elem() : value(0xbf800000U) {}
    ~Elem() {}
};

// Allocates an array of 16-byte elements initialized to -1.0f using MemoryManager.
// src: reasoned name
Elem* AllocFloatElemArray(uint32_t count)
{
    return new Elem[count];
}

// @f4 0x141c4b0d0  gamebryo/corelibs/nianimation/NiBezFloatKey.cpp:92
namespace ns_NiBezFloatKey_Insert {
// src: Gamebryo 2.6 NiMemObject (array allocation through the engine memory manager)
class NiMemObject
{
public:
    static void* operator new[](size_t stSize)
    {
        return MemoryManager::Instance().Allocate(stSize, 0, false);
    }
    static void operator delete[](void* pvMem, size_t)
    {
        MemoryManager::Instance().Deallocate(pvMem, false);
    }
};

// src: Gamebryo 2.6 NiAnimationKey.h
class NiAnimationKey : public NiMemObject
{
public:
    enum KeyType
    {
        NOINTERP,
        LINKEY,
        BEZKEY,
        TCBKEY,
        EULERKEY,
        STEPKEY,
        NUMKEYTYPES
    };

    NiAnimationKey() : m_fTime(-1.0f) {}
    // src: Gamebryo 2.6 NiAnimationKey.h:51 / NiAnimationKey.inl:19 (declared, empty inline); it is why new[] keeps a count cookie
    ~NiAnimationKey() {}

    static bool OkayToInsert(float fTime, const NiAnimationKey* pkKeys, unsigned int uiNumKeys,
        unsigned int& uiInsertAt, unsigned char ucKeySize);

    float m_fTime;
};

// src: Gamebryo 2.6 NiFloatKey.h
class NiFloatKey : public NiAnimationKey
{
protected:
    static float GenInterpDefault(float fTime, NiFloatKey* pkKeys, KeyType eType,
        unsigned int uiNumKeys, unsigned char ucKeySize);
};

class NiInterpScalar
{
public:
    static void AdjustBezier(float fLastValue, float fLastTime, float& fLastOut,
        float fNextValue, float fNextTime, float& fNextIn, float fCurrentTime,
        float fCurrentValue, float& fCurrentIn, float& fCurrentOut);
};

// src: PC_PDB_2019 0x141c4b0d0 (layout); Gamebryo 2.6 NiBezFloatKey.cpp
class NiBezFloatKey : public NiFloatKey
{
protected:
    static bool Insert(float fTime, NiAnimationKey*& pkKeys, unsigned int& uiNumKeys);

    float m_fValue;
    float m_fInTan;
    float m_fOutTan;
};

bool NiBezFloatKey::Insert(float fTime, NiAnimationKey*& pkKeys, unsigned int& uiNumKeys)
{
    NiBezFloatKey* pkBezFloatKeys = static_cast<NiBezFloatKey*>(pkKeys);

    unsigned int uiByteSize;
    unsigned int uiInsertAt = 0; // the game zeroes it before OkayToInsert
    if (OkayToInsert(fTime, pkBezFloatKeys, uiNumKeys, uiInsertAt, sizeof(NiBezFloatKey)))
    {
        NiBezFloatKey* pkNewKeys = new NiBezFloatKey[uiNumKeys + 1];
        uiByteSize = (uiNumKeys + 1) * sizeof(NiBezFloatKey);
        memcpy_s(pkNewKeys, uiByteSize, pkBezFloatKeys, uiInsertAt * sizeof(NiBezFloatKey));
        if (uiNumKeys > uiInsertAt)
        {
            uiByteSize = (uiNumKeys - uiInsertAt) * sizeof(NiBezFloatKey);
            memcpy_s(&pkNewKeys[uiInsertAt + 1], uiByteSize, &pkBezFloatKeys[uiInsertAt], uiByteSize);
        }

        float f = GenInterpDefault(fTime, pkBezFloatKeys, BEZKEY, uiNumKeys, sizeof(NiBezFloatKey));

        NiBezFloatKey* pkNewKey = &pkNewKeys[uiInsertAt];
        pkNewKey->m_fTime = fTime;
        pkNewKey->m_fValue = f;
        pkNewKey->m_fInTan = 0.0f;
        pkNewKey->m_fOutTan = 0.0f;

        if ((uiInsertAt != 0) && (uiInsertAt != uiNumKeys))
        {
            NiBezFloatKey* pkLastKey = &pkNewKeys[uiInsertAt - 1];
            float fLastValue = pkLastKey->m_fValue;
            float fLastTime = pkLastKey->m_fTime;
            float fLastOut = pkLastKey->m_fOutTan;

            float fCurrentValue = pkNewKey->m_fValue;
            float fCurrentTime = pkNewKey->m_fTime;
            float fCurrentIn = 0.0f; // the game zeroes both outputs before AdjustBezier
            float fCurrentOut = 0.0f;

            NiBezFloatKey* pkNextKey = &pkNewKeys[uiInsertAt + 1];
            float fNextValue = pkNextKey->m_fValue;
            float fNextTime = pkNextKey->m_fTime;
            float fNextIn = pkNextKey->m_fInTan;

            NiInterpScalar::AdjustBezier(fLastValue, fLastTime, fLastOut,
                fNextValue, fNextTime, fNextIn, fCurrentTime, fCurrentValue,
                fCurrentIn, fCurrentOut);

            pkLastKey->m_fOutTan = fLastOut;

            pkNewKey->m_fInTan = fCurrentIn;
            pkNewKey->m_fOutTan = fCurrentOut;

            pkNextKey->m_fInTan = fNextIn;
        }

        uiNumKeys++;
        delete[] pkBezFloatKeys;
        pkKeys = pkNewKeys;
        return true;
    }
    else
    {
        return false;
    }
}
}   // namespace ns_NiBezFloatKey_Insert
