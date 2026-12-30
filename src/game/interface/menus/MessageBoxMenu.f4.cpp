// Functions of game/interface/menus/MessageBoxMenu in the original source (src: PDB 1.10.155).
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include "BSSpinLock.h"
#include <new>
#include <memory>
#include "BSTArray_inst.h"
#include "BSScrapArray.h"
#include "BSIntrusiveRefCounted.h"
#include "BSTSingletonSDM.h"
#include "BSReadWriteLock.h"
#include <intrin.h>
#include "shared/BSInputEventUser.h"
#include "shared/IMenu.h"
#include "shared/SWFToCodeFunctionHandler.h"
#include "BSFixedString.h"
#include "shared/NiColor.h"
#include "shared/BSGFxShaderFXTarget.h"
#include "BSTEventSink.h"
#include "BSTEventSource.h"
#include "shared/DynamicMemoryManagementPol.h"
#include "types/ScrapHeap.h"
#include "types/UI.h"
#include "types/UIMessage.h"
#include "types/HUDModeType.h"
#include "types/HUDModeInitParams.h"
#include "types/ApplyColorUpdateEvent.h"

// @f4 0x1412ad0b0  game/interface/menus/MessageBoxMenu.cpp:59
namespace ns_MessageMenuManager_dtor {
void BSTArrayBase_dtor(void* base);
void BSTArrayHeapAllocator_dtor(void* allocator);

extern void* BSTSingletonSDMBase_pinstanceS_MessageMenuManager;


struct BSAutoWriteLock {
    BSReadWriteLock* pLock;
    BSAutoWriteLock(BSReadWriteLock* lock) : pLock(lock) { pLock->LockForWrite(); }
    ~BSAutoWriteLock() { if (pLock) pLock->UnlockWrite(); }
};

struct MessageBoxData {
    virtual ~MessageBoxData();
};

struct MsgIt { MessageBoxData** p; MsgIt(MessageBoxData** q) : p(q) {} bool operator!=(const MsgIt& o) const { return p != o.p; } void operator++() { ++p; } MessageBoxData* operator*() const { return *p; } };
struct MessageArray : BSTArrayHeapAllocator, BSTArrayBase {
    MsgIt begin() { return MsgIt(!size ? 0 : (MessageBoxData**)data); }
    MsgIt end() { return MsgIt(!size ? 0 : (MessageBoxData**)data + size); }
    void clear() { if (data) { Deallocate(); size = 0; } }
    ~MessageArray() {
        clear();
        BSTArrayBase_dtor((char*)this + 0x10);
        BSTArrayHeapAllocator_dtor(this);
    }
};

template <class T, class Op>
struct __declspec(novtable) BSTSingletonSDM {
    ~BSTSingletonSDM() { BSTSingletonSDMBase_pinstanceS_MessageMenuManager = 0; }
    uint8_t pad;
};
struct BSTSingletonSDMOpStaticBuffer {};

class MessageMenuManager : public BSTSingletonSDM<MessageMenuManager, BSTSingletonSDMOpStaticBuffer> {
public:
    ~MessageMenuManager();

    BSReadWriteLock MessageRWLock;
    MessageArray MessagesA;
    uint32_t CurrentWarningContext;
    bool DisabledWarningsA[34];
};

// src: PC_PDB_2019 0x1412ad0b0
MessageMenuManager::~MessageMenuManager()
{
    BSAutoWriteLock lock(&MessageRWLock);
    for (MessageBoxData* p : MessagesA)
        delete p;
    MessagesA.clear();
}
}   // namespace ns_MessageMenuManager_dtor

// @f4 0x1412ad190  game/interface/menus/MessageBoxMenu.cpp:95
namespace ns_MessageMenuManager_Create {
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's allocation context for the lifetime of the scope.
struct Unknown_ContextScope {
    explicit Unknown_ContextScope(uint32_t value) : saved(etMemContextS) { etMemContextS = value; }
    ~Unknown_ContextScope() { etMemContextS = saved; }

    uint32_t saved;
};

// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];


// The engine heap and its initialisation state.
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

// MemoryManager::UpdateInitState.  src: f4decomp_symbols.json
void MemoryManager_UpdateInitState(MemoryManager* apManager, int32_t* apState);

// The engine heap, initialised on first use.
inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

// The heap policy of a BSStringT.  src: PC_PDB_2019 DynamicMemoryManagementPol
class DynamicMemoryManagementPol {
public:
    static void Deallocate(void* apMemory) { GetMemoryManager().Deallocate(apMemory, false); }
};

// The empty string.
extern const char str_empty[];

// A string on the heap.  src: PC_PDB_2019 BSStringT (layout), f4decomp_symbols.json (Set)
template <class T, int N, class Pol>
class BSStringT {
public:
    BSStringT(const T* apString) : pString(nullptr), sLen(0), sMaxLen(0) { Set(apString, 0); }
    ~BSStringT()
    {
        if (pString) {
            Pol::Deallocate(pString);
            pString = nullptr;
        }
    }

    bool Set(const T* apString, size_t auiLength);

    const T* c_str() const { return pString ? pString : str_empty; }
    int Compare(const T* apString) const
    {
        const T* pText = c_str();
        if (apString) {
            return _stricmp(pText, apString);
        }
        if (pString) {
            return 1;
        }
        return 0;
    }

    T* pString;
    uint16_t sLen;
    uint16_t sMaxLen;
};

typedef BSStringT<char, -1, DynamicMemoryManagementPol> BSString;

// The scrap-heap block of a BSScrapArray.  src: PC_PDB_2019 (layout), f4decomp_symbols.json (Deallocate)
class BSScrapArrayAllocator {
public:
    void Deallocate();

