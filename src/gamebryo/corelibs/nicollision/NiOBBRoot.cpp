// Functions of gamebryo/corelibs/nicollision/NiOBBRoot in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include <stddef.h>
#include <stdint.h>
#include "NiPoint3.h"
#include <new>
#include <algorithm>
#include <array>
#include <string.h>

// @f4 0x141bf3980  gamebryo/corelibs/nicollision/NiOBBRoot.cpp:26
namespace ns_NiOBBRoot_ctor {

extern unsigned int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];

struct MemoryAccess : MemoryManager {
    static void Init() throw() { UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence); }
};

static inline MemoryManager& GetMemoryManager() throw()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryAccess::Init();
    return *(MemoryManager*)MemoryManager_Instance_cbuffer;
}

extern const float NiPoint3_ZERO;
extern const float NiPoint3_ZERO_y;
extern const float NiPoint3_ZERO_z;

class __declspec(align(16)) NiTransform {
public:
    NiTransform() throw() { m_fScale = 1.0f; }
    void MakeIdentity() throw();
    char m_rotateAndTranslate[0x3c];
    float m_fScale;
};

class NiOBBRoot;
class NiOBBTree { public: char base[0xa0]; };
class NiOBBNode : public NiOBBTree {
public:
    NiOBBNode(NiOBBRoot* pRoot, unsigned short usTriangles, const unsigned short* pTriList, const NiPoint3* pVertex, const NiPoint3* pWVertex, int iBinSize);
};
class NiOBBLeaf : public NiOBBTree {
public:
    NiOBBLeaf(NiOBBRoot* pRoot, const unsigned short* pTriList, const NiPoint3* pVertex, const NiPoint3* pWVertex, unsigned short usTriangles) throw();
    char pad[0x18];
};

class NiOBBRoot {
public:
    NiOBBRoot(unsigned short usTriangles, const unsigned short* pTriList, const NiPoint3* pVertex, const NiPoint3* pWVertex, int iBinSize) throw();
    virtual ~NiOBBRoot() throw();

    unsigned int m_fDeltaTime;
    NiOBBTree* m_pTree;
    bool m_bTransformChanged;
    NiPoint3 m_velocity;
    NiTransform m_xform;
    unsigned int m_uiChangeStamp;
};

// src: PC_PDB_2019 0x141bf3980
NiOBBRoot::NiOBBRoot(unsigned short usTriangles, const unsigned short* pTriList, const NiPoint3* pVertex, const NiPoint3* pWVertex, int iBinSize) throw()
{
    if (usTriangles > 1) {
        void* pMem = GetMemoryManager().Allocate(sizeof(NiOBBNode), 0, false);
        m_pTree = pMem ? new (pMem) NiOBBNode(this, usTriangles, pTriList, pVertex, pWVertex, iBinSize) : 0;
    } else {
        void* pMem = GetMemoryManager().Allocate(sizeof(NiOBBLeaf), 0, false);
        m_pTree = pMem ? new (pMem) NiOBBLeaf(this, pTriList, pVertex, pWVertex, 0) : 0;
    }
    m_fDeltaTime = 0;
    m_velocity.x = NiPoint3_ZERO;
    m_velocity.y = NiPoint3_ZERO_y;
    m_velocity.z = NiPoint3_ZERO_z;
    m_xform.MakeIdentity();
    m_uiChangeStamp = 0;
    m_bTransformChanged = false;
}
}   // namespace ns_NiOBBRoot_ctor

// @f4 0x141bf3b20  gamebryo/corelibs/nicollision/NiOBBRoot.cpp:53
namespace ns_NiOBBRoot_Transform {
// A matrix row. Assignment goes through the by-value setter: the game copies the first component through a general
// register and the other three through SSE registers, which is how this forwarding compiles.
class __declspec(align(16)) NiPoint4
{
public:
    NiPoint4& operator=(const NiPoint4& src)
    {
        Set(src.x, src.y, src.z, src.w);
        return *this;
    }

    void Set(float fX, float fY, float fZ, float fW)
    {
        x = fX;
        y = fY;
        z = fZ;
        w = fW;
    }

    float x;
    float y;
    float z;
    float w;
};

class NiMatrix3
{
public:
    NiPoint4 m_pEntry[3];
};

class NiTransform
{
public:
    bool operator!=(const NiTransform& xform) const;

    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};

class NiOBBNode;

class NiOBBRoot
{
public:
    virtual ~NiOBBRoot();

    void Transform(const NiTransform& xform);

    float m_fDeltaTime;
    NiOBBNode* m_pTree;
    bool m_bTransformChanged;
    NiPoint3 m_velocity;
    NiTransform m_xform;
    unsigned int m_uiChangeStamp;
};

// src: PC_PDB_2019 0x141bf3b20
void NiOBBRoot::Transform(const NiTransform& xform)
{
    if (m_xform != xform)
    {
        m_xform = xform;
        m_uiChangeStamp++;
        m_bTransformChanged = true;
    }
}
}   // namespace ns_NiOBBRoot_Transform

// @f4 0x141bf3bf0  gamebryo/corelibs/nicollision/NiOBBRoot.cpp:64
// src: RTTI (NiOBBRoot, virtual slot 1) and Gamebryo's shape (an OBB root forwards collision tests to its root OBB
// node, passing both roots' time stamps): false for a missing root or a test against itself. Real name unknown.

class NiOBBNode
{
public:
    virtual void Unk00();
    virtual void IsLeaf();
    virtual bool TestCollision(NiOBBNode* other, void* a, void* b, uint32_t c, uint32_t d, uint32_t time0,
                               uint32_t time1);
};

