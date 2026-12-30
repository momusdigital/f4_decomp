// Functions of game/script/eventhandlers/BGSGameScriptAnimCallbackMgr in the original source (src: PDB 1.10.155).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include <intrin.h>
#include "Setting.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <functional>
#include "MemoryManager.h"
#include <new>
#include "BSFixedString.h"
#include "BSTEventSink.h"
#include "BSScrapArray.h"
#include "TESForm.h"
#include "BSIntrusiveRefCounted.h"
#include "BSScript_IVirtualMachine.h"
#include "BSTArray_inst.h"
#include "BSTSingletonSDM.h"
#include <emmintrin.h>
#include <string.h>
#include "shared/AlwaysMatch.h"
#include "shared/RefObj.h"
#include "shared/VarType.h"
#include "TESObjectREFR.h"
#include "BSTEventSource.h"
#include "shared/BSTScatterTableDefaultKVStorage.h"
#include "shared/BSTScatterTableHeapAllocator.h"
#include "BSHandleRefObject.h"
#include "types/BSAnimationGraphEvent.h"
#include "types/BSStorage.h"
#include "types/PositionPlayerEvent.h"
#include "types/BSAnimationGraphManager.h"
#include "shared/BSTObjectArenaScrapAllocBase.h"
#include "types/BSTObjectArenaScrapAlloc.h"
#include "shared/BSTScatterTableEntry.h"

// @f4 0x1412c8bb0  game/script/eventhandlers/BGSGameScriptAnimCallbackMgr.cpp:246
namespace ns_GameScript_Internal_LatentAnimationCallback_Send {
namespace BSScript
{
    struct TypeInfo
    {
        union
        {
            uint64_t raw;
            uint32_t type;
        };

        TypeInfo() throw() : raw(0) {}
        explicit TypeInfo(uint32_t rawType) throw() : raw(0) { type = rawType; }
        enum RawType { kNone = 0, kBool = 5 };
        RawType GetRawType() const throw();
    };

    struct Variable
    {
        explicit Variable(const TypeInfo& t) throw() : VarType(t), uiValue(0) {}
        ~Variable() throw() { Cleanup(); }

        void SetBool(bool b) throw()
        {
            if (VarType.GetRawType() == TypeInfo::kBool)
                uiValue = b ? 1 : 0;
        }

        TypeInfo VarType;
        uint64_t uiValue;
    private:
        void Cleanup() throw();
    };

    class IVirtualMachine
    {
    public:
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
        virtual void v48();
        virtual void ReturnFromLatent(uint32_t auiStackID, const Variable& arRetVal);
    };
}

namespace GameScript { namespace Internal {

class LatentAnimationCallback
{
public:
    void Send(bool abSuccess);

    uint32_t uiRefCount;
    uint32_t uiRemainingEvents;
    uint32_t uiStackID;
    uint32_t pad0c;
    BSScript::IVirtualMachine* pVM;
};

// src: PC_PDB_2019 0x1412c8bb0
void LatentAnimationCallback::Send(bool abSuccess)
{
    if (uiRemainingEvents)
        --uiRemainingEvents;
    if (uiRemainingEvents == 0)
    {
        BSScript::IVirtualMachine* vm = pVM;
        BSScript::Variable var(BSScript::TypeInfo(5));
        var.SetBool(abSuccess);
        vm->ReturnFromLatent(uiStackID, var);
    }
}

} }
}   // namespace ns_GameScript_Internal_LatentAnimationCallback_Send

// @f4 0x1412c8c60  game/script/eventhandlers/BGSGameScriptAnimCallbackMgr.cpp:259
namespace ns_GameScript_Internal_LatentAnimationCallback_Save {
struct BSIntrusiveRefCounted {
    mutable long refCount;
};

namespace BSScript {
class IVirtualMachine : public BSIntrusiveRefCounted {
public:
    virtual ~IVirtualMachine();
};
}

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer(const BSTSmartPointer& other) : ptr(nullptr)
    {
        if (other.ptr) {
            ptr = other.ptr;
            _InterlockedIncrement(&ptr->refCount);
        }
    }

    ~BSTSmartPointer()
    {
        if (ptr && _InterlockedDecrement(&ptr->refCount) == 0) {
            delete ptr;
        }
    }

    T* get() const { return ptr; }

private:
    T* ptr;
};

class GameVM {
public:
    typedef BSTSmartPointer<BSScript::IVirtualMachine> VMPtr;
    const VMPtr& GetVM() const { return pVM; }

private:
    unsigned char eventState[0xb0];
    VMPtr pVM;
};

extern GameVM* BSTSingletonSDMBase_pinstanceS_GameVM;

namespace BSStorageDefs {
enum ErrorCode { kSuccess = 0 };
enum SeekMode { kBegin, kCurrent, kEnd };

class StreamBuffer {
public:
    template <class T> void Write(const T& value)
    {
        memcpy(current, &value, sizeof(value));
        current += sizeof(value);
    }

private:
    size_t capacity;
    void* buffer;
    unsigned char* current;
};
}

class BSStorage : public BSIntrusiveRefCounted {
public:
    virtual ~BSStorage();
    virtual size_t GetSize() const = 0;
    virtual size_t GetPosition() const = 0;
    virtual BSStorageDefs::ErrorCode Seek(int64_t offset, BSStorageDefs::SeekMode origin) const = 0;
    virtual BSStorageDefs::ErrorCode Read(size_t size, unsigned char* data) const = 0;
    virtual BSStorageDefs::ErrorCode Write(size_t size, const unsigned char* data) = 0;

    bool UsesStreamBuffer() const { return useStreamBuffer && streamBuffer; }

    template <class T> bool WriteBuffered(const T& value)
    {
        if (PrepareStreamBuffer(sizeof(value)) != BSStorageDefs::kSuccess) {
            return false;
        }
        streamBuffer->Write(value);
        return true;
    }

    template <class T> bool WriteDirect(const T& value)
    {
        return Write(sizeof(value), reinterpret_cast<const unsigned char*>(&value)) == BSStorageDefs::kSuccess;
    }

protected:
    BSStorageDefs::ErrorCode PrepareStreamBuffer(size_t size);
    BSStorageDefs::StreamBuffer* streamBuffer;
    bool useStreamBuffer;
};

namespace GameScript {
namespace Internal {
class LatentAnimationCallback : public BSIntrusiveRefCounted {
public:
    bool Save(BSStorage& storage) const;

private:
    unsigned int pendingEvents;
    unsigned int stackID;
    GameVM::VMPtr pVM;
};

// src: PC_PDB_2019 0x1412c8c60
bool LatentAnimationCallback::Save(BSStorage& arkStorage) const
{
    const GameVM::VMPtr vm = BSTSingletonSDMBase_pinstanceS_GameVM->GetVM();
    if (pVM.get() != vm.get()) {
        return false;
    }

    const unsigned int events = pendingEvents;
    if (arkStorage.UsesStreamBuffer()) {
        if (!arkStorage.WriteBuffered(events)) {
            return false;
        }
    } else if (!arkStorage.WriteDirect(events)) {
        return false;
    }

    const unsigned int id = stackID;
    if (arkStorage.UsesStreamBuffer()) {
        if (!arkStorage.WriteBuffered(id)) {
            return false;
        }
    } else if (!arkStorage.WriteDirect(id)) {
        return false;
    }
    return true;
}
}
}
}   // namespace ns_GameScript_Internal_LatentAnimationCallback_Save

// @f4 0x1412c8e20  game/script/eventhandlers/BGSGameScriptAnimCallbackMgr.cpp:283
namespace ns_GameScript_Internal_AnimationEventCallback_Send {
extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_GameVM;
extern unsigned char sOnAnimationEventC[];
extern __declspec(thread) int etMemContextS;

class BSFixedString
{
public:
    const char* data;
    BSFixedString() : data(nullptr) {}
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();
};

class IVirtualMachine
{
public:
    void** vftable;
    volatile long refCount;
};

class GameVM
{
public:
    uint8_t pad0[0xb0];
    IVirtualMachine* pPtr;
};

class TESForm
{
public:
    void** vftable;
    static TESForm* GetFormByNumericID(unsigned int formID);
};


class AnimationEventArguments
{
public:
    TESObjectREFR* pSender;
    BSFixedString sEventName;
    IVirtualMachine* rVM;
    AnimationEventArguments(TESObjectREFR* sender, const BSFixedString& name, IVirtualMachine* vm)
        : pSender(sender), sEventName(name), rVM(vm)
    {
    }
};

class StdFunctionResult
{
public:
    uint8_t storage[0x18];
    void* impl;
};

class RefCountedCallback
{
public:
    void** vftable;
    volatile long refCount;
};

class CallbackSmartPtr
{
public:
    void* ptr;
};

struct VmScope
{
    IVirtualMachine* ptr;
};

struct TagScope
{
    int saved;
};

extern "C" void BSCore_CreateThreadScrapFunction_AnimationEventArguments(StdFunctionResult* result, AnimationEventArguments* args);

namespace GameScript { namespace Internal {

// Animation event callback; sends the script event to the target object.  // src: PC_PDB_2019 0x1412c8e20
class AnimationEventCallback
{
public:
    uint32_t refCount;
    uint8_t pad0[4];
    void* pTargetObj;
    uint32_t uiSenderFormID;
    uint8_t pad1[4];
    BSFixedString sEventName;

    void Send() const;  // src: PC_PDB_2019 0x1412c8e20
};

void AnimationEventCallback::Send() const  // src: PC_PDB_2019 0x1412c8e20
{
    VmScope vm = { nullptr };
    IVirtualMachine* ptr = ((GameVM*)BSTSingletonSDMBase_pinstanceS_GameVM)->pPtr;
    if (ptr != nullptr)
    {
        vm.ptr = ptr;
        _InterlockedIncrement(&ptr->refCount);
    }

    TESForm* form = TESForm::GetFormByNumericID(uiSenderFormID);
    if (form != nullptr)
    {
        TESObjectREFR* sender = ((TESObjectREFR* (__fastcall *)(TESForm*))form->vftable[0x198 / 8])(form);
        if (sender != nullptr)
        {
            TagScope tag = { etMemContextS };
            etMemContextS = 0x12;
            {
                AnimationEventArguments args(sender, sEventName, vm.ptr);
                StdFunctionResult result;
                BSCore_CreateThreadScrapFunction_AnimationEventArguments(&result, &args);

                CallbackSmartPtr callback = { nullptr };
                void** vt = vm.ptr->vftable;
                ((void (__fastcall *)(IVirtualMachine*, void*, const void*, const StdFunctionResult*, CallbackSmartPtr*))vt[0x168 / 8])(
                    vm.ptr, (void*)&pTargetObj, (const void*)&sOnAnimationEventC, &result, &callback);

                RefCountedCallback* callbackObj = (RefCountedCallback*)callback.ptr;
                if (callbackObj != nullptr && _InterlockedDecrement(&callbackObj->refCount) == 0)
                    ((void (**)(void*, int))*(void***)callbackObj)[0](callbackObj, 1);

                void* impl = result.impl;
                if (impl != nullptr)
                {
                    ((void (**)(void*, bool))*(void***)impl)[0x20 / 8](impl, impl != &result);
                    result.impl = nullptr;
                }
            }
            etMemContextS = tag.saved;
        }
    }

    if (vm.ptr != nullptr && _InterlockedDecrement(&vm.ptr->refCount) == 0)
        ((void (**)(void*, int))*(void***)vm.ptr)[0](vm.ptr, 1);
}

}}
}   // namespace ns_GameScript_Internal_AnimationEventCallback_Send

// @f4 0x1412c8f90  game/script/eventhandlers/BGSGameScriptAnimCallbackMgr.cpp:299
namespace ns_GameScript_Internal_AnimationEventCallback_SendGraphDead {
class BSFixedString
{
public:
    BSFixedString(const BSFixedString& arString);
    ~BSFixedString();

private:
    void* pData;
};

// A reference count kept inside the object.
class BSIntrusiveRefCounted
{
public:
    volatile long uiRefCount;
};

struct BSTSmartPointerIntrusiveRefCount
{
};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pObject(0) {}
    BSTSmartPointer(const BSTSmartPointer& arOther) : pObject(0)
    {
        T* pNew = arOther.pObject;
        if (pNew)
        {
            pObject = pNew;
            _InterlockedIncrement(&pNew->uiRefCount);
        }
    }
    ~BSTSmartPointer()
    {
        T* pOld = pObject;
        if (pOld && _InterlockedDecrement(&pOld->uiRefCount) == 0)
            delete pOld;
    }

    T* operator->() const { return pObject; }
    T* get() const { return pObject; }

private:
    T* pObject;
};

// A std::function whose callable lives on the thread's scrap heap.  src: PC_PDB_2019 (class name)
template <class F>
class BSTThreadScrapFunction : public std::function<F>
{
};

template <class T>
class BSScrapArray;


namespace BSScript
{
    class Object;
    class Variable;

    // Called when a queued script call returns.
    class IStackCallbackFunctor : public BSIntrusiveRefCounted
    {
    public:
        virtual ~IStackCallbackFunctor();
    };

    // The script virtual machine. Only the slot this function uses is named.
    class IVirtualMachine : public BSIntrusiveRefCounted
    {
    public:
        virtual ~IVirtualMachine();
        // Slots 1 to 44 are not used here.
        virtual void UnknownVirtual008(); virtual void UnknownVirtual010(); virtual void UnknownVirtual018();
        virtual void UnknownVirtual020(); virtual void UnknownVirtual028(); virtual void UnknownVirtual030();
        virtual void UnknownVirtual038(); virtual void UnknownVirtual040(); virtual void UnknownVirtual048();
        virtual void UnknownVirtual050(); virtual void UnknownVirtual058(); virtual void UnknownVirtual060();
        virtual void UnknownVirtual068(); virtual void UnknownVirtual070(); virtual void UnknownVirtual078();
        virtual void UnknownVirtual080(); virtual void UnknownVirtual088(); virtual void UnknownVirtual090();
        virtual void UnknownVirtual098(); virtual void UnknownVirtual0A0(); virtual void UnknownVirtual0A8();
        virtual void UnknownVirtual0B0(); virtual void UnknownVirtual0B8(); virtual void UnknownVirtual0C0();
        virtual void UnknownVirtual0C8(); virtual void UnknownVirtual0D0(); virtual void UnknownVirtual0D8();
        virtual void UnknownVirtual0E0(); virtual void UnknownVirtual0E8(); virtual void UnknownVirtual0F0();
        virtual void UnknownVirtual0F8(); virtual void UnknownVirtual100(); virtual void UnknownVirtual108();
        virtual void UnknownVirtual110(); virtual void UnknownVirtual118(); virtual void UnknownVirtual120();
        virtual void UnknownVirtual128(); virtual void UnknownVirtual130(); virtual void UnknownVirtual138();
        virtual void UnknownVirtual140(); virtual void UnknownVirtual148(); virtual void UnknownVirtual150();
        virtual void UnknownVirtual158(); virtual void UnknownVirtual160();
        virtual bool DispatchMethodCall(const BSTSmartPointer<Object>& arObject, const BSFixedString& arFunctionName,
                                        const BSTThreadScrapFunction<bool(BSScrapArray<Variable>&)>& arArgs,
                                        const BSTSmartPointer<IStackCallbackFunctor>& arCallback);
    };
}


template <class Traits> struct BSTSingletonSDMBase : Traits, Traits::Allocator {};

struct InputEnableLayerDestroyedEvent;
struct TESFormDeleteEvent;
struct TESFormIDRemapEvent;
struct TESInitScriptEvent;
struct TESResolveNPCTemplatesEvent;
struct TESUniqueIDChangeEvent;

namespace BSScript
{
    struct StatsEvent;

    class IClientVM
    {
    public:
        virtual ~IClientVM();
    };

    class IStackCallbackSaveInterface
    {
    public:
        virtual ~IStackCallbackSaveInterface();
    };
}

namespace GameScript
{
    struct StatsEvent;
}

// The game's script VM front end. Only the field this function uses is declared.
class GameVM : public BSScript::IClientVM, public BSScript::IStackCallbackSaveInterface,
    public BSTEventSink<BSScript::StatsEvent>, public BSTEventSink<InputEnableLayerDestroyedEvent>,
    public BSTEventSink<PositionPlayerEvent>, public BSTEventSink<TESFormDeleteEvent>,
    public BSTEventSink<TESFormIDRemapEvent>, public BSTEventSink<TESInitScriptEvent>,
    public BSTEventSink<TESResolveNPCTemplatesEvent>, public BSTEventSink<TESUniqueIDChangeEvent>,
    public BSTSingletonSDM<GameVM, BSTSingletonSDMOpStaticBuffer>, public BSTEventSource<GameScript::StatsEvent>
{
public:
    BSTSmartPointer<BSScript::IVirtualMachine> pImpl;   // +0xB0
};

extern GameVM* BSTSingletonSDMBase_pinstanceS_GameVM;   // GameVM::pinstanceS
extern BSFixedString sOnAnimationEventUnregisteredC;   // sOnAnimationEventUnregisteredC

class TESForm
{
public:
    // Unknown virtuals keep their offsets in the table.
    virtual ~TESForm();
    virtual void UnknownVirtual008(); virtual void UnknownVirtual010(); virtual void UnknownVirtual018();
    virtual void UnknownVirtual020(); virtual void UnknownVirtual028(); virtual void UnknownVirtual030();
    virtual void UnknownVirtual038(); virtual void UnknownVirtual040(); virtual void UnknownVirtual048();
    virtual void UnknownVirtual050(); virtual void UnknownVirtual058(); virtual void UnknownVirtual060();
    virtual void UnknownVirtual068(); virtual void UnknownVirtual070(); virtual void UnknownVirtual078();
    virtual void UnknownVirtual080(); virtual void UnknownVirtual088(); virtual void UnknownVirtual090();
    virtual void UnknownVirtual098(); virtual void UnknownVirtual0A0(); virtual void UnknownVirtual0A8();
    virtual void UnknownVirtual0B0(); virtual void UnknownVirtual0B8(); virtual void UnknownVirtual0C0();
    virtual void UnknownVirtual0C8(); virtual void UnknownVirtual0D0(); virtual void UnknownVirtual0D8();
    virtual void UnknownVirtual0E0(); virtual void UnknownVirtual0E8(); virtual void UnknownVirtual0F0();
    virtual void UnknownVirtual0F8(); virtual void UnknownVirtual100(); virtual void UnknownVirtual108();
    virtual void UnknownVirtual110(); virtual void UnknownVirtual118(); virtual void UnknownVirtual120();
    virtual void UnknownVirtual128(); virtual void UnknownVirtual130(); virtual void UnknownVirtual138();
    virtual void UnknownVirtual140(); virtual void UnknownVirtual148(); virtual void UnknownVirtual150();
    virtual void UnknownVirtual158(); virtual void UnknownVirtual160(); virtual void UnknownVirtual168();
    virtual void UnknownVirtual170(); virtual void UnknownVirtual178(); virtual void UnknownVirtual180();
    virtual void UnknownVirtual188(); virtual void UnknownVirtual190();
    // Returns the form as a reference: null in TESForm, the object itself in TESObjectREFR.
    virtual TESObjectREFR* UnknownVirtual198();

    static TESForm* GetFormByNumericID(unsigned int auiFormID);
};

// The memory contexts the game files allocations under; their names are not known here.
enum MEM_CONTEXT
{
};

// Files the thread's allocations under one memory context while it lives.  src: PC_PDB_2019 0x1400078e0 (constructor)
class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT eContext, bool bUnknown, const char* pFile, int iLine)
        : eOldContext(static_cast<MEM_CONTEXT>(etMemContextS))
    {
        etMemContextS = eContext;
    }
    ~AutoMemContext() { etMemContextS = eOldContext; }

    MEM_CONTEXT eOldContext;
};

namespace GameScript
{
    namespace
    {
        // The arguments of an animation event script call (a class in the game's RTTI). Field names are guesses.
        class AnimationEventArguments
        {
        public:
            TESObjectREFR* pSender;
            BSFixedString sEventName;
            BSScript::IVirtualMachine* pVM;
        };
    }

    namespace Internal
    {
        class AnimationEventCallback : public BSIntrusiveRefCounted
        {
        public:
            void SendGraphDead() const;

            BSTSmartPointer<BSScript::Object> pTargetObj;   // +0x08
            unsigned int uiSenderFormID;                    // +0x10
            BSFixedString sEventName;                       // +0x18
        };
    }
}

// BSCore::CreateThreadScrapFunction<bool(BSScrapArray<BSScript::Variable>&), GameScript::`anonymous namespace'::AnimationEventArguments>
BSTThreadScrapFunction<bool(BSScrapArray<BSScript::Variable>&)> BSCore_CreateThreadScrapFunction_AnimationEventArguments(
    const GameScript::AnimationEventArguments& arFunctor);

// src: PC_PDB_2019 0x1412c8f90
void GameScript::Internal::AnimationEventCallback::SendGraphDead() const
{
    BSTSmartPointer<BSScript::IVirtualMachine> spVM(BSTSingletonSDMBase_pinstanceS_GameVM->pImpl);
    TESForm* pForm = TESForm::GetFormByNumericID(uiSenderFormID);
    if (pForm)
    {
        TESObjectREFR* pRef = pForm->UnknownVirtual198();
        if (pRef)
        {
            AutoMemContext kMemContext(static_cast<MEM_CONTEXT>(18), false, 0, 0);
            AnimationEventArguments kArgs = { pRef, sEventName, spVM.get() };
            BSTThreadScrapFunction<bool(BSScrapArray<BSScript::Variable>&)> kFunctor = BSCore_CreateThreadScrapFunction_AnimationEventArguments(kArgs);
            spVM->DispatchMethodCall(pTargetObj, sOnAnimationEventUnregisteredC, kFunctor, BSTSmartPointer<BSScript::IStackCallbackFunctor>());
        }
    }
}
}   // namespace ns_GameScript_Internal_AnimationEventCallback_SendGraphDead

// @f4 0x1412c9190  game/script/eventhandlers/BGSGameScriptAnimCallbackMgr.cpp:328
namespace ns_GameScript_Internal_AnimationEventCallback_Load {

class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();

private:
    const char* data;
};

namespace BSStorageDefs {
    enum ErrorCode { kSuccess };
    enum SeekMode { kBegin, kCurrent, kEnd };
}

class BSStorage : public BSIntrusiveRefCounted {
public:
    virtual ~BSStorage();
    virtual size_t GetSize() const = 0;
    virtual size_t GetPosition() const = 0;
    virtual BSStorageDefs::ErrorCode Seek(int64_t offset, BSStorageDefs::SeekMode origin) const = 0;
    virtual BSStorageDefs::ErrorCode Read(size_t bytes, unsigned char* buffer) const = 0;

    template <class T>
    T ReadValue(bool& success) const
    {
        T value;
        T result = T();
        const BSStorageDefs::ErrorCode error = Read(sizeof(T), reinterpret_cast<unsigned char*>(&value));
        if (error == BSStorageDefs::kSuccess)
            result = value;
        success = error == BSStorageDefs::kSuccess;
        return result;
    }
};

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer(const BSTSmartPointer& source) : pointer(nullptr)
    {
        if (source.pointer) {
            pointer = source.pointer;
            pointer->IncRef();
        }
    }

    ~BSTSmartPointer()
    {
        if (pointer)
            pointer->DecRef();
    }

    T* operator->() const { return pointer; }

