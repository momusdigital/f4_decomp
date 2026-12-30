// src/f4staging/f4blk_141400000_d_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSExtraData.h"
#include <intrin.h>
#include "NiRefObject.h"
#include "TESForm.h"
#include "MemoryManager.h"
#include <stdlib.h>
#include <new>
#include "BSSpinLock.h"
#include <stdint.h>

// @f4 0x14140d0d0
namespace f4m_14140d0d0 {
struct ObjectRef_14140d0d0;
struct ExtraDataList_14140d0d0;
struct AnimGraphManager_14140d0d0;
struct SelfManagerPtr_14140d0d0;
struct DependentManagerPtr_14140d0d0;

extern const char DAT_142da9098[];
extern const char DAT_142da9100[];

struct AnimGraphManager_14140d0d0 {
    virtual void Release(int flags) {}

    long refCount;                          
};

struct SelfManagerPtr_14140d0d0 {
    SelfManagerPtr_14140d0d0() : manager(nullptr) {}
    ~SelfManagerPtr_14140d0d0()
    {
        AnimGraphManager_14140d0d0* held = manager;
        if (held != nullptr && _InterlockedDecrement(&held->refCount) == 0)
            held->Release(1);
    }

    AnimGraphManager_14140d0d0* manager;    
};

struct DependentManagerPtr_14140d0d0 {
    DependentManagerPtr_14140d0d0() : manager(nullptr) {}
    ~DependentManagerPtr_14140d0d0()
    {
        AnimGraphManager_14140d0d0* held = manager;
        if (held != nullptr && _InterlockedExchangeAdd(&held->refCount, -1) - 1 == 0)
            held->Release(1);
    }

    AnimGraphManager_14140d0d0* manager;    
};

struct AnimGraphHolder_14140d0d0 {
    virtual void unk00() {}
    virtual void unk08() {}
    virtual void unk10() {}
    virtual void unk18() {}
    virtual bool unk20(void* out) { return false; }
};

struct ExtraDataList_14140d0d0 {
    uint64_t unk00;                         
};

struct ObjectRef_14140d0d0 {
    uint64_t unk00;                         
    uint64_t unk08;                         
    uint64_t unk10;                         
    uint64_t unk18;                         
    uint64_t unk20;                         
    uint64_t unk28;                         
    uint64_t unk30;                         
    uint64_t unk38;                         
    uint64_t unk40;                         
    AnimGraphHolder_14140d0d0 graphHolder;  
    uint64_t unk50;                         
    uint64_t unk58;                         
    uint64_t unk60;                         
    uint64_t unk68;                         
    uint64_t unk70;                         
    uint64_t unk78;                         
    uint64_t unk80;                         
    uint64_t unk88;                         
    uint64_t unk90;                         
    uint64_t unk98;                         
    uint64_t unka0;                         
    uint64_t unka8;                         
    uint64_t unkb0;                         
    uint64_t unkb8;                         
    uint64_t unkc0;                         
    uint64_t unkc8;                         
    uint64_t unkd0;                         
    uint64_t unkd8;                         
    uint64_t unke0;                         
    uint64_t unke8;                         
    uint64_t unkf0;                         
    uint64_t unkf8;                         
    ExtraDataList_14140d0d0* extraData;     
};

struct VM_14140d0d0 {
    uint64_t unk00;                         
};

extern bool FUN_141608ce0(AnimGraphManager_14140d0d0* self, const DependentManagerPtr_14140d0d0& other);
extern void FUN_140094750(ExtraDataList_14140d0d0* self, ObjectRef_14140d0d0& refr);
extern void FUN_141394b00(const VM_14140d0d0* vm, const char* message, uint32_t stackId, uint32_t severity);
extern void FUN_141359110(const ObjectRef_14140d0d0* form, const char* message, VM_14140d0d0* vm, uint32_t stackId, uint32_t severity);

bool FUN_14140d0d0(VM_14140d0d0* vm, uint32_t stackId, ObjectRef_14140d0d0* self, ObjectRef_14140d0d0* dependent)
{
    SelfManagerPtr_14140d0d0 selfManager;
    DependentManagerPtr_14140d0d0 dependentManager;
    bool result = false;

    if (self->graphHolder.unk20(&selfManager))
    {
        if (dependent != nullptr)
        {
            if (dependent->graphHolder.unk20(&dependentManager))
            {
                result = FUN_141608ce0(selfManager.manager, dependentManager);
                FUN_140094750(self->extraData, *dependent);
            }
            else
            {
                FUN_141359110(dependent, DAT_142da9098, vm, stackId, 2);
            }
        }
        else
        {
            FUN_141394b00(vm, "Cannot remove none object from being dependent.", stackId, 2);
        }
    }
    else
    {
        FUN_141359110(self, DAT_142da9100, vm, stackId, 2);
    }

    return result;
}
}   // namespace f4m_14140d0d0

// @f4 0x14140d410
#pragma push_macro("VSLOT")
namespace f4m_14140d410 {
#define VSLOT(n) virtual void VirtualSlot##n();

namespace BSStringPool
{
    class Entry;
}

class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();

    BSStringPool::Entry* pData;
};

class BSIntrusiveRefCounted
{
public:
    BSIntrusiveRefCounted() : uiRefCount(0) {}

    unsigned int IncRef() { return _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    unsigned int DecRef() { return _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)); }

    unsigned int uiRefCount;   // 00
};

