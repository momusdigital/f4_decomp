// Functions of gamebryo/corelibs/nimain/NiNode in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include "BSFixedString.h"
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include "NiExtraData.h"
#include "NiObject.h"
#include "Setting.h"
#include "NiRefObject.h"
#include "NiPointer.h"
#include "shared/NiTNewInterface.h"
#include "NiBound.h"
#include "NiObjectNET.h"
#include "shared/BSTAtomicValue.h"
#include "types/NiCloningProcess.h"
#include "types/BSDynamicTriShape.h"
#include "types/BSFadeNode.h"
#include "types/BSGeometry.h"
#include "types/BSLines.h"
#include "types/BSMultiBoundNode.h"
#include "types/BSSegmentedTriShape.h"
#include "types/BSSubIndexTriShape.h"
#include "types/BSTriShape.h"
#include "types/NiAlphaProperty.h"
#include "types/NiControllerManager.h"
#include "types/NiCullingProcess.h"
#include "types/NiGeometry.h"
#include "types/NiObjectGroup.h"
#include "types/NiParticleSystem.h"
#include "types/NiParticles.h"
#include "types/NiRTTI.h"
#include "types/NiStream.h"
#include "types/NiSwitchNode.h"
#include "types/NiTriBasedGeom.h"
#include "types/NiTriShape.h"
#include "types/NiTriStrips.h"
#include "types/NiUpdateData.h"
#include "types/bhkNPCollisionObject.h"

// @f4 0x141b983c0  gamebryo/corelibs/nimain/NiNode.cpp:841
namespace ns_NiNode_CreateClone {
// src: PC_PDB_2019 0x141b983c0

// Files the allocations of a scope under one memory context.
struct MemoryContextScope {
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }

    uint32_t uiPrevious;
};


class NiAVObject {
protected:
    NiAVObject();
public:
    virtual ~NiAVObject();
    static void* operator new(size_t auiSize) { return MemoryManager::Instance().Allocate(auiSize, 0x10, true); }
    static void operator delete(void* apMem) { MemoryManager::Instance().Deallocate(apMem, true); }

    unsigned char unknown8[0x120 - 8];
};

template <class T>
class NiTArray {
public:
    NiTArray(unsigned int uiMaxSize = 0, unsigned int uiGrowBy = 1)
    {
        m_usMaxSize = (unsigned short)uiMaxSize;
        m_usGrowBy = (unsigned short)uiGrowBy;
        m_usSize = 0;
        m_usESize = 0;
        m_pBase = 0;
    }
    virtual ~NiTArray();

    T* m_pBase;                     // 0x08
    unsigned short m_usMaxSize;     // 0x10
    unsigned short m_usSize;        // 0x12
    unsigned short m_usESize;       // 0x14
    unsigned short m_usGrowBy;      // 0x16
};

template <class T>
class NiTObjectArray : public NiTArray<T> {
public:
    NiTObjectArray(unsigned int uiMaxSize = 0, unsigned int uiGrowBy = 1) : NiTArray<T>(uiMaxSize, uiGrowBy) {}
    virtual ~NiTObjectArray();
};


class NiNode : public NiAVObject {
public:
    NiNode() : DirtyState(0), fMeshLODFadeAmount(0.0f) {}
    virtual ~NiNode();
    virtual NiObject* CreateClone(NiCloningProcess& kCloning);
    void CopyMembers(NiNode* pDest, NiCloningProcess& kCloning);

    NiTObjectArray<NiPointer<NiAVObject> > m_kChildren;   // 0x120
    unsigned int DirtyState;                              // 0x138
    float fMeshLODFadeAmount;                             // 0x13c
};

NiObject* NiNode::CreateClone(NiCloningProcess& kCloning)
{
    MemoryContextScope Context(0x3b);
    NiNode* pClone = new NiNode;
    CopyMembers(pClone, kCloning);
    return reinterpret_cast<NiObject*>(pClone);
}
}   // namespace ns_NiNode_CreateClone

// @f4 0x141b98840  gamebryo/corelibs/nimain/NiNode.cpp:899
namespace ns_NiNode_CreateObject {
class MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;  // the MemoryManager singleton
extern unsigned int MemoryManager_Instance_uiinitFence;   // its initialisation state (2 = ready)

class MemoryManager
{
public:
    __forceinline static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState((char*)&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Instance_cbuffer;
    }
    void* Allocate(size_t auiSize, unsigned int auiAlignment, bool abAligned);

protected:
    static void UpdateInitState(char* apManager, unsigned int* apState);
};

// Files the thread's allocations under one memory context until the scope ends.
struct ScopedMemoryContext
{
    explicit ScopedMemoryContext(uint32_t auiContext)
    {
        uiPrevious = etMemContextS;
        etMemContextS = auiContext;
    }
    ~ScopedMemoryContext() { etMemContextS = uiPrevious; }

