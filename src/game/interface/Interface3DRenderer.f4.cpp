// Functions of game/interface/Interface3DRenderer in the original source (src: PDB 1.10.155).
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT4_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiBound.h"
#include <intrin.h>
#include "BSTArray.h"
#include "MemoryManager.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "NiTransform.h"
#include <new>
#include <xmmintrin.h>
#include "BSSpinLock.h"
#include "Setting.h"
#include <stdlib.h>
#include <string.h>
#include "NiObject.h"
#include "BSReadWriteLock.h"
#include "BSFixedString.h"
#include "shared/BSAutoLockWriteLockPolicy.h"
#include "shared/NiColor.h"
#include "NiPointer.h"
#include "shared/NiRect.h"
#include "shared/NiColorA.h"
#include "shared/UIShaderColors.h"
#include "shared/BSTArrayConstIterator.h"
#include "shared/ImageSpaceEffectParam.h"
#include "shared/RenderTargetManager.h"
#include "NiAVObject.h"
#include "types/NiCamera.h"
#include "types/NiAccumulator.h"
#include "types/BSGeometry.h"
#include "types/BSDistantObjectInstanceRenderer.h"
#include "types/NiProperty.h"
#include "types/BSShaderMaterial.h"
#include "types/BSShaderProperty.h"
#include "types/NiVisibleArray.h"
#include "enums/BSGraphics.h"
#include "types/ImageSpaceManager.h"

// @f4 0x140ae57c0  game/interface/Interface3DRenderer.cpp:215
namespace ns_Interface3D_Renderer_InitSDM {

class NiTexture : public NiRefObject {};

// Smart pointer that holds a reference on its object.
template <class T>
class NiPointer {
public:
    NiPointer(T* pObject = nullptr) : m_pObject(pObject) {
        if (m_pObject) {
            m_pObject->IncRefCount();
        }
    }
    ~NiPointer() {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }
    NiPointer& operator=(const NiPointer& arPointer) {
        T* pObject = arPointer.m_pObject;
        T* pOld = m_pObject;
        if (pOld != pObject) {
            if (pObject) {
                pObject->IncRefCount();
            }
            m_pObject = pObject;
            if (pOld) {
                pOld->DecRefCount();
            }
        }
        return *this;
    }
    T* m_pObject;
};

class BSShaderManager {
public:
    static void GetTexture(const char* apName, bool abDemand, NiPointer<NiTexture>& arTexture, bool abSRGB,
                           bool abCompressed, bool abFlag);
};

namespace Interface3D {
class Renderer {
public:
    static void InitSDM();
};
}

// The thread's current memory context.
enum MEM_CONTEXT { MC_INTERFACE3D = 0x42 };
extern __declspec(thread) MEM_CONTEXT etMemContextS;
// The Pip-Boy screen effect texture.
extern NiPointer<NiTexture> BSShaderManager_St_spPipboyFXTexture_m_pObject;

// Switches the thread's memory context for a scope.
struct ScopedMemoryContext {
    explicit ScopedMemoryContext(const MEM_CONTEXT& aeContext) : ePrevious(etMemContextS) { etMemContextS = aeContext; }
    ~ScopedMemoryContext() { etMemContextS = ePrevious; }
    MEM_CONTEXT ePrevious;
};

// Loads the Pip-Boy screen effect texture.
// src: PC_PDB_2019 0x140ae57c0
void Interface3D::Renderer::InitSDM() {
    ScopedMemoryContext context(MC_INTERFACE3D);
    NiPointer<NiTexture> sppipboyFXTexture;
    BSShaderManager::GetTexture("Textures\\AnimObjects\\PipBoy\\PipboyFX.dds", true, sppipboyFXTexture, false, false,
                                false);
    BSShaderManager_St_spPipboyFXTexture_m_pObject = sppipboyFXTexture;
}
}   // namespace ns_Interface3D_Renderer_InitSDM

// @f4 0x140ae5ca0  game/interface/Interface3DRenderer.cpp:261
namespace ns_Interface3D_Renderer_GetByName {
extern __declspec(thread) unsigned int etMemContextS;

class MemoryContext {
public:
    explicit MemoryContext(unsigned int context) : previous(etMemContextS) {
        etMemContextS = context;
    }
    ~MemoryContext() { etMemContextS = previous; }

private:
    unsigned int previous;
};

class BSFixedString {
public:
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();

    bool operator==(const BSFixedString& other) const { return data == other.data; }

private:
    const char* data;
};


class ReadLock {
public:
    explicit ReadLock(BSReadWriteLock& lock) : lock(lock) { lock.LockForRead(); }
    ~ReadLock() { lock.UnlockRead(); }

private:
    BSReadWriteLock& lock;
};

namespace Interface3D {

class Renderer {
public:
    static Renderer* GetByName(const BSFixedString& name);

private:
    struct FindByName {
        Renderer*& result;
        BSFixedString name;

        void operator()(Renderer* renderer) const {
            if (renderer->name == name)
                result = renderer;
        }
    };
    unsigned char renderState[0x208];
    BSFixedString name;
};
}

struct RendererArray : BSTArrayHeapAllocator, BSTArrayBase {
    Interface3D::Renderer* operator[](unsigned int index) const {
        return static_cast<Interface3D::Renderer**>(data)[index];
    }
};

extern BSReadWriteLock Interface3D_RenderersRWLock;
extern RendererArray Interface3D_Renderers;

// src: PC_PDB_2019 0x140ae5ca0
Interface3D::Renderer* Interface3D::Renderer::GetByName(const BSFixedString& astrName) {
    MemoryContext context(0x42);
    Renderer* pr = nullptr;
    const FindByName find = {pr, astrName};
    {
        const ReadLock guard(Interface3D_RenderersRWLock);
        for (unsigned int index = 0; index < Interface3D_Renderers.size; ++index)
            find(Interface3D_Renderers[index]);
    }
    return pr;
}
}   // namespace ns_Interface3D_Renderer_GetByName

// @f4 0x140ae60d0  game/interface/Interface3DRenderer.cpp:524
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_Interface3D_Renderer_MainScreen_AddSpotLight {
// Fallout 4 1.10.163, 0x140ae60d0: Interface3D::Renderer::MainScreen_AddSpotLight (Interface3DRenderer.obj).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS

template <class T> class NiPointer {
public:
    T *pObject;
    NiPointer() {}
    NiPointer(T *apObject) {
        if (apObject)
            apObject->IncRefCount();
        pObject = apObject;
    }
    ~NiPointer() {
        if (pObject && !_InterlockedDecrement(reinterpret_cast<long *>(&pObject->m_uiRefCount)))
            pObject->DeleteThis();
    }
    // takes a reference into an empty pointer
    void Set(T *apObject) {
        if (apObject) {
            apObject->IncRefCount();
            pObject = apObject;
        }
    }
};

class NiColor {
public:
    float r, g, b;
    NiColor(float afR, float afG, float afB) : r(afR), g(afG), b(afB) {}
};

class NiAVObject : public NiRefObject {
public:
    using NiRefObject::DeleteThis;
    static void *operator new(size_t aSize) { return MemoryManager::Instance().Allocate(aSize, 16, true); }
    char pad010[0x60 - 0x10];
    NiPoint3 m_kTranslate;
    char pad06c[0x120 - 0x6c];
};

class NiLight : public NiAVObject {
public:
    NiColor m_kAmb;
    NiColor m_kDiff;
    NiColor m_kSpec;
    float m_fDimmer;
};

class NiPointLight : public NiLight {
public:
    NiPointLight();
    char pointData[0x190 - 0x148];
};

template <class T, class A> class BSTArray : public A, public BSTArrayBase {
public:
    unsigned int Add(const T &aValue);
};

namespace Interface3D {
class Renderer {
public:
    struct LightParams {
        int type;
        float spotFOV;
        NiPoint3 lookAtPos;
        NiPointer<NiAVObject> lookAtObject;
        NiPointer<NiLight> light;
        LightParams() : lookAtObject(0) {}
    };

    char pad000[0x59];
    bool NeedsLightSetup;
    char pad05a[0x1c8 - 0x5a];
    BSTArray<LightParams, BSTArrayHeapAllocator> MainLightsA;

    void MainScreen_AddSpotLight(NiPoint3 aTranslation, NiPoint3 aLookAtPosition, NiAVObject *apLookAtObject, float aFOV,
                                 NiColor aDiffuse, float aRadius, float afDimmerVal, bool abCastShadows);
};
}

// src: PC_PDB_2019 0x140ae60d0
void Interface3D::Renderer::MainScreen_AddSpotLight(NiPoint3 aTranslation, NiPoint3 aLookAtPosition,
                                                    NiAVObject *apLookAtObject, float aFOV, NiColor aDiffuse,
                                                    float aRadius, float afDimmerVal, bool abCastShadows) {
    NiLight *pLight = new NiPointLight;
    LightParams params;
    NiPoint3 kTranslate(aTranslation);
    pLight->m_kTranslate.x = kTranslate.x;
    pLight->m_kTranslate.y = kTranslate.y;
    params.type = abCastShadows ? 1 : 0; // Q14: placed between the .y and .z stores to give the game's store order
    pLight->m_kTranslate.z = kTranslate.z;
    pLight->m_kDiff = aDiffuse;
    pLight->m_kSpec = NiColor(aRadius, 0.0f, 0.0f);
    pLight->m_fDimmer = afDimmerVal;
    params.light.Set(pLight);
    params.spotFOV = aFOV;
    params.lookAtPos = aLookAtPosition;
    params.lookAtObject.Set(apLookAtObject);
    MainLightsA.Add(params);
    NeedsLightSetup = true;
}
}   // namespace ns_Interface3D_Renderer_MainScreen_AddSpotLight
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x140ae6520  game/interface/Interface3DRenderer.cpp:468
namespace ns_Interface3D_Renderer_Offscreen_AddLight {
extern int32_t MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);

struct Unknown_Point {
    Unknown_Point() {}
    Unknown_Point(float newX, float newY, float newZ) : x(newX), y(newY), z(newZ) {}

    float x;
    float y;
    float z;
};

// A reference-counted object whose count sits at 0x08.
class NiRefObject {
public:
    virtual void Unk00();
    virtual void DeleteThis();

    int32_t m_uiRefCount;
};

// The object queued here; 0x190 bytes, built by its constructor at 0x141ba87c0.
class UnknownCopy : public NiRefObject {
public:
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    Unknown_Point unk60;
    int32_t unk6c;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    int32_t unk128;
    Unknown_Point unk12c;
    Unknown_Point unk138;
    float unk144;
};

UnknownCopy* NiPointLight_ctor(void* memory);

// Holds a reference to an Unknown_Object.
class Unknown_Ref {
public:
    Unknown_Ref() : object(nullptr) {}
    Unknown_Ref& operator=(NiRefObject* newObject)
    {
        if (object != newObject) {
            if (newObject) {
                _InterlockedIncrement(reinterpret_cast<long*>(&newObject->m_uiRefCount));
            }
            if (object && !_InterlockedDecrement(reinterpret_cast<long*>(&object->m_uiRefCount))) {
                object->DeleteThis();
            }
            object = newObject;
        }
        return *this;
    }
    Unknown_Ref(NiRefObject* object) : object(object)
    {
        if (object) {
            _InterlockedIncrement(reinterpret_cast<long*>(&object->m_uiRefCount));
        }
    }
    ~Unknown_Ref()
    {
        if (object && !_InterlockedDecrement(reinterpret_cast<long*>(&object->m_uiRefCount))) {
            object->DeleteThis();
        }
    }

    NiRefObject* object;
};

// The request handed to the queue at 0x1e0.
struct Unknown_Request {
    explicit Unknown_Request(int32_t newKind) { kind = newKind; }
    ~Unknown_Request()
    {
        if (unk20 && !_InterlockedDecrement(reinterpret_cast<long*>(&unk20->m_uiRefCount))) {
            unk20->DeleteThis();
        }
    }

