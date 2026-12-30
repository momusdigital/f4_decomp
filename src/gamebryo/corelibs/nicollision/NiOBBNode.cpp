// Functions of gamebryo/corelibs/nicollision/NiOBBNode in the original source (src: PDB 1.10.155).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiTransform.h"
#include <stdint.h>
#include "NiPoint3.h"
#include "MemoryManager.h"
#include <stddef.h>
#include <string.h>
#include "NiAVObject.h"
#include "NiPoint4.h"
#include "fields/NiOBBox.h"
#include "types/NiOBBRoot.h"
#include "types/NiPick.h"

// @f4 0x141c03560  gamebryo/corelibs/nicollision/NiOBBNode.cpp:74
class DispatchInterface_27 {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};
class DispatchInterface_42 {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};

extern unsigned char NiOBBNode_vftable[];

uint64_t NiOBBNode_dtor(uint64_t self)
{
    *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(NiOBBNode_vftable);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(self + 0x88);
    if (value2 == 0) {
        return reinterpret_cast<uintptr_t>(NiOBBNode_vftable);
    }
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface_27*>(value2)->Invoke(1);
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(self + 0x90);
    if (value5 == 0) {
        return callResult1;
    }
    return reinterpret_cast<DispatchInterface_42*>(value5)->Invoke(1);
}

// @f4 0x141c035d0  gamebryo/corelibs/nicollision/NiOBBNode.cpp:450
struct SceneData
{
    uintptr_t unk00;
    uintptr_t unk08;
    uintptr_t unk10;
    uintptr_t unk18;
    uintptr_t unk20;
    uintptr_t unk28;
    uintptr_t unk30;
    uintptr_t unk38;
    uintptr_t unk40;
    uintptr_t unk48;
    uintptr_t unk50;
    uintptr_t unk58;
    uintptr_t unk60;
    uintptr_t unk68;
    uintptr_t unk70;
};

struct OBBContext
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

    void NiOBBox_Transform(void* detail);
    int NiOBBox_TestIntersection(void* other);
};

struct OBBNode
{
    virtual void Slot00();
    virtual bool IsTerminalNode();
    virtual bool CompareTreeRecursive(OBBNode* other, SceneData* a2, SceneData* a3, int depthA, int depthB, int idA, int idB);

    OBBContext context;
    OBBNode* leftChild;
    OBBNode* rightChild;
    int cachedId;
};

// Recursively compares this node's context with another node's, refreshing cached ids, and descends into child nodes up to the given depths.
// src: New Vegas NiOBBNode recursive comparison twin.
bool OBBNode::CompareTreeRecursive(OBBNode* other, SceneData* apThisData, SceneData* apOtherData, int depthA, int depthB, int idA,
                                  int idB)
{
    if (!other)
        return false;

    if (idA != this->cachedId)
    {
        this->context.NiOBBox_Transform(&apThisData->unk70);
        this->cachedId = idA;
    }

    if (idB != other->cachedId)
    {
        other->context.NiOBBox_Transform(&apOtherData->unk70);
        other->cachedId = idB;
    }

    if (!this->context.NiOBBox_TestIntersection(&other->context))
        return false;

    if (!depthA || !depthB)
        return true;

    if (this->IsTerminalNode())
    {
        if (other->IsTerminalNode())
            return true;

        if ((!other->leftChild && !other->rightChild))
            return true;

        return this->CompareTreeRecursive(other->leftChild, apThisData, apOtherData, depthA, depthB - 1, idA, idB) ||
               this->CompareTreeRecursive(other->rightChild, apThisData, apOtherData, depthA, depthB - 1, idA, idB);
    }

    if (other->IsTerminalNode())
    {
        if (!this->leftChild || !this->rightChild)
            return true;

        return this->leftChild->CompareTreeRecursive(other, apThisData, apOtherData, depthA - 1, depthB, idA, idB) ||
               this->rightChild->CompareTreeRecursive(other, apThisData, apOtherData, depthA - 1, depthB, idA, idB);
    }

    if (!this->leftChild || !this->rightChild)
        return true;

    int iChildDepthA = depthA - 1;
    int iChildDepthB = depthB - 1;
    return this->leftChild->CompareTreeRecursive(other->leftChild, apThisData, apOtherData, iChildDepthA, iChildDepthB, idA,
                                              idB) ||
           this->leftChild->CompareTreeRecursive(other->rightChild, apThisData, apOtherData, iChildDepthA, iChildDepthB, idA,
                                              idB) ||
           this->rightChild->CompareTreeRecursive(other->leftChild, apThisData, apOtherData, iChildDepthA, iChildDepthB, idA,
                                              idB) ||
           this->rightChild->CompareTreeRecursive(other->rightChild, apThisData, apOtherData, iChildDepthA, iChildDepthB, idA,
                                              idB);
}

