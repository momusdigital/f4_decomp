// src/f4staging/f4blk_142040000_3_f4_mbstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "Setting.h"
#include <new>

// @f4 0x142043530
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_142043530 {
#define BSTARRAY_SPECIAL_MEMBERS

namespace InterfaceStrings { const BSFixedString& QPauseMenu(); }

namespace Scaleform {
class RefCountVImpl {
public:
    virtual ~RefCountVImpl();
    void Release();
private:
    long RefCount;
};

template <class C>
class Ptr {
public:
    ~Ptr() { if (pObject) pObject->Release(); }
    C* operator->() const { return pObject; }
private:
    C* pObject;
};

namespace GFx {
class Value {
    class ObjectInterface;
    ObjectInterface* pObjectInterface;
    enum ValueType : int;
    ValueType Type;
    union ValueUnion { void* pData; } mValue;
    uint64_t DataAux;
};
class Movie;
}
}

class SWFToCodeFunctionHandler : public Scaleform::RefCountVImpl {
};

class BSInputEventUser {
public:
    virtual ~BSInputEventUser();
private:
    bool bUnknown08;    // meaning unknown
};

// Flag name is a guess: menus with it set are advanced each frame.
enum {
    kAdvancesMovie = 0x40
};

class IMenu : public SWFToCodeFunctionHandler, public BSInputEventUser {
public:
    // Slots 0x08 to 0x18 are placeholders; this function does not call them.
    virtual void UnknownVirtual08();
    virtual void UnknownVirtual10();
    virtual void UnknownVirtual18();
    virtual void AdvanceMovie(float afInterval, unsigned __int64 auiCurrentTime);
    // Slots 0x28 to 0x60 are placeholders; this function does not call them.
    virtual void UnknownVirtual28();
    virtual void UnknownVirtual30();
    virtual void UnknownVirtual38();
    virtual void UnknownVirtual40();
    virtual void UnknownVirtual48();
    virtual void UnknownVirtual50();
    virtual void UnknownVirtual58();
    virtual void UnknownVirtual60();
    virtual bool CanAdvanceMovie(bool abPauseMenuShowing);

    void CacheShaderFXQuadsForRenderer();

    Scaleform::GFx::Value MenuObj;
    Scaleform::Ptr<Scaleform::GFx::Movie> pUIMovie;
    BSFixedString CustomRendererName;
    BSFixedString MenuName;
    unsigned int uiMenuFlags;
};

template <class T>
class BSTArrayIterator {
public:
    BSTArrayIterator(T* apEntry) : pEntry(apEntry) {}
    BSTArrayIterator& operator=(const BSTArrayIterator& aRhs) { if (this != &aRhs) pEntry = aRhs.pEntry; return *this; }
    bool operator!=(const BSTArrayIterator& aRhs) const { return pEntry != aRhs.pEntry; }
    BSTArrayIterator& operator++() { ++pEntry; return *this; }
    T& operator*() const { return *pEntry; }

    T* pEntry;
};

// The scrap-heap block of a BSScrapArray.  src: RTTI (BSTArrayAllocatorFunctor<BSScrapArrayAllocator>)
class BSScrapArrayAllocator {
public:
    void Deallocate();

    void* pScrapHeap;   // guessed name
    void* data;
    uint32_t capacity;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    typedef BSTArrayIterator<T> iterator;

    template <class U, class OtherAllocator>
    BSTArray(const BSTArray<U, OtherAllocator>& arOther);
    ~BSTArray()
    {
        if (this->data) {
            T* pItem = static_cast<T*>(this->data);
            uint32_t uiCount = size;
            for (uint32_t i = 0; i < uiCount; ++i)
                pItem[i].~T();
            this->Deallocate();
            size = 0;
        }
    }

    iterator begin() { return iterator(size == 0 ? 0 : static_cast<T*>(this->data)); }
    iterator end() { return iterator(size == 0 ? 0 : static_cast<T*>(this->data) + size); }
};

class BSInputEventReceiver {
protected:
    virtual void PerformInputProcessing(const void* apQueueHead) = 0;
private:
    unsigned int uiUnknown08;       // meaning unknown
};

template <class T> struct BSTSingletonSDMOpStaticBuffer {};
template <class T, class Storage> struct BSTSDMTraits { typedef Storage Allocator; };
template <class Traits> struct BSTSingletonSDMBase : Traits, Traits::Allocator {};
template <class T, template <class> class Storage = BSTSingletonSDMOpStaticBuffer>
struct BSTSingletonSDM : BSTSingletonSDMBase<BSTSDMTraits<T, Storage<T> > > {};

template <class Event>
class BSTEventSink;

template <class Event>
class BSTEventSource {
public:
    void Notify(const Event& arEvent);
private:
    BSSpinLock mLock;
    BSTArray<BSTEventSink<Event>*> pSinksA;
    BSTArray<BSTEventSink<Event>*> pPendingRegistersA;
    BSTArray<BSTEventSink<Event>*> pPendingUnregistersA;
    signed char cNotifying;
};

template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
};

