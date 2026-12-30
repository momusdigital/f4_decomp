// Functions of bsshader/ShadowSceneNode in the original source (src: PDB 1.10.155).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIREFOBJECT_SPECIAL_MEMBERS
#include "f4_common.h"
#include <stddef.h>
#include <intrin.h>
#include <new>
#include <utility>
#include <xmmintrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "NiRefObject.h"
#include "BSNonReentrantSpinLock.h"
#include "BSFixedString.h"
#include "MemoryManager.h"
#include "NiPoint3.h"
#include "NiTransform.h"
#include "NiObject.h"
#include "Setting.h"
#include "shared/BSTArrayIteratorBase.h"
#include "shared/BSTIteratorBase.h"
#include "shared/Texture.h"
#include "NiPointer.h"
#include "shared/NiColor.h"
#include "shared/BSTArrayIterator.h"
#include "NiAVObject.h"
#include "shared/NiFrustum.h"
#include "types/BSMultiBound.h"
#include "types/BSPortalGraph.h"
#include "types/BSLight.h"
#include "types/BSCullingProcess.h"
#include "types/NiNode.h"
#include "types/BSPortalGraphEntry.h"
#include "types/BSDynamicTriShape.h"
#include "types/BSFadeNode.h"
#include "types/BSGeometry.h"
#include "types/BSLines.h"
#include "types/BSMultiBoundNode.h"
#include "types/BSSegmentedTriShape.h"
#include "types/BSSubIndexTriShape.h"
#include "types/BSTriShape.h"
#include "types/NiCloningProcess.h"
#include "types/NiControllerManager.h"

// @f4 0x14280ddc0  bsshader/ShadowSceneNode.cpp:120
namespace ns_BSDeferredDecal_BSDFDecal_ctor_float {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager *, int *);
extern void *MemoryManager_Allocate(MemoryManager *, size_t, unsigned, bool);
static inline void *allocate(size_t bytes, unsigned alignment, bool aligned) {
  if (MemoryManager_Instance_uiinitFence != 2)
    MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
  return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, bytes, alignment, aligned);
}
extern long NiRefObject_ms_uiObjects;
struct NiRefObject {
  virtual ~NiRefObject();
  virtual void DeleteThis();
  long references;
  NiRefObject() : references(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
};
template <class T> struct NiPointer {
  T *object;
  NiPointer(T *value) : object(value) {
    if (value)
      _InterlockedIncrement(&value->references);
  }
  NiPointer(const NiPointer &rhs) : object(rhs.object) {
    T *next = rhs.object;
    if (next)
      _InterlockedIncrement(&next->references);
    object = next;
  }
  void set(T *next) {
    T *old = object;
    if (old != next) {
      if (next)
        _InterlockedIncrement(&next->references);
      object = next;
      if (old && !_InterlockedDecrement(&old->references))
        old->DeleteThis();
    }
  }
};
struct Point {
  float x, y, z;
  Point() {}
  Point(float a, float b, float c) : x(a), y(b), z(c) {}
  Point(const Point &p) : x(p.x), y(p.y), z(p.z) {}
};
struct NiMatrix3 {
  __m128 row[3];
  NiMatrix3(const NiMatrix3 &other) {
    _mm_store_ps((float *)&row[0], _mm_load_ps((const float *)&other.row[0]));
    _mm_store_ps((float *)&row[1], _mm_load_ps((const float *)&other.row[1]));
    _mm_store_ps((float *)&row[2], _mm_load_ps((const float *)&other.row[2]));
  }
};
struct BSMultiBoundShape;
extern void BSMultiBoundShape_ctor(BSMultiBoundShape *);
struct __declspec(novtable) BSMultiBoundShape {
  virtual ~BSMultiBoundShape();
  virtual void DeleteThis();
  long references;
  unsigned shapeState[4];
  BSMultiBoundShape() { BSMultiBoundShape_ctor(this); }
};

struct BSMultiBoundAABB : BSMultiBoundShape {
  virtual ~BSMultiBoundAABB();
  __declspec(align(16)) Point center;
  __declspec(align(16)) Point extents;
  BSMultiBoundAABB(const Point &p, const Point &half)
      : center(p), extents(half) {}
};
struct BSMultiBoundOBB : BSMultiBoundAABB {
  virtual ~BSMultiBoundOBB();
  NiMatrix3 rotation;
  BSMultiBoundOBB(const Point &p, const Point &half, const NiMatrix3 &m)
      : BSMultiBoundAABB(p, half), rotation(m) {}
};
struct Bound {
  char sceneState[0x18];
  NiPointer<BSMultiBoundShape> shape;
};
extern Bound *BSMultiBound_ctor(void *);
struct ReleaseQueue {
  char state[24];
};
extern void BSResource_EntryQueue_Push_NiTexture(ReleaseQueue *, Texture *);
struct ReleaseBuckets {
  ReleaseQueue queues[64];
  volatile unsigned current;
  void enqueue(Texture *entry, unsigned ix) {
    BSResource_EntryQueue_Push_NiTexture(&queues[ix % 64], entry);
  }
  void release(Texture *entry) { enqueue(entry, current + 63); }
};
struct ResourceManager {
  char state[0x22700];
  ReleaseBuckets pending;
};
extern ResourceManager *BSTSingletonSDMBase_pinstanceS_BSTextureDB;
extern bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(Texture *);

struct TextureRef {
  Texture *texture;
  TextureRef() : texture(0) {}
  void take(TextureRef &other) {
    Texture *old = texture;
    if (other.texture != old) {
      TextureRef transferred;
      std::swap(transferred.texture, other.texture);
      *this = transferred;
      if (old) {
        ResourceManager *manager = BSTSingletonSDMBase_pinstanceS_BSTextureDB;
        if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(old))
          manager->pending.release(old);
      }
    }
  }
};
namespace BSDeferredDecal {
struct BSDFDecal : NiRefObject {
  virtual ~BSDFDecal();
  TextureRef textures[10];
  NiPointer<NiRefObject> parent;
  Bound *bound;
  NiMatrix3 rotation;
  Point position;
  __declspec(align(16)) Point dimensions;
  float falloff, opacity;
  unsigned short layer;
  unsigned char flags, mode, age, fade;
  unsigned short state;
  unsigned char channel;
  BSDFDecal(const Point &, const NiMatrix3 &, float, float, float, TextureRef *,
            unsigned char, unsigned short, NiRefObject *, float, unsigned char,
            unsigned char);
};
} // namespace BSDeferredDecal
// Constructs a deferred decal and its bounding box.
// src: PC_PDB_2019 0x14280ddc0
BSDeferredDecal::BSDFDecal::BSDFDecal(
    const Point &aOrigin, const NiMatrix3 &aProjection, float afWidth, float afHeight, float afDepth,
    TextureRef *ahTextureHandles, unsigned char aucSubTex, unsigned short auiStencilRef,
    NiRefObject *apDynamicObject, float aParallaxOcclusionScale, unsigned char aParallaxOcclusionShadows,
    unsigned char aMaxParralaxOcclusionSteps)
    : parent(apDynamicObject), rotation(aProjection), position(aOrigin) {
  opacity = 1.f;
  dimensions.x = afWidth;
  dimensions.y = afHeight;
  dimensions.z = afDepth;
  falloff = aParallaxOcclusionScale;
  layer = auiStencilRef;
  flags = aucSubTex;
  mode = aMaxParralaxOcclusionSteps;
  age = 0;
  fade = 1;
  state = 0;
  channel = aParallaxOcclusionShadows;
  // Q14: explicit stride offset keeps SIB base/index order [rdi + r15 + 0x10].
  ptrdiff_t decalDelta =
      reinterpret_cast<char *>(this) - reinterpret_cast<char *>(ahTextureHandles);
  for (unsigned i = 0; i < 10; ++i) {
    TextureRef *srcSlot = ahTextureHandles + i;
    TextureRef *dstSlot = reinterpret_cast<TextureRef *>(
        reinterpret_cast<char *>(srcSlot) + decalDelta +
        offsetof(BSDFDecal, textures));
    dstSlot->take(*srcSlot);
  }
  if (auiStencilRef == 0) {
    void *mem = allocate(sizeof(Bound), 0, false);
    bound = mem ? BSMultiBound_ctor(mem) : 0;
    void *storage = allocate(sizeof(BSMultiBoundOBB), 16, true);
    BSMultiBoundOBB *box =
        storage
            ? new (storage)
                  BSMultiBoundOBB(position,
                                  Point(dimensions.x * .5f, dimensions.y * .5f,
                                        dimensions.z * .5f),
                                  rotation)
            : 0;
    bound->shape.set(box);
  } else
    bound = 0;
}
}   // namespace ns_BSDeferredDecal_BSDFDecal_ctor_float

