// src/f4staging/f4blk_141d20000_b_o2_mbstarrayheap-bstarray-nipoint3copy-nirefobject.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIREFOBJECT_SPECIAL_MEMBERS
#include "f4_common.h"
#include <new>
#include "BSTArray.h"
#include "NiExtraData.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include "NiPoint3A.h"
#include "BSSpinLock.h"

// @f4 0x141d2b550
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIREFOBJECT_SPECIAL_MEMBERS")
namespace f4m_141d2b550 {
// src: PC_PDB_2019 0x141d2b550 (function name, parameter names)
// src: PDB 1.10.155 (class, member, method and local names, layouts; parameter names of the called members)
#define BSTARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define NIREFOBJECT_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS

class NiExtraDataContainer;
class NiProperty;
class NiTimeController;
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
class NiUpdateData;
class PerformOpFunc;
class NiAlphaProperty;
class bhkBlendCollisionObject;
class bhkLimitedHingeConstraint;
class bhkNiCollisionObject;
class bhkNPCollisionObject;
class bhkRigidBody;
class BSLines;
class BSFadeNode;
class BSGeometry;
class BSTriShape;
class BSMultiBoundNode;
class BSSegmentedTriShape;
class BSSubIndexTriShape;
class BSDynamicTriShape;
class BSGeometrySegmentData;
class BSCombinedTriShape;
class BSMergeInstancedTriShape;
class BSMultiIndexTriShape;
namespace BSGraphics { class IndexBuffer; }
namespace BSSkin { class Instance; class BoneData; }

// src: PDB 1.10.155 (the pool entry declaration)
namespace BSStringPool
{
    class Entry;
}

// src: PDB 1.10.155 (members, the constructor taking a string and the destructor)
class BSFixedString
{
public:
    BSFixedString(const char* acText);
    ~BSFixedString();

    BSStringPool::Entry* pData;
};

// src: PDB 1.10.155 (member)
template <class T>
class NiPointer
{
public:
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// src: PDB 1.10.155 (the allocator base's members, its constructor, destructor, Deallocate and buffer accessors)
class BSTAlignedHeapArrayAllocatorBase
{
public:
    BSTAlignedHeapArrayAllocatorBase();
    void Deallocate();
    void* QBuffer() { return pBuffer; }
    const void* QBuffer() const { return pBuffer; }
    unsigned int QAllocSize() const { return iAllocSize; }

    void* pBuffer;            // 0
    unsigned int iAllocSize;  // 8
    unsigned char unknown00C[4];

protected:
    ~BSTAlignedHeapArrayAllocatorBase();
};

// src: PDB 1.10.155 (the aligned allocator template)
template <unsigned int U0>
struct BSTAlignedHeapArrayAllocator
{
    class Allocator;
};

// src: PDB 1.10.155 (the sixteen-byte aligned allocator)
template <>
struct BSTAlignedHeapArrayAllocator<16>
{
    class Allocator;
};

// src: PDB 1.10.155 (bases; the constructor that reserves and constructs, the item access, the appending and the
// destructor, with parameter names of the called members from their game copies; the reserve parameter names are ours)
template <class T, class BlockAllocator>
class BSTArray : public BlockAllocator, public BSTArrayBase
{
public:
    BSTArray() {}
    BSTArray(unsigned int aiReserveSize, unsigned int aiInitialSize) { InitialSetup(aiReserveSize, aiInitialSize); }
    ~BSTArray()
    {
        if (this->QBuffer())
        {
            this->Deallocate();
            size = 0;
        }
    }

    T& operator[](unsigned int auiIndex) { return static_cast<T*>(this->QBuffer())[auiIndex]; }
    const T& operator[](unsigned int auiIndex) const { return static_cast<const T*>(this->QBuffer())[auiIndex]; }

    unsigned int Add(T aItem)
    {
        const unsigned int uiIndex = AddUninitialized();
        if (uiIndex != 0xffffffff) new (&(*this)[uiIndex]) T(aItem);
        return uiIndex;
    }

private:
    unsigned int AddUninitialized()
    {
        return BSTArrayBase::AddUninitialized(BSTArrayAllocatorFunctor<BlockAllocator>(this), this->QAllocSize(), sizeof(T));
    }