    uint32_t uiPrevious;
};

class NiAVObject : public NiObject
{
public:
    void* operator new(size_t stSize) { return MemoryManager::GetSingleton().Allocate(stSize, 16, true); }
protected:
    NiAVObject();
    char m_kAVObjectData[0x120 - 0x10];
};


template <class T> class NiTArray
{
public:
    NiTArray(unsigned int uiMaxSize = 0, unsigned int uiGrowBy = 1)
    {
        m_usMaxSize = (unsigned short)uiMaxSize;
        m_usGrowBy = (unsigned short)uiGrowBy;
        m_usSize = 0;
        m_usESize = 0;
        m_pBase = 0;
    }
    virtual ~NiTArray();

    T* m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
    unsigned short m_usESize;
    unsigned short m_usGrowBy;
};

template <class T> class NiTObjectArray : public NiTArray<T>
{
public:
    NiTObjectArray(unsigned int uiMaxSize = 0, unsigned int uiGrowBy = 1) : NiTArray<T>(uiMaxSize, uiGrowBy) {}
    virtual ~NiTObjectArray();
};

class NiNode : public NiAVObject
{
public:
    NiNode(unsigned int uiNumChildren = 0) : m_kChildren(uiNumChildren), DirtyState(0), fMeshLODFadeAmount(0.0f) {}
    virtual ~NiNode();
    static NiObject* CreateObject();

    NiTObjectArray<NiPointer<NiAVObject> > m_kChildren;
    unsigned int DirtyState;
    float fMeshLODFadeAmount;
};

// src: PC_PDB_2019 0x141b98840
NiObject* NiNode::CreateObject()
{
    ScopedMemoryContext kContext(0x3b);
    return new NiNode;
}
}   // namespace ns_NiNode_CreateObject

// @f4 0x141b98a10  gamebryo/corelibs/nimain/NiNode.cpp:50
namespace ns_NiNode_AttachChild {
class NiNode;
class NiAVObject : public NiRefObject {
public:
    void AttachParent(NiNode* pkParent);
};



template <class T, class TAlloc>
class NiTArray {
public:
    virtual ~NiTArray();
    unsigned int AddFirstEmpty(const T& element)
    {
        if (!element)
            return 0xFFFFFFFFu;
        for (unsigned short i = 0; i < m_usSize; i++) {
            if (!m_pBase[i]) {
                m_pBase[i] = element;
                m_usESize++;
                return i;
            }
        }
        return Add(element);
    }
    void SetSize(unsigned int uiMaxSize);
    void SetAt(unsigned int uiIndex, const T& element)
    {
        static const T kNull = 0;
        if (uiIndex >= m_usSize) {
            m_usSize = (unsigned short)(uiIndex + 1);
            if (element != kNull)
                m_usESize++;
        } else {
            if (element != kNull) {
                if (m_pBase[uiIndex] == kNull)
                    m_usESize++;
            } else {
                if (m_pBase[uiIndex] != kNull)
                    m_usESize--;
            }
        }
        m_pBase[uiIndex] = element;
    }
    unsigned int Add(const T& element)
    {
        unsigned int uiIndex = m_usSize;
        if (uiIndex >= m_usMaxSize)
            SetSize(uiIndex + m_usGrowBy);
        SetAt(uiIndex, element);
        return uiIndex;
    }
    T* m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
    unsigned short m_usESize;
    unsigned short m_usGrowBy;
};

class NiTimeController;
class NiCollisionObject;
class NiNode : public NiAVObject {
public:
    virtual void AttachChild(NiAVObject* pkChild, bool bFirstAvail);
    unsigned __int64 objectName;
    NiTimeController* extraData;
    unsigned __int64 controllers;
    NiNode* parent;
    float localTransform[16];
    float worldTransform[16];
    float worldBound[4];
    float previousTransform[16];
    NiCollisionObject* collisionObject;
    unsigned __int64 flags;
    unsigned __int64 userData;
    float fadeAmount;
    unsigned char multiplyType, fadingLevel, currentLOD, previousLOD;
    NiTArray<NiPointer<NiAVObject>, NiTNewInterface<NiPointer<NiAVObject> > > m_kChildren;
};

// src: PC_PDB_2019 0x141b98a10
void NiNode::AttachChild(NiAVObject* pkChild, bool bFirstAvail)
{
    if (!pkChild)
        return;
    pkChild->IncRefCount();
    pkChild->AttachParent(this);
    if (bFirstAvail)
        m_kChildren.AddFirstEmpty(pkChild);
    else
        m_kChildren.Add(pkChild);
    pkChild->DecRefCount();
}
}   // namespace ns_NiNode_AttachChild

