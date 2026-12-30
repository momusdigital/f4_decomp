// Functions of gamebryo/corelibs/nicollision/NiOBBLeaf in the original source (src: PDB 1.10.155).
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include <string.h>
#include <xmmintrin.h>
#include <float.h>
#include "NiPoint3.h"
#include "NiAVObject.h"
#include "types/NiOBBNode.h"
#include "types/NiOBBRoot.h"
#include "types/NiOBBox.h"
#include "types/NiTimeController.h"
#include "types/NiExtraDataContainer.h"
#include "types/NiNode.h"

// @f4 0x141c05b50  gamebryo/corelibs/nicollision/NiOBBLeaf.cpp:563
namespace ns_NiOBBLeaf_TestCollision {
struct Bounds
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
    int unk2c;
    int unk30;
    int unk34;
    int unk38;
    int unk3c;
    int unk40;
    int unk44;
    int unk48;
    int unk4c;
    int unk50;
    int unk54;
    int unk58;
    int unk5c;
    int unk60;
    int unk64;
    int unk68;
    int unk6c;
    int unk70;
    int unk74;
    int unk78;
    int NiOBBox_TestIntersection(Bounds* other);
    void NiOBBox_Transform(void* p);
};

struct CollisionNode
{
    virtual bool vfn0();
    virtual bool vfn1();
    virtual bool vfn2(void* a, void* b, void* c, unsigned d, unsigned e, int f, int g);
    Bounds sub;
    void* m_pLeft;
    void* m_pRight;
    int m_uiChangeStamp;
    bool S_try(void* p, void* a2, void* a3, unsigned a4, unsigned n, int k1, int k2)
    {
        return vfn2(p, a2, a3, a4, n, k1, k2);
    }
    bool NiOBBLeaf_TestCollision(CollisionNode* other, unsigned char* a2, unsigned char* a3, int a4, int count, unsigned int k1,
                      unsigned int k2);
};

bool CollisionNode::NiOBBLeaf_TestCollision(CollisionNode* pTestNode, unsigned char* pkObj0, unsigned char* pkObj1, int iMaxDepth,

                                  int iTestMaxDepth, unsigned int uiChangeStamp0, unsigned int uiChangeStamp1)

{

    if (uiChangeStamp0 != m_uiChangeStamp)

    {

        sub.NiOBBox_Transform(pkObj0 + 0x70);

        m_uiChangeStamp = uiChangeStamp0;

    }

    if (uiChangeStamp1 != pTestNode->m_uiChangeStamp)

    {

        pTestNode->sub.NiOBBox_Transform(pkObj1 + 0x70);

        pTestNode->m_uiChangeStamp = uiChangeStamp1;

    }

    if (!sub.NiOBBox_TestIntersection(&pTestNode->sub))

        return false;

    if (pTestNode->vfn1() || iTestMaxDepth == 0 || (!pTestNode->m_pLeft && !pTestNode->m_pRight))

        return true;

    return S_try(pTestNode->m_pLeft, pkObj0, pkObj1, iMaxDepth, iTestMaxDepth - 1, uiChangeStamp0, uiChangeStamp1) ||

           S_try(pTestNode->m_pRight, pkObj0, pkObj1, iMaxDepth, iTestMaxDepth - 1, uiChangeStamp0, uiChangeStamp1);

}
}   // namespace ns_NiOBBLeaf_TestCollision

