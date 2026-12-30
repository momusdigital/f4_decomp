// Functions of shared/sky/Moon in the original source (src: PDB 1.10.155).
#define NIPOINT2_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include <intrin.h>
#include <new>
#include "NiPoint2.h"
#include "NiPoint3.h"
#include "MemoryManager.h"
#include "NiRefObject.h"
#include "NiPointer.h"

// @f4 0x1406473e0  shared/sky/Moon.cpp:266
namespace ns_Moon_Init {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager *, unsigned *);
extern __declspec(thread) unsigned etMemContextS;

struct MemoryContext {
    unsigned previous;
    explicit MemoryContext(unsigned id) : previous(etMemContextS) { etMemContextS = id; }
    ~MemoryContext() { etMemContextS = previous; }
};
class NiNode;
struct NodeMethods {
    void *objectMethods[58];
    void (*AttachChild)(NiNode *, NiNode *, bool);
};
class __declspec(align(16)) NiNode {
public:
    NiNode(unsigned);
    virtual ~NiNode();
    virtual void DeleteThis();
    long refCount;
    char objectState[252];
    unsigned __int64 flags;
    char children[48];
    static void *operator new(size_t size) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Instance_cbuffer.Allocate(size, 16, true);
    }
    static void operator delete(void *);
    void AttachChild(NiNode *child) {
        (*reinterpret_cast<NodeMethods **>(this))->AttachChild(this, child, true);
    }
};
class NiBillboardNode : public NiNode {
public:
    unsigned short mode;
    void SetMode(unsigned short value) { mode &= ~7; mode |= value; }
    NiBillboardNode() : NiNode(0), mode(1) {}
};
template<class T>
class NiPointer {
public:
    T *ptr;
    NiPointer &operator=(T *next) {
        T *old = ptr;
        if (old != next) {
            if (next)
                _InterlockedIncrement(&next->refCount);
            ptr = next;
            if (old) {
                unsigned newRefCount = _InterlockedDecrement(&old->refCount);
                if (!newRefCount) old->DeleteThis();
            }
        }
        return *this;
    }
};
class Moon {
public:
    void *skyMethods;
    NiPointer<NiNode> spRoot;
    NiPointer<NiBillboardNode> spMoonBaseNode;
    NiPointer<NiNode> spMoonNode, spShadowNode;
    void Init(NiNode *apSkyRoot);
};
extern void SkyObject_InitSkyObj(Moon *, NiNode *);
extern void Moon_RecreateGeometry(Moon *);

// src: PC_PDB_2019 0x1406473e0
void Moon::Init(NiNode *apSkyRoot)
{
    MemoryContext context(90);
    SkyObject_InitSkyObj(this, apSkyRoot);
    spMoonNode = new NiNode(0);
    spShadowNode = new NiNode(0);
    spMoonNode.ptr->flags |= 2;
    spShadowNode.ptr->flags |= 2;
    spMoonBaseNode = new NiBillboardNode();
    spMoonBaseNode.ptr->flags |= 2;
    spMoonBaseNode.ptr->SetMode(4);
    spRoot.ptr->AttachChild(spMoonBaseNode.ptr);
    spMoonBaseNode.ptr->AttachChild(spShadowNode.ptr);
    spMoonBaseNode.ptr->AttachChild(spMoonNode.ptr);
    Moon_RecreateGeometry(this);
}
}   // namespace ns_Moon_Init

// @f4 0x140647620  shared/sky/Moon.cpp:114
#pragma push_macro("NIPOINT2_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_Moon_RecreateGeometry {
#define NIPOINT2_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS

extern __declspec(thread) unsigned etMemContextS;
struct MemoryContext {
    unsigned saved;
    MemoryContext() : saved(etMemContextS) { etMemContextS = 0x5a; }
    ~MemoryContext() { etMemContextS = saved; }
};

class NiColorA {
public:
    float r, g, b, a;
    NiColorA(float ar, float ag, float ab, float aa) : r(ar), g(ag), b(ab), a(aa) {}
};

