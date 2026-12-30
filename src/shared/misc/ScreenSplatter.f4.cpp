// Functions of shared/misc/ScreenSplatter in the original source (src: PDB 1.10.155).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT2_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <intrin.h>
#include "BSFixedString.h"
#include "NiRefObject.h"
#include "BSTSingletonImplicit.h"
#include "NiPoint3.h"
#include "MemoryManager.h"
#include "NiPointer.h"
#include "NiPoint2.h"
#include "NiPoint3A.h"
#include "NiMatrix3.h"
#include "Setting.h"
#include <xmmintrin.h>
#include <cstdlib>
#include <new>
#include "NiExtraData.h"
#include "NiAVObject.h"
#include "shared/NiColorA.h"
#include "types/NiCamera.h"

// @f4 0x1401e4af0  shared/misc/ScreenSplatter.cpp:55
namespace ns_BSSplatterExtraData_KillSDM {
class BSFixedString
{
public:
	BSFixedString(const char*);
	~BSFixedString();

	void* data;
};

extern char BSSplatterExtraData_sTag[];
void BSFixedString_operator_assign_2(void*, const BSFixedString&);

void BSSplatterExtraData_KillSDM()
{
	BSFixedString_operator_assign_2(BSSplatterExtraData_sTag, BSFixedString((const char*)0));
}
}   // namespace ns_BSSplatterExtraData_KillSDM

// @f4 0x1401e4b30  shared/misc/ScreenSplatter.cpp:136
namespace ns_ScreenSplatter_Update {
extern BSFixedString BSSplatterExtraData_sTag;
template <class T> class NiPointer {
public:
  T *m_pObject;
  T *operator->() const { return m_pObject; }
  operator T *() const { return m_pObject; }
  T *get() const { return m_pObject; }
  void Acquire(T *p) {
    if (p)
      p->IncRefCount();
  }
  void Release(T *p) {
    if (p)
      p->DecRefCount();
  }
  NiPointer(T *p) : m_pObject(p) { Acquire(p); }
  ~NiPointer() { Release(m_pObject); }
};
struct BSSplatterData {
  float elapsed, duration, alpha;
  unsigned uiCount;
};
class BSSplatterExtraData : public NiExtraData {
public:
  BSSplatterData data;
};
class NiObjectNET : public NiRefObject {
public:
  NiExtraData *GetExtraData(const BSFixedString &) const;
};
class NiUpdateData;
class NiAVObject : public NiObjectNET {
public:
  void Update(NiUpdateData &);
};
class NiUpdateData {
public:
  float time;
  NiCamera* camera;
  unsigned flags, renderObjects, fadeNodeDepth;
  NiUpdateData(float t, unsigned f)
      : time(t), camera(0), flags(f), renderObjects(0), fadeNodeDepth(0) {}
};
class NiNode : public NiAVObject {
public:
  char nodeState[0x120 - 0x10];
  struct Children {
    void *vtable;
    NiPointer<NiAVObject> *base;
    unsigned short maxSize, size;
    NiPointer<NiAVObject> const &GetAt(unsigned i) const { return base[i]; }
  } children;
  void DetachChildAt(unsigned i) {
    struct Dispatch {
      void *earlierSlots[63];
      void (*detachChildAt)(NiNode *, unsigned);
    };
    (*reinterpret_cast<Dispatch **>(this))->detachChildAt(this, i);
  }
};
class ScreenSplatterTextureManager {
public:
  void Update();
};
class NiObjectGarbage {
public:
  static bool Add(const NiPointer<NiRefObject> &);
};
extern bool ScreenSplatter_bEnabled;
extern unsigned ScreenSplatter_uiCount;
extern NiPointer<NiNode> ScreenSplatter_spRoot;
extern float appTimer_fDelta, fBloodSplatterFadeStart_uValue_str, BSBloodSplatterShader_fFlareOffsetScale, fBloodSplatterFlareOffsetScale_uValue_str, BSBloodSplatterShader_fFlareMult,
    fBloodSplatterFlareMult_uValue_str, BSBloodSplatterShader_fGlobalAlpha;
class ScreenSplatter {
public:
  static void Update();
};
// src: PC_PDB_2019 0x1401e4b30
void ScreenSplatter::Update() {
  if (ScreenSplatter_bEnabled) {
    const float delta = appTimer_fDelta;
    const unsigned count = ScreenSplatter_spRoot->children.size;
    BSTSingletonImplicit<ScreenSplatterTextureManager>::QInstance().Update();
    for (unsigned i = 0; i < count; ++i) {
      NiAVObject *child = ScreenSplatter_spRoot->children.GetAt(i);
      if (child) {
        BSSplatterExtraData *extra =
            static_cast<BSSplatterExtraData *>(child->GetExtraData(BSSplatterExtraData_sTag));
        extra->data.elapsed += delta;
        if (extra->data.elapsed >= extra->data.duration) {
          ScreenSplatter_uiCount -= extra->data.uiCount;
          NiPointer<NiRefObject> sp(ScreenSplatter_spRoot->children.GetAt(i).get());
          ScreenSplatter_spRoot->DetachChildAt(i);
          NiObjectGarbage::Add(sp);
        } else {
          if (extra->data.elapsed / extra->data.duration >= fBloodSplatterFadeStart_uValue_str) {
            float fadeStart = extra->data.duration * fBloodSplatterFadeStart_uValue_str;
            extra->data.alpha =
                1.0f - (extra->data.elapsed - fadeStart) / (extra->data.duration - fadeStart);
          }
          NiUpdateData UpdateData(extra->data.elapsed, 1);
          child->Update(UpdateData);
        }
      }
    }
    BSBloodSplatterShader_fFlareOffsetScale = fBloodSplatterFlareOffsetScale_uValue_str;
    BSBloodSplatterShader_fFlareMult = fBloodSplatterFlareMult_uValue_str;
    float fade = BSBloodSplatterShader_fGlobalAlpha;
    if (!(fade >= 1.0f)) {
      fade += delta * 2.5f;
      if (fade > 1.0f)
        fade = 1.0f;
      BSBloodSplatterShader_fGlobalAlpha = fade;
    }
  }
}
}   // namespace ns_ScreenSplatter_Update

