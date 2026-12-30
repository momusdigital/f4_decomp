// BSExtraData.h: BSExtraData (bscore/bsextradata.h, class, 0x18)
// Prep wave, 9 Dec 2026: written from the PC_PDB_2019 facts (credit: mathisto, with the 1.10.155 names). The compiler's own
// layout of this header (VS2012, /d1reportSingleClassLayout) equals the PDB field by field: every offset and the size.
// Flag-only under Q5: a private copy stays accepted (counted as Q5 debt); including this header is preferred.
// Virtual functions in the order of the game's table (??_7BSExtraData@@6B@, 0x142c4bdf0): slot 0 the destructor (scalar
// deleting destructor 0x140042e90), slot 1 CompareImpl, slot 2 CompareForUI. Other methods: the ones the PDB links to a
// 1.10.163 address. CompareImpl, CompareForUI, GetNext and SetExtraType are not bound in the symbol map yet: flag the claim
// if you need one.
#pragma once
#include "f4_common.h"

class BSExtraData
{
public:
    virtual ~BSExtraData();   // slot 0
    bool Compare(const BSExtraData* apCompare) const;   // 0x14007fd70
    void SetExtraType(unsigned char acType);   // 0x1400b5e20
    void SetFlags(unsigned short ausFlags, bool abTF);   // 0x1400b5e40

protected:
    BSExtraData* GetNext() const;   // 0x1400b3160

private:
    virtual bool CompareImpl(const BSExtraData& arCompare) const;   // slot 1, 0x14007fd90
    virtual bool CompareForUI(const BSExtraData* apCompare) const;   // slot 2, 0x14007fda0

public:
    BSExtraData* pNext;   // 0x8
    unsigned short usFlags;   // 0x10
    unsigned char cEtype;   // 0x12

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    unsigned char GetExtraType() const;
};
