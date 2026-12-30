// src: PC_PDB_2019 0x140730720
// src: fnv_decomp 0x00683900 (structure/names)
#include "f4_common.h"
#ifndef NDEBUG
#define NDEBUG
#endif
#include <DirectXMath.h>
#include "NiObject.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include "NiPoint3A.h"
#include "NiPoint4.h"
#include "NiMatrix3.h"
#include "NiTransform.h"
#include "BSFixedString.h"
#include "BSPointerHandle.h"
#include "NiPointer_NiTexture.h"
#include "TESForm.h"
#include "TESObjectREFR.h"
#include "shared/NiColor.h"

using namespace DirectX;

class NiAVObject;
class NiCloningProcess;
class NiCollisionObject;
class NiExtraDataContainer;
class NiGeometry;
class NiNode;
class NiObjectGroup;
class NiProperty;
class NiRTTI;
class NiStream;
class NiSwitchNode;
class NiTimeController;
class NiTriBasedGeom;
class NiTriShape;
class NiTriStrips;
class NiParticles;
class NiParticleSystem;
class BSLines;
class NiLight;
class NiControllerManager;
class BSFadeNode;
class BSMultiBoundNode;
class BSGeometry;
class BSTriShape;
class BSDynamicTriShape;
class BSSegmentedTriShape;
class BSSubIndexTriShape;
class bhkNiCollisionObject;
class bhkBlendCollisionObject;
class bhkRigidBody;
class bhkLimitedHingeConstraint;
class bhkNPCollisionObject;
class TESObjectCELL;
struct SkinnedDecalCSData;

template<class T0>
class NiPointer {
public:
    NiPointer(T0* pObject = 0) : m_pObject(pObject) {
        if (m_pObject) {
            m_pObject->IncRefCount();
        }
    }
    T0* m_pObject;
};


class NiObjectNET : public NiObject {
public:
    BSFixedString m_kName;
    NiPointer<NiTimeController> m_spControllers;
    NiExtraDataContainer* pExtra;
};

class NiAVObject : public NiObjectNET {
public:
    NiNode* m_pkParent;
    NiTransform m_kLocal;
    NiTransform m_kWorld;
    unsigned char pad_00b0[0x70];
};

class NiNode : public NiAVObject {
public:
    unsigned char pad_0120[0x20];
};

class BSGeometry : public NiAVObject {
public:
    unsigned char pad_0120[0x40];
};

class __declspec(align(16)) BSTriShape : public BSGeometry {
public:
    unsigned int TriangleCount;
    unsigned short VertexCount;
};

namespace BSShaderProperty {
    enum TextureTypeEnum {
        TT_DIFFUSE = 0
    };
}

namespace BSResource {
    enum ErrorCode {};

    template<class T0, class T1>
    class Entry;

    template<class T0, class T1>
    struct EntryDBTraits;

    template<class T0>
    class EntryDB;

    template<class T0, class T1>
    class RHandleType {
    public:
        RHandleType() : pEntry(0) {}
        T0* pEntry;
    };
}

namespace BSTextureDB {
    struct DBTraits {
        class ArgsType;
    };
}

namespace BSResource {
    template<>
    struct EntryDBTraits<BSTextureDB::DBTraits, BSResource::EntryDB<BSTextureDB::DBTraits> > {
        struct CArgs;
    };
}

namespace BSTextureDB {
    BSResource::ErrorCode Request(
        const char* apNameText,
        BSResource::RHandleType<
            BSResource::Entry<
                NiPointer<NiTexture>,
                BSResource::EntryDBTraits<BSTextureDB::DBTraits, BSResource::EntryDB<BSTextureDB::DBTraits> >::CArgs>,
            BSResource::EntryDB<BSTextureDB::DBTraits> >& aResult,
        bool abAllowSearch,
        bool abIsCubeMap,
        unsigned int auiLoadLevel,
        unsigned int auiPriority,
        bool abReplicateCubeMap,
        bool abIsSRGB,
        bool aAllowDegrade);
}

namespace BSRandom {
    float FloatTwoPi();
}

class TESObject : public TESForm {
public:
};

class TESBoundObject : public TESObject {
public:
    unsigned char pad_0020[0x48];
};

class BSTextureSet : public NiObject {
public:
    virtual const BSFixedString& GetTextureFilenameFS(BSShaderProperty::TextureTypeEnum) const;
    virtual const char* GetTextureFilename(BSShaderProperty::TextureTypeEnum) const;
};

class BGSTextureSet : public TESBoundObject, public BSTextureSet {
public:
};

class __declspec(align(16)) DECAL_CREATION_DATA {
public:
    NiMatrix3 kProjection;
    NiPoint3A pOrigin;
    NiPoint3A pDirection;
    NiPoint3A pSurfaceNormal;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hObjRefr;
    NiPointer<NiAVObject> spAVObj;
    NiNode* pClone;
    BGSTextureSet* pTexSet;
    BGSTextureSet* pTexSet2;
    int iIndex;
    float fDecalWidth;
    float fDecalHeight;
    float fDecalDepth;
    TESObjectCELL* pParentCell;
    float fParallaxOcclusionScale;
    NiNode* pSkinnedDecalNode;
    float fSpecular;
    float fDecalEpsilon;
    float fPlacementRadius;
    NiColor fVertexColor;
    unsigned int iBodyParts;
    unsigned char cSubTex;
    unsigned char pad_00cd[0x15];
};

