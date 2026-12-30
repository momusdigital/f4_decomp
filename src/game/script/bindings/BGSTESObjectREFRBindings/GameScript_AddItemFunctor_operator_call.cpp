// GameScript::`anonymous namespace'::AddItemFunctor::operator() -- port of RemoveItemFunctor 0x1413fd460 (same family). Non-EH build.
// Weapon-state test: enum-typed bitfield (enum : unsigned int) compared as static_cast<int>(...) >= 3 gives the game's and eax,7 / cmp al,3 / jl.
#include "f4_common.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include <stdlib.h>
#include <new>
#include <intrin.h>
#include "BSHandleRefObject.h"
#include "shared/BGSEquipIndex.h"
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


template <class T>
class NiPointer
{
public:
    NiPointer(T* apObject = 0) : m_pObject(apObject)
    {
        if (apObject)
            apObject->IncRefCount();
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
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
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& arOther) : kHandle(arOther.kHandle) {}

    Handle kHandle;
};

class TESBoundObject;

class TESBoundObject : public TESForm
{
};

class TBO_InstanceData
{
public:
    virtual ~TBO_InstanceData();

    long uiRefCount;   // 08
};

template <class T>
class BSTSmartPointer
{
public:
    ~BSTSmartPointer()
    {
        T* p = pPtr;
        if (p)
        {
            if (_InterlockedDecrement(&p->uiRefCount) == 0)
                delete p;
        }
    }

    T* pPtr;
};

class BGSObjectInstance
{
public:
    BGSObjectInstance(TESForm* apObject, TBO_InstanceData* apInstanceData);
    BGSObjectInstance& operator=(const BGSObjectInstance& arOther);

    TESForm* pObject;                               // 00
    BSTSmartPointer<TBO_InstanceData> spInstanceData;   // 08
};

template <class T>
class BGSObjectInstanceT : public BGSObjectInstance
{
};

class TESObjectWEAP;


enum COMBAT_WEAPON_TYPE
{
};

enum WEAPON_TYPE
{
};

enum RESET_3D_FLAGS
{
};

class AIProcess
{
public:
    unsigned short GetAll3DUpdateFlags() const;
    void ClearAll3DUpdateFlags();
    void Set3DUpdateFlag(RESET_3D_FLAGS aeFlag);
};

struct OBJ_REFR
{
    char pad_00[0x10];
    TESBoundObject* pObjectReference;   // 10
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    BGSObjectInstanceT<TESObjectWEAP> GetBestWeapon(COMBAT_WEAPON_TYPE aeCombatType, WEAPON_TYPE aeWeaponType, bool abIgnoreAmmo, float* apfOutDamage) const;

    char pad_030[0xa0];
    OBJ_REFR data;   // d0
};

enum WEAPON_STATE : unsigned int
{
    WEAPON_STATE_DRAWN = 3
};

class Actor : public TESObjectREFR
{
public:
    WEAPON_STATE GetWeaponState() const { return static_cast<WEAPON_STATE>(uiWeaponState); }

    BGSObjectInstanceT<TESObjectWEAP> GetCurrentWeapon(BGSEquipIndex aEquipIndex) const;

    char pad_0e8[0x4c];
    unsigned int bFlag0134 : 1;      // 134
    WEAPON_STATE uiWeaponState : 3;
    char pad_138[0x1c8];
    AIProcess* currentProcess;   // 300
};

// TESForm::GetFormByNumericID (static; the shared TESForm.h does not declare it)
TESForm* TESForm_GetFormByNumericID(unsigned int auiFormID);


template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static __declspec(noalias) bool GetSmartPointer(BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointerOut);
};

namespace GameScript
{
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
        class AddItemFunctor : public DelayFunctor
        {
        public:
            virtual BSScript::Variable operator()();

            BSPointerHandle<TESObjectREFR> hContainer;   // 10
            unsigned int uiItemFormID;                   // 14
            int iCount;                                  // 18
            unsigned short usUniqueID;                   // 1C
            bool bSilent;                                // 1E
            BSScript::IVirtualMachine* pVM;              // 20
        };
    }
}

