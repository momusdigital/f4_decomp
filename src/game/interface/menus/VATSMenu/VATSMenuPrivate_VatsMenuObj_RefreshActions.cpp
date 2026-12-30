#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiTransform.h"
#include "BSFixedString.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "BSHandleRefObject.h"
#include "BSSpinLock.h"
#include "BSTEventSink.h"
#include "IAnimationGraphManagerHolder.h"
#include "NiPoint3.h"
#include "NiPoint3A.h"
#include "NiRefObject.h"
#include "OBJ_REFR.h"
#include "MemoryManager.h"
#include "Setting.h"
#include "TESForm.h"
#include <intrin.h>
#include <math.h>
#include <memory>
#include "NiPointer.h"
#include <DirectXMath.h>
#include "shared/BGSEquipIndex.h"
#include "types/ActorCause.h"
#include "types/ApplyColorUpdateEvent.h"

extern const __m128 DirectX_g_XMInfinity;   // infinity in every lane

// Q14: the length of an aligned point's first three lanes, zero when infinite
inline float LengthXM(const NiPoint3A& arPoint)
{
    __m128 v = _mm_load_ps(&arPoint.x);
    __m128 sq = _mm_mul_ps(v, v);
    __m128 yz = _mm_shuffle_ps(sq, sq, _MM_SHUFFLE(1, 2, 1, 2));
    __m128 xy = _mm_add_ss(sq, yz);
    __m128 z = _mm_shuffle_ps(yz, yz, _MM_SHUFFLE(1, 1, 1, 1));
    __m128 sum = _mm_add_ss(xy, z);
    __m128 splat = _mm_shuffle_ps(sum, sum, 0);
    __m128 length = _mm_sqrt_ps(splat);
    return _mm_cvtss_f32(_mm_and_ps(_mm_cmpneq_ps(length, DirectX_g_XMInfinity), length));
}

// src: PC_PDB_2019 0x1400030d0: the engine's global allocation over its memory manager.
inline void* operator new(size_t aSize)
{
    return MemoryManager::Instance().Allocate(aSize, 0, false);
}

// src: PC_PDB_2019 0x140003110: the engine's global release over its memory manager.
inline void operator delete(void* apPtr)
{
    MemoryManager::Instance().Deallocate(apPtr, false);
}

// src: PC_PDB_2019 0x140bdd3e0 (function name, parameter and the locals)
// src: PDB 1.10.155 (class, struct, enumeration, member, method, virtual function and parameter names, the layouts of
// the stand-in types; untouched ranges are gaps named by their offset)

class ActorValueInfo;
class BGSAnimationSequencer;
class BGSDialogueBranch;
class BGSEquipSlot;
class BGSLocation;
class BGSObjectInstance;
class BGSObjectInstanceExtra;
class BGSOutfit;
class BGSScene;
class BSFaceGenNiNode;
class BGSBodyPart;
class BGSInventoryList;
class DialogueResponse;
class MagicCaster;
class MagicTarget;
class NiAVObject;
class TESActorBase;
class TESBoundObject;
class TESPackage;
class TESTopicInfo;
class TargetEntry;
class TrapData;
class TrapEntry;
class VatsEffectTarget;
class ExtraDataList;
class BGSKeyword;
class BGSProjectile;
class BGSBodyPart;
class TESObjectCELL;
class TBO_InstanceData;
class BGSTypedFormValuePair;
template <class T> class BSScrapArray;
template <class T> class BSTArrayIterator;
struct BSFastNavmeshTriLocation;
class BSPathingAvoidNodeArray;
struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
namespace BGSInventoryListEvent
{
    struct Event;
}
enum IO_TASK_PRIORITY
{
};
enum BIPED_OBJECT
{
};
enum RESET_3D_FLAGS
{
};
enum ITEM_REMOVE_REASON
{
};
template <class TObject> struct BSTSmartPointerIntrusiveRefCount;
template <class TObject, template <class> class TRefCount> class BSTSmartPointer;
namespace MagicSystem
{
    enum CastingSource
    {
    };
}

namespace Scaleform
{
    template <class T>
    class Ptr
    {
    public:
        T* operator->() const { return m_pObject; }

        T* m_pObject;
    };

    class MemoryHeap
    {
    public:
        virtual ~MemoryHeap();
        virtual void unknown008();
        virtual void unknown010();
        virtual void unknown018();
        virtual void unknown020();
        virtual void unknown028();
        virtual void unknown030();
        virtual void unknown038();
        virtual void unknown040();
        virtual void unknown048();
        virtual void unknown050();
        virtual void unknown058();
        virtual void Free(void* apData) = 0;
    };

    extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

    struct ArrayDefaultPolicy
    {
        unsigned __int64 Capacity;
    };

    template <class T>
    class ConstructorCPP
    {
    public:
        static void DestructArray(T* apArray, unsigned __int64 auiCount);
    };

    namespace GFx
    {
        // src: PDB 1.10.155 (class Value: the script value, its layout and the members the code uses)
        class Value
        {
        protected:
            enum ValueTypeControl
            {
                VTC_ManagedBit = 0x40,
                VTC_TypeMask = 0x8f
            };

            class ObjectInterface
            {
            public:
                void ObjectRelease(Value* apValue, void* apData);
                bool PushBack(void* apData, const Value& arValue);
                bool SetMember(void* apData, const char* apName, const Value& arValue, bool abDisplayObject);
                bool RemoveElements(void* apData, unsigned int auiIndex, int aiCount);
            };

        public:
            enum ValueType
            {
                VT_Undefined = 0x00,
                VT_Bool = 0x02,
                VT_Int = 0x03,
                VT_UInt = 0x04,
                VT_Number = 0x05,
                VT_String = 0x06,
                VT_Array = 0x09,
                VT_DisplayObject = 0x0a
            };

            Value() : pObjectInterface(0), Type(VT_Undefined) {}
            Value(int aiValue) : pObjectInterface(0), Type(VT_Int) { mValue.IValue = aiValue; }
            Value(unsigned long auiValue) : pObjectInterface(0), Type(VT_UInt) { mValue.UIValue = auiValue; }
            Value(bool abValue) : pObjectInterface(0), Type(VT_Bool) { mValue.BValue = abValue; }
            Value(const char* apString) : pObjectInterface(0), Type(VT_String) { mValue.pString = apString; }

            ~Value()
            {
                if (IsManagedValue()) ReleaseManagedValue();
                Type = VT_Undefined;
            }

            Value& operator=(const Value& arOther)
            {
                if (IsManagedValue()) ReleaseManagedValue();
                pObjectInterface = arOther.pObjectInterface;
                Type = arOther.Type;
                mValue = arOther.mValue;
                DataAux = arOther.DataAux;
                return *this;
            }

            ValueType GetType() const { return ValueType(Type & VTC_TypeMask); }
            bool IsDisplayObject() const { return GetType() == VT_DisplayObject; }

            bool PushBack(const Value& arValue)
            {
                return pObjectInterface->PushBack(mValue.pData, arValue);
            }

            bool SetMember(const char* apName, const Value& arValue)
            {
                return pObjectInterface->SetMember(mValue.pData, apName, arValue, IsDisplayObject());
            }

            bool RemoveElements(unsigned int auiIndex, int aiCount)
            {
                return pObjectInterface->RemoveElements(mValue.pData, auiIndex, aiCount);
            }

            class DisplayInfo
            {
            public:
                uint8_t unknown000[0xd0];
                int EdgeAAMode;              // d0
                unsigned short VarsSet;      // d4
                bool Visible;                // d6
                uint8_t unknown0d7[0x9];

