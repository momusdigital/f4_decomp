// src/f4staging/f4blk_141400000_9_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSSpinLock.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include "MemoryManager.h"
#include <stdlib.h>
#include <new>

// @f4 0x141409580
namespace f4m_141409580 {
// src: PC_PDB_2019 0x141409580

struct BSReadWriteLock {
    void LockForRead();
    void UnlockRead();
};

template <class T>
struct BSAutoReadLockPolicy {
    static void Lock(T& lock) { lock.LockForRead(); }
    static void Unlock(T& lock) { lock.UnlockRead(); }
};

class BaseExtraList {
public:
    bool HasExtra(unsigned char type) const;
    void* unk00;
    void* unk08;
};

struct ExtraDataList {
    char unk00[0x08];
    BaseExtraList list;
    char unk18[0x08];
    BSReadWriteLock lock;
};

class TESForm;

class TESObjectREFR {
public:
    char unk00[0x100];
    ExtraDataList* extraList;

    void MakeTransmitterRepeater(TESObjectREFR* target, float f1, float f2, bool b);
};

namespace BSScript {
    class IVirtualMachine;
    namespace ErrorLogger {
        enum Severity {
            SEVERITY_ERROR = 2
        };
    }
}

namespace GameScript {
    void LogFormError(const TESForm* form, const char* msg, BSScript::IVirtualMachine* vm,
                      unsigned int stackID, BSScript::ErrorLogger::Severity severity);
}

extern const char DAT_142da8848[];

void mem_ObjectReference_MakeTransmitterRepeater(BSScript::IVirtualMachine* vm, unsigned int stackID,
                                                 TESObjectREFR* ref, TESObjectREFR* target,
                                                 float f1, float f2, bool b) {
    if (target) {
        bool has = false;
        {
            ExtraDataList* extra = target->extraList;
            BSAutoLock<BSReadWriteLock, BSAutoReadLockPolicy> lock(extra->lock);
            has = extra->list.HasExtra(0x64);
        }
        if (!has) {
            GameScript::LogFormError(reinterpret_cast<const TESForm*>(ref),
                                     "cannot become a repeater for a non-transmitter",
                                     vm, stackID, BSScript::ErrorLogger::SEVERITY_ERROR);
            return;
        }
    }

    bool hasSelf = false;
    {
        ExtraDataList* extra = ref->extraList;
        BSAutoLock<BSReadWriteLock, BSAutoReadLockPolicy> lock(extra->lock);
        hasSelf = extra->list.HasExtra(0x64);
    }
    if (hasSelf) {
        GameScript::LogFormError(reinterpret_cast<const TESForm*>(ref), DAT_142da8848,
                                 vm, stackID, BSScript::ErrorLogger::SEVERITY_ERROR);
        return;
    }

    ref->MakeTransmitterRepeater(target, f1, f2, b);
}
}   // namespace f4m_141409580

// @f4 0x141409a60
#pragma push_macro("VSLOT")
namespace f4m_141409a60 {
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

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    bool CanBeMoved();

    uint8_t pad030[0xc0 - 0x30];
    OBJ_REFR data;   // C0
};

class Actor : public TESObjectREFR
{
public:
    VSLOT(74) VSLOT(75) VSLOT(76) VSLOT(77) VSLOT(78) VSLOT(79) VSLOT(80) VSLOT(81) VSLOT(82) VSLOT(83) VSLOT(84) VSLOT(85) VSLOT(86) VSLOT(87) VSLOT(88) VSLOT(89) VSLOT(90) VSLOT(91) VSLOT(92) VSLOT(93) VSLOT(94) VSLOT(95) VSLOT(96) VSLOT(97) VSLOT(98) VSLOT(99) VSLOT(100) VSLOT(101) VSLOT(102) VSLOT(103) VSLOT(104) VSLOT(105) VSLOT(106) VSLOT(107) VSLOT(108) VSLOT(109) VSLOT(110) VSLOT(111) VSLOT(112) VSLOT(113) VSLOT(114) VSLOT(115) VSLOT(116) VSLOT(117) VSLOT(118) VSLOT(119) VSLOT(120) VSLOT(121) VSLOT(122) VSLOT(123) VSLOT(124) VSLOT(125) VSLOT(126) VSLOT(127) VSLOT(128) VSLOT(129) VSLOT(130) VSLOT(131) VSLOT(132) VSLOT(133) VSLOT(134) VSLOT(135) VSLOT(136) VSLOT(137) VSLOT(138) VSLOT(139) VSLOT(140) VSLOT(141) VSLOT(142) VSLOT(143) VSLOT(144) VSLOT(145) VSLOT(146) VSLOT(147) VSLOT(148) VSLOT(149) VSLOT(150) VSLOT(151) VSLOT(152) VSLOT(153) VSLOT(154) VSLOT(155) VSLOT(156) VSLOT(157) VSLOT(158) VSLOT(159) VSLOT(160) VSLOT(161) VSLOT(162) VSLOT(163) VSLOT(164) VSLOT(165) VSLOT(166) VSLOT(167) VSLOT(168) VSLOT(169) VSLOT(170) VSLOT(171) VSLOT(172) VSLOT(173) VSLOT(174) VSLOT(175) VSLOT(176) VSLOT(177) VSLOT(178) VSLOT(179) VSLOT(180) VSLOT(181) VSLOT(182) VSLOT(183) VSLOT(184) VSLOT(185) VSLOT(186) VSLOT(187) VSLOT(188) VSLOT(189) VSLOT(190) VSLOT(191)
    virtual bool IsDead(bool abNotEssential) const;   // +0x600
};