    void SetObject(NiRefObject* object)
    {
        if (object) {
            _InterlockedIncrement(reinterpret_cast<long*>(&object->m_uiRefCount));
        }
        unk20 = object;
    }

    int32_t kind;
    int32_t unk04;
    uint64_t unk08;
    uint64_t unk10;
    Unknown_Ref unk18;
    NiRefObject* unk20;
};

class LocalUnknown {
public:
    uint64_t unk00;
};

void BSTArray_Interface3D_Renderer_LightParams_BSTArrayHeapAllocator_Add(LocalUnknown* queue, Unknown_Request* request) throw();

// The owner; the class is not identified yet.
class Renderer {
public:
    virtual void Unk00();

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint16_t unk58;
    bool unk5a;
    char unk5b;
    int32_t unk5c;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1a0;
    uint64_t unk1a8;
    uint64_t unk1b0;
    uint64_t unk1b8;
    uint64_t unk1c0;
    uint64_t unk1c8;
    uint64_t unk1d0;
    uint64_t unk1d8;

    LocalUnknown unk1e0;

    void Interface3D_Renderer_Offscreen_AddLight(const Unknown_Point& position, const Unknown_Point& unkB, const Unknown_Point& unkC, float unkD);
};

// Builds a new item from the arguments and queues it as a kind 2 request.
void Renderer::Interface3D_Renderer_Offscreen_AddLight(const Unknown_Point& aTranslation, const Unknown_Point& aDiffuse, const Unknown_Point& aSpecular, float afDimmerVal)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Instance_cbuffer.Allocate(0x190, 0x10, true);
    UnknownCopy* item = memory ? NiPointLight_ctor(memory) : nullptr;
    Unknown_Request params(2);
    item->unk60 = Unknown_Point(aTranslation.x, aTranslation.y, aTranslation.z);
    item->unk12c = aDiffuse;
    item->unk138 = aSpecular;
    item->unk144 = afDimmerVal;
    params.SetObject(item);
    BSTArray_Interface3D_Renderer_LightParams_BSTArrayHeapAllocator_Add(&unk1e0, &params);
    unk5a = true;
}
}   // namespace ns_Interface3D_Renderer_Offscreen_AddLight

// @f4 0x140ae6670  game/interface/Interface3DRenderer.cpp:485
#pragma push_macro("NIPOINT4_SPECIAL_MEMBERS")
namespace ns_Interface3D_Renderer_Offscreen_SetDirectionalLight {
#define NIPOINT4_SPECIAL_MEMBERS

namespace DirectX {
void XMScalarSinCos(float *pSin, float *pCos, float Value);
}

extern const __m128 DirectX_g_XMIdentityR2, DirectX_g_XMIdentityR1, DirectX_g_XMNegateX, DirectX_g_XMNegateZ;

struct RotationMatrix {
  __m128 x, y, z;
  static RotationMatrix aroundZ(float angle) {
    RotationMatrix matrix;
    matrix.z = _mm_setr_ps(0, 0, 1, 0);
    float sinAngle, cosAngle;
    DirectX::XMScalarSinCos(&sinAngle, &cosAngle, angle);
    __m128 c = _mm_set_ss(cosAngle), s = _mm_set_ss(sinAngle);
    matrix.x = _mm_unpacklo_ps(c, s);
    matrix.y =
        _mm_mul_ps(_mm_shuffle_ps(matrix.x, matrix.x, 0xe1), DirectX_g_XMNegateX);
    return matrix;
  }

  static RotationMatrix aroundY(float angle) {
    RotationMatrix matrix;
    float sinAngle, cosAngle;
    DirectX::XMScalarSinCos(&sinAngle, &cosAngle, angle);
    __m128 c = _mm_set_ss(cosAngle), s = _mm_set_ss(sinAngle);
    matrix.y = DirectX_g_XMIdentityR1;
    matrix.z = _mm_shuffle_ps(s, c, 0xcc);
    matrix.x =
        _mm_mul_ps(_mm_shuffle_ps(matrix.z, matrix.z, 0xc6), DirectX_g_XMNegateZ);
    return matrix;
  }
};

static inline void SetRotation(NiMatrix3 &dest, const RotationMatrix &basis) {
  _mm_store_ps(dest.m_pEntry[0].m_pt, basis.x);
  _mm_store_ps(dest.m_pEntry[1].m_pt, basis.y);
  _mm_store_ps(dest.m_pEntry[2].m_pt, basis.z);
}

static inline __m128 TransformRow(const __m128 &row, const __m128 &xAxis,
                                  const __m128 &yAxis, const __m128 &zAxis) {
  const __m128 &x = _mm_shuffle_ps(row, row, 0);
  const __m128 &y = _mm_shuffle_ps(row, row, 85);
  const __m128 &z = _mm_shuffle_ps(row, row, 170);
  const __m128 xy = _mm_add_ps(_mm_mul_ps(x, xAxis), _mm_mul_ps(y, yAxis));
  return _mm_add_ps(xy, _mm_mul_ps(z, zAxis));
}

static inline NiMatrix3 ComposePitchAndHeading(const NiMatrix3 &pitch, const NiMatrix3 &heading) {
  NiMatrix3 result;
  const __m128 first = _mm_load_ps(pitch.m_pEntry[0].m_pt);
  const __m128 second = _mm_load_ps(pitch.m_pEntry[1].m_pt);
  const __m128 xAxis = _mm_load_ps(heading.m_pEntry[0].m_pt);
  const __m128 yAxis = _mm_load_ps(heading.m_pEntry[1].m_pt);
  const __m128 zAxis = _mm_load_ps(heading.m_pEntry[2].m_pt);
  _mm_store_ps(result.m_pEntry[0].m_pt, TransformRow(first, xAxis, yAxis, zAxis));
  _mm_store_ps(result.m_pEntry[1].m_pt, TransformRow(second, xAxis, yAxis, zAxis));
  // Heading leaves the vertical axis fixed. Use unit Z for the light direction.
  const __m128 third = _mm_load_ps(pitch.m_pEntry[2].m_pt);
  _mm_store_ps(result.m_pEntry[2].m_pt, TransformRow(third, xAxis, yAxis, DirectX_g_XMIdentityR2));
  return result;
}

extern const NiMatrix3 NiMatrix3_IDENTITY;


class NiUpdateData {
public:
  float time;
  NiCamera* camera;
  unsigned flags, renderObjects, fadeNodeDepth;
  NiUpdateData()
      : time(0), camera(0), flags(0), renderObjects(0), fadeNodeDepth(0) {}
};

class NiAVObject {
public:
  char objectState[0x30];
  NiTransform m_kLocal;
  NiTransform m_kWorld;
  char boundsAndFlags[0x120 - 0xb0];

  void SetRotate(const NiMatrix3 &rotation) { m_kLocal.m_Rotate = rotation; }
  void Update(NiUpdateData &arData);
};

class NiLight : public NiAVObject {
public:
  NiColor m_kAmb, m_kDiff, m_kSpec;
  float m_fDimmer;
  char boundsAndRenderer[0x170 - 0x148];
};

class NiDirectionalLight : public NiLight {
public:
  NiDirectionalLight();
  NiPoint3 m_kWorldDir;
  NiColor kEffectColor;
};

namespace Interface3D {
class Renderer {
public:
  void Offscreen_SetDirectionalLight(float fXYPlaneAngle, float fZAngle,
                                     NiColor aDiffuse, float afDimmerVal);
  char sceneState[0x5a];
  bool NeedsLightSetupOffscreen;
  char lightingState[0x230 - 0x5b];
  NiDirectionalLight *pDirectionalLight;
};

extern const float DEG_TO_RAD_Interface3DRenderer;

// src: PC_PDB_2019 0x140ae6670
void Renderer::Offscreen_SetDirectionalLight(float fXYPlaneAngle, float fZAngle,
                                            NiColor aDiffuse, float afDimmerVal) {
  void *storage = MemoryManager::Instance().Allocate(sizeof(NiDirectionalLight), 16, true);
  NiDirectionalLight *light = storage ? new (storage) NiDirectionalLight : nullptr;
  const float angleScale = DEG_TO_RAD_Interface3DRenderer;
  pDirectionalLight = light;

  NiMatrix3 lightDir = NiMatrix3_IDENTITY, tilt;
  SetRotation(lightDir, RotationMatrix::aroundZ(-(angleScale * fXYPlaneAngle)));
  SetRotation(tilt, RotationMatrix::aroundY(-(angleScale * fZAngle)));
  light->SetRotate(ComposePitchAndHeading(tilt, lightDir));
  pDirectionalLight->m_kDiff = aDiffuse;
  pDirectionalLight->m_fDimmer = afDimmerVal;

  NiUpdateData kupdate;
  pDirectionalLight->Update(kupdate);
  NeedsLightSetupOffscreen = true;
}
}
}   // namespace ns_Interface3D_Renderer_Offscreen_SetDirectionalLight
#pragma pop_macro("NIPOINT4_SPECIAL_MEMBERS")

// @f4 0x140ae6d60  game/interface/Interface3DRenderer.cpp:1558
namespace ns_Interface3D_Renderer_Debug_HighlightFirstObjectInOffscreen3D {
extern char MemoryManager_Instance_cbuffer[];          // the memory manager's storage
extern unsigned int MemoryManager_Instance_uiinitFence;    // its initialisation fence

// src: PC_PDB_2019 (MemoryManager)
class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return *(MemoryManager*)MemoryManager_Instance_cbuffer;
    }

    void* Allocate(size_t aSize, unsigned int aAlignment, bool abAligned);
    void Deallocate(void* apMemory, bool abAligned);

protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apFence);
};

class NiNode;

// src: PC_PDB_2019 (NiAVObject, reduced: the type queries this function uses)
class NiAVObject
{
public:
    virtual ~NiAVObject();
    virtual void DeleteThis();
    virtual void* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
    virtual void* IsSwitchNode();
    virtual const void* IsSwitchNode() const;
    virtual void* IsFadeNode();
    virtual void* IsGeometry();
};

// src: PC_PDB_2019 (NiTObjectArray<NiPointer<NiAVObject> >, reduced)
struct NiAVObjectArray
{
    void* __vftable;            // 00
    NiAVObject** _data;         // 08
};

// src: PC_PDB_2019 (NiNode, reduced)
class NiNode : public NiAVObject
{
public:
    char unk08[0x120 - 0x08];
    NiAVObjectArray children;   // 120
};


// src: PC_PDB_2019 (VatsEffectTarget, reduced)
class VatsEffectTarget
{
public:
    VatsEffectTarget(NiAVObject* apObject);
    ~VatsEffectTarget();

    static void* operator new(size_t aSize) { return MemoryManager::GetSingleton().Allocate(aSize, 0, false); }
    static void operator delete(void* apMemory) { MemoryManager::GetSingleton().Deallocate(apMemory, false); }

    long iRefCount;             // 00
    char unk04[0xa8 - 0x04];
};

// src: PC_PDB_2019 (BSTSmartPointerIntrusiveRefCount)
struct BSTSmartPointerIntrusiveRefCount
{
};

// src: PC_PDB_2019 (BSTSmartPointer<T>, reduced)
template <class T, class RefCountPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer(T* apObject) : pObject(apObject)
    {
        if (pObject)
            _InterlockedIncrement(&pObject->iRefCount);
    }
    ~BSTSmartPointer()
    {
        T* pOld = pObject;
        if (pOld && _InterlockedDecrement(&pOld->iRefCount) == 0)
            delete pOld;
    }

    T* pObject;
};

// src: PC_PDB_2019 (VatsEffectControl)
class VatsEffectControl
{
public:
    static void AddTarget(const BSTSmartPointer<VatsEffectTarget>& aspTarget);
};

namespace Interface3D
{
    // src: PC_PDB_2019 (Interface3D::Renderer, reduced)
    class Renderer
    {
    public:
        void Debug_HighlightFirstObjectInOffscreen3D();

        char unk00[0x88];
        NiPointer<NiAVObject> spOffscreenElement;   // 88
    };
}

