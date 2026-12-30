// src/f4staging/f4blk_1403c0000_c_f5_mbstarrayheap.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#include "f4_common.h"
#include "MemoryManager.h"
#include "NiExtraData.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include "BSSpinLock.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include "Setting.h"
#include <intrin.h>
#include <new>

// @f4 0x1403cc5c0
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
namespace f4m_1403cc5c0 {
#define BSTARRAYHEAP_SPECIAL_MEMBERS

// The lambda's call operator is defined below.
// src: PDB 1.10.155 (class, member, method, enumerator and template argument names, bases, virtual slots and
// layouts of the stand-in types; untouched ranges are gaps named by their offset)

class NiAVObject;
class NiNode;
class NiSwitchNode;
class BSFadeNode;
class BSMultiBoundNode;
class BSGeometry;
class NiTriStrips;
class BSTriShape;
class BSDynamicTriShape;
class BSSegmentedTriShape;
class BSSubIndexTriShape;
class NiGeometry;
class NiTriBasedGeom;
class NiTriShape;
class NiParticles;
class NiParticleSystem;
class BSLines;
class NiLight;
class bhkNiCollisionObject;
class bhkBlendCollisionObject;
class bhkRigidBody;
class bhkLimitedHingeConstraint;
class bhkNPCollisionObject;
class NiCloningProcess;
class NiStream;
class NiObjectGroup;
class NiControllerManager;
class PerformOpFunc;
class NiAlphaProperty;
class NiCullingProcess;
class NiRTTI;
class NiProperty;
class NiShadeProperty;
class BSShaderProperty;
class NiTimeController;
class NiExtraDataContainer;
class NiCamera;
class TESObjectCELL;
class TESWorldSpace;
struct LOADED_CELL_DATA;

namespace BSStringPool
{
    class Entry;
}

// src: PDB 1.10.155 (enumeration BSContainer::ForEachResult)
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
        SkipChildren = 2
    };
}

// src: PDB 1.10.155 (enumeration ENUM_LOD_MULT)
enum ENUM_LOD_MULT
{
    LOD_MULT_NONE = 0,
    LOD_MULT_OBJECTS = 1,
    LOD_MULT_ITEMS = 2,
    LOD_MULT_ACTORS = 3,
    LOD_MULT_TREES = 4,
    LOD_MULT_LANDSCAPE = 5,
    LOD_MULT_DISTANTLOD = 6,
    LOD_MULT_ACTOR_BODY_PART = 7,
    LOD_MULT_RENDEREDMENU = 8,
    LOD_MULT_INVISIBLE = 9,
    LOD_MULT_SKY_CELL = 10,
    LOD_MULT_TOTAL = 11
};

// src: PDB 1.10.155 (member, the constructors, the destructor, the assignments, the dereference, getPtr, Acquire
// and Release and their parameters)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(const NiPointer& arPtr) : m_pObject(arPtr.m_pObject) { m_pObject = Acquire(arPtr.m_pObject); }
    NiPointer(T* apObject) : m_pObject(apObject)
    {
        if (m_pObject) m_pObject->IncRefCount();
    }
    ~NiPointer() { Release(m_pObject); }

    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            T* pOldObject = m_pObject;
            m_pObject = Acquire(apObject);
            Release(pOldObject);
        }
        return *this;
    }

    NiPointer& operator=(const NiPointer& arPtr)
    {
        if (m_pObject != arPtr.m_pObject)
        {
            T* pOldObject = m_pObject;
            m_pObject = Acquire(arPtr.m_pObject);
            Release(pOldObject);
        }
        return *this;
    }

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
    T* getPtr() const { return m_pObject; }

protected:
    T* Acquire(T* apObject)
    {
        if (apObject) apObject->IncRefCount();
        return apObject;
    }

    void Release(T* apObject)
    {
        if (apObject) apObject->DecRefCount();
    }

    T* m_pObject;
};

// src: PDB 1.10.155 (member, the constructor with its parameter, the destructor)
class BSFixedString
{
public:
    BSFixedString(const char* apData);
    ~BSFixedString();

    BSStringPool::Entry* pData;
};

// src: PDB 1.10.155 (members, the destructor, GetSize, GetAt and its parameter)
template <class T, class TInterface>
class NiTArray
{
public:
    virtual ~NiTArray();

    unsigned int GetSize() const { return m_usSize; }
    const T& GetAt(unsigned int uiIndex) const { return m_pBase[uiIndex]; }

protected:
    T* m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
    unsigned short m_usESize;
    unsigned short m_usGrowBy;
};

