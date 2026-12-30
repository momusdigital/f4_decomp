// Functions of shared/tesforms/world/TESObjectREFR_Animation in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BaseFormComponent.h"
#include "BSExtraData.h"
#include "BSReadWriteLock.h"
#include "BSTArray_inst.h"
#include "NiRefObject.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "Setting.h"
#include "shared/IAnimationStreamWrite.h"
#include "shared/NiTObjectArray.h"
#include "shared/BSAutoLockReadLockPolicy.h"
#include "TESForm.h"
#include "BSHandleRefObject.h"
#include "BSTEventSink.h"
#include "BSFixedString.h"
#include "types/BSAnimationGraphManager.h"
#include "types/BaseExtraList.h"
#include "types/BSAnimationGraphEvent.h"
#include "TESFileContainer.h"
#include "NiPoint3.h"
#include "IPostAnimationChannelUpdateFunctor.h"
#include "types/BIPOBJECT.h"
#include "types/NiNode.h"
#include "types/AnimationStreamSaveGame.h"

// @f4 0x140430d30  shared/tesforms/world/TESObjectREFR_Animation.cpp:182
namespace ns_TESObjectREFR_CheckAndFixSkinAndBoneOrder {
class NiAVObject;
class NiNode;
class BSGeometry;

// Skin instance holding the bone pointers referenced by a skinned geometry.  // src: PC_PDB_2019
namespace BSSkin
{
    class Instance : public NiRefObject
    {
    public:
        BSTArray<NiAVObject*, BSTArrayHeapAllocator> m_kBones;   // 0x10
    };
}

// Intrusive reference-counting pointer for NiRefObject derivatives.  // src: CommonLibF4
template <class T>
class NiPointer
{
public:
    NiPointer(T *apObject = NULL) : m_pObject(apObject) { if (m_pObject) m_pObject->IncRefCount(); }
    NiPointer(const NiPointer &arOther) : m_pObject(arOther.m_pObject) { if (m_pObject) m_pObject->IncRefCount(); }
    ~NiPointer() { if (m_pObject) m_pObject->DecRefCount(); }

    operator T *() const { return m_pObject; }
    T *operator->() const { return m_pObject; }

    T *m_pObject;
};


// Scene graph base object; virtual type queries sit at fixed vtable slots.  // src: CommonLibF4
class NiAVObject : public NiRefObject
{
public:
    virtual const void *GetRTTI() const;      // 0x10
    virtual void vfunc03();                   // 0x18
    virtual NiNode *IsNode();                 // 0x20
    virtual void *IsSwitchNode();             // 0x28
    virtual void *IsFadeNode();               // 0x30
    virtual void *IsMultiBoundNode();         // 0x38
    virtual BSGeometry *IsGeometry();         // 0x40

    virtual void IsTriStrips(); virtual void IsTriShape(); virtual void IsDynamicTriShape(); virtual void IsSegmentedTriShape();
    virtual void IsSubIndexTriShape(); virtual void IsNiGeometry(); virtual void IsNiTriBasedGeom(); virtual void IsNiTriShape();
    virtual void IsParticlesGeom(); virtual void IsParticleSystem();
    virtual void IsLinesGeom(); virtual void IsLight(); virtual void IsBhkNiCollisionObject(); virtual void IsBhkBlendCollisionObject();
    virtual void IsBhkRigidBody(); virtual void IsBhkLimitedHingeConstraint(); virtual void IsbhkNPCollisionObject(); virtual void CreateClone();
    virtual void LoadBinary(); virtual void LinkObject(); virtual void RegisterStreamables(); virtual void SaveBinary();
    virtual void IsEqual(); virtual void ProcessClone(); virtual void PostLinkObject(); virtual void StreamCanSkip();
    virtual void GetStreamableRTTI(); virtual void GetBlockAllocationSize(); virtual void GetGroup(); virtual void SetGroup();
    virtual void IsNiControllerManager(); virtual void UpdateControllers(); virtual void PerformOp(); virtual void AttachProperty();
    virtual void SetMaterialNeedsUpdate(); virtual void SetDefaultMaterialNeedsUpdateFlag(); virtual void SetAppCulled(); virtual void GetObjectByName();
    virtual void SetSelectiveUpdateFlags(); virtual void UpdateDownwardPass(); virtual void UpdateSelectedDownwardPass(); virtual void UpdateRigidDownwardPass();
    virtual void UpdateWorldBound(); virtual void UpdateWorldData(); virtual void UpdateTransformAndBounds(); virtual void UpdateTransforms();
    virtual void PreAttachUpdate(); virtual void PostAttachUpdate(); virtual void OnVisible();

