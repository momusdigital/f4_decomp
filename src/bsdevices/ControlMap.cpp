// Functions of bsdevices/ControlMap in the original source (src: PDB 1.10.155).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSReadWriteLock.h"
#include "BSTArray.h"
#include <new>
#include "BSFixedString.h"
#include <stdint.h>
#include "BSSpinLock.h"
#include <type_traits>
#include <intrin.h>
#include "shared/CountedList.h"
#include "shared/FixedString.h"
#include "Setting.h"
#include "shared/Scratch.h"
#include "BSTSingletonSDM.h"
#include "shared/BSTArrayConstIterator.h"
#include "BSTArray_inst.h"
#include "types/BSFixedStringCS.h"
#include "types/ControlMap.h"
#include "enums/INPUT_DEVICE.h"
#include "enums/UserEvents.h"

// @f4 0x141b27830  bsdevices/ControlMap.cpp:51
namespace ns_ControlMap_ctor {
class ControlMap;

extern __declspec(thread) uint32_t etMemContextS;
extern ControlMap* BSTSingletonSDMBase_pinstanceS_ControlMap;
extern const char ControlMapString[];

extern "C" void BSTArrayHeapAllocator_ctor(void* allocator);
extern "C" void BSTArrayBase_ctor(void* array);
extern "C" bool BSTArrayBase_SetAllocSize(void* array, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize, uint32_t growth);

class ControlMap {
public:
    class InputContext;
    struct ArrayStorage {
        BSTArrayHeapAllocator heap;
        BSTArrayBase base;
    };
    ControlMap() throw();
    void LoadRemappingsFromFile();
    void RefreshLinkedMappings();
protected:
    void DoLoadControlMapFile(const char* fileName);
public:
    uint64_t singletonBase;
    InputContext* pControlMapA[33];
    ArrayStorage LinkedMappingsA;
    ArrayStorage ContextPriorityStack;
    unsigned char byTextEntryCount;
    bool bIgnoreKeyboardMouse;
    bool bIgnoreActivateDisabledEvents;
    int pcGamePadMapType;
};

// Saves the thread-local context word and restores it at end of scope.
class ControlMapContextGuard {
public:
    ControlMapContextGuard() : m_saved(etMemContextS) { etMemContextS = 0x56; }
    ~ControlMapContextGuard() throw() { etMemContextS = m_saved; }
private:
    uint32_t m_saved;
};

// src: PC_PDB_2019 0x141b27830
ControlMap::ControlMap() throw()
{
    BSTSingletonSDMBase_pinstanceS_ControlMap = this;
    BSTArrayHeapAllocator_ctor(&LinkedMappingsA.heap);
    BSTArrayBase_ctor(&LinkedMappingsA.base);
    ArrayStorage* contextStack = &ContextPriorityStack;
    BSTArrayHeapAllocator_ctor(&contextStack->heap);
    BSTArrayBase_ctor(&contextStack->base);
    byTextEntryCount = 0;
    bIgnoreKeyboardMouse = false;
    bIgnoreActivateDisabledEvents = false;
    ControlMapContextGuard guard;
    memset(pControlMapA, 0, sizeof(pControlMapA));
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&contextStack->heap);
    BSTArrayBase_SetAllocSize(&contextStack->base, functor, contextStack->heap.capacity, 0x10, 4);
    DoLoadControlMapFile(ControlMapString);
    if (pControlMapA[0]) {
        LoadRemappingsFromFile();
    }
    RefreshLinkedMappings();
    pcGamePadMapType = 0;
}
}   // namespace ns_ControlMap_ctor

// @f4 0x141b27960  bsdevices/ControlMap.cpp:85
namespace ns_ControlMap_dtor {
// Destructor of a singleton manager (class name unknown): shuts it down (ControlMap_ClearControlMap), destroys its array (+0x128)
// and its member at +0x110 (BSTArray_ControlMap_LinkedMapping_BSTArrayHeapAllocator_dtor), then the singleton base clears the instance pointer (BSTSingletonSDMBase_pinstanceS_ControlMap).

void BSTArrayBase_dtor(BSTArrayBase* base) throw();                     // ~BSTArrayBase
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator) throw();       // ~BSTArrayHeapAllocator

struct Manager;
extern Manager* BSTSingletonSDMBase_pinstanceS_ControlMap;   // the singleton instance

// src: modding community (BSTSingletonSDM-style base: forgets the instance when destroyed)
struct SingletonBase
{
    ~SingletonBase() throw() { BSTSingletonSDMBase_pinstanceS_ControlMap = 0; }
};

struct Member
{
    ~Member() throw() { BSTArray_ControlMap_LinkedMapping_BSTArrayHeapAllocator_dtor(); }
    void BSTArray_ControlMap_LinkedMapping_BSTArrayHeapAllocator_dtor() throw();

    char unk00[0x18];
};

struct PodArray
{
    ~PodArray() throw()
    {
        if (allocator.data) {
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
        BSTArrayHeapAllocator_dtor(&allocator);
    }

    BSTArrayHeapAllocator allocator;   // 00
    BSTArrayBase base;                 // 10
};

struct Manager : SingletonBase
{
    ~Manager();
    void ControlMap_ClearControlMap() throw();

    char unk000[0x110];
    Member member;   // 110
    PodArray items;  // 128
};

Manager::~Manager()
{
    ControlMap_ClearControlMap();
}
}   // namespace ns_ControlMap_dtor

// @f4 0x141b27d50  bsdevices/ControlMap.cpp:632
namespace ns_ControlMap_RemapButton {

void     BSFixedString_ctor(Scratch* scratch); // constructor
void     BSFixedString_dtor(Scratch* scratch); // destructor
uint32_t BSFixedString_QLength(Scratch* scratch);

struct Source;

struct ControlMap
{
    bool ControlMap_DoRemapButton(const void* source, uint32_t pass, uint32_t limit, Scratch* scratch, uint32_t* next);
    bool ControlMap_RemapButton(Source* source, uint32_t pass, int limit);
};

// Runs one pass over the source.  For passes 0 and 1 a successful run is followed by the opposite pass, and
// then by a pass over whatever that left in the scratch buffer.
bool ControlMap::ControlMap_RemapButton(Source* aEventID, uint32_t pass, int aiButtonID)
{
    Scratch nameMatch;
    BSFixedString_ctor(&nameMatch);
    uint32_t next = 0xFF;
    bool result;
    if (pass > 1)
    {
        result = ControlMap_DoRemapButton(aEventID, pass, aiButtonID, &nameMatch, &next);
    }
    else
    {
        uint32_t other = pass == 0;
        result = ControlMap_DoRemapButton(aEventID, pass, aiButtonID, &nameMatch, &next);
        if (result)
        {
            ControlMap_DoRemapButton(aEventID, other, 0xFF, &nameMatch, &next);
            if (BSFixedString_QLength(&nameMatch) && next != 0xFF)
            {
                ControlMap_DoRemapButton(&nameMatch, other, next, &nameMatch, &next);
            }
        }
    }
    BSFixedString_dtor(&nameMatch);
    return result;
}
}   // namespace ns_ControlMap_RemapButton

// @f4 0x141b28080  bsdevices/ControlMap.cpp:494
namespace ns_ControlMap_LoadRemappingsFromFile {
struct UserEventMapping
{
    BSFixedString EventID;             // +0x00
    int iInputKey;                     // +0x08
    unsigned __int8 byIndexInContext;  // +0x0C
    bool bRemappable;                  // +0x0D
    bool bLinked;                      // +0x0E
    int eUserEventGroupFlag;           // +0x10
};

// BSTArray<ControlMap::UserEventMapping, BSTArrayHeapAllocator>: the allocator block first, then the element count.
struct UserEventMappingArray : BSTArrayHeapAllocator, BSTArrayBase
{
};

struct InputContext
{
    UserEventMappingArray DeviceMappings[3];  // +0x00
};

struct ControlMap
{
    char singletonGap;                        // +0x00, storage of the singleton base
    InputContext* pControlMapA[33]; // +0x08
};

// BSFile: an NiBinaryStream/NiFile specialized for the game's files.  src: PDB 1.10.155
struct BSFile;

struct BSFileVtbl
{
    void* dtr;                                                                          // +0x00
    void* isValid;                                                                      // +0x08
    void* Seek;                                                                         // +0x10
    void* GetPosition;                                                                  // +0x18
    void* GetBufferInfo;                                                                // +0x20
    unsigned __int64 (*DoRead)(BSFile* file, void* buffer, unsigned __int64 bytes);      // +0x28
    unsigned __int64 (*DoWrite)(BSFile* file, const void* buffer, unsigned __int64 bytes); // +0x30
};

struct BSFile
{
    const BSFileVtbl* vtable;                 // +0x00
    unsigned __int64 m_uiAbsoluteCurrentPos;  // +0x08
    char m_fileState[0x1A0];                  // +0x10, the rest of the NiFile/BSFile state
};

typedef int (*UserEventMappingCompare)(const UserEventMapping& left, const UserEventMapping& right);

// Callees.  src: PDB 1.10.155
void BSFile_ctor_char(BSFile* file, const char* fileName, int mode, unsigned int flags, bool async);
unsigned __int64 BSFile_GetFileSize(BSFile* file);
void BSFile_Close(BSFile* file);
void BSFile_dtor(BSFile* file);
void ControlMap_SetMappings(ControlMap* controlMap, int device, const unsigned __int8* buffer, unsigned int size);
void ControlMap_RefreshLinkedMappings(ControlMap* controlMap);
int ControlMap_MappingsValueCompFunc(const UserEventMapping& left, const UserEventMapping& right);
unsigned int ArrayPartitionRecursive_ControlMap(UserEventMappingArray* mappings, UserEventMappingCompare* compare, unsigned int first, unsigned int last);
void ArrayQuickSortRecursive_ControlMap(UserEventMappingArray* mappings, UserEventMappingCompare* compare, unsigned int first, unsigned int last);
void memset_2(void* dest, int value, unsigned __int64 count);

// Globals.  src: PDB 1.10.155
extern char BSUtilities_pPersonalPath[];          // BSUtilities::pPersonalPath
extern const char* sControlsRemapFile_uValue_str;     // sControlsRemapFile.uValue.str

// ControlMap::LoadRemappingsFromFile  // src: PDB 1.10.155
void __fastcall ControlMap_LoadRemappingsFromFile(ControlMap* controlMap)
{
    BSFile remapFile;
    unsigned __int8 pbufferA[512];
    char customMappingFile[272];
    UserEventMappingCompare compare;

    strcpy_s(customMappingFile, 0x104, BSUtilities_pPersonalPath);
    strcat_s(customMappingFile, 0x104, sControlsRemapFile_uValue_str);

    BSFile_ctor_char(&remapFile, customMappingFile, 0, 0x2800, false);
    if (BSFile_GetFileSize(&remapFile) != 0)
    {
        pbufferA[0] = 0;
        memset_2(&pbufferA[1], 0, 0x1FF);

        unsigned int device = 0;
        do
        {
            remapFile.m_uiAbsoluteCurrentPos += remapFile.vtable->DoRead(&remapFile, pbufferA, 3);
            unsigned __int16 length = (unsigned __int16)((pbufferA[1] << 8) | pbufferA[2]);
            remapFile.m_uiAbsoluteCurrentPos += remapFile.vtable->DoRead(&remapFile, &pbufferA[3], length - 3);

            ControlMap_SetMappings(controlMap, device, pbufferA, 0x200);
            ControlMap_RefreshLinkedMappings(controlMap);

            InputContext* context = controlMap->pControlMapA[0];
            compare = ControlMap_MappingsValueCompFunc;
            UserEventMappingArray* mappings = &context->DeviceMappings[device];
            unsigned int size = mappings->size;
            if (size > 1)
            {
                unsigned int last = size - 1;
                if (last != 0)
                {
                    unsigned int pivot = ArrayPartitionRecursive_ControlMap(mappings, &compare, 0, last);
                    if (pivot != 0)
                        ArrayQuickSortRecursive_ControlMap(mappings, &compare, 0, pivot - 1);
                    if (pivot < mappings->size - 1)
                        ArrayQuickSortRecursive_ControlMap(mappings, &compare, pivot + 1, last);
                }
            }
            ++device;
        } while (device < 3);

        BSFile_Close(&remapFile);
    }
    BSFile_dtor(&remapFile);
}
}   // namespace ns_ControlMap_LoadRemappingsFromFile

