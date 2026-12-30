// BSSceneGraph: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiPointer.h"
#include "types/NiNode.h"

class BSCullingProcess;
class NiCamera;
class NiRTTI;
class NiVisibleArray;

class BSSceneGraph : public NiNode
{
public:
    virtual ~BSSceneGraph();
    virtual float GetFarDistance();
    virtual float GetNearDistance();
    virtual void SetViewDistanceBasedOnFrameRate(float);
    virtual const NiRTTI *GetRTTI() const;
    void SetCameraScene();

    NiPointer<NiCamera> spCamera;   // 0x140
    NiVisibleArray *pVisArray;   // 0x148
    BSCullingProcess *pCuller;   // 0x150
    bool bMenuSceneGraph;   // 0x158
    float fCurrentFOV;   // 0x15c

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    bool QMenuSceneGraph() const;
    BSCullingProcess *GetCullingProcess();
};   // 0x160