    unsigned char pad_0010[0x110];            // 0x10 .. 0x120
};

// Scene graph node holding its children array and attach/detach virtuals.  // src: PC_PDB_2019
class NiNode : public NiAVObject
{
public:
    virtual void AttachChild(NiAVObject *apChild, bool abFirstAvail);   // 0x1d0
    virtual void InsertChildAt(); virtual void vfunc60(); virtual void vfunc61();
    virtual void vfunc62();
    virtual void DetachChildAt(uint32_t auiIndex);                      // 0x1f8

    NiTObjectArray<NiPointer<NiAVObject> > m_kChildren;   // 0x120
};

// Renderable geometry carrying a skin instance.  // src: PC_PDB_2019
class BSGeometry : public NiAVObject
{
public:
    unsigned char pad_0120[0x20];                 // 0x120 .. 0x140
    NiPointer<BSSkin::Instance> spSkinInstance;   // 0x140
};

// Begin and end pointers of a BSTArray; both return NULL when empty.  // src: F4SE
template <class T>
inline T **ListBegin(BSTArray<T *, BSTArrayHeapAllocator> &arList)
{
    if (arList.size == 0)
        return NULL;
    return static_cast<T **>(arList.data);
}

template <class T>
inline T **ListEnd(BSTArray<T *, BSTArrayHeapAllocator> &arList)
{
    if (arList.size == 0)
        return NULL;
    return static_cast<T **>(arList.data) + arList.size;
}

// World object reference declaring virtual slot 154.  // src: PC_PDB_2019
class TESObjectREFR
{
protected:
    virtual bool CheckAndFixSkinAndBoneOrder(NiNode& arNodeToTest);
};

// Moves skinned children after the bone nodes they depend on, returning false if
// any child had to be reordered.
// src: PC_PDB_2019 0x140430d30
bool TESObjectREFR::CheckAndFixSkinAndBoneOrder(NiNode& arNodeToTest)
{
    bool bRet = false;   // Q14: single return local allocates rdx for the early-break DeleteThis vtable load
    bool bwarn = false;
    const uint32_t size = arNodeToTest.m_kChildren.m_usSize;
    for (uint32_t ichild = 0; ichild < size; ++ichild)
    {
        NiPointer<NiAVObject> child = arNodeToTest.m_kChildren.m_pBase[ichild];
        if (!child)
            continue;

        // Q14: local capture lambda keeps ichild and bwarn in the caller home slots
        auto moveToEnd = [&](NiAVObject* obj)
        {
            arNodeToTest.DetachChildAt(ichild);
            arNodeToTest.AttachChild(obj, false);
            bwarn = true;
        };

        if (child->IsGeometry() && child->IsGeometry()->spSkinInstance)
            moveToEnd(child);
        else if (child->IsNode())
        {
            NiNode* node = child->IsNode();
            if (node->m_kChildren.m_usSize > 0)
            {
                NiAVObject* first = node->m_kChildren.m_pBase[0];
                if (first && first->IsGeometry())
                {
                    BSSkin::Instance* skin = first->IsGeometry()->spSkinInstance;
                    if (skin)
                    {
                        NiAVObject** it = ListBegin(skin->m_kBones);
                        NiAVObject** end = ListEnd(skin->m_kBones);
                        for (; it != end; ++it)
                        {
                            if (*it && *it != child)
                            {
                                moveToEnd(child);
                                break;
                            }
                        }
                    }
                    continue;
                }
            }
            break;   // Q14: single break merges the early-exit child destructor into one block
        }
    }
    if (!bwarn)
        bRet = true;
    return bRet;
}
}   // namespace ns_TESObjectREFR_CheckAndFixSkinAndBoneOrder

