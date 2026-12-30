#include "f4_common.h"
#define BSTARRAY_SPECIAL_MEMBERS
#include "BSTArray.h"
#include <new>

extern char MemoryManager_Instance_cbuffer[];       // cbuffer
extern unsigned int MemoryManager_Instance_uiinitFence; // uiinitFence

class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }
    void* Allocate(size_t size, unsigned alignment, bool aligned);
protected:
    static void UpdateInitState(char* buffer, unsigned* fence);
};

inline void* operator new(size_t size)
{
    return MemoryManager::GetSingleton().Allocate(size, 0, false);
}

template<class T>
class BSStaticArray
{
protected:
    BSStaticArray(unsigned count) : elements(0), size(count)
    {
        if (size)
            elements = static_cast<T*>(::operator new(size * sizeof(T)));
        else
            elements = 0;
    }
    T* elements; // field name inferred
    unsigned size; // field name inferred
};

class TESFile;

class TESFileArray : public BSStaticArray<TESFile*>
{
    TESFileArray(TESFile* const* files, unsigned count) : BSStaticArray<TESFile*>(count)
    {
        for (unsigned i = 0; i < size; ++i)
            elements[i] = files[i];
    }

    static const TESFileArray* GetOrCreate(TESFile* const* appFileA, unsigned auiSize);
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    unsigned Add(const T& value)
    {
        unsigned index = AddUninitialized(BSTArrayAllocatorFunctor<Allocator>(this), capacity, sizeof(T));
        if (index != ~0u)
            new (static_cast<T*>(data) + index) T(value);
        return index;
    }
};

extern BSTArray<const TESFileArray*, BSTArrayHeapAllocator> ArrayA; // ArrayA

// src: PC_PDB_2019 0x140151180
const TESFileArray* TESFileArray::GetOrCreate(TESFile* const* appFileA, unsigned auiSize)
{
    const TESFileArray* result = 0;
    for (unsigned i = 0; !result && i < ArrayA.size; ++i) {
        const TESFileArray* entry = static_cast<const TESFileArray**>(ArrayA.data)[i];
        bool equal = entry->size == auiSize;
        for (unsigned j = 0; equal && j < auiSize; ++j)
            equal = entry->elements[j] == appFileA[j];
        if (equal)
            result = entry;
    }
    if (!result) {
        result = new TESFileArray(appFileA, auiSize);
        ArrayA.Add(result);
    }
    return result;
}