// src: PC_PDB_2019 0x140ae6d60 (Game/Interface/Interface3DRenderer.cpp)
// Walks down the first children of the offscreen element and highlights the first geometry found with a VATS effect.
void Interface3D::Renderer::Debug_HighlightFirstObjectInOffscreen3D()
{
    NiAVObject* pObject = spOffscreenElement;
    while (pObject) {
        if (!pObject->IsNode()) {
            if (pObject->IsGeometry()) {
                BSTSmartPointer<VatsEffectTarget> sptarget(new VatsEffectTarget(pObject));
                VatsEffectControl::AddTarget(sptarget);
            }
            return;
        }
        pObject = pObject->IsNode()->children._data[0];
    }
}
}   // namespace ns_Interface3D_Renderer_Debug_HighlightFirstObjectInOffscreen3D

// @f4 0x140ae7120  game/interface/Interface3DRenderer.cpp:1444
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_Interface3D_Renderer_TransferCachedShaderFXQuadsForRenderer {
#define BSTARRAY_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x140ae7120 (function name and the parameters arColorFXInfosA and arBackgroundFXInfosA)
// src: PDB 1.10.155 (class, struct, enumeration, enumerator, member, method and parameter names and the layouts of
// the stand-in types; template parameter names (T, TAllocator, ByteAlignment) are ours)

// src: PDB 1.10.155 (enumeration MEM_CONTEXT, the enumerator the code sets)
enum MEM_CONTEXT
{
    MC_UI_SYSTEM = 0x42
};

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
        iOldMemContext = static_cast<MEM_CONTEXT>(etMemContextS);
        etMemContextS = memContext;
    }
    void Leave() { etMemContextS = iOldMemContext; }

    MEM_CONTEXT iOldMemContext;
};




// src: PDB 1.10.155 (members at their offsets, the size, 0x50)
struct UIShaderFXInfo
{
    UIShaderFXInfo(const NiRect<float>& arRenderQuad, const UIShaderColors& arShaderFX);
    UIShaderFXInfo();

    __declspec(align(16)) NiRect<float> RenderQuad;
    UIShaderColors ShaderFX;
};

// src: PDB 1.10.155 (class, members, the accessors with the bodies of their game copies, the size, 0x10); a private
// stand-in of the flag-only kit class (the header declares no members for this row)
class BSTAlignedHeapArrayAllocatorBase
{
public:
    BSTAlignedHeapArrayAllocatorBase();

    void* QBuffer() { return pBuffer; }
    const void* QBuffer() const { return pBuffer; }
    unsigned int QAllocSize() const { return iAllocSize; }

    void* pBuffer;
    unsigned int iAllocSize;
    unsigned char unknown00C[0x4];
};

// src: PDB 1.10.155 (struct, the nested allocator and its functor, the functor's member); a private stand-in of the
// flag-only kit class (the header renames the nested allocator and declares no functor)
template <unsigned int ByteAlignment>
struct BSTAlignedHeapArrayAllocator
{
    class Allocator;

    struct AllocatorFunctor : BSTArrayBase::IAllocatorFunctor
    {
        AllocatorFunctor(BSTAlignedHeapArrayAllocatorBase* apAllocator) : pAllocator(apAllocator) {}

        bool Allocate(unsigned int auiSize, unsigned int auiElemSize) const;
        bool Reallocate(unsigned int auiMinNewSizeInItems, unsigned int auiFrontCopyCount, unsigned int auiShiftCount,
                        unsigned int auiBackCopyCount, unsigned int auiElemSize) const;
        void Deallocate() const;

        BSTAlignedHeapArrayAllocatorBase* pAllocator;
    };
};

// src: PDB 1.10.155 (the nested class Allocator: its base and the Functor typedef)
template <unsigned int ByteAlignment>
class BSTAlignedHeapArrayAllocator<ByteAlignment>::Allocator : public BSTAlignedHeapArrayAllocatorBase
{
public:
    typedef typename BSTAlignedHeapArrayAllocator<ByteAlignment>::AllocatorFunctor Functor;
};



// src: PDB 1.10.155 (class template over the kit's BSTArrayBase and the aligned allocator: begin, end, operator[],
// AddUninitialized and Add); a private stand-in until include/ has the instantiation
template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    BSTArrayConstIterator<T> begin() const { return BSTArrayConstIterator<T>(size == 0 ? 0 : static_cast<const T*>(this->QBuffer())); }
    BSTArrayConstIterator<T> end() const
    {
        return BSTArrayConstIterator<T>(size == 0 ? 0 : static_cast<const T*>(this->QBuffer()) + size);
    }

    T& operator[](unsigned int auiIndex) { return static_cast<T*>(this->QBuffer())[auiIndex]; }

    unsigned int AddUninitialized()
    {
        return BSTArrayBase::AddUninitialized(typename TAllocator::Functor(this), this->QAllocSize(), sizeof(T));
    }

    unsigned int Add(const T& aValue)
    {
        const unsigned int uiIndex = AddUninitialized();
        if (uiIndex != 0xffffffff) new (&(*this)[uiIndex]) T(aValue);
        return uiIndex;
    }
};

namespace Interface3D
{
    // src: PDB 1.10.155 (class, members, the size, 0x248; the members after CachedQuadsLock are not used here)
    class Renderer
    {
    public:
        void TransferCachedShaderFXQuadsForRenderer(
            const BSTArray<UIShaderFXInfo, BSTAlignedHeapArrayAllocator<16>::Allocator>& arColorFXInfosA,
            const BSTArray<UIShaderFXInfo, BSTAlignedHeapArrayAllocator<16>::Allocator>& arBackgroundFXInfosA);

        BSTArray<UIShaderFXInfo, BSTAlignedHeapArrayAllocator<16>::Allocator> ColorFXInfosA;
        BSTArray<UIShaderFXInfo, BSTAlignedHeapArrayAllocator<16>::Allocator> BackgroundFXInfosA;
        BSReadWriteLock CachedQuadsLock;
        unsigned char unknown038[0x210];
    };
}

// src: PC_PDB_2019 0x140ae7120
void Interface3D::Renderer::TransferCachedShaderFXQuadsForRenderer(
    const BSTArray<UIShaderFXInfo, BSTAlignedHeapArrayAllocator<16>::Allocator>& arColorFXInfosA,
    const BSTArray<UIShaderFXInfo, BSTAlignedHeapArrayAllocator<16>::Allocator>& arBackgroundFXInfosA)
{
    BSAutoLock<BSReadWriteLock, BSAutoLockWriteLockPolicy> lock(CachedQuadsLock);
    AutoMemContext memContext(MC_UI_SYSTEM, false, __FILE__, __LINE__);

    for (BSTArrayConstIterator<UIShaderFXInfo> iter = arColorFXInfosA.begin(), iterEnd = arColorFXInfosA.end(); iter != iterEnd; ++iter)
        ColorFXInfosA.Add(*iter);
    for (BSTArrayConstIterator<UIShaderFXInfo> iter = arBackgroundFXInfosA.begin(), iterEnd = arBackgroundFXInfosA.end(); iter != iterEnd; ++iter)
        BackgroundFXInfosA.Add(*iter);
}
}   // namespace ns_Interface3D_Renderer_TransferCachedShaderFXQuadsForRenderer
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x140ae7310  game/interface/Interface3DRenderer.cpp:832
namespace ns_Interface3D_Renderer_SetUpDisplayAndMask {
class BSFixedString {
public:
    BSFixedString(const char* apString);
    ~BSFixedString();
    uint32_t QLength() const;
    const char* QString() const;
    bool operator==(const BSFixedString& arOther) const { return pData == arOther.pData; }

    void* pData;
};

extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern BSFixedString BSFixedString_QEmptyString_empty;
void atexit_BSFixedString_QEmptyString_empty();


class NiTimeController;
class NiExtraDataContainer;
class NiObjectNET : public NiObject {
public:
    const BSFixedString& GetName() const { return m_kName; }

    BSFixedString m_kName;
    NiTimeController* m_spControllers;
    NiExtraDataContainer* m_pkExtra;
};

class NiProperty : public NiObjectNET {
};

class BSShaderProperty : public NiProperty {
public:
    void SetFlag(uint32_t auiFlag, bool abSet);
};

class NiNode;



class NiCollisionObject;
class NiAVObject : public NiObjectNET {
public:
    NiNode* m_pkParent;
    NiTransform m_kLocal;
    NiTransform m_kWorld;
    NiTransform m_kPreviousWorld;
    NiBound m_kWorldBound;
    NiCollisionObject* m_spCollisionObject;
    uint64_t m_uFlags;
    void* uiUserData;
    void* unk118;
};

class BSGeometry : public NiAVObject {
public:
    NiBound kModelBound;
    NiPointer<NiProperty> spProperties[2];
};

namespace Interface3D {
class Renderer {
public:
    void SetUpDisplayAndMask(BSGeometry* apGeometry);

private:
    void SetupDisplay(BSGeometry* apGeometry);

public:
    void* unk000;
    void* unk008;
    void* unk010;
    void* unk018;
    void* unk020;
    void* unk028;
    void* unk030;
    void* unk038;
    void* unk040;
    void* unk048;
    void* unk050;
    void* unk058;
    void* unk060;
    void* unk068;
    void* unk070;
    void* unk078;
    void* unk080;
    void* unk088;
    void* unk090;
    void* unk098;
    void* unk0A0;
    void* unk0A8;
    void* unk0B0;
    void* unk0B8;
    void* unk0C0;
    void* unk0C8;
    void* unk0D0;
    void* unk0D8;
    void* unk0E0;
    void* unk0E8;
    void* unk0F0;
    void* unk0F8;
    void* unk100;
    void* unk108;
    void* uiUserData;
    void* unk118;
    void* unk120;
    void* unk128;
    void* unk130;
    void* unk138;
    void* unk140;
    void* unk148;
    void* unk150;
    void* unk158;
    void* unk160;
    void* unk168;
    void* unk170;
    void* unk178;
    void* unk180;
    void* unk188;
    void* unk190;
    void* unk198;
    void* unk1A0;
    void* unk1A8;
    void* unk1B0;
    void* unk1B8;
    void* unk1C0;
    void* unk1C8;
    void* unk1D0;
    void* unk1D8;
    void* unk1E0;
    void* unk1E8;
    void* unk1F0;
    float fMenuDiffuseIntensity;
    float fMenuEmitIntensity;
    float fMenuDiffuseIntensityWA;
    float fMenuEmitIntensityWA;
    BSFixedString strName;
    BSFixedString strScreenGeomName;
    BSFixedString strScreenMaterialName;
    BSFixedString strMaskedGeomName;
    BSFixedString strMaskedMaterialName;
};
}

static __forceinline const BSFixedString& GetMaterialName(BSGeometry* apGeometry)
{
    NiProperty* pProperty = apGeometry->spProperties[1];
    if (pProperty)
        return pProperty->GetName();
    // Q14: the function-local static "empty" written out by hand, because the shared symbol map has no names for it
    // or its guard yet
    if (!(BSFixedString_QEmptyString_local_static_guard & 1)) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        new (&BSFixedString_QEmptyString_empty) BSFixedString("");
        atexit(atexit_BSFixedString_QEmptyString_empty);
    }
    return BSFixedString_QEmptyString_empty;
}

static __forceinline bool StartsWith(const char* apString, const char* apPrefix, const BSFixedString& arPrefix)
{
    return !strncmp(apString, apPrefix, arPrefix.QLength());
}

