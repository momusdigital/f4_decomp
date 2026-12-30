// NiAdditionalGeometryData: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiObject.h"

class NiObject;
class NiRTTI;
class NiStream;

class NiAdditionalGeometryData : public NiObject
{
public:
    virtual ~NiAdditionalGeometryData();
    virtual const NiRTTI *GetRTTI() const;
    virtual void LoadBinary(NiStream &);
    virtual void SaveBinary(NiStream &);
    virtual bool IsEqual(NiObject *);
    static NiObject *CreateObject();
    bool RemoveDataBlock(bool);
    void SetDataStreamCount(unsigned int);

    unsigned int m_uiRevID;   // 0x10
    unsigned short m_usVertexCount;   // 0x14
    unsigned char m_uiDataStreamCount;   // 0x16
    bool bIsBSPackedAGD;   // 0x17
    void *m_pkDataStreamEntries;   // NiAdditionalGeometryData::NiAGDDataStream *, 0x18
    __declspec(align(8)) uint8_t DataBlock[0x18];   // NiAdditionalGeometryData::NiAGDDataBlock, 0x20

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    bool GetVBReady() const;
    bool SetDataBlock(unsigned char *, unsigned int, bool);
    void IncRevisionID();
};   // 0x38