// @f4 0x14280e140  bsshader/ShadowSceneNode.cpp:155
namespace ns_BSDeferredDecal_BSDFDecal_ctor_DECAL_CREATION_DATA {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager *, int *);
extern void *MemoryManager_Allocate(MemoryManager *, size_t, unsigned, bool);
static inline void *allocate(size_t bytes, unsigned alignment, bool aligned) {
  if (MemoryManager_Instance_uiinitFence != 2)
    MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
  return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, bytes, alignment, aligned);
}
extern long NiRefObject_ms_uiObjects;
struct NiRefObject {
  virtual ~NiRefObject();
  virtual void DeleteThis();
  long references;
  NiRefObject() : references(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
};
template <class T> struct NiPointer {
  T *object;
  NiPointer(const NiPointer &rhs) : object(rhs.object) {
    T *next = rhs.object;
    if (next)
      _InterlockedIncrement(&next->references);
    object = next;
  }
  void set(T *next) {
    T *old = object;
    if (old != next) {
      if (next)
        _InterlockedIncrement(&next->references);
      object = next;
      if (old && !_InterlockedDecrement(&old->references))
        old->DeleteThis();
    }
  }
};
struct Point {
  float x, y, z;
  Point() {}
  Point(float a, float b, float c) : x(a), y(b), z(c) {}
  Point(const Point &p) : x(p.x), y(p.y), z(p.z) {}
};
struct NiMatrix3 {
  __m128 row[3];
  NiMatrix3(const NiMatrix3 &other) {
    _mm_store_ps((float *)&row[0], _mm_load_ps((const float *)&other.row[0]));
    _mm_store_ps((float *)&row[1], _mm_load_ps((const float *)&other.row[1]));
    _mm_store_ps((float *)&row[2], _mm_load_ps((const float *)&other.row[2]));
  }
};
struct BSMultiBoundShape;
extern void BSMultiBoundShape_ctor(BSMultiBoundShape *);
struct __declspec(novtable) BSMultiBoundShape {
  virtual ~BSMultiBoundShape();
  virtual void DeleteThis();
  long references;
  unsigned shapeState[4];
  BSMultiBoundShape() { BSMultiBoundShape_ctor(this); }
};

struct BSMultiBoundAABB : BSMultiBoundShape {
  virtual ~BSMultiBoundAABB();
  __declspec(align(16)) Point center;
  __declspec(align(16)) Point extents;
  BSMultiBoundAABB(const Point &p, const Point &half)
      : center(p), extents(half) {}
};
struct BSMultiBoundOBB : BSMultiBoundAABB {
  virtual ~BSMultiBoundOBB();
  NiMatrix3 rotation;
  BSMultiBoundOBB(const Point &p, const Point &half, const NiMatrix3 &m)
      : BSMultiBoundAABB(p, half), rotation(m) {}
};
struct Bound {
  char sceneState[0x18];
  NiPointer<BSMultiBoundShape> shape;
};
extern Bound *BSMultiBound_ctor(void *);
struct ReleaseQueue {
  char state[24];
};
extern void BSResource_EntryQueue_Push_NiTexture(ReleaseQueue *, Texture *);
struct ReleaseBuckets {
  ReleaseQueue queues[64];
  volatile unsigned current;
  void enqueue(Texture *entry, unsigned ix) {
    BSResource_EntryQueue_Push_NiTexture(&queues[ix % 64], entry);
  }
  void release(Texture *entry) { enqueue(entry, current + 63); }
};
struct ResourceManager {
  char state[0x22700];
  ReleaseBuckets pending;
};
extern ResourceManager *BSTSingletonSDMBase_pinstanceS_BSTextureDB;
extern bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(Texture *);

struct TextureRef {
  Texture *texture;
  TextureRef() : texture(0) {}
  void take(TextureRef &other) {
    Texture *old = texture;
    if (other.texture != old) {
      TextureRef transferred;
      std::swap(transferred.texture, other.texture);
      *this = transferred;
      if (old) {
        ResourceManager *manager = BSTSingletonSDMBase_pinstanceS_BSTextureDB;
        if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(old))
          manager->pending.release(old);
      }
    }
  }
};
struct DecalData {
  char placement[0x68];
  NiPointer<NiRefObject> parent;
  char attachment[0x1c];
  Point dimensions;
  char materialState[8];
  float falloff;
  char surface[0x28];
  unsigned char flags, blend, channel, modes[3], mode;
  char renderFlags[0xe1 - 0xd3];
  unsigned char fade;
};
namespace BSDeferredDecal {
struct BSDFDecal : NiRefObject {
  virtual ~BSDFDecal();
  TextureRef textures[10];
  NiPointer<NiRefObject> parent;
  Bound *bound;
  NiMatrix3 rotation;
  Point position;
  __declspec(align(16)) Point dimensions;
  float falloff, opacity;
  unsigned short layer;
  unsigned char flags, mode, age, fade;
  unsigned short state;
  unsigned char channel;
  BSDFDecal(const Point &, const NiMatrix3 &, const DecalData &, TextureRef *,
            unsigned short);
};
} // namespace BSDeferredDecal
// Constructs a deferred decal and its bounds from the creation data.
// src: PC_PDB_2019 0x14280e140
BSDeferredDecal::BSDFDecal::BSDFDecal(const Point &aOrigin, const NiMatrix3 &aProjection,
                                     const DecalData &arDecalData, TextureRef *ahTextureHandles,
                                     unsigned short auiStencilRef)
    : parent(arDecalData.parent), rotation(aProjection), position(aOrigin),
      dimensions(arDecalData.dimensions), falloff(arDecalData.falloff), opacity(1.f),
      layer(auiStencilRef), flags(arDecalData.flags), mode(arDecalData.mode), age(0),
      fade(arDecalData.fade), state(0), channel(arDecalData.channel) {
  for (unsigned i = 0; i < 10; ++i)
    textures[i].take(ahTextureHandles[i]);
  if (auiStencilRef == 0) {
    void *mem = allocate(sizeof(Bound), 0, false);
    bound = mem ? BSMultiBound_ctor(mem) : 0;
    void *storage = allocate(sizeof(BSMultiBoundOBB), 16, true);
    BSMultiBoundOBB *box =
        storage
            ? new (storage)
                  BSMultiBoundOBB(position,
                                  Point(dimensions.x * .5f, dimensions.y * .5f,
                                        dimensions.z * .5f),
                                  rotation)
            : 0;
    bound->shape.set(box);
  } else
    bound = 0;
}
}   // namespace ns_BSDeferredDecal_BSDFDecal_ctor_DECAL_CREATION_DATA

// @f4 0x14280e4d0  bsshader/ShadowSceneNode.cpp:174
#pragma push_macro("NIREFOBJECT_SPECIAL_MEMBERS")
namespace ns_BSDeferredDecal_BSDFDecal_dtor {
#define NIREFOBJECT_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x14280e4d0
// BSDeferredDecal::BSDFDecal::~BSDFDecal (BSShader/ShadowSceneNode.cpp)
//
// Deletes the multibound, then the members go in reverse order: the dynamic
// object reference and the ten texture handles, and last the NiRefObject base
// (the inline form of its destructor, enabled by the define above).


namespace BSResource
{
    struct EntryBase;

    struct EntryDBBaseUtil
    {
        static bool ReleaseEntryAction(EntryBase* apEntry);
    };
}

// One of the queues the texture database parks released entries in.
struct TextureEntryQueue
{
    void* pHead;   // 0x00
    void* pTail;   // 0x08
    void* pLock;   // 0x10
};

void BSResource_EntryQueue_Push_NiTexture(TextureEntryQueue* apQueue, BSResource::EntryBase* apEntry);   // BSResource::EntryQueue<...>::Push

// The database's ring of release queues and the index of the one in use.
struct TextureEntryQueueRing
{
    enum { QUEUE_COUNT = 64 };

    // A released entry goes on the queue before the current one.
    void PushReleased(BSResource::EntryBase* apEntry)
    {
        // Q14: the un-wrapped index is given a second use (the range hint), which
        // keeps the add and the wrap as two separate steps.
        unsigned int uiIndex = uiCurrentQueue + (QUEUE_COUNT - 1);
        __assume(uiIndex < 2 * QUEUE_COUNT);
        BSResource_EntryQueue_Push_NiTexture(&aQueues[uiIndex % QUEUE_COUNT], apEntry);
    }

    TextureEntryQueue aQueues[QUEUE_COUNT];   // 0x000
    unsigned int      uiCurrentQueue;         // 0x600
};

// BSResource::EntryDB<BSTextureDB::DBTraits>, as far as this function uses it.
struct TextureEntryDB
{
    unsigned char         pad_00000[0x22700];
    TextureEntryQueueRing kReleaseQueues;     // 0x22700
};

extern TextureEntryDB* BSTSingletonSDMBase_pinstanceS_BSTextureDB;   // BSResource::EntryDB<BSTextureDB::DBTraits> instance pointer

// BSResource::RHandleType<Entry<NiPointer<NiTexture>>, EntryDB<BSTextureDB::DBTraits>>:
// a counted reference to a texture database entry.
class TextureHandle
{
public:
    ~TextureHandle()
    {
        if (pEntry)
            Release(pEntry);
    }

    static void Release(BSResource::EntryBase* apEntry)
    {
        TextureEntryDB* pDB = BSTSingletonSDMBase_pinstanceS_BSTextureDB;
        if (BSResource::EntryDBBaseUtil::ReleaseEntryAction(apEntry))
            pDB->kReleaseQueues.PushReleased(apEntry);
    }

    BSResource::EntryBase* pEntry;   // 0x0
};


namespace BSDeferredDecal
{
    class BSDFDecal : public NiRefObject
    {
    public:
        virtual ~BSDFDecal();

