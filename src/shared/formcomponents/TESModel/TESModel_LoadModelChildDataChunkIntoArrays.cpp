#include "BSTArray.h"
#include <stddef.h>

struct MemoryManager {
  void MemoryManager_Deallocate(void *, bool);
  void UpdateInitState(int *);
  void *Allocate(size_t, unsigned, bool);
};
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
inline void *operator new[](size_t bytes, MemoryManager &heap) throw() {
  if (MemoryManager_Instance_uiinitFence != 2)
    heap.UpdateInitState(&MemoryManager_Instance_uiinitFence);
  return heap.Allocate(bytes, 0, false);
}
inline void operator delete[](void *ptr, MemoryManager &heap) throw() {
  heap.MemoryManager_Deallocate(ptr, false);
}
namespace BSResource {
struct FileID {
  unsigned file, extension;
  FileID() : file(0), extension(0) {}
  unsigned long long packed() const {
    return (static_cast<unsigned long long>(extension) << 32) | file;
  }
  void assign(unsigned long long key) {
    file = static_cast<unsigned>(key);
    extension = static_cast<unsigned>(key >> 32);
  }
};
struct ID : FileID {
  unsigned directory;
  ID() : directory(0) {}
  ID &operator=(const ID &other) {
    directory = other.directory;
    assign(other.packed());
    return *this;
  }
};
} // namespace BSResource
struct ScrapStorage {
  void *heap;
  void *data;
  unsigned capacity;
  ScrapStorage() : heap(0), data(0), capacity(0) {}
  void BSScrapArrayAllocator_Deallocate();
};
extern void BSTArrayBase_ctor(BSTArrayBase *);
extern void BSTArrayBase_dtor(BSTArrayBase *);
template <class T> struct ModelArray : ScrapStorage {
  BSTArrayBase array;
  ModelArray() { BSTArrayBase_ctor(&array); }
  void release() {
    if (data) {
      BSScrapArrayAllocator_Deallocate();
      array.size = 0;
    }
    BSTArrayBase_dtor(&array);
  }
  T &operator[](unsigned i) { return static_cast<T *>(data)[i]; }
};
struct TESFile;
typedef ModelArray<BSResource::ID> ResourceArray;
typedef ModelArray<unsigned> AddonArray;
extern void LoadModelChildDataChunkIntoArrays_Helper_BSScrapArrayAllocator(ResourceArray &, signed char &, AddonArray &,
                          ResourceArray &, TESFile *);

// src: TESModel resource members and file identifier layout
void TESModel_LoadModelChildDataChunkIntoArrays(BSResource::ID *&arpTexturesA, signed char &aruiTexturesCount,
                   signed char &aruiNumTexturesSRGB, unsigned *&arpAddOnsA,
                   signed char &aruiAddonsCount, BSResource::ID *&arpMaterialsA,
                   signed char &arMaterialsCount, TESFile *apFile) {
  ResourceArray texturesScrapA;
  AddonArray addonsScrapA;
  ResourceArray materialsScrapA;
  LoadModelChildDataChunkIntoArrays_Helper_BSScrapArrayAllocator(texturesScrapA, aruiNumTexturesSRGB, addonsScrapA, materialsScrapA, apFile);
  if (texturesScrapA.array.size)
    arpTexturesA = new (MemoryManager_Instance_cbuffer) BSResource::ID[texturesScrapA.array.size];
  for (unsigned i = 0; i < texturesScrapA.array.size; ++i)
    arpTexturesA[i] = texturesScrapA[i];
  if (materialsScrapA.array.size)
    arpMaterialsA = new (MemoryManager_Instance_cbuffer) BSResource::ID[materialsScrapA.array.size];
  for (unsigned i = 0; i < materialsScrapA.array.size; ++i)
    arpMaterialsA[i] = materialsScrapA[i];
  aruiTexturesCount = static_cast<signed char>(texturesScrapA.array.size);
  arMaterialsCount = static_cast<signed char>(materialsScrapA.array.size);
  if (addonsScrapA.array.size) {
    arpAddOnsA = new (MemoryManager_Instance_cbuffer) unsigned[addonsScrapA.array.size];
    for (unsigned i = 0; i < addonsScrapA.array.size; ++i)
      arpAddOnsA[i] = addonsScrapA[i];
  }
  aruiAddonsCount = static_cast<signed char>(addonsScrapA.array.size);
  materialsScrapA.release();
  addonsScrapA.release();
  texturesScrapA.release();
}
