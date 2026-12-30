// Functions of bsmain/BSSceneGraph in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiBound.h"
#include <new>
#include <xmmintrin.h>
#include "MemoryManager.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "Setting.h"
#include "shared/NiFrustum.h"
#include "NiPointer.h"
#include "NiObjectNET.h"
#include "types/NiCollisionObject.h"

// @f4 0x141cde2d0  bsmain/BSSceneGraph.cpp:47
namespace ns_BSSceneGraph_ctor {
// The game's pooled string; the shared header lacks its constructor and destructor.
class BSFixedString
{
public:
    BSFixedString(const char* apString);
    ~BSFixedString();

    void* pData;   // 0x0
};

extern float BSSceneGraph_fNoLODFarDistanceMin_uValue_str;   // BSSceneGraph::fNoLODFarDistanceMin value
extern float BSSceneGraph_fNoLODFarDistanceMax_uValue_str;   // BSSceneGraph::fNoLODFarDistanceMax value
extern float BSSceneGraph_fNoLODFarDistancePct_uValue_str;   // BSSceneGraph::fNoLODFarDistancePct value
extern float BSSceneGraph_fNearDistance_uValue_str;   // BSSceneGraph::fNearDistance value

int BSsprintf(char* apBuffer, size_t auiSize, const char* apFormat, ...);

class __declspec(align(16)) NiPoint4
{
public:
    NiPoint4() { m128 = _mm_setzero_ps(); }
    NiPoint4& operator=(const NiPoint4& arPoint)
    {
        Set(arPoint.x, arPoint.y, arPoint.z, arPoint.w);
        return *this;
    }
    void Set(float fX, float fY, float fZ, float fW)
    {
        x = fX;
        y = fY;
        z = fZ;
        w = fW;
    }
    union
    {
        struct
        {
            float x, y, z, w;
        };
        __m128 m128;
    };
};

class NiMatrix3
{
public:
    NiMatrix3& operator=(const NiMatrix3& arMat)
    {
        for (int i = 0; i < 3; ++i)
            m_pEntry[i] = arMat.m_pEntry[i];
        return *this;
    }
    NiPoint4 m_pEntry[3];
};

class NiTransform
{
public:
    NiMatrix3 m_Rotate;      // 0x00
    NiPoint3 m_Translate;    // 0x30
    float m_fScale;          // 0x3C
};


template <class T>
class NiRect
{
public:
    NiRect(T left = T(0), T right = T(0), T top = T(0), T bottom = T(0))
    {
        m_left = left;
        m_right = right;
        m_top = top;
        m_bottom = bottom;
    }
    T m_left, m_right, m_top, m_bottom;
};


class NiNode;
class NiAVObject;
class NiVisibleArray;

// Bit flags owned by an engine object.
template <class T, class TOwner>
class NiTFlags
{
public:
    void SetBit(bool bVal, T uMask)
    {
        if (bVal)
            m_uFlags |= uMask;
        else
            m_uFlags &= ~uMask;
    }
    T m_uFlags;
};


class NiAVObject : public NiObjectNET
{
public:
    NiNode* m_pkParent;              // 0x28
    NiTransform m_kLocal;            // 0x30
    NiTransform m_kWorld;            // 0x70
    NiBound m_kWorldBound;           // 0xB0
    NiTransform m_kPreviousWorld;    // 0xC0
    NiCollisionObject* m_spCollisionObject;       // 0x100
    NiTFlags<uint64_t, NiAVObject> m_uFlags;   // 0x108
    uint64_t m_uiUserData;           // 0x110
    float m_fFadeAmount;             // 0x118
};

class NiNode : public NiAVObject
{
public:
    NiNode(unsigned int auiChildArraySize);
    virtual void AttachChild(NiAVObject* apChild, bool abFirstAvail);

    void* m_kChildrenVtbl;        // 0x120
    void* m_kChildrenBase;        // 0x128
    uint16_t m_usMaxSize;         // 0x130
    uint16_t m_usSize;            // 0x132
    uint16_t m_usESize;           // 0x134
    uint16_t m_usGrowBy;          // 0x136
    uint32_t m_uiDirtyState;      // 0x138
    float m_fMeshLODFadeAmount;   // 0x13C
};

class NiCamera : public NiAVObject
{
public:
    NiCamera();

