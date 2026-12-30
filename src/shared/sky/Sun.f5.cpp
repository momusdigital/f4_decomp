// Functions of shared/sky/Sun in the original source (src: PDB 1.10.155).
#define NIPOINT2_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "MemoryManager.h"
#include "NiRefObject.h"
#include "NiPoint2.h"
#include "NiPoint3.h"
#include "Setting.h"
#include <math.h>
#include "shared/NiColor.h"
#include "NiPointer.h"

// @f4 0x140659d00  shared/sky/Sun.cpp:103
#pragma push_macro("NIPOINT2_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
// Sun::Init (0x140659d00, 3006 B)
// src: PC_PDB_2019 0x140659d00 (Sun::Init, TheGame/Sun.obj, Shared/Sky/Sun.cpp; locals sunVertexAlloc ... glareColorAlloc)
// src: fnv_decomp\src\fallout_shared\sky\sun.cpp:262 (Sun::Init: the same build-up of the sun and glare quads)
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT2_SPECIAL_MEMBERS

// Local stand-ins for classes the kit does not have yet (Q5). Layouts from PC_PDB_2019; virtual slots checked against the
// executable's vftables (??_7NiBillboardNode@@6B@ +0x1d0 AttachChild, ??_7BSTriShape@@6B@ +0x168 SetAppCulled).


class NiColorA {
public:
    NiColorA(float fR, float fG, float fB, float fA) { r = fR; g = fG; b = fB; a = fA; }

    float r, g, b, a;
};


class NiNode;
class BSGeometry;

class NiObject : public NiRefObject {
public:
    virtual ~NiObject();
    virtual void vfn02();
    virtual void vfn03();
    virtual void vfn04();
    virtual void vfn05();
    virtual void vfn06();
    virtual void vfn07();
    virtual void vfn08();
    virtual void vfn09();
    virtual void vfn10();
    virtual void vfn11();
    virtual void vfn12();
    virtual void vfn13();
    virtual void vfn14();
    virtual void vfn15();
    virtual void vfn16();
    virtual void vfn17();
    virtual void vfn18();
    virtual void vfn19();
    virtual void vfn20();
    virtual void vfn21();
    virtual void vfn22();
    virtual void vfn23();
    virtual void vfn24();
    virtual void vfn25();
    virtual void vfn26();
    virtual void vfn27();
    virtual void vfn28();
    virtual void vfn29();
    virtual void vfn30();
    virtual void vfn31();
    virtual void vfn32();
    virtual void vfn33();
    virtual void vfn34();
    virtual void vfn35();
    virtual void vfn36();
    virtual void vfn37();
    virtual void vfn38();
    virtual void vfn39();
    virtual void vfn40();
    virtual void vfn41();

    NiObject* Clone();   // ?Clone@NiObject@@QEAAPEAV1@XZ
};

// BSShaderProperty: the geometry hook is slot 42 (+0x150)
class BSShaderProperty : public NiObject {
public:
    virtual ~BSShaderProperty();
    virtual bool SetupGeometry(BSGeometry* pGeometry);   // slot 42

    static void* operator new(size_t uiSize) { return MemoryManager::Instance().Allocate(uiSize, 0, false); }

    unsigned char pad010[0x98];
};

class BSSkyShaderProperty : public BSShaderProperty {
public:
    BSSkyShaderProperty();
    virtual ~BSSkyShaderProperty();

    unsigned int uiSkyObjectType;   // +0xa8
    unsigned char pad0ac[0x4];
};

class NiAVObject : public NiObject {
public:
    enum { SELECTIVE_UPDATE = 0x2 };

    virtual ~NiAVObject();
    virtual void vfn42();
    virtual void vfn43();
    virtual void vfn44();
    virtual void SetAppCulled(bool bAppCulled);   // slot 45

    static void* operator new(size_t uiSize) { return MemoryManager::Instance().Allocate(uiSize, 0x10, true); }

    void SetSelectiveUpdate() { m_uFlags |= SELECTIVE_UPDATE; }
    void SetScale(float fScale) { m_fLocalScale = fabs(fScale); }

    unsigned char pad010[0x5c];
    float m_fLocalScale;             // +0x6c (m_kLocal.m_fScale)
    unsigned char pad070[0x98];
    unsigned __int64 m_uFlags;       // +0x108
};