// src: PC_PDB_2019 0x140ae7310
void Interface3D::Renderer::SetUpDisplayAndMask(BSGeometry* apGeometry)
{
    const BSFixedString& rGeomName = apGeometry->GetName();
    const BSFixedString& rMaterialName = GetMaterialName(apGeometry);
    bool bHasGeomName = rGeomName.QLength() != 0;
    bool bHasMaterialName = rMaterialName.QLength() != 0;
    if (bHasGeomName || bHasMaterialName) {
        bool bMasked = false;
        if (strMaskedGeomName.QLength() || strMaskedMaterialName.QLength()) {
            bMasked = true;
            if (strMaskedGeomName.QLength())
                bMasked &= bHasGeomName && StartsWith(rGeomName.QString(), strMaskedGeomName.QString(), strMaskedGeomName);
            if (bMasked && strMaskedMaterialName.QLength())
                bMasked &= bHasMaterialName && rMaterialName == strMaskedMaterialName;
        }
        if (bMasked) {
            static_cast<BSShaderProperty*>(static_cast<NiProperty*>(apGeometry->spProperties[1]))->SetFlag(11, true);
        } else {
            bool bScreen = false;
            if (strScreenGeomName.QLength() || strScreenMaterialName.QLength()) {
                bScreen = true;
                if (strScreenGeomName.QLength())
                    bScreen &= bHasGeomName && StartsWith(rGeomName.QString(), strScreenGeomName.QString(), strScreenGeomName);
                if (bScreen && strScreenMaterialName.QLength())
                    bScreen &= bHasMaterialName && rMaterialName == strScreenMaterialName;
            }
            if (bScreen)
                SetupDisplay(apGeometry);
        }
    }
}
}   // namespace ns_Interface3D_Renderer_SetUpDisplayAndMask

// @f4 0x140ae8110  game/interface/Interface3DRenderer.cpp:671
namespace ns_Interface3D_Renderer_RenderPrepassesAndMenus {
class UI;
class NiCamera;
class ShadowSceneNode;
class ImageSpaceManager;
struct ImageSpaceBaseData;
struct GraphicsRenderer;




namespace Interface3D {
class Renderer;
}

struct MenuEffect {
    char pad000[0xb0];
    bool bDrawingMenus;
    char pad0b1[0x108 - 0xb1];
    Interface3D::Renderer *pRenderer;
};
struct ImageEffects {
    char pad000[0x218];
    MenuEffect *pMenuEffect;
};
class ImageSpaceManager {
public:
    char pad00[0x18];
    ImageEffects *pEffects;
    char pad20[0x68 - 0x20];
    const ImageSpaceBaseData *pOverrideBaseData;
};

struct RenderState {
    unsigned uiDirty;
    char pad004[0xd0 - 4];
    int iAlphaBlendMode;

    void SetMode(int aiMode) {
        if (iAlphaBlendMode != aiMode) {
            uiDirty |= 0x10;
            iAlphaBlendMode = aiMode;
        }
    }
};
struct RenderContext {
    char pad0000[0x1b70];
    RenderState state;
};

extern bool UI_CopyQuadsToCustomRenderer(UI *self, const BSFixedString &arCustomRenderName);
extern void BSGraphics_RenderTargetManager_AcquireRenderTarget(RenderTargetManager *self, int aRenderTarget);
extern void BSGraphics_RenderTargetManager_AcquireDepthStencil(RenderTargetManager *self, int aDepthTarget);
extern void BSGraphics_Renderer_SetClearColor(GraphicsRenderer *self, float r, float g, float b, float a);
extern void BSGraphics_RenderTargetManager_SetCurrentRenderTarget(RenderTargetManager *self, int aIndex, int aRenderTarget, int aMode);
extern void BSGraphics_RenderTargetManager_SetCurrentViewportDefault(RenderTargetManager *self);
extern void BSGraphics_Renderer_Flush(GraphicsRenderer *self);
extern void VatsEffectControl_RenderMask(NiCamera *apCamera);
extern bool UI_CustomRenderHasMenus(UI *self, const BSFixedString &arCustomRenderName);
extern void BSReadWriteLock_LockForRead(BSReadWriteLock *self);
extern void BSGraphics_RenderTargetManager_SetCurrentDepthStencilTarget(RenderTargetManager *self, int aDepthStencilTarget, int aMode, int aSlice, bool abUseHTILE);
extern void ImageSpaceManager_RenderEffect_ImageSpaceEffectEnum_2(ImageSpaceManager *self, int aiEffect, int aiDestTarget, ImageSpaceEffectParam *apParam);
extern void BSReadWriteLock_UnlockRead(BSReadWriteLock *self);
extern void ImageSpaceManager_PushEOFData(ImageSpaceManager *self);
extern void ImageSpaceManager_SetOverrideBaseData(ImageSpaceManager *self, const ImageSpaceBaseData *apBaseData);
extern void ImageSpaceManager_ResetToBaseData(ImageSpaceManager *self);
extern void BSGraphics_Renderer_ClearDepthStencil(GraphicsRenderer *self, int aeClearFlags);
extern void ImageSpaceManager_RestoreEOFData(ImageSpaceManager *self);
extern void ImageSpaceManager_Gamma(int auiSrc, int auiDst, bool abResizeToFullResolution);
extern bool UI_ImageSpace_RenderMenus(UI *self, const BSFixedString &arCustomRenderName, bool abRenderMenu);
extern void ImageSpaceManager_RenderEffect_ImageSpaceEffectEnum(ImageSpaceManager *self, int aiEffect, int aiSourceTarget, int aiDestTarget, ImageSpaceEffectParam *apParam);
extern void BSGraphics_RenderTargetManager_ReleaseRenderTarget(RenderTargetManager *self, int aRenderTarget);
extern void BSGraphics_RenderTargetManager_ReleaseDepthStencil(RenderTargetManager *self, int aDepthTarget);

struct TraverseClosure {
    Interface3D::Renderer *pThis;
};
extern unsigned BSVisit_TraverseScenegraphGeometries_lambda_6c82a404(NiAVObject *apRoot, TraverseClosure &arVisitor);

extern UI *BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
extern RenderTargetManager BSGraphics_gRenderTargetManager;
extern GraphicsRenderer BSGraphics_gRenderer;
extern bool VatsEffectControl_bAlwaysRenderMask;
extern int BSShaderManager_St_uiPipboyScreenTarget;
extern ImageSpaceManager *ImageSpaceManager_pInstance;
extern ImageSpaceBaseData ImageSpaceManager_kInitBaseData;
extern __declspec(thread) uint32_t etMemContextS;
extern __declspec(thread) RenderContext *BSGraphics_pCurContext;
extern RenderContext *BSGraphics_pDefaultContext;

inline RenderState &CurrentRenderState() {
    return BSGraphics_pCurContext ? BSGraphics_pCurContext->state : BSGraphics_pDefaultContext->state;
}

struct ScopedMemoryContext {
    explicit ScopedMemoryContext(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext() { etMemContextS = saved; }
    uint32_t saved;
};

struct BSAutoReadLock {
    explicit BSAutoReadLock(BSReadWriteLock &arLock) : pLock(&arLock) { BSReadWriteLock_LockForRead(pLock); }
    ~BSAutoReadLock() {
        if (pLock)
            BSReadWriteLock_UnlockRead(pLock);
    }
    BSReadWriteLock *pLock;
};

namespace Interface3D {
class Renderer {
public:
    char ColorFXInfosA[24];
    char BackgroundFXInfosA[24];
    BSReadWriteLock CachedQuadsLock;
    NiColorA ClearColor;
    float OpacityAlpha;
    bool bEnabled;
    bool _Offscreen3DEnabled;
    bool bHideScreenWhenDisabled;
    bool bUsePremultAlpha;
    bool bClearRenderTarget;
    bool bClearDepthStencilMainScreen;
    bool bClearDepthStencilOffscreen;
    bool bPostAA;
    bool bUseFullPremultAlpha;
    bool AlwaysRenderWhenEnabled;
    bool bDefRenderMainScreen;
    bool EnableAO;
    bool UseLongRangeCamera;
    bool NeedsLightSetup;
    bool NeedsLightSetupOffscreen;
    int bgmode;
    int postfx;
    int highlightfx;
    int omsize;
    int screenmode;
    int eMenuBlend;
    int eDepth;
    NiPointer<NiAVObject> spWorldAttachedElementRoot;
    NiPointer<NiAVObject> spScreenAttachedElementRoot;
    NiPointer<NiAVObject> spOffscreenElement;
    char spDisplayGeometryA[24];
    NiAVObject *pElementRequiringFullVieport;
    NiAVObject *pHighlightedElement;
    bool bHighlightOffscreen;
    char pipfx[112];
    char vatsfx[112];
    NiPointer<NiAVObject> spAccum;
    NiPointer<NiCamera> spCamera_PipboyAspect;
    NiPointer<NiCamera> spCamera_NativeAspect;
    NiPointer<NiCamera> spCamera_NativeAspect_LongRange;
    int iCustomRenderTarget;
    int iCustomSwapTarget;
    char MainLightsA[24];
    char OffscreenLightsA[24];
    float fMenuDiffuseIntensity;
    float fMenuEmitIntensity;
    float fMenuDiffuseIntensityWA;
    float fMenuEmitIntensityWA;
    BSFixedString strName;
    BSFixedString strScreenGeomName;
    BSFixedString strScreenMaterialName;
    BSFixedString strMaskedGeomName;
    BSFixedString strMaskedMaterialName;
    void *pDirectionalLight;
    NiPointer<ShadowSceneNode> spScreenSSN;
    NiPointer<ShadowSceneNode> spOffscreenSSN;

private:
    unsigned InitialOffscreenTarget();
    void DisableDisplays();
    void DrawModel(NiAVObject *apRoot, ShadowSceneNode *apSSN, NiCamera *apCamera, unsigned auiTarget, bool abUseForwardRenderer, bool bClearDepthStencil, bool aCameraJitter);
    void DrawPostFX();
    void RenderPrepassesAndMenus();
public:

    int GetDestTarget() const {
        int dest = iCustomRenderTarget;
        if (dest == -1) {
            switch (postfx) {
            case 2:
            case 3:
                dest = 63;
                break;
            default:
                switch (omsize) {
                case 0:
                    dest = 60;
                    break;
                case 1:
                    dest = 63;
                    break;
                case 2:
                    dest = 64;
                    break;
                }
                break;
            }
        }
        return dest;
    }

    NiCamera *GetCamera(unsigned auiTarget) const {
        if (auiTarget == 60 || auiTarget == 61)
            return spCamera_PipboyAspect;
        return UseLongRangeCamera ? spCamera_NativeAspect_LongRange : spCamera_NativeAspect;
    }

