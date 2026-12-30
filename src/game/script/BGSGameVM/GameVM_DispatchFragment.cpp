#include "f4_common.h"

#include "MemoryManager.h"
#include "Setting.h"
#include <intrin.h>

class BSFixedString
{
public:
    BSFixedString& operator=(const BSFixedString&);
    ~BSFixedString();
    unsigned int QLength() const;
    bool operator==(const BSFixedString& other) const { return pData == other.pData; }

    void* pData;
};

class TESForm
{
public:
    static TESForm* GetFormByNumericID(unsigned int id);

    unsigned char pad00[0x1a];
    unsigned char cFormType;
};

class TESQuest;

namespace BSScript
{
class Variable;
}

template <class T> class BSScrapArray;
template <class T> class BSTThreadScrapFunction;

template <class T0, template <class> class T1> class BSTSmartPointer;
// A reference count kept inside the object.
class BSIntrusiveRefCounted
{
public:
    volatile long uiRefCount;
};

template <class T> struct BSTSmartPointerIntrusiveRefCount
{
    static void Acquire(T* apPtr) { _InterlockedIncrement(&apPtr->uiRefCount); }
    static void Release(T* apPtr)
    {
        if (_InterlockedDecrement(&apPtr->uiRefCount) == 0)
            delete apPtr;
    }
};

template <class T, template <class> class RefManager> class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer()
    {
        T* pOld = pPtr;
        if (pOld)
            RefManager<T>::Release(pOld);
    }
    BSTSmartPointer& operator=(BSTSmartPointer&& aOther)
    {
        T* pOld = pPtr;
        if (pOld != aOther.pPtr)
        {
            pPtr = aOther.pPtr;
            aOther.pPtr = pOld;
        }
        return *this;
    }
    explicit BSTSmartPointer(T* apPtr) : pPtr(apPtr)
    {
        if (apPtr)
            RefManager<T>::Acquire(apPtr);
    }
    T* operator->() const { return pPtr; }
    bool IsSet() const { return pPtr != 0; }
    T* pPtr;
};

template <class R, class A> class BSTThreadScrapFunction<R(A)>
{
public:
    class Impl
    {
    public:
        virtual void Slot0();
        virtual void Slot1();
        virtual void Slot2();
        virtual void Slot3();
        virtual void Destroy(bool bFree);
    };

    BSTThreadScrapFunction() : pImpl(0) {}
    ~BSTThreadScrapFunction()
    {
        if (pImpl)
            pImpl->Destroy(pImpl != reinterpret_cast<Impl*>(this));
    }

    unsigned char buffer[0x18];
    Impl* pImpl;
};

namespace REFREventCallbacks
{
class IEventCallback
{
public:
    virtual void Slot0();
    virtual void OnFormMissing();
};
}

namespace BSScript
{
class IStackCallbackFunctor : public BSIntrusiveRefCounted
{
public:
    virtual ~IStackCallbackFunctor();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Begin();
    virtual void End();
};

class Object;
}

namespace BSScript
{
class BoundScript : public BSIntrusiveRefCounted
{
public:
    ~BoundScript() { ClearProperties(); }
    void ClearProperties();
    static void operator delete(void* p) { MemoryManager::Instance().Deallocate(p, false); }

    BSFixedString name;
};
}

namespace GameScript
{
class FragmentSystem
{
public:
    bool GetFragmentBoundInfo(unsigned int formID, BSTSmartPointer<BSScript::BoundScript, ::BSTSmartPointerIntrusiveRefCount>& boundScript) const;
};
}

typedef BSTThreadScrapFunction<bool(BSScrapArray<BSScript::Variable>&)> ScrapArgs;
typedef BSTThreadScrapFunction<bool(const BSTSmartPointer<BSScript::Object, ::BSTSmartPointerIntrusiveRefCount>&)> ScrapFilter;

