#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "ActorValueOwner.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include "TESForm.h"
#include "BSHandleRefObject.h"
#include "BSPointerHandle.h"
#include "BSTEventSink.h"
#include "IAnimationGraphManagerHolder.h"
#include "IKeywordFormBase.h"
#include "Setting.h"
#include <intrin.h>
#include <new>
#include "shared/BGSEquipIndex.h"
#include "shared/BGSObjectInstance.h"
#include "BSFixedString.h"
#include "shared/BSInputEventUser.h"

// src: PC_PDB_2019 0x140003110: the engine's global release over its memory manager.
inline void operator delete(void* apPtr)
{
    MemoryManager::Instance().Deallocate(apPtr, false);
}

// src: PC_PDB_2019 0x140ba4160 (function name and the locals)
// src: PDB 1.10.155 (namespace, class, struct, enumeration, member, method, virtual function and template argument names, the
// layouts of the stand-in types; untouched ranges are gaps named by their offset)

class ActorCause;
class ActorValueInfo;
class BGSAnimationSequencer;
class BGSDialogueBranch;
class BGSEquipSlot;
class BGSLocation;
class BGSObjectInstanceExtra;
class BGSOutfit;
class BGSScene;
class BGSSoundDescriptorForm;
class BSFaceGenNiNode;
class ButtonEvent;
class DialogueResponse;
class MagicCaster;
class MagicTarget;
class NiAVObject;
class TargetEntry;
class TESActorBase;
class TESPackage;
class TESTopicInfo;
class TrapData;
class TrapEntry;
class UIMessage;
struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
template <class T> class NiRect;
namespace BGSInventoryListEvent
{
    struct Event;
}
namespace MagicSystem
{
    enum CastingSource {};
}
enum BIPED_OBJECT {};
enum EQUIP_TYPE {};
enum IO_TASK_PRIORITY {};
enum MENU_RENDER_CONTEXT {};
enum RESET_3D_FLAGS {};
enum UI_MESSAGE_RESULTS {};

// src: PDB 1.10.155 (enumeration, the enumerators)
enum ITEM_REMOVE_REASON
{
    IRR_NONE = 0,
    IRR_STEALING = 1,
    IRR_SELLING = 2,
    IRR_DROPPING = 3,
    IRR_STORE_IN_CONTAINER = 4,
    IRR_STORE_IN_TEAMMATE = 5
};

namespace Scaleform
{
    namespace GFx
    {
        // src: PDB 1.10.155 (class Value: the script value, its layout and the members the code uses)
        class Value
        {
        protected:
            enum ValueTypeControl
            {
                VTC_TypeMask = 0x8f
            };

            enum ValueTypeControlManaged
            {
                VTC_ManagedBit = 0x40
            };

            class ObjectInterface
            {
            public:
                void ObjectRelease(Value* apValue, void* apData);
                bool SetMember(void* apData, const char* apName, const Value& arValue, bool abDisplayObject);
                bool Invoke(void* apData, Value* apResult, const char* apName, const Value* apArgs, unsigned __int64 auiArgCount,
                            bool abDisplayObject);
            };

        public:
            enum ValueType
            {
                VT_Undefined = 0x00,
                VT_Int = 0x03,
                VT_DisplayObject = 0x0a
            };

            Value(long aiValue) : pObjectInterface(0), Type(VT_Int) { mValue.IValue = aiValue; }

            ~Value()
            {
                if (IsManagedValue()) ReleaseManagedValue();
                Type = VT_Undefined;
            }

            __forceinline ValueType GetType() const { return ValueType(Type & VTC_TypeMask); }
            __forceinline bool IsDisplayObject() const { return GetType() == VT_DisplayObject; }

            __forceinline bool SetMember(const char* apName, const Value& arValue)
            {
                return pObjectInterface->SetMember(mValue.pData, apName, arValue, IsDisplayObject());
            }

            __forceinline bool Invoke(const char* apName, Value* apResult, const Value* apArgs, unsigned __int64 auiArgCount)
            {
                return pObjectInterface->Invoke(mValue.pData, apResult, apName, apArgs, auiArgCount, IsDisplayObject());
            }

            __forceinline bool Invoke(const char* apName, Value* apResult = 0)
            {
                return Invoke(apName, apResult, 0, 0);
            }

        protected:
            ObjectInterface* pObjectInterface;

            union ValueUnion
            {
                long IValue;
                unsigned long UIValue;
                double NValue;
                bool BValue;
                const char* pString;
                const char** pStringManaged;
                const wchar_t* pStringW;
                void* pData;
            };

            ValueType Type;
            ValueUnion mValue;
            unsigned __int64 DataAux;

            __forceinline bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }

            void ReleaseManagedValue()
            {
                pObjectInterface->ObjectRelease(this, mValue.pData);
                pObjectInterface = 0;
            }
        };

        class Movie;

        // src: PDB 1.10.155 (class FunctionHandler and its Params: the arguments of a call from the script)
        class FunctionHandler
        {
        public:
            struct Params
            {
                Value* pRetVal;
                Movie* pMovie;
                Value* pThis;
                Value* pArgsWithThisRef;
                Value* pArgs;
                unsigned int ArgCount;
                void* pUserData;
            };
        };
    }
}

// src: PDB 1.10.155 (enumeration BSContainer::ForEachResult)
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
        SkipChildren = 2
    };
}

// src: PDB 1.10.155 (member, the constructors, the destructor, the conversion and the dereference)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(T* apObject) : m_pObject(apObject)
    {
        if (m_pObject) m_pObject->IncRefCount();
    }
    ~NiPointer()
    {
        if (m_pObject) m_pObject->DecRefCount();
    }

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PDB 1.10.155 (class template, member, the destructor, the comparison, the dereference and the increment)
template <class T>
class BSTArrayConstIterator
{
    template <class TElement, class TArrayAllocator>
    friend class BSTArray;

public:
    BSTArrayConstIterator(const BSTArrayConstIterator& arOther) : pCurrent(arOther.pCurrent) {}
    ~BSTArrayConstIterator() {}

    bool operator!=(const BSTArrayConstIterator& arOther) const { return pCurrent != arOther.pCurrent; }
    const T& operator*() const { return *pCurrent; }
    BSTArrayConstIterator& operator++()
    {
        ++pCurrent;
        return *this;
    }

protected:
    BSTArrayConstIterator(const T* apItem) : pCurrent(apItem) {}

    const T* pCurrent;
};

// src: PDB 1.10.155 (class template, base, the constructors, the destructor, the dereference and the increment)
template <class T>
class BSTArrayIterator : public BSTArrayConstIterator<T>
{
    template <class TElement, class TArrayAllocator>
    friend class BSTArray;

public:
    BSTArrayIterator(const BSTArrayIterator& arOther) : BSTArrayConstIterator<T>(arOther) {}
    ~BSTArrayIterator() {}

    T& operator*() const { return *const_cast<T*>(this->pCurrent); }
    BSTArrayIterator& operator++()
    {
        ++this->pCurrent;
        return *this;
    }

protected:
    BSTArrayIterator(T* apItem) : BSTArrayConstIterator<T>(apItem) {}
};

// src: PDB 1.10.155 (class BSTArray over the kit's allocator and base: the constructor, the destructor, begin, end, operator[],
// AddUninitialized, Add and Clear with its parameter)
template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    BSTArray() {}
    ~BSTArray() { Clear(true); }

    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->QBuffer())); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->QBuffer()) + size); }

    BSTArrayConstIterator<T> begin() const { return BSTArrayConstIterator<T>(size == 0 ? 0 : this->QBuffer()); }
    BSTArrayConstIterator<T> end() const
    {
        return BSTArrayConstIterator<T>(size == 0 ? 0 : this->QBuffer() + size);
    }

    T& operator[](unsigned int auiIndex) { return static_cast<T*>(this->QBuffer())[auiIndex]; }

    unsigned int AddUninitialized()
    {
        return BSTArrayBase::AddUninitialized(BSTArrayAllocatorFunctor<TAllocator>(this), this->QAllocSize(), sizeof(T));
    }

    unsigned int Add(const T& arItem)
    {
        const unsigned int uiIndex = AddUninitialized();
        if (uiIndex != 0xffffffff) new (&(*this)[uiIndex]) T(arItem);
        return uiIndex;
    }

    void Clear(bool abFreeMemory)
    {
        T* pElement = static_cast<T*>(this->QBuffer());
        if (pElement)
        {
            const unsigned int uiCount = size;
            for (unsigned int uiElement = 0; uiElement < uiCount; ++uiElement)
            {
                pElement->~T();
                ++pElement;
            }
            if (abFreeMemory) this->Deallocate();
            size = 0;
        }
    }
};

// src: PC_PDB_2019 0x141b11be0 (Deallocate); src: PDB 1.10.155 (members, Initialize, QAllocSize and QBuffer, with the bodies of the
// game's own copies)
class BSTSmallArrayHeapAllocatorCore
{
public:
    void Initialize()
    {
        uiAllocSize = 0;
        uiUsingInternalBuffer = 1;
    }

    unsigned int QAllocSize() const { return uiAllocSize; }

    void* QBuffer() { return uiUsingInternalBuffer ? Buffer.InternalA : Buffer.pExternal; }

    void Deallocate();

