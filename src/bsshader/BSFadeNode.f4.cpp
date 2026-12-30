// Functions of bsshader/BSFadeNode in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiRefObject.h"
#include "NiBound.h"
#include "BSTArray.h"
#include "BSFixedString.h"
#include "NiPoint3.h"
#include <intrin.h>
#include <emmintrin.h>
#include "MemoryManager.h"
#include <new>
#include "Setting.h"
#include "BSTAlignedHeapArrayAllocatorBase.h"
#include "shared/BSTAtomicValue.h"
#include "types/BSMultiBoundNode.h"
#include "types/BSGeometry.h"
#include "types/BSDynamicTriShape.h"
#include "types/BSSegmentedTriShape.h"
#include "types/BSSubIndexTriShape.h"
#include "types/BSLines.h"
#include "types/BSLight.h"
#include "types/NiTimeController.h"
#include "types/NiExtraDataContainer.h"
#include "types/BSMultiIndexTriShape.h"
#include "types/BSTriShape.h"
#include "types/NiAlphaProperty.h"
#include "types/NiSwitchNode.h"

// @f4 0x1427d04c0  bsshader/BSFadeNode.cpp:125
namespace ns_BSFadeNode_ctor {
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

template <class T>
class BSTArray
{
public:
    BSTArray()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};


void BSTAlignedHeapArrayAllocatorBase_ctor(BSTAlignedHeapArrayAllocatorBase* allocator);

template <class T>
class BSTAlignedArray
{
public:
    BSTAlignedArray()
    {
        BSTAlignedHeapArrayAllocatorBase_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }

    BSTAlignedHeapArrayAllocatorBase allocator;
    BSTArrayBase base;
};

struct BSShaderPropertyLightData
{
    BSShaderPropertyLightData() : iShadowAccumFlags(-1), uiLightListFence(0), uiShadowLightCount(0) {}

    int iShadowAccumFlags;
    unsigned int uiLightListFence;
    unsigned int uiShadowLightCount;
    BSTArray<void*> LightListA;
};

class NiNode
{
public:
    NiNode(unsigned int uiNumChildren);
    virtual ~NiNode();

    char nodeState[0x138];
};

// The shared symbol map binds the settings reset called at the end of this constructor under this name.
struct Settings;
void ResetSettingsDefaults(Settings* settings);

class BSFadeNode : public NiNode
{
public:
    struct FlattenedGeometryData;

    BSFadeNode();
    virtual ~BSFadeNode();

    BSShaderPropertyLightData kLightData;
    BSTArray<FlattenedGeometryData> kGeomArray;
    BSTAlignedArray<NiBound> MergedGeomBounds;
    float fNearDistSqr;
    float fFarDistSqr;
    float fCurrentFade;
    float fCurrentDecalFade;
    float fBoundRadius;
    float fTimeSinceUpdate;
    int iFrameCounter;
    float fPreviousMaxA;
    float fCurrentShaderLODLevel;
    float fPreviousShaderLODLevel;
};

// src: PC_PDB_2019 0x1427d04c0
BSFadeNode::BSFadeNode() : NiNode(0)
{
    ResetSettingsDefaults(reinterpret_cast<Settings*>(this));
}
}   // namespace ns_BSFadeNode_ctor