// @f4 0x141c038c0  gamebryo/corelibs/nicollision/NiOBBNode.cpp:532
namespace ns_NiOBBNode_FindCollisions {
class NiNode;


class NiOBBox
{
public:
    void Transform(const NiTransform& kXform);
    int TestIntersection(const NiOBBox& kTestBox);

    float m_afBoxData[32];
};

class NiOBBNode
{
public:
    virtual ~NiOBBNode();
    virtual bool IsLeaf();
    virtual void TransformTree();
    virtual int FindCollisions(NiOBBNode* pTestNode, NiAVObject* pkRoot0, NiAVObject* pkRoot1, NiAVObject* pkObj0,
        NiAVObject* pkObj1, int iMaxDepth, int iTestMaxDepth, unsigned int uiChangeStamp0,
        unsigned int uiChangeStamp1, bool& bCollision);

protected:
    int BoxBoxCollision(NiOBBNode* pTestNode, NiAVObject* pkRoot0, NiAVObject* pkRoot1, NiAVObject* pkObj0,
        NiAVObject* pkObj1, bool& bCollision);

public:
    NiOBBox m_box;
    NiOBBNode* m_pLeft;
    NiOBBNode* m_pRight;
    unsigned int m_uiChangeStamp;
};

// src: PC_PDB_2019 0x141c038c0
int NiOBBNode::FindCollisions(NiOBBNode* pTestNode, NiAVObject* pkRoot0, NiAVObject* pkRoot1, NiAVObject* pkObj0,
    NiAVObject* pkObj1, int iMaxDepth, int iTestMaxDepth, unsigned int uiChangeStamp0, unsigned int uiChangeStamp1,
    bool& bCollision)
{
    if (!pTestNode)
        return 0;

    if (uiChangeStamp0 != m_uiChangeStamp)
    {
        m_box.Transform(pkObj0->m_kWorld);
        m_uiChangeStamp = uiChangeStamp0;
    }
    if (uiChangeStamp1 != pTestNode->m_uiChangeStamp)
    {
        pTestNode->m_box.Transform(pkObj1->m_kWorld);
        pTestNode->m_uiChangeStamp = uiChangeStamp1;
    }

    if (!m_box.TestIntersection(pTestNode->m_box))
        return 0;

    if (iMaxDepth == 0 || iTestMaxDepth == 0)
        return BoxBoxCollision(pTestNode, pkRoot0, pkRoot1, pkObj0, pkObj1, bCollision);

    int iRet;
    if (IsLeaf())
    {
        if (pTestNode->IsLeaf() || (!pTestNode->m_pLeft && !pTestNode->m_pRight))
        {
            iRet = BoxBoxCollision(pTestNode, pkRoot0, pkRoot1, pkObj0, pkObj1, bCollision);
            if (iRet >= 1)
                return iRet;
        }
        else
        {
            int iNextTestDepth = iTestMaxDepth - 1;
            iRet = FindCollisions(pTestNode->m_pLeft, pkRoot0, pkRoot1, pkObj0, pkObj1, iMaxDepth, iNextTestDepth,
                uiChangeStamp0, uiChangeStamp1, bCollision);
            if (iRet >= 1)
                return iRet;
            iRet = FindCollisions(pTestNode->m_pRight, pkRoot0, pkRoot1, pkObj0, pkObj1, iMaxDepth, iNextTestDepth,
                uiChangeStamp0, uiChangeStamp1, bCollision);
            if (iRet >= 1)
                return iRet;
        }
    }
    else if (pTestNode->IsLeaf())
    {
        if (!m_pLeft || !m_pRight)
            return BoxBoxCollision(pTestNode, pkRoot0, pkRoot1, pkObj0, pkObj1, bCollision);

        int iNextDepth = iMaxDepth - 1;
        iRet = m_pLeft->FindCollisions(pTestNode, pkRoot0, pkRoot1, pkObj0, pkObj1, iNextDepth, iTestMaxDepth,
            uiChangeStamp0, uiChangeStamp1, bCollision);
        if (iRet >= 1)
            return iRet;
        iRet = m_pRight->FindCollisions(pTestNode, pkRoot0, pkRoot1, pkObj0, pkObj1, iNextDepth, iTestMaxDepth,
            uiChangeStamp0, uiChangeStamp1, bCollision);
        if (iRet >= 1)
            return iRet;
    }
    else
    {
        int iNextDepth = iMaxDepth - 1;
        if (!m_pLeft || !m_pRight)
            return BoxBoxCollision(pTestNode, pkRoot0, pkRoot1, pkObj0, pkObj1, bCollision);

        iRet = m_pLeft->FindCollisions(pTestNode, pkRoot0, pkRoot1, pkObj0, pkObj1, iNextDepth, iTestMaxDepth,
            uiChangeStamp0, uiChangeStamp1, bCollision);
        if (iRet >= 1)
            return iRet;
        iRet = m_pRight->FindCollisions(pTestNode, pkRoot0, pkRoot1, pkObj0, pkObj1, iNextDepth, iTestMaxDepth,
            uiChangeStamp0, uiChangeStamp1, bCollision);
        if (iRet >= 1)
            return iRet;
    }
    return 0;
}
}   // namespace ns_NiOBBNode_FindCollisions

