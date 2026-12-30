#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiBound.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include "NiObject.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include "BSFixedString.h"
#include "NiObjectNET.h"
#include "NiPointer.h"
#include "shared/NiTFlags.h"
#include "shared/BSTArrayConstIterator.h"
#include "shared/NiTArray.h"
#include "shared/NiTNewInterface.h"
#include "shared/NiTObjectArray.h"

// src: PC_PDB_2019 0x14280eda0 (function name and the parameter and local names)
// src: PDB 1.10.155 (class, member, method, enumerator and parameter names, bases, layouts and virtual slots of the
// stand-in types; bytes no member names are gaps named by their offset)

class BSDynamicTriShape;
class BSFadeNode;
class BSGeometry;
class BSLines;
class BSMultiBound;
class BSMultiBoundNode;
class BSMultiBoundRoom;
class BSOcclusionPlane;
class BSPortal;
class BSPortalGraph;
class BSPortalGraphEntry;
class BSPortalSharedNode;
class BSSegmentedTriShape;
class BSSubIndexTriShape;
class BSTriShape;
class NiAlphaProperty;
class NiCamera;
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
class NiVisibleArray;
class PerformOpFunc;
class bhkBlendCollisionObject;
class bhkLimitedHingeConstraint;
class bhkNPCollisionObject;
class bhkNiCollisionObject;
class bhkRigidBody;




// src: PDB 1.10.155 (class BSTArray over the kit's allocator and base: begin and end)
template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    BSTArrayConstIterator<T> begin() const { return BSTArrayConstIterator<T>(size == 0 ? 0 : static_cast<const T*>(this->QBuffer())); }
    BSTArrayConstIterator<T> end() const
    {
        return BSTArrayConstIterator<T>(size == 0 ? 0 : static_cast<const T*>(this->QBuffer()) + size);
    }

    T& operator[](unsigned int auiIndex) { return this->QBuffer()[auiIndex]; }
};



// src: PDB 1.10.155 (base, the destructor, the constructor, virtual slots 40 to 57 (overload groups in descending slot order), parameter names, Cull and its parameter, static members, the members used, at their offsets, the size, 0x120, gaps named by their offset)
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

    void Cull(NiCullingProcess& kCuller);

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

    NiNode* m_pkParent;
    unsigned char unknown030[0x80];
    NiBound m_kWorldBound;
    unsigned char unknown0c0[0x48];
    NiTFlags<unsigned __int64, NiAVObject> m_uFlags;
    unsigned char unknown110[0x10];
};




// src: PDB 1.10.155 (base, the destructor, the constructor, virtual slots 58 to 66 (overload groups in descending slot order), parameter names, the member, static members, the size, 0x140, gaps named by their offset)
class NiNode : public NiAVObject
{
public:
    NiNode(unsigned int uiNumChildren);

    virtual ~NiNode();
    virtual void OnVisible(NiCullingProcess& arCuller);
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
    unsigned char unknown138[0x8];
};

// src: PDB 1.10.155 (the list item members; the list's head, GetHeadPos, GetNext and GetSize)
template <class T>
class NiTListItem
{
public:
    NiTListItem* m_pkNext;
    NiTListItem* m_pkPrev;
    T m_element;
};

// src: PDB 1.10.155 (the class template, from its instance NiTPointerList<BSPortal *>, the members, GetHeadPos, GetNext and GetSize, the size, 0x18)
template <class T>
class NiTPointerList
{
public:
    void* GetHeadPos() const { return m_pkHead; }

    const T& GetNext(void*& position) const
    {
        const T& current = static_cast<NiTListItem<T>*>(position)->m_element;
        position = static_cast<NiTListItem<T>*>(position)->m_pkNext;
        return current;
    }

    unsigned int GetSize() const { return m_kAllocator.m_uiCount; }

    struct AntiBloatAllocator
    {
        unsigned int m_uiCount;
    };

private:
    NiTListItem<T>* m_pkHead;
    NiTListItem<T>* m_pkTail;
    AntiBloatAllocator m_kAllocator;
    unsigned char unknown014[0x4];
};

// src: PDB 1.10.155 (class, the constructor, the destructor, the size, 0xd0)
class BSCompoundFrustum
{
public:
    BSCompoundFrustum();
    ~BSCompoundFrustum();

    unsigned char unknown000[0xd0];
};