        TextureHandle          hTextureHandles[10];   // 0x10
        NiPointer<NiRefObject> spDynamicObject;       // 0x60 NiPointer<NiAVObject>
        BSMultiBound*          pMultibound;           // 0x68
    };
}

BSDeferredDecal::BSDFDecal::~BSDFDecal()
{
    if (pMultibound)
    {
        delete pMultibound;
        pMultibound = 0;
    }
}
}   // namespace ns_BSDeferredDecal_BSDFDecal_dtor
#pragma pop_macro("NIREFOBJECT_SPECIAL_MEMBERS")

// @f4 0x14280e5b0  bsshader/ShadowSceneNode.cpp:191
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
namespace ns_ShadowSceneNode_ctor {
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS

extern __declspec(thread) uint32_t etMemContextS;   // the thread's memory context
extern uint32_t BSShadowDirectionalLight_Compute_iDirShadowSplits_uValue_str;


extern NiPoint3 NiPoint3_ZERO;   // NiPoint3::ZERO
extern NiColor NiColor_BLACK;    // NiColor::WHITE

BSFixedString* BSFixedString_ctor_char(BSFixedString* apThis, const char* apString);   // BSFixedString(const char*)
void BSFixedString_dtor(BSFixedString* apThis);                                  // ~BSFixedString()

class AutoMemContext {
public:
    AutoMemContext(unsigned int auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~AutoMemContext() { etMemContextS = uiPrevious; }

    unsigned int uiPrevious;
};


template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArray() {}
    BSTArray(uint32_t auiCount)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> kFunctor(this);
        InitialReserve(kFunctor, auiCount, sizeof(T));
    }
    ~BSTArray();

    void DestructItems(uint32_t auiStart, uint32_t auiCount)
    {
        T* pItem = static_cast<T*>(data) + auiStart;
        for (uint32_t i = 0; i < auiCount; ++i, ++pItem)
            pItem->~T();
    }
    void Clear()
    {
        if (data) {
            if (size)
                DestructItems(0, size);
            Deallocate();
            size = 0;
        }
    }
    void SetSize(uint32_t auiSize)
    {
        bool bOk = true;
        if (size != auiSize && capacity < auiSize) {
            if (capacity == 0)
                bOk = Allocate(auiSize, sizeof(T));
            else
                bOk = Reallocate(auiSize, size, 0, 0, sizeof(T));
        }
        if (bOk)
            size = auiSize;
    }
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(data)[auiIndex]; }
};

class NiObjectNET : public NiRefObject {
};

void NiObjectNET_SetName_2(NiObjectNET* apThis, const BSFixedString& arName);   // NiObjectNET::SetName

class NiAVObject : public NiObjectNET {
public:
    uint8_t pad_0010[0xbc - 0x10];
    float fLocalScale;                 // 0xbc
    uint8_t pad_00c0[0x108 - 0xc0];
    volatile uint64_t uiFlags;         // 0x108
    uint8_t pad_0110[0x120 - 0x110];
};

class NiNode : public NiAVObject {
public:
    NiNode(unsigned int auiChildren);

    uint8_t pad_0120[0x140 - 0x120];
};

class NiLight : public NiAVObject {
public:
    void SetDiffuseColor(const NiColor& arColor) { kDiff = arColor; }
    void SetSpecularColor(const NiColor& arColor) { kSpec = arColor; }

    NiColor kDiff;                     // 0x120 (fields from the base's tail)
    NiColor kSpec;                     // 0x12c
    uint8_t pad_0138[0x190 - 0x138];
};

class NiDirectionalLight : public NiLight {
public:
    NiDirectionalLight();
    static void* operator new(size_t uiSize) { return MemoryManager::Instance().Allocate(uiSize, 0x10, true); }
    static void operator delete(void* pMem) { MemoryManager::Instance().Deallocate(pMem, true); }
};

class BSLight : public NiRefObject {
public:
    BSLight();
    static void* operator new(size_t uiSize) { return MemoryManager::Instance().Allocate(uiSize, 0x10, true); }
    static void operator delete(void* pMem) { MemoryManager::Instance().Deallocate(pMem, true); }
    virtual void SetLight(NiLight* apLight);

    uint8_t pad_0010[0x190 - 0x10];
};

class BSShadowLight : public BSLight {
public:
    void SetGodrayEmitter(bool abEmitter);
    void SetGodrayNearClipDistance(float afDistance);
};

void BSShadowLight_SetGodrayNearClipDistance(BSShadowLight* apLight, float afValue);
void BSShadowLight_SetGodrayGridResolution(BSShadowLight* apLight, unsigned int auiValue);

class BSShadowDirectionalLight : public BSShadowLight {
public:
    BSShadowDirectionalLight(unsigned int auiShadowMapIndex);

    uint8_t pad_0190[0x2e0 - 0x190];
};

class BSFogProperty : public NiRefObject {
public:
    BSFogProperty();
    static void* operator new(size_t uiSize) { return MemoryManager::Instance().Allocate(uiSize, 0, false); }
    static void operator delete(void* pMem) { MemoryManager::Instance().Deallocate(pMem, false); }

    uint8_t pad_0010[0x30 - 0x10];
    NiColor kNearColor;                // 0x30
    NiColor kFarColor;                 // 0x3c
    uint64_t uiFlags;                  // 0x48
    float fNear;                       // 0x50
    float fFar;                        // 0x54
    uint8_t pad_0058[0x70 - 0x58];

    void SetFogDistances(float afNear, float afFar) { fNear = afNear; fFar = afFar; }
    NiColor kHighColor;                // 0x70
    uint8_t pad_007c[0x88 - 0x7c];
};

class SpinLock : public BSSpinLock {
public:
    SpinLock() { owningThread = 0; lockCount = 0; }
};

class NonReentrantSpinLock : public BSNonReentrantSpinLock {
public:
    NonReentrantSpinLock() { uiLock = 0; }
};

class NiTexture : public NiRefObject {};
namespace BSDeferredDecal { class BSDFDecal : public NiRefObject {}; }

class ShadowSceneNode : public NiNode {
public:
    ShadowSceneNode(unsigned int auiLightQueueAddSize, unsigned int auiLightQueueRemoveSize);
    virtual ~ShadowSceneNode();

    bool bFrustumAddedToVis;                                     // 0x140
    float fStoredFarClip;                                        // 0x144
    unsigned int uiVisibleNonShadowLights;                       // 0x148
    unsigned int uiVisibleShadowLights;                          // 0x14c
    unsigned int uiVisibleAmbientLights;                         // 0x150
    BSTArray<NiPointer<BSLight> > lLightList;                    // 0x158
    BSTArray<NiPointer<BSLight> > lShadowLightList;              // 0x170
    BSTArray<NiPointer<BSLight> > lAmbientLightList;             // 0x188
    BSTArray<NiPointer<BSLight> > lLightQueueAdd;                // 0x1a0
    BSTArray<NiPointer<BSLight> > lLightQueueRemove;             // 0x1b8
    SpinLock SSNLightQueueCrit;                                  // 0x1d0
    BSTArray<NiPointer<BSDeferredDecal::BSDFDecal> > DecalList;  // 0x1d8
    NonReentrantSpinLock DecalListLock;                          // 0x1f0
    BSLight* pSunLight;                                          // 0x1f8
    BSLight* pCloudSunLight;                                     // 0x200
    BSShadowDirectionalLight* pSunShadowLight;                   // 0x208
    BSLight* pLocalSunLight;                                     // 0x210
    NiPoint3 AverageLightPos;                                    // 0x218
    unsigned char cSceneGraphIndex;                              // 0x224
    bool bDisableLightUpdate;                                    // 0x225
    bool bWireframe;                                             // 0x226
    bool bOpaqueWireframe;                                       // 0x227
    bool bAlwaysUpdateLights;                                    // 0x228
    NiPointer<BSFogProperty> spFog;                              // 0x230
    BSPortalGraph* pBSPortalGraph;                               // 0x238
    BSTArray<BSShadowLight*> lShadowLightAccum;                  // 0x240
    unsigned int ui1stPersonShadowMask;                          // 0x258
    float kPrevViewProjTransform[32];                            // 0x25c
    NiPoint3 kPrevViewTranslate[2];                              // 0x2dc
    unsigned int uiPrevTransformIndex;                           // 0x2f4
    float fWorldWetnessLevel;                                    // 0x2f8
    float fWorldRainLevel;                                       // 0x2fc
    NiPoint3 kLightingOffset;                                    // 0x300
    NiPoint3 kEyePosition;                                       // 0x30c
    bool bAllowLightRemoveQueues;                                // 0x318
    NiPointer<NiTexture> spWetnessEnvMap;                        // 0x320
    float fWindMagnitude;                                        // 0x328
};