// @f4 0x141c03cb0  gamebryo/corelibs/nicollision/NiOBBNode.cpp:662
struct QueryContext
{
    int unk00;
    void NiOBBox_Transform(void* detail);
    int NiOBBox_TestIntersection_NiPoint3(void* a1, void* a2);
};
struct ChildTest
{
    virtual void Slot00() = 0;
    virtual void Slot04() = 0;
    virtual void Slot08() = 0;
    virtual void Slot0c() = 0;
    virtual int Test(void* a1, void* a2, void* a3, void* a4, void* a5, int a6) = 0;
};
struct RayNode
{
    void* unk00;
    QueryContext context;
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
    int unk7c;
    ChildTest* m_0x80;
    ChildTest* m_0x84;
    int m_0x88;
    int NiOBBNode_FindIntersections(void* a1, void* a2, void* a3, void* a4, void* a5, int a6);
};
int RayNode::NiOBBNode_FindIntersections(void* self, void* origin, void* dir, void* pick, void* bIntersects, int pObj)

{

    if (pObj != m_0x88)

    {

        context.NiOBBox_Transform((char*)bIntersects + 0x70);

        m_0x88 = pObj;

    }

    if (!context.NiOBBox_TestIntersection_NiPoint3(self, origin))

        return 0;

    int result;

    if (m_0x80 != 0)

    {

        result = m_0x80->Test(self, origin, dir, pick, bIntersects, pObj);

        if (result >= 1)

            return result;

    }

    if (m_0x84 != 0)

    {

        result = m_0x84->Test(self, origin, dir, pick, bIntersects, pObj);

        if (result >= 1)

            return result;

    }

    return 0;

}

