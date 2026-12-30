// BSMasterParticleSystem: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "NiAVObject.h"
#include "NiPointer.h"
#include "types/NiNode.h"

class NiAVObject;
class NiCloningProcess;
class NiObject;
class NiParticles;
class NiRTTI;
class NiUpdateData;

class NiPSysVolumeEmitter;
class BSMasterParticleSystem : public NiNode
{
public:
    virtual ~BSMasterParticleSystem();
    virtual const NiRTTI *GetRTTI() const;
    virtual NiObject *CreateClone(NiCloningProcess &);
    static NiObject *CreateObject();
    virtual void UpdateDownwardPass(NiUpdateData &, unsigned int);
    virtual void UpdateRigidDownwardPass(NiUpdateData &, unsigned int);
    void AddEmitterObj(NiAVObject *);
    void UpdateParticleSystemList();
    static bool IsMasterParticleSystem(NiParticles *);
    bool ChildHasActiveParticles() const;

    BSTArray<NiPointer<NiAVObject>,BSTArrayHeapAllocator> lEmitterObjList;   // 0x140
    BSTArray<NiParticles *,BSTArrayHeapAllocator> ChildParticles;   // 0x158
    unsigned int uiIndex;   // 0x170
    float fMasterPSysTime;   // 0x174
    unsigned short usActiveEmitterObjCount;   // 0x178
    unsigned short usMaxEmitterObj;   // 0x17a
    unsigned short usMaxParticlesPerFrame;   // 0x17c
    bool bDestroyWhenNotInUse;   // 0x17e

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void CopyMembers(BSMasterParticleSystem *, NiCloningProcess &);
    void SetMaxEmitterObj(unsigned short);
    void ClearAllEmitterObj();
    void ClearAllParticles();
    void EmitParticles(NiPSysVolumeEmitter *, float, unsigned int, const float *, unsigned int);
    unsigned int GetChildParticleCount() const;
    void ClearUnreferencedEmitters();
};   // 0x180
