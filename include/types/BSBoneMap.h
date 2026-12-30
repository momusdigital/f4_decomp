// BSBoneMap: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiExtraData.h"

class BSFixedString;
class NiAVObject;
class NiObject;

class BSBoneMap : public NiExtraData
{
public:
    virtual ~BSBoneMap();
    virtual bool IsEqual(NiObject *);
    static NiObject *CreateObject();
    bool GetBone(const BSFixedString &, NiAVObject *&) const;
    bool RemoveBone(const BSFixedString &);

    __declspec(align(8)) uint8_t mBoneNames[0x30];   // BSTHashMap<BSFixedString,NiAVObject *,BSTDefaultScatterTable>, 0x18

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void AddBone(NiAVObject *);
    void RefreshMap(NiAVObject *);
    static void Create(NiAVObject *);
    static const BSFixedString &QTag();
    void CreateBoneMap(NiAVObject *);
};   // 0x48
