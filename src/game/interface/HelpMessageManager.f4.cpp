// Functions of game/interface/HelpMessageManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <new>
#include <intrin.h>
#include <memory>
#include "BSTEventSink.h"
#include "BSTSingletonSDM.h"
#include "types/BSInputEventQueue.h"
#include "types/BSInputDeviceManager.h"
#include "types/BGSMessage.h"
#include "types/BSInputEventReceiver.h"
#include "types/ControlsRemappedEvent.h"
#include "enums/INPUT_EVENT_TYPE.h"

// @f4 0x141276800  game/interface/HelpMessageManager.cpp:82
namespace ns_HelpMessageManager_AddHelpMessage {
class BSFixedString {
public:
  const char *data;
  BSFixedString();
  BSFixedString(const BSFixedString &);
  ~BSFixedString();
};
class BGSMessage {
public:
  char formData[0x78];
  unsigned flags;
  bool TestFlag(unsigned bit) const { return ((flags >> bit) & 1) != 0; }
};
class BSInputEventReceiver {};
class BSKeyboardDevice {
public:
  bool IsActive() {
    typedef bool (*Query)(BSKeyboardDevice *);
    return (*reinterpret_cast<Query **>(this))[11](this);
  }
};
class HelpMessageManager;
extern void BSInputEventQueue_RestartTimeCount(BSInputEventQueue *self,
                          class BSInputEventReceiver &arReceiver);
extern unsigned int BGSMessage_GetConvertedDescription(BGSMessage const *self,
                                  class BSFixedString &arTextOUT);
extern class BSKeyboardDevice *BSInputDeviceManager_QGamepad(BSInputDeviceManager *self);
extern void HelpMessageManager_ShowHelpMessage(HelpMessageManager *self, unsigned int auiIndex);
extern bool bShowTutorials_uValue_str;
extern BSInputEventQueue *BSTSingletonSDMBase_pinstanceS_BSInputEventQueue;
extern BSInputDeviceManager *BSTSingletonSDMBase_pinstanceS_BSInputDeviceManager;
extern const float real_7f7fffff;
extern __declspec(thread) unsigned etMemContextS;
struct MemoryContext {
  unsigned previous;
  MemoryContext() : previous(etMemContextS) { etMemContextS = 0x42; }
  ~MemoryContext() { etMemContextS = previous; }
};
extern const char BSTArrayBase_IAllocatorFunctor_vftable;
class HelpMessageManager : public BSInputEventReceiver {
public:
  struct Data {
    const BGSMessage *pMessageForm;
    BSFixedString strEvent, strMsg, strContext;
    float fDuration, fInterval, fTimeElapsed;
    unsigned uiShowingsLeft;
    unsigned uiMessageConversionFailures;
    int iGroup;
    bool bActive, bGenerateCompletionEvent;
    Data(const BGSMessage *m, const BSFixedString &e, const BSFixedString &c,
         float d, float i, int max, int g)
        : pMessageForm(m), strEvent(e), strContext(c),
          fDuration(d > 0 ? d : real_7f7fffff), fInterval(i), fTimeElapsed(0),
          uiShowingsLeft(max > 0 ? static_cast<unsigned>(max) : ~0u),
          uiMessageConversionFailures(0), iGroup(g), bActive(true),
          bGenerateCompletionEvent(true) {}
  };
  char receiverState[32];
  struct Array : BSTArrayHeapAllocator, BSTArrayBase {
    unsigned Find(const BSFixedString &value) const {
      unsigned found = ~0u;
      for (unsigned i = 0; i < size && found == ~0u; ++i)
        if (static_cast<Data *>(data)[i].strEvent.data == value.data)
          found = i;
      return found;
    }
    unsigned push(const Data &value) {
      struct Functor {
        const void *table;
        BSTArrayHeapAllocator *allocator;
      };
      extern const char BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
      Functor f = {&BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable, this};
      unsigned index = AddUninitialized(
          reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(f), capacity,
          sizeof(Data));
      f.table = &BSTArrayBase_IAllocatorFunctor_vftable;
      if (index != ~0u)
        new (static_cast<Data *>(data) + index) Data(value);
      return index;
    }
  } ActiveArray;
  unsigned uiCurrentMessageIndex;
  int iCurrentMessageGroup;
  BSSpinLock HelpMessageArrayLock;
  bool QueueRefreshDescriptions;
  void AddHelpMessage(const BGSMessage *, const BSFixedString &, float, float,
                      int, const BSFixedString &, int);
};
// src: PC_PDB_2019 0x141276800
void HelpMessageManager::AddHelpMessage(const BGSMessage *apMessage,
                                        const BSFixedString &arEvent,
                                        float afDuration, float afInterval,
                                        int aiMaxTimes,
                                        const BSFixedString &arContext,
                                        int aiGroup) {
  MemoryContext memoryContext;
  BSAutoLock<BSSpinLock> lock(HelpMessageArrayLock);
  if (!bShowTutorials_uValue_str)
    return;
  if (ActiveArray.Find(arEvent) != ~0u)
    return;
  if (!ActiveArray.size)
    BSInputEventQueue_RestartTimeCount(BSTSingletonSDMBase_pinstanceS_BSInputEventQueue, *this);
  Data toAdd(apMessage, arEvent, arContext, afDuration, afInterval, aiMaxTimes,
             aiGroup);
  if (toAdd.pMessageForm)
    toAdd.uiMessageConversionFailures =
        BGSMessage_GetConvertedDescription(toAdd.pMessageForm, toAdd.strMsg);
  bool keyboard =
      BSInputDeviceManager_QGamepad(BSTSingletonSDMBase_pinstanceS_BSInputDeviceManager) && BSInputDeviceManager_QGamepad(BSTSingletonSDMBase_pinstanceS_BSInputDeviceManager)->IsActive();
  unsigned index = ~0u;
  if (!toAdd.uiMessageConversionFailures || !keyboard) {
    index = ActiveArray.push(toAdd);
  }
  if (index < ActiveArray.size && (!apMessage || !apMessage->TestFlag(1)))
    HelpMessageManager_ShowHelpMessage(this, index);
}
}   // namespace ns_HelpMessageManager_AddHelpMessage