// @f4 0x1427d0560  bsshader/BSFadeNode.cpp:134
namespace ns_BSFadeNode_ctor_NiNode {
class NiNode;
class BSFadeNode;
class NiAVObject;
class NiObjectNET;
class NiTimeController;
class NiControllerManager;
class NiCollisionObject;
class NiAVObjectPalette;
class NiSwitchNode;
class NiTriStrips;
class NiGeometry;
class NiTriBasedGeom;
class NiTriShape;
class NiParticles;
class NiParticleSystem;
class NiLight;
class bhkNiCollisionObject;
class bhkBlendCollisionObject;
class bhkRigidBody;
class bhkLimitedHingeConstraint;
class bhkNPCollisionObject;
class NiCloningProcess;
class NiStream;
class NiObjectGroup;
class NiUpdateData;
class PerformOpFunc;
class NiCullingProcess;
class NiExtraDataContainer;

// src: PC_PDB_2019 NiRTTI
struct NiRTTI
{
    const char *m_pcName;
    const NiRTTI *m_pkBaseRTTI;
};


// src: PC_PDB_2019 NiPointer<NiNode>
template <class T> class NiPointer
{
  public:
    NiPointer() : m_pObject(nullptr)
    {
    }
    NiPointer(T *object) : m_pObject(object)
    {
        if (object)
            object->IncRefCount();
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer &operator=(T *object)
    {
        T *old = m_pObject;
        if (old != object)
        {
            if (object)
                object->IncRefCount();
            m_pObject = object;
            if (old)
                old->DecRefCount();
        }
        return *this;
    }
    T *operator->() const
    {
        return m_pObject;
    }
    T *get() const
    {
        return m_pObject;
    }
    T *m_pObject;
};

// src: PC_PDB_2019 NiObject
class NiObject : public NiRefObject
{
  public:
    virtual const NiRTTI *GetRTTI() const;
    virtual NiNode *IsNode();
    virtual const NiNode *IsNode() const;
    virtual NiSwitchNode *IsSwitchNode();
    virtual BSFadeNode *IsFadeNode();
    virtual BSMultiBoundNode *IsMultiBoundNode();
    virtual BSGeometry *IsGeometry();
    virtual NiTriStrips *IsTriStrips();
    virtual BSTriShape *IsTriShape();
    virtual BSDynamicTriShape *IsDynamicTriShape();
    virtual BSSegmentedTriShape *IsSegmentedTriShape();
    virtual BSSubIndexTriShape *IsSubIndexTriShape();
    virtual NiGeometry *IsNiGeometry();
    virtual NiTriBasedGeom *IsNiTriBasedGeom();
    virtual NiTriShape *IsNiTriShape();
    virtual NiParticles *IsParticlesGeom();
    virtual NiParticleSystem *IsParticleSystem();
    virtual BSLines *IsLinesGeom();
    virtual NiLight *IsLight();
    virtual bhkNiCollisionObject *IsBhkNiCollisionObject();
    virtual bhkBlendCollisionObject *IsBhkBlendCollisionObject();
    virtual bhkRigidBody *IsBhkRigidBody() const;
    virtual bhkLimitedHingeConstraint *IsBhkLimitedHingeConstraint();
    virtual bhkNPCollisionObject *IsbhkNPCollisionObject();
    virtual NiObject *CreateClone(NiCloningProcess &);
    virtual void LoadBinary(NiStream &);
    virtual void LinkObject(NiStream &);
    virtual bool RegisterStreamables(NiStream &);
    virtual void SaveBinary(NiStream &);
    virtual bool IsEqual(NiObject *);
    virtual void ProcessClone(NiCloningProcess &);
    virtual void PostLinkObject(NiStream &);
    virtual bool StreamCanSkip();
    virtual const NiRTTI *GetStreamableRTTI() const;
    virtual unsigned int GetBlockAllocationSize() const;
    virtual NiObjectGroup *GetGroup() const;
    virtual void SetGroup(NiObjectGroup *);
    virtual NiControllerManager *IsNiControllerManager();
    bool IsKindOf(const NiRTTI *type) const
    {
        for (const NiRTTI *current = GetRTTI(); current; current = current->m_pkBaseRTTI)
            if (current == type)
                return true;
        return false;
    }
};

namespace BSStringPool
{
struct Entry;
}
// src: PC_PDB_2019 NiObjectNET
class NiObjectNET : public NiObject
{
  public:
    void MoveExtraDataFrom(NiObjectNET &);
    BSFixedString m_kName;
    NiPointer<NiTimeController> m_spControllers;
    NiExtraDataContainer *pExtra;
};
extern void NiObjectNET_SetName(NiObjectNET *, const BSFixedString &);

// src: PC_PDB_2019 NiPoint4
class NiPoint4
{
  public:
    NiPoint4 &operator=(const NiPoint4 &point)
    {
        Set(point.m_pt[0], point.m_pt[1], point.m_pt[2], point.m_pt[3]);
        return *this;
    }
    void Set(float x, float y, float z, float w)
    {
        m_pt[0] = x;
        m_pt[1] = y;
        m_pt[2] = z;
        m_pt[3] = w;
    }
    float m_pt[4];
};
// src: PC_PDB_2019 NiMatrix3
class NiMatrix3
{
  public:
    NiPoint4 m_pEntry[3];
};
// src: PC_PDB_2019 NiTransform
class NiTransform
{
  public:
    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};
// src: PC_PDB_2019 NiTFlags<unsigned __int64,NiAVObject>
template <class T, class Owner> class NiTFlags
{
  public:
    bool GetBit(unsigned int bit) const
    {
        return ((Flags >> bit) & 1) != 0;
    }
    void SetBit(unsigned int bit, bool value)
    {
        if (value)
            Flags |= T(1) << bit;
        else
            Flags &= ~(T(1) << bit);
    }
    T Flags;
};

// src: PC_PDB_2019 NiCollisionObject
class NiCollisionObject : public NiObject
{
  public:
    virtual void SetSceneGraphObject(NiAVObject *);
    NiAVObject *m_pkSceneObject;
};

// src: PC_PDB_2019 NiAVObject
class NiAVObject : public NiObjectNET
{
  public:
    virtual ~NiAVObject();
    virtual void UpdateControllers(NiUpdateData &);
    virtual void PerformOp(PerformOpFunc &);
    virtual void AttachProperty(NiAlphaProperty *);
    virtual void SetMaterialNeedsUpdate(bool);
    virtual void SetDefaultMaterialNeedsUpdateFlag(bool);
    virtual void SetAppCulled(bool);
    virtual NiAVObject *GetObjectByName(const BSFixedString &);
    virtual void SetSelectiveUpdateFlags(bool &, bool, bool &);
    virtual void UpdateDownwardPass(NiUpdateData &, unsigned int);
    virtual void UpdateSelectedDownwardPass(NiUpdateData &, unsigned int);
    virtual void UpdateRigidDownwardPass(NiUpdateData &, unsigned int);
    virtual void UpdateWorldBound();
    virtual void UpdateWorldData(NiUpdateData *);
    virtual void UpdateTransformAndBounds(NiUpdateData &);
    virtual void UpdateTransforms(NiUpdateData &);
    virtual void PreAttachUpdate(NiNode *, NiUpdateData &);
    virtual void PostAttachUpdate();
    virtual void OnVisible(NiCullingProcess &);
    void SetCollisionObject(NiCollisionObject *object)
    {
        m_spCollisionObject = object;
        if (m_spCollisionObject.get() && m_spCollisionObject->m_pkSceneObject != this)
            m_spCollisionObject->SetSceneGraphObject(this);
    }
    NiNode *m_pkParent;
    NiTransform m_kLocal;
    NiTransform m_kWorld;
    NiBound m_kWorldBound;
    NiTransform m_kPreviousWorld;
    NiPointer<NiCollisionObject> m_spCollisionObject;
    NiTFlags<unsigned __int64, NiAVObject> m_uFlags;
    unsigned __int64 uiUserData;
    float fFadeAmount;
    unsigned char eMultType, cMeshLODFadingLevel, ucCurrentMeshLODLevel, ucPreviousMeshLODLevel;
};

// src: PC_PDB_2019 NiTimeController
class NiTimeController : public NiObject
{
  public:
    virtual void Start(float);
    virtual void Stop();
    virtual void Update(NiUpdateData &);
    virtual void SetTarget(NiObjectNET *);
    NiTFlags<unsigned short, NiTimeController> m_uFlags;
    float m_fFrequency, m_fPhase, m_fLoKeyTime, m_fHiKeyTime;
    float m_fStartTime, m_fLastTime, m_fWeightedLastTime, m_fScaledTime;
    NiObjectNET *m_pkTarget;
    NiPointer<NiTimeController> m_spNext;
};

// src: PC_PDB_2019 NiAVObjectPalette
class NiAVObjectPalette : public NiObject
{
  public:
    virtual NiAVObject *GetAVObject(const BSFixedString &) = 0;
    virtual void SetAVObject(const BSFixedString &, NiAVObject *) = 0;
    virtual void ResetAndFillFromScenegraph();
};
// src: PC_PDB_2019 0x141bc2a90
class NiDefaultAVObjectPalette : public NiAVObjectPalette
{
  public:
    virtual void SetScene(NiAVObject *);
};
// src: PC_PDB_2019 NiControllerManager
class NiControllerManager : public NiTimeController
{
  public:
    NiAVObjectPalette *GetObjectPalette() const
    {
        // The unshared manager layout places m_spObjectPalette at 0xc0.
        return reinterpret_cast<const NiPointer<NiAVObjectPalette> *>(reinterpret_cast<const char *>(this) + 0xc0)
            ->get();
    }
};

// src: PC_PDB_2019 NiTArray<NiPointer<NiAVObject>,NiTNewInterface<NiPointer<NiAVObject> > >
template <class T> class NiTNewInterface;
template <class T, class Allocator> class NiTArray
{
  public:
    virtual ~NiTArray();
    T *m_pBase;
    unsigned short m_usMaxSize, m_usSize, m_usESize, m_usGrowBy;
};
template <class T> class NiTObjectArray : public NiTArray<T, NiTNewInterface<T>>
{
};

class MemoryManager
{
  public:
    void *Allocate(size_t, unsigned int, bool);

  protected:
    friend class NiNode;
    static void UpdateInitState(char *, unsigned int *);
};
extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned int MemoryManager_Instance_uiinitFence;
// src: PC_PDB_2019 NiNode
class NiNode : public NiAVObject
{
  public:
    explicit NiNode(unsigned int);
    virtual ~NiNode();
    virtual void AttachChild(NiAVObject *, bool);
    virtual void InsertChildAt(unsigned int, NiAVObject *);
    virtual void DetachChild(NiAVObject *);
    virtual void DetachChild(NiAVObject *, NiPointer<NiAVObject> &);
    virtual void DetachChildAt(unsigned int);
    virtual void DetachChildAt(unsigned int, NiPointer<NiAVObject> &);
    virtual void SetAt(unsigned int, NiAVObject *);
    virtual void SetAt(unsigned int, NiAVObject *, NiPointer<NiAVObject> &);
    virtual void UpdateUpwardPass(NiUpdateData &);
    static void *operator new(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager::UpdateInitState(reinterpret_cast<char *>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Instance_cbuffer.Allocate(size, 16, true);
    }
    static void operator delete(void *);
    NiTObjectArray<NiPointer<NiAVObject>> m_kChildren;
    BSTAtomicValue<unsigned int> DirtyState;
    float fMeshLODFadeAmount;
};

// src: PC_PDB_2019 BSTAlignedHeapArrayAllocatorBase
class BSTAlignedHeapArrayAllocatorBase
{
  public:
    BSTAlignedHeapArrayAllocatorBase();
    void *pBuffer;
    unsigned int iAllocSize;
};
// src: PC_PDB_2019 BSTAlignedHeapArrayAllocator<16>::Allocator
template <int Alignment> class BSTAlignedHeapArrayAllocator
{
  public:
    // The empty aligned allocator uses its base representation here.
    typedef BSTAlignedHeapArrayAllocatorBase Allocator;
};
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator *);
extern void BSTArrayBase_ctor(BSTArrayBase *);
inline void ConstructArrayAllocator(BSTArrayHeapAllocator *allocator)
{
    BSTArrayHeapAllocator_ctor(allocator);
}
inline void ConstructArrayAllocator(BSTAlignedHeapArrayAllocatorBase *)
{
}
template <class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase
{
  public:
    BSTArray()
    {
        ConstructArrayAllocator(static_cast<Allocator *>(this));
        // The count base follows the allocator in this unshared array template.
        BSTArrayBase_ctor(reinterpret_cast<BSTArrayBase *>(reinterpret_cast<char *>(this) + sizeof(Allocator)));
    }
    ~BSTArray();
};
// src: PC_PDB_2019 BSShaderPropertyLightData
class BSShaderPropertyLightData
{
  public:
    BSShaderPropertyLightData() : uiLightListFence(~0u), uiShadowAccumFlags(0), uiLightListChanged(0)
    {
    }
    unsigned int uiLightListFence, uiShadowAccumFlags, uiLightListChanged;
    BSTArray<BSLight *, BSTArrayHeapAllocator> lLightList;
};

// src: PC_PDB_2019 BSFadeNode
class BSFadeNode : public NiNode
{
  public:
    BSFadeNode(NiNode *apNode);
    virtual ~BSFadeNode();
    void Init();
    class FlattenedGeometryData
    {
      public:
        NiBound kBound;
        NiPointer<BSGeometry> spGeometry;
        unsigned int uiFlags;
    };
    BSShaderPropertyLightData kLightData;
    BSTArray<FlattenedGeometryData, BSTArrayHeapAllocator> kGeomArray;
    BSTArray<NiBound, BSTAlignedHeapArrayAllocator<16>::Allocator> MergedGeomBounds;
    float fNearDistSqr, fFarDistSqr, fCurrentFade, fCurrentDecalFade;
    float fBoundRadius, fTimeSinceUpdate;
    int iFrameCounter;
    float fPreviousMaxA, fCurrentShaderLODLevel, fPreviousShaderLODLevel;
};
namespace BSNiNodeUtils
{
void ReparentSkinInstances(NiNode *, NiNode *);
}
extern const NiRTTI NiBillboardNode_ms_RTTI, BSMasterParticleSystem_ms_RTTI, BSMultiBoundNode_ms_RTTI, NiDefaultAVObjectPalette_ms_RTTI;
extern BSFixedString *BSFadeNode_pFadeNodeAnimName;

static_assert(sizeof(NiRefObject) == 16, "NiRefObject");
static_assert(sizeof(NiObjectNET) == 40, "NiObjectNET");
static_assert(sizeof(NiTransform) == 64, "NiTransform");
static_assert(sizeof(NiAVObject) == 288, "NiAVObject");
static_assert(sizeof(NiTimeController) == 72, "NiTimeController");
static_assert(offsetof(NiTimeController, m_spNext) == 64, "controller next");
static_assert(sizeof(NiNode) == 320, "NiNode");
static_assert(sizeof(BSShaderPropertyLightData) == 40, "light data");
static_assert(sizeof(BSFadeNode::FlattenedGeometryData) == 32, "geometry data");
static_assert(sizeof(BSFadeNode) == 448, "BSFadeNode");

// src: PC_PDB_2019 0x1427d0560
BSFadeNode::BSFadeNode(NiNode *apNode) : NiNode(0)
{
    NiNode *originalNode = apNode;
    NiPointer<NiNode> shell;
    NiObjectNET_SetName(this, apNode->m_kName);
    m_uFlags.SetBit(10, apNode->m_uFlags.GetBit(10));
    m_uFlags.SetBit(12, apNode->m_uFlags.GetBit(12));
    if (apNode->IsKindOf(&NiBillboardNode_ms_RTTI) || apNode->GetRTTI() == &BSMasterParticleSystem_ms_RTTI || apNode->IsKindOf(&BSMultiBoundNode_ms_RTTI))
    {
        NiNode *child = apNode;
        shell = new NiNode(0);
        apNode = shell.get();
        apNode->AttachChild(child, true);
        NiObjectNET_SetName(child, *BSFadeNode_pFadeNodeAnimName);
    }
    else
    {
        NiTimeController *lastManager = nullptr;
        for (NiTimeController *controller = apNode->m_spControllers.get(); controller;)
        {
            NiTimeController *next = controller->m_spNext.get();
            NiControllerManager *manager = controller->IsNiControllerManager();
            if (manager)
            {
                lastManager = controller;
                NiAVObjectPalette *palette = manager->GetObjectPalette();
                if (palette)
                {
                    NiDefaultAVObjectPalette *defaultPalette =
                        palette->IsKindOf(&NiDefaultAVObjectPalette_ms_RTTI) ? static_cast<NiDefaultAVObjectPalette *>(palette) : nullptr;
                    if (defaultPalette)
                        defaultPalette->SetScene(this);
                }
            }
            else
                controller->SetTarget(this);
            controller = next;
        }
        if (lastManager)
            lastManager->NiTimeController::SetTarget(this);
        SetCollisionObject(apNode->m_spCollisionObject.get());
        apNode->SetCollisionObject(nullptr);
    }
    for (unsigned int i = 0; i < apNode->m_kChildren.m_usSize; ++i)
    {
        NiAVObject *child = apNode->m_kChildren.m_pBase[i].get();
        if (child)
        {
            NiNode::AttachChild(child, true);
            if (child->IsGeometry() || child->IsNiGeometry())
                child->m_uFlags.SetBit(10, m_uFlags.GetBit(10));
        }
    }
    BSNiNodeUtils::ReparentSkinInstances(this, this);
    m_kLocal.m_Translate = apNode->m_kLocal.m_Translate;
    m_kLocal.m_Rotate = apNode->m_kLocal.m_Rotate;
    // Clear the sign in single precision, preserving all magnitude bits.
    _mm_store_ss(&m_kLocal.m_fScale,
                 _mm_and_ps(_mm_load_ss(&apNode->m_kLocal.m_fScale), _mm_castsi128_ps(_mm_set1_epi32(0x7fffffff))));
    MoveExtraDataFrom(*originalNode);
    Init();
}
}   // namespace ns_BSFadeNode_ctor_NiNode

// @f4 0x1427d1f80  bsshader/BSFadeNode.cpp:288
namespace ns_BSFadeNode_InitSDM {
// src: PC_PDB_2019 0x1427d1f80

extern __declspec(thread) uint32_t etMemContextS;

extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(char* apBuffer, unsigned int* apInitFence);

inline MemoryManager& GetMemoryManager() {
    if (MemoryManager_Instance_uiinitFence != 2) MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
}


template <class T>
class NiPointer {
public:
    NiPointer& operator=(T* apObject) {
        if (m_pObject != apObject) {
            T* pOld = m_pObject;
            if (apObject) apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld) pOld->DecRefCount();
        }
        return *this;
    }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

class NiObjectNET : public NiRefObject {
protected:
    NiObjectNET();