                void SetFlags(unsigned int auiFlags) { VarsSet |= (unsigned short)auiFlags; }
            };

        protected:
            ObjectInterface* pObjectInterface;
            ValueType Type;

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

            ValueUnion mValue;
            unsigned __int64 DataAux;

            bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }

            void ReleaseManagedValue()
            {
                pObjectInterface->ObjectRelease(this, mValue.pData);
                pObjectInterface = 0;
            }
        };

        class String
        {
        public:
            void* pData;
        };

        struct MemberValue
        {
            String Key;     // 00
            Value mValue;   // 08
        };

        class MemberValueSet
        {
        public:
            MemberValue* Data;                 // 00
            unsigned __int64 Size;             // 08
            ArrayDefaultPolicy Policy;         // 10

            ~MemberValueSet()
            {
                ConstructorCPP<MemberValue>::DestructArray(Data, Size);
                if (Data) Scaleform_Memory_pGlobalHeap->Free(Data);
            }
        };

        class Movie
        {
        public:
            // Scaleform::GFx::Movie::CreateObject (src: PDB 1.10.155): the shared map has no name at this address.
            void Scaleform_GFx_Movie_CreateObject(Value* apResult, const char* apName, const Value* apArgs, unsigned int auiArgCount);
            void CreateArray(Value* apArray);
        };
    }

}

namespace BSStringPool
{
    class Entry;
}

// src: PC_PDB_2019 0x141b427e0 (the destructor); src: PDB 1.10.155 (member, the assignment from a C string)
class BSFixedStringCS
{
public:
    BSFixedStringCS();
    BSFixedStringCS(const char* apString);
    ~BSFixedStringCS();

    BSFixedStringCS& operator<<(const char* apString);
    BSFixedStringCS& operator=(const char* apString);

    const char* QString() const;

    BSStringPool::Entry* pData;
};

// src: PC_PDB_2019 0x1401b2e10 (QString); src: PDB 1.10.155 (member)
class BGSLocalizedString
{
public:
    const char* QString() const;

    BSFixedStringCS StringData;  // 00
};

// src: PDB 1.10.155 (the size, 0x18)
struct UsesBSGFXFunctionHandler
{
    uint8_t unknown000[0x18];
};

// src: PDB 1.10.155 (bases, Invoke with its parameters; the size, 0x38)
class BSGFxObject : protected Scaleform::GFx::Value, public UsesBSGFXFunctionHandler
{
public:
    Scaleform::GFx::Value& AsGFxValue() { return *this; }

    bool Invoke(const char* name, Scaleform::GFx::Value* presult, const Scaleform::GFx::Value* pargs, unsigned int nargs);
    bool Invoke(const char* name, Scaleform::GFx::Value* presult);

    // BSGFxObject::GetMember (src: PDB 1.10.155): the shared map has no name at this address.
    bool BSGFxObject_GetMember_Scaleform(const char* apName, Scaleform::GFx::Value* apResult) const;
};

class BSFixedStringCS;

// src: PDB 1.10.155 (base, the virtual destructor; the size, 0x50)
class BSGFxDisplayObject : public BSGFxObject
{
public:
    struct DisplayObjectInit
    {
        Scaleform::GFx::Value::DisplayInfo initDisplayInfo;  // 00
        BSFixedStringCS symbolName;                          // e0
        BSFixedStringCS instanceName;                        // e8
        int depth;                                           // f0
        uint8_t unknown0f4[0x4];
        Scaleform::GFx::MemberValueSet initArgs;             // f8

        DisplayObjectInit();
    };

    virtual ~BSGFxDisplayObject();

    uint8_t unknown040[0x10];
};


// src: PDB 1.10.155 (bases; the size, 0xb0)
class BSGFxShaderFXTarget : public BSGFxDisplayObject, public BSTEventSink<ApplyColorUpdateEvent>
{
public:
    void SetToHUDColor(bool abHUDColor);

    uint8_t unknown058[0x58];
};

// src: PDB 1.10.155 (the virtual destructor; the size, 0x10)
class BSInputEventUser
{
public:
    virtual ~BSInputEventUser();

    uint8_t unknown008[0x8];
};

struct WeaponFiredEvent;
struct TESContainerChangedEvent;

// src: PDB 1.10.155 (member, the constructors, the destructor, the assignment and the conversion)
// src: PDB 1.10.155 (class template, member)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    unsigned int iBits;
};

// src: PDB 1.10.155 (class template, base, the constructors and the assignments)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSUntypedPointerHandle<21, 5>& arHandle) : Handle(arHandle) {}
    BSPointerHandle(const BSPointerHandle& arHandle) : Handle(arHandle) {}
    BSPointerHandle(unsigned int auiBits) { iBits = auiBits; }
    const BSPointerHandle& operator=(const BSUntypedPointerHandle<21, 5>& arHandle)
    {
        iBits = arHandle.iBits;
        return *this;
    }
    const BSPointerHandle& operator=(const BSPointerHandle& arHandle)
    {
        iBits = arHandle.iBits;
        return *this;
    }
    const BSPointerHandle& operator=(unsigned int auiBits)
    {
        iBits = auiBits;
        return *this;
    }
};

class HandleManager;

// src: PC_PDB_2019 0x14000ac90 (GetSmartPointer); src: PDB 1.10.155 (class template, the typedefs)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    typedef T ObjectType;
    typedef BSPointerHandle<T> H;

    static bool GetSmartPointer(const H& aHandle, NiPointer<T>& spSmartPointerOut);
};

// src: PDB 1.10.155 (class template, base, the typedefs)
template <class HandleManagerInterface>
class BSPointerHandleSmartPointer : public NiPointer<typename HandleManagerInterface::ObjectType>
{
public:
    typedef typename HandleManagerInterface::ObjectType ObjectType;
    typedef typename HandleManagerInterface::H H;
};

// src: PDB 1.10.155 (class template, member, the destructor, the comparison, the dereference and the increment)
template <class T>
class BSTArrayConstIterator
{
    template <class TElement, class TArrayAllocator>
    friend class BSTArray;

public:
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

// src: PDB 1.10.155 (class template, member, the destructor, the comparison, the dereference and the increment)
template <class T>
class BSTArrayIterator
{
    template <class TElement, class TArrayAllocator>
    friend class BSTArray;

public:
    ~BSTArrayIterator() {}

    bool operator!=(const BSTArrayIterator& arOther) const { return pCurrent != arOther.pCurrent; }
    T& operator*() const { return *pCurrent; }
    BSTArrayIterator& operator++()
    {
        ++pCurrent;
        return *this;
    }

protected:
    BSTArrayIterator(T* apItem) : pCurrent(apItem) {}

    T* pCurrent;
};

// src: PDB 1.10.155 (class template, member, QSize, operator[], begin, end, the constructor, the destructor and Clear
// with its parameter)
template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    BSTArray() {}
    ~BSTArray() { Clear(true); }

    unsigned int QSize() const { return size; }