// @f4 0x141b98cf0  gamebryo/corelibs/nimain/NiNode.cpp:125
namespace ns_NiNode_DetachChildAt_NiPointer {
// src: PC_PDB_2019 0x141b98cf0 (function name, parameter names)
// src: PDB 1.10.155 (class, struct, member, method, parameter and enumeration names, bases, layouts, virtual slots
// and template arguments of the stand-in types; template parameter names (T0, TInterface) are ours; untouched ranges
// are gaps named by their offset)
class NiAVObject;
class NiLight;
class NiNode;
class PerformOpFunc;
class bhkBlendCollisionObject;   // no PDB type record: the class key is not known
class bhkLimitedHingeConstraint;   // no PDB type record: the class key is not known
class bhkNiCollisionObject;   // no PDB type record: the class key is not known
class bhkRigidBody;   // no PDB type record: the class key is not known



// src: PDB 1.10.155 (base, the destructor, the constructor, virtual slots 40 to 57 (overload groups in descending slot order), parameter names, DetachParent, SetScenegraphChange, the friend declaration for NiNode, static members, the size, 0x120, gaps named by their offset)
class NiAVObject : public NiObjectNET
{
protected:
    NiAVObject();

    friend class NiNode;
    void DetachParent();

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

    void SetScenegraphChange();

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

// src: PDB 1.10.155 (the class template, from its instance NiTArray<NiPointer<NiAVObject>, NiTNewInterface<NiPointer<NiAVObject> > > (the template parameter names T0 and TInterface are ours), the destructor, the constructors, the copy assignment, GetSize, GetAt and RemoveAt with their bodies and the parameter name uiIndex, the members at their offsets, the size, 0x18)
template <class T0, class TInterface>
class NiTArray
{
public:
    NiTArray(const NiTArray<T0, TInterface>&);
    NiTArray(unsigned int uiMaxSize, unsigned int uiGrowBy);
    NiTArray<T0, TInterface>& operator=(const NiTArray<T0, TInterface>&);

    virtual ~NiTArray();

    unsigned int GetSize() const { return m_usSize; }
    const T0& GetAt(unsigned int uiIndex) const { return m_pBase[uiIndex]; }
    // src: PC_PDB_2019 0x141b9a390 (RemoveAt's body EQUAL there; defined in the class as the header defines it, called out of line here)
    T0 RemoveAt(unsigned int uiIndex)
    {
        if (uiIndex >= m_usSize)
            return T0();
        T0 spRemoved = m_pBase[uiIndex];
        m_pBase[uiIndex] = 0;
        if (spRemoved)
            --m_usESize;
        // Q14: the last-slot test compares through an unsigned short, kept for the bytes at the body's own game copy (the PDB lists no such shaping; the plain m_usSize - 1, uiIndex + 1 == m_usSize, the reversed comparison and an unsigned literal each make the body DIFFER there)
        if (uiIndex == static_cast<unsigned short>(m_usSize - 1))
            --m_usSize;
        return spRemoved;
    }

    T0* m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
    unsigned short m_usESize;
    unsigned short m_usGrowBy;
};

// src: PDB 1.10.155 (the class template, from its instance NiTObjectArray<NiPointer<NiAVObject> > (the template parameter name T0 is ours), base, the constructor, parameter names, the size, 0x18)
template <class T0>
class NiTObjectArray : public NiTArray<T0, NiTNewInterface<T0> >
{
public:
    NiTObjectArray(unsigned int uiMaxSize, unsigned int uiGrowBy);
};


// src: PDB 1.10.155 (base, the destructor, the constructor, virtual slots 58 to 66 (overload groups in descending slot order), parameter names, members at their offsets, static members, the size, 0x140)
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

    NiTObjectArray<NiPointer<NiAVObject> > m_kChildren;
    BSTAtomicValue<unsigned int> DirtyState;
    float fMeshLODFadeAmount;
};

void NiNode::DetachChildAt(unsigned int i, NiPointer<NiAVObject>& aspAVObject)
{
    if (i < m_kChildren.GetSize())
    {
        NiPointer<NiAVObject> spobject = m_kChildren.GetAt(i);
        if (spobject)
        {
            spobject->DetachParent();
            m_kChildren.RemoveAt(i);
            SetScenegraphChange();
        }
        aspAVObject = spobject;
    }
    else
    {
        aspAVObject = 0;
    }
}
}   // namespace ns_NiNode_DetachChildAt_NiPointer
