#define BSTARRAYHEAP_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiExtraData.h"
#include "NiObject.h"
#include "NiRefObject.h"
#include "BSFixedString.h"
#include "BSTArray.h"
// src: PDB 1.10.155 0x1402b3b00 (the target)
// src: PDB 1.10.155 (class, struct, member, method, parameter and enumeration names, bases, layouts, virtual slots and template arguments of the stand-in types; template parameter names are ours; bytes no member names are gaps named by their offset)
class BSCombinedTriShape;
class BSDynamicTriShape;
class BSFadeNode;
class BSFixedString;
class BSGeometry;
class BSGeometrySegmentData;
class BSLines;
class BSMergeInstancedTriShape;
class BSMultiBoundNode;
class BSMultiIndexTriShape;
class BSSegmentedTriShape;
class BSSubIndexTriShape;
class BSTriShape;
class NiAVObject;
class NiAlphaProperty;
class NiBound;
class NiCloningProcess;
class NiControllerManager;
class NiCullingProcess;
class NiGeometry;
class NiLight;
class NiNode;
class NiObjectGroup;
class NiObjectNET;
class NiParticleSystem;
class NiParticles;
class NiRTTI;
class NiStream;
class NiSwitchNode;
class NiTriBasedGeom;
class NiTriShape;
class NiTriStrips;
class NiUpdateData;
class PerformOpFunc;
class bhkBlendCollisionObject;   // no PDB type record: the class key is not known
class bhkLimitedHingeConstraint;   // no PDB type record: the class key is not known
class bhkNPCollisionObject;
class bhkNiCollisionObject;   // no PDB type record: the class key is not known
class bhkRigidBody;   // no PDB type record: the class key is not known
namespace BSGraphics
{
    class IndexBuffer;
}
class BSGeometrySegmentSharedData;
template <class T> class NiPointer;
template <class T> class BSTSmartPointerIntrusiveRefCount;
class NiExtraDataContainer;
class NiProperty;
class NiTimeController;
namespace BSSkin
{
    class Instance;
}
// src: PDB 1.10.155 (class, member, method and parameter names, the size, 0x8)
template <class T, class TOwner>
class NiTFlags
{
public:
    bool GetBit(unsigned __int64 aMask) const { return (Flags >> aMask) & 1; }

    unsigned __int64 Flags;
};

// src: PDB 1.10.155 (the class template, from its instance NiPointer<BSGeometrySegmentData> (the parameter names are ours), the destructor, the constructors, the copy assignment, members at their offsets, the size, 0x8)
template <class T0>
class NiPointer
{
public:
    NiPointer(const NiPointer<T0>&);
    NiPointer(T0* apObject);
    NiPointer();
    ~NiPointer();
    NiPointer<T0>& operator=(const NiPointer<T0>& arPtr);

    T0* m_pObject;
};
// src: PDB 1.10.155 (base, the destructor, the constructors, the copy assignment, virtual slots 2 to 39 (overload groups in descending slot order), static members, the size, 0x10)
// src: PDB 1.10.155 (base, the destructor, the constructor, static members, the size, 0x28, gaps named by their offset)
class NiObjectNET : public NiObject
{
public:
    enum CopyType;

protected:
    NiObjectNET();

public:
    virtual ~NiObjectNET();

    static const NiRTTI ms_RTTI;
    static NiObjectNET::CopyType ms_eCopyType;
    static char ms_cAppendCharacter;

    const BSFixedString& GetName() const { return m_kName; }
    NiExtraData* GetExtraData(const BSFixedString& arKey) const;

    BSFixedString m_kName;
    NiPointer<NiTimeController> m_spControllers;
    NiExtraDataContainer* pExtra;
};