extern TESObjectREFR* DAT_1459d6fd0;   // the player character singleton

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
                bDone(false)
            {
            }
            virtual BSScript::Variable operator()();

            BSTSmartPointer<BSScript::IVirtualMachine> spVM;   // 10
            unsigned int uiFormID;                             // 18
            unsigned short usUniqueID;                         // 1C
            bool bDone;                                        // 1E
        };

        class MoveToOwnEditorLocFunctor : public MoveToBaseFunctor
        {
        public:
            MoveToOwnEditorLocFunctor(BSScript::IVirtualMachine* apVM, unsigned int auiStackID, unsigned int auiFormID, unsigned short ausUniqueID) :
                MoveToBaseFunctor(apVM, auiStackID, auiFormID, ausUniqueID)
            {
            }
            virtual BSScript::Variable operator()();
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
        // src: PC_PDB_2019 0x141409a60
        bool latentMem_ObjectReference_MoveToMyEditorLocation(BSScript::IVirtualMachine* apVM, unsigned int auiStackID, RefrOrInventoryObj* apSelf)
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
                BSTSmartPointer<DelayFunctor> spFunctor(new MoveToOwnEditorLocFunctor(apVM, auiStackID, uiFormID, usUniqueID));
                bResult = DAT_1458d3308->QueuePostRenderCall(spFunctor);
            }
            return bResult;
        }
    }
}
}   // namespace f4m_141409a60
#pragma pop_macro("VSLOT")

// @f4 0x141409c50
#pragma push_macro("VSLOT")
namespace f4m_141409c50 {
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

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    bool CanBeMoved();

    uint8_t pad030[0xc0 - 0x30];
    OBJ_REFR data;   // C0
};

class Actor : public TESObjectREFR
{
public:
    VSLOT(74) VSLOT(75) VSLOT(76) VSLOT(77) VSLOT(78) VSLOT(79) VSLOT(80) VSLOT(81) VSLOT(82) VSLOT(83) VSLOT(84) VSLOT(85) VSLOT(86) VSLOT(87) VSLOT(88) VSLOT(89) VSLOT(90) VSLOT(91) VSLOT(92) VSLOT(93) VSLOT(94) VSLOT(95) VSLOT(96) VSLOT(97) VSLOT(98) VSLOT(99) VSLOT(100) VSLOT(101) VSLOT(102) VSLOT(103) VSLOT(104) VSLOT(105) VSLOT(106) VSLOT(107) VSLOT(108) VSLOT(109) VSLOT(110) VSLOT(111) VSLOT(112) VSLOT(113) VSLOT(114) VSLOT(115) VSLOT(116) VSLOT(117) VSLOT(118) VSLOT(119) VSLOT(120) VSLOT(121) VSLOT(122) VSLOT(123) VSLOT(124) VSLOT(125) VSLOT(126) VSLOT(127) VSLOT(128) VSLOT(129) VSLOT(130) VSLOT(131) VSLOT(132) VSLOT(133) VSLOT(134) VSLOT(135) VSLOT(136) VSLOT(137) VSLOT(138) VSLOT(139) VSLOT(140) VSLOT(141) VSLOT(142) VSLOT(143) VSLOT(144) VSLOT(145) VSLOT(146) VSLOT(147) VSLOT(148) VSLOT(149) VSLOT(150) VSLOT(151) VSLOT(152) VSLOT(153) VSLOT(154) VSLOT(155) VSLOT(156) VSLOT(157) VSLOT(158) VSLOT(159) VSLOT(160) VSLOT(161) VSLOT(162) VSLOT(163) VSLOT(164) VSLOT(165) VSLOT(166) VSLOT(167) VSLOT(168) VSLOT(169) VSLOT(170) VSLOT(171) VSLOT(172) VSLOT(173) VSLOT(174) VSLOT(175) VSLOT(176) VSLOT(177) VSLOT(178) VSLOT(179) VSLOT(180) VSLOT(181) VSLOT(182) VSLOT(183) VSLOT(184) VSLOT(185) VSLOT(186) VSLOT(187) VSLOT(188) VSLOT(189) VSLOT(190) VSLOT(191)
    virtual bool IsDead(bool abNotEssential) const;   // +0x600
};

extern TESObjectREFR* DAT_1459d6fd0;   // the player character singleton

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
                bDone(false)
            {
            }
            virtual BSScript::Variable operator()();

            BSTSmartPointer<BSScript::IVirtualMachine> spVM;   // 10
            unsigned int uiFormID;                             // 18
            unsigned short usUniqueID;                         // 1C
            bool bDone;                                        // 1E
        };

        class MoveToNearestNavmeshLocFunctor : public MoveToBaseFunctor
        {
        public:
            MoveToNearestNavmeshLocFunctor(BSScript::IVirtualMachine* apVM, unsigned int auiStackID, unsigned int auiFormID, unsigned short ausUniqueID) :
                MoveToBaseFunctor(apVM, auiStackID, auiFormID, ausUniqueID)
            {
            }
            virtual BSScript::Variable operator()();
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
        // src: PC_PDB_2019 0x141409c50
        bool latentMem_ObjectReference_MoveToNearestNavmeshLocation(BSScript::IVirtualMachine* apVM, unsigned int auiStackID, RefrOrInventoryObj* apSelf)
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
                BSTSmartPointer<DelayFunctor> spFunctor(new MoveToNearestNavmeshLocFunctor(apVM, auiStackID, uiFormID, usUniqueID));
                bResult = DAT_1458d3308->QueuePostRenderCall(spFunctor);
            }
            return bResult;
        }
    }
}
}   // namespace f4m_141409c50
#pragma pop_macro("VSLOT")
