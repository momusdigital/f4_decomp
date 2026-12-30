#define BSTARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "NiRefObject.h"
#include "NiPointer.h"
#include "NiPoint3.h"
#include "MemoryManager.h"
#include <new>
#define NDEBUG
#include <DirectXMath.h>
#include "shared/BSTArrayConstIterator.h"
#include "shared/ArrayEqualFunctor.h"
#include "shared/NiColor.h"
#include "shared/NiFrustum.h"

// Names and layouts: src: PC_PDB_2019 unless noted.

class NiRTTI;
class NiNode;
class NiLight;
class NiCamera;
class NiVisibleArray;
class BSLight;
class BSPortal;
class BSPortalGraph;
class BSPortalGraphEntry;
class BSPortalSharedNode;
class BSMultiBound;
class BSMultiBoundRoom;
class BSCompoundFrustum;
class BSCullingProcess;
class ShadowSceneNode;

enum MEM_CONTEXT
{
    MC_RENDER_ACCUMULATOR = 30
};

// The thread's current memory context.
extern __declspec(thread) MEM_CONTEXT etMemContextS;

extern NiRTTI BSParabolicCullingProcess_ms_RTTI;              // BSParabolicCullingProcess::ms_RTTI
extern ShadowSceneNode* BSShaderManager_St;    // the world's shadow scene node

// Switches the thread's memory context for its scope.
struct AutoMemContext
{
    explicit AutoMemContext(MEM_CONTEXT aeContext) : iOldMemContext(etMemContextS) { etMemContextS = aeContext; }
    ~AutoMemContext() { etMemContextS = iOldMemContext; }

    MEM_CONTEXT iOldMemContext;
};

class __declspec(align(16)) NiPoint4
{
public:
    struct NiPoint4Struct
    {
        float x;   // 0x0
        float y;   // 0x4
        float z;   // 0x8
        float w;   // 0xc
    };

    union
    {
        NiPoint4Struct v;   // 0x0
        float m_pt[4];      // 0x0
    };

    void Set(float afX, float afY, float afZ, float afW) { m_pt[0] = afX; m_pt[1] = afY; m_pt[2] = afZ; m_pt[3] = afW; }
    const NiPoint4& operator=(const NiPoint4& arPt) { Set(arPt.m_pt[0], arPt.m_pt[1], arPt.m_pt[2], arPt.m_pt[3]); return *this; }
};

class __declspec(align(16)) NiPoint3A : public NiPoint3
{
public:
    NiPoint3A() {}
    NiPoint3A(float fX, float fY, float fZ) : NiPoint3(fX, fY, fZ) {}
    NiPoint3A(const NiPoint3& pt) : NiPoint3(pt) {}
    NiPoint3A(const NiPoint3A& pt) { DirectX::XMStoreFloat4A(reinterpret_cast<DirectX::XMFLOAT4A*>(this), pt); }
    NiPoint3A(const DirectX::XMVECTOR& aXM) { DirectX::XMStoreFloat4A(reinterpret_cast<DirectX::XMFLOAT4A*>(this), aXM); }
    const NiPoint3A& operator=(const NiPoint3& pt) { x = pt.x; y = pt.y; z = pt.z; return *this; }
    const NiPoint3A& operator=(const NiPoint3A& pt) { DirectX::XMStoreFloat4A(reinterpret_cast<DirectX::XMFLOAT4A*>(this), pt); return *this; }
    const NiPoint3A& operator=(const DirectX::XMVECTOR& aXM) { DirectX::XMStoreFloat4A(reinterpret_cast<DirectX::XMFLOAT4A*>(this), aXM); return *this; }
    operator DirectX::XMVECTOR() const { return DirectX::XMLoadFloat4A(reinterpret_cast<const DirectX::XMFLOAT4A*>(this)); }
    NiPoint3A operator+(const NiPoint3A& pt) const { return DirectX::XMVectorAdd(*this, pt); }
    NiPoint3A operator*(float fScalar) const { return DirectX::XMVectorMultiply(DirectX::XMVectorReplicate(fScalar), *this); }

    unsigned char pad_000c[0x4];
};

