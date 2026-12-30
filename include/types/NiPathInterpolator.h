// NiPathInterpolator: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiPoint3.h"
#include "NiPointer.h"
#include "shared/NiQuaternion.h"
#include "shared/NiTFlags.h"
#include "types/NiKeyBasedInterpolator.h"

class NiCloningProcess;
class NiColorA;
class NiFloatData;
class NiInterpolator;
class NiMatrix3;
class NiObject;
class NiObjectNET;
class NiPoint3;
class NiPosData;
class NiPosKey;
class NiQuatTransform;
class NiQuaternion;
class NiRTTI;

class NiFloatKey;
class NiPathInterpolator : public NiKeyBasedInterpolator
{
public:
    // src: PC_PDB_2019
    enum BankDir
    {
        NEGATIVE = -1,
        POSITIVE = 1,
    };

    virtual ~NiPathInterpolator();
    virtual const NiRTTI *GetRTTI() const;
    void CopyMembers(NiPathInterpolator *, NiCloningProcess &);
    virtual bool IsEqual(NiObject *);
    void SetBit(bool, unsigned short);
    bool GetBit(unsigned short) const;
    virtual bool Update(float, NiObjectNET *, NiQuaternion &);
    virtual bool Update(float, NiObjectNET *, NiColorA &);
    virtual bool Update(float, NiObjectNET *, NiPoint3 &);
    virtual bool Update(float, NiObjectNET *, float &);
    virtual bool Update(float, NiObjectNET *, bool &);
    virtual bool Update(float, NiObjectNET *, NiQuatTransform &);
    NiPosData *GetPathData();
    void SetPctData(NiFloatData *);
    NiPosKey *GetPathKeys(unsigned int &, int &, unsigned char &) const;
    void ReplacePathKeys(NiPosKey *, unsigned int, int);
    void SetAllowFlip(bool);
    bool GetAllowFlip() const;
    void SetBank(bool);
    bool GetBank() const;
    void SetBankDir(int);
    void SetConstVelocity(bool);
    bool GetConstVelocity() const;
    void SetFollow(bool);
    void SetMaxBankAngle(float);
    void SetSmoothing(float);
    void SetFollowAxis(short);
    void SetFlip(bool);
    float GetTotalPathLength() const;
    virtual NiInterpolator *GetSequenceInterpolator(float, float);
    NiPoint3 GenPathInterp(int, int, float);
    void CalcRefFrame(unsigned int, unsigned int, float, NiMatrix3 &);
    void GetPercentLoc(float, unsigned int &, unsigned int &, float &);
    void GetLoc(float, unsigned int &, unsigned int &, float &);
    void SetConstantVelocityData();
    float PathSpeed(int, int, float) const;
    float PathLength(int, int, float) const;
    void SetCVDataNeedsUpdate(bool);
    bool GetCVDataNeedsUpdate() const;

    NiTFlags<unsigned short,NiPathInterpolator> m_uFlags;   // 0x18
    unsigned int m_uiLastPathIdx;   // 0x1c
    unsigned int m_uiLastPctIdx;   // 0x20
    NiPointer<NiPosData> m_spPathData;   // 0x28
    NiPointer<NiFloatData> m_spPctData;   // 0x30
    float *m_pfPartialLength;   // 0x38
    float m_fTotalLength;   // 0x40
    float m_fMaxBankAngle;   // 0x44
    float m_fSmoothing;   // 0x48
    short m_sFollowAxis;   // 0x4c
    float m_fMaxCurvature;   // 0x50
    int m_eBankDir;   // 0x54
    NiQuaternion m_kRotation;   // 0x58
    NiPoint3 m_kPosition;   // 0x68
    float m_fLastTime;   // 0x74

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static NiObject *CreateObject();
    void ReplacePctKeys(NiFloatKey *, unsigned int, int);
    float GetSmoothing() const;
};   // 0x78
