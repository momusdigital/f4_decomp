// NiMorphData: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiObject.h"

class NiObject;
class NiRTTI;
class NiStream;

class NiMorphData : public NiObject
{
public:
    virtual ~NiMorphData();
    virtual const NiRTTI *GetRTTI() const;
    virtual void LoadBinary(NiStream &);
    virtual bool IsEqual(NiObject *);
    static NiObject *CreateObject();

    unsigned int m_uiNumTargets;   // 0x10
    unsigned int m_uiNumVertsPerTarget;   // 0x14
    void *m_aMorphTargets;   // NiMorphData::MorphTarget *, 0x18
    bool m_bRelativeTargets;   // 0x20

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void *GetTarget(unsigned int) const;
    void ReplaceTargets(void *, unsigned int, unsigned int);
    void SetRelativeTargets(bool);
};   // 0x28
