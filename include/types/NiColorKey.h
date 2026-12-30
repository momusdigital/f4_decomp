// NiColorKey: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "shared/NiAnimationKey.h"
#include "shared/NiColorA.h"

class NiAnimationKey;
class NiColorA;
class NiStream;

class NiColorKey : public NiAnimationKey
{
public:
    static void SaveToStream(NiStream &, NiAnimationKey *, unsigned int);
    static NiAnimationKey *CreateArray(unsigned int);
    static bool Insert(float, NiAnimationKey *&, unsigned int &);
    static void Interpolate(float, const NiAnimationKey *, const NiAnimationKey *, void *);
    static bool Equal(const NiAnimationKey &, const NiAnimationKey &);
    void SetColor(const NiColorA &);
    const NiColorA &GetColor() const;
    static NiColorA GenInterp(float, NiColorKey *, int, unsigned int, unsigned int &, unsigned char);
    NiColorKey *GetKeyAt(unsigned int, unsigned char);
    static NiColorA GenInterpDefault(float, NiColorKey *, int, unsigned int, unsigned char);

    NiColorA m_Color;   // 0x4

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static int RegisterLoader();
    static void RegisterSupportedFunctions(int, int);
    static NiAnimationKey *CreateFromStream(NiStream &, unsigned int);
    void LoadBinary(NiStream &);
    static void SaveBinary(NiStream &, NiAnimationKey *);
    static void Copy(NiAnimationKey *, const NiAnimationKey *);
    static void DeleteArray(NiAnimationKey *);
};   // 0x14
