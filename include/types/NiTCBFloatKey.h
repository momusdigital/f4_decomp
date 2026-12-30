// NiTCBFloatKey: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/NiFloatKey.h"

class NiAnimationKey;

class NiStream;
class NiTCBFloatKey : public NiFloatKey
{
public:
    static bool Insert(float, NiAnimationKey *&, unsigned int &);
    static bool Equal(const NiAnimationKey &, const NiAnimationKey &);
    static void FillDerivedVals(NiAnimationKey *, unsigned int, unsigned char);
    float GetTension() const;
    float GetContinuity() const;
    float GetBias() const;
    static void CalculateDVals(NiTCBFloatKey &, float, float, float, float);

    float m_fTension;   // 0x8
    float m_fContinuity;   // 0xc
    float m_fBias;   // 0x10
    float m_fDS;   // 0x14
    float m_fDD;   // 0x18

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static int RegisterLoader();
    static void RegisterSupportedFunctions(int, int);
    static NiAnimationKey *CreateFromStream(NiStream &, unsigned int);
    void LoadBinary(NiStream &);
    static void SaveToStream(NiStream &, NiAnimationKey *, unsigned int);
    static void SaveBinary(NiStream &, NiAnimationKey *);
    static void Copy(NiAnimationKey *, const NiAnimationKey *);
    static void DeleteArray(NiAnimationKey *);
    static void Interpolate(float, const NiAnimationKey *, const NiAnimationKey *, void *);
};   // 0x1c