    unsigned int uiAllocSize : 31;
    unsigned int uiUsingInternalBuffer : 1;
    union
    {
        unsigned char InternalA[8];
        void* pExternal;
    } Buffer;
};

// src: PDB 1.10.155 (the buffer union, the constructor, QAllocSize, QBuffer and Deallocate); the union's byte view is not used here
template <unsigned int BufferBytes>
class BSTSmallArrayHeapAllocator
{
public:
    BSTSmallArrayHeapAllocator() { ExtendedBuffer.Core.Initialize(); }

    unsigned int QAllocSize() const { return ExtendedBuffer.Core.QAllocSize(); }
    void* QBuffer() { return ExtendedBuffer.Core.QBuffer(); }
    void Deallocate() { ExtendedBuffer.Core.Deallocate(); }

    union
    {
        BSTSmallArrayHeapAllocatorCore Core;
        uint8_t unknown000[BufferBytes + 0x8];
    } ExtendedBuffer;
};

// src: PDB 1.10.155 (the base, the default constructor); the allocator's buffer holds the array's first items
template <class T, unsigned int ItemCount>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * ItemCount> >
{
public:
    BSTSmallArray() {}
};

// src: PDB 1.10.155 (member, IncRef and DecRef)
struct BSIntrusiveRefCounted
{
    unsigned int IncRef() { return _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    unsigned int DecRef() { return _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)); }

    unsigned int uiRefCount;
};

// src: PDB 1.10.155 (Acquire and Release with their parameter): the count is the object's reference-counted base
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static T* Acquire(T* apPtr)
    {
        if (apPtr) const_cast<BSIntrusiveRefCounted*>(static_cast<const BSIntrusiveRefCounted*>(apPtr))->IncRef();
        return apPtr;
    }

    static void Release(T* apPtr)
    {
        if (apPtr && const_cast<BSIntrusiveRefCounted*>(static_cast<const BSIntrusiveRefCounted*>(apPtr))->DecRef() == 0)
            delete apPtr;
    }
};

// src: PC_PDB_2019 0x140ba7c70 (the assignment of a pointer); src: PDB 1.10.155 (member, the constructors, the destructor, GetPtr)
template <class T, template <class> class RefCountPolicy>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(const BSTSmartPointer& arspOther) : pPtr(arspOther.pPtr) { RefCountPolicy<T>::Acquire(arspOther.pPtr); }
    ~BSTSmartPointer() { RefCountPolicy<T>::Release(pPtr); }

    T* GetPtr() const { return pPtr; }

    const BSTSmartPointer& operator=(T* apPtr)
    {
        T* pOldPtr = pPtr;
        if (apPtr != pOldPtr)
        {
            RefCountPolicy<T>::Acquire(apPtr);
            pPtr = apPtr;
            RefCountPolicy<T>::Release(pOldPtr);
        }
        return *this;
    }

    T* pPtr;
};

// src: PC_PDB_2019 0x140080790 (the destructor); src: PDB 1.10.155 (base; the size, 0x28)
class ExtraDataList : public BSIntrusiveRefCounted
{
public:
    ~ExtraDataList();

    uint8_t unknown004[0x24];
};

// src: PDB 1.10.155 (base; the size, 0x68)
class TESBoundObject : public TESForm
{
public:
    uint8_t unknown020[0x48];
};

struct EquipEntryStackVisit;
struct Lambda;

// src: PC_PDB_2019 0x1401a7c70 (GetStackAt), 0x140ba6f50 (the ForEachStack instance over Lambda); src: PDB 1.10.155
// (members, the nested class Stack with its base and members, the member template ForEachStack)
class BGSInventoryItem
{
public:
    class Stack : public BSIntrusiveRefCounted
    {
    public:
        virtual ~Stack();

        BSTSmartPointer<Stack, BSTSmartPointerIntrusiveRefCount> spNextStack;           // 10
        BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> spExtra;       // 18
        unsigned int uiCount;                                                           // 20
        unsigned short usFlags;                                                         // 24
    };

    const Stack* GetStackAt(unsigned int auiIndex) const;

    template <class TFunctor>
    BSContainer::ForEachResult ForEachStack(const TFunctor& arFunctor) const;

    // BGSInventoryItem::ForEachStack over the closure of InventoryUserUIInterfaceEntry::ForEachEntryStack's lambda for the first
    // lambda of EquipSelectedItem (src: PDB 1.10.155): the one instance this unit calls; the shared map has no name for it.
    BSContainer::ForEachResult ForEachStack(const EquipEntryStackVisit& arFunctor) const;

    TESBoundObject* pObject;  // 00
    uint8_t unknown008[0x8];
};


