// src/f4staging/f4blk_1401c0000_2_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>
#include "NiExtraData.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include "BSFixedString.h"

// @f4 0x1401c2e60
namespace f4m_1401c2e60 {
// src: PC_PDB_2019 0x1401c2e60 (function name, parameter names, local names)
// src: PDB 1.10.155 (class, struct, member, method, parameter and enumerator names, enumerator values, bases, layouts
// and template arguments of the stand-in types; untouched ranges are gaps named by their offset)

// src: PC_PDB_2019 0x140003110: the engine's global release over its memory manager.
inline void operator delete(void* apPtr)
{
    MemoryManager::Instance().Deallocate(apPtr, false);
}

class TESObjectREFR;
class HandleManager;

// src: PDB 1.10.155 (member)
struct BSIntrusiveRefCounted
{
    unsigned int uiRefCount;
};

// src: PDB 1.10.155 (struct template, the reference-count policy)
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
};

// src: PDB 1.10.155 (member)
template <class T, template <class> class RefCountPolicy>
class BSTSmartPointer
{
public:
    T* pPtr;
};

// src: PDB 1.10.155 (the class template: its member, IsBitwiseNull, QIndex and QAge)
template <int iIndexBits, int iAgeBits>
class BSUntypedPointerHandle
{
public:
    bool IsBitwiseNull() const { return iBits == 0; }
    unsigned int QIndex() const { return iBits & ((1 << iIndexBits) - 1); }
    unsigned int QAge() const { return iBits & (((1 << iAgeBits) - 1) << iIndexBits); }

    unsigned int iBits;
};

// src: PDB 1.10.155 (base, the assignment from a value)
template <class T, class Handle>
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle& operator=(unsigned int aiBits)
    {
        this->iBits = aiBits;
        return *this;
    }
};

// src: PDB 1.10.155 (base over the shared NiRefObject, IncRefCount, DecRefCount and QHandleEntryIndex)
class BSHandleRefObject : public NiRefObject
{
public:
    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount)); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3ff) == 0)
            DeleteThis();
    }
    unsigned int QHandleEntryIndex() const { return m_uiRefCount >> 11; }
};

// src: PDB 1.10.155 (member, the default constructor and the one from a pointer, the destructor, the assignment from a pointer, the conversion,
// operator->, getPtr, operator!= with its parameter, Acquire and Release)
template <class TObject>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(TObject* apObject) : m_pObject(apObject) { Acquire(apObject); }
    ~NiPointer() { Release(m_pObject); }

    NiPointer& operator=(TObject* apObject)
    {
        if (m_pObject != apObject)
        {
            TObject* pOldObject = m_pObject;
            m_pObject = Acquire(apObject);
            Release(pOldObject);
        }
        return *this;
    }

    operator TObject*() const { return m_pObject; }
    TObject* operator->() const { return m_pObject; }
    TObject* getPtr() const { return m_pObject; }
    bool operator!=(TObject* pObject) const { return m_pObject != pObject; }

protected:
    TObject* Acquire(TObject* apObject)
    {
        if (apObject)
            apObject->IncRefCount();
        return apObject;
    }

    void Release(TObject* apObject)
    {
        if (apObject)
            apObject->DecRefCount();
    }

    TObject* m_pObject;
};

// src: PDB 1.10.155 (the class template, its nested class Entry: the members, IsValid, QAge and IsInUse)
template <class TUntyped>
class BSPointerHandleManager
{
public:
    class Entry
    {
    public:
        bool IsValid(unsigned int aiAge) const { return IsInUse() && QAge() == aiAge; }
        unsigned int QAge() const { return iHandleEntryBits & 0x3e00000; }
        unsigned int IsInUse() const { return iHandleEntryBits & 0x4000000; }

        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};

// BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries (src: PDB 1.10.155), the handle table: one
// instance of a class-template static the shared map does not name, read through its placeholder
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry DAT_1438cd030[];

// src: PDB 1.10.155 (bases; the size, 0x110)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    unsigned char unknown030[0xe0];
};

