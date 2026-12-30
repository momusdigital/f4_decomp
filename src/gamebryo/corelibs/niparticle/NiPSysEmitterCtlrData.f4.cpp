// Functions of gamebryo/corelibs/niparticle/NiPSysEmitterCtlrData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <intrin.h>
#include "types/NiFloatKey.h"
#include "types/NiBoolKey.h"

// @f4 0x141c6fe70  gamebryo/corelibs/niparticle/NiPSysEmitterCtlrData.cpp:81
namespace ns_NiPSysEmitterCtlrData_CreateObject {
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
class NiObject {
public:
    virtual ~NiObject();
protected:
    // NiObject::NiObject  // src: PC_PDB_2019 0x141b94ee0
    NiObject();
    uint32_t refCount;
};

// src: RTTI
class NiPSysEmitterCtlrData : public NiObject {
public:
    NiPSysEmitterCtlrData() : m_uiNumBirthRateKeys(0), m_pkBirthRateKeys(0), m_eBirthRateKeyType(0), m_ucBirthRateSize(0), m_uiNumEmitterActiveKeys(0), m_pkEmitterActiveKeys(0), m_eEmitterActiveKeyType(0), m_ucEmitterActiveSize(0) {}
    static NiObject* CreateObject();

    uint32_t m_uiNumBirthRateKeys;  // src: reasoned (+0x10)
    uint32_t unk014;  // src: reasoned (not set by the constructor)
    NiFloatKey* m_pkBirthRateKeys;  // src: reasoned (+0x18)
    uint32_t m_eBirthRateKeyType;  // src: reasoned (+0x20)
    uint8_t m_ucBirthRateSize;  // src: reasoned (+0x24)
    uint8_t unk025;  // src: reasoned (not set by the constructor)
    uint8_t unk026;  // src: reasoned (not set by the constructor)
    uint8_t unk027;  // src: reasoned (not set by the constructor)
    uint32_t m_uiNumEmitterActiveKeys;  // src: reasoned (+0x28)
    uint32_t unk02c;  // src: reasoned (not set by the constructor)
    NiBoolKey* m_pkEmitterActiveKeys;  // src: reasoned (+0x30)
    uint32_t m_eEmitterActiveKeyType;  // src: reasoned (+0x38)
    uint8_t m_ucEmitterActiveSize;  // src: reasoned (+0x3c)
    uint8_t unk03d;  // src: reasoned (not set by the constructor)
    uint8_t unk03e;  // src: reasoned (not set by the constructor)
    uint8_t unk03f;  // src: reasoned (not set by the constructor)
};

// Makes an empty object for the stream loader.  src: PC_PDB_2019 0x141c6fe70
NiObject* NiPSysEmitterCtlrData::CreateObject()
{
    MemoryContextScope context(0x3E);
    void* memory = GetMemoryManager().Allocate(sizeof(NiPSysEmitterCtlrData), 0, false);
    if (memory) {
        return new (memory) NiPSysEmitterCtlrData;
    }
    return 0;
}
}   // namespace ns_NiPSysEmitterCtlrData_CreateObject

// @f4 0x141c6ff40  gamebryo/corelibs/niparticle/NiPSysEmitterCtlrData.cpp:38
// src: reasoned NiPSysEmitterCtlrData dtor
extern long NiRefObject_ms_uiObjects;
typedef void (*DeleteKeysFn)(void*);
extern DeleteKeysFn NiAnimationKey_ms_deletes[];
class NiRefObject {
public:
  virtual ~NiRefObject() { _InterlockedDecrement(&NiRefObject_ms_uiObjects); }
  unsigned int m_uiRefCount;
};
class NiObject : public NiRefObject {
public:
  virtual ~NiObject() {}
};
class NiPSysEmitterCtlrData : public NiObject {
public:
  virtual ~NiPSysEmitterCtlrData();
  unsigned int m_uiNumBirthRateKeys;
  NiFloatKey* m_pkBirthRateKeys;
  int m_eBirthRateKeyType;
  unsigned char m_ucBirthRateSize;
  unsigned int m_uiNumEmitterActiveKeys;
  NiBoolKey* m_pkEmitterActiveKeys;
  int m_eEmitterActiveKeyType;
  unsigned char m_ucEmitterActiveSize;
};
NiPSysEmitterCtlrData::~NiPSysEmitterCtlrData()
{
  if (m_pkBirthRateKeys)
    NiAnimationKey_ms_deletes[m_eBirthRateKeyType](m_pkBirthRateKeys);
  if (m_pkEmitterActiveKeys)
    NiAnimationKey_ms_deletes[30 + m_eEmitterActiveKeyType](m_pkEmitterActiveKeys);
}
