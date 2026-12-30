// Functions of game/interface/hud/HUDFloatingQuestMarkers in the original source (src: PDB 1.10.155).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "BSSpinLock.h"
#include "BSTEventSink.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <new>
#include <memory>
#include <utility>
#include "shared/BSTArrayIterator.h"
#include "shared/BSTObjectArenaScrapAllocBase.h"
#include "shared/BSTObjectArenaHeapAlloc.h"
#include "types/BSTObjectArenaScrapAlloc.h"
#include "types/BSInputEventReceiver.h"
#include "shared/BSGFxDisplayObject.h"
#include "types/BSGFxShaderFXTarget.h"
#include "types/ApplyColorUpdateEvent.h"
#include "NiPoint2.h"

// @f4 0x140a36e10  game/interface/hud/HUDFloatingQuestMarkers.cpp:88
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_HUDFloatingQuestMarkers_UpdateFloatingQuestMarkers {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x140003110 (the engine's global release over its memory manager)
inline void operator delete(void* apPtr)
{
    MemoryManager::Instance().Deallocate(apPtr, false);
}

// src: PC_PDB_2019 0x140a36e10 (function name; locals markerDataA, floatingMarkerPoolA, visibleRect, unmatchedMarkerDataA)
// src: PDB 1.10.155 (class, struct, member, enumerator and layout names of the stand-in types; untouched ranges are gaps named by their offset)

class ScrapHeap;

namespace Scaleform
{
    class MemoryHeap;
}

extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;  // Scaleform::Memory::pGlobalHeap (src: PDB 1.10.155; no shared-map name)

namespace Scaleform
{
    struct AllocInfo;
    class SysAllocPaged;

    // src: PDB 1.10.155 (struct template, the intrusive list node base of the heap; its two link unions are one gap)
    template <class Owner>
    struct ListNode
    {
        unsigned char unknown000[0x10];
    };

    // src: PDB 1.10.155 (class, base and its slots up to Free)
    class MemoryHeap : public ListNode<MemoryHeap>
    {
    public:
        struct HeapDesc;
        struct LimitHandler;
        virtual ~MemoryHeap();
        virtual void CreateArena(size_t, SysAllocPaged*) = 0;
        virtual void DestroyArena(size_t) = 0;
        virtual bool ArenaIsEmpty(size_t) = 0;
        virtual MemoryHeap* CreateHeap(const char*, const HeapDesc&) = 0;
        virtual void SetLimitHandler(LimitHandler*) = 0;
        virtual void SetLimit(size_t) = 0;
        virtual void AddRef() = 0;
        virtual void Release() = 0;
        virtual void* Alloc(size_t, const AllocInfo* = 0) = 0;
        virtual void* Alloc(size_t, size_t, const AllocInfo* = 0) = 0;
        virtual void* Realloc(void*, size_t) = 0;
        virtual void Free(void*) = 0;
    };

    // src: PDB 1.10.155 (class, Free)
    class Memory
    {
    public:
        static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
    };

    // src: PDB 1.10.155 (struct, its member)
    struct ArrayDefaultPolicy
    {
        size_t Capacity;
    };

    // src: PDB 1.10.155 (class template, the global-heap array allocator's release)
    template <int StatTag>
    class AllocatorBaseGH
    {
    public:
        static void Free(void* block)
        {
            if (block)
                Memory::Free(block);
        }
    };

    // src: PDB 1.10.155 (class template, the destruction of constructed elements, last to first)
    template <class Elem>
    class ConstructorCPP
    {
    public:
        static void DestructArray(Elem* pElem, size_t count)
        {
            Elem* pItem = pElem + count - 1;
            for (size_t i = count; i > 0; --i)
            {
                pItem->~Elem();
                --pItem;
            }
        }
    };

    // src: PDB 1.10.155 (struct template, bases)
    template <class Elem, int StatTag>
    struct AllocatorGH_CPP : public AllocatorBaseGH<StatTag>, public ConstructorCPP<Elem>
    {
    };

    // src: PDB 1.10.155 (struct template, members Data, Size and Policy, the destructor)
    template <class Elem, class AllocType, class PolicyType>
    struct ArrayDataBase
    {
        ~ArrayDataBase()
        {
            AllocType::DestructArray(Data, Size);
            AllocType::Free(Data);
        }

        Elem* Data;
        size_t Size;
        PolicyType Policy;
    };

    // src: PDB 1.10.155 (struct template, base)
    template <class Elem, class AllocType, class PolicyType>
    struct ArrayData : ArrayDataBase<Elem, AllocType, PolicyType>
    {
    };

    // src: PDB 1.10.155 (class template, member Data)
    template <class DataType>
    class ArrayBase
    {
    public:
        DataType Data;
    };

    // src: PDB 1.10.155 (class template, base)
    template <class Elem, int StatTag, class Policy>
    class ArrayCPP : public ArrayBase<ArrayData<Elem, AllocatorGH_CPP<Elem, StatTag>, Policy> >
    {
    };

    // src: PDB 1.10.155 (class, the data pointer with the heap-type bits, the data union, the data descriptor and its release, the destructor)
    class String
    {
    protected:
        struct DataDesc
        {
            size_t Size;
            long RefCount;
            char Data[1];
            void Release()
            {
                if (_InterlockedDecrement(&RefCount) == 0)
                    Memory::Free(this);
            }
        };
        union
        {
            DataDesc* pData;
            unsigned __int64 HeapTypeBits;
        };
        DataDesc* GetData() const
        {
            return reinterpret_cast<DataDesc*>(HeapTypeBits & ~static_cast<unsigned __int64>(3));
        }

    public:
        ~String() { GetData()->Release(); }
    };

    namespace Render
    {
        // src: PDB 1.10.155 (struct template, members)
        template <class T>
        struct RectData
        {
            T x1;
            T y1;
            T x2;
            T y2;
        };

        // src: PDB 1.10.155 (class template, base, the constructors)
        template <class T>
        class Rect : public RectData<T>
        {
        public:
            Rect();
            Rect(const Rect&);
        };
    }

    namespace GFx
    {
        class MovieDef;

        // src: PDB 1.10.155 (class Value: the script value, its layout and the members the code uses)
        class Value
        {
        protected:
            enum ValueTypeControl
            {
                VTC_ManagedBit = 0x40
            };

            class ObjectInterface
            {
            public:
                void ObjectRelease(Value*, void*);
            };

        public:
            enum ValueType
            {
                VT_Undefined = 0x00
            };

            // src: PDB 1.10.155 (class, its size; its members are one gap)
            class DisplayInfo
            {
            private:
                unsigned char unknown00[0xe0];
            };

            ~Value()
            {
                if (IsManagedValue()) ReleaseManagedValue();
                Type = VT_Undefined;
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

            bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }

            void ReleaseManagedValue()
            {
                pObjectInterface->ObjectRelease(this, mValue.pData);
                pObjectInterface = 0;
            }
        };

        // src: PDB 1.10.155 (class Movie, the primary vtable slots up to GetVisibleFrameRect)
        class Movie
        {
        public:
            enum PlayState
            {
            };
            enum ScaleModeType
            {
            };
            enum AlignType
            {
            };
            struct Viewport;

            virtual ~Movie();
            virtual MovieDef* GetMovieDef() const = 0;
            virtual unsigned int GetCurrentFrame() const = 0;
            virtual bool HasLooped() const = 0;
            virtual void GotoFrame(unsigned int) = 0;
            virtual bool GotoLabeledFrame(const char*, int) = 0;
            virtual void SetPlayState(PlayState) = 0;
            virtual PlayState GetPlayState() const = 0;
            virtual bool IsValid() = 0;
            virtual void SetVisible(bool) = 0;
            virtual bool GetVisible() const = 0;
            virtual unsigned __int64 GetASTimerMs() const = 0;
            virtual void SetViewport(const Viewport&) = 0;
            virtual void GetViewport(Viewport*) const = 0;
            virtual void SetViewScaleMode(ScaleModeType) = 0;
            virtual ScaleModeType GetViewScaleMode() const = 0;
            virtual void SetViewAlignment(AlignType) = 0;
            virtual AlignType GetViewAlignment() const = 0;
            virtual Render::Rect<float> GetVisibleFrameRect() const = 0;
        };

        // src: PDB 1.10.155 (struct, members)
        struct MemberValue
        {
            String Key;
            Value mValue;
        };

        // src: PDB 1.10.155 (class, base)
        class MemberValueSet : public ArrayCPP<MemberValue, 2, ArrayDefaultPolicy>
        {
        };
    }
}

class HUDMarkerData;

// src: PDB 1.10.155 (class BSTArrayConstIterator: the member, the constructor, operator!=)
template <class T>
class BSTArrayConstIterator
{
    template <class, class> friend class BSTArray;

public:
    bool operator!=(const BSTArrayConstIterator& aOther) const { return pCurrent != aOther.pCurrent; }

protected:
    BSTArrayConstIterator(const T* apCurrent) : pCurrent(apCurrent) {}

    const T* pCurrent;
};


// src: PDB 1.10.155 (class template BSTArray over the kit's allocator and base: the constructors, the destructor, begin, end,
// operator[], GetLast, Add, AddUninitialized, RemoveLast, Clear and InitialReserve); StoredType is our own name for the element type
template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    typedef T StoredType;

    BSTArray() {}
    BSTArray(unsigned int aiReserveSize) { InitialReserve(aiReserveSize); }
    ~BSTArray() { Clear(true); }

    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->QBuffer())); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->QBuffer()) + size); }

    T& operator[](unsigned int aiIndex) { return static_cast<T*>(this->QBuffer())[aiIndex]; }
    T& GetLast() { return (*this)[size - 1]; }

    unsigned int AddUninitialized()
    {
        return BSTArrayBase::AddUninitialized(BSTArrayAllocatorFunctor<TAllocator>(this), this->QAllocSize(), sizeof(T));
    }

    unsigned int Add(const T& arItem)
    {
        const unsigned int uiIndex = AddUninitialized();
        T* pItem = &(*this)[uiIndex];
        if (pItem) new (pItem) T(arItem);
        return uiIndex;
    }

    unsigned int Add(T&& arItem)
    {
        const unsigned int uiIndex = AddUninitialized();
        if (uiIndex != 0xffffffff)
        {
            T* pItem = &(*this)[uiIndex];
            if (pItem) new (pItem) T(std::move(arItem));
        }
        return uiIndex;
    }

    void RemoveLast()
    {
        DestructItems(size - 1, 1);
        --size;
    }

    void Clear(bool abFreeMemory)
    {
        if (this->QBuffer())
        {
            DestructItems(0, size);
            if (abFreeMemory) this->Deallocate();
            size = 0;
        }
    }

    bool InitialReserve(unsigned int aiReserveSize)
    {
        return BSTArrayBase::InitialReserve(BSTArrayAllocatorFunctor<TAllocator>(this), aiReserveSize, sizeof(T));
    }