// src: PDB 1.10.155 (base, the destructor, the constructor, virtual slots 40 to 57 (overload groups in descending slot order), parameter names, static members, the size, 0x120, gaps named by their offset)
class NiAVObject : public NiObjectNET
{
protected:
    NiAVObject();

public:
    virtual ~NiAVObject();
    virtual void UpdateControllers(NiUpdateData& arData);
    virtual void PerformOp(PerformOpFunc& arOperation);
    virtual void AttachProperty(NiAlphaProperty*);
    virtual void SetMaterialNeedsUpdate(bool);
    virtual void SetDefaultMaterialNeedsUpdateFlag(bool);
    virtual void SetAppCulled(bool bAppCulled);
    virtual NiAVObject* GetObjectByName(const BSFixedString& kName);
    virtual void SetSelectiveUpdateFlags(bool& bSelectiveUpdate, bool bSelectiveUpdateTransforms, bool& bRigid);
    virtual void UpdateDownwardPass(NiUpdateData& arData, unsigned int uFlags);
    virtual void UpdateSelectedDownwardPass(NiUpdateData& arData, unsigned int uFlags);
    virtual void UpdateRigidDownwardPass(NiUpdateData& arData, unsigned int uFlags);
    virtual void UpdateWorldBound();
    virtual void UpdateWorldData(NiUpdateData* apData);
    virtual void UpdateTransformAndBounds(NiUpdateData& arData);
    virtual void UpdateTransforms(NiUpdateData& arData);
    virtual void PreAttachUpdate(NiNode* pEventualParent, NiUpdateData& arData);
    virtual void PostAttachUpdate();
    virtual void OnVisible(NiCullingProcess&);

    static const NiRTTI ms_RTTI;
    static const unsigned __int64 APP_CULLED_MASK;
    static const unsigned __int64 SELECTIVE_UPDATE_MASK;
    static const unsigned __int64 SELECTIVE_XFORMS_MASK;
    static const unsigned __int64 SELECTIVE_CONTROLLER_MASK;
    static const unsigned __int64 SELECTIVE_RIGID_MASK;
    static const unsigned __int64 DISPLAY_OBJECT_MASK;
    static const unsigned __int64 DISABLE_SORTING;
    static const unsigned __int64 SELECTIVE_XFORMS_OVERRIDE_MASK;
    static const unsigned __int64 SAVE_EXTERNAL_GEOMDATA;
    static const unsigned __int64 NO_DECALS;
    static const unsigned __int64 ALWAYS_DRAW;
    static const unsigned __int64 MESH_LOD;
    static const unsigned __int64 FIXED_BOUND;
    static const unsigned __int64 TOP_FADENODE;
    static const unsigned __int64 IGNORE_FADE;
    static const unsigned __int64 NO_ANIMSYNC_X;
    static const unsigned __int64 NO_ANIMSYNC_Y;
    static const unsigned __int64 NO_ANIMSYNC_Z;
    static const unsigned __int64 NO_ANIMSYNC_S;
    static const unsigned __int64 SAVE_FLAG_MASK;
    static const unsigned __int64 NO_DISMEMBER;
    static const unsigned __int64 NO_DISMEMBER_VALIDITY;
    static const unsigned __int64 MATERIALS_APPLIED;
    static const unsigned __int64 OLD_MESH_LOD;
    static const unsigned __int64 HIGH_DETAIL;
    static const unsigned __int64 FORCE_UPDATE;
    static const unsigned __int64 PREPROCESSED_NODE;
    static const unsigned __int64 OBJECT_PREPARED_MASK;
    static const unsigned __int64 MANDATORY_UPDATE;
    static const unsigned __int64 SCENEGRAPH_CHANGE;
    static const unsigned __int64 WORLD_BOUND_CHANGE;
    static const unsigned __int64 MESHLOD_LEVEL_CHANGE;
    static const unsigned __int64 MESHLOD_USE_BOUND_SCALE;
    static const unsigned __int64 NEEDS_LIGHTING_UPDATE;
    static const unsigned __int64 NEEDS_CUSTOM_RENDER;
    static const unsigned __int64 INSTANCED;
    static const unsigned __int64 LOD_FADING_OUT;
    static const unsigned __int64 FADED_IN;
    static const unsigned __int64 FORCE_FADEOUT;
    static const unsigned __int64 NOT_VISIBLE;
    static const unsigned __int64 NOT_SHADOW_CASTER;
    static const unsigned __int64 NEEDS_RENDERER_DATA;
    static const unsigned __int64 ACCUMULATED;
    static const unsigned __int64 ALREADY_TRAVERSED;
    static const unsigned __int64 PICK_OFF;
    static const unsigned __int64 TRANS_IS_IDENTITY;
    static const unsigned __int64 HAS_PROPERTY_CONTROLLER;
    static const unsigned __int64 LOCKED_CHILDREN;
    static const unsigned __int64 NO_OCCLUSION;
    static const unsigned __int64 HAS_MOVING_SOUND;
    static const unsigned __int64 FIRST_PERSON_HIRES;
    static const unsigned __int64 DEFERRED_ATTACHES;
    static const unsigned __int64 FORCE_NO_LIGHTING_UPDATE;
    static NiBound NullBoundS;

