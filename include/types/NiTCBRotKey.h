// NiTCBRotKey: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "shared/NiQuaternion.h"
#include "types/NiRotKey.h"

class NiAnimationKey;
class NiStream;

class NiTCBRotKey : public NiRotKey
{
public:
    static NiAnimationKey *CreateFromStream(NiStream &, unsigned int);
    static NiAnimationKey *CreateArray(unsigned int);
    static bool Insert(float, NiAnimationKey *&, unsigned int &);
    static bool Equal(const NiAnimationKey &, const NiAnimationKey &);
    static void FillDerivedVals(NiAnimationKey *, unsigned int, unsigned char);
    void CalculateDVals(const NiTCBRotKey *, const NiTCBRotKey *);

    float m_fTension;   // 0x14
    float m_fContinuity;   // 0x18
    float m_fBias;   // 0x1c
    NiQuaternion m_A;   // 0x20
    NiQuaternion m_B;   // 0x30

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static int RegisterLoader();
    void LoadBinary(NiStream &);
    static void SaveToStream(NiStream &, NiAnimationKey *, unsigned int);
    static void SaveBinary(NiStream &, NiAnimationKey *);
    static void Copy(NiAnimationKey *, const NiAnimationKey *);
    static void DeleteArray(NiAnimationKey *);
    static void Interpolate(float, const NiAnimationKey *, const NiAnimationKey *, void *);
};   // 0x40