// src: PDB 1.10.155 (the interface: GetSmartPointer and its parameters); GetSmartPointer as the engine's header
// defines it, with the body of the game's own copy of this instance (0x14000ab60): the handle's entry gives the object,
// kept only while the entry is in use, of the handle's age, and still names that entry; a stale entry clears the handle
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& aHandle,
                                NiPointer<TESObjectREFR>& spSmartPointerOut)
    {
        if (!aHandle.IsBitwiseNull())
        {
            const unsigned int uiEntryIndex = aHandle.QIndex();
            const unsigned int uiEntryAge = aHandle.QAge();
            const BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rentry = DAT_1438cd030[uiEntryIndex];
            spSmartPointerOut = static_cast<TESObjectREFR*>(rentry.spPointer.getPtr());
            if (!rentry.IsValid(uiEntryAge) || spSmartPointerOut->QHandleEntryIndex() != uiEntryIndex)
            {
                aHandle = 0;
                spSmartPointerOut = 0;
            }
        }
        else
        {
            spSmartPointerOut = 0;
        }
        return spSmartPointerOut != 0;
    }
};

// src: PDB 1.10.155 (the base, the constructor from a handle)
template <class Manager>
class BSPointerHandleSmartPointer : public NiPointer<TESObjectREFR>
{
public:
    BSPointerHandleSmartPointer(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& ahHandle)
    {
        Manager::GetSmartPointer(ahHandle, *this);
    }
};

namespace BSVisit
{
    // src: PDB 1.10.155 (enumeration BSVisit::BSVisitControl)
    enum BSVisitControl
    {
        Continue = 0,
        Stop = 1,
        SkipChildren = 2
    };
}

// src: PDB 1.10.155 (members)
class NiRTTI
{
private:
    const char* m_pcName;
    const NiRTTI* m_pkBaseRTTI;
};

template <class T>
class NiTNewInterface;

// src: PDB 1.10.155 (members, the destructor)
template <class T, class TStorage>
class NiTArray
{
public:
    virtual ~NiTArray();

protected:
    T* m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
    unsigned short m_usESize;
    unsigned short m_usGrowBy;
};

// src: PDB 1.10.155 (base)
template <class T>
class NiTObjectArray : public NiTArray<T, NiTNewInterface<T> >
{
};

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
class NiUpdateData;
class PerformOpFunc;
class NiAlphaProperty;
class BSFixedString;
class NiCullingProcess;

// src: PDB 1.10.155 (base over the shared NiRefObject, the destructor, virtual slots 2 to 39 with their parameters
// (the IsNode pair in descending slot order))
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


class NiTimeController;

// src: PDB 1.10.155 (base, the destructor, PrependController, GetExtraData, AddExtraData, RemoveExtraData and their
// parameters; the size, 0x28)
class NiObjectNET : public NiObject
{
public:
    virtual ~NiObjectNET();

    void PrependController(NiTimeController* pkControl);
    NiExtraData* GetExtraData(const BSFixedString& kKey) const;
    bool AddExtraData(NiExtraData* pkExtra);
    bool RemoveExtraData(const BSFixedString& kKey);

    unsigned char unknown010[0x18];
};

// src: PDB 1.10.155 (member, GetBit and its parameter)
template <class T, class Owner>
class NiTFlags
{
public:
    bool GetBit(T aMask) const { return (Flags & aMask) != 0; }

    T Flags;
};

// src: PDB 1.10.155 (base, the destructor, virtual slots 40 to 57 with their parameters, TOP_FADENODE, m_pkParent,
// m_uFlags, GetParent, QTopFadeNode, IsTopFadeNode; the size, 0x120); the flag's value is read from the bit the game's
// code tests (the PDB gives only its declaration)
class NiAVObject : public NiObjectNET
{
public:
    static const unsigned __int64 TOP_FADENODE = 0x4000;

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

    NiNode* GetParent() { return m_pkParent; }
    bool QTopFadeNode() const { return m_uFlags.GetBit(TOP_FADENODE); }
    BSFadeNode* IsTopFadeNode() { return QTopFadeNode() ? IsFadeNode() : 0; }

    NiNode* m_pkParent;
    unsigned char unknown030[0xd8];
    NiTFlags<unsigned __int64, NiAVObject> m_uFlags;
    unsigned char unknown110[0x10];
};

namespace BSContainer
{
    // src: PDB 1.10.155 (enumeration BSContainer::ForEachResult)
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
        SkipChildren = 2
    };
}

class lambda_8a2b0c07a04a53207c7c700ccae44fb2;

