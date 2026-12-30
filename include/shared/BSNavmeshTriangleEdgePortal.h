#pragma once
#include "f4_common.h"

class BSPathingNumericIDVisitor;
class BSPathingStreamRead;
class BSPathingStreamWrite;
struct BSNavmeshTriangleEdgePortal {
    unsigned otherMeshID;
    unsigned short triangle;
    unsigned char edgeIndex;

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void SetInvalid();
    bool IsValid() const;

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void Write(BSPathingStreamWrite &) const;
    void Read(BSPathingStreamRead &);
    void FixupNumericID(BSPathingNumericIDVisitor &);
};