// @f4 0x141b282b0  bsdevices/ControlMap.cpp:619


extern unsigned char ControlMapString[];
void ControlMap_DoLoadControlMapFile(void*, void*);

void ControlMap::ClearRemappings()
{
    ControlMap_DoLoadControlMapFile(this, ControlMapString);
}


// @f4 0x141b285a0  bsdevices/ControlMap.cpp:809
namespace ns_ControlMap_PushInputContext {

extern BSReadWriteLock nsControlMap_ContextArrayLock;   // guards the input context stack

namespace UserEvents
{
    enum INPUT_CONTEXT_ID
    {
        ICID_MAIN_GAMEPLAY = 0,
        ICID_CONSOLE = 6,
        ICID_COUNT = 0x21,
    };
}

// src: modding community (BSTArray over the shared allocator and base)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    __declspec(noalias) bool Insert(unsigned int auiIndex, const T& arItem);

    T& operator[](unsigned int auiIndex) { return static_cast<T*>(Allocator::data)[auiIndex]; }
    T& Last() { return (*this)[size - 1]; }

    void Push(const T& arItem)
    {
        const T kItem = arItem;
        BSTArrayAllocatorFunctor<Allocator> kAllocFunctor(this);
        const uint32_t uiIndex = AddUninitialized(kAllocFunctor, Allocator::capacity, sizeof(T));
        if (uiIndex != (uint32_t)-1)
            new (&static_cast<T*>(Allocator::data)[uiIndex]) T(kItem);
    }
};

// src: PC_PDB_2019 (ControlMap: ContextPriorityStack at 0x128)
class ControlMap
{
public:
    enum
    {
        MAX_CONTEXT_DEPTH = 16,
    };

    void PushInputContext(UserEvents::INPUT_CONTEXT_ID aeNewActiveContext);

    char cData000[0x128];
    BSTArray<UserEvents::INPUT_CONTEXT_ID> ContextPriorityStack;   // 0x128
};

// Pushes an input context (at most 16 deep). Main gameplay goes to the bottom, and a context pushed while the console
// is on top goes beneath the console.
// src: PC_PDB_2019 0x141b285a0
void ControlMap::PushInputContext(UserEvents::INPUT_CONTEXT_ID aeNewActiveContext)
{
    const UserEvents::INPUT_CONTEXT_ID eNewContext = aeNewActiveContext;
    nsControlMap_ContextArrayLock.LockForWrite();
    if (ContextPriorityStack.size < MAX_CONTEXT_DEPTH && eNewContext < UserEvents::ICID_COUNT)
    {
        if (ContextPriorityStack.size && eNewContext == UserEvents::ICID_MAIN_GAMEPLAY)
            ContextPriorityStack.Insert(0, aeNewActiveContext);
        else if (ContextPriorityStack.size && ContextPriorityStack.Last() == UserEvents::ICID_CONSOLE)
            ContextPriorityStack.Insert(ContextPriorityStack.size - 1, aeNewActiveContext);
        else
            ContextPriorityStack.Push(eNewContext);
    }
    nsControlMap_ContextArrayLock.UnlockWrite();
}
}   // namespace ns_ControlMap_PushInputContext

// @f4 0x141b287b0  bsdevices/ControlMap.cpp:868
void ControlMap_PushInputContext(void* a, void* b);
void ControlMap_PopInputContext(void* a, void* b);

// src: reasoned; picks ControlMap_PushInputContext or ControlMap_PopInputContext by the flag. Name unknown.
void ControlMap_SetInputContext(void* a, void* b, bool flag)
{
    if (flag) {
        ControlMap_PushInputContext(a, b);
    } else {
        ControlMap_PopInputContext(a, b);
    }
}

// @f4 0x141b287d0  bsdevices/ControlMap.cpp:947
namespace ns_ControlMap_IsEventDefined {
// src: PC_PDB_2019
namespace BSStringPool {
class Entry;
}

// src: PC_PDB_2019
class BSFixedString {
public:
    BSFixedString() throw();
    ~BSFixedString() throw();
    BSFixedString& operator=(const BSFixedString& rhs) throw();

    BSStringPool::Entry* pData;
};


extern BSReadWriteLock nsControlMap_ContextArrayLock;

// src: PC_PDB_2019 (scoped read lock type)
struct BSAutoReadLock {
    explicit BSAutoReadLock(BSReadWriteLock& lock) : lock(lock) { lock.LockForRead(); }
    ~BSAutoReadLock() { lock.UnlockRead(); }

private:
    BSReadWriteLock& lock;
};


template <class Traits>
struct BSTSingletonSDMBase : Traits {};


// src: PC_PDB_2019
namespace UserEvents {
enum INPUT_CONTEXT_ID : int;
}


// src: PC_PDB_2019 (array type); reasoned iterator names
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    class reverse_iterator {
    public:
        explicit reverse_iterator(T* current) : current(current) {}
        ~reverse_iterator() {}

        bool operator!=(const reverse_iterator& rhs) const { return current != rhs.current; }
        const T& operator*() const { return *current; }
        reverse_iterator& operator++() {
            --current;
            return *this;
        }

    private:
        T* current;
    };

    T* begin() const {
        if (!size) {
            return 0;
        }
        return static_cast<T*>(this->data);
    }

    T* end() const {
        if (!size) {
            return 0;
        }
        return static_cast<T*>(this->data) + size;
    }

    T* last() const {
        if (!size) {
            return 0;
        }
        return static_cast<T*>(this->data) + (size - 1);
    }

    T* beforeBegin() const {
        if (!size) {
            return 0;
        }
        return static_cast<T*>(this->data) - 1;
    }
};

// src: PC_PDB_2019 (class and member names); reasoned mapping fields
class ControlMap {
public:
    bool IsEventDefined(const BSFixedString& arSearchString);

private:
    struct UserEventMapping {
        BSFixedString eventID;
        uint32_t inputKey;
        bool remappable;
        bool linked;
        bool userEventCombo;
        int32_t userEventGroupFlag;

        UserEventMapping()
            : inputKey(UINT32_MAX), remappable(false), linked(false), userEventCombo(false), userEventGroupFlag(-1) {}
    };

    struct InputContext {
        BSTArray<UserEventMapping> deviceMappings[3];
    };

    static bool FindMapping(const InputContext* context, int device, const BSFixedString& searchString,
                            UserEventMapping& result) {
        if (context) {
            const BSTArray<UserEventMapping>* mappings = &context->deviceMappings[device];
            typedef BSTArrayConstIterator<UserEventMapping> Iterator;
            for (Iterator mapping(mappings->begin()), end(mappings->end()); mapping != end; ++mapping) {
                if ((*mapping).eventID.pData == searchString.pData) {
                    result = *mapping;
                    return true;
                }
            }
        }
        return false;
    }

    struct LinkedMapping;

    BSTSingletonSDM<ControlMap, BSTSingletonSDMOpStaticBuffer> singleton;
    InputContext* pControlMapA[33];
    BSTArray<LinkedMapping> LinkedMappingsA;
    BSTArray<UserEvents::INPUT_CONTEXT_ID> ContextPriorityStack;
};

// src: PC_PDB_2019 0x141b287d0
bool ControlMap::IsEventDefined(const BSFixedString& arSearchString) {
    BSAutoReadLock lock(nsControlMap_ContextArrayLock);
    UserEventMapping unused;
    bool found = false;
    for (unsigned int device = 0; !found && device < 3; ++device) {
        typedef BSTArray<UserEvents::INPUT_CONTEXT_ID>::reverse_iterator ReverseIterator;
        for (ReverseIterator context(ContextPriorityStack.last());
             !found && context != ReverseIterator(ContextPriorityStack.beforeBegin()); ++context) {
            found = FindMapping(pControlMapA[*context], device, arSearchString, unused);
        }
    }
    return found;
}
}   // namespace ns_ControlMap_IsEventDefined

// @f4 0x141b28970  bsdevices/ControlMap.cpp:963
void ControlMap_SetTextEntryMode(uint64_t self, uint64_t abAllow)
{
    if (!(static_cast<uint8_t>(abAllow) == 0)) {
        *reinterpret_cast<uint8_t*>(self + 0x140) = (*reinterpret_cast<const uint8_t*>(self + 0x140) + 1);
        return;
    }
    const uint8_t value1 = *reinterpret_cast<const uint8_t*>(self + 0x140);
    if (!(static_cast<uint8_t>(static_cast<uint32_t>(value1)) == 0)) {
        *reinterpret_cast<uint8_t*>(self + 0x140) = (static_cast<uint8_t>(static_cast<uint32_t>(value1)) - 1);
        return;
    }
    return;
}

// @f4 0x141b289a0  bsdevices/ControlMap.cpp:976
namespace ns_ControlMap_GetButtonNameFromUserEvent {
class BSFixedString {
public:
  BSFixedString() throw();
  ~BSFixedString() throw();
  BSFixedString &operator=(const BSFixedString &aRhs) throw();
  bool operator==(const BSFixedString &aRhs) const { return pData == aRhs.pData; }
  const char *pData;
};
enum INPUT_DEVICE {};
namespace UserEvents {
enum INPUT_CONTEXT_ID {};
}
class BSInputDeviceManager {
public:
  bool GetButtonNameFromID(INPUT_DEVICE aeDevice, int aiButtonID,
                           BSFixedStringCS &arOutName) const throw();
};
extern BSInputDeviceManager *BSTSingletonSDMBase_pinstanceS_BSInputDeviceManager;

class ControlMap {
public:
  struct UserEventMapping {
    BSFixedString eventID;
    int inputKey;
    unsigned char byIndexInContext;
    bool remappable;
    bool linked;
    int userEventGroupFlag;
    UserEventMapping()
        : inputKey(-1), byIndexInContext(0), remappable(false), linked(false),
          userEventGroupFlag(-1) {}
  };
  struct MappingArray : BSTArrayHeapAllocator, BSTArrayBase {
    UserEventMapping *begin() const {
      return size == 0 ? 0 : static_cast<UserEventMapping *>(data);
    }
    UserEventMapping *end() const {
      return size == 0 ? 0 : static_cast<UserEventMapping *>(data) + size;
    }
  };
  struct InputContext {
    MappingArray deviceMappings[3];
  };
  char singleton[8];
  InputContext *pControlMapA[33];
  __forceinline bool GetMappingFromEventName(const BSFixedString &arEventID,
                               INPUT_DEVICE aeDevice,
                               UserEvents::INPUT_CONTEXT_ID aeContext,
                               UserEventMapping &arMapping) const {
    InputContext *pContext = pControlMapA[aeContext];
    if (pContext) {
      for (UserEventMapping &mapping : pContext->deviceMappings[aeDevice]) {
        if (mapping.eventID == arEventID) {
          arMapping = mapping;
          if (arMapping.inputKey != 0xFF)
            return true;
          break;
        }
      }
    }
    return false;
  }
  bool GetButtonNameFromUserEvent(const BSFixedString &arUserEvent,
                                  INPUT_DEVICE aeDevice,
                                  unsigned int aInputContextIdx,
                                  BSFixedStringCS &arButtonName);
};

// src: PC_PDB_2019 0x141b289a0
bool ControlMap::GetButtonNameFromUserEvent(const BSFixedString &arUserEvent,
                                            INPUT_DEVICE aeDevice,
                                            unsigned int aInputContextIdx,
                                            BSFixedStringCS &arButtonName) {
  UserEventMapping foundMapping;
  bool bFound = false;
  if (aInputContextIdx <= 32)
    bFound = GetMappingFromEventName(
        arUserEvent, aeDevice, (UserEvents::INPUT_CONTEXT_ID)aInputContextIdx,
        foundMapping);
  if (!bFound) {
    for (unsigned int i = 0; !bFound && i < 33; ++i)
      bFound = GetMappingFromEventName(arUserEvent, aeDevice,
                                       (UserEvents::INPUT_CONTEXT_ID)i,
                                       foundMapping);
  }
  if (bFound)
    BSTSingletonSDMBase_pinstanceS_BSInputDeviceManager->GetButtonNameFromID(aeDevice, foundMapping.inputKey,
                                       arButtonName);
  return bFound;
}
}   // namespace ns_ControlMap_GetButtonNameFromUserEvent

