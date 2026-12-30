// NiStepPosKey: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/NiPosKey.h"

class NiAnimationKey;
class NiStream;

class NiStepPosKey : public NiPosKey
{
public:
    static NiAnimationKey *CreateFromStream(NiStream &, unsigned int);
    static bool Insert(float, NiAnimationKey *&, unsigned int &);
    static void Interpolate(float, const NiAnimationKey *, const NiAnimationKey *, void *);
    static void InterpolateD1(float, const NiAnimationKey *, const NiAnimationKey *, void *);
    static void InterpolateD2(float, const NiAnimationKey *, const NiAnimationKey *, void *);

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static int RegisterLoader();
    static void RegisterSupportedFunctions(int, int);
    static void SaveToStream(NiStream &, NiAnimationKey *, unsigned int);
    static void Copy(NiAnimationKey *, const NiAnimationKey *);
    static void DeleteArray(NiAnimationKey *);
    static float ComputeMaxCurvature(NiAnimationKey *, unsigned int);
    static bool Equal(const NiAnimationKey &, const NiAnimationKey &);
    static void FillDerivedVals(NiAnimationKey *, unsigned int, unsigned char);
};   // 0x10
