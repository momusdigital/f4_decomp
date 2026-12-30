// NavMeshInfo: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/BSNavmeshInfo.h"

class NavMesh;
class PathingCell;

class NavMeshInfo : public BSNavmeshInfo
{
public:
    void CopyTo(NavMeshInfo *) const;
    void CreateFromNavMesh(const NavMesh &);
    bool GetNavMesh(NavMesh *&) const;
    void SetNavMesh(NavMesh *);
    void SetAltered(bool);
    const PathingCell *QCell() const;
    PathingCell *QCell();
    bool RemoveDuplicateConnections();

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    bool QHasMesh() const;
};   // 0x60