struct MenuOpenCloseEvent;
struct MenuModeChangeEvent;
struct MenuModeCounterChangedEvent;
struct TutorialEvent;
struct UIAdvanceMenusFunctionCompleteEvent {
};

class BSTGlobalEvent : public BSTSingletonSDM<BSTGlobalEvent> {
public:
    virtual ~BSTGlobalEvent();
    struct KillSDMEvent;
    class KillSDMEventSource : public BSTEventSource<KillSDMEvent> {};
    KillSDMEventSource killSDMEventSource;

    template <class T>
    class EventSource : public BSTEventSink<KillSDMEvent>, public BSTSingletonSDM<EventSource<T> > {
    public:
        explicit EventSource(void* apKillSDMEventSource);
        static EventSource* QInstance();   // guess: the BS singleton accessor name
        BSTEventSource<T> source;
    };
};

extern BSTGlobalEvent* DAT_1458cec18;   // BSTSingletonSDM<BSTGlobalEvent>::pinstanceS
// BSTSingletonSDM<BSTGlobalEvent::EventSource<UIAdvanceMenusFunctionCompleteEvent> >::pinstanceS and its cBuffer
extern BSTGlobalEvent::EventSource<UIAdvanceMenusFunctionCompleteEvent>* DAT_145a600f8;
extern char DAT_145a60100[];
template <>
inline BSTGlobalEvent::EventSource<UIAdvanceMenusFunctionCompleteEvent>* BSTGlobalEvent::EventSource<UIAdvanceMenusFunctionCompleteEvent>::QInstance()
{
    if (!DAT_145a600f8)
        DAT_145a600f8 = new (DAT_145a60100) BSTGlobalEvent::EventSource<UIAdvanceMenusFunctionCompleteEvent>(&DAT_1458cec18->killSDMEventSource);
    return DAT_145a600f8;
}
extern BSSpinLock DAT_1465774c0;        // GFxStateChangeLock
extern unsigned __int64 DAT_145b5b6b0;  // the performance counter frequency

// Field names are guesses from BSTimer::Init and BSTimer::Update; the offsets are the real ones.
// UI reads the protected clock directly.
class BSTimer {
public:
    void Update(unsigned int auiTime);
    friend class UI;

    __int64 iStartTime;             // performance counter at BSTimer::Init
    float fUnknown08;               // meaning unknown
    float fUnknown0C;               // meaning unknown
    float fUnknown10;               // meaning unknown
    float fUnscaledDelta;           // frame delta before the time multiplier
    unsigned __int64 uiCurrentTime; // milliseconds, advanced by BSTimer::Update
    uint64_t uiUnknown20;   // meaning unknown
    uint64_t uiUnknown28;   // meaning unknown
    uint64_t uiUnknown30;   // meaning unknown
    unsigned int uiUnknown38;   // meaning unknown
    bool bUnknown3C;        // meaning unknown

protected:
    __int64 GetHighPrecisionTime() const;
};

// Unused here; the six words keep the later fields at their real offsets.
struct BSTDefaultScatterTable;
struct UIMenuEntry;
template <class Key, class Value, class Table>
class BSTHashMap {
    uint64_t uiUnknown00;   // meaning unknown
    uint64_t uiUnknown08;   // meaning unknown
    uint64_t uiUnknown10;   // meaning unknown
    uint64_t uiUnknown18;   // meaning unknown
    uint64_t uiUnknown20;   // meaning unknown
    uint64_t uiUnknown28;   // meaning unknown
};

