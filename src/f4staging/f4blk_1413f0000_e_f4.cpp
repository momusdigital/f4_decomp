// src/f4staging/f4blk_1413f0000_e_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <new>
#include "BSFixedString.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include "NiPoint3.h"
#include <stdlib.h>

// @f4 0x1413fe100
namespace f4m_1413fe100 {
class TESBoundObject;
class ExtraDataList;
class HandleManager;
class TESObjectREFR;

void FUN_141b10d00(BSTArrayBase* array);
void FUN_141b10fc0(BSTArrayBase* array);

// Intrusive reference count of the engine's refcounted objects.
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount)); }
    void DecRefCount() {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3ff) == 0) {
            DeleteThis();
        }
    }

    uint32_t m_uiRefCount;
};

class BSHandleRefObject : public NiRefObject {};

template <class T>
class NiPointer {
public:
    NiPointer(T* object = nullptr) : m_pObject(object) {
        if (m_pObject) {
            m_pObject->IncRefCount();
        }
    }
    ~NiPointer() {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }
    NiPointer& operator=(const NiPointer& other) {
        if (m_pObject != other.m_pObject) {
            T* old = m_pObject;
            if (other.m_pObject) {
                other.m_pObject->IncRefCount();
            }
            m_pObject = other.m_pObject;
            if (old) {
                old->DecRefCount();
            }
        }
        return *this;
    }
    NiPointer& operator=(T* object) {
        if (m_pObject != object) {
            if (object) {
                object->IncRefCount();
            }
            T* old = m_pObject;
            m_pObject = object;
            if (old) {
                old->DecRefCount();
            }
        }
        return *this;
    }
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

template <uint32_t INDEX_BITS, uint32_t AGE_BITS>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& other) : iHandle(other.iHandle) {}

    uint32_t iHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5>>
class BSPointerHandle : public Handle {
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& other) : Handle(other) {}
};

// One slot of the reference handle table.
struct HandleEntry {
    uint32_t iBits;
    BSHandleRefObject* pPointer;
};

extern HandleEntry DAT_1438cd030[];

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(const BSPointerHandle<T>& aHandle, NiPointer<T>& arSmartPointer) {
        uint32_t handle = aHandle.iHandle;
        if (handle) {
            uint32_t index = handle & 0x1fffff;
            uint32_t age = handle & 0x3e00000;
            HandleEntry& entry = DAT_1438cd030[index];
            arSmartPointer = entry.pPointer ? static_cast<T*>(entry.pPointer) : nullptr;
            uint32_t bits = entry.iBits;
            if (!(bits & 0x4000000) || (bits & 0x3e00000) != age || (arSmartPointer->m_uiRefCount >> 11) != index) {
                arSmartPointer = nullptr;
            }
        } else {
            arSmartPointer = nullptr;
        }
        return arSmartPointer != nullptr;
    }
};

template <class Interface>
class BSPointerHandleSmartPointer : public NiPointer<TESObjectREFR> {
public:
    BSPointerHandleSmartPointer(BSPointerHandle<TESObjectREFR> aHandle) { Interface::GetSmartPointer(aHandle, *this); }
};

extern BSPointerHandle<TESObjectREFR> DAT_1438cce04;

class BSTSmallArrayHeapAllocatorCore {
public:
    void Deallocate();

    uint32_t iCapacity : 31;
    uint32_t bLocal : 1;
};

template <uint32_t BUFFER_SIZE>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore {
public:
    BSTSmallArrayHeapAllocator() {
        iCapacity = 0;
        bLocal = 1;
    }
    uint32_t GetCapacity() const { return iCapacity; }
    void* GetBuffer() { return bLocal ? static_cast<void*>(cLocalBuffer) : pHeapBuffer; }
    bool IsAllocated() const { return bLocal || pHeapBuffer; }

    union {
        void* pHeapBuffer;
        char cLocalBuffer[BUFFER_SIZE];
    };
};

template <class T, uint32_t N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<sizeof(T) * N>, public BSTArrayBase {
public:
    typedef BSTSmallArrayHeapAllocator<sizeof(T) * N> Allocator;

    BSTSmallArray() { FUN_141b10d00(this); }
    ~BSTSmallArray() {
        if (Allocator::IsAllocated()) {
            Allocator::Deallocate();
            size = 0;
        }
        FUN_141b10fc0(this);
    }
    uint32_t Add(const T& aItem) {
        BSTArrayAllocatorFunctor<Allocator> functor(this);
        uint32_t index = AddUninitialized(functor, Allocator::GetCapacity(), sizeof(T));
        if (index != 0xffffffff) {
            new (static_cast<T*>(Allocator::GetBuffer()) + index) T(aItem);
        }
        return index;
    }
};