namespace BSScript
{
    class ErrorLogger
    {
    public:
        enum Severity
        {
            kInfo = 0,
            kWarning,
            kError,
            kFatal
        };
    };

    class ICachedErrorMessage
    {
    public:
        ICachedErrorMessage();
        virtual ~ICachedErrorMessage();
        virtual void GetErrorMessage(BSFixedString& arMessage) const = 0;
    };

    namespace Internal
    {
        template <class T>
        class CachedErrorMessageImpl : public ICachedErrorMessage
        {
        public:
            CachedErrorMessageImpl(T aMessage) : kMessage(aMessage) {}
            virtual void GetErrorMessage(BSFixedString& arMessage) const;

            T kMessage;                            // 08
            mutable BSFixedString sCachedMessage;  // 10
        };
    }

    class TypeInfo
    {
    public:
        TypeInfo() : uiData(0) { eType = 0; }

        union
        {
            unsigned int eType;
            unsigned __int64 uiData;
        };
    };

    class Variable
    {
    public:
        Variable() { kValue.p = 0; }
        Variable(const Variable& arOther)
        {
            kValue.p = 0;
            Assign(arOther);
        }
        ~Variable();

    private:
        void Assign(const Variable& arOther);

        TypeInfo kType;   // 00
        union
        {
            int i;
            unsigned int u;
            float f;
            bool b;
            void* p;
        } kValue;         // 08
    };

    class IVirtualMachine : public BSIntrusiveRefCounted
    {
    public:
        VSLOT(0) VSLOT(1) VSLOT(2) VSLOT(3) VSLOT(4) VSLOT(5) VSLOT(6) VSLOT(7) VSLOT(8) VSLOT(9)
        VSLOT(10) VSLOT(11) VSLOT(12) VSLOT(13) VSLOT(14) VSLOT(15) VSLOT(16) VSLOT(17) VSLOT(18) VSLOT(19)
        VSLOT(20) VSLOT(21) VSLOT(22) VSLOT(23) VSLOT(24) VSLOT(25) VSLOT(26) VSLOT(27) VSLOT(28) VSLOT(29)
        VSLOT(30) VSLOT(31) VSLOT(32) VSLOT(33) VSLOT(34) VSLOT(35) VSLOT(36) VSLOT(37) VSLOT(38) VSLOT(39)
        VSLOT(40) VSLOT(41) VSLOT(42) VSLOT(43) VSLOT(44) VSLOT(45) VSLOT(46) VSLOT(47) VSLOT(48)
        virtual bool ReturnFromLatent(unsigned int auiStackID, const Variable& arReturnValue);   // +0x188
        VSLOT(50) VSLOT(51) VSLOT(52) VSLOT(53) VSLOT(54) VSLOT(55) VSLOT(56) VSLOT(57) VSLOT(58) VSLOT(59)
        virtual void TraceStack(const ICachedErrorMessage& arMessage, unsigned int auiStackID, ErrorLogger::Severity aeSeverity);   // +0x1e0

        void TraceStack(const char* apMessage, unsigned int auiStackID, ErrorLogger::Severity aeSeverity)
        {
            TraceStack(Internal::CachedErrorMessageImpl<const char*>(apMessage), auiStackID, aeSeverity);
        }

        template <class T>
        void PostErrorToLogger(T& arMessage, unsigned int auiStackID, ErrorLogger::Severity aeSeverity) const;
    };
}


class BSHandleRefObject : public NiRefObject
{
};

template <unsigned int INDEX_BITS, unsigned int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    unsigned int iHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    explicit BSPointerHandle(unsigned int auiHandle) { kHandle.iHandle = auiHandle; }
    BSPointerHandle(const BSPointerHandle& arRHS) : kHandle(arRHS.kHandle) {}

    Handle kHandle;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    BSPointerHandle<TESObjectREFR> GetHandle();
};


struct BSTSmartPointerIntrusiveRefCount
{
    template <class T>
    static void Acquire(T* apObject) { apObject->IncRef(); }
    template <class T>
    static void Release(T* apObject)
    {
        if (apObject->DecRef() == 0)
        {
            __assume(apObject != 0);
            delete apObject;
        }
    }
};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer(T* apObject = 0) : pObject(apObject)
    {
        if (pObject)
            RefManager::Acquire(pObject);
    }
    ~BSTSmartPointer()
    {
        if (pObject)
            RefManager::Release(pObject);
    }

    T* pObject;
};

namespace GameScript
{
    class __declspec(novtable) DelayFunctor : public BSIntrusiveRefCounted
    {
    public:
        static void* operator new(size_t auiSize) { return MemoryManager::Instance().Allocate(auiSize, 0, false); }
        static void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }

        DelayFunctor(unsigned int auiStackID) : uiStackID(auiStackID) {}
        virtual ~DelayFunctor();
        virtual BSScript::Variable operator()() = 0;

        unsigned int uiStackID;   // 0C
    };
}

class GameVM
{
public:
    bool QueuePostRenderCall(const BSTSmartPointer<GameScript::DelayFunctor>& arspFunctor);
};

extern GameVM* DAT_1458d3308;   // GameVM::pinstanceS (BSTSingletonSDM storage, not in the shared symbol map)



extern const BSPointerHandle<TESObjectREFR> DAT_1438cce04;   // null object handle (unbound in the shared symbol map)

