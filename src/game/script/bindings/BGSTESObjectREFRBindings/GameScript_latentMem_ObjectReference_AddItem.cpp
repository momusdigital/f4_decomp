#include "f4_common.h"
#include "MemoryManager.h"
#include "BSPointerHandle.h"
#include "TESForm.h"
#include <intrin.h>
#include <new>
#include <stdlib.h>
#include "shared/BSStorage.h"
#include "BSTEventSink.h"
#include "types/BSTObjectArenaScrapAlloc.h"

// src: PC_PDB_2019 0x1400030d0: the engine's global allocation over its memory manager.
inline void* operator new(size_t aSize)
{
    return MemoryManager::Instance().Allocate(aSize, 0, false);
}


struct BSIntrusiveRefCounted
{
    BSIntrusiveRefCounted() : uiRefCount(0) {}
    unsigned int uiRefCount;
};

namespace BSScript
{
    class ErrorLogger
    {
    public:
        enum Severity
        {
            ERR_INFO = 0,
            ERR_WARNING = 1,
            ERR_ERROR = 2,
            ERR_FATAL = 3
        };
    };

    class TypeInfo
    {
    public:
        enum RawType : int;

        TypeInfo(RawType aeRawType)
        {
            uData.uiUnknown00 = 0;
            uData.eRawType = aeRawType;
        }

        union
        {
            RawType eRawType;
            uint64_t uiUnknown00; // meaning unknown
        } uData;
    };

    class Variable
    {
    public:
        Variable() : VarType(static_cast<TypeInfo::RawType>(0)), uiValue(0) {}
        ~Variable() { Cleanup(); }

        static const Variable& QNoneValue();

    private:
        void Cleanup();

        TypeInfo VarType;
        uint64_t uiValue;
    };
}

// The function-local `static const Variable noneVar;` of QNoneValue (BSScript_Variable_QNoneValue_noneVar), its init guard (BSScript_Variable_QNoneValue_local_static_guard)
// and its atexit destructor stub (0x142bd23c0) have no names in the shared symbol map: written by hand with the game's
// addresses (map request).
extern BSScript::Variable BSScript_Variable_QNoneValue_noneVar;
extern unsigned int BSScript_Variable_QNoneValue_local_static_guard;
void atexit_BSScript_Variable_QNoneValue_noneVar();

// src: PC_PDB_2019 (BSScript::Variable::QNoneValue, inline)
inline const BSScript::Variable& BSScript::Variable::QNoneValue()
{
    if (!(BSScript_Variable_QNoneValue_local_static_guard & 1))
    {
        BSScript_Variable_QNoneValue_local_static_guard |= 1;
        ::new (&BSScript_Variable_QNoneValue_noneVar) Variable;
        atexit(atexit_BSScript_Variable_QNoneValue_noneVar);
    }
    return BSScript_Variable_QNoneValue_noneVar;
}

struct BSTSmartPointerIntrusiveRefCount
{
    template <class T>
    static void Acquire(T* apPtr)
    {
        if (apPtr)
            _InterlockedIncrement(reinterpret_cast<long*>(&apPtr->uiRefCount));
    }

    template <class T>
    static void Release(T* apPtr)
    {
        if (apPtr && _InterlockedDecrement(reinterpret_cast<long*>(&apPtr->uiRefCount)) == 0)
            delete apPtr;
    }
};

template <class T, class RefCountPolicy>
class BSTSmartPointer
{
public:
    BSTSmartPointer(T* apPtr) : pPtr(apPtr)
    {
        RefCountPolicy::Acquire(pPtr);
    }
    ~BSTSmartPointer() { RefCountPolicy::Release(pPtr); }

private:
    T* pPtr;
};

class TESObjectREFR : public TESForm
{
public:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetHandle();
};

class TESContainer
{
public:
    static bool ContainerCanHoldForm(const TESForm* apForm);
};

template<class T0> class BSScrapArray;
template<class T0, class T1> class BSTSet;
template<class T0, class T1, unsigned int T2> class BSTObjectArena;
template<class T0, class T1> class BSTScrapHashMap;
template<class T0> class BSTThreadScrapFunction;
struct BSTScatterTableDefaultHashPolicy;
namespace BSContainer { enum ForEachResult : int; }
namespace BSJobs { class JobList; }