    bool IsPostFXDeferredStyle() const {
        switch (postfx) {
        case 4:
        case 5:
        case 6:
            return true;
        default:
            return false;
        }
    }
    static void SetClear(const NiColorA &c) {
        BSGraphics_Renderer_SetClearColor(&BSGraphics_gRenderer, c.r, c.g, c.b, c.a);
    }
    bool UsesDeferredRenderer() const {
        if (IsPostFXDeferredStyle() || postfx == 3)
            return true;
        return false;
    }
};
}

// src: PC_PDB_2019 0x140ae8110
void Interface3D::Renderer::RenderPrepassesAndMenus() {
    ScopedMemoryContext context(0x42);
    UI_CopyQuadsToCustomRenderer(BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer, strName);
    unsigned target = InitialOffscreenTarget();
    int dest = GetDestTarget();
    BSGraphics_RenderTargetManager_AcquireRenderTarget(&BSGraphics_gRenderTargetManager, target);
    if (target != dest)
        BSGraphics_RenderTargetManager_AcquireRenderTarget(&BSGraphics_gRenderTargetManager, dest);
    if (omsize == 0)
        BSGraphics_RenderTargetManager_AcquireDepthStencil(&BSGraphics_gRenderTargetManager, 3);

    bool bOffscreen;
    if (_Offscreen3DEnabled && (spOffscreenElement || (pHighlightedElement && bHighlightOffscreen)))
        bOffscreen = true;
    else
        bOffscreen = false;
    int menuTarget = omsize == 0 ? 60 : 52;
    int depth = omsize == 0 ? 3 : 1;

    if ((highlightfx == 1 && bHighlightOffscreen) || postfx == 4) {
        VatsEffectControl_bAlwaysRenderMask = true;
        BSGraphics_Renderer_SetClearColor(&BSGraphics_gRenderer, 0.0f, 0.0f, 0.0f, 0.0f);
        BSGraphics_RenderTargetManager_SetCurrentRenderTarget(&BSGraphics_gRenderTargetManager, 0, 62, BSGraphics::SRTM_CLEAR);
        BSGraphics_RenderTargetManager_SetCurrentViewportDefault(&BSGraphics_gRenderTargetManager);
        BSGraphics_Renderer_Flush(&BSGraphics_gRenderer);
        VatsEffectControl_RenderMask(GetCamera(target));
        VatsEffectControl_bAlwaysRenderMask = false;
    }

    if (screenmode != 0) {
        NiAVObject *pRoot;
        if (screenmode == 1)
            pRoot = spWorldAttachedElementRoot;
        else
            pRoot = spScreenAttachedElementRoot;
        BSShaderManager_St_uiPipboyScreenTarget = dest;
        if (bOffscreen || UI_CustomRenderHasMenus(BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer, strName)) {
            TraverseClosure visitor = { this };
            BSVisit_TraverseScenegraphGeometries_lambda_6c82a404(pRoot, visitor);
        } else {
            DisableDisplays();
        }
    }

    switch (postfx) {
    case 2:
    case 3:
        if (spScreenAttachedElementRoot->IsFadeNode()) {
            MenuEffect *pEffect = ImageSpaceManager_pInstance->pEffects->pMenuEffect;
            BSAutoReadLock lock(CachedQuadsLock);
            pEffect->pRenderer = this;
            BSGraphics_RenderTargetManager_SetCurrentDepthStencilTarget(&BSGraphics_gRenderTargetManager, depth, BSGraphics::SRTM_NO_CLEAR, 0, false);
            int renderTarget = bOffscreen ? menuTarget : target;
            BSGraphics_RenderTargetManager_SetCurrentRenderTarget(&BSGraphics_gRenderTargetManager, 0, renderTarget, BSGraphics::SRTM_NO_CLEAR);
            pEffect->bDrawingMenus = true;
            ImageSpaceManager_RenderEffect_ImageSpaceEffectEnum_2(ImageSpaceManager_pInstance, ::ImageSpaceManager::EFFECT_HUD_GLASS, renderTarget, 0);
            pEffect->bDrawingMenus = false;
        } else {
            SetClear(ClearColor);
            BSGraphics_RenderTargetManager_SetCurrentRenderTarget(&BSGraphics_gRenderTargetManager, 0, bOffscreen ? menuTarget : target, bClearRenderTarget ? 0 : 3);
            BSGraphics_RenderTargetManager_SetCurrentDepthStencilTarget(&BSGraphics_gRenderTargetManager, depth, BSGraphics::SRTM_NO_CLEAR, 0, false);
        }
        break;
    default:
        SetClear(ClearColor);
        BSGraphics_RenderTargetManager_SetCurrentRenderTarget(&BSGraphics_gRenderTargetManager, 0, bOffscreen ? menuTarget : target, bClearRenderTarget ? 0 : 3);
        if (omsize == 2) {
            BSGraphics_RenderTargetManager_SetCurrentDepthStencilTarget(&BSGraphics_gRenderTargetManager, 0, BSGraphics::SRTM_NO_CLEAR, 0, false);
        } else {
            BSGraphics_RenderTargetManager_SetCurrentDepthStencilTarget(&BSGraphics_gRenderTargetManager, depth, bClearDepthStencilOffscreen ? 0 : 3, 0, false);
            if (bClearDepthStencilOffscreen)
                BSGraphics_Renderer_ClearDepthStencil(&BSGraphics_gRenderer, BSGraphics::CLEAR_DEPTH_STENCIL_TARGET_ALL);
        }
        break;
    }
    BSGraphics_RenderTargetManager_SetCurrentViewportDefault(&BSGraphics_gRenderTargetManager);
    BSGraphics_Renderer_Flush(&BSGraphics_gRenderer);

    if (bOffscreen) {
        ImageSpaceManager *pManager = ImageSpaceManager_pInstance;
        ImageSpaceManager_PushEOFData(pManager);
        const ImageSpaceBaseData *pOldData = pManager->pOverrideBaseData;
        ImageSpaceManager_SetOverrideBaseData(pManager, &ImageSpaceManager_kInitBaseData);
        ImageSpaceManager_ResetToBaseData(pManager);
        CurrentRenderState().SetMode(2);
        DrawModel(spOffscreenElement, spOffscreenSSN, GetCamera(target), menuTarget, !UsesDeferredRenderer(), true, !bPostAA);
        CurrentRenderState().SetMode(1);
        ImageSpaceManager_SetOverrideBaseData(pManager, pOldData);
        ImageSpaceManager_ResetToBaseData(pManager);
        ImageSpaceManager_RestoreEOFData(pManager);
        if (postfx != 3 && postfx != 4)
            ImageSpaceManager_Gamma(menuTarget, target, false);
        else
            ImageSpaceManager_Gamma(menuTarget, 37, false);
    }

    bool bRendered = BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer && UI_ImageSpace_RenderMenus(BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer, strName, true);
    if ((bOffscreen || bRendered) && postfx != 0)
        DrawPostFX();
    if (highlightfx == 1)
        ImageSpaceManager_RenderEffect_ImageSpaceEffectEnum(ImageSpaceManager_pInstance, ::ImageSpaceManager::EFFECT_VATS_TARGET, target, dest, 0);
    BSGraphics_RenderTargetManager_ReleaseRenderTarget(&BSGraphics_gRenderTargetManager, target);
    if (target != dest)
        BSGraphics_RenderTargetManager_ReleaseRenderTarget(&BSGraphics_gRenderTargetManager, dest);
    if (omsize == 0)
        BSGraphics_RenderTargetManager_ReleaseDepthStencil(&BSGraphics_gRenderTargetManager, 3);
}
}   // namespace ns_Interface3D_Renderer_RenderPrepassesAndMenus

// @f4 0x140ae8c10  game/interface/Interface3DRenderer.cpp:1225
namespace ns_Interface3D_Renderer_DrawPostFX {
extern void BSReadWriteLock_LockForRead(BSReadWriteLock *);
extern void BSReadWriteLock_UnlockRead(BSReadWriteLock *);
class OldScreenEffectControl {
public:
  float uvOffsetX, uvOffsetY, burstAmount, brightness, vScanState, vScanRate;
  float pulseIntensity, pulseRate, flickerMinDelay, flickerMaxDelay,
      flickerMinDuration, flickerMaxDuration;
  float flickerFrequency, flickerBrightness, vScanDelayMin, vScanDelayMax;
  void SetPulse(float first, float second) {
    pulseIntensity = first;
    pulseRate = second;
  }
  void SetFlicker(float first, float second) {
    flickerFrequency = first;
    flickerBrightness = second;
  }
  void SetFlickerDelay(float first, float second) {
    flickerMinDelay = first;
    flickerMaxDelay = second;
  }
  void SetFlickerDuration(float first, float second) {
    flickerMinDuration = first;
    flickerMaxDuration = second;
  }
  void SetVerticalScanDelay(float first, float second) {
    vScanDelayMin = first;
    vScanDelayMax = second;
  }
  bool doScanlines;
};
extern void OldScreenEffectControl_Update(OldScreenEffectControl *);
namespace Interface3D {
class Renderer;
}
struct MenuEffect {
  char parameters[0x108];
  Interface3D::Renderer *renderer;
};
struct ImageEffects {
  char effectSlots[0x218];
  MenuEffect *menuEffect;
};
class ImageSpaceManager {
public:
  char state[0x18];
  ImageEffects *effects;
};
class ImageSpaceEffectParam;
extern ImageSpaceManager *ImageSpaceManager_pInstance;
extern void ImageSpaceManager_RenderEffect_ImageSpaceEffectEnum(ImageSpaceManager *, int, int, int,
                          ImageSpaceEffectParam *);
struct RenderTargetManager;
struct GraphicsRenderer;
extern RenderTargetManager BSGraphics_gRenderTargetManager;
extern GraphicsRenderer BSGraphics_gRenderer;
extern void BSGraphics_RenderTargetManager_SetCurrentDepthStencilTarget(RenderTargetManager *, int, int, int, bool);
extern void BSGraphics_RenderTargetManager_SetCurrentRenderTarget(RenderTargetManager *, int, int, int);
extern void BSGraphics_Renderer_SetClearColor(GraphicsRenderer *, float, float, float, float);
extern void BSGraphics_Renderer_ClearColor(GraphicsRenderer *);
extern void BSGraphics_Renderer_Flush(GraphicsRenderer *);
extern float ImageSpaceEffectPipboyScreen_fScanlineFrequency, ImageSpaceEffectPipboyScreen_fBurstAmount, ImageSpaceEffectPipboyScreen_fVScanState, ImageSpaceEffectPipboyScreen_fVHoldAmount,
    BSShaderManager_St_fPipboyScreenDiffuseIntensityWA, BSShaderManager_St_fPipboyScreenEmitIntensityWA, ImageSpaceEffectPipboyScreen_fBrightness;
extern float ImageSpaceEffectModMenu_fTime, appTimer_fRealTimeDelta;
extern bool ImageSpaceEffectModMenu_bHighlightAll, ImageSpaceEffectModMenu_bScanlines, ImageSpaceEffectModMenu_bPulse;
extern unsigned VatsEffectControl_Targets_iSize;
extern SettingT<INISettingCollection> bPipboyDisableFX;
extern SettingT<INISettingCollection> fPipboyFlickerBrightness;
extern SettingT<INISettingCollection> fPipboyFlickerDelayMax;
extern SettingT<INISettingCollection> fPipboyFlickerDelayMin;
extern SettingT<INISettingCollection> fPipboyFlickerDurationMax;
extern SettingT<INISettingCollection> fPipboyFlickerDurationMin;
extern SettingT<INISettingCollection> fPipboyFlickerFrequency;
extern SettingT<INISettingCollection> fPipboyPulseIntensity;
extern SettingT<INISettingCollection> fPipboyPulseRate;
extern SettingT<INISettingCollection> fPipboyScanlineFrequency;
extern SettingT<INISettingCollection> fPipboyVerticalScanDelayMax;
extern SettingT<INISettingCollection> fPipboyVerticalScanDelayMin;
extern SettingT<INISettingCollection> fPipboyVerticalScanRate;
struct ReadGuard {
  BSReadWriteLock *lock;
  explicit ReadGuard(BSReadWriteLock &value) : lock(&value) {
    BSReadWriteLock_LockForRead(lock);
  }
  ~ReadGuard() {
    if (lock)
      BSReadWriteLock_UnlockRead(lock);
  }
};
namespace Interface3D {
class Renderer {
public:
  char shaderArrays[48];
  BSReadWriteLock CachedQuadsLock;
  char displayOptions[0x28];
  unsigned postfx, highlightfx, omsize;
  char geometry[0xb0 - 0x6c];
  void *pHighlightedElement;
  bool bHighlightOffscreen;
  char highlightState[3];
  OldScreenEffectControl pipfx;
  char otherEffects[0x1c0 - 0xbc - sizeof(OldScreenEffectControl)];
  int iCustomRenderTarget, iCustomSwapTarget;
  char lighting[0x200 - 0x1c8];
  float fMenuDiffuseIntensityWA, fMenuEmitIntensityWA;
  void DrawPostFX();
};
// src: PC_PDB_2019 0x140ae8c10
void Renderer::DrawPostFX() {
  if (postfx == 1) {
    pipfx.SetPulse(fPipboyPulseIntensity.uValue.f, fPipboyPulseRate.uValue.f);
    pipfx.SetFlicker(fPipboyFlickerFrequency.uValue.f,
                     fPipboyFlickerBrightness.uValue.f);
    pipfx.SetFlickerDelay(fPipboyFlickerDelayMin.uValue.f,
                          fPipboyFlickerDelayMax.uValue.f);
    pipfx.SetFlickerDuration(fPipboyFlickerDurationMin.uValue.f,
                             fPipboyFlickerDurationMax.uValue.f);
    pipfx.SetVerticalScanDelay(fPipboyVerticalScanDelayMin.uValue.f,
                               fPipboyVerticalScanDelayMax.uValue.f);
    pipfx.vScanRate = fPipboyVerticalScanRate.uValue.f;
    OldScreenEffectControl_Update(&pipfx);
    ImageSpaceEffectPipboyScreen_fScanlineFrequency =
        pipfx.doScanlines ? fPipboyScanlineFrequency.uValue.f : 0.0f;
    ImageSpaceEffectPipboyScreen_fBurstAmount = pipfx.burstAmount;
    ImageSpaceEffectPipboyScreen_fVScanState = pipfx.vScanState;
    ImageSpaceEffectPipboyScreen_fVHoldAmount = pipfx.uvOffsetY;
    BSShaderManager_St_fPipboyScreenDiffuseIntensityWA = fMenuDiffuseIntensityWA;
    BSShaderManager_St_fPipboyScreenEmitIntensityWA = fMenuEmitIntensityWA;
    ImageSpaceEffectPipboyScreen_fBrightness = pipfx.brightness;
    int input, dest;
    dest = iCustomRenderTarget;
    if (dest == -1) {
      switch (postfx) {
      case 2:
      case 3:
        dest = 63;
        break;
      default: {
        switch (omsize) {
        case 0:
          dest = 60;
          break;
        case 1:
          dest = 63;
          break;
        case 2:
          dest = 64;
          break;
        }
      } break;
      }
    }
    int swap = iCustomSwapTarget;
    if (!postfx || (pHighlightedElement && bHighlightOffscreen)) {
      input = iCustomRenderTarget;
      if (input == -1) {
        switch (postfx) {
        case 2:
        case 3:
          input = 63;
          break;
        default: {
          switch (omsize) {
          case 0:
            input = 60;
            break;
          case 1:
            input = 63;
            break;
          case 2:
            input = 64;
            break;
          }
        } break;
        }
      }
    } else {
      input = swap;
      if (input == -1) {
        switch (postfx) {
        case 2:
        case 3:
          input = 63;
          break;
        default: {
          switch (omsize) {
          case 0:
            input = 61;
            break;
          case 1:
            input = 63;
            break;
          case 2:
            input = 64;
            break;
          }
        } break;
        }
      }
    }
    ImageSpaceManager_RenderEffect_ImageSpaceEffectEnum(ImageSpaceManager_pInstance, bPipboyDisableFX.uValue.b ? 72 : 66, input,
                  dest, 0);
  } else if (postfx - 2u <= 1u) {
    int menuTarget = omsize == 0 ? 60 : 52;
    MenuEffect *effect = ImageSpaceManager_pInstance->effects->menuEffect;
    ReadGuard guard(CachedQuadsLock);
    effect->renderer = this;
    BSGraphics_RenderTargetManager_SetCurrentDepthStencilTarget(&BSGraphics_gRenderTargetManager, 0, BSGraphics::SRTM_NO_CLEAR, 0, false);
    ImageSpaceManager_RenderEffect_ImageSpaceEffectEnum(ImageSpaceManager_pInstance, ::ImageSpaceManager::EFFECT_HUD_GLASS, 63, postfx == 3 ? menuTarget : 62, 0);
    if (postfx == 3)
      ImageSpaceManager_RenderEffect_ImageSpaceEffectEnum(ImageSpaceManager_pInstance, ::ImageSpaceManager::EFFECT_MOD_MENU, 37,
                    iCustomRenderTarget == -1 ? 63 : iCustomRenderTarget, 0);
  } else if (postfx >= 4 && postfx <= 6) {
    ImageSpaceEffectModMenu_fTime += appTimer_fRealTimeDelta;
    unsigned mode = postfx;
    ImageSpaceEffectModMenu_bHighlightAll = mode == 5 || mode == 6;
    if (VatsEffectControl_Targets_iSize <= 0u) {
      BSGraphics_Renderer_SetClearColor(&BSGraphics_gRenderer, 0, 0, 0, 0);
      BSGraphics_RenderTargetManager_SetCurrentRenderTarget(&BSGraphics_gRenderTargetManager, 0, 15, BSGraphics::SRTM_CLEAR);
      BSGraphics_Renderer_ClearColor(&BSGraphics_gRenderer);
      BSGraphics_Renderer_Flush(&BSGraphics_gRenderer);
    }
    if (postfx == 6) {
      ImageSpaceEffectModMenu_bScanlines = false;
      ImageSpaceEffectModMenu_bPulse = false;
    } else {
      ImageSpaceEffectModMenu_bScanlines = true;
      ImageSpaceEffectModMenu_bPulse = true;
    }
    int target;
    target = iCustomRenderTarget;
    if (target == -1) {
      switch (postfx) {
      case 2:
      case 3:
        target = 63;
        break;
      default: {
        switch (omsize) {
        case 0:
          target = 60;
          break;
        case 1:
          target = 63;
          break;
        case 2:
          target = 64;
          break;
        }
      } break;
      }
    }
    ImageSpaceManager_RenderEffect_ImageSpaceEffectEnum(ImageSpaceManager_pInstance, ::ImageSpaceManager::EFFECT_MOD_MENU, 26, target, 0);
  }
}
} // namespace Interface3D
}   // namespace ns_Interface3D_Renderer_DrawPostFX

// @f4 0x140ae9020  game/interface/Interface3DRenderer.cpp:1037
namespace ns_Interface3D_Renderer_DrawModel {
class NiDirectionalLight;

class NiColor {
public:
    NiColor() : r(0.0f), g(0.0f), b(0.0f) {}
    NiColor(float afR, float afG, float afB) : r(afR), g(afG), b(afB) {}
    float r, g, b;
};


class NiAVObject {
public:
    virtual ~NiAVObject();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void Reserved03();
    virtual void Reserved04();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual void IsGeometry();
    virtual void IsTriStrips();
    virtual void Reserved0A();
    virtual void Reserved0B();
    virtual void Reserved0C();
    virtual void Reserved0D();
    virtual void Reserved0E();
    virtual void Reserved0F();
    virtual void IsNiTriShape();
    virtual void IsParticlesGeom();
    virtual void IsParticleSystem();
    virtual void IsLinesGeom();
    virtual void IsLight();
    virtual void IsBhkNiCollisionObject();
    virtual void IsBhkBlendCollisionObject();
    virtual void IsBhkRigidBody();
    virtual void IsBhkLimitedHingeConstraint();
    virtual void IsbhkNPCollisionObject();
    virtual void Reserved1A();
    virtual void Reserved1B();
    virtual void Reserved1C();
    virtual void Reserved1D();
    virtual void Reserved1E();
    virtual void Reserved1F();
    virtual void ProcessClone();
    virtual void PostLinkObject();
    virtual void StreamCanSkip();
    virtual void GetStreamableRTTI();
    virtual void GetBlockAllocationSize();
    virtual void GetGroup();
    virtual void SetGroup();
    virtual void IsNiControllerManager();
    virtual void UpdateControllers();
    virtual void PerformOp();
    virtual void Reserved2A();
    virtual void Reserved2B();
    virtual void Reserved2C();
    virtual void Reserved2D();
    virtual void Reserved2E();
    virtual void Reserved2F();
    virtual void UpdateDownwardPass();
    virtual void UpdateSelectedDownwardPass();
    virtual void UpdateRigidDownwardPass();
    virtual void UpdateWorldBound();
    virtual void UpdateWorldData();
    virtual void UpdateTransformAndBounds();
    virtual void UpdateTransforms();
    virtual void PreAttachUpdate();
    virtual void PostAttachUpdate();
    virtual void OnVisible();
    virtual void AttachChild(NiAVObject *apChild, bool abFirstAvail);
    virtual void Reserved3B();
    virtual void Reserved3C();
    virtual void DetachChild(NiAVObject *apChild);