namespace GameScript
{
    namespace
    {
        class RemoveItemFunctor : public DelayFunctor
        {
        public:
            RemoveItemFunctor(BSScript::IVirtualMachine* apVM, unsigned int auiStackID, const BSPointerHandle<TESObjectREFR>& ahRef, unsigned int auiFormID, BSUntypedPointerHandle<21, 5> ahTarget, unsigned int auiCount, bool abSilent) :
                DelayFunctor(auiStackID),
                spVM(apVM),
                hRef(ahRef),
                hTarget(ahTarget.iHandle),
                uiFormID(auiFormID),
                uiCount(auiCount),
                usUniqueID(0),
                bSilent(abSilent),
                bByComponent(true)
            {
            }
            virtual BSScript::Variable operator()();

            BSTSmartPointer<BSScript::IVirtualMachine> spVM;   // 10
            BSPointerHandle<TESObjectREFR> hRef;               // 18
            BSPointerHandle<TESObjectREFR> hTarget;            // 1C
            unsigned int uiFormID;                             // 20
            unsigned int uiCount;                              // 24
            unsigned short usUniqueID;                         // 28
            bool bSilent;                                      // 2A
            bool bByComponent;                                 // 2B
        };
    }
}

// Stand-ins for the function-local `static BSScript::Variable noneVar;` (DAT_145a69250), its init guard (0x145a69260)
// and its atexit destructor stub (0x142bd23c0): the guard and stub have no names in the shared symbol map.
extern BSScript::Variable DAT_145a69250;
extern uint32_t DAT_145a69260;
extern "C" void DAT_142bd23c0();

namespace GameScript
{
    namespace
    {
        // src: PC_PDB_2019 0x14140d410
        bool latentMem_ObjectReference_RemoveItemByComponent(BSScript::IVirtualMachine* apVM, unsigned int auiStackID, TESObjectREFR* apSelf, TESForm* arg1, unsigned int arg2, bool arg3, TESObjectREFR* arg4)
        {
            bool bResult = true;
            if (arg1)
            {
                BSTSmartPointer<DelayFunctor> spFunctor(new RemoveItemFunctor(apVM, auiStackID, apSelf->GetHandle(), arg1->iFormID, (arg4 ? BSPointerHandle<TESObjectREFR>(arg4->GetHandle()) : BSPointerHandle<TESObjectREFR>(DAT_1438cce04)).kHandle, arg2, arg3));
                bResult = DAT_1458d3308->QueuePostRenderCall(spFunctor);
            }
            else
            {
                apVM->TraceStack("Cannot remove a items using a None component", auiStackID, BSScript::ErrorLogger::kError);
                if (!(DAT_145a69260 & 1))
                {
                    DAT_145a69260 |= 1;
                    ::new (static_cast<void*>(&DAT_145a69250)) BSScript::Variable;
                    atexit(DAT_142bd23c0);
                }
                apVM->ReturnFromLatent(auiStackID, DAT_145a69250);
            }
            return bResult;
        }
    }
}
}   // namespace f4m_14140d410
#pragma pop_macro("VSLOT")

// @f4 0x14140d9c0
namespace f4m_14140d9c0 {
// src: PC_PDB_2019 0x14140d9c0

struct BSReadWriteLock {
    void LockForRead();
    void UnlockRead();
    long unk00;
    long unk04;
};

template <class T>
struct BSAutoReadLockPolicy {
    static void Lock(T& a_lock) { a_lock.LockForRead(); }
    static void Unlock(T& a_lock) { a_lock.UnlockRead(); }
};

class TESBoundObject {};
class TBO_InstanceData {};

class BaseExtraList {
public:
    BSExtraData* GetExtraData(unsigned char type) const;
};

class ExtraDataList {
public:
    char unk00[8];
    BaseExtraList base8;
    char unk10[0x14];
    BSReadWriteLock lock20;

    bool RemoveExtra(unsigned char type);
    TBO_InstanceData* CreateInstanceData(TESBoundObject* obj, bool unk);
};

namespace BGSMod {
namespace Attachment {
class Mod {};
}
}

class BGSObjectInstanceExtra {
public:
    unsigned int RemoveMod(const BGSMod::Attachment::Mod* mod, unsigned char unk);
};

struct TESObjectREFR {
    char unk00[0xe0];
    TESBoundObject* baseE0;
    char unkE8[0x18];
    ExtraDataList* extra100;
};

struct ObjRefArg {
    TESObjectREFR* ref0;
    void* unk8;
    unsigned short unk10;
};

class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();
    const char* data;
};

namespace BSScript {
namespace ErrorLogger {
enum Severity {
    kInfo = 0,
    kWarning = 1,
    kError = 2
};
}

class ICachedErrorMessage {
public:
    ICachedErrorMessage();
    virtual ~ICachedErrorMessage();
};

namespace Internal {
template <class T>
class CachedErrorMessageImpl : public ICachedErrorMessage {
public:
    CachedErrorMessageImpl(T a_msg) : msg(a_msg) {}
    T msg;
    BSFixedString str;
};
}

class IVirtualMachine {
public:
    template <class T>
    void PostErrorToLogger(const T& msg, unsigned int stackId, ErrorLogger::Severity sev) const;
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31();
    virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35();
    virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43();
    virtual void v44(); virtual void v45(); virtual void v46(); virtual void v47();
    virtual void v48(); virtual void v49(); virtual void v50(); virtual void v51();
    virtual void v52(); virtual void v53(); virtual void v54(); virtual void v55();
    virtual void v56(); virtual void v57(); virtual void v58(); virtual void v59();
    virtual void v60();
    virtual void PostError(const ICachedErrorMessage& msg, ErrorLogger::Severity sev);
};
}