namespace BSScript
{
    struct ILoader;
    class ITypeLinkedCallback;
    class ObjectTypeInfo;
    class StructTypeInfo;
    class Object;
    class Struct;
    class Array;
    class IFunction;
    class BoundScript;
    class IStackCallbackFunctor;

    // The shared declaration lacks the logger template and uses a different smart-pointer policy declaration.
    class IVirtualMachine : public BSIntrusiveRefCounted
    {
    public:
        virtual ~IVirtualMachine();
        virtual void SetLoader(ILoader*) = 0;
        virtual void SetLinkedCallback(ITypeLinkedCallback*) = 0;
        virtual void Update(float) = 0;
        virtual void UpdateTasklets(float) = 0;
        virtual void SetOverstressed(bool) = 0;
        virtual bool IsCompletelyFrozen() const = 0;
        virtual bool RegisterObjectType(unsigned int, const char*) = 0;
        virtual bool GetScriptObjectType(unsigned int, BSTSmartPointer<ObjectTypeInfo, ::BSTSmartPointerIntrusiveRefCount>&) = 0;
        virtual bool GetScriptObjectType(BSFixedString const&, BSTSmartPointer<ObjectTypeInfo, ::BSTSmartPointerIntrusiveRefCount>&) = 0;
        virtual bool GetScriptObjectTypeNoLoad(unsigned int, BSTSmartPointer<ObjectTypeInfo, ::BSTSmartPointerIntrusiveRefCount>&) const = 0;
        virtual bool GetScriptObjectTypeNoLoad(BSFixedString const&, BSTSmartPointer<ObjectTypeInfo, ::BSTSmartPointerIntrusiveRefCount>&) const = 0;
        virtual bool GetTypeIDForScriptObject(BSFixedString const&, unsigned int&) const = 0;
        virtual void GetScriptObjectsWithATypeID(BSScrapArray<BSFixedString>&) const = 0;
        virtual bool GetParentNativeType(BSFixedString const&, BSTSmartPointer<ObjectTypeInfo, ::BSTSmartPointerIntrusiveRefCount>&) = 0;
        virtual bool TypeIsValid(BSFixedString const&) = 0;
        virtual bool ReloadType(const char*) = 0;
        virtual void TasksToJobs(BSJobs::JobList&) = 0;
        virtual void CalculateFullReloadList(BSTSet<BSFixedString, BSTScatterTableDefaultHashPolicy> const&, BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32>&) const = 0;
        virtual bool GetScriptStructType(BSFixedString const&, BSTSmartPointer<StructTypeInfo, ::BSTSmartPointerIntrusiveRefCount>&) = 0;
        virtual bool GetScriptStructTypeNoLoad(BSFixedString const&, BSTSmartPointer<StructTypeInfo, ::BSTSmartPointerIntrusiveRefCount>&) const = 0;
        virtual bool GetChildStructTypes(BSFixedString const&, BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32>&) const = 0;
        virtual bool CreateObject(BSFixedString const&, BSTSmartPointer<Object, ::BSTSmartPointerIntrusiveRefCount>&) = 0;
        virtual bool CreateObject(BSFixedString const&, BSTScrapHashMap<BSFixedString, Variable> const&, BSTSmartPointer<Object, ::BSTSmartPointerIntrusiveRefCount>&) = 0;
        virtual bool CreateStruct(BSFixedString const&, BSTSmartPointer<Struct, ::BSTSmartPointerIntrusiveRefCount>&) = 0;
        virtual bool CreateArray(TypeInfo::RawType, BSFixedString const&, unsigned int, BSTSmartPointer<Array, ::BSTSmartPointerIntrusiveRefCount>&) = 0;
        virtual bool CreateArray(TypeInfo const&, unsigned int, BSTSmartPointer<Array, ::BSTSmartPointerIntrusiveRefCount>&) = 0;
        virtual bool BindNativeMethod(IFunction*) = 0;
        virtual void SetCallableFromTasklets(const char*, const char*, bool) = 0;
        virtual void SetCallableFromTasklets(const char*, const char*, const char*, bool) = 0;
        virtual void ForEachBoundObject(unsigned __int64, BSTThreadScrapFunction<BSContainer::ForEachResult __cdecl(Object*)> const&) = 0;
        virtual bool FindBoundObject(unsigned __int64, const char*, bool, BSTSmartPointer<Object, ::BSTSmartPointerIntrusiveRefCount>&, bool) const = 0;
        virtual void MoveBoundObjects(unsigned __int64, unsigned __int64) = 0;
        virtual void ResetAllBoundObjects(unsigned __int64) = 0;
        virtual bool CastObject(BSTSmartPointer<Object, ::BSTSmartPointerIntrusiveRefCount> const&, BSTSmartPointer<ObjectTypeInfo, ::BSTSmartPointerIntrusiveRefCount> const&, BSTSmartPointer<Object, ::BSTSmartPointerIntrusiveRefCount>&) = 0;
        virtual bool SetPropertyValue(BSTSmartPointer<Object, ::BSTSmartPointerIntrusiveRefCount> const&, const char*, Variable const&, BSTSmartPointer<IStackCallbackFunctor, ::BSTSmartPointerIntrusiveRefCount> const&) = 0;
        virtual bool GetPropertyValue(BSTSmartPointer<Object, ::BSTSmartPointerIntrusiveRefCount> const&, const char*, BSTSmartPointer<IStackCallbackFunctor, ::BSTSmartPointerIntrusiveRefCount> const&) = 0;
        virtual bool GetVariableValue(unsigned __int64, BSFixedString const&, unsigned int, Variable&) const = 0;
        virtual bool GetVariableValue(BSTSmartPointer<Object, ::BSTSmartPointerIntrusiveRefCount> const&, unsigned int, Variable&) const = 0;
        virtual bool HandleImplementsEvent(unsigned __int64, BSFixedString const&) const = 0;
        virtual bool AddEventRelay(unsigned __int64, BSFixedString const&, BSTSmartPointer<Object, ::BSTSmartPointerIntrusiveRefCount> const&) = 0;
        virtual void RemoveEventRelay(unsigned __int64, BSFixedString const&, BSTSmartPointer<Object, ::BSTSmartPointerIntrusiveRefCount> const&) = 0;
        virtual void RemoveAllEventRelays(BSTSmartPointer<Object, ::BSTSmartPointerIntrusiveRefCount> const&) = 0;
        virtual void SendEvent(unsigned __int64, BSFixedString const&, BSTThreadScrapFunction<bool __cdecl(BSScrapArray<Variable>&)> const&, BSTThreadScrapFunction<bool __cdecl(BSTSmartPointer<Object, ::BSTSmartPointerIntrusiveRefCount> const&)> const&, BSTSmartPointer<IStackCallbackFunctor, ::BSTSmartPointerIntrusiveRefCount> const&) = 0;
        virtual bool DispatchStaticCall(BSFixedString const&, BSFixedString const&, BSTThreadScrapFunction<bool __cdecl(BSScrapArray<Variable>&)> const&, BSTSmartPointer<IStackCallbackFunctor, ::BSTSmartPointerIntrusiveRefCount> const&) = 0;
        virtual bool DispatchMethodCall(unsigned __int64, BSFixedString const&, BSFixedString const&, BSTThreadScrapFunction<bool __cdecl(BSScrapArray<Variable>&)> const&, BSTSmartPointer<IStackCallbackFunctor, ::BSTSmartPointerIntrusiveRefCount> const&) = 0;
        virtual bool DispatchMethodCall(BSTSmartPointer<Object, ::BSTSmartPointerIntrusiveRefCount> const&, BSFixedString const&, BSTThreadScrapFunction<bool __cdecl(BSScrapArray<Variable>&)> const&, BSTSmartPointer<IStackCallbackFunctor, ::BSTSmartPointerIntrusiveRefCount> const&) = 0;
        virtual bool DispatchUnboundMethodCall(unsigned __int64, BSTSmartPointer<BoundScript, ::BSTSmartPointerIntrusiveRefCount> const&, BSFixedString const&, BSTThreadScrapFunction<bool __cdecl(BSScrapArray<Variable>&)> const&, BSTSmartPointer<IStackCallbackFunctor, ::BSTSmartPointerIntrusiveRefCount> const&) = 0;
        virtual bool IsWaitingOnLatent(unsigned int) const = 0;
        virtual void ReturnFromLatent(unsigned int, Variable const&) = 0;
        template <class T>
        void PostErrorToLogger(T& arMessage, unsigned int auiStackID, ErrorLogger::Severity aeSeverity) const;
    };
}