// src: PDB 1.10.155 (the destructor, the constructors, the copy assignment, virtual slots 0 to 27 (overload groups in descending slot order), parameter names, static members, the member used, at its offset, the size, 0x120, gaps named by their offset)
class NiCullingProcess
{
protected:
    NiCullingProcess(NiVisibleArray* pkVisibleSet, bool bUseVirtualAppend);
public:
    NiCullingProcess(NiVisibleArray* pkVisibleSet);
    const NiCullingProcess& operator=(const NiCullingProcess&);

    virtual ~NiCullingProcess();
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
    virtual void Process(const NiCamera* pkCamera, NiAVObject* pkScene, NiVisibleArray* pkVisibleSet);
    virtual void Process(NiAVObject* pkObject);
protected:
    virtual void AppendVirtual(BSGeometry&);

public:
    static const NiRTTI ms_RTTI;

    unsigned char unknown008[0x10];
    const NiCamera* m_pkCamera;
    unsigned char unknown020[0x100];
};

// src: PDB 1.10.155 (enumeration, the enumerators, base, the destructor, the constructor, virtual slots 25 to 31 (overload groups in descending slot order), parameter names, AddShared and ClearSharedMap with their parameters, the members used, at their offsets, static members, the size, 0x1a0, gaps named by their offset)
class BSCullingProcess : public NiCullingProcess
{
public:
    enum BSCPCullingType
    {
        BSCP_CULL_NORMAL = 0,
        BSCP_CULL_ALLPASS = 1,
        BSCP_CULL_ALLFAIL = 2,
        BSCP_CULL_IGNOREMULTIBOUNDS = 3,
        BSCP_CULL_FORCEMULTIBOUNDSNOUPDATE = 4
    };

    BSCullingProcess(NiVisibleArray* apVisibleSet);

    virtual ~BSCullingProcess();
    virtual void AppendVirtual(BSGeometry&);
    virtual void Process(const NiCamera* pkCamera, NiAVObject* pkScene, NiVisibleArray* pkVisibleSet);
    virtual void Process(NiAVObject* pkObject);
    virtual void AppendNonAccum(NiAVObject&);
    virtual bool TestBaseVisibility(const NiBound& aBound) const;
    virtual bool TestBaseVisibility(BSOcclusionPlane& aPlane);
    virtual bool TestBaseVisibility(BSMultiBound& aBound);

    bool AddShared(NiAVObject* apObject);
    void ClearSharedMap();

    static const NiRTTI ms_RTTI;
    static const unsigned int CULLTYPE_STACK_SIZE;

    unsigned char unknown120[0x30];
    BSPortalGraphEntry* pPortalGraphEntry;
    BSCPCullingType kCullMode;
    unsigned char unknown15c[0x2c];
    BSCompoundFrustum* pCompoundFrustum;
    unsigned char unknown190[0x10];
};

// src: PDB 1.10.155 (base, the members used, at their offsets, AddVisibilityToMap and its parameters, the size, 0x148, gaps named by their offset)
class BSPortalGraphEntry : public NiRefObject
{
public:
    virtual ~BSPortalGraphEntry();

    friend class ShadowSceneNode;

protected:
    void AddVisibilityToMap(void* apSpace, BSCompoundFrustum* apCompoundFrustum);

public:
    unsigned char unknown010[0x8];
    BSTArray<NiPointer<BSMultiBoundRoom>, BSTArrayHeapAllocator> lMultiBoundRoomAccumList;
    unsigned char unknown030[0x108];
    bool bVisibleUnboundSpace;
    unsigned char unknown139[0x7];
    unsigned int uiWorldID;
    unsigned char unknown144[0x4];
};

// src: PDB 1.10.155 (base, the members used, at their offsets, GetAlwaysRenderAt and GetAlwaysRenderArrayCount with their parameters, the size, 0xc8, gaps named by their offset)
class BSPortalGraph : public NiRefObject
{
public:
    virtual ~BSPortalGraph();

    unsigned int GetAlwaysRenderArrayCount() const;
    NiAVObject* GetAlwaysRenderAt(unsigned int i) const;

    unsigned char unknown010[0x18];
    NiTPointerList<BSPortal*> lPortalList;
    BSTArray<NiPointer<BSMultiBoundRoom>, BSTArrayHeapAllocator> lMultiBoundRoomList;
    unsigned char unknown058[0x18];
    NiPointer<NiNode> spPortalNodeRoot;
    unsigned char unknown078[0x50];
};

