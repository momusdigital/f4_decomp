#include "f4_common.h"
#include "types/RagDollBone.h"

struct NiNode;
struct NiAVObject;
struct TESObjectREFR;
class RagDollData;

extern "C" {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(unsigned char* buffer, unsigned* fence);
void MemoryManager_Deallocate(unsigned char* buffer, void* block, bool bForce);
unsigned char RagDollData_CountRagDollBones(NiNode* node);
void RagDollData_UpdateRagDollDataFromNode(RagDollData* data, NiNode* node, unsigned int* boneIndex, bool bInitial);
void* operator_new_array(size_t size);
}

inline void* operator new[](size_t size)
{
    return operator_new_array(size);
}


struct NiNodeVTable
{
    void* reserved[4];
    NiNode* (*IsNode_2)(NiAVObject* object);
};

struct NiAVObject
{
    NiNodeVTable* vtable;
};

struct TESObjectREFRVTable
{
    void* reserved[0x460 / 8];
    NiAVObject* (*Get3D)(TESObjectREFR* ref);
};

struct TESObjectREFR
{
    TESObjectREFRVTable* vtable;
};

class __declspec(align(8)) RagDollData
{
public:
    unsigned char iBoneCount;
    unsigned char pad0[7];
    RagDollBone* pBoneArray;
    float pad1[4];

protected:
    void CreateRagDollBoneArray(TESObjectREFR* apRef);
};

void RagDollData::CreateRagDollBoneArray(TESObjectREFR* apRef) // src: PC_PDB_2019 0x1401e3a20
{
    RagDollBone* pBoneArray = this->pBoneArray;
    this->iBoneCount = 0;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, pBoneArray, false);

    if (apRef == nullptr || apRef->vtable->Get3D(apRef) == nullptr)
        return;

    NiAVObject* model = apRef->vtable->Get3D(apRef);
    NiNode* node;
    if (model != nullptr)
        node = model->vtable->IsNode_2(model);
    else
        node = nullptr;

    unsigned char boneCount = RagDollData_CountRagDollBones(node);
    this->iBoneCount = boneCount;
    if (boneCount == 0)
        return;

    this->pBoneArray = new RagDollBone[boneCount];
    unsigned int ibone = 0;
    RagDollData_UpdateRagDollDataFromNode(this, node, &ibone, true);
}
