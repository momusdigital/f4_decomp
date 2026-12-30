#include "f4_common.h"
#include "TESForm.h"
#include "MemoryManager.h"
#include <stddef.h>
#include "shared/TESChildCell.h"

class TESFile {
public:
  char fileState[0x2b8];
  unsigned uiChunkSize;
  ENUM_FORM_ID GetTESForm();
  CHUNK_ID GetTESChunk();
  bool GetChunkData(void *, unsigned);
  bool NextChunk();
};

namespace BGSMod {
namespace Template {
class Items {
public:
  void Load(TESFile *);
};
} // namespace Template
} // namespace BGSMod

// These nonvirtual form loaders take the form first and the file second.
extern void TESForm_LoadForm(TESForm *, TESFile *);
extern void TESForm_LoadVMData(const TESForm *, TESFile *);
extern void TESForm_LoadSoundTagComponent(TESForm *, TESFile *);

class BSPathingStreamRead {
public:
  virtual ~BSPathingStreamRead() {}
  virtual bool DoReadNumericID(unsigned &, bool &);
};

class PathingStreamMasterFileRead : public BSPathingStreamRead {
public:
  char *pPointer;
  TESFile *pFile;
  PathingStreamMasterFileRead(char *p, TESFile *file)
      : pPointer(p), pFile(file) {}
  virtual bool DoReadNumericID(unsigned &, bool &);
};

extern __declspec(thread) unsigned etMemContextS;
struct MemoryContext {
  unsigned previous;
  MemoryContext(unsigned context) : previous(etMemContextS) {
    etMemContextS = context;
  }
  ~MemoryContext() { etMemContextS = previous; }
};

class BSNavmeshInfo;
class BSNavmesh {
public:
  virtual ~BSNavmesh();
  char geometry[0x138 - 8];
  char Precuts[0x30];
  char linksAndParent[0x1e8 - 0x168];
  BSNavmeshInfo *pNavmeshInfo;
  char WaypointsA[24];
  void Read(BSPathingStreamRead &);
};
class BSNavmeshInfo {
public:
  void SetNavMesh(BSNavmesh *);
};
class BSNavmeshInfoMap {
public:
  virtual ~BSNavmeshInfoMap();
  virtual void Clear();
  virtual BSNavmeshInfo *GetNavMeshInfo(unsigned);
};
class NavMeshInfoMap : public TESForm, public BSNavmeshInfoMap {
public:
  void OnNavmeshDeleted(unsigned);
};
class TES {
public:
  NavMeshInfoMap *GetNavMeshInfoMap();
};
extern TES *tes_2;
// The precut map is passed by address and only the file reader accesses it.
extern void LoadPrecutMap(TESFile *, void *);
class NavMesh : public TESForm, public TESChildCell, public BSNavmesh {
public:
  bool IsDeleted() const { return ((unsigned char)(iFormFlags >> 5) & 1) != 0; }
  virtual bool Load(TESFile *);
  bool UpdateNavMeshInfo();
};
struct FormIdEntry {
  unsigned id;
  FormIdEntry *next;
  void set(unsigned value, FormIdEntry *following) {
    id = value;
    next = following;
  }
};
namespace BSCRC32 {
void GenerateCRC(unsigned &aiCRC, unsigned auiData, unsigned aInitialValue);
}
struct FormIdSet {
  void insert(unsigned id);
  unsigned state, capacity, freeCount, lastFree;
  FormIdEntry *end;
  void *allocator;
  FormIdEntry *entries;
  static unsigned hash(unsigned id) {
    unsigned result;
    BSCRC32::GenerateCRC(result, id, 0);
    return result;
  }
  FormIdEntry *getFree(FormIdEntry *table, unsigned mask) {
    FormIdEntry *slot = 0;
    if (!freeCount)
      return 0;
    while (!slot) {
      lastFree = (lastFree - 1) & mask;
      FormIdEntry *probe = table + lastFree;
      if (!probe->next)
        slot = probe;
    }
    --freeCount;
    return slot;
  }
  __forceinline void linkEntry(FormIdEntry *home, FormIdEntry *bucket,
                               FormIdEntry *freeEntry, const unsigned &id) {
    if (bucket == home) {
      freeEntry->set(id, bucket->next);
      bucket->next = freeEntry;
    } else {
      while (home->next != bucket)
        home = home->next;
      memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
      home->next = freeEntry;
      bucket->set(id, end);
    }
  }
};