// src: PDB 1.10.155 (base, the destructor, virtual slots 58 to 66 with their parameters (overload pairs in descending
// slot order), m_kChildren; the size, 0x140)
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

    // NiNode::ForEachChild<lambda_8a2b0c07a04a53207c7c700ccae44fb2> (src: PDB 1.10.155, with its parameter): an instance
    // over the lambda type that the shared map does not name
    BSContainer::ForEachResult FUN_1401c6420(const lambda_8a2b0c07a04a53207c7c700ccae44fb2& aFunctor) const;

    NiTObjectArray<NiPointer<NiAVObject> > m_kChildren;
    unsigned char unknown138[0x8];
};

// src: PDB 1.10.155 (base; the size, 0x1c0)
class BSFadeNode : public NiNode
{
public:
    unsigned char unknown140[0x80];
};

// src: PDB 1.10.155 (base, the destructor; the size, 0x48)
class NiTimeController : public NiObject
{
public:
    virtual ~NiTimeController();

    unsigned char unknown010[0x38];
};

// src: PDB 1.10.155 (base, the destructor, virtual slots 40 to 42 with their parameters; the size, 0x10)
class NiAVObjectPalette : public NiObject
{
public:
    virtual ~NiAVObjectPalette();
    virtual NiAVObject* GetAVObject(const BSFixedString&) = 0;
    virtual void SetAVObject(const BSFixedString&, NiAVObject*) = 0;
    virtual void ResetAndFillFromScenegraph();
};

// src: PDB 1.10.155 (base, the destructor, virtual slots 40 to 44 with their parameters; the size, 0x48)
class NiDefaultAVObjectPalette : public NiAVObjectPalette
{
public:
    virtual ~NiDefaultAVObjectPalette();
    virtual NiAVObject* GetAVObject(const BSFixedString&);
    virtual void SetAVObject(const BSFixedString&, NiAVObject*);
    virtual void SetScene(NiAVObject*);
    virtual NiAVObject* GetScene();
    virtual void ResetAndFillFromScenegraph();

    unsigned char unknown010[0x38];
};

// src: PDB 1.10.155 (base, the destructor, GetNiControllerManager and its parameter, m_spObjectPalette,
// GetObjectPalette; the size, 0xc8)
class NiControllerManager : public NiTimeController
{
public:
    virtual ~NiControllerManager();

    static NiControllerManager* GetNiControllerManager(const NiObjectNET* apObject);
    NiAVObjectPalette* GetObjectPalette() const { return m_spObjectPalette; }

    unsigned char unknown048[0x78];
    NiPointer<NiAVObjectPalette> m_spObjectPalette;
};

// BSBehaviorGraphExtraData::TagS (src: PDB 1.10.155), a static the shared map does not name
extern const BSFixedString DAT_146098df0;

// src: PDB 1.10.155 (base, QTag; the size, 0x28)
class BSBehaviorGraphExtraData : public NiExtraData
{
public:
    static const BSFixedString& QTag() { return DAT_146098df0; }

    unsigned char unknown018[0x10];
};

// BSClothExtraData::ExtraDataStr (src: PDB 1.10.155), a static the shared map does not name
extern const BSFixedString DAT_146544208;

// src: PDB 1.10.155 (base, the destructor, QExtraDataStr; the size, 0x80)
class BSClothExtraData : public NiExtraData
{
public:
    virtual ~BSClothExtraData();

    static const BSFixedString& QExtraDataStr() { return DAT_146544208; }

    unsigned char unknown018[0x68];
};

// BSConnectPoint::Parents::TagS (src: PDB 1.10.155), a static the shared map does not name
extern const BSFixedString DAT_146542bc0;

namespace BSConnectPoint
{
// src: PDB 1.10.155 (base, the default constructor, Add, Tag, FindWritable and their parameters; the size, 0x30)
class Parents : public NiExtraData
{
public:
    Parents();

    void Add(const Parents& arAddParents);

    static const BSFixedString& Tag() { return DAT_146542bc0; }
    static Parents* FindWritable(const NiAVObject* apObject)
    {
        if (apObject)
            return static_cast<Parents*>(apObject->GetExtraData(Tag()));
        return 0;
    }

    unsigned char unknown018[0x18];
};
}

// src: PDB 1.10.155 (enumerators used here, their values)
enum BIPED_OBJECT
{
    BO_NONE = -1,
    BIPED_OBJECT_COUNT = 0x2c
};


