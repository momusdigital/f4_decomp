#pragma once
#include "f4_common.h"

// A form the navmesh can be cut by.  src: PC_PDB_2019 (class name); layout src: reasoned (one pointer, cleared)
class TESBoundObject;
class TESFile;
class BGSNavmeshableObject {
public:
    BGSNavmeshableObject() : data(0) {}
    void* data;

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static BGSNavmeshableObject *GetAsNavmeshableObject(TESBoundObject *);
    void LoadEmbeddedNavmesh(TESFile *);

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    bool HasEmbeddedNavmesh() const;
};
