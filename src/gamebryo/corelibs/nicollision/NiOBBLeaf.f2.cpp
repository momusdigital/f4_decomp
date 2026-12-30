// Functions of gamebryo/corelibs/nicollision/NiOBBLeaf in the original source (src: PDB 1.10.155).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiTransform.h"
#include <math.h>
#include "NiPoint3.h"
#include "types/NiOBBRoot.h"
#include "types/NiOBBox.h"
#include "types/NiOBBLeaf.h"

// @f4 0x141c05eb0  gamebryo/corelibs/nicollision/NiOBBLeaf.cpp:652
namespace ns_NiOBBLeaf_FindIntersections {
// src: PC_PDB_2019 0x141c05eb0 (function name)
// src: PDB 1.10.155 (class, member, method, parameter and local names, layouts, virtual slots)

// src: PDB 1.10.155 (members, constructors, assignment, the difference, operator-=, Cross, Unitize)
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
    NiPoint3 Cross(const NiPoint3& pt) const { return NiPoint3(y * pt.z - z * pt.y, z * pt.x - x * pt.z, x * pt.y - y * pt.x); }

    // scaled to unit length, or the zero vector when too short to scale
    void Unitize()
    {
        float length = sqrtf(x * x + y * y + z * z);
        if (length > 1e-06f)
        {
            float inverse = 1.0f / length;
            x *= inverse;
            y *= inverse;
            z *= inverse;
        }
        else
        {
            x = 0.0f;
            y = 0.0f;
            z = 0.0f;
        }
    }

    float x;
    float y;
    float z;
};


// src: PDB 1.10.155 (members, GetWorldTransform): only the world transform is used here
class NiAVObject
{
public:
    const NiTransform& GetWorldTransform() const { return m_kWorld; }

private:
    uint8_t unknown000[0x70];
    NiTransform m_kWorld;
};

// src: PDB 1.10.155 (nested classes, members, GetFrontOnly, GetReturnNormal, Add, the record's setters, AddNew, the
// results' virtual destructor)
class NiPick
{
public:
    class Record
    {
    public:
        void SetIntersection(const NiPoint3& kIntersect) { m_intersect = kIntersect; }
        void SetNormal(const NiPoint3& kNormal) { m_normal = kNormal; }
        void SetDistance(float fDistance) { m_fDistance = fDistance; }

    private:
        uint8_t unknown000[0x8];
        NiPoint3 m_intersect;
        NiPoint3 m_normal;
        float m_fDistance;
    };

    class Results
    {
    public:
        virtual ~Results();

        Record* AddNew(NiAVObject* pkObject);

    private:
        uint8_t unknown008[0x10];
        unsigned int m_uiValidResults;
    };

    bool GetFrontOnly() const { return m_bFrontOnly; }
    bool GetReturnNormal() const { return m_bReturnNormal; }
    Record* Add(NiAVObject* pkObject) { return m_pickResults.AddNew(pkObject); }

private:
    uint8_t unknown000[0x10];
    bool m_bFrontOnly;
    uint8_t unknown011[0xF];
    Results m_pickResults;
    uint8_t unknown040[0x9];
    bool m_bReturnNormal;
};

namespace NiCollisionUtils
{
    // src: PDB 1.10.155 (parameters)
    bool IntersectTriangle(const NiPoint3& kOrigin, const NiPoint3& kDir, const NiPoint3& kV1, const NiPoint3& kV2,
                           const NiPoint3& kV3, bool bCull, NiPoint3& kIntersect, float& r, float& s, float& t);
}


// src: PDB 1.10.155 (members, virtual slots 0 to 4 and their names)
class NiOBBNode
{
public:
    virtual ~NiOBBNode();

    virtual bool IsLeaf();
    virtual bool TestCollision(NiOBBNode*, NiAVObject*, NiAVObject*, int, int, unsigned int, unsigned int);
    virtual int FindCollisions(NiOBBNode*, NiAVObject*, NiAVObject*, NiAVObject*, NiAVObject*, int, int, unsigned int,
                               unsigned int, bool&);
    virtual int FindIntersections(const NiPoint3&, const NiPoint3&, NiPick&, bool&, NiAVObject*, unsigned int);

protected:
    NiOBBox m_box;
    NiOBBNode* m_pLeft;
    NiOBBNode* m_pRight;
    unsigned int m_uiChangeStamp;
};

