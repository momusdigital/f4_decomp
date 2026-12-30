// Functions of shared/distantterrain/BGSDistantTreeBlock in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiRefObject.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include <intrin.h>
#include "NiPointer.h"
#include "types/BGSTerrainNode.h"

// @f4 0x1407afe80  shared/distantterrain/BGSDistantTreeBlock.cpp:298
extern __declspec(thread) unsigned etMemContextS;
struct MemoryContext {
    unsigned previous;
    explicit MemoryContext(unsigned context) : previous(etMemContextS) { etMemContextS = context; }
    ~MemoryContext() { etMemContextS = previous; }
};

extern char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(char* apInstanceBuffer, unsigned* apuiInitFence);
extern void BSTArrayBase_dtor(BSTArrayBase*);
extern void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator*);


class NiAVObject : public NiRefObject {
public:
    virtual void GetRTTI(); virtual void Unk03(); virtual void Unk04(); virtual void IsSwitchNode(); virtual void IsFadeNode(); virtual void IsMultiBoundNode(); virtual void IsGeometry(); virtual void IsTriStrips(); virtual void IsTriShape(); virtual void IsDynamicTriShape(); virtual void IsSegmentedTriShape(); virtual void IsSubIndexTriShape(); virtual void IsNiGeometry(); virtual void IsNiTriBasedGeom(); virtual void IsNiTriShape(); virtual void IsParticlesGeom(); virtual void IsParticleSystem(); virtual void IsLinesGeom(); virtual void IsLight(); virtual void IsBhkNiCollisionObject(); virtual void IsBhkBlendCollisionObject(); virtual void IsBhkRigidBody(); virtual void IsBhkLimitedHingeConstraint(); virtual void IsbhkNPCollisionObject(); virtual void CreateClone(); virtual void LoadBinary(); virtual void LinkObject(); virtual void RegisterStreamables(); virtual void SaveBinary(); virtual void IsEqual(); virtual void ProcessClone(); virtual void PostLinkObject(); virtual void StreamCanSkip(); virtual void GetStreamableRTTI(); virtual void GetBlockAllocationSize(); virtual void GetGroup(); virtual void SetGroup(); virtual void IsNiControllerManager(); virtual void UpdateControllers(); virtual void PerformOp(); virtual void AttachProperty(); virtual void SetMaterialNeedsUpdate(); virtual void SetDefaultMaterialNeedsUpdateFlag(); virtual void Unk2D(); virtual void GetObjectByName(); virtual void SetSelectiveUpdateFlags(); virtual void UpdateDownwardPass(); virtual void UpdateSelectedDownwardPass(); virtual void UpdateRigidDownwardPass(); virtual void UpdateWorldBound(); virtual void UpdateWorldData(); virtual void UpdateTransformAndBounds(); virtual void UpdateTransforms(); virtual void PreAttachUpdate(); virtual void PostAttachUpdate(); virtual void OnVisible(); virtual void UpdatePropertyControllers(); virtual void GetSegmentData(); virtual void SetSegmentData(); virtual void GetCustomIndexBuffer(); virtual void IsBSCombinedTriShape(); virtual void IsBSMergeInstancedTriShape(); virtual void IsMultiIndexTriShape(); virtual void GetRenderableTris(); virtual void BeginAddingInstances(); virtual void AddInstances(); virtual void DoneAddingInstances(); virtual void GetIsAddingInstances(); virtual void AddGroup();
    virtual void SetAppCulled(bool abAppCulled);
};

