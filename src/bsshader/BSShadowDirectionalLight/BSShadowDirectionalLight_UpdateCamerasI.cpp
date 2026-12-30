// BSShadowDirectionalLight::UpdateCamerasI: places the cameras of the sun's shadow cascades for one view camera.
#define NDEBUG
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define NIPOINT4_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiBound.h"
#include "MemoryManager.h"
#include "NiPoint3.h"
#include "NiPointer.h"
#include "NiRefObject.h"
#include "NiPoint4.h"
#include "BSFixedString.h"
#include "BSSpinLock.h"
#include "BSTArray_inst.h"
#include <DirectXMath.h>
#include <float.h>
#include <intrin.h>
#include <immintrin.h>
#include <math.h>
#include "NiObject.h"
#include "shared/PointerList.h"

using namespace DirectX;

class ShadowSceneNode;

extern const XMVECTORI32 DirectX_g_XMInfinity;   // infinity in every component
extern const XMVECTORF32 DirectX_g_XMZero;   // zero
extern const XMVECTORF32 xmm_3f800000000000000000000000000000;   // (0, 0, 0, 1)

// Normalize, UnitCross and SetFrustumCorners are our names for the inline vector operations.
// A direction of zero or infinite length returns zero.
// Q14: NotInfiniteMask is our name. Compare both zero and infinity on the left for the sun direction.
inline XMVECTOR NotInfiniteMask(FXMVECTOR kLength)
{
    return _mm_cmp_ps(DirectX_g_XMInfinity, kLength, _CMP_NEQ_UQ);
}

inline XMVECTOR Normalize(FXMVECTOR akV)
{
    const XMVECTOR kLength = XMVectorSqrt(XMVector3Dot(akV, akV));
    XMVECTOR kResult = XMVectorDivide(akV, kLength);
    const XMVECTOR kNotZero = _mm_cmp_ps(XMVectorZero(), kLength, _CMP_NEQ_UQ);
    const XMVECTOR kNotInfinite = NotInfiniteMask(kLength);
    kResult = XMVectorAndInt(kResult, kNotZero);
    return XMVectorAndInt(kResult, kNotInfinite);
}

// Q14: Inline UnitCross and compare the second length on the left to reuse the infinity register.
__forceinline XMVECTOR UnitCross(FXMVECTOR akA, FXMVECTOR akB, FXMVECTOR kZero)
{
    const XMVECTOR akV = XMVector3Cross(akA, akB);
    const XMVECTOR kLength = XMVectorSqrt(XMVector3Dot(akV, akV));
    XMVECTOR kResult = XMVectorDivide(akV, kLength);
    kResult = XMVectorAndInt(kResult, XMVectorNotEqual(kLength, kZero));
    return XMVectorAndInt(kResult, _mm_cmp_ps(kLength, DirectX_g_XMInfinity, _CMP_NEQ_UQ));
}

// Q14: AlignedPoint is our aligned form of NiPoint3A for the 16-byte vector loads and stores.
class __declspec(align(16)) NiPoint3A : public NiPoint3
{
public:
    NiPoint3A() {}
    NiPoint3A(float afX, float afY, float afZ) : NiPoint3(afX, afY, afZ) {}
    // Q14: Offset is our name. Each plane takes an aligned position with three scalar components.
    static NiPoint3A Offset(const NiPoint3& akPosition, const NiPoint3& akDelta)
    {
        return NiPoint3A(akPosition.x + akDelta.x, akPosition.y + akDelta.y, akPosition.z + akDelta.z);
    }
    NiPoint3A(const NiPoint3& akPoint) : NiPoint3(akPoint) {}
    NiPoint3A(FXMVECTOR akV) { XMStoreFloat4A(reinterpret_cast<XMFLOAT4A*>(this), akV); }
    const NiPoint3A& operator=(const NiPoint3A& akPoint) { XMStoreFloat4A(reinterpret_cast<XMFLOAT4A*>(this), akPoint); return *this; }
    const NiPoint3A& operator=(FXMVECTOR akV) { XMStoreFloat4A(reinterpret_cast<XMFLOAT4A*>(this), akV); return *this; }
    operator XMVECTOR() const { return XMLoadFloat4A(reinterpret_cast<const XMFLOAT4A*>(this)); }

    NiPoint3A operator+(const NiPoint3A& akPoint) const { return NiPoint3A(XMVECTOR(*this) + XMVECTOR(akPoint)); }
    NiPoint3A operator-(const NiPoint3A& akPoint) const { return NiPoint3A(XMVECTOR(*this) - XMVECTOR(akPoint)); }
    NiPoint3A operator*(float afScale) const { return NiPoint3A(XMVECTOR(*this) * afScale); }
    const NiPoint3A& operator*=(FXMVECTOR akScale) { return *this = XMVectorMultiply(*this, akScale); }
    NiPoint3A operator-() const { return NiPoint3A(-XMVECTOR(*this)); }
};

// Q14: MakeLightBasis is our name. Use the same global infinity vector for both axes.
inline void MakeLightBasis(const NiPoint3A& kX, NiPoint3A& kZ, NiPoint3A& kY, FXMVECTOR kZero)
{
    const XMVECTOR kAxis = XMVector3Cross(g_XMIdentityR1, kX);
    const XMVECTOR kLength = XMVectorSqrt(XMVector3Dot(kAxis, kAxis));
    XMVECTOR kResult = XMVectorDivide(kAxis, kLength);
    kResult = XMVectorAndInt(kResult, XMVectorNotEqual(kLength, kZero));
    kZ = -NiPoint3A(XMVectorAndInt(kResult, XMVectorNotEqual(kLength, DirectX_g_XMInfinity)));
    kY = -NiPoint3A(UnitCross(kX, kZ, kZero));
}

class NiMatrix3
{
public:
    // Q14: Inline aligned row loads. Use aligned stores for both rows and points.
    __forceinline XMVECTOR GetRow(unsigned int auiRow) const { return XMLoadFloat4A(reinterpret_cast<const XMFLOAT4A*>(&m_pEntry[auiRow])); }
    void SetRow(unsigned int auiRow, FXMVECTOR akV) { XMStoreFloat4A(reinterpret_cast<XMFLOAT4A*>(&m_pEntry[auiRow]), akV); }
    void SetRows(FXMVECTOR akX, FXMVECTOR akY, FXMVECTOR akZ)
    {
        SetRow(0, _mm_and_ps(akX, g_XMMask3));
        SetRow(1, _mm_and_ps(akY, g_XMMask3));
        SetRow(2, _mm_and_ps(akZ, g_XMMask3));
    }
    NiMatrix3& GetTranspose(NiMatrix3& arTranspose) const
    {
        // Q14: Use aligned loads and stores directly in the transpose.
        XMVECTOR kX = _mm_load_ps(m_pEntry[0].m_pt);
        XMVECTOR kY = _mm_load_ps(m_pEntry[1].m_pt);
        XMVECTOR kZ = _mm_load_ps(m_pEntry[2].m_pt);
        XMVECTOR kW = g_XMIdentityR3;
        _MM_TRANSPOSE4_PS(kX, kY, kZ, kW);
        _mm_store_ps(arTranspose.m_pEntry[0].m_pt, kX);
        _mm_store_ps(arTranspose.m_pEntry[1].m_pt, kY);
        _mm_store_ps(arTranspose.m_pEntry[2].m_pt, kZ);
        return arTranspose;
    }
    NiMatrix3 GetTranspose() const
    {
        NiMatrix3 kTranspose;
        return GetTranspose(kTranspose);
    }
    NiPoint3A operator*(const NiPoint3A& akV) const
    {
        const XMVECTOR kV = akV;
        // Q14: Splat each component with a shuffle so inlining stops at the last viewport subscript.
        const XMVECTOR kX = _mm_mul_ps(_mm_shuffle_ps(kV, kV, _MM_SHUFFLE(0, 0, 0, 0)), GetRow(0));
        const XMVECTOR kY = _mm_mul_ps(_mm_shuffle_ps(kV, kV, _MM_SHUFFLE(1, 1, 1, 1)), GetRow(1));
        const XMVECTOR kZ = _mm_mul_ps(_mm_shuffle_ps(kV, kV, _MM_SHUFFLE(2, 2, 2, 2)), GetRow(2));
        return NiPoint3A(_mm_add_ps(_mm_add_ps(kX, kY), kZ));
    }