private:
    void DestructItems(unsigned int aiStartIndex, unsigned int aiCount)
    {
        T* pSlot = static_cast<T*>(this->QBuffer()) + aiStartIndex;
        for (unsigned int uiDone = 0; uiDone < aiCount; ++uiDone, ++pSlot)
            pSlot->~T();
    }
};

// src: PDB 1.10.155 (class template, base, the reserving constructor)
template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
public:
    BSScrapArray(unsigned int aiReserveSize) : BSTArray<T, BSScrapArrayAllocator>(aiReserveSize) {}
};

namespace BSStringPool
{
    class Entry;
}

// src: PC_PDB_2019 0x141b427e0 (the destructor); src: PDB 1.10.155 (its member)
class BSFixedStringCS
{
public:
    ~BSFixedStringCS();

private:
    BSStringPool::Entry* pData;
};

// src: PDB 1.10.155 (class, its size)
class UsesBSGFXFunctionHandler
{
private:
    unsigned char unknown00[0x18];
};

// src: PDB 1.10.155 (bases, GetParentMovie)
class BSGFxObject : protected Scaleform::GFx::Value, public UsesBSGFXFunctionHandler
{
public:
    Scaleform::GFx::Movie& GetParentMovie();
};

// src: PDB 1.10.155 (base, the destructor, DisplayObjectInit, AddChild, size)
class BSGFxDisplayObject : public BSGFxObject
{
public:
    // src: PC_PDB_2019 0x14210d040 (the constructor); src: PDB 1.10.155 (struct, members)
    struct DisplayObjectInit
    {
        DisplayObjectInit(const char* apSymbolName);