class TESObjectCELL;
class LOADED_REF_DATA;
class BGSInventoryList;
class BSActiveGraphIfInactiveEvent;
class BSAnimationGraphEvent;
namespace BGSInventoryListEvent {
class Event;
}
namespace ActorValueEvents {
class ActorValueChangedEvent;
}
template <class Event>
class BSTEventSource;

// The 0x10-byte vector of the engine, padded for SSE loads.
struct __declspec(align(16)) NiPoint3A {
    float x;
    float y;
    float z;
};

template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
    virtual int ProcessEvent(const Event& aEvent, BSTEventSource<Event>* apSource);
};

// The engine's dynamic array of pointers: heap allocator first, then the element count.
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {};

template <class Event>
class BSTEventSource {
public:
    BSTArray<BSTEventSink<Event>*> Sinks;
    BSTArray<BSTEventSink<Event>*> PendingRegisters;
    BSTArray<BSTEventSink<Event>*> PendingUnregisters;
    BSSpinLock Lock;
    bool bNotifying;
};

class IAnimationGraphManagerHolder {
public:
    virtual ~IAnimationGraphManagerHolder();
};

class IKeywordFormBase {
public:
    virtual ~IKeywordFormBase();
};

class ActorValueOwner {
public:
    virtual ~ActorValueOwner();
};

struct OBJ_REFR {
    NiPoint3A Angle;
    NiPoint3A Location;
    TESBoundObject* pObjectReference;
};

template <class T, class RefCountPolicy>
class BSTSmartPointer {
public:
    T* operator->() const { return pObject; }

    T* pObject;
};

class BSTSmartPointerIntrusiveRefCount;

class TESForm {
public:
    virtual ~TESForm();
    // Virtual functions 0x01-0x6c of the form and reference classes, not used here.
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Unknown07();
    virtual void Unknown08();
    virtual void Unknown09();
    virtual void Unknown0A();
    virtual void Unknown0B();
    virtual void Unknown0C();
    virtual void Unknown0D();
    virtual void Unknown0E();
    virtual void Unknown0F();
    virtual void Unknown10();
    virtual void Unknown11();
    virtual void Unknown12();
    virtual void Unknown13();
    virtual void Unknown14();
    virtual void Unknown15();
    virtual void Unknown16();
    virtual void Unknown17();
    virtual void Unknown18();
    virtual void Unknown19();
    virtual void Unknown1A();
    virtual void Unknown1B();
    virtual void Unknown1C();
    virtual void Unknown1D();
    virtual void Unknown1E();
    virtual void Unknown1F();
    virtual void Unknown20();
    virtual void Unknown21();
    virtual void Unknown22();
    virtual void Unknown23();
    virtual void Unknown24();
    virtual void Unknown25();
    virtual void Unknown26();
    virtual void Unknown27();
    virtual void Unknown28();
    virtual void Unknown29();
    virtual void Unknown2A();
    virtual void Unknown2B();
    virtual void Unknown2C();
    virtual void Unknown2D();
    virtual void Unknown2E();
    virtual void Unknown2F();
    virtual void Unknown30();
    virtual void Unknown31();
    virtual void Unknown32();
    virtual void Unknown33();
    virtual void Unknown34();
    virtual void Unknown35();
    virtual void Unknown36();
    virtual void Unknown37();
    virtual void Unknown38();
    virtual void Unknown39();
    virtual void Unknown3A();
    virtual void Unknown3B();
    virtual void Unknown3C();
    virtual void Unknown3D();
    virtual void Unknown3E();
    virtual void Unknown3F();
    virtual void Unknown40();
    virtual void Unknown41();
    virtual void Unknown42();
    virtual void Unknown43();
    virtual void Unknown44();
    virtual void Unknown45();
    virtual void Unknown46();
    virtual void Unknown47();
    virtual void Unknown48();
    virtual void Unknown49();
    virtual void Unknown4A();
    virtual void Unknown4B();
    virtual void Unknown4C();
    virtual void Unknown4D();
    virtual void Unknown4E();
    virtual void Unknown4F();
    virtual void Unknown50();
    virtual void Unknown51();
    virtual void Unknown52();
    virtual void Unknown53();
    virtual void Unknown54();
    virtual void Unknown55();
    virtual void Unknown56();
    virtual void Unknown57();
    virtual void Unknown58();
    virtual void Unknown59();
    virtual void Unknown5A();
    virtual void Unknown5B();
    virtual void Unknown5C();
    virtual void Unknown5D();
    virtual void Unknown5E();
    virtual void Unknown5F();
    virtual void Unknown60();
    virtual void Unknown61();
    virtual void Unknown62();
    virtual void Unknown63();
    virtual void Unknown64();
    virtual void Unknown65();
    virtual void Unknown66();
    virtual void Unknown67();
    virtual void Unknown68();
    virtual void Unknown69();
    virtual void Unknown6A();
    virtual void Unknown6B();
    virtual void Unknown6C();