// @f4 0x141b28b90  bsdevices/ControlMap.cpp:241
namespace ns_ControlMap_RefreshLinkedMappings {
struct InputName {
  const char *text;
};
extern void BSFixedString_ctor(InputName *);
extern void BSFixedString_operator_assign(InputName *, const InputName *);
extern void BSFixedString_dtor(InputName *);
template <class T> struct InputArray {
  BSTArrayHeapAllocator storage;
  BSTArrayBase entries;
  bool empty() const { return entries.size == 0; }
  T *begin() const { return empty() ? 0 : static_cast<T *>(storage.data); }
  T *end() const {
    return empty() ? 0 : static_cast<T *>(storage.data) + entries.size;
  }
};
struct UserEventMapping {
  InputName event;
  int key;
  unsigned char index, remappable;
  bool linked;
  int group;
  void init() {
    BSFixedString_ctor(&event);
    key = -1;
    index = remappable = 0;
    linked = false;
    group = -1;
  }
  void assign(const UserEventMapping &rhs) {
    BSFixedString_operator_assign(&event, &rhs.event);
    key = rhs.key;
    index = rhs.index;
    remappable = rhs.remappable;
    linked = rhs.linked;
    group = rhs.group;
  }
};
struct LinkedMapping {
  InputName destination;
  int context, device, sourceContext;
  InputName source;
};
typedef InputArray<UserEventMapping> MappingArray;
typedef int (*MappingCompare)(const UserEventMapping &,
                              const UserEventMapping &);
extern int ControlMap_MappingsValueCompFunc(const UserEventMapping &, const UserEventMapping &);
extern unsigned ArrayPartitionRecursive_ControlMap(MappingArray *, MappingCompare &, unsigned,
                              unsigned);
extern void ArrayQuickSortRecursive_ControlMap(MappingArray *, MappingCompare &, unsigned, unsigned);
static inline void sortMappings(MappingArray &mappings,
                                MappingCompare compare) {
  if (mappings.entries.size > 1) {
    unsigned last = mappings.entries.size - 1;
    if (last > 0) {
      unsigned pivot = ArrayPartitionRecursive_ControlMap(&mappings, compare, 0, last);
      if (pivot > 0)
        ArrayQuickSortRecursive_ControlMap(&mappings, compare, 0, pivot - 1);
      if (pivot < mappings.entries.size - 1)
        ArrayQuickSortRecursive_ControlMap(&mappings, compare, pivot + 1, last);
    }
  }
}
struct InputContext {
  MappingArray device[3];
};
struct ControlMap {
  void *eventState;
  InputContext *contexts[33];
  InputArray<LinkedMapping> links;
  bool find(UserEventMapping &result, const LinkedMapping &link) const {
    InputContext *context = contexts[link.sourceContext];
    if (context) {
      for (UserEventMapping &mapping : context->device[link.device]) {
        if (mapping.event.text == link.source.text) {
          result.assign(mapping);
          return true;
        }
      }
    }
    return false;
  }
  void RefreshLinkedMappings();
};
// src: REASONED, resolve linked user events for each input context and device.
void ControlMap::RefreshLinkedMappings() {
  for (unsigned i = 0; i < 33; ++i) {
    for (unsigned short device = 0; device < 3; ++device) {
      if (contexts[i]) {
        for (UserEventMapping &mapping : contexts[i]->device[device]) {
          if (mapping.linked)
            mapping.key = 0x7fffffff;
        }
      }
    }
  }
  for (LinkedMapping &link : links) {
    for (UserEventMapping &mapping :
         contexts[link.context]->device[link.device]) {
      UserEventMapping linkFromMapping;
      linkFromMapping.init();
      if (mapping.event.text == link.destination.text &&
          mapping.key == 0x7fffffff && find(linkFromMapping, link)) {
        mapping.key = linkFromMapping.key;
        sortMappings(contexts[link.context]->device[link.device],
                     ControlMap_MappingsValueCompFunc);
        BSFixedString_dtor(&linkFromMapping.event);
        break;
      }
      BSFixedString_dtor(&linkFromMapping.event);
    }
  }
}
}   // namespace ns_ControlMap_RefreshLinkedMappings

// @f4 0x141b28e60  bsdevices/ControlMap.cpp:605
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_Deallocate(uint64_t, uint64_t, uint64_t);
extern void MemoryManager_UpdateInitState(uint64_t, uint64_t);
extern void BSTArrayHeapAllocator_Deallocate(uint64_t);
extern void ControlMap_InputContext_dtor(uint64_t);
extern void BSFixedString_dtor(uint64_t);

void ControlMap_ClearControlMap(int64_t self)
{
  int64_t *value1;
  int64_t value2;
  int64_t value3;
  uint64_t value4;
  int64_t *value5;

  value3 = 0x21;
  value5 = (int64_t *)(self + 8);
  do {
    value1 = (int64_t *)*value5;
    if (value1 != (int64_t *)0x0) {
      value2 = *value1;
      if (value2 != 0) {
        if (*(uint32_t *)(value1 + 2) != 0) {
          value4 = (uint64_t)*(uint32_t *)(value1 + 2);
          do {
            BSFixedString_dtor((uint64_t)(value2));
            value2 = value2 + 0x18;
            value4 = value4 - 1;
          } while (value4 != 0);
        }
        BSTArrayHeapAllocator_Deallocate((uint64_t)(value1));
        *(uint32_t *)(value1 + 2) = 0;
      }
      value2 = *value5;
      if (value2 != 0) {
        ControlMap_InputContext_dtor((uint64_t)(value2));
        if (MemoryManager_Instance_uiinitFence != 2) {
          MemoryManager_UpdateInitState((uint64_t)(MemoryManager_Instance_cbuffer), (uint64_t)(&MemoryManager_Instance_uiinitFence));
        }
        MemoryManager_Deallocate((uint64_t)(MemoryManager_Instance_cbuffer), (uint64_t)(value2), (uint64_t)(0));
      }
    }
    value5 = value5 + 1;
    value3 = value3 + -1;
  } while (value3 != 0);
  memset((void *)((int64_t *)(self + 8)), (int)(0), (size_t)(0x108));
  return;
}

// @f4 0x141b29a90  bsdevices/ControlMap.cpp:776
namespace ns_ControlMap_IsValidUserEvent {
// ControlMap_IsValidUserEvent: 250 bytes. ControlMap::IsValidUserEvent
// src: PDB 1.10.155 (ControlMap::IsValidUserEvent)

extern const char str_Cursor[];         // "Cursor"
extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_BSInputEnableManager;
extern unsigned __int64 UserEvents_QCursor_CursorStr;
extern unsigned UserEvents_QCursor_local_static_guard;

void __fastcall BSFixedString_ctor_char(unsigned __int64* a1, const char* a2);
bool __fastcall BSInputEnableManager_UserEventEnabled(unsigned __int64 a1, unsigned int a2);
bool __fastcall BSInputEnableManager_OtherEventEnabled(unsigned __int64 a1, unsigned int a2);
extern "C" void atexit_UserEvents_QCursor_CursorStr(void);
extern "C" int atexit_atonexit(void (*func)(void));

struct BSFixedString
{
    unsigned __int64 pData;
    unsigned int length;
    unsigned int pad;
};


struct UserEventMapping
{
    BSFixedString EventID;
    unsigned int eUserEventGroupFlag;
};

bool __fastcall ControlMap_IsValidUserEvent(  // src: PDB 1.10.155 (ControlMap::IsValidUserEvent)
    ControlMap* pControlMap,
    const UserEventMapping* arMapping,
    unsigned int aeDevice)
{
    if ((UserEvents_QCursor_local_static_guard & 1) == 0)
    {
        UserEvents_QCursor_local_static_guard |= 1;
        BSFixedString_ctor_char(&UserEvents_QCursor_CursorStr, str_Cursor);
        atexit_atonexit(atexit_UserEvents_QCursor_CursorStr);
    }

    if (arMapping->EventID.pData == UserEvents_QCursor_CursorStr)
    {
        return BSInputEnableManager_OtherEventEnabled(BSTSingletonSDMBase_pinstanceS_BSInputEnableManager, 0x200);
    }

    unsigned int eUserEventGroupFlag = arMapping->eUserEventGroupFlag;

    bool result = ((eUserEventGroupFlag & 0x10) == eUserEventGroupFlag)
        ? true
        : (pControlMap->bIgnoreActivateDisabledEvents && (eUserEventGroupFlag & 4) != 0)
            ? false
            : (pControlMap->bIgnoreKeyboardMouse && aeDevice <= ID_MOUSE)
                ? (eUserEventGroupFlag == 0xFFFFFFFF)
                : ((pControlMap->byTextEntryCount <= 0 || aeDevice != ID_KEYBOARD)
                   && (eUserEventGroupFlag == 0xFFFFFFFF
                    || BSInputEnableManager_UserEventEnabled(BSTSingletonSDMBase_pinstanceS_BSInputEnableManager, eUserEventGroupFlag)));
    return result;
}
}   // namespace ns_ControlMap_IsValidUserEvent

// @f4 0x141b29b90  bsdevices/ControlMap.cpp:923
namespace ns_ControlMap_GetMappingFromEventName {
struct BSFixedString;
void BSFixedString_operator_assign(BSFixedString* string, const BSFixedString* source) throw();

// A pooled, shared string; two equal strings share one entry.  src: modding community
struct BSFixedString {
    BSFixedString& operator=(const BSFixedString& other) throw()
    {
        BSFixedString_operator_assign(this, &other);
        return *this;
    }
    bool operator==(const BSFixedString& other) const throw() { return data == other.data; }

    void* data;
};

// A named item.
struct NamedItem {
    BSFixedString name;
    uint32_t value;
    uint8_t flag0;
    uint8_t flag1;
    uint8_t flag2;
    uint32_t extra;
};

struct InputContext : BSTArrayHeapAllocator, BSTArrayBase {
    NamedItem* begin() throw()
    {
        NamedItem* result = 0;
        if (size) {
            result = static_cast<NamedItem*>(data);
        }
        return result;
    }
    NamedItem* end() throw()
    {
        NamedItem* result = 0;
        if (size) {
            result = static_cast<NamedItem*>(data) + size;
        }
        return result;
    }
};

struct ControlMap {
    bool ControlMap_GetMappingFromEventName(const BSFixedString& name, int32_t group, int32_t list, NamedItem* result) throw();

    uint64_t unk00;
    InputContext* groups[1];
};

// Finds the item with the given name in one list of one group and copies it out; false when it is not there.
bool ControlMap::ControlMap_GetMappingFromEventName(const BSFixedString& arEventName, int32_t aeContext, int32_t aeDevice, NamedItem* arOutMapping) throw()
{
    InputContext* lists = groups[aeContext];
    if (lists) {
        InputContext& items = lists[aeDevice];
        NamedItem* item = items.begin();
        NamedItem* last = items.end();
        for (; item != last; ++item) {
            if (item->name == arEventName) {
                *arOutMapping = *item;
                return true;
            }
        }
    }
    return false;
}
}   // namespace ns_ControlMap_GetMappingFromEventName

// @f4 0x141b29c30  bsdevices/ControlMap.cpp:381
namespace ns_ControlMap_GetMappings {
enum INPUT_DEVICE {
    kInputDevice_Keyboard = 0,
    kInputDevice_Mouse = 1,
    kInputDevice_Gamepad = 2,
    kInputDevice_Total = 4
};

class ControlMap {
public:
    struct UserEventMapping {
        uint64_t eventID;
        int32_t inputKey;
        uint8_t indexInContext;
        bool remappable;
        bool linked;
        uint8_t pad0F;
        int32_t userEventGroupFlag;
        uint32_t pad14;
    };