// @f4 0x141276f40  game/interface/HelpMessageManager.cpp:334
struct Item {
    char unk00[0x40];
};

struct ItemArray {
    Item* data;
};

struct Source {
    virtual void unk00();
    virtual uint8_t unk08();
};

struct Task {
    char unk00[0x20];
    ItemArray items;
    char unk28[0x10];
    uint32_t unk38;
    uint32_t unk3c;
    BSSpinLock lock;
    uint8_t flag48;
};

uint32_t BGSLoadGameBuffer_LoadVariableSizedValue(Source* source);
void BSTArray_HelpMessageManager_Data_BSTArrayHeapAllocator_SetSize(ItemArray* items, uint32_t count);
void HelpMessageManager_Data_LoadGame(Item* item, Source* source);
void BGSLoadGameBuffer_LoadDataEndian(Source* source, uint32_t* value, uint32_t arg3, uint32_t arg4);

void HelpMessageManager_LoadGame(Task* self, Source* source)
{
    BSAutoLock<BSSpinLock> guard(self->lock);

    uint32_t count = BGSLoadGameBuffer_LoadVariableSizedValue(source);
    BSTArray_HelpMessageManager_Data_BSTArrayHeapAllocator_SetSize(&self->items, count);

    for (uint32_t i = 0; i < count; ++i)
        HelpMessageManager_Data_LoadGame(&self->items.data[i], source);

    BGSLoadGameBuffer_LoadDataEndian(source, &self->unk38, 4, 4);
    if (source->unk08() >= 5)
        BGSLoadGameBuffer_LoadDataEndian(source, &self->unk3c, 4, 4);

    self->flag48 = 1;
}

// @f4 0x141277050  game/interface/HelpMessageManager.cpp:364
namespace ns_HelpMessageManager_Revert {
class BSFixedString {
public:
    ~BSFixedString() throw();
    const char* text;
};

void BSSpinLock_Lock(BSSpinLock* lock, const char* name) throw();     // BSSpinLock::Lock

struct BSAutoLock
{
    explicit BSAutoLock(BSSpinLock* l) throw() : lock(l) { BSSpinLock_Lock(l, 0); }
    ~BSAutoLock() throw() { if (lock) lock->Unlock(); }

    BSSpinLock* lock;
};

struct Entry
{
    uint64_t pad00;
    BSFixedString a;        // 0x08
    BSFixedString b;        // 0x10
    BSFixedString c;        // 0x18
    char pad20[0x20];
};

class HelpMessageManager
{
public:
    void HelpMessageManager_Revert();