// @f4 0x140431240  shared/tesforms/world/TESObjectREFR_Animation.cpp:612
namespace ns_TESObjectREFR_EventSuccessfullyProcessed {



class ExtraAnimGraphManager : public BSExtraData {
public:
    enum { Type = 0x10 };
    BSAnimationGraphManager* graphManager;
    // Field names inferred from the animation event handler.
    float updateRate;
    bool inactive;
};


class ExtraDataList {
    char header[8];
    BaseExtraList list;
    mutable BSReadWriteLock lock;
public:
    BSExtraData* GetExtraData(unsigned char type) const {
        BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> guard(lock);
        return list.GetExtraData(type);
    }
};

struct LOADED_REF_DATA {
    char data[0x20];
    unsigned short flags;
    enum { QueuedAnimation = 1 << 9, ProcessAnimationEvents = 1 << 10 };
};

class TESObjectREFR;
class TESObjectCELL {
public:
    static void QueueAnimatedRefOperation(TESObjectREFR* ref, bool queue);
};

struct BSActiveGraphIfInactiveEvent;
namespace BGSInventoryListEvent { struct Event; }
class IAnimationGraphManagerHolder {
protected:
    virtual void EventSuccessfullyProcessed();
};

class BGSInventoryList;
class TESObjectREFR : public TESForm, public BSHandleRefObject,
    public BSTEventSink<BSActiveGraphIfInactiveEvent>, public BSTEventSink<BSAnimationGraphEvent>,
    public BSTEventSink<BGSInventoryListEvent::Event>, public IAnimationGraphManagerHolder {
    char data[0xa0];
    LOADED_REF_DATA* pLoadedData;
    BGSInventoryList* pInventoryList;
    ExtraDataList* spExtraList;
public:
    bool GetLoadedDataFlag(unsigned int mask) const {
        // Q14: Keep the missing-data return separate from the flag test.
        if (pLoadedData)
            return (pLoadedData->flags & mask) != 0;
        return false;
    }
    void ClearLoadedDataFlag(unsigned int mask) {
        if (pLoadedData)
            pLoadedData->flags &= ~mask;
    }
protected:
    virtual void EventSuccessfullyProcessed();
};

// src: PC_PDB_2019 0x140431240
void TESObjectREFR::EventSuccessfullyProcessed() {
    if (!GetLoadedDataFlag(LOADED_REF_DATA::ProcessAnimationEvents))
        return;

    ExtraAnimGraphManager* extra = static_cast<ExtraAnimGraphManager*>(
        spExtraList->GetExtraData(ExtraAnimGraphManager::Type));
    if (!extra)
        return;

    extra->updateRate = 1.0f;
    extra->inactive = false;
    if (GetLoadedDataFlag(LOADED_REF_DATA::QueuedAnimation)) {
        TESObjectCELL::QueueAnimatedRefOperation(this, true);
        ClearLoadedDataFlag(LOADED_REF_DATA::QueuedAnimation);
    }
}
}   // namespace ns_TESObjectREFR_EventSuccessfullyProcessed

// @f4 0x140431690  shared/tesforms/world/TESObjectREFR_Animation.cpp:534
namespace ns_TESObjectREFR_IsAnimationGraphInactive {


struct BSIntrusiveRefCounted
{
    mutable long refCount;
    unsigned int DecRef() const { return _InterlockedDecrement(&refCount); }
};

struct BSTSmartPointerIntrusiveRefCount
{
    template<class T> static void Release(T* ptr)
    {
        if (ptr && ptr->DecRef() == 0)
            delete ptr;
    }
};

template<class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer() { Policy::Release(pPtr); }
    T* operator->() const { return pPtr; }

private:
    T* pPtr;
};

namespace AnimationSystemUtils
{
    template<class Visitor> struct VisithkbGraphFunctor
    {
        Visitor& visitor;
    };
}

namespace
{
    struct InactiveGraphCheckFunctor
    {
        bool& inactive;
    };
}

class BSAnimationGraphManager : public BSTEventSink<BSAnimationGraphEvent>, public BSIntrusiveRefCounted
{
public:
    virtual ~BSAnimationGraphManager();
    static void operator delete(void* object);
    // ForEachAnimationGraph instantiated with the Havok graph visitor adapter.
    void ForEachAnimationGraph(AnimationSystemUtils::VisithkbGraphFunctor<InactiveGraphCheckFunctor>& visitor);
};

