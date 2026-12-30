// NiTimeController: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiObject.h"
#include "NiPointer.h"
#include "shared/NiTFlags.h"

class NiCloningProcess;
class NiObject;
class NiObjectNET;
class NiRTTI;
class NiStream;
class NiUpdateData;

class NiTimeController : public NiObject
{
public:
    // src: PC_PDB_2019
    enum CycleType
    {
        LOOP,
        REVERSE,
        CLAMP,
        MAX_CYCLE_TYPES,
    };

    virtual ~NiTimeController();
    virtual void Start(float);
    virtual void Stop();
    virtual void Update(NiUpdateData &);
    virtual void SetTarget(NiObjectNET *);
    virtual bool IsTransformController() const;
    virtual bool IsVertexController() const;
    virtual float ComputeScaledTime(float);
    virtual void OnPreDisplay();
    virtual bool IsStreamable() const;
    virtual bool TargetIsRequiredType() const;
    virtual const NiRTTI *GetRTTI() const;
    void CopyMembers(NiTimeController *, NiCloningProcess &);
    virtual void LoadBinary(NiStream &);
    virtual void LinkObject(NiStream &);
    virtual bool RegisterStreamables(NiStream &);
    virtual void SaveBinary(NiStream &);
    virtual bool IsEqual(NiObject *);
    void SetField(unsigned short, unsigned short, unsigned short);
    unsigned short GetField(unsigned short, unsigned short) const;
    void SetBit(bool, unsigned short);
    bool GetBit(unsigned short) const;
    void SetCycleType(int);
    int GetCycleType() const;
    float GetFrequency() const;
    float GetBeginKeyTime() const;
    float GetEndKeyTime() const;
    NiObjectNET *GetTarget() const;
    static void StartAnimations(NiObjectNET *);
    static void StartAnimations(NiObjectNET *, float);
    void SetNext(NiTimeController *);
    NiTimeController *GetNext() const;
    bool DontDoUpdate(float);
    void SetActive(bool);
    bool GetActive() const;
    virtual void ProcessClone(NiCloningProcess &);
    void SetForceUpdate(bool);
    bool GetForceUpdate() const;
    void SetComputeScaledTime(bool);
    bool GetComputeScaledTime() const;

    NiTFlags<unsigned short,NiTimeController> m_uFlags;   // 0x10
    float m_fFrequency;   // 0x14
    float m_fPhase;   // 0x18
    float m_fLoKeyTime;   // 0x1c
    float m_fHiKeyTime;   // 0x20
    float m_fStartTime;   // 0x24
    float m_fLastTime;   // 0x28
    float m_fWeightedLastTime;   // 0x2c
    float m_fScaledTime;   // 0x30
    NiObjectNET *m_pkTarget;   // 0x38
    NiPointer<NiTimeController> m_spNext;   // 0x40

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void SetAnimType(int);
    void SetPlayBackwards(bool);
    void SetMandatoryUpdate(bool);
    bool QMandatoryUpdate() const;
    static void StopAnimations(NiObjectNET *);
    unsigned int ItemsInList() const;
    float GetStartTime() const;
    bool GetManagerControlledBit() const;
};   // 0x48
