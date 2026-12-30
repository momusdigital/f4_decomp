// src/f4staging/f4blk_140430000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSExtraData.h"
#include "BSSpinLock.h"
#include "NiRefObject.h"
#include <intrin.h>

// @f4 0x140431240
namespace f4m_140431240 {
class BSReadWriteLock {
public:
    void LockForRead();
    void UnlockRead();
};

template <class T>
struct BSAutoLockReadLockPolicy {
    static void Lock(T& lock) { lock.LockForRead(); }
    static void Unlock(T& lock) { lock.UnlockRead(); }
};

class BSAnimationGraphManager;
class ExtraAnimGraphManager : public BSExtraData {
public:
    enum { Type = 0x10 };
    BSAnimationGraphManager* graphManager;
    // Field names inferred from the animation event handler.
    float updateRate;
    bool inactive;
};

class BaseExtraList {
    char data[0x18];
public:
    BSExtraData* GetExtraData(unsigned char type) const;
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

class TESForm {
protected:
    virtual ~TESForm();
    char data[0x18];
};
class BSHandleRefObject : public NiRefObject {};
template <class T> class BSTEventSink {
protected:
    virtual ~BSTEventSink();
};
struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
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
}   // namespace f4m_140431240

// @f4 0x140431690
namespace f4m_140431690 {
class BSFixedString;
struct BSAnimationGraphEvent;

template<class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink();
};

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
    void FUN_140432990(AnimationSystemUtils::VisithkbGraphFunctor<InactiveGraphCheckFunctor>& visitor);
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

class BaseFormComponent { public: virtual ~BaseFormComponent(); };
class TESFileArray;
struct TESFileContainer { TESFileArray* array; };
class TESForm : public BaseFormComponent
{
    TESFileContainer SourceFiles;
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};
class BSHandleRefObject : public NiRefObject {};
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
    ManagerPtr manager;
    if (GetAnimationGraphManager(manager)) {
        bool inactive = true;
        InactiveGraphCheckFunctor check = { inactive };
        AnimationSystemUtils::VisithkbGraphFunctor<InactiveGraphCheckFunctor> visitor = { check };
        manager->FUN_140432990(visitor);
        result = inactive;
    }
    return result;
}
}   // namespace f4m_140431690

// @f4 0x140431a60
namespace f4m_140431a60 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;   // thread memory context

// Sets the thread's memory context for its scope.
struct ScopedMemoryContext_140431a60
{
    explicit ScopedMemoryContext_140431a60(uint32_t context) throw() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~ScopedMemoryContext_140431a60() throw() { DAT_146a8c9c0 = saved; }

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
    void* pad08;        // 0x08
    void* pad10;        // 0x10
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

struct BIPOBJECT
{
    char pad[0x58];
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

class TESObjectREFRBase_140431a60
{
public:
    virtual ~TESObjectREFRBase_140431a60();
    char pad08[0x48 - 8];
};

class TESObjectREFR : public TESObjectREFRBase_140431a60, public IAnimationGraphManagerHolder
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
    ScopedMemoryContext_140431a60 memoryContext(0x73);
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
}   // namespace f4m_140431a60
