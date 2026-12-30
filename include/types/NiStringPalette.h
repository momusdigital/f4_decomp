// NiStringPalette: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiObject.h"

class NiObject;
class NiRTTI;
class NiStream;

class NiStringPalette : public NiObject
{
public:
    virtual ~NiStringPalette();
    virtual const NiRTTI *GetRTTI() const;
    virtual void LoadBinary(NiStream &);
    virtual void SaveBinary(NiStream &);
    virtual bool IsEqual(NiObject *);

    char *m_pcBuffer;   // 0x10
    unsigned int m_uiAllocatedSize;   // 0x18
    unsigned int m_uiEndOfBuffer;   // 0x1c

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static NiObject *CreateObject();
};   // 0x20