// src: PC_PDB_2019 0x14280e5b0
ShadowSceneNode::ShadowSceneNode(unsigned int auiLightQueueAddSize, unsigned int auiLightQueueRemoveSize)
    : NiNode(0), lLightQueueAdd(auiLightQueueAddSize), lLightQueueRemove(auiLightQueueRemoveSize)
{
    AutoMemContext kContext(0x1b);
    BSFixedString kName;
    NiObjectNET_SetName_2(this, *BSFixedString_ctor_char(&kName, "shadow scene node"));
    BSFixedString_dtor(&kName);

    lLightList.Clear();
    bDisableLightUpdate = false;
    kEyePosition = NiPoint3_ZERO;
    pBSPortalGraph = 0;
    uiPrevTransformIndex = 0;

    NiDirectionalLight* pDirLight = new NiDirectionalLight;
    pDirLight->SetDiffuseColor(NiColor_BLACK);
    pDirLight->SetSpecularColor(NiColor_BLACK);

    pSunLight = new BSLight;
    pSunLight->SetLight(pDirLight);
    pCloudSunLight = 0;
    pLocalSunLight = 0;

    unsigned int uiShadowMapIndex = BSShadowDirectionalLight_Compute_iDirShadowSplits_uValue_str;
    pSunShadowLight = new BSShadowDirectionalLight(uiShadowMapIndex);
    pSunShadowLight->SetLight(pDirLight);
    pSunShadowLight->SetGodrayEmitter(true);
    pSunShadowLight->SetGodrayNearClipDistance(1.0f);
    BSShadowLight_SetGodrayNearClipDistance(pSunShadowLight, 0.0f);
    BSShadowLight_SetGodrayGridResolution(pSunShadowLight, 0x40);

    lShadowLightAccum.SetSize(10);
    for (uint32_t i = 0; i < 10; ++i)
        lShadowLightAccum[i] = 0;

    uiFlags |= 0x800;
    fLocalScale = 1.0f;
    uiFlags |= 0x2000;
    bWireframe = false;
    bOpaqueWireframe = false;
    bAlwaysUpdateLights = false;
    kLightingOffset = NiPoint3_ZERO;
    bAllowLightRemoveQueues = true;
    ui1stPersonShadowMask = 0;
    fWindMagnitude = 3.0f;

    spFog = new BSFogProperty;
    spFog->uiFlags = 0;
    spFog->SetFogDistances(500000.0f, 500000.0f);
    NiColor kGrey = { 0.5f, 0.5f, 0.5f };
    spFog->kNearColor = kGrey;
    spFog->kFarColor = kGrey;
    spFog->kHighColor = kGrey;

    fWorldWetnessLevel = 0.0f;
    fWorldRainLevel = 0.0f;
    uiVisibleNonShadowLights = 0;
    uiVisibleShadowLights = 0;
}
}   // namespace ns_ShadowSceneNode_ctor
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")

// @f4 0x14280f950  bsshader/ShadowSceneNode.cpp:864
namespace ns_ShadowSceneNode_AddQueuedLight {
// src: PC_PDB_2019 0x14280f950

extern "C" __declspec(thread) unsigned int etMemContextS;
class MemoryContext
{
public:
    MemoryContext(unsigned int context) : previous(etMemContextS) { etMemContextS = context; }
    ~MemoryContext() { etMemContextS = previous; }
private:
    unsigned int previous;
};

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    long refCount;
};
template<class T> class NiPointer
{
public:
    NiPointer(T* value) : ptr(value) { if (value) _InterlockedIncrement(&value->refCount); }
    T* ptr;
};
class NiLight;
class BSLight : public NiRefObject
{
public:
    virtual void SetLight(NiLight*);
    virtual bool IsShadowLight() const;
    unsigned char prefix[168];
    NiPointer<NiLight> spLight;
    unsigned char properties[177];
    bool bAmbientLight;
    unsigned char rest[30];
};
template<class T> class BSTArray
{
public:
    BSTArrayHeapAllocator allocator;
    BSTArrayBase count;
    class iterator
    {
    public:
        explicit iterator(T* p) : current(p) {}
        T& operator*() const { return *current; }
        iterator& operator++() { ++current; return *this; }
        bool operator!=(const iterator& other) const { return current != other.current; }
        T* current;
    };
    bool empty() const { return count.size == 0; }
    iterator begin() { return iterator(empty() ? 0 : static_cast<T*>(allocator.data)); }
    iterator end() { return iterator(empty() ? 0 : static_cast<T*>(allocator.data) + count.size); }
    template<class U> void Emplace(U* value)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
        unsigned int index = count.AddUninitialized(functor, allocator.capacity, sizeof(T));
        if (index != ~0u)
            new (static_cast<T*>(allocator.data) + index) T(value);
    }
};
class NiNode { public: unsigned char state[344]; };
class ShadowSceneNode : public NiNode
{
public:
    BSTArray<NiPointer<BSLight> > lLightList, lShadowLightList, lAmbientLightList;
    unsigned char sceneState[400];
    BSLight* AddQueuedLight(BSLight* apLight);
    void UpdateQueuedLight(BSLight*);
};
static_assert(sizeof(BSLight) == 400, "packet light layout");
static_assert(sizeof(ShadowSceneNode) == 816, "packet node layout");

BSLight* ShadowSceneNode::AddQueuedLight(BSLight* apLight)
{
    MemoryContext context(27);
    BSTArray<NiPointer<BSLight> >* list = &lLightList;
    if (apLight->IsShadowLight())
        list = &lShadowLightList;
    else if (apLight->bAmbientLight)
        list = &lAmbientLightList;
    auto&& it = list->begin();
    auto&& last = list->end();
    for (; it != last; ++it)
    {
        BSLight* current = (*it).ptr;
        if (current && current->spLight.ptr == apLight->spLight.ptr)
            return current;
    }
    list->Emplace(apLight);
    UpdateQueuedLight(apLight);
    return 0;
}
}   // namespace ns_ShadowSceneNode_AddQueuedLight

// @f4 0x14280fe80  bsshader/ShadowSceneNode.cpp:1124
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
namespace ns_ShadowSceneNode_RemoveLight_NiPointer {
#define BSTARRAYHEAP_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x14280fe80 (function name, parameter and local names)
// src: PDB 1.10.155 (class, member, method, parameter and enumerator names, layouts and virtual slots of the
// stand-in types; untouched ranges are gaps named by their offset)

namespace BSContainer
{
// src: PDB 1.10.155 (enum ForEachResult)
enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};
}

// src: PDB 1.10.155 (the enumerator this function uses, with its literal value)
enum MEM_CONTEXT
{
    MC_RENDER_SHADOWS = 0x1b
};

// The thread's present memory context (src: PDB 1.10.155); a thread-local the shared map does not name
extern __declspec(thread) MEM_CONTEXT etMemContextS;

// src: PDB 1.10.155 (member, the constructor, the destructor, Enter, Leave and their parameters): the thread's memory
// context is set for the scope and the old one put back at its end; the other arguments do not change the code
class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT memContext, bool overridable, const char* apFile, int aiLine)
    {
        Enter(memContext, overridable, apFile, aiLine);
    }
    ~AutoMemContext() { Leave(); }

    void Enter(MEM_CONTEXT memContext, bool, const char*, int)
    {
        iOldMemContext = etMemContextS;
        etMemContextS = memContext;
    }
    void Leave() { etMemContextS = iOldMemContext; }

private:
    MEM_CONTEXT iOldMemContext;
};

class NiLight;


// src: PDB 1.10.155 (base, virtual destructor, the spLight member at its offset, GetLight; the size, 0x190)
class BSLight : public NiRefObject
{
public:
    virtual ~BSLight();

    NiLight* GetLight() const { return spLight; }

private:
    uint8_t unknown010[0xa8];
    NiPointer<NiLight> spLight;
    uint8_t unknown0c0[0xd0];
};

// src: PDB 1.10.155 (class template, member, the constructors, the comparison, the dereference and the increment)
template <class TIteratorValue>
class BSTArrayIterator : public BSTIteratorBase
{
public:
    BSTArrayIterator(TIteratorValue* apCurrent) : pCurrent(apCurrent) {}
    BSTArrayIterator(const BSTArrayIterator& aIt) : pCurrent(aIt.pCurrent) {}
    template <class TIteratorArray>
    BSTArrayIterator(TIteratorArray& arArray, unsigned int aiIndex)
    {
        if (arArray.size == 0)
            pCurrent = 0;
        else
            pCurrent = static_cast<TIteratorValue*>(arArray.QBuffer()) + aiIndex;
    }

    bool operator!=(const BSTArrayIterator& arOther) const { return pCurrent != arOther.pCurrent; }
    TIteratorValue& operator*() const { return *pCurrent; }
    BSTArrayIterator& operator++()
    {
        ++pCurrent;
        return *this;
    }

    TIteratorValue* pCurrent;
};

// src: PDB 1.10.155 (class template, bases, begin, end, Add, Remove, RemoveAt, the private GetIndex and ConditionalRemove with their parameters)
template <class TArrayValue, class TArrayAllocator>
class BSTArray : public TArrayAllocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<TArrayValue> iterator;

    iterator begin() { return iterator(size == 0 ? 0 : static_cast<TArrayValue*>(this->QBuffer())); }
    iterator end() { return iterator(size == 0 ? 0 : static_cast<TArrayValue*>(this->QBuffer()) + size); }

    unsigned int Add(const TArrayValue& aValue);
    void Remove(unsigned int aiIndex, unsigned int aiHowMany);

    iterator RemoveAt(iterator aWhere)
    {
        const unsigned int uiIndex = GetIndex(aWhere);
        Remove(uiIndex, 1);
        return iterator(*this, uiIndex);
    }

    // __forceinline: measured need; written as a plain inline member the call stays out of line here (225 B against the game's 409 B).
    template <class TConditionalRemoveFunctor>
    __forceinline void ConditionalRemove(TConditionalRemoveFunctor& aFunctor)
    {
        iterator it = begin();
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        while (it != end() && eResult == BSContainer::kContinue)
        {
            bool bshouldDelete = false;
            eResult = aFunctor(*it, bshouldDelete);
            if (bshouldDelete)
                it = RemoveAt(it);
            else
                ++it;
        }
    }