    char pad00[0x20];
    BSTArrayHeapAllocator allocator;    // 0x20
    uint32_t ActiveArray_iSize;                      // 0x30
    uint32_t pad34;
    int32_t uiCurrentMessageIndex;                    // 0x38
    uint32_t iCurrentMessageGroup;                   // 0x3c
    BSSpinLock lock;                    // 0x40
};

void HelpMessageManager::HelpMessageManager_Revert()
{
    BSAutoLock guard(&lock);
    if (allocator.data)
    {
        Entry* e = (Entry*)allocator.data;
        uint32_t n = ActiveArray_iSize;
        if (n)
        {
            uint64_t i = n;
            do
            {
                e->c.~BSFixedString();
                e->b.~BSFixedString();
                e->a.~BSFixedString();
                --i;
                ++e;
            } while (i != 0);
        }
        allocator.Deallocate();
        ActiveArray_iSize = 0;
    }
    uiCurrentMessageIndex = -1;
    iCurrentMessageGroup = 0;
}
}   // namespace ns_HelpMessageManager_Revert

// @f4 0x141277190  game/interface/HelpMessageManager.cpp:256
namespace ns_HelpMessageManager_PerformInputProcessing {
// src: PC_PDB_2019 (class name)
class BSFixedString {
public:
    bool operator==(const BSFixedString& rhs) const { return data == rhs.data; }

    const char* data;
};


// src: PC_PDB_2019 (class name)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T& operator[](uint32_t index) { return static_cast<T*>(this->data)[index]; }
};

// src: PC_PDB_2019 (class name)
class InputEvent {
public:
    virtual ~InputEvent();
    virtual bool HasIDCode() const;
    virtual const BSFixedString& QUserEvent() const;

    int32_t eDevice;           // +0x08
    int32_t _DeviceID;         // +0x0c
    int32_t eEventType;        // +0x10
    InputEvent* pNext;         // +0x18
    uint32_t uiTimeCode;       // +0x20
    int32_t eHandled;          // +0x24
};





// src: PC_PDB_2019 (class name)
class HelpMessageManager : public BSTSingletonSDM<HelpMessageManager, BSTSingletonSDMOpStaticBuffer>,
                           public BSInputEventReceiver,
                           public BSTEventSink<ControlsRemappedEvent> {
public:
    // src: PC_PDB_2019 (class name)
    class Data {
    public:
        const BGSMessage* pMessage;   // +0x00
        BSFixedString UserEvent;      // +0x08
        float fDisplayTime;           // +0x10
        float fTimer;                 // +0x14
        uint64_t unk18;
        uint64_t unk20;
        uint64_t unk28;
        uint64_t unk30;
        uint64_t unk38;
    };

protected:
    virtual void PerformInputProcessing(InputEvent const* apQueueHead);
    // src: PC_PDB_2019 (callee)
    void DeactivateMessageIndex(uint32_t auiIndex);

public:
    BSTArray<Data, BSTArrayHeapAllocator> ActiveArray;  // +0x20
    uint32_t uiCurrentMessageIndex;                     // +0x38
    int32_t iCurrentMessageGroup;                       // +0x3c
    BSSpinLock HelpMessageArrayLock;                    // +0x40
    bool QueueRefreshDescriptions;                      // +0x48
};

// src: PC_PDB_2019 0x141277190
void HelpMessageManager::PerformInputProcessing(InputEvent const* apQueueHead)
{
    BSAutoLock<BSSpinLock> lock(HelpMessageArrayLock);
    for (const InputEvent* pEvent = apQueueHead; pEvent && ActiveArray.size; pEvent = pEvent->pNext) {
        const BSFixedString& userEvent = pEvent->QUserEvent();
        uint32_t count = ActiveArray.size;
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < count && index == 0xFFFFFFFF; ++i) {
            if (ActiveArray[i].UserEvent == userEvent) {
                index = i;
            }
        }
        DeactivateMessageIndex(index);
        if (pEvent->eEventType == IET_DEVICE_CONNECT) {
            QueueRefreshDescriptions = true;
        }
    }
}
}   // namespace ns_HelpMessageManager_PerformInputProcessing