private:
    T* pointer;
};

namespace BSScript {
class Object;
class TypeInfo;
struct IHandleReaderWriter;

class IVMSaveLoadInterface {
public:
    virtual ~IVMSaveLoadInterface();
    virtual bool SaveGame(BSStorage&, const IHandleReaderWriter&, bool) = 0;
    virtual bool LoadGame(const BSStorage&, const IHandleReaderWriter&, bool&, bool&) = 0;
    virtual void SaveVersionMismatch(BSStorage&) = 0;
    virtual unsigned short GetLoadVersion() const = 0;
    virtual void CleanupSave() = 0;
    virtual void CleanupLoad() = 0;
    virtual void DropAllRunningData() = 0;
    virtual uint64_t GetSaveHandleForObject(const Object*) const = 0;
    virtual uint64_t GetSaveHandleForArray() const = 0;
    virtual bool GetObjectBySaveHandle(uint64_t, BSTSmartPointer<Object>&) const = 0;
    virtual bool GetObjectBySaveHandle(uint64_t, const TypeInfo&, BSTSmartPointer<Object>&) const = 0;
};

class ICachedErrorMessage {
public:
    ICachedErrorMessage();
    virtual ~ICachedErrorMessage();
    virtual void GetMessage(BSFixedString&) const = 0;
};

namespace Internal {
template <class T>
class CachedErrorMessageImpl : public ICachedErrorMessage {
public:
    explicit CachedErrorMessageImpl(T text) : message(text) {}
    virtual void GetMessage(BSFixedString&) const;

private:
    T message;
    mutable BSFixedString cachedMessage;
};
}

class ErrorLogger {
public:
    enum Severity { kInfo, kWarning, kError };
};

class IVirtualMachine {
public:
    void IncRef() { _InterlockedIncrement(&refCount); }
    void DecRef()
    {
        if (_InterlockedDecrement(&refCount) == 0)
            vtable->Destroy(this, 1);
    }

    void PostCachedErrorToLogger(const ICachedErrorMessage& message, ErrorLogger::Severity severity) const
    {
        vtable->PostCachedErrorToLogger(this, message, severity);
    }

private:
    struct VTable {
        void* (*Destroy)(IVirtualMachine*, unsigned int);
        const void* precedingMethods[60];
        void (*PostCachedErrorToLogger)(const IVirtualMachine*, const ICachedErrorMessage&, ErrorLogger::Severity);
    };

    const VTable* vtable;
    mutable long refCount;
};
}

class GameVM {
public:
    typedef BSTSmartPointer<BSScript::IVirtualMachine> VMPtr;
    const VMPtr& GetVM() const { return pVM; }

private:
    unsigned char eventState[0xb0];
    VMPtr pVM;
};

extern GameVM* BSTSingletonSDMBase_pinstanceS_GameVM;
extern "C" const char str_Object_with_save_ID_0x_016I64X_is_missin[];
int FormatTextBuffer(char* buffer, size_t capacity, const char* format, ...);

namespace GameScript {
namespace Internal {
class AnimationEventCallback : public BSIntrusiveRefCounted {
public:
    bool Load(const BSScript::IVMSaveLoadInterface&, const BSStorage&, bool&);

private:
    BSTSmartPointer<BSScript::Object> pTargetObj;
    unsigned int uiSenderFormID;
    BSFixedString sEventName;
};

// src: PC_PDB_2019 0x1412c9190
bool AnimationEventCallback::Load(const BSScript::IVMSaveLoadInterface& aSaveLoadInterface, const BSStorage& aStorage,
    bool& arValidObject)
{
    bool readSucceeded;
    const uint64_t id = aStorage.ReadValue<uint64_t>(readSucceeded);
    if (readSucceeded && !aSaveLoadInterface.GetObjectBySaveHandle(id, pTargetObj)) {
        arValidObject = false;
        char errorBuffer[1024];
        FormatTextBuffer(errorBuffer, sizeof(errorBuffer), str_Object_with_save_ID_0x_016I64X_is_missin, id);
        const GameVM::VMPtr vm = BSTSingletonSDMBase_pinstanceS_GameVM->GetVM();
        const BSScript::Internal::CachedErrorMessageImpl<char*> error(errorBuffer);
        vm->PostCachedErrorToLogger(error, BSScript::ErrorLogger::kError);
    }
    return readSucceeded;
}
}
}
}   // namespace ns_GameScript_Internal_AnimationEventCallback_Load

// @f4 0x1412c9510  game/script/eventhandlers/BGSGameScriptAnimCallbackMgr.cpp:390
namespace ns_GameScript_Internal_CallbackList_ReceivedGraphDead {
// Releases every pending call record (finishing the ones nobody waits on any more), then empties the
// table of named script entries.

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

// Returns a block to the engine heap, setting the heap up first if needed.
inline void FreeToEngineHeap(void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Instance_cbuffer.Deallocate(block, false);
}

// Files the thread's allocations under another memory context while it lives.
struct ContextScope {
    ContextScope(uint32_t value) : saved(etMemContextS) { etMemContextS = value; }
    ~ContextScope() { etMemContextS = saved; }
    uint32_t saved;
};

class BSFixedString
{
public:
    ~BSFixedString();

    const char* data;
};

namespace BSScript
{
    struct TypeInfo
    {
        enum RawType
        {
            kNone = 0,
            kBool = 5  // src: reasoned name
        };

        union
        {
            uint32_t rawType;
            uint64_t data;
        };

        explicit TypeInfo(uint32_t type)
        {
            data = 0;
            rawType = type;
        }
        TypeInfo(const TypeInfo& other) { data = other.data; }
    };

    class Variable;
}

void BSScript_Variable_Cleanup(BSScript::Variable* var);

namespace BSScript
{
    class Variable
    {
    public:
        Variable() : type(TypeInfo::kNone), value(0) {}
        ~Variable() { BSScript_Variable_Cleanup(this); }

        TypeInfo type;
        uint64_t value;
    };
}

// The script machine a call record reports back to; the class is not identified yet.
class IVirtualMachine
{
public:
    virtual ~IVirtualMachine();
    virtual void Unk01() = 0;
    virtual void Unk02() = 0;
    virtual void Unk03() = 0;
    virtual void Unk04() = 0;
    virtual void Unk05() = 0;
    virtual void Unk06() = 0;
    virtual void Unk07() = 0;
    virtual void Unk08() = 0;
    virtual void Unk09() = 0;
    virtual void Unk0A() = 0;
    virtual void Unk0B() = 0;
    virtual void Unk0C() = 0;
    virtual void Unk0D() = 0;
    virtual void Unk0E() = 0;
    virtual void Unk0F() = 0;
    virtual void Unk10() = 0;
    virtual void Unk11() = 0;
    virtual void Unk12() = 0;
    virtual void Unk13() = 0;
    virtual void Unk14() = 0;
    virtual void Unk15() = 0;
    virtual void Unk16() = 0;
    virtual void Unk17() = 0;
    virtual void Unk18() = 0;
    virtual void Unk19() = 0;
    virtual void Unk1A() = 0;
    virtual void Unk1B() = 0;
    virtual void Unk1C() = 0;
    virtual void Unk1D() = 0;
    virtual void Unk1E() = 0;
    virtual void Unk1F() = 0;
    virtual void Unk20() = 0;
    virtual void Unk21() = 0;
    virtual void Unk22() = 0;
    virtual void Unk23() = 0;
    virtual void Unk24() = 0;
    virtual void Unk25() = 0;
    virtual void Unk26() = 0;
    virtual void Unk27() = 0;
    virtual void Unk28() = 0;
    virtual void Unk29() = 0;
    virtual void Unk2A() = 0;
    virtual void Unk2B() = 0;
    virtual void Unk2C() = 0;
    virtual void Unk2D() = 0;
    virtual void Unk2E() = 0;
    virtual void Unk2F() = 0;
    virtual void Unk30() = 0;
    virtual void Unk31(uint32_t stackID, const BSScript::Variable* result) = 0;

    long refCount;
    uint32_t pad0C;
};

// A pending call: the machine to answer and how many waiters are left.
struct Unknown_Call
{
    ~Unknown_Call()
    {
        IVirtualMachine* held = vm;
        if (held && _InterlockedDecrement(&held->refCount) == 0) {
            delete held;
        }
    }

    long refCount;
    uint32_t waiters;
    uint32_t stackID;
    uint32_t pad0C;
    IVirtualMachine* vm;
};

// A counted pointer to a pending call.
struct Unknown_CallPtr
{
    ~Unknown_CallPtr()
    {
        Unknown_Call* held = call;
        if (held && _InterlockedDecrement(&held->refCount) == 0) {
            held->~Unknown_Call();
            FreeToEngineHeap(held);
        }
    }

    Unknown_Call* call;
};

// A reference-counted object; the class is not identified yet.
class Unknown_Object;

int BSScript_Object_DecRef(Unknown_Object* object);
void BSScript_Object_dtor(Unknown_Object* object);

// Holds a reference to an Unknown_Object.
class Unknown_Ref {
public:
    ~Unknown_Ref()
    {
        Unknown_Object* held = object;
        if (held && !BSScript_Object_DecRef(held)) {
            BSScript_Object_dtor(held);
            FreeToEngineHeap(held);
        }
    }

    Unknown_Object* object;
};

// A named table value holding an object reference.
struct Unknown_Value
{
    long refCount;
    uint32_t pad04;
    Unknown_Ref object;
    uint64_t unk10;
    BSFixedString name;
};

struct Unknown_Entry
{
    uint32_t key;
    uint32_t pad04;
    Unknown_Value* value;
    Unknown_Entry* next;
};

class Unknown_Table
{
public:
    uint32_t unk00;
    uint32_t capacity;
    uint32_t free;
    uint32_t lastFree;
    uint64_t unk10;
    uint64_t unk18;
    Unknown_Entry* entries;
};

int GameScript_GraphDeadFunctor(uint32_t key, Unknown_Value** value);
void BSTScatterTableBase_ForEachImpl_AnimationEventCallback_ForEachResult(Unknown_Table* table, int (*visit)(uint32_t key, Unknown_Value** value));
void BSTScatterTableKernel_NoOpFunctor_AnimationEventCallback(Unknown_Entry* entry, Unknown_Value** value);

struct CallbackList
{
    uint64_t unk00;
    uint64_t unk08;
    BSTArrayHeapAllocator calls;
    BSTArrayBase callCount;
    uint32_t pad24;
    uint64_t unk28;
    Unknown_Table table;
    void ReceivedGraphDead();
};

void CallbackList::ReceivedGraphDead()
{
    ContextScope context(18);
    for (uint32_t i = 0; i < callCount.size; ++i) {
        Unknown_Call* call = static_cast<Unknown_Call**>(calls.data)[i];
        if (call->waiters) {
            --call->waiters;
        }
        if (call->waiters == 0) {
            BSScript::Variable result; result.type = BSScript::TypeInfo(BSScript::TypeInfo::kBool);
            call->vm->Unk31(call->stackID, &result);
        }
    }
    Unknown_CallPtr* items = static_cast<Unknown_CallPtr*>(calls.data);
    if (items) {
        uint32_t count = callCount.size;
        for (uint32_t i = 0; i < count; ++i) {
            items[i].~Unknown_CallPtr();
        }
        calls.Deallocate();
        callCount.size = 0;
    }
    Unknown_Table* table = &this->table;
    BSTScatterTableBase_ForEachImpl_AnimationEventCallback_ForEachResult(table, GameScript_GraphDeadFunctor);
    Unknown_Entry* entry = table->entries;
    if (entry) {
        uint32_t i = table->capacity;
        while (i) {
            --i;
            if (entry->next) {
                BSTScatterTableKernel_NoOpFunctor_AnimationEventCallback(entry, &entry->value);
                Unknown_Value* held = entry->value;
                entry->next = 0;
                if (held && _InterlockedDecrement(&held->refCount) == 0) {
                    held->~Unknown_Value();
                    FreeToEngineHeap(held);
                }
            }
            ++entry;
        }
    } else {
        table->capacity = 0;
    }
    table->free = table->capacity;
    table->lastFree = table->capacity;
}
}   // namespace ns_GameScript_Internal_CallbackList_ReceivedGraphDead

// @f4 0x1412c9950  game/script/eventhandlers/BGSGameScriptAnimCallbackMgr.cpp:432
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_GameScript_Internal_CallbackList_Load {
#define BSTARRAY_SPECIAL_MEMBERS

namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, uint64_t value, unsigned int seed);
}

namespace BSStringPool {
class Entry;
}

class BSFixedString {
public:
    BSFixedString(const BSFixedString& asOther);
    ~BSFixedString();

    BSStringPool::Entry* pData;
};

template <class T0, class T1>
struct BSTDefaultScatterTable;

struct BSTSmartPointerIntrusiveRefCount {
    template <class T>
    static void Acquire(T* object) { object->IncRef(); }
    template <class T>
    static __forceinline void Release(T* object)
    {
        if (!object->DecRef())
            delete object;
    }
};

template <class T, class Manager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(const BSTSmartPointer& other) : pPtr(other.pPtr)
    {
        if (pPtr)
            Manager::Acquire(pPtr);
    }
    ~BSTSmartPointer()
    {
        T* object = pPtr;
        if (object)
            Manager::Release(object);
    }
    BSTSmartPointer& operator=(const BSTSmartPointer& other)
    {
        T* previous = pPtr;
        if (previous != other.pPtr) {
            T* object = other.pPtr;
            if (object)
                Manager::Acquire(object);
            pPtr = object;
            if (previous)
                Manager::Release(previous);
        }
        return *this;
    }
    BSTSmartPointer& operator=(T* object)
    {
        if (object != pPtr) {
            T* previous = pPtr;
            if (object)
                Manager::Acquire(object);
            pPtr = object;
            if (previous)
                Manager::Release(previous);
        }
        return *this;
    }
    T* operator->() const { return pPtr; }

    T* pPtr;
};

class BSIntrusiveRefCounted {
public:
    BSIntrusiveRefCounted() : uiRefCount(0) {}
    void IncRef() { _InterlockedIncrement(&uiRefCount); }
    unsigned int DecRef() { return _InterlockedDecrement(&uiRefCount); }

    long uiRefCount;
};

namespace BSScript {
class IVMSaveLoadInterface;

class Object {
public:
    static void operator delete(void* memory) { MemoryManager::Instance().Deallocate(memory, false); }

    ~Object();
    void IncRef();
    unsigned int DecRef();
};

class IVirtualMachine : public BSIntrusiveRefCounted {
public:
    virtual ~IVirtualMachine();
};
}

namespace BSStorageDefs {
enum ErrorCode {
    kNone
};
}

class BSStorage : public BSIntrusiveRefCounted {
public:
    virtual ~BSStorage();
    virtual uint64_t GetSize() const;
    virtual uint64_t GetPosition() const;
    virtual int Seek(uint64_t aOffset, int aSeekMode) const;
    virtual int Read(uint64_t aNumBytes, void* apBytes) const;

    BSStorageDefs::ErrorCode ReadString(BSFixedString& asString, bool abUnk) const;

    void* upStreamBuffer;
    bool UseStreamBuffer;
};

struct BSTScatterTableDefaultKVStorage {
    template <class E>
    static auto GetKey(const E& entry) -> decltype((entry.first)) { return entry.first; }
    template <class E>
    static auto GetValue(E& entry) -> decltype((entry.second)) { return entry.second; }
    template <class E, class K, class V>
    static void Construct(E& entry, const K& key, const V& value)
    {
        entry.first = key;
        entry.second = value;
    }
};

template <class K, class V, class Storage>
struct BSTScatterTableEntry {
    bool IsEmpty() const { return !next; }
    const K& GetKey() const { return Storage::GetKey(*this); }
    V& GetValue() { return Storage::GetValue(*this); }
    BSTScatterTableEntry* GetNext() const { return next; }
    void SetNext(BSTScatterTableEntry* entry) { next = entry; }
    void Construct(const K& key, const V& value, BSTScatterTableEntry* nextEntry)
    {
        Storage::Construct(*this, key, value);
        next = nextEntry;
    }
    void Relocate(const BSTScatterTableEntry& other) { memcpy_s(this, sizeof(BSTScatterTableEntry), &other, sizeof(other)); }

    K first;
    V second;
    BSTScatterTableEntry* next;
};

template <class K>
struct BSTScatterTableDefaultHashPolicy {
    static bool Equal(const K& left, const K& right) { return left == right; }
    static unsigned int Hash(const K& key)
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, reinterpret_cast<uint64_t>(key), 0);
        return hash;
    }
};

template <class T>
inline bool ReadValue(const BSStorage& aStorage, T& arValue)
{
    __declspec(align(8)) T value;   // Q14: aligned so each read temporary gets its own stack slot, as in the game
    if (aStorage.Read(sizeof(T), &value) == 0) {
        arValue = value;
        return true;
    }
    return false;
}

template <class E>
struct BSTScatterTableHeapAllocator {
    uint64_t unk00;
    E* entries;
};

template <class K, class V, class Storage, class HashPolicy, class Allocator, unsigned int MinSize>
struct BSTScatterTableTraits {
    typedef K Key;
    typedef V Value;
    typedef Allocator AllocatorType;
    typedef HashPolicy Hasher;
    typedef BSTScatterTableEntry<K, V, Storage> Entry;
};

template <class Traits>
class BSTScatterTableKernel {
public:
    typedef typename Traits::Key Key;
    typedef typename Traits::Value Value;
    typedef typename Traits::Entry Entry;

    struct NoOpPreviousValueFunctor {
        void operator()(const Value&) const {}
    };

    Entry* GetEntry(Entry* table, unsigned int hash) const { return table + (hash & (size - 1)); }

    Entry* GetNewEntry();

    template <class F>
    bool SetAt(Entry* table, unsigned int hash, const Key& key, const Value& value, F& functor);

    uint32_t unk00;
    uint32_t size;
    uint32_t freeCount;
    uint32_t lastFree;
    Entry* sentinel;
};

// @f4-second-body 0x1412ceb20
template <class Traits>
template <class F>
bool BSTScatterTableKernel<Traits>::SetAt(Entry* table, unsigned int hash, const Key& key, const Value& value, F& functor)
{
    if (table) {
        Entry* entry = GetEntry(table, hash);
        if (entry->IsEmpty()) {
            entry->Construct(key, value, sentinel);
            --freeCount;
            return true;
        }

        Entry* current = entry;
        do {
            if (Traits::Hasher::Equal(current->GetKey(), key)) {
                functor(current->GetValue());
                current->GetValue() = value;
                return true;
            }
            current = current->GetNext();
        } while (current != sentinel);

        Entry* fresh = GetNewEntry();
        if (fresh) {
            Entry* home = GetEntry(table, Traits::Hasher::Hash(entry->GetKey()));
            if (entry == home) {
                fresh->Construct(key, value, entry->GetNext());
                entry->SetNext(fresh);
            } else {
                while (home->GetNext() != entry)
                    home = home->GetNext();
                fresh->Relocate(*entry);
                home->SetNext(fresh);
                entry->Construct(key, value, sentinel);
            }
            return true;
        }
        return false;
    }
    return false;
}

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::AllocatorType {
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    __forceinline void SetAt(const typename Kernel::Key& key, const typename Kernel::Value& value)
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->entries, hash, key, value, functor))
            Rehash();
    }

private:
    void Rehash();
};

template <class K, class V, template <class, class> class Table>
class BSTHashMap {
public:
    __forceinline void SetAt(const K& key, const V& value) { table.SetAt(key, value); }

    uint64_t unk00;
    BSTScatterTableBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> > table;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    void Add(const T& item)
    {
        uint32_t index = AddUninitialized(BSTArrayAllocatorFunctor<Allocator>(this), this->capacity, sizeof(T));
        if (index != 0xFFFFFFFF) {
            T* slot = &static_cast<T*>(this->data)[index];
            if (slot)
                new (slot) T(item);
        }
    }
};

namespace GameScript {
namespace Internal {

class LatentAnimationCallback : public BSIntrusiveRefCounted {
public:
    static void* operator new(size_t size) { return MemoryManager::Instance().Allocate(size, 0, false); }
    static void operator delete(void* memory) { MemoryManager::Instance().Deallocate(memory, false); }

    LatentAnimationCallback() : uiEventCount(0), uiStackID(0) {}
    bool Load(const BSStorage& aStorage);

    unsigned int uiEventCount;
    unsigned int uiStackID;
    BSTSmartPointer<BSScript::IVirtualMachine, BSTSmartPointerIntrusiveRefCount> spVM;
};

class AnimationEventCallback : public BSIntrusiveRefCounted {
public:
    static void* operator new(size_t size) { return MemoryManager::Instance().Allocate(size, 0, false); }
    static void operator delete(void* memory) { MemoryManager::Instance().Deallocate(memory, false); }

    AnimationEventCallback(unsigned int auiSenderFormID, const BSFixedString& asEventName)
        : uiSenderFormID(auiSenderFormID), sEventName(asEventName) {}
    bool Load(const BSScript::IVMSaveLoadInterface& aSaveLoadInterface, const BSStorage& aStorage, bool& arValidObject);

    BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> spObject;
    unsigned int uiSenderFormID;
    BSFixedString sEventName;
};

class CallbackList : public BSIntrusiveRefCounted {
public:
    bool Load(const BSScript::IVMSaveLoadInterface& aSaveLoadInterface, const BSStorage& aStorage, bool& arDataValid);

    unsigned int uiSenderFormID;
    BSFixedString sEventName;
    BSTArray<BSTSmartPointer<LatentAnimationCallback, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator> kLatentCallbacks;
    BSTHashMap<BSScript::Object*, BSTSmartPointer<AnimationEventCallback, BSTSmartPointerIntrusiveRefCount>, BSTDefaultScatterTable> kEventCallbacks;
};

}
}

