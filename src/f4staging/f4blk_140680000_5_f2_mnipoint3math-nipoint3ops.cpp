// src/f4staging/f4blk_140680000_5_f2_mnipoint3math-nipoint3ops.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSFaceGenAnimationData.h"
#include "NiExtraData.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include "NiMatrix3.h"
#include "NiTransform.h"
#include "BSFixedString.h"

// @f4 0x140685a60
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
namespace f4m_140685a60 {
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x140685a60 (function name, parameter and the local)
// src: PDB 1.10.155 (class, struct, member, method, parameter and enumeration names, bases, layouts, virtual slots
// and template arguments of the stand-in types; template parameter names (T0, T1, ...) are ours; bytes no
// member names are gaps named by their offset)

class BSFaceGenMorphDataHead;
class BSGeometry;
class BSTriShape;
class NiAlphaProperty;
class NiBound;
class NiCamera;
class NiCloningProcess;
class NiControllerManager;
class NiCullingProcess;
class NiGeometry;
class NiLight;
class NiNode;
class NiObjectGroup;
class NiParticles;
class NiParticleSystem;
class NiRTTI;
class NiStream;
class NiSwitchNode;
class NiTriBasedGeom;
class NiTriShape;
class NiTriStrips;
class BSMultiBoundNode;
class BSDynamicTriShape;
class BSSegmentedTriShape;
class BSSubIndexTriShape;
class bhkBlendCollisionObject;
class bhkLimitedHingeConstraint;
class bhkNPCollisionObject;
class bhkNiCollisionObject;
class bhkRigidBody;

namespace BSModelDB
{
    struct DBTraits;
}
namespace BSResource
{
    template <class T0, class T1> class Entry;
    template <class T0> class EntryDB;
    template <class T0, class T1> class EntryDBTraits;
}

// src: PDB 1.10.155 (the class template, the destructor, the constructors, the conversion and the dereference)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(T* apObject) : m_pObject(apObject)
    {
        if (m_pObject) m_pObject->IncRefCount();
    }
    ~NiPointer()
    {
        if (m_pObject) m_pObject->DecRefCount();
    }

    NiPointer(const NiPointer& arPtr) : m_pObject(arPtr.m_pObject)
    {
        if (m_pObject) m_pObject->IncRefCount();
    }

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PDB 1.10.155 (the size, 0x10, and virtual slots 0 to 10)
class NiObject : public NiRefObject
{
protected:
    NiObject(const NiObject&);
    NiObject();

public:
    NiObject& operator=(const NiObject&);

    virtual ~NiObject();
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
    virtual NiSwitchNode* IsSwitchNode();
    virtual class BSFadeNode* IsFadeNode();
    virtual BSMultiBoundNode* IsMultiBoundNode();
    virtual BSGeometry* IsGeometry();
    virtual NiTriStrips* IsTriStrips();
    virtual BSTriShape* IsTriShape();

    static const NiRTTI ms_RTTI;
};

// src: PDB 1.10.155 (base, the destructor, the constructor, members of NiObjectNET, the size, 0x28)
class NiObjectNET : public NiObject
{
public:
    enum CopyType;

protected:
    NiObjectNET();

public:
    virtual ~NiObjectNET();

    NiExtraData* GetExtraData(const BSFixedString& kKey) const;

    static const NiRTTI ms_RTTI;
    static NiObjectNET::CopyType ms_eCopyType;
    static char ms_cAppendCharacter;

    BSFixedString m_kName;
    NiPointer<class NiTimeController> m_spControllers;
    class NiExtraDataContainer* pExtra;
};

// src: PDB 1.10.155 (members, the size, 0x10)
class NiBound
{
public:
    NiPoint3 m_kCenter;
    union
    {
        float m_fRadius;
        int m_iRadiusAsInt;
    };
};

// src: PDB 1.10.155 (members, the size, 0x120, the flag masks and their values, GetAppCulled and GetSelectiveUpdate)
class NiAVObject : public NiObjectNET
{
protected:
    NiAVObject();

public:
    virtual ~NiAVObject();

    bool GetAppCulled() const { return (m_uFlags & APP_CULLED_MASK) != 0; }
    bool GetSelectiveUpdate() const { return ((m_uFlags >> 1) & 1) != 0; }
    const NiPoint3& GetWorldTranslate() const { return m_kWorld.m_Translate; }

    static const NiRTTI ms_RTTI;
    static const unsigned __int64 APP_CULLED_MASK = 1;
    static const unsigned __int64 SELECTIVE_UPDATE_MASK = 2;