template <class T>
class NiTNewInterface;

// src: PDB 1.10.155 (base)
template <class T>
class NiTObjectArray : public NiTArray<T, NiTNewInterface<T> >
{
};

// src: PDB 1.10.155 (base over the shared NiRefObject, virtual slots 2 to 39 with their parameters; the IsNode
// overload pair in descending slot order)
class NiObject : public NiRefObject
{
public:
    virtual ~NiObject();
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
    virtual bool RegisterStreamables(NiStream&);
    virtual void SaveBinary(NiStream&);
    virtual bool IsEqual(NiObject*);
    virtual void ProcessClone(NiCloningProcess&);
    virtual void PostLinkObject(NiStream&);
    virtual bool StreamCanSkip();
    virtual const NiRTTI* GetStreamableRTTI() const;
    virtual unsigned int GetBlockAllocationSize() const;
    virtual NiObjectGroup* GetGroup() const;
    virtual void SetGroup(NiObjectGroup*);
    virtual NiControllerManager* IsNiControllerManager();
};

// src: PDB 1.10.155 (members, GetExtraData and its parameter; the size, 0x28)
class NiObjectNET : public NiObject
{
public:
    virtual ~NiObjectNET();

    NiExtraData* GetExtraData(const BSFixedString& arName) const;

    // NiObjectNET::SetName(BSFixedString &&) (src: PDB 1.10.155): the shared map has no name at this address.
    void FUN_141b97820(BSFixedString&& arName);

    BSFixedString m_kName;
    NiPointer<NiTimeController> m_spControllers;
    NiExtraDataContainer* pExtra;
};


// src: PDB 1.10.155 (member, GetBit and SetBit and their parameters)
template <class T, class TOwner>
class NiTFlags
{
public:
    bool GetBit(T aMask) const { return (Flags & aMask) != 0; }
    void SetBit(bool abTF, T aMask)
    {
        if (abTF)
            Flags |= aMask;
        else
            Flags &= ~aMask;
    }

    T Flags;
};

// src: PDB 1.10.155 (members m_kCenter and m_fRadius; the size, 0x10)
class NiBound
{
public:
    NiPoint3 m_kCenter;
    float m_fRadius;
};

// src: PDB 1.10.155 (members, the default constructor; the size, 0x20)
class NiUpdateData
{
public:
    NiUpdateData(float aTime = 0.0f, unsigned int aFlags = 0)
        : fTime(aTime), pCamera(0), Flags(aFlags), RenderObjects(0), FadeNodeDepth(0)
    {
    }

    float fTime;
    unsigned char unknown004[4];
    NiCamera* pCamera;
    unsigned int Flags;
    unsigned int RenderObjects;
    unsigned int FadeNodeDepth;
    unsigned char unknown01c[4];
};

// src: PDB 1.10.155 (base, virtual slots 40 to 57 with their parameters, members m_pkParent, m_kWorldBound and
// m_uFlags, Update and its parameter; the size, 0x120)
class NiAVObject : public NiObjectNET
{
public:
    // src: PC_PDB_2019 0x140042a00
    static void* operator new(unsigned __int64 blocksize)
    {
        return MemoryManager::Instance().Allocate(blocksize, 16, true);
    }

    virtual ~NiAVObject();
    virtual void UpdateControllers(NiUpdateData&);
    virtual void PerformOp(PerformOpFunc&);
    virtual void AttachProperty(NiAlphaProperty*);
    virtual void SetMaterialNeedsUpdate(bool);
    virtual void SetDefaultMaterialNeedsUpdateFlag(bool);
    virtual void SetAppCulled(bool);
    virtual NiAVObject* GetObjectByName(const BSFixedString&);
    virtual void SetSelectiveUpdateFlags(bool&, bool, bool&);
    virtual void UpdateDownwardPass(NiUpdateData&, unsigned int);
    virtual void UpdateSelectedDownwardPass(NiUpdateData&, unsigned int);
    virtual void UpdateRigidDownwardPass(NiUpdateData&, unsigned int);
    virtual void UpdateWorldBound();
    virtual void UpdateWorldData(NiUpdateData*);
    virtual void UpdateTransformAndBounds(NiUpdateData&);
    virtual void UpdateTransforms(NiUpdateData&);
    virtual void PreAttachUpdate(NiNode*, NiUpdateData&);
    virtual void PostAttachUpdate();
    virtual void OnVisible(NiCullingProcess&);

    void Update(NiUpdateData& arUpdateData);