// @f4 0x141c05ca0  gamebryo/corelibs/nicollision/NiOBBLeaf.cpp:601
namespace ns_NiOBBLeaf_FindCollisions {
struct Transform;
struct NiAVObject {
    void* field00;
    void* field08;
    void* m_kName;
    NiTimeController* m_spControllers;
    NiExtraDataContainer* pExtra;
    NiNode* m_pkParent;
    void* field30;
    void* field38;
    void* field40;
    void* field48;
    void* field50;
    void* field58;
    void* field60;
    void* field68;
    Transform* unused;
};
struct Bounds {
    float field00;
    float field04;
    float field08;
    float field0c;
    float field10;
    float field14;
    float field18;
    float field1c;
    float field20;
    float field24;
    float field28;
    float field2c;
    float field30;
    float field34;
    float field38;
    float field3c;
    float field40;
    float field44;
    float field48;
    float field4c;
    float field50;
    float field54;
    float field58;
    float field5c;
    float field60;
    float field64;
    float field68;
    float field6c;
    float field70;
    float field74;
    float field78;
    float field7c;
    void NiOBBox_Transform(const Transform& transform);
    int NiOBBox_TestIntersection(const Bounds& other);
};
struct Node {
    virtual void slot0();
    virtual bool isLeaf();
    virtual void TestCollision();
    virtual int NiOBBLeaf_FindCollisions(Node* other,NiAVObject* a1,NiAVObject* a2,NiAVObject* bodyA,NiAVObject* bodyB,int a5,int depth,unsigned int stampA,unsigned int stampB,void* a9);
    int NiOBBLeaf_FaceFaceCollision(Node*,void*,void*,NiAVObject*,NiAVObject*,void*);
    int NiOBBNode_BoxBoxCollision(Node*,void*,void*,NiAVObject*,NiAVObject*,void*);
    Bounds bounds;
    Node* childA;
    Node* childB;
    int stamp;
};
int Node::NiOBBLeaf_FindCollisions(Node* pTestNode,NiAVObject* pkRoot0,NiAVObject* pkRoot1,NiAVObject* pkObj0,NiAVObject* pkObj1,int iMaxDepth,int iTestMaxDepth,unsigned int uiChangeStamp0,unsigned int uiChangeStamp1,void* bCollision)
{
    if(uiChangeStamp0!=stamp) {bounds.NiOBBox_Transform(*reinterpret_cast<Transform*>(&pkObj0->unused));stamp=uiChangeStamp0;}
    if(uiChangeStamp1!=pTestNode->stamp) {pTestNode->bounds.NiOBBox_Transform(*reinterpret_cast<Transform*>(&pkObj1->unused));pTestNode->stamp=uiChangeStamp1;}
    if(!bounds.NiOBBox_TestIntersection(pTestNode->bounds))return 0;
    if(!pTestNode->isLeaf()) {
        if(iTestMaxDepth && (pTestNode->childA || pTestNode->childB)) {
            int result=NiOBBLeaf_FindCollisions(pTestNode->childA,pkRoot0,pkRoot1,pkObj0,pkObj1,iMaxDepth,iTestMaxDepth-1,uiChangeStamp0,uiChangeStamp1,bCollision);
            if(result>=1)return result;
            result=NiOBBLeaf_FindCollisions(pTestNode->childB,pkRoot0,pkRoot1,pkObj0,pkObj1,iMaxDepth,iTestMaxDepth-1,uiChangeStamp0,uiChangeStamp1,bCollision);
            if(result>=1)return result;
            return 0;
        }
        return NiOBBNode_BoxBoxCollision(pTestNode,pkRoot0,pkRoot1,pkObj0,pkObj1,bCollision);
    }
    if(iMaxDepth<0 && iTestMaxDepth<0)return NiOBBLeaf_FaceFaceCollision(pTestNode,pkRoot0,pkRoot1,pkObj0,pkObj1,bCollision);
    return NiOBBNode_BoxBoxCollision(pTestNode,pkRoot0,pkRoot1,pkObj0,pkObj1,bCollision);
}
}   // namespace ns_NiOBBLeaf_FindCollisions

// @f4 0x141c060f0  gamebryo/corelibs/nicollision/NiOBBLeaf.cpp:153
namespace ns_NiOBBLeaf_ComputeBarycenter {
// src: PC_PDB_2019 0x141c060f0 (function name)
// src: PDB 1.10.155 (class, method and parameter names, layouts)

// src: PDB 1.10.155 (members, constructors, the difference, operator-=, the dot product)
class NiPoint3
{
public:
    NiPoint3() {}
    NiPoint3(float fX, float fY, float fZ) : x(fX), y(fY), z(fZ) {}
    NiPoint3(const NiPoint3& arOther) : x(arOther.x), y(arOther.y), z(arOther.z) {}

