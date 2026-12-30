#include "f4_common.h"
#include "BSTArray.h"
#include "BSSimpleList.h"
#include <new>
#include "MemoryManager.h"
#include "shared/BSStaticStringT.h"
#include "BSTArray_inst.h"


extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);

inline void* operator new(size_t size, MemoryManager& manager) throw()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&manager, &MemoryManager_Instance_uiinitFence);
    }
    return manager.Allocate(size, 0, false);
}

inline void operator delete(void*, MemoryManager&) throw() {}

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// A pooled string.  src: PC_PDB_2019 BSFixedString
class BSFixedString {
public:
    BSFixedString(const char* apString);

    const char* pData;
};


namespace FilePathUtilities {
bool SplitPath(const char* apPath, BSStaticStringT<260>& arDirectory, BSStaticStringT<260>& arFileName);
bool Join(const char* apFirst, const char* apSecond, BSStaticStringT<260>& arResult);
}

// BSTArrayBase::SetAllocSize  src: f4decomp_symbols.json
bool BSTArrayBase_SetAllocSize(BSTArrayBase* base, const Unknown_Functor& functor, uint32_t allocSize, uint32_t newAllocSize, uint32_t itemSize);

// The engine's dynamic array.  src: PC_PDB_2019 (BSTArray layout)

// A BSTArray of strings on the heap allocator.  src: PC_PDB_2019 (BSTArray layout)
template <>
class BSTArray<BSFixedString, BSTArrayHeapAllocator> : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void Reserve(uint32_t count)
    {
        if (count > capacity) {
            Unknown_Functor functor;
            functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
            functor.allocator = this;
            BSTArrayBase_SetAllocSize(this, functor, capacity, count, sizeof(BSFixedString));
        }
    }

    void Add(const char* apString)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(BSFixedString));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            new (static_cast<BSFixedString*>(data) + index) BSFixedString(apString);
        }
    }

};


// Finds files on disk.  src: PC_PDB_2019 FileFinder
class FileFinder {
public:
    static bool BuildFileArray(const char* apSearchFilename, BSTArray<BSFixedString, BSTArrayHeapAllocator>& arFiles);
    static void DeleteFileNameList(BSSimpleList<const char*>*& arpList);

protected:
    static unsigned int PlatformBuildFileList(const char* apSearchFilename, const char* apDirectory, BSSimpleList<const char*>* apList);
};

// Adds the names of the files matching apSearchFilename to arFiles; false when there are none.
// src: PC_PDB_2019 0x141b4f050
bool FileFinder::BuildFileArray(const char* apSearchFilename, BSTArray<BSFixedString, BSTArrayHeapAllocator>& arFiles)
{
    BSStaticStringT<260> ssearchPath;
    BSStaticStringT<260> stemp;
    FilePathUtilities::SplitPath(apSearchFilename, ssearchPath, stemp);
    FilePathUtilities::Join(ssearchPath.c_str(), "", ssearchPath);
    BSSimpleList<const char*>* memory = new (MemoryManager_Instance_cbuffer) BSSimpleList<const char*>;
    BSSimpleList<const char*>* ptemplist;
    if (memory) {
        memory->m_item = nullptr;
        memory->m_pkNext = nullptr;
        ptemplist = memory;
    } else {
        ptemplist = nullptr;
    }
    BSSimpleList<const char*>* node = ptemplist;
    unsigned int count = PlatformBuildFileList(apSearchFilename, ssearchPath.c_str(), ptemplist);
    bool result = count != 0;
    if (result) {
        arFiles.Reserve(arFiles.size + count);
        for (; node && node->m_item; node = node->m_pkNext) {
            arFiles.Add(node->m_item);
        }
    }
    DeleteFileNameList(ptemplist);
    return result;
}