// src: PC_PDB_2019 0x1403fc730 (RemoveTemporaryInventoryItems); src: PDB 1.10.155 (class, the first eight bases, the destructor,
// GetBaseActorValue and the new virtual functions up to Is3rdPersonVisible in the PDB's order, the nested struct RemoveItemData,
// the member; the size, 0x110)
class TESObjectREFR : public TESForm, public BSHandleRefObject, public BSTEventSink<BSActiveGraphIfInactiveEvent>,
    public BSTEventSink<BSAnimationGraphEvent>, public BSTEventSink<BGSInventoryListEvent::Event>,
    public IAnimationGraphManagerHolder, public IKeywordFormBase, public ActorValueOwner
{
public:
    struct RemoveItemData;

    virtual float GetBaseActorValue(const ActorValueInfo&) const;

    virtual void Predestroy();
    virtual void PreModelLoaderQueueing();
    virtual bool GetEditorLocation(NiPoint3&, NiPoint3&, TESForm*&, TESForm*);
    virtual BGSLocation* GetEditorLocation() const;
    virtual bool IsTalking() const;
    virtual void ForceEditorLocation(BGSLocation*);
    virtual void Update3DPosition(bool);
    virtual void UpdateSoundCallBack(bool);
    virtual bool SetDialoguewithPlayer(bool, bool, TESTopicInfo*);
    virtual void AddDynamicIdleCRC(unsigned int);
    virtual void GetPreviousDynamicIdleCRCS(unsigned int*, unsigned int) const;
    virtual bool GetFullLODRef() const;
    virtual void SetFullLODRef(bool);
    virtual BGSAnimationSequencer* GetSequencer() const;
    virtual bool QCanUpdateSync() const;
    virtual bool GetAllowPromoteToPersistent() const;
    virtual bool DoesFloat() const;
    virtual TESPackage* CheckForCurrentAliasPackage();
    virtual BGSScene* GetCurrentScene() const;
    virtual void SetCurrentScene(BGSScene*);
    virtual bool UpdateInDialogue(DialogueResponse*, bool);
    virtual BGSDialogueBranch* GetExclusiveBranch() const;
    virtual void SetExclusiveBranch(BGSDialogueBranch*);
    virtual void StopCurrentDialogue(bool);
    virtual void FadeCurrentDialogue();
    virtual void PauseCurrentDialogue();
    virtual void ResumeCurrentDialogue();
    virtual void SetActorCause(ActorCause*);
    virtual ActorCause* GetActorCause() const;
    virtual float GetActorWidthOrRefDiameter() const;
    virtual float GetActorHeightOrRefBound() const;
    virtual NiPoint3 GetStartingAngle();
    virtual NiPoint3 GetStartingLocation();
    virtual void SetStartingPosition(const NiPoint3&);
    virtual void UpdateRefLight(float);
    virtual BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > RemoveItem(RemoveItemData&);
    virtual void AddWornOutfitImpl(BGSOutfit*, bool);
    virtual bool AddWornItem(TESBoundObject*, BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount>, int, bool,
        BGSEquipIndex);
    virtual void DoTrap(TrapEntry*, TargetEntry*);
    virtual void DoTrap(TrapData&);
    virtual void SetEquipStateLocked(TESBoundObject*, bool);
    virtual void SendContainerChangedEvent(const TESObjectREFR*, const TESObjectREFR*, const TESBoundObject*, int,
        unsigned int, unsigned short) const;
    virtual void UnequipArmorFromSlot(BIPED_OBJECT, bool);
    virtual void RemoveAllObjectsWorn();
    virtual void PostRemoveWornObject(const BGSObjectInstance&, const BGSEquipSlot*);
    virtual void Set3DUpdateFlag(RESET_3D_FLAGS);
    virtual void ClearAll3DUpdateFlags();
    virtual float AdjustItemWeight(TESBoundObject&, const BGSInventoryItem::Stack&, float, bool*);
    virtual void AddObjecttoContainer(TESBoundObject*, BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount>,
        int, TESObjectREFR*, ITEM_REMOVE_REASON);
    virtual NiPoint3 GetLookingAtLocation() const;
    virtual MagicCaster* GetMagicCaster(MagicSystem::CastingSource);
    virtual MagicTarget* GetMagicTarget();
    virtual bool IsChild() const;
    virtual TESActorBase* GetTemplateActorBase();
    virtual void SetTemplateActorBase(TESActorBase*);
    virtual BSFaceGenNiNode* GetFaceNodeSkinned();
    virtual BSFaceGenNiNode* GetFaceNode();
    virtual bool ClampToGround();
    virtual bool DetachHavok(NiAVObject*);
    virtual void InitHavok();
    virtual NiAVObject* Load3D(bool);
    virtual void Release3DRelatedData();
    virtual void Set3D(NiAVObject*, bool);
    virtual bool ShouldBackgroundClone() const;
    virtual bool IsReadyForAttach(const IO_TASK_PRIORITY&) const;
    virtual NiAVObject* Get3D() const;
    virtual NiAVObject* Get3D(bool) const;
    virtual NiAVObject* GetFullyLoaded3D() const;
    virtual bool Is3rdPersonVisible() const;

    void RemoveTemporaryInventoryItems();

protected:
    virtual ~TESObjectREFR();

public:
    uint8_t unknown060[0xb0];
};

