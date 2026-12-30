// NiBlendInterpolator: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "shared/NiTFlags.h"
#include "types/NiInterpolator.h"

class NiCloningProcess;
class NiInterpolator;
class NiObject;
class NiRTTI;
class NiStream;

class NiBlendInterpolator : public NiInterpolator
{
public:
    virtual ~NiBlendInterpolator();
    virtual unsigned char AddInterpInfo(NiInterpolator *, float, char, float);
    virtual void RemoveInterpInfo(unsigned char);
    virtual bool InterpolatorIsCorrectType(NiInterpolator *) const;
    virtual bool ReallocateArrays();
    virtual const NiRTTI *GetRTTI() const;
    void CopyMembers(NiBlendInterpolator *, NiCloningProcess &);
    virtual void LoadBinary(NiStream &);
    virtual void LinkObject(NiStream &);
    virtual void SaveBinary(NiStream &);
    virtual bool IsEqual(NiObject *);
    void SetBit(bool, unsigned char);
    bool GetBit(unsigned char) const;
    NiInterpolator *GetInterpolator(unsigned char) const;
    float GetTime(unsigned char) const;
    bool GetOnlyUseHighestWeight() const;
    bool GetManagerControlled() const;
    void SetManagerControlled(bool);
    void ComputeNormalizedWeights();
    unsigned char GetHighestWeightedIndex() const;
    virtual void ProcessClone(NiCloningProcess &);
    virtual void GuaranteeTimeRange(float, float);
    void ComputeNormalizedWeightsFor2();
    void ClearWeightSums();
    void SetComputeNormalizedWeights(bool);
    bool GetSingleUpdateTime(float &);

    NiTFlags<unsigned char,NiBlendInterpolator> m_uFlags;   // 0x18
    unsigned char m_ucArraySize;   // 0x19
    unsigned char m_ucInterpCount;   // 0x1a
    unsigned char m_ucSingleIdx;   // 0x1b
    char m_cHighPriority;   // 0x1c
    char m_cNextHighPriority;   // 0x1d
    void *m_pkInterpArray;   // NiBlendInterpolator::InterpArrayItem *, 0x20
    NiInterpolator *m_pkSingleInterpolator;   // 0x28
    float m_fWeightThreshold;   // 0x30
    float m_fSingleTime;   // 0x34
    float m_fHighSumOfWeights;   // 0x38
    float m_fNextHighSumOfWeights;   // 0x3c
    float m_fHighEaseSpinner;   // 0x40
};   // 0x48