class BSGeometry : public NiAVObject {
public:
    virtual ~BSGeometry();

    unsigned char pad110[0x28];
    NiPointer<BSShaderProperty> spShaderProperty;   // +0x138
};

class BSTriShape : public BSGeometry {
public:
    virtual ~BSTriShape();
};

class NiNode : public NiAVObject {
public:
    NiNode(unsigned int uiChildArraySize);
    virtual ~NiNode();
    virtual void vfn46();
    virtual void vfn47();
    virtual void vfn48();
    virtual void vfn49();
    virtual void vfn50();
    virtual void vfn51();
    virtual void vfn52();
    virtual void vfn53();
    virtual void vfn54();
    virtual void vfn55();
    virtual void vfn56();
    virtual void vfn57();
    virtual void AttachChild(NiAVObject* pChild, bool bFirstAvail);   // slot 58

    unsigned char pad110[0x30];
};

class NiBillboardNode : public NiNode {
public:
    // Gamebryo's billboard flags (src: era gamebryo-v2.6 NiBillboardNode.h/.inl, NiFlags.h SetField/SetBit); the
    // listing shows this build keeps the face mode in bits 0-1 and the update-controllers bit at 0x4.
    enum FaceMode { ALWAYS_FACE_CAMERA, ROTATE_ABOUT_UP };
    enum { FACE_MODE_MASK = 0x3, FACE_MODE_POS = 0, UPDATECONTROLLERS_MASK = 0x4 };

    NiBillboardNode() : NiNode(0) { m_usFlags = ROTATE_ABOUT_UP; }
    virtual ~NiBillboardNode();

    void SetMode(FaceMode eMode)
    {
        m_usFlags = (unsigned short)((m_usFlags & ~FACE_MODE_MASK) | ((unsigned short)eMode << FACE_MODE_POS));
    }
    void SetUpdateControllers() { m_usFlags |= UPDATECONTROLLERS_MASK; }

    unsigned short m_usFlags;   // +0x140
    unsigned char pad142[0xe];
};

class NiDirectionalLight : public NiAVObject {
public:
    NiDirectionalLight();
    virtual ~NiDirectionalLight();

    unsigned char pad110[0x10];
    NiColor m_kAmb;             // +0x120
    NiColor m_kDiff;            // +0x12c
    unsigned char pad138[0xc];
    float m_fDimmer;            // +0x144
    unsigned char pad148[0x48];
};

class NiGeometryData {
public:
    // Smart buffer allocation/accessor wrappers from NiGeometryData (// src: PC_PDB_2019).
    template <class T> class TPtrAllocation;

    template <class T>
    class TPtrAccessor {
    public:
        TPtrAccessor() : Ptr(0) {}
        TPtrAccessor(const TPtrAllocation<T>& kAlloc) : Ptr(kAlloc.Ptr) {}
        operator T*() const { return Ptr; }
        T& operator[](int i) { return Ptr[i]; }
    private:
        T* Ptr;
    };

    template <class T>
    class TConstPtrAllocation {
    public:
        TConstPtrAllocation() : Ptr(0) {}
        TConstPtrAllocation(const T* pData) : Ptr(const_cast<T*>(pData)) {}
        T* Ptr;
    };

    template <class T>
    class TPtrAllocation : public TConstPtrAllocation<T> {
    public:
        TPtrAllocation() {}
        TPtrAllocation(T* pData) : TConstPtrAllocation<T>(pData) {}
        void Access(TPtrAccessor<T>& kAccessor) const { kAccessor = TPtrAccessor<T>(*this); }
    };

    static TPtrAllocation<NiPoint3> AllocateNormals(unsigned int uiCount, unsigned int uiChannels, bool bShared);
    static TPtrAllocation<NiColorA> AllocateColors(unsigned int uiCount, unsigned int uiChannels, bool bShared);
    static TPtrAllocation<NiPoint2> AllocateTextures(unsigned int uiCount, unsigned int uiChannels, bool bShared);
    static void DeallocateVertices(TPtrAllocation<NiPoint3>& kAlloc);
    static void DeallocateNormals(TPtrAllocation<NiPoint3>& kAlloc);
    static void DeallocateColors(TPtrAllocation<NiColorA>& kAlloc);
    static void DeallocateTextures(TPtrAllocation<NiPoint2>& kAlloc);
};