// @f4 0x141277260  game/interface/HelpMessageManager.cpp:277
namespace ns_HelpMessageManager_ShowHelpMessage {
struct Data
{
    uint64_t pMessageForm;
    uint64_t strEvent;
    uint64_t strMsg;
    uint64_t strContext;
    uint64_t unk20;
    uint32_t nextFree;
    uint32_t refCount;
    uint32_t uiMessageConversionFailures;
    uint32_t generation;
    uint32_t unk38;
    uint32_t unk3c;
};

struct HelpMessageManager
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    Data* ActiveArray_pBuffer;
    uint64_t unk28;
    uint32_t ActiveArray_iSize;
    uint32_t unk34;
    uint32_t uiCurrentMessageIndex;
    uint32_t iCurrentMessageGroup;
    BSSpinLock lock;
    void ShowHelpMessage(uint32_t index);
};

bool HelpMessageManager_Data_IsInContext(Data* entry);

void HelpMessageManager::ShowHelpMessage(uint32_t auiIndex)
{
    BSAutoLock<BSSpinLock> guard(lock);

    uint32_t count = ActiveArray_iSize;
    if (uiCurrentMessageIndex >= count && auiIndex < count)
    {
        Data* entry = &ActiveArray_pBuffer[auiIndex];
        if (HelpMessageManager_Data_IsInContext(entry))
        {
            uint32_t iCurrentMessageGroup = this->iCurrentMessageGroup;
            if (iCurrentMessageGroup == 0 || iCurrentMessageGroup == entry->generation)
            {
                --entry->refCount;
                entry->nextFree = 0;
                uiCurrentMessageIndex = auiIndex;
            }
        }
    }
}
}   // namespace ns_HelpMessageManager_ShowHelpMessage

// @f4 0x1412773a0  game/interface/HelpMessageManager.cpp:154
namespace ns_HelpMessageManager_DeactivateMessageIndex {
// src: PC_PDB_2019 (BSTArray<T, BSTArrayHeapAllocator>, reduced)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t index) { return static_cast<T*>(data)[index]; }
};

// src: PC_PDB_2019 (HelpMessageManager, Game/Interface/HelpMessageManager.cpp; bases not modelled)
class HelpMessageManager
{
public:
    // src: PC_PDB_2019 (HelpMessageManager::Data, 64 bytes; reduced to the members used here)
    struct Data
    {
        char unk00[0x2c];
        uint32_t uiShowCount;   // 2c
        char unk30[8];
        bool bVisible;          // 38
        char unk39[7];
    };

protected:
    void DeactivateMessageIndex(unsigned int auiIndex);

    void ClearCurrentMessage()
    {
        BSAutoLock<BSSpinLock> lock(HelpMessageArrayLock);
        if (uiCurrentMessageIndex < ActiveArray.size) {
            if (ActiveArray[uiCurrentMessageIndex].uiShowCount == 0)
                ActiveArray[uiCurrentMessageIndex].bVisible = false;
            uiCurrentMessageIndex = (unsigned int)-1;
        }
    }

    void* unk00[4];
    BSTArray<Data> ActiveArray;          // 20
    unsigned int uiCurrentMessageIndex;  // 38
    int iCurrentMessageGroup;            // 3c
    BSSpinLock HelpMessageArrayLock;     // 40
    bool QueueRefreshDescriptions;       // 48
};

// src: PC_PDB_2019 0x1412773a0
// Hides a message; the current message is also cleared from the display.
void HelpMessageManager::DeactivateMessageIndex(unsigned int auiIndex)
{
    BSAutoLock<BSSpinLock> lock(HelpMessageArrayLock);
    if (auiIndex < ActiveArray.size) {
        if (auiIndex == uiCurrentMessageIndex) {
            ActiveArray[auiIndex].uiShowCount = 0;
            ClearCurrentMessage();
        } else {
            ActiveArray[auiIndex].bVisible = false;
        }
    }
}
}   // namespace ns_HelpMessageManager_DeactivateMessageIndex

// @f4 0x141277560  game/interface/HelpMessageManager.cpp:32
namespace ns_HelpMessageManager_Data_IsInContext {
// Interned string handle; its constructor is the game's.
class BSFixedString
{
public:
    BSFixedString(const char* a_cstr);

    bool operator==(const BSFixedString& a_rhs) const { return pData == a_rhs.pData; }