    char pad08[0x98];
    NiPoint3 worldTranslate;
};

class NiCamera : public NiAVObject {
};

class ShadowSceneNode : public NiAVObject {
};

class NiUpdateData {
public:
    NiUpdateData() : fTime(0.0f), pCamera(0), pParent(0), uiFlags(0) {}
    float fTime;
    NiCamera* pCamera;
    void *pParent;
    unsigned uiFlags;
};

class BSShaderAccumulator {
public:
    char pad000[0xb1];
    bool bRenderDecals;
    char pad0b2[0x558 - 0xb2];
    ShadowSceneNode *pActiveShadowSceneNode;
    unsigned eRenderMode;
    char pad564[0x570 - 0x564];
    NiPoint3 EyePosition;
};

class BSCullingProcess {
public:
    BSCullingProcess(NiVisibleArray *apVisibleSet);
    virtual ~BSCullingProcess();

    bool bUseVirtualAppend;
    NiVisibleArray *pVisibleSet;
    NiCamera *pCamera;
    char pad020[0x158 - 0x20];
    unsigned eCullMode;
    char pad15c[0x1a0 - 0x15c];
};

class ImageSpaceEffect {
public:
    virtual ~ImageSpaceEffect();
    virtual void Render();
    virtual void Dispatch();
    virtual void Setup();
    virtual void Shutdown();
    virtual void BorrowTextures();
    virtual void ReturnTextures();
    virtual void UpdateComputeShaderParam();
    virtual bool IsActive();