// NiGeometryData::AllocateVertices: the PDB spells its allocation type with struct keys, which the kit's class NiPoint3
// cannot produce, so it keeps its placeholder.
NiGeometryData::TPtrAllocation<NiPoint3> NiGeometryData_AllocateVertices_bool(unsigned int uiCount, unsigned int uiChannels, bool bShared);

namespace BSGraphics {
namespace Utility {
BSTriShape* CreateTriShape(unsigned int uiTriangles, unsigned short* pIndices, unsigned int uiVertices,
    NiPoint3* pVertices, NiPoint2* pUVs, NiColorA* pColors0, NiPoint3* pNormals, NiPoint3* pTangents,
    NiPoint3* pBitangents, NiColorA* pColors, NiColorA* pColors2, unsigned char* pBoneIndices, NiColorA* pBoneWeights,
    NiColorA* pBoneWeights2, float* pLandBlend, bool bDynamic);
}
}

void* NiMalloc(size_t stSize);
void NiFree(void* pvMem);

// The sun's quad sizes: Sun::fSunBaseSize (0x143719190, named in the shared map with a spelling C++ cannot write) and
// the glare size next to it.
extern SettingT<INISettingCollection> Sun_fSunBaseSize;
extern SettingT<INISettingCollection> Sun_fSunGlareSize;
extern const NiColor NiColor_WHITE;   // white (1, 1, 1)

class SkyObject {
public:
    virtual ~SkyObject();
    void InitSkyObj(NiNode* pRoot);

    NiPointer<NiNode> spRoot;   // +0x08
};

class Sun : public SkyObject {
public:
    void Init(NiNode* apSkyRoot);

    NiPointer<NiBillboardNode> spSunBaseNode;      // +0x10
    NiPointer<NiBillboardNode> spSunGlareNode;     // +0x18
    NiPointer<BSTriShape> spSunBase;               // +0x20
    NiPointer<BSTriShape> spSunQuery;              // +0x28
    NiPointer<BSTriShape> spSunGlare;              // +0x30
    NiPointer<NiDirectionalLight> spLight;         // +0x38
    NiPointer<NiDirectionalLight> spCloudLight;    // +0x40
    float fGlareScale;                             // +0x48
    bool bDoOcclusionTests;                        // +0x4c
};

