// NiSkinInstance: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiObject.h"
#include "NiPointer.h"
#include "types/BSGeometrySegmentFlagData.h"

class BSFlattenedBoneRef;
class NiAVObject;
class NiBound;
class NiCloningProcess;
class NiObject;
class NiRTTI;
class NiSkinData;
class NiSkinPartition;
class NiTransform;

class NiSkinInstance : public NiObject
{
public:
    virtual ~NiSkinInstance();
    virtual const NiRTTI *GetRTTI() const;
    void CopyMembers(NiSkinInstance *, NiCloningProcess &);
    static NiObject *CreateObject();
    bool GetFlattenedBoneReference(unsigned int, BSFlattenedBoneRef &) const;
    void UpdateModelBound(NiBound &);
    void GetBoneToRootParentTransform(NiTransform &, unsigned int) const;
    void GetBoneToRPHelper(NiAVObject *, NiAVObject *, NiTransform &) const;
    NiAVObject *GetLowestCommonAncestor(NiAVObject *, NiAVObject *) const;
    bool NeedClone(NiCloningProcess &) const;
    void PostCopy(NiSkinInstance *, NiCloningProcess &);

    NiPointer<NiSkinData> m_spSkinData;   // 0x10
    NiPointer<NiSkinPartition> m_spSkinPartition;   // 0x18
    NiAVObject *m_pkRootParent;   // 0x20
    NiAVObject **m_ppkBones;   // 0x28
    const NiTransform **m_ppkBoneWorldTransforms;   // 0x30
    unsigned int m_uiFrameID;   // 0x38
    unsigned int m_uiNumMatrices;   // 0x3c
    unsigned int m_uiNumRegisters;   // 0x40
    unsigned int m_uiAllocatedSize;   // 0x44
    void *m_pvBoneMatrices;   // 0x48
    void *m_pvPrevBoneMatrices;   // 0x50
    void *m_pvSkinToWorldWorldToSkinMatrix;   // 0x58
    BSGeometrySegmentFlagData visdata;   // 0x60

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    NiAVObject *GetRootParent() const;
    NiSkinPartition *GetSkinPartition() const;
    void BuildBoneWorldTranformArray();
};   // 0x98