    ScrapHeap* pScrapHeap;
    void* pBuffer;
    uint32_t uiAllocSize;
};

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

// BSTArrayBase::BSTArrayBase and BSTArrayBase::~BSTArrayBase.  src: f4decomp_symbols.json
void BSTArrayBase_ctor(BSTArrayBase* base) throw();
void BSTArrayBase_dtor(BSTArrayBase* base) throw();

// A BSTArray on the scrap allocator.  src: PC_PDB_2019 BSScrapArray
template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    BSScrapArray()
    {
        pScrapHeap = nullptr;
        pBuffer = nullptr;
        uiAllocSize = 0;
        BSTArrayBase_ctor(this);
    }
    ~BSScrapArray()
    {
        if (pBuffer) {
            T* item = static_cast<T*>(pBuffer);
            uint32_t count = size;
            for (uint32_t i = 0; i < count; ++i) {
                item->~T();
                ++item;
            }
            BSScrapArrayAllocator::Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }

    void Add(const char* apString)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), uiAllocSize, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff) {
            new (static_cast<T*>(pBuffer) + index) T(apString);
        }
    }
};


// Locks a BSReadWriteLock for reading.  src: PC_PDB_2019 (BSAutoLock<BSReadWriteLock,BSReadLockPolicy>)
template <class T>
struct BSReadLockPolicy {
    static void Lock(T& lock) { lock.LockForRead(); }
    static void Unlock(T& lock) { lock.UnlockRead(); }
};

// A position in a BSTArray.
template <class T>
class Unknown_Iterator {
public:
    explicit Unknown_Iterator(T* item) : item(item) {}
    T& operator*() const { return *item; }
    Unknown_Iterator& operator++()
    {
        ++item;
        return *this;
    }
    bool operator!=(const Unknown_Iterator& other) const { return item != other.item; }

    T* item;
};

class MessageBoxData;

// A BSTArray<MessageBoxData*, BSTArrayHeapAllocator>.  src: PC_PDB_2019 (BSTArray layout)
class Unknown_MessageArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    Unknown_Iterator<MessageBoxData*> begin()
    {
        MessageBoxData** first;
        if (size == 0) {
            first = nullptr;
        } else {
            first = static_cast<MessageBoxData**>(data);
        }
        return Unknown_Iterator<MessageBoxData*>(first);
    }
    Unknown_Iterator<MessageBoxData*> end()
    {
        MessageBoxData** last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<MessageBoxData**>(data) + size;
        }
        return Unknown_Iterator<MessageBoxData*>(last);
    }
};

// The data of one queued message box.  src: PC_PDB_2019 MessageBoxData
class MessageBoxData {
public:
    uint64_t unk00;
    uint64_t Menu_pData;
    uint64_t unk10;
    BSString strHeaderText;
    BSString strBodyText;
};

// Receives the button a message box was closed with.  src: PC_PDB_2019 IMessageBoxCallback
class IMessageBoxCallback;

// The kinds of message box.  src: PC_PDB_2019 WARNING_TYPES
enum WARNING_TYPES {
};

// Shows message boxes.  src: PC_PDB_2019 MessageMenuManager
class MessageMenuManager {
public:
    void Create(const char* apHeaderText, const char* apBodyText, IMessageBoxCallback* apCallback, WARNING_TYPES aWarningContext, const char* apBtn1, const char* apBtn2, const char* apBtn3, const char* apBtn4, bool aEnsureUnique);
    void Create_VariableButtons(const char* apHeaderText, const char* apBodyText, IMessageBoxCallback* apCallback, WARNING_TYPES aWarningContext, const BSScrapArray<BSString>& arButtonA, bool abModal, bool aEnsureUnique);

    uint32_t unk00;
    BSReadWriteLock MessageRWLock;
    Unknown_MessageArray MessagesA;
};

// Queues a message box with up to four buttons, unless one with the same body text is already queued and only one
// is wanted.  src: PC_PDB_2019 0x1412ad190
void MessageMenuManager::Create(const char* apHeaderText, const char* apBodyText, IMessageBoxCallback* apCallback, WARNING_TYPES aWarningContext, const char* apBtn1, const char* apBtn2, const char* apBtn3, const char* apBtn4, bool aEnsureUnique)
{
    Unknown_ContextScope contextScope(0x42);
    bool bCreate = true;
    if (aEnsureUnique) {
        BSAutoLock<BSReadWriteLock, BSReadLockPolicy> guard(MessageRWLock);
        for (auto it = MessagesA.begin(), last = MessagesA.end(); it != last; ++it) {
            if ((*it)->strBodyText.Compare(apBodyText) == 0) {
                bCreate = false;
                break;
            }
        }
    }
    if (bCreate) {
        BSScrapArray<BSString> kbuttonNames;
        kbuttonNames.Add(apBtn1);
        if (apBtn2) {
            kbuttonNames.Add(apBtn2);
        }
        if (apBtn3) {
            kbuttonNames.Add(apBtn3);
        }
        if (apBtn4) {
            kbuttonNames.Add(apBtn4);
        }
        Create_VariableButtons(apHeaderText, apBodyText, apCallback, aWarningContext, kbuttonNames, true, aEnsureUnique);
    }
}
}   // namespace ns_MessageMenuManager_Create

// @f4 0x1412ad4e0  game/interface/menus/MessageBoxMenu.cpp:134
#pragma push_macro("BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
namespace ns_MessageMenuManager_Create_VariableButtons {
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
extern const char str_empty[];
template <class T, int MaxLen, template <class, int> class Policy> class BSStringT;
template <class T, int MaxLen> class DynamicMemoryManagementPol;
typedef BSStringT<char, -1, DynamicMemoryManagementPol> BSString;
extern bool BSStringT_char_1_DynamicMemoryManagementPol_Set(BSString *, const char *, size_t);
template <class T, int MaxLen> class DynamicMemoryManagementPol {};

template <class T, int MaxLen, template <class, int> class Policy>
class BSStringT : public Policy<T, MaxLen> {
  public:
    T *pString;
    unsigned short sLen, sMaxLen;

