// src/f4staging/f4blk_141400000_9_f4_mnipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSFixedString.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include "MemoryManager.h"
#include "NiPoint3.h"
#include <stdlib.h>
#include <new>

// @f4 0x1414097a0
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
#pragma push_macro("VSLOT")
namespace f4m_1414097a0 {
#define NIPOINT3_SPECIAL_MEMBERS

#define VSLOT(n) virtual void VirtualSlot##n();

namespace BSStringPool
{
    class Entry;
}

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

        template <class T>
        void PostErrorToLogger(T& arMessage, unsigned int auiStackID, ErrorLogger::Severity aeSeverity) const;

        void TraceStack(const char* apMessage, unsigned int auiStackID, ErrorLogger::Severity aeSeverity)
        {
            TraceStack(Internal::CachedErrorMessageImpl<const char*>(apMessage), auiStackID, aeSeverity);
        }
    };
}



class BSHandleRefObject : public NiRefObject
{
};

struct OBJ_REFR
{
    uint8_t pad00[0x20];
    TESForm* pObjectReference;   // 20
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

class TESObjectREFR;
extern unsigned int DAT_1438cce04;   // the null handle value

// member-wise float copy, as NiPoint3::operator= (the shared NiPoint3.h declares no copy; a plain struct copy moves the floats through eax)
inline void Set_1414097a0(NiPoint3& arDst, const NiPoint3& arSrc) { arDst.x = arSrc.x; arDst.y = arSrc.y; arDst.z = arSrc.z; }

class ExtraDataList
{
public:
    BSPointerHandle<TESObjectREFR> GetContainerReferenceHandle() const;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    bool CanBeMoved();
    BSPointerHandle<TESObjectREFR> GetHandle();