    template <class T>
    struct MappingArray : public BSTArrayHeapAllocator, public BSTArrayBase {
        T* begin() {
            T* result = 0;
            if (size != 0) {
                result = static_cast<T*>(data);
            }
            return result;
        }
        T* end() {
            T* result = 0;
            if (size != 0) {
                result = static_cast<T*>(data) + size;
            }
            return result;
        }
    };

    struct InputContext {
        MappingArray<UserEventMapping> deviceMappings[kInputDevice_Total];
    };

    uint64_t singletonPad;
    InputContext* pControlMapA[33];

protected:
    unsigned short GetMappings(INPUT_DEVICE aeDevice, unsigned char* apDataArray, unsigned int auiNumBytes);
};

// src: PC_PDB_2019 0x141b29c30
unsigned short ControlMap::GetMappings(INPUT_DEVICE aeDevice, unsigned char* apDataArray, unsigned int auiNumBytes) {
    apDataArray[0] = 5;
    unsigned short length = 3;

    MappingArray<UserEventMapping>& mappings = pControlMapA[0]->deviceMappings[aeDevice];
    UserEventMapping* it = mappings.begin();
    UserEventMapping* end = mappings.end();
    for (; it != end; ++it) {
        if (length >= auiNumBytes) {
            break;
        }
        if (it->remappable) {
            apDataArray[length++] = it->indexInContext;
            apDataArray[length++] = static_cast<unsigned char>((it->inputKey >> 24) & 0xFF);
            apDataArray[length++] = static_cast<unsigned char>((it->inputKey >> 16) & 0xFF);
            apDataArray[length++] = static_cast<unsigned char>((it->inputKey >> 8) & 0xFF);
            apDataArray[length++] = static_cast<unsigned char>(it->inputKey & 0xFF);
        }
    }

    apDataArray[2] = static_cast<unsigned char>(length & 0xFF);
    apDataArray[1] = static_cast<unsigned char>((length >> 8) & 0xF0);
    return length;
}
}   // namespace ns_ControlMap_GetMappings

// @f4 0x141b29d00  bsdevices/ControlMap.cpp:420
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
namespace ns_ControlMap_SetMappings {
#define BSTARRAYHEAP_SPECIAL_MEMBERS

enum INPUT_DEVICE {};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T& operator[](uint32_t index) { return static_cast<T*>(QBuffer())[index]; }
    const T& operator[](uint32_t index) const { return static_cast<const T*>(QBuffer())[index]; }
};

// bodies of the game's out-of-line copies 0x140011fe0 and 0x1400248f0

template <class Traits> struct BSTSingletonSDMBase : Traits, Traits::Allocator {};

class ControlMap : public BSTSingletonSDM<ControlMap, BSTSingletonSDMOpStaticBuffer> {
public:
    struct UserEventMapping {
        BSFixedString EventID;   // name is a guess (compared by MappingsNameEqualsFunc)
        int32_t iInputKey;       // name is a guess (sorted by MappingsValueCompFunc)
        uint8_t ucIndex;         // name is a guess (compared by MappingsIndexEqualsFunc)
        bool bRemappable;        // name is a guess (only these entries are saved and loaded)
        uint16_t uiUnknown0E;    // meaning unknown
        uint32_t uiUnknown10;    // meaning unknown
        uint32_t uiUnknown14;    // meaning unknown
    };

    class InputContext {
    public:
        BSTArray<UserEventMapping, BSTArrayHeapAllocator> DeviceMappingsA[3];   // name is a guess (one per device)
    };

protected:
    void SetMappings(INPUT_DEVICE aeDevice, unsigned char const* apDataArray, unsigned int uiNumBytes);
    static bool MappingsIndexEqualsFunc(const UserEventMapping& arMapping, unsigned char aucIndex);

    InputContext* pControlMapA[33];
};

template <class T, class Func, class Allocator, class Key>
unsigned int Find(const BSTArray<T, Allocator>& arArray, const Key& arKey, unsigned int auiStart, const Func& arFunc)
{
    const unsigned int uiSize = arArray.size;
    unsigned int uiFound = (unsigned int)-1;
    for (unsigned int i = auiStart; i < uiSize && uiFound == (unsigned int)-1; ++i) {
        if (arFunc(arArray[i], arKey))
            uiFound = i;
    }
    return uiFound;
}

// src: PC_PDB_2019 0x141b29d00
void ControlMap::SetMappings(INPUT_DEVICE aeDevice, unsigned char const* apDataArray, unsigned int uiNumBytes)
{
    if (uiNumBytes == 0 || apDataArray == nullptr || apDataArray[0] != 5)
        return;
    if (apDataArray[1] <= 0 && apDataArray[2] <= 0)
        return;

    BSTArray<UserEventMapping, BSTArrayHeapAllocator>& mappings = pControlMapA[0]->DeviceMappingsA[aeDevice];
    unsigned short usPos = 3;
    unsigned short usSize = (unsigned short)((apDataArray[1] << 8) | apDataArray[2]);
    while (usPos < usSize && usPos < uiNumBytes) {
        unsigned char ucIndex = apDataArray[usPos++];
        unsigned char ucByte0 = apDataArray[usPos++];
        unsigned char ucByte1 = apDataArray[usPos++];
        unsigned char ucByte2 = apDataArray[usPos++];
        unsigned char ucByte3 = apDataArray[usPos++];
        int iKey = (((ucByte0 << 8 | ucByte1) << 8 | ucByte2) << 8) | ucByte3;

        unsigned int uiFound = Find(mappings, ucIndex, 0, &MappingsIndexEqualsFunc);
        if (uiFound != (unsigned int)-1 && mappings[uiFound].bRemappable)
            mappings[uiFound].iInputKey = iKey;
    }
}
}   // namespace ns_ControlMap_SetMappings
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")

// @f4 0x141b2a170  bsdevices/ControlMap.cpp:884
class NiObject {
public:
    bool ControlMap_MappingsNameEqualsFunc(const NiObject* other);

    void* vtable;
};

bool NiObject::ControlMap_MappingsNameEqualsFunc(const NiObject* other)
{
    return vtable == other->vtable;
}

// @f4 0x141b2a180  bsdevices/ControlMap.cpp:894
struct Record
{
    unsigned char unk00;
    unsigned char unk01;
    unsigned char unk02;
    unsigned char unk03;
    unsigned char unk04;
    unsigned char unk05;
    unsigned char unk06;
    unsigned char unk07;
    unsigned char unk08;
    unsigned char unk09;
    unsigned char unk0a;
    unsigned char unk0b;
    unsigned char unk0c;
};
bool ControlMap_MappingsIndexEqualsFunc(const Record* record, unsigned char expected)
{
    return record->unk0c == expected;
}

// @f4 0x141b2a190  bsdevices/ControlMap.cpp:904
namespace ns_ControlMap_MappingsValueCompFunc {
// src: reasoned layout: an ordering key at +8
struct UserEventMapping {
    void* unk00;  // 00
    int key;      // 08
};

// src: reasoned; three-way comparison of the two keys (-1, 0, 1). Name unknown.
int ControlMap_MappingsValueCompFunc(const UserEventMapping* aItem1, const UserEventMapping* aItem2)
{
    int result = 0;
    if (aItem1->key < aItem2->key) {
        result = -1;
    } else if (aItem1->key > aItem2->key) {
        result = 1;
    }
    return result;
}
}   // namespace ns_ControlMap_MappingsValueCompFunc

// @f4 0x141b2a1c0  bsdevices/ControlMap.cpp:593
// Does nothing (an empty override or callback).
void ControlMap_DoPS3AcceptButtonSwap()
{
}

// @f4 0x141b2a730  bscore/bstarrayalg.inl:49
namespace ns_ArrayPartitionRecursive_ControlMap {

class ControlMap {
public:
    struct UserEventMapping {
        BSFixedString eventID;
        int inputKey;
        signed char byIndexInContext;
        bool remappable;
        bool linked;
        int userEventGroupFlag;
    };
};

typedef ControlMap::UserEventMapping Mapping;

template <class T, class A>
class BSTArray : public A, public BSTArrayBase {
public:
    T* QBuffer() { return static_cast<T*>(this->data); }
    T& operator[](unsigned index) { return QBuffer()[index]; }
};

extern void BSTArrayInternal_SwapElements(void* apBuffer1, void* apBuffer2, void* apBufferTemp, unsigned int aiElemSize);

template <class T, class F, class A>
unsigned ArrayPartitionRecursive(BSTArray<T, A>&, const F&, unsigned, unsigned);

typedef int (*MappingOrder)(const Mapping&, const Mapping&);

template <>
// src: PC_PDB_2019 0x141b2a730
unsigned ArrayPartitionRecursive(BSTArray<Mapping, BSTArrayHeapAllocator>& arArray,
                                 const MappingOrder& arFunctor, unsigned aiLowIndex, unsigned aiHighIndex)
{
    unsigned left = aiLowIndex;
    const Mapping& pivot = arArray[aiLowIndex];
    unsigned char temporary[sizeof(Mapping)];
    unsigned last = aiHighIndex;
    while (left < last) {
        while (left < last && arFunctor(arArray[last], pivot) > 0)
            --last;
        while (left < last && arFunctor(arArray[left], pivot) <= 0)
            ++left;
        if (left < last)
            BSTArrayInternal_SwapElements(&arArray[left], &arArray[last], temporary, sizeof(temporary));
    }
    BSTArrayInternal_SwapElements(&arArray[aiLowIndex], &arArray[last], temporary, sizeof(temporary));
    return last;
}
}   // namespace ns_ArrayPartitionRecursive_ControlMap

// @f4 0x141b2a820  bscore/bstarrayalg.inl:75
namespace ns_ArrayQuickSortRecursive_ControlMap {
struct SortRecord {
    uint64_t sortData[3];
};

typedef int (*CompareRecords)(const SortRecord*, const SortRecord*);

struct RecordArray {
    SortRecord* records;
    uint64_t allocation;
    uint32_t count;

    uint32_t ArrayPartitionRecursive_ControlMap(CompareRecords compare, uint32_t first, uint32_t last);
    void ArrayQuickSortRecursive_ControlMap(CompareRecords compare, uint32_t first, uint32_t last);
};

void RecordArray::ArrayQuickSortRecursive_ControlMap(CompareRecords arFunctor, uint32_t aiLowIndex, uint32_t aiHighIndex)
{
    while (aiLowIndex < aiHighIndex) {
        uint32_t pivot = ArrayPartitionRecursive_ControlMap(arFunctor, aiLowIndex, aiHighIndex);
        if (pivot)
            ArrayQuickSortRecursive_ControlMap(arFunctor, aiLowIndex, pivot - 1);
        if (pivot >= count - 1)
            break;
        aiLowIndex = pivot + 1;
    }
}
}   // namespace ns_ArrayQuickSortRecursive_ControlMap

// @f4 0x141b2a8b0  bscore/BSTArray.inl:1352
namespace ns_BSTArray_ConstructItems_LinkedMapping {
class BSFixedString;
extern void BSFixedString_ctor_2(BSFixedString* destination, const BSFixedString& source) throw();

class BSFixedString {
public:
    BSFixedString(const BSFixedString& other) { BSFixedString_ctor_2(this, other); }
private:
    const char* data;
};

class ControlMap {
public:
    struct LinkedMapping {
        BSFixedString linkedMappingName;
        int linkedMappingContext;
        int device;
        int linkFromContext;
        BSFixedString linkFromName;
    };
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template<class P> void ConstructItems(unsigned aiStartIndex, unsigned aiCount, P aP0);
};

template<class T, class Allocator>
template<class P>
// src: PC_PDB_2019 0x141b2a8b0
void BSTArray<T, Allocator>::ConstructItems(unsigned aiStartIndex, unsigned aiCount, P aP0) {
    T* next = static_cast<T*>(this->data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) T(aP0);
}

template void BSTArray<ControlMap::LinkedMapping, BSTArrayHeapAllocator>::ConstructItems<const ControlMap::LinkedMapping&>(
    unsigned, unsigned, const ControlMap::LinkedMapping&);
}   // namespace ns_BSTArray_ConstructItems_LinkedMapping