namespace GameScript {
void __cdecl LogFormError(const TESForm* form, const char* msg, BSScript::IVirtualMachine* vm, unsigned int stackId, BSScript::ErrorLogger::Severity sev);
}

void __cdecl FUN_14140d830(TESObjectREFR* ref);
void __cdecl FUN_141403a70(void* unk8, unsigned short unk10, const BGSMod::Attachment::Mod* mod, unsigned char flag1, bool flag2);

void FUN_14140d9c0(BSScript::IVirtualMachine* vm, unsigned int stackId, ObjRefArg& arg, const BGSMod::Attachment::Mod* mod) {
    if (mod) {
        TESObjectREFR* ref = arg.ref0;
        if (ref) {
            ExtraDataList* extra = ref->extra100;
            TESBoundObject* base = ref->baseE0;
            BGSObjectInstanceExtra* modExtra = 0;
            {
                BSAutoLock<BSReadWriteLock, BSAutoReadLockPolicy> guard(extra->lock20);
                modExtra = reinterpret_cast<BGSObjectInstanceExtra*>(extra->base8.GetExtraData(0x35));
            }
            if (modExtra) {
                if (modExtra->RemoveMod(mod, 0xff) < static_cast<unsigned int>(-1)) {
                    ref->extra100->RemoveExtra(0xba);
                    ref->extra100->CreateInstanceData(base, true);
                    FUN_14140d830(ref);
                } else {
                    GameScript::LogFormError(reinterpret_cast<const TESForm*>(mod), "could not be found to be removed", vm, stackId, BSScript::ErrorLogger::kError);
                }
            } else {
                vm->PostErrorToLogger("no mods found on reference", stackId, BSScript::ErrorLogger::kError);
            }
        } else {
            FUN_141403a70(arg.unk8, arg.unk10, mod, 0xff, false);
        }
    } else {
        BSScript::Internal::CachedErrorMessageImpl<const char*> msg("Cannot remove None mod");
        vm->PostError(msg, BSScript::ErrorLogger::kError);
    }
}
}   // namespace f4m_14140d9c0

// @f4 0x14140dbb0
namespace f4m_14140dbb0 {
struct MemoryManager {
    void *Allocate(uint64_t size, unsigned int alignment, bool inPlace);
};

struct RefObject_14140dbb0 {
    void *unk00;                  
    long refCount;                
};

struct ResetFunctor_14140dbb0 {
    void **vtbl;                  
    long refCount;                
    int32_t unk0C;                
    int32_t unk10;                
    int32_t unk14;                
    RefObject_14140dbb0 *object;  
};

typedef void (*ReleaseFunc_14140dbb0)(ResetFunctor_14140dbb0 *self, int flags);

struct FunctorHandle_14140dbb0 {
    explicit FunctorHandle_14140dbb0(ResetFunctor_14140dbb0 *p) : ptr(p)
    {
        if (ptr != 0)
            _InterlockedIncrement(&ptr->refCount);
    }
    ~FunctorHandle_14140dbb0()
    {
        ResetFunctor_14140dbb0 *handle = ptr;
        if (handle != 0 && _InterlockedDecrement(&handle->refCount) == 0)
            ((ReleaseFunc_14140dbb0)handle->vtbl[0])(handle, 1);
    }
    ResetFunctor_14140dbb0 *ptr;  
};

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern uint32_t DAT_1438cce04;
extern void *DAT_1458d3308;
extern void *DAT_142da7b28[];

void FUN_141b0f450(MemoryManager *manager, int *state);
int32_t *FUN_140411410(void *source, uint32_t *out);
bool FUN_141373170(void *manager, FunctorHandle_14140dbb0 *handle);

bool FUN_14140dbb0(RefObject_14140dbb0 *object, int32_t value, void *firstSource, void *secondSource)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    ResetFunctor_14140dbb0 *functor = (ResetFunctor_14140dbb0 *)DAT_1438cc980.Allocate(0x20, 0, false);
    int32_t firstValue;
    int32_t defaultValue;
    uint32_t firstOut;
    uint32_t secondOut;

    if (functor != 0)
    {
        int32_t *selected;

        if (secondSource != 0)
        {
            int32_t *result = FUN_140411410(secondSource, &firstOut);
            firstValue = *result;
            selected = &firstValue;
        }
        else
        {
            defaultValue = DAT_1438cce04;
            selected = &defaultValue;
        }

        int32_t *result = FUN_140411410(firstSource, &secondOut);
        functor->refCount = 0;
        functor->unk0C = value;
        functor->vtbl = (void **)&DAT_142da7b28;
        functor->unk10 = *result;
        (&functor->unk14)[0] = *selected;
        functor->object = object;

        if (object != 0)
            _InterlockedIncrement(&object->refCount);
    }
    else
    {
        functor = 0;
    }

    FunctorHandle_14140dbb0 handle(functor);
    return FUN_141373170(DAT_1458d3308, &handle);
}
}   // namespace f4m_14140dbb0

// @f4 0x14140dee0
namespace f4m_14140dee0 {
class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();

    const char* data;
};

class ActorValueInfo {
public:
    uint8_t pad00[0x16c];
    uint32_t uFlags;
};

