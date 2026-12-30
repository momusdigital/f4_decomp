// NiOBBLeaf: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/NiOBBNode.h"

class NiAVObject;
class NiOBBNode;
class NiPick;
class NiPoint3;

class NiOBBLeaf : public NiOBBNode
{
public:
    virtual ~NiOBBLeaf();
    virtual bool IsLeaf();
    virtual bool TestCollision(NiOBBNode *, NiAVObject *, NiAVObject *, int, int, unsigned int, unsigned int);
    virtual int FindCollisions(NiOBBNode *, NiAVObject *, NiAVObject *, NiAVObject *, NiAVObject *, int, int, unsigned int, unsigned int, bool &);
    virtual int FindIntersections(const NiPoint3 &, const NiPoint3 &, NiPick &, bool &, NiAVObject *, unsigned int);
    static void ComputeBarycenter(const NiPoint3 &, const NiPoint3 &, const NiPoint3 &, const NiPoint3 &, float *);
    static int TentativeCollision(float, const NiPoint3 &, float, const NiPoint3 &, const NiPoint3 &, const NiPoint3 &, float &, NiPoint3 &, float &, NiPoint3 &);
    static int TestEdgeTri(const NiPoint3 &, const NiPoint3 &, const NiPoint3 **, const NiPoint3 &, float, const NiPoint3 &, float, float &, NiPoint3 &);
    static int FindIntersection(NiOBBLeaf *, NiOBBLeaf *, float &, NiPoint3 &);
    static int FindIntersection(const NiPoint3 **, const NiPoint3 **, const NiPoint3 &, float, float &, NiPoint3 &);
    int FaceFaceCollision(NiOBBLeaf *, NiAVObject *, NiAVObject *, NiAVObject *, NiAVObject *, bool &);

    const NiPoint3 *m_pWorldVertex[3];   // 0xa0
};   // 0xb8