class TESModel;
class BGSTextureSet;
class BGSObjectInstanceExtra;
class TESObjectARMA;
class ModelReferenceEffect;
class WeaponAnimationGraphManagerHolder;

// src: PDB 1.10.155 (base, the virtual destructor)
class TBO_InstanceData : public BSIntrusiveRefCounted
{
public:
    virtual ~TBO_InstanceData();
};


// src: PDB 1.10.155 (members)
class BGSObjectInstance
{
public:
    TESForm* pObject;
    BSTSmartPointer<TBO_InstanceData, BSTSmartPointerIntrusiveRefCount> spInstanceData;
};

namespace BSModelDB
{
// src: PDB 1.10.155 (member)
class HandleListHead
{
public:
    struct HandleList;

    HandleList* pHead;
};
}

// src: PDB 1.10.155 (members, the destructor)
struct BIPOBJECT
{
    ~BIPOBJECT();

    BGSObjectInstance Parent;
    BGSObjectInstanceExtra* pModExtra;
    TESObjectARMA* pArmorAddon;
    TESModel* pPart;
    BGSTextureSet* pSkinTexture;
    NiPointer<NiAVObject> spPartClone;
    BSModelDB::HandleListHead HandleList;
    BSTSmartPointer<WeaponAnimationGraphManagerHolder, BSTSmartPointerIntrusiveRefCount> spObjectGraphManager;
    NiPointer<ModelReferenceEffect> spHitEffect;
    bool bSkinned;
};


// src: PDB 1.10.155 (base, members, the destructor, FindSkinnedNode, ApplySkinnedObjects, AttachSkinnedObject and their
// parameters)
class BipedAnim : public BSIntrusiveRefCounted
{
public:
    ~BipedAnim();

    static bool FindSkinnedNode(NiAVObject* apAVObject);
    NiAVObject* ApplySkinnedObjects(NiNode* apClone, BIPED_OBJECT aeBipedObject, bool abFirstPerson);

protected:
    NiAVObject* AttachSkinnedObject(NiNode* apNode, NiNode* apParentNode, BIPED_OBJECT aeBipedObject, bool abFirstPerson);

public:
    NiNode* pRoot;
    BIPOBJECT object[44];
    BIPOBJECT bufferedObjects[44];
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hActorRef;
};

// The lambda of this function, written out as the closure the compiler generates (its captures and its call operator), because the checker binds only placeholders.
// The function is BipedAnim::FindSkinnedNode.
// src: PDB 1.10.155 (its class key, the capture bretVal, the constructor and the call operator's declaration); the
// closure only carries the capture here: its call operator is inlined into the instance below
class lambda_bf3ef7aab69c4ec82789f7803a8defc9
{
public:
    lambda_bf3ef7aab69c4ec82789f7803a8defc9(bool& _BretVal) : bretVal(_BretVal) {}
    BSVisit::BSVisitControl operator()(NiAVObject* apObject) const;

    bool& bretVal;
};

// BSVisit::TraverseScenegraphAVObjects<lambda_bf3ef7aab69c4ec82789f7803a8defc9> (src: PDB 1.10.155, with its
// parameters): an instance over the lambda type that the shared map does not name
BSVisit::BSVisitControl FUN_1401c6c50(NiAVObject* apAVObject, const lambda_bf3ef7aab69c4ec82789f7803a8defc9& visitor);

// The lambda of this function, written out as the closure the compiler generates (its captures and its call operator), because the checker binds only placeholders.
// The function is BipedAnim::ApplySkinnedObjects.
// src: PDB 1.10.155 (its class key, the captures pskinObj, __this, aeBipedObject and abFirstPerson, the constructor and the call
// operator's declaration); the closure only carries the captures here: its call operator is inlined into the instance NiNode
// declares above
class lambda_8a2b0c07a04a53207c7c700ccae44fb2
{
public:
    lambda_8a2b0c07a04a53207c7c700ccae44fb2(NiAVObject*& _PskinObj, BipedAnim* _This, BIPED_OBJECT& _AeBipedObject,
                                            bool& _AbFirstPerson)
        : pskinObj(_PskinObj), __this(_This), aeBipedObject(_AeBipedObject), abFirstPerson(_AbFirstPerson) {}
    BSContainer::ForEachResult operator()(NiAVObject* apObject) const;