// src: PC_PDB_2019 0x1412c9950
bool GameScript::Internal::CallbackList::Load(BSScript::IVMSaveLoadInterface const& aSaveLoadInterface, BSStorage const& aStorage, bool& arDataValid)
{
    unsigned int uiCount = 0;
    bool bResult;
    if (aStorage.ReadString(sEventName, false) == 0)
        bResult = ReadValue(aStorage, uiCount);
    else
        bResult = false;

    BSTSmartPointer<LatentAnimationCallback, BSTSmartPointerIntrusiveRefCount> splatentCallback;
    for (unsigned int i = 0; i < uiCount; ++i) {
        if (!bResult)
            break;
        splatentCallback = new LatentAnimationCallback();
        bResult = splatentCallback->Load(aStorage);
        if (bResult)
            kLatentCallbacks.Add(splatentCallback);
    }

    bResult = bResult && ReadValue(aStorage, uiCount);

    BSTSmartPointer<AnimationEventCallback, BSTSmartPointerIntrusiveRefCount> speventCallback;
    for (unsigned int j = 0; j < uiCount; ++j) {
        if (!bResult)
            break;
        bool validObject = true;
        speventCallback = new AnimationEventCallback(uiSenderFormID, sEventName);
        bResult = speventCallback->Load(aSaveLoadInterface, aStorage, validObject);
        bool bValid = validObject;   // Q14: copy read once after the call, as in the game
        if (bResult && bValid) {
            BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> spObject;
            spObject = speventCallback->spObject;
            BSScript::Object* pKey = spObject.pPtr;
            kEventCallbacks.SetAt(pKey, speventCallback);
        }
        arDataValid = arDataValid && bValid;
    }
    return bResult;
}
}   // namespace ns_GameScript_Internal_CallbackList_Load
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x1412ca160  game/script/eventhandlers/BGSGameScriptAnimCallbackMgr.cpp:525
namespace ns_GameScript_Internal_AnimationCallbacks_AddLatent {
// src: PC_PDB_2019 0x1412ca160

extern "C" {
    extern __declspec(thread) uint32_t etMemContextS;
    void* GameScript_Internal_CallbackList_scalar_deleting_dtor(void* apObj, unsigned int auiFlags);
}

namespace BSCRC32 {
    void GenerateCRC(unsigned int& auiCRC, uint64_t aulData, unsigned int auiSeed);
}


class BSIntrusiveRefCounted {
public:
    volatile long uiRefCount;
};

template<class T>
struct BSTSmartPointerIntrusiveRefCount {
    static __forceinline void Acquire(T* apObj) {
        _InterlockedIncrement(&apObj->uiRefCount);
    }
    static __forceinline void Release(T* apObj) {
        if (_InterlockedDecrement(&apObj->uiRefCount) == 0) {
            GameScript_Internal_CallbackList_scalar_deleting_dtor(apObj, 1);
        }
    }
};

template<class T, template<class> class RefCountPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* pPtr;

    __forceinline BSTSmartPointer() : pPtr(0) {}

    __forceinline BSTSmartPointer(T* apObj) : pPtr(apObj) {
        if (pPtr) {
            RefCountPolicy<T>::Acquire(pPtr);
        }
    }

    __forceinline ~BSTSmartPointer() {
        if (pPtr) {
            RefCountPolicy<T>::Release(pPtr);
        }
    }

    __forceinline void SetPtr(T* apNew) {
        if (pPtr != apNew) {
            if (pPtr) {
                RefCountPolicy<T>::Release(pPtr);
            }
            if (apNew) {
                RefCountPolicy<T>::Acquire(apNew);
            }
            pPtr = apNew;
        }
    }

    __forceinline BSTSmartPointer(const BSTSmartPointer& arOther) : pPtr(arOther.pPtr) {
        if (pPtr) {
            RefCountPolicy<T>::Acquire(pPtr);
        }
    }
    __forceinline void Swap(BSTSmartPointer& arOther) {
        T* pTmp = pPtr;
        pPtr = arOther.pPtr;
        arOther.pPtr = pTmp;
    }
    __forceinline BSTSmartPointer& operator=(const BSTSmartPointer& arOther) {
        if (pPtr != arOther.pPtr) {
            BSTSmartPointer tmp(arOther);
            Swap(tmp);
        }
        return *this;
    }

    __forceinline BSTSmartPointer& operator=(T* apNew) {
        SetPtr(apNew);
        return *this;
    }

    __forceinline operator bool() const {
        return pPtr != 0;
    }

    __forceinline T* operator->() const {
        return pPtr;
    }
};

struct MemoryContextTracker {
    uint32_t uiPrevContext;
    __forceinline MemoryContextTracker(uint32_t auiContext) : uiPrevContext(etMemContextS) {
        etMemContextS = auiContext;
    }
    __forceinline ~MemoryContextTracker() {
        etMemContextS = uiPrevContext;
    }
};


template<class Key>
struct BSTScatterTableDefaultHashPolicy {};

template<class Key, class Value, class Storage>
struct BSTScatterTableEntry {
    Key key;
    Value value;
    BSTScatterTableEntry* pNext;
};


template<class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int InitialSize>
struct BSTScatterTableTraits {};

template<class Traits>
struct BSTScatterTableKernel;

template<class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int InitialSize>
struct BSTScatterTableKernel<BSTScatterTableTraits<Key, Value, Storage, HashPolicy, Allocator, InitialSize> > {
    typedef BSTScatterTableEntry<Key, Value, Storage> Entry;

    uint32_t uiPad00;
    uint32_t uiSize;
    uint32_t uiFreeCount;
    uint32_t uiFreeOffset;
    Entry* pSentinel;

    struct NoOpPreviousValueFunctor {};

    template<class Functor>
    bool SetAt(Entry* apEntries, unsigned int auiHash, const Key& aKey, const Value& aValue, Functor& aFunctor) {
        if (!apEntries || uiFreeCount == 0) {
            return false;
        }
        Entry* pBucket = &apEntries[auiHash & (uiSize - 1)];
        if (pBucket->pNext == 0) {
            pBucket->key = aKey;
            pBucket->value = aValue;
            pBucket->pNext = pSentinel;
            --uiFreeCount;
            return true;
        }
        Entry* pCur = pBucket;
        do {
            if (pCur->key.pData == aKey.pData) {
                (void)aFunctor;
                pCur->value = aValue;
                return true;
            }
            pCur = pCur->pNext;
        } while (pCur && pCur != pSentinel);

        Entry* pFree = 0;
        for (uint32_t i = 0; i < uiSize; ++i) {
            uint32_t idx = (uiFreeOffset + i) & (uiSize - 1);
            if (apEntries[idx].pNext == 0) {
                pFree = &apEntries[idx];
                uiFreeOffset = (idx + 1) & (uiSize - 1);
                break;
            }
        }
        if (!pFree) {
            return false;
        }
        pFree->key = aKey;
        pFree->value = aValue;
        pFree->pNext = pBucket->pNext;
        pBucket->pNext = pFree;
        --uiFreeCount;
        return true;
    }
};

template<class Traits>
struct BSTScatterTableBase;

template<class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int InitialSize>
struct BSTScatterTableBase<BSTScatterTableTraits<Key, Value, Storage, HashPolicy, Allocator, InitialSize> >
    : public BSTScatterTableKernel<BSTScatterTableTraits<Key, Value, Storage, HashPolicy, Allocator, InitialSize> > {
    typedef BSTScatterTableTraits<Key, Value, Storage, HashPolicy, Allocator, InitialSize> Traits;
    typedef BSTScatterTableKernel<Traits> Kernel;
    typedef BSTScatterTableEntry<Key, Value, Storage> Entry;

    uint64_t uiPad18;
    Entry* pEntries;

private:
    void Rehash();

public:
    __forceinline Entry* FindEntry(const Key& aKey) const {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, *reinterpret_cast<const uint64_t*>(&aKey), 0);
        Entry* pResult = 0;
        Entry* pTable = pEntries;
        if (pTable) {
            Entry* pEntry = &pTable[uiHash & (this->uiSize - 1)];
            if (pEntry && pEntry->pNext) {
                do {
                    if (pEntry->key.pData == aKey.pData) {
                        pResult = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != this->pSentinel);
            }
        }
        return pResult;
    }

    __forceinline bool GetAt(const Key& aKey, Value& arOut) const {
        Entry* pEntry = FindEntry(aKey);
        bool bFound = (pEntry != 0);
        if (bFound) {
            arOut = pEntry->value;
        }
        return bFound;
    }

    __forceinline void Insert(const Key& aKey, const Value& aValue) {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, *reinterpret_cast<const uint64_t*>(&aKey), 0);
        unsigned int h = uiHash;
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(pEntries, h, aKey, aValue, functor)) {
            Rehash();
        }
    }
};

namespace GameScript {
namespace Internal {

class LatentAnimationCallback : public BSIntrusiveRefCounted {};

class CallbackList : public BSIntrusiveRefCounted {
public:
    uint8_t pad04[0x54];

    CallbackList(unsigned int auiFormID, const BSFixedString& asEventName);
    void AddLatent(const BSTSmartPointer<LatentAnimationCallback, BSTSmartPointerIntrusiveRefCount>& apCallback);
};

typedef BSTScatterTableTraits<
    BSFixedString,
    BSTSmartPointer<CallbackList, BSTSmartPointerIntrusiveRefCount>,
    BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<BSFixedString>,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSTSmartPointer<CallbackList, BSTSmartPointerIntrusiveRefCount>, BSTScatterTableDefaultKVStorage> >,
    8
> CallbackTableTraits;

class AnimationCallbacks : public BSTEventSink<BSAnimationGraphEvent>, public BSIntrusiveRefCounted {
public:
    unsigned int uiFormID;
    uint64_t uiPad10;
    BSTScatterTableBase<CallbackTableTraits> kCallbackList;

    void AddLatent(const BSFixedString& asEventName, const BSTSmartPointer<LatentAnimationCallback, BSTSmartPointerIntrusiveRefCount>& apCallback);
};

// src: PC_PDB_2019 0x1412ca160
void AnimationCallbacks::AddLatent(
    const BSFixedString& asEventName,
    const BSTSmartPointer<LatentAnimationCallback, BSTSmartPointerIntrusiveRefCount>& apCallback)
{
    BSTSmartPointer<CallbackList, BSTSmartPointerIntrusiveRefCount> klist;
    BSTScatterTableBase<CallbackTableTraits>* pMap = &kCallbackList;
    if (!pMap->GetAt(asEventName, klist) || !klist) {
        MemoryContextTracker tracker(0x12);
        CallbackList* pMem = static_cast<CallbackList*>(MemoryManager::Instance().Allocate(sizeof(CallbackList), 0, false));
        CallbackList* pNew = pMem ? new (pMem) CallbackList(uiFormID, asEventName) : 0;
        klist = pNew;
        pMap->Insert(asEventName, klist);
    }
    klist->AddLatent(apCallback);
}

} // namespace Internal
} // namespace GameScript
}   // namespace ns_GameScript_Internal_AnimationCallbacks_AddLatent

// @f4 0x1412ca360  game/script/eventhandlers/BGSGameScriptAnimCallbackMgr.cpp:540
namespace ns_GameScript_Internal_AnimationCallbacks_AddEvent {
extern "C" {
    extern __declspec(thread) uint32_t etMemContextS;
    void* GameScript_Internal_CallbackList_scalar_deleting_dtor(void* apObj, unsigned int auiFlags);
}

namespace BSCRC32 {
    void GenerateCRC(unsigned int& auiCRC, uint64_t aulData, unsigned int auiSeed);
}


class BSIntrusiveRefCounted {
public:
    volatile long uiRefCount;
};

template<class T>
struct BSTSmartPointerIntrusiveRefCount {
    static __forceinline void Acquire(T* apObj) {
        _InterlockedIncrement(&apObj->uiRefCount);
    }
    static __forceinline void Release(T* apObj) {
        if (_InterlockedDecrement(&apObj->uiRefCount) == 0) {
            GameScript_Internal_CallbackList_scalar_deleting_dtor(apObj, 1);
        }
    }
};

template<class T, template<class> class RefCountPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* pPtr;

    __forceinline BSTSmartPointer() : pPtr(0) {}

    __forceinline BSTSmartPointer(T* apObj) : pPtr(apObj) {
        if (pPtr) {
            RefCountPolicy<T>::Acquire(pPtr);
        }
    }

    __forceinline ~BSTSmartPointer() {
        if (pPtr) {
            RefCountPolicy<T>::Release(pPtr);
        }
    }

    __forceinline void SetPtr(T* apNew) {
        if (pPtr != apNew) {
            if (pPtr) {
                RefCountPolicy<T>::Release(pPtr);
            }
            if (apNew) {
                RefCountPolicy<T>::Acquire(apNew);
            }
            pPtr = apNew;
        }
    }

    __forceinline BSTSmartPointer(const BSTSmartPointer& arOther) : pPtr(arOther.pPtr) {
        if (pPtr) {
            RefCountPolicy<T>::Acquire(pPtr);
        }
    }
    __forceinline void Swap(BSTSmartPointer& arOther) {
        T* pTmp = pPtr;
        pPtr = arOther.pPtr;
        arOther.pPtr = pTmp;
    }
    __forceinline BSTSmartPointer& operator=(const BSTSmartPointer& arOther) {
        if (pPtr != arOther.pPtr) {
            BSTSmartPointer tmp(arOther);
            Swap(tmp);
        }
        return *this;
    }

    __forceinline BSTSmartPointer& operator=(T* apNew) {
        SetPtr(apNew);
        return *this;
    }

    __forceinline operator bool() const {
        return pPtr != 0;
    }

    __forceinline T* operator->() const {
        return pPtr;
    }
};

struct MemoryContextTracker {
    uint32_t uiPrevContext;
    __forceinline MemoryContextTracker(uint32_t auiContext) : uiPrevContext(etMemContextS) {
        etMemContextS = auiContext;
    }
    __forceinline ~MemoryContextTracker() {
        etMemContextS = uiPrevContext;
    }
};


template<class Key>
struct BSTScatterTableDefaultHashPolicy {};

template<class Key, class Value, class Storage>
struct BSTScatterTableEntry {
    Key key;
    Value value;
    BSTScatterTableEntry* pNext;
};


template<class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int InitialSize>
struct BSTScatterTableTraits {};

template<class Traits>
struct BSTScatterTableKernel;

template<class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int InitialSize>
struct BSTScatterTableKernel<BSTScatterTableTraits<Key, Value, Storage, HashPolicy, Allocator, InitialSize> > {
    typedef BSTScatterTableEntry<Key, Value, Storage> Entry;

    uint32_t uiPad00;
    uint32_t uiSize;
    uint32_t uiFreeCount;
    uint32_t uiFreeOffset;
    Entry* pSentinel;

    struct NoOpPreviousValueFunctor {};

    template<class Functor>
    bool SetAt(Entry* apEntries, unsigned int auiHash, const Key& aKey, const Value& aValue, Functor& aFunctor) {
        if (!apEntries || uiFreeCount == 0) {
            return false;
        }
        Entry* pBucket = &apEntries[auiHash & (uiSize - 1)];
        if (pBucket->pNext == 0) {
            pBucket->key = aKey;
            pBucket->value = aValue;
            pBucket->pNext = pSentinel;
            --uiFreeCount;
            return true;
        }
        Entry* pCur = pBucket;
        do {
            if (pCur->key.pData == aKey.pData) {
                (void)aFunctor;
                pCur->value = aValue;
                return true;
            }
            pCur = pCur->pNext;
        } while (pCur && pCur != pSentinel);

        Entry* pFree = 0;
        for (uint32_t i = 0; i < uiSize; ++i) {
            uint32_t idx = (uiFreeOffset + i) & (uiSize - 1);
            if (apEntries[idx].pNext == 0) {
                pFree = &apEntries[idx];
                uiFreeOffset = (idx + 1) & (uiSize - 1);
                break;
            }
        }
        if (!pFree) {
            return false;
        }
        pFree->key = aKey;
        pFree->value = aValue;
        pFree->pNext = pBucket->pNext;
        pBucket->pNext = pFree;
        --uiFreeCount;
        return true;
    }
};

template<class Traits>
struct BSTScatterTableBase;

template<class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int InitialSize>
struct BSTScatterTableBase<BSTScatterTableTraits<Key, Value, Storage, HashPolicy, Allocator, InitialSize> >
    : public BSTScatterTableKernel<BSTScatterTableTraits<Key, Value, Storage, HashPolicy, Allocator, InitialSize> > {
    typedef BSTScatterTableTraits<Key, Value, Storage, HashPolicy, Allocator, InitialSize> Traits;
    typedef BSTScatterTableKernel<Traits> Kernel;
    typedef BSTScatterTableEntry<Key, Value, Storage> Entry;

    uint64_t uiPad18;
    Entry* pEntries;

private:
    void Rehash();

public:
    __forceinline Entry* FindEntry(const Key& aKey) const {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, *reinterpret_cast<const uint64_t*>(&aKey), 0);
        Entry* pResult = 0;
        Entry* pTable = pEntries;
        if (pTable) {
            Entry* pEntry = &pTable[uiHash & (this->uiSize - 1)];
            if (pEntry && pEntry->pNext) {
                do {
                    if (pEntry->key.pData == aKey.pData) {
                        pResult = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != this->pSentinel);
            }
        }
        return pResult;
    }

    __forceinline bool GetAt(const Key& aKey, Value& arOut) const {
        Entry* pEntry = FindEntry(aKey);
        bool bFound = (pEntry != 0);
        if (bFound) {
            arOut = pEntry->value;
        }
        return bFound;
    }

    __forceinline void Insert(const Key& aKey, const Value& aValue) {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, *reinterpret_cast<const uint64_t*>(&aKey), 0);
        unsigned int h = uiHash;
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(pEntries, h, aKey, aValue, functor)) {
            Rehash();
        }
    }
};

namespace BSScript {
class Object : public BSIntrusiveRefCounted {};
}

namespace GameScript {
namespace Internal {

// A ref-counted list of the script callbacks registered for one animation event.
class CallbackList : public BSIntrusiveRefCounted {
public:
    uint32_t unk04;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;

    CallbackList(unsigned int auiFormID, const BSFixedString& asEventName);
    void AddEvent(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>& apCallback);
};

typedef BSTScatterTableTraits<
    BSFixedString,
    BSTSmartPointer<CallbackList, BSTSmartPointerIntrusiveRefCount>,
    BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<BSFixedString>,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSTSmartPointer<CallbackList, BSTSmartPointerIntrusiveRefCount>, BSTScatterTableDefaultKVStorage> >,
    8
> CallbackTableTraits;

class AnimationCallbacks : public BSTEventSink<BSAnimationGraphEvent>, public BSIntrusiveRefCounted {
public:
    unsigned int uiFormID;
    uint64_t uiPad10;
    BSTScatterTableBase<CallbackTableTraits> kCallbackList;

    void AddEvent(const BSFixedString& asEventName, const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>& apTargetObj);
};

// src: PC_PDB_2019 0x1412ca360
void AnimationCallbacks::AddEvent(
    const BSFixedString& asEventName,
    const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>& apTargetObj)
{
    BSTSmartPointer<CallbackList, BSTSmartPointerIntrusiveRefCount> klist;
    BSTScatterTableBase<CallbackTableTraits>* pMap = &kCallbackList;
    if (!pMap->GetAt(asEventName, klist) || !klist) {
        MemoryContextTracker tracker(0x12);
        CallbackList* pMem = static_cast<CallbackList*>(MemoryManager::Instance().Allocate(sizeof(CallbackList), 0, false));
        CallbackList* pNew = pMem ? new (pMem) CallbackList(uiFormID, asEventName) : 0;
        klist = pNew;
        pMap->Insert(asEventName, klist);
    }
    klist->AddEvent(apTargetObj);
}

} // namespace Internal
} // namespace GameScript
}   // namespace ns_GameScript_Internal_AnimationCallbacks_AddEvent

// @f4 0x1412ca560  game/script/eventhandlers/BGSGameScriptAnimCallbackMgr.cpp:555
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_GameScript_Internal_AnimationCallbacks_RemoveEvent {
#define BSTARRAY_SPECIAL_MEMBERS

namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, uint64_t value, unsigned int seed);
}

namespace BSStringPool {
class Entry;
}

extern __declspec(thread) unsigned int etMemContextS;

class AutoMemContext {
public:
    AutoMemContext(uint32_t context) : previous(etMemContextS) { etMemContextS = context; }
    ~AutoMemContext() { etMemContextS = previous; }

    uint32_t previous;
};

template <class T0, class T1, template <class, class> class T2>
class BSTHashMap;
template <class T0, class T1>
struct BSTDefaultScatterTable;


struct BSTSmartPointerIntrusiveRefCount {
    template <class T>
    static void Acquire(T* object) { object->IncRef(); }
    template <class T>
    static __forceinline void Release(T* object)
    {
        if (!object->DecRef())
            object->GameScript_Internal_CallbackList_scalar_deleting_dtor(1);
    }
};

template <class T, class Manager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer()
    {
        T* object = pPtr;
        if (object)
            Manager::Release(object);
    }
    __forceinline BSTSmartPointer& operator=(const BSTSmartPointer& other)
    {
        T* previous = pPtr;
        if (previous != other.pPtr) {
            T* object = other.pPtr;
            if (object)
                Manager::Acquire(object);
            pPtr = object;
            if (previous)
                Manager::Release(previous);
        }
        return *this;
    }
    BSTSmartPointer& operator=(T* object)
    {
        T* previous = pPtr;
        if (object != previous) {
            if (object)
                Manager::Acquire(object);
            pPtr = object;
            if (previous)
                Manager::Release(previous);
        }
        return *this;
    }
    T* operator->() const { return pPtr; }

    T* pPtr;
};

class BSIntrusiveRefCounted {
public:
    BSIntrusiveRefCounted() : uiRefCount(0) {}
    void IncRef() { _InterlockedIncrement(&uiRefCount); }
    unsigned int DecRef() { return _InterlockedDecrement(&uiRefCount); }

    long uiRefCount;
};


namespace BSScript {
class Object;
}


template <class K, class V, class Storage>
struct BSTScatterTableEntry {
    bool IsEmpty() const { return !next; }
    const K& GetKey() const { return Storage::GetKey(*this); }
    V& GetValue() { return Storage::GetValue(*this); }
    BSTScatterTableEntry* GetNext() const { return next; }
    void SetNext(BSTScatterTableEntry* entry) { next = entry; }
    void Construct(const K& key, const V& value, BSTScatterTableEntry* nextEntry)
    {
        Storage::Construct(*this, key, value);
        next = nextEntry;
    }
    void Relocate(const BSTScatterTableEntry& other) { memcpy_s(this, sizeof(BSTScatterTableEntry), &other, sizeof(other)); }

    K first;
    V second;
    BSTScatterTableEntry* next;
};

template <class K>
struct BSTScatterTableDefaultHashPolicy {
    static bool Equal(const K& left, const K& right) { return left.pData == right.pData; }
    static unsigned int Hash(const K& key)
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, reinterpret_cast<uint64_t>(key.pData), 0);
        return hash;
    }
};

template <class E>
struct BSTScatterTableHeapAllocator {
    uint64_t unk00;
    E* entries;
};

template <class K, class V, class Storage, class HashPolicy, class Allocator, unsigned int MinSize>
struct BSTScatterTableTraits {
    typedef K Key;
    typedef V Value;
    typedef Allocator AllocatorType;
    typedef HashPolicy Hasher;
    typedef BSTScatterTableEntry<K, V, Storage> Entry;
};

template <class Traits>
class BSTScatterTableKernel {
public:
    typedef typename Traits::Key Key;
    typedef typename Traits::Value Value;
    typedef typename Traits::Entry Entry;

    struct NoOpPreviousValueFunctor {
        void operator()(const Value&) const {}
    };

    Entry* GetEntry(Entry* table, unsigned int hash) const { return table + (hash & (size - 1)); }