// src: PDB 1.10.155 (base, member, the overrides, FindIntersections and its parameters)
class NiOBBLeaf : public NiOBBNode
{
public:
    virtual bool IsLeaf();
    virtual bool TestCollision(NiOBBNode*, NiAVObject*, NiAVObject*, int, int, unsigned int, unsigned int);
    virtual int FindCollisions(NiOBBNode*, NiAVObject*, NiAVObject*, NiAVObject*, NiAVObject*, int, int, unsigned int,
                               unsigned int, bool&);
    virtual int FindIntersections(const NiPoint3& origin, const NiPoint3& dir, NiPick& pick, bool& bIntersects,
                                  NiAVObject* pObj, unsigned int uiChangeStamp);

private:
    const NiPoint3* m_pWorldVertex[3];
};

// The pick of this leaf's triangle by the ray from origin along dir: the box brought up to the object's world transform
// when its change stamp is old, and on a hit a pick record with the point, the distance along the ray and, when the pick
// asks for it, the triangle's unit normal. The search always goes on (0).
int NiOBBLeaf::FindIntersections(const NiPoint3& origin, const NiPoint3& dir, NiPick& pick, bool& bIntersects,
                                 NiAVObject* pObj, unsigned int uiChangeStamp)
{
    if (uiChangeStamp != m_uiChangeStamp)
    {
        m_box.Transform(pObj->GetWorldTransform());
        m_uiChangeStamp = uiChangeStamp;
    }

    NiPoint3 intersect;
    float fLineParam;
    float fTriParam1;
    float fTriParam2;

    bIntersects = NiCollisionUtils::IntersectTriangle(origin, dir, *m_pWorldVertex[0], *m_pWorldVertex[1],
                                                      *m_pWorldVertex[2], pick.GetFrontOnly(), intersect, fLineParam,
                                                      fTriParam1, fTriParam2);

    if (bIntersects)
    {
        NiPick::Record* pHitRecord = pick.Add(pObj);
        pHitRecord->SetIntersection(intersect);
        pHitRecord->SetDistance(fLineParam);

        if (pick.GetReturnNormal())
        {
            NiPoint3 firstEdge = *m_pWorldVertex[1];
            firstEdge -= *m_pWorldVertex[0];
            NiPoint3 secondEdge = *m_pWorldVertex[2];
            secondEdge -= *m_pWorldVertex[0];
            NiPoint3 faceNormal = firstEdge.Cross(secondEdge);
            faceNormal.Unitize();
            pHitRecord->SetNormal(faceNormal);
        }
    }

    return 0;
}
}   // namespace ns_NiOBBLeaf_FindIntersections

// @f4 0x141c062f0  gamebryo/corelibs/nicollision/NiOBBLeaf.cpp:173
struct SweepPoint {
    float x, y, z;

    SweepPoint(float xValue, float yValue, float zValue) : x(xValue), y(yValue), z(zValue) {}
    SweepPoint(const SweepPoint &rhs) : x(rhs.x), y(rhs.y), z(rhs.z) {}
    SweepPoint &operator=(const SweepPoint &b) {
        x = b.x;
        y = b.y;
        z = b.z;
        return *this;
    }
    float dot(const SweepPoint &b) const { return x * b.x + y * b.y + z * b.z; }
    void operator*=(float s) {
        x *= s;
        y *= s;
        z *= s;
    }
    void operator+=(const SweepPoint &b) {
        x += b.x;
        y += b.y;
        z += b.z;
    }
};