    NiPoint4 m_pEntry[3];
};

class NiTransform
{
public:
    NiTransform() : m_fScale(1.0f) {}
    NiTransform& operator=(const NiTransform& akTransform)
    {
        // Q14: Copy the rotation through the row accessors.
        m_Rotate.SetRow(0, akTransform.m_Rotate.GetRow(0));
        m_Rotate.SetRow(1, akTransform.m_Rotate.GetRow(1));
        m_Rotate.SetRow(2, akTransform.m_Rotate.GetRow(2));
        _mm_store_ps(&m_Translate.x, _mm_load_ps(&akTransform.m_Translate.x));
        return *this;
    }

    NiMatrix3 m_Rotate;      // 0x0
    NiPoint3 m_Translate;    // 0x30
    float m_fScale;          // 0x3c
};

template <class T> class NiRect
{
public:
    NiRect() {}
    NiRect(T aLeft, T aRight, T aTop, T aBottom) : m_left(aLeft), m_right(aRight), m_top(aTop), m_bottom(aBottom) {}

    T m_left;     // 0x0
    T m_right;    // 0x4
    T m_top;      // 0x8
    T m_bottom;   // 0xc
};

class NiFrustum
{
public:
    NiFrustum(float afLeft, float afRight, float afTop, float afBottom, float afNear, float afFar, bool abOrtho);

    float m_fLeft;     // 0x0
    float m_fRight;    // 0x4
    float m_fTop;      // 0x8
    float m_fBottom;   // 0xc
    float m_fNear;     // 0x10
    float m_fFar;      // 0x14
    bool m_bOrtho;     // 0x18
};

class NiPlane
{
public:
    NiPlane();
    NiPlane(const NiPoint3& akNormal, const NiPoint3& akPoint);
    NiPlane(const NiPoint3& akPoint0, const NiPoint3& akPoint1, const NiPoint3& akPoint2);

    NiPoint3 m_kNormal;   // 0x0
    float m_fConstant;    // 0xc
};

class NiFrustumPlanes
{
public:
    enum { NEAR_PLANE, FAR_PLANE, LEFT_PLANE, RIGHT_PLANE, TOP_PLANE, BOTTOM_PLANE, MAX_PLANES };

    NiFrustumPlanes() : m_uiActivePlanes(0x3f), m_uiBasePlaneStates(0x3f) {}
    void Set(const NiFrustum& akFrustum, const NiTransform& akTransform);
    void DisablePlane(unsigned int auiPlane);
    const NiPlane& GetPlane(unsigned int auiPlane) const;
    void SetPlane(unsigned int auiPlane, const NiPlane& akPlane);

    NiPlane m_akCullingPlanes[MAX_PLANES];   // 0x0
    unsigned int m_uiActivePlanes;           // 0x60
    unsigned int m_uiBasePlaneStates;        // 0x64
    unsigned int m_Pad[2];                   // PDB field at 0x68
};

class NiCamera;
// Q14: Both camera update records start on 16-byte boundaries in the original frame.
class __declspec(align(16)) NiUpdateData
{
public:
    NiUpdateData() : fTime(0.0f), pCamera(0), Flags(0), RenderObjects(0), FadeNodeDepth(0) {}
    float fTime;
    NiCamera* pCamera;
    unsigned int Flags, RenderObjects;
    unsigned int FadeNodeDepth;
};


class BSDynamicTriShape;
class BSFadeNode;
class BSGeometry;
class BSLines;
class BSMultiBoundNode;
class BSSegmentedTriShape;
class BSSubIndexTriShape;
class BSTriShape;
class NiAlphaProperty;
class NiCloningProcess;
class NiControllerManager;
class NiGeometry;
class NiLight;
class NiNode;
class NiObjectGroup;
class NiParticleSystem;
class NiParticles;
class NiRTTI;
class NiStream;
class NiSwitchNode;
class NiTriBasedGeom;
class NiTriShape;
class NiTriStrips;
class PerformOpFunc;
class bhkBlendCollisionObject;
class bhkLimitedHingeConstraint;
class bhkNPCollisionObject;
class bhkNiCollisionObject;
class bhkRigidBody;

class NiAVObject : public NiRefObject
{
public:
    virtual NiRTTI const * GetRTTI() const;
    virtual NiNode const * IsNode() const;
    virtual NiNode * IsNode();
    virtual NiSwitchNode * IsSwitchNode();
    virtual BSFadeNode * IsFadeNode();
    virtual BSMultiBoundNode * IsMultiBoundNode();
    virtual BSGeometry * IsGeometry();
    virtual NiTriStrips * IsTriStrips();
    virtual BSTriShape * IsTriShape();
    virtual BSDynamicTriShape * IsDynamicTriShape();
    virtual BSSegmentedTriShape * IsSegmentedTriShape();
    virtual BSSubIndexTriShape * IsSubIndexTriShape();
    virtual NiGeometry * IsNiGeometry();
    virtual NiTriBasedGeom * IsNiTriBasedGeom();
    virtual NiTriShape * IsNiTriShape();
    virtual NiParticles * IsParticlesGeom();
    virtual NiParticleSystem * IsParticleSystem();
    virtual BSLines * IsLinesGeom();
    virtual NiLight * IsLight();
    virtual bhkNiCollisionObject * IsBhkNiCollisionObject();
    virtual bhkBlendCollisionObject * IsBhkBlendCollisionObject();
    virtual bhkRigidBody * IsBhkRigidBody() const;
    virtual bhkLimitedHingeConstraint * IsBhkLimitedHingeConstraint();
    virtual bhkNPCollisionObject * IsbhkNPCollisionObject();
    virtual NiObject * CreateClone(NiCloningProcess &);
    virtual void LoadBinary(NiStream & kStream);
    virtual void LinkObject(NiStream & kStream);
    virtual bool RegisterStreamables(NiStream & kStream);
    virtual void SaveBinary(NiStream & kStream);
    virtual bool IsEqual(NiObject * pkObject);
    virtual void ProcessClone(NiCloningProcess & kCloning);
    virtual void PostLinkObject(NiStream& stream);
    virtual unsigned int GetBlockAllocationSize() const;
    virtual NiRTTI const * GetStreamableRTTI() const;
    virtual void SetGroup(NiObjectGroup *);
    virtual NiObjectGroup * GetGroup() const;
    virtual NiControllerManager * IsNiControllerManager();
    virtual void unkSlot39();
    virtual void UpdateControllers(NiUpdateData & arData);
    virtual void PerformOp(PerformOpFunc & arOperation);
    virtual void AttachProperty(NiAlphaProperty *);
    virtual void SetDefaultMaterialNeedsUpdateFlag(bool);
    virtual void unkSlot44();
    virtual void SetAppCulled(bool bAppCulled);
    virtual NiAVObject * GetObjectByName(BSFixedString const & kName);
    virtual void SetSelectiveUpdateFlags(bool & bSelectiveUpdate, bool bSelectiveUpdateTransforms, bool & bRigid);
    virtual void UpdateDownwardPass(NiUpdateData & arData, unsigned int uFlags);
    virtual void UpdateSelectedDownwardPass(NiUpdateData & arData, unsigned int uFlags);
    virtual void UpdateRigidDownwardPass(NiUpdateData & arData, unsigned int uFlags);
    virtual void UpdateWorldBound();
    virtual void UpdateWorldData(NiUpdateData * apData);

