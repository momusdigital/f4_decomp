// NiBezRotKey: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "shared/NiQuaternion.h"
#include "types/NiRotKey.h"

class NiAnimationKey;

class NiStream;
class NiBezRotKey : public NiRotKey
{
public:
    static NiAnimationKey *CreateArray(unsigned int);
    static bool Insert(float, NiAnimationKey *&, unsigned int &);
    static void FillDerivedVals(NiAnimationKey *, unsigned int, unsigned char);

    NiQuaternion m_IntQuat;   // 0x14

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static int RegisterLoader();
    static NiAnimationKey *CreateFromStream(NiStream &, unsigned int);
    static void SaveToStream(NiStream &, NiAnimationKey *, unsigned int);
    static void Copy(NiAnimationKey *, const NiAnimationKey *);
    static void DeleteArray(NiAnimationKey *);
    static void Interpolate(float, const NiAnimationKey *, const NiAnimationKey *, void *);
    static bool Equal(const NiAnimationKey &, const NiAnimationKey &);
};   // 0x24