    Entry* GetAt(Entry* table, unsigned int hash, const Key& key) const
    {
        Entry* found = 0;
        if (table) {
            Entry* entry = GetEntry(table, hash);
            if (entry && entry->next) {
                do {
                    if (Traits::Hasher::Equal(entry->first, key)) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        return found;
    }

    template <class T>
    __forceinline bool GetAt(Entry* table, unsigned int hash, const Key& key, T& value) const
    {
        Entry* entry = GetAt(table, hash, key);
        bool found = entry != 0;
        if (found)
            value = entry->second;
        return found;
    }

    Entry* GetNewEntry();

    template <class F>
    bool SetAt(Entry* table, unsigned int hash, const Key& key, const Value& value, F& functor);

    uint32_t unk00;
    uint32_t size;
    uint32_t freeCount;
    uint32_t lastFree;
    Entry* sentinel;
};

// @f4-second-body 0x1412ced10
template <class Traits>
template <class F>
bool BSTScatterTableKernel<Traits>::SetAt(Entry* table, unsigned int hash, const Key& key, const Value& value, F& functor)
{
    if (table) {
        Entry* entry = GetEntry(table, hash);
        if (entry->IsEmpty()) {
            entry->Construct(key, value, sentinel);
            --freeCount;
            return true;
        }

        Entry* current = entry;
        do {
            if (Traits::Hasher::Equal(current->GetKey(), key)) {
                functor(current->GetValue());
                current->GetValue() = value;
                return true;
            }
            current = current->GetNext();
        } while (current != sentinel);

        Entry* fresh = GetNewEntry();
        if (fresh) {
            Entry* home = GetEntry(table, Traits::Hasher::Hash(entry->GetKey()));
            if (entry == home) {
                fresh->Construct(key, value, entry->GetNext());
                entry->SetNext(fresh);
            } else {
                while (home->GetNext() != entry)
                    home = home->GetNext();
                fresh->Relocate(*entry);
                home->SetNext(fresh);
                entry->Construct(key, value, sentinel);
            }
            return true;
        }
        return false;
    }
    return false;
}

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::AllocatorType {
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    __forceinline bool GetAtImpl(const typename Kernel::Key& key, typename Kernel::Value& value) const
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        return Kernel::GetAt(this->entries, hash, key, value);
    }

    __forceinline void SetAt(const typename Kernel::Key& key, const typename Kernel::Value& value)
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->entries, hash, key, value, functor))
            Rehash();
    }

private:
    void Rehash();
};

template <class K, class V, class Table>
struct BSTHashMapTraits {
    typedef K Key;
};

template <class Traits>
class BSTHashMapBase {
public:
    bool Remove(const typename Traits::Key& key);
};

template <class K, class V, template <class, class> class Table>
class BSTHashMap : public BSTHashMapBase<BSTHashMapTraits<K, V, Table<K, V> > > {
public:
    __forceinline bool GetAt(const K& key, V& value) const { return table.GetAtImpl(key, value); }
    void SetAt(const K& key, const V& value) { table.SetAt(key, value); }

    uint64_t unk00;
    BSTScatterTableBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> > table;
};


namespace GameScript {
namespace Internal {

class LatentAnimationCallback;

class CallbackList : public BSIntrusiveRefCounted {
public:
    static void* operator new(size_t size) { return MemoryManager::Instance().Allocate(size, 0, false); }
    static void operator delete(void* memory) { MemoryManager::Instance().Deallocate(memory, false); }

    CallbackList(unsigned int auiFormID, const BSFixedString& asEventName);
    void AddLatent(const BSTSmartPointer<LatentAnimationCallback, BSTSmartPointerIntrusiveRefCount>& apCallback);
    void RemoveEvent(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>& apTargetObj);
    void* GameScript_Internal_CallbackList_scalar_deleting_dtor(unsigned int auiFlags);

    struct LatentArray : public BSTArrayHeapAllocator, public BSTArrayBase {
        ~LatentArray() { Clear(true); }
        void Clear(bool abFree);
    };
    struct EventMap {
        ~EventMap() { KillTable(true); }
        void KillTable(bool abFree);
        uint64_t unk00;
        uint32_t unk08;
        uint32_t size;
        uint32_t freeCount;
        uint32_t lastFree;
        void* sentinel;
        uint64_t unk20;
        void* entries;
    };

    unsigned int uiFormID;
    BSFixedString sEventName;
    LatentArray kLatents;
    EventMap kEvents;
};

class AnimationCallbacks : public BSTEventSink<BSAnimationGraphEvent>, public BSIntrusiveRefCounted {
public:
    void AddLatent(const BSFixedString& asEventName, const BSTSmartPointer<LatentAnimationCallback, BSTSmartPointerIntrusiveRefCount>& apCallback);

    unsigned int uiFormID;
    BSTHashMap<BSFixedString, BSTSmartPointer<CallbackList, BSTSmartPointerIntrusiveRefCount>, BSTDefaultScatterTable> kCallbackList;
public:
    void RemoveEvent(const BSFixedString& asEventName, const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>& apTargetObj);
};


}
}

// src: PC_PDB_2019 0x1412ca560
void GameScript::Internal::AnimationCallbacks::RemoveEvent(BSFixedString const& asEventName, BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount> const& apTargetObj)
{
    BSTSmartPointer<CallbackList, BSTSmartPointerIntrusiveRefCount> spList;
    if (kCallbackList.GetAt(asEventName, spList) && spList.pPtr) {
        AutoMemContext context(0x12);
        spList->RemoveEvent(apTargetObj);
        if (spList->kLatents.size == 0 && spList->kEvents.size - spList->kEvents.freeCount == 0)
            kCallbackList.Remove(asEventName);
    }
}
}   // namespace ns_GameScript_Internal_AnimationCallbacks_RemoveEvent
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x1412ca700  game/script/eventhandlers/BGSGameScriptAnimCallbackMgr.cpp:576
namespace ns_GameScript_Internal_AnimationCallbacks_ReceivedEvent {
class BSFixedString {
public:
  const char *data;
  ~BSFixedString();
};
void BSFixedString_operator_assign(BSFixedString *, const BSFixedString &);
void BSCRC32_GenerateCRC_uint64(unsigned *, size_t, unsigned);
extern BSFixedString FixedStrings_strGraphDeleting;
extern __declspec(thread) unsigned etMemContextS;

namespace GameScript {
namespace Internal {
struct CallbackList {
  long refCount;
  unsigned uiSenderFormID;
  BSFixedString sEventName;
  void *latentStorage;
  unsigned latentCapacity, latentAllocator;
  unsigned latentCount, latentState;
  void *eventPolicy;
  unsigned eventFlags, eventCapacity, eventFree;
  unsigned EventCount() const { return eventCapacity - eventFree; }
};
void GameScript_Internal_CallbackList_scalar_deleting_dtor(CallbackList *, unsigned);
void GameScript_Internal_CallbackList_ReceivedGraphDead(CallbackList *);
void GameScript_Internal_CallbackList_ReceivedEvent(CallbackList *);

struct CallbackPointer {
  CallbackList *value;
  CallbackPointer() : value(0) {}
  static void Release(CallbackList *list) {
    if (list && !_InterlockedDecrement(&list->refCount))
      GameScript_Internal_CallbackList_scalar_deleting_dtor(list, 1);
  }
  ~CallbackPointer() { Release(value); }
  void Set(CallbackList *list) {
    if (list != value) {
      CallbackList *old = value;
      if (list)
        _InterlockedIncrement(&list->refCount);
      value = list;
      Release(old);
    }
  }
};
struct CallbackMap {
  struct Entry {
    BSFixedString key;
    CallbackPointer value;
    Entry *next;
    ~Entry() { next = 0; }
  };
  void *policy;
  unsigned flags, capacity, freeCount, lastFree;
  Entry *sentinel;
  void *allocator;
  Entry *entries;

  static unsigned Hash(const BSFixedString &name) {
    unsigned hash;
    BSCRC32_GenerateCRC_uint64(&hash, reinterpret_cast<size_t>(name.data), 0);
    return hash;
  }
  Entry *End() const { return entries ? entries + capacity : 0; }
  static bool Empty(Entry *it, Entry *limit) { return it < limit && !it->next; }
  static Entry *Seek(Entry *it, Entry *end) {
    while (Empty(it, end))
      ++it;
    return it;
  }

  struct Iterator {
    Entry *current;
    Entry *limit;
    Iterator() : current(0), limit(0) {}
    Iterator(const CallbackMap &map) : current(0), limit(0) {
      if (map.entries) {
        limit = map.entries + map.capacity;
        current = Seek(map.entries, limit);
      }
    }
  };
};
void BSTHashMapBase_Remove_CallbackList(CallbackMap *, const BSFixedString &);
struct AnimationCallbacks {
  void *sink;
  long refCount;
  unsigned uiFormID;
  CallbackMap kCallbackList;
  void ReceivedEvent(const BSFixedString &asName);
};
struct MemoryContext {
  unsigned previous;
  MemoryContext() : previous(etMemContextS) { etMemContextS = 18; }
  ~MemoryContext() { etMemContextS = previous; }
};

// src: PC_PDB_2019 0x1412ca700
void AnimationCallbacks::ReceivedEvent(const BSFixedString &asName) {
  if (asName.data == FixedStrings_strGraphDeleting.data) {
    CallbackMap::Iterator first(kCallbackList);
    CallbackMap::Iterator iter;
    iter.current = first.current;
    iter.limit = first.limit;
    CallbackPointer kcurrItem;
    MemoryContext context;
    while (iter.current != kCallbackList.End()) {
      if (iter.current) {
        CallbackList *list = iter.current->value.value;
        if (list != kcurrItem.value) {
          CallbackList *old = kcurrItem.value;
          kcurrItem.value = list;
          if (kcurrItem.value)
            _InterlockedIncrement(&kcurrItem.value->refCount);
          CallbackPointer::Release(old);
        }
      }
      if (kcurrItem.value)
        GameScript_Internal_CallbackList_ReceivedGraphDead(kcurrItem.value);
      CallbackMap::Entry *&slot = iter.current;
      CallbackMap::Entry *following = slot;
      if (slot) {
        CallbackMap::Entry *next = slot->next;
        if (next) {
          CallbackMap::Entry *removed;
          if (next == kCallbackList.sentinel) {
            CallbackMap::Entry *chain =
                kCallbackList.entries +
                (CallbackMap::Hash(slot->key) & (kCallbackList.capacity - 1));
            if (chain != slot) {
              while (chain->next != slot)
                chain = chain->next;
              chain->next = kCallbackList.sentinel;
            }
            removed = slot;
          } else {
            BSFixedString_operator_assign(&slot->key, next->key);
            slot->value.Set(next->value.value);
            slot->next = next->next;
            removed = next;
            if (next >= slot)
              goto clearEntry;
          }
          ++following;
        clearEntry:
          removed->~Entry();
          ++kCallbackList.freeCount;
        }
        following = CallbackMap::Seek(following, iter.limit);
      }
      slot = following;
    }
  } else {
    CallbackPointer kcurrItem;
    unsigned hash = CallbackMap::Hash(asName);
    CallbackMap::Entry *found = 0;
    if (kCallbackList.entries) {
      CallbackMap::Entry *entry =
          kCallbackList.entries + (hash & (kCallbackList.capacity - 1));
      if (entry && entry->next) {
        do {
          if (entry->key.data == asName.data) {
            found = entry;
            break;
          }
          entry = entry->next;
        } while (entry && entry != kCallbackList.sentinel);
      }
    }
    bool valid = found != 0;
    if (valid)
      kcurrItem.Set(found->value.value);
    if (valid && kcurrItem.value) {
      GameScript_Internal_CallbackList_ReceivedEvent(kcurrItem.value);
      if (!kcurrItem.value->latentCount && !kcurrItem.value->EventCount()) {
        MemoryContext context;
        BSTHashMapBase_Remove_CallbackList(&kCallbackList, asName);
      }
    }
  }
}
} // namespace Internal
} // namespace GameScript
}   // namespace ns_GameScript_Internal_AnimationCallbacks_ReceivedEvent

// @f4 0x1412cab20  game/script/eventhandlers/BGSGameScriptAnimCallbackMgr.cpp:633
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_GameScript_Internal_AnimationCallbacks_Load {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, uint64_t value, unsigned int seed);
}

namespace BSStringPool {
class Entry;
}

class BSFixedString {
public:
    BSFixedString();
    BSFixedString(const BSFixedString& asOther);
    ~BSFixedString();

    BSStringPool::Entry* pData;
};

extern char BSTScatterTableKernel_deadbeef_AnimationEventCallback[];
extern "C" TESForm* TESForm_GetFormByNumericID(unsigned int auiFormID);

template <class T0, class T1>
struct BSTDefaultScatterTable;

struct BSTSmartPointerIntrusiveRefCount {
    template <class T>
    static void Acquire(T* object) { object->IncRef(); }
    template <class T>
    static void Release(T* object)
    {
        if (!object->DecRef())
            delete object;
    }
};

template <class T, class Manager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer()
    {
        T* object = pPtr;
        if (object)
            Manager::Release(object);
    }
    BSTSmartPointer& operator=(T* object)
    {
        if (object != pPtr) {
            T* previous = pPtr;
            if (object)
                Manager::Acquire(object);
            pPtr = object;
            if (previous)
                Manager::Release(previous);
        }
        return *this;
    }
    T* operator->() const { return pPtr; }

    T* pPtr;
};

class BSIntrusiveRefCounted {
public:
    BSIntrusiveRefCounted() : uiRefCount(0) {}
    void IncRef() { _InterlockedIncrement(&uiRefCount); }
    unsigned int DecRef() { return _InterlockedDecrement(&uiRefCount); }

    long uiRefCount;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArray() {}
    ~BSTArray() { Clear(true); }
    void Clear(bool abFree);
};

template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    BSScrapArray() {}
    ~BSScrapArray()
    {
        T* items = static_cast<T*>(QBuffer());
        if (items) {
            uint32_t count = size;
            for (uint32_t i = 0; i < count; ++i)
                items[i].~T();
            Deallocate();
            size = 0;
        }
    }
    void Clear()
    {
        T* items = static_cast<T*>(QBuffer());
        if (items) {
            uint32_t count = size;
            for (uint32_t i = 0; i < count; ++i)
                items[i].~T();
            Deallocate();
            size = 0;
        }
    }
    __forceinline T* begin()
    {
        T* p = static_cast<T*>(data);
        if (!size)
            p = 0;
        return p;
    }
    __forceinline T* end()
    {
        if (!size)
            return 0;
        return static_cast<T*>(data) + size;
    }
};

template <class E>
class BSTEventSource;

template <class E>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual int ProcessEvent(const E& aEvent, BSTEventSource<E>* apSource) = 0;
};

template <class E>
class BSTEventSource {
public:
    void RegisterSink(BSTEventSink<E>* apSink);
};

struct BSActiveGraphIfInactiveEvent;
namespace BGSInventoryListEvent {
struct Event;
}

namespace AnimationSystemUtils {
template <class E>
struct GetEventSourcePointersFunctor {
    GetEventSourcePointersFunctor(BSScrapArray<BSTEventSource<E>*>& arSources) : rSources(arSources), bDone(false) {}

    BSScrapArray<BSTEventSource<E>*>& rSources;
    bool bDone;
};
}

class BSAnimationGraphManager : public BSTEventSink<BSAnimationGraphEvent>, public BSIntrusiveRefCounted {
public:
    virtual ~BSAnimationGraphManager();
    template <class F>
    void ForEachAnimationGraph(F& arFunctor);
};

class IAnimationGraphManagerHolder {
public:
    virtual ~IAnimationGraphManagerHolder();
    virtual bool NotifyAnimationGraphImpl(const BSFixedString& aEventName);
    virtual void EventSuccessfullyProcessed();
    virtual void ModifyInitialAnimationStateImpl(bool abUnk);
    virtual bool GetAnimationGraphManagerImpl(BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount>& arspManager) const;
};


class TESObjectREFR : public TESForm, public BSHandleRefObject, public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>, public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder {
};

namespace BSScript {
class IVMSaveLoadInterface;
class Object;
}

class BSStorage : public BSIntrusiveRefCounted {
public:
    virtual ~BSStorage();
    virtual uint64_t GetSize() const;
    virtual uint64_t GetPosition() const;
    virtual int Seek(uint64_t aOffset, int aSeekMode) const;
    virtual int Read(uint64_t aNumBytes, void* apBytes) const;

    void* upStreamBuffer;
    bool UseStreamBuffer;
};

template <class T>
inline bool ReadValue(const BSStorage& aStorage, T& arValue)
{
    __declspec(align(8)) T value;   // Q14: aligned so each read temporary gets its own stack slot, as in the game
    if (aStorage.Read(sizeof(T), &value) == 0) {
        arValue = value;
        return true;
    }
    return false;
}

namespace GameScript {
bool ReadFormIDFromSave(const BSStorage& aStorage, unsigned int& auiFormID);
}

struct BSTScatterTableDefaultKVStorage {
    template <class E>
    static auto GetKey(const E& entry) -> decltype((entry.first)) { return entry.first; }
    template <class E>
    static auto GetValue(E& entry) -> decltype((entry.second)) { return entry.second; }
    template <class E, class K, class V>
    static void Construct(E& entry, const K& key, const V& value)
    {
        entry.first = key;
        entry.second = value;
    }
};

template <class K, class V, class Storage>
struct BSTScatterTableEntry {
    bool IsEmpty() const { return !next; }
    const K& GetKey() const { return Storage::GetKey(*this); }
    V& GetValue() { return Storage::GetValue(*this); }
    BSTScatterTableEntry* GetNext() const { return next; }
    void SetNext(BSTScatterTableEntry* entry) { next = entry; }
    void Construct(const K& key, const V& value, BSTScatterTableEntry* nextEntry)
    {
        Storage::Construct(*this, key, value);
        next = nextEntry;
    }
    void Relocate(const BSTScatterTableEntry& other) { memcpy_s(this, sizeof(BSTScatterTableEntry), &other, sizeof(other)); }

    K first;
    V second;
    BSTScatterTableEntry* next;
};

template <class K>
struct BSTScatterTableDefaultHashPolicy {
    static bool Equal(const K& left, const K& right) { return left == right; }
    static unsigned int Hash(const K& key)
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, reinterpret_cast<uint64_t>(key), 0);
        return hash;
    }
};

template <>
struct BSTScatterTableDefaultHashPolicy<BSFixedString> {
    static bool Equal(const BSFixedString& left, const BSFixedString& right) { return left.pData == right.pData; }
    static unsigned int Hash(const BSFixedString& key)
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, reinterpret_cast<uint64_t>(key.pData), 0);
        return hash;
    }
};

template <class E>
struct BSTScatterTableHeapAllocator {
    uint64_t unk00;
    E* entries;
};

template <class K, class V, class Storage, class HashPolicy, class Allocator, unsigned int MinSize>
struct BSTScatterTableTraits {
    typedef K Key;
    typedef V Value;
    typedef Allocator AllocatorType;
    typedef HashPolicy Hasher;
    typedef BSTScatterTableEntry<K, V, Storage> Entry;
};

template <class Traits>
class BSTScatterTableKernel {
public:
    typedef typename Traits::Key Key;
    typedef typename Traits::Value Value;
    typedef typename Traits::Entry Entry;

    struct NoOpPreviousValueFunctor {
        void operator()(const Value&) const {}
    };

    static void NoOpFunctor(const Key& key, const Value& value);

    Entry* GetEntry(Entry* table, unsigned int hash) const { return table + (hash & (size - 1)); }

    Entry* GetNewEntry();

    template <class F>
    bool SetAt(Entry* table, unsigned int hash, const Key& key, const Value& value, F& functor);

    BSTScatterTableKernel(Entry* marker) : size(0), freeCount(0), lastFree(0), sentinel(marker) {}

    uint32_t unk00;
    uint32_t size;
    uint32_t freeCount;
    uint32_t lastFree;
    Entry* sentinel;
};

// @f4-second-body 0x1412ced10
template <class Traits>
template <class F>
bool BSTScatterTableKernel<Traits>::SetAt(Entry* table, unsigned int hash, const Key& key, const Value& value, F& functor)
{
    if (table) {
        Entry* entry = GetEntry(table, hash);
        if (entry->IsEmpty()) {
            entry->Construct(key, value, sentinel);
            --freeCount;
            return true;
        }

        Entry* current = entry;
        do {
            if (Traits::Hasher::Equal(current->GetKey(), key)) {
                functor(current->GetValue());
                current->GetValue() = value;
                return true;
            }
            current = current->GetNext();
        } while (current != sentinel);

        Entry* fresh = GetNewEntry();
        if (fresh) {
            Entry* home = GetEntry(table, Traits::Hasher::Hash(entry->GetKey()));
            if (entry == home) {
                fresh->Construct(key, value, entry->GetNext());
                entry->SetNext(fresh);
            } else {
                while (home->GetNext() != entry)
                    home = home->GetNext();
                fresh->Relocate(*entry);
                home->SetNext(fresh);
                entry->Construct(key, value, sentinel);
            }
            return true;
        }
        return false;
    }
    return false;
}

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::AllocatorType {
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    BSTScatterTableBase() : Kernel(reinterpret_cast<typename Kernel::Entry*>(BSTScatterTableKernel_deadbeef_AnimationEventCallback)) { this->entries = 0; }
    ~BSTScatterTableBase() { KillTable(Kernel::NoOpFunctor, true); }

    __forceinline void SetAt(const typename Kernel::Key& key, const typename Kernel::Value& value)
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->entries, hash, key, value, functor))
            Rehash();
    }

    bool empty() const { return this->size - this->freeCount == 0; }

private:
    template <class F>
    void KillTable(F& destroy, bool release);
    void Rehash();
};

template <class K, class V, template <class, class> class Table>
class BSTHashMap {
public:
    void SetAt(const K& key, const V& value) { table.SetAt(key, value); }
    bool empty() const { return table.empty(); }

    uint64_t unk00;
    BSTScatterTableBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> > table;
};


namespace GameScript {
namespace Internal {

class LatentAnimationCallback;
class AnimationEventCallback;

class CallbackList : public BSIntrusiveRefCounted {
public:
    static void* operator new(size_t size) { return MemoryManager::Instance().Allocate(size, 0, false); }
    static void operator delete(void* memory) { MemoryManager::Instance().Deallocate(memory, false); }

    CallbackList(unsigned int auiSenderFormID) : uiSenderFormID(auiSenderFormID) {}
    bool Load(const BSScript::IVMSaveLoadInterface& aSaveLoadInterface, const BSStorage& aStorage, bool& arDataValid);
    bool IsEmpty() const { return kLatentCallbacks.size == 0 && kEventCallbacks.empty(); }

    unsigned int uiSenderFormID;
    BSFixedString sEventName;
    BSTArray<BSTSmartPointer<LatentAnimationCallback, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator> kLatentCallbacks;
    BSTHashMap<BSScript::Object*, BSTSmartPointer<AnimationEventCallback, BSTSmartPointerIntrusiveRefCount>, BSTDefaultScatterTable> kEventCallbacks;
};

inline void GetEventSourcePointers(unsigned int auiFormID, BSScrapArray<BSTEventSource<BSAnimationGraphEvent>*>& arSources)
{
    arSources.Clear();
    TESForm* pform = TESForm_GetFormByNumericID(auiFormID);
    if (pform && pform->IsReference()) {
        BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount> spmanager;
        static_cast<TESObjectREFR*>(pform)->GetAnimationGraphManagerImpl(spmanager);
        if (spmanager.pPtr) {
            AnimationSystemUtils::GetEventSourcePointersFunctor<BSAnimationGraphEvent> functor(arSources);
            spmanager->ForEachAnimationGraph(functor);
        }
    }
}

class AnimationCallbacks : public BSTEventSink<BSAnimationGraphEvent>, public BSIntrusiveRefCounted {
public:
    bool Load(const BSScript::IVMSaveLoadInterface& aSaveLoadInterface, const BSStorage& aStorage, bool& arGraphUnloaded, bool& arDataValid);