    void Update(NiUpdateData& akData);
    const NiTransform& GetWorldTransform() const { return m_kWorld; }
    // Q14: Use accessors for the frustum, initial view position and light rotation.
    const NiPoint3& GetWorldTranslate() const { return m_kWorld.m_Translate; }
    const NiMatrix3& GetWorldRotate() const { return m_kWorld.m_Rotate; }
    bool GetAppCulled() const { return (m_uFlags & 1) != 0; }
    void SetTranslate(const NiPoint3& akPoint) { m_kLocal.m_Translate = akPoint; }
    void SetRotate(const NiMatrix3& akRotate) { m_kLocal.m_Rotate = akRotate; }

    BSFixedString m_kName;
    NiPointer<class NiTimeController> m_spControllers;
    class NiExtraDataContainer* pExtra;
    NiNode* m_pkParent;
    NiTransform m_kLocal;
    NiTransform m_kWorld;
    NiBound m_kWorldBound;
    NiTransform m_kPreviousWorld;
    NiPointer<class NiCollisionObject> m_spCollisionObject;
    uint64_t m_uFlags, uiUserData;
    float fFadeAmount;
    unsigned char eMultType, cMeshLODFadingLevel, ucCurrentMeshLODLevel, ucPreviousMeshLODLevel;
};

class NiCamera : public NiAVObject
{
public:
    NiCamera();
    static void* operator new(size_t aSize) { return MemoryManager::Instance().Allocate(aSize, 16, true); }
    static void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, true); }

    void SetViewFrustum(const NiFrustum& akFrustum);
    const NiFrustum& GetViewFrustum() const { return m_kViewFrustum; }
    bool WorldPtToScreenPt3(const NiPoint3& akPoint, float& afX, float& afY, float& afZ, float afZeroTolerance = 1e-5f) const;

    float m_aafWorldToCam[4][4];   // 0x120
    NiFrustum m_kViewFrustum;      // 0x160
    float m_fMinNearPlaneDist;     // 0x17c
    float m_fMaxFarNearRatio;      // 0x180
    NiRect<float> m_kPort;         // 0x184
    float m_fLODAdjust;            // 0x194
};

static_assert(offsetof(NiCamera, m_kViewFrustum) == 0x160, "camera frustum");
static_assert(offsetof(NiCamera, m_kPort) == 0x184, "camera port");
static_assert(sizeof(NiCamera) == 0x1a0, "camera size");

class NiLight : public NiAVObject
{
};

class NiCullingProcess
{
public:
    virtual ~NiCullingProcess();
    void SetCustomCullPlanes(const NiFrustumPlanes& akPlanes);
    void SetUseCustomCullPlanes(bool abUse);

    const bool m_bUseVirtualAppend;
    class NiVisibleArray* m_pkVisibleSet;
    const NiCamera* m_pkCamera;
    NiFrustum m_kFrustum;
    NiFrustumPlanes m_kPlanes, kCustomCullPlanes;
    bool m_bCameraRelatedUpdates, bUpdateAccumulateFlag, bIgnorePreprocess, bCustomCullPlanes;
};

static_assert(offsetof(NiCullingProcess, kCustomCullPlanes) == 0xac, "custom planes");

class BSGeometryListCullingProcess : public NiCullingProcess
{
};

struct NiPoint2i
{
    int x;
    int y;
};

namespace BSGraphics
{
struct RenderTargetProperties
{
    unsigned uiWidth, uiHeight, eFormat, uiMultiSample;
    bool bCopyable, bSupportUnorderedAccess, bAllowMipGeneration, bForceLinear;
    int iMipLevel;
    unsigned uiTextureTarget;
    bool bEnableFastClear;
};

struct DepthStencilTargetProperties
{
    unsigned uiWidth, uiHeight, uiArraySize, uiMultiSample;
    int iAlias;
    bool bSampleable, bHTILE, Stencil, Use16BitsDepth;
};

class RenderTargetManager
{
public:
    unsigned int QShadowMapArrayDepthStencil();
    unsigned int QDepthStencilHeight(int target) const { return pDepthStencilTargetDataA[target].uiHeight; }

    RenderTargetProperties pRenderTargetDataA[100];
    DepthStencilTargetProperties pDepthStencilTargetDataA[12];
};
}

enum BATCHRENDERER_CREATION_MODE { BCM_DEFAULT = 99 };
namespace BSShaderManager { enum etRenderMode { ShadowMapMode = 16 }; }

struct FadeNodeList : PointerList { void* pFence; };
struct SunOcclusionTest
{
    void* pOcclusionQuery;
    float fPercentOccluded;
    unsigned uiPixelCount, uiFrameCount;
    bool bWaiting;
};
struct PassIndexTable
{
    void* unk00;
    unsigned* pTableA;
    unsigned uiSize, uiMask, uiAvail, uiLastFree;
};
class BSBatchRenderer
{
public:
    virtual ~BSBatchRenderer();
    struct PassGroup;
    struct GeometryGroup;
    struct CommandBufferPassesDataEntry;
    struct CommandBufferPassesData;
    BSTArray<PassGroup, BSTArrayHeapAllocator> RenderPassA[13];
    PassIndexTable RenderPassMap[13];
    unsigned kActivePassIndexListA[13][2];
    unsigned uiCurrentFirstPass, uiCurrentLastPass;
    bool bAutoClearPasses;
    GeometryGroup* pGeometryGroupsA[23];
    GeometryGroup* pAlphaGroup;
    unsigned uiGroupingAlphasGroupCount;
    GeometryGroup* pGroupingAlphasGroup;
    BSTArray<CommandBufferPassesDataEntry, BSTArrayHeapAllocator> CommandBufferPassesA;
    PassIndexTable CommandBufferPasses;
    CommandBufferPassesData* pBufferPassesCurr;
    CommandBufferPassesData* pBufferPassesHead;
    CommandBufferPassesData** ppBufferPassesTail;
    unsigned BufferPassesCurrAllocFrame;
};

