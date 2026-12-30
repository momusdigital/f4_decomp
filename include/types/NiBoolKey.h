// NiBoolKey: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "shared/NiAnimationKey.h"

class NiAnimationKey;
class NiStream;

class NiBoolKey : public NiAnimationKey
{
public:
    void LoadBinary(NiStream &);
    static bool Insert(float, NiAnimationKey *&, unsigned int &);
    void SetBool(const bool);
    const bool GetBool() const;
    static bool GenInterp(float, NiBoolKey *, int, unsigned int, unsigned int &, unsigned char);
    NiBoolKey *GetKeyAt(unsigned int, unsigned char);
    static bool GenInterpDefault(float, NiBoolKey *, int, unsigned int, unsigned char);

    bool m_bBool;   // 0x4

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static int RegisterLoader();
    static void RegisterSupportedFunctions(int, int);
    static NiAnimationKey *CreateFromStream(NiStream &, unsigned int);
    static void SaveToStream(NiStream &, NiAnimationKey *, unsigned int);
    static void SaveBinary(NiStream &, NiAnimationKey *);
    static void Copy(NiAnimationKey *, const NiAnimationKey *);
    static NiAnimationKey *CreateArray(unsigned int);
    static void DeleteArray(NiAnimationKey *);
    static float ComputeMaxCurvature(NiAnimationKey *, unsigned int);
    static void Interpolate(float, const NiAnimationKey *, const NiAnimationKey *, void *);
    static void InterpolateD1(float, const NiAnimationKey *, const NiAnimationKey *, void *);
    static void InterpolateD2(float, const NiAnimationKey *, const NiAnimationKey *, void *);
    static bool Equal(const NiAnimationKey &, const NiAnimationKey &);
    static void FillDerivedVals(NiAnimationKey *, unsigned int, unsigned char);
    static void *GetSaveFunction(int);
};   // 0x8