    ~BSStringT() {
        if (pString)
            MemoryManager::Instance().Deallocate(pString, false);
    }
    unsigned short StoredLength() const { return sLen; }
    const T *QData() const { return pString; }
    unsigned Length() const { return StoredLength() == 65535 ? unsigned(strlen(QData())) : StoredLength(); }
    BSStringT(const char *str) : pString(0), sLen(0), sMaxLen(0) { BSStringT_char_1_DynamicMemoryManagementPol_Set(this, str, 0); }
    void truncate(size_t n) {
        if (pString && n < Length()) {
            pString[n] = 0;
            sLen = static_cast<unsigned short>(n <= 65535 ? n : 65535);
        }
    }
    void replace(size_t n, T ch) {
        if (pString && n < Length())
            pString[n] = ch;
    }
    static const T *EmptyString() { return str_empty; }
    const T *c_str() const { return QData() ? QData() : EmptyString(); }
};

// The allocation call passes the policy object first and writes through the third argument.
// @f4-second-body 0x140043110
unsigned __int64 DynamicMemoryManagementPol_char_1_Allocate(DynamicMemoryManagementPol<char, -1> *self, unsigned __int64 uiSize,
                               char *&arpArray) {
    const size_t limit = static_cast<size_t>(-1);
    const size_t size = limit < uiSize ? limit : uiSize;
    arpArray = static_cast<char *>(MemoryManager::Instance().Allocate(size, 0, false));
    return arpArray ? size : 0;
}

// The destination string precedes the source and length limit.
// @f4-second-body 0x140044040
bool BSStringT_char_1_DynamicMemoryManagementPol_Set(BSString *self, const char *apString, unsigned __int64 auiMaxLen) {
    size_t length = apString ? strlen(apString) : 0;
    if (!auiMaxLen)
        auiMaxLen = length + 1;
    else
        ++auiMaxLen;
    char *old = self->pString;
    if (auiMaxLen > self->sMaxLen) {
        size_t capacity = DynamicMemoryManagementPol_char_1_Allocate(self, auiMaxLen, self->pString);
        self->sMaxLen = static_cast<unsigned short>(capacity <= 65535 ? capacity : 65535);
        if (self->sMaxLen < auiMaxLen)
            auiMaxLen = self->sMaxLen;
    }
    if (auiMaxLen <= length)
        length = auiMaxLen - 1;
    if (self->pString) {
        if (apString) {
            if (self->sMaxLen >= 1) {
                size_t copied = self->sMaxLen < length ? self->sMaxLen : length;
                if (apString + length > self->pString && self->pString + copied > apString)
                    memmove_s(self->pString, copied, apString, length);
                else
                    memcpy_s(self->pString, copied, apString, length);
                self->pString[length] = 0;
                self->sLen = static_cast<unsigned short>(length <= 65535 ? length : 65535);
            } else {
                self->sLen = 0;
            }
        } else if (auiMaxLen) {
            *self->pString = 0;
            self->sLen = 0;
        } else {
            self->pString = 0;
            self->sLen = self->sMaxLen = 0;
        }
        if (old != self->pString && old)
            MemoryManager::Instance().Deallocate(old, false);
    }
    return length != 0;
}

typedef BSTArray<BSString, BSScrapArrayAllocator> ButtonNames;
class UIMessage;
class MessageBoxData;
class MessageMenuManager;
enum WARNING_TYPES { kPriorityWarning = 26, kNoWarning = 34 };
namespace BSStringUtilities {
bool IsWhitespace(char);
}
namespace nsMessageBoxMenu {
int MessageDataCompare(const MessageBoxData *, const MessageBoxData *);
}
// The button copy takes the destination array first and the scrap array by address.
extern void BSTArray_ctor_MessageBoxMenu(BSTArray<BSString, BSTArrayHeapAllocator> *, const ButtonNames *);
extern __declspec(thread) unsigned etMemContextS;
extern UI *BSTSingletonSDMBase_pinstanceS_UIMessageQueue;
struct MenuState {
    char state[0xc5];
    bool closing, closed;
    bool IsClosing() const { return closing || closed; }
    static MenuState *GetInstance();
};
extern MenuState *tes_2;
inline MenuState *MenuState::GetInstance() { return tes_2; }

struct MemoryContext {
    unsigned previous;
    MemoryContext(unsigned setting) : previous(etMemContextS) { etMemContextS = setting; }
    ~MemoryContext() { etMemContextS = previous; }
};
class IMessageBoxCallback : public BSIntrusiveRefCounted {
  public:
    virtual ~IMessageBoxCallback();
    void IncRef() { _InterlockedIncrement(reinterpret_cast<long *>(&uiRefCount)); }
};
class UIMessage {
  public:
    virtual ~UIMessage();
    char state[16];

  protected:
    UIMessage();
};
class MessageBoxData : public UIMessage {
  public:
    virtual ~MessageBoxData();
    static void *operator new(size_t size) { return MemoryManager::Instance().Allocate(size, 0, false); }
    BSString header, body;
    BSTArray<BSString, BSTArrayHeapAllocator> buttonNames;
    WARNING_TYPES context;
    IMessageBoxCallback *callback;
    int priority;
    bool modal, ensureUnique;