    unsigned int uiFormID;
    BSTHashMap<BSFixedString, BSTSmartPointer<CallbackList, BSTSmartPointerIntrusiveRefCount>, BSTDefaultScatterTable> kCallbackList;
};

}
}

// src: PC_PDB_2019 0x1412cab20
bool GameScript::Internal::AnimationCallbacks::Load(BSScript::IVMSaveLoadInterface const& aSaveLoadInterface, BSStorage const& aStorage, bool& arGraphUnloaded, bool& arDataValid)
{
    bool bRead = ReadFormIDFromSave(aStorage, uiFormID);
    arGraphUnloaded = false;
    unsigned int uiCount = 0;
    bool bResult = bRead && ReadValue(aStorage, uiCount);

    BSTSmartPointer<CallbackList, BSTSmartPointerIntrusiveRefCount> spcallbackList;
    for (unsigned int i = 0; i < uiCount; ++i) {
        if (!bResult)
            break;
        spcallbackList = new CallbackList(uiFormID);
        bResult = spcallbackList->Load(aSaveLoadInterface, aStorage, arDataValid);
        if (bResult && !spcallbackList->IsEmpty())
            kCallbackList.SetAt(spcallbackList->sEventName, spcallbackList);
    }

    if (bResult) {
        BSScrapArray<BSTEventSource<BSAnimationGraphEvent>*> sources;
        GetEventSourcePointers(uiFormID, sources);
        bool hasSources = false;
        bool& rhasSources = hasSources;   // Q14: the flag is set through a reference
        BSTEventSource<BSAnimationGraphEvent>** it = sources.begin();
        BSTEventSource<BSAnimationGraphEvent>** itEnd = sources.end();
        BSTEventSource<BSAnimationGraphEvent>**& iter = it;   // Q14: the walk goes through a reference
        for (; iter != itEnd; ++iter) {
            if (*iter) {
                rhasSources = true;
                (*iter)->RegisterSink(this);
            }
        }
        if (!hasSources)
            arGraphUnloaded = true;
    }
    return bResult;
}
}   // namespace ns_GameScript_Internal_AnimationCallbacks_Load
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x1412cb080  game/script/eventhandlers/BGSGameScriptAnimCallbackMgr.cpp:713
namespace ns_GameScript_AnimCallbackMgr_AddLatent_BSTArray {
// src: PC_PDB_2019 (GameScript::AnimCallbackMgr::AddLatent)

// src: PC_PDB_2019 (TLS memory context at .tls+0x9c0)
extern __declspec(thread) uint32_t etMemContextS;

class AutoMemContext {
public:
    explicit AutoMemContext(uint32_t auiContext) : uiOldContext(etMemContextS) {
        etMemContextS = auiContext;
    }
    ~AutoMemContext() {
        etMemContextS = uiOldContext;
    }

private:
    uint32_t uiOldContext;
};

// src: PC_PDB_2019 (BSTSmartPointerIntrusiveRefCount)
template <class T>
struct BSTSmartPointerIntrusiveRefCount {
    static void Acquire(T* apPtr) {
        _InterlockedIncrement(reinterpret_cast<long*>(&apPtr->uiRefCount));
    }
    static void Release(T* apPtr) {
        if (apPtr && _InterlockedDecrement(reinterpret_cast<long*>(&apPtr->uiRefCount)) == 0) {
            delete apPtr;
        }
    }
};

// src: PC_PDB_2019 (BSTSmartPointer)
template <class T, template <class> class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pPtr(0) {}
    explicit BSTSmartPointer(T* apPtr) : pPtr(apPtr) {
        if (pPtr) {
            RefCount<T>::Acquire(pPtr);
        }
    }
    ~BSTSmartPointer() {
        RefCount<T>::Release(pPtr);
    }
    T* operator->() const { return pPtr; }
    operator bool() const { return pPtr != 0; }

    T* pPtr;
};

namespace GameScript {
namespace Internal {

// src: PC_PDB_2019 (GameScript::Internal::LatentAnimationCallback)
class LatentAnimationCallback {
public:
    LatentAnimationCallback(uint32_t auiWaitingCount, uint32_t auiStackID, BSScript::IVirtualMachine* apVM)
        : uiRefCount(0), uiWaitingCount(auiWaitingCount), uiStackID(auiStackID), spVM(apVM) {
        if (spVM.pPtr) BSTSmartPointerIntrusiveRefCount<BSScript::IVirtualMachine>::Acquire(spVM.pPtr);
    }
    ~LatentAnimationCallback() {
        BSTSmartPointerIntrusiveRefCount<BSScript::IVirtualMachine>::Release(spVM.pPtr);
    }

    static void* operator new(size_t auiSize) {
        return MemoryManager::Instance().Allocate(auiSize, 0, false);
    }
    static void operator delete(void* apMemory) {
        MemoryManager::Instance().Deallocate(apMemory, false);
    }

    uint32_t uiRefCount;
    uint32_t uiWaitingCount;
    uint32_t uiStackID;
    struct VMPtr { BSScript::IVirtualMachine* pPtr; explicit VMPtr(BSScript::IVirtualMachine* p) : pPtr(p) {} } spVM;
};

// src: PC_PDB_2019 (GameScript::Internal::AnimationCallbacks)
class AnimationCallbacks : public BSIntrusiveRefCounted {
public:
    virtual void DeleteThis(uint32_t auiFlags);
    void AddLatent(
        const BSFixedString& arEventName,
        const BSTSmartPointer<LatentAnimationCallback, BSTSmartPointerIntrusiveRefCount>& arCallback);
};

} // namespace Internal
} // namespace GameScript

// Plain handle specialization for LatentAnimationCallback so the pointer stays live across AddLatent
// (in the original TU, AnimationCallbacks::AddLatent was visible to the compiler and did not modify arCallback).
template <>
struct BSTSmartPointerIntrusiveRefCount<GameScript::Internal::AnimationCallbacks> {
    static void Acquire(GameScript::Internal::AnimationCallbacks* apPtr) {
        _InterlockedIncrement(reinterpret_cast<long*>(&apPtr->uiRefCount));
    }
    static void Release(GameScript::Internal::AnimationCallbacks*& apPtr) {
        if (apPtr && _InterlockedDecrement(reinterpret_cast<long*>(&apPtr->uiRefCount)) == 0) {
            apPtr->DeleteThis(1);
        }
    }
};

template <>
class BSTSmartPointer<GameScript::Internal::LatentAnimationCallback, BSTSmartPointerIntrusiveRefCount> {
public:
    GameScript::Internal::LatentAnimationCallback* pPtr;
};

namespace GameScript {

// src: PC_PDB_2019 (GameScript::AnimCallbackMgr)
class AnimCallbackMgr {
public:
    struct AnimEvent {
        uint32_t uiHandle;
        uint32_t uiPad;
        BSFixedString sEventName;
    };

    bool AddLatent(
        const BSTArray<AnimEvent, BSTArrayHeapAllocator>& arEvents,
        BSScript::IVirtualMachine* apVM,
        uint32_t auiStackID);

private:
    bool GetOrCreateCallback(
        uint32_t auiHandle,
        BSTSmartPointer<Internal::AnimationCallbacks, BSTSmartPointerIntrusiveRefCount>& arCallbacks);

    uint32_t uiPad0;
    BSSpinLock kLock;
};

bool AnimCallbackMgr::AddLatent(
    const BSTArray<AnimEvent, BSTArrayHeapAllocator>& akEvents,
    BSScript::IVirtualMachine* apVM,
    uint32_t auiStackID) {
    AutoMemContext kMemContext(0x12);
    BSTSmartPointer<Internal::AnimationCallbacks, BSTSmartPointerIntrusiveRefCount> kcallbacks;

    struct LatentHandle {
        Internal::LatentAnimationCallback* pPtr;
        explicit LatentHandle(Internal::LatentAnimationCallback* apPtr) : pPtr(apPtr) {
            if (pPtr) {
                BSTSmartPointerIntrusiveRefCount<Internal::LatentAnimationCallback>::Acquire(pPtr);
            }
        }
        ~LatentHandle() {
            BSTSmartPointerIntrusiveRefCount<Internal::LatentAnimationCallback>::Release(pPtr);
        }
    };
    Internal::LatentAnimationCallback* pLatent =
        new Internal::LatentAnimationCallback(akEvents.size, auiStackID, apVM);
    BSTSmartPointer<Internal::LatentAnimationCallback, BSTSmartPointerIntrusiveRefCount> klatent;
    klatent.pPtr = pLatent;
    LatentHandle hLatent(pLatent);

    bool bSuccess = true;
    BSAutoLock<BSSpinLock> kAutoLock(kLock);
    for (uint32_t i = 0; i < akEvents.size && bSuccess; ++i) {
        const AnimEvent* pEvents = reinterpret_cast<const AnimEvent*>(akEvents.data);
        bSuccess = GetOrCreateCallback(pEvents[i].uiHandle, kcallbacks) && kcallbacks;
        if (bSuccess) {
            kcallbacks->AddLatent(reinterpret_cast<const AnimEvent*>(akEvents.data)[i].sEventName, klatent);
        }
    }
    return bSuccess;
}

} // namespace GameScript
}   // namespace ns_GameScript_AnimCallbackMgr_AddLatent_BSTArray

// @f4 0x1412cb290  game/script/eventhandlers/BGSGameScriptAnimCallbackMgr.cpp:733
namespace ns_GameScript_AnimCallbackMgr_AddEvent {
struct BSAnimationGraphEvent;

// src: PC_PDB_2019 (BSTSmartPointerIntrusiveRefCount<T>: static Acquire/Release)
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static void Acquire(T* apPtr)
    {
        if (apPtr)
            _InterlockedIncrement(&apPtr->uiRefCount);
    }
    static void Release(T* apPtr)
    {
        if (apPtr && _InterlockedDecrement(reinterpret_cast<long*>(&apPtr->uiRefCount)) == 0)
            delete apPtr;
    }
};

// src: PC_PDB_2019 (BSTSmartPointer<T, RefManager>: one pointer)
template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer() { RefManager<T>::Release(pPtr); }
    operator T*() const { return pPtr; }
    T* operator->() const { return pPtr; }

    T* pPtr;
};

namespace BSScript
{
class Object;
}

namespace GameScript
{
namespace Internal
{
// src: PC_PDB_2019 (GameScript::Internal::AnimationCallbacks : BSTEventSink<BSAnimationGraphEvent>, BSIntrusiveRefCounted)
class AnimationCallbacks : public BSTEventSink<BSAnimationGraphEvent>, public BSIntrusiveRefCounted
{
public:
    virtual ~AnimationCallbacks();

    void AddEvent(const BSFixedString& asEventName, const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>& apTargetObj);   // 0x1412ca360
};
}

// src: PC_PDB_2019 (GameScript::AnimCallbackMgr, 64 bytes)
class AnimCallbackMgr : public BSTSingletonSDM<AnimCallbackMgr, BSTSingletonSDMOpStaticBuffer>
{
public:
    struct AnimEvent
    {
        unsigned int uiFormID;
        BSFixedString sEventName;
    };

    bool AddEvent(const AnimEvent& akEvent, const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>& apTargetObj);

private:
    // Q14: noalias models whole-program knowledge that GetOrCreateCallback does not retain the out-parameter's address
    __declspec(noalias) bool GetOrCreateCallback(unsigned int auiFormID, BSTSmartPointer<Internal::AnimationCallbacks, BSTSmartPointerIntrusiveRefCount>& apCallbacks);   // 0x1412cbe00

public:
    BSSpinLock kWaitingObjectsLock;            // 0x04
};

// src: PC_PDB_2019 0x1412cb290
bool AnimCallbackMgr::AddEvent(const AnimEvent& akEvent, const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>& apTargetObj)
{
    bool bResult = false;
    if (apTargetObj)
    {
        BSTSmartPointer<Internal::AnimationCallbacks, BSTSmartPointerIntrusiveRefCount> kcallbacks;
        BSAutoLock<BSSpinLock> kLock(kWaitingObjectsLock);
        bResult = GetOrCreateCallback(akEvent.uiFormID, kcallbacks) && kcallbacks;
        if (bResult)
        {
            kcallbacks->AddEvent(akEvent.sEventName, apTargetObj);
        }
    }
    return bResult;
}
}
}   // namespace ns_GameScript_AnimCallbackMgr_AddEvent

// @f4 0x1412cb380  game/script/eventhandlers/BGSGameScriptAnimCallbackMgr.cpp:750
namespace ns_GameScript_AnimCallbackMgr_RemoveEvent {
namespace BSCRC32
{
    void GenerateCRC(unsigned int& auiCRC, unsigned int auiData, unsigned int auiSeed);
}

// The memory contexts the game files allocations under; their names are not known here.
enum MEM_CONTEXT
{
};

// Files the thread's allocations under one memory context while it lives.  src: PC_PDB_2019 0x1400078e0 (constructor)
class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT eContext, bool bUnknown, const char* pFile, int iLine)
        : eOldContext(static_cast<MEM_CONTEXT>(etMemContextS))
    {
        etMemContextS = eContext;
    }
    ~AutoMemContext() { etMemContextS = eOldContext; }

    MEM_CONTEXT eOldContext;
};

struct BSTSmartPointerIntrusiveRefCount
{
};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer()
    {
        if (pPtr)
            pPtr->DecRefCount();
    }
    const BSTSmartPointer& operator=(const BSTSmartPointer& aRhs)
    {
        if (pPtr != aRhs.pPtr)
        {
            T* pOld = pPtr;
            pPtr = aRhs.pPtr;
            if (pPtr)
                pPtr->IncRefCount();
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }

    T* pPtr;
};

template <class K, class V> struct BSTScatterTableDefaultKVStorage
{
    K key;
    V value;
};
template <class K, class V, template <class, class> class S>
struct BSTScatterTableEntry : S<K, V>
{
    BSTScatterTableEntry* pNext;
};
template <class K> struct BSTScatterTableDefaultHashPolicy
{
    unsigned int Hash(const K& akKey) const
    {
        unsigned int uiCRC;
        BSCRC32::GenerateCRC(uiCRC, akKey, 0);
        return uiCRC;
    }
};
template <class K, class V, template <class, class> class S, class Hash, class Alloc, unsigned int N>
struct BSTScatterTableTraits
{
    typedef K key_type;
    typedef V value_type;
    typedef BSTScatterTableEntry<K, V, S> entry_type;
    typedef Hash hash_policy_type;
    typedef Alloc allocator_type;
};

template <class Traits>
class BSTScatterTableKernel : public Traits, public Traits::hash_policy_type
{
public:
    typedef typename Traits::entry_type entry_type;

    template <class V>
    bool GetAt(const entry_type* apTable, unsigned int auiHash, const typename Traits::key_type& akKey, V& aValue) const
    {
        const entry_type* pFound = 0;
        if (apTable)
        {
            const entry_type* pEntry = &apTable[auiHash & (uiSize - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->key == akKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pTerminator);
            }
        }
        bool bFound = pFound != 0;
        if (bFound)
            aValue = pFound->value;
        return bFound;
    }

    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    typename Traits::entry_type* pTerminator;
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::allocator_type
{
public:
    typedef typename Traits::entry_type entry_type;

    bool GetAtImpl(const typename Traits::key_type& akKey, typename Traits::value_type& aValue) const
    {
        return this->GetAt(pTable, this->Hash(akKey), akKey, aValue);
    }

    unsigned int size() const { return this->uiSize - this->uiFree; }

    entry_type* pTable;
};

template <class K, class V>
struct BSTDefaultScatterTable : public BSTScatterTableBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<K>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> >
{
};

template <class K, class V, class Table>
struct BSTHashMapTraits
{
    typedef K key_type;
    typedef V value_type;
    typedef Table table_type;
};

template <class Traits>
class BSTHashMapBase
{
public:
    typedef typename Traits::key_type key_type;

    unsigned int size() const { return kTable.size(); }
    bool GetAt(const key_type& akKey, typename Traits::value_type& aValue) const { return kTable.GetAtImpl(akKey, aValue); }

    bool Remove(const key_type& akKey);

    unsigned long long uiUnknown00;   // meaning unknown
    typename Traits::table_type kTable;   // name is a guess
};

template <class K, class V, template <class, class> class Table>
class BSTHashMap : public BSTHashMapBase<BSTHashMapTraits<K, V, Table<K, V> > >
{
};

namespace BSScript { class Object; }

namespace GameScript
{
    namespace Internal
    {
        class CallbackList;

        class AnimationCallbacks
        {
        public:
            virtual ~AnimationCallbacks();

            void RemoveEvent(const BSFixedString& asEventName, const BSTSmartPointer<BSScript::Object>& aspTargetObj);

            void IncRefCount() { _InterlockedIncrement(&uiRefCount); }
            void DecRefCount()
            {
                if (_InterlockedDecrement(&uiRefCount) == 0)
                    delete this;
            }

            volatile long uiRefCount;   // +08
            BSTHashMap<BSFixedString, BSTSmartPointer<CallbackList>, BSTDefaultScatterTable> kEventCallbacks;   // +10, name is a guess
        };
    }

    class AnimCallbackMgr
    {
    public:
        struct AnimEvent
        {
            unsigned int uiFormID;
            BSFixedString sEventName;
        };

        void RemoveEvent(const AnimEvent& aEvent, const BSTSmartPointer<BSScript::Object>& aspTargetObj);

    private:
        unsigned int uiUnknown0;   // meaning unknown
        BSSpinLock kWaitingObjectsLock;   // +04
        BSTHashMap<unsigned int, BSTSmartPointer<Internal::AnimationCallbacks>, BSTDefaultScatterTable> kWaitingObjects;   // +10
    };

    // src: PC_PDB_2019 0x1412cb380
    void AnimCallbackMgr::RemoveEvent(const AnimEvent& aEvent, const BSTSmartPointer<BSScript::Object>& aspTargetObj)
    {
        AutoMemContext kMemContext(static_cast<MEM_CONTEXT>(18), false, 0, 0);
        BSTSmartPointer<Internal::AnimationCallbacks> spCallbacks;
        if (aspTargetObj.pPtr)
        {
            BSAutoLock<BSSpinLock> kLock(kWaitingObjectsLock);
            if (kWaitingObjects.GetAt(aEvent.uiFormID, spCallbacks) && spCallbacks.pPtr)
            {
                spCallbacks.pPtr->RemoveEvent(aEvent.sEventName, aspTargetObj);
                if (spCallbacks.pPtr->kEventCallbacks.size() == 0)
                    kWaitingObjects.Remove(aEvent.uiFormID);
            }
        }
    }
}
}   // namespace ns_GameScript_AnimCallbackMgr_RemoveEvent

// @f4 0x1412cb4e0  game/script/eventhandlers/BGSGameScriptAnimCallbackMgr.cpp:771
namespace ns_GameScript_AnimCallbackMgr_RemoveAllEvents {
// src: reasoned names for the data copied under the spin lock.
struct UpdateState;
struct ReferencedResource;

struct ResourceHandle {
    ReferencedResource* resource;
};

struct UpdateBuffer {
    void* allocator;
    void* inlineStorage;
    void** storage;
    void* overflow;
    __m128i bounds;
    void* entries;
    uint32_t count;
    ReferencedResource* resource;
};

struct UpdateTarget {
    void UpdateResourceState(const ResourceHandle& source);

    uint32_t flags;
    BSSpinLock lock;
    uint64_t revision;
    UpdateState* state;
};

extern __declspec(thread) uint32_t etMemContextS; // src: reasoned name
// src: reasoned name for the scoped change to the allocation context.
class ScopedMemoryContext {
public:
    explicit ScopedMemoryContext(uint32_t context) : previous(etMemContextS)
    {
        etMemContextS = context;
    }

    void Restore() const
    {
        etMemContextS = previous;
    }

private:
    uint32_t previous;
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void BSTObjectArenaScrapAllocBase_ctor(void** allocator);
void BSTObjectArena_dtor_GameScript(UpdateBuffer* buffer);
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t spinCount);
void BSTScatterTableBase_ConditionalRemoveImpl_AnimationCallbacks(UpdateState** state, UpdateBuffer* buffer);
void BSScript_Object_IncRef(ReferencedResource* resource);
int BSScript_Object_DecRef(ReferencedResource* resource);
void BSScript_Object_dtor(ReferencedResource* resource);
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initializationState);

class ScopedStateLock {
public:
    explicit ScopedStateLock(BSSpinLock* lock) : lock(lock)
    {
        BSSpinLock_Lock(lock, 0);
    }

    ~ScopedStateLock()
    {
        if (lock) {
            lock->Unlock();
        }
    }

private:
    BSSpinLock* lock;
};

// src: reasoned name from the locked state update and reference management.
void UpdateTarget::UpdateResourceState(const ResourceHandle& apTargetObj)
{
    ScopedMemoryContext memoryContext(0x12);

    UpdateBuffer functor;
    BSTObjectArenaScrapAllocBase_ctor(&functor.allocator);
    functor.bounds = _mm_setzero_si128();
    ReferencedResource* incomingResource = apTargetObj.resource;
    functor.inlineStorage = nullptr;
    functor.overflow = nullptr;
    functor.entries = nullptr;
    functor.storage = &functor.inlineStorage;
    functor.count = 0;
    functor.resource = incomingResource;
    if (functor.resource)
        BSScript_Object_IncRef(functor.resource);

    {
        ScopedStateLock stateLock(&lock);
        BSTScatterTableBase_ConditionalRemoveImpl_AnimationCallbacks(&state, &functor);
    }

    ReferencedResource* resource = functor.resource;
    if (resource && BSScript_Object_DecRef(resource) == 0) {
        BSScript_Object_dtor(resource);
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Instance_cbuffer.Deallocate(resource, false);
    }
    BSTObjectArena_dtor_GameScript(&functor);
    memoryContext.Restore();
}
}   // namespace ns_GameScript_AnimCallbackMgr_RemoveAllEvents

// @f4 0x1412cb620  game/script/eventhandlers/BGSGameScriptAnimCallbackMgr.cpp:787
namespace ns_GameScript_AnimCallbackMgr_SaveGame {
namespace BSStorageDefs {
enum ErrorCode {
    kSuccess = 0
};
}

class BSStorage {
public:
    struct StreamBuffer {
        uint64_t uiData00;
        uint64_t uiData08;
        char* pCurrent;  // +0x10
    };

    virtual ~BSStorage();
    virtual void GetSize();
    virtual void GetPosition();
    virtual void Seek();
    virtual void Read();
    virtual BSStorageDefs::ErrorCode Write(uint64_t auiSize, const void* apData);  // +0x28