    void* pSourceFiles;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t sInGameFormFlags;
    uint8_t cFormType;
};

class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>,
                      public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder,
                      public IKeywordFormBase,
                      public ActorValueOwner,
                      public BSTEventSource<ActorValueEvents::ActorValueChangedEvent> {
public:
    struct RemoveItemData {
        __forceinline RemoveItemData(TESBoundObject* apObject, int32_t aiCount, uint32_t auiStackID)
            : pObject(apObject), iCount(aiCount), eReason(3), pOtherContainer(nullptr), pDropLoc(nullptr),
              pRotate(nullptr) {
            if (auiStackID != 0xffffffff) {
                StackData.Add(auiStackID);
            }
        }

        BSTSmallArray<uint32_t, 4> StackData;
        TESBoundObject* pObject;
        int32_t iCount;
        int32_t eReason;
        TESObjectREFR* pOtherContainer;
        const NiPoint3A* pDropLoc;
        const NiPoint3A* pRotate;
    };

    virtual BSPointerHandle<TESObjectREFR> RemoveItem(RemoveItemData& arData);
    bool RemoveInventoryRef(TESObjectREFR* apRef, TESObjectREFR* apOtherContainer, bool abSendEvent);
    BSPointerHandle<TESObjectREFR> GetHandle();

    TESObjectCELL* pParentCell;
    OBJ_REFR data;
    LOADED_REF_DATA* pLoadedData;
    BGSInventoryList* pInventoryList;
    BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> spExtraList;
    uint16_t usRefScale;
    uint8_t eModelState;
    bool bPredestroyed;
};

static_assert(sizeof(TESObjectREFR) == 0x110, "TESObjectREFR size");

class ExtraDataList {
public:
    BSPointerHandle<TESObjectREFR> GetContainerReferenceHandle() const;
};

namespace SendUIMessage {
void SendInventoryUpdateMessage(const BSPointerHandle<TESObjectREFR>& aRefHandle, const TESBoundObject* apObject);
}

bool FUN_1413fb7e0(TESObjectREFR& aObj, unsigned short aUniqueID, TESBoundObject*& apBoundObj, uint32_t& auiStackID);

namespace GameScript {
namespace {

typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> RefHandleManager;

// src: PC_PDB_2019 0x1413fe100
void DropRefIfNecessary(TESObjectREFR& aObjOrContainer, unsigned short aUniqueID,
                        BSPointerHandleSmartPointer<RefHandleManager>& arspObjInWorld) {
    arspObjInWorld = BSPointerHandleSmartPointer<RefHandleManager>(DAT_1438cce04);
    if (aUniqueID) {
        TESBoundObject* pboundObj = nullptr;
        uint32_t inventoryStackID = 0;
        if (FUN_1413fb7e0(aObjOrContainer, aUniqueID, pboundObj, inventoryStackID)) {
            TESObjectREFR::RemoveItemData removeData(pboundObj, 1, inventoryStackID);
            arspObjInWorld = BSPointerHandleSmartPointer<RefHandleManager>(aObjOrContainer.RemoveItem(removeData));
        }
    } else {
        BSPointerHandleSmartPointer<RefHandleManager> spcurrentContainer(
            aObjOrContainer.spExtraList->GetContainerReferenceHandle());
        TESObjectREFR* pcurrentContainer = spcurrentContainer;
        if (pcurrentContainer) {
            pcurrentContainer->RemoveInventoryRef(&aObjOrContainer, nullptr, true);
            SendUIMessage::SendInventoryUpdateMessage(pcurrentContainer->GetHandle(), nullptr);
        }
        arspObjInWorld = BSPointerHandleSmartPointer<RefHandleManager>(aObjOrContainer.GetHandle());
    }
}

}  // namespace
}  // namespace GameScript
}   // namespace f4m_1413fe100

// @f4 0x1413fef90
#pragma push_macro("VSLOT")
namespace f4m_1413fef90 {
#define VSLOT(n) virtual void VirtualSlot##n();

class NiAVObject : public NiRefObject
{
};

namespace BSStringPool
{
    class Entry;
}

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

        void TraceStack(const char* apMessage, unsigned int auiStackID, ErrorLogger::Severity aeSeverity)
        {
            TraceStack(Internal::CachedErrorMessageImpl<const char*>(apMessage), auiStackID, aeSeverity);
        }
    };
}

class BSHandleRefObject : public NiRefObject
{
public:
    void DecRefCount()
    {
        if (((_InterlockedExchangeAdd(reinterpret_cast<long*>(&m_uiRefCount), -1) - 1) & 0x3ff) == 0)
            DeleteThis();
    }
};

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
    Handle kHandle;
};

class TESObjectCELL;
class TESWorldSpace;