    bool InitialSetup(unsigned int aiReserveSize, unsigned int aiInitialSize);
};

// src: PDB 1.10.155 (members)
class NiPoint4
{
public:
    const NiPoint4& operator=(const NiPoint4& arRhs)
    {
        Set(arRhs.x, arRhs.y, arRhs.z, arRhs.w);
        return *this;
    }
    void Set(float fX, float fY, float fZ, float fW)
    {
        x = fX;
        y = fY;
        z = fZ;
        w = fW;
    }
    float x, y, z, w;
};

// src: PDB 1.10.155 (members)
class NiMatrix3
{
public:
    NiPoint4 m_pEntry[3];   // 0x00
};

// src: PDB 1.10.155 (members)
struct NiTransform
{
    NiMatrix3 m_Rotate;     // 0x00
    NiPoint3 m_Translate;   // 0x30
    float m_fScale;         // 0x3c
};

// src: PDB 1.10.155 (members of the bound)
class NiBound
{
public:
    const NiBound& operator=(const NiBound& aRhs)
    {
        SetCenterAndRadius(aRhs.m_kCenter, aRhs.m_fRadius);
        return *this;
    }
    void SetCenterAndRadius(const NiPoint3& kCenter, float fRadius)
    {
        m_kCenter = kCenter;
        m_fRadius = fRadius;
    }

    NiPoint3 m_kCenter;  // 0
    float m_fRadius;      // C
};

class BSDynamicTriShape;
class BSGeometrySegmentData;
// src: PDB 1.10.155 (base, the destructor, the constructors, the copy assignment, virtual slots 2 to 39 (overload groups in descending slot order), static members, the size, 0x10)
class NiObject : public NiRefObject
{
protected:
    NiObject(const NiObject&);
    NiObject();
public:
    NiObject& operator=(const NiObject&);

    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
    virtual NiSwitchNode* IsSwitchNode();
    virtual BSFadeNode* IsFadeNode();
    virtual BSMultiBoundNode* IsMultiBoundNode();
    virtual BSGeometry* IsGeometry();
    virtual NiTriStrips* IsTriStrips();
    virtual BSTriShape* IsTriShape();
    virtual BSDynamicTriShape* IsDynamicTriShape();
    virtual BSSegmentedTriShape* IsSegmentedTriShape();
    virtual BSSubIndexTriShape* IsSubIndexTriShape();
    virtual NiGeometry* IsNiGeometry();
    virtual NiTriBasedGeom* IsNiTriBasedGeom();
    virtual NiTriShape* IsNiTriShape();
    virtual NiParticles* IsParticlesGeom();
    virtual NiParticleSystem* IsParticleSystem();
    virtual BSLines* IsLinesGeom();
    virtual NiLight* IsLight();
    virtual bhkNiCollisionObject* IsBhkNiCollisionObject();
    virtual bhkBlendCollisionObject* IsBhkBlendCollisionObject();
    virtual bhkRigidBody* IsBhkRigidBody() const;
    virtual bhkLimitedHingeConstraint* IsBhkLimitedHingeConstraint();
    virtual bhkNPCollisionObject* IsbhkNPCollisionObject();
    virtual NiObject* CreateClone(NiCloningProcess&);
    virtual void LoadBinary(NiStream&);
    virtual void LinkObject(NiStream&);
    virtual bool RegisterStreamables(NiStream& stream);
    virtual void SaveBinary(NiStream&);
    virtual bool IsEqual(NiObject* pObject);
    virtual void ProcessClone(NiCloningProcess& kCloning);
    virtual void PostLinkObject(NiStream&);
    virtual bool StreamCanSkip();
    virtual const NiRTTI* GetStreamableRTTI() const;
    virtual unsigned int GetBlockAllocationSize() const;
    virtual NiObjectGroup* GetGroup() const;
    virtual void SetGroup(NiObjectGroup*);
    virtual NiControllerManager* IsNiControllerManager();

    static const NiRTTI ms_RTTI;
};

// src: PDB 1.10.155 (base, the destructor, the constructor, static members, the size, 0x28, gaps named by their offset)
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

    BSFixedString m_kName;                              // 010
    NiPointer<NiTimeController> m_spControllers;    // 018
    NiExtraDataContainer* pExtra;                 // 020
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

    NiNode* m_pkParent;                                // 028
    unsigned char unknown030[0xf0];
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