// @f4 0x141c03da0  gamebryo/corelibs/nicollision/NiOBBNode.cpp:87
namespace ns_NiOBBNode_CreateRecursive {
extern MemoryManager MemoryManager_Instance_cbuffer;extern int MemoryManager_Instance_uiinitFence;void MemoryManager_UpdateInitState(MemoryManager*,int*);
struct Leaf_NiOBBLeaf_ctor;
struct NiOBBNode{
void* field0;void* field8;void* field10;void* field18;void* field20;void* field28;void* field30;void* field38;void* field40;void* field48;void* field50;void* field58;void* field60;void* field68;void* field70;void* field78;void* field80;NiOBBNode* left;NiOBBNode* right;void* field98;
NiOBBNode() throw();static void* operator new(size_t size) throw(){if(MemoryManager_Instance_uiinitFence!=2)MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer,&MemoryManager_Instance_uiinitFence);return MemoryManager_Instance_cbuffer.Allocate(size,0,false);}
void NiOBBNode_ComputeOBB(void*,const unsigned short*,const NiPoint3*,float*,NiPoint3*,int,int,int*);
void NiOBBNode_DivideTriangles(NiPoint3*,int,int,int*,int*,int*,int*);
void NiOBBNode_CreateRecursive(NiOBBRoot*,const unsigned short*,const NiPoint3*,const NiPoint3*,float*,NiPoint3*,int,int,int*,int*,int);
};
struct Leaf_NiOBBLeaf_ctor:NiOBBNode{void* fielda0;void* fielda8;void* fieldb0;Leaf_NiOBBLeaf_ctor(void*,const unsigned short*,const NiPoint3*,const NiPoint3*,unsigned short) throw();};
void NiOBBNode::NiOBBNode_CreateRecursive(NiOBBRoot* pRoot,const unsigned short* pTriList,const NiPoint3* pVertex,const NiPoint3* pWVertex,float* pArea,NiPoint3* pCentroid,int start,int i1,int* pISplit,int* pOSplit,int iBinSize){
NiOBBNode_ComputeOBB(pRoot,pTriList,pVertex,pArea,pCentroid,start,i1,pISplit);
if(i1-start<iBinSize){left=0;right=0;return;}
int split,next;{int middle=0,j1=0;NiOBBNode_DivideTriangles(pCentroid,start,i1,pISplit,&middle,&j1,pOSplit);split=middle;next=j1;}
if(start<split){NiOBBNode* child=new NiOBBNode;left=child;child->NiOBBNode_CreateRecursive(pRoot,pTriList,pVertex,pWVertex,pArea,pCentroid,start,split,pOSplit,pISplit,iBinSize);}else if(start==split){left=new Leaf_NiOBBLeaf_ctor(pRoot,pTriList,pVertex,pWVertex,(unsigned short)pOSplit[start]);}
if(next<i1){NiOBBNode* child=new NiOBBNode;right=child;child->NiOBBNode_CreateRecursive(pRoot,pTriList,pVertex,pWVertex,pArea,pCentroid,next,i1,pOSplit,pISplit,iBinSize);}else if(next==i1){right=new Leaf_NiOBBLeaf_ctor(pRoot,pTriList,pVertex,pWVertex,(unsigned short)pOSplit[i1]);}
}
}   // namespace ns_NiOBBNode_CreateRecursive