    __forceinline MessageBoxData(const BSString &title, const BSString &text, IMessageBoxCallback *handler,
                                 WARNING_TYPES warning, const ButtonNames &names, bool isModal, bool unique)
        : header(title.c_str()), body(text.c_str()) {
        BSTArray_ctor_MessageBoxMenu(&buttonNames, &names);
        context = warning;
        callback = handler;
        if (handler)
            handler->IncRef();
        priority = warning == kPriorityWarning ? 10 : 17;
        modal = isModal;
        ensureUnique = unique;
    }
};
struct CallbackReference {
    IMessageBoxCallback *ptr;
    CallbackReference(IMessageBoxCallback *p) : ptr(p) {
        if (p)
            p->IncRef();
    }
    ~CallbackReference() {
        if (ptr) {
            unsigned count = ptr->DecRef();
            if (!count)
                delete ptr;
        }
    }
};
struct MessagesArray : BSTArray<MessageBoxData *, BSTArrayHeapAllocator> {
    MessageBoxData *operator[](unsigned index) const {
        return static_cast<MessageBoxData *const *>(QBuffer())[index];
    }
    __forceinline void insert(MessageBoxData *item) {
        int first = 0;
        unsigned position = ~0u;
        if (size == 0)
            position = 0;
        else {
            int last = static_cast<int>(size) - 1;
            while (first <= last && position == ~0u) {
                int mid = first + ((last - first) >> 1);
                int order = nsMessageBoxMenu::MessageDataCompare(item, (*this)[mid]);
                if (order > 0)
                    first = mid + 1;
                else if (order < 0)
                    last = mid - 1;
                else
                    position = mid;
            }
        }
        if (position == ~0u)
            position = first;
        if (position != ~0u) {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
            if (InsertUninitialized(functor, QBuffer(), QAllocSize(), position, sizeof(item))) {
                new (static_cast<MessageBoxData **>(QBuffer()) + position) MessageBoxData *(item);
            }
        }
    }
};
template <bool Write> struct ScopedMessageLock {
    BSReadWriteLock *lock;
    ScopedMessageLock(BSReadWriteLock *p) : lock(p) {
        if (Write)
            lock->LockForWrite();
        else
            lock->LockForRead();
    }
    ~ScopedMessageLock() {
        if (lock) {
            if (Write)
                lock->UnlockWrite();
            else
                lock->UnlockRead();
        }
    }
};
class MessageMenuManager : public BSTSingletonSDM<MessageMenuManager, BSTSingletonSDMOpStaticBuffer> {
  public:
    void ShowMessages();
    BSReadWriteLock MessageRWLock;
    MessagesArray MessagesA;
    WARNING_TYPES CurrentWarningContext;
    bool DisabledWarningsA[34];
    void Create_VariableButtons(const char *, const char *, IMessageBoxCallback *, WARNING_TYPES,
                                const ButtonNames &, bool, bool);
};
// src: PC_PDB_2019 0x1412ad4e0
void MessageMenuManager::Create_VariableButtons(const char *apHeaderText, const char *apBodyText,
                                                IMessageBoxCallback *apCallback,
                                                WARNING_TYPES aWarningContext,
                                                const ButtonNames &arButtonNamesA, bool abModal,
                                                bool aEnsureUnique) {
    MemoryContext memoryContext(66);
    CallbackReference callbackRef(apCallback);
    if (MenuState::GetInstance() && MenuState::GetInstance()->IsClosing())
        return;
    bool allowed;
    {
        ScopedMessageLock<false> lock(&MessageRWLock);
        allowed = (MenuState::GetInstance() && !MenuState::GetInstance()->IsClosing()) ||
                  (BSTSingletonSDMBase_pinstanceS_UIMessageQueue && (MessagesA.size < 20 || aWarningContext == kPriorityWarning) &&
                   aWarningContext != kNoWarning && !DisabledWarningsA[aWarningContext]);
    }
    if (!allowed)
        return;

    BSString strHeaderText(apHeaderText);
    BSString strBodyText(apBodyText);
    size_t length = strBodyText.Length();
    if (length) {
        bool trimming = BSStringUtilities::IsWhitespace(strBodyText.c_str()[length - 1]);
        do {
            --length;
            if (trimming && !BSStringUtilities::IsWhitespace(strBodyText.c_str()[length])) {
                strBodyText.truncate(length + 1);
                trimming = false;
            }
            if (strBodyText.c_str()[length] == '\r')
                strBodyText.replace(length, ' ');
        } while (length);
    }
    {
        ScopedMessageLock<true> lock(&MessageRWLock);
        MessageBoxData *item = new MessageBoxData(strHeaderText, strBodyText, apCallback, aWarningContext,
                                                  arButtonNamesA, abModal, aEnsureUnique);
        MessagesA.insert(item);
    }
    ShowMessages();
}
}   // namespace ns_MessageMenuManager_Create_VariableButtons
#pragma pop_macro("BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")

// @f4 0x1412adcb0  game/interface/menus/MessageBoxMenu.cpp:272
namespace ns_MessageBoxMenu_ctor {
namespace Scaleform {
// A counted pointer of Scaleform objects.  src: PC_PDB_2019 (class name)
template <class T>
class Ptr {
public:
    T* pObject;
};
namespace GFx {
// A Scaleform movie.  src: PC_PDB_2019 (class name)
class Movie {
public:
    // How a movie fills its view.  src: PC_PDB_2019 (enum name); values src: modding community (CommonLibF4)
    enum ScaleModeType {
        kNoScale = 0,
        kShowAll = 1,
        kExactFit = 2,
        kNoBorder = 3,
    };
};
// A value passed between the game and its Scaleform movies (0x20 bytes).  src: PC_PDB_2019 (layout)
class Value {
public:
    void* pObjectInterface;
    uint32_t Type;
    void* pData;
    uint64_t DataAux;
};
}  // namespace GFx
}  // namespace Scaleform

// The colours of the HUD.  src: PC_PDB_2019 (enum name); values src: modding community (CommonLibF4)
enum HUDColorTypes {
    kNoColorMultiplier = 0,
    kMenuNoColorBackground = 1,
    kGameplayHUDColor = 2,
    kHUDColor3 = 3,
};
// The colours of a shaded background.  src: PC_PDB_2019 (enum name); values src: reasoned
enum BackgroundColorTypes {
    kBackgroundColor_Normal = 0,
    kBackgroundColor_HUD = 1,
};


// A movie object the game holds.  src: PC_PDB_2019 (class name)
class BSGFxObject {
public:
    // Makes a T from the arguments and gives it to the pointer.  src: PC_PDB_2019 (bound names)
    template <class T, class A>
    static void make_unique_ptr(std::unique_ptr<T>& pointer, A& argument);
    template <class T, class A, class B>
    static void make_unique_ptr(std::unique_ptr<T>& pointer, A& argument1, B& argument2);
    // Makes a T, held through its base.  src: PC_PDB_2019 (bound name)
    template <class T, class Base, class A>
    static void make_unique_ptr(std::unique_ptr<Base>& pointer, A& argument);
};

// A BSTArray of pointers.  src: PC_PDB_2019 (class name BSTArray)
template <class T>
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase {
    void push_back(T item)
    {
        uint32_t currentCapacity = capacity;
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
        uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(T));
        new (&static_cast<T*>(data)[index]) T(item);
    }
    // Adds an item when there is room.  src: reasoned
    uint32_t Add(T item)
    {
        uint32_t currentCapacity = capacity;
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
        uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(T));
        if (index != uint32_t(-1)) {
            new (&data[index]) T(item);
        }
        return index;
    }
};

