// NiPosKey: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiPoint3.h"
#include "shared/NiAnimationKey.h"

class NiAnimationKey;
class NiPoint3;
class NiStream;

class NiPosKey : public NiAnimationKey
{
public:
    static NiAnimationKey *CreateFromStream(NiStream &, unsigned int);
    void LoadBinary(NiStream &);
    static bool Insert(float, NiAnimationKey *&, unsigned int &);
    static void Interpolate(float, const NiAnimationKey *, const NiAnimationKey *, void *);
    static void InterpolateD1(float, const NiAnimationKey *, const NiAnimationKey *, void *);
    static void InterpolateD2(float, const NiAnimationKey *, const NiAnimationKey *, void *);
    static bool Equal(const NiAnimationKey &, const NiAnimationKey &);
    static void FillDerivedVals(NiAnimationKey *, unsigned int, unsigned char);
    void SetPos(const NiPoint3 &);
    const NiPoint3 &GetPos() const;
    static NiPoint3 GenInterp(float, NiPosKey *, int, unsigned int, unsigned int &, unsigned char);
    static void CoordinateFrame(float, NiPosKey *, NiPosKey *, int, NiPoint3 &, NiPoint3 &, NiPoint3 &, float &);
    NiPosKey *GetKeyAt(unsigned int, unsigned char);
    static unsigned char GetKeySize(int);
    static void *GetCurvatureFunction(int);
    static void *GetInterpFunction(int);
    static NiPoint3 GenInterpDefault(float, NiPosKey *, int, unsigned int, unsigned char);

    NiPoint3 m_Pos;   // 0x4

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static int RegisterLoader();
    static void RegisterSupportedFunctions(int, int);
    static void SaveToStream(NiStream &, NiAnimationKey *, unsigned int);
    static void SaveBinary(NiStream &, NiAnimationKey *);
    static void Copy(NiAnimationKey *, const NiAnimationKey *);
    static NiAnimationKey *CreateArray(unsigned int);
    static void DeleteArray(NiAnimationKey *);
    static float ComputeMaxCurvature(NiAnimationKey *, unsigned int);
    static void *GetSaveFunction(int);
};   // 0x10
