#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSTArray.h"
#include "NiObject.h"
#include "NiRefObject.h"
#include "NiBound.h"
#include "NiObjectNET.h"
#include "NiPointer.h"
#include "shared/NiTNewInterface.h"
#include "shared/BSTArrayConstIterator.h"
#include "shared/BSTArrayIterator.h"

// src: PC_PDB_2019 0x140175840 (function name, parameters and the locals)
// src: PDB 1.10.155 (namespace, class, struct, member, method and template argument names of the stand-in types;
// untouched ranges are gaps named by their offset)

class NiCollisionObject;
class NiTimeController;
class TESObjectREFR;
class TESRace;
class bhkWorld;

// src: PDB 1.10.155 (class, struct, member, method, parameter and enumeration names, bases, layouts, virtual slots
// and template arguments of the stand-in types; bytes with no
// member names are gaps named by their offset)
class BSDynamicTriShape;
class BSFadeNode;
class BSGeometry;
class BSLines;
class BSMultiBoundNode;
class BSSegmentedTriShape;
class BSSubIndexTriShape;
class BSTriShape;
class NiAVObject;
class NiAlphaProperty;
class NiCloningProcess;
class NiControllerManager;
class NiCullingProcess;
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
class NiUpdateData;
class PerformOpFunc;
class bhkBlendCollisionObject;   // no PDB type record: the class key is not known
class bhkLimitedHingeConstraint;   // no PDB type record: the class key is not known
class bhkNPCollisionObject;
class bhkNiCollisionObject;   // no PDB type record: the class key is not known
class bhkRigidBody;   // no PDB type record: the class key is not known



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

    unsigned char unknown028[0xf8];
};

// src: PDB 1.10.155 (the class template, from its instance NiTArray<NiPointer<NiAVObject>, NiTNewInterface<NiPointer<NiAVObject> > > (the parameter names are ours), the destructor, the constructors, the copy assignment, parameter names, the size, 0x18, gaps named by their offset)
template <class T, class TAllocator>
class NiTArray
{
public:
    NiTArray(const NiTArray<T, TAllocator>&);
    NiTArray(unsigned int uiMaxSize, unsigned int uiGrowBy);
    NiTArray<T, TAllocator>& operator=(const NiTArray<T, TAllocator>&);

    virtual ~NiTArray();

    unsigned int GetEffectiveSize() const { return m_usESize; }

    T* m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
    unsigned short m_usESize;
    unsigned short m_usGrowBy;
};

// src: PDB 1.10.155 (the class template, from its instance NiTObjectArray<NiPointer<NiAVObject> > (the parameter names are ours), base, the constructor, parameter names, the size, 0x18)
template <class T>
class NiTObjectArray : public NiTArray<T, NiTNewInterface<T> >
{
public:
    NiTObjectArray(unsigned int uiMaxSize, unsigned int uiGrowBy);
};

// src: PDB 1.10.155 (base, the destructor, the constructor, virtual slots 58 to 66 (overload groups in descending slot order), methods GetChildCount, parameter names, the members used, at their offsets, static members, the size, 0x140, gaps named by their offset)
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

    unsigned int GetChildCount() const { return m_kChildren.GetEffectiveSize(); }

    static const NiRTTI ms_RTTI;

    NiTObjectArray<NiPointer<NiAVObject> > m_kChildren;
    unsigned char unknown138[0x8];
};


// src: PDB 1.10.155 (class BSTArray over the kit's allocator and base: the constructor, the destructor, begin, end,
// operator[] and Clear with its parameter)
template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    BSTArray() {}
    ~BSTArray() { Clear(true); }

    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->QBuffer())); }
    BSTArrayConstIterator<T> begin() const { return BSTArrayConstIterator<T>(size == 0 ? 0 : this->QBuffer()); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->QBuffer()) + size); }
    BSTArrayConstIterator<T> end() const { return BSTArrayConstIterator<T>(size == 0 ? 0 : this->QBuffer() + size); }

    T& operator[](unsigned int auiIndex) { return this->QBuffer()[auiIndex]; }

    void Clear(bool abFreeMemory)
    {
        T* pElement = static_cast<T*>(this->QBuffer());
        if (pElement)
        {
            const unsigned int uiCount = size;
            for (unsigned int uiElement = 0; uiElement < uiCount; ++uiElement)
            {
                pElement->~T();
                ++pElement;
            }
            if (abFreeMemory) this->Deallocate();
            size = 0;
        }
    }
};