    T& operator[](unsigned int auiIndex) { return static_cast<T*>(this->QBuffer())[auiIndex]; }
    const T& operator[](unsigned int auiIndex) const { return this->QBuffer()[auiIndex]; }

    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(size == 0 ? 0 : this->QBuffer()); }
    BSTArrayIterator<T> end()
    {
        return BSTArrayIterator<T>(size == 0 ? 0 : this->QBuffer() + size);
    }

    BSTArrayConstIterator<T> begin() const
    {
        return BSTArrayConstIterator<T>(size == 0 ? 0 : this->QBuffer());
    }
    BSTArrayConstIterator<T> end() const
    {
        return BSTArrayConstIterator<T>(size == 0 ? 0 : this->QBuffer() + size);
    }

    // Q14: our search helper, the index of the first equal item or 0xffffffff
    template <class TItem>
    unsigned int Find(const TItem& arItem)
    {
        unsigned int uiFound = 0xffffffff;
        unsigned int uiSize = size;
        unsigned int uiIndex = 0;
        if (uiSize != 0)
        {
            T* pItem = static_cast<T*>(this->QBuffer());
            do
            {
                if (uiFound != 0xffffffff) break;
                if (*pItem == arItem) uiFound = uiIndex;
                ++uiIndex;
                ++pItem;
            } while (uiIndex < uiSize);
        }
        return uiFound;
    }

    unsigned int AddUninitialized()
    {
        return BSTArrayBase::AddUninitialized(BSTArrayAllocatorFunctor<TAllocator>(this), this->QAllocSize(), sizeof(T));
    }

    template <class TItem>
    unsigned int Add(TItem&& arItem)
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

// src: PDB 1.10.155 (class template, the base, the constructor with its parameter)
template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
public:
    BSScrapArray(unsigned int auiCount)
    {
        BSTArrayBase::InitialReserve(BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(this), auiCount, sizeof(T));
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

// src: PDB 1.10.155 (the buffer union, the constructor, QAllocSize, QBuffer and Deallocate)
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

// src: PDB 1.10.155 (the base, the default constructor)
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

    static void Release(T* apPtr);
};

template <class T>
void BSTSmartPointerIntrusiveRefCount<T>::Release(T* apPtr)
{
    if (apPtr && apPtr->DecRef() == 0) delete apPtr;
}

// src: PC_PDB_2019 0x140ba7c70 (the assignment of a pointer); src: PDB 1.10.155 (member, the constructors, the destructor)
template <class T, template <class> class RefCountPolicy>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(T* apPtr) : pPtr(apPtr) { RefCountPolicy<T>::Acquire(apPtr); }  // Q14: our constructor from a pointer
    BSTSmartPointer(const BSTSmartPointer& arspOther) : pPtr(arspOther.pPtr) { RefCountPolicy<T>::Acquire(arspOther.pPtr); }
    ~BSTSmartPointer() { RefCountPolicy<T>::Release(pPtr); }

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

    T* operator->() const { return pPtr; }
    operator T*() const { return pPtr; }

    T* pPtr;
};


// src: PDB 1.10.155 (base, member; the size, 0x120)
class NiAVObject : public NiRefObject
{
public:
    uint8_t unknown010[0x60];
    NiTransform m_kWorld;  // 70
    uint8_t unknown0b0[0x70];
};

// src: PC_PDB_2019 0x1401a5f80; src: PDB 1.10.155 (members, the nested stack data class)
class BGSInventoryItem
{
public:
    class Stack;

    TESBoundObject* pObject;
    uint8_t unknown008[0x8];
};

// src: PDB 1.10.155 (the virtual destructor, HasKeyword and CollectAllKeywords in their slots; the size, 0x8)
class IKeywordFormBase
{
public:
    virtual ~IKeywordFormBase();
    virtual bool HasKeyword(const BGSKeyword* apKeyword, const TBO_InstanceData* apData) const = 0;
    virtual void CollectAllKeywords(BSScrapArray<BGSKeyword const*>& arKeywords, const TBO_InstanceData* apData) const = 0;
};

// src: PDB 1.10.155 (class, the virtual functions up to GetBaseActorValue in the PDB's order)
class ActorValueOwner
{
public:
    virtual ~ActorValueOwner();
    virtual float GetActorValue(const ActorValueInfo&) const;
    virtual float GetPermanentActorValue(const ActorValueInfo&) const;
    virtual float GetBaseActorValue(const ActorValueInfo&) const;

    __forceinline float GetForcedHealthPercent(float afTotalPredictionDamage) const;
};

// src: PDB 1.10.155 (class, the first eight bases, the destructor, GetBaseActorValue and the new virtual functions up to
// Is3rdPersonVisible in the PDB's order; the size, 0x110)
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
    virtual void AddObjecttoContainer(TESBoundObject*, BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount>, int, TESObjectREFR*, ITEM_REMOVE_REASON);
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

    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetHandle();
    const char* GetDisplayFullName();

    virtual bool HasKeyword(const BGSKeyword* apKeyword, const TBO_InstanceData* apData) const;

protected:
    virtual ~TESObjectREFR();

public:
    uint8_t unknown060[0x58];
    TESObjectCELL* pParentCell;  // b8
    OBJ_REFR data;               // c0
    uint8_t unknown0f0[0x8];
    BGSInventoryList* pInventoryList;  // f8
    uint8_t unknown100[0x10];
};

// src: PC_PDB_2019 0x14006b1f0 (QInstance); src: PDB 1.10.155 (class template, QInstance)
template <class TSingleton>
class BSTSingletonImplicit
{
public:
    static TSingleton& QInstance();
};

// src: PDB 1.10.155 (base, the members used; the size, 0x478)
class ActorValue : public BSTSingletonImplicit<ActorValue>
{
public:
    enum AVType
    {
        CONDITION = 5
    };

    uint8_t unknown000[0xd8];
    ActorValueInfo* pHEALTH;  // d8
    uint8_t unknown0e0[0x398];
};

// src: PDB 1.10.155 (base, member at 0x170; the size, 0x190)
class ActorValueInfo : public TESForm
{
public:
    uint8_t unknown020[0x150];
    ActorValue::AVType eAVType;  // 170
};

class BGSPerk;

namespace BGSBodyPartDefs
{
    // src: PDB 1.10.155 (enumeration LIMB_ENUM, the enumerators compared with)
    enum LIMB_ENUM
    {
        LIMB_TORSO = 0,
        LIMB_HEAD_1 = 1,
        LIMB_HEAD_2 = 5
    };
}

// src: PDB 1.10.155 (members, the nested PART_DATA with its members, GetPartType; the size, 0x150)
class BGSBodyPart
{
public:
    struct PART_DATA
    {
        uint8_t unknown000[0x80];
        ActorValueInfo* pActorValue;  // 80
        uint8_t unknown0088[0xc];
        unsigned char cFlags;         // 94
        unsigned char cType;          // 95
        uint8_t unknown0096[0x12];
    };

    BGSBodyPartDefs::LIMB_ENUM GetPartType() const { return BGSBodyPartDefs::LIMB_ENUM(Data.cType); }

    BSFixedString NodeName;                          // 00
    BSFixedString TargetName;                        // 08
    BSFixedString HitReactionVariablePrefix;         // 10
    uint8_t unknown018[0x28];
    BGSLocalizedString PartName;                     // 40
    uint8_t unknown048[0x38];
    PART_DATA Data;                                  // 80
    uint8_t unknown128[0x28];
};

// src: PDB 1.10.155 (base, member; the size, 0x68)
class TESBoundObject : public TESForm
{
public:
    uint8_t unknown020[0x48];
};

// src: PDB 1.10.155 (base, cCellState; the size, 0x170)
class TESObjectCELL : public TESForm
{
public:
    uint8_t unknown020[0x24];
    unsigned char cCellState;  // 44
};

// src: PDB 1.10.155 (base, the virtual destructor; the size, 0x10)
class TBO_InstanceData : public BSIntrusiveRefCounted
{
public:
    virtual ~TBO_InstanceData();
};