namespace GameScript
{
    class DelayFunctor : public BSIntrusiveRefCounted
    {
    public:
        DelayFunctor(unsigned int auiStackID) { (&uiUnknown0C)[0] = auiStackID; }
        virtual ~DelayFunctor();
        virtual BSScript::Variable operator()() = 0;
        virtual bool UnknownVirtual010() const = 0;
        virtual bool UnknownVirtual018() const;
        virtual unsigned int UnknownVirtual020() const = 0;
        virtual bool SaveImpl(BSStorage& arStorage) const = 0;
        virtual bool LoadImpl(const BSStorage& aStorage, const unsigned int aScriptSaveVersion, bool& arDataValid) = 0;

        unsigned int uiUnknown0C; // meaning unknown
    };

    class FormOrInventoryObj
    {
    public:
        TESForm* GetForm() const;
        TESObjectREFR* GetContainer() const;
        unsigned short GetUniqueID() const;

        TESForm* pFormOrContainer;
        unsigned short usUniqueID;
    };

    void LogFormError(const TESForm* apObj, const char* apError, BSScript::IVirtualMachine* apVM, const unsigned int aStackID,
                      BSScript::ErrorLogger::Severity aSeverity);
}

class GameVM
{
public:
    bool QueuePostRenderCall(const BSTSmartPointer<GameScript::DelayFunctor, BSTSmartPointerIntrusiveRefCount>& arFunctor);
};

