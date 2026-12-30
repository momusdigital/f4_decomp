// NiEulerRotKey: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/NiRotKey.h"

class NiAnimationKey;
class NiFloatKey;
class NiStream;

class NiEulerRotKey : public NiRotKey
{
public:
    static NiAnimationKey *CreateFromStream(NiStream &, unsigned int);
    void LoadBinary(NiStream &);
    static void SaveToStream(NiStream &, NiAnimationKey *, unsigned int);
    static void SaveBinary(NiStream &, NiAnimationKey *);
    static void Copy(NiAnimationKey *, const NiAnimationKey *);
    static NiAnimationKey *CreateArray(unsigned int);
    static void DeleteArray(NiAnimationKey *);
    static void Interpolate(float, const NiAnimationKey *, const NiAnimationKey *, void *);
    static bool Equal(const NiAnimationKey &, const NiAnimationKey &);
    void Initialize(NiFloatKey *, unsigned int, int, NiFloatKey *, unsigned int, int, NiFloatKey *, unsigned int, int);
    void CleanUp();
    void ReplaceKeys(unsigned char, unsigned int, NiFloatKey *);
    NiFloatKey *GetKeys(unsigned char) const;
    unsigned char GetKeySize(unsigned char) const;
    unsigned int GetNumKeys(unsigned char) const;
    int GetType(unsigned char) const;
    void GetActiveTimeRange(float &, float &) const;

    unsigned int m_uiNumKeys[3];   // 0x14
    int m_eType[3];   // 0x20
    unsigned char m_ucSizes[3];   // 0x2c
    NiFloatKey *m_apkKeys[3];   // 0x30
    unsigned int m_uiLastIdx[3];   // 0x48

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static void RegisterSupportedFunctions(int, int);
    static bool Insert(float, NiAnimationKey *&, unsigned int &);
    static void FillDerivedVals(NiAnimationKey *, unsigned int, unsigned char);
};   // 0x58