    float m_aafWorldToCam[4][4];   // 0x120
    NiFrustum m_kViewFrustum;      // 0x160
    float m_fMinNearPlaneDist;     // 0x17C
    float m_fMaxFarNearRatio;      // 0x180
    NiRect<float> m_kPort;         // 0x184
    float m_fLODAdjust;            // 0x194
};

class BSCullingProcess
{
public:
    BSCullingProcess(NiVisibleArray* apVisArray);
    unsigned char m_data[0x1A0];
};

void NiObjectNET_SetName_2(NiObjectNET* apObject, const BSFixedString& arName);   // NiObjectNET::SetName

class BSSceneGraph : public NiNode
{
public:
    BSSceneGraph(const char* apSceneGraphName, bool abMenuSceneGraph, NiCamera* apCamera);
    void SetCameraScene();

    NiPointer<NiCamera> spCamera;   // 0x140
    NiVisibleArray* pVisArray;      // 0x148
    BSCullingProcess* pCuller;      // 0x150
    bool bMenuSceneGraph;           // 0x158
    float fCurrentFOV;              // 0x15C
};

// src: PC_PDB_2019 0x141cde2d0
BSSceneGraph::BSSceneGraph(const char* apSceneGraphName, bool abMenuSceneGraph, NiCamera* apCamera)
    : NiNode(0), bMenuSceneGraph(abMenuSceneGraph)
{
    pCuller = new (MemoryManager::Instance().Allocate(sizeof(BSCullingProcess), 0, false)) BSCullingProcess(0);
    pVisArray = 0;

    char message[512];
    BSsprintf(message, 512, "%sRoot Node", apSceneGraphName);
    NiObjectNET_SetName_2(this, BSFixedString(message));

    NiNode* pCameraNode = new (MemoryManager::Instance().Allocate(sizeof(NiNode), 16, true)) NiNode(0);
    BSsprintf(message, 512, "%sRoot CameraNode", apSceneGraphName);
    NiObjectNET_SetName_2(pCameraNode, BSFixedString(message));
    NiNode::AttachChild(pCameraNode, true);

    if (apCamera)
    {
        spCamera = apCamera;
    }
    else
    {
        spCamera = new (MemoryManager::Instance().Allocate(sizeof(NiCamera), 16, true)) NiCamera;
        BSsprintf(message, 512, "%sRoot Camera", apSceneGraphName);
        NiObjectNET_SetName_2(spCamera, BSFixedString(message));

        spCamera->m_kPort = NiRect<float>(0.0f, 1.0f, 1.0f, 0.0f);

        NiMatrix3 kRotate;
        kRotate.m_pEntry[0].x = 0.0f;
        kRotate.m_pEntry[0].y = 1.0f;
        kRotate.m_pEntry[0].z = 0.0f;
        kRotate.m_pEntry[1].x = 0.0f;
        kRotate.m_pEntry[1].y = 0.0f;
        kRotate.m_pEntry[1].z = 1.0f;
        kRotate.m_pEntry[2].x = 1.0f;
        kRotate.m_pEntry[2].y = 0.0f;
        kRotate.m_pEntry[2].z = 0.0f;
        spCamera->m_kLocal.m_Rotate = kRotate;

        spCamera->m_fMinNearPlaneDist = 1.0f;
        float fFar;
        if (bMenuSceneGraph)
            fFar = 20480.0f;
        else
            fFar = (BSSceneGraph_fNoLODFarDistanceMax_uValue_str - BSSceneGraph_fNoLODFarDistanceMin_uValue_str) * BSSceneGraph_fNoLODFarDistancePct_uValue_str + BSSceneGraph_fNoLODFarDistanceMin_uValue_str;
        spCamera->m_fMaxFarNearRatio = fFar / BSSceneGraph_fNearDistance_uValue_str;
    }

    SetCameraScene();
    m_uFlags.SetBit(true, 0x800);
    m_kWorldBound.m_fRadius = 1.0f;
    m_uFlags.SetBit(true, 0x2000);
}
}   // namespace ns_BSSceneGraph_ctor

