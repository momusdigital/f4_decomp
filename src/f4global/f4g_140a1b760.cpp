#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSFixedString.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include "BSTEventSink.h"
#include <new>
#include <memory>

// src: PC_PDB_2019 0x140a1b760 (function name and parameters)
// src: PDB 1.10.155 (class, struct, member, enumerator and layout of the stand-in types; untouched ranges are gaps named by their offset)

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

            __forceinline bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }

            void ReleaseManagedValue()
            {
                pObjectInterface->ObjectRelease(this, mValue.pData);
                pObjectInterface = 0;
            }
        };
    }
}

// src: PDB 1.10.155 (class BSTArrayConstIterator: the member, the constructor, the destructor, operator!=)
template <class T>
class BSTArrayConstIterator
{
    // the PDB's protected pointer constructor, which BSTArray::begin and end build, implies this friend
    template <class, class> friend class BSTArray;

public:
    ~BSTArrayConstIterator() {}

    bool operator!=(const BSTArrayConstIterator& aCIt) const { return pCurrent != aCIt.pCurrent; }

protected:
    BSTArrayConstIterator(const T* apCurrent) : pCurrent(apCurrent) {}

    const T* pCurrent;
};

// src: PDB 1.10.155 (class BSTArrayIterator: the base, the constructor, the destructor, operator* and operator++)
template <class T>
class BSTArrayIterator : public BSTArrayConstIterator<T>
{
    // the PDB's protected pointer constructor, which BSTArray::begin and end build, implies this friend
    template <class, class> friend class BSTArray;

public:
    ~BSTArrayIterator() {}

    T& operator*() const { return *const_cast<T*>(this->pCurrent); }
    BSTArrayIterator& operator++()
    {
        ++this->pCurrent;
        return *this;
    }

protected:
    BSTArrayIterator(T* apCurrent) : BSTArrayConstIterator<T>(apCurrent) {}
};

// src: PDB 1.10.155 (class BSTArray over the kit's allocator and base: the reserving constructor, the destructor, begin,
// end, Add, Clear, AddUninitialized, ConstructItems, DestructItems and InitialReserve)
template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    BSTArray(unsigned int aiReserveSize) { InitialReserve(aiReserveSize); }
    ~BSTArray() { Clear(true); }

    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(QBuffer())); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(QBuffer()) + size); }

    template <class P0>
    unsigned int Add(P0 aP0)
    {
        const unsigned int uiNewIndex = AddUninitialized();
        if (uiNewIndex != 0xFFFFFFFF)
            ConstructItems(uiNewIndex, 1, aP0);
        return uiNewIndex;
    }

    void Clear(bool abFreeMemory)
    {
        if (QBuffer())
        {
            DestructItems(0, size);
            if (abFreeMemory)
                Deallocate();
            size = 0;
        }
    }

private:
    unsigned int AddUninitialized()
    {
        return BSTArrayBase::AddUninitialized(BSTArrayAllocatorFunctor<TAllocator>(this), QAllocSize(), sizeof(T));
    }

    template <class P0>
    void ConstructItems(unsigned int aiStartIndex, unsigned int aiCount, P0 aP0)
    {
        T* pSlot = static_cast<T*>(QBuffer()) + aiStartIndex;
        for (unsigned int uiDone = 0; uiDone < aiCount; ++uiDone, ++pSlot)
            new (pSlot) T(aP0);
    }

    void DestructItems(unsigned int aiStartIndex, unsigned int aiCount)
    {
        T* pSlot = static_cast<T*>(QBuffer()) + aiStartIndex;
        for (unsigned int uiDone = 0; uiDone < aiCount; ++uiDone, ++pSlot)
            pSlot->~T();
    }

    bool InitialReserve(unsigned int aiReserveSize)
    {
        return BSTArrayBase::InitialReserve(BSTArrayAllocatorFunctor<TAllocator>(this), aiReserveSize, sizeof(T));
    }
};

// src: PDB 1.10.155 (class, its size)
class UsesBSGFXFunctionHandler
{
private:
    uint8_t unknown00[0x18];
};

// src: PC_PDB_2019 0x1420f0dc0 (GetMember), 0x1420f1020 (GetMemberFloat); src: PDB 1.10.155 (bases)
class BSGFxObject : protected Scaleform::GFx::Value, public UsesBSGFXFunctionHandler
{
public:
    Scaleform::GFx::Value GetMember(const char* apMemberName) const;
    float GetMemberFloat(const char* apMemberName) const;
};

// src: PDB 1.10.155 (base, the destructor, size)
class BSGFxDisplayObject : public BSGFxObject
{
public:
    virtual ~BSGFxDisplayObject();

private:
    uint8_t unknown40[0x10];
};

struct ApplyColorUpdateEvent;

// src: PC_PDB_2019 0x1420f1770 (the constructor); src: PDB 1.10.155 (bases, the destructor, ShaderFXObjectsA, size)
class BSGFxShaderFXTarget : public BSGFxDisplayObject, public BSTEventSink<ApplyColorUpdateEvent>
{
public:
    BSGFxShaderFXTarget(const Scaleform::GFx::Value& arFlashObject);
    virtual ~BSGFxShaderFXTarget();

private:
    uint8_t unknown58[0x38];

protected:
    BSTArray<BSGFxShaderFXTarget*, BSTArrayHeapAllocator> ShaderFXObjectsA;

private:
    uint8_t unknowna8[0x8];
};

struct HUDModeInitParams;