class NiMatrix3
{
public:
    NiPoint3A operator*(const NiPoint3& pt) const
    {
        return NiPoint3A(
            m_pEntry[0].v.x * pt.x + m_pEntry[1].v.x * pt.y + m_pEntry[2].v.x * pt.z,
            m_pEntry[0].v.y * pt.x + m_pEntry[1].v.y * pt.y + m_pEntry[2].v.y * pt.z,
            m_pEntry[0].v.z * pt.x + m_pEntry[1].v.z * pt.y + m_pEntry[2].v.z * pt.z);
    }

    NiPoint4 m_pEntry[3];   // 0x0
};

class NiTransform
{
public:
    __forceinline NiPoint3A operator*(const NiPoint3& arPoint) const
    {
        return NiPoint3A((m_Rotate * arPoint) * m_fScale + NiPoint3A(m_Translate));
    }

    NiMatrix3 m_Rotate;      // 0x0
    NiPoint3 m_Translate;    // 0x30
    float m_fScale;          // 0x3c
};


template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef T value_type;

    BSTArrayConstIterator<T> begin() const { return BSTArrayConstIterator<T>(!size ? 0 : static_cast<const T*>(QBuffer())); }
    BSTArrayConstIterator<T> end() const { return BSTArrayConstIterator<T>(!size ? 0 : static_cast<const T*>(QBuffer()) + size); }
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(QBuffer())[auiIndex]; }
    const T& operator[](uint32_t auiIndex) const { return static_cast<const T*>(QBuffer())[auiIndex]; }

    void DestructItems(unsigned int auiStart, unsigned int auiCount)
    {
        T* pItem = static_cast<T*>(QBuffer()) + auiStart;
        for (unsigned int i = 0; i < auiCount; ++i)
        {
            pItem->~T();
            ++pItem;
        }
    }

    void Clear()
    {
        if (QBuffer())
        {
            DestructItems(0, size);
            size = 0;
        }
    }

    template <class U>
    void ConstructItems(unsigned int auiStart, unsigned int auiCount, U aItem)
    {
        T* pItems = static_cast<T*>(QBuffer()) + auiStart;
        for (unsigned int i = 0; i < auiCount; ++i)
            new (&pItems[i]) T(aItem);
    }

    unsigned int AddUninitialized()
    {
        BSTArrayAllocatorFunctor<Allocator> kFunctor(this);
        return BSTArrayBase::AddUninitialized(kFunctor, QAllocSize(), sizeof(T));
    }

    unsigned int Add(const T& arItem)
    {
        unsigned int uiIndex = AddUninitialized();
        if (uiIndex != 0xFFFFFFFF)
            new (&(*this)[uiIndex]) T(arItem);
        return uiIndex;
    }

    template <class U>
    unsigned int Add(U* apItem)
    {
        unsigned int uiIndex = AddUninitialized();
        if (uiIndex != 0xFFFFFFFF)
            new (&(*this)[uiIndex]) T(apItem);
        return uiIndex;
    }

    template <class U>
    unsigned int Add(U aItem)
    {
        unsigned int uiIndex = AddUninitialized();
        if (uiIndex != 0xFFFFFFFF)
            ConstructItems(uiIndex, 1, aItem);
        return uiIndex;
    }
};


template <class Array, class T, class Equal>
unsigned int Find(const Array& arArray, const T& arItem, const Equal& arEqual)
{
    unsigned int uiIndex = 0xFFFFFFFF;
    unsigned int uiCount = arArray.size;
    for (unsigned int i = 0; i < uiCount && uiIndex == 0xFFFFFFFF; ++i)
    {
        if (arEqual(arArray[i], arItem))
            uiIndex = i;
    }
    return uiIndex;
}

template <class Array, class T>
unsigned int Find(const Array& arArray, const T& arItem)
{
    return Find(arArray, arItem, ArrayEqualFunctor<typename Array::value_type, T>());
}

template <class T>
class NiTObjectArray
{
public:
    virtual ~NiTObjectArray();

    unsigned short GetSize() const { return m_usSize; }
    T& GetAt(unsigned int uiIndex) { return m_pBase[uiIndex]; }
    const T& GetAt(unsigned int uiIndex) const { return m_pBase[uiIndex]; }

    T* m_pBase;                 // 0x08
    unsigned short m_usMaxSize; // 0x10
    unsigned short m_usSize;    // 0x12
    unsigned short m_usESize;   // 0x14
    unsigned short m_usGrowBy;  // 0x16
};

