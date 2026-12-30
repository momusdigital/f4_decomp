// Functions of bsmain/BSCullingProcess in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint3.h"
#include "NiPointer.h"
#include "types/NiCamera.h"
#include "types/BSCompoundFrustum.h"
#include "types/NiRTTI.h"
#include "types/BSFadeNode.h"
#include "types/BSGeometry.h"

// @f4 0x141ccdac0  bsmain/BSCullingProcess.cpp:1207
namespace ns_BSCullingGroup_ProcessNodeCuller {
// src: PC_PDB_2019 0x141ccdac0
// void BSCullingGroup::ProcessNodeCuller(BSCuller& arNodeCuller, CullingJob::SubGroup* apSubGroup)

extern bool BSFadeNode_bFadeEnabled; // fade nodes with zero current fade skip the P1 list

class NiNode;
class BSFadeNode;
class BSCullingGroup;

namespace CullingJob
{
struct SubGroup;
}

struct NiAVObjectFlags
{
    uint64_t m_uFlags;

    bool GetBit(uint32_t uiBit) const { return static_cast<bool>((m_uFlags >> uiBit) & 1); }
    bool GetAppCulled() const { return GetBit(0); }
    bool GetAlwaysDraw() const { return GetBit(11); }
    bool GetFadeContainer() const { return GetBit(14); }
    bool GetIgnoreFade() const { return GetBit(15); }
};

class NiAVObject
{
public:
    template <class T> T Call(size_t offset)
    {
        typedef T (*Virtual)(NiAVObject*);
        return (*reinterpret_cast<Virtual**>(this))[offset / sizeof(Virtual)](this);
    }
    NiNode* IsNode() { return Call<NiNode*>(0x20); }
    BSFadeNode* IsFadeNode() { return Call<BSFadeNode*>(0x30); }
    void* IsGeometry() { return Call<void*>(0x40); }

    uint8_t objectData[0xbc];
    float fCurrentAlpha; // +0xbc
    uint8_t transformData[0x108 - 0xc0];
    union
    {
        uint64_t uiFlags; // +0x108
        NiAVObjectFlags kFlags;
    };
    uint8_t boundData[0x118 - 0x110];
    float fBoundRadius; // +0x118
    uint8_t fadeData[0x1a0 - 0x11c];
    float fCurrentFade; // +0x1a0

};

class NiNode : public NiAVObject
{
public:
    struct AddChildrenToP1
    {
        BSCullingGroup* pGroup;
        CullingJob::SubGroup** ppSubGroup;
    };

    void ForEachChild(AddChildrenToP1& arFunctor); // ForEachChild
};

class BSFadeNode : public NiNode
{
public:
    void OnVisible(const NiCamera& arCamera, bool abFadeIn); // OnVisible
    void OnVisibleFadeInOnly();                                         // OnVisibleFadeInOnly
};

struct GeometryFlags
{
    bool bVisible;
    bool bPartiallyVisible;
    uint8_t flagData[3];
};

class BSCuller
{
public:
    uint8_t planeData[0x2060];
    NiAVObject* pObject[512];
    GeometryFlags pFlags[512];
    BSCompoundFrustum* pCompoundFrustum;
    uint32_t uiSize;
};

class BSCullingGroup
{
public:
    void ProcessNodeCuller(BSCuller& arNodeCuller, CullingJob::SubGroup* apSubGroup);
    void AddP1FadeNode(BSFadeNode* apNode, CullingJob::SubGroup* apSubGroup); // AddP1FadeNode