    template <class T>
    BSStorageDefs::ErrorCode SaveData(const T& arData)
    {
        BSStorageDefs::ErrorCode eCode;
        if (bStreamBuffer && pStreamBuffer) {
            eCode = PrepareStreamBuffer(sizeof(T));
            if (eCode == BSStorageDefs::kSuccess) {
                StreamBuffer* pBuffer = pStreamBuffer;
                *reinterpret_cast<T*>(pBuffer->pCurrent) = arData;
                pBuffer->pCurrent += sizeof(T);
            }
        } else {
            eCode = Write(sizeof(T), &arData);
        }
        return eCode;
    }

protected:
    BSStorageDefs::ErrorCode PrepareStreamBuffer(uint64_t auiSize);

public:
    uint64_t uiData08;
    StreamBuffer* pStreamBuffer;  // +0x10
    bool bStreamBuffer;           // +0x18
};

namespace BSScript {
class IVMSaveLoadInterface;
}

namespace GameScript {
class AnimCallbackMgr {
public:
    class EventMap {
    public:
        uint32_t Size() const { return uiSize - uiFreeCount; }

        uint32_t uiData00;
        uint32_t uiSize;       // +0x04
        uint32_t uiFreeCount;  // +0x08
        uint32_t uiFreeOffset;
        void* pEndOfList;
        uint64_t uiData18;
        void* pEntries;
    };

    struct SaveFunctor {
        bool bResult;
        BSStorage* pStorage;
        const BSScript::IVMSaveLoadInterface* pInterface;
    };

    bool SaveGame(const BSScript::IVMSaveLoadInterface& akSaveLoadInterface, BSStorage& arkStorage) const;

    uint32_t uiData00;
    mutable BSSpinLock kWaitingObjectsLock;  // +0x04
    uint32_t uiData0C;
    uint64_t uiData10;
    EventMap kEvents;  // +0x18
};
}

void BSTScatterTableBase_ForEachImpl_AnimationCallbacks_SaveMapFunctor(const GameScript::AnimCallbackMgr::EventMap* apMap, GameScript::AnimCallbackMgr::SaveFunctor& arFunctor);

// src: PC_PDB_2019 0x1412cb620
bool GameScript::AnimCallbackMgr::SaveGame(const BSScript::IVMSaveLoadInterface& akSaveLoadInterface, BSStorage& arkStorage) const
{
    BSAutoLock<BSSpinLock> kAutoLock(kWaitingObjectsLock);
    uint32_t uiCount = kEvents.Size();
    bool bResult = arkStorage.SaveData(uiCount) == BSStorageDefs::kSuccess;
    if (bResult) {
        SaveFunctor kfunctor;
        kfunctor.bResult = true;
        kfunctor.pStorage = &arkStorage;
        kfunctor.pInterface = &akSaveLoadInterface;
        BSTScatterTableBase_ForEachImpl_AnimationCallbacks_SaveMapFunctor(&kEvents, kfunctor);
        bResult = kfunctor.bResult;
    }
    return bResult;
}
}   // namespace ns_GameScript_AnimCallbackMgr_SaveGame

// @f4 0x1412cb710  game/script/eventhandlers/BGSGameScriptAnimCallbackMgr.cpp:805
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_GameScript_AnimCallbackMgr_LoadGame {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

extern char BSTScatterTableKernel_deadbeef_CallbackList[];
extern "C" TESForm* TESForm_GetFormByNumericID(unsigned int auiFormID);

template <class T0, class T1>
struct BSTDefaultScatterTable;

namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, unsigned int value, unsigned int seed);
}

extern __declspec(thread) unsigned int etMemContextS;

class AutoMemContext {
public:
    AutoMemContext(uint32_t context) : previous(etMemContextS) { etMemContextS = context; }
    ~AutoMemContext() { etMemContextS = previous; }

    uint32_t previous;
};


template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
};

struct BSTSmartPointerIntrusiveRefCount {
    template <class T>
    static void Acquire(T* object) { object->IncRef(); }
    template <class T>
    static void Release(T* object)
    {
        if (!object->DecRef())
            delete object;
    }
};

template <class T, class Manager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(const BSTSmartPointer& other) : pPtr(other.pPtr)
    {
        if (pPtr)
            Manager::Acquire(pPtr);
    }
    ~BSTSmartPointer()
    {
        T* object = pPtr;
        if (object)
            Manager::Release(object);
    }
    BSTSmartPointer& operator=(const BSTSmartPointer& other)
    {
        T* previous = pPtr;
        if (previous != other.pPtr) {
            T* object = other.pPtr;
            if (object)
                Manager::Acquire(object);
            pPtr = object;
            if (previous)
                Manager::Release(previous);
        }
        return *this;
    }
    BSTSmartPointer& operator=(T* object)
    {
        if (object != pPtr) {
            T* previous = pPtr;
            if (object)
                Manager::Acquire(object);
            pPtr = object;
            if (previous)
                Manager::Release(previous);
        }
        return *this;
    }
    void reset()
    {
        T* previous = pPtr;
        if (previous) {
            pPtr = 0;
            Manager::Release(previous);
        }
    }
    T* operator->() const { return pPtr; }
    operator T*() const { return pPtr; }

    T* pPtr;
};

class BSIntrusiveRefCounted {
public:
    BSIntrusiveRefCounted() : uiRefCount(0) {}
    void IncRef() { _InterlockedIncrement(&uiRefCount); }
    unsigned int DecRef() { return _InterlockedExchangeAdd(&uiRefCount, -1) - 1; }

    long uiRefCount;
};

template <class E>
class BSTEventSource;

template <class E>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual int ProcessEvent(const E& aEvent, BSTEventSource<E>* apSource) = 0;
};

template <class E>
class BSTEventSource {
public:
    void RegisterSink(BSTEventSink<E>* apSink);
};

struct BSActiveGraphIfInactiveEvent;
namespace BGSInventoryListEvent {
struct Event;
}

namespace AnimationSystemUtils {
template <class E>
struct GetEventSourcePointersFunctor {
    GetEventSourcePointersFunctor(BSScrapArray<BSTEventSource<E>*>& arSources) : rSources(arSources), bDone(false) {}

    BSScrapArray<BSTEventSource<E>*>& rSources;
    bool bDone;
};
}


class IAnimationGraphManagerHolder {
public:
    virtual ~IAnimationGraphManagerHolder();
    virtual bool NotifyAnimationGraphImpl(const BSFixedString& aEventName);
    virtual void EventSuccessfullyProcessed();
    virtual void ModifyInitialAnimationStateImpl(bool abUnk);
    virtual bool GetAnimationGraphManagerImpl(BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount>& arspManager) const;
};



struct BSTScatterTableDefaultKVStorage {
    template <class E>
    static auto GetKey(const E& entry) -> decltype((entry.first)) { return entry.first; }
    template <class E>
    static auto GetValue(E& entry) -> decltype((entry.second)) { return entry.second; }
    template <class E, class K, class V>
    static void Construct(E& entry, const K& key, const V& value)
    {
        entry.first = key;
        entry.second = value;
    }
};

template <class K, class V, class Storage>
struct BSTScatterTableEntry {
    bool IsEmpty() const { return !next; }
    const K& GetKey() const { return Storage::GetKey(*this); }
    V& GetValue() { return Storage::GetValue(*this); }
    BSTScatterTableEntry* GetNext() const { return next; }
    void SetNext(BSTScatterTableEntry* entry) { next = entry; }
    void Construct(const K& key, const V& value, BSTScatterTableEntry* nextEntry)
    {
        Storage::Construct(*this, key, value);
        next = nextEntry;
    }
    void Relocate(const BSTScatterTableEntry& other) { memcpy_s(this, sizeof(BSTScatterTableEntry), &other, sizeof(other)); }

    K first;
    V second;
    BSTScatterTableEntry* next;
};

template <class K>
struct BSTScatterTableDefaultHashPolicy {
    static bool Equal(const K& left, const K& right) { return left == right; }
    static unsigned int Hash(const K& key)
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, key, 0);
        return hash;
    }
};

template <class E>
struct BSTScatterTableHeapAllocator {
    uint64_t pScrapHeap;
    E* entries;
};

template <class K, class V, class Storage, class HashPolicy, class Allocator, unsigned int MinSize>
struct BSTScatterTableTraits {
    typedef K Key;
    typedef V Value;
    typedef Allocator AllocatorType;
    typedef HashPolicy Hasher;
    typedef BSTScatterTableEntry<K, V, Storage> Entry;
};

template <class Traits>
class BSTScatterTableKernel {
public:
    typedef typename Traits::Key Key;
    typedef typename Traits::Value Value;
    typedef typename Traits::Entry Entry;

    struct NoOpPreviousValueFunctor {
        void operator()(const Value&) const {}
    };

    Entry* GetEntry(Entry* table, unsigned int hash) const { return table + (hash & (size - 1)); }

    const Entry* GetAt(const Entry* table, unsigned int hash, const Key& key) const
    {
        const Entry* found = 0;
        if (table) {
            const Entry* entry = table + (hash & (size - 1));
            if (entry && entry->next) {
                do {
                    if (entry->first == key) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        return found;
    }

    template <class T>
    bool GetAt(const Entry* table, unsigned int hash, const Key& key, T& value) const;

    struct AlwaysMatchFunctor {
        bool operator()(const Value&) const { return true; }
    };

    template <class F>
    bool ConditionalRemoveAt(Entry* table, unsigned int hash, const Key& key, F& functor);

    Entry* GetNewEntry();

    template <class F>
    bool SetAt(Entry* table, unsigned int hash, const Key& key, const Value& value, F& functor);

    BSTScatterTableKernel(Entry* marker) : size(0), freeCount(0), lastFree(0), sentinel(marker) {}

    uint32_t pScrapHeap;
    uint32_t size;
    uint32_t freeCount;
    uint32_t lastFree;
    Entry* sentinel;
};

// @f4-second-body 0x1412ce960
template <class Traits>
template <class F>
bool BSTScatterTableKernel<Traits>::SetAt(Entry* table, unsigned int hash, const Key& key, const Value& value, F& functor)
{
    if (table) {
        Entry* entry = GetEntry(table, hash);
        if (entry->IsEmpty()) {
            entry->Construct(key, value, sentinel);
            --freeCount;
            return true;
        }

        Entry* current = entry;
        do {
            if (Traits::Hasher::Equal(current->GetKey(), key)) {
                functor(current->GetValue());
                current->GetValue() = value;
                return true;
            }
            current = current->GetNext();
        } while (current != sentinel);

        Entry* fresh = GetNewEntry();
        if (fresh) {
            Entry* home = GetEntry(table, Traits::Hasher::Hash(entry->GetKey()));
            if (entry == home) {
                fresh->Construct(key, value, entry->GetNext());
                entry->SetNext(fresh);
            } else {
                while (home->GetNext() != entry)
                    home = home->GetNext();
                fresh->Relocate(*entry);
                home->SetNext(fresh);
                entry->Construct(key, value, sentinel);
            }
            return true;
        }
        return false;
    }
    return false;
}

// @f4-second-body 0x1412ce290
template <class Traits>
template <class T>
bool BSTScatterTableKernel<Traits>::GetAt(const Entry* table, unsigned int hash, const Key& key, T& value) const
{
    const Entry* entry = GetAt(table, hash, key);
    bool found = entry != 0;
    if (found)
        value = entry->second;
    return found;
}

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::AllocatorType {
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    BSTScatterTableBase() : Kernel(reinterpret_cast<typename Kernel::Entry*>(BSTScatterTableKernel_deadbeef_CallbackList)) { this->entries = 0; }

    bool GetAtImpl(const typename Kernel::Key& key, typename Kernel::Value& value) const
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        return Kernel::GetAt(this->entries, hash, key, value);
    }

    __forceinline void SetAt(const typename Kernel::Key& key, const typename Kernel::Value& value)
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->entries, hash, key, value, functor))
            Rehash();
    }

    bool RemoveAt(const typename Kernel::Key& key)
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        typename Kernel::AlwaysMatchFunctor functor;
        return Kernel::ConditionalRemoveAt(this->entries, hash, key, functor);
    }

private:
    void Rehash();
};

template <class K, class V, template <class, class> class Table>
class BSTHashMap {
public:
    bool GetAt(const K& key, V& value) const { return table.GetAtImpl(key, value); }
    __forceinline void SetAt(const K& key, const V& value) { table.SetAt(key, value); }
    bool RemoveAt(const K& key) { return table.RemoveAt(key); }
    unsigned int size() const { return table.size - table.freeCount; }
    bool empty() const { return size() == 0; }

    uint64_t pScrapHeap;
    BSTScatterTableBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> > table;
};


namespace BSScript {
class IVMSaveLoadInterface;
}
class BSStorage;

namespace GameScript {
namespace Internal {

class AnimationCallbacks : public BSTEventSink<BSAnimationGraphEvent>, public BSIntrusiveRefCounted {
public:
    static void* operator new(size_t size) { return MemoryManager::Instance().Allocate(size, 0, false); }
    static void operator delete(void* memory) { MemoryManager::Instance().Deallocate(memory, false); }

    AnimationCallbacks() : uiFormID(0) {}
    virtual ~AnimationCallbacks();
    bool Load(const BSScript::IVMSaveLoadInterface& aSaveLoadInterface, const BSStorage& aStorage, bool& arGraphUnloaded, bool& arDataValid);
    virtual int ProcessEvent(const BSAnimationGraphEvent& aEvent, BSTEventSource<BSAnimationGraphEvent>* apSource);
    void ReceivedEvent(const BSFixedString& aEvent);
    unsigned int GetFormID() const { return uiFormID; }
    bool IsComplete() const { return unk10.table.size == unk10.table.freeCount; }

    unsigned int uiFormID;
    BSTHashMap<unsigned int, unsigned int, BSTDefaultScatterTable> unk10;
};

}

}

class BSStorage : public BSIntrusiveRefCounted {
public:
    virtual ~BSStorage();
    virtual uint64_t GetSize() const;
    virtual uint64_t GetPosition() const;
    virtual int Seek(uint64_t aOffset, int aSeekMode) const;
    virtual int Read(uint64_t aNumBytes, void* apBytes) const;

    void* upStreamBuffer;
    bool UseStreamBuffer;
};

extern BSFixedString FixedStrings_strGraphDeleting;


template <class T, class Alloc, int N>
class BSTObjectArena : public Alloc {
public:
    struct Page {
        char data[N * sizeof(T)];
        Page* pNext;
    };

    BSTObjectArena() : pHead(0), ppTail(&pHead), pCurr(0), unk20(_mm_setzero_si128()), pCurrHeadPos(0), uiSize(0) {}
    ~BSTObjectArena();

    void* Reserve()
    {
        if (!pCurr || pCurrAddPos == pCurr->data + sizeof(pCurr->data)) {
            Page* pPage = pAvail;
            if (pPage)
                pAvail = pPage->pNext;
            else
                pPage = static_cast<Page*>(this->Allocate(sizeof(Page)));
            if (pPage) {
                pPage->pNext = 0;
                *ppTail = pPage;
                ppTail = &pPage->pNext;
            }
            pCurr = pPage;
            pCurrAddPos = pPage->data;
            pCurrHeadPos = pCurrHeadPos ? pCurrHeadPos : pPage->data;
        }
        ++uiSize;
        char* pRet = pCurrAddPos;
        pCurrAddPos += sizeof(T);
        return pRet;
    }

    void Add(const T& arValue)
    {
        void* pMem = Reserve();
        if (pMem)
            new (pMem) T(arValue);
    }

    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    union {
        __m128i unk20;   // Q14: pAvail and pCurrAddPos, zeroed in one SSE store
        struct {
            Page* pAvail;
            char* pCurrAddPos;
        };
    };
    char* pCurrHeadPos;
    unsigned int uiSize;
};

namespace GameScript {

class AnimCallbackMgr {
private:
    bool GetOrCreateCallback(unsigned int auiFormID, BSTSmartPointer<Internal::AnimationCallbacks, BSTSmartPointerIntrusiveRefCount>& arpCallbackObj);
    void ProcessAnimationEvent(const BSTSmartPointer<Internal::AnimationCallbacks, BSTSmartPointerIntrusiveRefCount>& arspCallbacks, const BSFixedString& aEventName);

    uint32_t pScrapHeap;
    BSSpinLock kWaitingObjectsLock;
    BSTHashMap<unsigned int, BSTSmartPointer<Internal::AnimationCallbacks, BSTSmartPointerIntrusiveRefCount>, BSTDefaultScatterTable> kWaitingObjects;
public:
  bool LoadGame(BSScript::IVMSaveLoadInterface const& aSaveLoadInterface, BSStorage const& aStorage, bool& arDataValid);
};


}

// @f4-second-body 0x1412cbd10
inline void GameScript::AnimCallbackMgr::ProcessAnimationEvent(const BSTSmartPointer<Internal::AnimationCallbacks, BSTSmartPointerIntrusiveRefCount>& aspSender, const BSFixedString& aEvent)
{
    BSAutoLock<BSSpinLock> lock(kWaitingObjectsLock);
    aspSender->ReceivedEvent(aEvent);
    if (aspSender->IsComplete()) {
        AutoMemContext context(0x12);
        unsigned int handle = aspSender->uiFormID;
        kWaitingObjects.RemoveAt(handle);
    }
}

// src: PC_PDB_2019 0x1412cb710
bool GameScript::AnimCallbackMgr::LoadGame(BSScript::IVMSaveLoadInterface const& aSaveLoadInterface, BSStorage const& aStorage, bool& arDataValid)
{
    AutoMemContext context(0x12);
    BSTObjectArena<BSTSmartPointer<Internal::AnimationCallbacks, BSTSmartPointerIntrusiveRefCount>, BSTObjectArenaScrapAlloc, 32> unloadedCallbacks;
    BSAutoLock<BSSpinLock> lock(kWaitingObjectsLock);
    __declspec(align(8)) unsigned int uiRead;
    int iError = aStorage.Read(4, &uiRead);
    unsigned int uiCount = iError == 0 ? uiRead : 0;
    bool bResult = iError == 0;
    BSTSmartPointer<Internal::AnimationCallbacks, BSTSmartPointerIntrusiveRefCount> spnewCallbacks;
    for (unsigned int i = 0; i < uiCount; ++i) {
        if (!bResult)
            break;
        bool graphUnloaded = false;
        spnewCallbacks = new Internal::AnimationCallbacks();
        bResult = spnewCallbacks->Load(aSaveLoadInterface, aStorage, graphUnloaded, arDataValid);
        if (bResult && !spnewCallbacks->unk10.empty()) {
            if (graphUnloaded) {
                ProcessAnimationEvent(spnewCallbacks, FixedStrings_strGraphDeleting);
                unloadedCallbacks.Add(spnewCallbacks);
            } else {
                kWaitingObjects.SetAt(spnewCallbacks->GetFormID(), spnewCallbacks);
            }
        }
    }
    return bResult;
}
}   // namespace ns_GameScript_AnimCallbackMgr_LoadGame
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x1412cba80  game/script/eventhandlers/BGSGameScriptAnimCallbackMgr.cpp:839
namespace ns_GameScript_AnimCallbackMgr_DropAllRunningData {
extern __declspec(thread) unsigned int etMemContextS;

class AutoMemContext {
public:
    AutoMemContext(uint32_t context) : previous(etMemContextS) { etMemContextS = context; }
    ~AutoMemContext() { etMemContextS = previous; }

    uint32_t previous;
};


struct BSTSmartPointerIntrusiveRefCount {
    template <class T>
    static void Release(T* object)
    {
        if (!object->DecRef())
            delete object;
    }
};

template <class T, class Manager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    ~BSTSmartPointer()
    {
        T* object = pPtr;
        if (object)
            Manager::Release(object);
    }

    T* pPtr;
};


template <class T, class Allocator, int N>
class BSTObjectArena : public Allocator {
public:
    BSTObjectArena() : unk08(0), unk10(&unk08), unk18(0), unk20(_mm_setzero_si128()), unk30(0), unk38(0) {}
    ~BSTObjectArena();

    uint64_t unk08;
    uint64_t* unk10;
    uint64_t unk18;
    __m128i unk20;   // Q14: a 16-byte field the game zeroes in one SSE store; its real type is not known
    uint64_t unk30;
    uint32_t unk38;
};

namespace GameScript {
namespace Internal {

class AnimationCallbacks {
public:
    virtual ~AnimationCallbacks();
    unsigned int DecRef() { return _InterlockedDecrement(&uiRefCount); }

    long uiRefCount;
};

}
}

typedef BSTSmartPointer<GameScript::Internal::AnimationCallbacks, BSTSmartPointerIntrusiveRefCount> CallbacksPointer;

struct CallbacksEntry {
    unsigned int first;
    CallbacksPointer second;
    CallbacksEntry* next;

    ~CallbacksEntry() { next = 0; }
};

extern "C" void BSTScatterTableKernel_NoOpFunctor_AnimationCallbacks(const unsigned int& key, CallbacksPointer& value);

struct CallbacksTable {
    __forceinline void Clear()
    {
        CallbacksEntry* entry = entries;
        if (entry) {
            uint32_t count = size;
            while (count) {
                --count;
                if (entry->next) {
                    BSTScatterTableKernel_NoOpFunctor_AnimationCallbacks(entry->first, entry->second);
                    entry->~CallbacksEntry();
                }
                ++entry;
            }
        } else {
            size = 0;
        }
        freeCount = size;
        lastFree = size;
    }

    uint32_t unk00;
    uint32_t size;
    uint32_t freeCount;
    uint32_t lastFree;
    CallbacksEntry* sentinel;
    uint64_t unk18;
    CallbacksEntry* entries;
};

namespace GameScript {

struct DropAllRunningDataFunctor {
    BSTObjectArena<CallbacksPointer, BSTObjectArenaScrapAlloc, 32>& objsToDestruct;
};

}

extern "C" void BSTScatterTableBase_ForEachImpl_lambda_ebcbc740(const CallbacksTable* table, const GameScript::DropAllRunningDataFunctor& functor);

namespace GameScript {

class AnimCallbackMgr {
public:
    void DropAllRunningData();

    uint32_t unk00;
    BSSpinLock kWaitingObjectsLock;
    uint64_t unk10;
    CallbacksTable kWaitingObjects;
};

// src: PC_PDB_2019 0x1412cba80
void AnimCallbackMgr::DropAllRunningData()
{
    AutoMemContext context(0x12);
    BSTObjectArena<CallbacksPointer, BSTObjectArenaScrapAlloc, 32> objsToDestruct;
    BSAutoLock<BSSpinLock> lock(kWaitingObjectsLock);
    DropAllRunningDataFunctor functor = { objsToDestruct };
    BSTScatterTableBase_ForEachImpl_lambda_ebcbc740(&kWaitingObjects, functor);
    kWaitingObjects.Clear();
}

}
}   // namespace ns_GameScript_AnimCallbackMgr_DropAllRunningData