class ActorValueOwner {
public:
    virtual void vfn_00();
    virtual void vfn_08();
    virtual void vfn_10();
    virtual void vfn_18();
    virtual void vfn_20();
    virtual void vfn_28();
    virtual void vfn_30();
    virtual void vfn_38();
    virtual void RestoreActorValue(const ActorValueInfo& aInfo, float afDelta);
};

class TESObjectREFR {
public:
    uint8_t pad00[0x58];
    ActorValueOwner avOwner;
};

namespace BSScript {

class ICachedErrorMessage {
public:
    ICachedErrorMessage();
    virtual ~ICachedErrorMessage();
    virtual void GetErrorMsg(BSFixedString& aOut) const = 0;
};

namespace Internal {

template <class T>
class CachedErrorMessageImpl : public ICachedErrorMessage {
public:
    CachedErrorMessageImpl(T aMsg) : msg(aMsg) {}
    virtual void GetErrorMsg(BSFixedString&) const {}

    T msg;
    BSFixedString cached;
};

} // namespace Internal

class IVirtualMachine {
public:
    virtual void vfn_00();
    virtual void vfn_08();
    virtual void vfn_10();
    virtual void vfn_18();
    virtual void vfn_20();
    virtual void vfn_28();
    virtual void vfn_30();
    virtual void vfn_38();
    virtual void vfn_40();
    virtual void vfn_48();
    virtual void vfn_50();
    virtual void vfn_58();
    virtual void vfn_60();
    virtual void vfn_68();
    virtual void vfn_70();
    virtual void vfn_78();
    virtual void vfn_80();
    virtual void vfn_88();
    virtual void vfn_90();
    virtual void vfn_98();
    virtual void vfn_a0();
    virtual void vfn_a8();
    virtual void vfn_b0();
    virtual void vfn_b8();
    virtual void vfn_c0();
    virtual void vfn_c8();
    virtual void vfn_d0();
    virtual void vfn_d8();
    virtual void vfn_e0();
    virtual void vfn_e8();
    virtual void vfn_f0();
    virtual void vfn_f8();
    virtual void vfn_100();
    virtual void vfn_108();
    virtual void vfn_110();
    virtual void vfn_118();
    virtual void vfn_120();
    virtual void vfn_128();
    virtual void vfn_130();
    virtual void vfn_138();
    virtual void vfn_140();
    virtual void vfn_148();
    virtual void vfn_150();
    virtual void vfn_158();
    virtual void vfn_160();
    virtual void vfn_168();
    virtual void vfn_170();
    virtual void vfn_178();
    virtual void vfn_180();
    virtual void vfn_188();
    virtual void vfn_190();
    virtual void vfn_198();
    virtual void vfn_1a0();
    virtual void vfn_1a8();
    virtual void vfn_1b0();
    virtual void vfn_1b8();
    virtual void vfn_1c0();
    virtual void vfn_1c8();
    virtual void vfn_1d0();
    virtual void vfn_1d8();
    virtual void VTraceStack(const ICachedErrorMessage& aMsg, uint32_t auiStackID, uint32_t aeSeverity);
};

} // namespace BSScript

extern "C" void FUN_1413fbad0(const ActorValueInfo* apAV, const char* apMsg, BSScript::IVirtualMachine* apVM, uint32_t auiStackID);

namespace GameScript {
namespace {

// src: PC_PDB_2019 0x14140dee0
void mem_ObjectReference_RestoreValue(BSScript::IVirtualMachine* apVM, unsigned int auiStackID, TESObjectREFR* apSelf, ActorValueInfo const* arg1, float arg2) {
    if (arg1) {
        if ((static_cast<uint8_t>(arg1->uFlags >> 3) & 1) == 0) {
            apSelf->avOwner.RestoreActorValue(*arg1, arg2);
        } else {
            FUN_1413fbad0(arg1, "cannot be modified in scripts", apVM, auiStackID);
        }
    } else {
        BSScript::Internal::CachedErrorMessageImpl<const char*> msg("Cannot RestoreValue with None ActorValue");
        apVM->VTraceStack(msg, auiStackID, 2);
    }
}

} // namespace
} // namespace GameScript
}   // namespace f4m_14140dee0

// @f4 0x14140dfb0
namespace f4m_14140dfb0 {
// src: PC_PDB_2019 (NiRefObject)
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement((long*)&uiRefCount); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement((long*)&uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    unsigned int uiRefCount;
};

// src: PC_PDB_2019 (BSHandleRefObject)
class BSHandleRefObject : public NiRefObject
{
};

// A smart pointer that holds a reference.  src: PC_PDB_2019 (NiPointer<TESObjectREFR>)
template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(nullptr) {}
    NiPointer(const NiPointer& aRhs) : m_pObject(aRhs.m_pObject)
    {
        if (m_pObject) {
            m_pObject->IncRefCount();
        }
    }
    ~NiPointer()
    {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }

    NiPointer& operator=(T* apObject)
    {
        T* pOld = m_pObject;
        if (pOld != apObject) {
            if (apObject) {
                apObject->IncRefCount();
            }
            m_pObject = apObject;
            if (pOld) {
                pOld->DecRefCount();
            }
        }
        return *this;
    }

    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (TESForm)
class TESForm
{
public:
    virtual ~TESForm();
    virtual void Unk008();
    virtual void Unk010();
    virtual void Unk018();
    virtual void Unk020();
    virtual void Unk028();
    virtual void Unk030();
    virtual void Unk038();
    virtual void Unk040();
    virtual void Unk048();
    virtual void Unk050();
    virtual void Unk058();
    virtual void Unk060();
    virtual void Unk068();
    virtual void Unk070();
    virtual void Unk078();
    virtual void Unk080();
    virtual void Unk088();
    virtual void Unk090();
    virtual void Unk098();
    virtual void Unk0A0();
    virtual void Unk0A8();
    virtual void Unk0B0();
    virtual void Unk0B8();
    virtual void Unk0C0();
    virtual void Unk0C8();
    virtual void Unk0D0();
    virtual void Unk0D8();
    virtual void Unk0E0();
    virtual void Unk0E8();
    virtual void Unk0F0();
    virtual void Unk0F8();
    virtual void Unk100();
    virtual void Unk108();
    virtual void Unk110();
    virtual void Unk118();
    virtual void Unk120();
    virtual void Unk128();
    virtual void Unk130();
    virtual void Unk138();
    virtual void Unk140();
    virtual void Unk148();
    virtual void Unk150();
    virtual void Unk158();
    virtual void Unk160();
    virtual void Unk168();
    virtual void Unk170();
    virtual void Unk178();
    virtual void Unk180();
    virtual void Unk188();
    virtual void Unk190();
    virtual void Unk198();
    virtual void Unk1A0();
    virtual void Unk1A8();
    virtual void Unk1B0();
    virtual void Unk1B8();
    virtual void Unk1C0();
    virtual void Unk1C8();
    virtual void Unk1D0();
    virtual void Unk1D8();
    virtual void Unk1E0();
    virtual void Unk1E8();
    virtual void Unk1F0();
    virtual void Unk1F8();
    virtual void Unk200();
    virtual void Unk208();
    virtual void Unk210();
    virtual void Unk218();
    virtual void Unk220();
    virtual void Unk228();
    virtual void Unk230();
    virtual void Unk238();
    virtual void Unk240();
    virtual void Unk248();
    virtual void Unk250();
    virtual void Unk258();
    virtual void Unk260();
    virtual void Unk268();
    virtual void Unk270();
    virtual void Unk278();
    virtual void Unk280();
    virtual void UpdateSoundCallBack(bool abEndLoop);
    virtual void Unk290();
    virtual void Unk298();
    virtual void Unk2A0();
    virtual void Unk2A8();
    virtual void Unk2B0();
    virtual void Unk2B8();
    virtual void Unk2C0();
    virtual void Unk2C8();
    virtual void Unk2D0();
    virtual void Unk2D8();
    virtual void Unk2E0();
    virtual void Unk2E8();
    virtual void Unk2F0();
    virtual void Unk2F8();
    virtual void Unk300();
    virtual void StopCurrentDialogue(bool abForce);
    virtual void Unk310();
    virtual void Unk318();
    virtual void Unk320();
    virtual void Unk328();
    virtual void Unk330();
    virtual void Unk338();
    virtual void Unk340();
    virtual void Unk348();
    virtual void Unk350();
    virtual void Unk358();
    virtual void Unk360();
    virtual void Unk368();
    virtual void Unk370();
    virtual void Unk378();
    virtual void Unk380();
    virtual void Unk388();
    virtual void Unk390();
    virtual void Unk398();
    virtual void Unk3A0();
    virtual void Unk3A8();
    virtual void Unk3B0();
    virtual void Unk3B8();
    virtual void Unk3C0();
    virtual void Unk3C8();
    virtual void Unk3D0();
    virtual void Unk3D8();
    virtual void Unk3E0();
    virtual void Unk3E8();
    virtual void Unk3F0();
    virtual void Unk3F8();
    virtual void Unk400();
    virtual void Unk408();
    virtual void Unk410();
    virtual void Unk418();
    virtual void Unk420();
    virtual void Unk428();
    virtual void Unk430();
    virtual void Unk438();
    virtual void Unk440();
    virtual void Unk448();
    virtual void Unk450();
    virtual void Unk458();
    virtual void Unk460();
    virtual void Unk468();
    virtual void Unk470();
    virtual void Unk478();
    virtual void Unk480();
    virtual void Unk488();
    virtual void Unk490();
    virtual void Unk498();
    virtual void Unk4A0();
    virtual void Unk4A8();
    virtual void Unk4B0();
    virtual void Unk4B8();
    virtual void Unk4C0();
    virtual void Unk4C8();
    virtual void Unk4D0();
    virtual void Unk4D8();
    virtual void Unk4E0();
    virtual void Unk4E8();
    virtual void Unk4F0();
    virtual void Unk4F8();
    virtual void Unk500();
    virtual void Unk508();
    virtual void Unk510();
    virtual void Unk518();
    virtual void Unk520();
    virtual void Unk528();
    virtual void Unk530();
    virtual void Unk538();
    virtual void Unk540();
    virtual void Unk548();
    virtual void Unk550();
    virtual void Unk558();
    virtual void Unk560();
    virtual void Unk568();
    virtual void Unk570();
    virtual void Unk578();
    virtual void Unk580();
    virtual void Unk588();
    virtual void Unk590();
    virtual void Unk598();
    virtual void Unk5A0();
    virtual void Unk5A8();
    virtual void Unk5B0();
    virtual void Unk5B8();
    virtual void Unk5C0();
    virtual void Unk5C8();
    virtual void Unk5D0();
    virtual void Unk5D8();
    virtual void Unk5E0();
    virtual void Unk5E8();
    virtual void Unk5F0();
    virtual void Unk5F8();
    virtual bool IsDead(bool abNotEssential) const;