class IAnimationGraphManagerHolder
{
public:
    typedef BSTSmartPointer<BSAnimationGraphManager> ManagerPtr;
    bool GetAnimationGraphManager(ManagerPtr& manager) const { return GetAnimationGraphManagerImpl(manager); }

protected:
    virtual ~IAnimationGraphManagerHolder();
    virtual bool NotifyAnimationGraphImpl(const BSFixedString& eventName);
    virtual void EventSuccessfullyProcessed();
    virtual void EventNotProcessed();
    virtual bool GetAnimationGraphManagerImpl(ManagerPtr& manager) const = 0;
};

class TESFileArray;
struct BSActiveGraphIfInactiveEvent;
namespace BGSInventoryListEvent { struct Event; }
class TESObjectREFR : public TESForm, public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>,
                      public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder
{
    bool IsAnimationGraphInactive();
};

// src: PC_PDB_2019 0x140431690
bool TESObjectREFR::IsAnimationGraphInactive()
{
    bool result = false;
    ManagerPtr spmanager;
    if (GetAnimationGraphManager(spmanager)) {
        bool bisInactive = true;
        InactiveGraphCheckFunctor graphVisitFunc = { bisInactive };
        AnimationSystemUtils::VisithkbGraphFunctor<InactiveGraphCheckFunctor> hkbgraphVisitor = { graphVisitFunc };
        spmanager->ForEachAnimationGraph(hkbgraphVisitor);
        result = bisInactive;
    }
    return result;
}
}   // namespace ns_TESObjectREFR_IsAnimationGraphInactive

// @f4 0x140431a60  shared/tesforms/world/TESObjectREFR_Animation.cpp:516
namespace ns_TESObjectREFR_UpdateAnimation_GraphManager {
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context

// Sets the thread's memory context for its scope.
struct ScopedMemoryContext
{
    explicit ScopedMemoryContext(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext() throw() { etMemContextS = saved; }

    uint32_t saved;
};

struct BSAnimationUpdateData
{
    BSAnimationUpdateData(float afTimeDelta)
        : fTime(afTimeDelta), pad08(0), pad10(0), bFlag0(false), bFlag1(false), bFlag2(false), bFlag3(true),
          bFlag4(true), bFlag5(true)
    {
    }

    float fTime;        // 0x00
    NiPoint3* pad08;        // 0x08
    IPostAnimationChannelUpdateFunctor* pad10;        // 0x10
    bool bFlag0;        // 0x18
    bool bFlag1;        // 0x19
    bool bFlag2;        // 0x1a (mandatory update)
    bool bFlag3;        // 0x1b
    bool bFlag4;        // 0x1c
    bool bFlag5;        // 0x1d
};

enum BIPED_OBJECT
{
    BIPED_OBJECT_FIRST = 0
};


class BipedAnim
{
public:
    template <class T>
    bool VisitObjects(T& visitor)
    {
        bool keepGoing = true;
        for (uint32_t i = 0; i < 44 && keepGoing; ++i)
        {
            BIPED_OBJECT obj = (BIPED_OBJECT)i;
            keepGoing = visitor(obj, object[i]);
        }
        return keepGoing;
    }

    char pad00[0x10];
    BIPOBJECT object[44];   // 0x10
};

template <class T>
class BSTSmartPointer
{
public:
    T* pPtr;
};

struct UpdateAnimationBIPObjectVisitor
{
    UpdateAnimationBIPObjectVisitor(const BSAnimationUpdateData& arUpdateData);
    bool operator()(const BIPED_OBJECT& aeObject, const BIPOBJECT& arObject) const;