// @f4 0x141c04650  gamebryo/corelibs/nicollision/NiOBBNode.cpp:215
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_NiOBBNode_ComputeCovarianceAndMean {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS


// src: PC_PDB_2019 layout (size 0x30); Gamebryo 2.6 NiMatrix3.h
class NiMatrix3
{
public:
    NiMatrix3() {}
    // The game keeps entry (row, col) in m_pEntry[col] (one NiPoint4 per column).
    // Q14: GetEntry reads through a column pointer; the game re-reads the stored entries from memory for the
    // symmetric copies (and re-reads the centre after each store) rather than forwarding the computed values.
    float GetEntry(unsigned int uiRow, unsigned int uiCol) const { const float* pCol = m_pEntry[uiCol].m_pt; return pCol[uiRow]; }
    void SetEntry(unsigned int uiRow, unsigned int uiCol, float fEntry) { m_pEntry[uiCol].m_pt[uiRow] = fEntry; }

    NiPoint4 m_pEntry[3];
};

class NiOBBRoot;

// src: PC_PDB_2019 layout (size 0x80); Gamebryo 2.6 NiOBBox.h
class NiOBBox
{
public:
    NiPoint3& GetCenter() { return m_center; }

    NiPoint3 m_center;
    NiPoint3 m_basis[3];
    float m_extent[3];
    NiPoint3 m_wCenter;
    NiPoint3 m_wBasis[3];
    float m_wExtent[3];
    NiOBBRoot* m_pRoot;
};

// src: PC_PDB_2019 layout (size 0xa0); Gamebryo 2.6 NiOBBNode.h
class NiOBBNode
{
public:
    virtual ~NiOBBNode();
protected:
    NiMatrix3 ComputeCovarianceAndMean(const unsigned short* pTriList, const NiPoint3* pVertex, float* pArea,
        NiPoint3* pCentroid, int i0, int i1, int* pISplit);
public:
    NiOBBox m_box;
    NiOBBNode* m_pLeft;
    NiOBBNode* m_pRight;
    unsigned int m_uiChangeStamp;
};

// src: Gamebryo 2.6 source (NiOBBNode.cpp, NiOBBNode::ComputeCovarianceAndMean)
NiMatrix3 NiOBBNode::ComputeCovarianceAndMean(
    const unsigned short* pTriList, const NiPoint3* pVertex, float* pArea,
    NiPoint3* pCentroid, int i0, int i1, int* pISplit)
{
    NiPoint3 sum(0.0f, 0.0f, 0.0f);
    float fTotArea = 0.0f;
    float pSumCofactors[6] = { 0.f, 0.f, 0.f, 0.f, 0.f, 0.f };

    for (unsigned short i = (unsigned short)i0; i <= i1; i++)
    {
        // get triangle and its attributes
        int usTriangle = pISplit[i];
        int j = 3*usTriangle;
        const NiPoint3& p = pVertex[pTriList[j++]];
        const NiPoint3& q = pVertex[pTriList[j++]];
        const NiPoint3& r = pVertex[pTriList[j++]];
        const NiPoint3& avr = pCentroid[usTriangle];
        float area = pArea[usTriangle];

        // update covariance entries
        fTotArea += area;
        sum += area*avr;
        pSumCofactors[0] += area*(avr.x*avr.x+p.x*p.x+q.x*q.x+r.x*r.x);
        pSumCofactors[1] += area*(avr.x*avr.y+p.x*p.y+q.x*q.y+r.x*r.y);
        pSumCofactors[2] += area*(avr.x*avr.z+p.x*p.z+q.x*q.z+r.x*r.z);
        pSumCofactors[3] += area*(avr.y*avr.y+p.y*p.y+q.y*q.y+r.y*r.y);
        pSumCofactors[4] += area*(avr.y*avr.z+p.y*p.z+q.y*q.z+r.y*r.z);
        pSumCofactors[5] += area*(avr.z*avr.z+p.z*p.z+q.z*q.z+r.z*r.z);
    }

    float fInverseTotalArea = 1.0f/fTotArea;
    float fScale = 0.25f*fInverseTotalArea;

    NiPoint3& center = m_box.GetCenter();
    center = fInverseTotalArea*sum;

    NiMatrix3 C;
    C.SetEntry(0, 0, pSumCofactors[0]*fScale-center.x*center.x);
    C.SetEntry(0, 1, pSumCofactors[1]*fScale-center.x*center.y);
    C.SetEntry(0, 2, pSumCofactors[2]*fScale-center.x*center.z);
    C.SetEntry(1, 1, pSumCofactors[3]*fScale-center.y*center.y);
    C.SetEntry(1, 2, pSumCofactors[4]*fScale-center.y*center.z);
    C.SetEntry(2, 2, pSumCofactors[5]*fScale-center.z*center.z);
    C.SetEntry(1, 0, C.GetEntry(0, 1));
    C.SetEntry(2, 0, C.GetEntry(0, 2));
    C.SetEntry(2, 1, C.GetEntry(1, 2));

    return C;
}
}   // namespace ns_NiOBBNode_ComputeCovarianceAndMean
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x141c04ee0  gamebryo/corelibs/nicollision/NiOBBNode.cpp:336
namespace ns_NiOBBNode_CollisionCallback {
class NiOBBNode;
struct Intersect;
typedef uint32_t (*ContactCallback)(Intersect* event);

struct ContactData
{
    ContactCallback Callback() const
    {
        const size_t callbackOffset = 0x50;
        const char* storage = reinterpret_cast<const char*>(this);
        return *reinterpret_cast<const ContactCallback*>(storage + callbackOffset);
    }
};

struct NiAVObject
{
    ContactData* Data() const
    {
        const size_t contactDataOffset = 0x100;
        const char* storage = reinterpret_cast<const char*>(this);
        return *reinterpret_cast<ContactData* const*>(storage + contactDataOffset);
    }
};

struct NiPoint3
{
    float x;
    float y;
    float z;