// @f4 0x1401e4d30  shared/misc/ScreenSplatter.cpp:201
namespace ns_ScreenSplatter_Activate {
class BSFixedString {
    const char* value;
public:
    BSFixedString(const char*);
    ~BSFixedString();
};
extern BSFixedString BSSplatterExtraData_sTag;
extern char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(char*, unsigned*);
extern void* MemoryManager_Allocate(MemoryManager*, size_t, unsigned, bool);
class NiExtraData {
public:
    virtual ~NiExtraData();
    long refCount;
    const char* name;
    NiExtraData(const BSFixedString&);
};
struct BSSplatterData {
    float elapsed, duration, alpha;
    unsigned uiCount;
};
class BSSplatterExtraData : public NiExtraData {
public:
    BSSplatterData data;
    virtual ~BSSplatterExtraData();
    BSSplatterExtraData(const BSSplatterData& value) : NiExtraData(BSSplatterExtraData_sTag), data(value) {}
    static void* operator new(size_t size) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Allocate(reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer), size, 0, false);
    }
};
class NiObjectNET {};
class NiAVObject : public NiObjectNET {};
class NiNode : public NiAVObject {
public:
    struct Dispatch {
        void* otherMethods[58];
        void (*Attach)(NiNode*, NiAVObject*, bool);
    };
    Dispatch* methods;
};
class NiUpdateData {
public:
    float time;
    NiCamera* camera;
    unsigned flags, renderObjects, fadeNodeDepth;
    NiUpdateData() : time(0), camera(0), flags(0), renderObjects(0), fadeNodeDepth(0) {}
};
extern NiNode* ScreenSplatter_CreateGeometry(unsigned short);
extern bool NiObjectNET_AddExtraData(NiObjectNET*, NiExtraData*);
extern void NiObjectNET_SetName_2(NiObjectNET*, BSFixedString&&);
extern void BSBloodSplatterShaderProperty_SetFadeSourceRecurse(NiAVObject*, float*);
extern void NiAVObject_Update(NiAVObject*, NiUpdateData&);
extern bool ScreenSplatter_bEnabled;
extern unsigned iBloodSplatterMaxCount_uValue_str, ScreenSplatter_uiCount;
extern float fBloodSplatterDuration_uValue_str;
extern NiNode* ScreenSplatter_spRoot;
enum ScreenSplatterType { Blood };
class ScreenSplatter {
public:
    static void Activate(unsigned, float, ScreenSplatterType);
};