// src: PDB 1.10.155 (base, the member used, at its offset, the size, 0x150, gaps named by their offset)
class BSPortal
{
public:
    unsigned char unknown000[0x140];
    NiPointer<BSPortalSharedNode> spSharedGeometry;
    unsigned char unknown148[0x8];
};

// src: PDB 1.10.155 (base, the member used, at its offset, the size, 0x160, gaps named by their offset)
class BSPortalSharedNode : public NiNode
{
public:
    unsigned char unknown140[0x18];
    BSPortal* pPortal;
};

// src: PDB 1.10.155 (base, the member used, at its offset, the size, 0x1b0, gaps named by their offset)
class BSMultiBoundRoom : public NiNode
{
public:
    static const NiRTTI ms_RTTI;

    unsigned char unknown140[0x10];
    NiTPointerList<BSPortal*> kPortalList;
    unsigned char unknown168[0x48];
};

// the shader manager's camera (BSShaderManager::spCamera in the PDB)
extern NiCamera* BSShaderManager_spCamera;

// the scene graph byte of the shader manager's state (BSShaderManager::St.cSceneGraph in the PDB)
extern unsigned char BSShaderManager_St_cSceneGraph;

// src: PDB 1.10.155 (the allocation and release members and their parameters)
class ScrapHeap
{
public:
    void* Allocate(unsigned __int64 uiSize, unsigned __int64 uiAlignment);
    void Deallocate(void* apMemory);
};

// src: PDB 1.10.155 (base, the members used, at their offsets, OnVisible and BuildSharedCompoundFrustum with their parameters, the size, 0x330, gaps named by their offset)
class ShadowSceneNode : public NiNode
{
public:
    virtual void OnVisible(NiCullingProcess& arCuller);

    BSCompoundFrustum* BuildSharedCompoundFrustum(BSCullingProcess* apCullingProcess, BSPortal* apPortal);

    unsigned char unknown140[0xe4];
    unsigned char cSceneGraphIndex;
    unsigned char unknown225[0x13];
    BSPortalGraph* pBSPortalGraph;
    unsigned char unknown240[0xf0];
};

