// Functions of gamebryo/corelibs/nimain/NiSkinInstance in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiObject.h"
#include "NiRefObject.h"
#include "NiExtraData.h"
#include "NiTransform.h"
#include "NiPointer.h"
#include "NiObjectNET.h"
#include "types/NiTimeController.h"
#include "types/NiNode.h"
#include "types/NiSkinData.h"
#include "types/NiSkinPartition.h"
#include "NiAVObject.h"
#include "types/BSFlattenedBoneRef.h"
#include "types/NiSkinInstance.h"

// @f4 0x141bcdf40  gamebryo/corelibs/nimain/NiSkinInstance.cpp:173
namespace ns_NiSkinInstance_CreateObject {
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
class NiSkinInstance : public NiObject {
public:
    // NiSkinInstance::NiSkinInstance  // src: modding community (Buffout 4 PDB)
    NiSkinInstance* NiSkinInstance_ctor();

    static NiObject* CreateObject();
};

// Makes an empty object for the stream loader.  src: modding community (Buffout 4 PDB)
NiObject* NiSkinInstance::CreateObject()
{
    MemoryContextScope context(61);
    void* memory = GetMemoryManager().Allocate(0x98, 0x10, true);  // sizeof(NiSkinInstance)
    if (memory) {
        return static_cast<NiSkinInstance*>(memory)->NiSkinInstance_ctor();
    }
    return 0;
}
}   // namespace ns_NiSkinInstance_CreateObject

// @f4 0x141bce090  gamebryo/corelibs/nimain/NiSkinInstance.cpp:483






// src: PC_PDB_2019 (anonymous namespace) FindFlattenedBoneReferenceFromWorldPointer
struct FindFlattenedBoneReferenceFromWorldPointer
{
    const NiTransform* pkWorldTrans;
    NiAVObject* pkSkipNode;
    BSFlattenedBoneRef* pkOutBoneRef;
};

// BSVisit::TraverseScenegraphAVObjects<(anonymous namespace)::FindFlattenedBoneReferenceFromWorldPointer>
int BSVisit_TraverseScenegraphAVObjects_FindFlattenedBoneReferenceFromWorldPointer(NiAVObject* apObject, FindFlattenedBoneReferenceFromWorldPointer& arVisitor);


// src: PC_PDB_2019 0x141bce090
bool NiSkinInstance::GetFlattenedBoneReference(unsigned int auiBone, BSFlattenedBoneRef& arOutBoneRef) const
{
    bool bFound = false;
    NiAVObject* pkBone = m_ppkBones[auiBone];
    if (pkBone) {
        NiPointer<NiAVObject> spBone = pkBone;
        bFound = true;
        arOutBoneRef.spBaseObj = spBone;
        arOutBoneRef.iBone = -1;
    } else {
        const NiTransform* pkWorldTrans = m_ppkBoneWorldTransforms[auiBone];
        if (pkWorldTrans) {
            NiAVObject* pkPrev = 0;
            NiAVObject* pkCur = m_pkRootParent;
            while (pkCur && !bFound) {
                FindFlattenedBoneReferenceFromWorldPointer visitor = { pkWorldTrans, pkPrev, &arOutBoneRef };
                if (BSVisit_TraverseScenegraphAVObjects_FindFlattenedBoneReferenceFromWorldPointer(pkCur, visitor) == 1) {
                    bFound = true;
                } else {
                    pkPrev = pkCur;
                    pkCur = pkCur->m_pkParent;
                }
            }
        }
        if (!bFound) {
            arOutBoneRef.spBaseObj = 0;
            arOutBoneRef.iBone = -1;
        }
    }
    return bFound;
}