    NiBound kModelBound;                                   // 120
    NiPointer<NiProperty> spProperties[2];             // 130
    NiPointer<BSSkin::Instance> spSkinInstance;        // 140
    void* pRendererData;                               // 148
    unsigned __int64 uiVertexDesc;                     // 150
    unsigned char ucType;                              // 158
    bool Registered;
};

// src: PDB 1.10.155 (base, the destructor, the constructors, parameter names, the members used, at their offsets, static members, the size, 0x170, gaps named by their offset)
class BSTriShape : public BSGeometry
{
public:
    BSTriShape();
    BSTriShape(void* apRendererData, unsigned __int64 auiVertexDesc, unsigned int auiVertexCount, unsigned int auiTriangleCount);

    virtual ~BSTriShape();

    static const NiRTTI ms_RTTI;

    unsigned int TriangleCount;
    unsigned short VertexCount;
    unsigned char unknown166[0xa];
};

// src: PDB 1.10.155 (base, the destructor, the constructor, virtual slots 58 to 66 (overload groups in descending slot order), parameter names, static members, the size, 0x140, gaps named by their offset)
class NiNode : public NiAVObject
{
public:
    NiNode(unsigned int uiNumChildren);

    virtual ~NiNode();
    virtual void AttachChild(NiAVObject* pkChild, bool bFirstAvail);
    virtual void InsertChildAt(unsigned int i, NiAVObject* pkChild);
    virtual void DetachChild(NiAVObject* pkChild);
    virtual void DetachChild(NiAVObject* pkChild, NiPointer<NiAVObject>& aspAVObject);
    virtual void DetachChildAt(unsigned int i);
    virtual void DetachChildAt(unsigned int i, NiPointer<NiAVObject>& aspAVObject);
    virtual void SetAt(unsigned int i, NiAVObject* pkChild);
    virtual void SetAt(unsigned int i, NiAVObject* pkChild, NiPointer<NiAVObject>& aspAVObject);
    virtual void UpdateUpwardPass(NiUpdateData& arData);

    static const NiRTTI ms_RTTI;

    unsigned char unknown120[0x20];
};

// src: PDB 1.10.155 (base, the static member the function calls, the size, 0x1c0)
class BSFadeNode : public NiNode
{
public:
    static BSFadeNode* FindParentFadeNode(NiAVObject* apObject);

    unsigned char unknown140[0x80];
};

namespace BSSkin
{
    // src: PDB 1.10.155 (members)
    struct BoundTransform
    {
        NiBound Bound;          // 0
        NiTransform Transform;  // 10
    };

    // src: PDB 1.10.155 (members)
    class Instance : public NiObject
    {
    public:
        BSTArray<const NiAVObject*, BSTArrayHeapAllocator> BoneA;             // 10
        BSTArray<const NiTransform*, BSTArrayHeapAllocator> BoneTransA;       // 28
        NiPointer<BoneData> spBoneData;                                       // 40
        const NiAVObject* pRootParent;                                        // 48
        NiPoint3A* pScaleA;                                                   // 50
        BSSpinLock ProcessingBonesLock;                                       // 58
        NiTransform kPivotOriginOffset;                                       // 60
        void* pvBoneMatrices;                                                 // A0
        void* pvPrevBoneMatrices;                                             // A8
        unsigned int uiNumMatrices;                                           // B0
        unsigned int uiNumRegisters;                                          // B4
        unsigned int uiAllocatedSize;                                         // B8
        unsigned int uiFrameID;                                               // BC
    };

}

// src: PDB 1.10.155 (the aligned instance: bases, the constructor that reserves and constructs, the item access,
// the destructor and InitialSetup; the reserve parameter names are ours)
template <>
class BSTArray<BSSkin::BoundTransform, BSTAlignedHeapArrayAllocator<16>::Allocator> : public BSTAlignedHeapArrayAllocatorBase, public BSTArrayBase
{
public:
    BSTArray(unsigned int aiReserveSize, unsigned int aiInitialSize) { InitialSetup(aiReserveSize, aiInitialSize); }
    ~BSTArray()
    {
        if (QBuffer())
        {
            Deallocate();
            size = 0;
        }
    }

    BSSkin::BoundTransform& operator[](unsigned int auiIndex) { return static_cast<BSSkin::BoundTransform*>(QBuffer())[auiIndex]; }
    const BSSkin::BoundTransform& operator[](unsigned int auiIndex) const { return static_cast<const BSSkin::BoundTransform*>(QBuffer())[auiIndex]; }

private:
    bool InitialSetup(unsigned int aiReserveSize, unsigned int aiInitialSize);
};

namespace BSSkin
{
    // src: PDB 1.10.155 (base, the constructors, the item access, Set with its parameter names, the member at its offset, the size, 0x28)
    class BoneData : public NiObject
    {
    public:
        BoneData();
        BoneData(unsigned int auiSize) : DataA(auiSize, auiSize) {}