int NiOBBLeaf_TentativeCollision(float duration, const SweepPoint &normal, float constant, const SweepPoint &velocity,
                  const SweepPoint &a, const SweepPoint &b, float &firstTime, SweepPoint &firstPoint,
                  float &lastTime, SweepPoint &lastPoint) {
    const float startTime = 0.0f;
    const float endTime = duration;
    const float interval = endTime - startTime;
    SweepPoint aStartPosition = velocity;
    aStartPosition *= startTime;
    aStartPosition += a;
    const float aStart = normal.dot(aStartPosition) - constant;

    SweepPoint bStartPosition = velocity;
    bStartPosition *= startTime;
    bStartPosition += b;
    const float bStart = normal.dot(bStartPosition) - constant;

    SweepPoint aEndPosition = velocity;
    aEndPosition *= interval;
    aEndPosition += a;
    const float aEnd = normal.dot(aEndPosition) - constant;

    SweepPoint bEndPosition = velocity;
    bEndPosition *= interval;
    bEndPosition += b;
    const float bEnd = normal.dot(bEndPosition) - constant;

    int haveFirstContact = 0;

    if (aStart * bStart <= 0.0f) {
        if (aStart == 0.0f && bStart == 0.0f) {
            firstTime = 0.0f;
            lastTime = 0.0f;
            firstPoint = velocity;
            firstPoint *= firstTime;
            firstPoint += a;
            lastPoint = velocity;
            lastPoint *= lastTime;
            lastPoint += b;
            return 1;
        }
        firstTime = 0.0f;
        float fraction = aStart / (aStart - bStart);
        SweepPoint end = b;
        firstPoint = a;
        firstPoint *= 1.0f - fraction;
        end *= fraction;
        firstPoint += end;
        end = velocity;
        end *= firstTime;
        firstPoint += end;
        haveFirstContact = 1;
    }

    if (aStart * aEnd <= 0.0f) {
        if (aStart == 0.0f && aEnd == 0.0f) {
            firstTime = 0.0f;
            lastTime = endTime;
            firstPoint = velocity;
            firstPoint *= firstTime;
            firstPoint += a;
            lastPoint = velocity;
            lastPoint *= lastTime;
            lastPoint += a;
            return 1;
        }
        float time = duration * aStart / (aStart - aEnd);
        SweepPoint point = velocity;
        point *= time;
        point += a;
        if (haveFirstContact) {
            lastTime = time;
            lastPoint = point;
            if (firstTime > lastTime) {
                float savedTime = firstTime;
                firstTime = lastTime;
                lastTime = savedTime;
                SweepPoint savedPoint = firstPoint;
                firstPoint = lastPoint;
                lastPoint = savedPoint;
            }
            return 1;
        }
        firstTime = time;
        firstPoint = point;
        haveFirstContact = 1;
    }

    if (bStart * bEnd <= 0.0f) {
        if (bStart == 0.0f && bEnd == 0.0f) {
            firstTime = 0.0f;
            lastTime = endTime;
            firstPoint = velocity;
            firstPoint *= firstTime;
            firstPoint += b;
            lastPoint = velocity;
            lastPoint *= lastTime;
            lastPoint += b;
            return 1;
        }
        float time = duration * bStart / (bStart - bEnd);
        SweepPoint point = velocity;
        point *= time;
        point += b;
        if (haveFirstContact) {
            lastTime = time;
            lastPoint = point;
            if (firstTime > lastTime) {
                float savedTime = firstTime;
                firstTime = lastTime;
                lastTime = savedTime;
                SweepPoint savedPoint = firstPoint;
                firstPoint = lastPoint;
                lastPoint = savedPoint;
            }
            return 1;
        }
        firstTime = time;
        firstPoint = point;
        haveFirstContact = 1;
    }

    if (aEnd * bEnd <= 0.0f) {
        if (aEnd == 0.0f && bEnd == 0.0f) {
            firstTime = endTime;
            lastTime = endTime;
            firstPoint = velocity;
            firstPoint *= firstTime;
            firstPoint += a;
            lastPoint = velocity;
            lastPoint *= lastTime;
            lastPoint += b;
            return 1;
        }
        float time = endTime;
        float fraction = aEnd / (aEnd - bEnd);
        SweepPoint motion = velocity;
        SweepPoint point = a;
        point *= (1.0f - fraction);
        motion *= time;
        point += motion;
        SweepPoint end = b;
        end *= fraction;
        point += end;
        if (haveFirstContact) {
            lastTime = time;
            lastPoint = point;
            if (firstTime > lastTime) {
                float savedTime = firstTime;
                firstTime = lastTime;
                lastTime = savedTime;
                SweepPoint savedPoint = firstPoint;
                firstPoint = lastPoint;
                lastPoint = savedPoint;
            }
            return 1;
        }
        firstTime = time;
        firstPoint = point;
        haveFirstContact = 1;
    }
    if (haveFirstContact) {
        lastTime = firstTime;
        lastPoint = firstPoint;
        return 1;
    }
    return 0;
}