    NiNode* GetParent() { return m_pkParent; }
    const NiNode* GetParent() const { return m_pkParent; }
    bool QNoDismember() const { return ((m_uFlags.Flags >> 20) & 1) != 0; }

    NiNode* m_pkParent;
    unsigned char unknown030[0xd8];
    NiTFlags<unsigned __int64, NiAVObject> m_uFlags;
    unsigned char unknown110[0x10];
};

// src: PDB 1.10.155 (base, the destructor, the constructors, virtual slots 58 to 65 (overload groups in descending slot order), parameter names, static members, the size, 0x160, gaps named by their offset)
class BSGeometry : public NiAVObject
{
protected:
    BSGeometry(void* apRendererData, unsigned __int64 auiVertexDesc);
public:
    BSGeometry();

    virtual ~BSGeometry();
    virtual void UpdatePropertyControllers(NiUpdateData& UpdateData);
    virtual BSGeometrySegmentData* GetSegmentData() const;
    virtual void SetSegmentData(BSGeometrySegmentData*);
    virtual BSGraphics::IndexBuffer* GetCustomIndexBuffer() const;
    virtual BSCombinedTriShape* IsBSCombinedTriShape();
    virtual BSMergeInstancedTriShape* IsBSMergeInstancedTriShape();
    virtual BSMultiIndexTriShape* IsMultiIndexTriShape();
    virtual unsigned int GetRenderableTris(unsigned int auiLODMode);

    static const NiRTTI ms_RTTI;

    unsigned char unknown120[0x10];
    NiPointer<NiProperty> spProperties[2];
    NiPointer<BSSkin::Instance> spSkinInstance;
    unsigned char unknown148[0x18];
};

// src: PDB 1.10.155 (base, the destructor, the constructors, parameter names, static members, the size, 0x170, gaps named by their offset)
class BSTriShape : public BSGeometry
{
public:
    BSTriShape();
    BSTriShape(void* apRendererData, unsigned __int64 auiVertexDesc, unsigned int auiVertexCount, unsigned int auiTriangleCount);

    virtual ~BSTriShape();

    static const NiRTTI ms_RTTI;

    unsigned char unknown160[0x10];
};



// src: PDB 1.10.155 (base, the constructors, parameter names, the members used, at their offsets, static members, the size, 0x190, gaps named by their offset)
class BSSubIndexTriShape : public BSTriShape
{
public:
    BSSubIndexTriShape();
    BSSubIndexTriShape(unsigned int auiTriangleCount, unsigned int auiSegmentCount, unsigned int auiVertexCount);
    BSSubIndexTriShape(void* apRendererData, unsigned __int64 auiVertexDesc, unsigned int auiVertexCount, unsigned int auiTriangleCount, unsigned int auiSegmentCount);

    static const NiRTTI ms_RTTI;
    static bool bDisableSegmentedTriShapes;

    NiPointer<BSGeometrySegmentData> spSegmentData;
    BSGraphics::IndexBuffer* pCustomIndexBuffer;
    unsigned int uiNumCustomIndices;
    unsigned char unknown184[0xc];
};

namespace BGSBodyPartDefs
{
    enum LIMB_ENUM
    {
        LIMB_NONE = -1,
        LIMB_BEGIN = 0,
        LIMB_TORSO = 0,
        LIMB_HEAD_1 = 1,
        LIMB_EYE_1 = 2,
        LIMB_LOOKAT_1 = 3,
        LIMB_FLY_GRAB = 4,
        LIMB_HEAD_2 = 5,
        LIMB_LEFT_ARM_1 = 6,
        LIMB_LEFT_ARM_2 = 7,
        LIMB_RIGHT_ARM_1 = 8,
        LIMB_RIGHT_ARM_2 = 9,
        LIMB_LEFT_LEG_1 = 10,
        LIMB_LEFT_LEG_2 = 11,
        LIMB_LEFT_LEG_3 = 12,
        LIMB_RIGHT_LEG_1 = 13,
        LIMB_RIGHT_LEG_2 = 14,
        LIMB_RIGHT_LEG_3 = 15,
        LIMB_BRAIN = 0x10,
        LIMB_WEAPON = 0x11,
        LIMB_ROOT = 0x12,
        LIMB_COM = 0x13,
        LIMB_PELVIS = 0x14,
        LIMB_CAMERA = 0x15,
        LIMB_OFFSET_ROOT = 0x16,
        LIMB_LEFT_FOOT = 0x17,
        LIMB_RIGHT_FOOT = 0x18,
        LIMB_FACE_TARGET_SOURCE = 0x19,
        LIMB_COUNT = 0x1a
    };
}