class IMenu;

// Loads the menus' movies.  src: PC_PDB_2019 (class name)
class BSScaleformManager {
public:
    // src: PC_PDB_2019 (bound name)
    bool LoadMovie(IMenu& menu, Scaleform::Ptr<Scaleform::GFx::Movie>& movie, const char* name, const char* rootPath,
        Scaleform::GFx::Movie::ScaleModeType scaleMode, float backgroundAlpha);
};
// The Scaleform manager singleton.  src: PC_PDB_2019 (BSScaleformManager* pinstanceS)
extern BSScaleformManager* BSTSingletonSDMBase_pinstanceS_BSScaleformManager;

// What a message to a menu asks.  src: PC_PDB_2019 (enum name); values src: modding community (CommonLibF4)
enum UI_MESSAGE_TYPE {
    kMessage_Update = 0,
    kMessage_Show = 1,
    kMessage_Reshow = 2,
    kMessage_Hide = 3,
};
// The queue of messages to the menus.  src: PC_PDB_2019 (class name)
class UIMessageQueue {
public:
    // src: PC_PDB_2019 (bound name)
    void AddMessage(const BSFixedString& menu, UI_MESSAGE_TYPE type);
};
// The UI message queue.  src: PC_PDB_2019 (UIMessageQueue* pinstanceS)
extern UIMessageQueue* BSTSingletonSDMBase_pinstanceS_UIMessageQueue;

// The alpha of the shaded objects.  src: reasoned
extern float real_3f800000;

// A menu.  src: PC_PDB_2019 (class name); layout src: modding community (CommonLibF4)
class IMenu : public SWFToCodeFunctionHandler, public BSInputEventUser {
public:
    Scaleform::GFx::Value menuObj;                         // +20
    Scaleform::Ptr<Scaleform::GFx::Movie> uiMovie;         // +40
    BSFixedString menuName;                                // +48
    BSFixedString customRendererName;                      // +50
    unsigned int menuFlags;                                // +58
    uint8_t pad5C[8];
    uint8_t depthPriority;                                 // +64
    uint8_t pad65[3];
    unsigned int inputContext;                             // +68
    uint8_t pad6C[4];
};
// A menu with shader-effect objects and a button bar.  src: PC_PDB_2019 (class name)
class GameMenuBase : public IMenu {
protected:
    // src: PC_PDB_2019 (bound names)
    GameMenuBase();
    void SetUpButtonBar(BSGFxShaderFXTarget& buttonBar, const char* name, HUDColorTypes colorType);
    void SetMenuHUDMode(const HUDModeType& mode);

public:
    PointerArray<BSGFxShaderFXTarget*> shaderFXObjects;    // +70
    std::unique_ptr<BSGFxShaderFXTarget> filterHolder;     // +88  src: modding community (CommonLibF4)
    uint8_t pad90[0x50];
};


class MenuModeChangeEvent;
// A source of one event.  src: PC_PDB_2019 (class name)
template <class Event>
class BSTEventSource {
public:
    // src: PC_PDB_2019 (bound name)
    void RegisterSink(BSTEventSink<Event>* sink);
};

// The menu system.  src: PC_PDB_2019 (class name); layout src: reasoned (the menu mode event source at +70)
class UI {
public:
    uint8_t pad00[0x70];
    BSTEventSource<MenuModeChangeEvent> menuModeChangeEventSource;   // +70
};
// The menu system singleton.  src: PC_PDB_2019 (UI* pinstanceS)
extern UI* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;

class MessageBoxData;

// The message box menu.  src: PC_PDB_2019 (class name, bases and field name)
class MessageBoxMenu : public GameMenuBase, public BSTEventSink<MenuModeChangeEvent> {
public:
    // src: PC_PDB_2019 (bound name)
    MessageBoxMenu(const UIMessage& arMessage);
    virtual ~MessageBoxMenu();

    // The message box's movie object.  src: PC_PDB_2019 (class name)
    class FXMessageBoxMenu : public BSGFxShaderFXTarget {
    };

    MessageBoxData* pCurrMessage;   // +E8
};

// Builds the message box menu: its movie, its movie object, kept with the shaded objects, and the menu mode events.
// src: PC_PDB_2019 0x1412adcb0
MessageBoxMenu::MessageBoxMenu(const UIMessage&)
    : pCurrMessage(0)
{
    menuFlags |= 0x8018499;
    BSTSingletonSDMBase_pinstanceS_BSScaleformManager->LoadMovie(*this, uiMovie, "MessageBoxMenu", "root1.Menu_mc", Scaleform::GFx::Movie::kNoBorder, 0.0f);
    BSGFxObject::make_unique_ptr<FXMessageBoxMenu>(filterHolder, menuObj);
    shaderFXObjects.push_back(filterHolder.get());
    BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer->menuModeChangeEventSource.RegisterSink(this);
}
}   // namespace ns_MessageBoxMenu_ctor

// @f4 0x1412ae500  game/interface/menus/MessageBoxMenu.cpp:366
namespace ns_MessageBoxMenu_OnButtonPress {
// UI sound played when a message box button is pressed, and its flags.
extern const char* sMenuOKSoundFile_uValue_str;
extern unsigned int uMenuPreESMAttenmB_uValue_str;

namespace UIUtils
{
void PlayMenuSound_PreESM(const char* soundName, unsigned int flags);
}

class IMessageBoxCallback
{
public:
    virtual ~IMessageBoxCallback();
    virtual void operator()(unsigned char buttonIndex);

    void IncRef() { _InterlockedIncrement(&refCount); }

    volatile long refCount;   // 08
};

template <class T>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pObject(0) {}
    ~BSTSmartPointer()
    {
        if (pObject && _InterlockedDecrement(&pObject->refCount) == 0)
            delete pObject;
    }
    BSTSmartPointer& operator=(const BSTSmartPointer& other)
    {
        T* old = pObject;
        if (other.pObject)
        {
            pObject = other.pObject;
            pObject->IncRef();
        }
        else
            pObject = 0;
        if (old && _InterlockedDecrement(&old->refCount) == 0)
            delete old;
        return *this;
    }
    T* operator->() const { return pObject; }
    operator T*() const { return pObject; }