typedef void* NiTListIterator;

template <class T>
class NiTListItem
{
public:
    NiTListItem* m_pkNext;   // 0x00
    NiTListItem* m_pkPrev;   // 0x08
    T m_element;             // 0x10
};

template <class T>
class NiTPointerList
{
public:
    NiTListIterator GetHeadPos() const { return m_pkHead; }
    const T& GetNext(NiTListIterator& kPos) const
    {
        const T& element = static_cast<NiTListItem<T>*>(kPos)->m_element;
        kPos = static_cast<NiTListItem<T>*>(kPos)->m_pkNext;
        return element;
    }

    NiTListItem<T>* m_pkHead;   // 0x00
    NiTListItem<T>* m_pkTail;   // 0x08
    unsigned int m_uiCount;     // 0x10
    unsigned int pad_14;        // 0x14
};

class __declspec(align(16)) NiBound
{
public:
    NiBound()
    {
        m_iRadiusAsInt = 0;
        m_kCenter = NiPoint3::ZERO;
    }

    void SetCenter(const NiPoint3& kCenter) { m_kCenter = kCenter; }
    const NiPoint3& GetCenter() const { return m_kCenter; }
    void SetRadius(float fRadius) { m_fRadius = fRadius; }
    float GetRadius() const { return m_fRadius; }
    void SetCenterAndRadius(const NiPoint3& kCenter, float fRadius)
    {
        m_kCenter = kCenter;
        m_fRadius = fRadius;
    }
    const NiBound& operator=(const NiBound& kBound)
    {
        SetCenterAndRadius(kBound.m_kCenter, kBound.m_fRadius);
        return *this;
    }

    NiPoint3 m_kCenter;   // 0x0
    union
    {
        float m_fRadius;      // 0xc
        int m_iRadiusAsInt;   // 0xc
    };
};



class NiFrustumPlanes
{
public:
    unsigned char m_akCullingPlanes[0x70];
};

class NiObject : public NiRefObject
{
public:
    virtual const NiRTTI* GetRTTI() const;   // slot 2
    virtual NiNode* IsNode();                 // slot 4 (VC++ 2012 lays an overload group out backwards)
    virtual const NiNode* IsNode() const;     // slot 3
};

class NiAVObject : public NiObject
{
public:
    unsigned char pad_010[0x18];
    NiNode* m_pkParent;              // 0x28
    unsigned char pad_030[0x40];
    NiTransform m_kWorld;            // 0x70
    unsigned char pad_0b0[0x70];
};

class NiNode : public NiAVObject
{
public:
    NiAVObject* GetAtChecked(unsigned int auiIndex)
    {
        if (m_kChildren.GetSize() > auiIndex)
            return m_kChildren.GetAt(auiIndex);
        return 0;
    }

    NiTObjectArray<NiPointer<NiAVObject> > m_kChildren;   // 0x120
    unsigned char pad_138[0x8];
};

class NiLight : public NiAVObject
{
public:
    NiColor m_kAmb;                  // 0x120
    NiColor m_kDiff;                 // 0x12c
    NiColor m_kSpec;                 // 0x138 (r holds radius)
};

class NiCamera : public NiAVObject
{
public:
    NiCamera();

    float m_aafWorldToCam[4][4];     // 0x120
    NiFrustum m_kViewFrustum;        // 0x160
    unsigned char pad_17c[0x24];
};

class BSGeometry : public NiAVObject
{
public:
    NiBound kModelBound;             // 0x120
};

