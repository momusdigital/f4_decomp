// NiSwitchNode: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiAVObject.h"
#include "NiPointer.h"
#include "shared/NiTFlags.h"
#include "shared/NiTPrimitiveArray.h"
#include "types/NiNode.h"

class NiAVObject;
class NiObject;
class NiRTTI;

class NiCloningProcess;
class NiSwitchNode : public NiNode
{
public:
    virtual ~NiSwitchNode();
    virtual const NiRTTI *GetRTTI() const;
    static NiObject *CreateObject();
    virtual void DetachChild(NiAVObject *, NiPointer<NiAVObject> &);
    virtual void DetachChild(NiAVObject *);
    NiAVObject *GetActiveChild() const;
    void SetIndex(int);
    int GetIndex() const;

    NiTFlags<unsigned short,NiSwitchNode> m_uFlags;   // 0x140
    int m_iIndex;   // 0x144
    float m_fSavedTime;   // 0x148
    unsigned int m_uiRevID;   // 0x14c
    NiTPrimitiveArray<unsigned int> m_kChildRevID;   // 0x150

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void CopyMembers(NiSwitchNode *, NiCloningProcess &);
    void UpdateOnlyActiveChild(bool);
    void SetUpdateControllers(bool);
    bool GetUpdateControllers() const;
};   // 0x170