template <class T>
struct BSTAtomicValue {
    T value;
};

enum MEM_CONTEXT {
};

// Files the thread's allocations under one memory context while it lives.  src: PC_PDB_2019 0x1400078e0 (constructor)
class AutoMemContext {
public:
    AutoMemContext(MEM_CONTEXT eContext, bool bUnknown, const char* pFile, int iLine)
        : eOldContext(static_cast<MEM_CONTEXT>(DAT_146a8c9c0))
    {
        DAT_146a8c9c0 = eContext;
    }
    ~AutoMemContext() { DAT_146a8c9c0 = eOldContext; }

    MEM_CONTEXT eOldContext;
};

class UI : public BSInputEventReceiver,
           public BSTSingletonSDM<UI, BSTSingletonSDMOpStaticBuffer>,
           public BSTEventSource<MenuOpenCloseEvent>,
           public BSTEventSource<MenuModeChangeEvent>,
           public BSTEventSource<MenuModeCounterChangedEvent>,
           public BSTEventSource<TutorialEvent> {
public:
    void AdvanceMenus();
    bool GetMenuOpen(const BSFixedString& arMenuName);
    void BeginMenuStateChange();
protected:
    virtual void PerformInputProcessing(const void* apQueueHead);

    BSTArray<BSFixedString> ReleasedMoviesA;
    BSTArray<Scaleform::Ptr<IMenu> > MenuStack;
    BSTHashMap<BSFixedString, UIMenuEntry, BSTDefaultScatterTable> MenuMap;
    BSSpinLock ProcessMessagesLock;
    unsigned int uiMenuMode;
    BSTAtomicValue<unsigned int> uiItemMenuMode;
    BSTAtomicValue<unsigned int> _PauseMenuDisableCt;
    unsigned int uiFreezeFrameMenuBG;
    unsigned int uiFreezeFramePause;
    unsigned int uiSavingDisabled;
    unsigned int uiDisablesCompanion;
    unsigned int uiLargeCacheRenderModeCount;
    unsigned int MovementToDirectionalCount;
    BSTimer UITimer;
    bool bMenuSystemVisible;
    bool bClosingAllMenus;
    bool bFreezeFrameScreenshotReady;
};

// src: PC_PDB_2019 0x142043530
void UI::AdvanceMenus()
{
    AutoMemContext kMemContext(static_cast<MEM_CONTEXT>(0x42), false, 0, 0);
    UITimer.Update((unsigned int)((UITimer.GetHighPrecisionTime() - UITimer.iStartTime) * 1000 / DAT_145b5b6b0));
    bool bPauseMenuShowing = GetMenuOpen(InterfaceStrings::QPauseMenu());

    BSTArray<Scaleform::Ptr<IMenu>, BSScrapArrayAllocator> menuStack(MenuStack);
    BSTArray<Scaleform::Ptr<IMenu>, BSScrapArrayAllocator>::iterator iter(0), iterEnd(0);
    for (iter = menuStack.begin(), iterEnd = menuStack.end(); iter != iterEnd; ++iter) {
        if (((*iter)->uiMenuFlags & kAdvancesMovie) > 0 && (*iter)->CanAdvanceMovie(bPauseMenuShowing)) {
            BeginMenuStateChange();
            (*iter)->AdvanceMovie(UITimer.fUnscaledDelta, UITimer.uiCurrentTime);
            DAT_1465774c0.Unlock();
        }
    }
    BSTArray<Scaleform::Ptr<IMenu>, BSScrapArrayAllocator>::iterator iter2(0), iterEnd2(0);
    for (iter2 = menuStack.begin(), iterEnd2 = menuStack.end(); iter2 != iterEnd2; ++iter2) {
        if (((*iter2)->uiMenuFlags & kAdvancesMovie) > 0) {
            BeginMenuStateChange();
            (*iter2)->CacheShaderFXQuadsForRenderer();
            DAT_1465774c0.Unlock();
        }
    }

    BSTGlobalEvent::EventSource<UIAdvanceMenusFunctionCompleteEvent>::QInstance()->source.Notify(UIAdvanceMenusFunctionCompleteEvent());
}
}   // namespace f4m_142043530
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
