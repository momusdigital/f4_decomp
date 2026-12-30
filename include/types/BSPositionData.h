// BSPositionData: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiExtraData.h"

class BSGeometry;
class NiRTTI;
class NiStream;

class NiObject;
class BSPositionData : public NiExtraData
{
public:
    virtual ~BSPositionData();
    virtual const NiRTTI *GetRTTI() const;
    virtual void SaveBinary(NiStream &);
    static BSPositionData *CreateFromEarlyVersion(BSGeometry &, NiStream &);
    void LoadData(NiStream &, unsigned int);

    unsigned short *pData;   // 0x18
    unsigned short *pSkinningData;   // 0x20
    unsigned int uiSize;   // 0x28
    unsigned int uiSkinningDataSize;   // 0x2c
    unsigned int uiUsers;   // 0x30

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static NiObject *CreateObject();
    const unsigned short *QData() const;
    unsigned short *QDataForWrite();
    const void *QSkinningData() const;
    void *QSkinningDataForWrite();
};   // 0x38