// @f4 0x141b2a9d0  bscore/bstarrayalg.h:197
namespace ns_Find_ControlMap_UserEventMapping_BSFixedString {


class ControlMap {
public:
    struct UserEventMapping {
        BSFixedString eventID;
        int inputKey;
        signed char byIndexInContext;
        bool remappable;
        bool linked;
        int userEventGroupFlag;
    };
};

template<class T, class Predicate, class Allocator, class Value>
// src: PC_PDB_2019 0x141b2a9d0
unsigned Find(const BSTArray<T, Allocator>& arArray, const Value& arValue,
              unsigned aiStartIndex, const Predicate& arFunctor) {
    unsigned found = ~0u;
    const unsigned size = arArray.size;
    for (unsigned i = aiStartIndex; i < size && found == ~0u; ++i) {
        const T* entries = static_cast<const T*>(arArray.data);
        if (arFunctor(entries[i], arValue))
            found = i;
    }
    return found;
}

typedef bool (*MappingPredicate)(const ControlMap::UserEventMapping&, const BSFixedString&);
template unsigned Find<ControlMap::UserEventMapping, MappingPredicate, BSTArrayHeapAllocator, BSFixedString>(
    const BSTArray<ControlMap::UserEventMapping, BSTArrayHeapAllocator>&, const BSFixedString&, unsigned, const MappingPredicate&);
}   // namespace ns_Find_ControlMap_UserEventMapping_BSFixedString

// @f4 0x141b2aa40  bscore/bstarrayalg.h:197
namespace ns_Find_ControlMap_UserEventMapping_uchar {
// A 0x18-byte array element.
struct ArrayRecord
{
    uint8_t recordData[0x18];
};

typedef bool (*RecordMatch)(ArrayRecord* record, bool value);

// BSTArray<ArrayRecord>.
struct RecordArray : BSTArrayHeapAllocator, BSTArrayBase
{
    ArrayRecord* items() const { return static_cast<ArrayRecord*>(data); }

    uint32_t Find_ControlMap(const bool& value, uint32_t start, const RecordMatch& match) const;
};

// Index of the first record from start on that matches, or 0xffffffff.
uint32_t RecordArray::Find_ControlMap(const bool& arValue, uint32_t aiStartIndex, const RecordMatch& arFunctor) const
{
    uint32_t index = 0xffffffff;
    uint32_t count = size;
    for (uint32_t i = aiStartIndex; i < count && index == 0xffffffff; ++i)
    {
        if (arFunctor(&items()[i], arValue))
            index = i;
    }
    return index;
}
}   // namespace ns_Find_ControlMap_UserEventMapping_uchar

// @f4 0x141b2aab0  bscore/bstarrayalg.inl:262
namespace ns_FindFirstGreaterEqualSorted_ControlMap {
namespace UserEvents {
    // Which group of user events a mapping belongs to.  src: PC_PDB_2019 (name)
    enum USER_EVENT_FLAG {
    };
}

class ControlMap {
public:
    // One user event bound to an input key.  src: PC_PDB_2019 (layout)
    struct UserEventMapping {
        BSFixedString EventID;                          // 00
        int iInputKey;                                  // 08
        unsigned char byIndexInContext;                 // 0C
        bool bRemappable;                               // 0D
        bool bLinked;                                   // 0E
        UserEvents::USER_EVENT_FLAG eUserEventGroupFlag; // 10
    };
};

// The engine's dynamic array: the allocator holds the buffer, BSTArrayBase the element count.  src: PC_PDB_2019 (layout)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t GetSize() const { return size; }
    const T* QData() const { return static_cast<const T*>(this->data); }
};

template <class T, class Functor, class Allocator, class Key>
unsigned int FindFirstGreaterEqualSorted(const BSTArray<T, Allocator>& arArray, const Key& arValue, const Functor& arFunctor);

typedef int (*UserEventMappingCompare)(const ControlMap::UserEventMapping&, const ControlMap::UserEventMapping&);

// Binary search of a sorted array: the index of an element equal to arValue, otherwise the index of the first
// element greater than arValue (the array's size when there is none). The result doubles as the found index while
// the search runs.
// src: PC_PDB_2019 0x141b2aab0
template <>
unsigned int FindFirstGreaterEqualSorted<ControlMap::UserEventMapping, UserEventMappingCompare, BSTArrayHeapAllocator, ControlMap::UserEventMapping>(
    const BSTArray<ControlMap::UserEventMapping, BSTArrayHeapAllocator>& arArray, const ControlMap::UserEventMapping& arValue,
    const UserEventMappingCompare& arFunctor)
{
    unsigned int uiResult = (unsigned int)-1;
    int iLow = 0;
    if (arArray.GetSize() == 0) {
        uiResult = iLow;
    } else {
        int iHigh = arArray.GetSize() - 1;
        while (iLow <= iHigh && uiResult == (unsigned int)-1) {
            unsigned int uiMid = iLow + ((iHigh - iLow) >> 1);
            int iCmp = arFunctor(arValue, arArray.QData()[uiMid]);
            if (iCmp > 0) {
                iLow = uiMid + 1;
            } else if (iCmp < 0) {
                iHigh = uiMid - 1;
            } else {
                uiResult = uiMid;
            }
        }
        if (uiResult == (unsigned int)-1) {
            uiResult = iLow;
        }
    }
    return uiResult;
}
}   // namespace ns_FindFirstGreaterEqualSorted_ControlMap

// @f4 0x141b2ab50  bscore/bstarrayalg.inl:210
namespace ns_FindFirstGreaterEqualSorted_ControlMap_UserEventMapping_int_bool {

namespace UserEvents
{
    enum USER_EVENT_FLAG
    {
        kFlag_None = 0
    };
}

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t QSize() const { return size; }
    bool QEmpty() const { return size == 0; }
    const T& operator[](uint32_t auiIndex) const { return this->data[auiIndex]; }
};

namespace ControlMap
{
    struct UserEventMapping
    {
        BSFixedString EventID;                           // 0x00
        int iInputKey;                                   // 0x08
        unsigned char byIndexInContext;                  // 0x0C
        bool bRemappable;                                // 0x0D
        bool bLinked;                                    // 0x0E
        UserEvents::USER_EVENT_FLAG eUserEventGroupFlag; // 0x10
    };
}

typedef int (*UserEventMappingCompare)(const ControlMap::UserEventMapping&, const ControlMap::UserEventMapping&);

// The search itself; the caller has already cleared the exact-match flag.
template <class T, class Functor, class Allocator, class Value>
__forceinline unsigned int FindFirstGreaterEqualSortedImpl(const BSTArray<T, Allocator>& arArray, const Value& arValue, const Functor& arFunctor,
                                                           bool& arbFoundExact)
{
    int iFound = -1;
    int iLow = 0;
    if (arArray.QEmpty()) {
        return static_cast<unsigned int>(iLow);
    }
    int iHigh = static_cast<int>(arArray.QSize()) - 1;
    while (iLow <= iHigh) {
        if (iFound != -1) return static_cast<unsigned int>(iFound);
        const T* items = static_cast<const T*>(arArray.data);
        const int iMid = iLow + ((iHigh - iLow) >> 1);
        int comparison = arFunctor(arValue, items[static_cast<uint32_t>(iMid)]);
        if (comparison > 0) {
            iLow = iMid + 1;
        } else if (comparison < 0) {
            iHigh = iMid - 1;
        } else {
            iFound = iMid;
            arbFoundExact = true;
        }
    }
    if (iFound != -1) {
        return static_cast<unsigned int>(iFound);
    }
    return static_cast<unsigned int>(iLow);
}

// Finds the place of a value in a sorted array: the index of an equal item when there is one, otherwise the index
// of the first greater item.
template <class T, class Functor, class Allocator, class Value>
unsigned int FindFirstGreaterEqualSorted(const BSTArray<T, Allocator>& arArray, const Value& arValue, const Functor& arFunctor, bool& arbFoundExact)
{
    arbFoundExact = false;
    return FindFirstGreaterEqualSortedImpl(arArray, arValue, arFunctor, arbFoundExact);
}

// src: PC_PDB_2019 0x141b2ab50
template <>
unsigned int FindFirstGreaterEqualSorted<ControlMap::UserEventMapping, UserEventMappingCompare, BSTArrayHeapAllocator, ControlMap::UserEventMapping>(
    const BSTArray<ControlMap::UserEventMapping, BSTArrayHeapAllocator>& arArray,
    const ControlMap::UserEventMapping& arValue,
    UserEventMappingCompare const& arFunctor,
    bool& arbFoundExact)
{
    arbFoundExact = false;
    return FindFirstGreaterEqualSortedImpl(arArray, arValue, arFunctor, arbFoundExact);
}
}   // namespace ns_FindFirstGreaterEqualSorted_ControlMap_UserEventMapping_int_bool

// @f4 0x141b2ac00  bscore/bstarrayalg.inl:99
uint32_t ArrayPartitionRecursive_ControlMap(CountedList* list, void* key, uint32_t first, uint32_t last);
void ArrayQuickSortRecursive_ControlMap(CountedList* list, void* key, uint32_t first, uint32_t last);

void QuickSort_ControlMap(CountedList* list, void* key) {
    uint32_t count = list->count;
    if (count > 1) {
        uint32_t last = count - 1;
        if (last != 0) {
            uint32_t found = ArrayPartitionRecursive_ControlMap(list, key, 0, last);
            if (found != 0) {
                ArrayQuickSortRecursive_ControlMap(list, key, 0, found - 1);
            }
            if (found < list->count - 1) {
                ArrayQuickSortRecursive_ControlMap(list, key, found + 1, last);
            }
        }
    }
}

// @f4 0x141b2ac80  bscore/bstarrayalg.inl:372
namespace ns_SortedFind_ControlMap {
struct UserEventMapping {
    uint64_t a;
    uint64_t b;
    uint64_t c;
};

class MappingArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

typedef int (__cdecl* CompareFunc)(const UserEventMapping&, const UserEventMapping&);

static inline bool SortedFindIndex(const MappingArray& arr, const UserEventMapping& key, const CompareFunc& cmp, uint32_t& outIndex)
{
    bool found = false;
    outIndex = 0xffffffff;
    int32_t low = 0;
    if (arr.size == 0) {
        outIndex = 0;
    } else {
        int32_t high = (int32_t)arr.size - 1;
        while (low <= high && outIndex == 0xffffffff) {
            int32_t mid = ((high - low) >> 1) + low;
            const UserEventMapping* data = static_cast<const UserEventMapping*>(arr.data);
            int res = cmp(key, data[(uint32_t)mid]);
            if (res > 0) {
                low = mid + 1;
            } else if (res < 0) {
                high = mid - 1;
            } else {
                outIndex = (uint32_t)mid;
                found = true;
            }
        }
        if (outIndex == 0xffffffff) {
            outIndex = (uint32_t)low;
        }
    }
    return found;
}

uint32_t SortedFind_ControlMap(const MappingArray& arArray, const UserEventMapping& arValue, const CompareFunc& arFunctor)
{
    uint32_t index;
    return SortedFindIndex(arArray, arValue, arFunctor, index) ? index : 0xffffffff;
}
}   // namespace ns_SortedFind_ControlMap

// @f4 0x141b2ad40  bscore/bstarrayalg.inl:336
namespace ns_SortedInsert_ControlMap {
class SortedPointerArray;
class ArrayEntry;
typedef int (*EntryCompare)(const ArrayEntry*, const ArrayEntry*);

extern int32_t FindFirstGreaterEqualSorted_ControlMap(const SortedPointerArray* entries, ArrayEntry* const& entry, EntryCompare compare);
extern void BSTArray_ControlMap_UserEventMapping_BSTArrayHeapAllocator_Insert(SortedPointerArray* entries, uint32_t index, ArrayEntry* const& entry);

int32_t SortedInsert_ControlMap(SortedPointerArray* arArray, ArrayEntry* const& arValue, EntryCompare arFunctor)
{
    const int32_t index = FindFirstGreaterEqualSorted_ControlMap(arArray, arValue, arFunctor);
    if (index != -1)
        BSTArray_ControlMap_UserEventMapping_BSTArrayHeapAllocator_Insert(arArray, index, arValue);
    return index;
}
}   // namespace ns_SortedInsert_ControlMap

