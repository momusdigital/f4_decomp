#pragma once
#include "f4_common.h"

class NiStream;
class NiAnimationKey
{
public:
    // src: PC_PDB_2019
    enum KeyType
    {
        NOINTERP,
        LINKEY,
        BEZKEY,
        TCBKEY,
        EULERKEY,
        STEPKEY,
        NUMKEYTYPES,
    };

    // src: PC_PDB_2019
    enum KeyContent
    {
        FLOATKEY,
        POSKEY,
        ROTKEY,
        COLORKEY,
        TEXTKEY,
        BOOLKEY,
        NUMKEYCONTENTS,
    };

private:
protected:
    float time;         // 0x00

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static NiAnimationKey *CreateFromStream(NiStream &, unsigned int);
    void LoadBinary(NiStream &);
    static void SaveToStream(NiStream &, NiAnimationKey *, unsigned int);
    static void SaveBinary(NiStream &, NiAnimationKey *);
    static void Copy(NiAnimationKey *, const NiAnimationKey *);
    static NiAnimationKey *CreateArray(unsigned int);
    static void DeleteArray(NiAnimationKey *);
    static bool Insert(float, NiAnimationKey *&, unsigned int &);
    static void Interpolate(float, const NiAnimationKey *, const NiAnimationKey *, void *);
    static void InterpolateD1(float, const NiAnimationKey *, const NiAnimationKey *, void *);
    static void InterpolateD2(float, const NiAnimationKey *, const NiAnimationKey *, void *);
    static bool Equal(const NiAnimationKey &, const NiAnimationKey &);
    static void FillDerivedVals(NiAnimationKey *, unsigned int, unsigned char);
    void SetTime(float);
    float GetTime() const;
    NiAnimationKey *GetKeyAt(unsigned int, unsigned char) const;
    static unsigned char GetKeySize(int, int);
    static void *GetCurvatureFunction(int, int);
    static void *GetInterpFunction(int, int);
    static void *GetSaveFunction(int, int);
    static void *GetEqualFunction(int, int);
    static void *GetCopyFunction(int, int);
    static void *GetArrayFunction(int, int);
    static void *GetDeleteFunction(int, int);
    static void CopySequence(int, int, const NiAnimationKey *, unsigned int, float, float, NiAnimationKey *&, unsigned int &);
    static void GuaranteeKeyAtStartAndEnd(int, int, NiAnimationKey *&, unsigned int &, float, float);
    static bool OkayToInsert(float, const NiAnimationKey *, unsigned int, unsigned int &, unsigned char);
};