    uint8_t cullerData[0x160];
    const NiCamera* pCamera;
    bool bUseExistingVis;
    bool bCallFadeNodeOnVisible;
};

void BSCullingGroup::ProcessNodeCuller(BSCuller& arNodeCuller, CullingJob::SubGroup* apSubGroup)
{
    const uint32_t count = arNodeCuller.uiSize;
    for (uint32_t i = 0; i < count; ++i)
    {
        NiAVObject* object = arNodeCuller.pObject[i];
        const bool visible = arNodeCuller.pFlags[i].bPartiallyVisible | arNodeCuller.pFlags[i].bVisible;
        if (bCallFadeNodeOnVisible)
        {
            if (visible)
            {
                object->uiFlags |= 0x40000000000ull;
            }
            else
            {
                object->uiFlags &= ~0x40000000000ull;
                continue;
            }
        }
        if (!visible || object->IsGeometry())
            continue;
        NiNode* node = object->IsNode();
        if (!node)
            continue;
        BSFadeNode* fadeNode = node->kFlags.GetFadeContainer() ? node->IsFadeNode() : 0;
        if (fadeNode)
        {
            if (bCallFadeNodeOnVisible)
                fadeNode->OnVisible(*pCamera, true);
            else
                fadeNode->OnVisibleFadeInOnly();
            const uint64_t fadeFlags = fadeNode->uiFlags;
            const bool hasFade =
                (static_cast<uint8_t>(fadeFlags >> 15) & 1) || !BSFadeNode_bFadeEnabled || fadeNode->fCurrentFade > 0.0f;
            if (((static_cast<uint8_t>(fadeFlags >> 11) & 1) || fadeNode->fCurrentAlpha != 0.0f) &&
                !(static_cast<uint8_t>(fadeFlags) & 1) && hasFade &&
                fadeNode->fBoundRadius > 0.0f)
                AddP1FadeNode(fadeNode, apSubGroup);
        }
        else
        {
            const uint64_t nodeFlags = node->uiFlags;
            if ((!(static_cast<uint8_t>(nodeFlags >> 11) & 1) && node->fCurrentAlpha == 0.0f) ||
                (static_cast<uint8_t>(nodeFlags) & 1))
                continue;
            CullingJob::SubGroup* subGroup = apSubGroup;
            NiNode::AddChildrenToP1 addChildren = { this, &subGroup };
            node->ForEachChild(addChildren);
        }
    }
}
}   // namespace ns_BSCullingGroup_ProcessNodeCuller

// @f4 0x141cce7a0  bsmain/BSCullingProcess.cpp:2048
namespace ns_BSCullingProcess_TestBaseVisibility_NiBound {

class NiPlane
{
public:
    enum
    {
        NO_SIDE = 0,
        POSITIVE_SIDE = 1,
        NEGATIVE_SIDE = 2
    };

    float Distance(const NiPoint3& kPoint) const { return m_kNormal.Dot(kPoint) - m_fConstant; }

    NiPoint3 m_kNormal;
    float m_fConstant;
};

class NiBound
{
public:
    int WhichSide(const NiPlane& kPlane) const
    {
        float fDistance = kPlane.Distance(m_kCenter);
        if (fDistance <= -m_fRadius)
        {
            return NiPlane::NEGATIVE_SIDE;
        }
        if (fDistance >= m_fRadius)
        {
            return NiPlane::POSITIVE_SIDE;
        }
        return NiPlane::NO_SIDE;
    }

    NiPoint3 m_kCenter;
    float m_fRadius;
};

class NiFrustumPlanes
{
public:
    enum
    {
        MAX_PLANES = 6
    };

    const NiPlane& GetPlane(unsigned int uiPlane) const { return m_akCullingPlanes[uiPlane]; }
    bool IsPlaneActive(unsigned int uiPlane) const { return (m_uiActivePlanes & (1 << uiPlane)) != 0; }

    NiPlane m_akCullingPlanes[MAX_PLANES];
    unsigned int m_uiActivePlanes;  // +0x60
};

class NiCullingProcess
{
public:
    virtual ~NiCullingProcess();

    char m_pad08[0x3c - 0x08];
    NiFrustumPlanes m_kPlanes;  // +0x3c
    char m_padA0[0xac - 0xa0];
    NiFrustumPlanes m_kCustomPlanes;  // +0xac
    char m_pad110[0x11f - 0x110];
    bool m_bUseCustomPlanes;  // +0x11f
};

class BSCullingProcess : public NiCullingProcess
{
public:
    virtual bool TestBaseVisibility(const NiBound& aBound) const;
};

// src: PC_PDB_2019 0x141cce7a0
bool BSCullingProcess::TestBaseVisibility(const NiBound& aBound) const
{
    const NiFrustumPlanes& kPlanes = m_bUseCustomPlanes ? m_kCustomPlanes : m_kPlanes;
    bool bVisible = true;
    for (unsigned int i = 0; i < NiFrustumPlanes::MAX_PLANES && bVisible; ++i)
    {
        if (kPlanes.IsPlaneActive(i))
        {
            bVisible = aBound.WhichSide(kPlanes.GetPlane(i)) != NiPlane::NEGATIVE_SIDE;
        }
    }
    return bVisible;
}
}   // namespace ns_BSCullingProcess_TestBaseVisibility_NiBound

