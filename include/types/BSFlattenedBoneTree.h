// BSFlattenedBoneTree: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/NiNode.h"

class BSFixedString;
class BSFlattenedBoneRef;
class NiAVObject;
class NiCloningProcess;
class NiMatrix3;
class NiNode;
class NiObject;
class NiPoint3;
class NiQuaternion;
class NiRTTI;
class NiTransform;

class BSFlattenedBoneTree : public NiNode
{
public:
    virtual ~BSFlattenedBoneTree();
    virtual const NiRTTI *GetRTTI() const;
    virtual NiObject *CreateClone(NiCloningProcess &);
    void CopyMembers(BSFlattenedBoneTree *, NiCloningProcess &);
    static NiAVObject *ConvertNodeTree(NiAVObject *);
    static bool GetBoneByTransform(const NiAVObject *, const NiTransform *, BSFlattenedBoneRef &);
    static bool GetBoneByName(NiAVObject *, const BSFixedString &, BSFlattenedBoneRef &);
    static bool RemoveAVObjectFromScenegraph(NiNode *, NiAVObject *);
    void RemoveBone(unsigned int);
    int GetBoneIndex(const BSFixedString &) const;
    NiNode *GetOrCreateBoneNode(const BSFixedString &, bool &);
    NiNode *GetOrCreateBoneNode(int, bool &);
    NiNode *GetBoneNode(const BSFixedString &);
    NiNode *GetBoneNode(int) const;
    int RecoverBoneIndex(const NiTransform *) const;
    void SetBoneTranslate(int, float, float, float);
    void SetBoneTranslate(int, const NiPoint3 &);
    const NiPoint3 &GetBoneTranslate(int) const;
    void SetBoneRotate(int, const NiQuaternion &);
    void SetBoneRotate(int, float, float, float, float);
    void SetBoneRotate(int, const NiMatrix3 &);
    void GetBoneRotate(int, NiQuaternion &) const;
    void GetBoneRotate(int, float &, float &, float &, float &) const;
    const NiMatrix3 &GetBoneRotate(int) const;
    void SetBoneScale(int, float);
    float GetBoneScale(int) const;
    const NiTransform &GetBoneLocalTransform(int) const;
    const NiTransform &GetBoneWorldTransform(int) const;
    virtual NiAVObject *GetObjectByName(const BSFixedString &);
    static BSFlattenedBoneTree *Find(NiAVObject *, int);
    static const BSFlattenedBoneTree *Find(const NiAVObject *, int);
    void UpdateBoneArray();

    int iBoneCount;   // 0x140
    int iExpandedBoneCount;   // 0x144
    void *pBoneA;   // BSFlattenedBoneTree::FlattenedBone *, 0x148
    __declspec(align(8)) uint8_t BoneMap[0x30];   // BSTHashMap<BSFixedString,int,BSTDefaultScatterTable>, 0x150

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    const NiPoint3 &GetBoneWorldTranslate(int) const;
    void AdjustBonesWorldTranslate(const NiPoint3 &);
    void AttachDeferredNodes();
};   // 0x180
