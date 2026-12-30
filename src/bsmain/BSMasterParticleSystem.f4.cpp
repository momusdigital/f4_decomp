// Functions of bsmain/BSMasterParticleSystem in the original source (src: PDB 1.10.155).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "NiObject.h"
#include <new>
#include "NiPointer.h"
#include "NiAVObject.h"
#include "BSTArray_inst.h"
#include "types/NiParticles.h"
#include "types/NiCamera.h"
#include "types/NiUpdateData.h"
#include "types/NiTimeController.h"
#include "types/NiExtraDataContainer.h"
#include "types/NiCollisionObject.h"

// @f4 0x141cf9fe0  bsmain/BSMasterParticleSystem.cpp:451
namespace ns_BSMasterParticleSystem_CreateObject {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void UpdateInitState(MemoryManager* manager, uint32_t* state);
    // MemoryManager::Allocate  // src: modding community (Buffout 4 PDB)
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

// The base of Gamebryo's streamable objects.  src: RTTI
// src: RTTI
class BSMasterParticleSystem : public NiObject {
public:
    // BSMasterParticleSystem::BSMasterParticleSystem  // src: modding community (Buffout 4 PDB)
    BSMasterParticleSystem* BSMasterParticleSystem_ctor();

    static NiObject* CreateObject();
};

// Makes an empty object for the stream loader.  src: modding community (Buffout 4 PDB)
NiObject* BSMasterParticleSystem::CreateObject()
{
    MemoryContextScope context(59);
    void* memory = GetMemoryManager().Allocate(0x180, 0x10, true);  // sizeof(BSMasterParticleSystem)
    if (memory) {
        return static_cast<BSMasterParticleSystem*>(memory)->BSMasterParticleSystem_ctor();
    }
    return 0;
}
}   // namespace ns_BSMasterParticleSystem_CreateObject

// @f4 0x141cfa070  bsmain/BSMasterParticleSystem.cpp:37
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
// The shared header's own switch: it declares the array base's and the heap allocator's constructors, which the
// game's code calls.
#define BSTARRAY_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x141cfa070 (function name)
// src: PDB 1.10.155 (class, member and parameter names, the class constants, layouts)



// src: PDB 1.10.155 (the constructor and its parameter, the virtual destructor); a private stand-in until include/
// has it
class NiNode
{
public:
    NiNode(unsigned int uiNumChildren);
    virtual ~NiNode();

private:
    uint8_t unknown008[0x138];
};

// src: PDB 1.10.155 (members, constants, the constructor and the virtual destructor); a private stand-in until
// include/ has it
class BSMasterParticleSystem : public NiNode
{
public:
    static const unsigned short MAX_ACTIVE_EMITTER_COUNT_DEFAULT = 20;
    static const unsigned int INVALID_INDEX = 0xFFFFFFFF;

    BSMasterParticleSystem();
    virtual ~BSMasterParticleSystem();

private:
    BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator> lEmitterObjList;
    BSTArray<NiParticles*, BSTArrayHeapAllocator> ChildParticles;
    unsigned int uiIndex;
    float fMasterPSysTime;
    unsigned short usActiveEmitterObjCount;
    unsigned short usMaxEmitterObj;
    unsigned short usMaxParticlesPerFrame;
    bool bDestroyWhenNotInUse;
};

// A master particle system with no children, empty emitter and particle lists, no index yet, its clock at zero and
// the default emitter limit.
BSMasterParticleSystem::BSMasterParticleSystem()
    : NiNode(0),
      uiIndex(INVALID_INDEX),
      fMasterPSysTime(0.0f),
      usActiveEmitterObjCount(0),
      usMaxEmitterObj(MAX_ACTIVE_EMITTER_COUNT_DEFAULT),
      usMaxParticlesPerFrame(0),
      bDestroyWhenNotInUse(false)
{
}
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x141cfa180  bsmain/BSMasterParticleSystem.cpp:360
namespace ns_BSMasterParticleSystem_UpdateDownwardPass {


template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t GetSize() const { return size; }
};


class NiNode {
public:
    virtual ~NiNode();
    virtual void UpdateDownwardPass(NiUpdateData& UpdateData, unsigned int uFlags);

    void* pUnknown008;
    void* pUnknown010;
    NiTimeController* pUnknown018;
    NiExtraDataContainer* pUnknown020;
    NiNode* pUnknown028;
    void* pUnknown030;
    void* pUnknown038;
    void* pUnknown040;
    void* pUnknown048;
    void* pUnknown050;
    void* pUnknown058;
    void* pUnknown060;
    void* pUnknown068;
    void* pUnknown070;
    void* pUnknown078;
    void* pUnknown080;
    void* pUnknown088;
    void* pUnknown090;
    void* pUnknown098;
    void* pUnknown0A0;
    void* pUnknown0A8;
    void* pUnknown0B0;
    void* pUnknown0B8;
    void* pUnknown0C0;
    void* pUnknown0C8;
    void* pUnknown0D0;
    void* pUnknown0D8;
    void* pUnknown0E0;
    void* pUnknown0E8;
    void* pUnknown0F0;
    void* pUnknown0F8;
    NiCollisionObject* pUnknown100;
    void* pUnknown108;
    void* pUnknown110;
    void* pUnknown118;
    void* pUnknown120;
    void* pUnknown128;
    void* pUnknown130;
    void* pUnknown138;
};

// The memory context of the current thread; scopes set it while they run.
extern __declspec(thread) uint32_t etMemContextS;

class MemoryContextScope {
public:
    explicit MemoryContextScope(uint32_t auiContext) : uiPreviousContext(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPreviousContext; }

private:
    uint32_t uiPreviousContext;
};

// The condition the emitter list is pruned with.
struct EmitterObjectExpired {
};

void BSTArray_ConditionalRemove_NiAVObject(BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator>* apArray, const EmitterObjectExpired& arCondition,
                   bool abPreserveOrder);

template <class T>
inline T NiMin(T a, T b) {
    return a < b ? a : b;
}

class BSMasterParticleSystem : public NiNode {
public:
    virtual void UpdateDownwardPass(NiUpdateData& UpdateData, unsigned int uFlags);

protected:
    bool ChildHasActiveParticles() const;

    BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator> lEmitterObjList;
    BSTArray<NiParticles*, BSTArrayHeapAllocator> ChildParticles;
    unsigned int uiIndex;
    float fMasterPSysTime;
    unsigned short usActiveEmitterObjCount;
    unsigned short usMaxEmitterObj;
    unsigned short usMaxParticlesPerFrame;
    bool bDestroyWhenNotInUse;
};

// src: PC_PDB_2019 0x141cfa180
void BSMasterParticleSystem::UpdateDownwardPass(NiUpdateData& UpdateData, unsigned int uFlags) {
    MemoryContextScope kContext(62);
    EmitterObjectExpired kCondition;
    BSTArray_ConditionalRemove_NiAVObject(&lEmitterObjList, kCondition, true);

    usActiveEmitterObjCount = NiMin<unsigned short>(static_cast<unsigned short>(lEmitterObjList.GetSize()), usMaxEmitterObj);

    if (usActiveEmitterObjCount || ChildHasActiveParticles()) {
        fMasterPSysTime += UpdateData.fTime;
        float fSavedTime = UpdateData.fTime;
        UpdateData.fTime = fMasterPSysTime;
        NiNode::UpdateDownwardPass(UpdateData, uFlags);
        UpdateData.fTime = fSavedTime;
    }
}
}   // namespace ns_BSMasterParticleSystem_UpdateDownwardPass
