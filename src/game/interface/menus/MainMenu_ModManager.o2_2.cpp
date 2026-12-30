// Functions of game/interface/menus/MainMenu_ModManager in the original source (src: PDB 1.10.155).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "MemoryManager.h"
#include <new>
#include <string.h>
#include "BSFixedString.h"
#include "shared/DynamicMemoryManagementPol.h"

// @f4 0x140b5f510  game/interface/menus/MainMenu_ModManager.cpp:4738
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_StartMenuBase_InitialGetBlacklistCallback {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

extern void BSFixedString_ctor_2(BSFixedString *, const BSFixedString *);
extern void BSFixedString_dtor(BSFixedString *);
extern const char *BSFixedString_QString(const BSFixedString *);
inline bool operator==(const BSFixedString &lhs, const BSFixedString &rhs) { return lhs.pData == rhs.pData; }
template <class T> struct ArrayElement {
  static void Destroy(T *item) { item->~T(); }
  static void Construct(T *item, const T &value) { new (item) T(value); }
};
template <> struct ArrayElement<BSFixedString> {
  static void Destroy(BSFixedString *item) { BSFixedString_dtor(item); }
  static void Construct(BSFixedString *item, const BSFixedString &value) {
    if (item)
      BSFixedString_ctor_2(item, &value);
  }
};
template <class Char, int Limit, class Policy> class BSStringT {
public:
  char *pString;
  unsigned short sLen, sMaxLen;
  const char *c_str() const { return pString ? pString : ""; }
  bool Set(const char *, size_t);
  BSStringT(const BSStringT &rhs) : pString(0), sLen(0), sMaxLen(0) { Set(rhs.c_str(), 0); }
  bool operator==(const BSStringT &rhs) const { return Compare(rhs.c_str()) == 0; }
  int Compare(const char *text) const {
    const char *left = c_str();
    int result = 0;
    if (text)
      result = _stricmp(left, text);
    else if (pString)
      result = 1;
    return result;
  }
};
typedef BSStringT<char, -1, DynamicMemoryManagementPol> BSString;
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
  BSTArray() throw() {}
  explicit BSTArray(unsigned reserveSize) throw() {
    InitialReserve(BSTArrayAllocatorFunctor<Allocator>(this), reserveSize, sizeof(T));
  }
  T *entries() const { return static_cast<T *>(this->data); }
  bool empty() const { return size == 0; }
  struct iterator {
    T *entry;
    iterator(T *p) : entry(p) {}
    T &operator*() const { return *entry; }
    iterator &operator++() {
      ++entry;
      return *this;
    }
    bool operator!=(const iterator &other) const { return entry != other.entry; }
  };
  iterator begin() const { return empty() ? 0 : entries(); }
  iterator end() const { return empty() ? 0 : entries() + size; }
  ~BSTArray() throw() {
    T *entry = entries();
    if (entry) {
      unsigned count = size;
      if (count) {
        size_t remaining = count;
        do {
          ArrayElement<T>::Destroy(entry);
          ++entry;
        } while (--remaining);
      }
      this->Deallocate();
      size = 0;
    }
  }
  __forceinline void Add(const T &value) {
    unsigned index;
    {
      BSTArrayAllocatorFunctor<Allocator> functor(this);
      index = AddUninitialized(functor, this->capacity, sizeof(T));
    }
    if (index != ~0u)
      ArrayElement<T>::Construct(entries() + index, value);
  }
  __forceinline void AddUnique(const T &value) {
    unsigned found = ~0u;
    unsigned count = size;
    for (unsigned i = 0; i < count && found == ~0u; ++i)
      if (entries()[i] == value)
        found = i;
    if (found == ~0u)
      Add(value);
  }
};
class FixedStringBuffer260 {
public:
  char storage[260];
  char *text;
  unsigned short length, capacity;
  FixedStringBuffer260() : text(0), length(0), capacity(0) {}
  ~FixedStringBuffer260() { text = 0; }
  const char *c_str() const { return text ? text : ""; }
};

extern int FormatFixedString260(FixedStringBuffer260 *, const char *, ...);
class BSGameDataSystemUtility {
public:
  static BSGameDataSystemUtility &QInstance();
  char systemState[0x44c];
  char cDataPath[260];
};
class TESFile {
public:
  bool GetChecked() const;
  void SetChecked(bool);
};
class TESDataHandler {
public:
  TESFile *GetListFile(const char *);
};
extern TESDataHandler *BSTSingletonSDMBase_pinstanceS_TESDataHandler;
extern const char *sModsDownloadDirectory_uValue_str;
namespace PluginsFile {
void CollectFiles(BSTArray<BSFixedString> &, bool);
bool WriteOut(const BSTArray<TESFile *> &);
} // namespace PluginsFile
class IMessageBoxCallback {
public:
  const void *vtable;
  unsigned refCount;
};
extern const void *const ModManager_ModsChanged_ConfirmResetCallback_vftable[];
namespace ModManager {
class ModsChanged_ConfirmResetCallback : public IMessageBoxCallback {
public:
  ModsChanged_ConfirmResetCallback() {
    refCount = 0;
    vtable = ModManager_ModsChanged_ConfirmResetCallback_vftable;
  }
  static void *operator new(size_t bytes) { return MemoryManager::Instance().Allocate(bytes, 0, false); }
};
} // namespace ModManager

