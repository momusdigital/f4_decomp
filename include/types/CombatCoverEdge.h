// CombatCoverEdge: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiPoint3.h"
#include "types/BSNavmeshEdgeHandle.h"

class BGSLoadGameBuffer;
class BGSSaveGameBuffer;
struct BSNavmeshEdgeHandle;
class BSNavmeshInfo;
class NiPoint3;

class CombatCoverEdge
{
public:
    const BSNavmeshInfo *QNavmesh() const;
    const BSNavmeshEdgeHandle &QEdge() const;
    unsigned int QCoverKey() const;
    const NiPoint3 &QVertex(unsigned int) const;
    const NiPoint3 &QNormal() const;
    const NiPoint3 &QEdgeVector() const;
    float QLength() const;
    unsigned short QCoverEdgeIndex(unsigned int) const;
    float GetOffset(const NiPoint3 &) const;
    float GetOffset(float) const;
    float GetClampedOffset(const NiPoint3 &) const;
    NiPoint3 GetLocation(float) const;
    float GetHeading() const;
    float GetHeadingDelta(const NiPoint3 &, const NiPoint3 &) const;
    unsigned int GetDirection(float, const NiPoint3 &) const;
    bool IsDynamic() const;
    bool GetCoverHeight(float, float, unsigned char &, unsigned char &) const;
    unsigned char GetCoverHeight(float) const;
    bool CheckLocationBlocked(const NiPoint3 &) const;
    void SaveGame(BGSSaveGameBuffer *) const;
    void LoadGame(BGSLoadGameBuffer *);

    BSNavmeshEdgeHandle hEdge;   // 0x0
    NiPoint3 VertexArray[2];   // 0x18
    NiPoint3 Normal;   // 0x30
    NiPoint3 EdgeVector;   // 0x3c
    float fLength;   // 0x48
    unsigned int uiCoverKey;   // 0x4c
    unsigned short usCoverEdgeIndexArray[2];   // 0x50
};   // 0x58