    NiPoint3 operator-(const NiPoint3& pt) const
    {
        NiPoint3 difference(*this);
        difference -= pt;
        return difference;
    }

    NiPoint3& operator-=(const NiPoint3& pt)
    {
        x -= pt.x;
        y -= pt.y;
        z -= pt.z;
        return *this;
    }
    float operator*(const NiPoint3& pt) const { return x * pt.x + y * pt.y + z * pt.z; }

    float x;
    float y;
    float z;
};

// src: PDB 1.10.155 (ComputeBarycenter and its parameters)
class NiOBBLeaf
{
public:
    static void ComputeBarycenter(const NiPoint3& v0, const NiPoint3& v1, const NiPoint3& v2, const NiPoint3& p,
                                  float* pCenter);
};

// The barycentric coordinates of p, a point in the plane of the triangle v0 v1 v2: the least-squares solution over the
// two edges from v2, with the third weight completing the sum to one.
void NiOBBLeaf::ComputeBarycenter(const NiPoint3& v0, const NiPoint3& v1, const NiPoint3& v2, const NiPoint3& p,
                                  float* pCenter)
{
    NiPoint3 firstEdge = v0 - v2;
    NiPoint3 secondEdge = v1 - v2;
    NiPoint3 toPoint = p - v2;

    float firstSquared = firstEdge * firstEdge;
    float edgeProduct = firstEdge * secondEdge;
    float secondSquared = secondEdge * secondEdge;
    float alongFirst = toPoint * firstEdge;
    float alongSecond = toPoint * secondEdge;
    float inverseDeterminant = 1.0f / (firstSquared * secondSquared - edgeProduct * edgeProduct);

    pCenter[0] = inverseDeterminant * (secondSquared * alongFirst - edgeProduct * alongSecond);
    pCenter[1] = inverseDeterminant * (firstSquared * alongSecond - edgeProduct * alongFirst);
    pCenter[2] = 1.0f - pCenter[0] - pCenter[1];
}
}   // namespace ns_NiOBBLeaf_ComputeBarycenter

// @f4 0x141c07050  gamebryo/corelibs/nicollision/NiOBBLeaf.cpp:448
namespace ns_NiOBBLeaf_FindIntersection {
// src: PC_PDB_2019 0x141c07050 (function name)
// src: PDB 1.10.155 (class, method, parameter and local names, layouts)

// src: PDB 1.10.155 (members, constructors, assignment, the difference, operator-=, the dot product, Cross)
class NiPoint3
{
public:
    NiPoint3() {}
    NiPoint3(float fX, float fY, float fZ) : x(fX), y(fY), z(fZ) {}
    NiPoint3(const NiPoint3& arOther) : x(arOther.x), y(arOther.y), z(arOther.z) {}

    NiPoint3& operator=(const NiPoint3& arOther)
    {
        x = arOther.x;
        y = arOther.y;
        z = arOther.z;
        return *this;
    }

    NiPoint3 operator-(const NiPoint3& pt) const
    {
        NiPoint3 difference(*this);
        difference -= pt;
        return difference;
    }

    NiPoint3& operator-=(const NiPoint3& pt)
    {
        x -= pt.x;
        y -= pt.y;
        z -= pt.z;
        return *this;
    }
    float operator*(const NiPoint3& pt) const { return x * pt.x + y * pt.y + z * pt.z; }
    NiPoint3 Cross(const NiPoint3& pt) const { return NiPoint3(y * pt.z - z * pt.y, z * pt.x - x * pt.z, x * pt.y - y * pt.x); }

