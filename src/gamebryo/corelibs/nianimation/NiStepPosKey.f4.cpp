// Functions of gamebryo/corelibs/nianimation/NiStepPosKey in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>
#include "NiPoint3.h"
#include "MemoryManager.h"
#include <new>

// @f4 0x141c51450  gamebryo/corelibs/nianimation/NiStepPosKey.cpp:139
namespace ns_NiStepPosKey_CreateFromStream {
// src: PC_PDB_2019 0x141c51450
//
// Streams a step-position key array: the keys are carved out of the engine heap with their count
// stored in front of them, each key starts at a time of -1 and then reads its fields from the stream.

typedef unsigned int UInt;
typedef unsigned __int64 UPInt;

// The engine heap the key arrays are carved from, and the state its initialisation is in.
extern "C" char MemoryManager_Instance_cbuffer;
extern "C" unsigned int MemoryManager_Instance_uiinitFence;

class MemoryManager
{
protected:
	static void UpdateInitState(char* pBuffer, unsigned int* puiFence);

public:
	void* Allocate(UPInt size, unsigned int align, bool zeroed);

	// Carves a block for a key array out of the engine heap.
	static void* AllocateKeyArray(UPInt size)
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		return ((MemoryManager*)&MemoryManager_Instance_cbuffer)->Allocate(size, 0, false);
	}
};

class NiStream;

class NiAnimationKey
{
public:
	NiAnimationKey() : m_fTime(-1.0f) { }
	~NiAnimationKey();

	static void* operator new[](size_t size)
	{
		return MemoryManager::AllocateKeyArray(size);
	}

	static void operator delete[](void* pMem)
	{
	}

	float m_fTime;	// 0x00
};

class NiPosKey : public NiAnimationKey
{
protected:
	void LoadBinary(NiStream& stream);

	NiPoint3 m_Pos;	// 0x04
};

class NiStepPosKey : public NiPosKey
{
protected:
	static NiAnimationKey* CreateFromStream(NiStream& stream, unsigned int uiNumKeys);
};

NiAnimationKey* NiStepPosKey::CreateFromStream(NiStream& stream, unsigned int uiNumKeys)
{
	NiStepPosKey* pkStepPosKeys = new NiStepPosKey[uiNumKeys];
	for (unsigned int ui = 0; ui < uiNumKeys; ++ui)
		pkStepPosKeys[ui].LoadBinary(stream);
	return pkStepPosKeys;
}
}   // namespace ns_NiStepPosKey_CreateFromStream

// @f4 0x141c515d0  gamebryo/corelibs/nianimation/NiStepPosKey.cpp:52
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

// @f4 0x141c516d0  gamebryo/corelibs/nianimation/NiStepPosKey.cpp:95
namespace ns_NiStepPosKey_Insert {
// src: PC_PDB_2019 0x141c516d0
// NiStepPosKey::Insert: inserts a step position key at fTime, growing the key array by one and filling the new key
// with the default interpolated position.

extern char MemoryManager_Instance_cbuffer[];          // MemoryManager singleton storage
extern unsigned int MemoryManager_Instance_uiinitFence;    // its init state

// The engine heap.  src: PC_PDB_2019
class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }

    void* Allocate(unsigned __int64 auiSize, unsigned int auiAlignment, bool abAligned);
    void Deallocate(void* apMemory, bool abAligned);

protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apFence);
};

// Gamebryo's checked memcpy.  src: PC_PDB_2019
inline void NiMemcpy(void* pvDest, size_t uiDestSize, const void* pvSrc, size_t uiCount)
{
    memcpy_s(pvDest, uiDestSize, pvSrc, uiCount);
}

// src: PC_PDB_2019
class NiPoint3 {
public:
    NiPoint3& operator=(const NiPoint3& pt)
    {
        x = pt.x;
        y = pt.y;
        z = pt.z;
        return *this;
    }

    float x, y, z;
};

// src: PC_PDB_2019
class NiAnimationKey {
public:
    enum KeyType { NOINTERP, LINKEY, BEZKEY, TCBKEY, EULERKEY, STEPKEY, NUMKEYTYPES };

    NiAnimationKey() : m_fTime(-1.0f) {}
    ~NiAnimationKey() {}

    static void* operator new[](unsigned __int64 uiSize)
    {
        return MemoryManager::GetSingleton().Allocate(uiSize, 0, false);
    }
    static void operator delete[](void* pvMem)
    {
        MemoryManager::GetSingleton().Deallocate(pvMem, false);
    }

    static bool OkayToInsert(float fTime, const NiAnimationKey* pkKeys, unsigned int uiNumKeys,
        unsigned int& uiInsertAt, unsigned char ucSize);

    float m_fTime;
};

// src: PC_PDB_2019
class NiPosKey : public NiAnimationKey {
public:
    NiPosKey() {}

    void SetPos(const NiPoint3& kPos) { m_Pos = kPos; }

    NiPoint3 m_Pos;

protected:
    static NiPoint3 GenInterpDefault(float fTime, NiPosKey* pkKeys, KeyType eType, unsigned int uiNumKeys,
        unsigned char ucSize);
};

// src: PC_PDB_2019
class NiStepPosKey : public NiPosKey {
protected:
    static bool Insert(float fTime, NiAnimationKey*& pkKeys, unsigned int& uiNumKeys);
};

bool NiStepPosKey::Insert(float fTime, NiAnimationKey*& pkKeys, unsigned int& uiNumKeys)
{
    NiStepPosKey* pkOldKeys = (NiStepPosKey*)pkKeys;
    unsigned int uiInsertAt;
    if (OkayToInsert(fTime, pkOldKeys, uiNumKeys, uiInsertAt, sizeof(NiStepPosKey)))
    {
        NiStepPosKey* pkNewKeys = new NiStepPosKey[uiNumKeys + 1];
        unsigned int uiDestSize = (uiNumKeys + 1) * sizeof(NiStepPosKey);
        NiMemcpy(pkNewKeys, uiDestSize, pkOldKeys, uiInsertAt * sizeof(NiStepPosKey));
        if (uiNumKeys > uiInsertAt)
        {
            uiDestSize = (uiNumKeys - uiInsertAt) * sizeof(NiStepPosKey);
            NiMemcpy(&pkNewKeys[uiInsertAt + 1], uiDestSize, &pkOldKeys[uiInsertAt], uiDestSize);
        }

        NiPoint3 kPt = GenInterpDefault(fTime, pkOldKeys, STEPKEY, uiNumKeys, sizeof(NiStepPosKey));

        NiStepPosKey* pkNewKey = &pkNewKeys[uiInsertAt];
        pkNewKey->m_fTime = fTime;
        pkNewKey->SetPos(kPt);

        uiNumKeys++;
        delete[] pkOldKeys;
        pkKeys = pkNewKeys;
        return true;
    }
    return false;
}
}   // namespace ns_NiStepPosKey_Insert