class NiGeometryData {
public:
    template <class T> class TConstPtrAllocation {
    public:
        T *Ptr;
    };
    template <class T> class TPtrAllocation : public TConstPtrAllocation<T> {
    public:
        TPtrAllocation() {}
    };
    static TPtrAllocation<NiPoint3> AllocateVertices(unsigned, unsigned, bool);
    static TPtrAllocation<NiPoint2> AllocateTextures(unsigned, unsigned, bool);
    static TPtrAllocation<NiColorA> AllocateColors(unsigned, unsigned, bool);
};
extern void *NiMalloc(unsigned __int64 size);

struct NiObjectOps {
    void *destroy;
    void (*deleteThis)(NiRefObject *);
};
struct NiObject : NiRefObject {
    const NiObjectOps *Methods() const { return *reinterpret_cast<const NiObjectOps *const *>(this); }
};

class BSTriShape;
class NiAlphaProperty;
struct BSShaderProperty;
class NiTexture : public NiObject {};
struct BSSkyShaderProperty;
struct SkyPropertyOps : NiObjectOps {
    void *objectMethods[40];
    void (*setupGeometry)(BSSkyShaderProperty *, BSTriShape *);
};
struct BSShaderProperty : NiObject {
    char shaderData[0x70];
    NiPointer<NiTexture> spTexture;
    char skyParameters[0x20];
    unsigned skyObjectType;
    void SetupGeometry(BSTriShape *g) {
        static_cast<const SkyPropertyOps *>(Methods())->setupGeometry(reinterpret_cast<BSSkyShaderProperty *>(this),
                                                                      g);
    }
};
struct BSSkyShaderProperty : BSShaderProperty {};
// The constructor receives allocated storage and returns the initialized property.
extern BSSkyShaderProperty *BSSkyShaderProperty_ctor(void *);

class NiObjectNET : public NiObject {
protected:
    NiObjectNET();
    void *name, *controllers, *extra;
};
class NiProperty : public NiObjectNET {
public:
    virtual ~NiProperty();
};
template <class T, class Base> class NiTFlags {
public:
    T m_flags;
    NiTFlags(T f = 0) : m_flags(f) {}
    void SetField(T value, T mask, unsigned pos) { m_flags = (m_flags & ~mask) | (value << pos); }
    void SetBit(bool b, T mask) {
        if (b)
            m_flags |= mask;
        else
            m_flags &= ~mask;
    }
};
class NiAlphaProperty : public NiProperty {
public:
    NiTFlags<unsigned short, NiProperty> m_uFlags;
    unsigned char m_ucAlphaTestRef;
    virtual ~NiAlphaProperty();
    void SetSrcBlendMode(unsigned short mode) { m_uFlags.SetField(mode, 30, 1); }
    void SetDestBlendMode(unsigned short mode) { m_uFlags.SetField(mode, 480, 5); }
    void SetAlphaBlending(bool enable) { m_uFlags.SetBit(enable, 1); }
    void SetNoSorter(bool enable) { m_uFlags.SetBit(enable, 8192); }
    void SetTestRef(unsigned char ref) { m_ucAlphaTestRef = ref; }
    NiAlphaProperty() {
        SetAlphaBlending(false);
        SetSrcBlendMode(6);
        SetDestBlendMode(7);
        SetNoSorter(false);
        SetTestRef(0);
    }
    static void *operator new(size_t bytes) throw() { return MemoryManager::Instance().Allocate(bytes, 0, false); }
};
struct BSTriShapeOps : NiObjectOps {
    void *objectMethods[40];
    void (*attachProperty)(BSTriShape *, NiAlphaProperty *);
};
class BSTriShape : public NiObject {
public:
    char sceneData[0xf8];
    unsigned __int64 flags;
    char geometryData[0x28];
    NiPointer<BSShaderProperty> spShaderProperty;
    void AttachProperty(NiAlphaProperty *p) {
        static_cast<const BSTriShapeOps *>(Methods())->attachProperty(this, p);
    }
    void SetHasTexture(bool b) {
        if (b)
            flags |= 0x20;
        else
            flags &= ~0x20ull;
    }
};