    float x;
    float y;
    float z;
};

// src: PDB 1.10.155 (FindIntersection, TestEdgeTri and their parameters)
class NiOBBLeaf
{
protected:
    static int FindIntersection(const NiPoint3* pVer0[3], const NiPoint3* pVer1[3], const NiPoint3& V, float fDT,
                                float& fTMin, NiPoint3& pmin);
    static int TestEdgeTri(const NiPoint3& edge0, const NiPoint3& edge1, const NiPoint3* pVer[3], const NiPoint3& N,
                           float fC, const NiPoint3& V, float fDT, float& fTMin, NiPoint3& pmin);
};

// Whether an edge of the triangle pVer0, moving at V over fDT, meets the triangle pVer1: each of its three edges is
// tested against pVer1's plane (normal N, constant fC), keeping the earliest contact in fTMin and pmin.
int NiOBBLeaf::FindIntersection(const NiPoint3* pVer0[3], const NiPoint3* pVer1[3], const NiPoint3& V, float fDT,
                                float& fTMin, NiPoint3& pmin)
{
    NiPoint3 firstSide = *pVer1[1] - *pVer1[0];
    NiPoint3 secondSide = *pVer1[2] - *pVer1[0];
    NiPoint3 N = firstSide.Cross(secondSide);
    float constant = N * *pVer1[0];

    int result = 0;
    result |= TestEdgeTri(*pVer0[0], *pVer0[1], pVer1, N, constant, V, fDT, fTMin, pmin);
    result |= TestEdgeTri(*pVer0[0], *pVer0[2], pVer1, N, constant, V, fDT, fTMin, pmin);
    result |= TestEdgeTri(*pVer0[1], *pVer0[2], pVer1, N, constant, V, fDT, fTMin, pmin);

    return result;
}
}   // namespace ns_NiOBBLeaf_FindIntersection

// @f4 0x141c07210  gamebryo/corelibs/nicollision/NiOBBLeaf.cpp:467
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_NiOBBLeaf_FindIntersection_2 {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS




class NiOBBLeaf : public NiOBBNode {
protected:
    const NiPoint3* m_pWorldVertex[3];

    static int FindIntersection(NiOBBLeaf* pLeaf0, NiOBBLeaf* pLeaf1, float& fT, NiPoint3& p);
    static int FindIntersection(const NiPoint3** const pVer0, const NiPoint3** const pVer1,
                                const NiPoint3& V, float fDT, float& fTMin, NiPoint3& pmin);

    static int TestMotion(const NiPoint3** moving, const NiPoint3** fixed, const NiPoint3& V,
                          float fDT, float& time, NiPoint3& point)
    {
        float limit = FLT_MAX;
        int hit = FindIntersection(moving, fixed, V, fDT, limit, point);
        time = limit;
        return hit;
    }
};

static inline void CopyPoint(NiPoint3& dst, const NiPoint3& src)
{
    dst.x = src.x;
    dst.y = src.y;
    dst.z = src.z;
}

// src: PC_PDB_2019 0x141c07210
int NiOBBLeaf::FindIntersection(NiOBBLeaf* pLeaf0, NiOBBLeaf* pLeaf1, float& fT, NiPoint3& p)
{
    NiPoint3 p0, p1;
    float fT0, fT1;
    const NiOBBRoot& root = *pLeaf0->m_box.m_pRoot;
    NiPoint3 v0;
    v0.x = root.m_velocity.x;
    const NiPoint3& velocity = pLeaf1->m_box.m_pRoot->m_velocity;
    v0.y = root.m_velocity.y;
    v0.z = root.m_velocity.z;
    const NiPoint3 v1 = velocity;
    const float dt0 = root.m_fDeltaTime;
    NiPoint3 V = v0 - v1;
    int hit0 = TestMotion(pLeaf0->m_pWorldVertex, pLeaf1->m_pWorldVertex, V, dt0, fT0, p0);

    const float dt1 = root.m_fDeltaTime;
    CopyPoint(V, v1 - root.m_velocity);
    int hit1 = TestMotion(pLeaf1->m_pWorldVertex, pLeaf0->m_pWorldVertex, V, dt1, fT1, p1);

    if (hit0) {
        if (hit1) {
            if (!(fT0 > fT1)) {
                fT = fT0;
                CopyPoint(p, velocity);
                p *= fT0;
                p += p0;
            } else {
                fT = fT1;
                CopyPoint(p, root.m_velocity);
                p *= fT1;
                p += p1;
            }
        } else {
            fT = fT0;
            CopyPoint(p, velocity);
            p *= fT0;
            p += p0;
        }
    } else if (hit1) {
        fT = fT1;
        CopyPoint(p, root.m_velocity);
        p *= fT1;
        p += p1;
    } else
        return 0;
    return 1;
}
}   // namespace ns_NiOBBLeaf_FindIntersection_2
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x141c07460  gamebryo/corelibs/nicollision/NiOBBLeaf.cpp:534
namespace ns_NiOBBLeaf_FaceFaceCollision {
extern float NiPoint3_ZERO;
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;

class NiPoint3 {
public:
    NiPoint3() : x(NiPoint3_ZERO), y(NiPoint3_ZERO_y), z(NiPoint3_ZERO_z) {}
    float x, y, z;
};


class NiCollisionGroup {
public:
    class Intersect {
    public:
        Intersect() : fTime(0.0f), appkTri1(nullptr), appkTri2(nullptr) {}