        Scaleform::GFx::Value::DisplayInfo initDisplayInfo;
        BSFixedStringCS symbolName;
        BSFixedStringCS instanceName;
        int depth;
        Scaleform::GFx::MemberValueSet initArgs;
    };

    virtual ~BSGFxDisplayObject();

    template <class TArray, class TInit>
    typename TArray::StoredType::element_type& AddChild(TArray& arChildren, const TInit& arInit);

private:
    unsigned char unknown38[0x10];
};


// src: PDB 1.10.155 (bases, the destructor, ShaderFXObjectsA, size)
class BSGFxShaderFXTarget : public BSGFxDisplayObject, public BSTEventSink<ApplyColorUpdateEvent>
{
public:
    virtual ~BSGFxShaderFXTarget();

private:
    unsigned char unknown58[0x38];

protected:
    BSTArray<BSGFxShaderFXTarget*, BSTArrayHeapAllocator> ShaderFXObjectsA;

private:
    unsigned char unknowna8[0x8];
};

// src: PDB 1.10.155 (base, size)
class HUDComponentBase : public BSGFxShaderFXTarget
{
private:
    unsigned char unknownb0[0x48];
};

// src: PDB 1.10.155 (enumeration, the enumerators)
enum MarkerIconTypes
{
    MIT_MARKER_INVALID = 0,
    MIT_MARKER_QUEST = 1,
    MIT_MARKER_QUEST_DOOR = 2
};

