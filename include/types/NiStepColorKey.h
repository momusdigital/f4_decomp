// NiStepColorKey: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/NiColorKey.h"

class NiAnimationKey;
class NiStream;

class NiStepColorKey : public NiColorKey
{
public:
    static void SaveToStream(NiStream &, NiAnimationKey *, unsigned int);
    static NiAnimationKey *CreateArray(unsigned int);
    static bool Insert(float, NiAnimationKey *&, unsigned int &);
    static void Interpolate(float, const NiAnimationKey *, const NiAnimationKey *, void *);

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static int RegisterLoader();
    static void RegisterSupportedFunctions(int, int);
    static NiAnimationKey *CreateFromStream(NiStream &, unsigned int);
    static void Copy(NiAnimationKey *, const NiAnimationKey *);
    static void DeleteArray(NiAnimationKey *);
    static bool Equal(const NiAnimationKey &, const NiAnimationKey &);
};   // 0x14
