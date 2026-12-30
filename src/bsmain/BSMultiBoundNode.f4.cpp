// Functions of bsmain/BSMultiBoundNode in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "types/NiCloningProcess.h"
#include "types/BSMultiBound.h"

// @f4 0x141cd8430  bsmain/BSMultiBoundNode.cpp:127
namespace ns_BSMultiBoundNode_CreateClone {
// src: PC_PDB_2019 0x141cd8430

class BSMultiBoundNode;

class MemoryManager {
public:
    void* Allocate(unsigned __int64 auiSize, unsigned int auiAlignment, bool abAligned);

protected:
    static void UpdateInitState(char* apManager, unsigned int* apState);

    friend class BSMultiBoundNode;
};

extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;

class NiObject {
public:
    virtual ~NiObject();
};

class BSNiNode : public NiObject {
public:
    BSNiNode();
    uint8_t unk008[0x140 - 0x008];
};


class BSMultiBoundNode : public BSNiNode {
public:
    BSMultiBoundNode() : spMultiBound(0), uiCullingMode(0), fLastAccumTime(0.0f) {}

    static void* operator new(size_t auiSize)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager::UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer)->Allocate(auiSize, 0x10, true);
    }
    static void operator delete(void*) {}

    virtual NiObject* CreateClone(NiCloningProcess& arCloneData);
    void CopyMembers(BSMultiBoundNode* apDest, NiCloningProcess& arCloneData);

    BSMultiBound* spMultiBound;
    unsigned int uiCullingMode;
    float fLastAccumTime;
};

// Makes an empty multibound node and copies this node into it.
NiObject* BSMultiBoundNode::CreateClone(NiCloningProcess& arCloneData)
{
    BSMultiBoundNode* pClone = new BSMultiBoundNode;
    CopyMembers(pClone, arCloneData);
    return pClone;
}
}   // namespace ns_BSMultiBoundNode_CreateClone