    T* pObject;
};

class MessageBoxData
{
public:
    char pad0[0x50];
    int warningType;                                // 50
    BSTSmartPointer<IMessageBoxCallback> callback;  // 58
};

class MessageMenuManager
{
public:
    char pad0[0x28];
    int lastWarningType;   // 28
};

extern MessageMenuManager* BSTSingletonSDMBase_pinstanceS_MessageMenuManager;

class MessageBoxMenu
{
public:
protected:
    void OnButtonPress(unsigned int buttonIndex);
    void ShowMessage();

public:

    char pad0[0xe8];
    MessageBoxData* pCurrentMessage;   // e8
};

// src: symbol map (?OnButtonPress@MessageBoxMenu@@IEAAXI@Z)
void MessageBoxMenu::OnButtonPress(unsigned int auiButtonIndex)
{
    BSTSmartPointer<IMessageBoxCallback> callback;
    unsigned char button = 0;
    if (pCurrentMessage)
    {
        BSTSingletonSDMBase_pinstanceS_MessageMenuManager->lastWarningType = pCurrentMessage->warningType;
        callback = pCurrentMessage->callback;
        button = (unsigned char)auiButtonIndex;
        UIUtils::PlayMenuSound_PreESM(sMenuOKSoundFile_uValue_str, uMenuPreESMAttenmB_uValue_str);
    }
    ShowMessage();
    if (callback)
        (*callback)(button);
}
}   // namespace ns_MessageBoxMenu_OnButtonPress

// @f4 0x1412ae5b0  game/interface/menus/MessageBoxMenu.cpp:264
namespace ns_MessageBoxMenu_FXMessageBoxMenu_ctor {
namespace Scaleform {
namespace GFx {

// A movie.  src: PC_PDB_2019 (class name)
class Movie {
public:
    // Scaleform::GFx::Movie::CreateString  src: PC_PDB_2019 (bound name)
    void CreateString(class Value* value, const char* string);
};

// A value passed between the game and its Scaleform movies (0x20 bytes).  src: PC_PDB_2019 (layout)
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VT_Boolean = 2,
        VT_Number = 5,
        VTC_ManagedBit = 0x40,
    };

    union ValueUnion {
        double NValue;
        bool BValue;
        const char* pString;
        void* pData;
    };

    // The movie side of a managed value.  src: PC_PDB_2019 (class name)
    class ObjectInterface {
    public:
        // Scaleform::GFx::Value::ObjectInterface::ObjectAddRef  // src: PC_PDB_2019 (bound name)
        void ObjectAddRef(Value* value, void* data);
        // Scaleform::GFx::Value::ObjectInterface::ObjectRelease  // src: PC_PDB_2019 0x1420b9c80
        void ObjectRelease(Value* value, void* data);
    };

    Value() : pObjectInterface(0), Type(VT_Undefined) {}
    Value(double v) : pObjectInterface(0), Type(VT_Number) { mValue.NValue = v; }
    Value(bool v) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = v; }
    Value(const Value& src) : pObjectInterface(0), Type(src.Type), mValue(src.mValue), DataAux(src.DataAux)
    {
        if (src.IsManagedValue()) {
            AcquireManagedValue(src);
        }
    }
    ~Value()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Undefined;
    }

    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }
    void AcquireManagedValue(const Value& src)
    {
        pObjectInterface = src.pObjectInterface;
        pObjectInterface->ObjectAddRef(this, mValue.pData);
    }
    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, mValue.pData);
        pObjectInterface = 0;
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    uint64_t DataAux;

protected:
    // Leaves the value unset, for the game's GFxValue, whose constructor does not initialise it.  src: reasoned
    // (the game's code stores nothing before passing a new GFxValue to GetChildElement)
    struct NoInit {};
    Value(NoInit) {}
};

}  // namespace GFx
}  // namespace Scaleform

// The game's handle on a movie value.  src: PC_PDB_2019 (class name)
class GFxValue : public Scaleform::GFx::Value {
public:
    GFxValue() : Scaleform::GFx::Value(NoInit()) {}
};

// GetChildElement  // src: PC_PDB_2019 0x1420f0dc0
GFxValue* GetChildElement(GFxValue* parent, GFxValue& child, const char* name);

// A movie object the game holds (0x38 bytes: the value and its display data).  src: PC_PDB_2019 (class name);
// size src: reasoned (BSTSmallArrayHeapAllocator<0x118> holds five)
class BSGFxObject : public GFxValue {
public:
    // BSGFxObject::BSGFxObject  // src: PC_PDB_2019 (bound name)
    BSGFxObject(const Scaleform::GFx::Value& value);
    // BSGFxObject::GetMemberObjectByPath  // src: PC_PDB_2019 0x1420f0e00
    Scaleform::GFx::Value GetMemberObjectByPath(const char* path) const;
    // BSGFxObject::SetMemberBool  // src: PC_PDB_2019 0x1420f1130
    void SetMemberBool(const char* name, bool value);
    // BSGFxObject::GetMemberFloat  // src: PC_PDB_2019 0x1420f1020
    float GetMemberFloat(const char* name) const;
    // BSGFxObject::GetParentMovie  // src: PC_PDB_2019 (bound name)
    Scaleform::GFx::Movie& GetParentMovie();
    // BSGFxObject::Invoke  src: PC_PDB_2019 (bound name)
    bool Invoke(const char* name, Scaleform::GFx::Value* result, const Scaleform::GFx::Value* args, uint32_t argCount);

    uint8_t displayData[0x18];
};

// A display object of a movie.  src: PC_PDB_2019 (class name); layout src: reasoned (the vtable store at +0, the
// movie object at +8)
class BSGFxDisplayObject : public BSGFxObject {
public:
    // How a display object is created inside its parent.  src: PC_PDB_2019 (struct name); size src: reasoned
    struct DisplayObjectInit {
        uint8_t pad00[0x110];
    };