class TESAmmo;

// src: PDB 1.10.155 (base, the nested InstanceData with its members, WeaponData and GetProjectile; the size, 0x2d0)
class TESObjectWEAP : public TESBoundObject
{
public:
    struct InstanceData : public TBO_InstanceData
    {
        uint8_t unknown010[0x58];
        TESAmmo* pAmmo;  // 68
        uint8_t unknown070[0xc8];
    };

    BGSProjectile* GetProjectile(const TESAmmo* apAmmo, const InstanceData* apInstanceData) const;

    uint8_t unknown068[0x130];
    InstanceData WeaponData;  // 198
};

// src: PDB 1.10.155 (member, the copy constructor)
class BGSObjectInstance
{
public:
    BGSObjectInstance(const BGSObjectInstance& arOther);

    TESForm* pObject;  // 00
    BSTSmartPointer<TBO_InstanceData, BSTSmartPointerIntrusiveRefCount> spInstanceData;  // 08
};

// src: PDB 1.10.155 (class template, base, QObject and QInstanceData)
template <class T>
class BGSObjectInstanceT : public BGSObjectInstance
{
public:
    T* QObject() const { return static_cast<T*>(pObject); }
    const typename T::InstanceData* QInstanceData() const
    {
        return (static_cast<const TBO_InstanceData*>(spInstanceData.pPtr));
    }
};

// src: PDB 1.10.155 (members; the size, 0x90)
struct BGSProjectileData
{
    unsigned int iFlags;   // 00
    float fGravity;        // 04
    float fSpeed;          // 08
    float fRange;          // 0c
    uint8_t unknown010[0x80];
};

// src: PDB 1.10.155 (base, member; the size, 0x150)
class BGSProjectile : public TESBoundObject
{
public:
    uint8_t unknown068[0x58];
    BGSProjectileData Data;  // c0
};

// src: PDB 1.10.155 (base, the members used, GetLocationOnActor, GetCurrentWeapon and GetUnarmedWeapon; the size, 0x490)
class Actor : public TESObjectREFR
{
public:
    const NiPoint3& GetLocationOnActor() const;
    BGSObjectInstanceT<TESObjectWEAP> GetCurrentWeapon(BGSEquipIndex aEquipIndex) const;
    BGSObjectInstanceT<TESObjectWEAP> GetUnarmedWeapon() const;
    float GetActorValuePercentage(const ActorValueInfo& arActorValue) const;
    unsigned char GetPerkRank(const BGSPerk* apPerk);
    bool GetHostileToActor(Actor* apActor);
    unsigned short GetLevel() const;
    unsigned int GetCurrentAmmoCount(BGSEquipIndex aEquipIndex) const;

    uint8_t unknown110[0x380];
};

// src: PDB 1.10.155 (base, LastKnownGoodNavmeshPosition; the size, 0xe10)
class PlayerCharacter : public Actor
{
public:
    uint8_t unknown490[0x280];
    NiPoint3A LastKnownGoodNavmeshPosition;  // 710
};

// a .data global with no name in the shared map: the player (pPlayer, src: PDB 1.10.155)
extern NiPointer<PlayerCharacter> pPlayer_2;
// the equip index in the .data at BGSEquipIndex_DEFAULT (src: PDB 1.10.155 for BGSEquipIndex)
extern BGSEquipIndex BGSEquipIndex_DEFAULT;
// the keyword in the .data at VATSRestrictedTarget_DO_pForm (src: PDB 1.10.155 for BGSKeyword)
extern BGSKeyword* VATSRestrictedTarget_DO_pForm;
// .data floats with no name in the shared map (2.0, 100.0 and 1.5 in the executable)
extern float fVATSPartChanceUpdateSec_uValue_str;
// .rdata floats with no name in the shared map (the largest float, 100000000.0, 1.0, -1.0 and 0.01 in the executable)
extern const float real_7f7fffff;

// src: PC_PDB_2019 0x142488da0, 0x1424891c0, 0x1424891f0 (the constructor, the destructor and the assignment); src: PDB
// 1.10.155 (member; the size, 0x30)
class BSPathingLocation
{
public:
    BSPathingLocation();
    ~BSPathingLocation();
    BSPathingLocation& operator=(const BSPathingLocation& arOther);

    uint8_t unknown000[0x30];
};

// src: PC_PDB_2019 0x140768700, 0x140768570 (MakePathingLocation; the pathing singleton's instance pointer is read through
// its placeholder, src: PDB 1.10.155)
class Pathing
{
public:
    BSPathingLocation MakePathingLocation(const NiPoint3& arLocation, TESObjectREFR* apRef);
    BSPathingLocation MakePathingLocation(const Actor* apActor);
};


// src: PC_PDB_2019 0x14248d2e0 (ComputeApproximatePathingDistance; the pathing singleton's instance pointer is read
// through its placeholder, src: PDB 1.10.155)
class BSPathing
{
public:
    bool ComputeApproximatePathingDistance(BSPathingLocation& aFrom, BSPathingLocation& aTo,
                                           BSPathingAvoidNodeArray* apAvoid, float* pfDistance,
                                           BSScrapArray<BSFastNavmeshTriLocation>* apTriLocations);
};


// src: PC_PDB_2019 0x140fe03a0
class VATSCommand;

class VATS
{
public:
    static bool IsValidGoalLocation(const TESObjectREFR* apRef, float& afNavmeshZ);
    static float PredictCommandDamage(BSTSmartPointer<VATSCommand, BSTSmartPointerIntrusiveRefCount>& arspCommand);
};

// src: PC_PDB_2019 0x140660e70
class CombatFormulas
{
public:
    static float GetVATSChanceToHit(TESObjectREFR& arRef, BGSObjectInstanceT<TESObjectWEAP> aWeapon,
                                    const BGSBodyPart* apPart, float afMinVisibility);
};

// src: PC_PDB_2019 0x141b12ec0
namespace BSRandom
{
    float Float0To1();
}

// src: PC_PDB_2019 0x140560d00 (HandleEntryPoint); src: PDB 1.10.155 (class, the nested enumeration, the enumerators used)
class BGSEntryPoint
{
public:
    enum ENTRY_POINT
    {
        MOD_VATS_PENETRATION_MIN_VISIBILITY = 0x69,
        MOD_VATS_CONCENTRATED_FIRE_BONUS = 0x6d,
        MOD_VATS_HOLD_STEADY_BONUS = 0x6f,
        MOD_VATS_CONCENTRATED_FIRE_DAMAGE_MULT = 0x87,
        MOD_VATS_GUNFU_2ND_TARGET_DMG_MULT = 0x94,
        MOD_VATS_GUNFU_3RD_TARGET_DMG_MULT = 0x95,
        MOD_VATS_GUNFU_4TH_PLUS_DMG_MULT = 0x96,
        SET_VATS_GUNFU_NUM_TARGETS_FOR_CRITS = 0x72
    };

    static bool HandleEntryPoint(ENTRY_POINT aePoint, Actor* apActor, ...);
};

// src: PDB 1.10.155 (enumeration Action; the class, IsAttackAction)
class ActionPoints
{
public:
    enum Action
    {
        ACTION_ATTACK_ONE_HAND_MELEE = 1,
        ACTION_ATTACK_RANGED = 4
    };

    // ActionPoints::IsAttackAction (src: PDB 1.10.155): the shared map has no name at this address.
    static bool IsAttackAction(Action aeAction);
};

