// BSNavmeshTriangle: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class BSPathingStreamWrite;

class BSPathingStreamRead;
struct BSNavmeshTriangle
{
public:
    void Write(BSPathingStreamWrite &) const;
    bool HasEdgeExtraInfo() const;
    unsigned char GetTraversalFlags() const;
    void SetTraversalFlags(const unsigned char);
    float GetHeight() const;
    void SetHeight(const float);
    bool GetFlag(unsigned int) const;
    unsigned short GetVert(unsigned int) const;
    void SetTri(unsigned int, unsigned short);
    bool EdgeHasExtraInfo(int) const;
    unsigned short GetEdgeExtraInfo(int) const;
    void SetEdgeExtraInfo(int, unsigned short);
    void ClearEdgeExtraInfo(int);
    unsigned short GetObjectCount() const;
    void SetObjectCount(unsigned short);
    bool HasCover(unsigned int) const;
    bool HasCover() const;
    unsigned char GetPrecutCount();
    void SetPrecutCount(const unsigned char);
    int Rotate(int);

    unsigned short Vertices[3];   // 0x0
    unsigned short Triangles[3];   // 0x6
    float fHeight;   // 0xc
    unsigned int TriangleFlags;   // 0x10
    unsigned char ucTraversalFlags;   // 0x14

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void Read(BSPathingStreamRead &);
    unsigned int GetTriangleFlags() const;
};   // 0x18
