// Functions of shared/tesforms/world/BGSLocation in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <new>
#include "BSReadWriteLock.h"
#include "shared/BSAutoLockWriteLockPolicy.h"
#include "types/BGSKeyword.h"

// @f4 0x14037fe10  shared/tesforms/world/BGSLocation.cpp:1705
namespace ns_BGSLocation_SetKeywordData {
// The thread's memory-context id.

extern __declspec(thread) uint32_t etMemContextS;

// src: PC_PDB_2019 (class name)


// src: PC_PDB_2019 (class name)


// Sets the thread's memory-context id for its lifetime.

struct MemoryContextScope {

    MemoryContextScope(uint32_t value) : saved(etMemContextS) { etMemContextS = value; }

    ~MemoryContextScope() { etMemContextS = saved; }

    uint32_t saved;

};


// src: PC_PDB_2019 (class name)

template <class T, class Allocator = BSTArrayHeapAllocator>

class BSTArray : public Allocator, public BSTArrayBase {

public:

    bool empty() const { return size == 0; }

    T* begin() { return empty() ? 0 : static_cast<T*>(this->data); }

    T* end() { return empty() ? 0 : static_cast<T*>(this->data) + size; }

    uint32_t Add(const T& item)

    {

        BSTArrayAllocatorFunctor<Allocator> functor(this);

        uint32_t index = AddUninitialized(functor, this->capacity, sizeof(T));

        if (index != 0xFFFFFFFF) {

            new (this->data + index) T(item);

        }

        return index;

    }

    T& operator[](uint32_t index) { return static_cast<T*>(this->data)[index]; }

};

// src: PC_PDB_2019 (class name)

class TESForm {

public:

    virtual void Vfunc00();

    virtual void GetFormComponentType();

    virtual void InitializeDataComponent();

    virtual void ClearDataComponent();

    virtual void InitComponent();

    virtual void Vfunc05();

    virtual void Vfunc06();

    virtual void InitializeData();

    virtual void ClearData();

    virtual void Load();

    virtual void LoadPartial();

    virtual void LoadEdit();

    virtual void CreateDuplicateForm();

    // src: PC_PDB_2019 (TESForm::AddChange)

    virtual void AddChange(uint32_t auiChangeFlags);

};

// src: PC_PDB_2019 (class name)

class BGSLocation : public TESForm {

public:

    // src: PC_PDB_2019

    struct KEYWORD_DATA {

        BGSKeyword* pKeyword;

        float fData;

    };

    void SetKeywordData(BGSKeyword* apKeyword, float afVal);

    KEYWORD_DATA* GetKeywordDataImpl(BGSKeyword* apKeyword)

    {

        KEYWORD_DATA* pResult = 0;

        for (KEYWORD_DATA *it = KeywordDataA.begin(), *last = KeywordDataA.end(); it != last; ++it) {

            if (it->pKeyword == apKeyword) {

                pResult = it;

                break;

            }

        }

        return pResult;

    }

    uint8_t unk08[0x108];

    BSTArray<KEYWORD_DATA> KeywordDataA;  // +0x110

    BSSpinLock LocLoadedLock;  // +0x128

    uint32_t uiLastChecked;  // +0x130

    bool bCleared;  // +0x134

    bool bEverCleared;  // +0x135

    BSReadWriteLock kLocker;  // +0x138

};

// src: PC_PDB_2019 0x14037fe10

void BGSLocation::SetKeywordData(BGSKeyword* apKeyword, float afVal)

{

    BSAutoLock<BSReadWriteLock, BSAutoLockWriteLockPolicy> locker(kLocker);

    MemoryContextScope context(0x68);

    KEYWORD_DATA* pData = GetKeywordDataImpl(apKeyword);

    if (!pData && afVal != 0.0f) {

        BSTArray<KEYWORD_DATA>& kArray = KeywordDataA;

        KEYWORD_DATA temp;

        temp.pKeyword = apKeyword;

        temp.fData = 0.0f;

        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&kArray);

        uint32_t uiIndex = kArray.AddUninitialized(functor, kArray.capacity, sizeof(KEYWORD_DATA));

        if (uiIndex != 0xFFFFFFFF) {

            new (&kArray[uiIndex]) KEYWORD_DATA(temp);

        }

        pData = &kArray[uiIndex];

    }

    if (pData) {

        pData->fData = afVal;

    }

    AddChange(0x40000000);

}
}   // namespace ns_BGSLocation_SetKeywordData