private:
    unsigned int GetIndex(iterator aWhere)
    {
        return static_cast<unsigned int>(aWhere.pCurrent - static_cast<TArrayValue*>(this->QBuffer()));
    }
};

// src: PDB 1.10.155 (the members lLightQueueAdd, lLightQueueRemove, SSNLightQueueCrit and bAllowLightRemoveQueues at their offsets; the size, 0x330; the other ranges are gaps named by their offset)
class ShadowSceneNode
{
public:
    void RemoveLight(const NiPointer<BSLight>& apSSLight);

private:
    uint8_t unknown000[0x1a0];
    BSTArray<NiPointer<BSLight>, BSTArrayHeapAllocator> lLightQueueAdd;
    BSTArray<NiPointer<BSLight>, BSTArrayHeapAllocator> lLightQueueRemove;
    BSSpinLock SSNLightQueueCrit;
    uint8_t unknown1d8[0x140];
    bool bAllowLightRemoveQueues;
    uint8_t unknown319[0x17];
};

// Removes the light from the add queue if it is queued there (settling for the same underlying light), otherwise queues
// it for removal instead.
void ShadowSceneNode::RemoveLight(const NiPointer<BSLight>& apSSLight)
{
    bool bfound = false;

    if (!apSSLight)
        return;

    if (!bAllowLightRemoveQueues)
        return;

    SSNLightQueueCrit.Lock(0);

    bfound = false;
    auto removeQueued = [&](const NiPointer<BSLight>& apLight, bool& abShouldDelete) -> BSContainer::ForEachResult {
        if (apLight && (apLight->GetLight() == apSSLight->GetLight() || apLight == apSSLight))
        {
            abShouldDelete = true;
            bfound = true;
        }
        return BSContainer::kContinue;
    };
    lLightQueueAdd.ConditionalRemove(removeQueued);

    if (!bfound)
    {
        AutoMemContext memContext(MC_RENDER_SHADOWS, false, __FILE__, __LINE__);
        lLightQueueRemove.Add(apSSLight);
    }

    SSNLightQueueCrit.Unlock();
}
}   // namespace ns_ShadowSceneNode_RemoveLight_NiPointer
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")

// @f4 0x1428101e0  bsshader/ShadowSceneNode.cpp:1270
namespace ns_ShadowSceneNode_ProcessQueuedLights {



template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    typedef BSTArrayIterator<T> Iterator;
    __forceinline Iterator begin() {
        T* first = 0;
        if (size) first = static_cast<T*>(this->data);
        return Iterator(first);
    }
    __forceinline Iterator end() { return Iterator(!size ? 0 : static_cast<T*>(this->data) + size); }
    void DestructItems(unsigned aiStartIndex, unsigned aiCount) {
        T* next = static_cast<T*>(this->data) + aiStartIndex;
        for (unsigned i = 0; i < aiCount; ++i, ++next)
            next->~T();
    }
    void Clear() {
        if (this->data) {
            DestructItems(0, size);
            this->Deallocate();
            size = 0;
        }
    }
};



class ShadowSceneNode : public NiNode {
public:
    void ProcessQueuedLights(BSCullingProcess* apCullingProcess);
    BSLight* AddQueuedLight(BSLight* apLight);
    void RemoveQueuedLight(const NiPointer<BSLight>& apSSLight);

protected:
    unsigned int UpdateLightList(BSTArray<NiPointer<BSLight>, BSTArrayHeapAllocator>& arLightList, BSCullingProcess* apCullingProcess);

public:
    bool bFrustumAddedToVis;
    float fStoredFarClip;
    unsigned int uiVisibleNonShadowLights;
    unsigned int uiVisibleShadowLights;
    unsigned int uiVisibleAmbientLights;
    BSTArray<NiPointer<BSLight>, BSTArrayHeapAllocator> lLightList;
    BSTArray<NiPointer<BSLight>, BSTArrayHeapAllocator> lShadowLightList;
    BSTArray<NiPointer<BSLight>, BSTArrayHeapAllocator> lAmbientLightList;
    BSTArray<NiPointer<BSLight>, BSTArrayHeapAllocator> lLightQueueAdd;
    BSTArray<NiPointer<BSLight>, BSTArrayHeapAllocator> lLightQueueRemove;
    BSSpinLock SSNLightQueueCrit;
    char pad1d8[0x225 - 0x1d8];
    bool bDisableLightUpdate;
    char pad226[0x318 - 0x226];
    bool bAllowLightRemoveQueues;
};

// src: PC_PDB_2019 0x1428101e0
void ShadowSceneNode::ProcessQueuedLights(BSCullingProcess* apCullingProcess)
{
    SSNLightQueueCrit.Lock();
    for (NiPointer<BSLight>& spLight : lLightQueueAdd) {
        if (spLight)
            AddQueuedLight(spLight);
    }
    for (NiPointer<BSLight>& spLight : lLightQueueRemove) {
        if (spLight)
            RemoveQueuedLight(spLight);
    }
    lLightQueueAdd.Clear();
    lLightQueueRemove.Clear();
    bAllowLightRemoveQueues = true;
    if (!bDisableLightUpdate) {
        uiVisibleNonShadowLights = UpdateLightList(lLightList, apCullingProcess);
        uiVisibleShadowLights = UpdateLightList(lShadowLightList, apCullingProcess);
        uiVisibleAmbientLights = UpdateLightList(lAmbientLightList, apCullingProcess);
    }
    SSNLightQueueCrit.Unlock();
}
}   // namespace ns_ShadowSceneNode_ProcessQueuedLights

// @f4 0x142810960  bsshader/ShadowSceneNode.cpp:1916
namespace ns_ShadowSceneNode_UpdateQueuedLight {
// src: PC_PDB_2019 0x142810960

extern "C" __declspec(thread) unsigned int etMemContextS;
extern const float real_3d4ccccd;
extern const NiPoint3 NiPoint3_ZERO;

class MemoryContext {
public:
    MemoryContext(unsigned int context) : previous(etMemContextS) { etMemContextS = context; }
    ~MemoryContext() { etMemContextS = previous; }
private:
    unsigned int previous;
};


template <class T>
class NiPointer {
public:
    T* ptr;
};

class NiBound {
public:
    NiBound() : m_kCenter(NiPoint3_ZERO), m_iRadius(0) {}
    void SetCenterAndRadius(const NiPoint3& arCenter, float afRadius)
    {
        m_kCenter = arCenter;
        m_fRadius = afRadius;
    }
    NiPoint3 m_kCenter;
    union {
        float m_fRadius;
        int m_iRadius;
    };
};

class BSLight;
class BSPortalGraph;
class ShadowSceneNode;

extern ShadowSceneNode* BSShaderManager_St;

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    class iterator {
    public:
        explicit iterator(T* p) : current(p) {}
        T& operator*() const { return *current; }
        iterator& operator++() { ++current; return *this; }
        bool operator!=(const iterator& other) const { return current != other.current; }
        T* current;
    };

    bool empty() const { return size == 0; }
    iterator begin() { return iterator(empty() ? 0 : static_cast<T*>(this->data)); }
    iterator end() { return iterator(empty() ? 0 : static_cast<T*>(this->data) + size); }

    void Clear(bool abFreeMemory);

    int Find(const T& arKey) const
    {
        int iResult = -1;
        for (unsigned int i = 0; i < size && iResult == -1; ++i) {
            if (static_cast<const T*>(this->data)[i] == arKey) {
                iResult = static_cast<int>(i);
            }
        }
        return iResult;
    }
};

class NiLight : public NiRefObject {
public:
    unsigned char pad10[0x90];
    NiPoint3 m_kWorldTranslate;   // +0xa0
    unsigned char padAC[0x5c];
    unsigned int m_uFlags;        // +0x108
    unsigned char pad10C[0x2c];
    float m_fRadius;              // +0x138
    unsigned char pad13C[0x08];
    float m_fDimmer;              // +0x144
};

class BSMultiBoundRoom {
public:
    virtual void VFunc00(); virtual void DeleteThis(); virtual void GetRTTI(); virtual void VFunc03();
    virtual void VFunc04(); virtual void IsSwitchNode(); virtual void IsFadeNode(); virtual void IsMultiBoundNode();
    virtual void IsGeometry(); virtual void IsTriStrips(); virtual void IsTriShape(); virtual void IsDynamicTriShape();
    virtual void IsSegmentedTriShape(); virtual void IsSubIndexTriShape(); virtual void IsNiGeometry(); virtual void IsNiTriBasedGeom();
    virtual void IsNiTriShape(); virtual void IsParticlesGeom(); virtual void IsParticleSystem(); virtual void IsLinesGeom();
    virtual void IsLight(); virtual void IsBhkNiCollisionObject(); virtual void IsBhkBlendCollisionObject(); virtual void IsBhkRigidBody();
    virtual void IsBhkLimitedHingeConstraint(); virtual void IsbhkNPCollisionObject(); virtual void CreateClone(); virtual void LoadBinary();
    virtual void LinkObject(); virtual void RegisterStreamables(); virtual void SaveBinary(); virtual void IsEqual();
    virtual void ProcessClone(); virtual void PostLinkObject(); virtual void StreamCanSkip(); virtual void GetStreamableRTTI();
    virtual void GetBlockAllocationSize(); virtual void GetGroup(); virtual void SetGroup(); virtual void IsNiControllerManager();
    virtual void UpdateControllers(); virtual void PerformOp(); virtual void AttachProperty(); virtual void SetMaterialNeedsUpdate();
    virtual void SetDefaultMaterialNeedsUpdateFlag(); virtual void SetAppCulled(); virtual void GetObjectByName(); virtual void SetSelectiveUpdateFlags();
    virtual void UpdateDownwardPass(); virtual void UpdateSelectedDownwardPass(); virtual void UpdateRigidDownwardPass(); virtual void UpdateWorldBound();
    virtual void UpdateWorldData(); virtual void UpdateTransformAndBounds(); virtual void UpdateTransforms(); virtual void PreAttachUpdate();
    virtual void PostAttachUpdate(); virtual void OnVisible(); virtual void AttachChild(); virtual void InsertChildAt();
    virtual void VFunc60(); virtual void VFunc61(); virtual void VFunc62(); virtual void VFunc63();
    virtual void VFunc64(); virtual void VFunc65(); virtual void UpdateUpwardPass(); virtual void GetMultiBoundRoom();
    virtual void QPointWithin(); virtual void VFunc69();
    virtual int QIntersects(const NiBound& arBound); // slot 70 (+0x230)

