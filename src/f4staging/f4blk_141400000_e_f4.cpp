// src/f4staging/f4blk_141400000_e_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include "MemoryManager.h"
#include <stdlib.h>
#include <new>
#include <intrin.h>

// @f4 0x14140e8e0
#pragma push_macro("VSLOT")
namespace f4m_14140e8e0 {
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

        class SetAngleFunctor : public MoveToBaseFunctor
        {
        public:
            SetAngleFunctor(BSScript::IVirtualMachine* apVM, unsigned int auiStackID, unsigned int auiFormID, unsigned short ausUniqueID, float afX, float afY, float afZ) :
                MoveToBaseFunctor(apVM, auiStackID, auiFormID, ausUniqueID)
            {
                afAngle[0] = afX;
                afAngle[1] = afY;
                afAngle[2] = afZ;
            }
            virtual BSScript::Variable operator()();

            float afAngle[3];   // 20 (radians; an array filled in the body keeps the game's store order)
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
        // src: PC_PDB_2019 0x14140e8e0
        bool latentMem_ObjectReference_SetAngle(BSScript::IVirtualMachine* apVM, unsigned int auiStackID, RefrOrInventoryObj* apSelf, float arg1, float arg2, float arg3)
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
                    LogFormError(*apSelf, "cannot be rotated", apVM, auiStackID, BSScript::ErrorLogger::kError);
                    bFailed = true;
                }
                else if (bIsPlayer && pActor->IsDead(false))
                {
                    apVM->PostErrorToLogger("Cannot rotate the player because they are dead", auiStackID, BSScript::ErrorLogger::kError);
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
                float fX = DAT_14381d0f8 * arg1;
                float fY = DAT_14381d0f8 * arg2;
                float fZ = DAT_14381d0f8 * arg3;
                BSTSmartPointer<DelayFunctor> spFunctor(new SetAngleFunctor(apVM, auiStackID, uiFormID, usUniqueID, fX, fY, fZ));
                bResult = DAT_1458d3308->QueuePostRenderCall(spFunctor);
            }
            return bResult;
        }
    }
}
}   // namespace f4m_14140e8e0
#pragma pop_macro("VSLOT")

// @f4 0x14140ef10
namespace f4m_14140ef10 {
extern char DAT_1438cc980[];
extern unsigned DAT_1438cce00;

// The engine's heap; it lives in a static buffer and is set up on first use.
class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2) {
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    void* Allocate(size_t size, unsigned alignment, bool aligned);

protected:
    static void UpdateInitState(char* buffer, unsigned* initFence);
};

template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : m_uiHandle(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& other) : m_uiHandle(other.m_uiHandle) {}
    uint32_t m_uiHandle;
};

// A handle to a reference of a given class.
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
};

class TESObjectREFR {
public:
    BSPointerHandle<TESObjectREFR> GetHandle();
};

struct BSTSmartPointerIntrusiveRefCount;

// A counted pointer to an object that carries its own count.
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer(T* object) : m_pObject(object)
    {
        if (m_pObject) {
            m_pObject->IncRef();
        }
    }
    ~BSTSmartPointer()
    {
        T* object = m_pObject;
        if (object && object->DecRef() == 0) {
            delete object;
        }
    }

    T* m_pObject;
};

// Holds one reference to an object for as long as its owner lives.
template <class T>
struct BSTHeldPointer {
    BSTHeldPointer(T* object) : m_pObject(object)
    {
        if (m_pObject) {
            m_pObject->IncRef();
        }
    }

    T* m_pObject;
};

namespace BSScript {
// The script machine; counted, with the count after the virtual table.
class IVirtualMachine {
public:
    virtual ~IVirtualMachine();

    void IncRef() { _InterlockedIncrement(&m_uiRefCount); }

    long m_uiRefCount;
};
}

namespace GameScript {
// Something the game runs later on behalf of a script stack; counted and deleted through its virtual destructor.
class __declspec(novtable) DelayFunctor {
public:
    DelayFunctor(unsigned auiStackID) : m_uiRefCount(0), m_uiStackID(auiStackID) {}
    virtual ~DelayFunctor();

    void* operator new(size_t size) { return MemoryManager::GetSingleton().Allocate(size, 0, false); }

    void IncRef() { _InterlockedIncrement(&m_uiRefCount); }
    long DecRef() { return _InterlockedDecrement(&m_uiRefCount); }

    long m_uiRefCount;
    unsigned m_uiStackID;
};
}

class GameVM {
public:
    bool QueuePostRenderCall(const BSTSmartPointer<GameScript::DelayFunctor>& aspFunctor);
};

extern GameVM* DAT_1458d3308;

// The virtual function table of the functor that sets a reference's scale.  That class lives in an unnamed
// namespace in the game (GameScript, SetScaleFunctor), so its table is referred to by address here.
extern const void* const DAT_142da9348[];

namespace GameScript {
namespace {
// Stands for the unnamed class's own table: sets it where the compiler would.
class __declspec(novtable) SetScaleFunctorTable : public DelayFunctor {
public:
    SetScaleFunctorTable(unsigned auiStackID) : DelayFunctor(auiStackID)
    {
        *reinterpret_cast<const void* const**>(this) = DAT_142da9348;
    }
};

// Sets the scale of a reference when it is run.
class __declspec(novtable) SetScaleFunctor : public SetScaleFunctorTable {
public:
    SetScaleFunctor(const BSPointerHandle<TESObjectREFR>& aRef, float afScale, BSScript::IVirtualMachine* apVM, unsigned auiStackID)
        : SetScaleFunctorTable(auiStackID), m_hRef(aRef), m_fScale(afScale), m_spVM(apVM)
    {
    }

    BSPointerHandle<TESObjectREFR> m_hRef;
    float m_fScale;
    BSTHeldPointer<BSScript::IVirtualMachine> m_spVM;
};

// src: PC_PDB_2019 0x14140ef10
bool latentMem_ObjectReference_SetScale(BSScript::IVirtualMachine* apVM, unsigned int auiStackID, TESObjectREFR* apSelf, float arg1)
{
    BSTSmartPointer<DelayFunctor> spFunctor(new SetScaleFunctor(apSelf->GetHandle(), arg1, apVM, auiStackID));
    return DAT_1458d3308->QueuePostRenderCall(spFunctor);
}
}
}
}   // namespace f4m_14140ef10