// src: PDB 1.10.155 (class, bases, the member template, 0x18; template parameter names are ours)
template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    template <class TArg>
    unsigned int Add(TArg aP0);
};

// src: PDB 1.10.155 (base, the constructor, parameter names, the members used, at their offsets, static members, the size, 0x20)
class BSDismembermentLimbExtraData : public NiExtraData
{
public:
    enum GEOMETRY_TYPE
    {
        GEOMETRY_TYPE_LIMB = 0,
        GEOMETRY_TYPE_BODY_STUMP = 1,
        GEOMETRY_TYPE_LIMB_STUMP = 2,
        GEOMETRY_TYPE_BODY_MEAT_CUFF = 3,
        GEOMETRY_TYPE_LIMB_MEAT_CUFF = 4,
        GEOMETRY_TYPE_COUNT = 5
    };

    BSDismembermentLimbExtraData(const int aiValue, BSDismembermentLimbExtraData::GEOMETRY_TYPE aeGeometryType);

    static const NiRTTI ms_RTTI;
    static const BSFixedString sTag;

    int iValue;
    BSDismembermentLimbExtraData::GEOMETRY_TYPE eGeometryType;
};

// src: PDB 1.10.155 (base, the constructor, methods AnySeveredLimbObjectsForBodyPart, parameter names, the members used, at their offsets, static members, the size, 0x198)
class BSDismembermentExtraData : public NiExtraData
{
public:
    BSDismembermentExtraData();

    bool AnySeveredLimbObjectsForBodyPart(BGSBodyPartDefs::LIMB_ENUM aeBodyPart);

    static const NiRTTI ms_RTTI;
    static const BSFixedString sTag;

    BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator> LimbObjectsA[16];
};

// src: PDB 1.10.155 (the class template, from its instance BSTSmartPointer<BSGeometrySegmentSharedData, BSTSmartPointerIntrusiveRefCount> (the parameter names are ours), the destructor, the constructors, the copy assignment, members at their offsets, the size, 0x8)
template <class T0, template <class> class T1>
class BSTSmartPointer
{
public:
    BSTSmartPointer(BSTSmartPointer<T0, T1>&&);
    BSTSmartPointer(const BSTSmartPointer<T0, T1>& aRhs);
    BSTSmartPointer(T0*);
    BSTSmartPointer();
    ~BSTSmartPointer();
    const BSTSmartPointer<T0, T1>& operator=(const BSTSmartPointer<T0, T1>& aRhs);

    T0* pPtr;
};

// src: PDB 1.10.155 (base, the constructors, the copy assignment, methods GetSegmentEmpty, parameter names, the members used, at their offsets, static members, the size, 0x40)
class BSGeometrySegmentData : public NiObject
{
public:
    class Segment;
    struct DrawData;

    BSGeometrySegmentData(const BSGeometrySegmentData&);
    BSGeometrySegmentData(const unsigned int auiNumSegments, const unsigned int auiTotalPrimitives);
    BSGeometrySegmentData(const unsigned int auiNumSegments, const unsigned int auiTotalPrimitives, BSTSmartPointer<BSGeometrySegmentSharedData, BSTSmartPointerIntrusiveRefCount> aspSharedData);
    BSGeometrySegmentData();
    BSGeometrySegmentData& operator=(const BSGeometrySegmentData&);

    bool GetSegmentEmpty(const unsigned int auiSegmentIndex, const unsigned int auiSubSegmentIndex) const;

    static const NiRTTI ms_RTTI;

    BSTSmartPointer<BSGeometrySegmentSharedData, BSTSmartPointerIntrusiveRefCount> spSharedData;
    BSGeometrySegmentData::Segment* pSegments;
    BSGeometrySegmentData::DrawData* pSegmentDrawData;
    unsigned int uiNumDraws;
    unsigned int uiNumSegments;
    unsigned int uiTotalNumSegments;
    unsigned int uiTotalNumPrimitives;
    unsigned int uiSegToZeroMap;
    bool bSegmentsChanged;
    bool bIgnoreSegments;
};

// src: PDB 1.10.155 (base, static members, the size, 0x140; the members at 0x120 (m_kChildren), 0x138 (DirtyState) and 0x13c (fMeshLODFadeAmount) are left as a gap named by their offset)
class NiNode : public NiAVObject
{
public:
    static const NiRTTI ms_RTTI;

