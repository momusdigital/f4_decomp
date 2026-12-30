// NiFloatKey: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "shared/NiAnimationKey.h"

class NiAnimationKey;
class NiStream;

class NiFloatKey : public NiAnimationKey
{
public:
    static NiAnimationKey *CreateFromStream(NiStream &, unsigned int);
    void LoadBinary(NiStream &);
    static bool Insert(float, NiAnimationKey *&, unsigned int &);
    static bool Equal(const NiAnimationKey &, const NiAnimationKey &);
    static void FillDerivedVals(NiAnimationKey *, unsigned int, unsigned char);
    void SetValue(float);
    float GetValue() const;
    static float GenInterp(float, NiFloatKey *, int, unsigned int, unsigned int &, unsigned char);
    NiFloatKey *GetKeyAt(unsigned int, unsigned char);
    static unsigned char GetKeySize(int);
    static void *GetEqualFunction(int);
    static void *GetSaveFunction(int);
    static void *GetDeleteFunction(int);
    static float GenInterpDefault(float, NiFloatKey *, int, unsigned int, unsigned char);

    float m_fValue;   // 0x4

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static int RegisterLoader();
    static void RegisterSupportedFunctions(int, int);
    static void SaveToStream(NiStream &, NiAnimationKey *, unsigned int);
    static void SaveBinary(NiStream &, NiAnimationKey *);
    static void Copy(NiAnimationKey *, const NiAnimationKey *);
    static NiAnimationKey *CreateArray(unsigned int);
    static void DeleteArray(NiAnimationKey *);
    static void Interpolate(float, const NiAnimationKey *, const NiAnimationKey *, void *);
};   // 0x8
