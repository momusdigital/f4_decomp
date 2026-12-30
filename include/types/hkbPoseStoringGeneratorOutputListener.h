// hkbPoseStoringGeneratorOutputListener: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkBool.h"
#include "types/hkbGeneratorOutputListener.h"

class hkbGeneratorOutput;
class hkbNode;

class hkbPoseStoringGeneratorOutputListener : public hkbGeneratorOutputListener
{
public:
    virtual ~hkbPoseStoringGeneratorOutputListener();
    virtual void handleOutput(const hkbNode &, const hkbGeneratorOutput &);
    void recomputeNodeToIndexMap();

    __declspec(align(8)) uint8_t m_storedPoses[0x10];   // hkArray<hkbPoseStoringGeneratorOutputListener::StoredPose *,hkContainerHeapAllocator>, 0x10
    hkBool m_dirty;   // 0x20
    void *m_nodeToIndexMap;   // hkPointerMap<hkbNode const *,int,hkContainerHeapAllocator> *, 0x28
};   // 0x30
