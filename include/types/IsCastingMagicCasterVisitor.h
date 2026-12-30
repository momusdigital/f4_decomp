// IsCastingMagicCasterVisitor: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class MagicItem;

class IsCastingMagicCasterVisitor
{
public:
    bool QIsCasting(unsigned char) const;
    unsigned char QCastersCasting() const;

    MagicItem *pSpell;   // 0x0
    bool bIgnoreReadyState;   // 0x8
    bool bFindAllCasters;   // 0x9
    unsigned char ucCastersCasting;   // 0xa
};   // 0x10