// src: PC_PDB_2019 0x140236510 (the constructor and its parameters); src: PDB 1.10.155 (members)
struct TESObjectREFR::RemoveItemData
{
    RemoveItemData(TESBoundObject* apObject, int aiNumber, ITEM_REMOVE_REASON aeReason, unsigned int auiStackID,
                   TESObjectREFR* apOtherCont, const NiPoint3* apDropLoc, const NiPoint3* apRotate)
        : pObject(apObject), iNumber(aiNumber), eReason(aeReason), pOtherContainer(apOtherCont), pDropLoc(apDropLoc),
          pRotate(apRotate)
    {
        if (auiStackID != 0xffffffff) StackDataA.Add(auiStackID);
    }

    BSTSmallArray<unsigned int, 4> StackDataA;  // 00
    TESBoundObject* pObject;                     // 20
    int iNumber;                                 // 28
    ITEM_REMOVE_REASON eReason;                  // 2c
    TESObjectREFR* pOtherContainer;              // 30
    const NiPoint3* pDropLoc;                    // 38
    const NiPoint3* pRotate;                     // 40
};

// src: PDB 1.10.155 (class, the first base; the size, 0x490)
class Actor : public TESObjectREFR
{
public:
    uint8_t unknown110[0x380];
};

// src: PC_PDB_2019 0x140ec2130, 0x140ec2180; src: PDB 1.10.155 (class, the first base, the nested struct
// ScopedInventoryChangeMessageContext with its members, the constructor and the destructor)
class PlayerCharacter : public Actor
{
public:
    struct ScopedInventoryChangeMessageContext
    {
        ScopedInventoryChangeMessageContext(bool aSuppressMessages, bool aSuppressAudio);
        ~ScopedInventoryChangeMessageContext();

        const bool SuppressMessages;
        const bool SuppressAudio;
    };
};

// a .data global with no name in the shared map: the player (pPlayer, src: PDB 1.10.155)
extern NiPointer<PlayerCharacter> pPlayer_2;

// src: PC_PDB_2019 0x1401a3650 (RequestInventoryItem); src: PDB 1.10.155 (class)
class BGSInventoryInterface
{
public:
    const BGSInventoryItem* RequestInventoryItem(const unsigned int& arHandleID) const;
};

// The singleton's instance pointer, read at its use through its placeholder because the checker binds only placeholders: the
// zero-initialised function-local static pinstanceS of the singleton base's QInstancePtr (src: PDB 1.10.155), which the game
// reads where the code calls QInstance().
extern BGSInventoryInterface* BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface;  // BGSInventoryInterface's pinstanceS (src: PDB 1.10.155)

namespace InventoryInterface
{
    // src: PDB 1.10.155 (namespace, class, member, the conversion to its identifier)
    class Handle
    {
    public:
        operator const unsigned int&() const { return uiID; }

    private:
        unsigned int uiID;  // 00
    };
}

struct EquipStackVisit;
struct EquipFindStackVisit;

// src: PDB 1.10.155 (class, members, QInvHandle, the member template ForEachEntryStack and its locals)
class InventoryUserUIInterfaceEntry
{
public:
    const InventoryInterface::Handle& QInvHandle() const { return hInvHandle; }

    // InventoryUserUIInterfaceEntry::ForEachEntryStack (src: PDB 1.10.155), written once for each closure this unit passes it,
    // because each of its instances builds its own lambda over that closure.
    void ForEachEntryStack(const EquipStackVisit& arFunctor) const;
    void ForEachEntryStack(const EquipFindStackVisit& arFunctor) const;

protected:
    InventoryInterface::Handle hInvHandle;           // 00
    BSTSmallArray<unsigned short, 4> usStackIndexA;  // 08
};

// InventoryUserUIInterface::INVALID_ENTRY (src: PDB 1.10.155), the entry handed out for an index outside the list: a static
// member the shared map does not name, so it is read through its address.
extern InventoryUserUIInterfaceEntry InventoryUserUIInterface_INVALID_ENTRY;