// src: PDB 1.10.155 (class, members, CalculateFloatingMarkerPositionAndVisiblity and SetMarkerDataInvalid)
class HUDMarkerData
{
public:
    bool CalculateFloatingMarkerPositionAndVisiblity(const Scaleform::Render::Rect<float>& arVisibleRect);
    void SetMarkerDataInvalid() { eMarkerIconType = MIT_MARKER_INVALID; }

    unsigned char unknown00[0x24];
    MarkerIconTypes eMarkerIconType;
    unsigned char unknown28[0x0c];
    bool bShowFloatingQuestMarker;
    bool bHostile;
    unsigned char unknown36[0x02];
};

// src: PDB 1.10.155 (class, members, the constructor, the destructor and SetAlpha; the size, 0x1d0)
class BSGFxDisplayObjectScopedUpdate
{
public:
    BSGFxDisplayObjectScopedUpdate(BSGFxDisplayObject& arDisplayObject);
    ~BSGFxDisplayObjectScopedUpdate();
    void SetAlpha(float afAlpha);

private:
    BSGFxDisplayObject& RefDisplayObject;
    unsigned char unknown08[0x08];
    Scaleform::GFx::Value::DisplayInfo BeginningDisplayInfo;
    Scaleform::GFx::Value::DisplayInfo DisplayInfoUpdate;
};