struct NiNodeOps : NiObjectOps {
    void *sceneMethods[56];
    void (*attachChild)(struct NiNode *, BSTriShape *, bool);
};
struct NiNode : NiObject {
    void DetachAllChildren();
    void AttachChild(BSTriShape *c, bool first) {
        static_cast<const NiNodeOps *>(Methods())->attachChild(this, c, first);
    }
};

namespace BSGraphics {
namespace Utility {
BSTriShape *CreateTriShape(unsigned, unsigned short *, unsigned, NiPoint3 *, NiPoint2 *, NiColorA *, NiPoint3 *,
                           NiPoint3 *, NiPoint3 *, NiColorA *, NiColorA *, unsigned char *, NiColorA *, NiColorA *,
                           float *, bool);
}
} // namespace BSGraphics
class Sky {
public:
    static Sky *GetInstance();
    char weatherState[0x36c];
    int mode;
};

class BSShaderManager {
public:
    static void GetTexture(const char *, bool, NiPointer<NiTexture> &, bool, bool, bool);
};

class Moon {
public:
    char skyObject[0x10];
    NiPointer<class NiBillboardNode> spMoonBaseNode;
    NiPointer<NiNode> spMoonNode;
    NiPointer<NiNode> spShadowNode;
    NiPointer<BSTriShape> spMoonMesh;
    NiPointer<BSTriShape> spShadowMesh;
    char strTextures[128];
    float fAngleFadeStart, fAngleFadeEnd, fAngleShadowEarlyFade, fSpeed, fZOffset;
    unsigned iSize;
    enum UpdateStatus { ShadowTextureLoaded = 2 };
    UpdateStatus eUpdateMoonTexture;
    void RecreateGeometry();
};

