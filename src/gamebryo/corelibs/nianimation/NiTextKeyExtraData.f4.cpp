// Functions of gamebryo/corelibs/nianimation/NiTextKeyExtraData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "NiObject.h"
#include "NiRefObject.h"
#include <new>
#include "shared/NiBinaryStream.h"
#include "types/NiTextKey.h"
#include "types/NiCloningProcess.h"

// @f4 0x141c46890  gamebryo/corelibs/nianimation/NiTextKeyExtraData.cpp:29
namespace ns_NiTextKeyExtraData_CopyMembers {
// src: PC_PDB_2019 0x141c46890

extern "C" char MemoryManager_Instance_cbuffer[];
extern "C" unsigned int MemoryManager_Instance_uiinitFence;

class MemoryManager
{
public:
    void* Allocate(size_t bytes, unsigned int alignment, bool alignmentRequired);

    static MemoryManager* GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }
protected:
    static void UpdateInitState(char*, unsigned int*);
};

class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();
private:
    const char* data;
};

class NiTextKey
{
public:
    static void* operator new[](size_t bytes)
    {
        return MemoryManager::GetSingleton()->Allocate(bytes, 0, false);
    }

    void SetText(const BSFixedString& value); // NiTextKey::SetText
    float time;
    BSFixedString text;
};

struct NiRTTI;
extern "C" const NiRTTI NiTextKeyExtraData_ms_RTTI;

class NiExtraData
{
public:
    virtual ~NiExtraData();
    virtual void DeleteThis();
    virtual const NiRTTI* GetRTTI() const;
    void CopyMembers(NiExtraData* pDest, NiCloningProcess& kCloning);
private:
    unsigned int refCount;
    const char* name;
};

class NiTextKeyExtraData : public NiExtraData
{
public:
    void CopyMembers(NiTextKeyExtraData* pDest, NiCloningProcess& kCloning);
private:
    unsigned int m_uiNumKeys;
    NiTextKey* m_pKeys;
};

void NiTextKeyExtraData::CopyMembers(NiTextKeyExtraData* pDest, NiCloningProcess& kCloning)
{
    NiExtraData::CopyMembers(pDest, kCloning);
    pDest->m_uiNumKeys = m_uiNumKeys;
    if (m_uiNumKeys > 0 && GetRTTI() == &NiTextKeyExtraData_ms_RTTI)
    {
        pDest->m_pKeys = new NiTextKey[m_uiNumKeys];
        for (unsigned int i = 0; i < m_uiNumKeys; ++i)
        {
            pDest->m_pKeys[i].time = m_pKeys[i].time;
            pDest->m_pKeys[i].SetText(m_pKeys[i].text);
        }
    }
    else
        pDest->m_pKeys = 0;
}
}   // namespace ns_NiTextKeyExtraData_CopyMembers

// @f4 0x141c469d0  gamebryo/corelibs/nianimation/NiTextKeyExtraData.cpp:56
namespace ns_NiTextKeyExtraData_LoadBinary {
// The engine heap.  src: PC_PDB_2019 (MemoryManager)
class MemoryManager {
public:
    static MemoryManager& Instance();

    // src: PC_PDB_2019 0x141b0efd0
    void* Allocate(size_t size, uint32_t alignment, bool aligned);

protected:
    // src: PC_PDB_2019 0x141b0f450
    static void UpdateInitState(char* manager, uint32_t* state);
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& MemoryManager::Instance()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

// src: PC_PDB_2019 (class name)
class BSFixedString {
public:
    // src: PC_PDB_2019 0x141b41ca0
    BSFixedString();
    // src: PC_PDB_2019 0x141b41e60
    ~BSFixedString();

