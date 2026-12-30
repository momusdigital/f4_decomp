// BSFaceGenMorphDataHead: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/BSFaceGenMorphData.h"

class BSFixedString;
class BSTriShape;
class NiRTTI;
struct WrinkleWeightData;

class BSFaceGenMorphDataHead : public BSFaceGenMorphData
{
public:
    virtual ~BSFaceGenMorphDataHead();
    virtual const NiRTTI *GetRTTI() const;
    void LoadMorphWrinkleData(const char *, const char *);
    bool ApplyDynamicMorph(const BSFixedString &, BSTriShape *, float, bool) const;
    void ApplyMorphs(unsigned int, unsigned int *, float *, BSTriShape *);
    bool MorphExists(unsigned char) const;

    unsigned char MorphMapping[108];   // 0x18
    WrinkleWeightData **pWrinkleWeightData;   // 0x88
    __declspec(align(8)) uint8_t DynamicMorphA[0x18];   // BSTSmallArray<unsigned char,4>, 0x90
};   // 0xa8
