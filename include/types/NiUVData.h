// NiUVData: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiObject.h"

class NiFloatKey;
class NiObject;
class NiRTTI;
class NiStream;

class NiUVData : public NiObject
{
public:
    virtual ~NiUVData();
    virtual const NiRTTI *GetRTTI() const;
    virtual void LoadBinary(NiStream &);
    virtual void SaveBinary(NiStream &);
    virtual bool IsEqual(NiObject *);
    static NiObject *CreateObject();
    void ReplaceUOffsetAnim(NiFloatKey *, unsigned int, int);
    void ReplaceVOffsetAnim(NiFloatKey *, unsigned int, int);
    void SetVOffsetAnim(NiFloatKey *, unsigned int, int);
    void ReplaceUTilingAnim(NiFloatKey *, unsigned int, int);

    unsigned int m_uiNumUOffsetKeys;   // 0x10
    NiFloatKey *m_pkUOffsetKeys;   // 0x18
    int m_eUOffsetType;   // 0x20
    unsigned int m_uiNumVOffsetKeys;   // 0x24
    NiFloatKey *m_pkVOffsetKeys;   // 0x28
    int m_eVOffsetType;   // 0x30
    unsigned int m_uiNumUTilingKeys;   // 0x34
    NiFloatKey *m_pkUTilingKeys;   // 0x38
    int m_eUTilingType;   // 0x40
    unsigned int m_uiNumVTilingKeys;   // 0x44
    NiFloatKey *m_pkVTilingKeys;   // 0x48
    int m_eVTilingType;   // 0x50
    float m_fLastUOffset;   // 0x54
    float m_fLastVOffset;   // 0x58
    float m_fLastUTiling;   // 0x5c
    float m_fLastVTiling;   // 0x60
    unsigned char m_ucUOffsetSize;   // 0x64
    unsigned char m_ucVOffsetSize;   // 0x65
    unsigned char m_ucUTilingSize;   // 0x66
    unsigned char m_ucVTilingSize;   // 0x67

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void ReplaceVTilingAnim(NiFloatKey *, unsigned int, int);
    void GuaranteeKeysAtStartAndEnd(float, float);
};   // 0x68