class BSTempEffect : public NiObject {
public:
    BSTempEffect(TESObjectCELL* apCell, float afLifetime);

    float fLifetime;
    TESObjectCELL* pCell;
    float fAge;
    bool bInitialized;
    unsigned int uiEffectID;
};

class BSTempEffectGeometryDecal : public BSTempEffect {
public:
    BSTempEffectGeometryDecal(const DECAL_CREATION_DATA& arDecalData, float afLifetime, BSTriShape* apGeometry);
    virtual const NiRTTI* GetRTTI() const;
    virtual ~BSTempEffectGeometryDecal();

    SkinnedDecalCSData* pCSData;
    BSResource::RHandleType<
        BSResource::Entry<
            NiPointer<NiTexture>,
            BSResource::EntryDBTraits<BSTextureDB::DBTraits, BSResource::EntryDB<BSTextureDB::DBTraits> >::CArgs>,
        BSResource::EntryDB<BSTextureDB::DBTraits> > hBaseTexture;
    NiPointer<BSGeometry> spDecalGeometry;
    NiPointer<BSTriShape> spGeometry;
    unsigned short* pOldIndex;
    NiPointer<NiNode> spParent;
    NiPointer<NiNode> spDecalParent;
    NiMatrix3 kProjection;
    NiPoint3 pOrigin;
    NiPoint3 pVector;
    float fScale;
    int iNumVerts;
    unsigned int iBodyParts;
    float fDecalRotation;
    unsigned char SubTex;
    bool bDecalLoaded;
    bool bFading;
};

// Converts a 3x3 NiMatrix3 to an XMMATRIX with an identity fourth row.
static inline XMMATRIX NiMatrix3ToXMMATRIX(const NiMatrix3& m)
{
    return XMMATRIX(
        XMLoadFloat4A(reinterpret_cast<const XMFLOAT4A*>(&m.m_pEntry[0])),
        XMLoadFloat4A(reinterpret_cast<const XMFLOAT4A*>(&m.m_pEntry[1])),
        XMLoadFloat4A(reinterpret_cast<const XMFLOAT4A*>(&m.m_pEntry[2])),
        g_XMIdentityR3);
}

// Stores the upper three rows of an XMMATRIX into a NiMatrix3.
static inline void XMMATRIXToNiMatrix3(NiMatrix3& dst, const XMMATRIX& src)
{
    XMStoreFloat4A(reinterpret_cast<XMFLOAT4A*>(&dst.m_pEntry[0]), src.r[0]);
    XMStoreFloat4A(reinterpret_cast<XMFLOAT4A*>(&dst.m_pEntry[1]), src.r[1]);
    XMStoreFloat4A(reinterpret_cast<XMFLOAT4A*>(&dst.m_pEntry[2]), src.r[2]);
}

BSTempEffectGeometryDecal::BSTempEffectGeometryDecal(
    const DECAL_CREATION_DATA& arDecalData,
    float afLifetime,
    BSTriShape* apGeometry)
    : BSTempEffect(arDecalData.pParentCell, afLifetime),
      pCSData(0),
      hBaseTexture(),
      spDecalGeometry(0),
      spGeometry(apGeometry),
      pOldIndex(0),
      spParent(apGeometry->m_pkParent),
      spDecalParent(0),
      fScale(arDecalData.fDecalWidth),
      iNumVerts(0),
      iBodyParts(arDecalData.iBodyParts),
      fDecalRotation(BSRandom::FloatTwoPi()),
      SubTex(arDecalData.cSubTex),
      bDecalLoaded(false),
      bFading(false)
{
    BSTextureDB::Request(
        arDecalData.pTexSet->GetTextureFilename(BSShaderProperty::TT_DIFFUSE),
        hBaseTexture,
        true,
        false,
        0,
        0,
        false,
        false,
        true);

    XMVECTOR xmobjpos = XMLoadFloat3(reinterpret_cast<const XMFLOAT3*>(&spGeometry.m_pObject->m_kWorld.m_Translate));
    XMMATRIX xmobjinvrot = NiMatrix3ToXMMATRIX(spGeometry.m_pObject->m_kWorld.m_Rotate);
    XMVECTOR determinant;
    xmobjinvrot = XMMatrixInverse(&determinant, xmobjinvrot);

    XMVECTOR xmpvec = XMVector3Transform(
        XMLoadFloat3(reinterpret_cast<const XMFLOAT3*>(&arDecalData.pDirection)),
        xmobjinvrot);
    XMStoreFloat3(reinterpret_cast<XMFLOAT3*>(&pVector), xmpvec);

    XMMATRIX xmproj = NiMatrix3ToXMMATRIX(arDecalData.kProjection);
    XMMATRIX xmkproj = XMMatrixMultiply(xmobjinvrot, xmproj);
    XMMATRIXToNiMatrix3(kProjection, xmkproj);

    XMVECTOR xmdecalorigin = XMLoadFloat3(reinterpret_cast<const XMFLOAT3*>(&arDecalData.pOrigin));
    XMVECTOR xmdiff = -(xmdecalorigin - xmobjpos);
    XMVECTOR xmpOrigin = XMVector3Transform(xmdiff, xmobjinvrot);
    XMStoreFloat3(reinterpret_cast<XMFLOAT3*>(&pOrigin), xmpOrigin);
}