    virtual ~BSGFxDisplayObject();
    uint8_t pad40[0x10];
};

enum BSEventNotifyControl {
    kContinue = 0,
};


// The HUD colours.  src: modding community (CommonLibF4)
enum HUDColorTypes {
    kNoColorMultiplier = 0,
    kMenuNoColorBackground = 1,
    kGameplayHUDColor = 2,
    kPlayerSetColor = 3,
    kPowerArmorColorOnly = 4,
    kWarningColor = 5,
    kAltWarningColor = 6,
    kCustomColor = 7,
};

enum BackgroundColorTypes {
    kBackgroundColorDefault = 0,
    kBackgroundColorStandard = 1,
};

// A BSTArray of pointers.  src: PC_PDB_2019 (class name BSTArray)
template <class T>
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase {
    template <class U>
    uint32_t Add(const U& item)
    {
        uint32_t currentCapacity = capacity;
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
        uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(T));
        if (index != (uint32_t)-1) {
            new (&data[index]) T(item);
        }
        return index;
    }
    uint32_t Add(T&& item)
    {
        uint32_t currentCapacity = capacity;
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
        uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(T));
        new (&static_cast<T*>(data)[index]) T(static_cast<T&&>(item));
        return index;
    }
};

// A display object drawn with the game's shader effects.  src: PC_PDB_2019 (class name); layout src: modding
// community (CommonLibF4: shaderFXObjects at +0x90)
class BSGFxShaderFXTarget : public BSGFxDisplayObject, public BSTEventSink<ApplyColorUpdateEvent> {
public:
    // BSGFxShaderFXTarget::BSGFxShaderFXTarget  // src: PC_PDB_2019 0x1420f1770
    BSGFxShaderFXTarget(const Scaleform::GFx::Value& value);
    // src: PC_PDB_2019 (bound name)
    BSGFxShaderFXTarget(BSGFxDisplayObject& parent, const BSGFxDisplayObject::DisplayObjectInit& init);
    virtual ~BSGFxShaderFXTarget();
    BSEventNotifyControl ProcessEvent(const ApplyColorUpdateEvent& event, BSTEventSource<ApplyColorUpdateEvent>* source);

    // BSGFxShaderFXTarget::EnableShadedBackground  // src: PC_PDB_2019 0x1420f1c20
    void EnableShadedBackground(BackgroundColorTypes type, float alpha);
    // BSGFxShaderFXTarget::CreateAndSetFiltersToHUD  src: PC_PDB_2019 (bound name)
    void CreateAndSetFiltersToHUD(HUDColorTypes type, float alpha);

    uint8_t pad58[0x38];
    PointerArray<BSGFxShaderFXTarget*> shaderFXObjects;  // +90
    uint8_t padA8[0x8];
};

// The HUD modes a HUD part shows in.  src: PC_PDB_2019 (struct name)

// One part of the HUD.  src: PC_PDB_2019 (class name); size src: reasoned (the first member of each part at +0xF8)
class HUDComponentBase : public BSGFxShaderFXTarget {
public:
    // HUDComponentBase::HUDComponentBase  // src: PC_PDB_2019 0x140a22a70
    HUDComponentBase(const Scaleform::GFx::Value& value, const char* name, const HUDModeInitParams& params);

    uint8_t padB0[0x48];
};

namespace MessageBoxMenu {
    // The message box's movie root.  src: PC_PDB_2019 (class name); layout src: PC_PDB_2019
    class FXMessageBoxMenu : public BSGFxShaderFXTarget {
    public:
        FXMessageBoxMenu(const Scaleform::GFx::Value& arValue);
        BSEventNotifyControl ProcessEvent(const ApplyColorUpdateEvent& event, BSTEventSource<ApplyColorUpdateEvent>* source);

        BSGFxShaderFXTarget BGRect_mc;        // +0B0
        BSGFxShaderFXTarget BGRectBlack_mc;   // +160
    };
}

// Builds the message box's backgrounds, colours the box with the HUD colour and registers the backgrounds for the
// shader effects.  src: PC_PDB_2019 0x1412ae5b0
MessageBoxMenu::FXMessageBoxMenu::FXMessageBoxMenu(const Scaleform::GFx::Value& arValue)
    : BSGFxShaderFXTarget(arValue),
      BGRect_mc(*GetChildElement(this, GFxValue(), "BGRect_mc")),
      BGRectBlack_mc(*GetChildElement(this, GFxValue(), "BGRectBlack_mc"))
{
    CreateAndSetFiltersToHUD(kGameplayHUDColor, 1.0f);
    shaderFXObjects.Add(&BGRect_mc);
    shaderFXObjects.Add(&BGRectBlack_mc);
}
}   // namespace ns_MessageBoxMenu_FXMessageBoxMenu_ctor

// @f4 0x1412aed80  bscore/BSTArray.inl:121
namespace ns_BSTArray_ctor_MessageBoxMenu {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// src: f4decomp_symbols.json (BSTArrayHeapAllocator::BSTArrayHeapAllocator, BSTArrayBase::BSTArrayBase,
// BSTArrayBase::InitialReserve)
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator) throw();
void BSTArrayBase_ctor(BSTArrayBase* base) throw();
bool BSTArrayBase_InitialReserve(BSTArrayBase* base, Unknown_Functor& functor, uint32_t count, uint32_t itemSize);


// The engine's string.  src: PC_PDB_2019 0x1412aed80 (BSStringT<char,-1,DynamicMemoryManagementPol>)
template <class T, int MaxLength, class Policy>
class BSStringT {
public:
    BSStringT(const BSStringT& aCopy) : pString(nullptr), sLen(0), sMaxLen(0) { Set(aCopy.c_str(), 0); }

    const T* c_str() const { return pString ? pString : ""; }
    bool Set(const T* apString, size_t aMaxLength);

    T* pString;
    uint16_t sLen;
    uint16_t sMaxLen;
};

