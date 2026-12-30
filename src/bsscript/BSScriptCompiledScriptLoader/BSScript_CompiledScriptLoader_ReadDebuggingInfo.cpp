#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSScrapArray.h"
#include "MemoryManager.h"
#include "BSScript_ICachedErrorMessage.h"
#include <new>
#include "shared/BSTObjectArenaScrapAllocBase.h"
#include "types/BSTObjectArenaScrapAlloc.h"
inline BSFixedString::operator const char*() const { return QString(); }
inline bool operator==(const BSFixedString& lhs, const BSFixedString& rhs) { return lhs.pData == rhs.pData; }
inline const BSFixedString& BSShaderDataEmptyPath() {
    static BSFixedString empty("");
    return empty;
}
inline const BSFixedString& BSFixedString::QEmptyString() {
    return BSShaderDataEmptyPath();
}
namespace BSStorageDefs {
enum ErrorCode { kSuccess };
enum SeekMode { kBeginning, kCurrent, kEnd };
}
class BSStorage {
public:
    virtual ~BSStorage();
    virtual uint64_t GetSize() const = 0;
    virtual uint64_t GetPosition() const = 0;
    virtual BSStorageDefs::ErrorCode Seek(int64_t, BSStorageDefs::SeekMode) const = 0;
    virtual BSStorageDefs::ErrorCode Read(uint64_t size, unsigned char* destination) const = 0;
    virtual BSStorageDefs::ErrorCode Write(uint64_t size, const unsigned char* source) = 0;
    template <class T>
    BSStorageDefs::ErrorCode Read(T& arkValue) const {
        __declspec(align(8)) unsigned char ucbytes[sizeof(T)];
        BSStorageDefs::ErrorCode eError = Read(sizeof(T), ucbytes);
        if (eError == BSStorageDefs::kSuccess) {
            arkValue = *reinterpret_cast<T*>(ucbytes);
        }
        return eError;
    }
};
struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* operator->() const { return ptr; }
    T& operator*() const { return *ptr; }