// src: PC_PDB_2019 0x140647620
void Moon::RecreateGeometry() {
    MemoryContext context;
    NiGeometryData::TPtrAllocation<NiPoint3> vertexAllocMoon = NiGeometryData::AllocateVertices(4, 4, true);
    NiGeometryData::TPtrAllocation<NiColorA> colorAllocMoon = NiGeometryData::AllocateColors(4, 4, true);
    NiGeometryData::TPtrAllocation<NiPoint2> textureAllocMoon = NiGeometryData::AllocateTextures(4, 4, true);
    NiGeometryData::TPtrAllocation<NiPoint3> vertexAllocShadow = NiGeometryData::AllocateVertices(4, 4, true);
    NiGeometryData::TPtrAllocation<NiColorA> colorAllocShadow = NiGeometryData::AllocateColors(4, 4, true);
    NiGeometryData::TPtrAllocation<NiPoint2> textureAllocShadow = NiGeometryData::AllocateTextures(4, 4, true);
    NiPoint3 *vMoon = vertexAllocMoon.Ptr;
    float s = static_cast<float>(iSize);
    NiPoint3 *vShadow = vertexAllocShadow.Ptr;
    vMoon[0] = NiPoint3(s * -1.0f, s, 0.0f);
    vMoon[1] = NiPoint3(s * -1.0f, s * -1.0f, 0.0f);
    vMoon[2] = NiPoint3(s, s, 0.0f);
    vMoon[3] = NiPoint3(s, s * -1.0f, 0.0f);
    vShadow[0] = NiPoint3(s * -1.0f, s, 0.0f);
    vShadow[1] = NiPoint3(s * -1.0f, s * -1.0f, 0.0f);
    vShadow[2] = NiPoint3(s, s, 0.0f);
    vShadow[3] = NiPoint3(s, s * -1.0f, 0.0f);
    const auto tMoon = textureAllocMoon;
    const auto tShadow = textureAllocShadow;
    tMoon.Ptr[0] = NiPoint2(0.0f, 0.0f);
    tMoon.Ptr[1] = NiPoint2(0.0f, 1.0f);
    tMoon.Ptr[2] = NiPoint2(1.0f, 0.0f);
    tMoon.Ptr[3] = NiPoint2(1.0f, 1.0f);
    tShadow.Ptr[0] = NiPoint2(0.0f, 0.0f);
    tShadow.Ptr[1] = NiPoint2(0.0f, 1.0f);
    tShadow.Ptr[2] = NiPoint2(1.0f, 0.0f);
    tShadow.Ptr[3] = NiPoint2(1.0f, 1.0f);
    NiColorA *colors = colorAllocMoon.Ptr;
    NiColorA *shadowColors = colorAllocShadow.Ptr;
    for (int i = 0; i < 4; ++i)
        colors[i] = NiColorA(1.0f, 0.0f, 0.0f, 1.0f);

    for (int i = 0; i < 4; ++i)
        shadowColors[i] = NiColorA(1.0f, 0.0f, 0.0f, 1.0f);
    unsigned short *moonIdx = (unsigned short *)NiMalloc(12);
    unsigned short *shadowIdx = (unsigned short *)NiMalloc(12);
    moonIdx[0] = 0;
    moonIdx[1] = 1;
    moonIdx[2] = 2;
    moonIdx[3] = 2;
    moonIdx[4] = 1;
    moonIdx[5] = 3;
    shadowIdx[0] = 0;
    shadowIdx[1] = 1;
    shadowIdx[2] = 2;
    shadowIdx[3] = 2;
    shadowIdx[4] = 1;
    shadowIdx[5] = 3;
    spMoonMesh = BSGraphics::Utility::CreateTriShape(2, moonIdx, 4, vertexAllocMoon.Ptr, textureAllocMoon.Ptr, 0, 0,
                                                     0, 0, colorAllocMoon.Ptr, 0, 0, 0, 0, 0, false);
    spMoonMesh->flags |= 2;
    void *mem = MemoryManager::Instance().Allocate(0xb0, 0, false);
    BSSkyShaderProperty *prop = mem ? BSSkyShaderProperty_ctor(mem) : 0;
    prop->skyObjectType = 6;
    BSTriShape *mesh = spMoonMesh;
    prop->SetupGeometry(mesh);
    mesh->spShaderProperty = prop;

    spShadowMesh =
        BSGraphics::Utility::CreateTriShape(2, shadowIdx, 4, vertexAllocShadow.Ptr, textureAllocShadow.Ptr, 0, 0, 0,
                                            0, colorAllocShadow.Ptr, 0, 0, 0, 0, 0, false);
    spShadowMesh->flags |= 2;
    mem = MemoryManager::Instance().Allocate(0xb0, 0, false);
    prop = mem ? BSSkyShaderProperty_ctor(mem) : 0;
    prop->skyObjectType = 7;
    mesh = spShadowMesh;
    prop->SetupGeometry(mesh);
    mesh->spShaderProperty = prop;

    {
        NiAlphaProperty *pAlpha = new NiAlphaProperty;
        const NiPointer<BSTriShape> &moon = spMoonMesh;
        NiPointer<NiAlphaProperty> spAlpha(pAlpha);
        spAlpha->SetAlphaBlending(true);
        spAlpha->SetSrcBlendMode(6);
        spAlpha->SetDestBlendMode(0);
        spAlpha->SetNoSorter(true);
        moon->AttachProperty(spAlpha);
    }
    if (Sky::GetInstance()->mode == 3 || Sky::GetInstance()->mode == 2) {
        BSShaderProperty *sp = spShadowMesh->spShaderProperty;
        NiPointer<NiTexture> spTex(0);
        BSShaderManager::GetTexture("Textures\\Sky\\MoonShadow.dds", true, spTex, false, false, false);
        NiTexture *tex = spTex;
        if (tex)
            sp->spTexture = tex;
        spShadowMesh->SetHasTexture(tex != 0);
        eUpdateMoonTexture = ShadowTextureLoaded;
    }
    spMoonNode->DetachAllChildren();
    spShadowNode->DetachAllChildren();
    spMoonNode->AttachChild(spMoonMesh, true);
    spShadowNode->AttachChild(spShadowMesh, true);
}
}   // namespace ns_Moon_RecreateGeometry
#pragma pop_macro("NIPOINT2_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