    const BSAnimationUpdateData* pUpdateData;
};

class IAnimationGraphManagerHolder
{
public:
    virtual ~IAnimationGraphManagerHolder();
    bool UpdateAnimationGraphManager(const BSAnimationUpdateData& arUpdateData);
};

class TESObjectREFRBase
{
public:
    virtual ~TESObjectREFRBase();
    char pad08[0x48 - 8];
};

class TESObjectREFR : public TESObjectREFRBase, public IAnimationGraphManagerHolder
{
public:
    virtual void Virt01();
    virtual void Virt02();
    virtual void Virt03();
    virtual void Virt04();
    virtual void Virt05();
    virtual void Virt06();
    virtual void Virt07();
    virtual void Virt08();
    virtual void Virt09();
    virtual void Virt10();
    virtual void Virt11();
    virtual void Virt12();
    virtual void Virt13();
    virtual void Virt14();
    virtual void Virt15();
    virtual void Virt16();
    virtual void Virt17();
    virtual void Virt18();
    virtual void Virt19();
    virtual void Virt20();
    virtual void Virt21();
    virtual void Virt22();
    virtual void Virt23();
    virtual void Virt24();
    virtual void Virt25();
    virtual void Virt26();
    virtual void Virt27();
    virtual void Virt28();
    virtual void Virt29();
    virtual void Virt30();
    virtual void Virt31();
    virtual void Virt32();
    virtual void Virt33();
    virtual void Virt34();
    virtual void Virt35();
    virtual void Virt36();
    virtual void Virt37();
    virtual void Virt38();
    virtual void Virt39();
    virtual void Virt40();
    virtual void Virt41();
    virtual void Virt42();
    virtual void Virt43();
    virtual void Virt44();
    virtual void Virt45();
    virtual void Virt46();
    virtual void Virt47();
    virtual void Virt48();
    virtual void Virt49();
    virtual void Virt50();
    virtual void Virt51();
    virtual void Virt52();
    virtual void Virt53();
    virtual void Virt54();
    virtual void Virt55();
    virtual void Virt56();
    virtual void Virt57();
    virtual void Virt58();
    virtual void Virt59();
    virtual void Virt60();
    virtual void Virt61();
    virtual void Virt62();
    virtual void Virt63();
    virtual void Virt64();
    virtual void Virt65();
    virtual void Virt66();
    virtual void Virt67();
    virtual void Virt68();
    virtual void Virt69();
    virtual void Virt70();
    virtual void Virt71();
    virtual void Virt72();
    virtual void Virt73();
    virtual void Virt74();
    virtual void Virt75();
    virtual void Virt76();
    virtual void Virt77();
    virtual void Virt78();
    virtual void Virt79();
    virtual void Virt80();
    virtual void Virt81();
    virtual void Virt82();
    virtual void Virt83();
    virtual void Virt84();
    virtual void Virt85();
    virtual void Virt86();
    virtual void Virt87();
    virtual void Virt88();
    virtual void Virt89();
    virtual void Virt90();
    virtual void Virt91();
    virtual void Virt92();
    virtual void Virt93();
    virtual void Virt94();
    virtual void Virt95();
    virtual void Virt96();
    virtual void Virt97();
    virtual void Virt98();
    virtual void Virt99();
    virtual void Virt100();
    virtual void Virt101();
    virtual void Virt102();
    virtual void Virt103();
    virtual void Virt104();
    virtual void Virt105();
    virtual void Virt106();
    virtual void Virt107();
    virtual void Virt108();
    virtual void Virt109();
    virtual void Virt110();
    virtual void Virt111();
    virtual void Virt112();
    virtual void Virt113();
    virtual void Virt114();
    virtual void Virt115();
    virtual void Virt116();
    virtual void Virt117();
    virtual void Virt118();
    virtual void Virt119();
    virtual void Virt120();
    virtual void Virt121();
    virtual void Virt122();
    virtual void Virt123();
    virtual void Virt124();
    virtual void Virt125();
    virtual void Virt126();
    virtual void Virt127();
    virtual void Virt128();
    virtual void Virt129();
    virtual void Virt130();
    virtual void Virt131();
    virtual void Virt132();
    virtual void Virt133();
    virtual void Virt134();
    virtual void Virt135();
    virtual void Virt136();
    virtual void Virt137();
    virtual void Virt138();
    virtual void Virt139();
    virtual void Virt140();
    virtual void Virt141();
    virtual void Virt142();
    virtual void Virt143();
    virtual void Virt144();
    virtual void Virt145();
    virtual void Virt146();
    virtual void Virt147();
    virtual void Virt148();
    virtual void Virt149();
    virtual void Virt150();
    virtual void Virt151();
    virtual void Virt152();
    virtual void Virt153();
    virtual void Virt154();
    virtual void ModifyAnimationUpdateData(BSAnimationUpdateData& arUpdateData);   // 0x4d8
    virtual void Virt156();
    virtual void Virt157();
    virtual void Virt158();
    virtual void Virt159();
    virtual void Virt160();
    virtual void Virt161();
    virtual const BSTSmartPointer<BipedAnim>& GetBiped();                           // 0x510