    void* data;
};


// src: PC_PDB_2019 (class name)
class NiStream {
public:
    virtual ~NiStream();

    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0A0;
    uint64_t unk0A8;
    uint64_t unk0B0;
    uint64_t unk0B8;
    uint64_t unk0C0;
    uint64_t unk0C8;
    uint64_t unk0D0;
    uint64_t unk0D8;
    uint64_t unk0E0;
    uint64_t unk0E8;
    uint64_t unk0F0;
    uint64_t unk0F8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1A0;
    uint64_t unk1A8;
    uint64_t unk1B0;
    uint64_t unk1B8;
    uint64_t unk1C0;
    uint64_t unk1C8;
    uint64_t unk1D0;
    uint64_t unk1D8;
    uint64_t unk1E0;
    uint64_t unk1E8;
    uint64_t unk1F0;
    uint64_t unk1F8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2A0;
    uint64_t unk2A8;
    uint64_t unk2B0;
    uint64_t unk2B8;
    uint64_t unk2C0;
    uint64_t unk2C8;
    uint64_t unk2D0;
    uint64_t unk2D8;
    uint64_t unk2E0;
    uint64_t unk2E8;
    uint64_t unk2F0;
    uint64_t unk2F8;
    uint64_t unk300;
    uint64_t unk308;
    uint64_t m_pkSearchPath;
    uint64_t unk318;
    uint64_t m_kObjects_m_pBase;
    uint64_t unk328;
    uint64_t unk330;
    uint64_t unk338;
    uint64_t m_kObjectSizes_m_pBase;
    uint64_t unk348;
    uint64_t unk350;
    uint64_t unk358;
    uint64_t m_kTopObjects_m_pBase;
    uint64_t unk368;
    uint64_t unk370;
    uint64_t unk378;
    uint64_t m_kFixedStrings_m_pBase;
    uint64_t unk388;
    uint64_t unk390;

    NiBinaryStream* input;  // src: reasoned name
};

// One named time point of an animation.  src: PC_PDB_2019 (class name)
class NiTextKey {
public:
    NiTextKey() {}

    // src: PC_PDB_2019 0x141c56ba0
    void LoadBinary(NiStream& stream);

    static void* operator new[](size_t size) { return MemoryManager::Instance().Allocate(size, 0, false); }

    float time;
    BSFixedString text;
};

// src: PC_PDB_2019 (class name)
// src: PC_PDB_2019 (class name)
class NiExtraData : public NiObject {
public:
    // src: PC_PDB_2019 0x141b96400
    virtual void LoadBinary(NiStream& stream);

    BSFixedString name;
};

// src: PC_PDB_2019 (class name)
class NiTextKeyExtraData : public NiExtraData {
public:
    virtual void LoadBinary(NiStream& stream);

    uint32_t numKeys;  // src: reasoned name
    NiTextKey* keys;   // src: reasoned name
};

// src: PC_PDB_2019 0x141c469d0
void NiTextKeyExtraData::LoadBinary(NiStream& stream)
{
    NiExtraData::LoadBinary(stream);

    uint32_t uiCount;
    stream.input->Read(&uiCount, sizeof(uiCount));
    if (uiCount) {
        NiTextKey* loaded = new NiTextKey[uiCount];
        for (uint32_t i = 0; i < uiCount; ++i) {
            loaded[i].LoadBinary(stream);
        }
        keys = loaded;
        numKeys = uiCount;
    }
}
}   // namespace ns_NiTextKeyExtraData_LoadBinary

// @f4 0x141c46c90  gamebryo/corelibs/nianimation/NiTextKeyExtraData.cpp:53
// The game's heap.  src: PC_PDB_2019 (class name)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: PC_PDB_2019 0x141b0f450
    static void UpdateInitState(MemoryManager* manager, uint32_t* state);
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
        MemoryManager::UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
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
// src: RTTI
class NiExtraData : public NiObject {
public:
    // NiExtraData::NiExtraData  // src: PC_PDB_2019 0x141b965e0
    NiExtraData();
    uint8_t pad010[0x8];  // src: reasoned (the base's own fields, set by its constructor)
};

// src: RTTI
class NiTextKeyExtraData : public NiExtraData {
public:
    NiTextKeyExtraData() : m_uiNumKeys(0), m_pKeys(0) {}
    static NiObject* CreateObject();

    uint32_t m_uiNumKeys;  // src: reasoned (+0x18)
    uint32_t unk01c;  // src: reasoned (not set by the constructor)
    NiTextKey* m_pKeys;  // src: reasoned (+0x20)
};

// Makes an empty object for the stream loader.  src: PC_PDB_2019 0x141c46c90
NiObject* NiTextKeyExtraData::CreateObject()
{
    MemoryContextScope context(0x74);
    void* memory = GetMemoryManager().Allocate(sizeof(NiTextKeyExtraData), 0, false);
    if (memory) {
        return new (memory) NiTextKeyExtraData;
    }
    return 0;
}
