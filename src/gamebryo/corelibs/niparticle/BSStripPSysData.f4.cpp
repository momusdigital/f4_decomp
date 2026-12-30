// Functions of gamebryo/corelibs/niparticle/BSStripPSysData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiRefObject.h"
#include <new>
#include <float.h>
#include "MemoryManager.h"
#include "NiObject.h"

// @f4 0x141c7d070  gamebryo/corelibs/niparticle/BSStripPSysData.cpp:148
namespace ns_BSStripPSysData_CreateClone {
extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;


enum MEM_CONTEXT : int
{
    kParticle = 0x3e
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

    static void operator delete(void* memory);
};

class NiCloningProcess;

class NiPSysData : public NiObject
{
protected:
    __declspec(nothrow) NiPSysData();

    unsigned char m_padding[0xb0 - 0x10];
};

class BSStripPSysData : public NiPSysData
{
public:
    __declspec(nothrow) BSStripPSysData()
        : pStripList(nullptr), fStartCapSize(0), fEndCapSize(0), fPointAge(0), usMaxPointCount(0), bDoZPrePass(false) {}

    virtual NiObject* CreateClone(NiCloningProcess& kCloning);
    void CopyMembers(BSStripPSysData* clone, NiCloningProcess& kCloning);

private:
    struct StripData;
    StripData* pStripList;
    float fStartCapSize;
    float fEndCapSize;
    float fPointAge;
    unsigned short usMaxPointCount;
    bool bDoZPrePass;
    unsigned char m_padding[9];
};

// src: PC_PDB_2019 0x141c7d070
NiObject* BSStripPSysData::CreateClone(NiCloningProcess& kCloning)
{
    AutoMemContext context(kParticle);
    BSStripPSysData* clone = new BSStripPSysData;
    CopyMembers(clone, kCloning);
    return clone;
}
}   // namespace ns_BSStripPSysData_CreateClone

// @f4 0x141c7d530  gamebryo/corelibs/niparticle/BSStripPSysData.cpp:203
namespace ns_BSStripPSysData_CreateObject {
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


// src: RTTI
class NiPSysData : public NiObject {
protected:
    // NiPSysData::NiPSysData  // src: PC_PDB_2019 0x141c645a0
    NiPSysData();
    uint8_t pad010[0xA0];  // src: reasoned (the base's own fields, set by its constructor)
};

// src: RTTI
class BSStripPSysData : public NiPSysData {
public:
    BSStripPSysData() : pStripList(0), field0b8(0), fPointAge(0.0f), usMaxPointCount(0), bDoZPrePass(0) {}
    static NiObject* CreateObject();

    void* pStripList;  // src: reasoned (+0xb0)
    void* field0b8;  // src: reasoned (+0xb8)
    float fPointAge;  // src: reasoned (+0xc0)
    uint16_t usMaxPointCount;  // src: reasoned (+0xc4)
    uint8_t bDoZPrePass;  // src: reasoned (+0xc6)
    uint8_t unk0c7;  // src: reasoned (not set by the constructor)
    uint64_t unk0c8;  // src: reasoned (not set by the constructor)
};

// Makes an empty object for the stream loader.  src: PC_PDB_2019 0x141c7d530
NiObject* BSStripPSysData::CreateObject()
{
    MemoryContextScope context(0x3E);
    void* memory = GetMemoryManager().Allocate(sizeof(BSStripPSysData), 0, false);
    if (memory) {
        return new (memory) BSStripPSysData;
    }
    return 0;
}
}   // namespace ns_BSStripPSysData_CreateObject

// @f4 0x141c7d600  gamebryo/corelibs/niparticle/BSStripPSysData.cpp:65
namespace ns_BSStripPSysData_ctor_ushort {
void* NiMalloc(size_t size);

class NiPSysData {
public:
    NiPSysData(unsigned short maxParticles, bool hasColors, bool hasRotationSpeeds);
    virtual ~NiPSysData();

private:
    unsigned char particleSystemData[0xa8];
};

class BSStripPSysData : public NiPSysData {
public:
    BSStripPSysData(unsigned short maxParticles, bool hasColors, unsigned short maxSegments,
                   float pointLifetime, float pointInterval, bool connectParticles);
    virtual ~BSStripPSysData();

private:
    struct StripPoint {
        unsigned char data[0xb8];
    };

    struct Strip {
        StripPoint* points;
        int firstPoint;
        int pointCount;
        int capacity;
        int lastPoint;
        int previousPointCount;
        float lastPointTime;
        float updateTime;
    };

    Strip* strips;
    float pointLifetime;
    float pointInterval;
    float elapsedTime;
    unsigned short pointsPerStrip;
    bool connectParticles;
};

// src: PC_PDB_2019 0x141c7d600
BSStripPSysData::BSStripPSysData(unsigned short maxParticles, bool hasColors, unsigned short maxSegments,
                               float pointLifetime, float pointInterval, bool connectParticles)
    : NiPSysData(maxParticles, hasColors, false), pointLifetime(pointLifetime), pointInterval(pointInterval),
      elapsedTime(0.0f), pointsPerStrip(maxSegments + 1), connectParticles(connectParticles)
{
    strips = static_cast<Strip*>(NiMalloc(maxParticles * sizeof(Strip)));
    for (unsigned short index = 0; index < maxParticles; ++index) {
        strips[index].points = static_cast<StripPoint*>(NiMalloc(pointsPerStrip * sizeof(StripPoint)));
        strips[index].firstPoint = 0;
        strips[index].pointCount = 0;
        strips[index].capacity = pointsPerStrip;
        strips[index].lastPointTime = -FLT_MAX;
        strips[index].lastPoint = -1;
        strips[index].previousPointCount = 0;
        strips[index].updateTime = 0.0f;
    }
}
}   // namespace ns_BSStripPSysData_ctor_ushort