    bool GetHasMandatoryAnimUpdate() const;
    void UpdateAnimation_GraphManager(float afDelta);
};

// src: PC_PDB_2019 0x140431a60
void TESObjectREFR::UpdateAnimation_GraphManager(float afDelta)
{
    ScopedMemoryContext memoryContext(0x73);
    BSAnimationUpdateData updateData(afDelta);
    updateData.bFlag2 = GetHasMandatoryAnimUpdate();
    ModifyAnimationUpdateData(updateData);
    UpdateAnimationGraphManager(updateData);
    updateData.pad10 = 0;
    const BSTSmartPointer<BipedAnim>& biped = GetBiped();
    if (biped.pPtr)
    {
        UpdateAnimationBIPObjectVisitor visitor(updateData);
        biped.pPtr->VisitObjects(visitor);
    }
}
}   // namespace ns_TESObjectREFR_UpdateAnimation_GraphManager

// @f4 0x140432ab0  bsanimation/BSAnimationGraphManager.h:170
namespace ns_BSAnimationGraphManager_ForEachAnimationGraph_lambda_89ccc007 {
// src: PC_PDB_2019 0x140432ab0

// Files the allocations of a scope under one memory context.
struct MemoryContextScope {
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }

    uint32_t uiPrevious;
};

class BSTSmartPointerIntrusiveRefCount;

template <class T, class RefCount>
class BSTSmartPointer {
public:
    T* operator->() const { return pPtr; }

    T* pPtr;
};

struct BSActiveGraphIfInactiveEvent;


template <class Event>
class BSTEventSource {
public:
    void UnregisterSink(BSTEventSink<Event>* apSink);

    unsigned char unknown0[0x58];
};

class BShkbAnimationGraph {
public:
    virtual ~BShkbAnimationGraph();
    virtual void Unused01();
    virtual void Unused02();
    virtual void Unused03();
    virtual void Unused04();
    virtual void Unused05();
    virtual void Unused06();
    virtual void Unused07();
    virtual void Unused08();
    virtual void Unused09();
    virtual void Unused10();
    virtual void Unused11();
    virtual void Unused12();
    virtual void Unused13();
    virtual void Unused14();
    virtual void Unused15();
    virtual void Unused16();
    virtual void Unused17();
    virtual void Unused18();
    virtual void Unused19();
    virtual void Deactivate();   // vtable +0xa0

    unsigned char unknown8[0x8];
    BSTEventSource<BSActiveGraphIfInactiveEvent> kActiveGraphSource;   // 0x10
    BSTEventSource<BSAnimationGraphEvent> kAnimationGraphSource;       // 0x68
};

// The reference whose graphs are released; its event sinks sit at 0x30 and 0x38.
class AnimationGraphOwnerBase {
public:
    virtual ~AnimationGraphOwnerBase();

    unsigned char unknown8[0x28];
};

class TESObjectREFR : public AnimationGraphOwnerBase, public BSTEventSink<BSActiveGraphIfInactiveEvent>, public BSTEventSink<BSAnimationGraphEvent> {
};

// The lambda's closure: the owner, captured by value.
struct ReleaseGraphFunctor {
    void operator()(const BSTSmartPointer<BShkbAnimationGraph, BSTSmartPointerIntrusiveRefCount>& aspGraph) const
    {
        aspGraph->kActiveGraphSource.UnregisterSink(pOwner);
        aspGraph->kAnimationGraphSource.UnregisterSink(pOwner);
        aspGraph->Deactivate();
    }

    TESObjectREFR* pOwner;
};

// BSTSmallArray<T, 1>: one item stored inline until it grows.
template <class T>
class BSTSmallArray1 {
public:
    const T* QData() const { return (uiCapacity & 0x80000000) ? reinterpret_cast<const T*>(&pHeap) : reinterpret_cast<const T*>(pHeap); }

