// BSFlattenedBoneRef: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiAVObject.h"
#include "NiPointer.h"

class BSFixedString;
class BSFlattenedBoneSmartRef;
class NiAVObject;
class NiMatrix3;
class NiPoint3;
class NiQuaternion;
class NiTransform;

class BSFlattenedBoneRef
{
public:
    bool QValid() const;
    NiAVObject *QBaseObject() const;
    int QBoneIndex() const;
    bool QIsRealObject() const;
    void SetBaseObject(NiAVObject *);
    void SetBoneIndex(int);
    const BSFixedString &GetName() const;
    bool GetParent(BSFlattenedBoneSmartRef &) const;
    bool GetParent(BSFlattenedBoneRef &) const;
    void SetRotate(const NiQuaternion &) const;
    void SetRotate(float, float, float, float) const;
    void SetRotate(const NiMatrix3 &) const;
    void GetRotate(NiQuaternion &) const;
    void GetRotate(float &, float &, float &, float &) const;
    const NiMatrix3 &GetRotate() const;
    const NiTransform &GetLocalTransform() const;
    const NiPoint3 &GetWorldTranslate() const;
    const NiTransform &GetWorldTransform() const;

    NiPointer<NiAVObject> spBaseObj;   // 0x0
    int iBone;   // 0x8

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    NiAVObject *DemandBoneNode() const;
};   // 0x10
