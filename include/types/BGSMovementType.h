// BGSMovementType: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "TESForm.h"

class BSFixedString;
class TESFile;

class BGSMovementType : public TESForm
{
public:
    // src: PC_PDB_2019
    enum BaseMoveType
    {
        DEFAULT,
        SWIM,
        FLY,
        SNEAK,
        BMT_COUNT,
    };

    virtual ~BGSMovementType();
    virtual bool Load(TESFile *);
    virtual void InitItemImpl();
    static BGSMovementType *GetMovementTypeFromID(const BSFixedString &);
    static BGSMovementType *GetDefaultMovementType(int);

    __declspec(align(8)) uint8_t MovementTypeData[0x80];   // Movement::TypeData, 0x20

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    const BSFixedString &QTypeName() const;
    float QFloatHeight() const;
    float QFlightAngleGain() const;
};   // 0xa0
