// Functions of bsmain/BSParticleSystemManager in the original source (src: PDB 1.10.155).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiObject.h"
#include "Setting.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include <intrin.h>
#include "NiRefObject.h"
#include <new>
#include "NiPointer.h"
#include "BSTArray_inst.h"
#include "NiAVObject.h"
#include "types/NiNode.h"
#include "types/BSValueNode.h"

// @f4 0x141cd5970  bsmain/BSParticleSystemManager.cpp:781
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BSParticleSystemManager_CreateClone {
#define BSTARRAY_SPECIAL_MEMBERS

extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned int MemoryManager_Instance_uiinitFence;
// MemoryManager::UpdateInitState (protected static in the game)
void MemoryManager_UpdateInitState(MemoryManager* apManager, unsigned int* apInitState);

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}

// Sets the thread's memory context for the allocations made while it is in scope.
class MemoryContextScope
{
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }
    uint32_t uiPrevious;
};

class NiCloningProcess;



class __declspec(align(16)) NiAVObject : public NiObject
{
public:
    void* operator new(size_t auiSize) { return GetMemoryManager().Allocate(auiSize, 0x10, true); }
    void operator delete(void* apMemory) { GetMemoryManager().Deallocate(apMemory, true); }
};

class NiNode : public NiAVObject
{
public:
    NiNode(unsigned int auiNumChildren);
    void CopyMembers(NiNode* apDest, NiCloningProcess& arCloning);
    char cUnk10[0x130];
};


class BSParticleSystem;

class BSParticleSystemManager : public NiNode
{
public:
    BSParticleSystemManager() : NiNode(0) {}
    virtual NiObject* CreateClone(NiCloningProcess& arCloning);
    BSTArray<BSParticleSystem*, BSTArrayHeapAllocator> kParticleSystems;   // +0x140
};

// src: PC_PDB_2019 0x141cd5970
NiObject* BSParticleSystemManager::CreateClone(NiCloningProcess& kCloning)
{
    MemoryContextScope kContext(0x3B);
    BSParticleSystemManager* pkClone = new BSParticleSystemManager;
    NiNode::CopyMembers(pkClone, kCloning);
    return pkClone;
}
}   // namespace ns_BSParticleSystemManager_CreateClone
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x141cd6460  bsmain/BSParticleSystemManager.cpp:758
namespace ns_BSParticleSystemManager_MakeMasterParticleSystem {
class NiAVObject
{
public:
    virtual ~NiAVObject();
};

class NiNode : public NiAVObject
{
};

extern char MemoryManager_Instance_cbuffer[1];
extern unsigned int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* apBuffer, unsigned int* apInitFence);

class BSMasterParticleSystem : public NiNode
{
public:
    uint8_t pad08[0x178];

    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void V3();
    virtual void V4();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual void IsGeometry();
    virtual void IsTriStrips();
    virtual void IsTriShape();
    virtual void IsDynamicTriShape();
    virtual void IsSegmentedTriShape();
    virtual void IsSubIndexTriShape();
    virtual void IsNiGeometry();
    virtual void IsNiTriBasedGeom();
    virtual void IsNiTriShape();
    virtual void IsParticlesGeom();
    virtual void IsParticleSystem();
    virtual void IsLinesGeom();
    virtual void IsLight();
    virtual void IsBhkNiCollisionObject();
    virtual void IsBhkBlendCollisionObject();
    virtual void IsBhkRigidBody();
    virtual void IsBhkLimitedHingeConstraint();
    virtual void IsbhkNPCollisionObject();
    virtual void CreateClone();
    virtual void LoadBinary();
    virtual void LinkObject();
    virtual void RegisterStreamables();
    virtual void SaveBinary();
    virtual void IsEqual();
    virtual void ProcessClone();
    virtual void PostLinkObject();
    virtual void StreamCanSkip();
    virtual void GetStreamableRTTI();
    virtual void GetBlockAllocationSize();
    virtual void GetGroup();
    virtual void SetGroup();
    virtual void IsNiControllerManager();
    virtual void UpdateControllers();
    virtual void PerformOp();
    virtual void AttachProperty();
    virtual void SetMaterialNeedsUpdate();
    virtual void SetDefaultMaterialNeedsUpdateFlag();
    virtual void SetAppCulled();
    virtual void GetObjectByName();
    virtual void SetSelectiveUpdateFlags();
    virtual void UpdateDownwardPass();
    virtual void UpdateSelectedDownwardPass();
    virtual void UpdateRigidDownwardPass();
    virtual void UpdateWorldBound();
    virtual void UpdateWorldData();
    virtual void UpdateTransformAndBounds();
    virtual void UpdateTransforms();
    virtual void PreAttachUpdate();
    virtual void PostAttachUpdate();
    virtual void OnVisible();
    virtual void AttachEmitter(NiNode* apBaseNode, bool abFlag);