    NiAVObject*& pskinObj;
    BipedAnim* __this;
    BIPED_OBJECT& aeBipedObject;
    bool& abFirstPerson;
};

// src: PDB 1.10.155 (FindSkinnedNode, its parameter and its local bretVal; its own copy, which the shared map does not
// name, is the same code)
bool BipedAnim::FindSkinnedNode(NiAVObject* apAVObject)
{
    bool bretVal = false;
    FUN_1401c6c50(apAVObject, lambda_bf3ef7aab69c4ec82789f7803a8defc9(bretVal));
    return bretVal;
}

// src: PC_PDB_2019 0x1401c2e60
NiAVObject* BipedAnim::ApplySkinnedObjects(NiNode* apClone, BIPED_OBJECT aeBipedObject, bool abFirstPerson)
{
    if (!apClone)
        return 0;

    const bool bskinned = FindSkinnedNode(apClone);
    if (aeBipedObject != BO_NONE)
        object[aeBipedObject].bSkinned = bskinned;

    NiAVObject* presult = apClone;   // Q14: the result, kept for the bytes (the PDB lists no such local)
    if (pRoot)
    {
        BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > spactorRef(hActorRef);
        if (spactorRef)
        {
            BSFadeNode* pfadeNode = apClone->IsTopFadeNode();
            NiAVObject* pskinnedClone;   // Q14: the skinned object, kept for the bytes (the PDB lists no such local)
            if (bskinned)
            {
                NiPointer<NiNode> spskeleton;
                if (pRoot && pRoot->GetParent())
                {
                    spskeleton = pRoot->GetParent();
                    if (!spskeleton->IsTopFadeNode())
                        spskeleton = spskeleton->GetParent();
                }

                NiAVObject* pskinObj = 0;
                if (pfadeNode)
                    pfadeNode->FUN_1401c6420(lambda_8a2b0c07a04a53207c7c700ccae44fb2(pskinObj, this, aeBipedObject, abFirstPerson));
                else
                    pskinObj = AttachSkinnedObject(apClone, spskeleton, aeBipedObject, abFirstPerson);

                pskinnedClone = pskinObj;
                if (pskinnedClone != apClone)
                {
                    if (pskinnedClone)
                    {
                        NiControllerManager* pcontrollerManager = NiControllerManager::GetNiControllerManager(apClone);
                        if (pcontrollerManager)
                        {
                            pskinnedClone->PrependController(pcontrollerManager);
                            NiDefaultAVObjectPalette* ppalette =
                                static_cast<NiDefaultAVObjectPalette*>(pcontrollerManager->GetObjectPalette());
                            if (ppalette)
                                ppalette->SetScene(pskinnedClone);
                        }

                        NiExtraData* pbehaviorGraph = apClone->GetExtraData(BSBehaviorGraphExtraData::QTag());
                        if (pbehaviorGraph)
                            pskinnedClone->AddExtraData(pbehaviorGraph);

                        BSConnectPoint::Parents* pcloneParents = BSConnectPoint::Parents::FindWritable(apClone);
                        if (pcloneParents)
                        {
                            BSConnectPoint::Parents* pskinParents = BSConnectPoint::Parents::FindWritable(pskinnedClone);
                            if (!pskinParents)
                            {
                                pskinnedClone->AddExtraData(pcloneParents);
                            }
                            else
                            {
                                BSConnectPoint::Parents* pparents = new BSConnectPoint::Parents();
                                pparents->Add(*pskinParents);
                                pparents->Add(*pcloneParents);
                                pskinnedClone->RemoveExtraData(BSConnectPoint::Parents::Tag());
                                pskinnedClone->AddExtraData(pparents);
                            }
                        }

                        NiPointer<BSClothExtraData> spclothData =
                            static_cast<BSClothExtraData*>(apClone->GetExtraData(BSClothExtraData::QExtraDataStr()));
                        if (spclothData != 0)
                        {
                            apClone->RemoveExtraData(BSClothExtraData::QExtraDataStr());
                            pskinnedClone->AddExtraData(spclothData);
                        }
                    }

                    apClone->IncRefCount();
                    apClone->DecRefCount();
                }
            }
            else
            {
                pskinnedClone = 0;
            }
            presult = pskinnedClone;
        }
    }
    return presult;
}
}   // namespace f4m_1401c2e60
