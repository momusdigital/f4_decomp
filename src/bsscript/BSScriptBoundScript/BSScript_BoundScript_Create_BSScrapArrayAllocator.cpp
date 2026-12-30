#include "f4_common.h"
#include "Setting.h"
#include "MemoryManager.h"
#include "BSScrapArray.h"
#include <intrin.h>
#include "BSFixedString.h"
#include "BSTArray_inst.h"

// Files the thread's allocations under a memory context for its scope.
class ScopedMemoryContext
{
public:
    explicit ScopedMemoryContext(uint32_t auiContext) : uiPreviousContext(etMemContextS) { etMemContextS = auiContext; }
    ~ScopedMemoryContext() { etMemContextS = uiPreviousContext; }

    uint32_t uiPreviousContext;
};



struct BSTSmartPointerIntrusiveRefCount
{
    template <class T>
    static void Acquire(T* apObject) { _InterlockedIncrement(&apObject->iRefCount); }
    template <class T>
    static void Release(T* apObject)
    {
        if (apObject->DecRef() == 0)
            delete apObject;
    }
};

// src: PC_PDB_2019 (BSTSmartPointer)
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer& operator=(T* apObject)
    {
        T* pOld = pObject;
        if (apObject != pOld)
        {
            if (apObject)
                RefManager::Acquire(apObject);
            pObject = apObject;
            if (pOld)
                RefManager::Release(pOld);
        }
        return *this;
    }

    T* pObject;
};

namespace BSScript
{
    // src: PC_PDB_2019 (BSScript::BoundScript: the count at 0x00, a 0x18-byte header, then its property settings)
    class BoundScript
    {
    public:
        enum DiffType
        {
            DIFF_NONE = 0
        };

        // src: PC_PDB_2019 (BoundScript::PropertySetting, 32 bytes)
        struct PropertySetting
        {
            char cData[0x20];
        };

        ~BoundScript();

        long DecRef() { return _InterlockedDecrement(&iRefCount); }

        // Makes a bound script holding a copy of the property settings.
        template <class Allocator>
        static void Create(BSTSmartPointer<BoundScript>& arOutResult, const BSFixedString& asType, DiffType aeDiffType, BSTArray<PropertySetting, Allocator>& arValues);

        // Allocates the script with room for its settings after it.
        void* operator new(size_t auiSize, unsigned int auiSettingCount) { return MemoryManager::Instance().Allocate(auiSize + auiSettingCount * sizeof(PropertySetting), 0, false); }
        void operator delete(void* apMemory, unsigned int) { MemoryManager::Instance().Deallocate(apMemory, false); }
        void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }

        volatile long iRefCount;   // 0x00
        char cData04[0x18 - 4];

    private:
        BoundScript(const BSFixedString& asType, DiffType aeDiffType, unsigned int auiSettingCount, const PropertySetting* const apSettings);
    };
}

// BoundScript's scalar deleting destructor (delete with flag 1)
void* BSScript_BoundScript_scalar_deleting_dtor(BSScript::BoundScript* apScript, unsigned int auiFlags);

// A bound script is deleted through its scalar deleting destructor.
template <>
inline void BSTSmartPointerIntrusiveRefCount::Release<BSScript::BoundScript>(BSScript::BoundScript* apObject)
{
    if (apObject->DecRef() == 0)
        BSScript_BoundScript_scalar_deleting_dtor(apObject, 1);
}

// src: PC_PDB_2019 0x142700040
template <class Allocator>
void BSScript::BoundScript::Create(BSTSmartPointer<BoundScript>& arOutResult, const BSFixedString& asType, DiffType aeDiffType, BSTArray<PropertySetting, Allocator>& arValues)
{
    ScopedMemoryContext kContext(0x16);
    const unsigned int uiCount = arValues.size;
    arOutResult = new (uiCount) BoundScript(asType, aeDiffType, uiCount, uiCount ? static_cast<PropertySetting*>(arValues.Allocator::data) : 0);
}

template void BSScript::BoundScript::Create<BSScrapArrayAllocator>(BSTSmartPointer<BoundScript>& arOutResult, const BSFixedString& asType, DiffType aeDiffType, BSTArray<PropertySetting, BSScrapArrayAllocator>& arValues);