// @f4 0x1412cbd10  game/script/eventhandlers/BGSGameScriptAnimCallbackMgr.cpp:887
namespace ns_GameScript_AnimCallbackMgr_ProcessAnimationEvent {
template <class T0, class T1, template <class, class> class T2>
class BSTHashMap;
template <class T0, class T1>
struct BSTDefaultScatterTable;

extern __declspec(thread) unsigned int etMemContextS;

class AutoMemContext {
public:
    AutoMemContext(uint32_t context) : previous(etMemContextS) { etMemContextS = context; }
    ~AutoMemContext() { etMemContextS = previous; }

    uint32_t previous;
};

namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, unsigned int value, unsigned int seed);
}


template <class K>
struct BSTScatterTableDefaultHashPolicy {
    static bool Equal(const K& left, const K& right) { return left == right; }
    static unsigned int Hash(const K& key)
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, key, 0);
        return hash;
    }
};

template <class E>
struct BSTScatterTableHeapAllocator {
    uint64_t unk00;
    E* entries;
};

template <class K, class V, class Storage, class HashPolicy, class Allocator, unsigned int MinSize>
struct BSTScatterTableTraits {
    typedef K Key;
    typedef V Value;
    typedef Allocator AllocatorType;
    typedef HashPolicy Hasher;
    typedef BSTScatterTableEntry<K, V, Storage> Entry;
};

template <class Traits>
class BSTScatterTableKernel {
public:
    typedef typename Traits::Key Key;
    typedef typename Traits::Value Value;
    typedef typename Traits::Entry Entry;

    struct NoOpPreviousValueFunctor {
        void operator()(const Value&) const {}
    };

    struct AlwaysMatchFunctor {
        bool operator()(const Value&) const { return true; }
    };

    template <class F>
    bool ConditionalRemoveAt(Entry* table, unsigned int hash, const Key& key, F& functor);

    Entry* GetEntry(Entry* table, unsigned int hash) const { return table + (hash & (size - 1)); }

    Entry* GetAt(Entry* table, unsigned int hash, const Key& key) const
    {
        Entry* found = 0;
        if (table) {
            Entry* entry = GetEntry(table, hash);
            if (entry && entry->next) {
                do {
                    if (entry->first == key) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        return found;
    }

    template <class T>
    bool GetAt(Entry* table, unsigned int hash, const Key& key, T& value) const
    {
        Entry* entry = GetAt(table, hash, key);
        bool found = entry != 0;
        if (found)
            value = entry->second;
        return found;
    }

    Entry* GetNewEntry();

    template <class F>
    bool SetAt(Entry* table, unsigned int hash, const Key& key, const Value& value, F& functor);

    uint32_t unk00;
    uint32_t size;
    uint32_t freeCount;
    uint32_t lastFree;
    Entry* sentinel;
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::AllocatorType {
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    bool GetAtImpl(const typename Kernel::Key& key, typename Kernel::Value& value) const
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        return Kernel::GetAt(this->entries, hash, key, value);
    }

    bool RemoveAt(const typename Kernel::Key& key)
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        typename Kernel::AlwaysMatchFunctor functor;
        return Kernel::ConditionalRemoveAt(this->entries, hash, key, functor);
    }

private:
    void Rehash();
};

template <class K, class V, template <class, class> class Table>
class BSTHashMap {
public:
    bool GetAt(const K& key, V& value) const { return table.GetAtImpl(key, value); }
    bool RemoveAt(const K& key) { return table.RemoveAt(key); }

    uint64_t unk00;
    BSTScatterTableBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> > table;
};

struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* operator->() const { return pPtr; }

    T* pPtr;
};

namespace GameScript {
namespace Internal {

class AnimationCallbacks {
public:
    void ReceivedEvent(const BSFixedString& aEvent);
    unsigned int GetHandle() const { return uiHandle; }
    bool IsComplete() const { return uiReceived == uiExpected; }
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t uiHandle;
    uint64_t unk10;
    uint32_t unk18;
    volatile uint32_t uiReceived;   // Q14: volatile, so it is read before uiExpected
    uint32_t uiExpected;
};

}

class AnimCallbackMgr {
public:
    void ProcessAnimationEvent(const BSTSmartPointer<Internal::AnimationCallbacks, BSTSmartPointerIntrusiveRefCount>& aspSender, const BSFixedString& aEvent);

    uint32_t unk00;
    BSSpinLock kWaitingObjectsLock;
    BSTHashMap<unsigned int, BSTSmartPointer<Internal::AnimationCallbacks, BSTSmartPointerIntrusiveRefCount>, BSTDefaultScatterTable> kWaitingObjects;
};

// src: PC_PDB_2019 0x1412cbd10
void AnimCallbackMgr::ProcessAnimationEvent(const BSTSmartPointer<Internal::AnimationCallbacks, BSTSmartPointerIntrusiveRefCount>& aspSender, const BSFixedString& aEvent)
{
    BSAutoLock<BSSpinLock> lock(kWaitingObjectsLock);
    aspSender->ReceivedEvent(aEvent);
    if (aspSender->uiReceived == aspSender->uiExpected) {
        AutoMemContext context(0x12);
        unsigned int handle = aspSender->uiHandle;
        kWaitingObjects.RemoveAt(handle);
    }
}

}
}   // namespace ns_GameScript_AnimCallbackMgr_ProcessAnimationEvent

// @f4 0x1412cbe00  game/script/eventhandlers/BGSGameScriptAnimCallbackMgr.cpp:908
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_GameScript_AnimCallbackMgr_GetOrCreateCallback {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

extern char BSTScatterTableKernel_deadbeef_CallbackList[];
extern "C" TESForm* TESForm_GetFormByNumericID(unsigned int auiFormID);

template <class T0, class T1>
struct BSTDefaultScatterTable;

namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, unsigned int value, unsigned int seed);
}

extern __declspec(thread) unsigned int etMemContextS;

class AutoMemContext {
public:
    AutoMemContext(uint32_t context) : previous(etMemContextS) { etMemContextS = context; }
    ~AutoMemContext() { etMemContextS = previous; }

    uint32_t previous;
};


template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArray() {}
    ~BSTArray()
    {
        T* items = static_cast<T*>(this->QBuffer());
        if (items) {
            uint32_t count = size;
            for (uint32_t i = 0; i < count; ++i)
                items[i].~T();
            this->Deallocate();
            size = 0;
        }
    }
    void Clear()
    {
        T* items = static_cast<T*>(this->QBuffer());
        if (items) {
            uint32_t count = size;
            for (uint32_t i = 0; i < count; ++i)
                items[i].~T();
            this->Deallocate();
            size = 0;
        }
    }
    class iterator {
    public:
        iterator(T* apItem) : item(apItem) {}
        iterator(const iterator& o) : item(o.item) {}
        T& operator*() const { return *item; }
        bool operator!=(const iterator& other) const { return item != other.item; }
        iterator& operator++()
        {
            ++item;
            return *this;
        }

        T* item;
    };

    __forceinline T* begin()
    {
        if (!size)
            return 0;
        return static_cast<T*>(this->data);
    }
    __forceinline T* end()
    {
        if (!size)
            return 0;
        return static_cast<T*>(this->data) + size;
    }
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
};

struct BSTSmartPointerIntrusiveRefCount {
    template <class T>
    static void Acquire(T* object) { object->IncRef(); }
    template <class T>
    static void Release(T* object)
    {
        if (!object->DecRef())
            delete object;
    }
};

template <class T, class Manager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer()
    {
        T* object = pPtr;
        if (object)
            Manager::Release(object);
    }
    BSTSmartPointer& operator=(const BSTSmartPointer& other)
    {
        T* previous = pPtr;
        if (previous != other.pPtr) {
            T* object = other.pPtr;
            if (object)
                Manager::Acquire(object);
            pPtr = object;
            if (previous)
                Manager::Release(previous);
        }
        return *this;
    }
    BSTSmartPointer& operator=(T* object)
    {
        T* previous = pPtr;
        if (object != previous) {
            if (object)
                Manager::Acquire(object);
            pPtr = object;
            if (previous)
                Manager::Release(previous);
        }
        return *this;
    }
    void reset()
    {
        T* previous = pPtr;
        if (previous) {
            pPtr = 0;
            Manager::Release(previous);
        }
    }
    T* operator->() const { return pPtr; }
    operator T*() const { return pPtr; }

    T* pPtr;
};

class BSIntrusiveRefCounted {
public:
    BSIntrusiveRefCounted() : uiRefCount(0) {}
    void IncRef() { _InterlockedIncrement(&uiRefCount); }
    unsigned int DecRef() { return _InterlockedDecrement(&uiRefCount); }

    long uiRefCount;
};

template <class E>
class BSTEventSource;

template <class E>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual int ProcessEvent(const E& aEvent, BSTEventSource<E>* apSource) = 0;
};

template <class E>
class BSTEventSource {
public:
    void RegisterSink(BSTEventSink<E>* apSink);
};

struct BSActiveGraphIfInactiveEvent;
namespace BGSInventoryListEvent {
struct Event;
}

namespace AnimationSystemUtils {
template <class E>
struct GetEventSourcePointersFunctor {
    GetEventSourcePointersFunctor(BSScrapArray<BSTEventSource<E>*>& arSources) : rSources(arSources), bDone(false) {}

    BSScrapArray<BSTEventSource<E>*>& rSources;
    bool bDone;
};
}

class BSAnimationGraphManager : public BSTEventSink<BSAnimationGraphEvent>, public BSIntrusiveRefCounted {
public:
    virtual ~BSAnimationGraphManager();
    template <class F>
    void ForEachAnimationGraph(F& arFunctor);
};

class IAnimationGraphManagerHolder {
public:
    virtual ~IAnimationGraphManagerHolder();
    virtual bool NotifyAnimationGraphImpl(const BSFixedString& aEventName);
    virtual void EventSuccessfullyProcessed();
    virtual void ModifyInitialAnimationStateImpl(bool abUnk);
    virtual bool GetAnimationGraphManagerImpl(BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount>& arspManager) const;
};


class TESObjectREFR : public TESForm, public BSHandleRefObject, public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>, public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder {
};

struct BSTScatterTableDefaultKVStorage {
    template <class E>
    static auto GetKey(const E& entry) -> decltype((entry.first)) { return entry.first; }
    template <class E>
    static auto GetValue(E& entry) -> decltype((entry.second)) { return entry.second; }
    template <class E, class K, class V>
    static void Construct(E& entry, const K& key, const V& value)
    {
        entry.first = key;
        entry.second = value;
    }
};

template <class K, class V, class Storage>
struct BSTScatterTableEntry {
    bool IsEmpty() const { return !next; }
    const K& GetKey() const { return Storage::GetKey(*this); }
    V& GetValue() { return Storage::GetValue(*this); }
    BSTScatterTableEntry* GetNext() const { return next; }
    void SetNext(BSTScatterTableEntry* entry) { next = entry; }
    void Construct(const K& key, const V& value, BSTScatterTableEntry* nextEntry)
    {
        Storage::Construct(*this, key, value);
        next = nextEntry;
    }
    void Relocate(const BSTScatterTableEntry& other) { memcpy_s(this, sizeof(BSTScatterTableEntry), &other, sizeof(other)); }

    K first;
    V second;
    BSTScatterTableEntry* next;
};

template <class K>
struct BSTScatterTableDefaultHashPolicy {
    static bool Equal(const K& left, const K& right) { return left == right; }
    static unsigned int Hash(const K& key)
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, key, 0);
        return hash;
    }
};

template <class E>
struct BSTScatterTableHeapAllocator {
    uint64_t unk00;
    E* entries;
};

template <class K, class V, class Storage, class HashPolicy, class Allocator, unsigned int MinSize>
struct BSTScatterTableTraits {
    typedef K Key;
    typedef V Value;
    typedef Allocator AllocatorType;
    typedef HashPolicy Hasher;
    typedef BSTScatterTableEntry<K, V, Storage> Entry;
};

template <class Traits>
class BSTScatterTableKernel {
public:
    typedef typename Traits::Key Key;
    typedef typename Traits::Value Value;
    typedef typename Traits::Entry Entry;

    struct NoOpPreviousValueFunctor {
        void operator()(const Value&) const {}
    };

    Entry* GetEntry(Entry* table, unsigned int hash) const { return table + (hash & (size - 1)); }

    const Entry* GetAt(const Entry* table, unsigned int hash, const Key& key) const
    {
        const Entry* found = 0;
        if (table) {
            const Entry* entry = table + (hash & (size - 1));
            if (entry && entry->next) {
                do {
                    if (entry->first == key) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        return found;
    }

    template <class T>
    bool GetAt(const Entry* table, unsigned int hash, const Key& key, T& value) const;

    Entry* GetNewEntry();

    template <class F>
    bool SetAt(Entry* table, unsigned int hash, const Key& key, const Value& value, F& functor);

    BSTScatterTableKernel(Entry* marker) : size(0), freeCount(0), lastFree(0), sentinel(marker) {}

    uint32_t unk00;
    uint32_t size;
    uint32_t freeCount;
    uint32_t lastFree;
    Entry* sentinel;
};

// @f4-second-body 0x1412ce960
template <class Traits>
template <class F>
bool BSTScatterTableKernel<Traits>::SetAt(Entry* table, unsigned int hash, const Key& key, const Value& value, F& functor)
{
    if (table) {
        Entry* entry = GetEntry(table, hash);
        if (entry->IsEmpty()) {
            entry->Construct(key, value, sentinel);
            --freeCount;
            return true;
        }

        Entry* current = entry;
        do {
            if (Traits::Hasher::Equal(current->GetKey(), key)) {
                functor(current->GetValue());
                current->GetValue() = value;
                return true;
            }
            current = current->GetNext();
        } while (current != sentinel);

        Entry* fresh = GetNewEntry();
        if (fresh) {
            Entry* home = GetEntry(table, Traits::Hasher::Hash(entry->GetKey()));
            if (entry == home) {
                fresh->Construct(key, value, entry->GetNext());
                entry->SetNext(fresh);
            } else {
                while (home->GetNext() != entry)
                    home = home->GetNext();
                fresh->Relocate(*entry);
                home->SetNext(fresh);
                entry->Construct(key, value, sentinel);
            }
            return true;
        }
        return false;
    }
    return false;
}

// @f4-second-body 0x1412ce290
template <class Traits>
template <class T>
bool BSTScatterTableKernel<Traits>::GetAt(const Entry* table, unsigned int hash, const Key& key, T& value) const
{
    const Entry* entry = GetAt(table, hash, key);
    bool found = entry != 0;
    if (found)
        value = entry->second;
    return found;
}

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::AllocatorType {
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    BSTScatterTableBase() : Kernel(reinterpret_cast<typename Kernel::Entry*>(BSTScatterTableKernel_deadbeef_CallbackList)) { this->entries = 0; }

    bool GetAtImpl(const typename Kernel::Key& key, typename Kernel::Value& value) const
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        return Kernel::GetAt(this->entries, hash, key, value);
    }

    __forceinline void SetAt(const typename Kernel::Key& key, const typename Kernel::Value& value)
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->entries, hash, key, value, functor))
            Rehash();
    }

private:
    void Rehash();
};

template <class K, class V, template <class, class> class Table>
class BSTHashMap {
public:
    bool GetAt(const K& key, V& value) const { return table.GetAtImpl(key, value); }
    void SetAt(const K& key, const V& value) { table.SetAt(key, value); }

    uint64_t unk00;
    BSTScatterTableBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> > table;
};


namespace GameScript {
namespace Internal {

class AnimationCallbacks : public BSTEventSink<BSAnimationGraphEvent>, public BSIntrusiveRefCounted {
public:
    static void* operator new(size_t size) { return MemoryManager::Instance().Allocate(size, 0, false); }
    static void operator delete(void* memory) { MemoryManager::Instance().Deallocate(memory, false); }

    AnimationCallbacks(unsigned int auiFormID, BSScrapArray<BSTEventSource<BSAnimationGraphEvent>*>& arSources) : uiFormID(auiFormID)
    {
        for (BSScrapArray<BSTEventSource<BSAnimationGraphEvent>*>::iterator it = arSources.begin(), itEnd = arSources.end(); it != itEnd; ++it) {
            if (*it)
                (*it)->RegisterSink(this);
        }
    }
    virtual ~AnimationCallbacks();
    virtual int ProcessEvent(const BSAnimationGraphEvent& aEvent, BSTEventSource<BSAnimationGraphEvent>* apSource);

    unsigned int uiFormID;
    BSTHashMap<unsigned int, unsigned int, BSTDefaultScatterTable> unk10;
};

}

class AnimCallbackMgr {
private:
    bool GetOrCreateCallback(unsigned int auiFormID, BSTSmartPointer<Internal::AnimationCallbacks, BSTSmartPointerIntrusiveRefCount>& arpCallbackObj);

    uint32_t unk00;
    BSSpinLock kWaitingObjectsLock;
    BSTHashMap<unsigned int, BSTSmartPointer<Internal::AnimationCallbacks, BSTSmartPointerIntrusiveRefCount>, BSTDefaultScatterTable> kWaitingObjects;
};

// src: PC_PDB_2019 0x1412cbe00
bool AnimCallbackMgr::GetOrCreateCallback(unsigned int auiFormID, BSTSmartPointer<Internal::AnimationCallbacks, BSTSmartPointerIntrusiveRefCount>& arpCallbackObj)
{
    arpCallbackObj.reset();
    if (!kWaitingObjects.GetAt(auiFormID, arpCallbackObj) || !arpCallbackObj.pPtr) {
        BSScrapArray<BSTEventSource<BSAnimationGraphEvent>*> sourcesA;
        sourcesA.Clear();
        TESForm* pform = TESForm_GetFormByNumericID(auiFormID);
        if (pform && pform->IsReference()) {
            BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount> spmanager;
            static_cast<TESObjectREFR*>(pform)->GetAnimationGraphManagerImpl(spmanager);
            if (spmanager.pPtr) {
                AnimationSystemUtils::GetEventSourcePointersFunctor<BSAnimationGraphEvent> functor(sourcesA);
                spmanager->ForEachAnimationGraph(functor);
            }
        }
        bool bfound = false;
        BSScrapArray<BSTEventSource<BSAnimationGraphEvent>*>::iterator it = sourcesA.begin();
        BSScrapArray<BSTEventSource<BSAnimationGraphEvent>*>::iterator itEnd = sourcesA.end();
        BSScrapArray<BSTEventSource<BSAnimationGraphEvent>*>::iterator& cur = it;   // Q14: the walk goes through a reference
        for (; cur != itEnd; ++cur) {
            if (*cur) {
                bfound = true;
                break;
            }
        }
        if (bfound) {
            AutoMemContext context(0x12);
            arpCallbackObj = new Internal::AnimationCallbacks(auiFormID, sourcesA);
            kWaitingObjects.SetAt(auiFormID, arpCallbackObj);
        } else {
            arpCallbackObj.reset();
        }
    }
    return arpCallbackObj.pPtr != 0;
}

}
}   // namespace ns_GameScript_AnimCallbackMgr_GetOrCreateCallback
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x1412cc750  bsscript/bsscripttypetraitsobject.inl:44
namespace ns_BSScript_Internal_CreateVarFromValue_TESObjectREFR_BGSGameScriptAnimCallbackMgr {
struct ObjectTypeInfo {
    virtual void DeleteThis(uint32_t flags);
    long uiRefCount;
};

struct TypePtr {
    ObjectTypeInfo* ptr;
    TypePtr() : ptr(0) {}
    ~TypePtr() {
        ObjectTypeInfo* p = ptr;
        if (p && _InterlockedDecrement(&p->uiRefCount) == 0) {
            p->DeleteThis(1);
        }
    }
};

struct Variable {
    VarType type;
    uint64_t value;
};

struct IObjectHandlePolicy {
    virtual void v0(); virtual void HandleIsType(); virtual void GetHandleType(); virtual void IsHandleLoaded();
    virtual void IsHandleObjectAvailable(); virtual void ShouldAttemptToCleanHandle(); virtual void EmptyHandle();
    virtual void* GetHandle(uint32_t kind, void* obj);
};

struct IVirtualMachine {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8();
    virtual bool ResolveType(uint32_t kind, ObjectTypeInfo** out);
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13();
    virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17();
    virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21();
    virtual void v22();
    virtual bool CreateObject(void* namePtr, void** outObj);
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual void v29(); virtual void v30();
    virtual bool FindBoundObject(void* handle, const char* name, uint32_t a, void** outObj, bool b);
    virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35();
    virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43();
    virtual void v44(); virtual void v45(); virtual void v46(); virtual void v47();
    virtual void v48(); virtual void v49(); virtual void v50();
    virtual IObjectHandlePolicy* GetPolicy();
};

extern "C" {
extern uint8_t MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
VarType* BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(VarType* out, TypePtr* ptr, bool arr);
uint8_t* BSScript_TypeInfo_GetObjectTypeInfo(VarType* vt);
const char* BSFixedString_QString(void* p);
void BSScript_Internal_BindCObject_TESObjectREFR_BGSGameScriptAnimCallbackMgr(void** objPtr, void* obj, IObjectHandlePolicy* pol, IVirtualMachine* vm);
VarType* BSScript_TypeInfo_ctor_ObjectTypeInfo(VarType* out, uint8_t* info, bool arr);
void BSScript_Variable_Cleanup(Variable* v);
void BSScript_Variable_FromObject_BSScriptVariable(Variable* dst, void** objPtr);
int BSScript_Object_DecRef(void* p);
void BSScript_Object_dtor(void* p);
void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
void MemoryManager_Deallocate(void* mgr, void* p, bool aligned);
}

static inline void* GetMemMgr() {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return &MemoryManager_Instance_cbuffer;
}

struct ObjPtr {
    void* ptr;
    ObjPtr() : ptr(0) {}
    ~ObjPtr() {
        void* p = ptr;
        if (p && BSScript_Object_DecRef(p) == 0) {
            BSScript_Object_dtor(p);
            MemoryManager_Deallocate(GetMemMgr(), p, false);
        }
    }
};

static inline void InitType(VarType* t) {
    t->raw64 = 0;
    t->raw = 0;
}

static inline void ResetVar(Variable* v, const VarType& t) {
    Variable old;
    old.type = v->type;
    v->type = t;
    old.value = v->value;
    v->value = 0;
    BSScript_Variable_Cleanup(&old);
}

// Binds a script object of VM type 0x40 and stores it in the output variable.
// src: reasoned name
Variable* BindScriptObject(Variable* out, void* obj, IVirtualMachine* arVM) {
    InitType(&out->type);
    out->value = 0;
    if (obj) {
        VarType vt;
        {
            TypePtr tp;
            VarType tmp;
            VarType def;
            VarType* p;
            if (arVM->ResolveType(0x40, &tp.ptr)) {
                p = BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(&tmp, &tp, false);
            } else {
                def.raw64 = 0;
                def.raw = 1;
                p = &def;
            }
            vt = *p;
        }
        uint8_t* info = BSScript_TypeInfo_GetObjectTypeInfo(&vt);
        ObjPtr objPtr;
        void* handle = arVM->GetPolicy()->GetHandle(0x40, obj);
        const char* clsName = BSFixedString_QString(info + 0x10);
        if (!arVM->FindBoundObject(handle, clsName, 0, &objPtr.ptr, false)) {
            if (arVM->CreateObject(info + 0x10, &objPtr.ptr) && objPtr.ptr) {
                BSScript_Internal_BindCObject_TESObjectREFR_BGSGameScriptAnimCallbackMgr(&objPtr.ptr, obj, arVM->GetPolicy(), arVM);
            }
        }
        if (objPtr.ptr) {
            VarType tmp2;
            ResetVar(out, *BSScript_TypeInfo_ctor_ObjectTypeInfo(&tmp2, info, false));
            BSScript_Variable_FromObject_BSScriptVariable(out, &objPtr.ptr);
        }
    }
    return out;
}
}   // namespace ns_BSScript_Internal_CreateVarFromValue_TESObjectREFR_BGSGameScriptAnimCallbackMgr