private:
    T* ptr;
};
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    ~BSTArray() { Clear(); }
    static void DestructItems(T* items, uint32_t count) {
        for (uint32_t i = 0; i < count; ++i)
            items[i].~T();
    }
    void Clear() {
        T* buffer = static_cast<T*>(QBuffer());
        if (buffer) {
            DestructItems(buffer, size);
            Deallocate();
            size = 0;
        }
    }
    void Reserve(uint32_t count) {
        SetAllocSize(BSTArrayAllocatorFunctor<Allocator>(this), QAllocSize(), count, sizeof(T));
    }
    void ResizeUninitialized(uint32_t count) {
        if (count && count != size) {
            const unsigned int capacity = QAllocSize();
            if (count > capacity && !(capacity == 0 ? Allocate(count, sizeof(T)) : Reallocate(count, size, 0, 0, sizeof(T))))
                return;
        }
        size = count;
    }
    T& operator[](uint32_t index) { return static_cast<T*>(QBuffer())[index]; }
    void PushBack(const T& value) {
        unsigned int index;
        {
            BSTArrayAllocatorFunctor<Allocator> allocator(this);
            index = AddUninitialized(allocator, QAllocSize(), sizeof(T));
        }
        if (index != uint32_t(-1)) {
            T* slot = static_cast<T*>(QBuffer()) + index;
            if (slot)
                ::new (slot) T(value);
        }
    }
};
template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
public:
    ~BSScrapArray() {}
};
template <>
BSScrapArray<BSFixedString>::~BSScrapArray();
template <class T>
class BSTScrapSet;
template <class Key, class Value, class Entry, class Allocator, int NodeSize, unsigned int Policy>
class BSTBTreePolicy : private Allocator {
    enum { EntriesPerNode = (NodeSize - 2 * sizeof(void*) - sizeof(uint32_t)) / (sizeof(Entry) + sizeof(void*)) };
    struct Node {
        Entry entries[EntriesPerNode];
        Node* children[EntriesPerNode + 1];
        unsigned int uiUsedEntries;
        void SetLeftEntryNode(unsigned int idx, Node* n) { children[idx] = n; }
    };
    struct EntryAccum {
        Entry entry;
        Node* right;
        EntryAccum() : right(0) {}
    };
    struct NoOpFunctor {};
    template <class Functor>
    struct PreviousValueInvokedDetect {
        void* previous;
        int32_t added;
    };
public:
    BSTBTreePolicy() : size(0), capacity(EntriesPerNode), root(0), freeList(0) {
        Node* node = static_cast<Node*>(Allocator::Allocate(NodeSize));
        node->uiUsedEntries = 0;
        node->children[0] = 0;
        root = node;
    }
    ~BSTBTreePolicy();
    __forceinline bool Contains(const Key& key) const {
        for (const Node* node = root; node; ) {
            const unsigned int count = node->uiUsedEntries;
            uint32_t first = 0;
            uint32_t last = count;
            for (; first < last;) {
                const uint32_t middle = (first + last) / 2;
                const char* keyText = key.QString();
                if (keyText <= node->entries[middle].key.QString())
                    last = middle;
                else
                    first = middle + 1;
            }
            if (last < count)
                if (node->entries[last].key == key)
                    return true;
            node = node->children[last];
        }
        return false;
    }
    // Q14: This insertion wrapper is inlined at the four call sites.
    __forceinline void Insert(const Key& key, const Value& value) {
        if (!root) {
            root = AllocateNode();
            root->SetLeftEntryNode(0, 0);
        }
        EntryAccum split;
        Node* oldRoot = root;
        unsigned int promoted = 0;
        NoOpFunctor noOp;
        PreviousValueInvokedDetect<NoOpFunctor> result = { &noOp, 1 };
        InsertEntry(oldRoot, promoted, split, key, value, result, false);
        if (promoted) {
            Node* node = AllocateNode();
            node->uiUsedEntries = 1;
            node->SetLeftEntryNode(0, oldRoot);
            ::new (node->entries) Entry(split.entry);
            node->children[1] = split.right;
            root = node;
        }
        size += result.added;
    }
private:
    template <class PreviousValue>
    bool InsertEntry(Node*, unsigned int&, EntryAccum&, const Key&, const Value&, PreviousValue&, bool);
    Node* AllocateNode() {
        Node* node = freeList;
        if (node)
            freeList = node->children[0];
        else {
            node = static_cast<Node*>(Allocator::Allocate(NodeSize));
            capacity += EntriesPerNode;
        }
        node->children[0] = 0;
        node->uiUsedEntries = 0;
        return node;
    }
    int32_t size;
    uint32_t capacity;
    Node* root;
    Node* freeList;
};
template <class T>
class BSTScrapSet {
public:
    struct Entry { T key; };
    bool Contains(const T& key) const { return tree.Contains(key); }
    __forceinline void Insert(const T& key) { tree.Insert(key, key); }
private:
    BSTBTreePolicy<T, T, Entry, BSTObjectArenaScrapAlloc, 128, 0> tree;
};
namespace BSScript {
class IStore : public BSStorage {
public:
    virtual bool Open() = 0;
    virtual void Close() = 0;
    virtual const BSFixedString& GetName() const = 0;
};
namespace Internal {
struct CachedMessageBase : public ICachedErrorMessage {
    explicit CachedMessageBase(const void* apVtable) {
        *reinterpret_cast<const void**>(static_cast<ICachedErrorMessage*>(this)) = apVtable;
    }
    virtual void GetErrorMsg(BSFixedString&) const {}
};
template <class T>
class CachedErrorMessageImpl {
public:
    explicit CachedErrorMessageImpl(const T& producer) : header(T::Vtable()), pProducer(&producer) {}
    operator const ICachedErrorMessage&() const { return header; }
private:
    CachedMessageBase header;
    const T* pProducer;
    mutable BSFixedString sCache;
};
class ReadableStringTable {
public:
    bool ReadString(const BSStorage& storage, BSFixedString& value) const;
    bool SkipString(const BSStorage& storage) const;
private:
    struct StringEntry;
    BSScrapArray<StringEntry>* pEntries;
    void* pStringPages;
    uint32_t stringIndexSize;
};
}
class ErrorLogger {
public:
    enum Severity { kInfo, kWarning, kError, kFatal };
    template <class T>
    void PostError(T& message, const char* filename, Severity severity);
    // Q14: The literal overload constructs the cached message at its call sites.
    __forceinline void PostLiteral(const char* message, const char* filename, Severity severity) {
        PostCachedError(Internal::CachedErrorMessageImpl<const char*>(message), filename, severity);
    }
    template <class Message>
    void PostWarning(const Message& message, const char* filename) {
        PostCachedError(Internal::CachedErrorMessageImpl<Message>(message), filename, kWarning);
    }
private:
    void PostCachedError(const ICachedErrorMessage& message, const char* filename, Severity severity);
};
namespace UnlinkedTypes {
struct FunctionDebugInfo {
    enum Type { kNormal, kGetter, kSetter, kTotal };
    FunctionDebugInfo() : eType(kNormal) {}
    void Swap(FunctionDebugInfo& other);
    Type eType;
    BSFixedString sObjectName;
    BSFixedString sStateName;
    BSFixedString sFunctionName;
    BSScrapArray<uint32_t> InstructionLines;
};
struct PropertyGroupInfo {
    PropertyGroupInfo() : uiUserFlags(0) {}
    void Swap(PropertyGroupInfo& other);
    BSFixedString sObjectName;
    BSFixedString sGroupName;
    BSFixedString sDocString;
    uint32_t uiUserFlags;
    BSTArray<BSFixedString, BSScrapArrayAllocator> Properties;
};
struct StructOrderInfo {
    void Swap(StructOrderInfo& other);
    BSFixedString sObjectName;
    BSFixedString sStructName;
    BSScrapArray<BSFixedString> Variables;
};
struct DebugInfo {
    int64_t SourceModificationTime;
    BSScrapArray<FunctionDebugInfo*> Functions;
    BSScrapArray<PropertyGroupInfo*> PropertyGroups;
    BSScrapArray<StructOrderInfo*> StructOrders;
};
struct Object {
    BSFixedString sSourceFilename;
    uint64_t CompilationTime;
    BSFixedString sUsername;
    BSFixedString sComputerName;
    bool bHasDebugInfo;
    DebugInfo ObjDebugInfo;
};
static_assert(sizeof(FunctionDebugInfo) == 64, "Function debug record layout");
static_assert(sizeof(PropertyGroupInfo) == 64, "Property group layout");
static_assert(sizeof(StructOrderInfo) == 48, "Struct order layout");
static_assert(sizeof(DebugInfo) == 104, "Object debugging metadata layout");
}
struct ILoader {
    virtual ~ILoader();
};
class CompiledScriptLoader : public ILoader {
protected:
    bool ReadDebuggingInfo(UnlinkedTypes::Object& arUnlinkedClass, const BSFixedString& asObjectName);
    // Q14: The loader expands its doc-string helper in the property-group loop.
    __forceinline bool ReadDocString(BSFixedString& value) {
        if ((ucLoadFlags & kLoadDebugInfo) && (ucLoadFlags & kLoadDocStrings))
            return StringTable.ReadString(*pScriptStore, value);
        const bool success = StringTable.SkipString(*pScriptStore);
        value = BSFixedString::QEmptyString();
        return success;
    }
private:
    enum LoadFlags { kLoadDebugInfo = 1u, kLoadDocStrings = 2 };
    bool VersionOlderThan(uint8_t major, uint8_t minor) {
        return ucFileMajorVersion < major || (ucFileMajorVersion == major && ucFileMinorVersion < minor);
    }
    ErrorLogger& rErrorHandler;
    BSTSmartPointer<IStore> pScriptStore;
    Internal::ReadableStringTable StringTable;
    uint8_t ucFileMajorVersion;
    uint8_t ucFileMinorVersion;
    uint8_t ucLoadFlags;
};
}
namespace {
template <class T>
// Q14: The constructors for the published debug records run at the allocation site.
__forceinline T* AllocateDebugRecord() {
    void* memory = MemoryManager::Instance().Allocate(sizeof(T), 0, false);
    return memory ? ::new (memory) T : 0;
}
template <class Record>
struct DuplicateMember {
    DuplicateMember(const BSFixedString& memberName, const Record& owner) : name(memberName), record(owner) {}
    static const void* Vtable();
    const BSFixedString& name;
    const Record& record;
};
template <class Record>
struct DuplicateRecord {
    explicit DuplicateRecord(const Record& duplicate) : record(duplicate) {}
    static const void* Vtable();
    const Record& record;
};
}
extern const void* const BSScript_Internal_CachedErrorMessageImpl_lambda_ad73c806_vftable[];
extern const void* const BSScript_Internal_CachedErrorMessageImpl_lambda_f393b1d3_vftable[];
extern const void* const BSScript_Internal_CachedErrorMessageImpl_lambda_23f83189_vftable[];
extern void BSScript_ErrorLogger_PostError_lambda_73eb13ee(BSScript::ErrorLogger&, const DuplicateMember<BSScript::UnlinkedTypes::StructOrderInfo>&,
                          const char*, BSScript::ErrorLogger::Severity);