// @f4 0x141b2ad80  bscore/BSTArray.inl:43
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_ControlMap_LinkedMapping_BSTArrayHeapAllocator_ctor: construct the array allocator and base, then return it.
void* BSTArray_ControlMap_LinkedMapping_BSTArrayHeapAllocator_ctor(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}

// @f4 0x141b2ada0  bscore/BSTArray.inl:43
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_ControlMap_UserEventMapping_BSTArrayHeapAllocator_ctor: construct the array allocator and base, then return it.
void* BSTArray_ControlMap_UserEventMapping_BSTArrayHeapAllocator_ctor(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}

// @f4 0x141b2adc0  bscore/BSTArray.inl:43
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_UserEvents_INPUT_CONTEXT_ID_BSTArrayHeapAllocator_ctor: construct the array allocator and base, then return it.
void* BSTArray_UserEvents_INPUT_CONTEXT_ID_BSTArrayHeapAllocator_ctor(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}

// @f4 0x141b2ae70
namespace ns_ControlMap_InputContext_ctor {
void BSTArrayHeapAllocator_ctor(uint8_t* field);
void BSTArrayBase_ctor(uint8_t* field);

struct InputContext
{
    uint8_t unknown000[0x10];
    uint8_t unknown010[8];
};

InputContext* ControlMap_InputContext_ctor(InputContext* object)
{
    InputContext* current = object;
    for (int count = 2; count >= 0; --count)
    {
        BSTArrayHeapAllocator_ctor(current->unknown000);
        BSTArrayBase_ctor(current->unknown010);
        ++current;
    }
    return object;
}
}   // namespace ns_ControlMap_InputContext_ctor

// @f4 0x141b2aec0
namespace ns_ControlMap_LinkedMapping_ctor {
struct StringEntry;


void BSFixedString_ctor_2(FixedString* destination, const FixedString* source);

struct LinkedMapping
{
    FixedString name;
    uint32_t eLinkedMappingContext;
    uint32_t eDevice;
    uint32_t eLinkFromContext;
    FixedString description;

    LinkedMapping* ControlMap_LinkedMapping_ctor(const LinkedMapping& source);
};

LinkedMapping* LinkedMapping::ControlMap_LinkedMapping_ctor(const LinkedMapping& source)
{
    BSFixedString_ctor_2(&name, &source.name);
    eLinkedMappingContext = source.eLinkedMappingContext;
    eDevice = source.eDevice;
    eLinkFromContext = source.eLinkFromContext;
    BSFixedString_ctor_2(&description, &source.description);
    return this;
}
}   // namespace ns_ControlMap_LinkedMapping_ctor

// @f4 0x141b2af10
namespace ns_ControlMap_LinkedMapping_ctor_2 {
// ControlMap_LinkedMapping_ctor_2: runs BSFixedString_ctor on itself and BSFixedString_ctor on its part at +0x18; returns itself.
// src: reasoned (name unknown)
struct BSFixedString {
    uint64_t pData;  // 00

    void BSFixedString_ctor();
};

struct LinkedMapping {
    uint64_t strLinkedMappingName;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    BSFixedString part;  // 18

    void BSFixedString_ctor();
    LinkedMapping* ControlMap_LinkedMapping_ctor_2();
};

LinkedMapping* LinkedMapping::ControlMap_LinkedMapping_ctor_2()
{
    BSFixedString_ctor();
    part.BSFixedString_ctor();
    return this;
}
}   // namespace ns_ControlMap_LinkedMapping_ctor_2

// @f4 0x141b2af30
namespace ns_ControlMap_UserEventMapping_ctor {
extern "C" void BSFixedString_ctor_2(void* self, const void* other);

struct UserEventMapping {
    void* EventID;
    uint32_t iInputKey;
    uint8_t byIndexInContext;
    uint8_t bRemappable;
    uint8_t bLinked;
    uint8_t pad0f;
    uint32_t eUserEventGroupFlag;
};

extern "C" UserEventMapping* ControlMap_UserEventMapping_ctor(UserEventMapping* self, const UserEventMapping* other)
{
    BSFixedString_ctor_2(self, other);
    self->iInputKey = other->iInputKey;
    self->byIndexInContext = other->byIndexInContext;
    self->bRemappable = other->bRemappable;
    self->bLinked = other->bLinked;
    self->eUserEventGroupFlag = other->eUserEventGroupFlag;
    return self;
}
}   // namespace ns_ControlMap_UserEventMapping_ctor

// @f4 0x141b2af80  bsdevices/ControlMap.h:106
namespace ns_ControlMap_UserEventMapping_ctor_2 {
extern "C" void BSFixedString_ctor(void* string);

struct UserEventMapping
{
    void*    EventID;    // 0x00
    uint32_t iInputKey;   // 0x08
    uint8_t  byIndexInContext;        // 0x0c
    uint8_t  bRemappable;        // 0x0d
    uint8_t  bLinked;        // 0x0e
    uint8_t  m_auGap0f[1];
    uint32_t eUserEventGroupFlag;   // 0x10
};

UserEventMapping* ControlMap_UserEventMapping_ctor_2(UserEventMapping* self)
{
    BSFixedString_ctor(self);
    self->iInputKey = 0xffffffff;
    self->byIndexInContext = 0;
    self->bRemappable = 0;
    self->bLinked = 0;
    self->eUserEventGroupFlag = UserEvents::UEF_ALL;
    return self;
}
}   // namespace ns_ControlMap_UserEventMapping_ctor_2

// @f4 0x141b2afb0  bscore/BSTArray.inl:155
void BSFixedString_dtor(uint64_t);
void BSTArrayHeapAllocator_Deallocate(uint64_t);
void BSTArrayBase_dtor(uint64_t);
void BSTArrayHeapAllocator_dtor(uint64_t);

void BSTArray_ControlMap_LinkedMapping_BSTArrayHeapAllocator_dtor(int64_t *self)

{
  int64_t value1;
  uint64_t value2;

  value1 = *self;
  if (value1 != 0) {
    if (*(uint32_t *)(self + 2) != 0) {
      value2 = (uint64_t)*(uint32_t *)(self + 2);
      do {
        BSFixedString_dtor((uint64_t)(value1 + 0x18));
        BSFixedString_dtor((uint64_t)(value1));
        value1 = value1 + 0x20;
        value2 = value2 - 1;
      } while (value2 != 0);
    }
    BSTArrayHeapAllocator_Deallocate((uint64_t)(self));
    *(uint32_t *)(self + 2) = 0;
  }
  BSTArrayBase_dtor((uint64_t)(self + 2));
  BSTArrayHeapAllocator_dtor((uint64_t)(self));
  return;
}

// @f4 0x141b2b020  bscore/BSTArray.inl:155
namespace ns_BSTArray_ControlMap_UserEventMapping_BSTArrayHeapAllocator_dtor {
void BSFixedString_dtor(void* item);
void BSTArrayBase_dtor(void* p);
void BSTArrayHeapAllocator_dtor(void* p);

struct Array : BSTArrayHeapAllocator {
    uint32_t size;
};

void BSTArray_ControlMap_UserEventMapping_BSTArrayHeapAllocator_dtor(Array* self) {
    char* data = (char*)self->data;
    if (data) {
        uint32_t count = self->size;
        char* p = data;
        for (uint32_t i = 0; i < count; ++i) {
            BSFixedString_dtor(p);
            p += 0x18;
        }
        self->Deallocate();
        self->size = 0;
    }
    BSTArrayBase_dtor(&self->size);
    BSTArrayHeapAllocator_dtor(self);
}
}   // namespace ns_BSTArray_ControlMap_UserEventMapping_BSTArrayHeapAllocator_dtor

// @f4 0x141b2b090  bscore/BSTArray.inl:155
namespace ns_BSTArray_UserEvents_INPUT_CONTEXT_ID_BSTArrayHeapAllocator_dtor {
struct UserEvents_INPUT_CONTEXT_ID;  // UserEvents::INPUT_CONTEXT_ID
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<UserEvents::INPUT_CONTEXT_ID, BSTArrayHeapAllocator>
struct UserEvents_INPUT_CONTEXT_IDArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_UserEvents_INPUT_CONTEXT_ID_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void UserEvents_INPUT_CONTEXT_IDArray::BSTArray_UserEvents_INPUT_CONTEXT_ID_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_UserEvents_INPUT_CONTEXT_ID_BSTArrayHeapAllocator_dtor

// @f4 0x141b2b140
namespace ns_ControlMap_InputContext_dtor {
struct BSFixedString {
    void* data;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
};

struct UserEventMapping {
    BSFixedString name;
};

extern "C" void BSFixedString_dtor(BSFixedString* str);
extern "C" void BSTArrayHeapAllocator_Deallocate(BSTArrayHeapAllocator* allocator);
extern "C" void BSTArrayBase_dtor(BSTArrayBase* base);
extern "C" void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

namespace ControlMap {

struct InputContext {
    char pad00[0x18];
    BSTArrayHeapAllocator DeviceMappings[3];

    ~InputContext();
};

// src: PC_PDB_2019 0x141b2b140
InputContext::~InputContext()
{
    uint8_t* array = (uint8_t*)&DeviceMappings[3];
    for (int i = 2; i >= 0; --i) {
        array -= 0x18;
        UserEventMapping* data = *(UserEventMapping**)array;
        if (data) {
            uint32_t count = *(uint32_t*)(array + 0x10);
            if (count) {
                UserEventMapping* item = data;
                for (uint32_t j = 0; j < count; ++j) {
                    BSFixedString_dtor(&item->name);
                    ++item;
                }
            }
            BSTArrayHeapAllocator_Deallocate((BSTArrayHeapAllocator*)array);
            *(uint32_t*)(array + 0x10) = 0;
        }
        BSTArrayBase_dtor((BSTArrayBase*)(array + 0x10));
        BSTArrayHeapAllocator_dtor((BSTArrayHeapAllocator*)array);
    }
}

}
}   // namespace ns_ControlMap_InputContext_dtor

// @f4 0x141b2b1e0
namespace ns_ControlMap_LinkedMapping_dtor {
void BSFixedString_dtor(void* object);

// src: reasoned layout: a member at +0x18 torn down first
struct LinkedMapping {
    char unk00[0x18];
    char member[8];  // 18
};

// src: reasoned; BSFixedString_dtor on the +0x18 member, then on the object (a destructor-like teardown). Name unknown.
void ControlMap_LinkedMapping_dtor(LinkedMapping* object)
{
    BSFixedString_dtor(object->member);
    BSFixedString_dtor(object);
}
}   // namespace ns_ControlMap_LinkedMapping_dtor

// @f4 0x141b2b210
namespace ns_ControlMap_UserEventMapping_operator_assign {
struct Arg1;
struct Object;

struct Arg1
{
	char pad00[0x8];
	unsigned int u8;
	unsigned char uc;
	unsigned char ud;
	unsigned char ue;
	char pad0f[0x1];
	unsigned int u10;
};

struct Object
{
	char pad00[0x8];
	unsigned int u8;
	unsigned char uc;
	unsigned char ud;
	unsigned char ue;
	char pad0f[0x1];
	unsigned int u10;
};

void BSFixedString_operator_assign();

Object* ControlMap_UserEventMapping_operator_assign(Object* apThis, Arg1* apArg1)
{
	BSFixedString_operator_assign();
	apThis->u8 = apArg1->u8;
	apThis->uc = (unsigned char)apArg1->uc;
	apThis->ud = (unsigned char)apArg1->ud;
	apThis->ue = (unsigned char)apArg1->ue;
	apThis->u10 = apArg1->u10;
	return apThis;
}
}   // namespace ns_ControlMap_UserEventMapping_operator_assign

// @f4 0x141b2b300
namespace ns_ControlMap_InputContext_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void ControlMap_InputContext_dtor(void*, int);

void* ControlMap_InputContext_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    ControlMap_InputContext_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_ControlMap_InputContext_scalar_deleting_dtor

// @f4 0x141b2b360
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void BSFixedString_dtor(void* ptr);
void BSFixedString_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* ControlMap_LinkedMapping_scalar_deleting_dtor(uint8_t* self, uint32_t flags) {
    BSFixedString_dtor(self + 24);
    BSFixedString_dtor(self);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}

// @f4 0x141b2b3d0
namespace ns_ControlMap_UserEventMapping_scalar_deleting_dtor {
struct HeapManager;

extern HeapManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(HeapManager* manager, int* state);
void MemoryManager_Deallocate(HeapManager* manager, void* memory, bool aligned);

struct BSFixedString
{
    const char* data;  // 00