// When there is a portal graph, marks its always-render objects app-culled (remembering which ones already were),
// runs the culling process over the scene under the portal graph's control, then restores the objects that were not
// app-culled; without a portal graph it simply runs the base node's visible pass.
void ShadowSceneNode::OnVisible(NiCullingProcess& arCuller)
{
    static_cast<BSCullingProcess&>(arCuller).ClearSharedMap();
    const NiCamera* pkCamera = arCuller.m_pkCamera;  // Q14: the culling camera, kept for the bytes (the PDB lists no such local; read at the store instead, in either store order, the target DIFFERS)
    BSShaderManager_St_cSceneGraph = cSceneGraphIndex;
    BSShaderManager_spCamera = const_cast<NiCamera*>(pkCamera);

    if (pBSPortalGraph)
    {

        ScrapHeap* pHeap = MemoryManager::Instance().GetThreadScrapHeap();
        bool* pbWasAppCulled = 0;
        unsigned int uiIndex = 0;

        if (pBSPortalGraph->GetAlwaysRenderArrayCount() != 0)
        {
            pbWasAppCulled = static_cast<bool*>(pHeap->Allocate(pBSPortalGraph->GetAlwaysRenderArrayCount(), 8));
            memset(pbWasAppCulled, 0, pBSPortalGraph->GetAlwaysRenderArrayCount());
            for (unsigned int uiElement = 0; uiElement < pBSPortalGraph->GetAlwaysRenderArrayCount(); ++uiElement)
            {
                NiAVObject* pkObject = pBSPortalGraph->GetAlwaysRenderAt(uiElement);
                if (pkObject)
                {
                    pbWasAppCulled[uiElement] = (pkObject->m_uFlags.Flags & 1) != 0;
                    pkObject->SetAppCulled(true);
                }
            }
        }

        if (pBSPortalGraph->spPortalNodeRoot)
            pBSPortalGraph->spPortalNodeRoot->SetAppCulled(true);

        if ((!static_cast<BSCullingProcess&>(arCuller).pPortalGraphEntry ||
                !static_cast<BSCullingProcess&>(arCuller).pPortalGraphEntry->bVisibleUnboundSpace) &&
                static_cast<BSCullingProcess&>(arCuller).kCullMode != BSCullingProcess::BSCP_CULL_ALLPASS &&
                static_cast<BSCullingProcess&>(arCuller).kCullMode != BSCullingProcess::BSCP_CULL_IGNOREMULTIBOUNDS)
        {
            for (const NiPointer<BSMultiBoundRoom>& spRoom : static_cast<BSCullingProcess&>(arCuller).pPortalGraphEntry->lMultiBoundRoomAccumList)
            {
                if (spRoom)
                {
                    spRoom->OnVisible(arCuller);
                    if (spRoom->kPortalList.GetSize() != 0)
                    {
                        for (void* pPosition = spRoom->kPortalList.GetHeadPos(); pPosition;)
                        {
                            BSPortal* pkPortal = spRoom->kPortalList.GetNext(pPosition);
                            if (pkPortal)
                            {
                                if (static_cast<BSCullingProcess&>(arCuller).AddShared(pkPortal->spSharedGeometry))
                                {
                                    BSCompoundFrustum* pkFrustum =
                                        BuildSharedCompoundFrustum(&static_cast<BSCullingProcess&>(arCuller), pkPortal);
                                    if (pkFrustum)
                                        static_cast<BSCullingProcess&>(arCuller).pPortalGraphEntry->AddVisibilityToMap(
                                            pkPortal->spSharedGeometry, pkFrustum);
                                    pkPortal->spSharedGeometry->OnVisible(arCuller);
                                }
                            }
                        }
                    }
                    static_cast<BSCullingProcess&>(arCuller).pCompoundFrustum = 0;
                }
            }

            for (unsigned int uiChild = 4; uiChild < m_kChildren.m_usSize; ++uiChild)
            {
                NiAVObject* pkChild = m_kChildren.m_pBase[uiChild];
                if (pkChild)
                    pkChild->Cull(arCuller);
            }
        }
        else
        {
            NiNode::OnVisible(arCuller);

            BSTArray<NiPointer<BSMultiBoundRoom>, BSTArrayHeapAllocator>* pkRooms =
                &static_cast<BSCullingProcess&>(arCuller).pPortalGraphEntry->lMultiBoundRoomAccumList;
            if (static_cast<BSCullingProcess&>(arCuller).kCullMode == BSCullingProcess::BSCP_CULL_ALLPASS ||
                    static_cast<BSCullingProcess&>(arCuller).kCullMode == BSCullingProcess::BSCP_CULL_IGNOREMULTIBOUNDS)
                pkRooms = &pBSPortalGraph->lMultiBoundRoomList;

            BSCompoundFrustum ktempcfrust;  // declared but never used, as the PDB and the game's code show
            for (const NiPointer<BSMultiBoundRoom>& spRoom : *pkRooms)
            {
                BSMultiBoundRoom* pkRoom = spRoom;
                NiTPointerList<BSPortal*>& kPortals = pkRoom ? pkRoom->kPortalList : pBSPortalGraph->lPortalList;
                if (kPortals.GetSize() != 0)
                {
                    for (void* pPosition = kPortals.GetHeadPos(); pPosition;)
                    {
                        BSPortal* pkPortal = kPortals.GetNext(pPosition);
                        if (pkPortal && static_cast<BSCullingProcess&>(arCuller).AddShared(pkPortal->spSharedGeometry))
                            pkPortal->spSharedGeometry->OnVisible(arCuller);
                    }
                }
                static_cast<BSCullingProcess&>(arCuller).pCompoundFrustum = 0;
            }
        }

        for (; uiIndex < pBSPortalGraph->GetAlwaysRenderArrayCount(); ++uiIndex)
        {
            NiAVObject* pkObject = pBSPortalGraph->GetAlwaysRenderAt(uiIndex);
            if (pkObject && !pbWasAppCulled[uiIndex])
            {
                pkObject->SetAppCulled(false);
                pkObject->Cull(arCuller);
            }
        }

        if (pBSPortalGraph->spPortalNodeRoot)
            pBSPortalGraph->spPortalNodeRoot->SetAppCulled(false);

        pHeap->Deallocate(pbWasAppCulled);
    }
    else
    {
        NiNode::OnVisible(arCuller);
    }
}