    NiNode* m_pkParent;
    NiTransform m_kLocal;
    NiTransform m_kWorld;
    NiBound m_kWorldBound;
    NiTransform m_kPreviousWorld;
    NiPointer<class NiCollisionObject> m_spCollisionObject;
    unsigned __int64 m_uFlags;
    unsigned __int64 uiUserData;
    float fFadeAmount;
    unsigned char eMultType;
    unsigned char cMeshLODFadingLevel;
    unsigned char ucCurrentMeshLODLevel;
    unsigned char ucPreviousMeshLODLevel;
};

// src: PDB 1.10.155 (base, the size, 0x18)
template <class T>
class NiTObjectArray
{
public:
    unsigned char unknown000[0x8];
    T* m_pBase;
    unsigned char unknown010[0x2];
    unsigned short m_usSize;
    unsigned char unknown014[0x4];
};

// src: PDB 1.10.155 (base, the constructor, GetChildCount and GetAt with their parameters, the size, 0x140)
class NiNode : public NiAVObject
{
public:
    NiNode(unsigned int uiNumChildren);

    unsigned int GetChildCount() const { return m_kChildren.m_usSize; }
    NiAVObject* GetAt(unsigned int uiIndex) const { return m_kChildren.m_pBase[uiIndex].m_pObject; }

    static const NiRTTI ms_RTTI;

    NiTObjectArray<NiPointer<NiAVObject> > m_kChildren;
    unsigned int DirtyState;
    float fMeshLODFadeAmount;
};

// src: PDB 1.10.155 (members, the size, 0x160)
class BSGeometry : public NiAVObject
{
public:
    NiBound kModelBound;
    NiPointer<class NiProperty> spProperties[2];
    NiPointer<class BSSkinInstance> spSkinInstance;
    void* pRendererData;
    unsigned __int64 uiVertexDesc;
    unsigned char ucType;
    bool Registered;
    unsigned char unknown15a[0x6];
};

// src: PDB 1.10.155 (base, the size, 0x170)
class BSTriShape : public BSGeometry
{
public:
    unsigned int TriangleCount;
    unsigned short VertexCount;
    unsigned char unknown166[0xa];
};

// src: PDB 1.10.155 (enumerators)
enum SEX
{
    SEX_NONE = -1,
    SEX_MALE = 0,
    SEX_FEMALE = 1,
    SEX_COUNT = 2
};

// src: PDB 1.10.155 (base, members used, at their offsets, the size, 0x2e8, and the methods used)
// src: PDB 1.10.155 (members, the size, 0x190, the flag enumeration, the flag accessors and the method declarations)
class BSFaceGenNiNode : public NiNode
{
public:
    enum eFaceNodeFlags
    {
        FNF_FORCE_BASE_MORPH = 0x1,
        FNF_FIXED_NORMALS = 0x2,
        FNF_ANIMATION_UPDATE = 0x4,
        FNF_ROTATED_LAST_UPDATE = 0x8,
        FNF_APPLY_ROTATION_TO_PARENT = 0x10,
        FNF_PLAYER_CHARACTER = 0x20,
        FNF_IN_DIALOGUE = 0x40,
        FNF_DISABLE_MORPH_UPDATES = 0x80,
        FNF_FORCE_MORPH_UPDATES = 0x100,
        FNF_HAS_CURR_HEAD_TARGET = 0x400,
        FNF_ACTOR_IS_IN_RANGE = 0x800,
        FNF_IN_DIALOGUE_WITH_PLAYER = 0x1000,
        FNF_FEMALE = 0x2000
    };

    void UpdateMorphing(class NiUpdateData& arData);
    void UpdateAllChildrenMorphData(bool abChanged);
    void ApplyFacialMorphs(struct FaceGenUpdateData& arData);

    bool GetFlag(unsigned short ausMask) const { return (usFlags & ausMask) != 0; }
    bool GetForceBaseMorphs() const { return ((usFlags >> 0) & 1) != 0; }
    bool GetAnimationUpdate() const { return ((usFlags >> 2) & 1) != 0; }
    bool GetDisableMorphUpdates() const { return ((usFlags >> 7) & 1) != 0; }
    bool GetForceMorphUpdates() const { return ((usFlags >> 8) & 1) != 0; }
    SEX GetSex() const { return static_cast<SEX>((usFlags >> 13) & 1); }

    void SetFlag(eFaceNodeFlags aeFlag, bool abValue)
    {
        if (abValue)
            usFlags |= aeFlag;
        else
            usFlags &= ~aeFlag;
    }

    static const NiRTTI ms_RTTI;

    NiMatrix3 BaseRotation;
    NiPointer<BSFaceGenAnimationData> spAnimationData;
    float fLastTime;
    unsigned short usFlags;
    unsigned char unknown17e[0x2];
    unsigned char unknown180[0x10];
};

// src: PDB 1.10.155 (the destructor, IsVisible)
class BSFadeNode : public NiNode
{
public:
    bool IsVisible() const;