    void BSFixedString_dtor();
};

// Object whose only owned member is a pooled string at the start.
struct UserEventMapping
{
    BSFixedString name;  // 00

    UserEventMapping* ControlMap_UserEventMapping_scalar_deleting_dtor(uint32_t flags);
};

// Deleting destructor: releases the name, then frees the block when bit 0 of flags is set.
UserEventMapping* UserEventMapping::ControlMap_UserEventMapping_scalar_deleting_dtor(uint32_t flags)
{
    name.BSFixedString_dtor();
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_ControlMap_UserEventMapping_scalar_deleting_dtor

// @f4 0x141b2b430  bscore/BSTArray.inl:584
namespace ns_BSTArray_ControlMap_LinkedMapping_BSTArrayHeapAllocator_Add {
extern void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
extern void* BSTArrayBase_IAllocatorFunctor_vftable;

extern uint32_t BSTArrayBase_AddUninitialized(void* pArrayBase, void* pFunctor, uint32_t uiCapacity, uint32_t uiElemSize);
extern void BSFixedString_ctor_2(void* pDst, const void* pSrc);

struct BSTArrayAllocatorFunctor_Heap {
    void* m_o00;
    void* m_o08;
};

struct LinkedMapping {
    uint64_t strLinkedMappingName;
    uint32_t eLinkedMappingContext;
    uint32_t eDevice;
    uint32_t m_o10;
    uint32_t m_o14;
    uint64_t strLinkFromName;
};

struct Array {
    LinkedMapping* m_o00;
    uint32_t m_o08;
    uint32_t m_o0c;
    uint8_t m_o10[8];
};

uint32_t BSTArray_ControlMap_LinkedMapping_BSTArrayHeapAllocator_Add(Array* pThis, const LinkedMapping* aValue) {
    BSTArrayAllocatorFunctor_Heap functor;
    functor.m_o00 = &BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
    functor.m_o08 = pThis;
    uint32_t idx = BSTArrayBase_AddUninitialized(pThis->m_o10, &functor, pThis->m_o08, 0x20);
    functor.m_o00 = &BSTArrayBase_IAllocatorFunctor_vftable;
    if (idx != (uint32_t)-1) {
        LinkedMapping* pElem = &pThis->m_o00[(uint64_t)idx];
        if (pElem) {
            BSFixedString_ctor_2(&pElem->strLinkedMappingName, &aValue->strLinkedMappingName);
            pElem->eLinkedMappingContext = aValue->eLinkedMappingContext;
            pElem->eDevice = aValue->eDevice;
            pElem->m_o10 = aValue->m_o10;
            BSFixedString_ctor_2(&pElem->strLinkFromName, &aValue->strLinkFromName);
        }
    }
    return idx;
}
}   // namespace ns_BSTArray_ControlMap_LinkedMapping_BSTArrayHeapAllocator_Add

// @f4 0x141b2b4f0  bscore/BSTArray.inl:584
struct UInt32Array
{
	BSTArrayHeapAllocator allocator;
	BSTArrayBase base;

	__forceinline uint32_t PushBack(const uint32_t& item)
	{
		BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
		uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(uint32_t));
		if (index != 0xFFFFFFFF)
			new (&static_cast<uint32_t*>(allocator.data)[index]) uint32_t(item);
		return index;
	}
};

// Appends one value to the array, growing it through the heap allocator when needed; returns the new index.
uint32_t BSTArray_UserEvents_INPUT_CONTEXT_ID_BSTArrayHeapAllocator_Add(UInt32Array* array, const uint32_t* value)
{
	return array->PushBack(*value);
}

// @f4 0x141b2b550  bscore/BSTArray.inl:731
namespace ns_BSTArray_ControlMap_LinkedMapping_BSTArrayHeapAllocator_AddUninitialized {
struct ControlMap_LinkedMapping;  // ControlMap::LinkedMapping

// BSTArray<ControlMap::LinkedMapping, BSTArrayHeapAllocator>
struct ControlMap_LinkedMappingArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t ControlMap_LinkedMappingArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 32  /* sizeof(ControlMap::LinkedMapping) */);
}
}   // namespace ns_BSTArray_ControlMap_LinkedMapping_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x141b2b590  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_UserEvents {
struct UserEvents_INPUT_CONTEXT_ID;  // UserEvents::INPUT_CONTEXT_ID

// BSTArray<UserEvents::INPUT_CONTEXT_ID, BSTArrayHeapAllocator>
struct UserEvents_INPUT_CONTEXT_IDArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t UserEvents_INPUT_CONTEXT_IDArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 4  /* sizeof(UserEvents::INPUT_CONTEXT_ID) */);
}
}   // namespace ns_BSTArray_AddUninitialized_UserEvents

// @f4 0x141b2b5d0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_ControlMap_LinkedMapping_BSTArrayHeapAllocator_Clear {
struct StringPoolEntry;


void BSFixedString_dtor(FixedString* string);

struct StringRecord
{
    FixedString name;
    std::aligned_storage<0x10, 8>::type value;
    FixedString label;
};

struct ArrayStorage
{
    StringRecord* entries;
    uint32_t capacity;
};

struct StringRecordArray : ArrayStorage
{
    uint32_t count;
};

void BSTArrayHeapAllocator_Deallocate(ArrayStorage* storage);

void BSTArray_ControlMap_LinkedMapping_BSTArrayHeapAllocator_Clear(StringRecordArray* array, bool abFreeMemory)
{
    StringRecord* entry = array->entries;
    if (entry)
    {
        const uint32_t count = array->count;
        if (count)
        {
            size_t remaining = count;
            do
            {
                BSFixedString_dtor(&entry->label);
                BSFixedString_dtor(&entry->name);
                ++entry;
            } while (--remaining);
        }
        if (abFreeMemory)
        {
            BSTArrayHeapAllocator_Deallocate(array);
        }
        array->count = 0;
    }
}
}   // namespace ns_BSTArray_ControlMap_LinkedMapping_BSTArrayHeapAllocator_Clear

// @f4 0x141b2b650  bscore/BSTArray.inl:1188
namespace ns_BSTArray_ControlMap_UserEventMapping_BSTArrayHeapAllocator_Clear {
extern "C" void BSFixedString_dtor(void*);
extern "C" void BSTArrayHeapAllocator_Deallocate(void*);
struct Elem {
    uint64_t v0;
    uint64_t v1;
    uint64_t v2;
};
struct Arr {
    Elem* data;
    uint32_t cap;
    uint32_t unk14;
    uint32_t size;
};
void BSTArray_ControlMap_UserEventMapping_BSTArrayHeapAllocator_Clear(Arr* arr, bool abFreeMemory) {
    Elem* p = arr->data;
    if (p) {
        uint32_t n = arr->size;
        if (n) {
            uint64_t cnt = n;
            do {
                BSFixedString_dtor(p);
                ++p;
                --cnt;
            } while (cnt);
        }
        if (abFreeMemory) {
            BSTArrayHeapAllocator_Deallocate(arr);
        }
        arr->size = 0;
    }
}
}   // namespace ns_BSTArray_ControlMap_UserEventMapping_BSTArrayHeapAllocator_Clear

// @f4 0x141b2b6c0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_UserEvents_INPUT_CONTEXT_ID_BSTArrayHeapAllocator_Clear {
struct UserEvents_INPUT_CONTEXT_ID;  // UserEvents::INPUT_CONTEXT_ID

// BSTArray<UserEvents::INPUT_CONTEXT_ID, BSTArrayHeapAllocator>
struct UserEvents_INPUT_CONTEXT_IDArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void UserEvents_INPUT_CONTEXT_IDArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_UserEvents_INPUT_CONTEXT_ID_BSTArrayHeapAllocator_Clear

// @f4 0x141b2b6f0  bscore/BSTArray.inl:1452
namespace ns_BSTArray_ControlMap_LinkedMapping_BSTArrayHeapAllocator_DestructItems {
struct Handle;
void BSFixedString_dtor(Handle* handle) throw();

// A reference that releases what it holds when destroyed.
struct Handle {
    ~Handle() { BSFixedString_dtor(this); }

    void* value;
};

struct Element {
    Handle first;
    uint64_t unk08;
    uint64_t unk10;
    Handle second;
};

struct ElementArray {
    void BSTArray_ControlMap_LinkedMapping_BSTArrayHeapAllocator_DestructItems(uint32_t start, uint32_t count);

    Element* data;
};

// Destroys `count` elements starting at index `start`.
void ElementArray::BSTArray_ControlMap_LinkedMapping_BSTArrayHeapAllocator_DestructItems(uint32_t aiStartIndex, uint32_t aiCount)
{
    Element* elements = &data[aiStartIndex];
    for (uint32_t i = 0; i < aiCount; ++i) {
        elements[i].~Element();
    }
}
}   // namespace ns_BSTArray_ControlMap_LinkedMapping_BSTArrayHeapAllocator_DestructItems

// @f4 0x141b2b740  bscore/BSTArray.inl:1452
namespace ns_BSTArray_ControlMap_UserEventMapping_BSTArrayHeapAllocator_DestructItems {
void BSFixedString_dtor(void* element);

struct Element24
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

struct ElementTable
{
    Element24* items;
};

void BSTArray_ControlMap_UserEventMapping_BSTArrayHeapAllocator_DestructItems(ElementTable* table, uint32_t aiStartIndex, uint32_t aiCount)
{
    Element24* item = &table->items[aiStartIndex];
    for (uint32_t i = 0; i < aiCount; ++i)
    {
        BSFixedString_dtor(item);
        ++item;
    }
}
}   // namespace ns_BSTArray_ControlMap_UserEventMapping_BSTArrayHeapAllocator_DestructItems

// @f4 0x141b2b7b0  bscore/BSTArray.inl:745
namespace ns_BSTArray_ControlMap_UserEventMapping_BSTArrayHeapAllocator_Insert {
// Rehashes an existing entry: the intrusive reference count is kept in a
// separate count object, so copying the handle needs an interlocked update.
extern "C" void* BSFixedString_ctor_2(void* dest, const void* src);

// Grows or shifts an array so that an element can be inserted at index.
// Returns false when the backing block could not be resized.
extern "C" bool BSTArrayBase_InsertUninitialized(uint32_t* capacity, BSTArrayBase::IAllocatorFunctor& functor, void* data, uint32_t size, uint32_t index, uint32_t itemSize);

// An element with a string handle followed by plain scalar fields.
struct UserEventMapping {
    void* EventID;
    uint32_t iInputKey;
    uint8_t byIndexInContext;
    uint8_t bRemappable;
    uint8_t bLinked;
    uint32_t eUserEventGroupFlag;
};

// The array header: data pointer, element count, spare word, capacity word.
struct EntryArray {
    void* data;
    uint32_t size;
    uint32_t reserved0C;
    uint32_t capacity;
};

bool BSTArray_ControlMap_UserEventMapping_BSTArrayHeapAllocator_Insert(EntryArray* self, uint32_t aiIndex, const UserEventMapping* aValue, int unused)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(reinterpret_cast<BSTArrayHeapAllocator*>(self));
    bool ok = BSTArrayBase_InsertUninitialized(&self->capacity, functor, self->data, self->size, aiIndex, sizeof(UserEventMapping));
    if (ok) {
        UserEventMapping* dest = reinterpret_cast<UserEventMapping*>(self->data) + aiIndex;
        if (dest) {
            BSFixedString_ctor_2(dest, aValue);
            dest->iInputKey = aValue->iInputKey;
            dest->byIndexInContext = aValue->byIndexInContext;
            dest->bRemappable = aValue->bRemappable;
            dest->bLinked = aValue->bLinked;
            dest->eUserEventGroupFlag = aValue->eUserEventGroupFlag;
        }
    }
    return ok;
}
}   // namespace ns_BSTArray_ControlMap_UserEventMapping_BSTArrayHeapAllocator_Insert

