// hkbClientCharacterState: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "havok_base.h"
#include "types/hkBool.h"
#include "types/hkQsTransformf.h"
#include "types/hkStringPtr.h"

class hkbClientCharacterState : public hkReferencedObject
{
public:
    virtual ~hkbClientCharacterState();

    __declspec(align(8)) uint8_t m_deformableSkinIds[0x10];   // hkArray<unsigned __int64,hkContainerHeapAllocator>, 0x10
    __declspec(align(8)) uint8_t m_rigidSkinIds[0x10];   // hkArray<unsigned __int64,hkContainerHeapAllocator>, 0x20
    __declspec(align(8)) uint8_t m_externalEventIds[0x10];   // hkArray<short,hkContainerHeapAllocator>, 0x30
    __declspec(align(8)) uint8_t m_auxiliaryInfo[0x10];   // hkArray<hkRefPtr<hkbAuxiliaryNodeInfo>,hkContainerHeapAllocator>, 0x40
    __declspec(align(8)) uint8_t m_activeEventIds[0x10];   // hkArray<short,hkContainerHeapAllocator>, 0x50
    __declspec(align(8)) uint8_t m_activeVariableIds[0x10];   // hkArray<short,hkContainerHeapAllocator>, 0x60
    unsigned __int64 m_characterId;   // 0x70
    hkStringPtr m_instanceName;   // 0x78
    hkStringPtr m_templateName;   // 0x80
    hkStringPtr m_fullPathToProject;   // 0x88
    hkStringPtr m_localScriptsPath;   // 0x90
    hkStringPtr m_remoteScriptsPath;   // 0x98
    __declspec(align(8)) uint8_t m_behaviorData[0x8];   // hkRefPtr<hkbBehaviorGraphData>, 0xa0
    __declspec(align(8)) uint8_t m_behaviorInternalState[0x8];   // hkRefPtr<hkbBehaviorGraphInternalState>, 0xa8
    void *m_nodeIdToInternalStateMap;   // hkPointerMap<unsigned short,hkReferencedObject *,hkContainerHeapAllocator> *, 0xb0
    hkBool m_visible;   // 0xb8
    float m_elapsedSimulationTime;   // 0xbc
    __declspec(align(8)) uint8_t m_skeleton[0x8];   // hkRefPtr<hkaSkeleton>, 0xc0
    hkQsTransformf m_worldFromModel;   // 0xd0
    __declspec(align(8)) uint8_t m_poseModelSpace[0x10];   // hkArray<hkQsTransformf,hkContainerHeapAllocator>, 0x100
    __declspec(align(8)) uint8_t m_rigidAttachmentTransforms[0x10];   // hkArray<hkQsTransformf,hkContainerHeapAllocator>, 0x110
};   // 0x120
