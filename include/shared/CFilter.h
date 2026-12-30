#pragma once
#include "f4_common.h"

class CFilter
{
public:
    unsigned int uiFilter;

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    bool QNoCollision() const;
    void SetNoCollision(bool);
    bool QBipLayer() const;
    int GetLayer() const;
    void SetLayer(int);
    int GetBipedPart() const;
    unsigned int GetGroup() const;
    void SetGroup(unsigned int);

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    bool QLinkedGroup() const;
};
