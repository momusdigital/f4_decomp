#include "f4_common.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include <stdlib.h>
#include <new>
#include <intrin.h>
#include "BSHandleRefObject.h"
#include "NiPointer.h"
#include "shared/HandleManager.h"

#define VSLOT(n) virtual void VirtualSlot##n();

class NiAVObject : public NiRefObject
{
};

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

    class IVirtualMachine
    {
    public:
        VSLOT(0) VSLOT(1) VSLOT(2) VSLOT(3) VSLOT(4) VSLOT(5) VSLOT(6) VSLOT(7) VSLOT(8) VSLOT(9)
        VSLOT(10) VSLOT(11) VSLOT(12) VSLOT(13) VSLOT(14) VSLOT(15) VSLOT(16) VSLOT(17) VSLOT(18) VSLOT(19)
        VSLOT(20) VSLOT(21) VSLOT(22) VSLOT(23) VSLOT(24) VSLOT(25) VSLOT(26) VSLOT(27) VSLOT(28) VSLOT(29)
        VSLOT(30) VSLOT(31) VSLOT(32) VSLOT(33) VSLOT(34) VSLOT(35) VSLOT(36) VSLOT(37) VSLOT(38) VSLOT(39)
        VSLOT(40) VSLOT(41) VSLOT(42) VSLOT(43) VSLOT(44) VSLOT(45) VSLOT(46) VSLOT(47) VSLOT(48) VSLOT(49)
        VSLOT(50) VSLOT(51) VSLOT(52) VSLOT(53) VSLOT(54) VSLOT(55) VSLOT(56) VSLOT(57) VSLOT(58) VSLOT(59)
        virtual void TraceStack(const ICachedErrorMessage& arMessage, unsigned int auiStackID, ErrorLogger::Severity aeSeverity);   // +0x1e0

        template <class T>
        void PostErrorToLogger(T& arMessage, unsigned int auiStackID, ErrorLogger::Severity aeSeverity) const;

        void TraceStack(const char* apMessage, unsigned int auiStackID, ErrorLogger::Severity aeSeverity)
        {
            TraceStack(Internal::CachedErrorMessageImpl<const char*>(apMessage), auiStackID, aeSeverity);
        }
    };
}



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
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& arOther) : kHandle(arOther.kHandle) {}

    Handle kHandle;
};

class TESBoundObject;

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    BSPointerHandle<TESObjectREFR> GetHandle();
};

// TESForm::GetFormByNumericID (static; the shared TESForm.h does not declare it)
TESForm* TESForm_GetFormByNumericID(unsigned int auiFormID);

namespace SendUIMessage
{
    void SendInventoryUpdateMessage(const BSPointerHandle<TESObjectREFR>& arRefHandle, const TESBoundObject* apObject);
}


template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static __declspec(noalias) bool GetSmartPointer(BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointerOut);
};

namespace GameScript
{
    void RemoveRefItem(TESObjectREFR* apContainer, TESObjectREFR* apItem, unsigned short ausUniqueID, bool abSilent, TESObjectREFR* apOtherContainer, unsigned int auiStackID, BSScript::IVirtualMachine* apVM);

    class DelayFunctor
    {
    public:
        virtual ~DelayFunctor();
        virtual BSScript::Variable operator()() = 0;

        volatile unsigned int uiRefCount;   // 08
        unsigned int uiStackID;             // 0C
    };

    namespace
    {
        class RemoveItemFunctor : public DelayFunctor
        {
        public:
            virtual BSScript::Variable operator()();

            BSScript::IVirtualMachine* pVM;                    // 10
            BSPointerHandle<TESObjectREFR> hContainer;         // 18
            BSPointerHandle<TESObjectREFR> hDestContainer;     // 1C
            unsigned int uiItemFormID;                         // 20
            int iCount;                                        // 24
            unsigned short usUniqueID;                         // 28
            bool bSilent;                                      // 2A
            bool bFlag2B;                                      // 2B
        };
    }
}

// GameScript::`anonymous namespace'::RemoveNonRefItem (no decorated name in the shared symbol map)
void GameScript_RemoveNonRefItem(TESObjectREFR* apContainer, TESForm* apItem, int aiCount, bool abSilent, TESObjectREFR* apOtherContainer, bool abFlag, unsigned int auiStackID, BSScript::IVirtualMachine* apVM);

// Stand-ins for the function-local `static BSScript::Variable noneVar;` (BSScript_Variable_QNoneValue_noneVar), its init guard (0x145a69260)
// and its atexit destructor stub (0x142bd23c0): the guard and stub have no names in the shared symbol map.
extern BSScript::Variable BSScript_Variable_QNoneValue_noneVar;
extern uint32_t BSScript_Variable_QNoneValue_local_static_guard;
extern "C" void atexit_BSScript_Variable_QNoneValue_noneVar();

// src: PC_PDB_2019 0x1413fd460
BSScript::Variable GameScript::RemoveItemFunctor::operator()()
{
    NiPointer<TESObjectREFR> pcontainer;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hContainer, pcontainer);
    if (pcontainer)
    {
        NiPointer<TESObjectREFR> pdestContainer;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hDestContainer, pdestContainer);
        TESForm* pitem = TESForm_GetFormByNumericID(uiItemFormID);
        if (pitem)
        {
            TESObjectREFR* pitemRef = pitem->IsReference();
            if (pitemRef)
            {
                if (iCount != 1)
                    pVM->PostErrorToLogger("Forcing item count to 1 - cannot remove more than one copy of a reference to a container", uiStackID, BSScript::ErrorLogger::kWarning);
                RemoveRefItem(pcontainer, pitemRef, 0, bSilent, pdestContainer, uiStackID, pVM);
            }
            else
            {
                GameScript_RemoveNonRefItem(pcontainer, pitem, iCount, bSilent, pdestContainer, bFlag2B, uiStackID, pVM);
            }
        }
        else if (usUniqueID)
        {
            if (iCount != 1)
                pVM->PostErrorToLogger("Forcing item count to 1 - cannot remove more than one copy of a reference to a container", uiStackID, BSScript::ErrorLogger::kWarning);
            RemoveRefItem(pcontainer, 0, usUniqueID, bSilent, pdestContainer, uiStackID, pVM);
        }
        else
        {
            pVM->PostErrorToLogger("Cannot remove a None item from a container", uiStackID, BSScript::ErrorLogger::kError);
        }
        SendUIMessage::SendInventoryUpdateMessage(pcontainer->GetHandle(), 0);
    }
    else
    {
        pVM->TraceStack("Cannot remove items from a None container", uiStackID, BSScript::ErrorLogger::kError);
    }

    if (!(BSScript_Variable_QNoneValue_local_static_guard & 1))
    {
        BSScript_Variable_QNoneValue_local_static_guard |= 1;
        ::new (&BSScript_Variable_QNoneValue_noneVar) BSScript::Variable;
        atexit(atexit_BSScript_Variable_QNoneValue_noneVar);
    }
    return BSScript_Variable_QNoneValue_noneVar;
}