class NiAccumulator : public NiRefObject
{
public:
    const NiCamera* m_pkCamera;
};

class NiBackToFrontAccumulator : public NiAccumulator
{
public:
    PointerList m_kItems;
    int m_iNumItems, m_iMaxItems;
    BSGeometry** m_ppkItems;
    float* m_pfDepths;
    int m_iCurrItem;
};

class NiAlphaAccumulator : public NiBackToFrontAccumulator
{
public:
    bool m_bObserveNoSortHint, m_bSortByClosestPoint, m_bInterfaceSort;
};

class BSShaderAccumulator : public NiAlphaAccumulator
{
public:
    BSShaderAccumulator(BATCHRENDERER_CREATION_MODE mode);
    void SetRenderMode(BSShaderManager::etRenderMode mode);
    void SetShadowSceneNode(ShadowSceneNode* node);

    unsigned uiSunPixelCount;
    bool bWaitingForSunQueury;
    float fPercentSunOccludedStored;
    SunOcclusionTest pSunTests[3];
    bool b1stPerson, bZPrePass;
    NiPoint4::NiPoint4Struct kSilhouetteColor;
    bool bRenderDecals;
    BSBatchRenderer BatchRenderer;
    unsigned uicurrentPass;
    int icurrentBucket;
    bool bcurrentActiveA;
    ShadowSceneNode* pActiveShadowSceneNode;
    BSShaderManager::etRenderMode eRenderMode;
    NiPointer<class BSLight> spShadowLight;
    NiPoint3A kEyePosition;
    unsigned uiDepthPassIndex;
};
static_assert(offsetof(BSShaderAccumulator, uiSunPixelCount) == 0x58, "sun pixel count");
static_assert(offsetof(BSShaderAccumulator, uiDepthPassIndex) == 0x580, "depth pass");
static_assert(sizeof(BSShaderAccumulator) == 0x590, "accumulator size");
ShadowSceneNode* GetShadowSceneNode(int aiIndex);

extern __declspec(thread) unsigned int etMemContextS;
enum MEM_CONTEXT { ShadowContext = 27 };
// Q14: CameraMemoryContext is our name for the inline thread context switch.
// The accumulator uses the out-of-line context constructor and destructor.
class CameraMemoryContext
{
public:
    explicit CameraMemoryContext(MEM_CONTEXT context)
        : uiPrevious(etMemContextS) { etMemContextS = context; }
    ~CameraMemoryContext() { etMemContextS = uiPrevious; }
    unsigned int uiPrevious;
};

class AutoMemContext;
extern void AutoMemContext_dtor(AutoMemContext*);
class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT context, bool enabled, const char* file, int line);
    // Q14: Inline the wrapper so the scope ends with the folded destructor call.
    __forceinline ~AutoMemContext() { AutoMemContext_dtor(this); }
    unsigned int uiPrevious;
};

namespace NVGodrays
{
bool IsEnabled();
}

extern "C" void BSUtilities_GenerateConvexHull2D(ScrapHeap*, unsigned int, const NiPoint2i*, unsigned int&, unsigned int*);

struct ShadowMapData
{
    XMFLOAT4X4A kProjection;
    NiPointer<NiCamera> spCamera;
    NiPointer<BSShaderAccumulator> spAccumulator;
    int iShadowMap, iShadowMapIndex;
    NiFrustumPlanes kClipPlanes;
    float fUnitsPerTexel;
    int iUnitsPerTexel;
    NiRect<unsigned int> kShadowMapRect;
    NiCullingProcess* pCullingProcess;
    bool bVisible, bClearRenderTarget, bResolveRenderTarget;
};

static_assert(sizeof(ShadowMapData) == 0xf0, "shadow map data");

struct ShadowMapArray : BSTArray<ShadowMapData, BSTArrayHeapAllocator>
{
    ShadowMapData& operator[](unsigned int index)
    {
        // Q14: Name the buffer before indexing it to preserve the far plane address order.
        ShadowMapData* pMaps = static_cast<ShadowMapData*>(QBuffer());
        return pMaps[index];
    }
};

class BSLight : public NiRefObject
{
public:
    float fLODDimmer, fLuminance;
    unsigned usFrustumCull;
    XMFLOAT4X4A kGoboProjection;
    NiMatrix3 kShapeRotation;
    NiPoint3A bPointPosition;
    float fCenterAndHalfExtents[6];
    NiPointer<NiLight> spLight;
    FadeNodeList lFadeNodeList;
    BSSpinLock FadeNodeListLock;
    void* kGeomListFence;
    BSTArray<class BSMultiBoundNode*, BSTArrayHeapAllocator> kMultiboundRooms;
    BSTArray<class BSPortal*, BSTArrayHeapAllocator> kPortals;
    BSTArray<NiNode*, BSTArrayHeapAllocator> kProcessedNodes;
    class BSPortalGraph* pPortalGraph;
    NiCullingProcess* pCullingProcess;
    NiPointer<BSGeometry> spGeometry;
    NiPointer<NiCamera> spCamera;
    NiPointer<class NiTexture> spGoboTexture;
    unsigned uiAddFadeNodeLock, LensFlareLastFrame, LensFlareFrameCount, LensFlareIndex;
    bool bPointLight, bAmbientLight, bDynamicLight, bPortalStrict, bShowDebugTexture, bAffectLand, bAffectWater;
    bool bLODFade, bSpecular, bAttenuationOnly, bIgnoreRoughness, bIgnoreRim, bOccluded, bStencilVolume, bTemporary;
    unsigned kShape;
    class BSLensFlareRenderData* pLensFlare;
};

class BSShadowLight : public BSLight
{
public:
    unsigned int uiShadowMapCount;
    ShadowMapArray lShadowMapData;
    unsigned uiMaskIndex, uiAccumulationIndex;
    BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator> kSceneAccumA;
    float fShadowBias;
    bool bVolumetricLight;
    float fVolumetricLightIntensity;
    bool bIsGodrayEmitter;
    float fGodrayIntensity, fGodrayNearClipDistance;
    unsigned uiGodrayGridResolution;
    NiRect<unsigned int> kProjectedBoundingBox;
};

class BSShadowDirectionalLight : public BSShadowLight
{
public:
    NiPoint3A kSunVector;                                   // 0x200
    NiPoint3A kLastSunVector;                               // 0x210
    float fSunUpdate;                                       // 0x220
    NiPoint3A kLastViewVector;                              // 0x230
    NiPoint3A kLastViewPos;                                 // 0x240
    float fsplits[4];                                       // 0x250
    NiPoint3 splitbounds[4][2];                             // 0x260
    NiPointer<NiCamera> spFullFrustumCamera;                          // 0x2c0
    BSGeometryListCullingProcess* pFullFrustumCullProc;     // 0x2c8
    bool bClipSpacePlanesReady;                             // 0x2d0

protected:
    virtual bool UpdateCamerasI(const NiCamera* apViewCamera);
};

