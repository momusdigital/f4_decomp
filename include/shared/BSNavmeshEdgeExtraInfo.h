#pragma once
#include "f4_common.h"
#include "shared/BSNavmeshTriangleEdgePortal.h"

class BSPathingStreamWrite;
class BSPathingNumericIDVisitor;
class BSPathingStreamRead;
struct BSNavmeshEdgeExtraInfo {
    unsigned type;
    BSNavmeshTriangleEdgePortal portal;

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void Write(BSPathingStreamWrite &) const;

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void Read(BSPathingStreamRead &);
    void FixupNumericID(BSPathingNumericIDVisitor &);
};