namespace
{
struct EventCallbackAdapter : public BSScript::IStackCallbackFunctor
{
    EventCallbackAdapter(const BSTSmartPointer<REFREventCallbacks::IEventCallback, ::BSTSmartPointerIntrusiveRefCount>& callback);
    static void* operator new(size_t uiSize) { return MemoryManager::Instance().Allocate(uiSize, 0, false); }

    unsigned char pad[0x28];
};
}

namespace BSScript
{
class IObjectHandlePolicy
{
public:
    virtual void policySlot0();
    virtual void policySlot1();
    virtual void policySlot2();
    virtual void policySlot3();
    virtual void policySlot4();
    virtual void policySlot5();
    virtual void policySlot6();
    virtual unsigned long long GetHandleForObject(unsigned int formType, TESForm* form);
};

class IVirtualMachine
{
public:
    virtual void vmSlot0();
    virtual void vmSlot1();
    virtual void vmSlot2();
    virtual void vmSlot3();
    virtual void vmSlot4();
    virtual void vmSlot5();
    virtual void vmSlot6();
    virtual void vmSlot7();
    virtual void vmSlot8();
    virtual void vmSlot9();
    virtual void vmSlot10();
    virtual void vmSlot11();
    virtual void vmSlot12();
    virtual void vmSlot13();
    virtual void vmSlot14();
    virtual void vmSlot15();
    virtual void vmSlot16();
    virtual void vmSlot17();
    virtual void vmSlot18();
    virtual void vmSlot19();
    virtual void vmSlot20();
    virtual void vmSlot21();
    virtual void vmSlot22();
    virtual void vmSlot23();
    virtual void vmSlot24();
    virtual void vmSlot25();
    virtual void vmSlot26();
    virtual void vmSlot27();
    virtual void vmSlot28();
    virtual void vmSlot29();
    virtual void vmSlot30();
    virtual void vmSlot31();
    virtual void vmSlot32();
    virtual void vmSlot33();
    virtual void vmSlot34();
    virtual void vmSlot35();
    virtual void vmSlot36();
    virtual void vmSlot37();
    virtual void vmSlot38();
    virtual void vmSlot39();
    virtual void vmSlot40();
    virtual void vmSlot41();
    virtual void vmSlot42();
    virtual void CreateFilter(unsigned long long handle, const BSFixedString& eventName, const ScrapArgs& args, ScrapFilter& filter, const BSTSmartPointer<BSScript::IStackCallbackFunctor, ::BSTSmartPointerIntrusiveRefCount>& cb);
    virtual void vmSlot44();
    virtual void vmSlot45();
    virtual void DispatchFragment(unsigned long long handle, const BSTSmartPointer<BSScript::BoundScript, ::BSTSmartPointerIntrusiveRefCount>& bound, const BSFixedString& functionName, const ScrapArgs& args, const BSTSmartPointer<BSScript::IStackCallbackFunctor, ::BSTSmartPointerIntrusiveRefCount>& cb);
    virtual void DispatchFragment(unsigned long long handle, const BSFixedString& objectName, const BSFixedString& functionName, const ScrapArgs& args, const BSTSmartPointer<BSScript::IStackCallbackFunctor, ::BSTSmartPointerIntrusiveRefCount>& cb);
    virtual void vmSlot48();
    virtual void vmSlot49();
    virtual void vmSlot50();
    virtual IObjectHandlePolicy* GetObjectHandlePolicy();
};
}