void Sun::Init(NiNode* apSkyRoot)
{
    NiGeometryData::TPtrAllocation<NiPoint3> sunVertexAlloc;
    NiGeometryData::TPtrAllocation<NiPoint3> glareVertexAlloc;
    NiGeometryData::TPtrAllocation<NiPoint3> sunNormalAlloc;
    NiGeometryData::TPtrAllocation<NiPoint3> glareNormalAlloc;
    NiGeometryData::TPtrAllocation<NiPoint2> sunTextureAlloc;
    NiGeometryData::TPtrAllocation<NiPoint2> glareTextureAlloc;
    NiGeometryData::TPtrAllocation<NiColorA> sunColorAlloc;
    NiGeometryData::TPtrAllocation<NiColorA> glareColorAlloc;

    InitSkyObj(apSkyRoot);

    sunVertexAlloc = NiGeometryData_AllocateVertices_bool(4, 4, true);
    NiGeometryData::TPtrAccessor<NiPoint3> pSunVertices(sunVertexAlloc);
    pSunVertices[0] = NiPoint3(-1.0f * Sun_fSunBaseSize.Float(), Sun_fSunBaseSize.Float(), 0.0f);
    pSunVertices[1] = NiPoint3(-1.0f * Sun_fSunBaseSize.Float(), -1.0f * Sun_fSunBaseSize.Float(), 0.0f);
    pSunVertices[2] = NiPoint3(Sun_fSunBaseSize.Float(), Sun_fSunBaseSize.Float(), 0.0f);
    pSunVertices[3] = NiPoint3(Sun_fSunBaseSize.Float(), -1.0f * Sun_fSunBaseSize.Float(), 0.0f);

    sunNormalAlloc = NiGeometryData::AllocateNormals(4, 4, true);
    NiGeometryData::TPtrAccessor<NiPoint3> pSunNormals(sunNormalAlloc);
    pSunNormals[0] = NiPoint3::ZERO;
    pSunNormals[1] = NiPoint3::ZERO;
    pSunNormals[2] = NiPoint3::ZERO;
    pSunNormals[3] = NiPoint3::ZERO;

    glareVertexAlloc = NiGeometryData_AllocateVertices_bool(4, 4, true);
    NiGeometryData::TPtrAccessor<NiPoint3> pGlareVertices(glareVertexAlloc);
    pGlareVertices[0] = NiPoint3(-1.0f * Sun_fSunGlareSize.Float(), Sun_fSunGlareSize.Float(), 0.0f);
    pGlareVertices[1] = NiPoint3(-1.0f * Sun_fSunGlareSize.Float(), -1.0f * Sun_fSunGlareSize.Float(), 0.0f);
    pGlareVertices[2] = NiPoint3(Sun_fSunGlareSize.Float(), Sun_fSunGlareSize.Float(), 0.0f);
    pGlareVertices[3] = NiPoint3(Sun_fSunGlareSize.Float(), -1.0f * Sun_fSunGlareSize.Float(), 0.0f);

    glareNormalAlloc = NiGeometryData::AllocateNormals(4, 4, true);
    NiGeometryData::TPtrAccessor<NiPoint3> pGlareNormals(glareNormalAlloc);
    pGlareNormals[0] = NiPoint3::ZERO;
    pGlareNormals[1] = NiPoint3::ZERO;
    pGlareNormals[2] = NiPoint3::ZERO;
    pGlareNormals[3] = NiPoint3::ZERO;

    NiColorA kDefaultColor(1.0f, 0.0f, 0.0f, 1.0f);

    sunColorAlloc = NiGeometryData::AllocateColors(4, 4, true);
    NiGeometryData::TPtrAccessor<NiColorA> pSunColors(sunColorAlloc);
    pSunColors[0] = kDefaultColor;
    pSunColors[1] = kDefaultColor;
    pSunColors[2] = kDefaultColor;
    pSunColors[3] = kDefaultColor;

    glareColorAlloc = NiGeometryData::AllocateColors(4, 4, true);
    NiGeometryData::TPtrAccessor<NiColorA> pGlareColors(glareColorAlloc);
    pGlareColors[0] = kDefaultColor;
    pGlareColors[1] = kDefaultColor;
    pGlareColors[2] = kDefaultColor;
    pGlareColors[3] = kDefaultColor;

    sunTextureAlloc = NiGeometryData::AllocateTextures(4, 4, true);
    NiGeometryData::TPtrAccessor<NiPoint2> pSunTexture(sunTextureAlloc);
    pSunTexture[0] = NiPoint2(0.0f, 0.0f);
    pSunTexture[1] = NiPoint2(0.0f, 1.0f);
    pSunTexture[2] = NiPoint2(1.0f, 0.0f);
    pSunTexture[3] = NiPoint2(1.0f, 1.0f);

    glareTextureAlloc = NiGeometryData::AllocateTextures(4, 4, true);
    NiGeometryData::TPtrAccessor<NiPoint2> pGlareTexture(glareTextureAlloc);
    pGlareTexture[0] = NiPoint2(0.0f, 0.0f);
    pGlareTexture[1] = NiPoint2(0.0f, 1.0f);
    pGlareTexture[2] = NiPoint2(1.0f, 0.0f);
    pGlareTexture[3] = NiPoint2(1.0f, 1.0f);

    unsigned short* pSunVertOrder = (unsigned short*)NiMalloc(sizeof(unsigned short) * 6);
    pSunVertOrder[0] = 0;
    pSunVertOrder[1] = 1;
    pSunVertOrder[2] = 2;
    pSunVertOrder[3] = 2;
    pSunVertOrder[4] = 1;
    pSunVertOrder[5] = 3;

    unsigned short* pGlareVertOrder = (unsigned short*)NiMalloc(sizeof(unsigned short) * 6);
    pGlareVertOrder[0] = 0;
    pGlareVertOrder[1] = 1;
    pGlareVertOrder[2] = 2;
    pGlareVertOrder[3] = 2;
    pGlareVertOrder[4] = 1;
    pGlareVertOrder[5] = 3;

    spSunBase = BSGraphics::Utility::CreateTriShape(2, pSunVertOrder, 4, sunVertexAlloc.Ptr, sunTextureAlloc.Ptr, 0, sunNormalAlloc.Ptr,
        0, 0, sunColorAlloc.Ptr, 0, 0, 0, 0, 0, false);
    spSunBase->SetSelectiveUpdate();

    spSunBaseNode = new NiBillboardNode;
    spSunBaseNode->SetSelectiveUpdate();
    NiBillboardNode* pSunBaseNode = spSunBaseNode;
    pSunBaseNode->SetMode(NiBillboardNode::ALWAYS_FACE_CAMERA);
    pSunBaseNode->SetUpdateControllers();
    spSunBaseNode->AttachChild(spSunBase, true);

    spSunQuery = static_cast<BSTriShape*>(spSunBase->Clone());
    spSunQuery->SetAppCulled(true);
    spSunQuery->SetScale(0.04f);
    spSunQuery->SetSelectiveUpdate();
    spSunBaseNode->AttachChild(spSunQuery, true);

    spSunGlare = BSGraphics::Utility::CreateTriShape(2, pGlareVertOrder, 4, glareVertexAlloc.Ptr, glareTextureAlloc.Ptr, 0,
        glareNormalAlloc.Ptr, 0, 0, glareColorAlloc.Ptr, 0, 0, 0, 0, 0, false);
    spSunGlare->SetSelectiveUpdate();

    spSunGlareNode = new NiBillboardNode;
    spSunGlareNode->SetSelectiveUpdate();
    NiBillboardNode* pSunGlareNode = spSunGlareNode;
    pSunGlareNode->SetMode(NiBillboardNode::ALWAYS_FACE_CAMERA);
    pSunGlareNode->SetUpdateControllers();
    spSunGlareNode->SetScale(fGlareScale);
    spSunGlareNode->AttachChild(spSunGlare, true);

    spRoot->AttachChild(spSunBaseNode, true);

    spLight = new NiDirectionalLight;
    spLight->m_fDimmer = 1.0f;
    spLight->m_kAmb = NiColor_WHITE;
    spLight->m_kDiff = NiColor_WHITE;
    spRoot->AttachChild(spLight, true);

    spCloudLight = new NiDirectionalLight;
    spCloudLight->m_fDimmer = 1.0f;
    spCloudLight->m_kAmb = NiColor_WHITE;
    spCloudLight->m_kDiff = NiColor_WHITE;
    spRoot->AttachChild(spCloudLight, true);

    BSSkyShaderProperty* pSunShader = new BSSkyShaderProperty;
    pSunShader->uiSkyObjectType = 0;
    BSTriShape* pSunBase = spSunBase;
    pSunShader->SetupGeometry(pSunBase);
    pSunBase->spShaderProperty = pSunShader;

    BSSkyShaderProperty* pQueryShader = new BSSkyShaderProperty;
    pQueryShader->uiSkyObjectType = 0;
    BSTriShape* pSunQuery = spSunQuery;
    pQueryShader->SetupGeometry(pSunQuery);
    pSunQuery->spShaderProperty = pQueryShader;

    BSSkyShaderProperty* pGlareShader = new BSSkyShaderProperty;
    pGlareShader->uiSkyObjectType = 1;
    BSTriShape* pSunGlare = spSunGlare;
    pGlareShader->SetupGeometry(pSunGlare);
    pSunGlare->spShaderProperty = pGlareShader;

    NiGeometryData::DeallocateVertices(sunVertexAlloc);
    NiGeometryData::DeallocateVertices(glareVertexAlloc);
    NiGeometryData::DeallocateNormals(sunNormalAlloc);
    NiGeometryData::DeallocateNormals(glareNormalAlloc);
    NiGeometryData::DeallocateTextures(sunTextureAlloc);
    NiGeometryData::DeallocateTextures(glareTextureAlloc);
    NiGeometryData::DeallocateColors(sunColorAlloc);
    NiGeometryData::DeallocateColors(glareColorAlloc);
    NiFree(pSunVertOrder);
    NiFree(pGlareVertOrder);
}
#pragma pop_macro("NIPOINT2_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