    uint32_t uiCapacity;
    void* pHeap;
    uint32_t uiSize;
};

class BSAnimationGraphManager {
public:
    void ForEachAnimationGraph(const ReleaseGraphFunctor& arFunctorC) const;

    unsigned char unknown0[0x40];
    BSTSmallArray1<BSTSmartPointer<BShkbAnimationGraph, BSTSmartPointerIntrusiveRefCount> > spGraphA;   // 0x40
    unsigned char unknown58[0x70];
    mutable BSSpinLock slUpdateLock;   // 0xc8
};

void BSAnimationGraphManager::ForEachAnimationGraph(const ReleaseGraphFunctor& arFunctorC) const
{
    MemoryContextScope Context(0x73);
    BSAutoLock<BSSpinLock> Lock(slUpdateLock);
    for (uint32_t i = 0; i < spGraphA.uiSize; ++i) {
        const BSTSmartPointer<BShkbAnimationGraph, BSTSmartPointerIntrusiveRefCount>& spGraph = spGraphA.QData()[i];
        if (spGraph.pPtr) {
            arFunctorC(spGraph);
        }
    }
}
}   // namespace ns_BSAnimationGraphManager_ForEachAnimationGraph_lambda_89ccc007

// @f4 0x140432bf0  shared/misc/BipedAnim.h:189
namespace ns_BipedAnim_ForEachBipedObject_LoadBipedObjectsFunctor {
class BSAnimationGraphManager {
public:
    virtual ~BSAnimationGraphManager();
    volatile long uiRefCount;
};

struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pObject(0) {}
    ~BSTSmartPointer()
    {
        T* p = pObject;
        if (p && !_InterlockedDecrement(&p->uiRefCount)) {
            delete p;
        }
    }
    T* pObject;
};

class IAnimationStreamRead {
public:
    virtual ~IAnimationStreamRead();
};
class AnimationStreamLoadGame : public IAnimationStreamRead {};

class IAnimationGraphManagerHolder {
public:
    virtual ~IAnimationGraphManagerHolder();
    virtual bool NotifyAnimationGraphImpl(void*);
    virtual void EventSuccessfullyProcessed();
    virtual void ModifyInitialAnimationStateImpl(bool);
    virtual bool GetAnimationGraphManagerImpl(BSTSmartPointer<BSAnimationGraphManager>& arspManager) const;
    static bool LoadAnimationGraphManager(IAnimationStreamRead& arStream, const BSTSmartPointer<BSAnimationGraphManager>& arspManager);
};

struct BIPOBJECT {
    char pad00[0x40];
    IAnimationGraphManagerHolder* pGraphHolder;
    char pad48[0x58 - 0x48];
};

namespace {
struct LoadBipedObjectsFunctor {
    AnimationStreamLoadGame& rLoadGameStream;
    bool operator()(const BIPOBJECT& arObject) const
    {
        IAnimationGraphManagerHolder* pHolder = arObject.pGraphHolder;
        BSTSmartPointer<BSAnimationGraphManager> spManager;
        if (pHolder) {
            pHolder->GetAnimationGraphManagerImpl(spManager);
        }
        IAnimationGraphManagerHolder::LoadAnimationGraphManager(rLoadGameStream, spManager);
        return true;
    }
};
}

class BipedAnim {
public:
    enum { BIP_COUNT = 44 };
    volatile long uiRefCount;
    NiNode* pRoot;
    BIPOBJECT object[BIP_COUNT];
    template <class T> void ForEachBipedObject(const T& visitor) const;
};

// src: PC_PDB_2019 0x140432bf0
template <>
void BipedAnim::ForEachBipedObject<LoadBipedObjectsFunctor>(const LoadBipedObjectsFunctor& visitor) const
{
    bool bContinue = true;
    for (unsigned int i = 0; i < BIP_COUNT && bContinue; ++i) bContinue = visitor(object[i]);
}
}   // namespace ns_BipedAnim_ForEachBipedObject_LoadBipedObjectsFunctor