class MessageMenuManager;
extern MessageMenuManager *BSTSingletonSDMBase_pinstanceS_MessageMenuManager;
enum WARNING_TYPES { ChangedModsWarning = 20 };
class MessageMenuManager {
public:
  void CreateOKMessage(const char *, const char *, IMessageBoxCallback *, WARNING_TYPES, bool);
};
extern BSTArray<BSString> ModManager_BlacklistedModsA;
extern BSTArray<BSFixedString> ModManager_BlacklistedPluginFiles;
extern int WalkDirectoryEntries(const char *, void *, bool);
namespace BSPlatform {
enum BNetResult { BNetSuccess };
}
class StartMenuBase {
public:
  static void InitialGetBlacklistCallback(BSPlatform::BNetResult, uint64_t,
                                          const BSTArray<BSString> &) throw();
};

// src: PC_PDB_2019 0x140b5f510
void StartMenuBase::InitialGetBlacklistCallback(BSPlatform::BNetResult aeResult, uint64_t aRequestID,
                                                const BSTArray<BSString> &arBlacklist) throw() {
  BSTArray<BSFixedString> filenameA(32);
  BSTArray<TESFile *> pluginsToWriteA;
  bool changed = false;
  BSTArray<BSFixedString, BSScrapArrayAllocator> pluginToDisableA;
  char strTemp[260] = {};
  FixedStringBuffer260 strPath;
  const char *suffix = sModsDownloadDirectory_uValue_str;
  FormatFixedString260(&strPath, "%s%s", BSGameDataSystemUtility::QInstance().cDataPath, suffix);
  {
    struct DirectoryContext {
      char *filename;
      const BSTArray<BSString> &blacklist;
      BSTArray<BSFixedString, BSScrapArrayAllocator> &plugins;
    } context = {strTemp, arBlacklist, pluginToDisableA};
    WalkDirectoryEntries(strPath.c_str(), &context, true);
  }
  for (const auto &name : arBlacklist)
    ModManager_BlacklistedModsA.AddUnique(name);
  for (const auto &name : pluginToDisableA)
    ModManager_BlacklistedPluginFiles.AddUnique(name);
  PluginsFile::CollectFiles(filenameA, false);
  for (const auto &name : filenameA) {
    TESDataHandler *handler = BSTSingletonSDMBase_pinstanceS_TESDataHandler;
    TESFile *file = handler->GetListFile(BSFixedString_QString(&name));
    for (const auto &disabled : pluginToDisableA) {
      if (!_stricmp(BSFixedString_QString(&name), BSFixedString_QString(&disabled)) && file && file->GetChecked()) {
        file->SetChecked(false);
        changed = true;
      }
    }
    if (file)
      pluginsToWriteA.Add(file);
  }
  if (changed) {
    PluginsFile::WriteOut(pluginsToWriteA);
    IMessageBoxCallback *callback = new ModManager::ModsChanged_ConfirmResetCallback;
    BSTSingletonSDMBase_pinstanceS_MessageMenuManager->CreateOKMessage("", "$ChangedMods_ConfirmReset", callback, ChangedModsWarning, false);
  }
}
}   // namespace ns_StartMenuBase_InitialGetBlacklistCallback
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x140b74330  game/interface/menus/MainMenu_ModManager.cpp:3824
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_MainMenu_ModManager_lambda_9caea990_operator_call {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
namespace Scaleform {
namespace GFx {
class Value;

class ObjectInterface {
public:
  virtual ~ObjectInterface();
};

bool Scaleform_GFx_Value_ObjectInterface_GetMember(ObjectInterface *self, void *data, const char *name,
                   Value *value, bool isDisplayObject) throw();
void Scaleform_GFx_Value_ObjectInterface_ObjectRelease(ObjectInterface *self, Value *value, void *data) throw();
class Value {
public:
  enum ValueType {
    VT_Undefined = 0,
    VT_Null = 1,
    VT_Boolean = 2,
    VT_Int = 3,
    VT_UInt = 4,
    VT_Number = 5,
    VT_String = 6,
    VT_DisplayObject = 10,
    VTC_ManagedBit = 0x40,
    VTC_ConvertBit = 0x80,
    VTC_TypeMask = VTC_ConvertBit | 0x0f
  };

  union ValueUnion {
    double NValue;
    bool BValue;
    int IValue;
    uint32_t UValue;
    const char *pString;
    const char **pStringManaged;
    void *pData;
  };

  Value() : pObjectInterface(0), Type(VT_Undefined) {}
  ~Value() {
    if (IsManagedValue())
      ReleaseManagedValue();
    Type = VT_Undefined;
  }

  bool IsManagedValue() const {
    return ((static_cast<uint32_t>(Type) >> 6) & 1) != 0;
  }
  bool IsDisplayObject() const {
    return (Type & VTC_TypeMask) == VT_DisplayObject;
  }
  bool GetBool() const { return mValue.BValue; }
  const char *GetString() const {
    return IsManagedValue() ? *mValue.pStringManaged : mValue.pString;
  }
  unsigned GetType() const { return Type & VTC_TypeMask; }
  void ReleaseManagedValue() {
    Scaleform_GFx_Value_ObjectInterface_ObjectRelease(pObjectInterface, this, mValue.pData);
    pObjectInterface = 0;
  }
  bool GetMember(const char *name, Value *value) const {
    return Scaleform_GFx_Value_ObjectInterface_GetMember(pObjectInterface, mValue.pData, name, value,
                         IsDisplayObject());
  }
  ObjectInterface *pObjectInterface;
  ValueType Type;
  ValueUnion mValue;
  uint64_t DataAux;
};
} // namespace GFx
} // namespace Scaleform

using Scaleform::GFx::Value;
class BSSystemFileStorage {
public:
  BSSystemFileStorage(const char *, unsigned, unsigned) throw();
  virtual ~BSSystemFileStorage() throw();
  bool IsGood() const throw();
  char storageState[24];
  char TheFile[16];
  bool ReadSupported, WriteSupported, FileIsGood;
};
struct IteratorBase {
  ~IteratorBase() throw() {}
};
template <class T> struct ArrayIterator : IteratorBase {
  T *current;
  ArrayIterator(T *p) : current(p) {}
  T &operator*() const { return *current; }
  T *operator->() const { return current; }
  void operator++() { ++current; }
  bool operator!=(const ArrayIterator &p) const { return current != p.current; }
};

extern void BSFixedString_dtor(BSFixedString *);
extern const char *BSFixedString_QString(const BSFixedString *);
class PluginFiles : public BSScrapArrayAllocator, public BSTArrayBase {
public:
  ~PluginFiles() {
    if (data) {
      BSFixedString *p = static_cast<BSFixedString *>(data);
      if (size) {
        size_t n = size;
        do {
          BSFixedString_dtor(p++);
        } while (--n);
      }
      Deallocate();
      size = 0;
    }
  }
  typedef ArrayIterator<BSFixedString> Iterator;
  BSFixedString *begin() const {
    BSFixedString *p = static_cast<BSFixedString *>(data);
    if (!size)
      p = 0;
    return p;
  }
  BSFixedString *end() const {
    if (!size)
      return 0;
    return static_cast<BSFixedString *>(data) + size;
  }
};
extern void ModManagerPluginUtility_GetPluginFilesFromManifest(const BSSystemFileStorage &, PluginFiles &);
struct ManifestName;
extern bool BSStringT_char_260_FixedLengthMemoryManagementPol_Set(ManifestName *, const char *, size_t);
extern Value ModManager_ModsDataMap;
extern Value ModManager_BlacklistedMods;
struct ManifestSearch {
  char *modName;
  bool &found;
  const Value &plugin;
  ManifestName &manifestName;
};
// src: PC_PDB_2019 0x140b74330
unsigned MainMenu_ModManager_lambda_9caea990_operator_call(ManifestSearch *search, const char *apFilePath) throw() {
  const char *name = strrchr(apFilePath, '/') + 1;
  const char *suffix = strrchr(apFilePath, '-');
  const char *extension = strrchr(apFilePath, '.');
  if (extension && !_stricmp(extension, ".manifest")) {
    Value modDataObj;
    size_t length = suffix - name;
    strncpy_s(search->modName, length + 1, name, length);
    if (!ModManager_ModsDataMap.GetMember(search->modName, &modDataObj) &&
        !ModManager_BlacklistedMods.GetMember(search->modName, &modDataObj)) {
      BSSystemFileStorage manifestFile(apFilePath, 0, 0);
      if (manifestFile.IsGood()) {
        PluginFiles pluginFiles;
        ModManagerPluginUtility_GetPluginFilesFromManifest(manifestFile, pluginFiles);
        for (PluginFiles::Iterator it(pluginFiles.begin());
             !search->found && it != PluginFiles::Iterator(pluginFiles.end());
             ++it) {
          if (!_stricmp(BSFixedString_QString(it.operator->()),
                        search->plugin.GetString())) {
            search->found = true;
            BSStringT_char_260_FixedLengthMemoryManagementPol_Set(&search->manifestName, apFilePath, 0);
          }
        }
      }
    }
  }
  return !search->found;
}
}   // namespace ns_MainMenu_ModManager_lambda_9caea990_operator_call
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