    void* m_kName;          // +0x10
    NiTimeController* m_spControllers;  // +0x18
    NiExtraDataContainer* m_ppkExtra;       // +0x20
};

class NiAlphaProperty : public NiObjectNET {
public:
    static void* operator new(size_t auiSize) { return GetMemoryManager().Allocate(auiSize, 0, false); }
    static void operator delete(void* apMem) { GetMemoryManager().Deallocate(apMem, false); }

    NiAlphaProperty() : m_uFlags(0xEC) {
        m_ucAlphaTestRef = 0;
    }
    virtual ~NiAlphaProperty();

    void SetAlphaBlending(bool abAlpha) {
        if (abAlpha) m_uFlags.v |= 1;
        else m_uFlags.v &= ~1;
    }

    struct Flags { Flags(uint16_t auiFlags) : v(auiFlags) {} uint16_t v; };
    Flags m_uFlags;         // +0x28
    uint8_t m_ucAlphaTestRef;  // +0x2a
};

class BSFixedString {
public:
    static void* operator new(size_t auiSize) { return GetMemoryManager().Allocate(auiSize, 0, false); }
    static void operator delete(void* apMem) { GetMemoryManager().Deallocate(apMem, false); }

    BSFixedString(const char* apString);
    ~BSFixedString();

    void* pData;
};

class BSFadeNode : public NiRefObject {
public:
    static void* operator new(size_t auiSize) { return GetMemoryManager().Allocate(auiSize, 0x10, true); }
    static void operator delete(void* apMem) { GetMemoryManager().Deallocate(apMem, true); }