// @f4 0x141c06c50  gamebryo/corelibs/nicollision/NiOBBLeaf.cpp:343
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS


// src: PC_PDB_2019 0x141c06c50
// src: Gamebryo 2.6 source (NiOBBLeaf.cpp, NiOBBLeaf::TestEdgeTri)
int NiOBBLeaf::TestEdgeTri(const NiPoint3& edge0, const NiPoint3& edge1,
    const NiPoint3* pVer[3], const NiPoint3& N, float fC, const NiPoint3& V,
    float fDT, float& fTMin, NiPoint3& pmin)
{
    float fT0, fT1;
    NiPoint3 p0, p1;

    if (TentativeCollision(fDT, N, fC, V, edge0, edge1, fT0, p0, fT1, p1))
    {
        // clip time-projected edge against triangle

        float pBary0[3], pBary1[3];
        // Q14: vertices bound in reverse order (v2, v1, v0).
        const NiPoint3& v2 = *pVer[2];
        const NiPoint3& v1 = *pVer[1];
        const NiPoint3& v0 = *pVer[0];
        ComputeBarycenter(v0, v1, v2, p0, pBary0);
        ComputeBarycenter(v0, v1, v2, p1, pBary1);

        float fS, fT, fA0, fA1, fA2;

        if (pBary0[0] < 0.0f)
        {
            if (pBary1[0] < 0.0f)
                return 0;

            fS = pBary0[0] / (pBary0[0] - pBary1[0]);
            fA1 = (1 - fS) * pBary0[1] + fS * pBary1[1];
            fA2 = (1 - fS) * pBary0[2] + fS * pBary1[2];
            if (fA1 >= 0.0f && fA2 >= 0.0f)
            {
                fT = fT0 * (1 - fS) + fT1 * fS;
                if (fT < fTMin)
                {
                    fTMin = fT;
                    // Q14: pmin starts as p1*fS and gains the p0 terms per component.
                    pmin = p1 * fS;
                    pmin.x += (1 - fS) * p0.x;
                    pmin.y += (1 - fS) * p0.y;
                    pmin.z += (1 - fS) * p0.z;
                }
                return 1;
            }
            else
                return 0;
        }

        if (pBary0[1] < 0.0f)
        {
            if (pBary1[1] < 0.0f)
                return 0;

            fS = pBary0[1] / (pBary0[1] - pBary1[1]);
            fA0 = (1 - fS) * pBary0[0] + fS * pBary1[0];
            fA2 = (1 - fS) * pBary0[2] + fS * pBary1[2];
            if (fA0 >= 0.0f && fA2 >= 0.0f)
            {
                fT = fT0 * (1 - fS) + fT1 * fS;
                if (fT < fTMin)
                {
                    fTMin = fT;
                    // Q14: pmin starts as p1*fS and gains the p0 terms per component.
                    pmin = p1 * fS;
                    pmin.x += (1 - fS) * p0.x;
                    pmin.y += (1 - fS) * p0.y;
                    pmin.z += (1 - fS) * p0.z;
                }
                return 1;
            }
            else
                return 0;
        }

        if (pBary0[2] < 0.0f)
        {
            if (pBary1[2] < 0.0f)
                return 0;

            fS = pBary0[2] / (pBary0[2] - pBary1[2]);
            fA0 = (1 - fS) * pBary0[0] + fS * pBary1[0];
            fA1 = (1 - fS) * pBary0[1] + fS * pBary1[1];
            if (fA0 >= 0.0f && fA1 >= 0.0f)
            {
                fT = fT0 * (1 - fS) + fT1 * fS;
                if (fT < fTMin)
                {
                    fTMin = fT;
                    // Q14: pmin starts as p1*fS and gains the p0 terms per component.
                    pmin = p1 * fS;
                    pmin.x += (1 - fS) * p0.x;
                    pmin.y += (1 - fS) * p0.y;
                    pmin.z += (1 - fS) * p0.z;
                }
                return 1;
            }
            else
                return 0;
        }

        if (fT0 < fTMin)
        {
            fTMin = fT0;
            pmin = p0;
        }

        return 1;
    }

    return 0;
}
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