    bool bIsActive;
};

class ImageSpaceEffectOption : public ImageSpaceEffect {
public:
    void SetOption(bool abValue) {
        bOption = abValue;
        bIsActive = bEnabled || bOption;
    }
    char pad010[0x120 - 0x10];
    bool bEnabled;
    bool bOption;
};

struct ImageSpaceEffects {
    char pad000[0x228];
    ImageSpaceEffect *pEffectA;
    ImageSpaceEffect *pEffectB;
    ImageSpaceEffectOption *pEffectC;
};

class ImageSpaceManager {
public:
    char pad00[0x18];
    ImageSpaceEffects *pEffects;
};

struct RenderPassState {
    void SetTarget(void *apTarget) {
        if (pTarget != apTarget) {
            uiDirty |= 0x40;
            pTarget = apTarget;
        }
    }
    char pad000[0x14];
    unsigned uiDirty;
    char pad018[0x410 - 0x18];
    void *pTarget;
};

struct RenderPassContext {
    char pad0000[0x1b70];
    RenderPassState state;
};

struct RenderTargetProperties {
    unsigned uiWidth;
    char pad04[0x1c];
};

struct RenderTargetManager {
    RenderTargetProperties RenderTargetDataA[100];
    char padc80[0xf88 - 0xc80];
    float fWidthRatio;
};


struct GraphicsState;
struct GraphicsRenderer;

template <class T>
class NiPointer {
public:
    operator T *() const { return pObject; }
    T *operator->() const { return pObject; }
    T *pObject;
};

extern void BSShaderManager_SetShadowSceneNode(int aiIndex, ShadowSceneNode *apSSN);
extern void BSGraphics_State_CacheCameraData(GraphicsState *self, const NiCamera *apCamera, bool aAddJitter);
extern void BSGraphics_State_SetCameraData(GraphicsState *self, const NiCamera *apCamera, bool aAddJitter, float aDepthNear, float aDepthFar);
extern void BSCullingProcess_SetAccumulator(BSCullingProcess *self, NiAccumulator *apAccumulator);
extern void SettingHandlerMap_SettingUpdated(const Setting &arSetting);
extern void BSShaderManager_GetDirectionalAmbientColors(NiColor (*aOutColorsA)[2], bool abOriginalSettings);
extern void BSShaderManager_SetDirectionalAmbientColors(const NiColor (*aColorsA)[2], const NiColor &arSpecular, float afScale);
extern void ShadowSceneNode_ProcessQueuedLights(ShadowSceneNode *self, BSCullingProcess *apCullingProcess);
extern void NiAVObject_Update(NiAVObject *self, NiUpdateData &arData);
extern void ShadowSceneNode_SetSunLight(ShadowSceneNode *self, NiDirectionalLight *apLight);
extern void BSGraphics_Renderer_ResetZPrePass(GraphicsRenderer *self);
extern void BSShaderUtil_AccumulateScene(NiCamera *apCamera, NiAVObject *apScene, BSCullingProcess &aCuller, bool abFadeNodeOnVisible);
extern void BSGraphics_RenderTargetManager_SetCurrentDepthStencilTarget(RenderTargetManager *self, int aDepthStencilTarget, int aMode, int aSlice, bool abUseHTILE);
extern void BSGraphics_RenderTargetManager_SetCurrentRenderTarget(RenderTargetManager *self, int aIndex, int aRenderTarget, int aMode);
extern void BSGraphics_RenderTargetManager_SetCurrentViewportForceToRenderTargetDimensions(RenderTargetManager *self);
extern void BSGraphics_RenderTargetManager_SetCurrentViewportDefault(RenderTargetManager *self);
extern BSDistantObjectInstanceRenderer &BSDistantObjectInstanceRenderer_QInstance();
extern void BSGraphics_Renderer_Flush(GraphicsRenderer *self);
extern void BSShaderUtil_RenderSceneDeferred(NiCamera *apCamera, BSShaderAccumulator *apAccumulator, BSCullingProcess &aCuller, ShadowSceneNode *apSSN, int auiOutputTarget, int auiDepthBuffer, bool aRenderAlphaMask, bool aCameraJitter);
extern void BSShaderUtil_RenderScene(NiCamera *apCamera, BSShaderAccumulator *apAccumulator, bool abAddTemporalAAJitter);
extern void BSShaderAccumulator_ClearGroupPasses(BSShaderAccumulator *self, int aiGroup, bool abValue);
extern void BSShaderUtil_ClearRenderPasses(NiAVObject *apRoot);

extern GraphicsState BSGraphics_gState;
extern GraphicsRenderer BSGraphics_gRenderer;
extern RenderTargetManager BSGraphics_gRenderTargetManager;
extern ImageSpaceManager *ImageSpaceManager_pInstance;
extern SettingT<INISettingCollection> NVHBAO_bEnable;
extern __declspec(thread) RenderPassContext *BSGraphics_pCurContext;
extern RenderPassContext *BSGraphics_pDefaultContext;
extern bool BSShaderManager_St_ForceEffectShaderPremultAlpha;
extern bool ImageSpaceEffectScalableAmbientObscuranceCS_UseAsync;
extern __declspec(align(16)) NiColorA BSShaderManager_St_AmbientSpecular_r;
extern NiColor NiColor_BLACK;
extern float BSShaderManager_St_MenuScreenBlendParams_r;
extern bool BSShaderManager_St_bMenuScreenPremultAlpha;
extern NiCamera *BSShaderManager_spCamera;
extern unsigned char BSShaderManager_St_cSceneGraph;
extern float BSShaderManager_St_fMenuScreenAlpha;
extern bool BSShaderManager_St_bDeferredRGBEmit;
extern unsigned uPipboyTargetWidth_uValue_str;

inline RenderPassState &CurrentPassState() {
    return BSGraphics_pCurContext ? BSGraphics_pCurContext->state : BSGraphics_pDefaultContext->state;
}

namespace Interface3D {
class Renderer {
public:
    struct LightParams;

    char ColorFXInfosA[24];
    char BackgroundFXInfosA[24];
    char CachedQuadsLock[8];
    NiColorA ClearColor;
    float OpacityAlpha;
    bool bEnabled;
    bool _Offscreen3DEnabled;
    bool bHideScreenWhenDisabled;
    bool bUsePremultAlpha;
    bool bClearRenderTarget;
    bool bClearDepthStencilMainScreen;
    bool bClearDepthStencilOffscreen;
    bool bPostAA;
    bool bUseFullPremultAlpha;
    bool AlwaysRenderWhenEnabled;
    bool bDefRenderMainScreen;
    bool EnableAO;
    bool UseLongRangeCamera;
    bool NeedsLightSetup;
    bool NeedsLightSetupOffscreen;
    int bgmode;
    int postfx;
    int highlightfx;
    int omsize;
    int screenmode;
    int eMenuBlend;
    int eDepth;
    NiPointer<NiAVObject> spWorldAttachedElementRoot;
    NiPointer<NiAVObject> spScreenAttachedElementRoot;
    NiPointer<NiAVObject> spOffscreenElement;
    char spDisplayGeometryA[24];
    NiAVObject *pElementRequiringFullVieport;
    NiAVObject *pHighlightedElement;
    bool bHighlightOffscreen;
    char pipfx[112];
    char vatsfx[112];
    NiPointer<BSShaderAccumulator> spAccum;
    NiPointer<NiCamera> spCamera_PipboyAspect;
    NiPointer<NiCamera> spCamera_NativeAspect;
    NiPointer<NiCamera> spCamera_NativeAspect_LongRange;
    int iCustomRenderTarget;
    int iCustomSwapTarget;
    char MainLightsA[24];
    char OffscreenLightsA[24];
    float fMenuDiffuseIntensity;
    float fMenuEmitIntensity;
    float fMenuDiffuseIntensityWA;
    float fMenuEmitIntensityWA;
    const char *strName;
    const char *strScreenGeomName;
    const char *strScreenMaterialName;
    const char *strMaskedGeomName;
    const char *strMaskedMaterialName;
    NiDirectionalLight *pDirectionalLight;
    NiPointer<ShadowSceneNode> spScreenSSN;
    NiPointer<ShadowSceneNode> spOffscreenSSN;

    void DrawModel(NiAVObject *apRoot, ShadowSceneNode *apSSN, NiCamera *apCamera, unsigned auiTarget, bool abUseForwardRenderer, bool bClearDepthStencil, bool aCameraJitter);
};
}

extern void Interface3D_Renderer_UpdateLights(Interface3D::Renderer *self, void *LightList, ShadowSceneNode *apSSN, bool &arNeedsSetup);

// src: PC_PDB_2019 0x140ae9020
void Interface3D::Renderer::DrawModel(NiAVObject *apRoot, ShadowSceneNode *apSSN, NiCamera *apCamera, unsigned auiTarget, bool abUseForwardRenderer, bool bClearDepthStencil, bool aCameraJitter) {
    BSShaderManager_SetShadowSceneNode(4, apSSN);
    BSGraphics_State_CacheCameraData(&BSGraphics_gState, apCamera, aCameraJitter);
    BSGraphics_State_SetCameraData(&BSGraphics_gState, apCamera, aCameraJitter, 0.0f, 1.0f);

    BSCullingProcess culler(0);
    culler.eCullMode = BSGraphics::RASTER_STATE_CULL_MODE_NONE;
    BSCullingProcess_SetAccumulator(&culler, reinterpret_cast<NiAccumulator *>(spAccum.pObject));
    culler.pCamera = apCamera;
    spAccum->pActiveShadowSceneNode = apSSN;
    spAccum->EyePosition = apCamera->worldTranslate;
    spAccum->eRenderMode = abUseForwardRenderer ? 0 : 0x18;
    spAccum->bRenderDecals = !abUseForwardRenderer;

    BSShaderManager_St_ForceEffectShaderPremultAlpha = bUseFullPremultAlpha ? true : BSShaderManager_St_ForceEffectShaderPremultAlpha;
    bool bOldState = ImageSpaceEffectScalableAmbientObscuranceCS_UseAsync;
    ImageSpaceEffectScalableAmbientObscuranceCS_UseAsync = false;

    bool bOldSetting = NVHBAO_bEnable.uValue.b;
    bool bOldEffectA = ImageSpaceManager_pInstance->pEffects->pEffectA->IsActive();
    bool bOldEffectB = ImageSpaceManager_pInstance->pEffects->pEffectB->IsActive();
    bool bOldOption = ImageSpaceManager_pInstance->pEffects->pEffectC->bOption;
    if (!EnableAO) {
        ImageSpaceManager_pInstance->pEffects->pEffectB->bIsActive = false;
        NVHBAO_bEnable.uValue.b = false;
        SettingHandlerMap_SettingUpdated(NVHBAO_bEnable);
        ImageSpaceManager_pInstance->pEffects->pEffectA->bIsActive = false;
        ImageSpaceManager_pInstance->pEffects->pEffectC->SetOption(false);
    }

    NiColor diramb[3][2];
    NiColor dirambold[3][2];
    NiColorA ambspecold = BSShaderManager_St_AmbientSpecular_r;
    BSShaderManager_GetDirectionalAmbientColors(dirambold, true);
    for (int i = 0; i < 3; ++i) {
        for (int j = 0; j < 2; ++j)
            diramb[i][j] = NiColor_BLACK;
    }
    BSShaderManager_SetDirectionalAmbientColors(diramb, NiColor_BLACK, 0.0f);

    float fBlend = 0.0f;
    if (eMenuBlend != 0)
        fBlend = 1.0f;
    BSShaderManager_St_MenuScreenBlendParams_r = fBlend;
    BSShaderManager_St_bMenuScreenPremultAlpha = bUsePremultAlpha;
    BSShaderManager_St_fMenuScreenAlpha = OpacityAlpha;
    BSShaderManager_spCamera = apCamera;
    BSShaderManager_St_cSceneGraph = 4;

    apSSN->AttachChild(apCamera, true);
    apSSN->AttachChild(apRoot, true);
    if (apSSN == spScreenSSN)
        Interface3D_Renderer_UpdateLights(this, MainLightsA, spScreenSSN, NeedsLightSetup);
    if (apSSN == spOffscreenSSN)
        Interface3D_Renderer_UpdateLights(this, OffscreenLightsA, spOffscreenSSN, NeedsLightSetupOffscreen);
    ShadowSceneNode_ProcessQueuedLights(apSSN, &culler);

    NiUpdateData upd;
    NiAVObject_Update(apSSN, upd);
    if (pDirectionalLight)
        ShadowSceneNode_SetSunLight(apSSN, pDirectionalLight);
    if (!abUseForwardRenderer)
        BSGraphics_Renderer_ResetZPrePass(&BSGraphics_gRenderer);
    BSShaderUtil_AccumulateScene(apCamera, apSSN, culler, true);

    if (!abUseForwardRenderer) {
        BSGraphics_RenderTargetManager_SetCurrentDepthStencilTarget(&BSGraphics_gRenderTargetManager, 1, bClearDepthStencil ? 1 : 3, 0, false);
        BSGraphics_RenderTargetManager_SetCurrentRenderTarget(&BSGraphics_gRenderTargetManager, 0, 0x1a, BSGraphics::SRTM_CLEAR);
        BSGraphics_RenderTargetManager_SetCurrentRenderTarget(&BSGraphics_gRenderTargetManager, 1, 0x1b, BSGraphics::SRTM_CLEAR);
        BSGraphics_RenderTargetManager_SetCurrentRenderTarget(&BSGraphics_gRenderTargetManager, 2, 0x1d, BSGraphics::SRTM_CLEAR);
        BSGraphics_RenderTargetManager_SetCurrentRenderTarget(&BSGraphics_gRenderTargetManager, 3, 0x1e, BSGraphics::SRTM_CLEAR);
        if (BSShaderManager_St_bDeferredRGBEmit)
            BSGraphics_RenderTargetManager_SetCurrentRenderTarget(&BSGraphics_gRenderTargetManager, 4, 0x1f, BSGraphics::SRTM_CLEAR);
        BSGraphics_RenderTargetManager_SetCurrentRenderTarget(&BSGraphics_gRenderTargetManager, 5, 0x20, BSGraphics::SRTM_NO_CLEAR);
        if (apRoot == pElementRequiringFullVieport)
            BSGraphics_RenderTargetManager_SetCurrentViewportForceToRenderTargetDimensions(&BSGraphics_gRenderTargetManager);
        else
            BSGraphics_RenderTargetManager_SetCurrentViewportDefault(&BSGraphics_gRenderTargetManager);

        bool bDistantEnabled = BSDistantObjectInstanceRenderer_QInstance().bEnabled;
        if (bDistantEnabled)
            BSDistantObjectInstanceRenderer_QInstance().bEnabled = false;
        BSGraphics_Renderer_Flush(&BSGraphics_gRenderer);
        CurrentPassState().SetTarget(0);
        BSShaderUtil_RenderSceneDeferred(apCamera, spAccum, culler, apSSN, auiTarget, 1, postfx == 3, aCameraJitter);
        if (bDistantEnabled)
            BSDistantObjectInstanceRenderer_QInstance().bEnabled = true;

        BSGraphics_RenderTargetManager_SetCurrentRenderTarget(&BSGraphics_gRenderTargetManager, 0, auiTarget, BSGraphics::SRTM_NO_CLEAR);
        BSGraphics_RenderTargetManager_SetCurrentRenderTarget(&BSGraphics_gRenderTargetManager, 1, -1, BSGraphics::SRTM_NO_CLEAR);
        BSGraphics_RenderTargetManager_SetCurrentRenderTarget(&BSGraphics_gRenderTargetManager, 2, -1, BSGraphics::SRTM_NO_CLEAR);
        BSGraphics_RenderTargetManager_SetCurrentRenderTarget(&BSGraphics_gRenderTargetManager, 3, -1, BSGraphics::SRTM_NO_CLEAR);
        if (BSShaderManager_St_bDeferredRGBEmit)
            BSGraphics_RenderTargetManager_SetCurrentRenderTarget(&BSGraphics_gRenderTargetManager, 4, -1, BSGraphics::SRTM_NO_CLEAR);
        BSGraphics_RenderTargetManager_SetCurrentRenderTarget(&BSGraphics_gRenderTargetManager, 5, -1, BSGraphics::SRTM_CLEAR);
    } else {
        unsigned uiWidth = static_cast<unsigned>(static_cast<float>(BSGraphics_gRenderTargetManager.RenderTargetDataA[static_cast<int>(auiTarget)].uiWidth) * BSGraphics_gRenderTargetManager.fWidthRatio);
        BSGraphics_RenderTargetManager_SetCurrentDepthStencilTarget(&BSGraphics_gRenderTargetManager, uiWidth == uPipboyTargetWidth_uValue_str ? 3 : 1, bClearDepthStencil ? 5 : 3, 0, false);
        if (apRoot == pElementRequiringFullVieport)
            BSGraphics_RenderTargetManager_SetCurrentViewportForceToRenderTargetDimensions(&BSGraphics_gRenderTargetManager);
        else
            BSGraphics_RenderTargetManager_SetCurrentViewportDefault(&BSGraphics_gRenderTargetManager);
        BSShaderUtil_RenderScene(apCamera, spAccum, aCameraJitter);
    }
    if (omsize == 0)
        BSGraphics_RenderTargetManager_SetCurrentDepthStencilTarget(&BSGraphics_gRenderTargetManager, 3, BSGraphics::SRTM_NO_CLEAR, 0, false);

    apSSN->DetachChild(apCamera);
    apSSN->DetachChild(apRoot);
    if (pDirectionalLight)
        ShadowSceneNode_SetSunLight(apSSN, 0);
    BSShaderAccumulator_ClearGroupPasses(spAccum, 5, false);
    BSShaderUtil_ClearRenderPasses(apRoot);

    BSShaderManager_St_ForceEffectShaderPremultAlpha = false;
    BSShaderManager_SetDirectionalAmbientColors(dirambold, NiColor(ambspecold.r, ambspecold.g, ambspecold.b), ambspecold.a);
    if (!EnableAO) {
        ImageSpaceManager_pInstance->pEffects->pEffectB->bIsActive = bOldEffectB;
        NVHBAO_bEnable.uValue.b = bOldSetting;
        SettingHandlerMap_SettingUpdated(NVHBAO_bEnable);
        ImageSpaceManager_pInstance->pEffects->pEffectA->bIsActive = bOldEffectA;
        ImageSpaceManager_pInstance->pEffects->pEffectC->SetOption(bOldOption);
    }
    BSShaderManager_St_cSceneGraph = 0;
    ImageSpaceEffectScalableAmbientObscuranceCS_UseAsync = bOldState;
}
}   // namespace ns_Interface3D_Renderer_DrawModel

// @f4 0x140ae99b0  game/interface/Interface3DRenderer.cpp:639
namespace ns_Interface3D_Renderer_SetupDisplay {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};




// A renderable leaf of the scene graph.  src: PC_PDB_2019 BSGeometry
class BSGeometry {
public:
    virtual ~BSGeometry();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void Unk18();
    virtual void Unk20();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual void IsGeometry();
    virtual void IsTriStrips();
    virtual void IsTriShape();
    virtual void IsDynamicTriShape();
    virtual void IsSegmentedTriShape();
    virtual void IsSubIndexTriShape();
    virtual void IsNiGeometry();
    virtual void IsNiTriBasedGeom();
    virtual void IsNiTriShape();
    virtual void IsParticlesGeom();
    virtual void IsParticleSystem();
    virtual void IsLinesGeom();
    virtual void IsLight();
    virtual void IsBhkNiCollisionObject();
    virtual void IsBhkBlendCollisionObject();
    virtual void IsBhkRigidBody();
    virtual void IsBhkLimitedHingeConstraint();
    virtual void IsbhkNPCollisionObject();
    virtual void CreateClone();
    virtual void LoadBinary();
    virtual void LinkObject();
    virtual void RegisterStreamables();
    virtual void SaveBinary();
    virtual void IsEqual();
    virtual void ProcessClone();
    virtual void PostLinkObject();
    virtual void StreamCanSkip();
    virtual void GetStreamableRTTI();
    virtual void GetBlockAllocationSize();
    virtual void GetGroup();
    virtual void SetGroup();
    virtual void IsNiControllerManager();
    virtual void UpdateControllers();
    virtual void PerformOp();
    virtual void AttachProperty();
    virtual void SetMaterialNeedsUpdate();
    virtual void SetDefaultMaterialNeedsUpdateFlag();
    virtual void SetAppCulled(bool abValue);

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount)); }
    void DecRefCount()
    {
        uint32_t newRefCount = _InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount));
        if (newRefCount == 0) {
            DeleteThis();
        }
    }

    uint32_t m_uiRefCount;
    uint64_t m_kName_pData;
    uint64_t m_spControllers_m_pObject;
    uint64_t pExtra;
    uint64_t m_pkParent;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t m_spCollisionObject_m_pObject;
    uint64_t m_uFlags_Flags;
    uint64_t uiUserData;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    NiProperty* spAlphaProperty;
    BSShaderProperty* spShaderProperty;
};