    void CopyFrom(const NiPoint3& other)
    {
        x = other.x;
        y = other.y;
        z = other.z;
    }
};

struct Intersect
{
    NiAVObject* pkRoot0;
    NiAVObject* pkRoot1;
    NiAVObject* pkObj0;
    NiAVObject* pkObj1;
    void* firstShape;
    void* secondShape;
    NiPoint3 kNormal0;
    NiPoint3 kNormal1;
};

inline ContactData* FindData(NiAVObject* object, NiAVObject* const& fallback)
{
    ContactData* data = object->Data();
    if (!data)
        data = fallback->Data();
    return data;
}

uint32_t NiOBBNode_CollisionCallback(NiOBBNode* dispatcher, Intersect& intr)
{
    uint32_t firstResult = 0;
    uint32_t secondResult = 0;
    if (intr.pkRoot0)
    {
        ContactData* data = FindData(intr.pkRoot0, intr.pkObj0);
        if (data)
        {
            ContactCallback callback = data->Callback();
            if (callback)
                firstResult = callback(&intr);
        }
    }

    NiAVObject* second = intr.pkRoot1;
    if (second)
    {
        ContactData* data = FindData(second, intr.pkObj1);
        if (data)
        {
            ContactCallback callback = data->Callback();
            if (callback)
            {
                NiAVObject* first = intr.pkRoot0;
                intr.pkRoot0 = second;
                intr.pkRoot1 = first;

                NiPoint3 point;
                point.CopyFrom(intr.kNormal0);
                intr.kNormal0.CopyFrom(intr.kNormal1);
                intr.kNormal1.CopyFrom(point);
                secondResult = callback(&intr);
            }
        }
    }

    if (firstResult || secondResult)
        return firstResult == 2 || secondResult == 2 ? 2 : 1;
    return 0;
}
}   // namespace ns_NiOBBNode_CollisionCallback

// @f4 0x141c05190  gamebryo/corelibs/nicollision/NiOBBNode.inl:17
namespace ns_NiOBBNode_ctor {
// src: PC_PDB_2019 0x141c05190 (function name)
// src: PDB 1.10.155 (class, member and parameter names, layouts, virtual slots)


// NiPoint3::ZERO (src: PDB 1.10.155), a static member the shared map does not name
extern const NiPoint3 NiPoint3_ZERO;

// src: PDB 1.10.155 (members, constructor and its parameter)
class NiOBBox
{
public:
    // An empty box: both centres at the origin, the axes and extents of the model and world boxes zero. The memset
    // destinations are untyped, as the game's code shows: each block is zeroed on its own.
    NiOBBox(NiOBBRoot* pRoot = 0) : m_center(NiPoint3_ZERO), m_wCenter(NiPoint3_ZERO), m_pRoot(pRoot)
    {
        memset(m_basis, 0, sizeof(m_basis));
        memset((void*)m_extent, 0, sizeof(m_extent));
        memset(m_wBasis, 0, sizeof(m_wBasis));
        memset((void*)m_wExtent, 0, sizeof(m_wExtent));
    }

    NiPoint3 m_center;
    NiPoint3 m_basis[3];
    float m_extent[3];
    NiPoint3 m_wCenter;
    NiPoint3 m_wBasis[3];
    float m_wExtent[3];
    NiOBBRoot* m_pRoot;
};

// src: PDB 1.10.155 (members, the default constructor, virtual slots 0 to 4 and their names)
class NiOBBNode
{
public:
    NiOBBNode();
    virtual ~NiOBBNode();

    virtual bool IsLeaf();
    virtual bool TestCollision(NiOBBNode*, NiAVObject*, NiAVObject*, int, int, unsigned int, unsigned int);
    virtual int FindCollisions(NiOBBNode*, NiAVObject*, NiAVObject*, NiAVObject*, NiAVObject*, int, int, unsigned int,
                               unsigned int, bool&);
    virtual int FindIntersections(const NiPoint3&, const NiPoint3&, NiPick&, bool&, NiAVObject*, unsigned int);

private:
    NiOBBox m_box;
    NiOBBNode* m_pLeft;
    NiOBBNode* m_pRight;
    unsigned int m_uiChangeStamp;
};

// A node of a bounding-box tree with an empty box, no children and no change stamp yet.
NiOBBNode::NiOBBNode() : m_pLeft(0), m_pRight(0), m_uiChangeStamp(0)
{
}
}   // namespace ns_NiOBBNode_ctor