    void* SourceFiles;
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};

// A handle: 21 bits of entry index, then 5 bits of age.  src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int I, int J>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& aRhs) : iBits(aRhs.iBits) {}

    unsigned int iBits;
};

// A handle to an object.  src: PC_PDB_2019 (BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle>
class BSPointerHandle : public Handle {
};

// The table of objects that handles point at.  src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >
template <class Handle>
class BSPointerHandleManager {
public:
    // src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::Entry
    struct Entry {
        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};

// src: PC_PDB_2019 HandleManager
class HandleManager : public BSPointerHandleManager<BSUntypedPointerHandle<21, 5> > {
};

// BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries.  src: PC_PDB_2019 (static member)
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry DAT_1438cd030[];

// Turns handles into objects.  src: PC_PDB_2019 BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>
template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
};

// src: PC_PDB_2019 (TESObjectREFR)
class BSSoundHandle;
class TESTopic;
class Actor;
class BGSSoundOutput;
class BGSSoundCategory;

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    bool VoiceSoundFunction(BSSoundHandle& arHandle, TESTopic* apTopic, Actor* apTarget, const BGSSoundOutput* apOutput, const BGSSoundCategory* apCategory);
};

// Points the smart pointer at the handle's object; clears a stale handle and the pointer.
// src: PC_PDB_2019 0x14000ab60
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = DAT_1438cd030[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
            aHandle.iBits = 0;
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}

// Points the smart pointer at the handle's object, or at nothing when the handle is null or stale.
// src: PC_PDB_2019 0x14000ac90
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = DAT_1438cd030[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}


class TESTopic;
class TESTopicInfo;
class BGSSoundOutput;
class BGSSoundCategory;
class Actor;

// src: PC_PDB_2019 (BSSimpleList)
template <class T> class BSSimpleList;

// src: PC_PDB_2019 (TOPIC_INFO_RESULT_SCRIPT)
enum TOPIC_INFO_RESULT_SCRIPT
{
    TOPIC_INFO_RESULT_SCRIPT_BEGIN = 0,
    TOPIC_INFO_RESULT_SCRIPT_END = 1
};

// src: PC_PDB_2019 (DialogueItem)
class DialogueItem
{
public:
    DialogueItem();
    ~DialogueItem();
    bool FirstResponse();
    void RunResult(TOPIC_INFO_RESULT_SCRIPT aeScript, bool abIgnoreIfPlayer);

    char lResponses[0x18];
    TESTopicInfo* pInfo;
    TESTopic* pTopic;
    void* pQuest;
    TESObjectREFR* pSpeaker;
    unsigned int CurrentResponse;
    bool bEndResponse;
    bool bCanSkip;
    bool bSubtitle;
};

// src: PC_PDB_2019 (TESTopic)
class TESTopic
{
public:
    DialogueItem* CreateDialogueItem(TESObjectREFR* apSpeaker, TESObjectREFR* apTarget, TESTopicInfo* apInfo, TESTopic* apParentTopic,
                                     BSSimpleList<DialogueItem*>* apList);
    bool InitDialogueItem(DialogueItem& arItem, TESObjectREFR* apSpeaker, TESObjectREFR* apTarget, TESTopicInfo* apInfo, TESTopic* apParentTopic,
                          BSSimpleList<DialogueItem*>* apList);
};

// src: PC_PDB_2019 (BSSoundHandle)
class BSSoundHandle
{
public:
    BSSoundHandle() : iSoundID(0xffffffff), bAssumeSuccess(false), eState(0) {}

    unsigned int iSoundID;
    bool bAssumeSuccess;
    unsigned char eState;
};

// src: PC_PDB_2019 (BGSDefaultObjectManager)
class BGSDefaultObjectManager
{
public:
    char pad000[0x20];
    TESForm* pObjectArray[394];
};

// src: PC_PDB_2019 (BSTSingletonImplicit<BGSDefaultObjectManager>)
template <class T> class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

enum PROCESS_TYPE
{
    PROCESS_TYPE_HIGH = 0
};

// src: PC_PDB_2019 (AIProcess)
class AIProcess
{
public:
    enum HEAD_TRACK_TYPE
    {
        HEAD_TRACK_TYPE_SCRIPT = 4
    };

    void ClearLipAnim(Actor* apActor);
    void ClearDialogTarget();
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetCurrentHeadTrackTarget(HEAD_TRACK_TYPE aeType) const;
    void ClearScriptHeadTrackTarget(Actor* apActor);
    void SetActionHeadTrackTarget(Actor* apActor, TESObjectREFR* apTarget);
    void ClearGreetingInfoData();
    bool ProcessGreet(Actor* apActor, TESTopic* apTopic, TESTopicInfo* apInfo, bool abA, bool abB, bool abC, bool abD);
    void SetDoingSayTo(bool abDoing);
};

// src: PC_PDB_2019 (ActorState)
class ActorState
{
public:
    virtual ~ActorState();