namespace BSAttachTechniques
{
    class BSAttachTechnique;

    // src: PDB 1.10.155 (base, the destructor, the constructor, virtual slot 1, the accessing member SetAttaching
    // with its parameter, members at their offsets, the size, 0x20)
    struct AttachTechniqueInput
    {
        AttachTechniqueInput();

        virtual ~AttachTechniqueInput();
        virtual void Clear();

        void SetAttaching(NiAVObject* apAttaching) { spAttaching = NiPointer<NiAVObject>(apAttaching); }
        const NiPointer<NiAVObject>& QAttaching() const;

        NiPointer<NiNode> spRoot;
        NiPointer<NiAVObject> spAttaching;
        unsigned int uiAttachPoint;
    };
}

// src: PDB 1.10.155 (base, the constructor, virtual slot 1, members at their offsets, the size, 0x48)
struct RefAttachTechniqueInput : public BSAttachTechniques::AttachTechniqueInput
{
    RefAttachTechniqueInput();

    virtual void Clear();

    TESObjectREFR* pObject;
    TESRace* pRace;
    bhkWorld* pHavokWorld;
    unsigned int uiCollisionGroup;
    BSFixedString TechniqueSuffix;
};

namespace BGSAttachTechniquesUtil
{
    // src: PDB 1.10.155 (the destructor, virtual slot 1, the size, 0x8)
    struct ProcessTechniquesFunctor
    {
        virtual ~ProcessTechniquesFunctor() {}
        virtual bool operator()(const RefAttachTechniqueInput&, BSAttachTechniques::BSAttachTechnique*) = 0;
    };

    // src: PDB 1.10.155 (base, the destructor, the override, the size, 0x8)
    struct DetachTechniquesFunctor : public ProcessTechniquesFunctor
    {
        virtual ~DetachTechniquesFunctor() {}
        virtual bool operator()(const RefAttachTechniqueInput& arData, BSAttachTechniques::BSAttachTechnique* apTechnique);
    };

    // src: PC_PDB_2019 0x140171780
    bool ProcessAttachTechniques(RefAttachTechniqueInput& arData, ProcessTechniquesFunctor& arFunctor);
}

namespace BGSMultiTechniqueAttach   // the PDB's BGSMultiTechniqueAttach is a class: this namespace scope only names the nested types (decorated names are the same)
{
    // src: PDB 1.10.155 (the destructor, virtual slot 1, the size, 0x8)
    class ActionPolicy
    {
    public:
        virtual ~ActionPolicy();
        virtual bool Process(BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator>*& arpAttachObjsA, RefAttachTechniqueInput& arData) = 0;
    };

    // src: PDB 1.10.155 (base, the size, 0x8)
    class DetachPolicy : public ActionPolicy
    {
    public:
        virtual bool Process(BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator>*& arpAttachObjsA, RefAttachTechniqueInput& arData);
    };
}

// src: PC_PDB_2019 0x140175840
bool BGSMultiTechniqueAttach::DetachPolicy::Process(BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator>*& arpAttachObjsA, RefAttachTechniqueInput& arData)
{
    NiPointer<NiNode> spNode = arData.spAttaching->IsNode();
    for (NiPointer<NiAVObject>& rpAttachObj : *arpAttachObjsA)
    {
        arData.SetAttaching(rpAttachObj);
        BGSAttachTechniquesUtil::DetachTechniquesFunctor detachFunctor;
        BGSAttachTechniquesUtil::ProcessAttachTechniques(arData, detachFunctor);
        spNode->AttachChild(rpAttachObj, true);
    }
    arData.SetAttaching(spNode);
    bool bSuccess = arData.spAttaching->IsNode()->GetChildCount() == arpAttachObjsA->size;
    arpAttachObjsA->Clear(true);
    return bSuccess;
}