static_assert(offsetof(BSShadowDirectionalLight, kSunVector) == 0x200, "sun vector");
static_assert(offsetof(BSShadowDirectionalLight, bClipSpacePlanesReady) == 0x2d0, "clip space flag");

extern BSGraphics::RenderTargetManager BSGraphics_gRenderTargetManager;
extern float BSShadowLight_fDirShadowDistance;   // shadow distance
extern float BSShadowLight_fSunShadowBlend;   // overlap of two cascades
extern float fCosSunUpdateThreshold;   // cosine of the angle at which the direction of the shadows is updated
extern float fSunShadowUpdateTime_uValue_str;   // seconds that one update of the direction takes
extern float BSShaderManager_St_fTimerValues_3;   // frame time

namespace
{
// The four corners of a cross section of the view frustum, relative to the view camera.
inline void SetFrustumCorners(NiPoint3A* apCorners, const NiPoint3A& akRight, const NiPoint3A& akUp, const NiPoint3A& akView, float afDistance)
{
    apCorners[0] = akRight * afDistance + akUp * afDistance + akView * afDistance;
    apCorners[1] = -akRight * afDistance + akUp * afDistance + akView * afDistance;
    apCorners[2] = akRight * afDistance - akUp * afDistance + akView * afDistance;
    apCorners[3] = -akRight * afDistance - akUp * afDistance + akView * afDistance;
}

// World distances of the shadow cascades.
const float fFirstSplit = 800.0f;
const float fSecondSplit = 3000.0f;
const float fCasterDistance = 15000.0f;
const float fMapNear = 150.0f;

// Q14: Inline Min at both viewport clamps so only the final viewport assignment stays out of line.
template <class T> __forceinline T Min(T aA, T aB) { return aA > aB ? aB : aA; }
template <class T> inline T Max(T aA, T aB) { return aA > aB ? aA : aB; }
}

// Q14: Name the folded array, smart pointer and camera accessors by address after inlining stops.
extern ShadowMapData& BSTArray_operator_index_BSShadowLight(ShadowMapArray*, unsigned int);
extern NiFrustumPlanes& NiCullingProcess_QCustomCullPlanes_BSShaderUtil(NiCullingProcess*);
extern const NiFrustum& NiCamera_GetViewFrustum(const NiCamera*);
extern BSShaderAccumulator* NiPointer_BSShaderAccumulator_operator_cast_BSShaderAccumulator(const NiPointer<BSShaderAccumulator>*);
extern NiPointer<BSShaderAccumulator>& NiPointer_BSShaderAccumulator_operator_assign(NiPointer<BSShaderAccumulator>*, BSShaderAccumulator*);
extern BSShaderAccumulator* NiPointer_BSShaderAccumulator_operator_arrow(const NiPointer<BSShaderAccumulator>*);
extern void BSShaderAccumulator_SetDepthPassIndex(BSShaderAccumulator*, unsigned int);

// Q14: UpdateCamerasI's local statics kzero, kscalexy and ktranslate and their first-use flags, written out as file statics
static const XMVECTOR kzero = { 0.0f, 0.0f, 0.0f, 0.0f };   // kzero
static XMVECTOR kscalexy;                                              // kscalexy
static XMVECTOR ktranslate = { 0.5f, 0.5f, 0.0f, 0.0f };                 // ktranslate
static unsigned int S19_BSShadowDirectionalLight;                                          // bit 0: kscalexy is set, bit 1: ktranslate is set

// Q14: edgeLength is our name. The unordered comparison keeps the infinity mask in a register in the hull routine.
static inline float edgeLength(__m128 difference) {
  __m128 square = _mm_mul_ps(difference, difference);
  __m128 zy = _mm_shuffle_ps(square, square, 0x66);
  __m128 sum = _mm_add_ss(square, zy);
  sum = _mm_add_ss(sum, _mm_shuffle_ps(zy, zy, 0x55));
  __m128 length = _mm_sqrt_ps(_mm_shuffle_ps(sum, sum, 0));
  return _mm_cvtss_f32(
      _mm_and_ps(_mm_cmp_ps(DirectX_g_XMInfinity, length, _CMP_NEQ_UQ), length));
}

// Q14: Use the viewport setter for both constant ports and the final viewport.
// @f4-second-body 0x140aec560
void NiCamera_SetViewPort(NiCamera* camera, const NiRect<float>& port)
{
    camera->m_kPort = port;
}

// @f4-second-body 0x1428ccda0
void BSShadowDirectionalLight_ComputeCullingPlanesFromHull(BSShadowDirectionalLight *, NiFrustumPlanes &volume, const NiPoint3A *vertices,
                   const unsigned *indices, unsigned count,
                   const NiPoint3A &direction, const NiPoint3A &translation,
                   unsigned faceVertex) {
  volume.m_uiActivePlanes = 0;
  float lengths[5];
  unsigned shortest = 0;
  unsigned i = 0;
  for (; i < count; ++i) {

    unsigned slot = i;
    float length =
        edgeLength(vertices[indices[i]] - vertices[indices[(i + 1) % count]]);
    if (i > 4 && length > lengths[shortest]) {
      lengths[shortest] = length;
      slot = shortest;
      shortest = 0;
      for (unsigned j = 1; j < i; ++j) {
        if (j >= 5)
          break;
        if (lengths[j] < lengths[shortest])
          shortest = j;
      }
    }
    if (slot < 5) {
      lengths[slot] = length;
      if (length < lengths[shortest])
        shortest = slot;

      volume.m_akCullingPlanes[slot] =
          NiPlane(vertices[indices[i]] + translation,
                  vertices[indices[(i + 1) % count]] + translation,
                  vertices[indices[i]] + translation - direction);
      volume.m_uiActivePlanes |= 1u << slot;
    }
  }
  unsigned cap = i < 5 ? i : 5;
  volume.m_akCullingPlanes[cap] =
      NiPlane(-direction, vertices[faceVertex] + translation);
  volume.m_uiActivePlanes |= 1u << cap;
}