    unsigned char unknown140[0x80];
};

// src: PDB 1.10.155 (base, the members used, at their offsets, the size, 0x70)
class NiProperty : public NiObjectNET
{
};

// src: PDB 1.10.155 (members, the size, 0x18)
template <class T0>
class NiTConvertingStrideIterator
{
public:
    NiTConvertingStrideIterator(const NiTConvertingStrideIterator<T0>& arRHS);
    NiTConvertingStrideIterator(void*, unsigned __int64, __int64, bool);
    NiTConvertingStrideIterator() {}
    NiTConvertingStrideIterator<T0>& operator=(const NiTConvertingStrideIterator<T0>&);

    void* m_pvCurrentPosition;
    __int64 m_iStride;
    bool m_bCompressed;
};

// src: PDB 1.10.155 (base, the constructors, the size, 0x18)
class NiGeometryDataIteratorNiPoint3 : public NiTConvertingStrideIterator<NiPoint3>
{
public:
    NiGeometryDataIteratorNiPoint3(void* apData, unsigned __int64 auiStride, __int64 aiOffset, bool abCompressed);
    NiGeometryDataIteratorNiPoint3() { m_pvCurrentPosition = 0; m_iStride = 0; m_bCompressed = false; }
};

// src: PDB 1.10.155 (members, the size, 0x30)
struct FaceGenUpdateData
{
    BSTriShape* ptri;
    NiGeometryDataIteratorNiPoint3 iter;
    BSFaceGenMorphDataHead* pmorph;
    unsigned int ivertCount;
    bool bbaseApplied;
};

// src: PDB 1.10.155 (the methods used)
class BSFaceGenManager
{
public:
    void RefreshMeshFromBaseMorphExtraData(BSTriShape* apTriShape);
    const NiPoint3& GetCameraPosition() const;
    float QLodDistance() const;
};

namespace BSFaceGenUtils
{
    BSFaceGenMorphDataHead* GetFaceGenMorphDataHead(BSTriShape* apTriShape);
}

// DAT_145a00ef0: BSFaceGenBaseMorphExtraData::sTag, a global with no name in the shared map (src: PDB 1.10.155)
extern BSFixedString DAT_145a00ef0;

// src: PDB 1.10.155 (Tag, returning sTag)
class BSFaceGenBaseMorphExtraData
{
public:
    static const BSFixedString& Tag() { return DAT_145a00ef0; }
};

// DAT_1458d0880: BSFaceGenManager's singleton instance pointer (the PDB's QInstancePtr local static for BSFaceGenManager)
extern BSFaceGenManager* DAT_1458d0880;

// DAT_143733d10: the value of BSFaceGenManager::fLodDistance, which QLodDistance returns
extern float DAT_143733d10;

void BSFaceGenNiNode::UpdateAllChildrenMorphData(bool abChanged)
{
    FaceGenUpdateData objdata;
    bool bForceMorphUpdates = GetForceMorphUpdates();
    unsigned int uiCount = GetChildCount();
    for (unsigned int uiIndex = 0; uiIndex < uiCount; ++uiIndex)
    {
        NiAVObject* pkChild = GetAt(uiIndex);
        bool bBaseApplied = false;
        objdata.bbaseApplied = bBaseApplied;
        if (!pkChild)
            continue;
        BSTriShape* pkTriShape = pkChild->IsTriShape();
        objdata.ptri = pkTriShape;
        if (!pkTriShape)
            continue;
        objdata.pmorph = BSFaceGenUtils::GetFaceGenMorphDataHead(pkTriShape);
        if (!objdata.pmorph)
            continue;
        if (!pkTriShape->GetExtraData(BSFaceGenBaseMorphExtraData::Tag()))
            continue;
        objdata.ivertCount = pkTriShape->VertexCount;
        if (abChanged || GetForceBaseMorphs())
        {
            DAT_1458d0880->RefreshMeshFromBaseMorphExtraData(pkTriShape);
            SetFlag(FNF_FORCE_BASE_MORPH, false);
            bBaseApplied = true;
            objdata.bbaseApplied = bBaseApplied;
        }
        float fDistance = (DAT_1458d0880->GetCameraPosition() - GetWorldTranslate()).Length();
        if (bForceMorphUpdates && !bBaseApplied)
        {
            DAT_1458d0880->RefreshMeshFromBaseMorphExtraData(pkTriShape);
            objdata.bbaseApplied = true;
        }
        if (!GetDisableMorphUpdates() || bForceMorphUpdates)
        {
            ApplyFacialMorphs(objdata);
        }
        else if (fDistance > DAT_143733d10 - 10.0f)
        {
            if (bBaseApplied) spAnimationData->ResetCurrentMorphs(0.0f); else spAnimationData->ResetCurrentMorphs(0.0f);
        }
    }
    if (bForceMorphUpdates)
        SetFlag(FNF_FORCE_MORPH_UPDATES, false);
}
}   // namespace f4m_140685a60
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
