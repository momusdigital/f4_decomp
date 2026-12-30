// NiPathController: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiPointer.h"
#include "shared/NiTFlags.h"
#include "types/NiTimeController.h"

class NiCloningProcess;
class NiFloatData;
class NiFloatKey;
class NiMatrix3;
class NiObject;
class NiPoint3;
class NiPosData;
class NiPosKey;
class NiRTTI;
class NiUpdateData;

class NiPathController : public NiTimeController
{
public:
    virtual ~NiPathController();
    virtual const NiRTTI *GetRTTI() const;
    virtual NiObject *CreateClone(NiCloningProcess &);
    void CopyMembers(NiPathController *, NiCloningProcess &);
    virtual bool IsEqual(NiObject *);
    static NiObject *CreateObject();
    unsigned short GetField(unsigned short, unsigned short) const;
    void SetBit(bool, unsigned short);
    bool GetBit(unsigned short) const;
    virtual void Update(NiUpdateData &);
    void GetPathData(NiPosKey *&, unsigned int &, int &, unsigned char &) const;
    NiPosData *GetPathData();
    void GetPctData(NiFloatKey *&, unsigned int &, int &, unsigned char &) const;
    NiFloatData *GetPctData();
    void ReplacePathData(NiPosKey *, unsigned int, int);
    void SetAllowFlip(bool);
    bool GetAllowFlip() const;
    bool GetBank() const;
    int GetBankDir() const;
    void SetConstVelocity(bool);
    bool GetConstVelocity() const;
    void SetFollow(bool);
    bool GetFollow() const;
    float GetMaxBankAngle() const;
    float GetSmoothing() const;
    short GetFollowAxis() const;
    void SetFlip(bool);
    bool GetFlip() const;
    float GetTotalPathLength() const;
    NiPoint3 GenPathInterp(int, int, float);
    void CalcRefFrame(unsigned int, unsigned int, float, NiMatrix3 &);
    void GetLoc(float, unsigned int &, unsigned int &, float &);
    float PathSpeed(int, int, float) const;
    float PathLength(int, int, float) const;
    virtual bool TargetIsRequiredType() const;

    NiTFlags<unsigned short,NiPathController> m_uFlags;   // 0x48
    unsigned int m_uiLastPathIdx;   // 0x4c
    unsigned int m_uiLastPctIdx;   // 0x50
    NiPointer<NiPosData> m_spPathData;   // 0x58
    NiPointer<NiFloatData> m_spPctData;   // 0x60
    float *m_pfPartialLength;   // 0x68
    float m_fTotalLength;   // 0x70
    float m_fMaxBankAngle;   // 0x74
    float m_fSmoothing;   // 0x78
    short m_sFollowAxis;   // 0x7c
    float m_fMaxCurvature;   // 0x80
    int m_eBankDir;   // 0x84

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void ReplacePctData(NiFloatKey *, unsigned int, int);
    void SetBank(bool);
    void SetBankDir(int);
    void GetPercentLoc(float, unsigned int &, unsigned int &, float &);
    void SetConstantVelocityData();
    void SetCVDataNeedsUpdate(bool);
};   // 0x88
