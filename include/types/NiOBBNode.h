// NiOBBNode: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/NiOBBox.h"

class NiAVObject;
class NiMatrix3;
class NiOBBRoot;
class NiPick;
class NiPoint3;

class NiTransform;
class NiOBBNode
{
public:
    virtual ~NiOBBNode();
    virtual bool IsLeaf();
    virtual bool TestCollision(NiOBBNode *, NiAVObject *, NiAVObject *, int, int, unsigned int, unsigned int);
    virtual int FindCollisions(NiOBBNode *, NiAVObject *, NiAVObject *, NiAVObject *, NiAVObject *, int, int, unsigned int, unsigned int, bool &);
    virtual int FindIntersections(const NiPoint3 &, const NiPoint3 &, NiPick &, bool &, NiAVObject *, unsigned int);
    void CreateRecursive(NiOBBRoot *, const unsigned short *, const NiPoint3 *, const NiPoint3 *, float *, NiPoint3 *, int, int, int *, int *, int);
    void ComputeOBB(NiOBBRoot *, const unsigned short *, const NiPoint3 *, float *, NiPoint3 *, int, int, int *);
    NiMatrix3 ComputeCovarianceAndMean(const unsigned short *, const NiPoint3 *, float *, NiPoint3 *, int, int, int *);
    int BoxBoxCollision(NiOBBNode *, NiAVObject *, NiAVObject *, NiAVObject *, NiAVObject *, bool &);

    NiOBBox m_box;   // 0x8
    NiOBBNode *m_pLeft;   // 0x88
    NiOBBNode *m_pRight;   // 0x90
    unsigned int m_uiChangeStamp;   // 0x98

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void TransformBox(const NiTransform &);
    void SetChangeStamp(unsigned int);
};   // 0xa0