// src: PC_PDB_2019 0x1401e4d30
void ScreenSplatter::Activate(unsigned auiCount, float afDuration, ScreenSplatterType) {
    if (ScreenSplatter_bEnabled) {
        unsigned remaining = iBloodSplatterMaxCount_uValue_str - ScreenSplatter_uiCount;
        unsigned short count = static_cast<unsigned short>(auiCount < remaining ? auiCount : remaining);
        if (count) {
            NiNode* node = ScreenSplatter_CreateGeometry(count);
            ScreenSplatter_uiCount += count;
            BSSplatterData splatterData;
            splatterData.alpha = 1.0f;
            splatterData.elapsed = 0.0f;
            splatterData.duration = afDuration > 0.0f ? afDuration : fBloodSplatterDuration_uValue_str;
            splatterData.uiCount = count;
            BSSplatterExtraData* extra = new BSSplatterExtraData(splatterData);
            NiObjectNET_AddExtraData(node, extra);
            NiObjectNET_SetName_2(node, BSFixedString("ScreenSplatterRoot"));
            ScreenSplatter_spRoot->methods->Attach(ScreenSplatter_spRoot, node, true);
            BSBloodSplatterShaderProperty_SetFadeSourceRecurse(node, &extra->data.alpha);
            NiUpdateData UpdateData;
            NiAVObject_Update(ScreenSplatter_spRoot, UpdateData);
        }
    }
}
}   // namespace ns_ScreenSplatter_Activate

// @f4 0x1401e4f10  shared/misc/ScreenSplatter.cpp:238
namespace ns_ScreenSplatter_Init {
extern char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(char*, unsigned*);
extern void* MemoryManager_Allocate(MemoryManager*, size_t, unsigned, bool);
extern __declspec(thread) unsigned etMemContextS;
struct AutoMemContext {
    unsigned previous;
    AutoMemContext(unsigned context) : previous(etMemContextS) { etMemContextS = context; }
    ~AutoMemContext() { etMemContextS = previous; }
};
class NiAVObject {
public:
    virtual ~NiAVObject();
    virtual void DeleteThis();
    long refCount;
    unsigned char objectState[0x60 - 12];
    NiPoint3 translate;
    static void* operator new(size_t size) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Allocate(reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer), size, 16, true);
    }
};
class NiCamera : public NiAVObject {
public:
    unsigned char cameraState[0x1a0 - 0x70];
    NiCamera();
};
class NiNode : public NiAVObject {
public:
    unsigned char nodeState[0x140 - 0x70];
    NiNode(unsigned);
};
template<class T> struct NiPointer {
    T* ptr;
    void operator=(T* value) {
        if (ptr != value) {
            T* previous = ptr;
            if (value) _InterlockedIncrement(&value->refCount);
            ptr = value;
            if (previous) {
                unsigned newRefCount = _InterlockedDecrement(&previous->refCount);
                if (!newRefCount) previous->DeleteThis();
            }
        }
    }
};
struct NiUpdateData {
    float time;
    NiCamera* camera;
    unsigned flags, renderObjects, fadeNodeDepth;
    NiUpdateData() : time(0), camera(0), flags(0), renderObjects(0), fadeNodeDepth(0) {}
};
struct NiFrustum {
    float left, right, top, bottom, nearPlane, farPlane;
    bool ortho;
};
class ScreenSplatterTextureManager;
extern void NiAVObject_Update(NiAVObject*, NiUpdateData&);
extern bool NiCamera_LookAtWorldPoint(NiCamera*, const NiPoint3&, const NiPoint3&);
extern void NiFrustum_ctor(NiFrustum*, bool);
extern void NiCamera_SetViewFrustum(NiCamera*, const NiFrustum&);
extern ScreenSplatterTextureManager& BSTSingletonImplicit_ScreenSplatterTextureManager_QInstance();
extern void ScreenSplatterTextureManager_Begin(ScreenSplatterTextureManager*);
extern NiPointer<NiCamera> ScreenSplatter_spCamera;
extern NiPointer<NiNode> ScreenSplatter_spRoot;
extern bool bBloodSplatterEnabled_uValue_str, ScreenSplatter_bEnabled;
extern unsigned BSGraphics_gState_uiBackBufferWidth, BSGraphics_gState_uiBackBufferHeight, ScreenSplatter_uiCount;
extern float ScreenSplatter_fWRadius, ScreenSplatter_fHRadius;
extern const NiPoint3 NiPoint3_ZERO, NiPoint3_UNIT_Y;
class ScreenSplatter { public: static void Init(); };

