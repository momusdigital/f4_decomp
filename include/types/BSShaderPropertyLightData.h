// BSShaderPropertyLightData: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"

class BSFadeNode;
class BSLight;
class BSShaderProperty;
class NiBound;
class ShadowSceneNode;

class NiLight;
class NiPoint3;
class BSShaderPropertyLightData
{
public:
    void RemoveFromLights(BSFadeNode *);
    void AttachLight(BSLight *, NiBound *);
    void RemoveLight(BSLight *);
    unsigned int GetNumberofLights() const;
    unsigned int GetNumberofShadowLights(BSShaderProperty *);
    void RemoveFencedLights(BSFadeNode *);
    unsigned int CreateActiveLightList(BSLight **, unsigned int, ShadowSceneNode *, bool);

    unsigned int uiLightListFence;   // 0x0
    unsigned int uiShadowAccumFlags;   // 0x4
    unsigned int uiLightListChanged;   // 0x8
    BSTArray<BSLight *,BSTArrayHeapAllocator> lLightList;   // 0x10

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    unsigned int QLightListChanged() const;
    void SetLightListChanged(unsigned int);
    unsigned int QShadowAccumFlags() const;
    bool IsAttachedToLight(BSLight *, NiBound *, unsigned int &) const;
    bool AreLightsSorted(NiBound *);
    float GetTotaledLuminanceAtPoint(const NiPoint3 &, NiLight *, unsigned int) const;
    unsigned int GetNumberofActiveLights() const;
    void FenceAllLights();
    bool QAnyShadowAccumFlag() const;
};   // 0x28