    unsigned char unknown120[0x20];
};

namespace BSVisit
{
    enum BSVisitControl
    {
        Continue = 0,
        Stop = 1,
        SkipChildren = 2
    };
}

// src: PDB 1.10.155 (the destructor, the constructors, the copy assignment, the members used, at their offsets, the size, 0xa0, gaps named by their offset)
struct DISMEMBERMENT_CREATION_DATA
{
    DISMEMBERMENT_CREATION_DATA(const DISMEMBERMENT_CREATION_DATA& aRhs);
    DISMEMBERMENT_CREATION_DATA();
    ~DISMEMBERMENT_CREATION_DATA();
    const DISMEMBERMENT_CREATION_DATA& operator=(const DISMEMBERMENT_CREATION_DATA& aRhs);

    unsigned char unknown000[0x8c];
    BGSBodyPartDefs::LIMB_ENUM eLimb;
    unsigned char unknown090[0x4];
    unsigned int uiSeg;
    unsigned char unknown098[0x8];
};

// the PDB's globals with no name in the shared map, read through their placeholders (src: PDB 1.10.155, each a const BSFixedString)
extern const BSFixedString DAT_1458d5010;   // FixedStrings::strLimbNodeName
extern const BSFixedString DAT_1458e2a00;   // BSDismembermentLimbExtraData::sTag
extern const BSFixedString DAT_1458e29e8;   // BSDismembermentExtraData::sTag
extern const BSFixedString DAT_1458d4e78;   // FixedStrings::strSkinnedDecalNode

// The lambda of this function, written out as the closure the compiler generates (its captures and its call operator),
// because the checker binds only placeholders.
// The function is BGSDismembermentManager::CollectShapes.
// src: PDB 1.10.155 (the lambda type and its captures in their order, and its call operator)
class lambda_ab6f60cbc39b9cd0dc5a8242edfda9a3
{
public:
    BSVisit::BSVisitControl operator()(NiAVObject* apObject) const;

    NiNode**& aRootNode;
    const DISMEMBERMENT_CREATION_DATA& arInput;
    BSTArray<NiPointer<BSSubIndexTriShape>, BSTArrayHeapAllocator>& arDecalArray;
    BSTArray<NiPointer<BSSubIndexTriShape>, BSTArrayHeapAllocator>& arShapeArray;
};

// src: PDB 1.10.155 0x1402b3b00 (the lambda's call operator)
BSVisit::BSVisitControl lambda_ab6f60cbc39b9cd0dc5a8242edfda9a3::operator()(NiAVObject* apObject) const
{
    if (NiNode* pNode = apObject->IsNode())
    {
        if (pNode->GetName().pData == DAT_1458d5010.pData)
        {
            *aRootNode = pNode;
            return BSVisit::SkipChildren;
        }
    }
    else
    {
        BSSubIndexTriShape* pShape = apObject->IsSubIndexTriShape();

        if (!apObject->QNoDismember() && pShape)
        {
            BSDismembermentLimbExtraData* pLimbData = static_cast<BSDismembermentLimbExtraData*>(pShape->GetExtraData(DAT_1458e2a00));
            BSDismembermentExtraData* pDismemberData = static_cast<BSDismembermentExtraData*>(pShape->GetExtraData(DAT_1458e29e8));
            // Q14: whether any limb of this body part is already severed, read here and tested below, kept for the bytes (the PDB lists no such local)
            const bool bAnySevered = pDismemberData ? pDismemberData->AnySeveredLimbObjectsForBodyPart(arInput.eLimb) : false;

            if (pLimbData && pLimbData->iValue == arInput.eLimb)
                return BSVisit::Continue;
            if (bAnySevered)
                return BSVisit::Continue;
            if (!pShape->spSkinInstance.m_pObject)
                return BSVisit::Continue;
            // Q14: the shape's segment data, kept for the bytes (the PDB lists no such local)
            BSGeometrySegmentData* pSegmentData = pShape->GetSegmentData();
            if (pSegmentData->GetSegmentEmpty(arInput.uiSeg, 0xff))
                return BSVisit::Continue;

            if (pShape->GetParent()->GetName().pData == DAT_1458d4e78.pData)
                arDecalArray.Add(pShape);
            else
                arShapeArray.Add(pShape);
        }
    }

    return BSVisit::Continue;
}