    NiNode* m_pkParent;
    unsigned char unknown030[0x80];
    NiBound m_kWorldBound;
    unsigned char unknown0c0[0x48];
    NiTFlags<unsigned __int64, NiAVObject> m_uFlags;
    unsigned char unknown110[0x10];
};

// src: PDB 1.10.155 (base, virtual slots 58 to 66 with their parameters (overload pairs in descending slot
// order); the size, 0x140)
class NiNode : public NiAVObject
{
public:
    virtual ~NiNode();
    virtual void AttachChild(NiAVObject*, bool);
    virtual void InsertChildAt(unsigned int, NiAVObject*);
    virtual void DetachChild(NiAVObject*);
    virtual void DetachChild(NiAVObject*, NiPointer<NiAVObject>&);
    virtual void DetachChildAt(unsigned int);
    virtual void DetachChildAt(unsigned int, NiPointer<NiAVObject>&);
    virtual void SetAt(unsigned int, NiAVObject*);
    virtual void SetAt(unsigned int, NiAVObject*, NiPointer<NiAVObject>&);
    virtual void UpdateUpwardPass(NiUpdateData&);

    NiTObjectArray<NiPointer<NiAVObject> > m_kChildren;
    unsigned char unknown138[0x8];
};

// src: PDB 1.10.155 (base over the shared NiRefObject, AttachAlwaysRenderChild and its parameter; the size, 0xc8)
class BSPortalGraph : public NiRefObject
{
public:
    virtual ~BSPortalGraph();

    void AttachAlwaysRenderChild(NiAVObject* pkChild);

private:
    unsigned char unknown010[0xb8];
};

// src: PDB 1.10.155 (base, the constructor, SetLODMultType and its parameter, members fCurrentFade,
// fCurrentDecalFade and fPreviousMaxA; the size, 0x1c0)
class BSFadeNode : public NiNode
{
public:
    BSFadeNode();
    void SetLODMultType(ENUM_LOD_MULT aeType);

    unsigned char unknown140[0x60];
    float fCurrentFade;
    float fCurrentDecalFade;
    unsigned char unknown1a8[0xc];
    float fPreviousMaxA;
    float fCurrentShaderLODLevel;
    float fPreviousShaderLODLevel;
};

// src: PDB 1.10.155 (base, the constructor, members fLeafAmplitudeRefr and fLeafFrequency; the size, 0x1e0)
class BSLeafAnimNode : public BSFadeNode
{
public:
    BSLeafAnimNode();

    float fSqrDistanceToCamera;
    float fLeafAmplitudeRefr;
    float fLeafFrequency;
    float fRunningTime;
    float fPreviousTimer;
    unsigned char unknown1d4[0xc];
};

// src: PDB 1.10.155 (base, virtual slots 40 and 41)
class NiProperty : public NiObjectNET
{
public:
    virtual ~NiProperty();
    virtual int Type() const;
    virtual void Update(NiUpdateData&);
};

// src: PDB 1.10.155 (base)
class NiShadeProperty : public NiProperty
{
public:
    virtual ~NiShadeProperty();
    virtual bool SetupGeometry(BSGeometry*);
};

// src: PDB 1.10.155 (base, the nested enumeration EShaderPropertyFlag with its enumerator, member ulFlags,
// GetFlag and its parameter; the size, 0x70)
class BSShaderProperty : public NiShadeProperty
{
public:
    enum EShaderPropertyFlag
    {
        BSSP_FLAG_TREE_ANIM = 0x3d
    };

    bool GetFlag(unsigned int auiFlag) const { return (ulFlags & (1ULL << auiFlag)) != 0; }

    float fAlpha;
    int iLastRenderPassState;
    unsigned __int64 ulFlags;
    unsigned char unknown038[0x38];
};

// src: PDB 1.10.155 (base, members kModelBound and spProperties, QShaderProperty; the size, 0x160)
class BSGeometry : public NiAVObject
{
public:
    BSShaderProperty* QShaderProperty() const { return static_cast<BSShaderProperty*>(spProperties[1].getPtr()); }

    NiBound kModelBound;
    NiPointer<NiProperty> spProperties[2];
    unsigned char unknown140[0x20];
};

// src: PDB 1.10.155 (base, member fExtraLeafAnimDatas, the static member TagS, QLeafAnimParams and its
// parameters; the size, 0xb0)
class BSPackedCombinedGeomDataExtra : public NiExtraData
{
public:
    void QLeafAnimParams(float& arfRefAmplitude, float& arfFrequency) const
    {
        arfRefAmplitude = fExtraLeafAnimDatas[0];
        arfFrequency = fExtraLeafAnimDatas[1];
    }