// GameScript::`anonymous namespace'::AddNonRefItem / AddRefItem / AddInventoryRefItem (no decorated names in the shared symbol map)
void GameScript_AddNonRefItem(TESObjectREFR* apContainer, TESForm* apItem, int aiCount, bool abSilent, unsigned int auiStackID, BSScript::IVirtualMachine* apVM);
void GameScript_AddRefItem(TESObjectREFR* apContainer, TESObjectREFR* apItem, bool abSilent, unsigned int auiStackID, BSScript::IVirtualMachine* apVM);
void GameScript_AddInventoryRefItem(TESObjectREFR* apContainer, TESObjectREFR* apItem, unsigned short ausUniqueID, bool abSilent, unsigned int auiStackID, BSScript::IVirtualMachine* apVM);

// "Forcing item count to 1 ..." literal (86 chars incl. NUL), shared data in the exe
extern const char str_Forcing_item_count_to_1_cannot_add_more[86];
extern const BGSEquipIndex BGSEquipIndex_DEFAULT;

extern BSScript::Variable BSScript_Variable_QNoneValue_noneVar;
extern uint32_t BSScript_Variable_QNoneValue_local_static_guard;
extern "C" void atexit_BSScript_Variable_QNoneValue_noneVar();

// src: PC_PDB_2019 0x1413fc330
BSScript::Variable GameScript::AddItemFunctor::operator()()
{
    NiPointer<TESObjectREFR> pcontainer;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hContainer, pcontainer);
    if (pcontainer)
    {
        TESForm* pitem = TESForm_GetFormByNumericID(uiItemFormID);
        if (pitem)
        {
            TESObjectREFR* pitemRef = pitem->IsReference();
            unsigned short usFlags = 0;
            Actor* pactor = pcontainer->cFormType == 0x41 ? static_cast<Actor*>(static_cast<TESObjectREFR*>(pcontainer)) : 0;
            BGSObjectInstance pcurrentWeapon(0, 0);
            if (pitemRef)
                pitem = pitemRef->data.pObjectReference;
            if (pactor && static_cast<int>(pactor->GetWeaponState()) >= 3 && (pitem->cFormType == 0x2b || pitem->cFormType == 0x2c))
            {
                usFlags = pactor->currentProcess->GetAll3DUpdateFlags();
                pcurrentWeapon = pactor->GetCurrentWeapon(BGSEquipIndex_DEFAULT);
            }
            if (usUniqueID)
            {
                if (pitemRef)
                {
                    if (iCount != 1)
                        pVM->PostErrorToLogger(str_Forcing_item_count_to_1_cannot_add_more, uiStackID, BSScript::ErrorLogger::kWarning);
                    GameScript_AddInventoryRefItem(pcontainer, pitemRef, usUniqueID, bSilent, uiStackID, pVM);
                }
                else
                {
                    GameScript_AddNonRefItem(pcontainer, pitem, iCount, bSilent, uiStackID, pVM);
                }
            }
            else if (pitemRef)
            {
                if (iCount != 1)
                    pVM->PostErrorToLogger(str_Forcing_item_count_to_1_cannot_add_more, uiStackID, BSScript::ErrorLogger::kWarning);
                GameScript_AddRefItem(pcontainer, pitemRef, bSilent, uiStackID, pVM);
            }
            else
            {
                GameScript_AddNonRefItem(pcontainer, pitem, iCount, bSilent, uiStackID, pVM);
            }
            if (pactor && pcurrentWeapon.pObject)
            {
                BGSObjectInstanceT<TESObjectWEAP> pbestWeap = pactor->GetBestWeapon(static_cast<COMBAT_WEAPON_TYPE>(7), static_cast<WEAPON_TYPE>(-1), false, 0);
                if (pbestWeap.pObject == pcurrentWeapon.pObject && pbestWeap.spInstanceData.pPtr == pcurrentWeapon.spInstanceData.pPtr)
                {
                    pactor->currentProcess->ClearAll3DUpdateFlags();
                    pactor->currentProcess->Set3DUpdateFlag(static_cast<RESET_3D_FLAGS>(usFlags));
                }
            }
        }
        else
        {
            pVM->PostErrorToLogger("Cannot add a None item to a container", uiStackID, BSScript::ErrorLogger::kError);
        }
    }
    else
    {
        pVM->TraceStack("Cannot add items to a None container", uiStackID, BSScript::ErrorLogger::kError);
    }

    if (!(BSScript_Variable_QNoneValue_local_static_guard & 1))
    {
        BSScript_Variable_QNoneValue_local_static_guard |= 1;
        ::new (&BSScript_Variable_QNoneValue_noneVar) BSScript::Variable;
        atexit(atexit_BSScript_Variable_QNoneValue_noneVar);
    }
    return BSScript_Variable_QNoneValue_noneVar;
}