// src: PC_PDB_2019 0x140811690 (FindSceneCharacters; the manager singleton's instance pointer is read through its
// placeholder, src: PDB 1.10.155)
class BGSSynchronizedAnimationManager
{
public:
    bool FindSceneCharacters(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > aHandle,
                             BSScrapArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > >& arSceneCharacters) const;
};


// src: PDB 1.10.155 (enumeration MEM_CONTEXT, the enumerator the code sets)
enum MEM_CONTEXT
{
    MC_UI_SYSTEM = 0x42
};

// src: PDB 1.10.155 (member, the constructor, the destructor, Enter, Leave and their parameters): the thread memory
// context (the shared header Setting.h thread-local etMemContextS) is set for the scope and the old one put back at its
// end; the other arguments do not change the code
class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT memContext, bool overridable, const char* apFile, int aiLine)
    {
        Enter(memContext, overridable, apFile, aiLine);
    }
    ~AutoMemContext() { Leave(); }

    void Enter(MEM_CONTEXT memContext, bool, const char*, int)
    {
        iOldMemContext = static_cast<MEM_CONTEXT>(etMemContextS);
        etMemContextS = memContext;
    }
    void Leave() { etMemContextS = iOldMemContext; }

    MEM_CONTEXT iOldMemContext;
};

class HitData
{
public:
    void InitializeHitData(const BSTSmartPointer<VATSCommand, BSTSmartPointerIntrusiveRefCount>& arspCommand);
    void ClearVATSCommand();

    uint8_t unknown000[0x78];
    BSTSmartPointer<VATSCommand, BSTSmartPointerIntrusiveRefCount> spVATSCommand;  // 78
    uint8_t unknown080[0x44];
    unsigned int uiFlags;  // c4
    uint8_t unknown0c8[0x18];
};

// src: PDB 1.10.155 (base, members, the destructor, DecRef; the size, 0x130)
class VATSCommand : public BSIntrusiveRefCounted
{
public:
    ~VATSCommand();

    unsigned int DecRef()
    {
        if (uiRefCount == 2 && hitData.spVATSCommand.pPtr == this) hitData.ClearVATSCommand();
        return _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount));
    }

    uint8_t unknown004[0xc];
    NiPointer<NiAVObject> spAimAtObj;  // 10 (hTarget and eLimb are the skipped bytes at 08 and 0c)
    uint8_t unknown018[0x8];
    HitData hitData;  // 20
    uint8_t unknown100[0x21];
    bool bStranger : 1;                 // 121 bit 0
    bool bParalyzingPalm : 1;           // 121 bit 1
    bool bLeftHandCast : 1;             // 121 bit 2
    bool bExecuteAction : 1;            // 121 bit 3
    bool bActionExecuteSuccess : 1;     // 121 bit 4
    bool bNextShotCausesCritical : 1;   // 121 bit 5
    bool bSpendCriticalCharge : 1;      // 121 bit 6
    bool bAttackChanceHit : 1;          // 121 bit 7
    uint8_t unknown122[0xe];
};

// src: PDB 1.10.155 (the member used, the constructors: a value event over a float); the size, 0x8
class VATSForcedEnemyHealthPercentEvent
{
public:
    float fPercent;     // 00
    bool bHasValue;     // 04

    VATSForcedEnemyHealthPercentEvent() : bHasValue(false) {}
    VATSForcedEnemyHealthPercentEvent(float afPercent) : fPercent(afPercent), bHasValue(false)
    {
        bHasValue = true;
    }
};

// src: PDB 1.10.155 (class template, members First and Second)
template <class TFirst, class TSecond>
struct BSTTuple
{
    BSTTuple() : First(), Second() {}
    BSTTuple(const TFirst& arFirst, const TSecond& arSecond) : First(arFirst), Second(arSecond) {}

    bool operator==(const BSTTuple& arOther) const { return First == arOther.First && Second == arOther.Second; }  // Q14: our comparison

    TFirst First;    // 00
    TSecond Second;  // 04
};

// src: PDB 1.10.155 (class template, members, Notify; the size, 0x58)
template <class TEvent>
class BSTEventSource
{
public:
    void Notify(const TEvent& arEvent);

    BSSpinLock mLock;                                                               // 00
    BSTArray<BSTEventSink<TEvent>*, BSTArrayHeapAllocator> pSinksA;                 // 08
    BSTArray<BSTEventSink<TEvent>*, BSTArrayHeapAllocator> pPendingRegistersA;      // 20
    BSTArray<BSTEventSink<TEvent>*, BSTArrayHeapAllocator> pPendingUnregistersA;    // 38
    unsigned char cNotifying;                                                       // 50
    uint8_t unknown051[0x7];
};

class VATSCommandTargetEvent
{
public:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > handle;  // 00
    bool bHasValue;                                                          // 04

    VATSCommandTargetEvent() : bHasValue(false) {}
    VATSCommandTargetEvent(const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& arValue) : bHasValue(false)
    {
        handle = arValue;
        bHasValue = true;
    }
};

// src: PDB 1.10.155 (class, the nested KillSDMEventSource and EventSource, member EventSourceSDMKiller; the size, 0x68)
class BSTGlobalEvent
{
public:
    struct KillSDMEvent
    {
    };

    class KillSDMEventSource : public BSTEventSource<KillSDMEvent>
    {
    };

    uint8_t unknown000[0x10];
    KillSDMEventSource EventSourceSDMKiller;  // 10

    template <class TObject>
    struct BSTSingletonSDMOpStaticBuffer
    {
    };

    template <class TSingleton, template <class> class TOperations>
    struct BSTSingletonSDM
    {
        uint8_t unknown000[0x8];
    };

    template <class TEvent>
    class EventSource : public BSTEventSink<KillSDMEvent>,
                        public BSTSingletonSDM<EventSource<TEvent>, BSTSingletonSDMOpStaticBuffer>,
                        public BSTEventSource<TEvent>
    {
    public:
        EventSource(KillSDMEventSource* apKiller);
    };
};

extern BSTGlobalEvent* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
extern BSTGlobalEvent::EventSource<VATSCommandTargetEvent>* BSTSingletonSDMBase_pinstanceS_EventSource_VATSCommandTargetEvent;
extern BSTGlobalEvent::EventSource<VATSCommandTargetEvent> BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_VATSCommandTargetEvent;
extern BSTGlobalEvent::EventSource<VATSForcedEnemyHealthPercentEvent>* BSTSingletonSDMBase_pinstanceS_EventSource_VATSForcedEnemyHealthPercentEvent;
extern BSTGlobalEvent::EventSource<VATSForcedEnemyHealthPercentEvent> BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_VATSForcedEnemyHealthPercentEvent;

namespace VATSCamera
{
    // src: PDB 1.10.155 (members; the size, 0x40)
    struct StateOutput
    {
        uint8_t unknown000[0x30];
        NiPoint3 Translation;  // 30
        float fFOV;            // 3c
    };

    struct LookAtCameraState
    {
        // src: PC_PDB_2019 0x14083eea0, 0x14083ef00 (the constructor and the destructor); src: PDB 1.10.155 (members; the size, 0x18)
        struct Data
        {
            Data(const NiPointer<TESObjectREFR>& aspREFRTarget, const StateOutput& arState);
            ~Data();

            NiPointer<TESObjectREFR> spREFRTarget;    // 00
            NiPointer<NiAVObject> spObjectTarget;     // 08
            const StateOutput& State;                 // 10
        };
    };