// src: PC_PDB_2019 0x1401e4f10
void ScreenSplatter::Init() {
    AutoMemContext context(92);
    ScreenSplatter_bEnabled = bBloodSplatterEnabled_uValue_str;
    if (ScreenSplatter_bEnabled) {
        float aspect = float(BSGraphics_gState_uiBackBufferWidth) / float(BSGraphics_gState_uiBackBufferHeight);
        ScreenSplatter_spCamera = new NiCamera;
        NiPoint3& position = ScreenSplatter_spCamera.ptr->translate;
        position.x = 0.0f;
        position.y = 0.0f;
        position.z = 1.00001f;
        NiUpdateData UpdateData1;
        NiAVObject_Update(ScreenSplatter_spCamera.ptr, UpdateData1);
        NiCamera_LookAtWorldPoint(ScreenSplatter_spCamera.ptr, NiPoint3_ZERO, NiPoint3_UNIT_Y);
        NiFrustum frustum;
        NiFrustum_ctor(&frustum, false);
        frustum.ortho = false;
        frustum.top = 0.5f;
        frustum.bottom = -0.5f;
        frustum.left = aspect * -0.5f;
        frustum.right = aspect * 0.5f;
        frustum.farPlane = 10000.0f;
        frustum.nearPlane = 1.0f;
        NiCamera_SetViewFrustum(ScreenSplatter_spCamera.ptr, frustum);
        NiUpdateData UpdateData2;
        NiAVObject_Update(ScreenSplatter_spCamera.ptr, UpdateData2);
        ScreenSplatter_fWRadius = frustum.right;
        ScreenSplatter_fHRadius = frustum.top;
        ScreenSplatter_spRoot = new NiNode(0);
        ScreenSplatter_uiCount = 0;
        ScreenSplatterTextureManager_Begin(&BSTSingletonImplicit_ScreenSplatterTextureManager_QInstance());
    }
}
}   // namespace ns_ScreenSplatter_Init

// @f4 0x1401e5280  shared/misc/ScreenSplatter.cpp:315
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT2_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_ScreenSplatter_CreateGeometry {
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT2_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS

class NiTexture : public NiRefObject
{
};

class NiObject : public NiRefObject
{
public:
    virtual void GetRTTI(); virtual void unknown018(); virtual void unknown020(); virtual void IsSwitchNode();
    virtual void IsFadeNode(); virtual void IsMultiBoundNode(); virtual void IsGeometry(); virtual void IsTriStrips();
    virtual void IsTriShape(); virtual void IsDynamicTriShape(); virtual void IsSegmentedTriShape(); virtual void IsSubIndexTriShape();
    virtual void IsNiGeometry(); virtual void IsNiTriBasedGeom(); virtual void IsNiTriShape(); virtual void IsParticlesGeom();
    virtual void IsParticleSystem(); virtual void IsLinesGeom(); virtual void IsLight(); virtual void IsBhkNiCollisionObject();
    virtual void IsBhkBlendCollisionObject(); virtual void IsBhkRigidBody(); virtual void IsBhkLimitedHingeConstraint(); virtual void IsbhkNPCollisionObject();
    virtual void CreateClone(); virtual void LoadBinary(); virtual void LinkObject(); virtual void RegisterStreamables();
    virtual void SaveBinary(); virtual void IsEqual(); virtual void ProcessClone(); virtual void PostLinkObject();
    virtual void StreamCanSkip(); virtual void GetStreamableRTTI(); virtual void GetBlockAllocationSize(); virtual void GetGroup();
    virtual void SetGroup(); virtual void IsNiControllerManager(); virtual void unknown140(); virtual void unknown148();
};

class NiProperty : public NiObject
{
};

class BSGeometry;

class BSShaderProperty : public NiProperty
{
public:
    virtual bool SetupGeometry(BSGeometry* apGeometry);   // slot 0x150
};

class BSBloodSplatterShaderProperty : public BSShaderProperty
{
public:
    BSBloodSplatterShaderProperty();
    static void* operator new(size_t size) { return MemoryManager::Instance().Allocate(size, 0, false); }

    uint64_t unk010, unk018, unk020, unk028, unk030, unk038, unk040, unk048, unk050, unk058, unk060, unk068;
    NiPointer<NiTexture> spBloodColorTexture;   // 0x70
    NiPointer<NiTexture> spBloodAlphaTexture;   // 0x78
    NiPointer<NiTexture> spFlareColorTexture;   // 0x80
    uint64_t unk088, unk090;
};


class BSGeometry : public NiAVObject
{
public:
    uint64_t unk120, unk128;
    NiPointer<NiProperty> spEffectProperty;   // 0x130
    NiPointer<NiProperty> spShaderProperty;   // 0x138
};

class NiNode : public NiAVObject
{
public:
    NiNode(unsigned int uiChildArraySize = 0);
    static void* operator new(size_t size) { return MemoryManager::Instance().Allocate(size, 0x10, true); }

    virtual void AttachChild(NiAVObject* apChild, bool abFirstAvail);   // slot 0x1d0

    uint64_t unk120, unk128, unk130;
    uint32_t DirtyState;          // 0x138
    float fMeshLODFadeAmount;     // 0x13c
};


class NiGeometryData
{
public:
    template <class T>
    class TPtrAllocation
    {
    public:
        TPtrAllocation() {}

        T* m_pData;   // 0x0
    };

    static TPtrAllocation<NiPoint3> AllocateVertices(unsigned int uiCount, unsigned int uiAlign, bool bForce);
    static TPtrAllocation<NiPoint2> AllocateTextures(unsigned int uiCount, unsigned int uiAlign, bool bForce);
    static void DeallocateVertices(TPtrAllocation<NiPoint3>& kAlloc);
    static void DeallocateTextures(TPtrAllocation<NiPoint2>& kAlloc);
};

class IRendererResourceManager
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual BSGeometry* CreateTriShape(unsigned int uiTriangles, unsigned int uiVertices, NiPoint3* pVertices,
        NiPoint2* pTextures, NiColorA* pColors, unsigned short* pIndices);
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    explicit BSTArray(uint32_t auiCount)
    {
        size = 0;
        if (InitialReserve(BSTArrayAllocatorFunctor<Allocator>(this), auiCount, sizeof(T)))
            size = auiCount ? auiCount : size;
    }
    ~BSTArray()
    {
        if (this->QBuffer())
        {
            this->Deallocate();
            size = 0;
        }
    }
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(this->QBuffer())[auiIndex]; }
    T* QBuffer() { return static_cast<T*>(Allocator::QBuffer()); }
};