struct OBJ_REFR
{
    NiPoint3 angle;      // 00
    float pad0c;
    NiPoint3 location;   // 10
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    TESWorldSpace* GetWorldspace();

    uint8_t pad030[0xb8 - 0x30];
    TESObjectCELL* pParentCell;   // B8
    OBJ_REFR data;                // C0
};


// TESForm::GetFormByNumericID (static; the shared TESForm.h does not declare it)
TESForm* FUN_140152c90(unsigned int auiFormID);

class HandleManager;

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static __declspec(noalias) bool GetSmartPointer(BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointerOut);
};

// GameScript::`anonymous namespace'::MoveObjectTo (no decorated name in the shared symbol map)
void FUN_1413fe7e0(TESObjectREFR* apObj, const BSPointerHandle<TESObjectREFR>& arTarget, TESObjectCELL* apCell, TESWorldSpace* apWorld, const NiPoint3& arPosition, const NiPoint3& arAngle);

namespace GameScript
{
    void LogFormError(const TESForm* apForm, unsigned short ausUniqueID, const char* apMessage, BSScript::IVirtualMachine* apVM, unsigned int auiStackID, BSScript::ErrorLogger::Severity aeSeverity);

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
        // stand-in for the shared base of the MoveTo* functors
        class MoveFunctorBase_1413fef90 : public DelayFunctor
        {
        public:
            virtual BSScript::Variable MoveObject(TESObjectREFR& arObj) = 0;

            BSScript::IVirtualMachine* pVM;   // 10
            unsigned int uiObjFormID;         // 18
            unsigned short usObjUniqueID;     // 1C
            uint8_t pad1e[0x28 - 0x1e];
        };

        class MoveToFunctor : public MoveFunctorBase_1413fef90
        {
        public:
            virtual BSScript::Variable MoveObject(TESObjectREFR& arObj);

            BSPointerHandle<TESObjectREFR> hDestination;   // 28
            NiPoint3 Offset;                               // 2C
            NiPoint3 RotationOffset;                       // 38
            bool bMatchRotation;                           // 44
            bool bExactTranslate;                          // 45
        };
    }
}

inline TESObjectREFR* AsActor_1413fef90(TESObjectREFR* apRef)
{
    return apRef->cFormType == 0x41 ? apRef : 0;
}

// Stand-ins for the function-local `static BSScript::Variable noneVar;` (DAT_145a69250), its init guard (0x145a69260)
// and its atexit destructor stub (0x142bd23c0): the guard and stub have no names in the shared symbol map.
extern BSScript::Variable DAT_145a69250;
extern uint32_t DAT_145a69260;
extern "C" void DAT_142bd23c0();

// src: PC_PDB_2019 0x1413fef90
BSScript::Variable GameScript::MoveToFunctor::MoveObject(TESObjectREFR& arObj)
{
    NiPointer<TESObjectREFR> spdestination;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hDestination, spdestination);
    if (!spdestination)
    {
        unsigned int uiID = uiStackID;
        BSScript::IVirtualMachine* pvm = pVM;
        LogFormError(FUN_140152c90(uiObjFormID), usObjUniqueID, "cannot be moved to a None object's location", pvm, uiID, BSScript::ErrorLogger::kError);
    }
    else
    {
        NiPoint3 targetPosition;
        NiPoint3 targetRotation;
        if (bExactTranslate)
        {
            targetPosition.x = Offset.x;
            targetPosition.y = Offset.y;
            targetPosition.z = Offset.z;
            targetRotation.x = RotationOffset.x;
            targetRotation.y = RotationOffset.y;
            targetRotation.z = RotationOffset.z;
        }
        else
        {
            targetPosition = spdestination->data.location;
            if (bMatchRotation)
                targetRotation = spdestination->data.angle;
            else
                targetRotation = arObj.data.angle;
            targetPosition.x += Offset.x;
            targetPosition.y += Offset.y;
            targetPosition.z += Offset.z;
            targetRotation.x += RotationOffset.x;
            targetRotation.y += RotationOffset.y;
            targetRotation.z += RotationOffset.z;
        }
        if (AsActor_1413fef90(&arObj))
        {
            targetRotation.x = 0.0f;
            targetRotation.y = 0.0f;
        }
        TESObjectCELL* pcell = spdestination->pParentCell;
        FUN_1413fe7e0(&arObj, hDestination, pcell, spdestination->GetWorldspace(), targetPosition, targetRotation);
    }

    if (!(DAT_145a69260 & 1))
    {
        DAT_145a69260 |= 1;
        ::new (static_cast<void*>(&DAT_145a69250)) BSScript::Variable;
        atexit(DAT_142bd23c0);
    }
    return DAT_145a69250;
}
}   // namespace f4m_1413fef90
#pragma pop_macro("VSLOT")