    // src: PDB 1.10.155 (class Camera, ActivateState; the size, 0xc0)
    class Camera
    {
    public:
        template <class TState, class TData>
        void ActivateState(const TData& arData, float afBlend);

        uint8_t unknown000[0xc0];
    };
}

// src: PC_PDB_2019 0x140be28b0 (SetAlpha)
class BSGFxDisplayObjectScopedUpdate
{
public:
    template <class TArray>
    static void SetAlpha(TArray& arArray, float afAlpha);
};

namespace UIUtils
{
    // src: PC_PDB_2019 0x1412be320
    void PlayMenuSound(const char* apSoundName);
}

struct ResistanceVisit;

namespace InventoryUserUIUtils
{
    // src: PC_PDB_2019 0x140af0400
    unsigned int GetNumResistances();

    // InventoryUserUIUtils::ForEachResistance over the closure of SelectTarget's lambda (src: PDB 1.10.155): the one
    // instance this unit calls; the shared map has no name for it.
    void InventoryUserUIUtils_ForEachResistance_lambda_dee02a39(const ResistanceVisit& arFunctor);
}

// The lambda of this function, written out as the closure the compiler generates (its captures and its call operator), because the checker binds only placeholders.
struct ResistanceVisit
{
    BSScrapArray<unsigned int>& rresistanceOrderToType;
    BSScrapArray<BSTTuple<float, bool> >& rresistances;
    Actor*& rptargetActor;

    void operator()() const;
};

namespace VATSMenuPrivate
{
    // src: PDB 1.10.155 (enumeration MenuStateIndex, the enumerator compared with)
    enum MenuStateIndex
    {
        STATE_FREE_LOOK = 4,
        STATE_PLAYBACK = 5
    };

    // src: PDB 1.10.155 (members, ProcessOcclusionQueries; the size, 0x38)
    struct PartInfo
    {
        const BGSBodyPart* pPart;                                                                                      // 00
        NiPointer<NiAVObject> spPartObj;                                                                               // 08
        BSTSmartPointer<VatsEffectTarget, BSTSmartPointerIntrusiveRefCount> spVatsEffectTarget;                       // 10
        unsigned int OcclusionResults[2];                                                                              // 18
        uint8_t unknown020[0x8];
        float fPercentVisible;                                                                                         // 28
        float fChanceToHit;                                                                                            // 2c
        float fChanceToHitMod;                                                                                         // 30
        bool bChanceUIDirty;                                                                                           // 34
        bool bRaycastSuccess;                                                                                          // 35

        bool ProcessOcclusionQueries();
    };

    // src: PDB 1.10.155 (members; the size, 0x38)
    struct ActionInfo
    {
        NiPointer<TESObjectREFR> spTarget;  // 00
        const BGSBodyPart* pPart;           // 08
        NiPointer<NiAVObject> spAimObj;     // 10
        ActionPoints::Action eAction;       // 18
        unsigned int uiNumRoundsToFire;     // 1c
        unsigned int uiLoadedAmmoCount;     // 20
        float fActionPointCost;             // 24
        float fChanceToHit;                 // 28
        float fDamageMult;                  // 2c
        bool bAttackSuccess;                // 30
        bool bCritical;                     // 31
        uint8_t unknown032[0x6];

        // Q14: our constructor for a new attack on a part; the success roll's result is not kept
        ActionInfo(ActionPoints::Action aeAction, const NiPointer<TESObjectREFR>& aspTarget, const PartInfo& arPart, unsigned int auiNumRoundsToFire, unsigned int auiLoadedAmmoCount)
            : spTarget(aspTarget), pPart(arPart.pPart), spAimObj(arPart.spPartObj), eAction(aeAction),
              uiNumRoundsToFire(auiNumRoundsToFire), uiLoadedAmmoCount(auiLoadedAmmoCount), fActionPointCost(0.0f),
              fChanceToHit(arPart.fChanceToHit)
        {
            if (fChanceToHit > 0.0f) BSRandom::Float0To1();
            bAttackSuccess = true;
        }
    };
}

namespace VATSMenuPrivate
{
    // src: PC_PDB_2019 0x140bd5bf0, 0x140bd5720
    __declspec(noalias) void SetVATSCommandValues(VATSCommand& arCommand, const ActionInfo& arAction);
    unsigned int GetNumVATSRoundsToFire(BGSObjectInstanceT<TESObjectWEAP> aWeapon);

    // src: PDB 1.10.155 (members; the size, 0x8)
    struct TargetHeading
    {
        unsigned int uiTargetIndex;  // 00
        float fHeadingOffset;        // 04
    };

    // src: PDB 1.10.155 (bases, spMovie, Camera, SavedCameraState, TargetsByHeadingA, FXPartsA, TargetBodyPartsA,
    // QueuedActions, the heading and selected indices, eStateIndex, ResistancesInstance and
    // ResistanceBracketsInstance, GetCurrentTarget, SelectTarget, SelectPart, RefreshActions and PreDisplay; the
    // size, 0x15e0)
    class VatsMenuObj : public BSGFxShaderFXTarget, public BSInputEventUser, public BSTEventSink<WeaponFiredEvent>,
        public BSTEventSink<TESContainerChangedEvent>
    {
    public:
        class FXPartInfo : public BSGFxShaderFXTarget
        {
        public:
            // src: PDB 1.10.155 (base, members, the constructor; the size, 0x120)
            struct PartInfoInit : public BSGFxDisplayObject::DisplayObjectInit
            {
                BSFixedString pName;       // 110
                float fHealth;             // 118
                bool bOffsetPosition;      // 11c

                PartInfoInit() : fHealth(0.0f), bOffsetPosition(false)
                {
                    symbolName << "PartInfo";
                    initDisplayInfo.SetFlags(0x40);
                    initDisplayInfo.Visible = false;
                }
            };

            FXPartInfo(BSGFxDisplayObject& arDisplayObject, const PartInfoInit& arInit);
            void SetSelected(bool abSelected);

            BSGFxShaderFXTarget TintedContainer;          // b0
            BSGFxShaderFXTarget TargetBracketsInstance;   // 160
            bool bSelected;                               // 210
            uint8_t unknown211[0x7];
        };

        void PreDisplay();
        void SelectPart(unsigned int auiPartIndex);

    private:
        __declspec(noalias) bool GetCurrentTarget(NiPointer<TESObjectREFR>& aspTarget);
        void CollectTargetableParts();
        void SelectTarget(unsigned int auiTargetIndex);
        void RefreshActions(bool abAddAttack);
        __forceinline BGSObjectInstanceT<TESObjectWEAP> GetCurrentWeaponAndPart(const PartInfo*& rpOutPart)
        {
            BGSObjectInstanceT<TESObjectWEAP> kWeap = pPlayer_2->GetCurrentWeapon(BGSEquipIndex_DEFAULT);
            rpOutPart = &TargetBodyPartsA[uiSelectedPartIndex];
            return kWeap;
        }
        void RefreshActionPointMeter();

    public:
        Scaleform::Ptr<Scaleform::GFx::Movie> spMovie;  // d0
        uint8_t unknown0d8[0x48];
        VATSCamera::Camera Camera;                      // 120
        VATSCamera::StateOutput SavedCameraState;       // 1e0
        BSTArray<NiPointer<TESObjectREFR>, BSTArrayHeapAllocator> TargetsA;              // 220
        BSTArray<TargetHeading, BSTArrayHeapAllocator> TargetsByHeadingA;                // 238
        uint8_t unknown250[0x30];
        BSTSmallArray<std::unique_ptr<FXPartInfo, std::default_delete<FXPartInfo> >, 16> FXPartsA;  // 280
        BSTSmallArray<PartInfo, 16> TargetBodyPartsA;                                                // 310
        BSTSmallArray<BSTSmallArray<ActionInfo, 3>, 16> QueuedActions;                               // 6a0
        unsigned int uiHeadingTargetIndex;                                                           // 1230
        unsigned int uiSelectedPartIndex;                                                            // 1234
        MenuStateIndex eStateIndex;                                                                  // 1238
        uint8_t unknown123c[0xc];
        BSGFxShaderFXTarget ResistancesInstance;        // 1248
        BSGFxShaderFXTarget ResistanceBracketsInstance; // 12f8
        uint8_t unknown13a8[0x168];
        BSTSmartPointer<VATSCommand, BSTSmartPointerIntrusiveRefCount> spPredictionCommand;  // 1510
        uint8_t unknown1518[0x94];
        float fPartChanceUpdateTimer;  // 15ac
        uint8_t unknown15b0[0x4];
        float fTargetSelectTimer;  // 15b4
        uint8_t unknown15b8[0x4];
        float MeleeMaxStraightLineDist;        // 15bc
        float MeleeMaxValidDistance;           // 15c0
        float MeleeMinDistToApplyDmgBonus;     // 15c4
        float MeleeDmgMultAtMaxDist;           // 15c8
        uint8_t unknown15cc[0x3];
        bool bMeleeAttacking;  // 15cf
        uint8_t unknown15d0[0x10];
    };
}