extern IRendererResourceManager* IRendererResourceManager_pInstance;
extern NiTexture* ScreenSplatter_spTextures;
extern NiTexture* ScreenSplatter_spTextures_1_m_pObject;
extern NiTexture* ScreenSplatter_spTextures_2_m_pObject;
class Matrix3A;
extern Matrix3A NiMatrix3_IDENTITY;
extern float ScreenSplatter_fWRadius;
extern float ScreenSplatter_fHRadius;

extern SettingT<GameSettingCollection> fBloodSplatterMinSize;
extern SettingT<GameSettingCollection> fBloodSplatterMaxSize;
extern SettingT<GameSettingCollection> fBloodSplatterMinOpacity;
extern SettingT<GameSettingCollection> fBloodSplatterMaxOpacity;
extern SettingT<GameSettingCollection> fBloodSplatterMinOpacity2;
extern SettingT<GameSettingCollection> fBloodSplatterMaxOpacity2;
extern SettingT<GameSettingCollection> fBloodSplatterOpacityChance;
extern SettingT<GameSettingCollection> fBloodSplatterFlareSize;

namespace BSRandom
{
    float Float(float afMin, float afMax);
    float Float0To1();
    float FloatNeg1To1();
}

inline NiPoint2 OffsetUV(NiPoint2 kUV, float fU, float fV)
{
    kUV.x += fU;
    kUV.y += fV;
    return kUV;
}

class __declspec(align(16)) AlignedPoint3A : public NiPoint3A
{
public:
    AlignedPoint3A() {}
    AlignedPoint3A(float afX, float afY, float afZ) { x = afX; y = afY; z = afZ; }
    AlignedPoint3A(const NiPoint3& kPt) { x = kPt.x; y = kPt.y; z = kPt.z; }
    AlignedPoint3A(const __m128& kV) { *this = kV; }
    operator __m128() const { return *reinterpret_cast<const __m128*>(this); }
    const AlignedPoint3A& operator=(const __m128& kV) { *reinterpret_cast<__m128*>(this) = kV; return *this; }
    AlignedPoint3A operator+(const AlignedPoint3A& kB) const
    {
        AlignedPoint3A kResult;
        kResult = _mm_add_ps(kB, *this);
        return kResult;
    }
};

class Matrix3A : public NiMatrix3
{
public:
    Matrix3A() {}
    Matrix3A(const NiMatrix3& kOther) : NiMatrix3(kOther) {}
    AlignedPoint3A operator*(NiPoint3 pt) const
    {
        AlignedPoint3A kResult;
        kResult.x = m_pEntry[0].v.x * pt.x + m_pEntry[1].v.x * pt.y + m_pEntry[2].v.x * pt.z;
        kResult.y = m_pEntry[0].v.y * pt.x + m_pEntry[1].v.y * pt.y + m_pEntry[2].v.y * pt.z;
        kResult.z = m_pEntry[0].v.z * pt.x + m_pEntry[1].v.z * pt.y + m_pEntry[2].v.z * pt.z;
        return kResult;
    }
};

class ScreenSplatter
{
public:
    static NiNode* CreateGeometry(unsigned short auiCount);
};