    unsigned int nMoveMode : 14;
    unsigned int nFlyState : 3;
    unsigned int nLifeState : 4;
    unsigned int nKnockState : 4;
    unsigned int nMeleeAttackState : 3;
    unsigned int bTalkingToPlayer : 1;
    unsigned int bForceRun : 1;
    unsigned int bForceSneak : 1;
    unsigned int bHeadTracking : 1;
    unsigned int uiFlags2;
};

// src: PC_PDB_2019 (Actor)
class Actor : public TESObjectREFR
{
public:


    bool GetEssential(bool abCheckProtected) const;
    PROCESS_TYPE GetCurrentProcessType() const;
    void VoiceSoundFunctionEx(BSSoundHandle& arHandle, TESTopic* apTopic, Actor* apTarget, BGSSoundOutput* apOutput, bool abA, bool abB, bool abC);
    static void SayToCallBack(void* apData, bool abDone);

    char pad030[0xf8];
    ActorState kActorState;
    char pad138[0x198];
    unsigned int m_uFlags;
    char pad2d4[0x2c];
    AIProcess* pCurrentProcess;
    char pad308[0x84];
    float fVoiceTimer;
};

// src: PC_PDB_2019 (PlayerCharacter)
class PlayerCharacter : public Actor
{
public:
    bool IsSleepingorResting();
};

// Actor::GetProcessLevel.
int FUN_140db8920(const Actor* apActor);
// TESObjectREFR::SetSayToTopic (topic form).
void FUN_14047f6e0(TESObjectREFR* apRef, TESTopic* apTopic);
// TESObjectREFR::SetSayToTopic (dialogue item).
void FUN_14047f6b0(TESObjectREFR* apRef, DialogueItem* apItem, void* apA, void* apB);

extern PlayerCharacter* DAT_145aa4388;

inline NiPointer<TESObjectREFR> LookupRefByHandle(const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& aHandle)
{
    NiPointer<TESObjectREFR> spRef;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(aHandle, spRef);
    return spRef;
}

namespace GameScript
{
// src: PC_PDB_2019 0x14140dfb0
void SayTopic(TESObjectREFR* apSelf, TESTopic* apTopic, TESTopicInfo* apInfo, Actor* apActor, TESObjectREFR* apTarget, bool abInsideHead)
{
    BGSSoundOutput* pOutput = abInsideHead ? reinterpret_cast<BGSSoundOutput*>(BSTSingletonImplicit<BGSDefaultObjectManager>::QInstance().pObjectArray[193]) : 0;
    Actor* pActor = (apSelf->cFormType == 0x41) ? static_cast<Actor*>(apSelf) : 0;
    if (pActor)
    {
        if (apTopic)
        {
            if (pActor->pCurrentProcess && !pActor->IsDead(true))
            {
                pActor->StopCurrentDialogue(false);
                pActor->fVoiceTimer = -1.0f;
                pActor->pCurrentProcess->ClearLipAnim(pActor);
                pActor->pCurrentProcess->ClearDialogTarget();
                if (pActor->GetCurrentProcessType() == PROCESS_TYPE_HIGH)
                {
                    NiPointer<TESObjectREFR> spcurrentScriptTarget =
                        LookupRefByHandle(pActor->pCurrentProcess->GetCurrentHeadTrackTarget(AIProcess::HEAD_TRACK_TYPE_SCRIPT));
                    pActor->pCurrentProcess->ClearScriptHeadTrackTarget(pActor);
                    pActor->pCurrentProcess->SetActionHeadTrackTarget(pActor, spcurrentScriptTarget);
                    pActor->pCurrentProcess->ClearGreetingInfoData();
                }
                else if (abInsideHead)
                {
                    BSSoundHandle ksoundHandle;
                    pActor->VoiceSoundFunctionEx(ksoundHandle, apTopic, pActor, pOutput, false, false, true);
                    Actor::SayToCallBack(reinterpret_cast<void*>(static_cast<uintptr_t>(pActor->iFormID)), true);
                    pActor->UpdateSoundCallBack(true);
                    return;
                }
                if (DAT_145aa4388->IsSleepingorResting() || FUN_140db8920(pActor) != 0
                    || (pActor->GetEssential(true) && pActor->kActorState.nLifeState == 7 && !(static_cast<bool>((pActor->m_uFlags >> 26) & 1))))
                {
                    DialogueItem voice;
                    if (apTopic->InitDialogueItem(voice, pActor, apTarget, apInfo, 0, 0))
                    {
                        voice.FirstResponse();
                        voice.RunResult(TOPIC_INFO_RESULT_SCRIPT_BEGIN, false);
                        voice.RunResult(TOPIC_INFO_RESULT_SCRIPT_END, false);
                    }
                }
                else
                {
                    pActor->pCurrentProcess->ProcessGreet(pActor, apTopic, apInfo, false, false, true, true);
                }
            }
            else if (pActor->pCurrentProcess)
            {
                pActor->pCurrentProcess->SetDoingSayTo(false);
            }
        }
    }
    else if (apTopic)
    {
        FUN_14047f6e0(apSelf, apTopic);
        DialogueItem* pItem = apTopic->CreateDialogueItem(apActor ? apActor : apSelf, apTarget, 0, 0, 0);
        if (pItem)
            FUN_14047f6b0(apSelf, pItem, 0, 0);
        BSSoundHandle ksoundHandle;
        apSelf->VoiceSoundFunction(ksoundHandle, apTopic, apActor, pOutput, 0);
    }
}
} // namespace GameScript
}   // namespace f4m_14140dfb0