class NiNode : public NiRefObject {
public:
    virtual void GetRTTI(); virtual void Unk03(); virtual void Unk04(); virtual void IsSwitchNode(); virtual void IsFadeNode(); virtual void IsMultiBoundNode(); virtual void IsGeometry(); virtual void IsTriStrips(); virtual void IsTriShape(); virtual void IsDynamicTriShape(); virtual void IsSegmentedTriShape(); virtual void IsSubIndexTriShape(); virtual void IsNiGeometry(); virtual void IsNiTriBasedGeom(); virtual void IsNiTriShape(); virtual void IsParticlesGeom(); virtual void IsParticleSystem(); virtual void IsLinesGeom(); virtual void IsLight(); virtual void IsBhkNiCollisionObject(); virtual void IsBhkBlendCollisionObject(); virtual void IsBhkRigidBody(); virtual void IsBhkLimitedHingeConstraint(); virtual void IsbhkNPCollisionObject(); virtual void CreateClone(); virtual void LoadBinary(); virtual void LinkObject(); virtual void RegisterStreamables(); virtual void SaveBinary(); virtual void IsEqual(); virtual void ProcessClone(); virtual void PostLinkObject(); virtual void StreamCanSkip(); virtual void GetStreamableRTTI(); virtual void GetBlockAllocationSize(); virtual void GetGroup(); virtual void SetGroup(); virtual void IsNiControllerManager(); virtual void UpdateControllers(); virtual void PerformOp(); virtual void AttachProperty(); virtual void SetMaterialNeedsUpdate(); virtual void SetDefaultMaterialNeedsUpdateFlag(); virtual void SetAppCulled(); virtual void GetObjectByName(); virtual void SetSelectiveUpdateFlags(); virtual void UpdateDownwardPass(); virtual void UpdateSelectedDownwardPass(); virtual void UpdateRigidDownwardPass(); virtual void UpdateWorldBound(); virtual void UpdateWorldData(); virtual void UpdateTransformAndBounds(); virtual void UpdateTransforms(); virtual void PreAttachUpdate(); virtual void PostAttachUpdate(); virtual void OnVisible(); virtual void AttachChild(); virtual void InsertChildAt(); virtual void Unk3C();
    virtual void DetachChild(NiAVObject* apChild);
};
extern NiNode* BGSTerrainManager_spTreeNode;


template <class T> struct BSTArray : BSTArrayHeapAllocator, BSTArrayBase {
    ~BSTArray() {
        if (data) {
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
        BSTArrayHeapAllocator_dtor(this);
    }
    void Clear() {
        if (data) {
            Deallocate();
            size = 0;
        }
    }
    T& operator[](unsigned i) { return static_cast<T*>(data)[i]; }
};

extern void BSTScatterTableKernel_NoOpFunctor_InstanceData(void* apKey, void* apValue);

template <class K, class V> struct BSTHashMap {
    struct Entry {
        K key;
        V value;
        Entry* next;
    };
    unsigned __int64 pad00;
    unsigned pad08, capacity, free, lastFree;
    Entry* sentinel;
    void* allocator;
    Entry* entries;

    void Clear() {
        if (entries) {
            Entry* e = entries;
            unsigned n = capacity;
            while (n) {
                --n;
                if (e->next) {
                    BSTScatterTableKernel_NoOpFunctor_InstanceData(&e->key, &e->value);
                    e->next = 0;
                }
                ++e;
            }
        } else {
            capacity = 0;
        }
        free = capacity;
        lastFree = capacity;
    }
};


class BGSDistantTreeBlock {
public:
    struct InstanceData;
    struct TreeGroup {
        NiPointer<NiAVObject> spGeometry;
        BSTArray<void*> Instances;

        static void operator delete(void* block) {
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer)->Deallocate(block, false);
        }
    };

    BSTArray<TreeGroup*> TreeGroups;
    BSTHashMap<unsigned, InstanceData*> InstanceMap;
    BSTHashMap<unsigned, TreeGroup*> NextGroup;
    BGSTerrainNode* pNode;
    bool bDoneLoading;
    bool bAttached;
    bool bAllVisible;

    void ClearTrees();
};

// src: PC_PDB_2019 0x1407afe80
void BGSDistantTreeBlock::ClearTrees() {
    MemoryContext context(0x53);
    for (unsigned i = 0; i < TreeGroups.size; ++i) {
        if (TreeGroups[i]->spGeometry)
            TreeGroups[i]->spGeometry->SetAppCulled(false);
        TreeGroups[i]->Instances.Clear();
        if (BGSTerrainManager_spTreeNode && TreeGroups[i]->spGeometry) {
            BGSTerrainManager_spTreeNode->DetachChild(TreeGroups[i]->spGeometry);
            TreeGroups[i]->spGeometry = 0;
        }
        delete TreeGroups[i];
    }
    TreeGroups.Clear();
    InstanceMap.Clear();
}