    const void* pData;              // 0x00
};


// src: PC_PDB_2019 0x14204bb50
namespace InterfaceStrings
{
    const BSFixedString& QNoMenu();
}

// The interface: owns the open menus.
class UI
{
public:
    // src: PC_PDB_2019 0x142042160
    bool GetMenuOpen(const BSFixedString& a_menuName);

    void* unk000;                   // 0x000
    void* unk008;                   // 0x008
    void* unk010;                   // 0x010
    void* unk018;                   // 0x018
    void* unk020;                   // 0x020
    void* unk028;                   // 0x028
    void* unk030;                   // 0x030
    void* unk038;                   // 0x038
    void* unk040;                   // 0x040
    void* unk048;                   // 0x048
    void* unk050;                   // 0x050
    void* unk058;                   // 0x058
    void* unk060;                   // 0x060
    void* unk068;                   // 0x068
    void* unk070;                   // 0x070
    void* unk078;                   // 0x078
    void* unk080;                   // 0x080
    void* unk088;                   // 0x088
    void* unk090;                   // 0x090
    void* unk098;                   // 0x098
    void* unk0A0;                   // 0x0A0
    void* unk0A8;                   // 0x0A8
    void* unk0B0;                   // 0x0B0
    void* unk0B8;                   // 0x0B8
    void* unk0C0;                   // 0x0C0
    void* unk0C8;                   // 0x0C8
    void* pSinksA_pBuffer;                   // 0x0D0
    void* unk0D8;                   // 0x0D8
    void* unk0E0;                   // 0x0E0
    void* unk0E8;                   // 0x0E8
    void* unk0F0;                   // 0x0F0
    void* unk0F8;                   // 0x0F8
    void* pPendingUnregistersA_pBuffer;                   // 0x100
    void* unk108;                   // 0x108
    void* unk110;                   // 0x110
    void* unk118;                   // 0x118
    void* unk120;                   // 0x120
    void* unk128;                   // 0x128
    void* unk130;                   // 0x130
    void* unk138;                   // 0x138
    void* pPendingRegistersA_pBuffer;                   // 0x140
    void* unk148;                   // 0x148
    void* unk150;                   // 0x150
    void* unk158;                   // 0x158
    void* unk160;                   // 0x160
    void* unk168;                   // 0x168
    void* unk170;                   // 0x170
    void* ReleasedMoviesA_pBuffer;                   // 0x178
    void* unk180;                   // 0x180
    void* unk188;                   // 0x188
    void* MenuStack_pBuffer;                   // 0x190
    void* unk198;                   // 0x198
    void* unk1A0;                   // 0x1A0
    void* unk1A8;                   // 0x1A8
    void* unk1B0;                   // 0x1B0
    void* unk1B8;                   // 0x1B8
    void* MenuMap_pTerminator;                   // 0x1C0
    void* unk1C8;                   // 0x1C8
    void* MenuMap_pTable;                   // 0x1D0
    void* unk1D8;                   // 0x1D8
    unsigned int uiMenuMode;            // 0x1E0
};

extern UI* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;               // the interface's instance pointer
extern unsigned int BSFixedString_QEmptyString_local_static_guard;      // guard of the static
extern BSFixedString BSFixedString_QEmptyString_empty;     // the static
extern void atexit_BSFixedString_QEmptyString_empty();            // destructor of the static

class HelpMessageManager
{
public:
    // One help message and where it is shown.
    class Data
    {
    public:
        const BGSMessage* pMessageForm;     // 0x00
        BSFixedString strEvent;             // 0x08
        BSFixedString strMsg;               // 0x10
        BSFixedString strContext;           // 0x18

        // src: PC_PDB_2019 0x141277560
        bool IsInContext() const;

    private:
        // The name every menu accepts: an empty string. This accessor is inlined at its call.
        static const BSFixedString& QEmptyString()
        {
            // Q14: initialisation of the function-local static, written out.
            unsigned int flags = BSFixedString_QEmptyString_local_static_guard;
            if ((flags & 1) == 0)
            {
                flags |= 1;
                BSFixedString_QEmptyString_local_static_guard = flags;
                new (&BSFixedString_QEmptyString_empty) BSFixedString("");
                atexit(atexit_BSFixedString_QEmptyString_empty);
            }
            return BSFixedString_QEmptyString_empty;
        }
    };
};

// src: PC_PDB_2019 0x141277560
bool HelpMessageManager::Data::IsInContext() const
{
    return strContext == InterfaceStrings::QNoMenu()
               ? BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer->uiMenuMode <= 0
               : (strContext == QEmptyString() || BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer->GetMenuOpen(strContext));
}
}   // namespace ns_HelpMessageManager_Data_IsInContext