    unsigned char pad08[0x190];
    BSTArray<BSLight*, BSTArrayHeapAllocator> kLights; // +0x198
};

class BSPortalGraph {
public:
    unsigned char pad00[0x40];
    BSTArray<NiPointer<BSMultiBoundRoom>, BSTArrayHeapAllocator> kRooms; // +0x40
};

class NiTexture;
class BSLight : public NiRefObject {
public:
    virtual void SetLight(NiLight*);
    virtual bool IsShadowLight() const;

    void InsertUnusedFence();
    void RemoveUnusedGeom();
    void RemoveAllObjects();
    void UpdateGoboProjection();
    void AddLightToRoomAndPortals(BSPortalGraphEntry* apEntry, BSMultiBoundRoom* apRoom, bool abFlag);
    void RemoveLightFromRoomAndPortals(BSPortalGraphEntry* apEntry, BSMultiBoundRoom* apRoom);

    unsigned char pad10[0xa8];
    NiPointer<NiLight> spLight;       // +0xb8
    unsigned char padC0[0x78];
    BSPortalGraph* pPortalGraph;      // +0x138
    unsigned char pad140[0x18];
    NiTexture* pGoboData;                  // +0x158
    unsigned char pad160[0x12];
    bool bFlag172;                    // +0x172
    unsigned char pad173[0x45];
    BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator> kAccumArray; // +0x1b8
};

void UpdateQueuedLightHelper_AddToAccumArray(ShadowSceneNode* apNode, BSLight* apLight, BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator>* apArray, bool abFlag);

class ShadowSceneNode {
public:
    unsigned char pad00[0x238];
    BSPortalGraph* pPortalGraph; // +0x238

    void UpdateQueuedLight(BSLight* apLight);
};

// src: PC_PDB_2019 0x142810960
void ShadowSceneNode::UpdateQueuedLight(BSLight* apSSLight)
{
    MemoryContext context(27);

    if (!apSSLight->IsShadowLight() || (pPortalGraph && pPortalGraph->kRooms.size != 0)) {
        NiLight* pNiLight = apSSLight->spLight.ptr;
        if ((pNiLight->m_uFlags & 1) != 0 || pNiLight->m_fDimmer < real_3d4ccccd) {
            apSSLight->RemoveAllObjects();
        } else {
            apSSLight->pPortalGraph = pPortalGraph;
            const bool bUseMainScene = apSSLight->bFlag172 && (this == BSShaderManager_St);

            if (!apSSLight->IsShadowLight()) {
                apSSLight->InsertUnusedFence();
            }

            BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator>* pAccum = apSSLight->IsShadowLight() ? &apSSLight->kAccumArray : nullptr;
            if (pAccum) {
                pAccum->Clear(false);
                UpdateQueuedLightHelper_AddToAccumArray(this, apSSLight, pAccum, bUseMainScene);
            } else if (pPortalGraph && pPortalGraph->kRooms.size != 0) {
                NiBound klightbound;
                NiLight* pLight = apSSLight->spLight.ptr;
                klightbound.SetCenterAndRadius(pLight->m_kWorldTranslate, pLight->m_fRadius);

                for (auto& spRoom : pPortalGraph->kRooms) {
                    BSMultiBoundRoom* pRoom = spRoom.ptr;
                    if (pRoom) {
                        if (pRoom->QIntersects(klightbound)) {
                            if (spRoom.ptr->kLights.Find(apSSLight) == -1) {
                                apSSLight->AddLightToRoomAndPortals(nullptr, spRoom.ptr, false);
                            }
                        } else {
                            apSSLight->RemoveLightFromRoomAndPortals(nullptr, spRoom.ptr);
                        }
                    }
                }
            }

            if (!apSSLight->IsShadowLight()) {
                apSSLight->RemoveUnusedGeom();
            }
        }
    }

    if (apSSLight->pGoboData && !apSSLight->IsShadowLight()) {
        apSSLight->UpdateGoboProjection();
    }
}
}   // namespace ns_ShadowSceneNode_UpdateQueuedLight

// @f4 0x142811360  bsshader/ShadowSceneNode.cpp:2408
namespace ns_ShadowSceneNode_SetSunLight {
// src: PC_PDB_2019 0x142811360


// The engine's allocation service. Its initialisation fence is the last datum of the block, so the service is
// brought up the first time it is asked for and every later request only reads the fence.
class MemoryManager
{
protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apuiFence);

public:
    static MemoryManager& Instance();
    void* Allocate(uint64_t auiSize, uint32_t auiAlignment, bool abClear);

    char cbuffer[0x480];       // +0x000
    unsigned int uiinitFence;  // +0x480
};

extern MemoryManager MemoryManager_Instance_cbuffer;

// The colour words a new sun light starts from: three for the diffuse term, three for the specular term.
extern uint32_t NiColor_BLACK;
extern uint32_t NiColor_BLACK_g;
extern uint32_t NiColor_BLACK_b;

inline MemoryManager& MemoryManager::Instance()
{
    if (MemoryManager_Instance_cbuffer.uiinitFence != 2)
        MemoryManager::UpdateInitState(MemoryManager_Instance_cbuffer.cbuffer, &MemoryManager_Instance_cbuffer.uiinitFence);
    return MemoryManager_Instance_cbuffer;
}

class NiDirectionalLight;

// A light: the diffuse and the specular term are the two three-word colours a shadow scene writes into it.
class NiLight
{
public:
    char cUnk000[0x120];       // +0x000
    uint32_t uiDiffuse[3];     // +0x120
    uint32_t uiSpecular[3];    // +0x12c
    char cUnk138[0x38];        // +0x138
};

// The light a shadow scene takes its sun from. It comes from the allocation service, aligned and cleared.
class NiDirectionalLight : public NiLight
{
public:
    NiDirectionalLight();

    static void* operator new(size_t auiSize)
    {
        return MemoryManager::Instance().Allocate(auiSize, 0x10, true);
    }

    NiPoint3 m_kWorldDir;      // +0x170
    NiColor kEffectColor;      // +0x17c
    char cUnk188[0x8];         // +0x188
};

// A light as the shadow scene keeps it: the light it stands for is handed over through its third virtual function.
class BSLight
{
public:
    BSLight();
    virtual ~BSLight();                                  // +0x000
    virtual void DeleteThis();                              // +0x008
    virtual void SetLight(NiDirectionalLight* apLight);  // +0x010

    static void* operator new(size_t auiSize)
    {
        return MemoryManager::Instance().Allocate(auiSize, 0x10, true);
    }
    static void operator delete(void* apBlock);

    char cUnk008[0x190 - 0x8];  // +0x008
};

// The light that casts the shadows of a scene, kept beside the sun light.
class BSShadowDirectionalLight : public BSLight
{
};

class NiNode
{
public:
    virtual ~NiNode();
};

// The scene node lit objects are queued in: it owns the sun light and the shadow light that follows it.
class ShadowSceneNode : public NiNode
{
public:
    void SetSunLight(NiDirectionalLight* apLight);

    char cUnk008[0x1F8 - 0x8];                  // +0x008
    BSLight* pSunLight;                         // +0x1F8
    BSLight* pCloudSunLight;                    // +0x200
    BSShadowDirectionalLight* pSunShadowLight;  // +0x208
};

// The sun light is dropped first, then rebuilt around the light that came in: a light of the caller's, or a fresh
// directional light when the scene is asked to have none, and the shadow light follows the same light.
void ShadowSceneNode::SetSunLight(NiDirectionalLight* apLight)
{
    if (pSunLight)
    {
        delete pSunLight;
        pSunLight = NULL;
    }

    if (apLight)
    {
        pSunLight = new BSLight;
        pSunLight->SetLight(apLight);

        if (pSunShadowLight)
            pSunShadowLight->SetLight(apLight);
    }
    else
    {
        NiDirectionalLight* pNewLight = new NiDirectionalLight;

        pNewLight->uiDiffuse[0] = NiColor_BLACK;
        pNewLight->uiDiffuse[1] = NiColor_BLACK_g;
        pNewLight->uiDiffuse[2] = NiColor_BLACK_b;
        pNewLight->uiSpecular[0] = NiColor_BLACK;
        pNewLight->uiSpecular[1] = NiColor_BLACK_g;
        pNewLight->uiSpecular[2] = NiColor_BLACK_b;

        pSunLight = new BSLight;
        pSunLight->SetLight(pNewLight);
    }
}
}   // namespace ns_ShadowSceneNode_SetSunLight