// @f4 0x141cceab0  bsmain/BSCullingProcess.cpp:1159
struct Controller
{
    uint8_t unk00[0x160];
    void* unk160;
    uint8_t unk168;
    uint8_t unk169;
};

struct Node
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual Node* getChild();

    uint8_t unk08Data[0x100];
    uint64_t flags;

    inline bool TestFlag(unsigned int bit) const { return (unsigned char)(flags >> bit) & 1; }
};

struct Item
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual Node* getLinked();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void* getSource();

    uint8_t unk08Data[0xA8];
    uint8_t unkB0[0xC];
    float unkBC;
    uint8_t unkC0[0x48];
    uint64_t flags;
};

struct Context
{
    Controller* unk00;
    void** unk08;
};

struct Local
{
    Controller* unk00;
    void** unk08;
};

extern "C" void BSCullingGroup_AddP1(Controller* controller, Item* item, uint8_t* buffer, int zero, bool first, bool second, void* value);
extern "C" void BSFadeNode_OnVisible_NiCamera(Node* node, void* data, int zero);
extern "C" void BSFadeNode_OnVisibleFadeInOnly(Node* node);
extern "C" void BSCullingGroup_AddP1FadeNode(Controller* controller, Node* node, void* value);
extern "C" void NiNode_ForEachChild_lambda_e672c220(Node* node, Local* local);

// src: PC_PDB_2019 0x141cceab0
int32_t BSCullingProcess_lambda_e672c220_operator_call(Context* context, Item* item)
{
    uint64_t flags = item->flags;
    if (((uint8_t)(flags >> 11) & 1) == 0 && 0.0f == item->unkBC)
        goto done;
    if (flags & 1)
        goto done;

    void* source = item->getSource();
    if (source != 0)
    {
        BSCullingGroup_AddP1(context->unk00, item, item->unkB0, 0, false, false, *context->unk08);
        goto done;
    }

    Node* node = item->getLinked();
    if (node == 0)
        goto done;

    if (node->TestFlag(14))
    {
        Node* child = node->getChild();
        if (child != 0)
        {
            if (context->unk00->unk169 != 0)
                BSFadeNode_OnVisible_NiCamera(child, context->unk00->unk160, 0);
            else
                BSFadeNode_OnVisibleFadeInOnly(child);
            BSCullingGroup_AddP1FadeNode(context->unk00, child, *context->unk08);
            goto done;
        }
    }

    void* value = *context->unk08;
    Local local;
    local.unk00 = context->unk00;
    local.unk08 = &value;
    NiNode_ForEachChild_lambda_e672c220(node, &local);
done:
    return 1;
}

// @f4 0x141ccf370  gamebryo/corelibs/nimain/NiNode.inl:64
namespace ns_NiNode_ForEachChild_lambda_e672c220 {
class NiNode;

namespace CullingJob
{
struct SubGroup;
}

namespace BSContainer
{
enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};
}

// src: PC_PDB_2019 (NiBound: center, radius)
class NiBound
{
public:
    float fCenter[3];   // 0x00
    float fRadius;      // 0x0c
};

class NiAVObject
{
public:
    virtual ~NiAVObject();
    virtual void unresolved_vfunc_1();
    virtual const NiRTTI* GetRTTI() const;   // slot 2 (+0x10)
    virtual void unresolved_vfunc_3();
    virtual NiNode* IsNode();                // slot 4 (+0x20)
    virtual void unresolved_vfunc_5();
    virtual BSFadeNode* IsFadeNode();        // slot 6 (+0x30)
    virtual void unresolved_vfunc_7();
    virtual BSGeometry* IsGeometry();        // slot 8 (+0x40)

    char cPad008[0xa8];
    NiBound kWorldBound;           // 0xb0
    char cPad0c0[0x48];
    unsigned __int64 uiFlags;      // 0x108

    bool GetFlag14() const { return (uiFlags >> 14) & 1; }
};


