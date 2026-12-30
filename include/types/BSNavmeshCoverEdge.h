// BSNavmeshCoverEdge: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/BSNavmeshCoverEdgeBase.h"

class BSPathingStreamWrite;

class BSPathingStreamRead;
class BSNavmeshCoverEdge : public BSNavmeshCoverEdgeBase
{
public:
    float QVertexPosition(unsigned int) const;
    unsigned char QHeight() const;
    unsigned int QContinuous(unsigned int) const;
    unsigned int QContinuous() const;
    bool QConnected(unsigned int) const;
    unsigned int QConnectedStart() const;
    unsigned int QHasLOS(unsigned int) const;
    unsigned int QHasLOS() const;
    unsigned int QLOSDistance(unsigned int) const;
    unsigned int QExtendEdge(unsigned int) const;
    static unsigned char GetCoverHeight(float, bool, bool);
    static unsigned short GetVertexPositionIndex(float);
    void Write(BSPathingStreamWrite &) const;
    void SetHeight(unsigned int);
    void SetConnectionData(bool, bool, unsigned int, unsigned int, bool);
    void SetLOSDistance(float, float);
    void SetExtendEdge(bool, bool);

    unsigned short usVertexArray[2];   // 0x0
    unsigned int uiData;   // 0x4

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    unsigned short QVertexIndex(unsigned int) const;
    unsigned int QConnectedHeight(unsigned int) const;
    void Read(BSPathingStreamRead &);
    void SetVertexPosition(unsigned int, float);
};   // 0x8