class GameVM
{
public:
    void DispatchFragment(unsigned int aFormID, BSFixedString const& aFragmentObjectName, BSFixedString const& aFragmentFunctionName, BSTThreadScrapFunction<bool (BSScrapArray<BSScript::Variable>&)> const& aFragmentArgs, BSFixedString const& aEventName, BSTThreadScrapFunction<bool (BSScrapArray<BSScript::Variable>&)> const& aEventArgs, TESQuest const* apQuest, unsigned short aStageToSet, BSTSmartPointer<REFREventCallbacks::IEventCallback,::BSTSmartPointerIntrusiveRefCount> const& aspCallback, BSTThreadScrapFunction<void (BSFixedString&)> const& aQuestSetterName);
    void SendEventToRelated(unsigned long long handle, const BSFixedString& eventName, const ScrapArgs& args, const ScrapFilter& filter, const BSTSmartPointer<BSScript::IStackCallbackFunctor, ::BSTSmartPointerIntrusiveRefCount>& callback) const;

private:
    void SetQuestStageImpl(const TESQuest* quest, unsigned short stage, BSTSmartPointer<BSScript::IStackCallbackFunctor, ::BSTSmartPointerIntrusiveRefCount>& callback, const BSTThreadScrapFunction<void(BSFixedString&)>& setter);

    unsigned char pad00[0xb0];
    BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount> pImpl;
    unsigned char padB8[0x368 - 0xb8];
    GameScript::FragmentSystem kFragmentSystem;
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

// src: PC_PDB_2019 0x1413752b0
void GameVM::DispatchFragment(unsigned int aFormID, BSFixedString const& aFragmentObjectName, BSFixedString const& aFragmentFunctionName, BSTThreadScrapFunction<bool (BSScrapArray<BSScript::Variable>&)> const& aFragmentArgs, BSFixedString const& aEventName, BSTThreadScrapFunction<bool (BSScrapArray<BSScript::Variable>&)> const& aEventArgs, TESQuest const* apQuest, unsigned short aStageToSet, BSTSmartPointer<REFREventCallbacks::IEventCallback,::BSTSmartPointerIntrusiveRefCount> const& aspCallback, BSTThreadScrapFunction<void (BSFixedString&)> const& aQuestSetterName)
{
    TESForm* form = TESForm::GetFormByNumericID(aFormID);
    if (form)
    {
        AutoMemContext memContext(static_cast<MEM_CONTEXT>(18), false, 0, 0);

        BSTSmartPointer<BSScript::IStackCallbackFunctor, ::BSTSmartPointerIntrusiveRefCount> spcallbackAdapter;
        if (aspCallback.IsSet())
            spcallbackAdapter = BSTSmartPointer<BSScript::IStackCallbackFunctor, ::BSTSmartPointerIntrusiveRefCount>(new EventCallbackAdapter(aspCallback));

        unsigned long long handle = pImpl->GetObjectHandlePolicy()->GetHandleForObject(form->cFormType, form);
        if (spcallbackAdapter.IsSet())
            spcallbackAdapter->Begin();

        if (aFragmentObjectName.QLength() != 0 && aFragmentFunctionName.QLength() != 0)
        {
            BSTSmartPointer<BSScript::BoundScript, ::BSTSmartPointerIntrusiveRefCount> spbindInfo;
            kFragmentSystem.GetFragmentBoundInfo(aFormID, spbindInfo);
            if (spbindInfo.IsSet() && spbindInfo->name == aFragmentObjectName)
                pImpl->DispatchFragment(handle, spbindInfo, aFragmentFunctionName, aFragmentArgs, spcallbackAdapter);
            else
                pImpl->DispatchFragment(handle, aFragmentObjectName, aFragmentFunctionName, aFragmentArgs, spcallbackAdapter);
        }

        if (aEventName.QLength() != 0)
        {
            ScrapFilter filter;
            if (spcallbackAdapter.IsSet())
                spcallbackAdapter->Begin();
            pImpl->CreateFilter(handle, aEventName, aEventArgs, filter, spcallbackAdapter);
            SendEventToRelated(handle, aEventName, aEventArgs, filter, spcallbackAdapter);
            if (spcallbackAdapter.IsSet())
                spcallbackAdapter->End();
        }

        SetQuestStageImpl(apQuest, aStageToSet, spcallbackAdapter, aQuestSetterName);
        if (spcallbackAdapter.IsSet())
            spcallbackAdapter->End();
    }
    else if (aspCallback.pPtr)
    {
        aspCallback.pPtr->OnFormMissing();
    }
}