// src: PDB 1.10.155 (base, member, the floating-marker update; the size, 0x118)
class HUDFloatingQuestMarkers : public HUDComponentBase
{
public:
    // src: PDB 1.10.155 (class, base, members, SetCompassMarkerData and SetCompassMarkerDataInvalid; the size, 0xf8)
    class QuestMarker : public BSGFxShaderFXTarget
    {
    public:
        void SetCompassMarkerData(const HUDMarkerData& arMarkerData);
        void SetCompassMarkerDataInvalid()
        {
            CompassMarkerData.SetMarkerDataInvalid();
            BSGFxDisplayObjectScopedUpdate scopedUpdate(*this);
            scopedUpdate.SetAlpha(0.0f);
        }

    private:
        HUDMarkerData CompassMarkerData;
        BSFixedStringCS MajorFrameLabel;
        bool bShowHUDWarningColor;
        unsigned char unknownf1[0x07];
    };

private:
    void UpdateFloatingQuestMarkers();
    BSTArray<std::unique_ptr<QuestMarker, std::default_delete<QuestMarker> >, BSTArrayHeapAllocator> FloatingQuestMarkersA;
    bool ShowFQMSettingEnabled;
};




// src: PC_PDB_2019 0x140a1d620 (CopyTo), 0x140a1eb00 (the destructor); src: PDB 1.10.155 (class template, base, members, Page,
// Iterator, PageEnd, the constructor, QSize, begin, end, Begin and End)
template <class T, class TAllocator, unsigned int PageItems>
class BSTObjectArena : protected TAllocator
{
public:
    struct Page
    {
        char cBuffer[sizeof(T) * PageItems];
        Page* pNext;
    };

    struct Iterator
    {
        Iterator() {}
        Iterator(T* apCurrPos, Page* apCurrPage) : pCurrPos(apCurrPos), pCurrPage(apCurrPage) {}
        Iterator(const Iterator& arIter) : pCurrPos(arIter.pCurrPos), pCurrPage(arIter.pCurrPage) {}

        Iterator& operator=(const Iterator& arIter)
        {
            pCurrPos = arIter.pCurrPos;
            pCurrPage = arIter.pCurrPage;
            return *this;
        }

        bool operator==(const Iterator& arIter) const { return pCurrPos == arIter.pCurrPos; }
        bool operator!=(const Iterator& arIter) const { return pCurrPos != arIter.pCurrPos; }

        Iterator& operator++()
        {
            ++pCurrPos;
            if (reinterpret_cast<const char*>(pCurrPos) >= PageEnd(pCurrPage))
            {
                pCurrPage = pCurrPage->pNext;
                if (pCurrPage)
                    pCurrPos = reinterpret_cast<T*>(pCurrPage->cBuffer);
            }
            return *this;
        }

        T* operator->() { return pCurrPos; }
        const T* operator->() const { return pCurrPos; }
        T& operator*() { return *pCurrPos; }
        const T& operator*() const { return *pCurrPos; }

        T* pCurrPos;
        Page* pCurrPage;
    };

    BSTObjectArena() : pHead(0), ppTail(&pHead), pCurr(0), pAvail(0), pCurrAddPos(0), pCurrHeadPos(0), Size(0) {}
    ~BSTObjectArena();

    unsigned int QSize() const { return Size; }

    Iterator End() const
    {
        char* pEnd = pCurrAddPos;
        if (pCurr && pEnd >= PageEnd(pCurr) && pCurr->pNext)
            pEnd = pCurr->pNext->cBuffer;
        return Iterator(reinterpret_cast<T*>(pEnd), 0);
    }

    Iterator Begin() const
    {
        return pCurrHeadPos == pCurrAddPos ? End() : Iterator(pHead ? reinterpret_cast<T*>(pCurrHeadPos) : 0, pHead);
    }

    Iterator begin() const { return Begin(); }
    Iterator end() const { return End(); }

    template <class TOtherAllocator, unsigned int OtherPageItems>
    void CopyTo(BSTObjectArena<T, TOtherAllocator, OtherPageItems>& arArena) const;

private:
    static const char* PageEnd(const Page* apPage) { return apPage->cBuffer + sizeof(apPage->cBuffer); }

    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    unsigned int Size;
};