    static const BSFixedString TagS;

    unsigned char unknown018[0x88];
    float fExtraLeafAnimDatas[2];
    bool bOwnShapeData;
    unsigned char unknown0a9[0x7];
};

// src: PDB 1.10.155 (class template BSTArray over the kit's allocator and base; the member template Add)
template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    template <class TItem>
    unsigned int Add(TItem aItem);
};

// src: PC_PDB_2019 0x1403cd3c0
template <class T, class TAllocator>
template <class TItem>
unsigned int BSTArray<T, TAllocator>::Add(TItem aItem)
{
    unsigned int uiIndex = AddUninitialized(BSTArrayAllocatorFunctor<TAllocator>(this), this->QAllocSize(), sizeof(T));
    if (uiIndex != (unsigned int)-1)
    {
        TItem aItemCopy(aItem);
        new (static_cast<T*>(this->QBuffer()) + uiIndex) T(aItemCopy);
    }
    return uiIndex;
}

// src: PDB 1.10.155 (class BGSCombinedCellGeometryDB and its nested DBTraits with ArgsType)
class BGSCombinedCellGeometryDB
{
public:
    class Data;

    struct DBTraits
    {
        struct ArgsType;
    };
};

namespace BSResource
{
    template <class TDBTraits>
    class EntryDB;

    // src: PDB 1.10.155 (class template EntryDBTraits with its nested CArgs)
    template <class TDBTraits, class TDB>
    struct EntryDBTraits
    {
        struct CArgs
        {
        };
    };

    // src: PDB 1.10.155 (class template Entry: the member Data; the size, 0x30)
    template <class TObject, class TArgs>
    class Entry
    {
    public:
        unsigned char unknown000[0x20];
        TObject Data;
        unsigned char unknown028[0x8];
    };

    // src: PDB 1.10.155 (class template RHandleType: the member pEntry and the dereferences)
    template <class TEntry, class TEntryDB>
    class RHandleType
    {
    public:
        TEntry* operator->() const { return pEntry; }

        TEntry* pEntry;
    };
}

// src: PDB 1.10.155 (members PreCombinedA, hCombinedGeometry and spPortalGraph; the size, 0x218)
struct LOADED_CELL_DATA
{
    unsigned char unknown000[0xc0];
    BSTArray<NiPointer<NiNode>, BSTArrayHeapAllocator> PreCombinedA;  // c0
    unsigned char unknown0d8[0xb0];
    BSResource::RHandleType<
        BSResource::Entry<BGSCombinedCellGeometryDB::Data *,
                          BSResource::EntryDBTraits<BGSCombinedCellGeometryDB::DBTraits,
                                                    BSResource::EntryDB<BGSCombinedCellGeometryDB::DBTraits> >::CArgs>,
        BSResource::EntryDB<BGSCombinedCellGeometryDB::DBTraits> >
        hCombinedGeometry;  // 188
    unsigned char unknown190[0x28];
    NiPointer<BSPortalGraph> spPortalGraph;  // 1b8
    unsigned char unknown1c0[0x58];
};

// src: PDB 1.10.155 (base, the size, 0x10)
class TESFullName : public BaseFormComponent
{
public:
    virtual ~TESFullName();

private:
    unsigned char unknown008[0x8];
};

// src: PDB 1.10.155 (bases, members sCellFlags, pWorldSpace and pLoadedData; the size, 0xf0)
class TESObjectCELL : public TESForm, public TESFullName
{
public:
    BSSpinLock GrassCreateLock;
    BSSpinLock GrassTaskLock;
    unsigned short sCellFlags;
    unsigned char unknown042[0x86];
    TESWorldSpace* pWorldSpace;
    LOADED_CELL_DATA* pLoadedData;
    unsigned char unknown0d8[0x18];
};

// src: PDB 1.10.155 (base, the size, 0x10)
class TESTexture
{
public:
    virtual ~TESTexture();

private:
    unsigned char unknown008[0x8];
};

// src: PDB 1.10.155 (bases, member spPortalGraph, GetPortalGraph; the size, 0x2d0)
class TESWorldSpace : public TESForm, public TESFullName, public TESTexture
{
public:
    BSPortalGraph* GetPortalGraph();

private:
    unsigned char unknown040[0x120];
    NiPointer<BSPortalGraph> spPortalGraph;
    unsigned char unknown168[0x168];
};