class BSMultiBoundNode : public NiNode
{
public:
    virtual void IsSwitchNode(); virtual void IsFadeNode(); virtual void IsMultiBoundNode(); virtual void IsGeometry(); virtual void IsTriStrips();
    virtual void IsTriShape(); virtual void IsDynamicTriShape(); virtual void IsSegmentedTriShape(); virtual void IsSubIndexTriShape(); virtual void IsNiGeometry();
    virtual void IsNiTriBasedGeom(); virtual void IsNiTriShape(); virtual void IsParticlesGeom(); virtual void IsParticleSystem(); virtual void IsLinesGeom();
    virtual void IsLight(); virtual void IsBhkNiCollisionObject(); virtual void IsBhkBlendCollisionObject(); virtual void IsBhkRigidBody(); virtual void IsBhkLimitedHingeConstraint();
    virtual void IsbhkNPCollisionObject(); virtual void CreateClone(); virtual void LoadBinary(); virtual void LinkObject(); virtual void RegisterStreamables();
    virtual void SaveBinary(); virtual void IsEqual(); virtual void ProcessClone(); virtual void PostLinkObject(); virtual void StreamCanSkip();
    virtual void GetStreamableRTTI(); virtual void GetBlockAllocationSize(); virtual void GetGroup(); virtual void SetGroup(); virtual void IsNiControllerManager();
    virtual void UpdateControllers(); virtual void PerformOp(); virtual void AttachProperty(); virtual void SetMaterialNeedsUpdate(); virtual void SetDefaultMaterialNeedsUpdateFlag();
    virtual void SetAppCulled(); virtual void GetObjectByName(); virtual void SetSelectiveUpdateFlags(); virtual void UpdateDownwardPass(); virtual void UpdateSelectedDownwardPass();
    virtual void UpdateRigidDownwardPass(); virtual void UpdateWorldBound(); virtual void UpdateWorldData(); virtual void UpdateTransformAndBounds(); virtual void UpdateTransforms();
    virtual void PreAttachUpdate(); virtual void PostAttachUpdate(); virtual void OnVisible(); virtual void AttachChild(); virtual void InsertChildAt();
    virtual void Slot60(); virtual void Slot61(); virtual void Slot62(); virtual void Slot63(); virtual void Slot64();
    virtual void Slot65(); virtual void UpdateUpwardPass(); virtual void GetMultiBoundRoom();
    virtual bool QPointWithin(const NiPoint3& arPoint);       // slot 68
    virtual int CheckBound(const NiBound& arBound);           // slot 70 (overload group laid out backwards)
    virtual int CheckBound(const BSMultiBound& arBound);      // slot 69

    unsigned char pad_140[0x10];
};

class BSMultiBoundRoom : public BSMultiBoundNode
{
public:
    NiTPointerList<BSPortal*> kPortalList;                              // 0x150
    unsigned char pad_168[0x30];
    BSTArray<BSLight*, BSTArrayHeapAllocator> kLights;                  // 0x198
};

class BSPortalSharedNode : public NiNode
{
public:
    BSTArray<BSLight*, BSTArrayHeapAllocator> kLights;                  // 0x140
    BSPortal* pPortal;                                                  // 0x158
};

class BSPortal : public NiRefObject
{
public:
    unsigned char pad_010[0x120];
    BSMultiBoundRoom* pMultiBoundRoom[2];                               // 0x130
    NiPointer<BSPortalSharedNode> spSharedGeometry;                     // 0x140
};

class BSPortalGraph : public NiRefObject
{
public:
    bool IsCompatibleEntry(BSPortalGraphEntry* apEntry);
    unsigned int GetAlwaysRenderArrayCount() const;
    NiAVObject* GetAlwaysRenderAt(unsigned int auiIndex) const;

    unsigned char pad_010[0x30];
    BSTArray<NiPointer<BSMultiBoundRoom>, BSTArrayHeapAllocator> lMultiBoundRoomList;   // 0x40
    BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator> m_kAlwaysRenderChildren;     // 0x58
    NiPointer<NiNode> spPortalNodeRoot;                                                 // 0x70
    BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator> kAttachAlwaysRenderQueue;    // 0x78
    BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator> kDetachAlwaysRenderQueue;    // 0x90
    BSTArray<NiPointer<NiNode>, BSTArrayHeapAllocator> kUnboundNodes;                   // 0xa8
    unsigned int uiWorldID;                                                             // 0xc0
};

class BSPortalGraphEntry : public NiRefObject
{
public:
    BSPortalGraphEntry();

    BSMultiBoundRoom* QRoomRoot() const { return spMultiBoundRoomRoot; }
    void SetRoomRoot(BSMultiBoundRoom* apRoom);
    void ResetRoomAccumList();
    void ClearVisibility();
    void SetPortalGraph(BSPortalGraph* apPortalGraph);