// @f4 0x142af5280  bsmain/BSSceneGraph.cpp:160
namespace ns_init_bAutoViewDistance {
// src: PC_PDB_2019 0x142af5280: bAutoViewDistance. One definition, two functions: its dynamic initializer 0x142af5280 and its atexit
// destructor 0x142bfe9a0.
SettingT<INISettingCollection> bAutoViewDistance("bAutoViewDistance:Display", false);
}   // namespace ns_init_bAutoViewDistance

// @f4 0x142af52e0  bsmain/BSSceneGraph.cpp:162
namespace ns_init_iAutoViewHiFrameRate {
// src: PC_PDB_2019 0x142af52e0: iAutoViewHiFrameRate. One definition, two functions: its dynamic initializer 0x142af52e0 and its atexit
// destructor 0x142bfe9e0.
SettingT<INISettingCollection> iAutoViewHiFrameRate("iAutoViewHiFrameRate:Display", 40);
}   // namespace ns_init_iAutoViewHiFrameRate

// @f4 0x142af5340  bsmain/BSSceneGraph.cpp:161
namespace ns_init_iAutoViewLowFrameRate {
// src: PC_PDB_2019 0x142af5340: iAutoViewLowFrameRate. One definition, two functions: its dynamic initializer 0x142af5340 and its atexit
// destructor 0x142bfea20.
SettingT<INISettingCollection> iAutoViewLowFrameRate("iAutoViewLowFrameRate:Display", 20);
}   // namespace ns_init_iAutoViewLowFrameRate

// @f4 0x142af53a0  bsmain/BSSceneGraph.cpp:163
namespace ns_init_iAutoViewMinDistance {
// src: PC_PDB_2019 0x142af53a0: iAutoViewMinDistance. One definition, two functions: its dynamic initializer 0x142af53a0 and its atexit
// destructor 0x142bfea60.
SettingT<INISettingCollection> iAutoViewMinDistance("iAutoViewMinDistance:Display", 2000);
}   // namespace ns_init_iAutoViewMinDistance

// @f4 0x142bfe9a0
namespace ns_atexit_bAutoViewDistance {
// src: PC_PDB_2019 0x142af5280: bAutoViewDistance. One definition, two functions: its dynamic initializer 0x142af5280 and its atexit
// destructor 0x142bfe9a0.
SettingT<INISettingCollection> bAutoViewDistance("bAutoViewDistance:Display", false);
}   // namespace ns_atexit_bAutoViewDistance

// @f4 0x142bfe9e0
namespace ns_atexit_iAutoViewHiFrameRate {
// src: PC_PDB_2019 0x142af52e0: iAutoViewHiFrameRate. One definition, two functions: its dynamic initializer 0x142af52e0 and its atexit
// destructor 0x142bfe9e0.
SettingT<INISettingCollection> iAutoViewHiFrameRate("iAutoViewHiFrameRate:Display", 40);
}   // namespace ns_atexit_iAutoViewHiFrameRate

// @f4 0x142bfea20
namespace ns_atexit_iAutoViewLowFrameRate {
// src: PC_PDB_2019 0x142af5340: iAutoViewLowFrameRate. One definition, two functions: its dynamic initializer 0x142af5340 and its atexit
// destructor 0x142bfea20.
SettingT<INISettingCollection> iAutoViewLowFrameRate("iAutoViewLowFrameRate:Display", 20);
}   // namespace ns_atexit_iAutoViewLowFrameRate

// @f4 0x142bfea60
// src: PC_PDB_2019 0x142af53a0: iAutoViewMinDistance. One definition, two functions: its dynamic initializer 0x142af53a0 and its atexit
// destructor 0x142bfea60.
SettingT<INISettingCollection> iAutoViewMinDistance("iAutoViewMinDistance:Display", 2000);