// @f4 0x141277960  bscore/BSTArray.inl:1352
namespace ns_BSTArray_ConstructItems_HelpMessageManager {
class BSFixedString {
    const char* data;
public:
    BSFixedString(const BSFixedString&);
    ~BSFixedString();
};
class HelpMessageManager {
public:
    class Data {
        const BGSMessage* pMessageForm;
        BSFixedString strEvent, strMsg, strContext;
        float fDuration, fInterval, fTimeElapsed;
        unsigned uiShowingsLeft, uiMessageConversionFailures;
        int iGroup;
        bool bActive, bGenerateCompletionEvent;
    };
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template<class P0>
    void ConstructItems(unsigned aiStartIndex, unsigned aiCount, P0 aP0);
};
typedef HelpMessageManager::Data MessageData;
template<> template<>
// src: PC_PDB_2019 0x141277960
void BSTArray<MessageData, BSTArrayHeapAllocator>::ConstructItems<const MessageData&>(
    unsigned aiStartIndex, unsigned aiCount, const MessageData& aP0)
{
    MessageData* next = static_cast<MessageData*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) MessageData(aP0);
}
}   // namespace ns_BSTArray_ConstructItems_HelpMessageManager

// @f4 0x1412781b0  bscore/BSTArray.inl:380
namespace ns_BSTArray_HelpMessageManager_Data_BSTArrayHeapAllocator_SetSize {
// src: PC_PDB_2019 0x141b10ff0 (BSTArrayHeapAllocator::Allocate; the shared header does not declare it yet)
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
// src: PC_PDB_2019 0x141b11070 (BSTArrayHeapAllocator::Reallocate; the shared header does not declare it yet)
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// src: PC_PDB_2019 (class name)
class BSFixedString
{
public:
    // src: PC_PDB_2019
    ~BSFixedString();

    uint64_t pData;
};

class HelpMessageManager
{
public:
    // An element of the array; its fields are not identified yet.  src: PC_PDB_2019 (class name)
    class Data
    {
    public:
        uint64_t unk00;
        BSFixedString unk08;
        BSFixedString unk10;
        BSFixedString unk18;
        uint64_t unk20;
        uint64_t unk28;
        uint64_t unk30;
        uint64_t unk38;
    };
};

// The engine's dynamic array: the allocator's block followed by the element count.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    bool SetSize(uint32_t newSize);

private:
    // src: PC_PDB_2019
    void ConstructDefaultItems(uint32_t index, uint32_t count);
    // src: PC_PDB_2019
    void DestructItems(uint32_t index, uint32_t count);
};

// Sets the element count, growing the block and building or destroying elements as needed.
// src: PC_PDB_2019 0x1412781b0
template <class T, class Allocator>
bool BSTArray<T, Allocator>::SetSize(uint32_t aiNewSize)
{
    bool result = true;
    if (aiNewSize == 0) {
        T* items = static_cast<T*>(this->data);
        if (items) {
            uint32_t count = size;
            for (uint32_t i = 0; i < count; ++i) {
                items[i].~T();
            }
            size = 0;
        }
    } else if (aiNewSize == size) {
        result = true;
    } else if (aiNewSize > this->capacity) {
        if (this->capacity == 0) {
            result = BSTArrayHeapAllocator_Allocate(this, aiNewSize, sizeof(T));
        } else {
            result = BSTArrayHeapAllocator_Reallocate(this, aiNewSize, size, 0, 0, sizeof(T));
        }
        if (result) {
            ConstructDefaultItems(size, aiNewSize - size);
        }
    } else if (aiNewSize < size) {
        DestructItems(aiNewSize, size - aiNewSize);
    } else {
        ConstructDefaultItems(size, aiNewSize - size);
    }
    if (result) {
        size = aiNewSize;
    }
    return result;
}

template bool BSTArray<HelpMessageManager::Data, BSTArrayHeapAllocator>::SetSize(uint32_t);
}   // namespace ns_BSTArray_HelpMessageManager_Data_BSTArrayHeapAllocator_SetSize