namespace {
template <>
inline const void* DuplicateMember<BSScript::UnlinkedTypes::PropertyGroupInfo>::Vtable() {
    return BSScript_Internal_CachedErrorMessageImpl_lambda_ad73c806_vftable;
}
template <>
inline const void* DuplicateRecord<BSScript::UnlinkedTypes::PropertyGroupInfo>::Vtable() {
    return BSScript_Internal_CachedErrorMessageImpl_lambda_f393b1d3_vftable;
}
template <>
inline const void* DuplicateRecord<BSScript::UnlinkedTypes::StructOrderInfo>::Vtable() {
    return BSScript_Internal_CachedErrorMessageImpl_lambda_23f83189_vftable;
}
}
// src: PC_PDB_2019 0x14271e4b0
bool BSScript::CompiledScriptLoader::ReadDebuggingInfo(UnlinkedTypes::Object& arUnlinkedClass,
                                                      const BSFixedString& asObjectName) {
    using namespace UnlinkedTypes;
    using BSStorageDefs::kSuccess;
    bool success = true;
    uint8_t present = 0;
    uint8_t byte;
    if (pScriptStore->Read(byte) == kSuccess) {
        present = byte;
    } else {
        arUnlinkedClass.bHasDebugInfo = false;
        rErrorHandler.PostLiteral("Error reading debugging info flag from store.", pScriptStore->GetName(),
                                  ErrorLogger::kFatal);
        success = false;
    }
    arUnlinkedClass.bHasDebugInfo = present && (ucLoadFlags & kLoadDebugInfo);
    DebugInfo& debug = arUnlinkedClass.ObjDebugInfo;
    debug.SourceModificationTime = 0;
    debug.Functions.Clear();
    if (success && present) {
      {
          int64_t timestamp;
          if (pScriptStore->Read(timestamp) == kSuccess) {
              debug.SourceModificationTime = timestamp;
          } else {
              rErrorHandler.PostError("Error reading debug source modification time from store.",
                                      pScriptStore->GetName(), ErrorLogger::kFatal);
              success = false;
          }
      }
      uint16_t functionCount = 0;
      uint16_t word;
      if (success) {
          if (pScriptStore->Read(word) == kSuccess)
              functionCount = word;
          else {
              rErrorHandler.PostError("Error reading debug function count from store.",
                                      pScriptStore->GetName(), ErrorLogger::kFatal);
              success = false;
          }
      }
      if (ucLoadFlags & kLoadDebugInfo)
          debug.Functions.Reserve(functionCount);
      for (unsigned int i = 0; success && i < functionCount; ++i) {
          FunctionDebugInfo newFunc;
          if (ucLoadFlags & kLoadDebugInfo) {
              if (!StringTable.ReadString(*pScriptStore, newFunc.sObjectName)) {
                  rErrorHandler.PostError("Error reading debug function object name from store.",
                                          pScriptStore->GetName(), ErrorLogger::kFatal);
                  success = false;
              }
              if (success && !StringTable.ReadString(*pScriptStore, newFunc.sStateName)) {
                  rErrorHandler.PostError("Error reading debug function state name from store.",
                                          pScriptStore->GetName(), ErrorLogger::kFatal);
                  success = false;
              }
              if (success && !StringTable.ReadString(*pScriptStore, newFunc.sFunctionName)) {
                  rErrorHandler.PostError("Error reading debug function name from store.",
                                          pScriptStore->GetName(), ErrorLogger::kFatal);
                  success = false;
              }
          } else {
              success = StringTable.SkipString(*pScriptStore) && StringTable.SkipString(*pScriptStore) &&
                        StringTable.SkipString(*pScriptStore);
              if (!success)
                  rErrorHandler.PostError("Error skipping debug information.", pScriptStore->GetName(),
                                          ErrorLogger::kFatal);
          }
          if (success) {
              success = pScriptStore->Read(byte) == kSuccess && byte < FunctionDebugInfo::kTotal;
              if (success)
                  newFunc.eType = static_cast<FunctionDebugInfo::Type>(byte);
              else
                  rErrorHandler.PostError("Error reading debug function type from store.",
                                          pScriptStore->GetName(), ErrorLogger::kFatal);
          }
          uint16_t instructionCount = 0;
          if (success) {
              if ((pScriptStore->Read(word)) == kSuccess)
                  instructionCount = word;
              else {
                  rErrorHandler.PostError("Error reading debug function instruction count from store.",
                                          pScriptStore->GetName(), ErrorLogger::kFatal);
                  success = false;
              }
          }
          const uint8_t keep = (ucLoadFlags & kLoadDebugInfo) && newFunc.sObjectName == asObjectName;
          if (keep)
              newFunc.InstructionLines.ResizeUninitialized(instructionCount);
          for (unsigned int i = 0; success && i < instructionCount; i += 1) {
              uint16_t lineNumber = 0;
              uint16_t line;
              if (pScriptStore->Read(line) == kSuccess)
                  lineNumber = line;
              else {
                  rErrorHandler.PostLiteral("Error reading debug instruction line number from store.",
                                            pScriptStore->GetName(), ErrorLogger::kFatal);
                  success = false;
              }
              if (keep)
                  newFunc.InstructionLines[i] = lineNumber;
          }
          if (keep) {
              FunctionDebugInfo* entry = AllocateDebugRecord<FunctionDebugInfo>();
              entry->Swap(newFunc);
              debug.Functions.PushBack(entry);
          }
      }
      if (success && !VersionOlderThan(3, 4)) {
          uint16_t groupCount = 0;
          if (pScriptStore->Read(word) == kSuccess)
              groupCount = word;
          else {
              rErrorHandler.PostError("Error reading property group count from store.",
                                      pScriptStore->GetName(), ErrorLogger::kFatal);
              success = false;
          }
          BSTScrapSet<BSFixedString> alreadyGroupedProperties;
          BSTScrapSet<BSFixedString> alreadyDefinedGroups;
          if (ucLoadFlags & kLoadDebugInfo)
              debug.PropertyGroups.Reserve(groupCount);
          for (uint32_t i = 0; success && i < groupCount; ++i) {
              PropertyGroupInfo newGroupInfo;
              if (ucLoadFlags & kLoadDebugInfo) {
                  if (!StringTable.ReadString(*pScriptStore, newGroupInfo.sObjectName)) {
                      rErrorHandler.PostLiteral("Error reading property group object name from store.",
                                                pScriptStore->GetName(), ErrorLogger::kFatal);
                      success = false;
                  }
                  if (success && !StringTable.ReadString(*pScriptStore, newGroupInfo.sGroupName)) {
                      rErrorHandler.PostError("Error reading property group name from store.",
                                              pScriptStore->GetName(), ErrorLogger::kFatal);
                      success = false;
                  }
                  if (success && !ReadDocString(newGroupInfo.sDocString)) {
                      rErrorHandler.PostError("Error reading property group doc string from store.",
                                              pScriptStore->GetName(), ErrorLogger::kFatal);
                      success = false;
                  }
              } else {
                  success = StringTable.SkipString(*pScriptStore) && StringTable.SkipString(*pScriptStore) &&
                            StringTable.SkipString(*pScriptStore);
                  if (!success)
                      rErrorHandler.PostLiteral("Error skipping debug information.", pScriptStore->GetName(),
                                                ErrorLogger::kFatal);
              }
              if (success) {
                  uint32_t flags;
                  if (pScriptStore->Read(flags) == kSuccess)
                      newGroupInfo.uiUserFlags = flags;
                  else {
                      rErrorHandler.PostLiteral("Error reading property group user-flags from store.",
                                                pScriptStore->GetName(), ErrorLogger::kFatal);
                      success = false;
                  }
              }
              uint16_t propertyCount = 0;
              uint16_t propertyWord;
              if (success) {
                  if (pScriptStore->Read(propertyWord) == kSuccess)
                      propertyCount = propertyWord;
                  else {
                      rErrorHandler.PostLiteral("Error reading property group property count from store.",
                                                pScriptStore->GetName(), ErrorLogger::kFatal);
                      success = false;
                  }
              }
              const bool keep = (ucLoadFlags & kLoadDebugInfo) && newGroupInfo.sObjectName == asObjectName;
              if (keep)
                  newGroupInfo.Properties.Reserve(propertyCount);
              for (uint32_t i = 0; success && i < propertyCount; ++i) {
                  if (keep) {
                      BSFixedString spropertyName;
                      if (!StringTable.ReadString(*pScriptStore, spropertyName)) {
                          rErrorHandler.PostLiteral("Error reading property group property name from store.",
                                                    pScriptStore->GetName(), ErrorLogger::kFatal);
                          success = false;
                      } else if (alreadyGroupedProperties.Contains(spropertyName)) {
                          rErrorHandler.PostWarning(DuplicateMember<PropertyGroupInfo>(spropertyName, newGroupInfo), pScriptStore->GetName());
                      } else {
                          newGroupInfo.Properties.PushBack(spropertyName);
                          alreadyGroupedProperties.Insert(spropertyName);
                      }
                  } else if (!StringTable.SkipString(*pScriptStore)) {
                      rErrorHandler.PostLiteral("Error skipping debug information.", pScriptStore->GetName(),
                                                ErrorLogger::kFatal);
                      success = false;
                  }
              }
              if (keep) {
                  if (alreadyDefinedGroups.Contains(newGroupInfo.sGroupName)) {
                      rErrorHandler.PostWarning(DuplicateRecord<PropertyGroupInfo>(newGroupInfo), pScriptStore->GetName());
                  } else {
                      alreadyDefinedGroups.Insert(newGroupInfo.sGroupName);
                      PropertyGroupInfo* entry = AllocateDebugRecord<PropertyGroupInfo>();
                      entry->Swap(newGroupInfo);
                      debug.PropertyGroups.PushBack(entry);
                  }
              }
          }
      }
      if (success && !VersionOlderThan(3, 7)) {
          uint16_t structCount = 0;
          if (pScriptStore->Read(structCount) != kSuccess) {
              rErrorHandler.PostLiteral("Error reading struct order count from store.", pScriptStore->GetName(),
                                        ErrorLogger::kFatal);
              success = false;
          }
          BSTScrapSet<BSFixedString> alreadyDefinedStructs;
          if (ucLoadFlags & kLoadDebugInfo)
              debug.StructOrders.Reserve(structCount);
          for (uint32_t i = 0; success && i < structCount; ++i) {
              StructOrderInfo newStructOrderInfo;
              if (ucLoadFlags & kLoadDebugInfo) {
                  if (!StringTable.ReadString(*pScriptStore, newStructOrderInfo.sObjectName)) {
                      rErrorHandler.PostLiteral("Error reading struct order object name from store.",
                                                pScriptStore->GetName(), ErrorLogger::kFatal);
                      success = false;
                  }
                  if (success && !StringTable.ReadString(*pScriptStore, newStructOrderInfo.sStructName)) {
                      rErrorHandler.PostLiteral("Error reading struct order struct name from store.",
                                                pScriptStore->GetName(), ErrorLogger::kFatal);
                      success = false;
                  }
              } else {
                  success = StringTable.SkipString(*pScriptStore) && StringTable.SkipString(*pScriptStore);
                  if (!success)
                      rErrorHandler.PostLiteral("Error skipping debug information.", pScriptStore->GetName(),
                                                ErrorLogger::kFatal);
              }
              uint16_t variableCount = 0;
              if (success) {
                  if (pScriptStore->Read(variableCount) != kSuccess) {
                      rErrorHandler.PostLiteral("Error reading struct order var count from store.",
                                                pScriptStore->GetName(), ErrorLogger::kFatal);
                      success = false;
                  }
              }
              const uint8_t keep = (ucLoadFlags & kLoadDebugInfo) && newStructOrderInfo.sObjectName == asObjectName;
              BSTScrapSet<BSFixedString> alreadyOrderedVars;
              if (keep)
                  newStructOrderInfo.Variables.Reserve(variableCount);
              for (uint32_t i = 0; success && i < variableCount; ++i) {
                  if (keep) {
                      BSFixedString svarName;
                      if (!StringTable.ReadString(*pScriptStore, svarName)) {
                          rErrorHandler.PostLiteral("Error reading struct order var name from store.",
                                                    pScriptStore->GetName(), ErrorLogger::kFatal);
                          success = false;
                      } else if (alreadyOrderedVars.Contains(svarName)) {
                          BSScript_ErrorLogger_PostError_lambda_73eb13ee(rErrorHandler, DuplicateMember<StructOrderInfo>(svarName, newStructOrderInfo), pScriptStore->GetName(), ErrorLogger::kWarning);
                      } else {
                          newStructOrderInfo.Variables.PushBack(svarName);
                          alreadyOrderedVars.Insert(svarName);
                      }
                  } else if (!StringTable.SkipString(*pScriptStore)) {
                      rErrorHandler.PostError("Error skipping debug information.", pScriptStore->GetName(),
                                              ErrorLogger::kFatal);
                      success = false;
                  }
              }
              if (keep) {
                  if (alreadyDefinedStructs.Contains(newStructOrderInfo.sStructName)) {
                      rErrorHandler.PostWarning(DuplicateRecord<StructOrderInfo>(newStructOrderInfo), pScriptStore->GetName());
                  } else {
                      alreadyDefinedStructs.Insert(newStructOrderInfo.sStructName);
                      StructOrderInfo* entry = AllocateDebugRecord<StructOrderInfo>();
                      entry->Swap(newStructOrderInfo);
                      debug.StructOrders.PushBack(entry);
                  }
              }
          }
      }
    }
    return success;
}