// src: PC_PDB_2019 0x1401e5280
NiNode* ScreenSplatter::CreateGeometry(unsigned short auiCount)
{
    NiNode* pNode = new NiNode;

    NiGeometryData::TPtrAllocation<NiPoint3> vertexAlloc = NiGeometryData::AllocateVertices(auiCount * 4, 4, true);
    NiGeometryData::TPtrAllocation<NiPoint2> textureAlloc = NiGeometryData::AllocateTextures(auiCount * 4, 4, true);
    BSTArray<unsigned short, BSTArrayHeapAllocator> pindicesA(auiCount * 6);

    NiGeometryData::TPtrAllocation<NiPoint3> flareVertexAlloc = NiGeometryData::AllocateVertices(auiCount * 4, 4, true);
    NiGeometryData::TPtrAllocation<NiPoint2> flareTextureAlloc = NiGeometryData::AllocateTextures(auiCount * 4, 4, true);
    BSTArray<unsigned short, BSTArrayHeapAllocator> pflareIndicesA(auiCount * 6);

    NiPoint3* pVertices = vertexAlloc.m_pData;
    NiPoint2* pTextures = textureAlloc.m_pData;
    NiPoint3* pFlareVertices = flareVertexAlloc.m_pData;
    NiPoint2* pFlareTextures = flareTextureAlloc.m_pData;

    for (unsigned short i = 0; i < auiCount; ++i)
    {
        unsigned short usVertex = i * 4;
        float fX = BSRandom::FloatNeg1To1() * ScreenSplatter_fWRadius;
        float fY = BSRandom::FloatNeg1To1() * ScreenSplatter_fHRadius;
        float fSize = BSRandom::Float(fBloodSplatterMinSize.uValue.f, fBloodSplatterMaxSize.uValue.f);
        float fOpacity = BSRandom::Float(fBloodSplatterMinOpacity.uValue.f, fBloodSplatterMaxOpacity.uValue.f);
        float fOpacity2 = BSRandom::Float(fBloodSplatterMinOpacity2.uValue.f, fBloodSplatterMaxOpacity2.uValue.f);
        Matrix3A rotationMatrix = NiMatrix3_IDENTITY;
        float fChance = fBloodSplatterOpacityChance.uValue.f;
        if (!(BSRandom::Float0To1() > fChance))
            fOpacity = fOpacity2;
        float fU = BSRandom::FloatNeg1To1() > 0.0f ? 0.0f : 0.5f;
        float fV = BSRandom::FloatNeg1To1() > 0.0f ? 0.0f : 0.5f;

        float fFlareSize = fBloodSplatterFlareSize.uValue.f;
        pVertices[usVertex] = (rotationMatrix * AlignedPoint3A(-fSize, fSize, fOpacity)) + AlignedPoint3A(fX, fY, 0.0f);
        pVertices[usVertex + 1] = (rotationMatrix * AlignedPoint3A(fSize, fSize, fOpacity)) + AlignedPoint3A(fX, fY, 0.0f);
        pVertices[usVertex + 2] = (rotationMatrix * AlignedPoint3A(-fSize, -fSize, fOpacity)) + AlignedPoint3A(fX, fY, 0.0f);
        pVertices[usVertex + 3] = (rotationMatrix * AlignedPoint3A(fSize, -fSize, fOpacity)) + AlignedPoint3A(fX, fY, 0.0f);

        pFlareVertices[usVertex] = (rotationMatrix * AlignedPoint3A(-fFlareSize, fFlareSize, fOpacity)) + AlignedPoint3A(fX, fY, 0.0f);
        pFlareVertices[usVertex + 1] = (rotationMatrix * AlignedPoint3A(fFlareSize, fFlareSize, fOpacity)) + AlignedPoint3A(fX, fY, 0.0f);
        pFlareVertices[usVertex + 2] = (rotationMatrix * AlignedPoint3A(-fFlareSize, -fFlareSize, fOpacity)) + AlignedPoint3A(fX, fY, 0.0f);
        pFlareVertices[usVertex + 3] = (rotationMatrix * AlignedPoint3A(fFlareSize, -fFlareSize, fOpacity)) + AlignedPoint3A(fX, fY, 0.0f);

        __declspec(align(4)) NiPoint2 kUV0(0.5f, 0.5f);
        __declspec(align(4)) NiPoint2 kUV1(0.0f, 0.5f);
        NiPoint2 kUV2(0.5f, 0.0f);
        NiPoint2 kUV3(0.0f, 0.0f);
        __declspec(align(4)) NiPoint2 kFlareUV0(1.0f, 1.0f);
        __declspec(align(4)) NiPoint2 kFlareUV1(0.0f, 1.0f);
        __declspec(align(4)) NiPoint2 kFlareUV2(1.0f, 0.0f);
        NiPoint2 kFlareUV3(0.0f, 0.0f);
        pTextures[usVertex] = OffsetUV(kUV0, fU, fV);
        pTextures[usVertex + 1] = OffsetUV(kUV1, fU, fV);
        pTextures[usVertex + 2] = OffsetUV(kUV2, fU, fV);
        pTextures[usVertex + 3] = OffsetUV(kUV3, fU, fV);
        pFlareTextures[usVertex + 3] = kFlareUV3;
        pFlareTextures[usVertex] = kFlareUV0;
        pFlareTextures[usVertex + 1] = kFlareUV1;
        pFlareTextures[usVertex + 2] = kFlareUV2;

        uint32_t uiIndex = i * 6;
        pindicesA.QBuffer()[uiIndex] = usVertex;
        pindicesA.QBuffer()[uiIndex + 1] = usVertex + 2;
        pindicesA.QBuffer()[uiIndex + 2] = usVertex + 1;
        pindicesA.QBuffer()[uiIndex + 3] = usVertex + 1;
        pindicesA.QBuffer()[uiIndex + 4] = usVertex + 2;
        pindicesA.QBuffer()[uiIndex + 5] = usVertex + 3;
        pflareIndicesA.QBuffer()[uiIndex] = usVertex;
        pflareIndicesA.QBuffer()[uiIndex + 1] = usVertex + 2;
        pflareIndicesA.QBuffer()[uiIndex + 2] = usVertex + 1;
        pflareIndicesA.QBuffer()[uiIndex + 3] = usVertex + 1;
        pflareIndicesA.QBuffer()[uiIndex + 4] = usVertex + 2;
        pflareIndicesA.QBuffer()[uiIndex + 5] = usVertex + 3;
    }

    BSGeometry* pGeometry = IRendererResourceManager_pInstance->CreateTriShape(auiCount * 2, auiCount * 4, pVertices,
        pTextures, 0, pindicesA.QBuffer());
    BSBloodSplatterShaderProperty* pProperty = new BSBloodSplatterShaderProperty;
    pProperty->spBloodColorTexture = ScreenSplatter_spTextures_1_m_pObject;
    pProperty->spBloodAlphaTexture = ScreenSplatter_spTextures;
    pProperty->SetupGeometry(pGeometry);
    pGeometry->spShaderProperty = pProperty;
    pNode->AttachChild(pGeometry, true);

    BSGeometry* pFlareGeometry = IRendererResourceManager_pInstance->CreateTriShape(auiCount * 2, auiCount * 4, pFlareVertices,
        pFlareTextures, 0, pflareIndicesA.QBuffer());
    BSBloodSplatterShaderProperty* pFlareProperty = new BSBloodSplatterShaderProperty;
    pFlareProperty->spFlareColorTexture = ScreenSplatter_spTextures_2_m_pObject;
    pFlareProperty->SetupGeometry(pFlareGeometry);
    pFlareGeometry->spShaderProperty = pFlareProperty;
    pNode->AttachChild(pFlareGeometry, true);

    NiGeometryData::DeallocateVertices(vertexAlloc);
    NiGeometryData::DeallocateTextures(textureAlloc);
    NiGeometryData::DeallocateVertices(flareVertexAlloc);
    NiGeometryData::DeallocateTextures(flareTextureAlloc);
    return pNode;
}
}   // namespace ns_ScreenSplatter_CreateGeometry
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT2_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x1401e63e0
class NiTexture;