// src: PDB 1.10.155 (class, member, CopyOutHUDMarkerData)
class CalculateCompassMarkersFunctor
{
public:
    template <class TContainer>
    void CopyOutHUDMarkerData(TContainer& arOutContainer) const { HUDMarkerDataA.CopyTo(arOutContainer); }

private:
    BSTObjectArena<HUDMarkerData, BSTObjectArenaHeapAlloc, 48> HUDMarkerDataA;
    unsigned char unknown38[0x20];
};

// src: PDB 1.10.155 (struct template)
template <class T, class TBuffer>
struct BSTSDMTraits
{
    typedef T InstanceType;
    typedef TBuffer BufferType;
};

// src: PDB 1.10.155 (struct template)
template <class T>
struct BSTSingletonSDMOpStaticBuffer
{
};

class HUDDataModel;

// src: PDB 1.10.155 HUDDataModel's BSTSingletonSDMBase<...>::QInstancePtr::pinstanceS (a function-local static; no shared-map name)
extern HUDDataModel* BSTSingletonSDMBase_pinstanceS_HUDDataModel;

// src: PDB 1.10.155 (struct template, bases, QInstancePtr and QInstance)
template <class TTraits>
struct BSTSingletonSDMBase : public TTraits, private TTraits::BufferType
{
    static typename TTraits::InstanceType*& QInstancePtr() { return BSTSingletonSDMBase_pinstanceS_HUDDataModel; }
    static typename TTraits::InstanceType& QInstance() { return *QInstancePtr(); }
};

// src: PDB 1.10.155 (struct template, base)
template <class T, template <class> class TBuffer>
struct BSTSingletonSDM : public BSTSingletonSDMBase<BSTSDMTraits<T, TBuffer<T> > >
{
};


// src: PDB 1.10.155 (class, bases, members, CopyOutHUDMarkerData; the size, 0x13a0)
class HUDDataModel : public BSInputEventReceiver, public BSTSingletonSDM<HUDDataModel, BSTSingletonSDMOpStaticBuffer>
{
public:
    template <class TContainer>
    void CopyOutHUDMarkerData(TContainer& arOutContainer) const
    {
        BSAutoLock<BSSpinLock> lock(CompassMarkerArrayLock);
        CompassMarkerFunctor.CopyOutHUDMarkerData(arOutContainer);
    }

private:
    unsigned char unknown11[0x132f];
    CalculateCompassMarkersFunctor CompassMarkerFunctor;
    mutable BSSpinLock CompassMarkerArrayLock;
};

// src: PC_PDB_2019 0x140a36e10
void HUDFloatingQuestMarkers::UpdateFloatingQuestMarkers()
{
    BSTObjectArena<HUDMarkerData, BSTObjectArenaScrapAlloc, 48> markerDataA;
    HUDDataModel::QInstance().CopyOutHUDMarkerData(markerDataA);

    BSScrapArray<HUDMarkerData*> unmatchedMarkerDataA(markerDataA.QSize());
    for (HUDMarkerData& markerData : markerDataA)
    {
        if (markerData.bShowFloatingQuestMarker)
        {
            HUDMarkerData* pMarkerData = &markerData;
            unmatchedMarkerDataA.Add(pMarkerData);
        }
    }

    while (FloatingQuestMarkersA.size < unmatchedMarkerDataA.size)
    {
        ShaderFXObjectsA.Add(&AddChild(FloatingQuestMarkersA, BSGFxDisplayObject::DisplayObjectInit("FloatingTarget")));
    }

    BSScrapArray<QuestMarker*> floatingMarkerPoolA(FloatingQuestMarkersA.size);
    for (std::unique_ptr<QuestMarker, std::default_delete<QuestMarker> >& marker : FloatingQuestMarkersA)
    {
        QuestMarker* pMarker = marker.get();
        floatingMarkerPoolA.Add(pMarker);
    }

    Scaleform::Render::Rect<float> visibleRect = GetParentMovie().GetVisibleFrameRect();

    for (HUDMarkerData* pMarkerData : unmatchedMarkerDataA)
    {
        if (pMarkerData->CalculateFloatingMarkerPositionAndVisiblity(visibleRect))
        {
            floatingMarkerPoolA.GetLast()->SetCompassMarkerData(*pMarkerData);
            floatingMarkerPoolA.RemoveLast();
        }
    }

    for (QuestMarker* pMarker : floatingMarkerPoolA)
        pMarker->SetCompassMarkerDataInvalid();
}
}   // namespace ns_HUDFloatingQuestMarkers_UpdateFloatingQuestMarkers
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x140a373c0  game/interface/hud/HUDFloatingQuestMarkers.cpp:43
namespace ns_HUDFloatingQuestMarkers_QuestMarker_SetCompassMarkerData {
class BSFixedStringCS {
public:
    BSFixedStringCS& operator=(const BSFixedStringCS&);
    const char* QString() const;
    bool operator!=(const BSFixedStringCS& other) const { return entry != other.entry; }

private:
    const void* entry;
};

struct NiPoint3 {
    float x, y, z;