// The lambda of this function, written out as the closure the compiler generates (its captures and its call operator), because the checker binds only placeholders.
// It is the lambda of InventoryUserUIInterfaceEntry::ForEachEntryStack over the first lambda of EquipSelectedItem, at namespace
// scope; its call operator is declared only: it runs only inside the declared-only ForEachStack instance.
struct EquipEntryStackVisit
{
    const InventoryUserUIInterfaceEntry* pEntry;
    unsigned int& uiourStackID;
    unsigned int& uiitemStackID;
    const EquipStackVisit& arFunctor;

    BSContainer::ForEachResult operator()(const BGSInventoryItem::Stack& arStack) const;
};

// The lambda of this function, written out as the closure the compiler generates (its captures and its call operator), because the checker binds only placeholders.
// It is the lambda of InventoryUserUIInterfaceEntry::ForEachEntryStack over the second lambda's inner lambda, named as the shared
// map names the game's lambda type for its ForEachStack instance; its call operator is declared only: it runs only inside that
// instance.
struct Lambda
{
    const InventoryUserUIInterfaceEntry* pEntry;
    unsigned int& uiourStackID;
    unsigned int& uiitemStackID;
    const EquipFindStackVisit& arFunctor;

    BSContainer::ForEachResult operator()(const BGSInventoryItem::Stack& arStack) const;
};

// src: PDB 1.10.155 (the instance over the first lambda's closure; its game copy at 0x140ba6a10 has no shared-map name)
inline void InventoryUserUIInterfaceEntry::ForEachEntryStack(const EquipStackVisit& arFunctor) const
{
    const BGSInventoryItem* pitem = BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface->RequestInventoryItem(hInvHandle);
    if (pitem)
    {
        unsigned int uiourStackID = 0;
        unsigned int uiitemStackID = 0;
        const EquipEntryStackVisit stackVisit = { this, uiourStackID, uiitemStackID, arFunctor };
        pitem->ForEachStack(stackVisit);
    }
}

// src: PDB 1.10.155 (the instance over the third lambda's closure; its game copy at 0x140ba69a0 has no shared-map name)
inline void InventoryUserUIInterfaceEntry::ForEachEntryStack(const EquipFindStackVisit& arFunctor) const
{
    const BGSInventoryItem* pitem = BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface->RequestInventoryItem(hInvHandle);
    if (pitem)
    {
        unsigned int uiourStackID = 0;
        unsigned int uiitemStackID = 0;
        const Lambda stackVisit = { this, uiourStackID, uiitemStackID, arFunctor };
        pitem->ForEachStack(stackVisit);
    }
}

// src: PDB 1.10.155 (class, GetEntry with its parameter aEntryIndex, the member template ForEachEntry with its parameter, members; the
// base is one gap)
class InventoryUserUIInterface
{
public:
    InventoryUserUIInterfaceEntry& GetEntry(int aEntryIndex)
    {
        return (!bEntriesInvalid && aEntryIndex >= 0 && static_cast<unsigned int>(aEntryIndex) < StackedEntriesA.size)
                   ? StackedEntriesA[aEntryIndex]
                   : InventoryUserUIInterface_INVALID_ENTRY;
    }

    template <class TForEachFunc>
    void ForEachEntry(const TForEachFunc& arForEachFunc)
    {
        for (BSTArrayIterator<InventoryUserUIInterfaceEntry> iter = StackedEntriesA.begin(), iterEnd = StackedEntriesA.end();
             iter != iterEnd && !bEntriesInvalid; ++iter)
        {
            if (arForEachFunc(*iter) == BSContainer::Stop) break;
        }
    }

protected:
    uint8_t unknown000[0x60];
    BSTArray<InventoryUserUIInterfaceEntry, BSTArrayHeapAllocator> StackedEntriesA;  // 60
    bool bEntriesInvalid;                                                             // 78
    uint8_t unknown079[0x7];
};

// src: PC_PDB_2019 0x140146f40; src: PDB 1.10.155 (class)
class BGSPickupPutdownSounds
{
public:
    static BGSSoundDescriptorForm* GetPickupSound(TESForm* apForm, bool abReturnDefaultIfNone);
};

namespace SendHUDMessage
{
    // src: PC_PDB_2019 0x140ae1e90
    void ShowHUDMessage(const char* apcMessageA, const char* apcSoundA, bool abThrottle, bool abWarning);
}

// src: PC_PDB_2019 0x14372e700
extern SettingT<GameSettingCollection> sCantEquipBrokenItem;

namespace UIUtils
{
    // src: PC_PDB_2019 0x1412be3f0
    void PlayMenuSound(const BGSSoundDescriptorForm* apSoundForm, bool abOverrideToUIOutputModel);
}

