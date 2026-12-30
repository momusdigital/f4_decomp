// src: PC_PDB_2019 0x142045f80
#include "BSReadWriteLock.h"
#include "BSFixedString.h"
#include "BSTArray.h"
#include "BSTEventSource.h"
#include "types/BSInputEventReceiver.h"
#include "types/MenuOpenCloseEvent.h"
#include "types/MenuModeCounterChangedEvent.h"
#include "types/TutorialEvent.h"
#include "types/MenuModeChangeEvent.h"

namespace Scaleform {
class RefCountVImpl {
public:
    virtual ~RefCountVImpl();
    void AddRef();
    void Release();
    int RefCount;
};
template <class C> class Ptr {
public:
    Ptr(const Ptr<C>& src) { if (src.pObject) src.pObject->AddRef(); pObject = src.pObject; }
    ~Ptr() { pObject->Release(); }
    C* operator->() const { return pObject; }
    C* pObject;
};
}

class IMenu : public Scaleform::RefCountVImpl {
public:
    virtual void Call();
    virtual void MapCodeObjectFunctions();
    virtual void ProcessMessage();
    virtual void AdvanceMovie();
    virtual void PreDisplay();
    virtual void PostDisplay();
    virtual bool OnButtonEventRelease(unsigned int auiType, const void* apArg);
    bool IsMenuDisplayEnabled() const;
};

template <> class BSTArray<Scaleform::Ptr<IMenu>, BSTArrayHeapAllocator> : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    typedef Scaleform::Ptr<IMenu> T;
    struct iterator {
        T* p;
        T& operator*() const { return *p; }
        iterator& operator++() { ++p; return *this; }
    };
    T* Data() const { return (T*)data; }
    iterator begin() { iterator it; it.p = 0; if (size) it.p = Data(); return it; }
    T* end() { T* p = 0; if (size) p = Data() + size; return p; }
};


class UISingletonSDM {
public:
    bool bInitialized;
};


extern BSReadWriteLock MenuStackRWLock;
void BSReadWriteLock_LockForRead(BSReadWriteLock*);
void BSReadWriteLock_UnlockRead(BSReadWriteLock*);

struct RenderLambda {
    bool* pbDone;
    const void* pArg;
    bool operator()(const Scaleform::Ptr<IMenu>& apMenu) const {
        if (apMenu->OnButtonEventRelease(4, pArg) && apMenu->IsMenuDisplayEnabled())
            *pbDone = true;
        return *pbDone;
    }
};

class UI : public BSInputEventReceiver, public UISingletonSDM,
           public BSTEventSource<MenuOpenCloseEvent>, public BSTEventSource<MenuModeChangeEvent>,
           public BSTEventSource<MenuModeCounterChangedEvent>, public BSTEventSource<TutorialEvent> {
public:
    BSTArray<BSFixedString, BSTArrayHeapAllocator> ReleasedMoviesA;
    BSTArray<Scaleform::Ptr<IMenu>, BSTArrayHeapAllocator> MenuStack;
    template <class F> void EnumerateMenuStack(const F& apfRenderFunc);
};

template <> void UI::EnumerateMenuStack<RenderLambda>(const RenderLambda& apfRenderFunc)
{
    BSReadWriteLock_LockForRead(&MenuStackRWLock);
    BSTArray<Scaleform::Ptr<IMenu>, BSTArrayHeapAllocator>::iterator it = MenuStack.begin();
    Scaleform::Ptr<IMenu>* e = MenuStack.end();
    for (; it.p != e; ++it) {
        Scaleform::Ptr<IMenu> spMenu(*it);
        if (apfRenderFunc(spMenu))
            break;
    }
    BSReadWriteLock_UnlockRead(&MenuStackRWLock);
}
