// NiSkinData: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiObject.h"
#include "NiTransform.h"

class NiObject;
class NiPoint3;
class NiRTTI;
class NiStream;

class NiTransform;
class NiSkinData : public NiObject
{
public:
    virtual ~NiSkinData();
    virtual const NiRTTI *GetRTTI() const;
    virtual void LoadBinary(NiStream &);
    virtual void SaveBinary(NiStream &);
    virtual bool IsEqual(NiObject *);
    static NiObject *CreateObject();
    unsigned int GetBoneCount() const;
    bool RemoveUnusedVertices(const int *);
    void SortAndMergeBoneData();
    void ComputeBoneBounds(const NiPoint3 *);

    NiTransform m_kRootParentToSkin;   // 0x10
    void *m_pkBoneData;   // NiSkinData::BoneData *, 0x50
    unsigned int m_uiBones;   // 0x58

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    const NiTransform &GetRootParentToSkin() const;
    void FreeBoneVertData();
};   // 0x60