// src: PC_PDB_2019 0x140bdd3e0

__forceinline float ActorValueOwner::GetForcedHealthPercent(float afTotalPredictionDamage) const
{
    ActorValueInfo* pPermanentHealthInfo = BSTSingletonImplicit<ActorValue>::QInstance().pHEALTH;
    ActorValueInfo* pCurrentHealthInfo = BSTSingletonImplicit<ActorValue>::QInstance().pHEALTH;
    float fpermanentHealth = GetPermanentActorValue(*pPermanentHealthInfo);
    float fcurrentHealth = GetActorValue(*pCurrentHealthInfo);
    float fmaxHealth = fcurrentHealth > fpermanentHealth ? fcurrentHealth : fpermanentHealth;
    ActorValueInfo* pHealthInfo = BSTSingletonImplicit<ActorValue>::QInstance().pHEALTH;
    float fhealth = GetActorValue(*pHealthInfo);
    if (fhealth <= 0.0f) fhealth = 0.0f;
    fhealth -= afTotalPredictionDamage;
    if (fhealth <= 0.0f) fhealth = 0.0f;
    float fhealthRatio = fhealth / fmaxHealth;
    float fforcedHealthPercent = fhealthRatio > 1.0f ? 1.0f : (fhealthRatio < 0.0f ? 0.0f : fhealthRatio);
    return fforcedHealthPercent * 100.0f;
}

