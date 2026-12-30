// BSValueNode: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiObject.h"
#include "NiPointer.h"
#include "shared/NiTFlags.h"
#include "types/BSNiNode.h"

class NiCloningProcess;
class NiObject;
class NiRTTI;
class NiUpdateData;

class BSValueNode : public BSNiNode
{
public:
    virtual ~BSValueNode();
    virtual bool ParseNameForValue();
    virtual const NiRTTI *GetRTTI() const;
    virtual NiObject *CreateClone(NiCloningProcess &);
    void CopyMembers(BSValueNode *, NiCloningProcess &);
    virtual bool IsEqual(NiObject *);
    void ReserveAssociatedObject(NiObject *);
    virtual void UpdateWorldData(NiUpdateData *);

    NiTFlags<unsigned char,BSValueNode> m_uFlags;   // 0x140
    int iValue;   // 0x144
    NiPointer<NiObject> spReservedObject;   // 0x148

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static NiObject *CreateObject();
    void SetValue(int);
    void SetUsePlayerAdjust(bool);
    bool GetUsePlayerAdjust();
};   // 0x150