// A counted reference to a geometry.  src: PC_PDB_2019 NiPointer
class Unknown_Ptr {
public:
    Unknown_Ptr(BSGeometry* object) : m_pObject(object)
    {
        if (m_pObject) {
            m_pObject->IncRefCount();
        }
    }
    Unknown_Ptr(const Unknown_Ptr& other) : m_pObject(other.m_pObject)
    {
        BSGeometry* held = other.m_pObject;
        if (held) {
            held->IncRefCount();
        }
        m_pObject = held;
    }
    ~Unknown_Ptr()
    {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }
    bool operator==(const Unknown_Ptr& other) const { return m_pObject == other.m_pObject; }

    BSGeometry* m_pObject;
};

// A BSTArray of geometry references on the heap allocator.
class Unknown_Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    uint32_t GetItemIndex(const Unknown_Ptr& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<Unknown_Ptr*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const Unknown_Ptr& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(Unknown_Ptr));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            new (static_cast<Unknown_Ptr*>(data) + index) Unknown_Ptr(item);
        }
    }

    void AddUnique(const Unknown_Ptr& item)
    {
        if (GetItemIndex(item) == (uint32_t)-1) {
            Add(item);
        }
    }
};

namespace Interface3D {

// One 3D menu renderer.  src: PC_PDB_2019 Interface3D::Renderer
class Renderer {
private:
    void SetupDisplay(BSGeometry* apDisplay);

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint32_t omsize;
    uint32_t screenmode;
    uint64_t unk70;
    uint64_t spWorldAttachedElementRoot;
    uint64_t spScreenAttachedElementRoot;
    uint64_t spOffscreenElement;
    Unknown_Array spDisplayGeometryA;
};

// src: PC_PDB_2019 0x140ae99b0
// Adds the display geometry to the display list once, gives its shader a registered material, sets the shader flags
// for the offscreen menu size and rebuilds its render passes.
void Renderer::SetupDisplay(BSGeometry* apDisplay)
{
    spDisplayGeometryA.AddUnique(Unknown_Ptr(apDisplay));
    BSShaderProperty* pShader = apDisplay->spShaderProperty;
    if (!pShader->pMaterial->uiUniqueCode) {
        pShader->SetMaterial(pShader->pMaterial, true);
    }
    if (!omsize) {
        pShader->SetFlag(60, true);
        pShader->SetFlag(55, false);
    } else {
        pShader->SetFlag(60, false);
        pShader->SetFlag(55, true);
    }
    apDisplay->SetAppCulled(false);
    pShader->ClearRenderPasses();
}

}
}   // namespace ns_Interface3D_Renderer_SetupDisplay

// @f4 0x140aebf50  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Interface3D_Renderer_LightParams_BSTArrayHeapAllocator_Clear {


namespace Interface3D {
class Renderer {
public:
	// One light of the renderer: 40 bytes, two reference-counted objects in its last 16 (size and members inferred
	// from this function). The first 24 bytes are not used by this function and their fields are not known yet.
	struct LightParams {
		uint8_t header[0x18];
		NiPointer<NiRefObject> spFirst;
		NiPointer<NiRefObject> spSecond;
	};
};
}

// A growable array: the allocator at offset 0, the shared element count after it.
// src: PC_PDB_2019 0x140aebf50
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
	void Clear(bool abFreeMemory);

	// Runs the destructor of aiCount elements, starting at aiStartIndex.
	void DestructItems(uint32_t aiStartIndex, uint32_t aiCount)
	{
		T* item = static_cast<T*>(this->data) + aiStartIndex;
		for (uint32_t i = 0; i < aiCount; ++i, ++item) {
			item->~T();
		}
	}
};

// Destroys every element, frees the block when asked, and empties the array.
// src: PC_PDB_2019 0x140aebf50
template <>
void BSTArray<Interface3D::Renderer::LightParams, BSTArrayHeapAllocator>::Clear(bool abFreeMemory)
{
	if (data) {
		DestructItems(0, size);
		if (abFreeMemory) {
			Deallocate();
		}
		size = 0;
	}
}
}   // namespace ns_BSTArray_Interface3D_Renderer_LightParams_BSTArrayHeapAllocator_Clear

// @f4 0x142bcb5b0
// src: PC_PDB_2019 0x142a82090: fLongRangeUICameraFarDistance. One definition, two functions: its dynamic initializer 0x142a82090 and its atexit
// destructor 0x142bcb5b0.
SettingT<INISettingCollection> fLongRangeUICameraFarDistance("fLongRangeUICameraFarDistance:Interface", 25000.0f);

// @f4 0x142bcb5f0
// src: PC_PDB_2019 0x142a82100: fLongRangeUICameraNearDistance. One definition, two functions: its dynamic initializer 0x142a82100 and its atexit
// destructor 0x142bcb5f0.
SettingT<INISettingCollection> fLongRangeUICameraNearDistance("fLongRangeUICameraNearDistance:Interface", 100.0f);

// @f4 0x142bcb630
// src: PC_PDB_2019 0x142a82170: fUICameraFarDistance. One definition, two functions: its dynamic initializer 0x142a82170 and its atexit
// destructor 0x142bcb630.
SettingT<INISettingCollection> fUICameraFarDistance("fUICameraFarDistance:Interface", 15000.0f);

// @f4 0x142bcb670
// src: PC_PDB_2019 0x142a821e0: fUICameraNearDistance. One definition, two functions: its dynamic initializer 0x142a821e0 and its atexit
// destructor 0x142bcb670.
SettingT<INISettingCollection> fUICameraNearDistance("fUICameraNearDistance:Interface", 15.0f);