namespace BSTextureDB { struct DBTraits {}; }

namespace BSResource {
    struct EntryBase;

    template <class T, class A> class Entry {};

    template <class D> class EntryDB;

    template <class D, class DB> struct EntryDBTraits {
        struct CArgs {};
    };

    struct EntryDBBaseUtil {
        static bool ReleaseEntryAction(EntryBase* apEntry);
    };

    template <class T> class EntryQueue {
    public:
        void* pHead;
        void* pTail;
        uint32_t uiCount;
        void Push(T* apEntry);
    };
}

typedef BSResource::Entry<NiPointer<NiTexture>, BSResource::EntryDBTraits<BSTextureDB::DBTraits, BSResource::EntryDB<BSTextureDB::DBTraits> >::CArgs> TexEntry;

namespace BSResource {
    template <> class EntryDB<BSTextureDB::DBTraits> {
    public:
        uint8_t unk000[0x22700];
        EntryQueue<TexEntry> aQueues[64];
        uint32_t uiQueueIndex;
    };
}

extern "C" BSResource::EntryDB<BSTextureDB::DBTraits>* BSTSingletonSDMBase_pinstanceS_BSTextureDB;

namespace BSResource {
    template <class T, class DB> class RHandleType {
    public:
        T* pEntry;
        ~RHandleType() {
            TexEntry* pEnt = pEntry;
            if (pEnt) {
                EntryDB<BSTextureDB::DBTraits>* pDB = BSTSingletonSDMBase_pinstanceS_BSTextureDB;
                if (EntryDBBaseUtil::ReleaseEntryAction((EntryBase*)pEnt)) {
                    // The ring slot before the current one; kept as add/and like the shipped code.
                    const uint64_t& ruiPrev = pDB->uiQueueIndex + 63;
                    pDB->aQueues[ruiPrev & 63].Push(pEnt);
                }
            }
        }
    };
}