// @f4 0x140432c70  shared/misc/BipedAnim.h:189
namespace ns_BipedAnim_ForEachBipedObject_SaveBipedObjectsFunctor {
// src: PC_PDB_2019 0x140432c70

class BSAnimationGraphManager {
public:
    virtual ~BSAnimationGraphManager();
    volatile long uiRefCount;
};

struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pObject(0) {}
    ~BSTSmartPointer()
    {
        T* p = pObject;
        if (p && !_InterlockedDecrement(&p->uiRefCount)) {
            delete p;
        }
    }
    T* pObject;
};


class IAnimationGraphManagerHolder {
public:
    virtual ~IAnimationGraphManagerHolder();
    virtual bool NotifyAnimationGraphImpl(void*);
    virtual void EventSuccessfullyProcessed();
    virtual void ModifyInitialAnimationStateImpl(bool);
    virtual bool GetAnimationGraphManagerImpl(BSTSmartPointer<BSAnimationGraphManager>& arspManager) const;
    static bool SaveAnimationGraphManager(IAnimationStreamWrite& arStream, const BSTSmartPointer<BSAnimationGraphManager>& arspManager, bool abFlag);
};

struct BIPOBJECT {
    char pad00[0x40];
    IAnimationGraphManagerHolder* pGraphHolder;
    char pad48[0x58 - 0x48];
};

struct SaveBipedObjectsFunctor {
    AnimationStreamSaveGame& rSaveGameStream;
    bool operator()(const BIPOBJECT& arObject) const
    {
        IAnimationGraphManagerHolder* pHolder = arObject.pGraphHolder;
        BSTSmartPointer<BSAnimationGraphManager> spManager;
        if (pHolder) {
            pHolder->GetAnimationGraphManagerImpl(spManager);
        }
        IAnimationGraphManagerHolder::SaveAnimationGraphManager(rSaveGameStream, spManager, true);
        return true;
    }
};

class BipedAnim {
public:
    enum { BIP_COUNT = 44 };
    volatile long uiRefCount;
    NiNode* pRoot;
    BIPOBJECT object[BIP_COUNT];
    template <class T> void ForEachBipedObject(const T& visitor) const;
};

template <>
void BipedAnim::ForEachBipedObject<SaveBipedObjectsFunctor>(const SaveBipedObjectsFunctor& visitor) const
{
    bool bContinue = true;
    for (unsigned int i = 0; i < BIP_COUNT && bContinue; ++i) bContinue = visitor(object[i]);
}
}   // namespace ns_BipedAnim_ForEachBipedObject_SaveBipedObjectsFunctor

// @f4 0x140433ab0  shared/extradata/ExtraDataList.h:1482

void BSReadWriteLock_LockForWrite(BSReadWriteLock* lock); // LockForWrite
void BaseExtraList_RemoveExtra_uchar(void* list, uint8_t flags);

// Holds a write lock for its lifetime.
struct WriteLocker
{
    WriteLocker(BSReadWriteLock* l) : lock(l) { BSReadWriteLock_LockForWrite(lock); }
    ~WriteLocker()
    {
        if (lock)
        {
            lock->UnlockWrite();
        }
    }

    BSReadWriteLock* lock;
};

struct Object
{
    void ExtraDataList_RemoveAnimationGraphManager();

    void*           unk00;
    uint8_t         list[0x18]; // 0x08
    BSReadWriteLock lock;       // 0x20
};

void Object::ExtraDataList_RemoveAnimationGraphManager()
{
    WriteLocker locker(&lock);
    BaseExtraList_RemoveExtra_uchar(list, 0x10);
}

// @f4 0x1429ce110  shared/tesforms/world/TESObjectREFR_Animation.cpp:79
namespace ns_init_bFileControllerOnRoot {
// src: PC_PDB_2019 0x1429ce110: bFileControllerOnRoot. One definition, two functions: its dynamic initializer 0x1429ce110 and its atexit
// destructor 0x142b6a400.
SettingT<INISettingCollection> bFileControllerOnRoot("bFileControllerOnRoot:TestAllCells", true);
}   // namespace ns_init_bFileControllerOnRoot

// @f4 0x142b6a400
// src: PC_PDB_2019 0x1429ce110: bFileControllerOnRoot. One definition, two functions: its dynamic initializer 0x1429ce110 and its atexit
// destructor 0x142b6a400.
SettingT<INISettingCollection> bFileControllerOnRoot("bFileControllerOnRoot:TestAllCells", true);