// src: RTTI (NiOBBRoot)
class NiOBBRoot
{
public:
    virtual ~NiOBBRoot();
    virtual bool TestCollision(NiOBBRoot* other, void* a, void* b, uint32_t c, uint32_t d);

    void* unk08;          // 08
    NiOBBNode* root;      // 10
    char unk18[0x70 - 0x18];
    uint32_t timeStamp;   // 70
};

bool NiOBBRoot::TestCollision(NiOBBRoot* other, void* a, void* b, uint32_t c, uint32_t d)
{
    if (this == other || !other)
        return false;
    return root->TestCollision(other->root, a, b, c, d, timeStamp, other->timeStamp);
}

// @f4 0x141bf3c50  gamebryo/corelibs/nicollision/NiOBBRoot.cpp:76
namespace ns_NiOBBRoot_FindCollisions {
class NiAVObject;
class NiPoint3;
class NiPick;

// NiOBBNode // src: PDB 1.10.155
class NiOBBNode
{
public:
    virtual ~NiOBBNode();
    virtual bool IsLeaf();
    virtual bool TestCollision(NiOBBNode* pTestNode, NiAVObject* pkObj0, NiAVObject* pkObj1, int iMaxDepth, int iTestMaxDepth, unsigned int uiChangeStamp0, unsigned int uiChangeStamp1);
    virtual int FindCollisions(NiOBBNode* pTestNode, NiAVObject* pkObj0, NiAVObject* pkObj1, NiAVObject* pThisObj, NiAVObject* pOtherObj, int iMaxDepth, int iTestMaxDepth, unsigned int uiChangeStamp0, unsigned int uiChangeStamp1, bool* bCollision);
    virtual int FindIntersections(const NiPoint3* pOrigin, const NiPoint3* pDir, NiPick* pPick, bool* bIntersects, NiAVObject* pObj, unsigned int uiChangeStamp);
};

// NiOBBRoot // src: PDB 1.10.155
class NiOBBRoot
{
public:
    virtual ~NiOBBRoot();
    virtual bool TestCollision(NiOBBRoot* pTestRoot, NiAVObject* pkObj0, NiAVObject* pkObj1, int iMaxDepth, int iTestMaxDepth);
    virtual int FindCollisions(NiOBBRoot* pTestRoot, NiAVObject* pThisRoot, NiAVObject* pOtherRoot, NiAVObject* pThisObj, NiAVObject* pOtherObj, int iMaxDepth, int iTestMaxDepth, bool* bCollision);
    virtual int FindIntersections(const NiPoint3* pOrigin, const NiPoint3* pDir, NiPick* pPick, bool* bIntersects, NiAVObject* pObj, unsigned int uiChangeStamp);

    float m_fDeltaTime;             // 0x08
    NiOBBNode* m_pTree;             // 0x10
    bool m_bTransformChanged;       // 0x18
    unsigned char _pad19[0x57];     // 0x19
    unsigned int m_uiChangeStamp;   // 0x70
};

// NiOBBRoot::FindCollisions // src: PDB 1.10.155
int NiOBBRoot::FindCollisions(NiOBBRoot* pTestRoot, NiAVObject* pThisRoot, NiAVObject* pOtherRoot, NiAVObject* pThisObj, NiAVObject* pOtherObj, int iMaxDepth, int iTestMaxDepth, bool* bCollision)
{
    if (this == pTestRoot || pTestRoot == nullptr)
        return 0;

    unsigned int uiTestStamp = pTestRoot->m_uiChangeStamp;

    return m_pTree->FindCollisions(pTestRoot->m_pTree, pThisRoot, pOtherRoot, pThisObj, pOtherObj, iMaxDepth, iTestMaxDepth, m_uiChangeStamp, uiTestStamp, bCollision);
}
}   // namespace ns_NiOBBRoot_FindCollisions

// @f4 0x141bf3ce0  gamebryo/corelibs/nicollision/NiOBBRoot.cpp:88
class NiOBBRoot_FindIntersections_Target
{
public:
    virtual void  Unk00();
    virtual void  Unk01();
    virtual void  Unk02();
    virtual void  Unk03();
    virtual void* Handle(void* a, void* b, void* c, void* d); // 0x20
};

// Reasoned: forwards to the target at 0x10.
struct NiOBBRoot_FindIntersections_Forwarder
{
    void* NiOBBRoot_FindIntersections(void* a, void* b, void* c, void* d);

    uint8_t                unk00[0x10];
    NiOBBRoot_FindIntersections_Target* target; // 0x10
};

void* NiOBBRoot_FindIntersections_Forwarder::NiOBBRoot_FindIntersections(void* a, void* b, void* c, void* d)
{
    return target->Handle(a, b, c, d);
}

// @f4 0x141bf3cf0
namespace ns_NiOBBRoot_scalar_deleting_dtor {
// src: FNV NiOBBRoot ownership reference; target vtable and child offset.
extern const unsigned char NiOBBRoot_vftable[];
extern MemoryManager MemoryManager_Instance_cbuffer;extern int MemoryManager_Instance_uiinitFence;void MemoryManager_UpdateInitState(MemoryManager*,int*);struct NiOBBNode{virtual void Delete(unsigned);};
struct NiOBBRoot{const void* vptr;void* field8;NiOBBNode* child;NiOBBRoot* NiOBBRoot_scalar_deleting_dtor(unsigned);};NiOBBRoot* NiOBBRoot::NiOBBRoot_scalar_deleting_dtor(unsigned flags){vptr=NiOBBRoot_vftable;if(child)child->Delete(1);if(flags&1){if(MemoryManager_Instance_uiinitFence!=2)MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer,&MemoryManager_Instance_uiinitFence);MemoryManager_Instance_cbuffer.Deallocate(this,false);}return this;}
}   // namespace ns_NiOBBRoot_scalar_deleting_dtor
