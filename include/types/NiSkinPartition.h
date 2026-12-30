// NiSkinPartition: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiObject.h"

class NiObject;
class NiRTTI;
class NiStream;

class NiSkinPartition : public NiObject
{
public:
    virtual ~NiSkinPartition();
    virtual const NiRTTI *GetRTTI() const;
    virtual void LoadBinary(NiStream &);
    virtual void SaveBinary(NiStream &);
    virtual bool IsEqual(NiObject *);
    static NiObject *CreateObject();
    bool GetLevelActive(unsigned int, unsigned int);

    unsigned int m_uiPartitions;   // 0x10
    void *m_pkPartitions;   // NiSkinPartition::Partition *, 0x18
    void *pPositions;   // 0x20
    unsigned int uiVertexCount;   // 0x28

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void ReplacePartitions(void *, unsigned int);
};   // 0x30
