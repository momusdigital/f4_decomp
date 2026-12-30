// Functions of game/misc/ChargenUtils in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "MemoryManager.h"
#include "SEX.h"
#include "TESObjectREFR.h"

// @f4 0x140cac870  game/misc/ChargenUtils.cpp:100
namespace ns_BGSChargenUtils_ClearMetadata {
extern char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(char *, unsigned *);
extern void MemoryManager_Deallocate(MemoryManager *, void *, bool);
extern void BSTArrayBase_dtor(BSTArrayBase *);
extern void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator *);
extern int BSTArray_ForEach_BGSCharacterTint_Template_Entry_ChargenUtils_2(void *, void *);

class BSFixedString {
public:
  void *entry;
  ~BSFixedString();
};
class BSFixedStringCS {
public:
  void *entry;
  ~BSFixedStringCS();
};
struct Preset {
  BSFixedStringCS name;
  BSFixedString displayName;
  unsigned __int64 values[2];
};
template <class T>
class MetadataArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
  T *items() { return static_cast<T *>(data); }
  bool empty() const { return size == 0; }
  T *begin() { return empty() ? 0 : items(); }
  T *end() { return empty() ? 0 : items() + size; }
  void clear() {
    if (data) {
      T *entry = items();
      if (size) {
        size_t n = size;
        do {
          entry->~T();
          ++entry;
        } while (--n);
      }
      Deallocate();
      size = 0;
    }
  }
  ~MetadataArray() {
    clear();
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
  }
  static void operator delete(void *mem) {
    if (MemoryManager_Instance_uiinitFence != 2)
      MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(reinterpret_cast<MemoryManager *>(MemoryManager_Instance_cbuffer), mem, false);
  }
};
struct Entry {
  virtual ~Entry();
};
struct PresetTable {
  struct Slot {
    void *key;
    MetadataArray<Preset> *value;
    Slot *next;
  };
  unsigned control[3], capacity, freeCount, freeOffset;
  Slot *sentinel;
  void *allocator;
  Slot *entries;
};
class BGSChargenUtils {
public:
  char customization[752];
  PresetTable MorphPresets;
  MetadataArray<void *> FacePartCustomizationGroupsA;
  MetadataArray<MetadataArray<Entry *> *>
      FacePartCustomizationGroupEntriesA;
  void *pSkinToneCustomizationPalette;
  MetadataArray<void *> FaceExtraGroupsA;
  MetadataArray<MetadataArray<Entry *> *> FaceExtraEntriesA;
  void ClearMetadata();
};
struct GroupIterator { MetadataArray<Entry *> **p; };
// src: PC_PDB_2019 0x140cac870
void BGSChargenUtils::ClearMetadata() {
  FacePartCustomizationGroupsA.clear();
  FaceExtraGroupsA.clear();
  struct ArrayElementDeleter {
  } deleter;
  BSTArray_ForEach_BGSCharacterTint_Template_Entry_ChargenUtils_2(&FacePartCustomizationGroupEntriesA, &deleter);
  FacePartCustomizationGroupEntriesA.clear();
  for (unsigned i = 0; i < FaceExtraEntriesA.size; ++i) {
    MetadataArray<Entry *> *group = FaceExtraEntriesA.items()[i];
    for (Entry *item : *group)
      delete item;
    group->clear();
  }
  GroupIterator it = { FaceExtraEntriesA.begin() };
  MetadataArray<Entry *> **end = FaceExtraEntriesA.end();
  for (; it.p != end; ++it.p)
    delete *it.p;
  FaceExtraEntriesA.clear();
  if (MorphPresets.entries) {
    PresetTable::Slot *slot = MorphPresets.entries;
    for (unsigned n = MorphPresets.capacity; n--; ++slot) {
      if (slot->next) {
        delete slot->value;
        slot->next = 0;
      }
    }
  } else
    MorphPresets.capacity = 0;
  MorphPresets.freeOffset = MorphPresets.freeCount = MorphPresets.capacity;
}
}   // namespace ns_BGSChargenUtils_ClearMetadata

// @f4 0x140cacb10  game/misc/ChargenUtils.cpp:114
namespace ns_BGSChargenUtils_ChangeSex {

void BSTArrayBase_ctor(BSTArrayBase*) throw();
void BSTArrayBase_dtor(BSTArrayBase*) throw();

class BGSHeadPart;

template <class T>
class BSScrapArray : public BSScrapArrayAllocator
{
public:
    BSScrapArray() throw()
    {
        heap = 0;
        data = 0;
        capacity = 0;
        BSTArrayBase_ctor(&base);
    }
    ~BSScrapArray() throw()
    {
        if (data)
        {
            Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
    }

    BSTArrayBase base;          // 0x18
};

struct TESActorBaseData
{
    void SetFlag(uint32_t bit, bool value, bool unk) throw();
    char data[0x1c];
};


class TESNPC
{
public:
    virtual void Slot0();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void Slot5();
    virtual void Slot6();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void Load();
    virtual void LoadPartial();
    virtual void LoadEdit();
    virtual void CreateDuplicateForm();
    virtual void MarkChanged(uint32_t flags) throw();           // 0x68
    virtual void MarkUnchanged(uint32_t flags) throw();         // 0x70

    SEX GetSex() throw();
    void ClearHeadParts() throw();
    void GenerateFlattenedHeadPartArray(BSScrapArray<BGSHeadPart*>& parts) const throw();
    void CopyHeadPartsFrom(const BSScrapArray<BGSHeadPart*>& parts) throw();
    void ReplaceInvalidFacePresets(bool b) throw();

    char pad08[0x60];
    TESActorBaseData actorData;                                 // 0x68
    uint32_t formFlags;                                         // 0x84
};

class BGSChargenUtils
{
public:
    enum EditMode { EDIT_MODE_0 = 0, EDIT_MODE_1 = 1 };

    void ChangeSex(SEX aeSex);
    void Initialize(TESObjectREFR* ref, EditMode mode) throw();

    char pad00[0x60];
    TESNPC* pTargetNPC;                                         // 0x60
    char pad68[0x518 - 0x68];
    bool bNeedsFullUpdate;                                      // 0x518
};

// src: PC_PDB_2019 0x140cacb10
void BGSChargenUtils::ChangeSex(SEX aeSex)
{
    if (aeSex != pTargetNPC->GetSex())
    {
        pTargetNPC->actorData.SetFlag(1, aeSex == SEX_FEMALE, true);
        pTargetNPC->ClearHeadParts();
        BSScrapArray<BGSHeadPart*> defaultPartsA;
        pTargetNPC->GenerateFlattenedHeadPartArray(defaultPartsA);
        pTargetNPC->CopyHeadPartsFrom(defaultPartsA);
        pTargetNPC->ReplaceInvalidFacePresets(false);
        bNeedsFullUpdate = true;
        Initialize(0, EDIT_MODE_1);
        pTargetNPC->MarkChanged(0x800);
        pTargetNPC->MarkChanged(0x4000);
        if (pTargetNPC->formFlags & 0x1000000)
            pTargetNPC->MarkUnchanged(0x1000000);
        else
            pTargetNPC->MarkChanged(0x1000000);
    }
}
}   // namespace ns_BGSChargenUtils_ChangeSex