    static void* operator new(size_t auiSize)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer)->Allocate(auiSize, 0x10, true);
    }

    BSMasterParticleSystem();
    void UpdateParticleSystemList();
};

extern bool BSParticleSystemManager_CheckEmitterRecurse(NiAVObject* apBaseNode, BSMasterParticleSystem* apMaster);
extern bool BSParticleSystemManager_ReplaceEmitterRecurse(NiAVObject* apBaseNode, BSMasterParticleSystem* apMaster);

class BSParticleSystemManager : public NiNode
{
public:
    static BSMasterParticleSystem* MakeMasterParticleSystem(NiNode* apBaseNode);
};

// src: PC_PDB_2019 0x141cd6460
BSMasterParticleSystem* BSParticleSystemManager::MakeMasterParticleSystem(NiNode* apBaseNode)
{
    BSMasterParticleSystem* pMaster = nullptr;

    if (BSParticleSystemManager_CheckEmitterRecurse(apBaseNode, nullptr))
    {
        pMaster = new BSMasterParticleSystem();
        BSParticleSystemManager_ReplaceEmitterRecurse(apBaseNode, pMaster);
        pMaster->AttachEmitter(apBaseNode, true);
        pMaster->UpdateParticleSystemList();
    }

    return pMaster;
}
}   // namespace ns_BSParticleSystemManager_MakeMasterParticleSystem

// @f4 0x141cd7060
namespace ns_BSParticleSystemManager_QueuedMPS_dtor {



template <class T, class A> class BSTArray : public A, public BSTArrayBase {
public:
    ~BSTArray();
};

namespace BSModelDB {
    struct DBTraits {};
}

namespace BSResource {
    struct EntryBase;

    template <class T, class A> class Entry {};

    template <class D> class EntryDB;

    template <class D, class DB> struct EntryDBTraits {
        struct CArgs {};
    };

    struct EntryDBBaseUtil {
        static bool ReleaseEntryAction(EntryBase* apEntry);
    };

    template <class T> class EntryQueue {
    public:
        void* pHead;
        void* pTail;
        uint32_t uiCount;
        void Push(T* apEntry);
    };

    template <class T, class DB> class RHandleType {
    public:
        ~RHandleType();

        T* pEntry;
    };
}

typedef BSResource::EntryDB<BSModelDB::DBTraits> ModelDB;
typedef BSResource::Entry<NiPointer<NiNode>, BSResource::EntryDBTraits<BSModelDB::DBTraits, ModelDB>::CArgs> ModelEntry;

extern "C" ModelDB* BSTSingletonSDMBase_pinstanceS_BSModelDB;

namespace BSResource {
    template <> class EntryDB<BSModelDB::DBTraits> {
    public:
        uint8_t unk000[0x88700];
        EntryQueue<ModelEntry> aQueues[512];
        uint32_t uiQueueIndex;
    };

    template <>
    inline RHandleType<ModelEntry, ModelDB>::~RHandleType() {
        ModelEntry* pEntry = this->pEntry;
        if (pEntry) {
            ModelDB* pDB = BSTSingletonSDMBase_pinstanceS_BSModelDB;
            if (EntryDBBaseUtil::ReleaseEntryAction((EntryBase*)pEntry)) {
                // The ring slot before the current one; kept as add/and like the shipped code.
                const uint64_t& ruiPrev = pDB->uiQueueIndex + 511;
                pDB->aQueues[ruiPrev & 511].Push(pEntry);
            }
        }
    }
}

class BSParticleSystemManager {
public:
    class QueuedMPS {
    public:
        ~QueuedMPS();

        BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator> pEmitters;
        BSResource::RHandleType<ModelEntry, ModelDB> Handle;
        NiPointer<BSValueNode> spValueNode;
        uint32_t uiParticleCap;
        uint32_t uiIndex;
        bool bAlwaysLoaded;
    };
};

// src: PC_PDB_2019 0x141cd7060
BSParticleSystemManager::QueuedMPS::~QueuedMPS() {
}
}   // namespace ns_BSParticleSystemManager_QueuedMPS_dtor
