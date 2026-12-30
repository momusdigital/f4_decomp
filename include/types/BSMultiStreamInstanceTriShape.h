// BSMultiStreamInstanceTriShape: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "types/BSInstanceTriShape.h"

class BSIStream;
class BSOStream;
class NiCamera;
class NiCloningProcess;
class NiObject;
class NiRTTI;

class BSMultiStreamInstanceTriShape : public BSInstanceTriShape
{
public:
    virtual ~BSMultiStreamInstanceTriShape();
    virtual const NiRTTI *GetRTTI() const;
    virtual NiObject *CreateClone(NiCloningProcess &);
    virtual void BeginAddingInstances(unsigned int);
    virtual void AddInstances(unsigned int, unsigned short *);
    virtual void DoneAddingInstances(BSTArray<unsigned int,BSTArrayHeapAllocator> &);
    virtual bool GetIsAddingInstances() const;
    unsigned int AddGroup(BSIStream *);
    virtual unsigned int AddGroup(unsigned int, unsigned short *, unsigned int, float);
    void AddGroupQueued(BSIStream *, BSTArray<unsigned int,BSTArrayHeapAllocator> &);
    void AddGroupQueued(unsigned int, unsigned short *, unsigned int, BSTArray<unsigned int,BSTArrayHeapAllocator> &, float);
    virtual void RemoveGroup(unsigned int);
    void SaveGroup(unsigned int, BSOStream *, unsigned int, bool);
    bool CullGroups(void *, const NiCamera *) const;
    static void ProcessGroupAttachQueue();
    static void RemoveFromGroupAttachQueue(BSTArray<unsigned int,BSTArrayHeapAllocator> *);
    static void RemoveFromGroupAttachQueue(BSMultiStreamInstanceTriShape *);

    __declspec(align(8)) uint8_t GroupsA[0x18];   // BSTArray<BSMultiStreamInstanceTriShape::InstanceGroup *,BSTArrayHeapAllocator>, 0x170
    unsigned int uiNumTrianglesPerInstance;   // 0x188
    unsigned int uiMaxInstancesPerGroup;   // 0x18c
    float fMaxFar;   // 0x190
    unsigned short *pfInstanceDataBuffer;   // 0x198
    unsigned int uiCurrentGroupInstanceCount;   // 0x1a0
    unsigned int uiCurrentGroupFloatsPerInstance;   // 0x1a4
    unsigned int uiActiveGroupCount;   // 0x1a8

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void CopyMembers(BSMultiStreamInstanceTriShape *, NiCloningProcess &);
    void SetMaxFar(float);
    void ShowGroup(unsigned int, bool) const;
};   // 0x1b0