// @f4 0x1412cd030  bscore/BSTScatterTable.h:606
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_CallbackList {
extern void GameScript_Internal_CallbackList_scalar_deleting_dtor(void* p, unsigned int flags);
extern void BSFixedString_dtor(void* str);

struct BSFixedString {
    uint64_t pData;
    __forceinline ~BSFixedString() {
        BSFixedString_dtor(this);
    }
};

struct SmartPtr {
    RefObj* ptr;
    __forceinline ~SmartPtr() {
        RefObj* p = ptr;
        if (p && (_InterlockedExchangeAdd(&p->refCount, -1) - 1) == 0) {
            GameScript_Internal_CallbackList_scalar_deleting_dtor(p, 1);
        }
    }
};

struct ScatterEntry {
    BSFixedString key;
    SmartPtr value;
    ScatterEntry* next;
    __forceinline ~ScatterEntry() { next = 0; }
};

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;
    bool ConditionalRemoveAt(ScatterEntry* entries, uint32_t hash, const BSFixedString* key, AlwaysMatch* pred);
};

// src: PC_PDB_2019 0x1412cd030
bool ScatterTable::ConditionalRemoveAt(ScatterEntry* apTable, uint32_t auiHashValue, const BSFixedString* arKey, AlwaysMatch* arFunctor) {
    bool removed = false;
    if (apTable) {
        ScatterEntry* cur = &apTable[auiHashValue & (capacity - 1)];
        if (cur->next) {
            ScatterEntry* prev = 0;
            do {
                if (cur->key.pData == arKey->pData) {
                    ScatterEntry* next = cur->next;
                    removed = true;
                    if (next == sentinel) {
                        if (prev) prev->next = sentinel;
                        cur->~ScatterEntry();
                    } else {
                        cur->~ScatterEntry();
                        memcpy_s(cur, sizeof(ScatterEntry), next, sizeof(ScatterEntry));
                        next->next = 0;
                    }
                    ++freeCount;
                } else {
                    prev = cur;
                    cur = cur->next;
                }
            } while (!removed && cur != sentinel);
        }
    }
    return removed;
}
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_CallbackList

// @f4 0x1412ce440  shared/animation/animationsystemmanagerutils.h:107
class CountedObject {
public:
    virtual void DeleteThis(uint32_t flags);

    volatile long refCount;
};

// A counted pointer.  src: modding community (NiPointer)
class ObjectPointer {
public:
    ObjectPointer() : object(0) {}
    ~ObjectPointer() {
        CountedObject* held = object;
        if (held && _InterlockedDecrement(&held->refCount) == 0) {
            held->DeleteThis(1);
        }
    }
    operator CountedObject*() const { return object; }

    CountedObject* object;
};

class ObjectSource {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void GetObject(ObjectPointer& object);
};

// What the containment visitor looks for, and whether it found it.
struct ContainsVisitor {
    void* target;
    bool found;
};

void BSAnimationGraphManager_ForEachAnimationGraph_BSAnimationGraphEvent(CountedObject* object, ContainsVisitor* visitor);

struct VisitorOwner {
    uint8_t unk00[0x48];
    ObjectSource source;
};

// True when the owner's current object contains target.
bool AnimationSystemUtils_GetEventSourcePointersFromGraph_TESObjectREFR(VisitorOwner* owner, void* target) {
    ObjectPointer object;
    owner->source.GetObject(object);
    bool found = false;
    if (object) {
        ContainsVisitor visitor = { target, found };
        BSAnimationGraphManager_ForEachAnimationGraph_BSAnimationGraphEvent(object, &visitor);
        found = visitor.found;
    }
    return found;
}

// @f4 0x1412d16b0  game/script/eventhandlers/BGSGameScriptAnimCallbackMgr.h:102
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_GameScript_Internal_CallbackList_AddEvent {
#define BSTARRAY_SPECIAL_MEMBERS

extern __declspec(thread) unsigned int etMemContextS;

class AutoMemContext {
public:
    AutoMemContext(uint32_t context) : previous(etMemContextS) { etMemContextS = context; }
    ~AutoMemContext() { etMemContextS = previous; }

    uint32_t previous;
};

namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, uint64_t value, unsigned int seed);
}

namespace BSStringPool {
class Entry;
}

class BSFixedString {
public:
    BSFixedString(const BSFixedString& asOther);
    ~BSFixedString();

    BSStringPool::Entry* pData;
};

template <class T0, class T1>
struct BSTDefaultScatterTable;

struct BSTSmartPointerIntrusiveRefCount {
    template <class T>
    static void Acquire(T* object) { object->IncRef(); }
    template <class T>
    static __forceinline void Release(T* object)
    {
        if (!object->DecRef())
            delete object;
    }
};

template <class T, class Manager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(T* object) : pPtr(object)
    {
        if (object)
            Manager::Acquire(object);
    }
    BSTSmartPointer(const BSTSmartPointer& other) : pPtr(other.pPtr)
    {
        if (other.pPtr)
            Manager::Acquire(other.pPtr);
    }
    ~BSTSmartPointer()
    {
        T* object = pPtr;
        if (object)
            Manager::Release(object);
    }
    BSTSmartPointer& operator=(const BSTSmartPointer& other)
    {
        T* previous = pPtr;
        if (previous != other.pPtr) {
            T* object = other.pPtr;
            if (object)
                Manager::Acquire(object);
            pPtr = object;
            if (previous)
                Manager::Release(previous);
        }
        return *this;
    }
    BSTSmartPointer& operator=(T* object)
    {
        if (object != pPtr) {
            T* previous = pPtr;
            if (object)
                Manager::Acquire(object);
            pPtr = object;
            if (previous)
                Manager::Release(previous);
        }
        return *this;
    }
    T* operator->() const { return pPtr; }
    operator T*() const { return pPtr; }

    T* pPtr;
};

class BSIntrusiveRefCounted {
public:
    BSIntrusiveRefCounted() : uiRefCount(0) {}
    void IncRef() { _InterlockedIncrement(&uiRefCount); }
    unsigned int DecRef() { return _InterlockedDecrement(&uiRefCount); }

    long uiRefCount;
};

namespace BSScript {
class IVMSaveLoadInterface;

class Object {
public:
    static void operator delete(void* memory) { MemoryManager::Instance().Deallocate(memory, false); }

    ~Object();
    void IncRef();
    unsigned int DecRef();
};

class IVirtualMachine : public BSIntrusiveRefCounted {
public:
    virtual ~IVirtualMachine();
};
}

namespace BSStorageDefs {
enum ErrorCode {
    kNone
};
}


struct BSTScatterTableDefaultKVStorage {
    template <class E>
    static auto GetKey(const E& entry) -> decltype((entry.first)) { return entry.first; }
    template <class E>
    static auto GetValue(E& entry) -> decltype((entry.second)) { return entry.second; }
    template <class E, class K, class V>
    static void Construct(E& entry, const K& key, const V& value)
    {
        entry.first = key;
        entry.second = value;
    }
};

template <class K, class V, class Storage>
struct BSTScatterTableEntry {
    bool IsEmpty() const { return !next; }
    const K& GetKey() const { return Storage::GetKey(*this); }
    V& GetValue() { return Storage::GetValue(*this); }
    BSTScatterTableEntry* GetNext() const { return next; }
    void SetNext(BSTScatterTableEntry* entry) { next = entry; }
    void Construct(const K& key, const V& value, BSTScatterTableEntry* nextEntry)
    {
        Storage::Construct(*this, key, value);
        next = nextEntry;
    }
    void Relocate(const BSTScatterTableEntry& other) { memcpy_s(this, sizeof(BSTScatterTableEntry), &other, sizeof(other)); }

    K first;
    V second;
    BSTScatterTableEntry* next;
};

template <class K>
struct BSTScatterTableDefaultHashPolicy {
    static bool Equal(const K& left, const K& right) { return left == right; }
    static unsigned int Hash(const K& key)
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, reinterpret_cast<uint64_t>(key), 0);
        return hash;
    }
};

template <class E>
struct BSTScatterTableHeapAllocator {
    uint64_t unk00;
    E* entries;
};

template <class K, class V, class Storage, class HashPolicy, class Allocator, unsigned int MinSize>
struct BSTScatterTableTraits {
    typedef K Key;
    typedef V Value;
    typedef Allocator AllocatorType;
    typedef HashPolicy Hasher;
    typedef BSTScatterTableEntry<K, V, Storage> Entry;
};

template <class Traits>
class BSTScatterTableKernel {
public:
    typedef typename Traits::Key Key;
    typedef typename Traits::Value Value;
    typedef typename Traits::Entry Entry;

    struct NoOpPreviousValueFunctor {
        void operator()(const Value&) const {}
    };

    Entry* GetEntry(Entry* table, unsigned int hash) const { return table + (hash & (size - 1)); }

    Entry* GetAt(Entry* table, unsigned int hash, const Key& key) const
    {
        Entry* found = 0;
        if (table) {
            Entry* entry = GetEntry(table, hash);
            if (entry && entry->next) {
                do {
                    if (Traits::Hasher::Equal(entry->first, key)) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        return found;
    }

    template <class T>
    bool GetAt(Entry* table, unsigned int hash, const Key& key, T& value) const
    {
        Entry* entry = GetAt(table, hash, key);
        bool found = entry != 0;
        if (found)
            value = entry->second;
        return found;
    }

    Entry* GetNewEntry();

    template <class F>
    bool SetAt(Entry* table, unsigned int hash, const Key& key, const Value& value, F& functor);

    uint32_t unk00;
    uint32_t size;
    uint32_t freeCount;
    uint32_t lastFree;
    Entry* sentinel;
};

// @f4-second-body 0x1412ceb20
template <class Traits>
template <class F>
bool BSTScatterTableKernel<Traits>::SetAt(Entry* table, unsigned int hash, const Key& key, const Value& value, F& functor)
{
    if (table) {
        Entry* entry = GetEntry(table, hash);
        if (entry->IsEmpty()) {
            entry->Construct(key, value, sentinel);
            --freeCount;
            return true;
        }

        Entry* current = entry;
        do {
            if (Traits::Hasher::Equal(current->GetKey(), key)) {
                functor(current->GetValue());
                current->GetValue() = value;
                return true;
            }
            current = current->GetNext();
        } while (current != sentinel);

        Entry* fresh = GetNewEntry();
        if (fresh) {
            Entry* home = GetEntry(table, Traits::Hasher::Hash(entry->GetKey()));
            if (entry == home) {
                fresh->Construct(key, value, entry->GetNext());
                entry->SetNext(fresh);
            } else {
                while (home->GetNext() != entry)
                    home = home->GetNext();
                fresh->Relocate(*entry);
                home->SetNext(fresh);
                entry->Construct(key, value, sentinel);
            }
            return true;
        }
        return false;
    }
    return false;
}

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::AllocatorType {
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    bool GetAtImpl(const typename Kernel::Key& key, typename Kernel::Value& value) const
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        return Kernel::GetAt(this->entries, hash, key, value);
    }

    __forceinline void SetAt(const typename Kernel::Key& key, const typename Kernel::Value& value)
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->entries, hash, key, value, functor))
            Rehash();
    }

private:
    void Rehash();
};

template <class K, class V, template <class, class> class Table>
class BSTHashMap {
public:
    bool GetAt(const K& key, V& value) const { return table.GetAtImpl(key, value); }
    __forceinline void SetAt(const K& key, const V& value) { table.SetAt(key, value); }

    uint64_t unk00;
    BSTScatterTableBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> > table;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    void Add(const T& item)
    {
        uint32_t index = AddUninitialized(BSTArrayAllocatorFunctor<Allocator>(this), this->capacity, sizeof(T));
        if (index != 0xFFFFFFFF) {
            T* slot = &this->data[index];
            if (slot)
                new (slot) T(item);
        }
    }
};

namespace GameScript {
namespace Internal {

class LatentAnimationCallback : public BSIntrusiveRefCounted {
public:
    static void* operator new(size_t size) { return MemoryManager::Instance().Allocate(size, 0, false); }
    static void operator delete(void* memory) { MemoryManager::Instance().Deallocate(memory, false); }

    LatentAnimationCallback() : uiEventCount(0), uiStackID(0) {}
    bool Load(const BSStorage& aStorage);

    unsigned int uiEventCount;
    unsigned int uiStackID;
    BSTSmartPointer<BSScript::IVirtualMachine, BSTSmartPointerIntrusiveRefCount> spVM;
};

class AnimationEventCallback : public BSIntrusiveRefCounted {
public:
    static void* operator new(size_t size) { return MemoryManager::Instance().Allocate(size, 0, false); }
    static void operator delete(void* memory) { MemoryManager::Instance().Deallocate(memory, false); }

    AnimationEventCallback(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>& apObject, unsigned int auiSenderFormID, const BSFixedString& asEventName)
        : spObject(apObject), uiSenderFormID(auiSenderFormID), sEventName(asEventName) {}
    ~AnimationEventCallback();
    bool Load(const BSScript::IVMSaveLoadInterface& aSaveLoadInterface, const BSStorage& aStorage, bool& arValidObject);

    BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> spObject;
    unsigned int uiSenderFormID;
    BSFixedString sEventName;
};

class CallbackList : public BSIntrusiveRefCounted {
public:
    bool Load(const BSScript::IVMSaveLoadInterface& aSaveLoadInterface, const BSStorage& aStorage, bool& arDataValid);

    unsigned int uiSenderFormID;
    BSFixedString sEventName;
    BSTArray<BSTSmartPointer<LatentAnimationCallback, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator> kLatentCallbacks;
    BSTHashMap<BSScript::Object*, BSTSmartPointer<AnimationEventCallback, BSTSmartPointerIntrusiveRefCount>, BSTDefaultScatterTable> kEventCallbacks;
public:
  void AddEvent(BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount> const& apTargetObj);
};

}
}

// src: PC_PDB_2019 0x1412d16b0
void GameScript::Internal::CallbackList::AddEvent(BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount> const& apTargetObj)
{
    BSTSmartPointer<AnimationEventCallback, BSTSmartPointerIntrusiveRefCount> spExisting;
    bool bExists = kEventCallbacks.GetAt(apTargetObj, spExisting);
    AutoMemContext context(0x12);
    if (bExists || !bExists)   // Q14: always true; keeps the lookup result live so the SetAt argument temporary gets the game's register and stack layout
        kEventCallbacks.SetAt(apTargetObj, BSTSmartPointer<AnimationEventCallback, BSTSmartPointerIntrusiveRefCount>(new AnimationEventCallback(apTargetObj, uiSenderFormID, sEventName)));
}
}   // namespace ns_GameScript_Internal_CallbackList_AddEvent
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x1412d1940  game/script/eventhandlers/BGSGameScriptAnimCallbackMgr.h:94
namespace ns_GameScript_Internal_CallbackList_AddLatent {
// src: PC_PDB_2019 0x1412d1940
// Latent animation callbacks: AddLatent appends one smart pointer to the
// list's latent-callback array while the thread's scratch heap is selected.

// The thread's current scratch-heap id (a thread-local word).
extern __declspec(thread) uint32_t etMemContextS;

// Private stand-ins until include/ has these types (Q5).
// The engine's reference-counted base (refcount at offset 0).
class BSIntrusiveRefCounted
{
public:
    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }

    uint32_t uiRefCount;
};

namespace GameScript
{
namespace Internal
{
    // src: PC_PDB_2019 (GameScript::Internal::LatentAnimationCallback)
    class LatentAnimationCallback : public BSIntrusiveRefCounted
    {
    };
}
}

// src: PC_PDB_2019 (BSTSmartPointerIntrusiveRefCount): the pointer policy that
// keeps the pointee's own reference count.
struct BSTSmartPointerIntrusiveRefCount
{
    static void AddRef(GameScript::Internal::LatentAnimationCallback* apObject)
    {
        apObject->IncRefCount();
    }
};

// src: PC_PDB_2019 (BSTSmartPointer): a strong pointer to a reference-counted object.
template <class T, class TRefCountPolicy>
class BSTSmartPointer
{
public:
    BSTSmartPointer& operator=(const BSTSmartPointer& arOther)
    {
        pPtr = arOther.pPtr;
        if (arOther.pPtr)
            TRefCountPolicy::AddRef(arOther.pPtr);
        return *this;
    }

    T* pPtr;
};

namespace GameScript
{
namespace Internal
{
    typedef BSTSmartPointer<LatentAnimationCallback, BSTSmartPointerIntrusiveRefCount> LatentCallbackPtr;

    // The array of latent callbacks: the heap allocator, then the element count.
    struct LatentCallbackArray : BSTArrayHeapAllocator, BSTArrayBase
    {
    };

    // src: PC_PDB_2019 (GameScript::Internal::CallbackList)
    class CallbackList : public BSIntrusiveRefCounted
    {
    public:
        void AddLatent(const LatentCallbackPtr& apCallback);

    private:
        uint32_t uiSenderFormID;              // 0x04
        BSFixedString sEventName;             // 0x08
        LatentCallbackArray kLatentCallbacks; // 0x10
        // kEventCallbacks (BSTHashMap) follows at 0x28.
    };
}
}

// Selects the thread's scratch heap for the duration of a scope; the previous
// heap id is put back when the scope ends.
struct ThreadScrapHeapScope
{
    explicit ThreadScrapHeapScope(uint32_t aHeapID) : m_savedHeapID(etMemContextS)
    {
        etMemContextS = aHeapID;
    }
    ~ThreadScrapHeapScope() { etMemContextS = m_savedHeapID; }

    uint32_t m_savedHeapID;
};

void GameScript::Internal::CallbackList::AddLatent(const LatentCallbackPtr& apCallback)
{
    // The new callback is allocated out of the scratch heap.
    ThreadScrapHeapScope l_heapScope(0x12);

    LatentCallbackArray* l_pCallbacks = &kLatentCallbacks;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> l_allocator(l_pCallbacks);
    uint32_t l_index = l_pCallbacks->AddUninitialized(l_allocator,
        l_pCallbacks->capacity,
        (uint32_t)sizeof(LatentCallbackPtr));
    if (l_index != (uint32_t)-1)
    {
        LatentCallbackPtr* l_pSlot = &((LatentCallbackPtr*)l_pCallbacks->data)[l_index];
        if (l_pSlot)
            *l_pSlot = apCallback;
    }
}
}   // namespace ns_GameScript_Internal_CallbackList_AddLatent

// @f4 0x1412d36d0  game/script/eventhandlers/BGSGameScriptAnimCallbackMgr.h:114
namespace ns_GameScript_Internal_CallbackList_RemoveEvent {
// Files the allocations of a scope under one memory context.
struct MemoryContextScope {
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }

    uint32_t uiPrevious;
};

namespace BSCRC32 {
void GenerateCRC(unsigned int& aruiCRC, unsigned __int64 aulValue, unsigned int auiSeed);
}

namespace BSScript {
class Object;
}

template <class T, class RefCount>
class BSTSmartPointer {
public:
    T* pPtr;
};

class BSTSmartPointerIntrusiveRefCount;

namespace GameScript {
namespace Internal {
class AnimationEventCallback;
}
}

// src: PC_PDB_2019 (BSTScatterTableEntry<BSScript::Object*, BSTSmartPointer<AnimationEventCallback>, BSTScatterTableDefaultKVStorage>:
// key, value, then the next slot of its chain)
struct CallbackEntry {
    BSScript::Object* pKey;                                                         // 0x00
    BSTSmartPointer<GameScript::Internal::AnimationEventCallback, BSTSmartPointerIntrusiveRefCount> spValue;  // 0x08
    CallbackEntry* pNext;                                                           // 0x10
};

// the entry's scatter-table destruction (in the map as the entry's scalar deleting destructor; called with flags 0)
void* BSTScatterTableEntry_scalar_deleting_dtor_AnimationEventCallback(CallbackEntry* apEntry, unsigned int auiFlags);

namespace GameScript {
namespace Internal {

// src: PC_PDB_2019 (GameScript::Internal::CallbackList, 88 bytes)
class CallbackList {
public:
    void RemoveEvent(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>& apTargetObj);

    unsigned int uiRefCount;        // 0x00 BSIntrusiveRefCounted
    unsigned int uiSenderFormID;    // 0x04
    BSFixedString sEventName;       // 0x08
    char kLatentCallbacks[0x18];    // 0x10 BSTArray<BSTSmartPointer<LatentAnimationCallback>> (not used here)
    // 0x28 kEventCallbacks: BSTHashMap<BSScript::Object*, BSTSmartPointer<AnimationEventCallback>, BSTDefaultScatterTable>;
    // its scatter table starts at 0x30
    unsigned __int64 uiPad28;
    unsigned int uiPad30;
    unsigned int uiCapacity;        // 0x34
    unsigned int uiFree;            // 0x38
    unsigned int uiPad3c;
    CallbackEntry* pSentinel;       // 0x40
    unsigned __int64 uiPad48;
    CallbackEntry* pEntries;        // 0x50
};

// src: PC_PDB_2019 0x1412d36d0
// The map's remove-by-key inlined: one exit, the loop stops once the entry is removed.
void CallbackList::RemoveEvent(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>& apTargetObj)
{
    MemoryContextScope Context(0x12);
    BSScript::Object* pKey = apTargetObj.pPtr;
    unsigned int uiHash;
    BSCRC32::GenerateCRC(uiHash, reinterpret_cast<unsigned __int64>(pKey), 0);
    bool bRemoved = false;
    if (pEntries) {
        CallbackEntry* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
        if (pEntry->pNext) {
            CallbackEntry* pPrev = 0;
            do {
                if (pEntry->pKey == pKey) {
                    bRemoved = true;
                    CallbackEntry* pNext = pEntry->pNext;
                    if (pNext == pSentinel) {
                        if (pPrev)
                            pPrev->pNext = pSentinel;
                        BSTScatterTableEntry_scalar_deleting_dtor_AnimationEventCallback(pEntry, 0);
                    } else {
                        BSTScatterTableEntry_scalar_deleting_dtor_AnimationEventCallback(pEntry, 0);
                        memcpy_s(pEntry, sizeof(CallbackEntry), pNext, sizeof(CallbackEntry));
                        pNext->pNext = 0;
                    }
                    ++uiFree;
                } else {
                    pPrev = pEntry;
                    pEntry = pEntry->pNext;
                }
            } while (!bRemoved && pEntry != pSentinel);
        }
    }
}
}
}
}   // namespace ns_GameScript_Internal_CallbackList_RemoveEvent