void VATSMenuPrivate::VatsMenuObj::RefreshActions(bool abAddAttack)
{
    AutoMemContext memContext(MC_UI_SYSTEM, false, __FILE__, __LINE__);
    NiPointer<TESObjectREFR> spcurrentTarget;
    Scaleform::GFx::Value queuedParts;
    spMovie->CreateArray(&queuedParts);
    float ftotalPredictionDamage = 0.0f;

    if (GetCurrentTarget(spcurrentTarget))
    {
        float fconcentratedFireDamageMult = 1.0f;
        float fgunFuDamageMults[4] = { 1.0f, 1.0f, 1.0f, 1.0f };
        unsigned int igunFuNumTargetsForCriticals = 0xffffffff;
        BGSObjectInstanceT<TESObjectWEAP> weapon = pPlayer_2->GetCurrentWeapon(BGSEquipIndex_DEFAULT);
        if (!bMeleeAttacking && weapon.QObject())
        {
            BGSEntryPoint::HandleEntryPoint(BGSEntryPoint::MOD_VATS_CONCENTRATED_FIRE_DAMAGE_MULT, pPlayer_2,
                                            &fconcentratedFireDamageMult);
            BGSEntryPoint::HandleEntryPoint(BGSEntryPoint::MOD_VATS_GUNFU_2ND_TARGET_DMG_MULT, pPlayer_2, &weapon,
                                            &fgunFuDamageMults[1]);
            BGSEntryPoint::HandleEntryPoint(BGSEntryPoint::MOD_VATS_GUNFU_3RD_TARGET_DMG_MULT, pPlayer_2, &weapon,
                                            &fgunFuDamageMults[2]);
            BGSEntryPoint::HandleEntryPoint(BGSEntryPoint::MOD_VATS_GUNFU_4TH_PLUS_DMG_MULT, pPlayer_2, &weapon,
                                            &fgunFuDamageMults[3]);
            float fgunFuNumTargetsForCriticals = 3.402823466e38f;
            BGSEntryPoint::HandleEntryPoint(BGSEntryPoint::SET_VATS_GUNFU_NUM_TARGETS_FOR_CRITS, pPlayer_2, &weapon,
                                            &fgunFuNumTargetsForCriticals);
            if (fgunFuNumTargetsForCriticals != 3.402823466e38f)
            {
                float fnumTargets = fgunFuNumTargetsForCriticals - 1.0f;
                if (fnumTargets < 0.0f) fnumTargets = 0.0f;
                igunFuNumTargetsForCriticals = (unsigned int)fnumTargets;
            }
        }

        BSScrapArray<BSTTuple<TESObjectREFR*, const BGSBodyPart*> > targetedLimbs(QueuedActions.QSize());
        BSScrapArray<TESObjectREFR*> uniqueTargets(QueuedActions.QSize());

        for (unsigned int uiQueuedActionsIndex = 0; uiQueuedActionsIndex < QueuedActions.QSize(); ++uiQueuedActionsIndex)
        {
            bool bprocessedCurrentTarget = false;
            float ftotalDamageMult = 0.0f;
            BSTSmallArray<ActionInfo, 3>& arQueuedActions = QueuedActions[uiQueuedActionsIndex];
            for (unsigned int uiQueuedIndex = 0; uiQueuedIndex < arQueuedActions.QSize(); ++uiQueuedIndex)
            {
                ActionInfo& arAction = arQueuedActions[uiQueuedIndex];
                if (!ActionPoints::IsAttackAction(arAction.eAction)) continue;

                BSTTuple<TESObjectREFR*, const BGSBodyPart*> targetedLimb(arAction.spTarget, arAction.pPart);
                unsigned int itargetedIndex = targetedLimbs.Find(targetedLimb);
                if (itargetedIndex != 0xffffffff)
                {
                    if (!bprocessedCurrentTarget) ftotalDamageMult += fconcentratedFireDamageMult - 1.0f;
                }
                else
                {
                    targetedLimbs.Add(targetedLimb);
                }

                TESObjectREFR* ptarget = arAction.spTarget;
                unsigned int iuniqueIndex = uniqueTargets.Find(ptarget);
                if (iuniqueIndex == 0xffffffff) iuniqueIndex = uniqueTargets.Add(ptarget);
                if (!bprocessedCurrentTarget)
                {
                    unsigned int uiMultIndex = iuniqueIndex;
                    if (uiMultIndex > 3) uiMultIndex = 3;
                    ftotalDamageMult += fgunFuDamageMults[uiMultIndex] - 1.0f;
                }

                arAction.bCritical = iuniqueIndex >= igunFuNumTargetsForCriticals;
                arAction.fDamageMult = ftotalDamageMult + 1.0f;

                if (bMeleeAttacking && MeleeMinDistToApplyDmgBonus < MeleeMaxStraightLineDist &&
                    !(MeleeDmgMultAtMaxDist <= 1.0f))
                {
                    const NiPoint3& rTargetLoc = arAction.spTarget->data.Location;
                    const NiPoint3& rActorLoc = pPlayer_2->GetLocationOnActor();
                    __declspec(align(16)) NiPoint3A diff;
                    diff.x = rActorLoc.x - rTargetLoc.x;
                    diff.y = rActorLoc.y - rTargetLoc.y;
                    diff.z = rActorLoc.z - rTargetLoc.z;
                    float fdistance = LengthXM(diff);
                    float fmeleeDamageMult = (fdistance - MeleeMinDistToApplyDmgBonus) /
                                                 (MeleeMaxStraightLineDist - MeleeMinDistToApplyDmgBonus) *
                                                 (MeleeDmgMultAtMaxDist - 1.0f) + 1.0f;
                    arAction.fDamageMult += fmeleeDamageMult - 1.0f;
                }

                if (arAction.spTarget == spcurrentTarget)
                {
                    unsigned int ipartIndex = 0xffffffff;
                    for (unsigned int uiPartIndex = 0; uiPartIndex < TargetBodyPartsA.QSize() && ipartIndex == 0xffffffff;
                         ++uiPartIndex)
                    {
                        if (TargetBodyPartsA[uiPartIndex].pPart == arAction.pPart) ipartIndex = uiPartIndex;
                    }
                    if (!bprocessedCurrentTarget && ipartIndex < TargetBodyPartsA.QSize())
                        queuedParts.PushBack(Scaleform::GFx::Value((unsigned long)ipartIndex));

                    VATSCommand& predictionCommand = *spPredictionCommand;
                    SetVATSCommandValues(predictionCommand, arAction);
                    if (ActionPoints::IsAttackAction(arAction.eAction))
                    {
                        predictionCommand.bAttackChanceHit = true;
                        HitData& hitData = predictionCommand.hitData;
                        hitData.uiFlags |= 0x3000;
                        hitData.InitializeHitData(BSTSmartPointer<VATSCommand, BSTSmartPointerIntrusiveRefCount>(&predictionCommand));
                    }
                    ftotalPredictionDamage += VATS::PredictCommandDamage(spPredictionCommand);
                }
                bprocessedCurrentTarget = true;
            }
        }

        if (abAddAttack && uiSelectedPartIndex < TargetBodyPartsA.QSize())
        {
            unsigned int uiLoadedAmmoCount =
                QueuedActions.QSize() == 0 ? pPlayer_2->GetCurrentAmmoCount(BGSEquipIndex_DEFAULT) : 1;

            const PartInfo* pSelectedPart = 0;
            ActionInfo predictionAction(bMeleeAttacking ? ActionPoints::ACTION_ATTACK_ONE_HAND_MELEE : ActionPoints::ACTION_ATTACK_RANGED, spcurrentTarget, *pSelectedPart, (unsigned char)GetNumVATSRoundsToFire(GetCurrentWeaponAndPart(pSelectedPart)), uiLoadedAmmoCount);


            float fconcentratedFireBonus = 0.0f;
            unsigned int itargetedIndex =
                targetedLimbs.Find(BSTTuple<TESObjectREFR*, const BGSBodyPart*>(spcurrentTarget, predictionAction.pPart));
            if (itargetedIndex != 0xffffffff) fconcentratedFireBonus = fconcentratedFireDamageMult - 1.0f;

            unsigned int iuniqueIndex = uniqueTargets.Find(spcurrentTarget);
            VATSCommand& predictionCommand = *spPredictionCommand;
            if (uniqueTargets.QSize() < iuniqueIndex) iuniqueIndex = uniqueTargets.QSize();
            predictionAction.bCritical = iuniqueIndex >= igunFuNumTargetsForCriticals;
            if (iuniqueIndex > 3) iuniqueIndex = 3;
            predictionAction.fDamageMult = fgunFuDamageMults[iuniqueIndex] - 1.0f + fconcentratedFireBonus + 1.0f;

            SetVATSCommandValues(predictionCommand, predictionAction);
            if (ActionPoints::IsAttackAction(predictionAction.eAction))
            {
                predictionCommand.bAttackChanceHit = true;
                HitData& hitData = predictionCommand.hitData;
                hitData.uiFlags |= 0x3000;
                hitData.InitializeHitData(BSTSmartPointer<VATSCommand, BSTSmartPointerIntrusiveRefCount>(&predictionCommand));
            }
            ftotalPredictionDamage += VATS::PredictCommandDamage(spPredictionCommand);
        }

            VATSCommandTargetEvent targetEvent(spcurrentTarget->GetHandle());
            if (!BSTSingletonSDMBase_pinstanceS_EventSource_VATSCommandTargetEvent)
                BSTSingletonSDMBase_pinstanceS_EventSource_VATSCommandTargetEvent =
                    new (&BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_VATSCommandTargetEvent) BSTGlobalEvent::EventSource<VATSCommandTargetEvent>(&BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer->EventSourceSDMKiller);
            BSTSingletonSDMBase_pinstanceS_EventSource_VATSCommandTargetEvent->Notify(targetEvent);

        float fforcedHealthPercent = spcurrentTarget->GetForcedHealthPercent(ftotalPredictionDamage);
            VATSForcedEnemyHealthPercentEvent percentEvent(fforcedHealthPercent);
            if (!BSTSingletonSDMBase_pinstanceS_EventSource_VATSForcedEnemyHealthPercentEvent)
                BSTSingletonSDMBase_pinstanceS_EventSource_VATSForcedEnemyHealthPercentEvent = new (&BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_VATSForcedEnemyHealthPercentEvent)
                    BSTGlobalEvent::EventSource<VATSForcedEnemyHealthPercentEvent>(&BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer->EventSourceSDMKiller);
            BSTSingletonSDMBase_pinstanceS_EventSource_VATSForcedEnemyHealthPercentEvent->Notify(percentEvent);
    }
    else
    {
        {
            VATSCommandTargetEvent targetEvent;
            if (!BSTSingletonSDMBase_pinstanceS_EventSource_VATSCommandTargetEvent)
                BSTSingletonSDMBase_pinstanceS_EventSource_VATSCommandTargetEvent =
                    new (&BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_VATSCommandTargetEvent) BSTGlobalEvent::EventSource<VATSCommandTargetEvent>(&BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer->EventSourceSDMKiller);
            BSTSingletonSDMBase_pinstanceS_EventSource_VATSCommandTargetEvent->Notify(targetEvent);
        }
        {
            VATSForcedEnemyHealthPercentEvent percentEvent;
            if (!BSTSingletonSDMBase_pinstanceS_EventSource_VATSForcedEnemyHealthPercentEvent)
                BSTSingletonSDMBase_pinstanceS_EventSource_VATSForcedEnemyHealthPercentEvent = new (&BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_VATSForcedEnemyHealthPercentEvent)
                    BSTGlobalEvent::EventSource<VATSForcedEnemyHealthPercentEvent>(&BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer->EventSourceSDMKiller);
            BSTSingletonSDMBase_pinstanceS_EventSource_VATSForcedEnemyHealthPercentEvent->Notify(percentEvent);
        }
    }

    Invoke("RefreshActionDisplay", 0, &queuedParts, 1);
    RefreshActionPointMeter();
}