// @f4 0x1428128e0  bsshader/ShadowSceneNode.cpp:3369
namespace ns_ShadowSceneNode_UpdateOcclusionPlaneVisibility {
// src: PC_PDB_2019 0x1428128e0 (function name, parameter and local names)
// src: PDB 1.10.155 (class, member, method and enumerator names, slots, layouts)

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
class NiVisibleArray;
class bhkBlendCollisionObject;
class bhkLimitedHingeConstraint;
class bhkNPCollisionObject;
class bhkNiCollisionObject;
class bhkRigidBody;



// src: PDB 1.10.155 (members, the default constructor, out of line in the game)
class NiPlane
{
public:
    NiPlane();

    NiPoint3 m_kNormal;
    float m_fConstant;
};

// src: PDB 1.10.155 (members, the default constructor); the constructor marks all six planes active and all six base
// plane states set (0x3F), as the game's own copy of it (0x1401d11f0) stores them
class NiFrustumPlanes
{
public:
    NiFrustumPlanes()
    {
        m_uiActivePlanes = 0x3F;
        m_uiBasePlaneStates = 0x3F;
    }

private:
    NiPlane m_akCullingPlanes[6];
    unsigned int m_uiActivePlanes;
    unsigned int m_uiBasePlaneStates;
    uint8_t unknown068[0x8];
};

// src: PDB 1.10.155 (members, GetWorldTranslate)
class NiAVObject : public NiObject
{
public:
    const NiPoint3& GetWorldTranslate() const { return m_kWorld.m_Translate; }

private:
    uint8_t unknown010[0x60];
    NiTransform m_kWorld;
    uint8_t unknown0b0[0x70];
};

// src: PDB 1.10.155 (base, member, GetViewFrustum)
class NiCamera : public NiAVObject
{
public:
    const NiFrustum& GetViewFrustum() const { return m_kViewFrustum; }

private:
    uint8_t unknown120[0x40];
    NiFrustum m_kViewFrustum;
    uint8_t unknown17c[0x24];
};

// src: PDB 1.10.155 (members, constructor, virtual destructor, SetCamera and its parameter, GetCamera, SetFrustum)
class NiCullingProcess
{
public:
    NiCullingProcess(NiVisibleArray*);
    virtual ~NiCullingProcess();

    const NiCamera* GetCamera() const { return m_pkCamera; }
    void SetCamera(const NiCamera* apCamera) { m_pkCamera = apCamera; }
    void SetFrustum(const NiFrustum&);

private:
    uint8_t unknown008[0x10];
    const NiCamera* m_pkCamera;
    uint8_t unknown020[0x100];
};

// src: PDB 1.10.155 (list item members; the list base's head, GetHeadPos; the pointer list's GetNext)
template <class T>
class NiTListItem
{
public:
    NiTListItem* m_pkNext;
    NiTListItem* m_pkPrev;
    T m_element;
};

template <class T>
class NiTPointerList
{
public:
    void* GetHeadPos() const { return m_pkHead; }

    // the element at the position, which then moves on to the next item
    const T& GetNext(void*& position) const
    {
        const T& current = static_cast<NiTListItem<T>*>(position)->m_element;
        position = static_cast<NiTListItem<T>*>(position)->m_pkNext;
        return current;
    }

private:
    NiTListItem<T>* m_pkHead;
    NiTListItem<T>* m_pkTail;
    uint8_t unknown010[0x8];
};

// src: PDB 1.10.155 (enumerators)
class BSMultiBoundShape
{
public:
    enum BSMBCullResult
    {
        BS_CULL_UNTESTED = 0,
        BS_CULL_VISIBLE = 1,
        BS_CULL_CULLED = 2,
        BS_CULL_OCCLUDED = 3
    };
};

// src: PDB 1.10.155 (slot 40 GetIsPlane, member, SetCullResult and its parameter)
class BSOcclusionShape : public NiObject
{
public:
    virtual bool GetIsPlane() = 0;  // slot 40

    void SetCullResult(BSMultiBoundShape::BSMBCullResult kcullres) { kCullResult = kcullres; }

private:
    uint8_t unknown010[0x40];
    BSMultiBoundShape::BSMBCullResult kCullResult;
};

// src: PDB 1.10.155 (WithinAdjustedFrustum, ViewerOnCorrectSide)
class BSOcclusionPlane : public BSOcclusionShape
{
public:
    bool WithinAdjustedFrustum(const NiPoint3&);
    bool ViewerOnCorrectSide(const NiPoint3&);
};

// src: PDB 1.10.155 (member)
class BSPortalGraph
{
public:
    uint8_t unknown000[0x10];
    NiTPointerList<BSOcclusionShape*> lOccluderList;
};

// src: PDB 1.10.155 (member, UpdateOcclusionPlaneVisibility)
class ShadowSceneNode
{
public:
    void UpdateOcclusionPlaneVisibility(NiCamera* apCamera);

private:
    uint8_t unknown000[0x238];
    BSPortalGraph* pBSPortalGraph;
};

// Marks each occlusion plane of the portal graph visible when the culling camera is within its adjusted frustum and
// the viewer is on its correct side, otherwise culled.
void ShadowSceneNode::UpdateOcclusionPlaneVisibility(NiCamera* apCamera)
{
    if (!pBSPortalGraph)
        return;

    NiCullingProcess kcullproc(0);
    kcullproc.SetCamera(apCamera);
    kcullproc.SetFrustum(apCamera->GetViewFrustum());

    NiTPointerList<BSOcclusionShape*>& occluders = pBSPortalGraph->lOccluderList;
    void* position = occluders.GetHeadPos();
    NiFrustumPlanes kPlanes;  // declared but never used, as the PDB and the game's code show
    while (position)
    {
        BSOcclusionShape* shape = occluders.GetNext(position);
        if (shape && shape->GetIsPlane())
        {
            BSOcclusionPlane* plane = static_cast<BSOcclusionPlane*>(shape);
            bool within = plane->WithinAdjustedFrustum(kcullproc.GetCamera()->GetWorldTranslate());
            bool correctSide = plane->ViewerOnCorrectSide(apCamera->GetWorldTranslate());
            plane->SetCullResult((within & correctSide) ? BSMultiBoundShape::BS_CULL_VISIBLE
                                                        : BSMultiBoundShape::BS_CULL_CULLED);
        }
    }
}
}   // namespace ns_ShadowSceneNode_UpdateOcclusionPlaneVisibility

// @f4 0x142812b50  bsshader/ShadowSceneNode.cpp:4244
namespace ns_ShadowSceneNode_SetFogProperty {
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context

struct ScopedMemoryContext {
  explicit ScopedMemoryContext(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
  ~ScopedMemoryContext() throw() { etMemContextS = saved; }

  uint32_t saved;
};

extern const float real_3f000000;



class BSFogProperty : public NiRefObject {
public:
  BSFogProperty() throw();
  static void *operator new(size_t aSize) throw() { return MemoryManager::Instance().Allocate(aSize, 0, false); }

  unsigned char pad10[0x20];
  NiColor kNearColor;     // 0x30
  NiColor kFarColor;      // 0x3c
  float fNearDistance;     // 0x48
  float fNearFarDistance;  // 0x4c
  float fFarNearDistance;  // 0x50
  float fFarDistance;      // 0x54
  unsigned char pad58[0x18];
  NiColor kAmbient;       // 0x70
  float fNearScale;        // 0x7c
  float fFarScale;         // 0x80
  unsigned char pad84[4];

  void SetDistances(float afNear, float afNearFar, float afNearScale, float afFarScale, float afFarNear,
                    float afFar) throw() {
    fNearDistance = afNear;
    fNearFarDistance = afNearFar;
    fNearScale = afNearScale;
    fFarScale = afFarScale;
    fFarNearDistance = afFarNear;
    fFarDistance = afFar;
  }
};

class ShadowSceneNode {
public:
  void SetFogProperty(BSFogProperty *apFog);

  unsigned char pad00[0x230];
  NiPointer<BSFogProperty> spFog;   // 0x230
};

// src: PC_PDB_2019 0x142812b50
void ShadowSceneNode::SetFogProperty(BSFogProperty *apFog) {
  ScopedMemoryContext scope(0x18);
  if (!apFog) {
    spFog = new BSFogProperty;
    float fColor = real_3f000000;
    NiColor kColor = { fColor, fColor, fColor };
    spFog->SetDistances(500000.0f, 500000.0f, 1.0f, 1.0f, 500000.0f, 500000.0f);
    spFog->kNearColor = kColor;
    spFog->kFarColor = kColor;
    spFog->kAmbient = kColor;
  } else {
    spFog = apFog;
  }
}
}   // namespace ns_ShadowSceneNode_SetFogProperty

// @f4 0x1428145c0  bscore/BSTArray.h:614
namespace ns_BSTArray_ConditionalRemove_lambda_024759aa {

namespace BSContainer
{
// src: PC_PDB_2019 (BSContainer::ForEachResult)
enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};
}

template <class T>
class BSTArrayIterator : public BSTIteratorBase
{
public:
    explicit BSTArrayIterator(T* apEntry) : pEntry(apEntry) {}
    // The iterator to an index (null in an empty array).
    template <class Array>
    BSTArrayIterator(Array& arArray, uint32_t auiIndex)
    {
        if (!arArray.size)
            pEntry = 0;
        else
            pEntry = static_cast<T*>(arArray.data) + auiIndex;
    }
    T& operator*() const { return *pEntry; }
    BSTArrayIterator& operator++()
    {
        ++pEntry;
        return *this;
    }
    bool operator!=(const BSTArrayIterator& arOther) const { return pEntry != arOther.pEntry; }