    BSCompoundFrustum* GetVisibility(const void* apKey) const { return GetVisibilityFromMap(apKey); }
    void SetVisibility(void* apKey, BSCompoundFrustum* apFrustum) { AddVisibilityToMap(apKey, apFrustum); }

    void* operator new(size_t auiSize) { return MemoryManager::Instance().Allocate(auiSize, 0, false); }

    BSPortalGraph* pPortalGraph;                                                        // 0x10
    BSTArray<NiPointer<BSMultiBoundRoom>, BSTArrayHeapAllocator> lMultiBoundRoomAccumList;   // 0x18
    NiPointer<BSMultiBoundRoom> spMultiBoundRoomRoot;                                   // 0x30
    unsigned char pad_038[0x100];
    bool bVisibleUnboundSpace;                                                          // 0x138
    bool bEnableAccumulation;                                                           // 0x139
    unsigned int kRootVisibilityType;                                                   // 0x13c
    unsigned int uiWorldID;                                                             // 0x140

protected:
    BSCompoundFrustum* GetVisibilityFromMap(const void* apKey) const;
    void AddVisibilityToMap(void* apKey, BSCompoundFrustum* apFrustum);
};

class NiCullingProcess
{
public:
    virtual const NiRTTI* GetRTTI() const;   // slot 0

    void SetCamera(NiCamera* apCamera) { m_pkCamera = apCamera; }

    bool m_bUseVirtualAppend;          // 0x08
    NiVisibleArray* m_pkVisibleSet;    // 0x10
    NiCamera* m_pkCamera;              // 0x18
    NiFrustum m_kFrustum;              // 0x20
    NiFrustumPlanes m_kPlanes;         // 0x3c
    NiFrustumPlanes kCustomCullPlanes; // 0xac
    unsigned char pad_11c[0x4];
};

class BSCullingProcess : public NiCullingProcess
{
public:
    BSPortalGraphEntry* QPortalGraphEntry() const { return pPortalGraphEntry; }

    unsigned char pad_120[0x30];
    BSPortalGraphEntry* pPortalGraphEntry;   // 0x150
    unsigned char pad_158[0x48];
};

class BSParabolicCullingProcess : public BSCullingProcess
{
public:
    BSParabolicCullingProcess(NiVisibleArray* apVisibleSet);
    void SetCamera(NiCamera* apCamera, float afRadius, bool abActiveOnly);

    void* operator new(size_t auiSize) { return MemoryManager::Instance().Allocate(auiSize, 0, false); }

    unsigned char pad_1a0[0x40];
};

class BSLight : public NiRefObject
{
public:
    enum eShape
    {
        BSL_SHAPE_CONE = 6
    };

    virtual void SetLight(NiLight* apLight);   // slot 2
    virtual bool GetIsShadowLight();           // slot 3

    void AddLightToRoomAndPortals(BSPortalGraphEntry* apEntry, BSMultiBoundRoom* apRoom, bool abActiveOnly);
    void RemoveLightFromRoomAndPortals(BSPortalGraphEntry* apEntry, BSMultiBoundRoom* apRoom);
    void CreateConeGeometry();

    NiPointer<BSGeometry> QRenderGeometry() const { return spGeometry; }

    unsigned char pad_010[0xa8];
    NiPointer<NiLight> spLight;                                        // 0xb8
    unsigned char pad_0c0[0x30];
    BSTArray<BSMultiBoundNode*, BSTArrayHeapAllocator> kMultiboundRooms;   // 0xf0
    BSTArray<BSPortal*, BSTArrayHeapAllocator> kPortals;               // 0x108
    BSTArray<NiNode*, BSTArrayHeapAllocator> kProcessedNodes;          // 0x120
    BSPortalGraph* pPortalGraph;                                       // 0x138
    BSCullingProcess* pCullingProcess;                                 // 0x140
    NiPointer<BSGeometry> spGeometry;                                  // 0x148
    NiPointer<NiCamera> spCamera;                                      // 0x150
    unsigned char pad_158[0x18];
    bool bPointLight;                                                  // 0x170
    bool bAmbientLight;                                                // 0x171
    bool bDynamicLight;                                                // 0x172
    bool bPortalStrict;                                                // 0x173
    unsigned char pad_174[0xc];
    eShape kShape;                                                     // 0x180
};