        void Set(unsigned int auiIndex, const NiBound& arBound, const NiTransform& arTrans);

        BSTArray<BoundTransform, BSTAlignedHeapArrayAllocator<16>::Allocator> DataA;  // 10
    };
}

extern BSFixedString DAT_1465422c0;  // CustomizationRemapNewBonesExtraDataKey (src: PDB 1.10.155; no map name)

// src: PDB 1.10.155 (base, members)
class NiBinaryExtraData : public NiExtraData
{
public:
    char* m_pcBinaryData;     // 18
    unsigned int m_uiSize;    // 20
};

namespace BSGraphics
{
    namespace Utility
    {
        // src: PDB 1.10.155 (members)
        struct CustomizationRemapBoneData
        {
            char kBoneName[128];               // 0
            BSSkin::BoundTransform kBoundTransform;  // 80
        };

        // src: PDB 1.10.155 (base, the method the function calls, the size, 0xc0)
        class BSExtendableSkinInstance : public BSSkin::Instance
        {
        public:
            void AppendBones(const BSTArray<const NiAVObject*, BSTArrayHeapAllocator>& aNewBones, const BSSkin::BoneData& aNewBoneData);
        };
    }
}

// Appends the bones named by a shape's customization remap extra data (when their names resolve under the
// shape's fade node, or its topmost ancestor without one) to the shape's skin instance, with their bounds and
// transforms; a shape without the extra data, or with a byte count the entry size does not divide, needs nothing.
namespace BSGraphics
{
    namespace Utility
    {
        bool ApplyExtraDataRemapBones(BSTriShape* apTriShape, bool& arBonesAdded)
        {
            unsigned int uiNewBones = 0;
            bool bResult = true;
            if (apTriShape->GetExtraData(DAT_1465422c0))
            {
                NiBinaryExtraData* pkExtraData = static_cast<NiBinaryExtraData*>(apTriShape->GetExtraData(DAT_1465422c0));
                if (pkExtraData)
                {
                    CustomizationRemapBoneData* pkBoneData = reinterpret_cast<CustomizationRemapBoneData*>(pkExtraData->m_pcBinaryData);
                    uiNewBones = pkExtraData->m_uiSize / sizeof(CustomizationRemapBoneData);
                    if (pkExtraData->m_uiSize % sizeof(CustomizationRemapBoneData) != 0)
                        uiNewBones = 0;
                    else if (uiNewBones != 0)
                    {
                        NiAVObject* pkRoot = BSFadeNode::FindParentFadeNode(apTriShape);
                        if (!pkRoot)
                        {
                            for (NiAVObject* pkParent = apTriShape->m_pkParent; pkParent; pkParent = pkParent->m_pkParent)
                                pkRoot = pkParent;
                        }

                        BSTArray<const NiAVObject*, BSTArrayHeapAllocator> kdstnewbones;
                        BSSkin::BoneData kdstnewbonedata(uiNewBones);

                        for (unsigned int uiBone = 0; uiBone < uiNewBones; ++uiBone)
                        {
                            NiAVObject* pkBone = pkRoot->GetObjectByName(BSFixedString(pkBoneData[uiBone].kBoneName));
                            if (pkBone)
                            {
                                kdstnewbones.Add(pkBone);
                                kdstnewbonedata.DataA[uiBone].Bound = pkBoneData[uiBone].kBoundTransform.Bound;
                                kdstnewbonedata.DataA[uiBone].Transform = pkBoneData[uiBone].kBoundTransform.Transform;
                            }
                            else
                                bResult = false;
                        }

                        if (bResult)
                        {
                            BSSkin::Instance* pkSkinInstance = apTriShape->spSkinInstance;
                            static_cast<BSExtendableSkinInstance*>(pkSkinInstance)->AppendBones(kdstnewbones, kdstnewbonedata);
                        }
                    }
                }
            }

            arBonesAdded = uiNewBones != 0;
            return bResult;
        }
    }
}
}   // namespace f4m_141d2b550
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIREFOBJECT_SPECIAL_MEMBERS")