extern GameVM* BSTSingletonSDMBase_pinstanceS_GameVM;

namespace GameScript
{
    namespace
    {
        class AddItemFunctor : public DelayFunctor
        {
        public:
            AddItemFunctor(const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& ahContainer,
                           const unsigned int auiItemOrSourceContainerFormID, const unsigned short ausSourceUniqueID,
                           const unsigned int auiCount, const bool abSilent, BSScript::IVirtualMachine* apVM,
                           const unsigned int auiStackID)
                : DelayFunctor(auiStackID), uiUnknown10(ahContainer), uiUnknown14(auiItemOrSourceContainerFormID),
                  uiUnknown18(auiCount), uiUnknown1C(ausSourceUniqueID), uiUnknown1E(abSilent), uiUnknown20(apVM)
            {
            }

            virtual ~AddItemFunctor();
            virtual BSScript::Variable operator()();
            virtual bool UnknownVirtual010() const;
            virtual unsigned int UnknownVirtual020() const;
            virtual bool SaveImpl(BSStorage& arStorage) const;
            virtual bool LoadImpl(const BSStorage& aStorage, const unsigned int aScriptSaveVersion, bool& arDataValid);

        private:
            BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > uiUnknown10; // meaning unknown
            unsigned int uiUnknown14; // meaning unknown
            unsigned int uiUnknown18; // meaning unknown
            unsigned short uiUnknown1C; // meaning unknown
            bool uiUnknown1E; // meaning unknown
            BSTSmartPointer<BSScript::IVirtualMachine, BSTSmartPointerIntrusiveRefCount> uiUnknown20; // meaning unknown
        };

        // src: PC_PDB_2019 0x141402b40
        bool latentMem_ObjectReference_AddItem(BSScript::IVirtualMachine* apVM, unsigned int auiStackID, TESObjectREFR* apSelf,
                                               FormOrInventoryObj arg1, unsigned int arg2, bool arg3) throw()
        {
            bool bResult = true;
            bool bReturnNone = true; // Q14: Keeps the error paths on a shared exit.
            TESForm* pForm = arg1.GetForm();
            TESObjectREFR* pContainer = arg1.GetContainer();
            if (!pForm && !pContainer)
            {
                apVM->PostErrorToLogger("Cannot add None to a container", auiStackID, BSScript::ErrorLogger::ERR_ERROR);
            }
            else if (pForm && !pContainer && !TESContainer::ContainerCanHoldForm(pForm))
            {
                LogFormError(pForm, "cannot be put in a container", apVM, auiStackID, BSScript::ErrorLogger::ERR_ERROR);
            }
            else
            {
                BSTSmartPointer<DelayFunctor, BSTSmartPointerIntrusiveRefCount> spFunctor(
                    new AddItemFunctor(apSelf->GetHandle(),
                        pForm ? pForm->GetFormID() : pContainer->GetFormID(),
                        arg1.GetUniqueID(), arg2, arg3, apVM, auiStackID));
                bResult = BSTSingletonSDMBase_pinstanceS_GameVM->QueuePostRenderCall(spFunctor);
                bReturnNone = false;
            }
            if (bReturnNone)
            {
                apVM->ReturnFromLatent(auiStackID, BSScript::Variable::QNoneValue());
            }
            return bResult;
        }
    }
}