// @f4 0x141b2b870  bscore/BSTArray.inl:745
namespace ns_BSTArray_UserEvents_INPUT_CONTEXT_ID_BSTArrayHeapAllocator_Insert {
// src: PDB 1.10.155
enum class INPUT_CONTEXT_ID : uint32_t {};

// BSTArray<INPUT_CONTEXT_ID, BSTArrayHeapAllocator>  // src: PDB 1.10.155
struct InputContextArray
{
    INPUT_CONTEXT_ID* pBuffer; // +0x00
    uint32_t iAllocSize;       // +0x08
    uint32_t pad;              // +0x0c
    BSTArrayBase base;         // +0x10
};

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>  // src: PDB 1.10.155
struct InputContextFunctor
{
    const void* vftable;
    InputContextArray* owner;
};

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>::`vftable'  // src: PDB 1.10.155
extern const unsigned char BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];

// BSTArrayBase::InsertUninitialized  // src: PDB 1.10.155
bool BSTArrayBase_InsertUninitialized(BSTArrayBase* pBase, InputContextFunctor* pFunctor, void* pBuffer, uint32_t uiAllocSize, uint32_t uiIndex, uint32_t uiItemSize);

// BSTArray<INPUT_CONTEXT_ID, BSTArrayHeapAllocator>::Insert  // src: PDB 1.10.155
bool BSTArray_UserEvents_INPUT_CONTEXT_ID_BSTArrayHeapAllocator_Insert(InputContextArray* pArray, uint32_t aiIndex, const INPUT_CONTEXT_ID* aValue)
{
    uint32_t uiAllocSize = pArray->iAllocSize;
    void* pBuffer = pArray->pBuffer;
    InputContextFunctor functor;
    functor.vftable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
    functor.owner = pArray;
    bool result = BSTArrayBase_InsertUninitialized(&pArray->base, &functor, pBuffer, uiAllocSize, aiIndex, 4u);
    if (result)
    {
        INPUT_CONTEXT_ID* pDest = &(pArray->pBuffer)[aiIndex];
        if (pDest != nullptr)
        {
            *pDest = *aValue;
        }
    }
    return result;
}
}   // namespace ns_BSTArray_UserEvents_INPUT_CONTEXT_ID_BSTArrayHeapAllocator_Insert

// @f4 0x141b2b8e0  bscore/BSTArray.inl:1024
namespace ns_BSTArray_InsertUninitialized_ControlMap {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_InsertUninitialized_ControlMap(uint32_t count);
};

void BSTArrayBase_InsertUninitialized(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, void* data, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Changes the array to the count, growing through the allocator.
void Array::BSTArray_InsertUninitialized_ControlMap(uint32_t aiIndex)
{
    uint32_t oldCapacity = capacity;
    void* oldData = data;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_InsertUninitialized(this, functor, oldData, oldCapacity, aiIndex, 24);
}
}   // namespace ns_BSTArray_InsertUninitialized_ControlMap

// @f4 0x141b2b920  bscore/BSTArray.inl:1024
namespace ns_BSTArray_InsertUninitialized_UserEvents {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_InsertUninitialized_UserEvents(uint32_t count);
};

void BSTArrayBase_InsertUninitialized(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, void* data, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Changes the array to the count, growing through the allocator.
void Array::BSTArray_InsertUninitialized_UserEvents(uint32_t aiIndex)
{
    uint32_t oldCapacity = capacity;
    void* oldData = data;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_InsertUninitialized(this, functor, oldData, oldCapacity, aiIndex, 4);
}
}   // namespace ns_BSTArray_InsertUninitialized_UserEvents

// @f4 0x141b2b960  bscore/BSTArray.inl:1478
namespace ns_BSTArray_UserEvents_INPUT_CONTEXT_ID_BSTArrayHeapAllocator_MoveItems {
struct UserEvents_INPUT_CONTEXT_ID;  // UserEvents::INPUT_CONTEXT_ID

// BSTArray<UserEvents::INPUT_CONTEXT_ID, BSTArrayHeapAllocator>
struct UserEvents_INPUT_CONTEXT_IDArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void UserEvents_INPUT_CONTEXT_IDArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, 4  /* sizeof(UserEvents::INPUT_CONTEXT_ID) */);
}
}   // namespace ns_BSTArray_UserEvents_INPUT_CONTEXT_ID_BSTArrayHeapAllocator_MoveItems

// @f4 0x141b2b9e0  bscore/BSTArray.inl:1040
namespace ns_BSTArray_UserEvents_INPUT_CONTEXT_ID_BSTArrayHeapAllocator_Remove {
struct BSTArrayContext : BSTArrayHeapAllocator, BSTArrayBase {};

// BSTArray<enum UserEvents::INPUT_CONTEXT_ID,BSTArrayHeapAllocator>::Remove  // src: PDB 1.10.155
void BSTArray_UserEvents_INPUT_CONTEXT_ID_BSTArrayHeapAllocator_Remove(BSTArrayContext* a_this, uint32_t aiIndex, uint32_t aiHowMany)
{
    uint32_t iSize = a_this->size;
    BSTArrayBase* base = a_this;
    if (aiHowMany == iSize) {
        if (a_this->data != nullptr) {
            base->size = 0;
        }
    } else {
        base->MoveItems(a_this->data, aiIndex, aiIndex + aiHowMany, iSize - aiIndex - aiHowMany, sizeof(uint32_t));
        base->size -= aiHowMany;
    }
}
}   // namespace ns_BSTArray_UserEvents_INPUT_CONTEXT_ID_BSTArrayHeapAllocator_Remove

// @f4 0x141b2ba40  bscore/BSTArray.inl:1076
namespace ns_BSTArray_UserEvents_INPUT_CONTEXT_ID_BSTArrayHeapAllocator_RemoveAt {
namespace UserEvents {
// Stand-in: its values are not used here.
enum INPUT_CONTEXT_ID {
};
}

// Points at one element of a BSTArray.  src: PC_PDB_2019 (class name)
template <class T>
class BSTArrayIterator
{
public:
    BSTArrayIterator(T* item) : ptr(item) {}
    BSTArrayIterator(const BSTArrayIterator& other) : ptr(other.ptr) {}
    ~BSTArrayIterator() {}

    T* ptr;
};

// The engine's dynamic array.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    // Destroys count elements from index and closes the gap.
    void Remove(uint32_t index, uint32_t count)
    {
        T* items = static_cast<T*>(this->data);
        if (count == size) {
            if (items) {
                for (uint32_t i = 0; i < size; ++i) {
                    items[i].~T();
                }
                size = 0;
            }
        } else {
            for (uint32_t i = 0; i < count; ++i) {
                items[index + i].~T();
            }
            MoveItems(items, index, index + count, size - index - count, sizeof(T));
            size -= count;
        }
    }

    uint32_t IndexOf(BSTArrayIterator<T> it) { return static_cast<uint32_t>(it.ptr - static_cast<T*>(this->data)); }

    BSTArrayIterator<T> RemoveAt(BSTArrayIterator<T> it);
};

// Removes the element the iterator points at; returns an iterator to the element now at that index.
// src: PC_PDB_2019 0x141b2ba40
template <class T, class Allocator>
BSTArrayIterator<T> BSTArray<T, Allocator>::RemoveAt(BSTArrayIterator<T> aWhere)
{
    uint32_t index = IndexOf(aWhere);
    Remove(index, 1);
    return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data) + index);
}

template BSTArrayIterator<UserEvents::INPUT_CONTEXT_ID> BSTArray<UserEvents::INPUT_CONTEXT_ID, BSTArrayHeapAllocator>::RemoveAt(BSTArrayIterator<UserEvents::INPUT_CONTEXT_ID>);
}   // namespace ns_BSTArray_UserEvents_INPUT_CONTEXT_ID_BSTArrayHeapAllocator_RemoveAt

// @f4 0x141b2bae0  bscore/BSTArray.inl:451
namespace ns_BSTArray_UserEvents_INPUT_CONTEXT_ID_BSTArrayHeapAllocator_SetAllocSize {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_UserEvents_INPUT_CONTEXT_ID_BSTArrayHeapAllocator_SetAllocSize(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_UserEvents_INPUT_CONTEXT_ID_BSTArrayHeapAllocator_SetAllocSize(uint32_t aiAllocSize)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, aiAllocSize, 4);
}
}   // namespace ns_BSTArray_UserEvents_INPUT_CONTEXT_ID_BSTArrayHeapAllocator_SetAllocSize

// @f4 0x141b2bb30  bscore/BSTArray.inl:1300
namespace ns_BSTArray_ControlMap_UserEventMapping_BSTArrayHeapAllocator_Swap {
struct Entry
{
    uint8_t unknown000[0x18];
};

struct Container
{
    Entry* entries;
};

void BSTArrayInternal_SwapElements(const Entry* first, const Entry* second, uint8_t* result, uint32_t size);

void BSTArray_ControlMap_UserEventMapping_BSTArrayHeapAllocator_Swap(Container* object, uint32_t aiIndex1, uint32_t aiIndex2)
{
    uint8_t result[0x18];
    BSTArrayInternal_SwapElements(&object->entries[aiIndex1], &object->entries[aiIndex2], result, 0x18);
}
}   // namespace ns_BSTArray_ControlMap_UserEventMapping_BSTArrayHeapAllocator_Swap

// @f4 0x141b2bb70  bscore/BSTArray.inl:1231
namespace ns_BSTArrayInternal_SwapItems_ControlMap_UserEventMapping_24_Swap {
void BSTArrayInternal_SwapElements(void* apA, void* apB, void* apBuffer, unsigned int auiSize);

void BSTArrayInternal_SwapItems_ControlMap_UserEventMapping_24_Swap(void* apItem1, void* apItem2)
{
	char tempBuffer[24];
	BSTArrayInternal_SwapElements(apItem1, apItem2, tempBuffer, 24);
}
}   // namespace ns_BSTArrayInternal_SwapItems_ControlMap_UserEventMapping_24_Swap

// @f4 0x142aed270  bsdevices/ControlMap.cpp:46
extern unsigned char nsControlMap_ContextArrayLock[];
void BSReadWriteLock_ctor(void*);

void init_nsControlMap_ContextArrayLock()
{
    BSReadWriteLock_ctor(nsControlMap_ContextArrayLock);
}

// @f4 0x142aed280  bsdevices/ControlMap.cpp:39
namespace ns_init_sControlsRemapFile {
// dynamic initializer for 'sControlsRemapFile'  // src: PDB 1.10.155

extern unsigned tls_index;                        // _tls_index
extern unsigned __int64 SettingT_INISettingCollection_pCollection;                // INISettingCollection instance
extern unsigned char sControlsRemapFile[];                 // sControlsRemapFile setting
extern "C" __declspec(thread) int etMemContextS;      // dynamic-initialization guard

void SettingT_INISettingCollection_InitCollection();                    // initialize the INI settings collection
__int64 atexit_atonexit(__int64);          // register an atexit callback
void atexit_sControlsRemapFile();                    // atexit destructor for the setting

typedef void (*AddSettingFn)(void* collection, void* setting);

__int64 init_sControlsRemapFile()
{
    int savedGuard = etMemContextS;
    etMemContextS = 99;

    SettingT_INISettingCollection_InitCollection();

    void* collection = (void*)SettingT_INISettingCollection_pCollection;
    AddSettingFn* vtable = *(AddSettingFn**)collection;
    vtable[1](collection, sControlsRemapFile);

    etMemContextS = savedGuard;

    return atexit_atonexit((__int64)atexit_sControlsRemapFile);
}
}   // namespace ns_init_sControlsRemapFile

// @f4 0x142bfd6f0
namespace ns_atexit_sControlsRemapFile {


extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* sControlsRemapFile;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "sControlsRemapFile" (the key of the setting at sControlsRemapFile)
void DestroyINISetting_sControlsRemapFile()
{
	sControlsRemapFile = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&sControlsRemapFile));
	Setting_dtor(&sControlsRemapFile);
}
}   // namespace ns_atexit_sControlsRemapFile