class ScreenSplatterTextureManager {
public:
    BSResource::RHandleType<TexEntry, BSResource::EntryDB<BSTextureDB::DBTraits> > Handles[3];
    bool bComplete[3];
    ~ScreenSplatterTextureManager();
};

// src: PC_PDB_2019 0x1401e63e0
ScreenSplatterTextureManager::~ScreenSplatterTextureManager() {
}

// @f4 0x1429b3910  shared/misc/ScreenSplatter.cpp:41
namespace ns_init_bBloodSplatterEnabled {
// src: PC_PDB_2019 0x1429b3910: bBloodSplatterEnabled. One definition, two functions: its dynamic initializer 0x1429b3910 and its atexit
// destructor 0x142b5b340.
SettingT<INISettingCollection> bBloodSplatterEnabled("bBloodSplatterEnabled:ScreenSplatter", true);
}   // namespace ns_init_bBloodSplatterEnabled

// @f4 0x142b5b340
// src: PC_PDB_2019 0x1429b3910: bBloodSplatterEnabled. One definition, two functions: its dynamic initializer 0x1429b3910 and its atexit
// destructor 0x142b5b340.
SettingT<INISettingCollection> bBloodSplatterEnabled("bBloodSplatterEnabled:ScreenSplatter", true);

// @f4 0x142b5b380
namespace ns_atexit_BSTSingletonImplicit_instance_ScreenSplatterTextureManager {
class NiTexture;

namespace BSTextureDB { struct DBTraits {}; }

namespace BSResource {
    struct EntryBase;

    template <class T, class A> class Entry {};

    template <class D> class EntryDB;

    template <class D, class DB> struct EntryDBTraits {
        struct CArgs {};
    };

    struct EntryDBBaseUtil {
        static bool ReleaseEntryAction(EntryBase* apEntry);
    };

    template <class T> class EntryQueue {
    public:
        void* pHead;
        void* pTail;
        uint32_t uiCount;
        void Push(T* apEntry);
    };
}

typedef BSResource::Entry<NiPointer<NiTexture>, BSResource::EntryDBTraits<BSTextureDB::DBTraits, BSResource::EntryDB<BSTextureDB::DBTraits> >::CArgs> TexEntry;

namespace BSResource {
    template <> class EntryDB<BSTextureDB::DBTraits> {
    public:
        uint8_t unk000[0x22700];
        EntryQueue<TexEntry> aQueues[64];
        uint32_t uiQueueIndex;
    };
}

extern "C" BSResource::EntryDB<BSTextureDB::DBTraits>* BSTSingletonSDMBase_pinstanceS_BSTextureDB;

namespace BSResource {
    template <class T, class DB> class RHandleType {
    public:
        T* pEntry;
        ~RHandleType() {
            TexEntry* pEnt = pEntry;
            if (pEnt) {
                EntryDB<BSTextureDB::DBTraits>* pDB = BSTSingletonSDMBase_pinstanceS_BSTextureDB;
                if (EntryDBBaseUtil::ReleaseEntryAction((EntryBase*)pEnt)) {
                    // The ring slot before the current one; kept as add/and like the shipped code.
                    const uint64_t& ruiPrev = pDB->uiQueueIndex + 63;
                    pDB->aQueues[ruiPrev & 63].Push(pEnt);
                }
            }
        }
    };
}

class ScreenSplatterTextureManager {
public:
    BSResource::RHandleType<TexEntry, BSResource::EntryDB<BSTextureDB::DBTraits> > Handles[3];
};

extern ScreenSplatterTextureManager BSTSingletonImplicit_ScreenSplatterTextureManager_QInstance_instance;

// Q14: the compiler-generated atexit destructor of QInstance's static instance, written by hand.
// src: PC_PDB_2019 0x142b5b380
void atexit_BSTSingletonImplicit_instance_ScreenSplatterTextureManager()
{
    BSTSingletonImplicit_ScreenSplatterTextureManager_QInstance_instance.~ScreenSplatterTextureManager();
}
}   // namespace ns_atexit_BSTSingletonImplicit_instance_ScreenSplatterTextureManager
