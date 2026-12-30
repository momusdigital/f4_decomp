// NiLookAtInterpolator: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSFixedString.h"
#include "NiPointer.h"
#include "shared/NiTFlags.h"
#include "types/NiInterpolator.h"
#include "types/NiQuatTransform.h"

class BSFixedString;
class NiAVObject;
class NiCloningProcess;
class NiColorA;
class NiInterpolator;
class NiObject;
class NiObjectNET;
class NiPoint3;
class NiQuatTransform;
class NiQuaternion;
class NiRTTI;

class NiLookAtInterpolator : public NiInterpolator
{
public:
    virtual ~NiLookAtInterpolator();
    virtual const NiRTTI *GetRTTI() const;
    virtual NiObject *CreateClone(NiCloningProcess &);
    void CopyMembers(NiLookAtInterpolator *, NiCloningProcess &);
    virtual bool IsEqual(NiObject *);
    static NiObject *CreateObject();
    void SetField(unsigned short, unsigned short, unsigned short);
    void SetBit(bool, unsigned short);
    virtual bool Update(float, NiObjectNET *, NiQuaternion &);
    virtual bool Update(float, NiObjectNET *, NiColorA &);
    virtual bool Update(float, NiObjectNET *, NiPoint3 &);
    virtual bool Update(float, NiObjectNET *, float &);
    virtual bool Update(float, NiObjectNET *, bool &);
    virtual bool Update(float, NiObjectNET *, NiQuatTransform &);
    void SetLookAt(NiAVObject *);
    void SetFlip(bool);
    void SetAxis(int);
    void SetTranslateInterpolator(NiInterpolator *);
    void SetRollInterpolator(NiInterpolator *);
    void SetScaleInterpolator(NiInterpolator *);
    virtual void Collapse();
    virtual void GuaranteeTimeRange(float, float);
    void SetLookAtName(const BSFixedString &);

    NiTFlags<unsigned short,NiLookAtInterpolator> m_uFlags;   // 0x18
    NiAVObject *m_pkLookAt;   // 0x20
    BSFixedString m_kLookAtName;   // 0x28
    NiQuatTransform m_kTransformValue;   // 0x30
    NiPointer<NiInterpolator> m_aspInterpolators[3];   // 0x50

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    NiInterpolator *GetTranslateInterpolator();
    NiInterpolator *GetRollInterpolator();
    NiInterpolator *GetScaleInterpolator();
};   // 0x68