// src: PC_PDB_2019 (NiTObjectArray<NiPointer<NiAVObject> > at NiNode +0x120)
template <class T>
class NiTObjectArray
{
public:
    virtual ~NiTObjectArray();

    unsigned short GetSize() const { return m_usSize; }
    const T& GetAt(unsigned int auiIndex) const { return m_pBase[auiIndex]; }

    T* m_pBase;                   // 0x08
    unsigned short m_usMaxSize;   // 0x10
    unsigned short m_usSize;      // 0x12
    unsigned short m_usESize;     // 0x14
    unsigned short m_usGrowBy;    // 0x16
};

class NiNode : public NiAVObject
{
public:
    // Calls the functor on every child until it says stop.
    template <class F>
    BSContainer::ForEachResult ForEachChild(const F& aFunctor) const;

    char cPad110[0x10];
    NiTObjectArray<NiPointer<NiAVObject> > m_kChildren;   // 0x120
};



// Tests one bit of an object's flags.  src: reasoned
static inline bool IsFlagSet(unsigned __int64 auiFlags, unsigned int auiBit) { return (auiFlags >> auiBit) & 1; }

struct lambda_e672c220885e0534a75da60652580110;

class BSCullingGroup
{
    friend struct lambda_e672c220885e0534a75da60652580110;

    void AddP1(BSGeometry* apGeometry, const NiBound& arBound, bool abFlag1, bool abFlag2, bool abFlag3, CullingJob::SubGroup* apSubGroup);
    void AddP1FadeNode(BSFadeNode* apFadeNode, CullingJob::SubGroup* apSubGroup);

public:
    char cPad000[0x160];
    NiCamera* pCamera;      // 0x160
    bool bUnk168;           // 0x168
    bool bFullFade;         // 0x169 (reasoned name: chooses OnVisible over OnVisibleFadeInOnly)
};

// The closure of the culling lambda that walks a node's children (captures the culling group and the sub-group by reference).
struct lambda_e672c220885e0534a75da60652580110
{
    template <class T>
    BSContainer::ForEachResult operator()(T* apChild) const;

    BSCullingGroup* pThis;
    CullingJob::SubGroup*& rpSubGroup;
};

template <class F>
BSContainer::ForEachResult NiNode::ForEachChild(const F& aFunctor) const
{
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    unsigned int i = 0;
    while (eResult == BSContainer::kContinue && i < m_kChildren.GetSize())
    {
        NiAVObject* pChild = m_kChildren.GetAt(i);
        if (pChild)
            eResult = aFunctor(pChild);
        ++i;
    }
    return eResult;
}

// src: PC_PDB_2019 0x141ccf370
template BSContainer::ForEachResult NiNode::ForEachChild<lambda_e672c220885e0534a75da60652580110>(
    const lambda_e672c220885e0534a75da60652580110& aFunctor) const;

template <class T>
inline BSContainer::ForEachResult lambda_e672c220885e0534a75da60652580110::operator()(T* apChild) const
{
    const unsigned __int64 uiFlags = apChild->uiFlags;
    if (!IsFlagSet(uiFlags, 11) && apChild->kWorldBound.fRadius == 0.0f)
        return BSContainer::kContinue;
    if (uiFlags & 1)
        return BSContainer::kContinue;

    if (apChild->IsGeometry())
    {
        pThis->AddP1(reinterpret_cast<BSGeometry*>(apChild), apChild->kWorldBound, false, false, false, rpSubGroup);
        return BSContainer::kContinue;
    }

    NiNode* pNode = apChild->IsNode();
    if (!pNode)
        return BSContainer::kContinue;

    if (pNode->GetFlag14())
    {
        BSFadeNode* pFadeNode = pNode->IsFadeNode();
        if (pFadeNode)
        {
            if (pThis->bFullFade)
                pFadeNode->OnVisible(*pThis->pCamera, false);
            else
                pFadeNode->OnVisibleFadeInOnly();
            pThis->AddP1FadeNode(pFadeNode, rpSubGroup);
            return BSContainer::kContinue;
        }
    }

    CullingJob::SubGroup* pSubGroup = rpSubGroup;
    lambda_e672c220885e0534a75da60652580110 kChildren = { pThis, pSubGroup };
    pNode->ForEachChild(kChildren);
    return BSContainer::kContinue;
}
}   // namespace ns_NiNode_ForEachChild_lambda_e672c220
