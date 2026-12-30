// NiRotKey: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "shared/NiAnimationKey.h"
#include "shared/NiQuaternion.h"

class NiAnimationKey;
class NiQuaternion;
class NiStream;

class NiRotKey : public NiAnimationKey
{
public:
    static NiAnimationKey *CreateFromStream(NiStream &, unsigned int);
    void LoadBinary(NiStream &);
    static void SaveToStream(NiStream &, NiAnimationKey *, unsigned int);
    static void SaveBinary(NiStream &, NiAnimationKey *);
    static void Copy(NiAnimationKey *, const NiAnimationKey *);
    static NiAnimationKey *CreateArray(unsigned int);
    static void DeleteArray(NiAnimationKey *);
    static bool Insert(float, NiAnimationKey *&, unsigned int &);
    static void Interpolate(float, const NiAnimationKey *, const NiAnimationKey *, void *);
    static bool Equal(const NiAnimationKey &, const NiAnimationKey &);
    static void FillDerivedVals(NiAnimationKey *, unsigned int, unsigned char);
    const NiQuaternion &GetQuaternion() const;
    static NiQuaternion GenInterp(float, NiRotKey *, int, unsigned int, unsigned int &, unsigned char);
    NiRotKey *GetKeyAt(unsigned int, unsigned char);
    static unsigned char GetKeySize(int);
    static NiQuaternion GenInterpDefault(float, NiRotKey *, int, unsigned int, unsigned char);

    NiQuaternion m_quat;   // 0x4

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static int RegisterLoader();
    static void RegisterSupportedFunctions(int, int);
    static void *GetSaveFunction(int);
};   // 0x14
