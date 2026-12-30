#include "f4_common.h"
#define BSTARRAY_SPECIAL_MEMBERS
#include "BSTArray.h"
#include <memory>
#include <new>
#include "types/BSGFxFunctionBase.h"

namespace Scaleform
{
namespace GFx
{
class Movie;

class Value
{
public:
    class ObjectInterface
    {
    public:
        void ObjectAddRef(Value* apValue, void* apData);
        void ObjectRelease(Value* apValue, void* apData);
    };

    enum ValueType
    {
        TypeUndefined = 0,
        ManagedFlag = 0x40
    };

    union ValueUnion
    {
        void* pData;
    };

    Value(const Value& arSource)
        : pObjectInterface(0), Type(arSource.Type), mValue(arSource.mValue), DataAux(arSource.DataAux)
    {
        if (arSource.IsManagedValue())
        {
            pObjectInterface = arSource.pObjectInterface;
            pObjectInterface->ObjectAddRef(this, mValue.pData);
        }
    }
    ~Value()
    {
        if (IsManagedValue())
            ReleaseManagedValue();
        Type = TypeUndefined;
    }
    const Value& operator=(const Value& arSource);

    bool IsManagedValue() const { return (Type & ManagedFlag) != 0; }
    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, mValue.pData);
        pObjectInterface = 0;
    }
    void Reset()
    {
        if (IsManagedValue())
            ReleaseManagedValue();
        Type = TypeUndefined;
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    uint64_t DataAux;
};
}
}

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    ~BSTArray()
    {
        T* pItems = static_cast<T*>(this->data);
        if (pItems)
        {
            uint32_t uiCount = this->size;
            for (uint32_t i = 0; i < uiCount; ++i)
                pItems[i].~T();
            this->Deallocate();
            this->size = 0;
        }
    }
    void Clear(bool abFreeMemory);

    T& operator[](uint32_t auiIndex) { return static_cast<T*>(this->data)[auiIndex]; }

    uint32_t AddUninitialized()
    {
        BSTArrayAllocatorFunctor<Allocator> functor(this);
        return BSTArrayBase::AddUninitialized(functor, this->capacity, sizeof(T));
    }

    template <class U>
    uint32_t Add(U aItem)
    {
        uint32_t uiIndex = AddUninitialized();
        if (uiIndex != (uint32_t)-1)
            new (static_cast<T*>(this->data) + uiIndex) T(aItem);
        return uiIndex;
    }
};


// Owns the function objects bound to a Flash object (layout from the BSGFxObject constructor).
class UsesBSGFXFunctionHandler
{
public:
    BSTArray<std::unique_ptr<BSGFxFunctionBase> > FunctionsA;   // name is a guess
};

class BSGFxObject : public Scaleform::GFx::Value, public UsesBSGFXFunctionHandler
{
public:
    BSGFxObject(const Scaleform::GFx::Value& arValue);
    unsigned int GetMemberUInt(const char* apName) const;
    Scaleform::GFx::Value GetElement(unsigned int auiIndex);
    Scaleform::GFx::Movie& GetParentMovie();
    void ClearElements();
    void PushBack(const Scaleform::GFx::Value& arValue);
};

class ButtonHintData : public BSGFxObject
{
public:
    ButtonHintData(const Scaleform::GFx::Value& arValue);
    ~ButtonHintData();

    uint64_t uiUnknown38;   // meaning unknown
    uint64_t uiUnknown40;   // meaning unknown
    uint64_t uiUnknown48;   // meaning unknown
    uint64_t uiUnknown50;   // meaning unknown
    uint64_t uiUnknown58;   // meaning unknown
    uint64_t uiUnknown60;   // meaning unknown
    uint64_t uiUnknown68;   // meaning unknown
    uint64_t uiUnknown70;   // meaning unknown
    uint64_t uiUnknown78;   // meaning unknown
    uint64_t uiUnknown80;   // meaning unknown
    uint64_t uiUnknown88;   // meaning unknown
    uint64_t uiUnknown90;   // meaning unknown
};

class ButtonHintDataWithClone : public ButtonHintData
{
public:
    ButtonHintDataWithClone(const Scaleform::GFx::Value& arSourceButton, Scaleform::GFx::Movie& arMovie);

    ButtonHintData ClonedButton;   // built from CreateClone in the constructor; name is a guess
};

class ButtonHintDataVector : public BSGFxObject
{
public:
    void SetSourceButtons(const Scaleform::GFx::Value& arSourceButtons);
    void ClearSourceButtons()
    {
        SourceButtons.Reset();
        LocalButtonA.Clear(false);
        ClearElements();
    }

    Scaleform::GFx::Value SourceButtons;
    BSTArray<std::unique_ptr<ButtonHintDataWithClone> > LocalButtonA;
};

extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;

class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }
    void* Allocate(size_t auiSize, unsigned int auiAlignment, bool abAligned);

protected:
    static void UpdateInitState(char* apManager, unsigned int* apState);
};

inline void* operator new(size_t auiSize)
{
    return MemoryManager::GetSingleton().Allocate(auiSize, 0, false);
}

// src: PC_PDB_2019 0x140b05740
void ButtonHintDataVector::SetSourceButtons(const Scaleform::GFx::Value& arSourceButtons)
{
    ClearSourceButtons();
    SourceButtons = arSourceButtons;
    unsigned int uiCount = BSGFxObject(arSourceButtons).GetMemberUInt("length");
    for (unsigned int i = 0; i < uiCount; ++i)
    {
        LocalButtonA.Add(new ButtonHintDataWithClone(BSGFxObject(arSourceButtons).GetElement(i), GetParentMovie()));
        Scaleform::GFx::Value gfxClonedButton(LocalButtonA[i]->ClonedButton);
        PushBack(gfxClonedButton);
    }
}
