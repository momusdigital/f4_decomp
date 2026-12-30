// CombatCoverData: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class BGSLoadGameBuffer;
class BGSSaveGameBuffer;

class CombatCoverData
{
public:
    bool QFlag(short) const;
    bool QFlags(short) const;
    void SetFlag(short, bool);
    int QCoverType() const;
    unsigned char QMinCoverHeight() const;
    unsigned char QMaxCoverHeight() const;
    bool QLedgeCover() const;
    bool QLeftEdgeOpen() const;
    bool QRightEdgeOpen() const;
    bool QEdgeOpen(unsigned int) const;
    bool QBothEdgesOpen() const;
    bool QExtendEdge(unsigned int) const;
    void SetEdgesOpen(bool, bool);
    bool QNarrowCover() const;
    void SaveGame(BGSSaveGameBuffer *) const;
    void LoadGame(BGSLoadGameBuffer *);

    int eCoverType;   // 0x0
    unsigned char ucMinCoverHeight;   // 0x4
    unsigned char ucMaxCoverHeight;   // 0x5
    uint8_t Flags[0x2];   // CombatFlagsT<short>, 0x6
};   // 0x8