namespace PowerArmor
{
    // src: PC_PDB_2019 0x1409cc290
    void HandleItemTransfer(TESObjectREFR& arArmorFurniture, TESBoundObject& arItem, bool abFromContainer,
                            BSTSmartPointer<const ExtraDataList, BSTSmartPointerIntrusiveRefCount> aspItemExtra);
}


// src: PDB 1.10.155 (virtual slots 0 to 2; the size, 0x10)
class SWFToCodeFunctionHandler
{
public:
    virtual ~SWFToCodeFunctionHandler();
    virtual void Call(const Scaleform::GFx::FunctionHandler::Params&);
    virtual void MapCodeObjectFunctions();

    uint8_t unknown008[0x8];
};

// src: PDB 1.10.155 (bases, member, virtual slots 3 to 18)
class IMenu : public SWFToCodeFunctionHandler, public BSInputEventUser
{
public:
    virtual UI_MESSAGE_RESULTS ProcessMessage(UIMessage&);
    virtual void AdvanceMovie(float, unsigned __int64);
    virtual void PreDisplay();
    virtual void PostDisplay();
    virtual bool PassesRenderConditionText(MENU_RENDER_CONTEXT, const BSFixedString&) const;
    virtual void SetIsTopButtonBar(bool);
    virtual void OnMenuStackChanged(const BSFixedString&, bool);
    virtual void OnMenuDisplayStateChanged();
    virtual void OnAddedToMenuStack();
    virtual void OnRemovedFromMenuStack();
    virtual bool CanAdvanceMovie(bool) const;
    virtual bool CanHandleWhenDisabled(const ButtonEvent*);
    virtual bool OnButtonEventRelease(const BSFixedString&);
    virtual bool CacheShaderFXQuadsForRenderer_Impl();
    virtual void TransferCachedShaderFXQuadsForRenderer(const BSFixedString&);
    virtual void SetViewportRect(const NiRect<float>&);

    Scaleform::GFx::Value MenuObj;  // 20
    uint8_t unknown040[0x30];
};

// src: PDB 1.10.155 (base, virtual slot 19; the size, 0xE0)
class GameMenuBase : public IMenu
{
private:
    virtual void unknown098();

public:
    uint8_t unknown070[0x70];
};

// src: PDB 1.10.155 (base, member, the nested struct ModChoiceData, virtual slots 20 to 26; the size, 0x340)
class WorkbenchMenuBase : public GameMenuBase
{
public:
    struct ModChoiceData;

    virtual void OnHideMenu();
    virtual void UpdateMenu();
    virtual void BuildCanceled();
    virtual void BuildConfirmed(bool) = 0;
    virtual bool GetWorkbenchHasInventory() const;
    virtual const ModChoiceData* QCurrentModChoiceData() const;
    virtual void ShowBuildFailureMessage();

    uint8_t unknown0e0[0x218];
    NiPointer<TESObjectREFR> spWorkbenchRef;  // 2f8
    uint8_t unknown300[0x40];
};

// src: PC_PDB_2019 0x140b1b280 (GetSelectedIndex); src: PDB 1.10.155 (base, members, virtual slots 27 to 47; the size, 0x810)
class ExamineMenu : public WorkbenchMenuBase
{
public:
    virtual bool TryCreate();
    virtual EQUIP_TYPE GetInventoryEntryEquipState(const InventoryUserUIInterfaceEntry&) const;
    virtual void ShowCurrent3D();
    virtual TESBoundObject* GetCurrentObj();
    virtual void FindWeaponMods(TESBoundObject*, Scaleform::GFx::Value&);
    virtual void BuildPossibleModList(TESBoundObject*);
    virtual void SwitchMod(int, Scaleform::GFx::Value&);
    virtual void NextItemPart();
    virtual void PreviousItemPart();
    virtual void AttachModToPreview(bool);
    virtual BGSObjectInstanceExtra* GetInitialObjectInstanceExtra();
    virtual BGSObjectInstanceExtra* GetObjectInstanceExtra();
    virtual const ExtraDataList* GetItemExtraDataList();
    virtual void HighlightWeaponPart();
    virtual void ResetHighlight();
    virtual void CreateModdedInventoryItem();
    virtual void RevertToInventoryItem();
    virtual const char* GetCurrentName();
    virtual void RenameCurrent(const char*);
    virtual void UpdateItemCard(bool);
    virtual void UpdateItemList(int);

protected:
    int GetSelectedIndex() const;

public:
    uint8_t unknown340[0x30];
    InventoryUserUIInterface InvInterface;  // 370
    uint8_t unknown3f0[0x98];
    Scaleform::GFx::Value ItemList;  // 488
    uint8_t unknown4a8[0x368];
};