    uint8_t pad030[0xc0 - 0x30];
    OBJ_REFR data;                 // C0
    uint8_t pad0e8[0x100 - 0xe8];
    ExtraDataList* spExtraList;    // 100
};

class Actor : public TESObjectREFR
{
public:
    VSLOT(74) VSLOT(75) VSLOT(76) VSLOT(77) VSLOT(78) VSLOT(79) VSLOT(80) VSLOT(81) VSLOT(82) VSLOT(83) VSLOT(84) VSLOT(85) VSLOT(86) VSLOT(87) VSLOT(88) VSLOT(89) VSLOT(90) VSLOT(91) VSLOT(92) VSLOT(93) VSLOT(94) VSLOT(95) VSLOT(96) VSLOT(97) VSLOT(98) VSLOT(99) VSLOT(100) VSLOT(101) VSLOT(102) VSLOT(103) VSLOT(104) VSLOT(105) VSLOT(106) VSLOT(107) VSLOT(108) VSLOT(109) VSLOT(110) VSLOT(111) VSLOT(112) VSLOT(113) VSLOT(114) VSLOT(115) VSLOT(116) VSLOT(117) VSLOT(118) VSLOT(119) VSLOT(120) VSLOT(121) VSLOT(122) VSLOT(123) VSLOT(124) VSLOT(125) VSLOT(126) VSLOT(127) VSLOT(128) VSLOT(129) VSLOT(130) VSLOT(131) VSLOT(132) VSLOT(133) VSLOT(134) VSLOT(135) VSLOT(136) VSLOT(137) VSLOT(138) VSLOT(139) VSLOT(140) VSLOT(141) VSLOT(142) VSLOT(143) VSLOT(144) VSLOT(145) VSLOT(146) VSLOT(147) VSLOT(148) VSLOT(149) VSLOT(150) VSLOT(151) VSLOT(152) VSLOT(153) VSLOT(154) VSLOT(155) VSLOT(156) VSLOT(157) VSLOT(158) VSLOT(159) VSLOT(160) VSLOT(161) VSLOT(162) VSLOT(163) VSLOT(164) VSLOT(165) VSLOT(166) VSLOT(167) VSLOT(168) VSLOT(169) VSLOT(170) VSLOT(171) VSLOT(172) VSLOT(173) VSLOT(174) VSLOT(175) VSLOT(176) VSLOT(177) VSLOT(178) VSLOT(179) VSLOT(180) VSLOT(181) VSLOT(182) VSLOT(183) VSLOT(184) VSLOT(185) VSLOT(186) VSLOT(187) VSLOT(188) VSLOT(189) VSLOT(190) VSLOT(191)
    virtual bool IsDead(bool abNotEssential) const;   // +0x600
};

extern TESObjectREFR* DAT_1459d6fd0;   // the player character singleton
extern const float DAT_14381d0f8;     // DEG_TO_RAD (not in the shared symbol map)

struct BSTSmartPointerIntrusiveRefCount
{
    template <class T>
    static void Acquire(T* apObject) { apObject->IncRef(); }
    template <class T>
    static void Release(T* apObject)
    {
        if (apObject->DecRef() == 0)
        {
            __assume(apObject != 0);   // project rules: __assume (drops the redundant null test of delete)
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
    class RefrOrInventoryObj
    {
    public:
        TESObjectREFR* pRef;          // 00
        TESObjectREFR* pContainer;    // 08
        unsigned short usUniqueID;    // 10
    };

    void LogFormError(const RefrOrInventoryObj& arObj, const char* apMessage, BSScript::IVirtualMachine* apVM, unsigned int auiStackID, BSScript::ErrorLogger::Severity aeSeverity);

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

namespace GameScript
{
    namespace
    {
        class MoveToBaseFunctor : public DelayFunctor
        {
        public:
            MoveToBaseFunctor(BSScript::IVirtualMachine* apVM, unsigned int auiStackID, unsigned int auiFormID, unsigned short ausUniqueID) :
                DelayFunctor(auiStackID),
                spVM(apVM),
                uiFormID(auiFormID),
                usUniqueID(ausUniqueID),
                bUnused(false)
            {
            }
            virtual BSScript::Variable operator()();

            BSTSmartPointer<BSScript::IVirtualMachine> spVM;   // 10
            unsigned int uiFormID;                             // 18
            unsigned short usUniqueID;                         // 1C
            bool bUnused;                                      // 1E
        };

        class MoveToFunctor : public MoveToBaseFunctor
        {
        public:
            MoveToFunctor(BSScript::IVirtualMachine* apVM, unsigned int auiStackID, unsigned int auiFormID, unsigned short ausUniqueID, const BSPointerHandle<TESObjectREFR>& ahDestination, const NiPoint3& arOffset, const NiPoint3& arRotationOffset, bool abMatchRotation, bool abExactTranslate) :
                MoveToBaseFunctor(apVM, auiStackID, auiFormID, ausUniqueID),
                hDestination(ahDestination)
            {
                Set_1414097a0(Offset, arOffset);
                Set_1414097a0(RotationOffset, arRotationOffset);
                bMatchRotation = abMatchRotation;
                bExactTranslate = abExactTranslate;
            }
            virtual BSScript::Variable MoveObject(TESObjectREFR& arObj);

            BSTSmartPointer<BSScript::IVirtualMachine> spUnused20;   // 20
            BSPointerHandle<TESObjectREFR> hDestination;   // 28
            NiPoint3 Offset;                               // 2C
            NiPoint3 RotationOffset;                       // 38
            bool bMatchRotation;                           // 44
            bool bExactTranslate;                          // 45
        };
    }
}

// NiPoint3::ZERO (not in the shared symbol map)
extern const NiPoint3 DAT_145c08da0;

// Stand-ins for the function-local `static BSScript::Variable noneVar;` (DAT_145a69250), its init guard (0x145a69260)
// and its atexit destructor stub (0x142bd23c0): the guard and stub have no names in the shared symbol map.
extern BSScript::Variable DAT_145a69250;
extern uint32_t DAT_145a69260;
extern "C" void DAT_142bd23c0();

namespace GameScript
{
    namespace
    {
        // src: PC_PDB_2019 0x1414097a0
        bool latentMem_ObjectReference_MoveTo(BSScript::IVirtualMachine* apVM, unsigned int auiStackID, RefrOrInventoryObj* apSelf, RefrOrInventoryObj arg1, float arg2, float arg3, float arg4, bool arg5)
        {
            bool bResult = true;
            bool bFailed = false;
            TESObjectREFR* pRef = apSelf->pRef;
            if (pRef)
            {
                Actor* pActor = pRef->cFormType == 0x41 ? static_cast<Actor*>(pRef) : 0;
                bool bIsPlayer = pRef == DAT_1459d6fd0;
                if (!pRef->CanBeMoved() || pRef->data.pObjectReference->cFormType == 0x5a)
                {
                    LogFormError(*apSelf, "cannot be moved", apVM, auiStackID, BSScript::ErrorLogger::kError);
                    bFailed = true;
                }
                else if (bIsPlayer && pActor->IsDead(false))
                {
                    apVM->PostErrorToLogger("Cannot move the player because they are dead", auiStackID, BSScript::ErrorLogger::kError);
                    bFailed = true;
                }
            }
            if (!bFailed && !arg1.pRef && !arg1.pContainer)
            {
                LogFormError(*apSelf, "cannot be moved to a None object's location", apVM, auiStackID, BSScript::ErrorLogger::kError);
                bFailed = true;
            }

            if (bFailed)
            {
                if (!(DAT_145a69260 & 1))
                {
                    DAT_145a69260 |= 1;
                    ::new (static_cast<void*>(&DAT_145a69250)) BSScript::Variable;
                    atexit(DAT_142bd23c0);
                }
                apVM->ReturnFromLatent(auiStackID, DAT_145a69250);
            }
            else
            {
                BSPointerHandle<TESObjectREFR> hDestination;
                if (arg1.pContainer)
                {
                    hDestination = arg1.pContainer->GetHandle();
                }
                else
                {
                    hDestination = arg1.pRef->spExtraList->GetContainerReferenceHandle();
                    if (hDestination.kHandle.iHandle == DAT_1438cce04)
                        hDestination = arg1.pRef->GetHandle();
                }
                unsigned short usUniqueID = 0;
                unsigned int uiFormID;
                if (apSelf->pContainer)
                {
                    uiFormID = apSelf->pContainer->iFormID;
                    usUniqueID = apSelf->usUniqueID;
                }
                else
                {
                    uiFormID = apSelf->pRef->iFormID;
                }
                BSTSmartPointer<DelayFunctor> spFunctor(new MoveToFunctor(apVM, auiStackID, uiFormID, usUniqueID, hDestination, NiPoint3(arg2, arg3, arg4), DAT_145c08da0, arg5, false));
                bResult = DAT_1458d3308->QueuePostRenderCall(spFunctor);
            }
            return bResult;
        }
    }
}
}   // namespace f4m_1414097a0
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
#pragma pop_macro("VSLOT")
