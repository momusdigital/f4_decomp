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
    Handle kHandle;
};

class TESObjectCELL;
class TESBoundObject;
class MagicItem;
class Actor;

namespace MagicSystem
{
    enum CastingSource
    {
        kLeftHand = 0,
        kRightHand,
        kOther,
        kInstant,
    };
}

class MagicCaster
{
public:
    VSLOT(0) VSLOT(1)
    virtual void CastSpellImmediate(MagicItem* apSpell, bool abNoHitEffectArt, TESObjectREFR* apTarget, float afEffectiveness, bool abHostileEffectivenessOnly, float afMagnitudeOverride, TESObjectREFR* apBlameActor);   // +0x10
    VSLOT(3) VSLOT(4) VSLOT(5) VSLOT(6) VSLOT(7) VSLOT(8) VSLOT(9) VSLOT(10) VSLOT(11) VSLOT(12)
    virtual Actor* GetCasterAsActor() const;   // +0x68

    void InterruptCast(bool abRefund);
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    VSLOT(74) VSLOT(75) VSLOT(76) VSLOT(77) VSLOT(78) VSLOT(79)
    VSLOT(80) VSLOT(81) VSLOT(82) VSLOT(83) VSLOT(84) VSLOT(85) VSLOT(86) VSLOT(87) VSLOT(88) VSLOT(89)
    VSLOT(90) VSLOT(91) VSLOT(92) VSLOT(93) VSLOT(94) VSLOT(95) VSLOT(96) VSLOT(97) VSLOT(98) VSLOT(99)
    VSLOT(100) VSLOT(101) VSLOT(102) VSLOT(103) VSLOT(104) VSLOT(105) VSLOT(106) VSLOT(107) VSLOT(108) VSLOT(109)
    VSLOT(110) VSLOT(111) VSLOT(112) VSLOT(113) VSLOT(114) VSLOT(115) VSLOT(116) VSLOT(117) VSLOT(118) VSLOT(119)
    VSLOT(120) VSLOT(121) VSLOT(122) VSLOT(123)
    virtual MagicCaster* GetMagicCaster(MagicSystem::CastingSource aeSource);   // +0x3e0

    uint8_t pad030[0xb8 - 0x30];
    TESObjectCELL* pParentCell;   // B8
};

class Actor : public TESObjectREFR
{
public:
    void RemoveCastScroll(TESBoundObject* apScroll, MagicSystem::CastingSource aeSource);
};

class TES
{
public:
    bool IsCellLoaded(TESObjectCELL* apCell, bool abActive);
};

// TES::pinstanceS (no decorated name in the shared symbol map)
extern TES* tes_2;


template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static __declspec(noalias) bool GetSmartPointer(BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointerOut);
};

class ScrollItem;

namespace GameScript
{
    void LogFormError(const TESForm* apForm, const char* apMessage, BSScript::IVirtualMachine* apVM, unsigned int auiStackID, BSScript::ErrorLogger::Severity aeSeverity);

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
        class ScrollCastFunctor : public DelayFunctor
        {
        public:
            virtual BSScript::Variable operator()();

            ScrollItem* pScroll;                         // 10
            BSPointerHandle<TESObjectREFR> hCaster;      // 18
            BSPointerHandle<TESObjectREFR> hTarget;      // 1C
            BSScript::IVirtualMachine* pVM;              // 20
        };
    }
}

// Stand-ins for the function-local `static BSScript::Variable noneVar;` (BSScript_Variable_QNoneValue_noneVar), its init guard (0x145a69260)
// and its atexit destructor stub (0x142bd23c0): the guard and stub have no names in the shared symbol map.
extern BSScript::Variable BSScript_Variable_QNoneValue_noneVar;
extern uint32_t BSScript_Variable_QNoneValue_local_static_guard;
extern "C" void atexit_BSScript_Variable_QNoneValue_noneVar();

// src: PC_PDB_2019 0x1413e5950
BSScript::Variable GameScript::ScrollCastFunctor::operator()()
{
    if (pScroll)
    {
        NiPointer<TESObjectREFR> hpcaster;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hCaster, hpcaster);
        NiPointer<TESObjectREFR> hptarget;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hTarget, hptarget);
        if (hpcaster)
        {
            MagicCaster* pcaster = hpcaster->GetMagicCaster(MagicSystem::kInstant);
            if (pcaster)
            {
                TESObjectCELL* pcell = hpcaster->pParentCell;
                if (pcell && tes_2->IsCellLoaded(pcell, true) && tes_2->IsCellLoaded(pcell, false))
                {
                    pcaster->InterruptCast(false);
                    pcaster->CastSpellImmediate(reinterpret_cast<MagicItem*>(pScroll), false, hptarget, 1.0f, false, 0.0f, 0);
                    Actor* pactor = pcaster->GetCasterAsActor();
                    if (pactor)
                        pactor->RemoveCastScroll(reinterpret_cast<TESBoundObject*>(pScroll), MagicSystem::kInstant);
                }
                else
                {
                    LogFormError(hpcaster, "is in an unloaded cell, so it cannot cast spells.", pVM, uiStackID, BSScript::ErrorLogger::kWarning);
                }
            }
            else
            {
                LogFormError(hpcaster, "does not have capacity to cast spells.", pVM, uiStackID, BSScript::ErrorLogger::kError);
            }
        }
        else
        {
            pVM->PostErrorToLogger("Cannot cast a spell from a None source", uiStackID, BSScript::ErrorLogger::kError);
        }
    }
    else
    {
        pVM->TraceStack("Cannot cast a None scroll", uiStackID, BSScript::ErrorLogger::kError);
    }

    if (!(BSScript_Variable_QNoneValue_local_static_guard & 1))
    {
        BSScript_Variable_QNoneValue_local_static_guard |= 1;
        ::new (&BSScript_Variable_QNoneValue_noneVar) BSScript::Variable;
        atexit(atexit_BSScript_Variable_QNoneValue_noneVar);
    }
    return BSScript_Variable_QNoneValue_noneVar;
}
