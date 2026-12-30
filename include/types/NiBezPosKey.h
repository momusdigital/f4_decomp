// NiBezPosKey: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiPoint3.h"
#include "types/NiPosKey.h"

class NiAnimationKey;
class NiPoint3;
class NiStream;

class NiBezPosKey : public NiPosKey
{
public:
    static NiAnimationKey *CreateFromStream(NiStream &, unsigned int);
    static bool Insert(float, NiAnimationKey *&, unsigned int &);
    static void Interpolate(float, const NiAnimationKey *, const NiAnimationKey *, void *);
    static void InterpolateD1(float, const NiAnimationKey *, const NiAnimationKey *, void *);
    static void InterpolateD2(float, const NiAnimationKey *, const NiAnimationKey *, void *);
    static void FillDerivedVals(NiAnimationKey *, unsigned int, unsigned char);
    void SetInTan(const NiPoint3 &);
    void SetOutTan(const NiPoint3 &);
    const NiPoint3 &GetInTan() const;
    const NiPoint3 &GetOutTan() const;

    NiPoint3 m_InTan;   // 0x10
    NiPoint3 m_OutTan;   // 0x1c
    NiPoint3 m_A;   // 0x28
    NiPoint3 m_B;   // 0x34

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static int RegisterLoader();
    static void RegisterSupportedFunctions(int, int);
    void LoadBinary(NiStream &);
    static void SaveBinary(NiStream &, NiAnimationKey *);
    static void Copy(NiAnimationKey *, const NiAnimationKey *);
    static void DeleteArray(NiAnimationKey *);
    static bool Equal(const NiAnimationKey &, const NiAnimationKey &);
};   // 0x40