// src: PC_PDB_2019 0x1428cacc0
bool BSShadowDirectionalLight::UpdateCamerasI(const NiCamera* apViewCamera)
{
    if (spLight->GetAppCulled())
        return true;

    NiFrustum kfrustum = apViewCamera->GetViewFrustum();
    if (kfrustum.m_fFar >= BSShadowLight_fDirShadowDistance)
        kfrustum.m_fFar = BSShadowLight_fDirShadowDistance;

    // In perspective, the side axes reach the edges of the frustum at unit distance.
    NiPoint3A V = NiPoint3A(DirectX_g_XMZero);
    NiPoint3A U = NiPoint3A(DirectX_g_XMZero);
    NiPoint3A R = NiPoint3A(DirectX_g_XMZero);
    NiTransform ktransform;
    ktransform = apViewCamera->GetWorldTransform();
    V = ktransform.m_Rotate.GetRow(0);
    U = ktransform.m_Rotate.GetRow(1);
    R = ktransform.m_Rotate.GetRow(2);
    // Q14: Reuse the scale vector when expanding the view axes at each cascade distance.
    XMVECTOR kAxisVector;
    if (!kfrustum.m_bOrtho)
    {
        kAxisVector = XMVectorReplicate(kfrustum.m_fTop);
        U *= kAxisVector;
        kAxisVector = XMVectorReplicate(kfrustum.m_fRight);
        R *= kAxisVector;
    }

    // The light's axes. The direction follows the sun in steps that are blended over time.
    NiPoint3A korthoX = NiPoint3A(DirectX_g_XMZero);
    NiPoint3A korthoY = NiPoint3A(DirectX_g_XMZero);
    // Q14: Take one reference to the light rotation for all three axes.
    const NiMatrix3& kLightRotation = spLight->GetWorldRotate();
    korthoX = kLightRotation.GetRow(2);
    korthoY = kLightRotation.GetRow(1);
    NiPoint3A korthoZ = NiPoint3A(DirectX_g_XMZero);
    // Q14: Reuse the axis vector for the normalized sun direction before processing the splits.
    kAxisVector = Normalize(kLightRotation.GetRow(0));
    korthoZ = kAxisVector;
    if (fSunUpdate >= 1.0f)
    {
        const float fDot = XMVectorGetX(XMVector3Dot(kSunVector, kAxisVector));
        if (fDot < fCosSunUpdateThreshold)
        {
            if (fDot < 1.0f - (1.0f - fCosSunUpdateThreshold) * 2.0f)
            {
                // Q14: Store the current direction before copying it to the previous direction.
                kSunVector = korthoZ;
                kLastSunVector = kSunVector;
                fSunUpdate = 1.0f;
            }
            else
            {
                kLastSunVector = kSunVector;
                kSunVector = korthoZ;
                fSunUpdate = 0.0f;
            }
        }
        else
        {
            korthoZ = kSunVector;
        }
    }
    if (fSunUpdate < 1.0f)
    {
        fSunUpdate += BSShaderManager_St_fTimerValues_3 / fSunShadowUpdateTime_uValue_str;
        fSunUpdate = Min(fSunUpdate, 1.0f);
        korthoZ = Normalize((kSunVector - kLastSunVector) * fSunUpdate + kLastSunVector);
        if (fSunUpdate >= 1.0f)
            kLastSunVector = kSunVector;
    }
    const XMVECTOR kZero = XMVectorZero();
    MakeLightBasis(korthoZ, korthoX, korthoY, kZero);
    NiMatrix3 kortholight;
    kortholight.SetRows(korthoX, korthoY, korthoZ);
    NiMatrix3 kprojrot;
    kprojrot.SetRows(korthoZ, korthoY, korthoX);

    // Build the far corners first, then the near corners, relative to the view camera.
    // Q14: Use the frustum distances directly to preserve the address order on later map writes.
    NiPoint3A kfrustCorners[8];
    // Q14: Expand each group of four corners with the same inline helper.
    SetFrustumCorners(kfrustCorners, R, U, V, kfrustum.m_fFar);
    SetFrustumCorners(kfrustCorners + 4, R, U, V, kfrustum.m_fNear);

    // One camera that sees all cascades.
    float fMaxDistance = fCasterDistance;
    NiPoint3A kcampos(apViewCamera->GetWorldTranslate());
    const NiPoint3A kshc = kcampos - korthoZ * fMaxDistance;
    spFullFrustumCamera->SetTranslate(kshc);
    spFullFrustumCamera->SetRotate(kprojrot);
    // Q14: Extend the full frustum temporary through the function to retain its stack slot.
    const NiFrustum& kfullfrustum = NiFrustum(0.0f, 1.0f, 1.0f, 0.0f, 10.0f, fMaxDistance, true);
    spFullFrustumCamera->SetViewFrustum(kfullfrustum);
    NiCamera_SetViewPort(spFullFrustumCamera, NiRect<float>(0.0f, 1.0f, 1.0f, 0.0f));
    NiUpdateData kaupdate;
    spFullFrustumCamera->Update(kaupdate);

    // Its culling planes come from the outline of the frustum as the light sees it.
    NiPoint2i pahullinput[8];
    // Q14: Track the three maxima but store only the depth index, as in the hull call.
    unsigned int kmaxpoint[3];
    NiPoint3 kMaxScreen(-FLT_MAX, -FLT_MAX, -FLT_MAX);
    for (unsigned int i = 0; i < 8; i++)
    {
        NiPoint3A kcorner = kfrustCorners[i] + kcampos;
        // We infer that the PDB local ktransf holds the projected corner.
        NiPoint3 ktransf = NiPoint3::ZERO;
        spFullFrustumCamera->WorldPtToScreenPt3(kcorner, ktransf.x, ktransf.y, ktransf.z);
        pahullinput[i].x = static_cast<int>(ceilf(ktransf.x));
        pahullinput[i].y = static_cast<int>(ceilf(ktransf.y));
        if (ktransf.x > kMaxScreen.x)
            kMaxScreen.x = ktransf.x;
        if (ktransf.y > kMaxScreen.y)
            kMaxScreen.y = ktransf.y;
        if (ktransf.z > kMaxScreen.z)
        {
            kmaxpoint[2] = i;
            kMaxScreen.z = ktransf.z;
        }
    }
    unsigned int uioutputCount = 0;
    unsigned int pahulloutput[8];
    BSUtilities_GenerateConvexHull2D(MemoryManager::Instance().GetThreadScrapHeap(), 8, pahullinput, uioutputCount, pahulloutput);
    NiFrustumPlanes kplanes;
    BSShadowDirectionalLight_ComputeCullingPlanesFromHull(this, kplanes, kfrustCorners, pahulloutput, uioutputCount, korthoZ, kcampos, kmaxpoint[2]);
    pFullFrustumCullProc->SetCustomCullPlanes(kplanes);
    pFullFrustumCullProc->bCustomCullPlanes = true;

    for (unsigned int i = 0; i < uiShadowMapCount; i++)
        lShadowMapData[i].iShadowMap = BSGraphics_gRenderTargetManager.QShadowMapArrayDepthStencil();
    const unsigned int uiMapSize = BSGraphics_gRenderTargetManager.QDepthStencilHeight(lShadowMapData[0].iShadowMap);
    NVGodrays::IsEnabled();

    // Bounds of each cascade in the light's space.
    NiFrustum ksimpleinvFrustum(0.0f, 1.0f, 1.0f, 0.0f, 10.0f, fMaxDistance, true);
    NiPoint3A kfrustCornerOffsets[4];
    SetFrustumCorners(kfrustCornerOffsets, R, U, V, BSShadowLight_fSunShadowBlend);
    for (unsigned int i = 0; i < uiShadowMapCount; i++)
    {
        float fSplit = 1.0f;
        if (i == 0)
            fSplit = fFirstSplit;
        else if (i == 1)
            fSplit = fSecondSplit;
        if (i == uiShadowMapCount - 1)
            fSplit = kfrustum.m_fFar;
        const XMVECTOR kOrigin = xmm_3f800000000000000000000000000000;
        fsplits[i] = fSplit;

        XMMATRIX kortholighttransf;
        XMStoreFloat4x4A(reinterpret_cast<XMFLOAT4X4A*>(&kortholighttransf), XMMATRIX(kortholight.GetRow(0), kortholight.GetRow(1), kortholight.GetRow(2), g_XMIdentityR3));
        XMStoreFloat4(reinterpret_cast<XMFLOAT4*>(&kortholighttransf.r[3]), kOrigin);
        XMMATRIX lightproj = XMLoadFloat4x4(reinterpret_cast<const XMFLOAT4X4*>(&kortholighttransf));
        lightproj = XMMatrixTranspose(lightproj);
        if (!(S19_BSShadowDirectionalLight & 1))
        {
            S19_BSShadowDirectionalLight |= 1;
            kscalexy = XMVectorSet(0.00005f, 0.00005f, 1.0f, 0.0f);
        }
        if (!(S19_BSShadowDirectionalLight & 2))
        {
            S19_BSShadowDirectionalLight |= 2;
            ktranslate.m128_f32[2] = fMaxDistance;
            ktranslate.m128_f32[3] = 0.0f;
        }
        XMMATRIX projoffset = XMMatrixTransformation(kzero, kzero, kscalexy, kzero, kzero, ktranslate);
        lightproj = XMMatrixMultiply(lightproj, projoffset);

        // Q14: Keep the lower left overlap vector for both the near and far corners.
        const XMVECTOR kLowerLeft = kfrustCornerOffsets[3];
        // Q14: Write the near corners in both arms so the frame pass sees each use before the stores merge.
        if (i == 0)
        {
            kfrustCorners[0] = kfrustCorners[4];
            kfrustCorners[1] = kfrustCorners[5];
            kfrustCorners[2] = kfrustCorners[6];
            kfrustCorners[3] = kfrustCorners[7];
        }
        else
        {
            kfrustCorners[0] = kfrustCorners[4] - kfrustCornerOffsets[0] * 2.0f;
            kfrustCorners[1] = kfrustCorners[5] - kfrustCornerOffsets[1] * 2.0f;
            kfrustCorners[2] = kfrustCorners[6] - kfrustCornerOffsets[2] * 2.0f;
            kfrustCorners[3] = kfrustCorners[7] - NiPoint3A(kLowerLeft * 2.0f);
        }
        kAxisVector = XMVectorReplicate(fSplit);
        // Q14: Use the vector operators for split distances and far corners to preserve the near plane address order.
        const XMVECTOR kR = kAxisVector * R;
        const XMVECTOR kU = kAxisVector * U;
        const XMVECTOR kV = kAxisVector * V;
        const XMVECTOR kL = XMVectorSubtract(XMVectorZero(), kR);
        kfrustCorners[4] = kR + kU + kV + kfrustCornerOffsets[0];
        kfrustCorners[5] = kL + kU + kV + kfrustCornerOffsets[1];
        kfrustCorners[6] = kR - kU + kV + kfrustCornerOffsets[2];
        kfrustCorners[7] = kL - kU + kV + kLowerLeft;

        NiPoint3 kMin(FLT_MAX, FLT_MAX, FLT_MAX);
        NiPoint3 kMax(-FLT_MAX, -FLT_MAX, -FLT_MAX);
        NiPoint3A ktransformedCorners[8];
        for (unsigned int j = 0; j < 8; j++)
        {
            const XMVECTOR kCorner = XMVector4Transform(XMVectorSetW(kfrustCorners[j], 1.0f), lightproj);
            ktransformedCorners[j] = XMVectorDivide(kCorner, XMVectorReplicate(XMVectorGetW(kCorner)));
            if (ktransformedCorners[j].x < kMin.x)
                kMin.x = ktransformedCorners[j].x;
            if (ktransformedCorners[j].y < kMin.y)
                kMin.y = ktransformedCorners[j].y;
            if (ktransformedCorners[j].z < kMin.z)
                kMin.z = ktransformedCorners[j].z;
            if (ktransformedCorners[j].x > kMax.x)
                kMax.x = ktransformedCorners[j].x;
            if (ktransformedCorners[j].y > kMax.y)
                kMax.y = ktransformedCorners[j].y;
            if (ktransformedCorners[j].z > kMax.z)
                kMax.z = ktransformedCorners[j].z;
        }
        splitbounds[i][0] = kMin;
        splitbounds[i][1] = kMax;
    }

    // One camera and one shadow map region per cascade.
    float fStart = kfrustum.m_fNear;
    for (unsigned int i = 0; i < uiShadowMapCount; i++)
    {
        // Q14: Initialize the viewport in the loop so the zero store follows the entry guard.
        NiRect<float> kclampport;
        kclampport.m_left = 0.0f;
        const float fEnd = fsplits[i] + BSShadowLight_fSunShadowBlend;
        if (!lShadowMapData[i].spCamera)
        {
            CameraMemoryContext kContext(ShadowContext);
            lShadowMapData[i].spCamera = new NiCamera;
        }
        NiCamera* pCamera = lShadowMapData[i].spCamera;
        NiUpdateData kupdate;
        pCamera->SetRotate(kprojrot);
        pCamera->UpdateWorldData(&kupdate);

        // Q14: Read the camera translation directly when computing the two clip planes.
        lShadowMapData[i].kClipPlanes.m_akCullingPlanes[0] = NiPlane(V, NiPoint3A::Offset(apViewCamera->m_kWorld.m_Translate, V * fStart));
        lShadowMapData[i].kClipPlanes.m_akCullingPlanes[1] = NiPlane(-V, NiPoint3A::Offset(apViewCamera->m_kWorld.m_Translate, V * fEnd));

        lShadowMapData[i].kShadowMapRect.m_left = 0;
        lShadowMapData[i].kShadowMapRect.m_right = uiMapSize;
        lShadowMapData[i].kShadowMapRect.m_bottom = 0;
        lShadowMapData[i].kShadowMapRect.m_top = uiMapSize;

        const float fMapFar = splitbounds[i][1].z + 150.0f;
        // Q14: Reuse the top edge after setting the frustum. Read back the bottom edge first.
        // Q14: kbounds is our stack local. The PDB does not list it.
        float fTop = (splitbounds[i][1].y * 2.0f - 1.0f) * 10000.0f;
        NiFrustum knfrustum((splitbounds[i][0].x * 2.0f - 1.0f) * 10000.0f, (splitbounds[i][1].x * 2.0f - 1.0f) * 10000.0f,
            fTop, (splitbounds[i][0].y * 2.0f - 1.0f) * 10000.0f, fMapNear, fMapFar, true);
        pCamera->SetViewFrustum(knfrustum);
        pCamera->SetTranslate(kshc);
        pCamera->SetRotate(kprojrot);
        NiCamera_SetViewPort(pCamera, NiRect<float>(0.0f, 1.0f, 1.0f, 0.0f));

        // World units per texel, rounded so that the grid of texels is the same from frame to frame.
        float fRight = knfrustum.m_fRight;
        // Q14: Reuse the frustum width as the scale and the map size reciprocal as the grid step.
        float fScale = fRight - knfrustum.m_fLeft;
        float fInverseScale = 1.0f / static_cast<float>(uiMapSize);
        float fLeft = knfrustum.m_fLeft;
        float fBottom = knfrustum.m_fBottom;
        fTop = knfrustum.m_fTop;
        const unsigned short usWidth = static_cast<unsigned int>(floorf(fScale));
        const unsigned short usHeight = static_cast<unsigned int>(floorf(fTop - fBottom));
        lShadowMapData[i].kShadowMapRect.m_bottom = 0;
        const float fTexelScale = static_cast<float>(Max(usWidth, usHeight)) * fInverseScale;
        lShadowMapData[i].fUnitsPerTexel = fTexelScale;
        if (fTexelScale <= 0.5f)
        {
            const float fTexels = floorf(1.0f / fTexelScale);
            lShadowMapData[i].iUnitsPerTexel = -static_cast<int>(fTexels);
            lShadowMapData[i].fUnitsPerTexel = 1.0f / fTexels;
        }
        else
        {
            const float fUnits = ceilf(fTexelScale);
            lShadowMapData[i].iUnitsPerTexel = static_cast<int>(fUnits);
            lShadowMapData[i].fUnitsPerTexel = fUnits;
        }

        // Snap the camera to the grid.
        // Q14: The original stores the projection before grid snapping and never reads the result. Removing it breaks the match.
        (void)(kortholight * kcampos);
        NiMatrix3 kprojinv = kortholight.GetTranspose();
        // Q14: Copy the position before applying the transpose so the input and result have distinct lifetimes.
        // Q14: kposition is our stack local. The PDB does not list it.
        NiPoint3A kclampshc;
        kclampshc = kshc;
        NiPoint3A kprojpos = kprojinv * kclampshc;
        const int iTexelScale = lShadowMapData[i].iUnitsPerTexel;
        fScale = static_cast<float>(iTexelScale);
        // Q14: Compute the reciprocal separately for each positive snap. Both negative paths divide directly.
        if (iTexelScale > 0)
        {
            fInverseScale = 1.0f / fScale;
            kprojpos.x = floorf(kprojpos.x * fInverseScale) * fScale;
            kprojpos.y = floorf(kprojpos.y * fInverseScale) * fScale;
            kprojpos.z = floorf(kprojpos.z * fInverseScale) * fScale;
        }
        else
        {
            kprojpos.x = floorf(kprojpos.x * fScale) / fScale;
            kprojpos.y = floorf(kprojpos.y * fScale) / fScale;
            kprojpos.z = floorf(kprojpos.z * fScale) / fScale;
        }
        pCamera->SetTranslate(kortholight * kprojpos);

        ShadowMapData& kMap = lShadowMapData[i];
        if (iTexelScale > 0)
        {
            fInverseScale = 1.0f / fScale;
            fRight = floorf(fRight * fInverseScale) * fScale;
            fLeft = floorf(fLeft * fInverseScale) * fScale;
            fTop = floorf(fTop * fInverseScale) * fScale;
            fBottom = floorf(fBottom * fInverseScale) * fScale;
        }
        else
        {
            fRight = floorf(fRight * fScale) / fScale;
            fLeft = floorf(fLeft * fScale) / fScale;
            fTop = floorf(fTop * fScale) / fScale;
            fBottom = floorf(fBottom * fScale) / fScale;
        }
        const float fTexelsPerUnit = 1.0f / kMap.fUnitsPerTexel;
        const unsigned short usSnappedWidth = static_cast<unsigned int>(fRight - fLeft);
        const unsigned short usSnappedHeight = static_cast<unsigned int>(fTop - fBottom);
        lShadowMapData[i].kShadowMapRect.m_right = static_cast<unsigned short>(static_cast<unsigned int>(usSnappedWidth * fTexelsPerUnit));
        // Q14: Fetch the rectangle after writing the width and reuse it for the height.
        NiRect<unsigned int>& kRect = lShadowMapData[i].kShadowMapRect;
        kRect.m_top = static_cast<unsigned short>(static_cast<unsigned int>(usSnappedHeight * fTexelsPerUnit)) + kRect.m_bottom;
        NiFrustum knfustum(fLeft, fRight, fTop, fBottom, fMapNear, fMapFar, true);
        lShadowMapData[i].spCamera->SetViewFrustum(knfustum);

        kclampport.m_right = Min(lShadowMapData[i].kShadowMapRect.m_right / static_cast<float>(uiMapSize), 1.0f);
        kclampport.m_bottom = lShadowMapData[i].kShadowMapRect.m_bottom / static_cast<float>(uiMapSize);
        kclampport.m_top = Min(lShadowMapData[i].kShadowMapRect.m_top / static_cast<float>(uiMapSize), 1.0f);
        NiCamera_SetViewPort(lShadowMapData[i].spCamera.operator->(), kclampport);
        pCamera->Update(kupdate);

        // Replace the near plane with the far plane so closer shadow casters still count.
        NiFrustumPlanes& kPlanes = NiCullingProcess_QCustomCullPlanes_BSShaderUtil(BSTArray_operator_index_BSShadowLight(&lShadowMapData, i).pCullingProcess);
        kPlanes.Set(NiCamera_GetViewFrustum(pCamera), pCamera->GetWorldTransform());
        kPlanes.DisablePlane(NiFrustumPlanes::NEAR_PLANE);
        kPlanes.SetPlane(NiFrustumPlanes::NEAR_PLANE, kPlanes.GetPlane(NiFrustumPlanes::FAR_PLANE));
        BSTArray_operator_index_BSShadowLight(&lShadowMapData, i).pCullingProcess->SetCustomCullPlanes(kPlanes);
        BSTArray_operator_index_BSShadowLight(&lShadowMapData, i).pCullingProcess->SetUseCustomCullPlanes(true);

        if (!NiPointer_BSShaderAccumulator_operator_cast_BSShaderAccumulator(&BSTArray_operator_index_BSShadowLight(&lShadowMapData, i).spAccumulator))
        {
            AutoMemContext tempMemContext24(ShadowContext, true, "BSShadowDirectionalLight.cpp", 862);
            NiPointer_BSShaderAccumulator_operator_assign(&BSTArray_operator_index_BSShadowLight(&lShadowMapData, i).spAccumulator, new BSShaderAccumulator(BCM_DEFAULT));
            NiPointer_BSShaderAccumulator_operator_arrow(&BSTArray_operator_index_BSShadowLight(&lShadowMapData, i).spAccumulator)->SetRenderMode(BSShaderManager::ShadowMapMode);
            BSShaderAccumulator_SetDepthPassIndex(NiPointer_BSShaderAccumulator_operator_arrow(&BSTArray_operator_index_BSShadowLight(&lShadowMapData, i).spAccumulator), i);
        }
        NiPointer_BSShaderAccumulator_operator_arrow(&BSTArray_operator_index_BSShadowLight(&lShadowMapData, i).spAccumulator)->SetShadowSceneNode(GetShadowSceneNode(0));
        fStart = fEnd - BSShadowLight_fSunShadowBlend * 2.0f;
    }

    bClipSpacePlanesReady = false;
    return true;
}

