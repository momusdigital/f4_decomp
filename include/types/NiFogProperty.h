// NiFogProperty: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "shared/NiColor.h"
#include "shared/NiTFlags.h"
#include "types/NiProperty.h"

class NiObject;
class NiRTTI;

class NiCloningProcess;
class NiFogProperty : public NiProperty
{
public:
    virtual ~NiFogProperty();
    virtual const NiRTTI *GetRTTI() const;
    static NiObject *CreateObject();

    NiTFlags<unsigned short,NiFogProperty> m_uFlags;   // 0x28
    float m_fDepth;   // 0x2c
    NiColor m_kNearColor;   // 0x30
    NiColor m_kFarColor;   // 0x3c

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void CopyMembers(NiFogProperty *, NiCloningProcess &);
    void SetField(unsigned short, unsigned short, unsigned short);
    void SetFogFunction(int);
    void SetDepth(float);
};   // 0x48