// src: PC_PDB_2019 0x140ba4160, 0x140ba4040; src: PDB 1.10.155 (base; the size, 0x850)
class PowerArmorModMenu : public ExamineMenu
{
protected:
    void AddTemporaryItemsToPlayer();
    void EquipSelectedItem();

public:
    uint8_t unknown810[0x40];
};

// The lambda of this function, written out as the closure the compiler generates (its captures and its call operator), because the checker binds only placeholders.
// The first lambda: it records the selected entry's stack that can be equipped; its call operator is declared only: it runs only
// inside the declared-only ForEachStack instance.
// src: PDB 1.10.155 (the captured local's name)
struct EquipStackVisit
{
    unsigned int& equippableStack;

    BSContainer::ForEachResult operator()(const BGSInventoryItem::Stack& arStack, unsigned int aStackIndex) const;
};

// The lambda of this function, written out as the closure the compiler generates (its captures and its call operator), because the checker binds only placeholders.
// The lambda inside the second lambda: it finds the equipped stack's new index; its call operator is declared only: it runs only
// inside the ForEachStack instance over Lambda.
// src: PDB 1.10.155 (the captured locals' names)
struct EquipFindStackVisit
{
    BSTSmartPointer<const ExtraDataList, BSTSmartPointerIntrusiveRefCount>& spextra;
    unsigned int& newindex;
    unsigned int& curindex;

    BSContainer::ForEachResult operator()(const BGSInventoryItem::Stack& arStack, unsigned int auiStackIndex) const;
};

// The lambda of this function, written out as the closure the compiler generates (its captures and its call operator), because the checker binds only placeholders.
// The second lambda: for each entry of the item list that holds the equipped item, it looks for the equipped stack and counts the
// entries until it is found.
// src: PDB 1.10.155 (the captured locals' names, the parameter)
struct EquipFindEntryVisit
{
    const BGSInventoryItem*& pitem;
    BSTSmartPointer<const ExtraDataList, BSTSmartPointerIntrusiveRefCount>& spextra;
    unsigned int& newindex;
    unsigned int& curindex;

    BSContainer::ForEachResult operator()(const InventoryUserUIInterfaceEntry& arEntry) const
    {
        if (BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface->RequestInventoryItem(arEntry.QInvHandle()) == pitem)
        {
            const EquipFindStackVisit stackVisit = { spextra, newindex, curindex };
            arEntry.ForEachEntryStack(stackVisit);
        }
        ++curindex;
        return newindex == 0xffffffff ? BSContainer::Continue : BSContainer::Stop;
    }
};

void PowerArmorModMenu::EquipSelectedItem()
{
    PlayerCharacter::ScopedInventoryChangeMessageContext scopedMessageContext(true, false);
    const InventoryUserUIInterfaceEntry& rentry = InvInterface.GetEntry(GetSelectedIndex());
    const BGSInventoryItem* pitem = BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface->RequestInventoryItem(rentry.QInvHandle());
    if (pitem)
    {
        unsigned int equippableStack = 0xffffffff;
        const EquipStackVisit stackVisit = { equippableStack };
        rentry.ForEachEntryStack(stackVisit);
        if (equippableStack < 0xffffffff)
        {
            spWorkbenchRef->RemoveTemporaryInventoryItems();
            TESBoundObject* pobject = pitem->pObject;
            TESObjectREFR::RemoveItemData rid(pobject, 1, IRR_STORE_IN_CONTAINER, equippableStack, spWorkbenchRef, 0, 0);
            BSTSmartPointer<const ExtraDataList, BSTSmartPointerIntrusiveRefCount> spextra;
            spextra = pitem->GetStackAt(equippableStack)->spExtra.GetPtr();
            pPlayer_2->RemoveItem(rid);
            PowerArmor::HandleItemTransfer(*spWorkbenchRef, *pobject, false, spextra);
            UIUtils::PlayMenuSound(BGSPickupPutdownSounds::GetPickupSound(pobject, true), true);
            AddTemporaryItemsToPlayer();

            unsigned int newindex = 0xffffffff;
            unsigned int curindex = 0;
            const EquipFindEntryVisit entryVisit = { pitem, spextra, newindex, curindex };
            InvInterface.ForEachEntry(entryVisit);
            UpdateItemList(newindex != 0xffffffff ? newindex : GetSelectedIndex());
            if (newindex != 0xffffffff) ItemList.SetMember("selectedIndex", Scaleform::GFx::Value(static_cast<long>(newindex)));
            ItemList.Invoke("RefreshList");
            MenuObj.Invoke("UpdateButtons");
            CreateModdedInventoryItem();
            HighlightWeaponPart();
        }
        else
        {
            SendHUDMessage::ShowHUDMessage(sCantEquipBrokenItem.uValue.str, 0, true, true);
        }
    }
}