// src: PC_PDB_2019 0x1400431d0
int BSsprintf(char* apBuffer, unsigned __int64 auiSize, const char* apFormat, ...);

// src: PC_PDB_2019 0x1401cfac0 (ConfigureFadeNodeRange and its parameters)
void ConfigureFadeNodeRange(BSFadeNode& arNode, float afDistance, bool abUnknown);

// src: PC_PDB_2019: the INI preference setting uGridsToLoad
extern SettingT<INIPrefSettingCollection> uGridsToLoad;

// BSPackedCombinedGeomDataExtra::TagS (src: PDB 1.10.155), a .data string the shared map does not name
extern BSFixedString DAT_146723180;

// The lambda of this function, written out as the closure the compiler generates (its captures and its call
// operator), because the checker binds only placeholders.
// src: PDB 1.10.155 (class TESObjectCELL::BuildCollectedObjectsForRefs::__l136::<lambda_d9f67374fabd858d6f53c7d65ae3d1a3>::()::__l214::<lambda_0693e0c7bda52bb46ecfc4de6ec55248>: its captures in their order)
class lambda_0693e0c7bda52bb46ecfc4de6ec55248
{
public:
    TESObjectCELL* const& __this;
    unsigned int& auiKey;
    unsigned int& uichild;
    NiPointer<BSFadeNode>& ptoproot;
    NiNode*& apAttach;

    BSContainer::ForEachResult operator()(NiAVObject* apObj) const;
};

// src: PDB 1.10.155 0x1403cc5c0
BSContainer::ForEachResult lambda_0693e0c7bda52bb46ecfc4de6ec55248::operator()(NiAVObject* apObj) const
{
    BSGeometry* pGeometry = apObj->IsGeometry();
    BSShaderProperty* pShaderProperty = pGeometry ? pGeometry->QShaderProperty() : 0;  // Q14: the geometry's shader property, or null when there is no geometry, kept for the bytes (the PDB lists no such local); 840 B with it (exact), 838 B without (757 B differ)
    NiPointer<BSFadeNode> spFadeNode;
    if (pShaderProperty &&
        (pShaderProperty->ulFlags & (1ULL << BSShaderProperty::BSSP_FLAG_TREE_ANIM)) > 0)
    {
        spFadeNode = new BSLeafAnimNode;
        float leafAnimParams[2] = { 0.0f, 0.0f };
        if (BSPackedCombinedGeomDataExtra* pExtraData =
                static_cast<BSPackedCombinedGeomDataExtra*>(pGeometry->GetExtraData(DAT_146723180)))
            pExtraData->QLeafAnimParams(leafAnimParams[0], leafAnimParams[1]);
        static_cast<BSLeafAnimNode*>(spFadeNode.getPtr())->fLeafAmplitudeRefr = leafAnimParams[0];
        static_cast<BSLeafAnimNode*>(spFadeNode.getPtr())->fLeafFrequency = leafAnimParams[1];
    }
    else
    {
        spFadeNode = new BSFadeNode;
    }

    char pname[260];
    BSsprintf(pname, sizeof(pname), "%08X_%08X_OC_%u", __this->iFormID & 0xffffff, auiKey, uichild++);
    spFadeNode->FUN_141b97820(BSFixedString(pname));
    spFadeNode->AttachChild(apObj, true);
    spFadeNode->m_uFlags.SetBit(ptoproot->m_uFlags.GetBit(0x1000), 0x1000);
    NiUpdateData ud;
    spFadeNode->Update(ud);
    if (spFadeNode->m_kWorldBound.m_fRadius > 2048.0f)
        spFadeNode->SetLODMultType(LOD_MULT_DISTANTLOD);
    ConfigureFadeNodeRange(*spFadeNode.getPtr(), static_cast<float>(uGridsToLoad.uValue.u), false);
    if (apAttach)
    {
        apAttach->AttachChild(spFadeNode.getPtr(), true);
    }
    else
    {
        BSPortalGraph* apPortalGraph = __this->pLoadedData && __this->pLoadedData->spPortalGraph
                                           ? __this->pLoadedData->spPortalGraph.getPtr()
                                           : !(__this->sCellFlags & 1) && __this->pWorldSpace
                                                 ? __this->pWorldSpace->GetPortalGraph()
                                                 : 0;
        apPortalGraph->AttachAlwaysRenderChild(spFadeNode.getPtr());
    }
    __this->pLoadedData->PreCombinedA.Add(spFadeNode);
    return BSContainer::Continue;
}
}   // namespace f4m_1403cc5c0
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
