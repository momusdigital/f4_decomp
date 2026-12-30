// BSParticleSystemManager: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiAVObject.h"
#include "NiPointer.h"
#include "types/NiNode.h"

class BSMasterParticleSystem;
class NiAVObject;
class NiCloningProcess;
class NiNode;
class NiObject;
class NiRTTI;

class NiUpdateData;
class BSParticleSystemManager : public NiNode
{
public:
    virtual ~BSParticleSystemManager();
    virtual const NiRTTI *GetRTTI() const;
    virtual NiObject *CreateClone(NiCloningProcess &);
    virtual void DetachChild(NiAVObject *, NiPointer<NiAVObject> &);
    virtual void DetachChild(NiAVObject *);
    virtual void DetachChildAt(unsigned int, NiPointer<NiAVObject> &);
    virtual void DetachChildAt(unsigned int);
    void AddEmitter(unsigned int, NiAVObject *);
    void ClearAllParticles();
    void FlushAddQueue();
    static BSMasterParticleSystem *MakeMasterParticleSystem(NiNode *);
    static bool CheckEmitterRecurse(NiAVObject *, BSMasterParticleSystem *);

    __declspec(align(8)) uint8_t AddQueue[0x18];   // BSTArray<BSParticleSystemManager::QueuedMPS *,BSTArrayHeapAllocator>, 0x140

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void UpdateChild(NiUpdateData &, unsigned int);
    void UpdateAll(NiUpdateData &);
    static bool IsValidMasterParticleSystem(NiAVObject *);
    void RemoveMasterParticleSystem(unsigned int);
    void RemoveMasterParticleSystem(BSMasterParticleSystem *);
    BSMasterParticleSystem *GetMasterParticleSystem(unsigned int) const;
    static BSParticleSystemManager *GetMasterParticleSystemManager();
    static void FreeMasterParticleSystemManager();
    unsigned int FindChildIndex(NiAVObject *);
    static bool ReplaceEmitterRecurse(NiAVObject *, BSMasterParticleSystem *);
};   // 0x160
