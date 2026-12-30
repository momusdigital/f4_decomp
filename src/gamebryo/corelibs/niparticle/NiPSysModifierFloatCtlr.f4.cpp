// Functions of gamebryo/corelibs/niparticle/NiPSysModifierFloatCtlr in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>

// @f4 0x141c80080  gamebryo/corelibs/niparticle/NiPSysModifierFloatCtlr.cpp:37
// src: PC_PDB_2019 0x141c80080

class MemoryManager
{
public:
    void* Allocate(size_t auiSize, uint32_t auiAlignment, bool abAligned);
    static MemoryManager& GetSingleton();
protected:
    static void UpdateInitState(char* apManager, uint32_t* apState);
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        UpdateInitState((char*)&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}

class NiInterpolator;

class NiFloatInterpolator
{
public:
    NiFloatInterpolator(float fPoseValue);
    static void* operator new(size_t uiSize) { return MemoryManager::GetSingleton().Allocate(uiSize, 0, false); }
    static void operator delete(void* p);
    char data[0x30];
};

class NiPSysModifierFloatCtlr
{
public:
    virtual void V0();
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
    virtual void Start();
    virtual void Stop();
    virtual void Update();
    virtual void SetTarget();
    virtual void IsTransformController();
    virtual void IsVertexController();
    virtual void ComputeScaledTime();
    virtual void OnPreDisplay();
    virtual void IsStreamable();
    virtual void TargetIsRequiredType();
    virtual void GetInterpolatorCount();
    virtual void GetInterpolatorID();
    virtual void GetInterpolatorIndex();
    virtual void GetInterpolatorIndexFx();
    virtual void GetInterpolator();
    virtual void SetInterpolator();
    virtual void ResetTimeExtrema();
    virtual void GetCtlrID();
    virtual void V58();
    virtual void SynchronizePoseInterpolator();
    virtual void CreateBlendInterpolator();
    virtual void GuaranteeTimeRange();
    virtual void InterpolatorIsCorrectType();
    virtual void InterpTargetIsCorrectType();
    virtual void HandleReset();
    virtual void GetTargetFloatValue(float& fValue); // slot 65
    virtual NiInterpolator* CreatePoseInterpolator(unsigned short usIndex);
};

NiInterpolator* NiPSysModifierFloatCtlr::CreatePoseInterpolator(unsigned short usIndex)
{
    float fValue;
    GetTargetFloatValue(fValue);
    return (NiInterpolator*)new NiFloatInterpolator(fValue);
}