// Rehash takes the scatter table as its only argument.
extern void BSTScatterTableBase_Rehash_uint_BSTSetKeyValuePolicy(FormIdSet *);
extern FormIdSet DeletedNavMeshIDs_at_8;

__forceinline void FormIdSet::insert(unsigned id) {
  const unsigned keyHash = hash(id);
  for (;;) {
    FormIdEntry *table = entries;
    if (table) {
      const unsigned mask = capacity - 1;
      FormIdEntry *bucket = table + (size_t(keyHash) & mask);
      if (!bucket->next) {
        bucket->set(id, end);
        --freeCount;
        return;
      }
      FormIdEntry *found = bucket;
      do {
        if (found->id == id)
          return;
        found = found->next;
      } while (found != end);
      FormIdEntry *slot = getFree(table, mask);
      if (slot) {
        FormIdEntry *home = table + ((capacity - 1) & size_t(hash(bucket->id)));
        linkEntry(home, bucket, slot, id);
        return;
      }
    }
    BSTScatterTableBase_Rehash_uint_BSTSetKeyValuePolicy(this);
  }
}

// src: PC_PDB_2019 0x140749800
bool NavMesh::Load(TESFile *apFile) {
  MemoryContext context(72);
  bool result = true;
  TESForm_LoadForm(this, apFile);
  if (IsDeleted()) {
    DeletedNavMeshIDs_at_8.insert(iFormID);
    return false;
  }

  const unsigned id = GetFormID();
  const size_t hash = FormIdSet::hash(id);
  FormIdEntry *table = DeletedNavMeshIDs_at_8.entries;
  if (table) {
    FormIdEntry *entry = table + (hash & (DeletedNavMeshIDs_at_8.capacity - 1));
    if (entry && entry->next) {
      do {
        if (entry->id == id)
          return false;
        entry = entry->next;
      } while (entry && entry != DeletedNavMeshIDs_at_8.end);
    }
  }

  if (static_cast<unsigned char>(apFile->GetTESForm()) != 0x4c)
    return false;
  if (!IsDeleted()) {
    do {
      switch (int(apFile->GetTESChunk())) {
      case 'DNBO':
        LoadObjectBound(apFile);
        break;
      case 'DIDE': {
        MemoryContext editor(98);
        MemoryManager::AutoScrapBuffer autoBuffer(apFile->uiChunkSize, 8);
        char *buffer = static_cast<char *>(autoBuffer.pPtr);
        apFile->GetChunkData(buffer, apFile->uiChunkSize);
        SetFormEditorID(buffer);
        break;
      }
      case 'DAMV':
        TESForm_LoadVMData(this, apFile);
        break;
      case 'LMBO':
      case 'TLBO':
      case 'ETBO': {
        BGSMod::Template::Items *items = GetObjectTemplate();
        if (items)
          items->Load(apFile);
        break;
      }
      case 'PCTS':
        TESForm_LoadSoundTagComponent(this, apFile);
        break;
      case 'NRTP':
        LoadPreviewTransform(apFile);
        break;
      case 'MANM':
        LoadPrecutMap(apFile, Precuts);
        break;
      case 'MNVN': {
        unsigned size = apFile->uiChunkSize;
        MemoryManager::AutoScrapBuffer autoBuffer(size, 8);
        char *buffer = static_cast<char *>(autoBuffer.pPtr);
        apFile->GetChunkData(buffer, size);
        PathingStreamMasterFileRead readHelper(buffer, apFile);
        Read(readHelper);
        break;
      }
      }
    } while (apFile->NextChunk());
  }

  NavMeshInfoMap *map = tes_2->GetNavMeshInfoMap();
  if (map) {
    if (IsDeleted()) {
      unsigned deletedID = iFormID;
      result = false;
      tes_2->GetNavMeshInfoMap()->OnNavmeshDeleted(deletedID);
    } else {
      BSNavmeshInfo *info = map->GetNavMeshInfo(iFormID);
      if (!info)
        UpdateNavMeshInfo();
      else {
        pNavmeshInfo = info;
        info->SetNavMesh(this);
      }
    }
  }
  return result;
}