        NiAVObject* pkRoot0;
        NiAVObject* pkRoot1;
        NiAVObject* pkObj0;
        NiAVObject* pkObj1;
        float fTime;
        NiPoint3 kPoint;
        NiPoint3 kNormal0;
        NiPoint3 kNormal1;
        const NiPoint3** appkTri1;
        const NiPoint3** appkTri2;
    };
};

class NiOBBox {
public:
    void ComputeNormal(const NiPoint3& kPoint, NiPoint3& kNormal) const;
    uint8_t pad00[160 - 8];
};

class NiOBBNode {
protected:
    int CollisionCallback(NiCollisionGroup::Intersect& kIntersect);

public:
    uint8_t pad00[8];
    NiOBBox m_kBox;
};

class NiOBBLeaf : public NiOBBNode {
protected:
    static int FindIntersection(NiOBBLeaf* pTestLeaf0, NiOBBLeaf* pTestLeaf1, float& fTime, NiPoint3& kPoint);

    // src: PC_PDB_2019 0x141c07460
    int FaceFaceCollision(NiOBBLeaf* pTestLeaf, NiAVObject* pkRoot0, NiAVObject* pkRoot1, NiAVObject* pkObj0, NiAVObject* pkObj1, bool& bCollision);

public:
    const NiPoint3* m_pWorldVertex[3];
};

int NiOBBLeaf::FaceFaceCollision(NiOBBLeaf* pTestLeaf, NiAVObject* pkRoot0, NiAVObject* pkRoot1, NiAVObject* pkObj0, NiAVObject* pkObj1, bool& bCollision) {
    NiCollisionGroup::Intersect intr;
    intr.pkObj0 = pkObj0;
    intr.pkObj1 = pkObj1;
    intr.pkRoot0 = pkRoot0;
    intr.pkRoot1 = pkRoot1;

    if (FindIntersection(this, pTestLeaf, intr.fTime, intr.kPoint)) {
        bCollision = true;
        intr.appkTri1 = m_pWorldVertex;
        intr.appkTri2 = pTestLeaf->m_pWorldVertex;
        m_kBox.ComputeNormal(intr.kPoint, intr.kNormal0);
        pTestLeaf->m_kBox.ComputeNormal(intr.kPoint, intr.kNormal1);
        return CollisionCallback(intr);
    }
    return 0;
}
}   // namespace ns_NiOBBLeaf_FaceFaceCollision

// @f4 0x141c07570
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void NiOBBNode_dtor(void*, int);

void* NiOBBLeaf_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    NiOBBNode_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}

// @f4 0x141c07630  gamebryo/corelibs/nicollision/NiOBBLeaf.inl:19
class NiOBBLeaf;

bool NiOBBLeaf_IsLeaf(const NiOBBLeaf*)
{
    return true;
}

// @f4 0x141c07640  gamebryo/corelibs/nicollision/NiPick.inl:285
struct Components
{
    float first;
    float second;
    float third;
};

struct ParameterBlock
{
    unsigned char header[0x14];
    Components components;
};

void NiPick_Record_SetNormal(ParameterBlock* block, const Components& components)
{
    block->components = components;
}