    T* pEntry;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;

    iterator begin() { return iterator(size == 0 ? 0 : static_cast<T*>(this->data)); }
    iterator end() { return iterator(size == 0 ? 0 : static_cast<T*>(this->data) + size); }

    void Remove(uint32_t auiIndex, uint32_t auiCount);

    // Removes items by moving as many of the last ones into their place.
    void RemoveFast(uint32_t auiIndex, uint32_t auiCount)
    {
        uint32_t uiMoveCount = auiCount;
        const uint32_t uiAvailable = size - auiIndex - auiCount;
        if (uiAvailable < uiMoveCount)
            uiMoveCount = uiAvailable;
        for (uint32_t i = 0; i < auiCount; ++i)
            static_cast<T*>(this->data)[auiIndex + i].~T();
        MoveItems(this->data, auiIndex, size - uiMoveCount, uiMoveCount, sizeof(T));
        size -= auiCount;
    }

    // Removes the item at the iterator, keeping the order; gives the iterator to the item now at its place.
    iterator RemoveAt(iterator aIter)
    {
        const uint32_t uiIndex = static_cast<uint32_t>(aIter.pEntry - static_cast<T*>(this->data));
        Remove(uiIndex, 1);
        return iterator(*this, uiIndex);
    }

    // Removes the item at the iterator by moving the last item into its place.
    iterator RemoveFast(iterator aIter)
    {
        const uint32_t uiIndex = static_cast<uint32_t>(aIter.pEntry - static_cast<T*>(this->data));
        RemoveFast(uiIndex, 1);
        return iterator(*this, uiIndex);
    }

    // Removes every item the functor marks, until it says stop.
    template <class F>
    void ConditionalRemove(F& aFunctor, bool abRemoveFast)
    {
        iterator curr = begin();
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        while (curr != end() && eResult == BSContainer::kContinue)
        {
            bool bshouldDelete = false;
            eResult = aFunctor(*curr, bshouldDelete);
            if (bshouldDelete)
            {
                if (abRemoveFast)
                    curr = RemoveFast(curr);
                else
                    curr = RemoveAt(curr);
            }
            else
            {
                ++curr;
            }
        }
    }

};



// The functor the light list update hands to ConditionalRemove.  src: PC_PDB_2019 (<lambda_024759aa3974c863099415bbd0383369>)
struct lambda_024759aa3974c863099415bbd0383369
{
    BSContainer::ForEachResult operator()(const NiPointer<BSLight>& arspLight, bool& abShouldDelete) const
    {
        return ShadowSceneNode_lambda_024759aa_operator_call(arspLight, abShouldDelete);
    }

    // The lambda's body, kept out of line; the shared map names only its identical-code twin
    // UpdateLightListVisitor::operator() at this address, so it is declared under its address.
    BSContainer::ForEachResult ShadowSceneNode_lambda_024759aa_operator_call(const NiPointer<BSLight>& arspLight, bool& abShouldDelete) const;
};

// src: PC_PDB_2019 0x1428145c0
template void BSTArray<NiPointer<BSLight>, BSTArrayHeapAllocator>::ConditionalRemove<const lambda_024759aa3974c863099415bbd0383369>(
    const lambda_024759aa3974c863099415bbd0383369& aFunctor, bool abRemoveFast);
}   // namespace ns_BSTArray_ConditionalRemove_lambda_024759aa

// @f4 0x142814790  bscore/BSTArray.h:614
namespace ns_BSTArray_ConditionalRemove_lambda_21473b4c {
class BSLight;

namespace BSContainer
{
// src: PC_PDB_2019 (BSContainer::ForEachResult)
enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};
}

template <class T>
class BSTArrayIterator : public BSTIteratorBase
{
public:
    explicit BSTArrayIterator(T* apEntry) : pEntry(apEntry) {}
    // The iterator to an index (null in an empty array).
    template <class Array>
    BSTArrayIterator(Array& arArray, uint32_t auiIndex)
    {
        if (!arArray.size)
            pEntry = 0;
        else
            pEntry = static_cast<T*>(arArray.data) + auiIndex;
    }
    T& operator*() const { return *pEntry; }
    BSTArrayIterator& operator++()
    {
        ++pEntry;
        return *this;
    }
    bool operator!=(const BSTArrayIterator& arOther) const { return pEntry != arOther.pEntry; }

    T* pEntry;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;

    iterator begin() { return iterator(size == 0 ? 0 : static_cast<T*>(this->data)); }
    iterator end() { return iterator(size == 0 ? 0 : static_cast<T*>(this->data) + size); }

    void Remove(uint32_t auiIndex, uint32_t auiCount);

    // Removes items by moving as many of the last ones into their place.
    void RemoveFast(uint32_t auiIndex, uint32_t auiCount)
    {
        uint32_t uiMoveCount = auiCount;
        const uint32_t uiAvailable = size - auiIndex - auiCount;
        if (uiAvailable < uiMoveCount)
            uiMoveCount = uiAvailable;
        for (uint32_t i = 0; i < auiCount; ++i)
            static_cast<T*>(this->data)[auiIndex + i].~T();
        MoveItems(this->data, auiIndex, size - uiMoveCount, uiMoveCount, sizeof(T));
        size -= auiCount;
    }

    // Removes the item at the iterator, keeping the order; gives the iterator to the item now at its place.
    iterator RemoveAt(iterator aIter)
    {
        const uint32_t uiIndex = static_cast<uint32_t>(aIter.pEntry - static_cast<T*>(this->data));
        Remove(uiIndex, 1);
        return iterator(*this, uiIndex);
    }

    // Removes the item at the iterator by moving the last item into its place.
    iterator RemoveFast(iterator aIter)
    {
        const uint32_t uiIndex = static_cast<uint32_t>(aIter.pEntry - static_cast<T*>(this->data));
        RemoveFast(uiIndex, 1);
        return iterator(*this, uiIndex);
    }

    // Removes every item the functor marks, until it says stop.
    template <class F>
    void ConditionalRemove(F& aFunctor, bool abRemoveFast)
    {
        iterator curr = begin();
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        while (curr != end() && eResult == BSContainer::kContinue)
        {
            bool bshouldDelete = false;
            eResult = aFunctor(*curr, bshouldDelete);
            if (bshouldDelete)
            {
                if (abRemoveFast)
                    curr = RemoveFast(curr);
                else
                    curr = RemoveAt(curr);
            }
            else
            {
                ++curr;
            }
        }
    }

};


// src: PC_PDB_2019 (BSLight; only the field compared here)
class NiLight;
class BSLight : public NiRefObject
{
public:
    char cPad10[0xb8 - 0x10];
    NiLight* pLight;   // +0xb8 src: reasoned name (the light object the entry wraps)
};

// The functor that drops the entries for a given light (<lambda_21473b4cc14076b4d48a864bb88c417f>): captures the light
// and a removed flag by reference.
struct lambda_21473b4cc14076b4d48a864bb88c417f
{
    BSLight*& rpLight;
    bool& rbRemoved;

    BSContainer::ForEachResult operator()(const NiPointer<BSLight>& arspLight, bool& abShouldDelete) const
    {
        if (arspLight && (arspLight->pLight == rpLight->pLight || arspLight == rpLight)) {
            rbRemoved = true;
            abShouldDelete = true;
        }
        return BSContainer::kContinue;
    }
};

// src: PC_PDB_2019 0x142814790
template void BSTArray<NiPointer<BSLight>, BSTArrayHeapAllocator>::ConditionalRemove<const lambda_21473b4cc14076b4d48a864bb88c417f>(
    const lambda_21473b4cc14076b4d48a864bb88c417f& aFunctor, bool abRemoveFast);
}   // namespace ns_BSTArray_ConditionalRemove_lambda_21473b4c

// @f4 0x142b4b5c0  bsshader/ShadowSceneNode.cpp:85
namespace ns_init_bEnableWetnessMaterials {
// src: PC_PDB_2019 0x142b4b5c0: bEnableWetnessMaterials. One definition, two functions: its dynamic initializer 0x142b4b5c0 and its atexit
// destructor 0x142c08fb0.
SettingT<INIPrefSettingCollection> bEnableWetnessMaterials("bEnableWetnessMaterials:Display", true);
}   // namespace ns_init_bEnableWetnessMaterials

// @f4 0x142c08fb0
// src: PC_PDB_2019 0x142b4b5c0: bEnableWetnessMaterials. One definition, two functions: its dynamic initializer 0x142b4b5c0 and its atexit
// destructor 0x142c08fb0.
SettingT<INIPrefSettingCollection> bEnableWetnessMaterials("bEnableWetnessMaterials:Display", true);