// @f4 0x141c05240  gamebryo/corelibs/nicollision/NiOBBox.inl:20
namespace ns_NiOBBox_ctor {
// src: PC_PDB_2019 0x141c05240 (function name)
// src: PDB 1.10.155 (class, member and parameter names, layouts)
class NiOBBRoot;


// NiPoint3::ZERO (src: PDB 1.10.155), a static member the shared map does not name
extern const NiPoint3 NiPoint3_ZERO;

// src: PDB 1.10.155 (members, constructor and its parameter)
class NiOBBox
{
public:
    NiOBBox(NiOBBRoot* pRoot = 0);

    NiPoint3 m_center;
    NiPoint3 m_basis[3];
    float m_extent[3];
    NiPoint3 m_wCenter;
    NiPoint3 m_wBasis[3];
    float m_wExtent[3];
    NiOBBRoot* m_pRoot;
};

// An empty box: both centres at the origin, the axes and extents of the model and world boxes zero. The memset
// destinations are untyped, as the game's code shows: each block is zeroed on its own.
NiOBBox::NiOBBox(NiOBBRoot* pRoot) : m_center(NiPoint3_ZERO), m_wCenter(NiPoint3_ZERO), m_pRoot(pRoot)
{
    memset(m_basis, 0, sizeof(m_basis));
    memset((void*)m_extent, 0, sizeof(m_extent));
    memset(m_wBasis, 0, sizeof(m_wBasis));
    memset((void*)m_wExtent, 0, sizeof(m_wExtent));
}
}   // namespace ns_NiOBBox_ctor

// @f4 0x141c052d0
namespace ns_NiOBBNode_scalar_deleting_dtor {
// Scalar deleting destructor of NiOBBNode. src: RTTI (??_7NiOBBNode@@6B@, vftable slot 0).
extern "C" {
    extern int  MemoryManager_Instance_uiinitFence;
    extern char MemoryManager_Instance_cbuffer;
    void MemoryManager_UpdateInitState(void* heap, int* flag);
    void MemoryManager_Deallocate(void* heap, void* block, bool aligned);
}

// Owned child node: slot 0 is the scalar deleting destructor. src: RTTI
struct IBoundsNode {
    virtual ~IBoundsNode();
};

class NiOBBNode {
public:
    virtual ~NiOBBNode()
    {
        if (m_firstChild) {
            delete m_firstChild;
            if (m_secondChild)
                delete m_secondChild;
        }
    }

    static void operator delete(void* block)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
    }

private:
    int unk08, unk0C, unk10, unk14, unk18, unk1C, unk20, unk24;
    int unk28, unk2C, unk30, unk34, unk38, unk3C, unk40, unk44;
    int unk48, unk4C, unk50, unk54, unk58, unk5C, unk60, unk64;
    int unk68, unk6C, unk70, unk74, unk78, unk7C, unk80, unk84;
    IBoundsNode* m_firstChild;   // 0x88
    IBoundsNode* m_secondChild;  // 0x90
};

NiOBBNode g_node;
}   // namespace ns_NiOBBNode_scalar_deleting_dtor

// @f4 0x141c053f0  gamebryo/corelibs/nicollision/NiOBBNode.inl:24
class NiOBBNode;

bool NiOBBNode_IsLeaf(const NiOBBNode*)
{
    return false;
}

// @f4 0x141c05400  gamebryo/corelibs/nicollision/NiOBBNode.inl:54
struct Obj {
    char m_pad[0x98];
    int m_value;
};

void NiOBBNode_SetChangeStamp(Obj* self, int v) { self->m_value = v; }

// @f4 0x141c05410  gamebryo/corelibs/nicollision/NiOBBox.inl:61
// mov qword ptr [rcx + 0x78], rdx. // src: reasoned name

void NiOBBox_SetRoot(void* self, void* pRoot, void* a3, void* a4)
{
    *(void* *)&((fields::NiOBBox *)self)->m_pRoot = pRoot;
}

// @f4 0x141c05420  gamebryo/corelibs/nicollision/NiOBBNode.inl:49
namespace ns_NiOBBNode_TransformBox {
struct NiOBBNode;

struct NiOBBNode
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
    void TransformBox();
};

void NiOBBox_Transform(void*);

void NiOBBNode::TransformBox()
{
    NiOBBox_Transform(&m8);
}
}   // namespace ns_NiOBBNode_TransformBox