class ShadowSceneNode : public NiNode
{
public:
    void UpdateRoomAndPortalVisibility(BSMultiBoundRoom* apRoom, BSCullingProcess* apCullingProcess, const NiFrustumPlanes& arPlanes, bool abActiveOnly, bool abNotShadowLight);
    BSCompoundFrustum* BuildSharedCompoundFrustum(BSCullingProcess* apCullingProcess, BSPortal* apPortal);

    BSPortalGraph* QPortalGraph() const { return pBSPortalGraph; }

    unsigned char pad_140[0xf8];
    BSPortalGraph* pBSPortalGraph;   // 0x238
};

inline void* AllocateCamera(size_t auiSize) { return MemoryManager::Instance().Allocate(auiSize, 0x10, true); }

namespace
{

// @f4-second-body 0x142814010
void AddToAccumArray(BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator>* apAccumA, NiAVObject* apObject, BSLight* apSSLight, BSCullingProcess* apCullingProcess, bool abActiveOnly)
{
    apAccumA->Add(apObject);
}

// src: PC_PDB_2019 0x142814ee0 (`anonymous namespace'::UpdateQueuedLightHelper<&`anonymous namespace'::AddToAccumArray>)
void UpdateQueuedLightHelper(ShadowSceneNode* apSSNode, BSLight* apSSLight, BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator>* apAccumA, bool abActiveOnly)
{
    bool bPortalStrict = apSSLight->bPortalStrict;
    BSCullingProcess* pCullingProcess = apSSLight->pCullingProcess;
    NiCamera* pCamera;

    if (!pCullingProcess)
    {
        AutoMemContext kContext(MC_RENDER_ACCUMULATOR);
        BSParabolicCullingProcess* pParabolicProcess = new BSParabolicCullingProcess(0);
        pCullingProcess = pParabolicProcess;
        BSPortalGraphEntry* pPortalGraphEntry = new BSPortalGraphEntry;
        void* pCameraMemory = AllocateCamera(sizeof(NiCamera));
        pCamera = pCameraMemory ? new (pCameraMemory) NiCamera : 0;
        pCamera->m_kWorld.m_Translate = apSSLight->spLight->m_kWorld.m_Translate;
        pParabolicProcess->SetCamera(pCamera, apSSLight->spLight->m_kSpec.r, true);
        pParabolicProcess->pPortalGraphEntry = pPortalGraphEntry;
        apSSLight->pCullingProcess = pParabolicProcess;
    }
    else
    {
        pCamera = pCullingProcess->m_pkCamera;
        pCamera->m_kWorld.m_Translate = apSSLight->spLight->m_kWorld.m_Translate;
        if (pCullingProcess->GetRTTI() == &BSParabolicCullingProcess_ms_RTTI)
            static_cast<BSParabolicCullingProcess*>(pCullingProcess)->SetCamera(pCamera, apSSLight->spLight->m_kSpec.r, false);
        else
            pCullingProcess->SetCamera(pCamera);
    }

    unsigned int i = 0;
    BSPortalGraph* pPortalGraph = apSSNode->pBSPortalGraph;
    if (pPortalGraph && pPortalGraph->lMultiBoundRoomList.size > 0)
    {
        pCamera->m_kWorld.m_Translate = apSSLight->spLight->m_kWorld.m_Translate;
        pCamera->m_kWorld.m_Rotate = apSSLight->spLight->m_kWorld.m_Rotate;
        pCullingProcess->pPortalGraphEntry->ResetRoomAccumList();
        pCullingProcess->pPortalGraphEntry->ClearVisibility();

        if (bPortalStrict)
        {
            NiPointer<BSMultiBoundRoom> spRoom = pCullingProcess->pPortalGraphEntry->QRoomRoot();
            if (!BSShaderManager_St->QPortalGraph()->IsCompatibleEntry(pCullingProcess->QPortalGraphEntry()))
            {
                spRoom = 0;
                pCullingProcess->pPortalGraphEntry->SetPortalGraph(BSShaderManager_St->pBSPortalGraph);
                pCullingProcess->pPortalGraphEntry->uiWorldID = BSShaderManager_St->pBSPortalGraph->uiWorldID;
            }

            NiPoint3 kcamerapos;
            kcamerapos.x = pCamera->m_kViewFrustum.m_fNear * pCamera->m_kWorld.m_Rotate.m_pEntry[0].v.x + pCamera->m_kWorld.m_Translate.x;
            kcamerapos.y = pCamera->m_kViewFrustum.m_fNear * pCamera->m_kWorld.m_Rotate.m_pEntry[0].v.y + pCamera->m_kWorld.m_Translate.y;
            kcamerapos.z = pCamera->m_kViewFrustum.m_fNear * pCamera->m_kWorld.m_Rotate.m_pEntry[0].v.z + pCamera->m_kWorld.m_Translate.z;

            if (spRoom)
            {
                if (!spRoom->QPointWithin(kcamerapos))
                    spRoom = 0;
                else
                    apSSNode->UpdateRoomAndPortalVisibility(spRoom, pCullingProcess, pCullingProcess->m_kPlanes, true, !apSSLight->GetIsShadowLight());
            }

            const BSTArray<NiPointer<BSMultiBoundRoom>, BSTArrayHeapAllocator>& kRoomList = apSSNode->pBSPortalGraph->lMultiBoundRoomList;
            if (kRoomList.size > 0)
            {
                for (const NiPointer<BSMultiBoundRoom>& spIterRoom : kRoomList)
                {
                    if (spIterRoom && spIterRoom != spRoom && spIterRoom->QPointWithin(kcamerapos))
                    {
                        apSSNode->UpdateRoomAndPortalVisibility(spIterRoom, pCullingProcess, pCullingProcess->m_kPlanes, true, !apSSLight->GetIsShadowLight());
                        if (!spRoom)
                            spRoom = spIterRoom;
                    }
                }
            }

            if (!spRoom)
                apSSNode->UpdateRoomAndPortalVisibility(0, pCullingProcess, pCullingProcess->m_kPlanes, true, !apSSLight->GetIsShadowLight());

            pCullingProcess->pPortalGraphEntry->SetRoomRoot(spRoom);

            for (const NiPointer<BSMultiBoundRoom>& spIterRoom : kRoomList)
            {
                if (spIterRoom && !pCullingProcess->pPortalGraphEntry->GetVisibility(spIterRoom))
                    apSSLight->RemoveLightFromRoomAndPortals(pCullingProcess->pPortalGraphEntry, spIterRoom);
            }
        }
        else
        {
            pCullingProcess->pPortalGraphEntry->bVisibleUnboundSpace = true;
            pCullingProcess->pPortalGraphEntry->SetPortalGraph(apSSNode->pBSPortalGraph);

            NiBound klightbound;
            if (apSSLight->kShape == BSLight::BSL_SHAPE_CONE)
            {
                if (!apSSLight->QRenderGeometry())
                    apSSLight->CreateConeGeometry();
                klightbound = apSSLight->QRenderGeometry()->kModelBound;
                klightbound.SetCenter(apSSLight->spLight->m_kWorld * klightbound.GetCenter());
            }
            else
            {
                klightbound.SetCenterAndRadius(apSSLight->spLight->m_kWorld.m_Translate, apSSLight->spLight->m_kSpec.r);
            }

            const BSTArray<NiPointer<BSMultiBoundRoom>, BSTArrayHeapAllocator>& kRoomList = apSSNode->pBSPortalGraph->lMultiBoundRoomList;
            for (const NiPointer<BSMultiBoundRoom>& spIterRoom : kRoomList)
            {
                if (spIterRoom)
                {
                    if (spIterRoom->CheckBound(klightbound))
                        apSSLight->AddLightToRoomAndPortals(pCullingProcess->pPortalGraphEntry, spIterRoom, true);
                    else
                        apSSLight->RemoveLightFromRoomAndPortals(pCullingProcess->pPortalGraphEntry, spIterRoom);
                }
            }
        }

        apSSLight->kProcessedNodes.Clear();

        const BSTArray<NiPointer<BSMultiBoundRoom>, BSTArrayHeapAllocator>& kAccumList = pCullingProcess->pPortalGraphEntry->lMultiBoundRoomAccumList;
        for (const NiPointer<BSMultiBoundRoom>& spRoom : kAccumList)
        {
            if (!spRoom)
                continue;

            if (Find(apSSLight->kMultiboundRooms, spRoom) == 0xFFFFFFFF)
                apSSLight->kMultiboundRooms.Add(spRoom);
            if (Find(spRoom->kLights, apSSLight) == 0xFFFFFFFF)
                spRoom->kLights.Add(apSSLight);
            apAccumA->Add(spRoom);

            NiTListIterator kPos = spRoom->kPortalList.GetHeadPos();
            while (kPos)
            {
                BSPortal* pPortal = spRoom->kPortalList.GetNext(kPos);
                if (!pPortal)
                    continue;

                if (Find(pPortal->spSharedGeometry->kLights, apSSLight) == 0xFFFFFFFF)
                    pPortal->spSharedGeometry->kLights.Add(apSSLight);
                if (Find(apSSLight->kPortals, pPortal) == 0xFFFFFFFF)
                    apSSLight->kPortals.Add(pPortal);
                BSPortalSharedNode* pSharedNode = pPortal->spSharedGeometry;
                if (Find(*apAccumA, pSharedNode) == 0xFFFFFFFF)
                    apAccumA->Add(pSharedNode);

                BSCompoundFrustum* pFrustum = BSShaderManager_St->BuildSharedCompoundFrustum(pCullingProcess, pPortal);
                if (pFrustum)
                    pCullingProcess->pPortalGraphEntry->SetVisibility(pPortal->spSharedGeometry, pFrustum);
            }
        }

        BSPortalGraphEntry* pPortalGraphEntry = pCullingProcess->pPortalGraphEntry;
        if (pPortalGraphEntry->bVisibleUnboundSpace)
        {
            BSPortalGraph* pEntryGraph = pPortalGraphEntry->pPortalGraph;
            if (pEntryGraph)
            {
                unsigned int uiCount = pEntryGraph->kUnboundNodes.size;
                if (uiCount >= 1)
                {
                    for (unsigned int j = 0; j < uiCount; ++j)
                        AddToAccumArray(apAccumA, pEntryGraph->kUnboundNodes[j], apSSLight, pCullingProcess, abActiveOnly);
                }
            }

            NiAVObject* pChild6 = apSSNode->GetAtChecked(6);
            if (pChild6)
            {
                NiNode* pNode6 = pChild6->IsNode();
                if (pNode6)
                    AddToAccumArray(apAccumA, pNode6, apSSLight, pCullingProcess, abActiveOnly);
            }
        }

        for (unsigned int j = 0; j < apSSNode->pBSPortalGraph->GetAlwaysRenderArrayCount(); ++j)
        {
            NiAVObject* pObject = apSSNode->pBSPortalGraph->GetAlwaysRenderAt(j);
            if (pObject)
                apAccumA->Add(pObject);
        }
    }
    else
    {
        apAccumA->Clear();

        if (apSSNode != BSShaderManager_St)
        {
            for (; i < apSSNode->m_kChildren.GetSize(); ++i)
            {
                NiAVObject* pChild = apSSNode->m_kChildren.GetAt(i);
                if (pChild)
                {
                    NiNode* pNode = pChild->IsNode();
                    if (pNode)
                        AddToAccumArray(apAccumA, pNode, apSSLight, pCullingProcess, abActiveOnly);
                }
            }
        }
        else
        {
            NiAVObject* pChild3 = apSSNode->GetAtChecked(3);
            NiNode* pNode = pChild3 ? pChild3->IsNode() : 0;
            AddToAccumArray(apAccumA, pNode, apSSLight, pCullingProcess, abActiveOnly);

            NiAVObject* pChild6 = apSSNode->GetAtChecked(6);
            if (pChild6)
            {
                NiNode* pNode6 = pChild6->IsNode();
                if (pNode6)
                    AddToAccumArray(apAccumA, pNode6, apSSLight, 0, abActiveOnly);
            }
        }

        if (apSSNode->pBSPortalGraph)
        {
            for (unsigned int j = 0; j < apSSNode->pBSPortalGraph->GetAlwaysRenderArrayCount(); ++j)
            {
                NiAVObject* pObject = apSSNode->pBSPortalGraph->GetAlwaysRenderAt(j);
                if (pObject && !pObject->m_pkParent)
                    AddToAccumArray(apAccumA, pObject, apSSLight, pCullingProcess, abActiveOnly);
            }
        }
    }
}

}