// A position in a BSTArray.
template <class T>
class Unknown_Iterator {
public:
    explicit Unknown_Iterator(T* item) : item(item) {}
    T& operator*() const { return *item; }
    Unknown_Iterator& operator++()
    {
        ++item;
        return *this;
    }
    bool operator!=(const Unknown_Iterator& other) const { return item != other.item; }

    T* item;
};


// The scrap-heap block of a BSScrapArray.  src: PC_PDB_2019 BSScrapArrayAllocator
class Unknown_ScrapAllocator {
public:
    ScrapHeap* pScrapHeap;
    void* pBuffer;
    uint32_t uiAllocSize;
};

// A BSTArray on the scrap heap.  src: PC_PDB_2019 0x1412aed80 (BSTArray<T,BSScrapArrayAllocator>)
template <class T>
class Unknown_ScrapArray {
public:
    Unknown_Iterator<const T> begin() const
    {
        const T* first = nullptr;
        if (base.size) {
            first = static_cast<const T*>(allocator.pBuffer);
        }
        return Unknown_Iterator<const T>(first);
    }
    Unknown_Iterator<const T> end() const
    {
        const T* last;
        if (base.size == 0) {
            last = nullptr;
        } else {
            last = static_cast<const T*>(allocator.pBuffer) + base.size;
        }
        return Unknown_Iterator<const T>(last);
    }

    Unknown_ScrapAllocator allocator;
    BSTArrayBase base;
};

// A BSTArray on the heap allocator.
template <class T, class Allocator>
class BSTArray {
public:
    Unknown_Iterator<const T> begin() const
    {
        const T* first = nullptr;
        if (base.size) {
            first = static_cast<const T*>(allocator.data);
        }
        return Unknown_Iterator<const T>(first);
    }
    Unknown_Iterator<const T> end() const
    {
        const T* last;
        if (base.size == 0) {
            last = nullptr;
        } else {
            last = static_cast<const T*>(allocator.data) + base.size;
        }
        return Unknown_Iterator<const T>(last);
    }

    void InitialReserve(uint32_t count)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = &allocator;
        BSTArrayBase_InitialReserve(&base, functor, count, sizeof(T));
    }

    void Add(const T& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff) {
            new (static_cast<T*>(allocator.data) + index) T(item);
        }
    }

    // Copies a BSTArray on the scrap heap.  src: PC_PDB_2019 0x1412aed80
    BSTArray* BSTArray_ctor_MessageBoxMenu(const Unknown_ScrapArray<T>& aCopy);

    Allocator allocator;
    BSTArrayBase base;
};

template <class T, class Allocator>
BSTArray<T, Allocator>* BSTArray<T, Allocator>::BSTArray_ctor_MessageBoxMenu(const Unknown_ScrapArray<T>& aCopy)
{
    BSTArrayHeapAllocator_ctor(&allocator);
    BSTArrayBase_ctor(&base);
    InitialReserve(aCopy.base.size);
    for (auto& item : aCopy) {
        Add(item);
    }
    return this;
}

template class BSTArray<BSStringT<char, -1, DynamicMemoryManagementPol>, BSTArrayHeapAllocator>;
}   // namespace ns_BSTArray_ctor_MessageBoxMenu

// @f4 0x1412af7f0  bsmenu/tmenufactory.h:49
namespace ns_TMenuFactory_MessageBoxMenu_g_pMessageBoxMenuNameA_CreateMenu {
namespace Scaleform {

class SysAllocPaged;
class AllocInfo;

// A Scaleform memory heap.  src: modding community (CommonLibF4)
class MemoryHeap {
public:
    struct HeapDesc;
    class LimitHandler;

    virtual ~MemoryHeap();
    virtual void CreateArena(uint64_t arena, SysAllocPaged* sysAlloc) = 0;
    virtual void DestroyArena(uint64_t arena) = 0;
    virtual bool ArenaIsEmpty(uint64_t arena) = 0;
    virtual MemoryHeap* CreateHeap(const char* name, const HeapDesc& desc) = 0;
    virtual void SetLimitHandler(LimitHandler* handler) = 0;
    virtual void SetLimit(uint64_t newLimit) = 0;
    virtual void AddRef() = 0;
    virtual void Release() = 0;
    virtual void* Alloc(uint64_t size, const AllocInfo* info = 0) = 0;
    virtual void* Alloc(uint64_t size, uint64_t align, const AllocInfo* info = 0) = 0;
};

}

// Scaleform::Memory::pGlobalHeap, the heap Scaleform objects are allocated from (set by
// Scaleform::MemoryHeap::CreateRootHeapMH).  src: modding community (Buffout 4 PDB)
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

// The thread's current memory context (which pool new allocations are counted against).  src: reasoned
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for its lifetime.  src: reasoned
struct MemoryContextScope {
    explicit MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }
    uint32_t saved;
};

// src: RTTI (class key)
class UIMessage;

// src: RTTI (class key)
class MessageBoxMenu : public IMenu {
public:
    // MessageBoxMenu::MessageBoxMenu(UIMessage&)  // src: modding community (Buffout 4 PDB)
    MessageBoxMenu* MessageBoxMenu_ctor(UIMessage& message);
};

// src: modding community (Buffout 4 PDB)
extern char* g_pMessageBoxMenuName;

// Makes the menu named MenuName.  src: modding community (Buffout 4 PDB)
template <class T, char** MenuName>
class TMenuFactory {
public:
    static IMenu* CreateMenu(UIMessage& message);
};

// Allocates and constructs a MessageBoxMenu.  src: modding community (Buffout 4 PDB)
template <>
IMenu* TMenuFactory<MessageBoxMenu, &g_pMessageBoxMenuName>::CreateMenu(UIMessage& arMessage)
{
    MemoryContextScope context(66);
    void* memory = Scaleform_Memory_pGlobalHeap->Alloc(0xF0);  // sizeof(MessageBoxMenu)
    if (memory) {
        return static_cast<MessageBoxMenu*>(memory)->MessageBoxMenu_ctor(arMessage);
    }
    return 0;
}
}   // namespace ns_TMenuFactory_MessageBoxMenu_g_pMessageBoxMenuNameA_CreateMenu