    NiPoint3& operator=(const NiPoint3& other) {
        x = other.x;
        y = other.y;
        z = other.z;
        return *this;
    }
};


class HUDMarkerData {
public:
    const BSFixedStringCS& GetMajorFrame() const;
    float CalculateFloatingQuestMarkerAlpha() const;

    uint32_t referenceHandle;
    NiPoint3 worldPosition;
    NiPoint2 screenPosition;
    float bearing;
    float distanceSquared;
    float distance;
    uint32_t iconType;
    uint32_t relativeHeight;
    uint32_t discoveryState;
    uint32_t mapMarkerType;
    bool isActive;
    bool useAlternateColor;
};



class BSGFxDisplayObjectScopedUpdate {
public:
    explicit BSGFxDisplayObjectScopedUpdate(BSGFxDisplayObject&);
    ~BSGFxDisplayObjectScopedUpdate();
    void SetX(float x);  // SetX
    void SetY(float y);  // SetY
    void SetAlpha(float alpha);

private:
    BSGFxDisplayObject* displayObject;
    unsigned char displayInfoStorage[0x1d0 - sizeof(BSGFxDisplayObject*)];
};

class HUDFloatingQuestMarkers {
public:
    class QuestMarker : public BSGFxShaderFXTarget {
    public:
        void SetCompassMarkerData(const HUDMarkerData&);

    private:
        HUDMarkerData markerData;
        BSFixedStringCS majorFrame;
        bool useAlternateColor;
    };
};

template <class T>
bool AssignIfChanged(T& current, const T& value)
{
    if (current != value) {
        current = value;
        return true;
    }
    return false;
}

// src: PC_PDB_2019 0x140a373c0
void HUDFloatingQuestMarkers::QuestMarker::SetCompassMarkerData(const HUDMarkerData& arMarkerData)
{
    const BSFixedStringCS& frame = (markerData = arMarkerData).GetMajorFrame();
    const bool changedFrame = AssignIfChanged(majorFrame, frame);
    if (AssignIfChanged(useAlternateColor, markerData.useAlternateColor) || changedFrame) {
        if (changedFrame) {
            GotoAndStop(majorFrame.QString());
        }
        SetToHUDColor(useAlternateColor);
    }
    const float alpha = markerData.CalculateFloatingQuestMarkerAlpha();
    BSGFxDisplayObjectScopedUpdate displayInfo(*this);
    displayInfo.SetX(markerData.screenPosition.x);
    displayInfo.SetY(markerData.screenPosition.y);
    displayInfo.SetAlpha(alpha);
}
}   // namespace ns_HUDFloatingQuestMarkers_QuestMarker_SetCompassMarkerData