    BSFadeNode();
    static void InitSDM();

    char pad10[0x108 - 0x10];
    uint64_t uiFlags;  // +0x108 (NiAVObject flags)
    char pad110[0x1a0 - 0x110];
    float fCurrentFade;       // +0x1a0
    float fCurrentDecalFade;  // +0x1a4
    char pad1a8[0x1c0 - 0x1a8];
};

extern NiPointer<NiAlphaProperty> BSFadeNode_spFadeAlpha;
extern BSFixedString* BSFadeNode_pFadeNodeAnimName;
extern NiPointer<BSFadeNode> BSFadeNode_spNullFadeNode;

struct MemoryContextScope {
    MemoryContextScope(uint32_t auiContext) {
        uiOldContext = etMemContextS;
        etMemContextS = auiContext;
    }
    ~MemoryContextScope() { etMemContextS = uiOldContext; }
    uint32_t uiOldContext;
};

void BSFadeNode::InitSDM() {
    MemoryContextScope kContext(0x18);

    BSFadeNode_spFadeAlpha = new NiAlphaProperty;
    BSFadeNode_spFadeAlpha->SetAlphaBlending(true);

    BSFadeNode_pFadeNodeAnimName = new BSFixedString("FadeNode Anim");

    BSFadeNode_spNullFadeNode = new BSFadeNode;
    BSFadeNode* pFadeNode = BSFadeNode_spNullFadeNode.m_pObject;
    pFadeNode->uiFlags |= 0x8000;
    pFadeNode->fCurrentFade = 1.0f;
    BSFadeNode_spNullFadeNode->fCurrentFade = 1.0f;
    BSFadeNode_spNullFadeNode->fCurrentDecalFade = 1.0f;
}
}   // namespace ns_BSFadeNode_InitSDM

// @f4 0x1427d3340  bsshader/BSFadeNode.cpp:1425
namespace ns_DoBuildGeomArray_Recurse {
class NiAVObject;
class NiNode;
class BSGeometry;
class BSFadeNode;
class BSShaderProperty;
struct ObjectMethods {
  void *destroy;
  void (*deleteThis)(NiAVObject *);
  const void *(*getRTTI)(NiAVObject *);
  void *typeTest;
  NiNode *(*asNode)(NiAVObject *);
  NiSwitchNode *(*asSwitch)(NiAVObject *);
  BSFadeNode *(*asFade)(NiAVObject *);
  void *moreTypeTests;
  BSGeometry *(*asGeometry)(NiAVObject *);
  void *geometryOperations[55];
  BSMultiIndexTriShape *(*asMultiIndex)(NiAVObject *);
};
struct NiPoint3 {
  float x, y, z;
  NiPoint3() {}
  NiPoint3 &operator=(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
  NiPoint3(const NiPoint3 &p) : x(p.x), y(p.y), z(p.z) {}
};
struct NiBound {
  NiPoint3 m_kCenter;
  union {
    float m_fRadius;
    int m_iRadiusAsInt;
  };
};
class NiAVObject {
public:
  ObjectMethods *methods;
  long refs;
  char transform[164];
  NiBound WorldBound;
  char controllers[72];
  unsigned __int64 flags;
};
class NiNode : public NiAVObject {
public:
  char nodeState[24];
  NiAVObject **children;
  unsigned short capacity, end;
};
class BSFadeNode : public NiNode {
public:
  struct FlattenedGeometryData;
};
class BSShaderProperty {
public:
  char propertyData[72];
  BSFadeNode *fadeNode;
};
class BSGeometry : public NiAVObject {
public:
  char geometryData[32];
  BSShaderProperty *spProperties[2];
};
extern void BSShaderProperty_ClearRenderPasses(BSShaderProperty *);
extern void BSMultiIndexTriShape_SetFadeNode(BSMultiIndexTriShape *, BSFadeNode *);
extern NiAVObject *NiSwitchNode_GetActiveChild(const NiSwitchNode *);
extern char BSOrderedNode_ms_RTTI;
extern __declspec(thread) unsigned etMemContextS;
struct MemoryContext {
  unsigned previous;
  MemoryContext(unsigned value) : previous(etMemContextS) {
    etMemContextS = value;
  }
  ~MemoryContext() { etMemContextS = previous; }
};
template <class T> struct NiPointer {
  T *ptr;
  explicit NiPointer(T *g) : ptr(g) {
    if (g)
      _InterlockedIncrement(&g->refs);
  }
  void attach(T *g) {
    if (g)
      _InterlockedIncrement(&g->refs);
    ptr = g;
  }
  NiPointer(const NiPointer &other) : ptr(other.ptr) { attach(other.ptr); }
  ~NiPointer() {
    if (ptr && !_InterlockedDecrement(&ptr->refs))
      ptr->methods->deleteThis(ptr);
  }
};
struct BSFadeNode::FlattenedGeometryData {
  NiBound bound;
  NiPointer<BSGeometry> geometry;
  unsigned flags;
  explicit FlattenedGeometryData(BSGeometry *g) : geometry(g), flags(0) {
    bound.m_kCenter = g->WorldBound.m_kCenter;
    bound.m_fRadius = g->WorldBound.m_fRadius;
  }
  void set(unsigned mask, bool value) {
    if (value)
      flags |= mask;
    else
      flags &= ~mask;
  }
};
typedef BSFadeNode::FlattenedGeometryData FlattenedGeometryData;
struct GeometryArray : BSTArrayHeapAllocator, BSTArrayBase {
  void append(const FlattenedGeometryData &value) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    unsigned i = AddUninitialized(allocator, capacity, sizeof(value));
    if (i != ~0u)
      new (static_cast<FlattenedGeometryData *>(data) + i)
          FlattenedGeometryData(value);
  }
};
class DoBuildGeomArray {
  BSFadeNode *pTopFadeNode;
  GeometryArray *pGeomArray;
  unsigned uiSize;
  bool bOpenGroupedAlpha, bFirstGroupedAlpha, bNoSortGrouped;

public:
  void Recurse(NiAVObject *, unsigned);
};
// src: PC_PDB_2019 0x1427d3340
void DoBuildGeomArray::Recurse(NiAVObject *apAVObject, unsigned aStates) {

  MemoryContext context(24);
  if (BSGeometry *geom = apAVObject->methods->asGeometry(apAVObject)) {
    geom->flags &= ~(1ull << 29);
    BSShaderProperty *prop = geom->spProperties[1];
    if (prop && prop->fadeNode != pTopFadeNode) {
      prop->fadeNode = pTopFadeNode;
      BSShaderProperty_ClearRenderPasses(prop);
    }
    if (BSMultiIndexTriShape *multi = geom->methods->asMultiIndex(geom))
      BSMultiIndexTriShape_SetFadeNode(multi, pTopFadeNode);
    FlattenedGeometryData kgd(geom);
    kgd.set(2, (geom->flags >> 11) & 1);
    kgd.set(1, ((aStates >> 1) | geom->flags) & 1);
    kgd.set(4, bFirstGroupedAlpha);
    bFirstGroupedAlpha = false;
    kgd.set(8, bOpenGroupedAlpha && !(aStates & 1));
    if (static_cast<unsigned char>(kgd.flags >> 3) & 1)
      bOpenGroupedAlpha = false;
    kgd.set(16, bNoSortGrouped);
    pGeomArray->append(kgd);
    ++uiSize;
  } else if (NiNode *node = apAVObject->methods->asNode(apAVObject)) {
    unsigned states = aStates;
    if (static_cast<unsigned char>(node->flags) & 1)
      states |= 2;
    if (node != pTopFadeNode) {
      node->flags &= ~(1ull << 29);
      if (BSFadeNode *fade = node->methods->asFade(node))
        fade->flags &= ~(1ull << 14);
    }
    if (NiSwitchNode *sw = apAVObject->methods->asSwitch(apAVObject))
      Recurse(NiSwitchNode_GetActiveChild(sw), states);
    else {
      if (apAVObject->methods->getRTTI(apAVObject) == &BSOrderedNode_ms_RTTI) {
        states |= 1;
        bOpenGroupedAlpha = true;
        bFirstGroupedAlpha = true;
        bNoSortGrouped = true;
      }
      for (unsigned i = 0; i < node->end; ++i)
        if (NiAVObject *child = node->children[i])
          Recurse(child, states);
    }
  }
}
}   // namespace ns_DoBuildGeomArray_Recurse

// @f4 0x142c08650
// src: PC_PDB_2019 0x142b4a680: fInteriorMeshLODLevel1FadeDefault. One definition, two functions: its dynamic initializer 0x142b4a680 and its atexit
// destructor 0x142c08650.
SettingT<INIPrefSettingCollection> fInteriorMeshLODLevel1FadeDefault("fInteriorMeshLODLevel1FadeDist:Display", 2600.0f);

// @f4 0x142c08690
// src: PC_PDB_2019 0x142b4a6f0: fInteriorMeshLODLevel2FadeDefault. One definition, two functions: its dynamic initializer 0x142b4a6f0 and its atexit
// destructor 0x142c08690.
SettingT<INIPrefSettingCollection> fInteriorMeshLODLevel2FadeDefault("fInteriorMeshLODLevel2FadeDist:Display", 1950.0f);

// @f4 0x142c086d0
// src: PC_PDB_2019 0x142b4a790: fMeshLODFadeBoundDefault. One definition, two functions: its dynamic initializer 0x142b4a790 and its atexit
// destructor 0x142c086d0.
SettingT<INIPrefSettingCollection> fMeshLODFadeBoundDefault("fMeshLODFadeBoundDefault:Display", 256.0f);

// @f4 0x142c08710
// src: PC_PDB_2019 0x142b4a800: fMeshLODFadePercentDefault. One definition, two functions: its dynamic initializer 0x142b4a800 and its atexit
// destructor 0x142c08710.
SettingT<INIPrefSettingCollection> fMeshLODFadePercentDefault("fMeshLODFadePercentDefault:Display", 1.2f);

// @f4 0x142c08750
// src: PC_PDB_2019 0x142b4a870: fMeshLODFadeScalar. One definition, two functions: its dynamic initializer 0x142b4a870 and its atexit
// destructor 0x142c08750.
SettingT<INIPrefSettingCollection> fMeshLODFadeScalar("fMeshLODFadeScalar:Display", 1.0f);

// @f4 0x142c087d0
// src: PC_PDB_2019 0x142b4a950: fMeshLODLevel1FadeDist. One definition, two functions: its dynamic initializer 0x142b4a950 and its atexit
// destructor 0x142c087d0.
SettingT<INIPrefSettingCollection> fMeshLODLevel1FadeDist("fMeshLODLevel1FadeDist:Display", 3500.0f);

// @f4 0x142c08810
// src: PC_PDB_2019 0x142b4a9c0: fMeshLODLevel1FadeTreeDefault. One definition, two functions: its dynamic initializer 0x142b4a9c0 and its atexit
// destructor 0x142c08810.
SettingT<INIPrefSettingCollection> fMeshLODLevel1FadeTreeDefault("fMeshLODLevel1FadeTreeDistance:Display", 2844.0f);

// @f4 0x142c08850
// src: PC_PDB_2019 0x142b4aa30: fMeshLODLevel2FadeDist. One definition, two functions: its dynamic initializer 0x142b4aa30 and its atexit
// destructor 0x142c08850.
SettingT<INIPrefSettingCollection> fMeshLODLevel2FadeDist("fMeshLODLevel2FadeDist:Display", 2000.0f);

// @f4 0x142c08890
// src: PC_PDB_2019 0x142b4aaa0: fMeshLODLevel2FadeTreeDefault. One definition, two functions: its dynamic initializer 0x142b4aaa0 and its atexit
// destructor 0x142c08890.
SettingT<INIPrefSettingCollection> fMeshLODLevel2FadeTreeDefault("fMeshLODLevel2FadeTreeDistance:Display", 2048.0f);

// @f4 0x142c088d0
// src: PC_PDB_2019 0x142b4ab10: fSkyCellRefFadeDistance. One definition, two functions: its dynamic initializer 0x142b4ab10 and its atexit
// destructor 0x142c088d0.
SettingT<INIPrefSettingCollection> fSkyCellRefFadeDistance("fSkyCellRefFadeDistance", 150000.0f);
