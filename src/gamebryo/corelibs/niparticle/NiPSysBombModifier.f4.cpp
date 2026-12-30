// Functions of gamebryo/corelibs/niparticle/NiPSysBombModifier in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiRefObject.h"
#include "MemoryManager.h"
#include "NiAVObject.h"
#include "types/NiCloningProcess.h"

// @f4 0x141c6a660  gamebryo/corelibs/niparticle/NiPSysBombModifier.cpp:148
namespace ns_NiPSysBombModifier_CreateClone {
extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;


enum MEM_CONTEXT : int
{
    kPSysModifier = 0x3e
};

extern __declspec(thread) MEM_CONTEXT etMemContextS;

class AutoMemContext
{
public:
    explicit AutoMemContext(MEM_CONTEXT context) : previousContext(etMemContextS)
    {
        etMemContextS = context;
    }

    ~AutoMemContext()
    {
        etMemContextS = previousContext;
    }

private:
    MEM_CONTEXT previousContext;
};

class NiObject : public NiRefObject
{
public:
    static void* operator new(size_t size) throw()
    {
        return MemoryManager::Instance().Allocate(size, 0, false);
    }

    static void operator delete(void* memory)
    {
        MemoryManager::Instance().Deallocate(memory, false);
    }
};


class NiPSysModifier : public NiObject
{
public:
    void CopyMembers(NiPSysModifier* clone, NiCloningProcess& kCloning);

protected:
    __declspec(nothrow) NiPSysModifier();

private:
    char modifierState[32];
};

extern const float NiPoint3_UNIT_X;
extern const float NiPoint3_UNIT_X_y;
extern const float NiPoint3_UNIT_X_z;

struct NiPoint3
{
    NiPoint3() : x(NiPoint3_UNIT_X), y(NiPoint3_UNIT_X_y), z(NiPoint3_UNIT_X_z) {}
    float x, y, z;
};

class NiPSysBombModifier : public NiPSysModifier
{
public:
    NiPSysBombModifier()
        : m_pkBombObj(nullptr),
          m_kBombAxis(),
          m_fDecay(0.0f),
          m_fDeltaV(0.0f),
          m_eDecayType(0),
          m_eSymmType(0)
    {
    }

    virtual NiObject* CreateClone(NiCloningProcess& kCloning);

    void CopyMembers(NiPSysBombModifier* clone, NiCloningProcess& kCloning)
    {
        NiPSysModifier::CopyMembers(clone, kCloning);
        clone->m_kBombAxis = m_kBombAxis;
        clone->m_fDecay = m_fDecay;
        clone->m_fDeltaV = m_fDeltaV;
        clone->m_eDecayType = m_eDecayType;
        clone->m_eSymmType = m_eSymmType;
    }

private:
    NiAVObject* m_pkBombObj;
    NiPoint3 m_kBombAxis;
    float m_fDecay;
    float m_fDeltaV;
    int m_eDecayType;
    int m_eSymmType;
};

// src: PC_PDB_2019 0x141c6a660
NiObject* NiPSysBombModifier::CreateClone(NiCloningProcess& kCloning)
{
    AutoMemContext context(kPSysModifier);
    NiPSysBombModifier* clone = new NiPSysBombModifier;
    CopyMembers(clone, kCloning);
    return clone;
}
}   // namespace ns_NiPSysBombModifier_CreateClone

// @f4 0x141c6aa80  gamebryo/corelibs/niparticle/NiPSysBombModifier.cpp:186
namespace ns_NiPSysBombModifier_CreateObject {
// The calling thread's current allocation context id.
extern __declspec(thread) uint32_t etMemContextS;

extern char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;

// The engine's heap; it lives in a static buffer and is set up on first use.
class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }

    void* Allocate(size_t size, unsigned alignment, bool aligned);

protected:
    static void UpdateInitState(char* buffer, unsigned* initFence);
};

// Switches the thread's allocation context for as long as it lives.
struct AllocationContextScope {
    AllocationContextScope(uint32_t auiContext) : m_uiSaved(etMemContextS) { etMemContextS = auiContext; }
    ~AllocationContextScope() { etMemContextS = m_uiSaved; }

    uint32_t m_uiSaved;
};

class NiPoint3 {
public:
    NiPoint3() {}
    NiPoint3(const NiPoint3& kOther) : x(kOther.x), y(kOther.y), z(kOther.z) {}

    float x;
    float y;
    float z;
};

// The unit vector along x.
extern const NiPoint3 NiPoint3_UNIT_X;


// The base of the engine's scene objects.
class __declspec(novtable) NiObject {
public:
    virtual ~NiObject();

    void* operator new(size_t size) { return MemoryManager::GetSingleton().Allocate(size, 0, false); }

    unsigned m_uiRefCount;
};

// The base of the particle modifiers.
class __declspec(novtable) NiPSysModifier : public NiObject {
protected:
    NiPSysModifier();

public:
    virtual ~NiPSysModifier();

    uint64_t m_kName_pData;
    uint64_t unk18;
    uint64_t m_pkTarget;
    uint64_t unk28;
};

// Pushes particles away from an object.
class NiPSysBombModifier : public NiPSysModifier {
public:
    enum DecayType {
        NONE,
        LINEAR,
        EXPONENTIAL
    };
    enum SymmType {
        SPHERICAL,
        CYLINDRICAL,
        PLANAR
    };

    NiPSysBombModifier()
        : m_pkBombObj(0), m_kBombAxis(NiPoint3_UNIT_X), m_fDecay(0.0f), m_fDeltaV(0.0f), m_eDecayType(NONE), m_eSymmType(SPHERICAL)
    {
    }
    virtual ~NiPSysBombModifier();

    static NiObject* CreateObject();

    NiAVObject* m_pkBombObj;
    NiPoint3 m_kBombAxis;
    float m_fDecay;
    float m_fDeltaV;
    DecayType m_eDecayType;
    SymmType m_eSymmType;
};

// src: PC_PDB_2019 0x141c6aa80
NiObject* NiPSysBombModifier::CreateObject()
{
    AllocationContextScope kScope(0x3E);
    return new NiPSysBombModifier;
}
}   // namespace ns_NiPSysBombModifier_CreateObject