namespace BSStringPool
{
    class Entry;
}

// src: PDB 1.10.155 (class, member)
class HUDModeType
{
private:
    BSFixedString ModeString;
};

// src: PDB 1.10.155 (class, member, size)
class HUDModes
{
private:
    BSTArray<HUDModeType, BSTArrayHeapAllocator> ValidHUDModesA;
    uint8_t unknown18[0x8];
};

// src: PC_PDB_2019 0x140a22a70 (the constructor); src: PDB 1.10.155 (base, size)
class HUDComponentBase : public BSGFxShaderFXTarget
{
public:
    HUDComponentBase(const Scaleform::GFx::Value& arFlashObject, const char* apMemberName, const HUDModeInitParams& arInitParams);

    // src: PDB 1.10.155 HUDComponentBase::EnableWidgetDisplay (no shared-map name)
    void FUN_140a22cc0();

private:
    uint8_t unknownb0[0x18];
    HUDModes ValidHUDModes;
    uint8_t unknowne8[0x10];
};

// src: PDB 1.10.155 (base, member, size)
class HUDCompassMarkerBase : public BSGFxShaderFXTarget
{
protected:
    bool bShowHUDWarningColor;
};

// src: PC_PDB_2019 0x140a214c0 (the constructor); src: PDB 1.10.155 (base, members)
class HUDCompassDirectionMarker : public HUDCompassMarkerBase
{
public:
    HUDCompassDirectionMarker(BSGFxDisplayObject& arParentObject, float afDirection, const char* apLocalizationString);

private:
    BSGFxDisplayObject Direction_tf;
    float fHeading;
};

// src: PDB 1.10.155 (base, size)
class HUDCompassMarker : public HUDCompassMarkerBase
{
private:
    uint8_t unknownb8[0x60];
};

// src: PDB 1.10.155 DEG_90 (this unit's own copy of a header constant; no shared-map name)
extern const float DAT_145a60a04;
// src: PDB 1.10.155 DEG_180 (this unit's own copy of a header constant; no shared-map name)
extern const float DAT_145a60a08;
// src: PDB 1.10.155 DEG_270 (this unit's own copy of a header constant; no shared-map name)
extern const float DAT_145a60a0c;

// src: PC_PDB_2019 0x140a1b760; src: PDB 1.10.155 (base, members)
class HUDCompassBase : public HUDComponentBase
{
public:
    HUDCompassBase(const Scaleform::GFx::Value& arFlashObject, const char* apMemberName, const HUDModeInitParams& arInitParams);

protected:
    BSGFxShaderFXTarget CompassBar_mc;
    BSGFxShaderFXTarget CompassBGHolder_mc;

private:
    BSGFxShaderFXTarget QuestMask_mc;
    BSGFxShaderFXTarget QuestMarkerHolder_mc;
    BSTArray<std::unique_ptr<HUDCompassMarker>, BSTArrayHeapAllocator> QuestMarkersA;
    BSGFxShaderFXTarget OtherMask_mc;
    BSGFxShaderFXTarget OtherMarkerHolder_mc;
    BSTArray<std::unique_ptr<HUDCompassMarker>, BSTArrayHeapAllocator> OtherMarkersA;
    BSTArray<std::unique_ptr<HUDCompassDirectionMarker>, BSTArrayHeapAllocator> DirectionMarkersA;
    float fCompassRadius;
    float fCompassDirection;
};

// src: PC_PDB_2019 0x140a1b760
HUDCompassBase::HUDCompassBase(const Scaleform::GFx::Value& arFlashObject, const char* apMemberName, const HUDModeInitParams& arInitParams)
    : HUDComponentBase(arFlashObject, apMemberName, arInitParams),
      CompassBar_mc(GetMember("CompassBar_mc")),
      CompassBGHolder_mc(GetMember("CompassBGHolder_mc")),
      QuestMask_mc(GetMember("QuestMask_mc")),
      QuestMarkerHolder_mc(GetMember("QuestMarkerHolder_mc")),
      QuestMarkersA(16),
      OtherMask_mc(GetMember("OtherMask_mc")),
      OtherMarkerHolder_mc(GetMember("OtherMarkerHolder_mc")),
      OtherMarkersA(32),
      DirectionMarkersA(4),  // one slot per direction marker (likely the PDB's NumDirectionMarkers_SC, whose value it does not record)
      fCompassRadius((CompassBar_mc.GetMemberFloat("width") - 2.0f) * 0.5f),
      fCompassDirection(0.0f)
{
    FUN_140a22cc0();

    DirectionMarkersA.Add(new HUDCompassDirectionMarker(OtherMarkerHolder_mc, 0.0f, "$Compass_North"));
    DirectionMarkersA.Add(new HUDCompassDirectionMarker(OtherMarkerHolder_mc, DAT_145a60a04, "$Compass_East"));
    DirectionMarkersA.Add(new HUDCompassDirectionMarker(OtherMarkerHolder_mc, DAT_145a60a08, "$Compass_South"));
    DirectionMarkersA.Add(new HUDCompassDirectionMarker(OtherMarkerHolder_mc, DAT_145a60a0c, "$Compass_West"));

    for (BSTArrayIterator<std::unique_ptr<HUDCompassDirectionMarker> > iter = DirectionMarkersA.begin(), iterEnd = DirectionMarkersA.end();
         iter != iterEnd; ++iter)
        ShaderFXObjectsA.Add((*iter).get());
}
