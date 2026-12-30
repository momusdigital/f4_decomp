// Functions of Scaleform/gfx/as3/as3_vm in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>
#include <xmmintrin.h>
#include <new>
#include <stdlib.h>
#include <cstdint>
#include <stddef.h>
#include <intrin.h>
#include <stdarg.h>
#include "shared/ArrData.h"
#include "shared/ArrayData.h"
#include "shared/StringView.h"
#include "MemoryManager.h"
#include "shared/WeakProxy.h"
#include "shared/ASStringNode.h"

// @f4 0x1420bc880  Scaleform/gfx/as3/as3_movieroot.cpp:422
// BGSAIWorldLocation virtual slot 20: the base location always reports false.
bool Scaleform_GFx_AS3_MovieRoot_OnOpCode()
{
    return false;
}

// @f4 0x1420bc890  Scaleform/gfx/as3/as3_tracer.cpp:8842
// BGSAIWorldLocation virtual slot 20: the base location always reports false.
bool Scaleform_GFx_AS3_Tracer_OnOpCode()
{
    return false;
}

// @f4 0x1420bc8a0  Scaleform/gfx/as3/as3_avmdisplayobj.cpp:422
namespace ns_Scaleform_GFx_AS3_AvmDisplayObj_OnRemoved {
// src: PC_PDB_2019 0x1420bc8a0

struct LocalObject {
    uint8_t unk00[0x20];
    uint32_t refCount;
    uint8_t unk24[0x2c];
    uint8_t unk50;
};
struct HandleObject {
    uint8_t unk00[0x20];
    uint32_t refCount;
};
struct ASVM {
    uint8_t unk00[0xa8];
    uint8_t flagA8;
    uint8_t unkA9[0x2ff];
    void* handler;
};
struct MovieRoot {
    virtual void unk00(); virtual void unk08(); virtual void unk10();
    virtual void unk18(); virtual void refresh();
    uint8_t padding08[0x40];
    ASVM* info;
    uint8_t unk50[0x208];
    uint8_t arg258;
    uint8_t unk259[7];
    uint8_t arg260;
};
struct Context {
    uint8_t unk00[0x20];
    MovieRoot* session;
};
namespace Scaleform { namespace GFx { namespace AS3 {
class AvmDisplayObj {
    virtual void unk00(); virtual void unk08(); virtual void unk10();
    virtual void unk18(); virtual void unk20(); virtual void unk28();
    virtual void unk30(); virtual void unk38(); virtual void unk40();
    virtual void unk48(); virtual void unk50(); virtual void unk58();
    virtual void unk60(); virtual void unk68(); virtual void unk70();
    virtual void unk78(); virtual void unk80(); virtual void unk88();
    virtual void handleLocal(LocalObject*, bool);
    uintptr_t currentHandle;
    uintptr_t nextHandle;
    Context* context;
public:
    virtual void OnRemoved(bool flag);
};
}}}

void Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_CreateEventObject(HandleObject*, LocalObject**, uint8_t*, bool, bool);
void Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Instances_fl_Object_SetPtr(void*, HandleObject*);
void Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_Dispatch_fl_events(HandleObject*, LocalObject*, Context*);
bool Scaleform_GFx_AS3_AvmDisplayObj_IsStageAccessible(Scaleform::GFx::AS3::AvmDisplayObj*);
void Scaleform_GFx_AS3_Classes_fl_events_EventDispatcher_CreateEventObject(void*, LocalObject**, uint8_t*, bool, bool);
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void*);

static inline void ReleaseLocal(LocalObject* object)
{
    if (!object) return;
    if ((uintptr_t)object & 1) return;
    uint32_t count = object->refCount;
    if (count & 0x3fffff) { --object->refCount; Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(object); }
}
static inline void ReleaseHandle(HandleObject* object)
{
    uint32_t count = object->refCount;
    if (count & 0x3fffff) { --object->refCount; Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(object); }
}

void Scaleform::GFx::AS3::AvmDisplayObj::OnRemoved(bool byTimeline)
{
    AvmDisplayObj* owner = this;
    // Handle before name buffer: matches target's rbx-handle / rdi-this allocation.
    struct HV { uintptr_t v; } h = { owner->nextHandle };
    uint8_t* firstBuffer = &owner->context->session->arg258;
    bool useFlag = byTimeline;

    if (!h.v) h.v = owner->currentHandle;
    if (h.v & 1) --h.v;

    if (h.v) {
        HandleObject* target = reinterpret_cast<HandleObject*>(h.v);
        LocalObject* evt;
        Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_CreateEventObject(target, &evt, firstBuffer, true, false);
        Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Instances_fl_Object_SetPtr(&evt->unk50, target);
        Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_Dispatch_fl_events(target, evt, owner->context);
        ReleaseLocal(evt);
    }

    if (Scaleform_GFx_AS3_AvmDisplayObj_IsStageAccessible(owner)) {
        owner->context->session->refresh();
        MovieRoot* active = owner->context->session;
        if (active->info->flagA8 == 0) {
            active->refresh();
            LocalObject* evt;
            Scaleform_GFx_AS3_Classes_fl_events_EventDispatcher_CreateEventObject(active->info->handler, &evt, &active->arg260, false, false);
            owner->handleLocal(evt, !useFlag);
            ReleaseLocal(evt);
        }
    }

    owner->nextHandle = h.v;
    uintptr_t* pCurrent = &owner->currentHandle;
    uintptr_t old = *pCurrent;
    if (old) {
        if (old & 1) { *pCurrent = old - 1; }
        else { ReleaseHandle(reinterpret_cast<HandleObject*>(old)); }
        *pCurrent = 0;
    }
}
}   // namespace ns_Scaleform_GFx_AS3_AvmDisplayObj_OnRemoved

// @f4 0x1420bca40  Scaleform/gfx/as3/as3_avmtextfield.cpp:255
namespace ns_Scaleform_GFx_AS3_AvmTextField_OnScroll {
namespace Scaleform
{
namespace GFx
{

class ASString
{
public:
    void* node;
};

class DisplayObject
{
public:
    uint64_t vtable;
    uint64_t refCount;
    uint64_t parent;
    uint64_t flags;
    uint8_t* asRoot;
};

namespace AS3
{

template <int Stat>
class RefCountBaseGC
{
private:
    void ReleaseInternal() const;

public:
    void Release() const
    {
        uint32_t rc = refCount;
        if (rc & 0x3fffff)
        {
            const_cast<RefCountBaseGC*>(this)->refCount = rc - 1;
            ReleaseInternal();
        }
    }

    uint64_t vtable;
    uint64_t next;
    uint64_t prev;
    uint64_t rcc;
    uint32_t refCount;
    uint32_t gcFlags;
};

template <typename T>
class SPtr
{
public:
    SPtr& SetPtr(T* ptr);

    T* pObject;
};

namespace Instances
{
namespace fl
{
class Object : public RefCountBaseGC<328>
{
public:
    uint64_t traits;
    uint64_t dynamicAttrs;
};
}

namespace fl_events
{
class Event : public fl::Object
{
public:
    uint64_t eventType;
    uint64_t currentTarget;
    uint64_t phase;
    SPtr<fl::Object> target;
};

class EventDispatcher : public fl::Object
{
public:
    bool HasEventHandler(const ASString& type, bool useCapture) const;
    SPtr<Event> CreateEventObject(const ASString& type, bool bubbles, bool cancelable);
    bool Dispatch(Event* evt, DisplayObject* dispObj);
};
}
}

class AvmTextField
{
public:
    virtual void OnScroll();
};

// src: PC_PDB_2019 0x1420bca40
void AvmTextField::OnScroll()
{
    uint8_t* asRoot = (*(DisplayObject**)((uint8_t*)this - 0x30))->asRoot;
    const ASString& scrollName = *(const ASString*)(asRoot + 0x360);
    Instances::fl_events::EventDispatcher* dispatcher =
        *(Instances::fl_events::EventDispatcher**)((uint8_t*)this - 0x38);

    if (!dispatcher)
        dispatcher = *(Instances::fl_events::EventDispatcher**)((uint8_t*)this - 0x40);
    if ((uintptr_t)dispatcher & 1)
        dispatcher = (Instances::fl_events::EventDispatcher*)((uintptr_t)dispatcher - 1);
    if (!dispatcher)
        return;

    if (!dispatcher->HasEventHandler(scrollName, false))
        return;

    SPtr<Instances::fl_events::Event> evt = dispatcher->CreateEventObject(scrollName, true, false);
    evt.pObject->target.SetPtr(dispatcher);
    dispatcher->Dispatch(evt.pObject, *(DisplayObject**)((uint8_t*)this - 0x30));

    Instances::fl_events::Event* eventObj = evt.pObject;
    if (eventObj && !((uintptr_t)eventObj & 1))
        eventObj->Release();
}

}
}
}
}   // namespace ns_Scaleform_GFx_AS3_AvmTextField_OnScroll

// @f4 0x1420bcb00  Scaleform/gfx/as3/as3_avmbutton.h:70
// Constant affirmative answer for the interior-cell world location query.
bool Scaleform_GFx_AS3_AvmButton_OnUnloading()
{
    return true;
}

// @f4 0x1420bcb20  Scaleform/gfx/as3/as3_avmdisplayobj.cpp:78
namespace ns_Scaleform_GFx_AS3_AvmDisplayObj_OnUnloading {
// src: PDB 1.10.155 (function name and parameter name)
// src: PDB 1.10.155 (class, struct, enumeration, member, method and enumerator names, layouts and template arguments of the stand-in types)
namespace Scaleform
{
// src: PDB 1.10.155 (struct)
struct AllocInfo;

// src: PDB 1.10.155 (class and its first slots)
class MemoryHeap
{
public:
    virtual ~MemoryHeap();
    virtual void CreateArena(size_t, void*) = 0;
    virtual void DestroyArena(size_t) = 0;
    virtual bool ArenaIsEmpty(size_t) = 0;
    virtual MemoryHeap* CreateHeap(const char*, const void*) = 0;
    virtual void SetLimitHandler(void*) = 0;
    virtual void SetLimit(size_t) = 0;
    virtual void AddRef() = 0;
    virtual void Release() = 0;
    virtual void* Alloc(size_t, const AllocInfo*) = 0;
    virtual void* Alloc(size_t, size_t, const AllocInfo*) = 0;
    virtual void* Realloc(void*, size_t) = 0;
    virtual void Free(void*) = 0;
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Memory::pGlobalHeap (src: PDB 1.10.155)

// src: PDB 1.10.155 (Alloc, AllocInHeap, Free)
class Memory
{
public:
    static void* Alloc(size_t size, size_t alignment) { return Scaleform_Memory_pGlobalHeap->Alloc(size, alignment, 0); }
    static void* AllocInHeap(MemoryHeap* heap, size_t size, size_t alignment) { return heap->Alloc(size, alignment, 0); }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};

// src: PDB 1.10.155 (class template and its delete operator)
template <int Tag>
class NewOverrideBase
{
public:
    static void operator delete(void* ptr) { Memory::Free(ptr); }
};

// src: PDB 1.10.155 (class template, members pObject and Owner, GetPtr)
template <class Owned>
class AutoPtr
{
public:
    Owned* GetPtr() const { return pObject; }

private:
    Owned* pObject;
    bool Owner;
};

// src: PDB 1.10.155 (class template, member pObject, the constructors, the destructor, the assignments,
// operator->, the conversion to a pointer, GetPtr)
template <class Held>
class Ptr
{
public:
    Ptr() : pObject(0) {}
    Ptr(Held* pobj)
    {
        if (pobj)
            pobj->AddRef();
        pObject = pobj;
    }
    ~Ptr()
    {
        if (pObject)
            pObject->Release();
    }

    const Ptr& operator=(Held* psrc)
    {
        if (psrc)
            psrc->AddRef();
        if (pObject)
            pObject->Release();
        pObject = psrc;
        return *this;
    }

    Held* operator->() const { return pObject; }
    operator Held*() const { return pObject; }
    Held* GetPtr() const { return pObject; }

protected:
    Held* pObject;
};

class String;

template <class Picked>
class Pickable;

// src: PDB 1.10.155 (class, member States, the constructor from a byte, IsShiftPressed); the shift bit is
// 1 (a literal, the PDB lacks the enumerator)
class KeyModifiers
{
public:
    KeyModifiers() : States(0) {}
    // the initialized bit is 0x80 (a literal, the PDB lacks the enumerator)
    KeyModifiers(unsigned char st) : States(static_cast<unsigned char>(st | 0x80)) {}

    bool IsShiftPressed() const { return (States & 1) != 0; }

    unsigned char States;
};

// src: PDB 1.10.155 (class, the count of the objects that are not shared between threads)
class RefCountNTSImplCore
{
protected:
    mutable int RefCount;

public:
    virtual ~RefCountNTSImplCore();
};

// src: PDB 1.10.155 (class, base, AddRef, Release)
class RefCountNTSImpl : public RefCountNTSImplCore
{
public:
    void AddRef() const { ++RefCount; }
    void Release() const;
};

class WeakPtrProxy;

// src: PDB 1.10.155 (class, base, member pWeakProxy)
class RefCountWeakSupportImpl : public RefCountNTSImpl
{
protected:
    mutable WeakPtrProxy* pWeakProxy;

public:
    virtual ~RefCountWeakSupportImpl();
};

// src: PDB 1.10.155 (class, the reference count with its virtual destructor)
class RefCountImplCore
{
public:
    virtual ~RefCountImplCore();

protected:
    volatile int RefCount;
};

// src: PDB 1.10.155 (class, base, AddRef, Release)
class RefCountImpl : public RefCountImplCore
{
public:
    void AddRef();
    void Release();
};

// src: PDB 1.10.155 (class template, base)
template <class ParentT, int StatTag>
class RefCountBaseStatImpl : public ParentT
{
};

// src: PDB 1.10.155 (class template, base)
template <class Subject, int StatTag>
class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, StatTag>
{
};

// src: PDB 1.10.155 (class template, base)
template <class Subject, int StatTag>
class RefCountBaseWeakSupport : public RefCountBaseStatImpl<RefCountWeakSupportImpl, StatTag>
{
};

namespace GFx
{
class ASStringManager;
class ASString;

// src: PDB 1.10.155 (struct, members, AddRef, Release, ReleaseNode)
struct ASStringNode
{
    void AddRef() { ++RefCount; }
    void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }
    void ReleaseNode();

    const char* pData;
    ASStringManager* pManager;
    ASStringNode* pLower;
    unsigned long RefCount;
    unsigned long HashFlags;
    unsigned int Size;
};

// src: PDB 1.10.155 (class, members EmptyStringNode and NullStringNode, GetNullStringNode)
class ASStringManager
{
public:
    ASStringNode* GetNullStringNode() { return &NullStringNode; }

    ASStringNode* CreateConstStringNode(const char* pstr, size_t length, unsigned long stringFlags);
    ASStringNode* CreateStringNode(const char* pstr, size_t length);
    inline ASString CreateConstString(const char* pstr);
    inline ASString CreateString(const char* pstr, size_t length);

    unsigned char unknown000[0x40];
    ASStringNode EmptyStringNode;
    ASStringNode NullStringNode;
    unsigned char unknown090[0x10];
};

class ASString;

// src: PDB 1.10.155 (struct, member pNode)
struct ASStringNodeHolder
{
    ASStringNodeHolder(ASStringNode* pnode = 0) : pNode(pnode) {}

    ASStringNode* pNode;
};

// src: PDB 1.10.155 (class, base, GetNode, GetManager, IsNull, GetSize, IsEmpty, operator[], SubstringNode)
class ASConstString : protected ASStringNodeHolder
{
public:
    explicit ASConstString(ASStringNode* node) : ASStringNodeHolder(node) {}

    ASStringNode* GetNode() const { return pNode; }
    ASStringManager* GetManager() const { return pNode->pManager; }
    bool IsNull() const { return pNode == GetManager()->GetNullStringNode(); }
    unsigned int GetSize() const { return pNode->Size; }
    bool IsEmpty() const { return GetSize() == 0; }
    char operator[](unsigned int index) const { return pNode->pData[index]; }
    bool operator==(const char* str) const { return strcmp(pNode->pData, str) == 0; }

    ASStringNode* SubstringNode(int start, int end) const;
};

// src: PDB 1.10.155 (class, base, the constructors from a node and from another string, the destructor, Substring)
class ASString : public ASConstString
{
public:
    explicit ASString(ASStringNode* node) : ASConstString(node) { pNode->AddRef(); }
    ASString(const ASString& other) : ASConstString(other.pNode) { pNode->AddRef(); }
    ~ASString() { pNode->Release(); }

    ASString Substring(int start, int end) const { return ASString(SubstringNode(start, end)); }
};

// the manager's creators, once the string class is complete
// src: PC_PDB_2019 0x14208a080 (function name)
inline ASString ASStringManager::CreateConstString(const char* pstr)
{
    return ASString(CreateConstStringNode(pstr, strlen(pstr), 0));
}

// src: PDB 1.10.155 (CreateString and its parameters)
inline ASString ASStringManager::CreateString(const char* pstr, size_t length)
{
    return ASString(CreateStringNode(pstr, length));
}

// src: PDB 1.10.155 (class template, members Builtins, pStringManager and pStaticStrings, GetBuiltinNodeHolder,
// GetBuiltin)
template <class Builtin, unsigned int Count>
class ASStringBuiltinManagerT
{
public:
    const ASStringNodeHolder& GetBuiltinNodeHolder(Builtin type) const { return Builtins[type]; }

    // a built-in node holder read as the string it holds
    const ASString& GetBuiltin(Builtin type) const
    {
        return (const ASString&)GetBuiltinNodeHolder(type);
    }

    ASStringNodeHolder Builtins[Count];
    ASStringManager* pStringManager;
    const char** pStaticStrings;
};

class MovieImpl;

// src: PDB 1.10.155 (class, base, member pMovieImpl, the first five slots, slot 60 GetStringManager, CheckAvm,
// GetMovieImpl); the members after pMovieImpl are one gap; the library forces GetMovieImpl inline; the slots
// this function does not call are named by their vtable offsets
class ASMovieRootBase : public RefCountBase<ASMovieRootBase, 327>
{
public:
    virtual ~ASMovieRootBase();
    virtual void SetMovie(MovieImpl*);
    virtual void AdvanceFrame(bool) = 0;
    virtual void ChangeMouseCursorType(unsigned int, unsigned int) = 0;
    virtual bool CheckAvm() = 0;
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual void unknown0a0();
    virtual void unknown0a8();
    virtual void unknown0b0();
    virtual void unknown0b8();
    virtual void unknown0c0();
    virtual void unknown0c8();
    virtual void unknown0d0();
    virtual void unknown0d8();
    virtual void unknown0e0();
    virtual void unknown0e8();
    virtual void unknown0f0();
    virtual void unknown0f8();
    virtual void unknown100();
    virtual void unknown108();
    virtual void unknown110();
    virtual void unknown118();
    virtual void unknown120();
    virtual void unknown128();
    virtual void unknown130();
    virtual void unknown138();
    virtual void unknown140();
    virtual void unknown148();
    virtual void unknown150();
    virtual void unknown158();
    virtual void unknown160();
    virtual void unknown168();
    virtual void unknown170();
    virtual void unknown178();
    virtual void unknown180();
    virtual void unknown188();
    virtual void unknown190();
    virtual void unknown198();
    virtual void unknown1a0();
    virtual void unknown1a8();
    virtual void unknown1b0();
    virtual void unknown1b8();
    virtual void unknown1c0();
    virtual void unknown1c8();
    virtual void unknown1d0();
    virtual void unknown1d8();
    virtual ASStringManager* GetStringManager() const = 0;

    __forceinline MovieImpl* GetMovieImpl() const { return pMovieImpl; }

protected:
    MovieImpl* pMovieImpl;
    unsigned char unknown018[0x10];
};

// src: PDB 1.10.155 (class, member pASMovieRoot, GetStringManager); the members before it are one gap
class MovieImpl
{
public:
    ASStringManager* GetStringManager() { return pASMovieRoot->GetStringManager(); }

private:
    unsigned char unknown000[0x18];
    ASMovieRootBase* pASMovieRoot;
};

class InteractiveObject;
class AvmDisplayObjBase;
class EventId;
class AvmInteractiveObjBase;
class AvmSpriteBase;
class AvmButtonBase;
class AvmTextFieldBase;
class AvmDisplayObjContainerBase;

// src: PDB 1.10.155 (class template, slot 0)
template <class Owner>
class LogBase
{
public:
    virtual ~LogBase();
};

// src: PDB 1.10.155 (enumeration and its enumerators)
enum FocusMovedType
{
    GFx_FocusMovedByKeyboard = 2
};

// src: PDB 1.10.155 (struct, members PrevKeyCode, KeyCode, KeyboardIndex, KeysState, ManualFocus,
// InclFocusEnabled and Initialized); the members before them are one gap
struct ProcessFocusKeyInfo
{
    unsigned char unknown000[0x30];
    unsigned long PrevKeyCode;
    unsigned long KeyCode;
    unsigned char KeyboardIndex;
    unsigned char KeysState;
    bool ManualFocus;
    bool InclFocusEnabled;
    bool Initialized;
    unsigned char unknown03d[3];
};

// src: PDB 1.10.155 (class, enumerators IdCode, members Id, WcharCode, KeyCode, TouchID, RollOverCnt,
// ControllerIndex, KeysState and MouseWheelDelta, the constructors and the assignment)
class EventId
{
public:
    enum IdCode
    {
        Event_Removed = 0x1000010
    };

    EventId() : Id(0), WcharCode(0), KeyCode(0), AsciiCode(0), RollOverCnt(0), MouseWheelDelta(0) { ControllerIndex = -1; }
    EventId(unsigned long id)
        : Id(id), WcharCode(0), KeyCode(0), AsciiCode(0), RollOverCnt(0), MouseWheelDelta(0)
    {
        ControllerIndex = -1;
    }

    EventId& operator=(const EventId& o)
    {
        Id = o.Id;
        WcharCode = o.WcharCode;
        KeyCode = o.KeyCode;
        AsciiCode = o.AsciiCode;
        RollOverCnt = o.RollOverCnt;
        ControllerIndex = o.ControllerIndex;
        KeysState = o.KeysState;
        MouseWheelDelta = o.MouseWheelDelta;
        return *this;
    }

    unsigned long Id;
    unsigned long WcharCode;
    unsigned long KeyCode;
    union
    {
        unsigned char AsciiCode;
        unsigned int TouchID;
    };
    unsigned char RollOverCnt;
    char ControllerIndex;
    KeyModifiers KeysState;
    char MouseWheelDelta;
};

// src: PDB 1.10.155 (class, bases, members pASRoot, pParent and Flags, the interactive-object flag mask, the slot
// GetVisible, GetParent, GetASMovieRoot, IsInteractiveObject); the other members are gaps
class DisplayObjectBase : public RefCountBaseWeakSupport<DisplayObjectBase, 322>, public LogBase<DisplayObjectBase>
{
protected:
    enum FlagMasks
    {
        Mask_InteractiveObject = 0x80
    };

public:
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknownVirtual028();
    virtual void unknownVirtual030();
    virtual void unknown038();
    virtual void unknownVirtual040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual void unknown0a0();
    virtual void unknown0a8();
    virtual void unknown0b0();
    virtual void unknown0b8();
    virtual void unknown0c0();
    virtual void unknown0c8();
    virtual void unknown0d0();
    virtual void unknown0d8();
    virtual void unknown0e0();
    virtual void unknown0e8();
    virtual void unknown0f0();
    virtual void unknown0f8();
    virtual void unknown100();
    virtual void unknown108();
    virtual void unknown110();
    virtual void unknown118();
    virtual void unknown120();
    virtual void unknown128();
    virtual void unknown130();
    virtual void unknown138();
    virtual void unknown140();
    virtual void unknown148();
    virtual void unknown150();
    virtual void unknown158();
    virtual void unknown160();
    virtual void unknown168();
    virtual void unknown170();
    virtual void unknown178();
    virtual void unknown180();
    virtual void unknown188();
    virtual void unknown190();
    virtual void unknown198();
    virtual void unknown1a0();
    virtual void unknown1a8();
    virtual void unknown1b0();
    virtual void unknown1b8();
    virtual void unknown1c0();
    virtual void unknown1c8();
    virtual void unknown1d0();
    virtual bool GetVisible() const;
    virtual void unknown1e0();
    virtual void unknown1e8();
    virtual void unknown1f0();
    virtual void unknown1f8();
    virtual void unknown200();
    virtual void unknown208();
    virtual void unknown210();
    virtual void unknown218();
    virtual void unknown220();
    virtual void unknown228();
    virtual void unknown230();
    virtual void unknown238();
    virtual void unknown240();
    virtual void unknown248();
    virtual void unknown250();
    virtual void unknown258();
    virtual void unknown260();
    virtual void unknown268();
    virtual void unknown270();
    virtual void unknown278();
    virtual void unknown280();
    virtual void unknown288();

    InteractiveObject* GetParent() const { return pParent; }

    bool IsInteractiveObject() const
    {
        return (Flags & Mask_InteractiveObject) != 0;
    }

    ASMovieRootBase* GetASMovieRoot() const { return pASRoot; }
    void SetDepth(int d) { Depth = d; }

    // the Avm object sits AvmObjOffset 32-bit words into the display object
    AvmDisplayObjBase* GetAvmObjImpl()
    {
        return reinterpret_cast<AvmDisplayObjBase*>(reinterpret_cast<unsigned long*>(this) + AvmObjOffset);
    }

protected:
    ASMovieRootBase* pASRoot;
    unsigned char unknown028[4];
    int Depth;
    unsigned char unknown030[8];
    InteractiveObject* pParent;
    unsigned char unknown040[0x2a];
    unsigned short Flags;
    unsigned char BlendMode;
    unsigned char AvmObjOffset;
    unsigned char unknown06e[2];
};

// src: PDB 1.10.155 (class, base, its slots, GetMovieImpl); the members are one gap
class DisplayObject : public DisplayObjectBase
{
public:
    virtual void unknown290();
    virtual void unknown298();
    virtual void unknown2a0();

    MovieImpl* GetMovieImpl() const { return pASRoot->GetMovieImpl(); }

    unsigned char unknown070[0x20];
};

// src: PDB 1.10.155 (class, base, member Flags, slots, CheckAdvanceStatus, PropagateNoAdvanceGlobalFlag, the
// enumerators of the advance and play-list flags, their accessors, AddToOptimizedPlayList, ModifyOptimizedPlayList);
// the other members are gaps
class InteractiveObject : public DisplayObject
{
public:
    // src: PDB 1.10.155 (enumeration FocusEventType and its enumerators)
    enum FocusEventType
    {
        KillFocus = 0,
        SetFocus = 1
    };

    enum FlagMasks
    {
        Mask_NoAdvanceGlobal = 8,
        Mask_OptAdvList = 0x200000,
        Mask_MarkedToRemoveFromOptAdvList = 0x400000
    };

    virtual void unknown2a8();
    virtual void unknown2b0();
    virtual void unknown2b8();
    virtual void unknown2c0();
    virtual void unknown2c8();
    virtual void unknown2d0();
    virtual void unknown2d8();
    virtual void unknown2e0();
    virtual void unknown2e8();
    virtual void unknown2f0();
    virtual void unknown2f8();
    virtual void unknown300();
    virtual void unknown308();
    virtual void unknown310();
    virtual void unknown318();
    virtual void unknown320();
    virtual void unknown328();
    virtual void unknown330();
    virtual int CheckAdvanceStatus(bool);
    virtual void PropagateNoAdvanceGlobalFlag();

    void SetNoAdvanceGlobalFlag(bool v = true) { (v) ? Flags |= Mask_NoAdvanceGlobal : Flags &= (~Mask_NoAdvanceGlobal); }
    bool IsNoAdvanceGlobalFlagSet() const { return (Flags & Mask_NoAdvanceGlobal) != 0; }

    bool IsOptAdvListFlagSet() const { return (Flags & Mask_OptAdvList) != 0; }
    void MarkToRemoveFromOptimizedPlayList() { Flags |= Mask_MarkedToRemoveFromOptAdvList; }
    bool IsMarkedToRemoveFromOptimizedPlayList() const { return (Flags & Mask_MarkedToRemoveFromOptAdvList) != 0; }

    // the object enters or leaves the optimized play list as its advance status says
    void ModifyOptimizedPlayList()
    {
        switch (CheckAdvanceStatus(IsOptAdvListFlagSet() && !IsMarkedToRemoveFromOptimizedPlayList()))
        {
        case 1:
            AddToOptimizedPlayList();
            break;
        case -1:
            MarkToRemoveFromOptimizedPlayList();
            break;
        }
    }

    void AddToOptimizedPlayList();

protected:
    unsigned char unknown090[0x28];
    unsigned long Flags;
    unsigned char unknown0bc[0x1c];
};

// src: PDB 1.10.155 (class, the first twelve slots)
class AvmDisplayObjBase
{
public:
    virtual ~AvmDisplayObjBase();
    virtual AvmInteractiveObjBase* ToAvmInteractiveObjBase() = 0;
    virtual AvmSpriteBase* ToAvmSpriteBase() = 0;
    virtual AvmButtonBase* ToAvmButttonBase() = 0;
    virtual AvmTextFieldBase* ToAvmTextFieldBase() = 0;
    virtual AvmDisplayObjContainerBase* ToAvmDispContainerBase() = 0;
    virtual const char* GetAbsolutePath(String*) const = 0;
    virtual bool HasEventHandler(const EventId&) const = 0;
    virtual bool OnEvent(const EventId&) = 0;
    virtual void OnEventLoad() = 0;
    virtual void OnEventUnload() = 0;
    virtual bool OnUnloading(bool) = 0;
};

// src: PDB 1.10.155 (class, base, virtual slots ActsAsButton to IsTabable); the slots this function does not
// call are named by their vtable offsets
class AvmInteractiveObjBase : public AvmDisplayObjBase
{
public:
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void OnFocus(InteractiveObject::FocusEventType, InteractiveObject*, unsigned int, FocusMovedType) = 0;
};

namespace AS3
{
class VMAppDomain;

template <int Id>
class RefCountCollector;

class ASRefCountCollector;
class STPtr;
class Value;

template <class Pointee>
class SPtr;

// src: PDB 1.10.155 (class template, base, member RefCount, the first slots, AddRef, Release, ReleaseInternal,
// the States enumerators); the reference count is the low 22 bits, the state bits are 28 to 30 and the
// to-be-finalized flag is 0x400000 (literals, the PDB lacks the enumerators); the collector links before it are
// one gap; the access and friend lines are the library's
template <int Id>
class RefCountBaseGC : public NewOverrideBase<Id>
{
    friend class RefCountCollector<Id>;
    friend class ASRefCountCollector;
    friend class Value;
    friend class STPtr;
    template <class Pointee>
    friend class SPtr;
    template <class Pointee>
    friend class APtr;
    template <class Picked>
    friend class Scaleform::Pickable;

private:
    enum States
    {
        State_InUse,
        State_InCycle,
        State_Garbage,
        State_Root,
        State_Removed,
        State_TempInUse
    };

    unsigned char unknown008[0x18];
    mutable unsigned long RefCount;

    void Increment() const { ++RefCount; }
    unsigned Decrement() const { return --RefCount & 0x3fffffu; }

    virtual void ForEachChild_GC(RefCountCollector<Id>*, void (*)(RefCountCollector<Id>*, const RefCountBaseGC<Id>**)) const = 0;

    bool IsRefCntZero() const { return (RefCount & 0x3fffffu) == 0; }
    void SetState(States newState) const { RefCount = (RefCount & ~(7u << 28)) | ((newState & 7u) << 28); }
    void ReleaseInternal() const;

protected:
    virtual ~RefCountBaseGC();
    virtual void Finalize_GC();

private:
    void AddRef() const
    {
        Increment();
        SetState(State_InUse);
        RefCount &= ~0x400000u;
    }

    void Release() const;
};

// src: PC_PDB_2019 0x1420c5aa0 (function name; kept copy); defined after its class, as the library's header does
template <int Id>
inline void RefCountBaseGC<Id>::Release() const
{
    if (IsRefCntZero())
        return;

    Decrement();
    ReleaseInternal();
}

// src: PDB 1.10.155 (class, base)
class GASRefCountBase : public RefCountBaseGC<328>
{
};

// src: PDB 1.10.155 (class template, member pObject, the assignment from a pointer, the conversion to a pointer,
// operator*, operator->, GetPtr, SetPtr, the destructor); a pointer with its low bit set holds no reference
template <class Pointee>
class SPtr
{
public:
    ~SPtr() { Release(); }

    SPtr& operator=(Pointee* newObject)
    {
        return SetPtr(newObject);
    }

    Pointee& operator*() const { return *pObject; }
    Pointee* operator->() const { return pObject; }
    operator Pointee*() const { return pObject; }
    Pointee* GetPtr() const { return pObject; }

    SPtr& SetPtr(Pointee* newPtr)
    {
        if (newPtr != pObject)
        {
            if (newPtr)
                newPtr->AddRef();
            Release();
            pObject = newPtr;
        }
        return *this;
    }

private:
    void Release()
    {
        if (pObject)
        {
            if (reinterpret_cast<unsigned __int64>(pObject) & 1)
                pObject = reinterpret_cast<Pointee*>(reinterpret_cast<unsigned __int64>(pObject) - 1);
            else
                pObject->Release();
        }
    }

    mutable Pointee* pObject;
};

class Traits;

class Object;

namespace Instances
{
namespace fl
{
class Namespace;
}
}

// src: PDB 1.10.155 (class, base, members RefCount and pObject, AddRef, Release): the proxy a weak value holds
class WeakProxy : public NewOverrideBase<328>
{
public:
    void AddRef() const { ++RefCount; }

    void Release() const
    {
        if (--RefCount == 0)
            delete this;
    }

    mutable int RefCount;
    GASRefCountBase* pObject;
};

// src: PDB 1.10.155 (class, members Flags, Bonus and value, the constructors, the destructor, the kind
// enumerators, the Hint enumeration, GetKind, IsString, IsObject, IsPrimitive, GetObjectA, AsString, operator=, Assign,
// AssignUnsafe, Swap, the
// weak-reference and kind helpers, AddRef, AddRefString, AddRefObject, AddRefClosure, AddRefInternal,
// AddRefWeakRef, Release, ReleaseInternal, ReleaseWeakRef, SetKind, SetWeakRef)
class Value
{
public:
    enum KindType
    {
        kUndefined = 0,
        kBoolean = 1,
        kInt = 2,
        kUInt = 3,
        kNumber = 4,
        kThunk = 5,
        kMethodInd = 6,
        kVTableInd = 7,
        kInstanceTraits = 8,
        kClassTraits = 9,
        kString = 10,
        kNamespace = 11,
        kObject = 12,
        kClass = 13,
        kFunction = 14,
        kThunkFunction = 15,
        kThunkClosure = 16,
        kVTableIndClosure = 17
    };

    Value() : Flags(0), Bonus() {}
    explicit Value(Object* v);
    Value(const ASString& v) : Flags(kString), value(v.GetNode())
    {
        if (v.IsNull())
        {
            value = static_cast<ASStringNode*>(0);
            SetKind(kObject);
        }
        else
            AddRefString();
    }
    ~Value() { Release(); }

    // the kind lives in the low five flag bits (a literal, the PDB lacks the mask enumerator)
    KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }

    static bool IsString(const KindType k) { return k == kString; }
    bool IsString() const { return IsString(GetKind()); }
    static bool IsObject(const KindType k) { return k > kNamespace && k < kThunkClosure; }
    bool IsObject() const { return IsObject(GetKind()); }

    static bool IsUndefined(const KindType k) { return k == kUndefined; }
    bool IsUndefined() const { return IsUndefined(GetKind()); }

    bool IsNull() const
    {
        const KindType k = GetKind();
        return (IsObject(k) || IsString(k)) && value.VS._1.VObj == 0;
    }

    bool IsNullOrUndefined() const { return IsUndefined(GetKind()) || IsNull(); }

    void SetUndefined()
    {
        Release();
        SetKind(kUndefined);
    }
    void SetNull();

    Object* GetObjectA() const { return value.VS._1.VObj; }
    ASString AsString() const { return ASString(value); }

    enum Hint
    {
        hintNone = 0,
        hintNumber = 1,
        hintString = 2
    };

    static bool IsPrimitive(const KindType k) { return k < kThunk || k == kString; }
    bool IsPrimitive() const { return IsPrimitive(GetKind()); }

    // exchanges every field of two values; no reference is taken or let go
    void Swap(Value& other)
    {
        const unsigned long savedFlags = other.Flags;
        const Extra savedBonus = other.Bonus;
        const VU savedValue = other.value;

        other.Flags = Flags;
        other.Bonus = Bonus;
        other.value = value;

        Flags = savedFlags;
        Bonus = savedBonus;
        value = savedValue;
    }

    Value& operator=(const ASString& v)
    {
        Assign(v);
        return *this;
    }

    void Assign(const ASString& v);
    void Assign(const Value& other);
    Value& operator=(const Value& other)
    {
        Assign(other);
        return *this;
    }
    void AssignUnsafe(Object* v);
    void AssignUnsafe(const Value& other);

private:
    // src: PDB 1.10.155 (union Extra, member pWeakProxy)
    union Extra
    {
        Extra() : pWeakProxy(0) {}

        WeakProxy* pWeakProxy;
    };

    // src: PDB 1.10.155 (unions V1U and V2U, struct VStruct, union VU with its constructors)
    union V1U
    {
        ASStringNode* VStr;
        Object* VObj;
        Instances::fl::Namespace* VNs;
    };

    union V2U
    {
        Object* VObj;
        const Traits* pTraits;
    };

    struct VStruct
    {
        V1U _1;
        V2U _2;
    };

    union VU
    {
        VU() {}
        VU(ASStringNode* v) { VS._1.VStr = v; }
        VU(Object* v) { VS._1.VObj = v; }

        operator ASStringNode*() const { return VS._1.VStr; }

        double VNumber;
        VStruct VS;
    };

    // the weak-reference bit is 0x200 (a literal, the PDB lacks the enumerator)
    static bool IsRefCounted(const KindType k) { return k > kClassTraits; }
    bool IsRefCounted() const { return IsRefCounted(GetKind()); }
    bool IsWeakRef() const { return (Flags & 0x200) != 0; }

    void SetKind(KindType v) { Flags = (Flags & ~0x1f) | static_cast<unsigned long>(v); }
    void SetWeakRef(bool v) { Flags = (Flags & ~0x200) | (-static_cast<long>(v) & 0x200); }

    void AddRefString() const { value.VS._1.VStr->AddRef(); }
    void AddRefObject() const;
    void AddRefClosure() const;
    void AddRefInternal() const
    {
        switch (GetKind())
        {
        case kString:
            AddRefString();
            break;
        case kNamespace:
        case kObject:
        case kClass:
        case kFunction:
        case kThunkFunction:
            AddRefObject();
            break;
        case kThunkClosure:
        case kVTableIndClosure:
            AddRefClosure();
            break;
        default:
            break;
        }
    }
    void ReleaseInternal();

    void AddRefWeakRef() const { Bonus.pWeakProxy->AddRef(); }

    void ReleaseWeakRef()
    {
        Bonus.pWeakProxy->Release();

        Bonus.pWeakProxy = 0;
        value.VS._1.VObj = 0;
        value.VS._2.VObj = 0;

        SetWeakRef(false);
        SetKind(kUndefined);
    }

    void AddRef() const
    {
        if (IsRefCounted())
        {
            if (IsWeakRef())
                AddRefWeakRef();
            else
                AddRefInternal();
        }
    }

    // the library forces Release inline
    __forceinline void Release()
    {
        if (IsRefCounted())
        {
            if (IsWeakRef())
                ReleaseWeakRef();
            else
                ReleaseInternal();
        }
    }

    unsigned long Flags;
    Extra Bonus;
    VU value;
};


// src: PDB 1.10.155 (class, base); the members are one gap
class Object : public GASRefCountBase
{
public:
    unsigned char unknown028[0x18];
};

// src: PDB 1.10.155 (enumeration and the enumerators of the event names this text uses)
enum BuiltinType
{
    AS3Builtin_added = 29,
    AS3Builtin_addedToStage = 30,
    AS3Builtin_removed = 0x1f,
    AS3Builtin_removedFromStage = 0x20
};

// src: PDB 1.10.155 (class, base)
class StringManager : public ASStringBuiltinManagerT<BuiltinType, 65>
{
};

// src: PDB 1.10.155 (class, member HandleException, IsException); the members around it are gaps
class VM
{
public:
    bool IsException() const { return HandleException; }

    unsigned char unknown000[0xa8];
    bool HandleException;
    unsigned char unknown0a9[0x227];
};

// src: PDB 1.10.155 (class, base)
class Class : public Object
{
};

namespace Instances
{
namespace fl
{
// src: PDB 1.10.155 (class, base)
class Object : public AS3::Object
{
};

// src: PDB 1.10.155 (class, base); the members are one gap
class Namespace : public AS3::GASRefCountBase
{
public:
    unsigned char unknown028[0x40];
};
}

namespace fl_display
{
class DisplayObject;
}

namespace fl_events
{
// src: PDB 1.10.155 (class, base, members Type, CurrentTarget, Target and Phase)
class Event : public fl::Object
{
public:
    ASString Type;
    SPtr<fl::Object> CurrentTarget;
    SPtr<fl::Object> Target;
    unsigned int Phase;
    bool Bubbles : 1;
    bool Cancelable : 1;
    bool DefaultPrevented : 1;
    bool PropagationStopped : 1;
    bool ImmPropagationStopped : 1;
    bool WasDispatched : 1;
    unsigned char unknown05d[3];

    bool IsDefaultPrevented() const { return DefaultPrevented; }
};

class FocusEvent;

// src: PDB 1.10.155 (class, base, CreateEventObject, Dispatch); the members are one gap
class EventDispatcher : public fl::Object
{
public:
    SPtr<Event> CreateEventObject(const ASString&, bool, bool);
    SPtr<FocusEvent> CreateFocusEventObject(const ASString& type, fl_display::DisplayObject* relatedObj,
                                            unsigned int controllerIdx, bool shiftKey = false,
                                            unsigned int keyCode = 0);

    bool Dispatch(Event*, GFx::DisplayObject*);
    bool HasEventHandler(const ASString& type, bool useCapture) const;

    unsigned char unknown040[0x18];
};
}

namespace fl_display
{
// src: PDB 1.10.155 (class, base); the members are one gap
class DisplayObject : public fl_events::EventDispatcher
{
public:
    unsigned char unknown058[0x18];
};

// src: PDB 1.10.155 (class, base)
class InteractiveObject : public DisplayObject
{
};
}

namespace fl_events
{
// src: PDB 1.10.155 (class, base, members ShiftKey, KeyCode and RelatedObj)
class FocusEvent : public Event
{
public:
    bool ShiftKey;
    unsigned long KeyCode;
    SPtr<fl_display::InteractiveObject> RelatedObj;
};
}
}

namespace Classes
{
namespace fl_events
{
// src: PDB 1.10.155 (class, base, CreateEventObject)
class EventDispatcher : public Class
{
public:
    SPtr<Instances::fl_events::Event> CreateEventObject(const ASString&, bool, bool);
};
}
}

// src: PDB 1.10.155 (class, base, member EventDispatcherClass); the members around it are gaps
class ASVM : public VM
{
public:
    unsigned char unknown2d0[0xd8];
    SPtr<Class> EventDispatcherClass;
    unsigned char unknown3b0[0x18];
};

// src: PC_PDB_2019 0x1420c6890 (function name)
// @f4-second-body 0x1420c6890
// The reference the value holds let go: a string's node, or the object of an object or a closure value (an
// object pointer with its low bit set holds no reference: only the bit is cleared)
void Value::ReleaseInternal()
{
    switch (GetKind())
    {
    case kString:
        value.VS._1.VStr->Release();
        break;
    case kNamespace:
        {
            Instances::fl::Namespace* held = value.VS._1.VNs;

            if (reinterpret_cast<unsigned __int64>(held) & 1)
                value.VS._1.VNs = reinterpret_cast<Instances::fl::Namespace*>(reinterpret_cast<unsigned __int64>(held) - 1);
            else if (held)
                held->Release();
        }
        break;
    case kObject:
    case kClass:
    case kFunction:
    case kThunkFunction:
        {
            Object* held = value.VS._1.VObj;

            if (reinterpret_cast<unsigned __int64>(held) & 1)
                value.VS._1.VObj = reinterpret_cast<Object*>(reinterpret_cast<unsigned __int64>(held) - 1);
            else if (held)
                held->Release();
        }
        break;
    case kThunkClosure:
    case kVTableIndClosure:
        {
            Object* held = value.VS._2.VObj;

            if (reinterpret_cast<unsigned __int64>(held) & 1)
                value.VS._2.VObj = reinterpret_cast<Object*>(reinterpret_cast<unsigned __int64>(held) - 1);
            else if (held)
                held->Release();
        }
        break;
    default:
        break;
    }
}

// src: PDB 1.10.155 (class, base, virtual slots OpenEventCallback to LoadEventCallback)
class NotifyLoadInitC : public RefCountBase<NotifyLoadInitC, 2>
{
public:
    virtual void OpenEventCallback() = 0;
    virtual void InitEventCallback() = 0;
    virtual void ErrorEventCallback() = 0;
    virtual void LoadEventCallback() = 0;
};

// src: PDB 1.10.155 (class, base, members pAVM and BuiltinsMgr, GetBuiltinsMgr, GetAVM, CreateEventObject); the
// members between are gaps
class MovieRoot : public ASMovieRootBase
{
public:
    const StringManager& GetBuiltinsMgr() const { return BuiltinsMgr; }
    ASVM* GetAVM() const { return pAVM.GetPtr(); }

    SPtr<Instances::fl_events::Event> CreateEventObject(const ASString& type, bool bubbles, bool cancelable);

    // src: PDB 1.10.155 (enumeration ActionLevel and its enumerators)
    enum ActionLevel
    {
        AL_Highest = 0,
        AL_High = 1,
        AL_EnterFrame = 2
    };

    // src: PDB 1.10.155 (struct, members pNextEntry, Type, pCharacter, pAS3Obj, mEventId, Function,
    // CFunction and pNLoadInitCL, the enumeration EntryType and its enumerators, SetAction)
    struct ActionEntry
    {
        enum EntryType
        {
            Entry_None = 0,
            Entry_Event = 1,
            Entry_Function = 2,
            Entry_CFunction = 3
        };

        void SetAction(GFx::DisplayObject* pcharacter, const EventId& id);

        ActionEntry* pNextEntry;
        EntryType Type;
        Ptr<GFx::DisplayObject> pCharacter;
        SPtr<Instances::fl_display::DisplayObject> pAS3Obj;
        EventId mEventId;
        Value Function;
        void (*CFunction)(const ActionEntry&);
        Ptr<NotifyLoadInitC> pNLoadInitCL;
    };

    ActionEntry* InsertEmptyAction(ActionLevel lvl);

private:
    unsigned char unknown028[0x20];
    AutoPtr<ASVM> pAVM;
    unsigned char unknown058[0x108];
    StringManager BuiltinsMgr;
};

// src: PDB 1.10.155 (SetAction); the library forces it inline and defines it after the class
__forceinline void MovieRoot::ActionEntry::SetAction(GFx::DisplayObject* pcharacter, const EventId& id)
{
    Type = Entry_Event;
    pCharacter = pcharacter;
    mEventId = id;
    CFunction = 0;
    pAS3Obj = 0;
    Function.SetUndefined();
    pNLoadInitCL = 0;
}

// src: PDB 1.10.155 (class, bases, members pAS3CollectiblePtr, pAS3RawPtr, pDispObj, pClassName, AppDomain and
// Flags, the slots PropagateEvent and OnAdded, GetDispObj, GetAS3Root, GetAS3Obj, GetAVM, IsStageAccessible,
// SetAS3ObjCollectible); the slots before PropagateEvent are unnamed
class AvmDisplayObj : public NewOverrideBase<323>, public AvmDisplayObjBase
{
public:
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void PropagateEvent(const Instances::fl_events::Event&, bool = true);
    virtual void OnAdded(bool byTimeline);
    virtual bool OnUnloading(bool m);

    GFx::DisplayObject* GetDispObj() const { return pDispObj; }
    MovieRoot* GetAS3Root() const;

    // the script object of the display object; a pointer with its low bit set is read without it
    inline Instances::fl_display::DisplayObject* GetAS3Obj() const;
    Instances::fl_display::DisplayObject* GetAS3ObjSafe() const { return GetAS3Obj(); }

    bool HasAS3Obj() const { return pAS3RawPtr || pAS3CollectiblePtr.GetPtr(); }

    ASVM* GetAVM();
    bool IsStageAccessible() const;

private:
    SPtr<Instances::fl_display::DisplayObject> pAS3CollectiblePtr;
    Instances::fl_display::DisplayObject* pAS3RawPtr;

protected:
    GFx::DisplayObject* pDispObj;
    const char* pClassName;
    VMAppDomain* AppDomain;
    unsigned char Flags;

private:
    // the script object is held strongly from now on
    void SetAS3ObjCollectible(Instances::fl_display::DisplayObject* p)
    {
        pAS3CollectiblePtr = p;
        pAS3RawPtr = 0;
    }
};

// src: PC_PDB_2019 0x1420a0940 (function name)
// @f4-second-body 0x1420a0940
MovieRoot* AvmDisplayObj::GetAS3Root() const
{
    return static_cast<MovieRoot*>(pDispObj->GetASMovieRoot());
}

// src: PDB 1.10.155 (GetAS3Obj); the library defines it force-inlined after the class
__forceinline Instances::fl_display::DisplayObject* AvmDisplayObj::GetAS3Obj() const
{
    union
    {
        unsigned __int64 bits;
        Instances::fl_display::DisplayObject* ptr;
    } holder;

    holder.ptr = pAS3RawPtr ? pAS3RawPtr : pAS3CollectiblePtr.GetPtr();

    if (holder.bits & 1)
        holder.bits -= 1;

    return holder.ptr;
}

// src: PDB 1.10.155 (function name and parameter name)
// written after the Scaleform GFx 4.3 source
// When a removed or removed-from-stage handler is installed, the removed event is queued, the object is
// marked unloading, and while the stage is still reachable the removed-from-stage flag is set; the flag
// passed in is returned either way
bool AvmDisplayObj::OnUnloading(bool m)
{
    Instances::fl_display::DisplayObject* obj = GetAS3Obj();

    if (obj && (obj->HasEventHandler(GetAS3Root()->GetBuiltinsMgr().GetBuiltin(AS3Builtin_removed), false) ||
                obj->HasEventHandler(GetAS3Root()->GetBuiltinsMgr().GetBuiltin(AS3Builtin_removedFromStage), false)))
    {
        GetAS3Root()->InsertEmptyAction(MovieRoot::AL_EnterFrame)->SetAction(pDispObj, EventId::Event_Removed);

        pDispObj->SetDepth(-2);

        if (IsStageAccessible())
            Flags |= 1; // the removed-from-stage flag (a literal, the PDB lacks the enumerator)
    }

    return m;
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_AvmDisplayObj_OnUnloading

// @f4 0x1420bccd0  Scaleform/gfx/as3/as3_avmdisplayobjcontainer.h:68
namespace ns_Scaleform_GFx_AS3_AvmDisplayObjContainer_OnUnloading {
void Scaleform_GFx_AS3_AvmDisplayObj_OnUnloading();

void Scaleform_GFx_AS3_AvmDisplayObjContainer_OnUnloading(void)
{
    Scaleform_GFx_AS3_AvmDisplayObj_OnUnloading();
    return;
}
}   // namespace ns_Scaleform_GFx_AS3_AvmDisplayObjContainer_OnUnloading

// @f4 0x1420bccf0  Scaleform/gfx/as3/as3_avminteractiveobj.h:83
namespace ns_Scaleform_GFx_AS3_AvmInteractiveObj_OnUnloading {
void Scaleform_GFx_AS3_AvmDisplayObj_OnUnloading();

void Scaleform_GFx_AS3_AvmInteractiveObj_OnUnloading(void)
{
    Scaleform_GFx_AS3_AvmDisplayObj_OnUnloading();
    return;
}
}   // namespace ns_Scaleform_GFx_AS3_AvmInteractiveObj_OnUnloading

// @f4 0x1420bcd10  Scaleform/gfx/as3/as3_avmsprite.cpp:121
namespace ns_Scaleform_GFx_AS3_AvmSprite_OnUnloading {
void Scaleform_GFx_AS3_AvmDisplayObj_OnUnloading();

void Scaleform_GFx_AS3_AvmSprite_OnUnloading(void)
{
    Scaleform_GFx_AS3_AvmDisplayObj_OnUnloading();
    return;
}
}   // namespace ns_Scaleform_GFx_AS3_AvmSprite_OnUnloading

// @f4 0x1420bcd40  Scaleform/gfx/as3/as3_avmtextfield.h:100
// Constant affirmative answer for the interior-cell world location query.
bool Scaleform_GFx_AS3_AvmTextField_OnUnloading()
{
    return true;
}

// @f4 0x1420bcd60  Scaleform/gfx/as3/as3_movieroot.cpp:401
namespace ns_Scaleform_GFx_AS3_MovieRoot_Output {
extern const char str_s[];

namespace Scaleform {

class LogMessageId {
public:
    LogMessageId(uint32_t value) : m_value(value) {}
    LogMessageId(const LogMessageId& other) : m_value(other.m_value) {}

    uint32_t m_value;
};

class Log {
public:
    void LogMessageById(LogMessageId id, const char* fmt, ...);
};

namespace GFx {

class MovieImpl {
public:
    Log* GetCachedLog() const;
};

namespace AS3 {

class FlashUI {
public:
    enum OutputMessageType {
        OutputMessageTypeNormal = 0,
        OutputMessageTypeWarning = 1,
        OutputMessageTypeError = 2,
        OutputMessageTypeDebug = 3
    };
};

class MovieRoot : public FlashUI {
public:
    virtual void Output(FlashUI::OutputMessageType type, const char* msg);
};

// src: PC_PDB_2019 0x1420bcd60
void MovieRoot::Output(FlashUI::OutputMessageType type, const char* msg)
{
    MovieImpl* movie = *reinterpret_cast<MovieImpl**>(reinterpret_cast<char*>(this) - 0x18);
    Log* log = movie->GetCachedLog();
    if (log == nullptr) {
        return;
    }
    uint32_t flags;
    switch (type) {
    case OutputMessageTypeWarning:
        flags = 0x34000;
        break;
    case OutputMessageTypeError:
        flags = 0x24000;
        break;
    case OutputMessageTypeDebug:
        flags = 0x6000;
        break;
    default:
        flags = 0x1000;
        break;
    }
    log->LogMessageById(LogMessageId(flags), str_s, msg);
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_MovieRoot_Output

// @f4 0x1420bcdd0  Scaleform/gfx/as3/as3_tracer.cpp:8837
namespace ns_Scaleform_GFx_AS3_Tracer_Output {
struct Tracer;
struct Object2;
struct Object3;
struct Object4;
struct FlashUI;

struct Tracer
{
    uint8_t pad0[0x20];
    Object2* m20; // +0x20
};

struct Object2
{
    uint8_t pad0[0x28];
    Object3* m28; // +0x28
};

struct Object3
{
    uint8_t pad0[0x28];
    Object4* m28; // +0x28
};

struct Object4
{
    uint8_t pad0[0x20];
    FlashUI* m20; // +0x20
};

struct FlashUI
{
    virtual void vf0();
    virtual void vf1();
};


void Scaleform_GFx_AS3_Tracer_Output(Tracer* apArg1)
{
    apArg1->m20->m28->m28->m20->vf1();
}
}   // namespace ns_Scaleform_GFx_AS3_Tracer_Output

// @f4 0x1420bcdf0  Scaleform/gfx/as3/as3_vm.h:2278
namespace ns_Scaleform_GFx_AS3_VM_OutputAndIgnoreException {
// src: PC_PDB_2019 0x1420bcdf0

class MemoryHeap {
public:
    virtual void slot0() = 0;
    virtual void slot1() = 0;
    virtual void slot2() = 0;
    virtual void slot3() = 0;
    virtual void slot4() = 0;
    virtual void slot5() = 0;
    virtual void slot6() = 0;
    virtual void slot7() = 0;
    virtual void slot8() = 0;
    virtual void slot9() = 0;
    virtual void slot10() = 0;
    virtual void slot11() = 0;
    virtual void Release(void* data) = 0;
};
extern "C" MemoryHeap* Scaleform_Memory_pGlobalHeap;
extern "C" void Scaleform_GFx_AS3_Value_ReleaseInternal(void* val);

namespace Scaleform {
namespace GFx {
namespace AS3 {

class Value {
public:
    unsigned int Flags;
    unsigned int pad04;
    void* Bonus;
    unsigned __int64 val[2];

    __forceinline void ReleaseWeakRef() {
        long* rdx = (long*)Bonus;
        if (--*rdx == 0) {
            Scaleform_Memory_pGlobalHeap->Release(rdx);
        }
        Bonus = 0;
        Flags &= 0xfffffde0;
        val[0] = 0;
        val[1] = 0;
    }

    __forceinline void SetUndefined() {
        if ((int)(Flags & 0x1f) > 9) {
            if ((unsigned char)(Flags >> 9) & 1) {
                ReleaseWeakRef();
                return;
            }
            Scaleform_GFx_AS3_Value_ReleaseInternal(this);
        }
        Flags &= 0xffffffe0;
    }
};

class VM {
public:
    char pad[0xa8];
    bool HandleException;
    char pad_a9[7];
    Value ExceptionObj;

    void OutputError(const Value&);
    void OutputAndIgnoreException();
};

void VM::OutputAndIgnoreException()
{
    HandleException = false;
    OutputError(ExceptionObj);
    ExceptionObj.SetUndefined();
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_VM_OutputAndIgnoreException

// @f4 0x1420bd220  Scaleform/gfx/GFx_PlayerTasks.h:88
extern void Scaleform_String_operator_assign_SF_String(uint64_t, uint64_t);

void Scaleform_GFx_LoadQueueEntry_PConstruct(int64_t self,uint32_t type,uint64_t url,uint32_t method, uint8_t quietOpen)
{
  *(uint32_t *)(self + 0x10) = type;
  *(uint32_t *)(self + 0x14) = method;
  *(uint64_t *)(self + 8) = 0;
  Scaleform_String_operator_assign_SF_String((uint64_t)(self + 0x18), (uint64_t)(url));
  *(uint32_t *)(self + 0x20) = 0xffffffff;
  *(uint8_t *)(self + 0x24) = quietOpen;
  *(uint8_t *)(self + 0x25) = 0;
  return;
}

// @f4 0x1420bd260  Scaleform/kernel/SF_File.h:214
namespace ns_Scaleform_File_PRead32 {
// src: PC_PDB_2019 0x1420bd260

namespace Scaleform
{
    // The file interface: the read entry sits at vtable slot 10.
    class File
    {
    public:
        virtual void Slot0();
        virtual void Slot1();
        virtual void Slot2();
        virtual void Slot3();
        virtual void Slot4();
        virtual void Slot5();
        virtual void Slot6();
        virtual void Slot7();
        virtual void Slot8();
        virtual void Slot9();
        virtual void Read(void* pData, unsigned int numBytes);
        virtual void Slot11();

    private:
        unsigned long PRead32();
    };

    // src: PC_PDB_2019 0x1420bd260
    unsigned long File::PRead32()
    {
        unsigned long v = 0;
        Read(&v, sizeof(v));
        return v;
    }
}
}   // namespace ns_Scaleform_File_PRead32

// @f4 0x1420bd290  Scaleform/kernel/SF_File.h:216
namespace ns_Scaleform_File_PRead8 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

namespace Scaleform {

class File
{
public:
    virtual void unknown000();
    virtual const char* unknown008();
    virtual bool unknown010();
    virtual bool unknown018();
    virtual int unknown020();
    virtual int64_t unknown028();
    virtual int unknown030();
    virtual int64_t unknown038();
    virtual int unknown040();
    virtual int unknown048();
    virtual int unknown050(unsigned char* buffer, int count);
};

}

unsigned char Scaleform_File_PRead8(Scaleform::File* const object)
{
    unsigned char v;
    v = 0;
    object->unknown050(&v, 1);
    return v;
}
}   // namespace ns_Scaleform_File_PRead8

// @f4 0x1420bd2c0  Scaleform/kernel/SF_File.h:218
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);

void Scaleform_File_PWrite32(int64_t *self,uint32_t v)
{

  ((Callback3V)(*(uint64_t *)(*self + 0x48)))((uint64_t)(self), (uint64_t)(&v), (uint64_t)(4));
  return;
}

// @f4 0x1420bdbc0  Scaleform/gfx/as3/abc/as3_abc_type.h:223
namespace ns_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Instances_fl_Array_Pick {
namespace Scaleform
{
	template <class T>
	class Pickable
	{
	public:
		T* pV;
	};

	namespace GFx
	{
		namespace AS3
		{
			namespace Instances
			{
				namespace fl
				{
					class Array;
				}
			}

			template <int STAT>
			class RefCountBaseGC
			{
			public:
				char pad[0x20];
				unsigned int uiRefCount;

				void Release()
				{
					if ((uiRefCount & 0x3FFFFF) != 0)
					{
						--uiRefCount;
						ReleaseInternal();
					}
				}

			private:
				void ReleaseInternal() const;
			};

			namespace Instances
			{
				namespace fl
				{
					class Array : public RefCountBaseGC<328>
					{
					};
				}
			}

			template <class T>
			class SPtr
			{
			public:
				T* pObject;

				// src: PC_PDB_2019 0x1420bdbc0
				SPtr& Pick(Pickable<T> v)
				{
					if (v.pV != pObject)
					{
						if (pObject)
						{
							if (reinterpret_cast<uintptr_t>(pObject) & 1)
								pObject = reinterpret_cast<T*>(reinterpret_cast<uintptr_t>(pObject) - 1);
							else
								pObject->Release();
						}
						pObject = v.pV;
					}
					return *this;
				}
			};

			template class SPtr<Instances::fl::Array>;
		}
	}
}
}   // namespace ns_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Instances_fl_Array_Pick

// @f4 0x1420bdc20  Scaleform/gfx/as3/abc/as3_abc_type.h:223
namespace ns_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Class_Pick {
// src: PC_PDB_2019 0x1420bdc20
namespace Scaleform
{
	template <class T>
	class Pickable
	{
	public:
		T* pV;
	};

	namespace GFx
	{
		namespace AS3
		{
			// src: PC_PDB_2019 (RefCountBaseGC<328>: the GC reference count at +0x20)
			template <int STAT>
			class RefCountBaseGC
			{
			public:
				char pad[0x20];
				mutable unsigned int uiRefCount;

				void Release() const
				{
					if ((uiRefCount & 0x3FFFFF) != 0)
					{
						--uiRefCount;
						ReleaseInternal();
					}
				}

			private:
				void ReleaseInternal() const;
			};

			class Class : public RefCountBaseGC<328>
			{
			};

			template <class T>
			class SPtr
			{
			public:
				T* pObject;

				SPtr& Pick(Pickable<T> v)
				{
					if (v.pV != pObject)
					{
						if (pObject)
						{
							if (reinterpret_cast<uintptr_t>(pObject) & 1)
								pObject = reinterpret_cast<T*>(reinterpret_cast<uintptr_t>(pObject) - 1);
							else
								pObject->Release();
						}
						pObject = v.pV;
					}
					return *this;
				}
			};

			template class SPtr<Scaleform::GFx::AS3::Class>;
		}
	}
}
}   // namespace ns_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Class_Pick

// @f4 0x1420bdc80  Scaleform/gfx/as3/abc/as3_abc_type.h:223
namespace ns_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_GASRefCountBase_Pick {
// src: PC_PDB_2019 0x1420bdc80
namespace Scaleform
{
	template <class T>
	class Pickable
	{
	public:
		T* pV;
	};

	namespace GFx
	{
		namespace AS3
		{
			// src: PC_PDB_2019 (RefCountBaseGC<328>: the GC reference count at +0x20)
			template <int STAT>
			class RefCountBaseGC
			{
			public:
				char pad[0x20];
				mutable unsigned int uiRefCount;

				void Release() const
				{
					if ((uiRefCount & 0x3FFFFF) != 0)
					{
						--uiRefCount;
						ReleaseInternal();
					}
				}

			private:
				void ReleaseInternal() const;
			};

			class GASRefCountBase : public RefCountBaseGC<328>
			{
			};

			template <class T>
			class SPtr
			{
			public:
				T* pObject;

				SPtr& Pick(Pickable<T> v)
				{
					if (v.pV != pObject)
					{
						if (pObject)
						{
							if (reinterpret_cast<uintptr_t>(pObject) & 1)
								pObject = reinterpret_cast<T*>(reinterpret_cast<uintptr_t>(pObject) - 1);
							else
								pObject->Release();
						}
						pObject = v.pV;
					}
					return *this;
				}
			};

			template class SPtr<Scaleform::GFx::AS3::GASRefCountBase>;
		}
	}
}
}   // namespace ns_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_GASRefCountBase_Pick

// @f4 0x1420bdce0  Scaleform/gfx/as3/abc/as3_abc_type.h:235
namespace ns_Scaleform_GFx_AS3_SPtr_Pick_GlobalObjectScript {
namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace InstanceTraits {
namespace fl {
class GlobalObjectScript
{
public:
    uint8_t pad0[0x20];
    uint32_t RefCount;
};
}
}

extern "C" void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(InstanceTraits::fl::GlobalObjectScript* target);

template <class T>
class SPtr
{
public:
    SPtr& Pick(T* p);
    T* pObject;
};

// src: PC_PDB_2019 0x1420bdce0
template <>
SPtr<InstanceTraits::fl::GlobalObjectScript>& SPtr<InstanceTraits::fl::GlobalObjectScript>::Pick(InstanceTraits::fl::GlobalObjectScript* p)
{
    InstanceTraits::fl::GlobalObjectScript* current = pObject;

    if (p != current)
    {
        if (current != 0)
        {
            if ((((uintptr_t)current) & 1) != 0)
            {
                pObject = (InstanceTraits::fl::GlobalObjectScript*)((uintptr_t)current - 1);
            }
            else
            {
                uint32_t flags = current->RefCount;
                if ((flags & 0x3fffff) != 0)
                {
                    current->RefCount = flags - 1;
                    Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(current);
                }
            }
        }
        pObject = p;
    }
    return *this;
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_SPtr_Pick_GlobalObjectScript

// @f4 0x1420bdd40  Scaleform/gfx/as3/abc/as3_abc_type.h:223
namespace ns_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_NamespaceSet_Pick {
// src: PC_PDB_2019 0x1420bdd40
namespace Scaleform
{
	template <class T>
	class Pickable
	{
	public:
		T* pV;
	};

	namespace GFx
	{
		namespace AS3
		{
			// src: PC_PDB_2019 (RefCountBaseGC<328>: the GC reference count at +0x20)
			template <int STAT>
			class RefCountBaseGC
			{
			public:
				char pad[0x20];
				mutable unsigned int uiRefCount;

				void Release() const
				{
					if ((uiRefCount & 0x3FFFFF) != 0)
					{
						--uiRefCount;
						ReleaseInternal();
					}
				}

			private:
				void ReleaseInternal() const;
			};

			class NamespaceSet : public RefCountBaseGC<328>
			{
			};

			template <class T>
			class SPtr
			{
			public:
				T* pObject;

				SPtr& Pick(Pickable<T> v)
				{
					if (v.pV != pObject)
					{
						if (pObject)
						{
							if (reinterpret_cast<uintptr_t>(pObject) & 1)
								pObject = reinterpret_cast<T*>(reinterpret_cast<uintptr_t>(pObject) - 1);
							else
								pObject->Release();
						}
						pObject = v.pV;
					}
					return *this;
				}
			};

			template class SPtr<Scaleform::GFx::AS3::NamespaceSet>;
		}
	}
}
}   // namespace ns_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_NamespaceSet_Pick

// @f4 0x1420bdda0  Scaleform/gfx/as3/abc/as3_abc_type.h:223
namespace ns_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Object_Pick {
// src: PC_PDB_2019 0x1420bdda0
namespace Scaleform
{
	template <class T>
	class Pickable
	{
	public:
		T* pV;
	};

	namespace GFx
	{
		namespace AS3
		{
			// src: PC_PDB_2019 (RefCountBaseGC<328>: the GC reference count at +0x20)
			template <int STAT>
			class RefCountBaseGC
			{
			public:
				char pad[0x20];
				mutable unsigned int uiRefCount;

				void Release() const
				{
					if ((uiRefCount & 0x3FFFFF) != 0)
					{
						--uiRefCount;
						ReleaseInternal();
					}
				}

			private:
				void ReleaseInternal() const;
			};

			class Object : public RefCountBaseGC<328>
			{
			};

			template <class T>
			class SPtr
			{
			public:
				T* pObject;

				SPtr& Pick(Pickable<T> v)
				{
					if (v.pV != pObject)
					{
						if (pObject)
						{
							if (reinterpret_cast<uintptr_t>(pObject) & 1)
								pObject = reinterpret_cast<T*>(reinterpret_cast<uintptr_t>(pObject) - 1);
							else
								pObject->Release();
						}
						pObject = v.pV;
					}
					return *this;
				}
			};

			template class SPtr<Scaleform::GFx::AS3::Object>;
		}
	}
}
}   // namespace ns_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Object_Pick

// @f4 0x1420bde00  Scaleform/gfx/as3/abc/as3_abc_type.h:223
namespace ns_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_InstanceTraits_Traits_Pick {
// src: PC_PDB_2019 0x1420bde00
namespace Scaleform
{
	template <class T>
	class Pickable
	{
	public:
		T* pV;
	};

	namespace GFx
	{
		namespace AS3
		{
			// src: PC_PDB_2019 (RefCountBaseGC<328>: the GC reference count at +0x20)
			template <int STAT>
			class RefCountBaseGC
			{
			public:
				char pad[0x20];
				mutable unsigned int uiRefCount;

				void Release() const
				{
					if ((uiRefCount & 0x3FFFFF) != 0)
					{
						--uiRefCount;
						ReleaseInternal();
					}
				}

			private:
				void ReleaseInternal() const;
			};

			namespace InstanceTraits
			{
				class Traits : public RefCountBaseGC<328>
				{
				};
			}

			template <class T>
			class SPtr
			{
			public:
				T* pObject;

				SPtr& Pick(Pickable<T> v)
				{
					if (v.pV != pObject)
					{
						if (pObject)
						{
							if (reinterpret_cast<uintptr_t>(pObject) & 1)
								pObject = reinterpret_cast<T*>(reinterpret_cast<uintptr_t>(pObject) - 1);
							else
								pObject->Release();
						}
						pObject = v.pV;
					}
					return *this;
				}
			};

			template class SPtr<Scaleform::GFx::AS3::InstanceTraits::Traits>;
		}
	}
}
}   // namespace ns_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_InstanceTraits_Traits_Pick

// @f4 0x1420bde60  Scaleform/gfx/as3/abc/as3_abc_type.h:223
namespace ns_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Instances_fl_XML_Pick {
// src: PC_PDB_2019 0x1420bde60
namespace Scaleform
{
	template <class T>
	class Pickable
	{
	public:
		T* pV;
	};

	namespace GFx
	{
		namespace AS3
		{
			// src: PC_PDB_2019 (RefCountBaseGC<328>: the GC reference count at +0x20)
			template <int STAT>
			class RefCountBaseGC
			{
			public:
				char pad[0x20];
				mutable unsigned int uiRefCount;

				void Release() const
				{
					if ((uiRefCount & 0x3FFFFF) != 0)
					{
						--uiRefCount;
						ReleaseInternal();
					}
				}

			private:
				void ReleaseInternal() const;
			};

			namespace Instances
			{
				namespace fl
				{
					class XML : public RefCountBaseGC<328>
					{
					};
				}
			}

			template <class T>
			class SPtr
			{
			public:
				T* pObject;

				SPtr& Pick(Pickable<T> v)
				{
					if (v.pV != pObject)
					{
						if (pObject)
						{
							if (reinterpret_cast<uintptr_t>(pObject) & 1)
								pObject = reinterpret_cast<T*>(reinterpret_cast<uintptr_t>(pObject) - 1);
							else
								pObject->Release();
						}
						pObject = v.pV;
					}
					return *this;
				}
			};

			template class SPtr<Scaleform::GFx::AS3::Instances::fl::XML>;
		}
	}
}
}   // namespace ns_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Instances_fl_XML_Pick

// @f4 0x1420bdec0  Scaleform/gfx/as3/abc/as3_abc_type.h:223
namespace ns_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_XMLSupport_Pick {
// src: PC_PDB_2019 0x1420bdec0
namespace Scaleform
{
	template <class T>
	class Pickable
	{
	public:
		T* pV;
	};

	namespace GFx
	{
		namespace AS3
		{
			// src: PC_PDB_2019 (RefCountBaseGC<328>: the GC reference count at +0x20)
			template <int STAT>
			class RefCountBaseGC
			{
			public:
				char pad[0x20];
				mutable unsigned int uiRefCount;

				void Release() const
				{
					if ((uiRefCount & 0x3FFFFF) != 0)
					{
						--uiRefCount;
						ReleaseInternal();
					}
				}

			private:
				void ReleaseInternal() const;
			};

			class XMLSupport : public RefCountBaseGC<328>
			{
			};

			template <class T>
			class SPtr
			{
			public:
				T* pObject;

				SPtr& Pick(Pickable<T> v)
				{
					if (v.pV != pObject)
					{
						if (pObject)
						{
							if (reinterpret_cast<uintptr_t>(pObject) & 1)
								pObject = reinterpret_cast<T*>(reinterpret_cast<uintptr_t>(pObject) - 1);
							else
								pObject->Release();
						}
						pObject = v.pV;
					}
					return *this;
				}
			};

			template class SPtr<Scaleform::GFx::AS3::XMLSupport>;
		}
	}
}
}   // namespace ns_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_XMLSupport_Pick

// @f4 0x1420bdf30  Scaleform/gfx/as3/as3_value.cpp:346
namespace ns_Scaleform_GFx_AS3_Value_Pick_AS3_All {
namespace Scaleform {
class MemoryHeap { public: virtual void v00(); virtual void v08(); virtual void v10(); virtual void v18(); virtual void v20(); virtual void v28(); virtual void v30(); virtual void v38(); virtual void v40(); virtual void v48(); virtual void v50(); virtual void v58(); virtual void Free(void* p); };
}
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Scaleform::Memory::pGlobalHeap
namespace Scaleform { namespace GFx { namespace AS3 {
class WeakProxy { public: void Release() { if (--RefCount == 0) Scaleform_Memory_pGlobalHeap->Free(this); } int RefCount; };
class Value {
public:
    enum KindType { kUndefined, kBoolean, kInt, kUInt, kNumber, kString, kVTableInd, kInstanceTraits, kClassTraits, kFunction, kObject };
    enum { kKindMask = 0x1f, kWeakRef = 0x200 };
    KindType GetKind() const { return static_cast<KindType>(Flags & kKindMask); }
    bool IsRefCounted() const { return GetKind() > kFunction; }
    bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }
    void Pick(Value& other);
    void Release() {
        if (IsRefCounted()) {
            if (IsWeakRef()) {
                pWeakProxy->Release();
                Flags &= ~(kKindMask | kWeakRef);
                pWeakProxy = 0;
                v1 = 0;
                v2 = 0;
            } else
                Scaleform_GFx_AS3_Value_ReleaseInternal();
        }
    }
private:
    void Scaleform_GFx_AS3_Value_ReleaseInternal();   // ReleaseInternal
public:
    uint32_t Flags;          // 00
    WeakProxy* pWeakProxy;   // 08 (Bonus)
    void* v1;                // 10
    void* v2;                // 18
};
}}}

using namespace Scaleform::GFx::AS3;

// src: PC_PDB_2019 0x1420bdf30
void Value::Pick(Value& other) {
    Release();
    _mm_prefetch(reinterpret_cast<const char*>(&other), _MM_HINT_T1);
    memcpy(this, &other, sizeof(Value));
    other.Flags = 0;
}
}   // namespace ns_Scaleform_GFx_AS3_Value_Pick_AS3_All

// @f4 0x1420bdfc0  Scaleform/gfx/as3/as3_valuestack.h:395
namespace ns_Scaleform_GFx_AS3_Value_Pick_VSBase {
struct Value {
    uint32_t flags;
    uint32_t unk04;
    uint32_t* refCount;
    uint64_t unk10;
    uint64_t unk18;
    void Pick(Value** source);
};

struct MemoryHeap {
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual void unk20() = 0;
    virtual void unk28() = 0;
    virtual void unk30() = 0;
    virtual void unk38() = 0;
    virtual void unk40() = 0;
    virtual void unk48() = 0;
    virtual void unk50() = 0;
    virtual void unk58() = 0;
    virtual void unk60(uint32_t* count) = 0;
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

void Scaleform_GFx_AS3_Value_ReleaseInternal(Value* handle);

void Value::Pick(Value** v)
{
    uint32_t flags = this->flags;
    int type = flags & 0x1f;
    if (type > 9) {
        if ((uint8_t)(flags >> 9) & 1) {
            uint32_t* count = refCount;
            if (--(*count) == 0)
                Scaleform_Memory_pGlobalHeap->unk60(count);
            refCount = 0;
            unk10 = 0;
            unk18 = 0;
            this->flags &= 0xfffffde0;
        } else {
            Scaleform_GFx_AS3_Value_ReleaseInternal(this);
        }
    }
    Value* next = *v;
    this->flags = next->flags;
    refCount = next->refCount;
    unk10 = next->unk10;
    unk18 = next->unk18;
    --(*v);
}
}   // namespace ns_Scaleform_GFx_AS3_Value_Pick_VSBase

// @f4 0x1420be050  Scaleform/gfx/as3/as3_object.cpp:2212
namespace ns_Scaleform_GFx_AS3_Value_Pick_Class {
// src: PC_PDB_2019 0x1420be050

extern "C" void Scaleform_GFx_AS3_Value_ReleaseInternal(void* p);

namespace Scaleform {
namespace GFx {
namespace AS3 {

class Class {
public:
    unsigned char pad[0x40];
    void* ParentClass;
    void* pPrototype;
};

class Value {
public:
    unsigned long Flags;                      // +0x00
    struct Extra { unsigned int refCount; } * Bonus;  // +0x08
    struct VU {
        void* pObject;
        unsigned long long high;
        VU(void* p) : pObject(p) {}
    } value;                                  // +0x10

    void Pick(Class* v);
};

struct ReleaseVTable {
    void* slots[12];
    void (*release)(void* obj, void* extra);
};
struct ReleaseHost { ReleaseVTable* vt; };
extern ReleaseHost* Scaleform_Memory_pGlobalHeap;

void Value::Pick(Class* v)
{
    if ((int)(Flags & 0x1F) > 9)
    {
        if (((unsigned char)(Flags >> 9) & 1) != 0)
        {
            Extra* e = Bonus;
            if (--e->refCount == 0)
                Scaleform_Memory_pGlobalHeap->vt->release(Scaleform_Memory_pGlobalHeap, e);
            Bonus = 0;
            value.pObject = 0;
            value.high = 0;
            Flags &= ~(0x1Fu | 0x200u);
        }
        else
            Scaleform_GFx_AS3_Value_ReleaseInternal(this);
    }
    Flags &= ~0x12u;
    Flags |= 0xDu;
    value = VU(v);
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_Value_Pick_Class

// @f4 0x1420be0d0  Scaleform/gfx/as3/as3_object.cpp:2197
namespace ns_Scaleform_GFx_AS3_Value_Pick_Object {
// src: PC_PDB_2019 0x1420be0d0
// Scaleform::GFx::AS3::Value::Pick(Scaleform::GFx::AS3::Object* v)

namespace Scaleform { namespace GFx { namespace AS3 {

class Object;

class Value
{
public:
    struct Extra
    {
        unsigned long RefCount;
    };
    struct VU
    {
        unsigned long long lo;
        unsigned long long hi;
    };

    unsigned long Flags;
    Extra* Bonus;
    VU value;
};

}}}

class MemoryHeap
{
public:
    virtual void slot0() = 0;
    virtual void slot1() = 0;
    virtual void slot2() = 0;
    virtual void slot3() = 0;
    virtual void slot4() = 0;
    virtual void slot5() = 0;
    virtual void slot6() = 0;
    virtual void slot7() = 0;
    virtual void slot8() = 0;
    virtual void slot9() = 0;
    virtual void slot10() = 0;
    virtual void slot11() = 0;
    virtual void Release(void* p) = 0;
};

extern "C" MemoryHeap* Scaleform_Memory_pGlobalHeap;
extern "C" void Scaleform_GFx_AS3_Value_ReleaseInternal(Scaleform::GFx::AS3::Value* v);

void Scaleform_GFx_AS3_Value_Pick_Object(Scaleform::GFx::AS3::Value* self, Scaleform::GFx::AS3::Object* v)
{
    using namespace Scaleform::GFx::AS3;
    unsigned long flags = self->Flags;
    int kind = (int)(flags & 0x1f);
    if (kind > 9)
    {
        bool isextra = ((flags >> 9) & 1) != 0;
        if (isextra)
        {
            Value::Extra* extra = self->Bonus;
            if (--extra->RefCount == 0)
                Scaleform_Memory_pGlobalHeap->Release(extra);
            self->Bonus = 0;
            self->value.lo = 0;
            self->value.hi = 0;
            self->Flags &= 0xfffffde0;
        }
        else
        {
            Scaleform_GFx_AS3_Value_ReleaseInternal(self);
        }
    }
    self->Flags &= 0xffffffec;
    self->Flags |= 0xc;
    Value::VU pending;
    pending.lo = (unsigned long long)v;
    memcpy(&self->value, &pending, sizeof(pending));
}
}   // namespace ns_Scaleform_GFx_AS3_Value_Pick_Object

// @f4 0x1420be300  Scaleform/gfx/as3/as3_vm.h:2490
namespace ns_Scaleform_GFx_AS3_VM_PickResult {
struct Value;
struct Object2;
struct MemoryHeap;
struct VM;
struct Object5;

struct Value
{
    uint32_t m0;
    uint8_t pad4[0x4];
    Object2* m8;
    void* m10;
    void* m18;
};

struct Object2
{
    int m0;
};

struct MemoryHeap
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

struct VM
{
    uint8_t pad0[0x40];
    Object5* m40;
    void PickResult(Value* apArg2);
};

struct Object5
{
    uint32_t m0;
    uint8_t pad4[0x4];
    void* m8;
    void* m10;
    void* m18;
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_AS3_Value_ReleaseInternal(void*);

void VM::PickResult(Value* result)
{
    uint32_t flags = result->m0;
    if (((int)(flags & 0x1f)) > 9)
    {
        if (((uint8_t)(flags >> 9) & 1) != 0)
        {
            void* value = result->m8;
            if (--result->m8->m0 == 0)
            {
                Scaleform_Memory_pGlobalHeap->vf12(value);
            }
            result->m8 = 0;
            result->m0 &= -0x220;
            result->m10 = 0;
            result->m18 = 0;
        }
        else
        {
            Scaleform_GFx_AS3_Value_ReleaseInternal(result);
        }
    }
    Object5* value6 = m40;
    result->m0 = value6->m0;
    result->m8 = (Object2*)value6->m8;
    result->m10 = value6->m10;
    result->m18 = value6->m18;
    (*(__int64*)&m40) += -0x20;
}
}   // namespace ns_Scaleform_GFx_AS3_VM_PickResult

// @f4 0x1420be3f0  Scaleform/gfx/as3/as3_object.cpp:2220
namespace ns_Scaleform_GFx_AS3_Value_PickUnsafe_Class {
namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Instances {

// Object is the reference-counted AS3 object the Value is made to reference.
class Object {
public:
    unsigned long long unk00;
    unsigned long long unk08;
    unsigned long long unk10;
    unsigned long long unk18;
    unsigned long long unk20;
    unsigned long long unk28;
    unsigned long long unk30;
    unsigned long long unk38;
};

} // namespace Instances

struct Value {
    struct VU {
        unsigned long long low;
        unsigned long long high;
    };

    unsigned long Flags;
    unsigned long unk04;
    unsigned long long Bonus;
    VU value;
};

// src: PC_PDB_2019 0x1420be3f0
// Makes this Value reference v without a type check.
void Scaleform_GFx_AS3_Value_PickUnsafe_Class(Value* self, Instances::Object* v)
{
    self->Flags = (self->Flags & ~0x12u) | 0xDu;
    Value::VU tmp;
    tmp.low = (unsigned long long)v;
    self->value = tmp;
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_Value_PickUnsafe_Class

// @f4 0x1420be410  Scaleform/gfx/as3/as3_object.cpp:2205
namespace ns_Scaleform_GFx_AS3_Value_PickUnsafe_Object {
union VU
{
    void*            pObject;
    unsigned __int64 q[2];
};

class Value
{
public:
    void PickUnsafe(void* v);

    unsigned long m_flags;   // 0x00
    uint8_t       m_pad[0x0C];  // 0x04
    VU            m_value;   // 0x10
};

void Value::PickUnsafe(void* v)
{
    m_flags = (m_flags & ~0x13ul) | 0x0Cul;
    VU value;
    value.pObject = v;
    m_value = value;
}
}   // namespace ns_Scaleform_GFx_AS3_Value_PickUnsafe_Object

// @f4 0x1420be4f0  Scaleform/gfx/GFx_DisplayObject.h:478
// BGSAIWorldLocation virtual slot 20: the base location always reports false.
bool Scaleform_GFx_DisplayObjectBase_PointTestLocal()
{
    return false;
}

// @f4 0x1420be500  Scaleform/gfx/as3/as3_avmdisplayobj.cpp:858
struct ShapeBaseCharacterDef
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual bool unk30(void* arg, uint8_t flag, void* owner);
};

struct ShapeObject
{
    uint8_t unk000[0xc8];
    ShapeBaseCharacterDef* pDef;
    void* pDrawing;
};

bool Scaleform_GFx_DrawingContext_DefPointTestLocal(void* object, void* arg, uint8_t flag, void* owner);

bool Scaleform_GFx_AS3_ShapeObject_PointTestLocal(ShapeObject* self, void* arg, uint8_t flag)
{
    void* object = self->pDrawing;
    if (object != 0)
    {
        if (Scaleform_GFx_DrawingContext_DefPointTestLocal(object, arg, flag & 1, self))
            return true;
    }
    return self->pDef->unk30(arg, flag & 1, self);
}

// @f4 0x1420be670  Scaleform/kernel/sf_array.h:531
namespace ns_Scaleform_ArrayBase_Pop_uint64 {
extern void Scaleform_ArrayDataDH_Resize_AllocatorDH_POD_328(uint64_t, uint64_t);

uint64_t Scaleform_ArrayBase_Pop_uint64(int64_t *self)
{
  uint64_t value1;

  value1 = *(uint64_t *)(*self + -8 + self[1] * 8);
  Scaleform_ArrayDataDH_Resize_AllocatorDH_POD_328((uint64_t)(self), (uint64_t)(self[1] + -1));
  return value1;
}
}   // namespace ns_Scaleform_ArrayBase_Pop_uint64

// @f4 0x1420be6a0  Scaleform/gfx/as3/as3_valuestack.h:127
namespace ns_Scaleform_GFx_AS3_VSBase_PopBack2 {
// src: PC_PDB_2019 0x1420be6a0
namespace Scaleform {

class MemoryHeap
{
public:
    virtual void Fn00();
    virtual void Fn01();
    virtual void Fn02();
    virtual void Fn03();
    virtual void Fn04();
    virtual void Fn05();
    virtual void Fn06();
    virtual void Fn07();
    virtual void Fn08();
    virtual void Fn09();
    virtual void Fn10();
    virtual void Fn11();
    virtual void Free(void* ptr); // slot 12
};

}

extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap; // Scaleform::Memory::pGlobalHeap

namespace Scaleform { namespace GFx { namespace AS3 {

struct WeakProxy
{
    int RefCount;
};

class Value
{
public:
    enum { kKindMask = 0x1f, kWeakRef = 0x200, kThunkFunction = 9 };
    int GetKind() const { return Flags & kKindMask; }
    bool IsGarbageCollectable() const { return (char)GetKind() > kThunkFunction; }
    bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }
    void Scaleform_GFx_AS3_Value_ReleaseInternal(); // Value::ReleaseInternal
    void ReleaseWeakRef()
    {
        WeakProxy* pProxy = pWeakProxy;
        if (--pProxy->RefCount == 0)
            Scaleform_Memory_pGlobalHeap->Free(pProxy);
        Flags &= ~(kWeakRef | kKindMask);
        pWeakProxy = 0;
        pValue1 = 0;
        pValue2 = 0;
    }
    void Release()
    {
        unsigned int uiFlags = Flags;
        if ((int)(uiFlags & kKindMask) > kThunkFunction)
        {
            unsigned char ucWeak = (unsigned char)(uiFlags >> 9);
            if (ucWeak & 1)
                ReleaseWeakRef();
            else
                Scaleform_GFx_AS3_Value_ReleaseInternal();
        }
    }
    unsigned int Flags;      // +0x00
    WeakProxy* pWeakProxy;   // +0x08 (Bonus)
    void* pValue1;           // +0x10
    void* pValue2;           // +0x18
};

class VSBase
{
public:
    __forceinline void PopBack()
    {
        pCurrent->Release();
        --pCurrent;
    }
    void PopBack2();
    Value* pCurrent;
    Value* pStack;
};

void VSBase::PopBack2()
{
    PopBack();
    PopBack();
}

} } }
}   // namespace ns_Scaleform_GFx_AS3_VSBase_PopBack2

// @f4 0x1420be760  Scaleform/kernel/sf_array.h:519
namespace ns_Scaleform_ArrayBase_PopBack_InteractiveObject {
void Scaleform_ArrayDataBase_ResizeNoConstruct_InteractiveObject_323(void* self, void* arg, uint64_t count);

struct Object
{
    void** items;
    uint64_t size;
};

void Scaleform_ArrayBase_PopBack_InteractiveObject(Object* self, uint64_t count)
{
    uint64_t oldSize = self->size;
    uint64_t removed = oldSize - count;

    Scaleform_ArrayDataBase_ResizeNoConstruct_InteractiveObject_323(self, self, removed);

    if (removed > oldSize)
    {
        void** slot = &self->items[oldSize];
        uint64_t remaining = removed - oldSize;
        while (remaining != 0)
        {
            if (slot)
                *slot = 0;
            ++slot;
            --remaining;
        }
    }
}
}   // namespace ns_Scaleform_ArrayBase_PopBack_InteractiveObject

// @f4 0x1420be7d0  Scaleform/kernel/sf_array.h:519
namespace ns_Scaleform_ArrayBase_PopBack_Value {
void Scaleform_ArrayDataBase_ResizeNoConstruct_Value_AllocatorDH(void* self, uint64_t newSize, uint64_t count);

struct Value {
    uint32_t unk00;
    uint32_t unk04;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

struct Container {
    Value* data;
    uint64_t size;
    uint64_t unk10;
    uint64_t unk18;
};

void Scaleform_ArrayBase_PopBack_Value(Container* container, uint64_t count)
{
    uint64_t oldSize = container->size;
    uint64_t removed = oldSize - count;

    Scaleform_ArrayDataBase_ResizeNoConstruct_Value_AllocatorDH(container, container->unk18, removed);

    if (removed > oldSize)
    {
        Value* element = container->data + oldSize;
        uint64_t remaining = removed - oldSize;
        if (remaining != 0)
        {
            do
            {
                if (element != 0)
                {
                    element->unk00 = 0;
                    element->unk08 = 0;
                }
                ++element;
                --remaining;
            } while (remaining != 0);
        }
    }
}
}   // namespace ns_Scaleform_ArrayBase_PopBack_Value

// @f4 0x1420be850  Scaleform/kernel/sf_arraypaged.h:203
extern void Scaleform_GFx_AS3_CallFrame_dtor(uint64_t);

void Scaleform_ArrayPagedBase_PopBack(int64_t self)
{
  uint64_t value1;

  if (*(int64_t *)(self + 8) != 0) {
    value1 = *(int64_t *)(self + 8) - 1;
    Scaleform_GFx_AS3_CallFrame_dtor((uint64_t)((uint64_t)((uint32_t)value1 & 0x3f) * 0x88 +
                  *(int64_t *)(*(int64_t *)(self + 0x20) + (value1 >> 6) * 8)));
    *(int64_t *)(self + 8) = *(int64_t *)(self + 8) + -1;
  }
  return;
}

// @f4 0x1420be890  Scaleform/gfx/as3/as3_gfxvalueimpl.cpp:863
namespace ns_Scaleform_GFx_Value_ObjectInterface_PopBack {
namespace Scaleform { namespace GFx {

class Value
{
public:
    void* pObjectInterface;
    uint32_t Type;
    uint64_t mValue;
    uint64_t DataAux;
    class ObjectInterface
    {
    public:
        bool PopBack(void* pdata, Value* pval);
        char pad00[8];
        struct MovieImpl* pMovieRoot;       // 0x08
    };
protected:
    void ReleaseManagedValue();
public:
    bool IsManaged() const { return (Type >> 6) & 1; }
    void CleanUp() { if (IsManaged()) ReleaseManagedValue(); Type = 0; }
};

namespace AS3 {

class Value { public: char data[32]; };

class MovieRoot
{
public:
    void ASValue2GFxValue(const Value& value, GFx::Value* pdest) const;
};

namespace Impl {
class SparseArray
{
public:
    const Value& At(uint64_t index) const;
    void Resize(uint64_t newSize);
    int Size;
};
}

}

struct MovieImpl
{
    char pad00[0x18];
    AS3::MovieRoot* pAS3Root;               // 0x18
};

struct SparseHolder
{
    char pad00[0x40];
    AS3::Impl::SparseArray array;           // 0x40
};

// src: PC_PDB_2019 0x1420be890
bool Value::ObjectInterface::PopBack(void* pdata, Value* pval)
{
    AS3::MovieRoot* pRoot = (pMovieRoot)->pAS3Root;
    AS3::Impl::SparseArray& arr = ((SparseHolder*)pdata)->array;
    int size = arr.Size;
    if (size <= 0)
    {
        if (pval)
            pval->CleanUp();
        return false;
    }
    if (pval)
        pRoot->ASValue2GFxValue(arr.At(size - 1), pval);
    arr.Resize(size - 1);
    return true;
}

} }
}   // namespace ns_Scaleform_GFx_Value_ObjectInterface_PopBack

// @f4 0x1420be930  Scaleform/gfx/as3/as3_vmread.h:68
namespace ns_Scaleform_GFx_AS3_StackReader_PopBack {
class MemoryHeap
{
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v0a(); virtual void v0b();
    virtual void Free(void* block);     // 0x60
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform { namespace GFx { namespace AS3 {

struct Value
{
    uint32_t flags;         // 0x00
    uint32_t pad04;
    static bool IsOwned(uint32_t f) { return (f >> 9) & 1; }
    static int Kind(uint32_t f) { int k = f & 0x1f; return k; }
    int* shared;            // 0x08
    void* second;           // 0x10
    void* third;            // 0x18
};

void Scaleform_GFx_AS3_Value_ReleaseInternal(Value* value);

struct VM;

struct ValueStack
{
    Value* pCurrent;        // 0x00
};

class StackReader
{
public:
    void PopBack();

    VM& VMRef;              // 0x00
    ValueStack& OpStack;    // 0x08
};

// src: PC_PDB_2019 0x1420be930
void StackReader::PopBack()
{
    ValueStack& stack = OpStack;
    Value* v = stack.pCurrent;
    uint32_t f = v->flags;
    if (Value::Kind(f) > 9)
    {
        if (Value::IsOwned(f))
        {
            int* shared = v->shared;
            if (--*shared == 0)
                Scaleform_Memory_pGlobalHeap->Free(shared);
            v->flags &= 0xfffffde0;
            v->shared = 0;
            v->second = 0;
            v->third = 0;
        }
        else
        {
            Scaleform_GFx_AS3_Value_ReleaseInternal(v);
        }
    }
    stack.pCurrent--;
}

} } }
}   // namespace ns_Scaleform_GFx_AS3_StackReader_PopBack

// @f4 0x1420be9b0  Scaleform/gfx/as3/as3_valuestack.h:151
namespace ns_Scaleform_GFx_AS3_VSBase_PopBack_uint {
class MemoryHeap
{
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v0a(); virtual void v0b();
    virtual void Free(void* block);     // 0x60
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

struct Value
{
    uint32_t flags;         // 0x00
    uint32_t pad04;
    static bool IsOwned(uint32_t f) { return (f >> 9) & 1; }
    static int Kind(uint32_t f) { int k = f & 0x1f; return k; }
    int* shared;            // 0x08
    void* second;           // 0x10
    void* third;            // 0x18
};

void Scaleform_GFx_AS3_Value_ReleaseInternal(Value* value);

struct VSBase
{
    Value* pCurrent;  // 0
    Value* pStack;    // 8

    void PopBack(unsigned int n);
};

// src: PC_PDB_2019 0x1420be9b0
void VSBase::PopBack(unsigned int n)
{
    while (n)
    {
        Value* v = pCurrent;
        n--;
        uint32_t f = v->flags;
        if (Value::Kind(f) > 9)
        {
            if (Value::IsOwned(f))
            {
                int* shared = v->shared;
                if (--*shared == 0)
                    Scaleform_Memory_pGlobalHeap->Free(shared);
                v->flags &= 0xfffffde0;
                v->shared = 0;
                v->second = 0;
                v->third = 0;
            }
            else
            {
                Scaleform_GFx_AS3_Value_ReleaseInternal(v);
            }
        }
        pCurrent--;
    }
}
}   // namespace ns_Scaleform_GFx_AS3_VSBase_PopBack_uint

// @f4 0x1420bea50  Scaleform/gfx/as3/as3_valuestack.h:120
namespace ns_Scaleform_GFx_AS3_VSBase_PopBack_AS3_All {
struct MemoryHeap {
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void Unk_05();
    virtual void Unk_06();
    virtual void Unk_07();
    virtual void Unk_08();
    virtual void Unk_09();
    virtual void Unk_0A();
    virtual void Unk_0B();
    virtual void Unk_0C(__int64);
};

extern __int64 Scaleform_Memory_pGlobalHeap;
__int64 Scaleform_GFx_AS3_Value_ReleaseInternal(__int64);

__int64 Scaleform_GFx_AS3_VSBase_PopBack(__int64 obj)
{
    __int64 ptr2;
    __int64 ptr = *(__int64*)obj;
    unsigned int value = *(int*)ptr;
    __int64 result = value & 31;
    if ((char)(unsigned char)result > 9) {
        if (((unsigned char)(value >> 9) & 1) != 0) {
            ptr2 = *(__int64*)(ptr + 8);
            *(int*)ptr2 -= 1;
            if (*(int*)ptr2 == 0) {
                ((MemoryHeap*)Scaleform_Memory_pGlobalHeap)->Unk_0C(ptr2);
            }
            *(int*)ptr &= -544;
            *(__int64*)(ptr + 8) = 0;
            *(__int64*)(ptr + 0x10) = 0;
            *(__int64*)(ptr + 0x18) = 0;
            *(__int64*)obj += (__int64)-32;
            return (int)(__int64)(unsigned int)0;
        }
        result = Scaleform_GFx_AS3_Value_ReleaseInternal(ptr);
    }
    *(__int64*)obj += (__int64)-32;
    return result;
}
}   // namespace ns_Scaleform_GFx_AS3_VSBase_PopBack_AS3_All

// @f4 0x1420bead0  Scaleform/gfx/as3/as3_tracer.cpp:9384
namespace ns_Scaleform_GFx_AS3_Tracer_PopNewOpCode {
// void Scaleform::GFx::AS3::Tracer::PopNewOpCode()
// src: PC_PDB_2019 0x1420bead0
struct ArrayDH
{
    unsigned __int64* Data;
    unsigned __int64 Size;
    unsigned __int64 Policy;
    void* pHeap;
    void Scaleform_ArrayDataDH_Resize_AllocatorDH_POD_328(unsigned __int64 newSize); // ArrayDataDH<UPInt>::Resize
    unsigned __int64 Back() const { return Data[Size - 1]; }
    void PopBack() { Scaleform_ArrayDataDH_Resize_AllocatorDH_POD_328(Size - 1); }
};

struct ArrayLH
{
    void Scaleform_ArrayData_Resize_AllocatorLH_POD_338(unsigned __int64 newSize); // ArrayData<UPInt>::Resize
};

struct MethodInfo
{
    void* pad;
    ArrayLH Ops;
};

struct Tracer
{
    char pad[0x28];
    MethodInfo* pCode;
    char pad2[0x88 - 0x30];
    ArrayDH NewOpCodePos;
    void Scaleform_GFx_AS3_Tracer_PopNewOpCode();
};

void Tracer::Scaleform_GFx_AS3_Tracer_PopNewOpCode()
{
    unsigned __int64 pos = NewOpCodePos.Back();
    NewOpCodePos.PopBack();
    pCode->Ops.Scaleform_ArrayData_Resize_AllocatorLH_POD_338(pos);
}
}   // namespace ns_Scaleform_GFx_AS3_Tracer_PopNewOpCode

// @f4 0x1420beb20  Scaleform/gfx/as3/as3_tracer.h:361
namespace ns_Scaleform_GFx_AS3_TR_State_PopOp {
struct Scaleform__GFx__AS3__Value
{
    uint8_t pad0[0x20];
};

struct Scaleform__ArrayDataBase_Value
{
    Scaleform__GFx__AS3__Value* Data;
    uint8_t pad8[0x10];
    uint64_t Size;
};

extern "C" void Scaleform_ArrayDataBase_ResizeNoConstruct_Value_AllocatorDH(void* array, const void* src, unsigned __int64 count);

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
namespace TR
{

class State
{
public:
    void PopOp(unsigned __int64 count);

private:
    uint8_t pad0[0x38];
    Scaleform__ArrayDataBase_Value OpStack;
    uint8_t pad70[0x40];
};

}
}
}
}

// src: PC_PDB_2019 0x1420beb20
void Scaleform::GFx::AS3::TR::State::PopOp(unsigned __int64 count)
{
    void* opStack = (uint8_t*)this + 0x38;
    unsigned __int64 oldSize = *(unsigned __int64*)((uint8_t*)this + 0x40);
    unsigned __int64 removed = oldSize - count;
    Scaleform_ArrayDataBase_ResizeNoConstruct_Value_AllocatorDH(opStack, *(void**)((uint8_t*)opStack + 0x18), removed);
    if (removed > oldSize)
    {
        Scaleform__GFx__AS3__Value* value = *(Scaleform__GFx__AS3__Value**)opStack + oldSize;
        unsigned __int64 index = removed - oldSize;
        if (index != 0)
        {
            do
            {
                if (value != 0)
                {
                    *(int*)value = 0;
                    *(unsigned __int64*)((uint8_t*)value + 8) = 0;
                }
                value = (Scaleform__GFx__AS3__Value*)((uint8_t*)value + 0x20);
                --index;
            } while (index != 0);
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_TR_State_PopOp

// @f4 0x1420beb90  Scaleform/gfx/as3/as3_tracer.h:357
namespace ns_Scaleform_GFx_AS3_TR_State_PopOpValue {
struct Object;

struct Object
{
    uint8_t pad0[0x38];
    unsigned char m38; // +0x38
};

void Scaleform_ArrayBase_Pop_AS3(void*, void*);

void* Scaleform_GFx_AS3_TR_State_PopOpValue(Object* apArg1, void* apArg2)
{
    Scaleform_ArrayBase_Pop_AS3(&apArg1->m38, apArg2);
    return apArg2;
}
}   // namespace ns_Scaleform_GFx_AS3_TR_State_PopOpValue

// @f4 0x1420bebb0  Scaleform/gfx/as3/as3_valuestack.cpp:149
namespace ns_Scaleform_GFx_AS3_ValueStack_PopReserved {
namespace Scaleform {

class MemoryHeap {
public:
    // Slots 0x00-0x58 are not used here.
    virtual void UnknownVirtual00();
    virtual void UnknownVirtual08();
    virtual void UnknownVirtual10();
    virtual void UnknownVirtual18();
    virtual void UnknownVirtual20();
    virtual void UnknownVirtual28();
    virtual void UnknownVirtual30();
    virtual void UnknownVirtual38();
    virtual void UnknownVirtual40();
    virtual void UnknownVirtual48();
    virtual void UnknownVirtual50();
    virtual void UnknownVirtual58();
    virtual void Free(void*);   // 60
};
namespace Memory {
extern MemoryHeap* Scaleform_Memory_pGlobalHeap; // Global heap.
}

namespace GFx { namespace AS3 {

class WeakProxy {
public:
    unsigned long refCount;
};

class Value {
    union Extra {
        WeakProxy* proxy;
    };
    struct VU {
        uint64_t first;
        uint64_t second;
    };
    unsigned long Flags;
    Extra Bonus;
    VU value;

    void ReleaseInternal();

public:
    void Swap(Value& other)
    {
        unsigned long savedFlags = other.Flags;
        Extra savedBonus = other.Bonus;
        VU savedValue = other.value;
        other.Flags = Flags;
        other.Bonus = Bonus;
        other.value = value;
        value = savedValue;
        Flags = savedFlags;
        Bonus = savedBonus;
    }

    ~Value()
    {
        unsigned long flags = Flags;
        int kind = flags & 31;
        if (kind > 9) {
            bool weak = ((flags >> 9) & 1) != 0;
            if (weak) {
                WeakProxy* proxy = Bonus.proxy;
                if (--proxy->refCount == 0)
                    Memory::Scaleform_Memory_pGlobalHeap->Free(proxy);
                Bonus.proxy = 0;
                Flags &= ~(512UL | 31UL);
                value.first = 0;
                value.second = 0;
            } else {
                ReleaseInternal();
            }
        }
    }
};

class VSBase {
protected:
    Value* top;
    Value* frameStart;
};

class ValueStack : public VSBase {
    // Page header names inferred from reservation and page-list operations.
    struct Page {
        unsigned short reservations;
        unsigned short capacity;
        Value* savedFrameStart;
        Value* savedTop;
        Page* next;
        Page* previous;
        Value values[1]; // Allocation extends this array to capacity elements.
    };
    Page* pCurrentPage;
public:
    void PopReserved(Value* current, bool retVal);
};

// src: PC_PDB_2019 0x1420bebb0
void ValueStack::PopReserved(Value* current, bool retVal)
{
    Value* first = pCurrentPage->values;
    if (current >= first && current < pCurrentPage->values + pCurrentPage->capacity) {
        if (retVal && top > current + retVal)
            top->Swap(*current);
        current += retVal;
        while (top > current) {
            top->~Value();
            --top;
        }
    } else {
        if (retVal && top >= first + retVal)
            top->Swap(*first);
        first += retVal;
        while (top >= first) {
            top->~Value();
            --top;
        }
    }
}
}}}
}   // namespace ns_Scaleform_GFx_AS3_ValueStack_PopReserved

// @f4 0x1420beda0  Scaleform/gfx/as3/as3_tracer.h:392
namespace ns_Scaleform_GFx_AS3_TR_State_PopScope {
void Scaleform_ArrayDataBase_ResizeNoConstruct_Value_AllocatorDH(void* array, uint64_t data, uint64_t count);

struct Element
{
    uint32_t unk00;
    uint32_t unk04;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

struct Object
{
    Element* data;
    uint64_t size;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
};

struct State
{
    uint8_t unk00[0x58];
    Object array;
    void PopScope(uint64_t index);
};

void State::PopScope(uint64_t count)
{
    Object* array = &this->array;
    uint64_t oldSize = array->size;
    uint64_t newSize = oldSize - count;

    Scaleform_ArrayDataBase_ResizeNoConstruct_Value_AllocatorDH(array, array->unk18, newSize);

    if (newSize > oldSize)
    {
        Element* element = &array->data[oldSize];
        uint64_t remaining = newSize - oldSize;
        if (remaining != 0)
        {
            do
            {
                if (element)
                {
                    element->unk00 = 0;
                    element->unk08 = 0;
                }
                ++element;
            } while (--remaining != 0);
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_TR_State_PopScope

// @f4 0x1420bee30  Scaleform/gfx/as3/as3_object.cpp:1995
namespace ns_Scaleform_GFx_AS3_Class_PostInit {
// src: PC_PDB_2019 0x1420bee30
// Scaleform::GFx::AS3::Class::PostInit

namespace Scaleform { namespace GFx { namespace AS3 {

class Value;

class Object
{
public:
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void slot6();
    virtual void slot7();
    virtual void slot8();
    virtual void slot9();
    virtual void slot10();
    virtual void PostInit(unsigned int argc, const Value* argv);
};

class Class : public Object
{
public:
    virtual void reservedSlot();
    virtual void PostInit(const Value& _this, unsigned int argc, const Value* argv) const;
};

class Value
{
public:
    Object* GetObject() const
    {
        return m_object;
    }

private:
    unsigned long m_flags;      // 0x00
    unsigned int m_bonusFlags;  // 0x04
    void* m_bonus;              // 0x08
    Object* m_object;           // 0x10
};

} } } // namespace Scaleform::GFx::AS3

void Scaleform::GFx::AS3::Class::PostInit(const Scaleform::GFx::AS3::Value& _this, unsigned int argc,
                                          const Scaleform::GFx::AS3::Value* argv) const
{
    _this.GetObject()->PostInit(argc, argv);
}
}   // namespace ns_Scaleform_GFx_AS3_Class_PostInit

// @f4 0x1420beef0  Scaleform/gfx/GFx_PlayerImpl.h:422
namespace ns_Scaleform_GFx_MovieImpl_ReturnValueHolder_PreAllocateBuffer {
namespace Scaleform {

typedef unsigned __int64 UPInt;

class MemoryHeap {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void* Alloc(UPInt size, const void* info);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
};

}

extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;    // Scaleform::Memory::pGlobalHeap

namespace Scaleform {

class Memory {
public:
    static void* Alloc(UPInt size) { return Scaleform_Memory_pGlobalHeap->Alloc(size, 0); }
    static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
};

namespace GFx {
class MovieImpl {
public:
    struct ReturnValueHolder
    {
        char* PreAllocateBuffer(unsigned int size);

        char* CharBuffer;               // 0x00
        unsigned int CharBufferSize;    // 0x08
    };
};

// src: PC_PDB_2019 0x1420beef0
char* MovieImpl::ReturnValueHolder::PreAllocateBuffer(unsigned int size)
{
    size = (size + 4095) & ~4095u;
    if (CharBufferSize < size || (CharBufferSize > size && CharBufferSize - size > 4096))
    {
        if (CharBuffer)
            CharBuffer = (char*)Memory::Realloc(CharBuffer, size);
        else
            CharBuffer = (char*)Memory::Alloc(size);
        CharBufferSize = size;
    }
    return CharBuffer;
}

}}
}   // namespace ns_Scaleform_GFx_MovieImpl_ReturnValueHolder_PreAllocateBuffer

// @f4 0x1420bef60  Scaleform/gfx/as3/as3_object.cpp:1989
namespace ns_Scaleform_GFx_AS3_Class_PreInit {
namespace Scaleform {
namespace GFx {
namespace AS3 {

class Value;

class CheckResult {
public:
    bool Result;
    CheckResult() : Result(false) {}
    explicit CheckResult(bool r) : Result(r) {}
};

class Class {
public:
    virtual CheckResult PreInit(const Value& value) const;
};

// src: PC_PDB_2019 0x1420bef60
CheckResult Class::PreInit(const Value& value) const
{
    return CheckResult(true);
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_Class_PreInit

// @f4 0x1420bef70  Scaleform/gfx/as3/as3_udbase.cpp:37
namespace ns_Scaleform_GFx_AS3_Classes_UDBase_PreInit {
struct Object;
struct Object2;
struct Object3;
struct Traits;

struct Object
{
    uint8_t pad0[0x28];
    Object3* m28; // +0x28
};

struct Object2
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
};

struct Object3
{
    uint8_t pad0[0xc8];
    Traits* mc8; // +0xc8
};

struct Traits
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8(void*, void*);
};


void* Scaleform_GFx_AS3_Classes_UDBase_PreInit(Object* apArg1, void* apArg2, Object2* _this)
{
    apArg1->m28->mc8->vf8(apArg2, _this->m10);
    return apArg2;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_UDBase_PreInit

// @f4 0x1420befb0  Scaleform/gfx/as3/as3_movieroot.cpp:2538
namespace ns_Scaleform_GFx_AS3_MovieRoot_ActionQueueType_PrependEntry {
struct Node {
    Node* next;
    Node* prev;
    uint64_t unk10;
};

struct ActionQueueType {
    uint8_t unk00[0xa8];
    uint32_t ModId;
    void PrependEntry(int32_t index);
};

Node* Scaleform_GFx_AS3_MovieRoot_ActionQueueType_GetNewEntry();

void ActionQueueType::PrependEntry(int32_t lvl)
{
    Node* node = Scaleform_GFx_AS3_MovieRoot_ActionQueueType_GetNewEntry();
    int64_t slot = (int64_t)lvl * 3;

    Node** base = (Node**)((uint8_t*)this + slot * 8);
    node->next = base[0];
    base[0] = node;
    if (base[1] == 0)
        base[1] = node;
    if (node->next == 0)
        base[2] = node;
    ModId++;
}
}   // namespace ns_Scaleform_GFx_AS3_MovieRoot_ActionQueueType_PrependEntry

// @f4 0x1420bf010  Scaleform/gfx/gfx_asmovierootbase.h:147
// Empty stub: returns immediately without touching any state.
void Scaleform_GFx_ASMovieRootBase_PrintObjectsReport() {
}

// @f4 0x1420bf020  Scaleform/gfx/as3/as3_objcollector.cpp:1363
// Empty stub: returns immediately without touching any state.
void Scaleform_GFx_AS3_MovieRoot_PrintObjectsReport() {
}

// @f4 0x1420c01d0  Scaleform/gfx/as3/as3_codeexecute.cpp:2149
namespace ns_Scaleform_GFx_AS3_VM_ProcessException {
struct VM
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint8_t enabled;
};

struct Element
{
    void* unk00;
};

struct CallFrame
{
    uint64_t unk00;
    uint64_t ScopeStackBaseInd;
    uint64_t CP;
    uint64_t pRegisterFile;
    uint64_t pHeap;
    void* pFile;
};

Element** Scaleform_GFx_AS3_VMAbcFile_GetOpCode(void* source, CallFrame* target);
int Scaleform_GFx_AS3_VM_OnException(VM* state, ptrdiff_t index, CallFrame* target);

bool Scaleform_GFx_AS3_VM_ProcessException(VM* state, Element** cp, CallFrame* cf, int* outCode)
{
    if (state->enabled)
    {
        Element** holder = Scaleform_GFx_AS3_VMAbcFile_GetOpCode(cf->pFile, cf);
        Element* base = *holder;
        ptrdiff_t index = *cp - base;
        int newIndex = Scaleform_GFx_AS3_VM_OnException(state, index, cf);
        if (newIndex < 0)
        {
            *outCode = 2;
            return true;
        }
        *cp = base + newIndex;
    }
    return false;
}
}   // namespace ns_Scaleform_GFx_AS3_VM_ProcessException

// @f4 0x1420c0260  Scaleform/gfx/gfx_asmovierootbase.h:158
// Empty stub: returns immediately without touching any state.
void Scaleform_GFx_ASMovieRootBase_ProcessLoadBinaryMT() {
}

// @f4 0x1420c10d0  Scaleform/gfx/as3/as3_avmdisplayobj.cpp:181
namespace ns_Scaleform_GFx_AS3_AvmDisplayObj_PropagateEvent {
struct LocalRefCounted;

struct Object;

struct Event {
    virtual void ForEachChild_GC();
    virtual void unk08();
    virtual void Finalize_GC();
    virtual void SetProperty();
    virtual void GetProperty();
    virtual void GetDynamicProperty();
    virtual void HasProperty();
    virtual void GetDescendants();
    virtual void DeleteProperty();
    virtual void Call();
    virtual void ExecutePropertyUnsafe();
    virtual void AS3Constructor();
    virtual void Construct();
    virtual void InitInstance();
    virtual void AddDynamicSlotValuePair();
    virtual void GetNextPropertyName();
    virtual void GetNextDynPropIndex();
    virtual void GetNextPropertyValue();
    virtual void FindDynamicSlot();
    virtual void InitializeOnDemand();
    virtual void GetEventName();
    virtual void GetEventClass();
    virtual Object* Clone(Object** out);
};

struct RefCounted {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
    uint32_t refCount;
};

struct AvmDisplayObj {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t pAS3RawPtr;
    uint64_t unk18;
};

void Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Instances_fl_Object_SetPtr(void* target, uint64_t value);
void Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_Dispatch_fl_events(uint64_t value, Object* object, uint64_t extra);
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(LocalRefCounted*);

void Scaleform_GFx_AS3_AvmDisplayObj_PropagateEvent(AvmDisplayObj* holder, Event* evtProto)
{
    Object* object;
    evtProto->Clone(&object);

    uint64_t count = holder->pAS3RawPtr;
    if (count == 0)
        count = holder->unk08;
    if (count & 1)
        --count;

    if (count != 0)
    {
        Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Instances_fl_Object_SetPtr((uint8_t*)object + 0x50, count);
        Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_Dispatch_fl_events(count, object, holder->unk18);
    }

    if (object != 0 && !((uintptr_t)object & 1))
    {
        RefCounted* refCounted = (RefCounted*)object;
        uint32_t refs = refCounted->refCount;
        if (refs & 0x3fffff)
        {
            refCounted->refCount = refs - 1;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal((LocalRefCounted*)refCounted);
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_AvmDisplayObj_PropagateEvent

// @f4 0x1420c1270  Scaleform/gfx/GFx_InteractiveObject.h:354
namespace ns_Scaleform_GFx_InteractiveObject_PropagateFocusGroupMask {
struct InteractiveObject;

struct InteractiveObject
{
    uint8_t pad0[0xbe];
    unsigned short mbe; // +0xbe
};


void Scaleform_GFx_InteractiveObject_PropagateFocusGroupMask(InteractiveObject* apArg1, unsigned short mask)
{
    apArg1->mbe = mask;
}
}   // namespace ns_Scaleform_GFx_InteractiveObject_PropagateFocusGroupMask

// @f4 0x1420c1280  Scaleform/gfx/GFx_InteractiveObject.h:303
namespace ns_Scaleform_GFx_InteractiveObject_PropagateKeyEvent {
struct InteractiveObject;

struct InteractiveObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void vf61();
    virtual void vf62();
    virtual void vf63();
    virtual void vf64();
    virtual void vf65();
    virtual void vf66();
    virtual void vf67();
    virtual void vf68();
    virtual void vf69();
    virtual void vf70();
    virtual void vf71();
    virtual void vf72();
    virtual void vf73();
    virtual void vf74();
    virtual void vf75();
    virtual void vf76();
    virtual void vf77();
    virtual void vf78();
    virtual void vf79();
    virtual void vf80();
    virtual void vf81();
    virtual void vf82();
    virtual void vf83();
    virtual void vf84();
    virtual void vf85();
    virtual void vf86();
    virtual void vf87();
    virtual void vf88();
    virtual void vf89();
    virtual void vf90();
    virtual void vf91();
    virtual void vf92();
    virtual void vf93();
    virtual void vf94();
    virtual void vf95();
    virtual void vf96();
};


void Scaleform_GFx_InteractiveObject_PropagateKeyEvent(InteractiveObject* apArg1)
{
    apArg1->vf96();
}
}   // namespace ns_Scaleform_GFx_InteractiveObject_PropagateKeyEvent

// @f4 0x1420c1290  Scaleform/gfx/GFx_InteractiveObject.h:289
namespace ns_Scaleform_GFx_InteractiveObject_PropagateMouseEvent {
struct InteractiveObject;

struct InteractiveObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void vf61();
    virtual void vf62();
    virtual void vf63();
    virtual void vf64();
    virtual void vf65();
    virtual void vf66();
    virtual void vf67();
    virtual void vf68();
    virtual void vf69();
    virtual void vf70();
    virtual void vf71();
    virtual void vf72();
};


void Scaleform_GFx_InteractiveObject_PropagateMouseEvent(InteractiveObject* apArg1)
{
    apArg1->vf72();
}
}   // namespace ns_Scaleform_GFx_InteractiveObject_PropagateMouseEvent

// @f4 0x1420c12a0  Scaleform/gfx/as3/as3_avmstage.cpp:325
namespace ns_Scaleform_GFx_AS3_Stage_PropagateMouseEvent {
struct MovieImpl
{
    uint8_t unk00[0x2220];
    uint32_t count;
};

struct ASMovieRootBase
{
    uint8_t unk00[0x10];
    MovieImpl* inner;
};

struct Stage
{
    uint8_t unk00[0x20];
    ASMovieRootBase* pASRoot;
};

struct EventId
{
    int type;
    uint8_t unk04[0x0d];
    int8_t value;
};

void Scaleform_GFx_InteractiveObject_DoMouseDrag(Stage* outer, int value);
void Scaleform_RefCountNTSImpl_Release(Stage* outer);

void Scaleform_GFx_AS3_Stage_PropagateMouseEvent(Stage* outer, EventId* id)
{
    if (outer != 0)
        ++*(uint32_t*)((uint8_t*)outer + 8);

    if (id->type == 8)
    {
        MovieImpl* inner = outer->pASRoot->inner;
        if (inner->count > 0)
            Scaleform_GFx_InteractiveObject_DoMouseDrag(outer, id->value);
    }

    if (outer != 0)
        Scaleform_RefCountNTSImpl_Release(outer);
}
}   // namespace ns_Scaleform_GFx_AS3_Stage_PropagateMouseEvent

// @f4 0x1420c12f0  Scaleform/gfx/GFx_InteractiveObject.h:351
// Empty stub: returns immediately without touching any state.
void Scaleform_GFx_InteractiveObject_PropagateNoAdvanceGlobalFlag() {
}

// @f4 0x1420c1300  Scaleform/gfx/GFx_InteractiveObject.h:352
namespace ns_Scaleform_GFx_InteractiveObject_PropagateNoAdvanceLocalFlag {
namespace Scaleform { namespace GFx {

class InteractiveObject
{
public:
    virtual void PropagateNoAdvanceLocalFlag();
};

// Propagating the flag down the display tree has no local work to do.
void InteractiveObject::PropagateNoAdvanceLocalFlag()
{
}

}} // namespace Scaleform::GFx
}   // namespace ns_Scaleform_GFx_InteractiveObject_PropagateNoAdvanceLocalFlag

// @f4 0x1420c1310  Scaleform/gfx/GFx_DisplayObject.h:311
// Empty stub: returns immediately without touching any state.
void Scaleform_GFx_DisplayObjectBase_PropagateScale9GridExists() {
}

// @f4 0x1420c1320  Scaleform/render/Render_Context.h:437
// BGSAIWorldLocation virtual slot 20: the base location always reports false.
bool Scaleform_Render_ContextImpl_EntryData_PropagateUp()
{
    return false;
}

// @f4 0x1420c1330  Scaleform/kernel/sf_array.h:503
void Scaleform_ArrayData_PushBack_uchar();

void Scaleform_ArrayBase_PushBack_uchar(void)
{
    Scaleform_ArrayData_PushBack_uchar();
    return;
}

// @f4 0x1420c1340  Scaleform/kernel/sf_array.h:503
void Scaleform_ArrayData_PushBack_fl_sensors();

void Scaleform_ArrayBase_PushBack_fl_sensors(void)
{
    Scaleform_ArrayData_PushBack_fl_sensors();
    return;
}

// @f4 0x1420c1350  Scaleform/kernel/sf_array.h:503
void Scaleform_ArrayData_PushBack_fl_external();

void Scaleform_ArrayBase_PushBack_fl_external(void)
{
    Scaleform_ArrayData_PushBack_fl_external();
    return;
}

// @f4 0x1420c1360  Scaleform/kernel/sf_array.h:503
namespace ns_Scaleform_ArrayBase_PushBack_Geolocation {
// src: PC_PDB_2019 0x1420c1360
namespace Scaleform {
namespace GFx { namespace AS3 { namespace Instances { namespace fl_sensors {
class Geolocation;
}}}}

template <class T, int StatId>
struct AllocatorLH;
struct ArrayDefaultPolicy;

template <class T, class Allocator, class SizePolicy>
struct ArrayData
{
    typedef T ValueType;
    void PushBack(const T& val);
};

template <class DataType>
class ArrayBase
{
public:
    typedef typename DataType::ValueType ValueType;

    void PushBack(const ValueType& val)
    {
        Data.PushBack(val);
    }

private:
    DataType Data;
};

typedef GFx::AS3::Instances::fl_sensors::Geolocation* GeolocationPtr;
template class ArrayBase<ArrayData<GeolocationPtr, AllocatorLH<GeolocationPtr, 2>, ArrayDefaultPolicy> >;
}
}   // namespace ns_Scaleform_ArrayBase_PushBack_Geolocation

// @f4 0x1420c1370  Scaleform/kernel/sf_array.h:503
void Scaleform_ArrayData_PushBack_GlobalObject();

void Scaleform_ArrayBase_PushBack_GlobalObject(void)
{
    Scaleform_ArrayData_PushBack_GlobalObject();
    return;
}

// @f4 0x1420c1380  Scaleform/kernel/sf_array.h:503
namespace ns_Scaleform_ArrayBase_PushBack_VMAbcFile_329 {
namespace Scaleform {
typedef unsigned __int64 UPInt;

struct AllocInfo
{
    AllocInfo(unsigned statId) : StatId(statId) {}
    unsigned StatId;
};

// Only the slots this function calls are named.
class MemoryHeap
{
public:
    virtual void Virtual00();
    virtual void Virtual01();
    virtual void Virtual02();
    virtual void Virtual03();
    virtual void Virtual04();
    virtual void Virtual05();
    virtual void Virtual06();
    virtual void Virtual07();
    virtual void Virtual08();
    virtual void Virtual09();
    virtual void* Alloc(UPInt size, const AllocInfo* info);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void Virtual13();
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info);
};

}

// Scaleform::Memory::pGlobalHeap (no symbol in the shared map)
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {

struct ArrayDefaultPolicy
{
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return false; }
    UPInt GetGranularity() const { return 4; }
    UPInt Capacity;
};

}

namespace Scaleform {
template <class T, int SID>
struct AllocatorLH_POD
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        AllocInfo info(SID);
        return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(pheapAddr, size, &info);
    }
    static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
    static void Construct(void* p, const T& source) { *(T*)p = source; }
    static void ConstructArray(void*, UPInt) {}
    static void DestructArray(T*, UPInt) {}
};
}

namespace Scaleform {
template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    typedef T ValueType;

    void Reserve(const void* pheapAddr, UPInt newCapacity);
    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
    {
        UPInt oldSize = Size;
        if (newSize < oldSize) {
            Allocator::DestructArray(Data + newSize, oldSize - newSize);
            if (newSize < (Policy.GetCapacity() >> 1))
                Reserve(pheapAddr, newSize);
        } else if (newSize > Policy.GetCapacity()) {
            Reserve(pheapAddr, newSize + (newSize >> 2));
        }
        Size = newSize;
    }

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy>
{
    typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;
    typedef Allocator AllocatorType;

    void Resize(UPInt newSize)
    {
        UPInt oldSize = this->Size;
        BaseType::ResizeNoConstruct(this, newSize);
        if (newSize > oldSize)
            Allocator::ConstructArray(this->Data + oldSize, newSize - oldSize);
    }
    void PushBack(const T& val)
    {
        BaseType::ResizeNoConstruct(this, this->Size + 1);
        Allocator::Construct(this->Data + this->Size - 1, val);
    }
};

template <class ArrayData>
class ArrayBase
{
public:
    typedef typename ArrayData::ValueType ValueType;

    void PushBack(const ValueType& val);

    ArrayData Data;
};
}

namespace Scaleform {
namespace GFx {
namespace AS3 {
class VMAbcFile;
}
}
}

namespace Scaleform {
// src: PC_PDB_2019 0x1420c1380
template <>
void ArrayBase<ArrayData<Scaleform::GFx::AS3::VMAbcFile*, AllocatorLH_POD<Scaleform::GFx::AS3::VMAbcFile*, 329>, ArrayDefaultPolicy> >::PushBack(Scaleform::GFx::AS3::VMAbcFile* const& val)
{
    Data.PushBack(val);
}
}
}   // namespace ns_Scaleform_ArrayBase_PushBack_VMAbcFile_329

// @f4 0x1420c13f0  Scaleform/kernel/sf_array.h:503
namespace ns_Scaleform_ArrayBase_PushBack_Button {
extern void Scaleform_ArrayDataBase_ResizeNoConstruct_Button(uint64_t, uint64_t, uint64_t);

void Scaleform_ArrayBase_PushBack_Button(int64_t *self,int64_t *val)
{
  int *value1;
  int64_t *value2;

  Scaleform_ArrayDataBase_ResizeNoConstruct_Button((uint64_t)(self), (uint64_t)(self), (uint64_t)(self[1] + 1));
  value2 = (int64_t *)(*self + -0x10 + self[1] * 0x10);
  if (value2 != (int64_t *)0x0) {
    if (*val != 0) {
      value1 = (int *)(*val + 8);
      *value1 = *value1 + 1;
    }
    *value2 = *val;
    value2[1] = val[1];
  }
  return;
}
}   // namespace ns_Scaleform_ArrayBase_PushBack_Button

// @f4 0x1420c1450  Scaleform/kernel/sf_array.h:503
namespace ns_Scaleform_ArrayBase_PushBack_Render_FillStyleType_AllocatorLH {
struct RefObj;

struct FillStyleType
{
    uint32_t value;
    uint32_t unk04;
    RefObj* ptr;
};

struct Object
{
    FillStyleType* data;
    uint64_t count;
};

void Scaleform_ArrayDataBase_ResizeNoConstruct_Render_FillStyleType(Object* array, Object* allocator, uint64_t newCount);
void Scaleform_RefCountImpl_AddRef(RefObj* object);

void Scaleform_ArrayBase_PushBack_Render_FillStyleType_AllocatorLH(Object* array, FillStyleType* val)
{
    uint64_t count = array->count;
    Scaleform_ArrayDataBase_ResizeNoConstruct_Render_FillStyleType(array, array, count + 1);
    FillStyleType* dest = (array->data - 1) + array->count;
    if (dest != 0)
    {
        dest->value = val->value;
        if (val->ptr != 0)
            Scaleform_RefCountImpl_AddRef(val->ptr);
        dest->ptr = val->ptr;
    }
}
}   // namespace ns_Scaleform_ArrayBase_PushBack_Render_FillStyleType_AllocatorLH

// @f4 0x1420c14b0  Scaleform/kernel/sf_array.h:503
namespace ns_Scaleform_ArrayBase_PushBack_SlotContainerType {
extern void Scaleform_GFx_AS3_SlotInfo_ctor_AS3_All(uint64_t, uint64_t);
extern void Scaleform_ArrayDataBase_ResizeNoConstruct_SlotContainerType(uint64_t, uint64_t, uint64_t);

void Scaleform_ArrayBase_PushBack_SlotContainerType(int64_t *self,int64_t *val)
{
  int *value1;
  int64_t *value2;

  Scaleform_ArrayDataBase_ResizeNoConstruct_SlotContainerType((uint64_t)(self), (uint64_t)(self), (uint64_t)(self[1] + 1));
  value2 = (int64_t *)(*self + -0x38 + self[1] * 0x38);
  if (value2 != (int64_t *)0x0) {
    if (*val != 0) {
      value1 = (int *)(*val + 0x18);
      *value1 = *value1 + 1;
    }
    *value2 = *val;
    value2[1] = val[1];
    Scaleform_GFx_AS3_SlotInfo_ctor_AS3_All((uint64_t)(value2 + 2), (uint64_t)(val + 2));
  }
  return;
}
}   // namespace ns_Scaleform_ArrayBase_PushBack_SlotContainerType

// @f4 0x1420c1520  Scaleform/kernel/sf_array.h:503
extern void Scaleform_GFx_AS3_SlotInfo_ctor_AS3_All(uint64_t, uint64_t);
extern void Scaleform_ArrayDataBase_ResizeNoConstruct_Slots(uint64_t, uint64_t, uint64_t);

void Scaleform_ArrayBase_PushBack_Slots(int64_t *self,int64_t *val)
{
  int *value1;
  int64_t *value2;

  Scaleform_ArrayDataBase_ResizeNoConstruct_Slots((uint64_t)(self), (uint64_t)(self), (uint64_t)(self[1] + 1));
  value2 = (int64_t *)(*self + -0x38 + self[1] * 0x38);
  if (value2 != (int64_t *)0x0) {
    if (*val != 0) {
      value1 = (int *)(*val + 0x18);
      *value1 = *value1 + 1;
    }
    *value2 = *val;
    value2[1] = val[1];
    Scaleform_GFx_AS3_SlotInfo_ctor_AS3_All((uint64_t)(value2 + 2), (uint64_t)(val + 2));
  }
  return;
}

// @f4 0x1420c1590  Scaleform/kernel/sf_array.h:503
namespace ns_Scaleform_ArrayBase_PushBack_ArrayData_GFx_AS3_SPtr_Instances_fl_Namespace_AllocatorGH {
extern void Scaleform_ArrayDataBase_ResizeNoConstruct_GFx_AS3_SPtr_Instances_fl_Namespace_AllocatorGH(uint64_t, uint64_t, uint64_t);

void Scaleform_ArrayBase_PushBack_ArrayData_GFx_AS3_SPtr_Instances_fl_Namespace_AllocatorGH(int64_t *self,int64_t *val)
{
  int64_t *value1;
  int64_t value2;

  Scaleform_ArrayDataBase_ResizeNoConstruct_GFx_AS3_SPtr_Instances_fl_Namespace_AllocatorGH((uint64_t)(self), (uint64_t)(self), (uint64_t)(self[1] + 1));
  value1 = (int64_t *)(*self + (self[1] + -1) * 8);
  if (value1 != (int64_t *)0x0) {
    value2 = *val;
    *value1 = value2;
    if (value2 != 0) {
      *(uint32_t *)(value2 + 0x20) = *(int *)(value2 + 0x20) + 1U & 0x8fbfffff;
    }
  }
  return;
}
}   // namespace ns_Scaleform_ArrayBase_PushBack_ArrayData_GFx_AS3_SPtr_Instances_fl_Namespace_AllocatorGH

// @f4 0x1420c15f0  Scaleform/kernel/sf_array.h:503
namespace ns_Scaleform_ArrayBase_PushBack_ASStringNode_340 {
extern void Scaleform_ArrayDataBase_ResizeNoConstruct_ASStringNode_340(uint64_t, uint64_t, uint64_t);

void Scaleform_ArrayBase_PushBack_ASStringNode_340(int64_t *self,int64_t *val)
{
  int64_t *value1;
  int64_t value2;

  Scaleform_ArrayDataBase_ResizeNoConstruct_ASStringNode_340((uint64_t)(self), (uint64_t)(self), (uint64_t)(self[1] + 1));
  value1 = (int64_t *)(*self + (self[1] + -1) * 8);
  if (value1 != (int64_t *)0x0) {
    value2 = *val;
    *value1 = value2;
    if (value2 != 0) {
      *(int *)(value2 + 0x18) = *(int *)(value2 + 0x18) + 1;
    }
  }
  return;
}
}   // namespace ns_Scaleform_ArrayBase_PushBack_ASStringNode_340

// @f4 0x1420c1640  Scaleform/kernel/sf_array.h:503
namespace ns_Scaleform_ArrayBase_PushBack_ArrayData_GFx_AS3_SPtr_Instances_fl_Namespace_AllocatorLH {
extern void Scaleform_ArrayDataBase_ResizeNoConstruct_GFx_AS3_SPtr_Instances_fl_Namespace_AllocatorLH(uint64_t, uint64_t, uint64_t);

void Scaleform_ArrayBase_PushBack_ArrayData_GFx_AS3_SPtr_Instances_fl_Namespace_AllocatorLH(int64_t *self,int64_t *val)
{
  int64_t *value1;
  int64_t value2;

  Scaleform_ArrayDataBase_ResizeNoConstruct_GFx_AS3_SPtr_Instances_fl_Namespace_AllocatorLH((uint64_t)(self), (uint64_t)(self), (uint64_t)(self[1] + 1));
  value1 = (int64_t *)(*self + (self[1] + -1) * 8);
  if (value1 != (int64_t *)0x0) {
    value2 = *val;
    *value1 = value2;
    if (value2 != 0) {
      *(uint32_t *)(value2 + 0x20) = *(int *)(value2 + 0x20) + 1U & 0x8fbfffff;
    }
  }
  return;
}
}   // namespace ns_Scaleform_ArrayBase_PushBack_ArrayData_GFx_AS3_SPtr_Instances_fl_Namespace_AllocatorLH

// @f4 0x1420c16a0  Scaleform/kernel/sf_array.h:503
namespace ns_Scaleform_ArrayBase_PushBack_ClassTraits_Traits_340 {
extern void Scaleform_ArrayDataBase_ResizeNoConstruct_ClassTraits_Traits_340(uint64_t, uint64_t, uint64_t);

void Scaleform_ArrayBase_PushBack_ClassTraits_Traits_340(int64_t *self,int64_t *val)
{
  int64_t *value1;
  int64_t value2;

  Scaleform_ArrayDataBase_ResizeNoConstruct_ClassTraits_Traits_340((uint64_t)(self), (uint64_t)(self), (uint64_t)(self[1] + 1));
  value1 = (int64_t *)(*self + (self[1] + -1) * 8);
  if (value1 != (int64_t *)0x0) {
    value2 = *val;
    *value1 = value2;
    if (value2 != 0) {
      *(uint32_t *)(value2 + 0x20) = *(int *)(value2 + 0x20) + 1U & 0x8fbfffff;
    }
  }
  return;
}
}   // namespace ns_Scaleform_ArrayBase_PushBack_ClassTraits_Traits_340

// @f4 0x1420c1700  Scaleform/kernel/sf_array.h:503
namespace ns_Scaleform_ArrayBase_PushBack_SPtr_VMAbcFile_AllocatorGH {
extern void Scaleform_ArrayDataBase_ResizeNoConstruct_SPtr_VMAbcFile_AllocatorGH(uint64_t, uint64_t, uint64_t);

void Scaleform_ArrayBase_PushBack_SPtr_VMAbcFile_AllocatorGH(int64_t *self,int64_t *val)
{
  int64_t *value1;
  int64_t value2;

  Scaleform_ArrayDataBase_ResizeNoConstruct_SPtr_VMAbcFile_AllocatorGH((uint64_t)(self), (uint64_t)(self), (uint64_t)(self[1] + 1));
  value1 = (int64_t *)(*self + (self[1] + -1) * 8);
  if (value1 != (int64_t *)0x0) {
    value2 = *val;
    *value1 = value2;
    if (value2 != 0) {
      *(uint32_t *)(value2 + 0x20) = *(int *)(value2 + 0x20) + 1U & 0x8fbfffff;
    }
  }
  return;
}
}   // namespace ns_Scaleform_ArrayBase_PushBack_SPtr_VMAbcFile_AllocatorGH

// @f4 0x1420c1760  Scaleform/kernel/sf_array.h:503
namespace ns_Scaleform_ArrayBase_PushBack_AS3_SPtr_VMAbcFile {
extern void Scaleform_ArrayDataBase_ResizeNoConstruct_AS3_SPtr_VMAbcFile(uint64_t, uint64_t, uint64_t);

void Scaleform_ArrayBase_PushBack_AS3_SPtr_VMAbcFile(int64_t *self,int64_t *val)
{
  int64_t *value1;
  int64_t value2;

  Scaleform_ArrayDataBase_ResizeNoConstruct_AS3_SPtr_VMAbcFile((uint64_t)(self), (uint64_t)(self), (uint64_t)(self[1] + 1));
  value1 = (int64_t *)(*self + (self[1] + -1) * 8);
  if (value1 != (int64_t *)0x0) {
    value2 = *val;
    *value1 = value2;
    if (value2 != 0) {
      *(uint32_t *)(value2 + 0x20) = *(int *)(value2 + 0x20) + 1U & 0x8fbfffff;
    }
  }
  return;
}
}   // namespace ns_Scaleform_ArrayBase_PushBack_AS3_SPtr_VMAbcFile

// @f4 0x1420c17c0  Scaleform/kernel/sf_array.h:503
namespace ns_Scaleform_ArrayBase_PushBack_VMAbcFile_340 {
extern void Scaleform_ArrayDataBase_ResizeNoConstruct_VMAbcFile_340(uint64_t, uint64_t, uint64_t);

void Scaleform_ArrayBase_PushBack_VMAbcFile_340(int64_t *self,int64_t *val)
{
  int64_t *value1;
  int64_t value2;

  Scaleform_ArrayDataBase_ResizeNoConstruct_VMAbcFile_340((uint64_t)(self), (uint64_t)(self), (uint64_t)(self[1] + 1));
  value1 = (int64_t *)(*self + (self[1] + -1) * 8);
  if (value1 != (int64_t *)0x0) {
    value2 = *val;
    *value1 = value2;
    if (value2 != 0) {
      *(uint32_t *)(value2 + 0x20) = *(int *)(value2 + 0x20) + 1U & 0x8fbfffff;
    }
  }
  return;
}
}   // namespace ns_Scaleform_ArrayBase_PushBack_VMAbcFile_340

// @f4 0x1420c1820  Scaleform/kernel/sf_array.h:503
extern void Scaleform_ArrayDataBase_ResizeNoConstruct_VMAppDomain(uint64_t, uint64_t, uint64_t);

void Scaleform_ArrayBase_PushBack_VMAppDomain(int64_t *self,int64_t *val)
{
  int64_t *value1;
  int64_t value2;

  Scaleform_ArrayDataBase_ResizeNoConstruct_VMAppDomain((uint64_t)(self), (uint64_t)(self), (uint64_t)(self[1] + 1));
  value1 = (int64_t *)(*self + (self[1] + -1) * 8);
  if (value1 != (int64_t *)0x0) {
    value2 = *val;
    *value1 = value2;
    if (value2 != 0) {
      *(uint32_t *)(value2 + 0x20) = *(int *)(value2 + 0x20) + 1U & 0x8fbfffff;
    }
  }
  return;
}

// @f4 0x1420c1880  Scaleform/kernel/sf_array.h:503
namespace ns_Scaleform_ArrayBase_PushBack_Instances_fl_XML {
extern void Scaleform_ArrayDataBase_ResizeNoConstruct_SPtr_Instances_fl_XML(uint64_t, uint64_t, uint64_t);

void Scaleform_ArrayBase_PushBack_SPtr_Instances_fl_XML(int64_t *self,int64_t *val)
{
  int64_t *value1;
  int64_t value2;

  Scaleform_ArrayDataBase_ResizeNoConstruct_SPtr_Instances_fl_XML((uint64_t)(self), (uint64_t)(self), (uint64_t)(self[1] + 1));
  value1 = (int64_t *)(*self + (self[1] + -1) * 8);
  if (value1 != (int64_t *)0x0) {
    value2 = *val;
    *value1 = value2;
    if (value2 != 0) {
      *(uint32_t *)(value2 + 0x20) = *(int *)(value2 + 0x20) + 1U & 0x8fbfffff;
    }
  }
  return;
}
}   // namespace ns_Scaleform_ArrayBase_PushBack_Instances_fl_XML

// @f4 0x1420c18e0  Scaleform/kernel/sf_array.h:503
namespace ns_Scaleform_ArrayBase_PushBack_WeakPtr {
extern void Scaleform_ArrayDataBase_ResizeNoConstruct_DisplayObject(uint64_t, uint64_t, uint64_t);

void Scaleform_ArrayBase_PushBack_WeakPtr(int64_t *self,uint64_t *val)
{
  uint64_t *value1;
  int *value2;

  Scaleform_ArrayDataBase_ResizeNoConstruct_DisplayObject((uint64_t)(self), (uint64_t)(self), (uint64_t)(self[1] + 1));
  value1 = (uint64_t *)(*self + (self[1] + -1) * 8);
  if (value1 != (uint64_t *)0x0) {
    value2 = (int *)*val;
    if (value2 != (int *)0x0) {
      *value2 = *value2 + 1;
    }
    *value1 = *val;
  }
  return;
}
}   // namespace ns_Scaleform_ArrayBase_PushBack_WeakPtr

// @f4 0x1420c1940  Scaleform/kernel/sf_array.h:503
namespace ns_Scaleform_ArrayBase_PushBack_Multiname {
extern void Scaleform_GFx_AS3_Multiname_ctor_AS3_All(uint64_t, uint64_t);
extern void Scaleform_ArrayDataBase_ResizeNoConstruct_Multiname(uint64_t, uint64_t, uint64_t);

void Scaleform_ArrayBase_PushBack_Multiname(int64_t *self,uint64_t val)
{
  int64_t value1;

  Scaleform_ArrayDataBase_ResizeNoConstruct_Multiname((uint64_t)(self), (uint64_t)(self), (uint64_t)(self[1] + 1));
  value1 = *self + -0x30 + self[1] * 0x30;
  if (value1 != 0) {
    Scaleform_GFx_AS3_Multiname_ctor_AS3_All((uint64_t)(value1), (uint64_t)(val));
  }
  return;
}
}   // namespace ns_Scaleform_ArrayBase_PushBack_Multiname

// @f4 0x1420c1990  Scaleform/kernel/sf_array.h:503
namespace ns_Scaleform_ArrayBase_PushBack_Value_AllocatorGH {
extern void Scaleform_ConstructorMov_Scaleform_GFx_AS3_Value_Construct(uint64_t, uint64_t);
extern void Scaleform_ArrayDataBase_ResizeNoConstruct_Value_AllocatorGH(uint64_t, uint64_t, uint64_t);

void Scaleform_ArrayBase_PushBack_Value_AllocatorGH(int64_t *self,uint64_t val)
{
  Scaleform_ArrayDataBase_ResizeNoConstruct_Value_AllocatorGH((uint64_t)(self), (uint64_t)(self), (uint64_t)(self[1] + 1));
  Scaleform_ConstructorMov_Scaleform_GFx_AS3_Value_Construct((uint64_t)(*self + -0x20 + self[1] * 0x20), (uint64_t)(val));
  return;
}
}   // namespace ns_Scaleform_ArrayBase_PushBack_Value_AllocatorGH

// @f4 0x1420c19e0  Scaleform/kernel/sf_array.h:503
namespace ns_Scaleform_ArrayBase_PushBack_AS3_Value {
extern void Scaleform_ConstructorMov_Scaleform_GFx_AS3_Value_Construct(uint64_t, uint64_t);
extern void Scaleform_ArrayDataBase_ResizeNoConstruct_AS3_Value(uint64_t, uint64_t, uint64_t);

void Scaleform_ArrayBase_PushBack_AS3_Value(int64_t *self,uint64_t val)
{
  Scaleform_ArrayDataBase_ResizeNoConstruct_AS3_Value((uint64_t)(self), (uint64_t)(self), (uint64_t)(self[1] + 1));
  Scaleform_ConstructorMov_Scaleform_GFx_AS3_Value_Construct((uint64_t)(*self + -0x20 + self[1] * 0x20), (uint64_t)(val));
  return;
}
}   // namespace ns_Scaleform_ArrayBase_PushBack_AS3_Value

// @f4 0x1420c1a30  Scaleform/kernel/sf_array.h:503
namespace ns_Scaleform_ArrayBase_PushBack_Value_AllocatorGH_CPP {
extern void Scaleform_GFx_Value_ctor_HUDCompassMarker(uint64_t, uint64_t);
extern void Scaleform_ArrayDataBase_ResizeNoConstruct_Value_AllocatorGH_CPP(uint64_t, uint64_t, uint64_t);

void Scaleform_ArrayBase_PushBack_Value_AllocatorGH_CPP(int64_t *self,uint64_t val)
{
  int64_t value1;

  Scaleform_ArrayDataBase_ResizeNoConstruct_Value_AllocatorGH_CPP((uint64_t)(self), (uint64_t)(self), (uint64_t)(self[1] + 1));
  value1 = *self + -0x20 + self[1] * 0x20;
  if (value1 != 0) {
    Scaleform_GFx_Value_ctor_HUDCompassMarker((uint64_t)(value1), (uint64_t)(val));
  }
  return;
}
}   // namespace ns_Scaleform_ArrayBase_PushBack_Value_AllocatorGH_CPP

// @f4 0x1420c1b10  Scaleform/kernel/sf_array.h:503
namespace ns_Scaleform_ArrayBase_PushBack_InteractiveObject_327 {
extern void Scaleform_ArrayDataBase_ResizeNoConstruct_InteractiveObject_AllocatorDH_327(uint64_t, uint64_t, uint64_t);

void Scaleform_ArrayBase_PushBack_InteractiveObject_327(int64_t *self,int64_t *val)
{
  int *value1;
  int64_t *value2;

  Scaleform_ArrayDataBase_ResizeNoConstruct_InteractiveObject_AllocatorDH_327((uint64_t)(self), (uint64_t)(self[3]), (uint64_t)(self[1] + 1));
  value2 = (int64_t *)(*self + (self[1] + -1) * 8);
  if (value2 != (int64_t *)0x0) {
    if (*val != 0) {
      value1 = (int *)(*val + 8);
      *value1 = *value1 + 1;
    }
    *value2 = *val;
  }
  return;
}
}   // namespace ns_Scaleform_ArrayBase_PushBack_InteractiveObject_327

// @f4 0x1420c1b60  Scaleform/kernel/sf_array.h:503
extern void Scaleform_ConstructorMov_Scaleform_GFx_AS3_Value_Construct(uint64_t, uint64_t);
extern void Scaleform_ArrayDataBase_ResizeNoConstruct_Value_AllocatorDH(uint64_t, uint64_t, uint64_t);

void Scaleform_ArrayBase_PushBack_Value_AllocatorDH(int64_t *self,uint64_t val)
{
  Scaleform_ArrayDataBase_ResizeNoConstruct_Value_AllocatorDH((uint64_t)(self), (uint64_t)(self[3]), (uint64_t)(self[1] + 1));
  Scaleform_ConstructorMov_Scaleform_GFx_AS3_Value_Construct((uint64_t)(*self + -0x20 + self[1] * 0x20), (uint64_t)(val));
  return;
}

// @f4 0x1420c1bb0  Scaleform/kernel/sf_array.h:503
namespace ns_Scaleform_ArrayBase_PushBack_uint64_328 {
struct GrowableArray
{
    uint64_t* data;
    uint64_t count;
    uint64_t capacity;
    void* allocator;
};

void Scaleform_ArrayDataBase_Reserve_AllocatorDH_POD_328(GrowableArray* array, void* allocator, uint64_t newCapacity);

void Scaleform_ArrayBase_PushBack_uint64(GrowableArray* array, uint64_t* val)
{
    uint64_t count = array->count;
    uint64_t newCount = count + 1;
    void* allocator = array->allocator;

    if (newCount < count)
    {
        uint64_t halfCapacity = array->capacity >> 1;
        if (newCount < halfCapacity)
            Scaleform_ArrayDataBase_Reserve_AllocatorDH_POD_328(array, allocator, newCount);
    }
    else
    {
        if (newCount > array->capacity)
        {
            uint64_t newCapacity = newCount + (newCount >> 2);
            Scaleform_ArrayDataBase_Reserve_AllocatorDH_POD_328(array, allocator, newCapacity);
        }
    }

    array->count = newCount;
    array->data[newCount - 1] = *val;
}
}   // namespace ns_Scaleform_ArrayBase_PushBack_uint64_328

// @f4 0x1420c1c20  Scaleform/kernel/sf_array.h:242
namespace ns_Scaleform_ArrayData_PushBack_uchar_AllocatorGH {
namespace Scaleform
{
    typedef size_t UPInt;

    class MemoryHeap;


    template<class T, int SID>
    struct AllocatorGH
    {
        static void Construct(void* p, const T& source)
        {
            ::new (p) T(source);
        }

        static void ConstructArray(void* p, UPInt count)
        {
            T* pdata = static_cast<T*>(p);
            for (UPInt i = 0; i < count; ++i)
                ::new (pdata + i) T;
        }
    };

    struct ArrayDefaultPolicy
    {
        UPInt Capacity;

        UPInt GetCapacity() const { return Capacity; }
    };

    template<class T, class Allocator, class SizePolicy>
    struct ArrayDataBase
    {
        void Reserve(const void* pheapAddr, UPInt newCapacity);

        void ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
        {
            UPInt oldSize = Size;
            if (newSize < oldSize)
            {
                if (newSize < (Policy.GetCapacity() >> 1))
                {
                    Reserve(pheapAddr, newSize);
                }
            }
            else if (newSize > Policy.GetCapacity())
            {
                Reserve(pheapAddr, newSize + (newSize >> 2));
            }
            Size = newSize;
        }

        T*         Data;
        UPInt      Size;
        SizePolicy Policy;
    };

    template<class T, class Allocator, class SizePolicy>
    struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy>
    {
        typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;

        // src: PC_PDB_2019 0x1420c1c20
        void PushBack(const T& val)
        {
            BaseType::ResizeNoConstruct(this, this->Size + 1);
            Allocator::Construct(this->Data + this->Size - 1, val);
        }
    };

    template void ArrayData<unsigned char, AllocatorGH<unsigned char, 2>, ArrayDefaultPolicy>::PushBack(unsigned char const& val);
}
}   // namespace ns_Scaleform_ArrayData_PushBack_uchar_AllocatorGH

// @f4 0x1420c1c90  Scaleform/kernel/sf_array.h:242
namespace ns_Scaleform_ArrayData_PushBack_Accelerometer {
namespace Scaleform {

struct ArrayDefaultPolicy {
    size_t Capacity;
};

template <class T, int SID>
struct AllocatorLH {};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase {
    T* Data;
    size_t Size;
    SizePolicy Policy;

    void Reserve(const void* pheapAddr, size_t newCapacity);

    void ResizeNoConstruct(const void* pheapAddr, size_t newSize) {
        size_t oldSize = Size;
        if (newSize < oldSize) {
            if (newSize < Policy.Capacity / 2) {
                Reserve(pheapAddr, newSize);
            }
        } else if (newSize > Policy.Capacity) {
            Reserve(pheapAddr, newSize + (newSize >> 2));
        }
        Size = newSize;
    }
};

template <class T, class Allocator, class SizePolicy>
struct ArrayData : public ArrayDataBase<T, Allocator, SizePolicy> {
    void PushBack(const T& val);
};

namespace GFx {
namespace AS3 {
namespace Instances {
namespace fl_sensors {
class Accelerometer;
} // namespace fl_sensors
} // namespace Instances
} // namespace AS3
} // namespace GFx

// src: PC_PDB_2019 0x1420c1c90
template <>
void ArrayData<GFx::AS3::Instances::fl_sensors::Accelerometer*,
               AllocatorLH<GFx::AS3::Instances::fl_sensors::Accelerometer*, 2>,
               ArrayDefaultPolicy>::PushBack(GFx::AS3::Instances::fl_sensors::Accelerometer* const& val) {
    ResizeNoConstruct(this, Size + 1);
    ::new ((Data + Size - 1)) GFx::AS3::Instances::fl_sensors::Accelerometer*(val);
}

} // namespace Scaleform
}   // namespace ns_Scaleform_ArrayData_PushBack_Accelerometer

// @f4 0x1420c1d10  Scaleform/kernel/sf_array.h:242
namespace ns_Scaleform_ArrayData_PushBack_fl_external {
namespace Scaleform
{
    typedef size_t UPInt;

    namespace GFx { namespace AS3 { namespace Instances { namespace fl_external
    {
        class ExtensionContext;
    } } } }

    template<class T, int SID>
    struct AllocatorLH
    {
        static void Construct(void* p, const T& source)
        {
            ::new (p) T(source);
        }
    };

    struct ArrayDefaultPolicy
    {
        UPInt Capacity;

        UPInt GetCapacity() const { return Capacity; }
    };

    template<class T, class Allocator, class SizePolicy>
    struct ArrayDataBase
    {
        T*         Data;
        UPInt      Size;
        SizePolicy Policy;

        void Reserve(const void* pheapAddr, UPInt newCapacity);

        void ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
        {
            UPInt oldSize = Size;
            if (newSize < oldSize)
            {
                if (newSize < (Policy.GetCapacity() >> 1))
                {
                    Reserve(pheapAddr, newSize);
                }
            }
            else if (newSize > Policy.GetCapacity())
            {
                Reserve(pheapAddr, newSize + (newSize >> 2));
            }
            Size = newSize;
        }
    };

    template<class T, class Allocator, class SizePolicy>
    struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy>
    {
        typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;

        // src: PC_PDB_2019 0x1420c1d10
        void PushBack(const T& val)
        {
            BaseType::ResizeNoConstruct(this, this->Size + 1);
            Allocator::Construct(this->Data + this->Size - 1, val);
        }
    };

    template void ArrayData<GFx::AS3::Instances::fl_external::ExtensionContext*,
                            AllocatorLH<GFx::AS3::Instances::fl_external::ExtensionContext*, 2>,
                            ArrayDefaultPolicy>::PushBack(GFx::AS3::Instances::fl_external::ExtensionContext* const& val);
}
}   // namespace ns_Scaleform_ArrayData_PushBack_fl_external

// @f4 0x1420c1d90  Scaleform/kernel/sf_array.h:242
namespace ns_Scaleform_ArrayData_PushBack_Geolocation {
namespace Scaleform
{
    typedef size_t UPInt;

    class MemoryHeap;

    namespace GFx { namespace AS3 { namespace Instances { namespace fl_sensors { class Geolocation; } } } }

    template<class T, int SID>
    struct AllocatorLH
    {
        static void Construct(void* p, const T& source)
        {
            ::new (p) T(source);
        }

        static void ConstructArray(void* p, UPInt count)
        {
            T* pdata = static_cast<T*>(p);
            for (UPInt i = 0; i < count; ++i)
                ::new (pdata + i) T;
        }
    };

    struct ArrayDefaultPolicy
    {
        UPInt Capacity;

        UPInt GetCapacity() const { return Capacity; }
    };

    template<class T, class Allocator, class SizePolicy>
    struct ArrayDataBase
    {
        void Reserve(const void* pheapAddr, UPInt newCapacity);

        void ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
        {
            UPInt oldSize = Size;
            if (newSize < oldSize)
            {
                if (newSize < (Policy.GetCapacity() >> 1))
                {
                    Reserve(pheapAddr, newSize);
                }
            }
            else if (newSize > Policy.GetCapacity())
            {
                Reserve(pheapAddr, newSize + (newSize >> 2));
            }
            Size = newSize;
        }

        T*         Data;
        UPInt      Size;
        SizePolicy Policy;
    };

    template<class T, class Allocator, class SizePolicy>
    struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy>
    {
        typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;

        // src: PC_PDB_2019 0x1420c1d90
        void PushBack(const T& val)
        {
            BaseType::ResizeNoConstruct(this, this->Size + 1);
            Allocator::Construct(this->Data + this->Size - 1, val);
        }
    };

    template void ArrayData<GFx::AS3::Instances::fl_sensors::Geolocation*, AllocatorLH<GFx::AS3::Instances::fl_sensors::Geolocation*, 2>, ArrayDefaultPolicy>::PushBack(GFx::AS3::Instances::fl_sensors::Geolocation* const& val);
}
}   // namespace ns_Scaleform_ArrayData_PushBack_Geolocation

// @f4 0x1420c1e10  Scaleform/kernel/sf_array.h:242
namespace ns_Scaleform_ArrayData_PushBack_GlobalObject {
namespace Scaleform
{
    typedef size_t UPInt;

    class MemoryHeap;

    namespace GFx { namespace AS3 { namespace Instances { namespace fl { class GlobalObject; } } } }

    template<class T, int SID>
    struct AllocatorLH
    {
        static void Construct(void* p, const T& source)
        {
            ::new (p) T(source);
        }

        static void ConstructArray(void* p, UPInt count)
        {
            T* pdata = p;
            for (UPInt i = 0; i < count; ++i)
                ::new (pdata + i) T;
        }
    };

    struct ArrayDefaultPolicy
    {
        UPInt Capacity;

        UPInt GetCapacity() const { return Capacity; }
    };

    template<class T, class Allocator, class SizePolicy>
    struct ArrayDataBase
    {
        void Reserve(const void* pheapAddr, UPInt newCapacity);

        void ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
        {
            UPInt oldSize = Size;
            if (newSize < oldSize)
            {
                if (newSize < (Policy.GetCapacity() >> 1))
                {
                    Reserve(pheapAddr, newSize);
                }
            }
            else if (newSize > Policy.GetCapacity())
            {
                Reserve(pheapAddr, newSize + (newSize >> 2));
            }
            Size = newSize;
        }

        T*         Data;
        UPInt      Size;
        SizePolicy Policy;
    };

    template<class T, class Allocator, class SizePolicy>
    struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy>
    {
        typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;

        // src: PC_PDB_2019 0x1420c1e10
        void PushBack(const T& val)
        {
            BaseType::ResizeNoConstruct(this, this->Size + 1);
            Allocator::Construct(this->Data + this->Size - 1, val);
        }
    };

    template void ArrayData<GFx::AS3::Instances::fl::GlobalObject*, AllocatorLH<GFx::AS3::Instances::fl::GlobalObject*, 2>, ArrayDefaultPolicy>::PushBack(GFx::AS3::Instances::fl::GlobalObject* const& val);
}
}   // namespace ns_Scaleform_ArrayData_PushBack_GlobalObject

// @f4 0x1420c1e90  Scaleform/kernel/sf_array.h:242
namespace ns_Scaleform_ArrayData_PushBack_VMAbcFile_329 {
namespace Scaleform
{
    typedef size_t UPInt;

    class MemoryHeap;

    namespace GFx { namespace AS3 { class VMAbcFile; } }

    template<class T, int SID>
    struct AllocatorLH_POD
    {
        static void Construct(void* p, const T& source)
        {
            *static_cast<T*>(p) = source;
        }

        static void ConstructArray(void*, UPInt)
        {
        }
    };

    struct ArrayDefaultPolicy
    {
        UPInt Capacity;

        UPInt GetCapacity() const { return Capacity; }
    };

    template<class T, class Allocator, class SizePolicy>
    struct ArrayDataBase
    {
        void Reserve(const void* pheapAddr, UPInt newCapacity);

        void ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
        {
            UPInt oldSize = Size;
            if (newSize < oldSize)
            {
                if (newSize < (Policy.GetCapacity() >> 1))
                {
                    Reserve(pheapAddr, newSize);
                }
            }
            else if (newSize > Policy.GetCapacity())
            {
                Reserve(pheapAddr, newSize + (newSize >> 2));
            }
            Size = newSize;
        }

        T*         Data;
        UPInt      Size;
        SizePolicy Policy;
    };

    template<class T, class Allocator, class SizePolicy>
    struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy>
    {
        typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;

        // src: PC_PDB_2019 0x1420c1e90
        void PushBack(const T& val)
        {
            BaseType::ResizeNoConstruct(this, this->Size + 1);
            Allocator::Construct(this->Data + this->Size - 1, val);
        }
    };

    template void ArrayData<GFx::AS3::VMAbcFile*, AllocatorLH_POD<GFx::AS3::VMAbcFile*, 329>, ArrayDefaultPolicy>::PushBack(GFx::AS3::VMAbcFile* const& val);
}
}   // namespace ns_Scaleform_ArrayData_PushBack_VMAbcFile_329

// @f4 0x1420c1f00  Scaleform/kernel/sf_array.h:242
namespace ns_Scaleform_ArrayData_PushBack_Button {
extern void Scaleform_ArrayDataBase_ResizeNoConstruct_Button(uint64_t, uint64_t, uint64_t);

void Scaleform_ArrayData_PushBack_Button(int64_t *self,int64_t *val)
{
  int *value1;
  int64_t *value2;

  Scaleform_ArrayDataBase_ResizeNoConstruct_Button((uint64_t)(self), (uint64_t)(self), (uint64_t)(self[1] + 1));
  value2 = (int64_t *)(*self + -0x10 + self[1] * 0x10);
  if (value2 != (int64_t *)0x0) {
    if (*val != 0) {
      value1 = (int *)(*val + 8);
      *value1 = *value1 + 1;
    }
    *value2 = *val;
    value2[1] = val[1];
  }
  return;
}
}   // namespace ns_Scaleform_ArrayData_PushBack_Button

// @f4 0x1420c1fc0  Scaleform/kernel/sf_array.h:242
namespace ns_Scaleform_ArrayData_PushBack_SlotContainerType {
extern void Scaleform_GFx_AS3_SlotInfo_ctor_AS3_All(uint64_t, uint64_t);
extern void Scaleform_ArrayDataBase_ResizeNoConstruct_SlotContainerType(uint64_t, uint64_t, uint64_t);

void Scaleform_ArrayData_PushBack_SlotContainerType(int64_t *self,int64_t *val)
{
  int *value1;
  int64_t *value2;

  Scaleform_ArrayDataBase_ResizeNoConstruct_SlotContainerType((uint64_t)(self), (uint64_t)(self), (uint64_t)(self[1] + 1));
  value2 = (int64_t *)(*self + -0x38 + self[1] * 0x38);
  if (value2 != (int64_t *)0x0) {
    if (*val != 0) {
      value1 = (int *)(*val + 0x18);
      *value1 = *value1 + 1;
    }
    *value2 = *val;
    value2[1] = val[1];
    Scaleform_GFx_AS3_SlotInfo_ctor_AS3_All((uint64_t)(value2 + 2), (uint64_t)(val + 2));
  }
  return;
}
}   // namespace ns_Scaleform_ArrayData_PushBack_SlotContainerType

// @f4 0x1420c2030  Scaleform/kernel/sf_array.h:242
namespace ns_Scaleform_ArrayData_PushBack_Slots {
extern void Scaleform_GFx_AS3_SlotInfo_ctor_AS3_All(uint64_t, uint64_t);
extern void Scaleform_ArrayDataBase_ResizeNoConstruct_Slots(uint64_t, uint64_t, uint64_t);

void Scaleform_ArrayData_PushBack_Slots(int64_t *self,int64_t *val)
{
  int *value1;
  int64_t *value2;

  Scaleform_ArrayDataBase_ResizeNoConstruct_Slots((uint64_t)(self), (uint64_t)(self), (uint64_t)(self[1] + 1));
  value2 = (int64_t *)(*self + -0x38 + self[1] * 0x38);
  if (value2 != (int64_t *)0x0) {
    if (*val != 0) {
      value1 = (int *)(*val + 0x18);
      *value1 = *value1 + 1;
    }
    *value2 = *val;
    value2[1] = val[1];
    Scaleform_GFx_AS3_SlotInfo_ctor_AS3_All((uint64_t)(value2 + 2), (uint64_t)(val + 2));
  }
  return;
}
}   // namespace ns_Scaleform_ArrayData_PushBack_Slots

// @f4 0x1420c20a0  Scaleform/kernel/sf_array.h:242
namespace ns_Scaleform_ArrayData_PushBack_GFx_AS3_SPtr_Instances_fl_Namespace_AllocatorGH {
extern void Scaleform_ArrayDataBase_ResizeNoConstruct_GFx_AS3_SPtr_Instances_fl_Namespace_AllocatorGH(uint64_t, uint64_t, uint64_t);

void Scaleform_ArrayData_PushBack_GFx_AS3_SPtr_Instances_fl_Namespace_AllocatorGH(int64_t *self,int64_t *val)
{
  int64_t *value1;
  int64_t value2;

  Scaleform_ArrayDataBase_ResizeNoConstruct_GFx_AS3_SPtr_Instances_fl_Namespace_AllocatorGH((uint64_t)(self), (uint64_t)(self), (uint64_t)(self[1] + 1));
  value1 = (int64_t *)(*self + (self[1] + -1) * 8);
  if (value1 != (int64_t *)0x0) {
    value2 = *val;
    *value1 = value2;
    if (value2 != 0) {
      *(uint32_t *)(value2 + 0x20) = *(int *)(value2 + 0x20) + 1U & 0x8fbfffff;
    }
  }
  return;
}
}   // namespace ns_Scaleform_ArrayData_PushBack_GFx_AS3_SPtr_Instances_fl_Namespace_AllocatorGH

// @f4 0x1420c2100  Scaleform/kernel/sf_array.h:242
namespace ns_Scaleform_ArrayData_PushBack_ASStringNode {
extern void Scaleform_ArrayDataBase_ResizeNoConstruct_ASStringNode_340(uint64_t, uint64_t, uint64_t);

void Scaleform_ArrayData_PushBack_ASStringNode(int64_t *self,int64_t *val)
{
  int64_t *value1;
  int64_t value2;

  Scaleform_ArrayDataBase_ResizeNoConstruct_ASStringNode_340((uint64_t)(self), (uint64_t)(self), (uint64_t)(self[1] + 1));
  value1 = (int64_t *)(*self + (self[1] + -1) * 8);
  if (value1 != (int64_t *)0x0) {
    value2 = *val;
    *value1 = value2;
    if (value2 != 0) {
      *(int *)(value2 + 0x18) = *(int *)(value2 + 0x18) + 1;
    }
  }
  return;
}
}   // namespace ns_Scaleform_ArrayData_PushBack_ASStringNode

// @f4 0x1420c2150  Scaleform/kernel/sf_array.h:242
namespace ns_Scaleform_ArrayData_PushBack_GFx_AS3_SPtr_Instances_fl_Namespace_AllocatorLH {
extern void Scaleform_ArrayDataBase_ResizeNoConstruct_GFx_AS3_SPtr_Instances_fl_Namespace_AllocatorLH(uint64_t, uint64_t, uint64_t);

void Scaleform_ArrayData_PushBack_GFx_AS3_SPtr_Instances_fl_Namespace_AllocatorLH(int64_t *self,int64_t *val)
{
  int64_t *value1;
  int64_t value2;

  Scaleform_ArrayDataBase_ResizeNoConstruct_GFx_AS3_SPtr_Instances_fl_Namespace_AllocatorLH((uint64_t)(self), (uint64_t)(self), (uint64_t)(self[1] + 1));
  value1 = (int64_t *)(*self + (self[1] + -1) * 8);
  if (value1 != (int64_t *)0x0) {
    value2 = *val;
    *value1 = value2;
    if (value2 != 0) {
      *(uint32_t *)(value2 + 0x20) = *(int *)(value2 + 0x20) + 1U & 0x8fbfffff;
    }
  }
  return;
}
}   // namespace ns_Scaleform_ArrayData_PushBack_GFx_AS3_SPtr_Instances_fl_Namespace_AllocatorLH

// @f4 0x1420c21b0  Scaleform/kernel/sf_array.h:242
namespace ns_Scaleform_ArrayData_PushBack_ClassTraits_Traits_340 {
extern void Scaleform_ArrayDataBase_ResizeNoConstruct_ClassTraits_Traits_340(uint64_t, uint64_t, uint64_t);

void Scaleform_ArrayData_PushBack_ClassTraits_Traits_340(int64_t *self,int64_t *val)
{
  int64_t *value1;
  int64_t value2;

  Scaleform_ArrayDataBase_ResizeNoConstruct_ClassTraits_Traits_340((uint64_t)(self), (uint64_t)(self), (uint64_t)(self[1] + 1));
  value1 = (int64_t *)(*self + (self[1] + -1) * 8);
  if (value1 != (int64_t *)0x0) {
    value2 = *val;
    *value1 = value2;
    if (value2 != 0) {
      *(uint32_t *)(value2 + 0x20) = *(int *)(value2 + 0x20) + 1U & 0x8fbfffff;
    }
  }
  return;
}
}   // namespace ns_Scaleform_ArrayData_PushBack_ClassTraits_Traits_340

// @f4 0x1420c2210  Scaleform/kernel/sf_array.h:242
extern void Scaleform_ArrayDataBase_ResizeNoConstruct_SPtr_VMAbcFile_AllocatorGH(uint64_t, uint64_t, uint64_t);

void Scaleform_ArrayData_PushBack_SPtr_VMAbcFile_AllocatorGH(int64_t *self,int64_t *val)
{
  int64_t *value1;
  int64_t value2;

  Scaleform_ArrayDataBase_ResizeNoConstruct_SPtr_VMAbcFile_AllocatorGH((uint64_t)(self), (uint64_t)(self), (uint64_t)(self[1] + 1));
  value1 = (int64_t *)(*self + (self[1] + -1) * 8);
  if (value1 != (int64_t *)0x0) {
    value2 = *val;
    *value1 = value2;
    if (value2 != 0) {
      *(uint32_t *)(value2 + 0x20) = *(int *)(value2 + 0x20) + 1U & 0x8fbfffff;
    }
  }
  return;
}

// @f4 0x1420c2270  Scaleform/kernel/sf_array.h:242
namespace ns_Scaleform_ArrayData_PushBack_AS3_SPtr_VMAbcFile {
extern void Scaleform_ArrayDataBase_ResizeNoConstruct_AS3_SPtr_VMAbcFile(uint64_t, uint64_t, uint64_t);

void Scaleform_ArrayData_PushBack_AS3_SPtr_VMAbcFile(int64_t *self,int64_t *val)
{
  int64_t *value1;
  int64_t value2;

  Scaleform_ArrayDataBase_ResizeNoConstruct_AS3_SPtr_VMAbcFile((uint64_t)(self), (uint64_t)(self), (uint64_t)(self[1] + 1));
  value1 = (int64_t *)(*self + (self[1] + -1) * 8);
  if (value1 != (int64_t *)0x0) {
    value2 = *val;
    *value1 = value2;
    if (value2 != 0) {
      *(uint32_t *)(value2 + 0x20) = *(int *)(value2 + 0x20) + 1U & 0x8fbfffff;
    }
  }
  return;
}
}   // namespace ns_Scaleform_ArrayData_PushBack_AS3_SPtr_VMAbcFile

// @f4 0x1420c22d0  Scaleform/kernel/sf_array.h:242
namespace ns_Scaleform_ArrayData_PushBack_VMAbcFile_340 {
extern void Scaleform_ArrayDataBase_ResizeNoConstruct_VMAbcFile_340(uint64_t, uint64_t, uint64_t);

void Scaleform_ArrayData_PushBack_VMAbcFile_340(int64_t *self,int64_t *val)
{
  int64_t *value1;
  int64_t value2;

  Scaleform_ArrayDataBase_ResizeNoConstruct_VMAbcFile_340((uint64_t)(self), (uint64_t)(self), (uint64_t)(self[1] + 1));
  value1 = (int64_t *)(*self + (self[1] + -1) * 8);
  if (value1 != (int64_t *)0x0) {
    value2 = *val;
    *value1 = value2;
    if (value2 != 0) {
      *(uint32_t *)(value2 + 0x20) = *(int *)(value2 + 0x20) + 1U & 0x8fbfffff;
    }
  }
  return;
}
}   // namespace ns_Scaleform_ArrayData_PushBack_VMAbcFile_340

// @f4 0x1420c2330  Scaleform/kernel/sf_array.h:242
namespace ns_Scaleform_ArrayData_PushBack_VMAppDomain {
extern void Scaleform_ArrayDataBase_ResizeNoConstruct_VMAppDomain(uint64_t, uint64_t, uint64_t);

void Scaleform_ArrayData_PushBack_VMAppDomain(int64_t *self,int64_t *val)
{
  int64_t *value1;
  int64_t value2;

  Scaleform_ArrayDataBase_ResizeNoConstruct_VMAppDomain((uint64_t)(self), (uint64_t)(self), (uint64_t)(self[1] + 1));
  value1 = (int64_t *)(*self + (self[1] + -1) * 8);
  if (value1 != (int64_t *)0x0) {
    value2 = *val;
    *value1 = value2;
    if (value2 != 0) {
      *(uint32_t *)(value2 + 0x20) = *(int *)(value2 + 0x20) + 1U & 0x8fbfffff;
    }
  }
  return;
}
}   // namespace ns_Scaleform_ArrayData_PushBack_VMAppDomain

// @f4 0x1420c2390  Scaleform/kernel/sf_array.h:242
namespace ns_Scaleform_ArrayData_PushBack_XML {
extern void Scaleform_ArrayDataBase_ResizeNoConstruct_SPtr_Instances_fl_XML(uint64_t, uint64_t, uint64_t);

void Scaleform_ArrayData_PushBack_XML(int64_t *self,int64_t *val)
{
  int64_t *value1;
  int64_t value2;

  Scaleform_ArrayDataBase_ResizeNoConstruct_SPtr_Instances_fl_XML((uint64_t)(self), (uint64_t)(self), (uint64_t)(self[1] + 1));
  value1 = (int64_t *)(*self + (self[1] + -1) * 8);
  if (value1 != (int64_t *)0x0) {
    value2 = *val;
    *value1 = value2;
    if (value2 != 0) {
      *(uint32_t *)(value2 + 0x20) = *(int *)(value2 + 0x20) + 1U & 0x8fbfffff;
    }
  }
  return;
}
}   // namespace ns_Scaleform_ArrayData_PushBack_XML

// @f4 0x1420c23f0  Scaleform/kernel/sf_array.h:242
namespace ns_Scaleform_ArrayData_PushBack_WeakPtr {
extern void Scaleform_ArrayDataBase_ResizeNoConstruct_DisplayObject(uint64_t, uint64_t, uint64_t);

void Scaleform_ArrayData_PushBack_WeakPtr(int64_t *self,uint64_t *val)
{
  uint64_t *value1;
  int *value2;

  Scaleform_ArrayDataBase_ResizeNoConstruct_DisplayObject((uint64_t)(self), (uint64_t)(self), (uint64_t)(self[1] + 1));
  value1 = (uint64_t *)(*self + (self[1] + -1) * 8);
  if (value1 != (uint64_t *)0x0) {
    value2 = (int *)*val;
    if (value2 != (int *)0x0) {
      *value2 = *value2 + 1;
    }
    *value1 = *val;
  }
  return;
}
}   // namespace ns_Scaleform_ArrayData_PushBack_WeakPtr

// @f4 0x1420c2440  Scaleform/kernel/sf_array.h:242
namespace ns_Scaleform_ArrayData_PushBack_ExceptionInfo {
namespace Scaleform {

struct ArrayDefaultPolicy
{
    uint64_t Capacity;
    uint64_t GetCapacity() const { return Capacity; }
};

template <class T, int SID> struct AllocatorLH_POD {};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    T* Data;                // 0x00
    uint64_t Size;          // 0x08
    SizePolicy Policy;      // 0x10

    void Reserve(const void* pheapAddr, uint64_t newCapacity);

    void ResizeNoConstruct(const void* pheapAddr, uint64_t newSize)
    {
        uint64_t oldSize = Size;
        if (newSize < oldSize)
        {
            if (newSize < (Policy.GetCapacity() >> 1))
                Reserve(pheapAddr, newSize);
        }
        else if (newSize > Policy.GetCapacity())
        {
            Reserve(pheapAddr, newSize + (newSize >> 2));
        }
        Size = newSize;
    }
};

template <class T, class Allocator, class SizePolicy>
struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy>
{
    typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;

    void PushBack(const T& val);
};

namespace GFx { namespace AS3 { namespace Abc {

class MethodBodyInfo
{
public:
    class ExceptionInfo
    {
    public:
        unsigned long from;
        unsigned long to;
        unsigned long target;
        unsigned long exc_type_ind;
        unsigned long var_name_ind;
    };
};

}}}

// src: PC_PDB_2019 0x1420c2440
template <class T, class Allocator, class SizePolicy>
void ArrayData<T, Allocator, SizePolicy>::PushBack(const T& val)
{
    BaseType::ResizeNoConstruct(this, this->Size + 1);
    this->Data[this->Size - 1] = val;
}

typedef GFx::AS3::Abc::MethodBodyInfo::ExceptionInfo ExceptionInfo_t;
template void ArrayData<ExceptionInfo_t, AllocatorLH_POD<ExceptionInfo_t, 338>, ArrayDefaultPolicy>::PushBack(const ExceptionInfo_t&);

}
}   // namespace ns_Scaleform_ArrayData_PushBack_ExceptionInfo

// @f4 0x1420c24d0  Scaleform/kernel/sf_array.h:242
namespace ns_Scaleform_ArrayData_PushBack_AS3_Multiname {
extern void Scaleform_GFx_AS3_Multiname_ctor_AS3_All(uint64_t, uint64_t);
extern void Scaleform_ArrayDataBase_ResizeNoConstruct_Multiname(uint64_t, uint64_t, uint64_t);

void Scaleform_ArrayData_PushBack_Multiname(int64_t *self,uint64_t val)
{
  int64_t value1;

  Scaleform_ArrayDataBase_ResizeNoConstruct_Multiname((uint64_t)(self), (uint64_t)(self), (uint64_t)(self[1] + 1));
  value1 = *self + -0x30 + self[1] * 0x30;
  if (value1 != 0) {
    Scaleform_GFx_AS3_Multiname_ctor_AS3_All((uint64_t)(value1), (uint64_t)(val));
  }
  return;
}
}   // namespace ns_Scaleform_ArrayData_PushBack_AS3_Multiname

// @f4 0x1420c2520  Scaleform/kernel/sf_array.h:242
namespace ns_Scaleform_ArrayData_PushBack_Value_AllocatorGH {
extern void Scaleform_ConstructorMov_Scaleform_GFx_AS3_Value_Construct(uint64_t, uint64_t);
extern void Scaleform_ArrayDataBase_ResizeNoConstruct_Value_AllocatorGH(uint64_t, uint64_t, uint64_t);

void Scaleform_ArrayData_PushBack_Value_AllocatorGH(int64_t *self,uint64_t val)
{
  Scaleform_ArrayDataBase_ResizeNoConstruct_Value_AllocatorGH((uint64_t)(self), (uint64_t)(self), (uint64_t)(self[1] + 1));
  Scaleform_ConstructorMov_Scaleform_GFx_AS3_Value_Construct((uint64_t)(*self + -0x20 + self[1] * 0x20), (uint64_t)(val));
  return;
}
}   // namespace ns_Scaleform_ArrayData_PushBack_Value_AllocatorGH

// @f4 0x1420c2570  Scaleform/kernel/sf_array.h:242
extern void Scaleform_ConstructorMov_Scaleform_GFx_AS3_Value_Construct(uint64_t, uint64_t);
extern void Scaleform_ArrayDataBase_ResizeNoConstruct_AS3_Value(uint64_t, uint64_t, uint64_t);

void Scaleform_ArrayData_PushBack_AS3_Value(int64_t *self,uint64_t val)
{
  Scaleform_ArrayDataBase_ResizeNoConstruct_AS3_Value((uint64_t)(self), (uint64_t)(self), (uint64_t)(self[1] + 1));
  Scaleform_ConstructorMov_Scaleform_GFx_AS3_Value_Construct((uint64_t)(*self + -0x20 + self[1] * 0x20), (uint64_t)(val));
  return;
}

// @f4 0x1420c25c0  Scaleform/kernel/sf_array.h:242
namespace ns_Scaleform_ArrayData_PushBack_Value_331 {
extern void Scaleform_ConstructorMov_Scaleform_GFx_AS3_Value_Construct(uint64_t, uint64_t);
extern void Scaleform_ArrayDataBase_ResizeNoConstruct_Value_331(uint64_t, uint64_t, uint64_t);

void Scaleform_ArrayData_PushBack_Value_331(int64_t *self,uint64_t val)
{
  Scaleform_ArrayDataBase_ResizeNoConstruct_Value_331((uint64_t)(self), (uint64_t)(self), (uint64_t)(self[1] + 1));
  Scaleform_ConstructorMov_Scaleform_GFx_AS3_Value_Construct((uint64_t)(*self + -0x20 + self[1] * 0x20), (uint64_t)(val));
  return;
}
}   // namespace ns_Scaleform_ArrayData_PushBack_Value_331

// @f4 0x1420c2610  Scaleform/kernel/sf_array.h:242
namespace ns_Scaleform_ArrayData_PushBack_Value_AllocatorGH_CPP {
extern void Scaleform_GFx_Value_ctor_HUDCompassMarker(uint64_t, uint64_t);
extern void Scaleform_ArrayDataBase_ResizeNoConstruct_Value_AllocatorGH_CPP(uint64_t, uint64_t, uint64_t);

void Scaleform_ArrayData_PushBack_Value_AllocatorGH_CPP(int64_t *self,uint64_t val)
{
  int64_t value1;

  Scaleform_ArrayDataBase_ResizeNoConstruct_Value_AllocatorGH_CPP((uint64_t)(self), (uint64_t)(self), (uint64_t)(self[1] + 1));
  value1 = *self + -0x20 + self[1] * 0x20;
  if (value1 != 0) {
    Scaleform_GFx_Value_ctor_HUDCompassMarker((uint64_t)(value1), (uint64_t)(val));
  }
  return;
}
}   // namespace ns_Scaleform_ArrayData_PushBack_Value_AllocatorGH_CPP

// @f4 0x1420c26d0  Scaleform/kernel/sf_array.h:306
namespace ns_Scaleform_ArrayDataDH_PushBack_State {
namespace Scaleform
{
    typedef size_t UPInt;

    class MemoryHeap;

    namespace GFx { namespace AS3 { namespace TR { class State; } } }

    template<class T, int SID>
    struct AllocatorDH
    {
        static void Construct(void* p, const T& source)
        {
            ::new (p) T(source);
        }

        static void ConstructArray(void* p, UPInt count)
        {
            T* pdata = static_cast<T*>(p);
            for (UPInt i = 0; i < count; ++i)
                ::new (pdata + i) T;
        }
    };

    struct ArrayDefaultPolicy
    {
        UPInt Capacity;

        UPInt GetCapacity() const { return Capacity; }
    };

    template<class T, class Allocator, class SizePolicy>
    struct ArrayDataBase
    {
        void Reserve(const void* pheapAddr, UPInt newCapacity);

        void ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
        {
            UPInt oldSize = Size;
            if (newSize < oldSize)
            {
                if (newSize < (Policy.GetCapacity() >> 1))
                {
                    Reserve(pheapAddr, newSize);
                }
            }
            else if (newSize > Policy.GetCapacity())
            {
                Reserve(pheapAddr, newSize + (newSize >> 2));
            }
            Size = newSize;
        }

        T*         Data;
        UPInt      Size;
        SizePolicy Policy;
    };

    template<class T, class Allocator, class SizePolicy>
    struct ArrayDataDH : ArrayDataBase<T, Allocator, SizePolicy>
    {
        typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;

        // src: PC_PDB_2019 0x1420c26d0
        void PushBack(const T& val)
        {
            BaseType::ResizeNoConstruct(pHeap, this->Size + 1);
            Allocator::Construct(this->Data + this->Size - 1, val);
        }

        const MemoryHeap* pHeap;
    };

    template void ArrayDataDH<GFx::AS3::TR::State*, AllocatorDH<GFx::AS3::TR::State*, 328>, ArrayDefaultPolicy>::PushBack(GFx::AS3::TR::State* const& val);
}
}   // namespace ns_Scaleform_ArrayDataDH_PushBack_State

// @f4 0x1420c2750  Scaleform/kernel/sf_array.h:306
namespace ns_Scaleform_ArrayDataDH_PushBack_Tracer {
struct Recalculate {
    void* block;
    void* state;
};

struct RecalculateArray {
    Recalculate* data;
    size_t size;
    size_t capacity;
    void* heap;

    void Scaleform_ArrayDataBase_Reserve_Tracer(const void* heapAddress, size_t newCapacity);

    void resizeNoConstruct(const void* heapAddress, size_t newSize) {
        if (newSize < size) {
            if (newSize < (capacity >> 1))
                Scaleform_ArrayDataBase_Reserve_Tracer(heapAddress, newSize);
        } else if (newSize > capacity) {
            Scaleform_ArrayDataBase_Reserve_Tracer(heapAddress, newSize + (newSize >> 2));
        }
        size = newSize;
    }

    void Scaleform_ArrayDataDH_PushBack_Tracer(const Recalculate& value);
};

void RecalculateArray::Scaleform_ArrayDataDH_PushBack_Tracer(const Recalculate& val) {
    resizeNoConstruct(heap, size + 1);
    data[size - 1] = val;
}
}   // namespace ns_Scaleform_ArrayDataDH_PushBack_Tracer

// @f4 0x1420c27d0  Scaleform/kernel/sf_array.h:306
namespace ns_Scaleform_ArrayDataDH_PushBack_InteractiveObject {
extern void Scaleform_ArrayDataBase_ResizeNoConstruct_InteractiveObject_AllocatorDH_327(uint64_t, uint64_t, uint64_t);

void Scaleform_ArrayDataDH_PushBack_InteractiveObject(int64_t *self,int64_t *val)
{
  int *value1;
  int64_t *value2;

  Scaleform_ArrayDataBase_ResizeNoConstruct_InteractiveObject_AllocatorDH_327((uint64_t)(self), (uint64_t)(self[3]), (uint64_t)(self[1] + 1));
  value2 = (int64_t *)(*self + (self[1] + -1) * 8);
  if (value2 != (int64_t *)0x0) {
    if (*val != 0) {
      value1 = (int *)(*val + 8);
      *value1 = *value1 + 1;
    }
    *value2 = *val;
  }
  return;
}
}   // namespace ns_Scaleform_ArrayDataDH_PushBack_InteractiveObject

// @f4 0x1420c2820  Scaleform/kernel/sf_array.h:306
namespace ns_Scaleform_ArrayDataDH_PushBack_AS3_All {
extern void Scaleform_ConstructorMov_Scaleform_GFx_AS3_Value_Construct(uint64_t, uint64_t);
extern void Scaleform_ArrayDataBase_ResizeNoConstruct_Value_AllocatorDH(uint64_t, uint64_t, uint64_t);

void Scaleform_ArrayDataDH_PushBack_AS3_Value(int64_t *self,uint64_t val)
{
  Scaleform_ArrayDataBase_ResizeNoConstruct_Value_AllocatorDH((uint64_t)(self), (uint64_t)(self[3]), (uint64_t)(self[1] + 1));
  Scaleform_ConstructorMov_Scaleform_GFx_AS3_Value_Construct((uint64_t)(*self + -0x20 + self[1] * 0x20), (uint64_t)(val));
  return;
}
}   // namespace ns_Scaleform_ArrayDataDH_PushBack_AS3_All

// @f4 0x1420c28e0  Scaleform/kernel/sf_arraypaged.h:181
namespace ns_Scaleform_ArrayPagedBase_PushBack_AS3 {
struct CallFrame {
    uint8_t data[0x88];
};

struct Block {
    CallFrame slots[64];
};

struct Object {
    uint64_t unk00;
    uint64_t count;
    uint64_t blockCapacity;
    uint64_t unk18;
    Block** blocks;
};

extern "C" void Scaleform_ArrayPagedBase_allocatePage_AS3(Object* buffer, uint64_t blockIndex);
extern "C" void Scaleform_GFx_AS3_CallFrame_ctor_AS3_All(CallFrame* slot, const void* value);

void Scaleform_ArrayPagedBase_PushBack_AS3(Object* buffer, const void* val)
{
    uint64_t blockIndex = buffer->count >> 6;
    if (blockIndex >= buffer->blockCapacity)
        Scaleform_ArrayPagedBase_allocatePage_AS3(buffer, blockIndex);

    CallFrame* slot = &buffer->blocks[blockIndex]->slots[buffer->count & 0x3f];
    if (slot != 0)
        Scaleform_GFx_AS3_CallFrame_ctor_AS3_All(slot, val);

    buffer->count++;
}
}   // namespace ns_Scaleform_ArrayPagedBase_PushBack_AS3

// @f4 0x1420c2aa0  Scaleform/kernel/sf_array.h:525
namespace ns_Scaleform_ArrayBase_PushDefault_Value {
namespace Scaleform
{
namespace GFx
{
namespace AS3
{

class Value
{
public:
    struct VU
    {
        uint64_t a;
        uint64_t b;
    };

    uint32_t Flags;
    void* Bonus;
    VU value;

    Value() : Flags(0), Bonus(0) {}
    Value(const Value& other) : Flags(other.Flags), Bonus(other.Bonus), value(other.value) {}
};

}
}

template <class T, int SID>
struct AllocatorLH
{
};

struct ArrayDefaultPolicy
{
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    T* Data;
    size_t Size;
    size_t PolicyCapacity;

    void ResizeNoConstruct(const void* pheapAddr, size_t newSize);
};

template <class T, class Allocator, class SizePolicy>
struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy>
{
    typedef T ValueType;
};

template <class T>
class ArrayBase
{
public:
    typedef typename T::ValueType ValueType;
    ValueType& PushDefault();

private:
    T Data;
};

// src: PC_PDB_2019 0x1420c2aa0
template <>
GFx::AS3::Value& ArrayBase<ArrayData<GFx::AS3::Value, AllocatorLH<GFx::AS3::Value, 331>, ArrayDefaultPolicy> >::PushDefault()
{
    Data.ResizeNoConstruct(this, Data.Size + 1);
    GFx::AS3::Value* elem = Data.Data + Data.Size - 1;
    GFx::AS3::Value defaultValue;
    new (elem) GFx::AS3::Value(defaultValue);
    return Data.Data[Data.Size - 1];
}

}
}   // namespace ns_Scaleform_ArrayBase_PushDefault_Value

// @f4 0x1420c2b00  Scaleform/gfx/as3/as3_tracer.cpp:9177
namespace ns_Scaleform_GFx_AS3_Tracer_PushNewOpCode_AS3_All {
namespace Scaleform {

typedef unsigned __int64 UPInt;

// src: PC_PDB_2019 (class names)
struct ArrayDefaultPolicy {
    UPInt GetCapacity() const { return Capacity; }

    UPInt Capacity;
};

template <class T, int SID>
struct AllocatorDH_POD {
};

template <class T, int SID>
struct AllocatorLH_POD {
};

// src: Scaleform SDK (class shape)
template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase {
    void Reserve(const void* pheapAddr, UPInt newCapacity);

    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
    {
        UPInt oldSize = Size;
        if (newSize < oldSize) {
            if (newSize < (Policy.GetCapacity() >> 1))
                Reserve(pheapAddr, newSize);
        } else if (newSize > Policy.GetCapacity()) {
            Reserve(pheapAddr, newSize + (newSize >> 2));
        }
        Size = newSize;
    }

    T* Data;            // 00
    UPInt Size;         // 08
    SizePolicy Policy;  // 10
};

// The dynamic-heap array keeps its heap address.
template <class T, class Allocator, class SizePolicy>
struct ArrayDataDH : public ArrayDataBase<T, Allocator, SizePolicy> {
    void PushBack(const T& val)
    {
        this->ResizeNoConstruct(pHeap, this->Size + 1);
        this->Data[this->Size - 1] = val;
    }

    const void* pHeap;  // 18
};

// The local-heap array allocates from the heap that holds it.
template <class T, class Allocator, class SizePolicy>
struct ArrayDataLH : public ArrayDataBase<T, Allocator, SizePolicy> {
    UPInt GetSize() const { return this->Size; }

    void PushBack(const T& val)
    {
        this->ResizeNoConstruct(this, this->Size + 1);
        this->Data[this->Size - 1] = val;
    }
};

namespace GFx {
namespace AS3 {

    namespace Abc {
        namespace Code {
            enum OpCode {};
        }
    }

    // Reasoned: the code being written, as a local-heap array of words.
    struct CodeBuffer {
        char pad00[8];
        ArrayDataLH<UPInt, AllocatorLH_POD<UPInt, 338>, ArrayDefaultPolicy> Code;  // 08
    };

    // src: PC_PDB_2019 (class and member names).  Reasoned layout.
    class Tracer {
    private:
        void PushNewOpCode(Abc::Code::OpCode op);
        void CalcOpStackSize(Abc::Code::OpCode op, UPInt arg1, UPInt arg2);

        char pad00[0x28];
        CodeBuffer* pCode;                                                                   // 28
        char pad30[0x88 - 0x30];
        ArrayDataDH<UPInt, AllocatorDH_POD<UPInt, 328>, ArrayDefaultPolicy> OrigOpcodePos;  // 88
    };

}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform

using namespace Scaleform::GFx::AS3;

// src: PC_PDB_2019 0x1420c2b00
void Tracer::PushNewOpCode(Abc::Code::OpCode opcode)
{
    CalcOpStackSize(opcode, 0, 0);
    OrigOpcodePos.PushBack(pCode->Code.GetSize());
    pCode->Code.PushBack(opcode);
}
}   // namespace ns_Scaleform_GFx_AS3_Tracer_PushNewOpCode_AS3_All

// @f4 0x1420c2bf0  Scaleform/gfx/as3/as3_tracer.cpp:9251
namespace ns_Scaleform_GFx_AS3_Tracer_PushNewOpCode_uint64_AS3_All {
// src: PC_PDB_2019 0x1420c2bf0 (function name, class names)
// src: PDB 1.10.155 (member names, layouts, template arguments, base classes)
namespace Scaleform
{
    // src: PDB 1.10.155 (member)
    struct ArrayDefaultPolicy
    {
        unsigned __int64 GetCapacity() const { return Capacity; }

        unsigned __int64 Capacity;
    };

    template <class T, int Id>
    struct AllocatorDH_POD
    {
    };

    template <class T, int Id>
    struct AllocatorLH_POD
    {
    };

    // src: PDB 1.10.155 (members, Reserve, ResizeNoConstruct)
    template <class T, class Allocation, class Sizing>
    struct ArrayDataBase
    {
        void Reserve(const void* heapAddr, unsigned __int64 newCapacity);

        void ResizeNoConstruct(const void* heapAddr, unsigned __int64 newSize)
        {
            if (newSize < Size)
            {
                if (newSize < (Policy.GetCapacity() >> 1))
                {
                    Reserve(heapAddr, newSize);
                }
            }
            else if (newSize > Policy.GetCapacity())
            {
                Reserve(heapAddr, newSize + (newSize >> 2));
            }
            Size = newSize;
        }

        T* Data;
        unsigned __int64 Size;
        Sizing Policy;
    };

    // src: PDB 1.10.155 (base, PushBack)
    template <class T, class Allocation, class Sizing>
    struct ArrayData : public ArrayDataBase<T, Allocation, Sizing>
    {
        void PushBack(const T& value)
        {
            this->ResizeNoConstruct(this, this->Size + 1);
            this->Data[this->Size - 1] = value;
        }
    };

    // src: PDB 1.10.155 (base, member, PushBack)
    template <class T, class Allocation, class Sizing>
    struct ArrayDataDH : public ArrayDataBase<T, Allocation, Sizing>
    {
        void PushBack(const T& value)
        {
            this->ResizeNoConstruct(pHeap, this->Size + 1);
            this->Data[this->Size - 1] = value;
        }

        void* pHeap;
    };

    template <class Storage> class ArrayBase;

    // src: PDB 1.10.155 (member, GetSize, PushBack)
    template <class T, class Allocation, class Sizing>
    class ArrayBase<ArrayData<T, Allocation, Sizing> >
    {
    public:
        unsigned __int64 GetSize() const { return Data.Size; }
        void PushBack(const T& value) { Data.PushBack(value); }

        ArrayData<T, Allocation, Sizing> Data;
    };

    // src: PDB 1.10.155 (member, GetSize, PushBack)
    template <class T, class Allocation, class Sizing>
    class ArrayBase<ArrayDataDH<T, Allocation, Sizing> >
    {
    public:
        unsigned __int64 GetSize() const { return Data.Size; }
        void PushBack(const T& value) { Data.PushBack(value); }

        ArrayDataDH<T, Allocation, Sizing> Data;
    };

    template <class T, int Id, class Sizing>
    class ArrayDH_POD : public ArrayBase<ArrayDataDH<T, AllocatorDH_POD<T, Id>, Sizing> >
    {
    };

    template <class T, int Id, class Sizing>
    class ArrayLH_POD : public ArrayBase<ArrayData<T, AllocatorLH_POD<T, Id>, Sizing> >
    {
    };

    namespace GFx
    {
        namespace AS3
        {
            namespace Abc
            {
                // src: PDB 1.10.155 (enum type)
                class Code
                {
                public:
                    enum OpCode
                    {
                    };
                };
            }

            // src: PDB 1.10.155 (members up to OpCode)
            struct MethodInfo
            {
                unsigned __int64 MaxOpStackSize;
                ArrayLH_POD<unsigned __int64, 338, ArrayDefaultPolicy> OpCode;
            };

            // src: PDB 1.10.155 (members up to NewOpcodePos, CalcOpStackSize, PushNewOpCode)
            class Tracer
            {
            private:
                void CalcOpStackSize(Abc::Code::OpCode code, unsigned __int64 first, unsigned __int64 second);
                void PushNewOpCode(Abc::Code::OpCode code, unsigned __int64 first, unsigned __int64 second);

                uint8_t unknown000[0x28];
                MethodInfo& MI;
                uint8_t unknown030[0x58];
                ArrayDH_POD<unsigned __int64, 328, ArrayDefaultPolicy> NewOpcodePos;
            };

            void Tracer::PushNewOpCode(Abc::Code::OpCode opcode, unsigned __int64 arg1, unsigned __int64 arg2)
            {
                // the stack depth first, then the new position and the three words
                CalcOpStackSize(opcode, arg1, arg2);

                NewOpcodePos.PushBack(MI.OpCode.GetSize());
                MI.OpCode.PushBack(opcode);
                MI.OpCode.PushBack(arg1);
                MI.OpCode.PushBack(arg2);
            }
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Tracer_PushNewOpCode_uint64_AS3_All

// @f4 0x1420c2d80  Scaleform/gfx/as3/as3_tracer.cpp:9192
namespace ns_Scaleform_GFx_AS3_Tracer_PushNewOpCode_uint64_AS3_All_2 {
namespace Scaleform {

typedef unsigned __int64 UPInt;

// src: PC_PDB_2019 (class names)
struct ArrayDefaultPolicy {
    UPInt GetCapacity() const { return Capacity; }

    UPInt Capacity;
};

template <class T, int SID>
struct AllocatorDH_POD {
};

template <class T, int SID>
struct AllocatorLH_POD {
};

// src: Scaleform SDK (class shape)
template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase {
    void Reserve(const void* pheapAddr, UPInt newCapacity);

    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
    {
        UPInt oldSize = Size;
        if (newSize < oldSize) {
            if (newSize < (Policy.GetCapacity() >> 1))
                Reserve(pheapAddr, newSize);
        } else if (newSize > Policy.GetCapacity()) {
            Reserve(pheapAddr, newSize + (newSize >> 2));
        }
        Size = newSize;
    }

    T* Data;            // 00
    UPInt Size;         // 08
    SizePolicy Policy;  // 10
};

// The dynamic-heap array keeps its heap address.
template <class T, class Allocator, class SizePolicy>
struct ArrayDataDH : public ArrayDataBase<T, Allocator, SizePolicy> {
    void PushBack(const T& val)
    {
        this->ResizeNoConstruct(pHeap, this->Size + 1);
        this->Data[this->Size - 1] = val;
    }

    const void* pHeap;  // 18
};

// The local-heap array allocates from the heap that holds it.
template <class T, class Allocator, class SizePolicy>
struct ArrayDataLH : public ArrayDataBase<T, Allocator, SizePolicy> {
    UPInt GetSize() const { return this->Size; }

    void PushBack(const T& val)
    {
        this->ResizeNoConstruct(this, this->Size + 1);
        this->Data[this->Size - 1] = val;
    }
};

namespace GFx {
namespace AS3 {

    namespace Abc {
        namespace Code {
            enum OpCode {};
        }
    }

    // Reasoned: the code being written, as a local-heap array of words.
    struct CodeBuffer {
        char pad00[8];
        ArrayDataLH<UPInt, AllocatorLH_POD<UPInt, 338>, ArrayDefaultPolicy> Code;  // 08
    };

    // src: PC_PDB_2019 (class and member names).  Reasoned layout.
    class Tracer {
    private:
        void PushNewOpCode(Abc::Code::OpCode opcode, UPInt arg1);
        void CalcOpStackSize(Abc::Code::OpCode op, UPInt arg1, UPInt arg2);

        char pad00[0x28];
        CodeBuffer* pCode;                                                                   // 28
        char pad30[0x88 - 0x30];
        ArrayDataDH<UPInt, AllocatorDH_POD<UPInt, 328>, ArrayDefaultPolicy> OrigOpcodePos;  // 88
    };

}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform

using namespace Scaleform::GFx::AS3;

// src: PC_PDB_2019 0x1420c2d80
void Tracer::PushNewOpCode(Abc::Code::OpCode opcode, Scaleform::UPInt arg1)
{
    CalcOpStackSize(opcode, arg1, 0);
    OrigOpcodePos.PushBack(pCode->Code.GetSize());
    pCode->Code.PushBack(opcode);
    pCode->Code.PushBack(arg1);
}
}   // namespace ns_Scaleform_GFx_AS3_Tracer_PushNewOpCode_uint64_AS3_All_2

// @f4 0x1420c2ec0  Scaleform/gfx/as3/as3_tracer.cpp:9337
namespace ns_Scaleform_GFx_AS3_Tracer_PushNewOpCodeArg0 {
// src: PC_PDB_2019 0x1420c2ec0

namespace Scaleform {

struct ArrayDefaultPolicy {
    unsigned __int64 Capacity;
};

template<class T, int SID>
struct AllocatorLH_POD {
};

template<class T, class Allocator, class SizePolicy>
struct ArrayDataBase {
    typedef T ValueType;

    void Reserve(const void* pheapAddr, unsigned __int64 newCapacity);

    void ResizeNoConstruct(const void* pheapAddr, unsigned __int64 newSize) {
        unsigned __int64 oldSize = Size;
        if (newSize < oldSize) {
            if (newSize < (Policy.Capacity >> 1)) {
                Reserve(pheapAddr, newSize);
            }
        } else if (newSize > Policy.Capacity) {
            Reserve(pheapAddr, newSize + (newSize >> 2));
        }
        Size = newSize;
    }

    ValueType* Data;
    unsigned __int64 Size;
    SizePolicy Policy;
};

template<class T, class Allocator, class SizePolicy>
struct ArrayData : public ArrayDataBase<T, Allocator, SizePolicy> {
    typedef T ValueType;
    typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;

    void PushBack(const ValueType& val) {
        BaseType::ResizeNoConstruct(this, this->Size + 1);
        this->Data[this->Size - 1] = val;
    }
};

class MemoryHeap;

namespace GFx {
namespace AS3 {

class FlashUI {
    void* pad[2];
};

class CallFrame;

struct MethodInfo {
    void* pMethodInfo;
    ArrayData<unsigned __int64, AllocatorLH_POD<unsigned __int64, 338>, ArrayDefaultPolicy> OpCode;
};

class Tracer : public FlashUI {
private:
    void PushNewOpCodeArg0(unsigned __int64 arg);

public:
    bool Done;
    MemoryHeap* Heap;
    const CallFrame& CF;
    MethodInfo& MI;
};

void Tracer::PushNewOpCodeArg0(unsigned __int64 arg)
{
    MI.OpCode.PushBack(arg);
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_Tracer_PushNewOpCodeArg0

// @f4 0x1420c2f30  Scaleform/gfx/as3/as3_tracer.cpp:9348
namespace ns_Scaleform_GFx_AS3_Tracer_PushNewOpCodeArgNumber0 {
// src: PC_PDB_2019 0x1420c2f30

namespace Scaleform {

struct ArrayDefaultPolicy {
    unsigned __int64 Capacity;
};

template<class T, int SID>
struct AllocatorLH_POD {
};

template<class T, class Allocator, class SizePolicy>
struct ArrayDataBase {
    typedef T ValueType;

    void Reserve(const void* pheapAddr, unsigned __int64 newCapacity);

    void ResizeNoConstruct(const void* pheapAddr, unsigned __int64 newSize) {
        unsigned __int64 oldSize = Size;
        if (newSize < oldSize) {
            if (newSize < (Policy.Capacity >> 1)) {
                Reserve(pheapAddr, newSize);
            }
        } else if (newSize > Policy.Capacity) {
            Reserve(pheapAddr, newSize + (newSize >> 2));
        }
        Size = newSize;
    }

    ValueType* Data;
    unsigned __int64 Size;
    SizePolicy Policy;
};

template<class T, class Allocator, class SizePolicy>
struct ArrayData : public ArrayDataBase<T, Allocator, SizePolicy> {
    typedef T ValueType;
    typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;

    void PushBack(const ValueType& val) {
        BaseType::ResizeNoConstruct(this, this->Size + 1);
        this->Data[this->Size - 1] = val;
    }
};

class MemoryHeap;

namespace GFx {
namespace AS3 {

class FlashUI {
    void* pad[2];
};

class CallFrame;

struct MethodInfo {
    void* pMethodInfo;
    ArrayData<unsigned __int64, AllocatorLH_POD<unsigned __int64, 338>, ArrayDefaultPolicy> OpCode;
};

class Tracer : public FlashUI {
private:
    void PushNewOpCodeArgNumber0(double arg);

public:
    bool Done;
    MemoryHeap* Heap;
    const CallFrame& CF;
    MethodInfo& MI;
};

void Tracer::PushNewOpCodeArgNumber0(double arg)
{
    union {
        double d;
        unsigned __int64 u;
    } u;
    u.d = arg;
    MI.OpCode.PushBack(u.u);
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_Tracer_PushNewOpCodeArgNumber0

// @f4 0x1420c2fa0  Scaleform/gfx/as3/as3_tracer.cpp:9208
namespace ns_Scaleform_GFx_AS3_Tracer_PushNewOpCodeNumber {
// src: PC_PDB_2019 0x1420c2fa0 (function name, class names)
// src: PDB 1.10.155 (member, parameter and local names, layouts, template arguments, base classes)
namespace Scaleform
{
    // src: PDB 1.10.155 (member)
    struct ArrayDefaultPolicy
    {
        unsigned __int64 GetCapacity() const { return Capacity; }

        unsigned __int64 Capacity;
    };

    template <class Item, int Id>
    struct AllocatorDH_POD
    {
    };

    template <class Item, int Id>
    struct AllocatorLH_POD
    {
    };

    // src: PDB 1.10.155 (members, Reserve, ResizeNoConstruct)
    template <class Item, class Heap, class Growth>
    struct ArrayDataBase
    {
        void Reserve(const void* heapAddr, unsigned __int64 newCapacity);

        void ResizeNoConstruct(const void* heapAddr, unsigned __int64 newSize)
        {
            if (newSize < Size)
            {
                if (newSize < (Policy.GetCapacity() >> 1))
                {
                    Reserve(heapAddr, newSize);
                }
            }
            else if (newSize > Policy.GetCapacity())
            {
                Reserve(heapAddr, newSize + (newSize >> 2));
            }
            Size = newSize;
        }

        Item* Data;
        unsigned __int64 Size;
        Growth Policy;
    };

    // src: PDB 1.10.155 (base, PushBack)
    template <class Item, class Heap, class Growth>
    struct ArrayData : public ArrayDataBase<Item, Heap, Growth>
    {
        void PushBack(const Item& value)
        {
            this->ResizeNoConstruct(this, this->Size + 1);
            this->Data[this->Size - 1] = value;
        }
    };

    // src: PDB 1.10.155 (base, member, PushBack)
    template <class Item, class Heap, class Growth>
    struct ArrayDataDH : public ArrayDataBase<Item, Heap, Growth>
    {
        void PushBack(const Item& value)
        {
            this->ResizeNoConstruct(pHeap, this->Size + 1);
            this->Data[this->Size - 1] = value;
        }

        void* pHeap;
    };

    template <class Storage> class ArrayBase;

    // src: PDB 1.10.155 (member, GetSize, PushBack)
    template <class Item, class Heap, class Growth>
    class ArrayBase<ArrayData<Item, Heap, Growth> >
    {
    public:
        unsigned __int64 GetSize() const { return Data.Size; }
        void PushBack(const Item& value) { Data.PushBack(value); }

        ArrayData<Item, Heap, Growth> Data;
    };

    // src: PDB 1.10.155 (member, GetSize, PushBack)
    template <class Item, class Heap, class Growth>
    class ArrayBase<ArrayDataDH<Item, Heap, Growth> >
    {
    public:
        unsigned __int64 GetSize() const { return Data.Size; }
        void PushBack(const Item& value) { Data.PushBack(value); }

        ArrayDataDH<Item, Heap, Growth> Data;
    };

    template <class Item, int Id, class Growth>
    class ArrayDH_POD : public ArrayBase<ArrayDataDH<Item, AllocatorDH_POD<Item, Id>, Growth> >
    {
    };

    template <class Item, int Id, class Growth>
    class ArrayLH_POD : public ArrayBase<ArrayData<Item, AllocatorLH_POD<Item, Id>, Growth> >
    {
    };

    namespace GFx
    {
        namespace AS3
        {
            namespace Abc
            {
                // src: PDB 1.10.155 (enum type)
                class Code
                {
                public:
                    enum OpCode
                    {
                    };
                };
            }

            // src: PDB 1.10.155 (members up to OpCode)
            struct MethodInfo
            {
                unsigned __int64 MaxOpStackSize;
                ArrayLH_POD<unsigned __int64, 338, ArrayDefaultPolicy> OpCode;
            };

            // src: PDB 1.10.155 (members up to NewOpcodePos, CalcOpStackSize, PushNewOpCodeNumber)
            class Tracer
            {
            private:
                void CalcOpStackSize(Abc::Code::OpCode code, unsigned __int64 first, unsigned __int64 second);
                void PushNewOpCodeNumber(Abc::Code::OpCode opcode, double arg1);

                uint8_t unknown000[0x28];
                MethodInfo& MI;
                uint8_t unknown030[0x58];
                ArrayDH_POD<unsigned __int64, 328, ArrayDefaultPolicy> NewOpcodePos;
            };

            void Tracer::PushNewOpCodeNumber(Abc::Code::OpCode opcode, double arg1)
            {
                // the stack depth needs no argument here
                CalcOpStackSize(opcode, 0, 0);

                NewOpcodePos.PushBack(MI.OpCode.GetSize());
                MI.OpCode.PushBack(opcode);

                // a code word is as wide as a double: store the number's bits as one word
                union
                {
                    unsigned __int64 bits;
                    double number;
                    uint8_t unknown000[0x8];
                } u;

                u.number = arg1;
                MI.OpCode.PushBack(u.bits);
            }
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Tracer_PushNewOpCodeNumber

// @f4 0x1420c31f0  Scaleform/gfx/as3/as3_tracer.h:365
namespace ns_Scaleform_GFx_AS3_TR_State_PushOp_AS3_All {
// src: PC_PDB_2019 0x1420c31f0

namespace Scaleform
{
    namespace GFx
    {
        namespace AS3
        {
            class Value
            {
            public:
                unsigned char m_bytes[32];
            };
        }
    }

    struct ArrayDefaultPolicy
    {
    };

    template <class T, int kStaticCount>
    struct AllocatorDH
    {
    };

    template <class T>
    class ConstructorMov
    {
    public:
        static void Construct(void* apAddress, T const& aValue);
    };

    template <class T, class Allocator, class Policy>
    class ArrayDataBase
    {
    public:
        void ResizeNoConstruct(void const* apData, unsigned long long auiSize);

        T* m_pData;
        unsigned long long m_uiSize;
        unsigned char m_pad0[8];
        void* m_pStaticData;
    };

    template <class T, int kStaticCount, class Policy>
    class ArrayDH : public ArrayDataBase<T, AllocatorDH<T, kStaticCount>, Policy>
    {
    };

    namespace GFx
    {
        namespace AS3
        {
            namespace TR
            {
                class State
                {
                public:
                    void PushOp(Value const& v);

                    unsigned char m_pad0[0x38];
                    ArrayDH<Value, 2, ArrayDefaultPolicy> OpStack;
                };
            }
        }
    }
}

void Scaleform::GFx::AS3::TR::State::PushOp(Scaleform::GFx::AS3::Value const& v)
{
    Scaleform::ArrayDH<Scaleform::GFx::AS3::Value, 2, Scaleform::ArrayDefaultPolicy>& stack = OpStack;

    stack.ResizeNoConstruct(stack.m_pStaticData, stack.m_uiSize + 1);

    Scaleform::ConstructorMov<Scaleform::GFx::AS3::Value>::Construct(&stack.m_pData[stack.m_uiSize - 1], v);
}
}   // namespace ns_Scaleform_GFx_AS3_TR_State_PushOp_AS3_All

// @f4 0x1420c3240  Scaleform/gfx/as3/as3_tracer.h:396
namespace ns_Scaleform_GFx_AS3_TR_State_PushScope {
namespace Scaleform {

template<class T, int N> struct AllocatorDH {};
struct ArrayDefaultPolicy { uint64_t Capacity; };

namespace GFx { namespace AS3 {
class Value { public: char pad[32]; };
} }

template<class T> struct ConstructorMov
{
    static void Construct(void* p, const T& source);
};

template<class T, class A, class P>
struct ArrayDataBase
{
    void ResizeNoConstruct(const void* pheapAddr, uint64_t newSize);
    T* Data;
    uint64_t Size;
    P Policy;
};

template<class T, int N, class P>
struct ArrayDH : ArrayDataBase<T, AllocatorDH<T, N>, P>
{
    void* pHeap;
    void PushBack(const T& val)
    {
        this->ResizeNoConstruct(pHeap, this->Size + 1);
        ConstructorMov<T>::Construct(&this->Data[this->Size - 1], val);
    }
};

namespace GFx { namespace AS3 { namespace TR {

class State
{
public:
    void PushScope(const Value& v);

    void* pTracer;
    uint64_t BCP;
    uint64_t OpcodeCP;
    ArrayDH<Value, 2, ArrayDefaultPolicy> Registers;
    ArrayDH<Value, 2, ArrayDefaultPolicy> OpStack;
    ArrayDH<Value, 2, ArrayDefaultPolicy> ScopeStack;
};

// src: PC_PDB_2019 0x1420c3240
void State::PushScope(const Value& v)
{
    ScopeStack.PushBack(v);
}

} } }
}
}   // namespace ns_Scaleform_GFx_AS3_TR_State_PushScope

// @f4 0x1420c34e0  Scaleform/gfx/as3/as3_avmstage.cpp:100
namespace ns_Scaleform_GFx_AS3_FrameCounter_QueueFrameActions {
// src: PC_PDB_2019 0x1420c34e0 (function name, class names)
// src: PDB 1.10.155 (members, helper names, layouts, base classes, enum values, virtual slots)
namespace Scaleform
{
    namespace GFx
    {
        // src: PDB 1.10.155 (IdCode values)
        class EventId
        {
        public:
            enum IdCode
            {
                Event_FrameConstructed = 0x1000015,
                Event_ExitFrame = 0x1000016
            };
        };

        // src: PDB 1.10.155 (member, GetPtr)
        template <class T>
        class Ptr
        {
        public:
            T* GetPtr() const { return pObject; }

            T* pObject;
        };

        class MovieImpl;
        class DisplayObjContainer;

        // src: PDB 1.10.155 (member, GetMovieImpl)
        class ASMovieRootBase
        {
        public:
            MovieImpl* GetMovieImpl() const { return pMovieImpl; }

            uint8_t unknown000[0x10];
            MovieImpl* pMovieImpl;
        };

        // src: PDB 1.10.155 (member)
        class Movie
        {
        public:
            uint8_t unknown000[0x18];
            Ptr<ASMovieRootBase> pASMovieRoot;
        };

        // src: PDB 1.10.155 (base, member, IsOptAdvanceListInvalid)
        class MovieImpl : public Movie
        {
        public:
            // bit 19 of the flags marks the optimized advance list as stale
            bool IsOptAdvanceListInvalid() const { return (Flags & 0x80000) != 0; }

            uint8_t unknown020[0x2f60];
            unsigned long Flags;
        };

        class AvmDisplayObjBase
        {
        public:
            virtual ~AvmDisplayObjBase();
        };

        class Sprite;

        // src: PDB 1.10.155 (members, GetMovieImpl, GetAvmObjImpl, IsSprite, CharToSprite_Unsafe)
        class DisplayObjectBase
        {
        public:
            virtual ~DisplayObjectBase();

            MovieImpl* GetMovieImpl() const { return pASRoot->GetMovieImpl(); }

            // the AVM object sits AvmObjOffset 32-bit words after the display object
            AvmDisplayObjBase* GetAvmObjImpl() { return reinterpret_cast<AvmDisplayObjBase*>(reinterpret_cast<unsigned int*>(this) + AvmObjOffset); }

            bool IsSprite() const { return (Flags & 0x400) != 0; }
            Sprite* CharToSprite_Unsafe();

            uint8_t unknown008[0x18];
            ASMovieRootBase* pASRoot;
            uint8_t unknown028[0x42];
            unsigned short Flags;
            uint8_t unknown06c[0x1];
            unsigned char AvmObjOffset;
            uint8_t unknown06e[0x2];
        };

        // src: PDB 1.10.155 (base, layout)
        class DisplayObject : public DisplayObjectBase
        {
        public:
            uint8_t unknown070[0x20];
        };

        // src: PDB 1.10.155 (base, members)
        class InteractiveObject : public DisplayObject
        {
        public:
            InteractiveObject* pPlayNext;
            InteractiveObject* pPlayPrev;
            InteractiveObject* pPlayNextOpt;
            InteractiveObject* pPlayPrevOpt;
            uint8_t unknown0b0[0x28];
        };

        // src: PDB 1.10.155 (base, slot GetCurrentFrame, IsInPlayList, AddToOptimizedPlayList)
        class Sprite : public InteractiveObject
        {
        public:
            virtual void unknownVirtual008();
            virtual void unknownVirtual010();
            virtual void unknownVirtual018();
            virtual void unknownVirtual020();
            virtual void unknownVirtual028();
            virtual void unknownVirtual030();
            virtual void unknownVirtual038();
            virtual void unknownVirtual040();
            virtual void unknownVirtual048();
            virtual void unknownVirtual050();
            virtual void unknownVirtual058();
            virtual void unknownVirtual060();
            virtual void unknownVirtual068();
            virtual void unknownVirtual070();
            virtual void unknownVirtual078();
            virtual void unknownVirtual080();
            virtual void unknownVirtual088();
            virtual void unknownVirtual090();
            virtual void unknownVirtual098();
            virtual void unknownVirtual0a0();
            virtual void unknownVirtual0a8();
            virtual void unknownVirtual0b0();
            virtual void unknownVirtual0b8();
            virtual void unknownVirtual0c0();
            virtual void unknownVirtual0c8();
            virtual void unknownVirtual0d0();
            virtual void unknownVirtual0d8();
            virtual void unknownVirtual0e0();
            virtual void unknownVirtual0e8();
            virtual void unknownVirtual0f0();
            virtual void unknownVirtual0f8();
            virtual void unknownVirtual100();
            virtual void unknownVirtual108();
            virtual void unknownVirtual110();
            virtual void unknownVirtual118();
            virtual void unknownVirtual120();
            virtual void unknownVirtual128();
            virtual void unknownVirtual130();
            virtual void unknownVirtual138();
            virtual void unknownVirtual140();
            virtual void unknownVirtual148();
            virtual void unknownVirtual150();
            virtual void unknownVirtual158();
            virtual void unknownVirtual160();
            virtual void unknownVirtual168();
            virtual void unknownVirtual170();
            virtual void unknownVirtual178();
            virtual void unknownVirtual180();
            virtual void unknownVirtual188();
            virtual void unknownVirtual190();
            virtual void unknownVirtual198();
            virtual void unknownVirtual1a0();
            virtual void unknownVirtual1a8();
            virtual void unknownVirtual1b0();
            virtual void unknownVirtual1b8();
            virtual void unknownVirtual1c0();
            virtual void unknownVirtual1c8();
            virtual void unknownVirtual1d0();
            virtual void unknownVirtual1d8();
            virtual void unknownVirtual1e0();
            virtual void unknownVirtual1e8();
            virtual void unknownVirtual1f0();
            virtual void unknownVirtual1f8();
            virtual void unknownVirtual200();
            virtual void unknownVirtual208();
            virtual void unknownVirtual210();
            virtual void unknownVirtual218();
            virtual void unknownVirtual220();
            virtual void unknownVirtual228();
            virtual void unknownVirtual230();
            virtual void unknownVirtual238();
            virtual void unknownVirtual240();
            virtual void unknownVirtual248();
            virtual void unknownVirtual250();
            virtual void unknownVirtual258();
            virtual void unknownVirtual260();
            virtual void unknownVirtual268();
            virtual void unknownVirtual270();
            virtual void unknownVirtual278();
            virtual void unknownVirtual280();
            virtual void unknownVirtual288();
            virtual void unknownVirtual290();
            virtual void unknownVirtual298();
            virtual void unknownVirtual2a0();
            virtual void unknownVirtual2a8();
            virtual void unknownVirtual2b0();
            virtual void unknownVirtual2b8();
            virtual void unknownVirtual2c0();
            virtual void unknownVirtual2c8();
            virtual void unknownVirtual2d0();
            virtual void unknownVirtual2d8();
            virtual void unknownVirtual2e0();
            virtual void unknownVirtual2e8();
            virtual void unknownVirtual2f0();
            virtual void unknownVirtual2f8();
            virtual void unknownVirtual300();
            virtual void unknownVirtual308();
            virtual void unknownVirtual310();
            virtual void unknownVirtual318();
            virtual void unknownVirtual320();
            virtual void unknownVirtual328();
            virtual void unknownVirtual330();
            virtual void unknownVirtual338();
            virtual void unknownVirtual340();
            virtual void unknownVirtual348();
            virtual void unknownVirtual350();
            virtual unsigned int GetCurrentFrame() const;

            bool IsInPlayList() const;
            void AddToOptimizedPlayList();
        };

        inline Sprite* DisplayObjectBase::CharToSprite_Unsafe()
        {
            return static_cast<Sprite*>(this);
        }

        namespace AS3
        {
            // src: PDB 1.10.155 (QueueEvents)
            class EventChains
            {
            public:
                void QueueEvents(EventId::IdCode id);
            };

            // src: PDB 1.10.155 (base, member, QueueEventChain)
            class MovieRoot : public ASMovieRootBase
            {
            public:
                void QueueEventChain(EventId::IdCode id) { mEventChains.QueueEvents(id); }

                uint8_t unknown018[0x138];
                EventChains mEventChains;
            };

            // src: PDB 1.10.155 (ToAS3Root); forced inline, as the library declares it
            __forceinline MovieRoot* ToAS3Root(MovieImpl* movie)
            {
                return static_cast<MovieRoot*>(movie->pASMovieRoot.GetPtr());
            }

            // src: PDB 1.10.155 (base, members, SetFirstFrameCalledFlag)
            class AvmDisplayObj : public AvmDisplayObjBase
            {
            public:
                void SetFirstFrameCalledFlag(bool set = true)
                {
                    if (set)
                    {
                        Flags |= 2;
                    }
                    else
                    {
                        Flags &= ~2;
                    }
                }

                uint8_t unknown008[0x10];
                DisplayObject* pDispObj;
                uint8_t unknown020[0x10];
                unsigned char Flags;
                uint8_t unknown031[0x7];
            };

            // src: PDB 1.10.155 (base, layout)
            class AvmInteractiveObj : public AvmDisplayObj
            {
            public:
                uint8_t unknown038[0x10];
            };

            // src: PDB 1.10.155 (base, layout)
            class AvmDisplayObjContainer : public AvmInteractiveObj
            {
            public:
                uint8_t unknown048[0x8];
            };

            // src: PDB 1.10.155 (base, member, GetSprite, GetCurrentSprite, IsNeedExecuteFrameFlagSet, SetNeedExecuteFrameFlag, QueueFrameScript)
            class AvmSprite : public AvmDisplayObjContainer
            {
            public:
                Sprite* GetSprite() const { return static_cast<Sprite*>(pDispObj); }
                unsigned int GetCurrentSprite() const { return GetSprite()->GetCurrentFrame(); }
                bool IsNeedExecuteFrameFlagSet() const { return (Flags & 2) != 0; }

                // setting the flag also puts a listed sprite on the optimized play list
                void SetNeedExecuteFrameFlag(bool set = true)
                {
                    if (set)
                    {
                        Flags |= 2;
                        if (GetSprite()->IsInPlayList())
                        {
                            GetSprite()->AddToOptimizedPlayList();
                        }
                    }
                    else
                    {
                        Flags &= ~2;
                    }
                }

                void QueueFrameScript(unsigned int frame);

                uint8_t unknown050[0x18];
                unsigned char Flags;
            };

            // src: PDB 1.10.155 (ToAvmDisplayObj); forced inline, as the library declares it
            __forceinline AvmDisplayObj* ToAvmDisplayObj(DisplayObject* object)
            {
                if (!object)
                {
                    return 0;
                }
                return static_cast<AvmDisplayObj*>(object->GetAvmObjImpl());
            }

            // src: PDB 1.10.155 (ToAvmSprite); forced inline, as the library declares it
            __forceinline AvmSprite* ToAvmSprite(InteractiveObject* object)
            {
                return static_cast<AvmSprite*>(static_cast<AvmDisplayObj*>(object->GetAvmObjImpl()));
            }

            // src: PDB 1.10.155 (base, member, QueueFrameActions)
            class FrameCounter : public InteractiveObject
            {
            public:
                void QueueFrameActions();

                Ptr<DisplayObjContainer> pRoot;
            };

            void FrameCounter::QueueFrameActions()
            {
                MovieRoot* root = ToAS3Root(GetMovieImpl());
                root->QueueEventChain(EventId::Event_FrameConstructed);

                // walk the play list backwards from the stage; which list depends on whether the optimized one is valid
                if (GetMovieImpl()->IsOptAdvanceListInvalid())
                {
                    for (InteractiveObject* object = pPlayPrev; object; object = object->pPlayPrev)
                    {
                        ToAvmDisplayObj(object)->SetFirstFrameCalledFlag();
                        if (object->IsSprite())
                        {
                            AvmSprite* sprite = ToAvmSprite(object->CharToSprite_Unsafe());
                            if (sprite->IsNeedExecuteFrameFlagSet())
                            {
                                sprite->QueueFrameScript(sprite->GetCurrentSprite());
                                sprite->SetNeedExecuteFrameFlag(false);
                            }
                        }
                    }
                }
                else
                {
                    for (InteractiveObject* object = pPlayPrevOpt; object; object = object->pPlayPrevOpt)
                    {
                        ToAvmDisplayObj(object)->SetFirstFrameCalledFlag();
                        if (object->IsSprite())
                        {
                            AvmSprite* sprite = ToAvmSprite(object->CharToSprite_Unsafe());
                            if (sprite->IsNeedExecuteFrameFlagSet())
                            {
                                sprite->QueueFrameScript(sprite->GetCurrentSprite());
                                sprite->SetNeedExecuteFrameFlag(false);
                            }
                        }
                    }
                }

                root->QueueEventChain(EventId::Event_ExitFrame);
            }
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_FrameCounter_QueueFrameActions

// @f4 0x1420c3600  Scaleform/gfx/as3/as3_movieroot.cpp:1245
namespace ns_Scaleform_GFx_AS3_MovieRoot_QueueFrameActions {
struct MovieRoot;
struct Object2;

struct MovieRoot
{
    uint8_t pad0[0x158];
    Object2* m158; // +0x158
    void QueueFrameActions();
};

struct Object2
{
    uint8_t pad0[0x118];
    void* m118; // +0x118
};

void Scaleform_GFx_AS3_FrameCounter_QueueFrameActions(void*);

void MovieRoot::QueueFrameActions()
{
    Scaleform_GFx_AS3_FrameCounter_QueueFrameActions(m158->m118);
}
}   // namespace ns_Scaleform_GFx_AS3_MovieRoot_QueueFrameActions

// @f4 0x1420c3620  Scaleform/gfx/as3/as3_avmstage.cpp:354
namespace ns_Scaleform_GFx_AS3_Stage_QueueFrameActions {
struct Stage;

struct Stage
{
    uint8_t pad0[0x118];
    void* FrameCounterObj; // +0x118
    void QueueFrameActions();
};

void Scaleform_GFx_AS3_FrameCounter_QueueFrameActions(void*);

void Stage::QueueFrameActions()
{
    Scaleform_GFx_AS3_FrameCounter_QueueFrameActions(FrameCounterObj);
}
}   // namespace ns_Scaleform_GFx_AS3_Stage_QueueFrameActions

// @f4 0x1420c37b0  Scaleform/gfx/as3/abc/AS3_Abc.h:1794
namespace ns_Scaleform_GFx_AS3_Abc_Read_long {
namespace Scaleform
{
namespace GFx
{
namespace AS3
{
namespace Abc
{
// Variable-length 30-bit reader (no name in the shared symbol map).
int Scaleform_GFx_AS3_Abc_ReadU30_unsigned_char(const unsigned char*& ptr);

bool Read(const unsigned char*& ptr, unsigned long& v);
}
}
}
}

// src: PC_PDB_2019 0x1420c37b0
bool Scaleform::GFx::AS3::Abc::Read(const unsigned char*& ptr, unsigned long& v)
{
    v = Scaleform_GFx_AS3_Abc_ReadU30_unsigned_char(ptr);
    return true;
}
}   // namespace ns_Scaleform_GFx_AS3_Abc_Read_long

// @f4 0x1420c37d0  Scaleform/gfx/as3/abc/AS3_Abc.h:1787
namespace ns_Scaleform_GFx_AS3_Abc_Read_ulong {
int Scaleform_GFx_AS3_Abc_ReadU30_unsigned_char(const unsigned char*& ptr);

bool Scaleform_GFx_AS3_Abc_Read_ulong(const unsigned char*& ptr, unsigned long& v)
{
    v = Scaleform_GFx_AS3_Abc_ReadU30_unsigned_char(ptr);
    return true;
}
}   // namespace ns_Scaleform_GFx_AS3_Abc_Read_ulong

// @f4 0x1420c37f0  Scaleform/gfx/as3/as3_socketbuffer.cpp:75
namespace ns_Scaleform_GFx_AS3_SocketBuffer_Read_File {
// src: PC_PDB_2019 0x1420c37f0
// Scaleform::GFx::AS3::SocketBuffer::Read(File&) (Scaleform/GFx/AS3/AS3_All.cpp): reads a length-prefixed block of bytes
// from the stream into the buffer, one byte at a time, then rewinds the buffer.

namespace Scaleform
{
    typedef unsigned __int64 UPInt;
    typedef unsigned char UByte;
    typedef unsigned int UInt32;
    typedef __int64 SInt64;

    // src: PC_PDB_2019 (AllocatorLH<T,SID>)
    template <class T, int SID>
    struct AllocatorLH
    {
    };

    // src: PC_PDB_2019 (ArrayConstPolicy<MinCapacity,Granularity,NeverShrink>)
    template <int MinCapacity, int Granularity, bool NeverShrink>
    struct ArrayConstPolicy
    {
        UPInt Capacity;
    };

    // src: PC_PDB_2019 (ArrayData)
    template <class T, class Allocator, class SizePolicy>
    struct ArrayData
    {
        void Resize(UPInt newSize);

        T*         Data;     // 00
        UPInt      Size;     // 08
        SizePolicy Policy;   // 10
    };

    // src: Scaleform (ArrayBase: the array interface over its ArrayData)
    template <class ArrayDataType>
    class ArrayBase
    {
    public:
        void Resize(UPInt newSize) { Data.Resize(newSize); }

        ArrayDataType Data;
    };

    // src: PC_PDB_2019 (ArrayLH<T,SID,SizePolicy>)
    template <class T, int SID, class SizePolicy>
    class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, SID>, SizePolicy> >
    {
    public:
        T& operator[](UPInt index) { return this->Data.Data[index]; }
    };

    // src: Scaleform (File: the abstract stream; vtable order checked against ??_7File@Scaleform@@6B@, SeekToBegin = slot 16)
    class File
    {
    public:
        virtual ~File();
        virtual const char* GetFilePath() = 0;
        virtual bool IsValid() = 0;
        virtual bool IsWritable() = 0;
        virtual int Tell() = 0;
        virtual SInt64 LTell() = 0;
        virtual int GetLength() = 0;
        virtual SInt64 LGetLength() = 0;
        virtual int GetErrorCode() = 0;
        virtual int Write(const UByte* pbufer, int numBytes) = 0;
        virtual int Read(UByte* pbufer, int numBytes) = 0;
        virtual int SkipBytes(int numBytes) = 0;
        virtual int BytesAvailable() = 0;
        virtual bool Flush() = 0;
        virtual int Seek(int offset, int origin) = 0;
        virtual SInt64 LSeek(SInt64 offset, int origin) = 0;
        virtual int SeekToBegin();

        UInt32 ReadUInt32() { UInt32 v = 0; Read((UByte*)&v, 4); return v; }
        UByte ReadUByte() { UByte v = 0; Read(&v, 1); return v; }

        volatile int RefCount;   // 08
    };

    namespace GFx { namespace AS3 {

    // src: PC_PDB_2019 (layout)
    class SocketBuffer : public File
    {
    public:
        void Read(File& str);

        ArrayLH<UByte, 327, ArrayConstPolicy<0, 4, true> > Data;   // 10
        int readPosition;                                         // 28
    };

    void SocketBuffer::Read(File& str)
    {
        UInt32 size = str.ReadUInt32();
        Data.Resize(size);
        for (UInt32 i = 0; i < size; ++i)
            Data[i] = str.ReadUByte();
        SeekToBegin();
    }

    }}
}
}   // namespace ns_Scaleform_GFx_AS3_SocketBuffer_Read_File

// @f4 0x1420c3890  Scaleform/gfx/as3/as3_socketbuffer.cpp:108
int Scaleform_GFx_AS3_SocketBuffer_Read(int64_t self,uint64_t pbufer,int numBytes)
{
  memcpy((void *)(pbufer), (const void *)((int64_t)*(int *)(self + 0x28) + *(int64_t *)(self + 0x10)), (size_t)((int64_t)numBytes));
  *(int *)(self + 0x28) = *(int *)(self + 0x28) + numBytes;
  return numBytes;
}

// @f4 0x1420c38d0  Scaleform/gfx/as3/as3_vmread.cpp:22
namespace ns_Scaleform_GFx_AS3_StackReader_Read {
namespace Scaleform
{
    typedef unsigned __int64 UPInt;
    typedef unsigned long UInt32;

    typedef __int64 SPInt;

    namespace Alg
    {
        template <class T>
        inline T Min(T a, T b) { return (a < b) ? a : b; }
    }

    class StringDataPtr
    {
    public:
        StringDataPtr(const char* pstr, UPInt sz) : pStr(pstr), Size(sz) {}

        const char* ToCStr() const { return pStr; }
        UPInt GetSize() const { return Size; }
        SPInt FindLastChar(char c, UPInt initialPos = ~UPInt(0)) const;
        StringDataPtr GetTrimLeft(UPInt size) const
        {
            const UPInt lsize = Alg::Min(Size, size);
            return StringDataPtr(pStr + lsize, Size - lsize);
        }

        const char* pStr;
        UPInt Size;
    };

    class MemoryHeap
    {
    public:
        virtual void vf00();
        virtual void vf08();
        virtual void vf10();
        virtual void vf18();
        virtual void vf20();
        virtual void vf28();
        virtual void vf30();
        virtual void vf38();
        virtual void vf40();
        virtual void vf48();
        virtual void vf50();
        virtual void vf58();
        virtual void Free(void* p);
    };
}

// Scaleform::Memory::pGlobalHeap
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform
{
    template <class T>
    class Pickable
    {
    public:
        explicit Pickable(T* p) : pV(p) {}
        enum AddRefType { AddRef };
        Pickable(T* p, AddRefType) : pV(p)
        {
            if (pV)
                pV->AddRef();
        }
        T* GetPtr() const { return pV; }

        T* pV;
    };

    namespace GFx
    {
        class ASStringManager;

        struct ASStringNode
        {
            void AddRef() { ++RefCount; }
            void Release()
            {
                if (--RefCount == 0)
                    ReleaseNode();
            }
            void ReleaseNode();

            const char* pData;
            ASStringManager* pManager;
            ASStringNode* pNextAlloc;
            unsigned int RefCount;
            unsigned int HashFlags;
            unsigned int Size;
        };

        class ASConstString
        {
        public:
            ASConstString(ASStringNode* pnode) : pNode(pnode) {}

            UPInt GetSize() const { return pNode->Size; }
            bool IsEmpty() const { return GetSize() == 0; }
            const char* ToCStr() const { return pNode->pData; }
            ASStringNode* SubstringNode(int start, int end) const;

            ASStringNode* pNode;
        };

        class ASString : public ASConstString
        {
        public:
            explicit ASString(ASStringNode* pnode) : ASConstString(pnode) { pNode->AddRef(); }
            ASString(const ASString& src) : ASConstString(src.pNode) { pNode->AddRef(); }
            ~ASString() { pNode->Release(); }

            ASString Substring(int start, int end) const { return ASString(SubstringNode(start, end)); }
        };

        class ASStringManager
        {
        public:
            ASStringNode* CreateConstStringNode(const char* pstr, UPInt length, UInt32 stringFlags);
            ASString CreateConstString(const char* pstr, UPInt length, UInt32 stringFlags = 0) { return ASString(CreateConstStringNode(pstr, length, stringFlags)); }
            ASString CreateConstString(const char* pstr) { return CreateConstString(pstr, strlen(pstr)); }
            ASStringNode* CreateStringNode(const char* pstr, UPInt length);
            ASString CreateString(const char* pstr, UPInt length) { return ASString(CreateStringNode(pstr, length)); }
        };

        namespace AS3
        {
            // GC ref-counted base: the count shares its dword with GC flag bits
            template <int Stat>
            class RefCountBaseGC
            {
            public:
                enum
                {
                    Mask_RefCount = 0x3FFFFF,
                    Mask_Flags = 0x70400000
                };

                void AddRef()
                {
                    ++RefCount;
                    RefCount &= ~Mask_Flags;
                }
                void Release()
                {
                    if ((RefCount & Mask_RefCount) != 0)
                    {
                        --RefCount;
                        ReleaseInternal();
                    }
                }

            private:
                void ReleaseInternal() const;

            public:
                void* unk00[4];
                unsigned RefCount;
            };

            // AS3 smart pointer: a set low bit marks a pointer that holds no reference
            template <class T>
            class SPtr
            {
            public:
                SPtr() : pObject(0) {}

                SPtr& operator=(const Pickable<T>& v) { return Pick(v.GetPtr()); }
                // SPtr<T>::SetPtr: the symbol map only names the identical-code-folded SPtr<GASRefCountBase> copy
                SPtr& Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_GASRefCountBase_SetPtr(T* p);
                SPtr& operator=(T* p) { return Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_GASRefCountBase_SetPtr(p); }
                SPtr& SetPtr(T* p);
                SPtr& Pick(T* p)
                {
                    if (p != pObject)
                    {
                        Release();
                        pObject = p;
                    }
                    return *this;
                }

            private:
                void Release()
                {
                    if (pObject)
                    {
                        if ((UPInt)pObject & 1)
                            pObject = (T*)((UPInt)pObject - 1);
                        else
                            pObject->Release();
                    }
                }

            public:
                T* pObject;
            };

            class GASRefCountBase : public RefCountBaseGC<328>
            {
            };

            class NamespaceSet : public GASRefCountBase
            {
            };

            namespace Instances
            {
                namespace fl
                {
                    class Namespace : public GASRefCountBase
                    {
                    };
                }
            }

            class Traits
            {
            public:
                // Traits flag bit 5 clear: an instance (not a class) traits
                bool IsInstanceTraits() const { return ((unsigned char)~(unsigned char)((unsigned __int64)Flags >> 5) & 1) != 0; }
                enum { Traits_QName = 12 };
                int GetTraitsType() const { return TraitsType; }

                void* unk00[14];
                __int64 Flags;
                int TraitsType;
            };

            // stand-in: only the traits pointer is reached here
            class Object
            {
            public:
                Traits& GetTraits() const { return *pTraits; }

                void* unk00[5];
                Traits* pTraits;
            };

            struct WeakProxy
            {
                int RefCount;
            };

            class Value
            {
            public:
                enum KindType
                {
                    kUndefined = 0,
                    kString = 10,
                    kObject = 12,
                    kClass = 13,
                    kFunction = 14,
                    kThunkFunction = 15
                };

                Value() : Flags(kUndefined), Bonus() {}

                static const Value& GetUndefined();

                KindType GetKind() const { return static_cast<KindType>(Flags & 0x1F); }
                bool IsString() const { return GetKind() == kString; }
                // object-kind test written as a switch (compiles to add eax,-0xc)
                bool IsObjectKind() const
                {
                    switch (GetKind())
                    {
                    case kObject:
                    case kClass:
                    case kFunction:
                    case kThunkFunction:
                        return true;
                    default:
                        return false;
                    }
                }
                Object* GetObject() const { return (Object*)value.VS.p1; }
                void AssignUnsafe(const Value& other);
                // copies other without an AddRef; other is left as is
                void PickUnsafe(const Value& other)
                {
                    Flags = other.Flags;
                    Bonus = other.Bonus;
                    value = other.value;
                }
                bool IsRefCounted() const { return GetKind() > 9; }
                bool IsWeakRef() const { return (Flags & 0x200) != 0; }
                void Release()
                {
                    if (IsWeakRef())
                    {
                        WeakProxy* p = Bonus.pWeakProxy;
                        if (--p->RefCount == 0)
                            Scaleform_Memory_pGlobalHeap->Free(p);
                        Bonus.pWeakProxy = 0;
                        value.VS.p1 = 0;
                        value.VS.p2 = 0;
                        ClearKindAndWeak(Flags);
                    }
                    else
                        ReleaseInternal();
                }
                static void ClearKindAndWeak(unsigned& flags) { flags &= ~(0x1Fu | 0x200u); }
                void ReleaseIfRefCounted()
                {
                    if (IsRefCounted())
                        Release();
                }

            private:
                void ReleaseInternal();

            public:
                const ASString& AsString() const { return reinterpret_cast<const ASString&>(value.VS.p1); }
                __declspec(noalias) void Assign(const ASString& v);
                Value& operator=(const ASString& v)
                {
                    Assign(v);
                    return *this;
                }

                unsigned Flags;
                union Extra
                {
                    Extra() : pWeakProxy(0) {}

                    WeakProxy* pWeakProxy;
                    void* pPtr;
                } Bonus;
                union
                {
                    struct
                    {
                        void* p1;
                        void* p2;
                    } VS;
                } value;
            };
        }
    }
}

// Value::GetUndefined()::v, its init guard and its atexit destructor thunk (unnamed in the symbol map)
extern Scaleform::GFx::AS3::Value v_AS3_All;
extern unsigned int S9_AS3_All;
void __cdecl atexit_Scaleform_GFx_AS3_Value_GetUndefined_v();

namespace Scaleform
{
    namespace GFx
    {
        namespace AS3
        {
            inline const Value& Value::GetUndefined()
            {
                if (!(S9_AS3_All & 1))
                {
                    S9_AS3_All |= 1;
                    ::new (&v_AS3_All) Value();
                    atexit(atexit_Scaleform_GFx_AS3_Value_GetUndefined_v);
                }
                return v_AS3_All;
            }

            namespace Abc
            {
                enum NamespaceKind
                {
                    NS_Public = 0
                };

                enum MultinameKind
                {
                    MN_QName = 0,
                    MN_RTQName = 1,
                    MN_RTQNameA = 9,
                    MN_RTQNameL = 5,
                    MN_RTQNameLA = 13,
                    MN_MultinameL = 6,
                    MN_MultinameLA = 14,
                    MN_Typename = 16,
                    MN_RTNS = 2,
                    MN_RTName = 4,
                    // set when the name was written with a leading '@'
                    MN_Attr = 8
                };
            }

            namespace InstanceTraits
            {
                namespace fl
                {
                    class Namespace
                    {
                    public:
                        Pickable<Instances::fl::Namespace> MakeInternedInstance(Abc::NamespaceKind kind, const ASString& uri, const Value& prefix);
                    };
                }
            }

            namespace ClassTraits
            {
                namespace fl
                {
                    // stand-in: only the instance traits pointer is reached here
                    class Namespace
                    {
                    public:
                        InstanceTraits::fl::Namespace& GetInstanceTraits() const { return *ITraits; }

                        void* unk00[25];
                        InstanceTraits::fl::Namespace* ITraits;
                    };
                }
            }

            class StringManager
            {
            public:
                ASString CreateConstString(const char* pstr) { return pStringManager->CreateConstString(pstr); }
                ASString CreateString(const char* pstr, UPInt length) { return pStringManager->CreateString(pstr, length); }

                ASStringNode* Builtins[65];
                ASStringManager* pStringManager;
            };

            struct TypeInfo
            {
                void* unk00[2];
                const char* Name;
                const char* PkgName;
            };

            // stand-in: only the fields reached here
            class VM
            {
            public:
                StringManager& GetStringManager() const { return StringManagerRef; }
                Instances::fl::Namespace& GetPublicNamespace() const { return *PublicNamespace.pObject; }
                ClassTraits::fl::Namespace& GetClassTraitsNamespace() const { return *TraitsNamespace.pObject; }
                Pickable<Instances::fl::Namespace> MakeInternedNamespace(Abc::NamespaceKind kind, const ASString& uri) const;

                void* unk00[2];
                StringManager& StringManagerRef;
                void* unk18[50];
                SPtr<Instances::fl::Namespace> PublicNamespace;
                void* unk1b0[6];
                SPtr<ClassTraits::fl::Namespace> TraitsNamespace;
            };

            inline Pickable<Instances::fl::Namespace> MakePickable(Instances::fl::Namespace* p)
            {
                if (p)
                    p->AddRef();
                return Pickable<Instances::fl::Namespace>(p);
            }

            inline Pickable<Instances::fl::Namespace> VM::MakeInternedNamespace(Abc::NamespaceKind kind, const ASString& uri) const
            {
                if (uri.IsEmpty())
                    return Pickable<Instances::fl::Namespace>(&GetPublicNamespace(), Pickable<Instances::fl::Namespace>::AddRef);
                InstanceTraits::fl::Namespace& itr = GetClassTraitsNamespace().GetInstanceTraits();
                return itr.MakeInternedInstance(kind, uri, Value::GetUndefined());
            }

            namespace Abc
            {
                class Multiname
                {
                public:
                    int GetKind() const { return Kind; }
                    int GetNameInd() const { return NameIndex; }
                    int GetNamespaceInd() const { return NamespaceIndex; }
                    bool IsAnyType() const { return Kind == MN_QName && NameIndex == 0 && NamespaceIndex == 0; }

                    int NamespaceIndex;
                    int NamespaceSetIndex;
                    int NameIndex;
                    int Kind;
                };
            }

            // stand-in: the value stack keeps a pointer to its top value
            class VSBase
            {
            public:
                Value& Top() const { return *pCurrent; }
                __forceinline void PopBack()
                {
                    Top().ReleaseIfRefCounted();
                    --pCurrent;
                }
                // drops the top without releasing it (its reference was picked)
                __forceinline void Drop() { --pCurrent; }

                Value* pCurrent;
            };

            namespace Instances
            {
                namespace fl
                {
                    // stand-in: only the local name and the namespace are reached here
                    class QName : public AS3::Object
                    {
                    public:
                        const ASString& GetLocalName() const { return LocalName; }
                        Namespace* GetNamespace() const { return pNamespace; }

                        void* unk30[2];
                        ASString LocalName;
                        Namespace* pNamespace;
                    };
                }
            }

            class VMFile
            {
            public:
                ASString GetInternedString(UPInt ind);
                Instances::fl::Namespace& GetInternedNamespace(UPInt ind);
                NamespaceSet& GetInternedNamespaceSet(UPInt ind);
            };

            struct StackReader;

            class Multiname
            {
            public:
                friend struct StackReader;

            protected:
                void PickRTNameUnsafe(VSBase& vs);

            public:

                __forceinline void PostProcessName()
                {
                    if (Name.IsString())
                    {
                        const ASString str = Name.AsString();
                        if (!str.IsEmpty() && str.ToCStr()[0] == '@')
                        {
                            Kind |= Abc::MN_Attr;
                            ASStringNode* node = str.SubstringNode(1, (int)str.GetSize());
                            node->AddRef();
                            {
                                ASStringNode* view = node;
                                Name.Assign(reinterpret_cast<const ASString&>(view));
                            }
                            node->Release();
                        }
                    }
                }

                int Kind;
                SPtr<GASRefCountBase> Obj;
                Value Name;
            };

            inline bool IsQNameObject(const Value& v)
            {
                return v.IsObjectKind() && v.GetObject() && v.GetObject()->GetTraits().GetTraitsType() == Traits::Traits_QName &&
                       v.GetObject()->GetTraits().IsInstanceTraits();
            }

            class FlashUI
            {
            public:
                enum OutputMessageType
                {
                    Output_Message,
                    Output_Warning,
                    Output_Error
                };

                virtual ~FlashUI();
                virtual void Output(OutputMessageType type, const char* msg);
            };

            // stand-in: only the fields reached here
            class VMState
            {
            public:
                FlashUI& GetUI() const { return UI; }
                bool IsException() const { return HandleException; }

                void* unk00[4];
                FlashUI& UI;
                void* unk28[16];
                bool HandleException;
            };

            class ValueStack : public VSBase
            {
            };

            struct StackReader
            {
                VMState& GetVM() const { return VMRef; }
                void CheckObject(const Value& v) const;

            protected:
                void Read(Multiname& obj);

            public:
                VMState& VMRef;
                ValueStack& OpStack;
            };

            // src: PC_PDB_2019 0x1420c38d0
            void StackReader::Read(Multiname& obj)
            {
                switch (obj.Kind)
                {
                case Abc::MN_Typename:
                    GetVM().GetUI().Output(FlashUI::Output_Error, "Reading chained multiname in itself.");
                    Read(obj);
                    break;
                case Abc::MN_RTQNameL:
                case Abc::MN_RTQNameLA:
                    obj.PickRTNameUnsafe(OpStack);
                    // fall through: the namespace is below the name
                case Abc::MN_RTQName:
                case Abc::MN_RTQNameA:
                    CheckObject(OpStack.Top());
                    if (GetVM().IsException())
                        return;
                    obj.Obj.SetPtr(static_cast<Instances::fl::Namespace*>(OpStack.Top().value.VS.p1));
                    obj.Kind &= ~(Abc::MN_RTQName | 2);
                    OpStack.PopBack();
                    break;
                case Abc::MN_MultinameL:
                case Abc::MN_MultinameLA:
                    obj.PickRTNameUnsafe(OpStack);
                    break;
                default:
                    break;
                }
            }
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_StackReader_Read

// @f4 0x1420c3c80  Scaleform/render/render_shapedatafloat.h:236
namespace ns_Scaleform_Render_ShapeDataFloatTempl_ReadEdge_Array {
// src: PC_PDB_2019 0x1420c3c80
// Scaleform::Render::ShapeDataFloatTempl<Scaleform::Array<unsigned char, 2,
// Scaleform::ArrayDefaultPolicy> >::ReadEdge(ShapePosInfo*, float*) const,
// from Scaleform/GFx/AS3/AS3_All.cpp.

namespace Scaleform {

typedef size_t        UPInt;
typedef unsigned char UByte;
typedef unsigned char UInt8;
typedef unsigned      UInt32;

// Resize policy of the light-heap arrays. Only the capacity field is stored.
struct ArrayDefaultPolicy
{
    ArrayDefaultPolicy() : Capacity(0) {}
    UPInt GetMinCapacity() const { return 0; }
    UPInt GetGranularity() const { return 4; }
    bool  NeverShrinking() const { return false; }
    UPInt GetCapacity() const { return Capacity; }
    void  SetCapacity(UPInt capacity) { Capacity = capacity; }
private:
    UPInt Capacity;
};

// General purpose array of plain data: pointer, size, capacity policy.
template<class T, int SID = 0, class SizePolicy = ArrayDefaultPolicy>
class Array
{
public:
    typedef T ValueType;

    UPInt GetSize() const { return Size; }
    T     ValueAt(UPInt index) const { return pData[index]; }

    T*         pData;
    UPInt      Size;
    SizePolicy Policy;
};

// Light-heap array used for the style tables; only its size matters here.
template<class T>
class ArrayLH
{
public:
    T*    pData;
    UPInt Size;
    ArrayDefaultPolicy Policy;
};

namespace Render {

enum ShapePathType
{
    Shape_NewPath  = 1,
    Shape_NewLayer = 2,
    Shape_EndShape = 0
};

enum PathEdgeType
{
    Edge_LineTo  = 1,
    Edge_QuadTo  = 2,
    Edge_CubicTo = 3,
    Edge_EndPath = 0
};

struct ShapePosInfo
{
    unsigned Pos;
    int StartX, StartY;
    int LastX, LastY;
    unsigned FillBase, StrokeBase;
    unsigned NumFillBits, NumStrokeBits;
    unsigned Fill0, Fill1, Stroke;
    float Sfactor;
    bool Initialized;
};

struct FillStyleType;
struct StrokeStyleType;

struct PathDataPackerTypes
{
};

// Reads the packed path records out of the shape byte container.
template<class ContainerType>
class PathDataDecoder : public PathDataPackerTypes
{
public:
    PathDataDecoder(const ContainerType& data) : pData(&data) {}

    char ReadChar(unsigned pos) const
    {
        return (char)pData->ValueAt(pos);
    }

    float ReadFloat(unsigned pos) const
    {
        float v = 0;
        UInt8* p = (UInt8*)&v;
        p[0] = pData->ValueAt(pos+0);
        p[1] = pData->ValueAt(pos+1);
        p[2] = pData->ValueAt(pos+2);
        p[3] = pData->ValueAt(pos+3);
        return v;
    }

private:
    const ContainerType* pData;
};

// Float-backed shape data. The byte container is owned by the caller and
// referenced through Data; the style tables follow the interface subobject.
template<class ContainerType>
class ShapeDataFloatTempl
{
    enum DataTags
    {
        Tag_NewLayer = 0,
        Tag_NewPath  = 1,
        Tag_MoveTo   = 2,
        Tag_LineTo   = 3,
        Tag_QuadTo   = 4,
        Tag_CubicTo  = 5,
        Tag_EndPath  = 6,
        Tag_EndShape = 7
    };

public:
    virtual PathEdgeType ReadEdge(ShapePosInfo* pos, float* coord) const;

private:
    UPInt      RefCount;
    int        Status;
    int        Unused14;
    ArrayLH<FillStyleType>   Fills;
    ArrayLH<StrokeStyleType> Strokes;
    ContainerType*           Data;
    unsigned   StartingPos;
    float      StartX, StartY;
    float      LastX, LastY;
};

//------------------------------------------------------------------------
template<class ContainerType>
PathEdgeType ShapeDataFloatTempl<ContainerType>::ReadEdge(
    ShapePosInfo* pos, float* coord) const
{
    PathEdgeType ret = Edge_EndPath;
    PathDataDecoder<ContainerType> decoder(*Data);
    char tag = decoder.ReadChar(pos->Pos); ++pos->Pos;
    if (tag != Tag_EndPath)
    {
        ret = Edge_LineTo;
        coord[0] = decoder.ReadFloat(pos->Pos); pos->Pos += 4;
        coord[1] = decoder.ReadFloat(pos->Pos); pos->Pos += 4;
        if (tag == Tag_QuadTo || tag == Tag_CubicTo)
        {
            ret = Edge_QuadTo;
            coord[2] = decoder.ReadFloat(pos->Pos); pos->Pos += 4;
            coord[3] = decoder.ReadFloat(pos->Pos); pos->Pos += 4;
        }
        if (tag == Tag_CubicTo)
        {
            ret = Edge_CubicTo;
            coord[4] = decoder.ReadFloat(pos->Pos); pos->Pos += 4;
            coord[5] = decoder.ReadFloat(pos->Pos); pos->Pos += 4;
        }
    }
    return ret;
}

template class ShapeDataFloatTempl<
    Array<unsigned char, 2, ArrayDefaultPolicy> >;

}} // Scaleform::Render
}   // namespace ns_Scaleform_Render_ShapeDataFloatTempl_ReadEdge_Array

// @f4 0x1420c3f00  Scaleform/gfx/as3/as3_gfxvalueimpl.cpp:726
namespace ns_Scaleform_GFx_Value_ObjectInterface_ReadFromByteArray {
// src: reasoned names for the byte-array lookup, runtime objects, and value ownership.
struct ByteArrayClass;
struct ApplicationDomain;

struct VM
{
    uint64_t : 64, : 64, : 64, : 64, : 64, : 64, : 64, : 64;
    uint64_t : 64, : 64, : 64, : 64, : 64, : 64, : 64, : 64;
    uint64_t : 64, : 64, : 64, : 64, : 64, : 64, : 64, : 64;
    uint64_t : 64, : 64, : 64, : 64, : 64, : 64, : 64, : 64;
    uint64_t : 64, : 64, : 64, : 64, : 64, : 64, : 64, : 64;
    uint64_t : 64, : 64, : 64, : 64, : 64, : 64, : 64, : 64;
    uint64_t : 64, : 64, : 64, : 64;
    ApplicationDomain* currentDomain;
};

struct MovieRuntime
{
    uint64_t : 64, : 64, : 64, : 64, : 64, : 64, : 64, : 64, : 64;
    VM* vm;
};

struct MovieContext
{
    uint64_t : 64, : 64, : 64;
    MovieRuntime* runtime;
};

namespace Scaleform { namespace GFx {
class Value { public: class ObjectInterface; };
class Value::ObjectInterface
{
public:
    uint64_t : 64;
    MovieContext* movie;
    bool ReadFromByteArray(void* aBuffer, unsigned char* aBytes, size_t aLength) const;
};
} }

struct Namespace
{
    uint64_t : 64, : 64, : 64, : 64;
    uint32_t refCount;
};

struct ValueFlags
{
    enum
    {
        LastPlainKind = 9
    };

    uint32_t kind : 5;
    uint32_t : 4;
    uint32_t ownsStorage : 1;
    uint32_t : 22;
};

struct BoxedValue
{
    ValueFlags flags;
    uint32_t : 32;
    uint32_t* storageRefCount;
    void* data;
    void* auxiliary;
};

struct Multiname
{
    uint32_t kind;
    Namespace* nameSpace;
    BoxedValue name;
};

struct Class
{
    uint64_t : 64, : 64, : 64, : 64, : 64;
    ByteArrayClass* pTraits;
};

struct Traits
{
    struct Operations
    {
        uint64_t : 64, : 64, : 64, : 64, : 64, : 64, : 64, : 64, : 64, : 64;
        void (*initializeTraits)(Traits*);
    };

    Operations* operations;
    uint64_t : 64, : 64, : 64, : 64, : 64, : 64, : 64, : 64;
    uint64_t : 64, : 64, : 64, : 64, : 64, : 64, : 64, : 64;
    Class* traits;
};

struct ByteArray
{
    uint64_t : 64, : 64, : 64, : 64, : 64;
    Traits* pTraits;
};

struct ValueHeap
{
    struct Operations
    {
        uint64_t : 64, : 64, : 64, : 64, : 64, : 64, : 64, : 64;
        uint64_t : 64, : 64, : 64, : 64;
        void (*free)(ValueHeap*, void*);
    };

    Operations* operations;
};

extern ValueHeap* Scaleform_Memory_pGlobalHeap;
extern const char str_flash_utils_ByteArray[]; // src: STRING "flash.utils.ByteArray"
void Scaleform_GFx_AS3_Multiname_ctor_StringDataPtr(Multiname* name, VM* vm, const StringView* text);
ByteArrayClass* Scaleform_GFx_AS3_VM_Resolve2ClassTraits_Multiname_VMAppDomain(VM* vm, const Multiname* name, ApplicationDomain* domain);
bool Scaleform_GFx_AS3_ClassTraits_Traits_IsOfType(ByteArrayClass* actual, ByteArrayClass* expected);
void Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_Get_uint64(ByteArray* value, void* buffer, size_t length);
void Scaleform_GFx_AS3_Value_ReleaseInternal(BoxedValue* value);
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(Namespace* nameSpace, uint32_t refCount);

bool Scaleform::GFx::Value::ObjectInterface::ReadFromByteArray(void* pdata, unsigned char* destBuff, size_t destBuffSz) const
{
    ByteArray* value = reinterpret_cast<ByteArray*>(pdata);
    void* buffer = destBuff;
    size_t length = destBuffSz;
    VM* vm = movie->runtime->vm;
    StringView className = {str_flash_utils_ByteArray, sizeof("flash.utils.ByteArray") - 1};
    Multiname mn;
    Scaleform_GFx_AS3_Multiname_ctor_StringDataPtr(&mn, vm, &className);

    ByteArrayClass* byteArrayClass = Scaleform_GFx_AS3_VM_Resolve2ClassTraits_Multiname_VMAppDomain(vm, &mn, vm->currentDomain);
    bool transferred;
    if (byteArrayClass)
    {
        Traits* object = value->pTraits;
        if (!object->traits)
            object->operations->initializeTraits(object);
        if (Scaleform_GFx_AS3_ClassTraits_Traits_IsOfType(object->traits->pTraits, byteArrayClass))
        {
            Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_Get_uint64(value, buffer, length);
            transferred = true;
        }
        else
        {
            transferred = false;
        }
    }
    else
    {
        transferred = false;
    }

    BoxedValue& boxedName = mn.name;
    ValueFlags flags = boxedName.flags;
    if (static_cast<int>(flags.kind) > ValueFlags::LastPlainKind)
    {
        if (static_cast<unsigned char>(flags.ownsStorage) != 0)
        {
            uint32_t* refCount = boxedName.storageRefCount;
            uint32_t remaining = *refCount - 1;
            *refCount = remaining;
            if (remaining == 0)
                Scaleform_Memory_pGlobalHeap->operations->free(Scaleform_Memory_pGlobalHeap, refCount);
            boxedName.storageRefCount = 0;
            boxedName.data = 0;
            boxedName.auxiliary = 0;
            boxedName.flags.kind = 0;
            boxedName.flags.ownsStorage = 0;
        }
        else
        {
            Scaleform_GFx_AS3_Value_ReleaseInternal(&boxedName);
        }
    }

    Namespace* nameSpace = mn.nameSpace;
    if (nameSpace && !(reinterpret_cast<uintptr_t>(nameSpace) & 1))
    {
        if (nameSpace->refCount & 0x3fffff)
        {
            uint32_t refCount = --nameSpace->refCount;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(nameSpace, refCount);
        }
    }
    return transferred;
}
}   // namespace ns_Scaleform_GFx_Value_ObjectInterface_ReadFromByteArray

// @f4 0x1420c4050  Scaleform/render/render_shapedatafloat.h:207
namespace ns_Scaleform_Render_ShapeDataFloatTempl_ReadPathInfo_Array {
// src: PC_PDB_2019 0x1420c4050
// Scaleform::Render::ShapeDataFloatTempl<Scaleform::Array<unsigned char, 2,
// Scaleform::ArrayDefaultPolicy> >::ReadPathInfo(ShapePosInfo*, float*, unsigned*)
// const, from Scaleform/GFx/AS3/AS3_All.cpp.

namespace Scaleform {

typedef size_t        UPInt;
typedef unsigned char UByte;
typedef unsigned char UInt8;
typedef unsigned      UInt32;

// Resize policy of the light-heap arrays. Only the capacity field is stored.
struct ArrayDefaultPolicy
{
    ArrayDefaultPolicy() : Capacity(0) {}
    UPInt GetMinCapacity() const { return 0; }
    UPInt GetGranularity() const { return 4; }
    bool  NeverShrinking() const { return false; }
    UPInt GetCapacity() const { return Capacity; }
    void  SetCapacity(UPInt capacity) { Capacity = capacity; }
private:
    UPInt Capacity;
};

// General purpose array of plain data: pointer, size, capacity policy.
template<class T, int SID = 0, class SizePolicy = ArrayDefaultPolicy>
class Array
{
public:
    typedef T ValueType;

    UPInt GetSize() const { return Size; }
    T     ValueAt(UPInt index) const { return pData[index]; }

    T*         pData;
    UPInt      Size;
    SizePolicy Policy;
};

// Light-heap array used for the style tables; only its size matters here.
template<class T>
class ArrayLH
{
public:
    T*    pData;
    UPInt Size;
    ArrayDefaultPolicy Policy;
};

namespace Render {

enum ShapePathType
{
    Shape_NewPath  = 1,
    Shape_NewLayer = 2,
    Shape_EndShape = 0
};

struct ShapePosInfo
{
    unsigned Pos;
    int StartX, StartY;
    int LastX, LastY;
    unsigned FillBase, StrokeBase;
    unsigned NumFillBits, NumStrokeBits;
    unsigned Fill0, Fill1, Stroke;
    float Sfactor;
    bool Initialized;
};

struct FillStyleType;
struct StrokeStyleType;

struct PathDataPackerTypes
{
};

// Reads the packed path records out of the shape byte container.
template<class ContainerType>
class PathDataDecoder : public PathDataPackerTypes
{
public:
    PathDataDecoder(const ContainerType& data) : pData(&data) {}

    char ReadChar(unsigned pos) const
    {
        return (char)pData->ValueAt(pos);
    }

    float ReadFloat(unsigned pos) const
    {
        float v = 0;
        UInt8* p = (UInt8*)&v;
        p[0] = pData->ValueAt(pos+0);
        p[1] = pData->ValueAt(pos+1);
        p[2] = pData->ValueAt(pos+2);
        p[3] = pData->ValueAt(pos+3);
        return v;
    }

    unsigned ReadUInt30(unsigned pos, unsigned* v) const
    {
        unsigned t = UInt8(pData->ValueAt(pos));
        switch(t & 3)
        {
        case 0:
            *v = t >> 2;
            return 1;

        case 1:
            t  = t >> 2;
            *v = t | (pData->ValueAt(pos+1) << 6);
            return 2;

        case 2:
            t  = t >> 2;
            t  = t | (pData->ValueAt(pos+1) << 6);
            *v = t | (pData->ValueAt(pos+2) << 14);
            return 3;
        }
        t  = t >> 2;
        t  = t | (pData->ValueAt(pos+1) << 6);
        t  = t | (pData->ValueAt(pos+2) << 14);
        *v = t | (pData->ValueAt(pos+3) << 22);
        return 4;
    }

private:
    const ContainerType* pData;
};

// Float-backed shape data. The byte container is owned by the caller and
// referenced through Data; the style tables follow the interface subobject.
template<class ContainerType>
class ShapeDataFloatTempl
{
    enum DataTags
    {
        Tag_NewLayer = 0,
        Tag_NewPath  = 1,
        Tag_MoveTo   = 2,
        Tag_LineTo   = 3,
        Tag_QuadTo   = 4,
        Tag_CubicTo  = 5,
        Tag_EndPath  = 6,
        Tag_EndShape = 7
    };

public:
    virtual ShapePathType ReadPathInfo(ShapePosInfo* pos, float* coord,
                                       unsigned* styles) const;

private:
    UPInt      RefCount;
    int        Status;
    int        Unused14;
    ArrayLH<FillStyleType>   Fills;
    ArrayLH<StrokeStyleType> Strokes;
    ContainerType*           Data;
    unsigned   StartingPos;
    float      StartX, StartY;
    float      LastX, LastY;
};

//------------------------------------------------------------------------
template<class ContainerType>
ShapePathType ShapeDataFloatTempl<ContainerType>::ReadPathInfo(
    ShapePosInfo* pos, float* coord, unsigned* styles) const
{
    if (pos->Pos >= Data->GetSize())
        return Shape_EndShape;

    ShapePathType ret = Shape_NewPath;
    PathDataDecoder<ContainerType> decoder(*Data);
    char tag = decoder.ReadChar(pos->Pos); ++pos->Pos;

    if (tag == Tag_EndShape)
        return Shape_EndShape;

    if (tag == Tag_NewLayer)
    {
        ret = Shape_NewLayer;
        tag = decoder.ReadChar(pos->Pos); ++pos->Pos;
    }

    pos->Pos += decoder.ReadUInt30(pos->Pos, &styles[0]);
    pos->Pos += decoder.ReadUInt30(pos->Pos, &styles[1]);
    pos->Pos += decoder.ReadUInt30(pos->Pos, &styles[2]);
    tag = decoder.ReadChar(pos->Pos); ++pos->Pos;
    coord[0] = decoder.ReadFloat(pos->Pos); pos->Pos += 4;
    coord[1] = decoder.ReadFloat(pos->Pos); pos->Pos += 4;
    return ret;
}

template class ShapeDataFloatTempl<
    Array<unsigned char, 2, ArrayDefaultPolicy> >;

}} // Scaleform::Render
}   // namespace ns_Scaleform_Render_ShapeDataFloatTempl_ReadPathInfo_Array

// @f4 0x1420c4360  Scaleform/kernel/SF_File.h:252
namespace ns_Scaleform_File_ReadUByte {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

namespace Scaleform {

class File
{
public:
    virtual void unknown000();
    virtual const char* unknown008();
    virtual bool unknown010();
    virtual bool unknown018();
    virtual int unknown020();
    virtual int64_t unknown028();
    virtual int unknown030();
    virtual int64_t unknown038();
    virtual int unknown040();
    virtual int unknown048();
    virtual int unknown050(unsigned char* buffer, int count);
};

}

unsigned char Scaleform_File_ReadUByte(Scaleform::File* const object)
{
    unsigned char v;
    v = 0;
    object->unknown050(&v, 1);
    return v;
}
}   // namespace ns_Scaleform_File_ReadUByte

// @f4 0x1420c4430  Scaleform/kernel/SF_File.h:258
namespace ns_Scaleform_File_ReadUInt32 {
// src: PC_PDB_2019 0x1420c4430

namespace Scaleform
{
// The GFx file handle.  src: RTTI (class key); Read is the vtable entry at +0x50
class File
{
public:
    virtual void V0();
    virtual void V1();
    virtual void V2();
    virtual void V3();
    virtual void V4();
    virtual void V5();
    virtual void V6();
    virtual void V7();
    virtual void V8();
    virtual void V9();
    virtual bool Read(void* pvBuffer, long lSize);

    unsigned long ReadUInt32();
};
}

unsigned long Scaleform::File::ReadUInt32()
{
    unsigned long value = 0;
    Read(&value, 4);
    return value;
}
}   // namespace ns_Scaleform_File_ReadUInt32

// @f4 0x1420c4800  Scaleform/gfx/as3/as3_tracer.cpp:2218
namespace ns_Scaleform_GFx_AS3_TR_State_RefineOpCodeReg1 {
namespace Scaleform { namespace GFx { namespace AS3 {

namespace Abc { namespace Code { enum OpCode { OpCodeDummy }; } }

class Traits { public: char pad[0xc8]; };
namespace InstanceTraits { class Traits : public AS3::Traits { public: char pad2[0x40]; }; }

class Value
{
public:
    enum TraceNullType { tnNullNotAllowed = 0, tnNullAllowed = 1, tnNullUnknown = 2 };
    char pad[32];
};

class AbsoluteIndex
{
public:
    explicit AbsoluteIndex(unsigned long long v) : Index(v) {}
    unsigned long long Index;
};

struct ClassTraitsHolder { char pad[0xc8]; InstanceTraits::Traits* pITraits; };

class VM
{
public:
    char pad[0x1f0];
    ClassTraitsHolder* pTraitsA;   // 0x1f0
    ClassTraitsHolder* pTraitsB;   // 0x1f8
    ClassTraitsHolder* pTraitsC;   // 0x200
    ClassTraitsHolder* pTraitsD;   // 0x208
    bool IsSimple(InstanceTraits::Traits& t) const
    {
        return &t == pTraitsC->pITraits || &t == pTraitsD->pITraits ||
               &t == pTraitsB->pITraits || &t == pTraitsA->pITraits;
    }
};

namespace TR { class State; }
struct TracerB { char pad[0x28]; VM* pVM; };
struct TracerA { char pad[0x28]; TracerB* pB; };
class Tracer
{
public:
    char pad[0x20];
    TracerA* pA;
private:
    void PushNewOpCode(Abc::Code::OpCode op, unsigned long long reg);
    friend class TR::State;
};

namespace TR {
class State
{
public:
    Tracer* pTracer;
    unsigned long long BCP;
    unsigned long long OpcodeCP;
    Value* RegistersData;
    void RefineOpCodeReg1(Abc::Code::OpCode opcode, InstanceTraits::Traits& type, Abc::Code::OpCode op, int reg_num);
    void ConvertRegisterTo(AbsoluteIndex index, InstanceTraits::Traits& to, Value::TraceNullType tnt);
private:
    const AS3::Traits* GetValueTraits(const Value& v) const;
public:
};
}

}}}

namespace Scaleform { namespace GFx { namespace AS3 { namespace TR {
// src: PC_PDB_2019 0x1420c4800
void State::RefineOpCodeReg1(Abc::Code::OpCode opcode, InstanceTraits::Traits& type, Abc::Code::OpCode op, int reg_num)
{
    if (GetValueTraits(RegistersData[(unsigned int)reg_num]) == &type) {
        pTracer->PushNewOpCode(op, reg_num);
    } else {
        pTracer->PushNewOpCode(opcode, reg_num);
        VM* vm = pTracer->pA->pB->pVM;
        int32_t isSimple = vm->IsSimple(type);
        ConvertRegisterTo(AbsoluteIndex(reg_num), type, isSimple ? Value::tnNullNotAllowed : Value::tnNullUnknown);
    }
}
}}}}
}   // namespace ns_Scaleform_GFx_AS3_TR_State_RefineOpCodeReg1

// @f4 0x1420c48f0  Scaleform/gfx/as3/as3_tracer.cpp:2154
namespace ns_Scaleform_GFx_AS3_TR_State_RefineOpCodeStack1 {
struct CmpObj {
    uint8_t unk00[0xc8];
    void* unkC8;
};

struct VM {
    uint8_t unk00[0x1f0];
    CmpObj* unk1f0;
    CmpObj* unk1f8;
    CmpObj* unk200;
    CmpObj* unk208;
};

struct VMAbcFile {
    uint8_t unk00[0x28];
    VM* unk28;
};

struct CallFrame {
    uint8_t unk00[0x28];
    VMAbcFile* pFile;
};

struct Tracer {
    uint8_t unk00[0x20];
    CallFrame* unk20;
};

struct Value {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

struct State {
    Tracer* pTracer;
    uint8_t unk08[0x30];
    Value* OpStack_Data_Data;
    uint64_t OpStack_Data_Size;
    void RefineOpCodeStack1(uint32_t opcode, void* type, uint32_t op);
};

void* Scaleform_GFx_AS3_TR_State_GetValueTraits(State* ctx, Value* elem);
void Scaleform_GFx_AS3_Tracer_PushNewOpCode_AS3_All(Tracer* root, uint32_t value);
void Scaleform_GFx_AS3_TR_State_ConvertOpTo(State* ctx, void* arg, uint32_t flag);

void State::RefineOpCodeStack1(uint32_t opcode, void* type, uint32_t op)
{
    uint64_t index = OpStack_Data_Size;
    Value* elem = (OpStack_Data_Data - 1) + index;
    void* result = Scaleform_GFx_AS3_TR_State_GetValueTraits(this, elem);
    if (result == type) {
        Scaleform_GFx_AS3_Tracer_PushNewOpCode_AS3_All(pTracer, op);
        return;
    }
    Scaleform_GFx_AS3_Tracer_PushNewOpCode_AS3_All(pTracer, opcode);

    Tracer* root = pTracer;
    VM* level3 = root->unk20->pFile->unk28;
    uint32_t match;
    if (type == level3->unk200->unkC8 ||
        type == level3->unk208->unkC8 ||
        type == level3->unk1f8->unkC8 ||
        type == level3->unk1f0->unkC8) {
        match = 1;
    } else {
        match = 0u;
    }
    uint32_t flag = 2;
    if ((uint8_t)match)
        flag = 0u;
    Scaleform_GFx_AS3_TR_State_ConvertOpTo(this, type, flag);
}
}   // namespace ns_Scaleform_GFx_AS3_TR_State_RefineOpCodeStack1

// @f4 0x1420c4b80  Scaleform/gfx/as3/as3_movieroot.h:870
// Empty stub: returns immediately without touching any state.
void Scaleform_GFx_AS3_MovieRoot_RegisterAuxASClasses() {
}

// @f4 0x1420c4b90  Scaleform/gfx/as3/as3_vm.cpp:5407
namespace ns_Scaleform_GFx_AS3_VM_RegisterClassInfoTable {
struct VM;

struct VM
{
    uint8_t pad0[0x290];
    void* m290; // +0x290
    void RegisterClassInfoTable();
};

void Scaleform_GFx_AS3_Instances_fl_GlobalObjectCPP_RegisterClassInfoTable(void*);

void VM::RegisterClassInfoTable()
{
    Scaleform_GFx_AS3_Instances_fl_GlobalObjectCPP_RegisterClassInfoTable(m290);
}
}   // namespace ns_Scaleform_GFx_AS3_VM_RegisterClassInfoTable

// @f4 0x1420c4ba0  Scaleform/gfx/as3/as3_vm.cpp:2120
namespace ns_Scaleform_GFx_AS3_VM_RegisterClassTraits_AS3_All {
struct Counter;

struct RefObject
{
    uint8_t unk00[0x18];
    uint32_t refCount;
};

struct Traits
{
    virtual void* unk00();
    virtual void* unk08();
    virtual void* unk10();
    virtual void* unk18();
    virtual void* unk20(void** out);
    uint8_t unk08Data[0xc0];
    void* unkC8;
};

struct SourceObj
{
    uint8_t unk00[0xc8];
    Traits* holder;
};

struct VMAppDomain
{
    uint8_t unk00[0x30];
    uint64_t unk30;
};

void Scaleform_GFx_AS3_MultinameHash_Add(void* target, void* result, void* nested, void** local);
void Scaleform_GFx_ASStringNode_ReleaseNode(Counter*);

static inline void releaseObject(RefObject* object)
{
    if (--object->refCount == 0)
        Scaleform_GFx_ASStringNode_ReleaseNode((Counter*)object);
}

void Scaleform_GFx_AS3_VM_RegisterClassTraits_AS3_All(void* unused, SourceObj* source, VMAppDomain* target)
{
    Traits* holder = source->holder;
    void* nested = holder->unkC8;
    void* local;
    RefObject* output;
    void* result = holder->unk20((void**)&output);
    local = source;
    Scaleform_GFx_AS3_MultinameHash_Add(&target->unk30, result, nested, &local);
    releaseObject(output);
}
}   // namespace ns_Scaleform_GFx_AS3_VM_RegisterClassTraits_AS3_All

// @f4 0x1420c4c10  Scaleform/gfx/as3/as3_vm.h:1647
extern void Scaleform_GFx_AS3_MultinameHash_Add(uint64_t, uint64_t, uint64_t, uint64_t);

void Scaleform_GFx_AS3_VM_RegisterClassTraits_ASString(uint64_t self,uint64_t name,uint64_t ns,uint64_t ctr, int64_t appDomain)
{
  uint64_t home20;

  home20 = ctr;
  Scaleform_GFx_AS3_MultinameHash_Add((uint64_t)(appDomain + 0x30), (uint64_t)(name), (uint64_t)(ns), (uint64_t)(&home20));
  return;
}

// @f4 0x1420c4e10  Scaleform/gfx/as3/as3_vm.h:1652
namespace ns_Scaleform_GFx_AS3_VM_RegisterGlobalObject {
struct Object2
{
    void** entries;
    uint64_t size;
    uint64_t capacity;
};

struct VM
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t XMLSupport_;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    Object2 array;
    void RegisterGlobalObject(void* value);
};

void Scaleform_ArrayDataBase_Reserve_GlobalObject(Object2* array, Object2* allocator, uint64_t newCapacity);

void VM::RegisterGlobalObject(void* go)
{
    Object2* array = &this->array;
    uint64_t newSize = array->size + 1;

    if (newSize < array->size)
    {
        if (newSize < array->capacity / 2)
            Scaleform_ArrayDataBase_Reserve_GlobalObject(array, array, newSize);
    }
    else if (newSize > array->capacity)
    {
        Scaleform_ArrayDataBase_Reserve_GlobalObject(array, array, newSize + newSize / 4);
    }

    array->size = newSize;

    void** slot = array->entries - 1 + newSize;
    if (slot != 0)
        *slot = go;
}
}   // namespace ns_Scaleform_GFx_AS3_VM_RegisterGlobalObject

// @f4 0x1420c4e90  Scaleform/gfx/as3/as3_instance.h:152
namespace ns_Scaleform_GFx_AS3_InstanceTraits_CTraits_RegisterImplementedInterface {
struct PendingEntry
{
    void* unk00;
    uint64_t unk08;
};

struct CTraits
{
    char pad00[0xd8];
    void* ImplementsInterfaces_Data_Data;
    uint64_t ImplementsInterfaces_Data_Size;
    char pad_e8[0x20];
    void RegisterImplementedInterface(void* arg);
};

void Scaleform_ArrayDataBase_ResizeNoConstruct_Multiname(void* object, void* self, uint64_t newCount);
void Scaleform_GFx_AS3_Multiname_ctor_AS3_All(void* entry, void* arg);

void CTraits::RegisterImplementedInterface(void* mn)
{
    PendingEntry* pending = (PendingEntry*)&ImplementsInterfaces_Data_Data;

    Scaleform_ArrayDataBase_ResizeNoConstruct_Multiname(pending, pending, pending->unk08 + 1);

    PendingEntry* entry = (PendingEntry*)((uint8_t*)pending->unk00 - 0x30 + (pending->unk08 * 3) * 16);
    if (entry != 0)
        Scaleform_GFx_AS3_Multiname_ctor_AS3_All(entry, mn);
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_CTraits_RegisterImplementedInterface

// @f4 0x1420c4ef0  Scaleform/gfx/as3/as3_vm.h:387
namespace ns_Scaleform_GFx_AS3_VMFile_RegisterLoadedClass {
void Scaleform_ArrayDataBase_ResizeNoConstruct_ClassTraits_Traits_340(void* array, void* array2, uint64_t count);

struct RefTarget
{
    char pad00[0x20];
    uint32_t flags;
};

struct PointerArray
{
    void** data;
    uint64_t size;
};

struct VMFile
{
    char pad00[0x78];
    PointerArray array;
    void RegisterLoadedClass(RefTarget** source);
};

void VMFile::RegisterLoadedClass(RefTarget** tr)
{
    PointerArray* array = &this->array;

    Scaleform_ArrayDataBase_ResizeNoConstruct_ClassTraits_Traits_340(array, array, array->size + 1);

    uint64_t size = array->size;
    void** data = array->data;
    RefTarget** slot = (RefTarget**)(data + (size - 1));
    if (slot != 0)
    {
        RefTarget* target = *tr;
        *slot = target;
        if (target != 0)
        {
            uint32_t flags = target->flags;
            flags = (flags + 1) & 0x8fbfffff;
            target->flags = flags;
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_VMFile_RegisterLoadedClass

// @f4 0x1420c4f50  Scaleform/gfx/as3/as3_tracer.cpp:5207
namespace ns_Scaleform_GFx_AS3_Tracer_RegisterOrigOpCode {
namespace Scaleform {

class MemoryHeap;
template<class T, int SID> struct AllocatorDH_POD {};
struct ArrayDefaultPolicy { size_t Capacity; };

template<class T, class Allocator, class SizePolicy> struct ArrayDataBase {
    T* Data;
    size_t Size;
    SizePolicy Policy;

    void Reserve(const void* heap, size_t newCapacity);

    void ResizeNoConstruct(const void* heap, size_t newSize) {
        if (newSize < Size) {
            if (newSize < Policy.Capacity / 2)
                Reserve(heap, newSize);
        } else if (newSize > Policy.Capacity) {
            Reserve(heap, newSize + newSize / 4);
        }
        Size = newSize;
    }
};

template<class T, int SID, class Policy> struct ArrayDH_POD
    : ArrayDataBase<T, AllocatorDH_POD<T, SID>, Policy> {
    MemoryHeap* pHeap;

    void PushBack(const T& value) {
        ResizeNoConstruct(pHeap, Size + 1);
        Data[Size - 1] = value;
    }

    T& operator[](size_t index) { return Data[index]; }
};

namespace GFx { namespace AS3 {

typedef ArrayDH_POD<size_t, 328, ArrayDefaultPolicy> OpcodePositions;
class MethodInfo {
public:
    char prefix[0x10];
    size_t WordCodeSize;
};

class Tracer {
    char prefix[0x28];
    MethodInfo& MI;
    size_t CurrOffset;
    char bytecodeFields[0x18];
    const size_t CodeEnd;
    char blockFields[0x10];
    OpcodePositions OrigOpcodePos;
    OpcodePositions NewOpcodePos;
    char PosToRecalculate[0x20];
    OpcodePositions Orig2newPosMap;

    void RegisterOrigOpCode(size_t opcode_cp);
};

// src: PC_PDB_2019 0x1420c4f50
void Tracer::RegisterOrigOpCode(size_t opcode_cp) {
    if (opcode_cp < CodeEnd) {
        CurrOffset = opcode_cp;
        OrigOpcodePos.PushBack(opcode_cp);
        Orig2newPosMap[opcode_cp] = MI.WordCodeSize;
    }
}

}} // namespace GFx::AS3
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_Tracer_RegisterOrigOpCode

// @f4 0x1420c4ff0  Scaleform/gfx/as3/as3_vm.cpp:897
namespace ns_Scaleform_GFx_AS3_VMAbcFile_RegisterScrips {
struct Object;
struct RefCounted;

struct GlobalObjectScript
{
    uint8_t unk00[0x20];
    uint32_t RefCount;
};
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(RefCounted*);

static inline void ReleaseRef(GlobalObjectScript* object)
{
    if (object && !((uintptr_t)object & 1)) {
        uint32_t count = object->RefCount;
        if ((count & 0x3fffff) != 0) {
            object->RefCount = count - 1;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal((RefCounted*)object);
        }
    }
}

struct MemoryHeap
{
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual void unk20() = 0;
    virtual void unk28() = 0;
    virtual void unk30() = 0;
    virtual void unk38() = 0;
    virtual void unk40() = 0;
    virtual void unk48() = 0;
    virtual GlobalObjectScript* unk50(uint32_t size, void* allocator) = 0;
};

struct GlobalObject
{
    virtual void ForEachChild_GC() = 0;
    virtual void unk08() = 0;
    virtual void Finalize_GC() = 0;
    virtual void SetProperty() = 0;
    virtual void GetProperty() = 0;
    virtual void GetDynamicProperty() = 0;
    virtual void HasProperty() = 0;
    virtual void GetDescendants() = 0;
    virtual void DeleteProperty() = 0;
    virtual void Call() = 0;
    virtual void ExecutePropertyUnsafe() = 0;
    virtual void AS3Constructor() = 0;
    virtual void Construct() = 0;
    virtual void InitInstance() = 0;
    virtual void AddDynamicSlotValuePair() = 0;
    virtual void GetNextPropertyName() = 0;
    virtual void GetNextDynPropIndex() = 0;
    virtual void GetNextPropertyValue() = 0;
    virtual void FindDynamicSlot() = 0;
    virtual void InitializeOnDemand() = 0;
    virtual void Execute() = 0;
};

struct VM
{
    uint8_t unk00[0x30];
    MemoryHeap* factory;
    uint8_t unk38[0x70];
    uint8_t flagA8;
    uint8_t unkA9[0x27];
    GlobalObject** deferredArray;
    uint64_t deferredCount;
};

struct AbcFile
{
    uint8_t unk00[0x140];
    void** scripts;
    uint64_t scriptCount;
};

struct VMAbcFile
{
    uint8_t unk00[0x28];
    VM* vm;
    uint8_t unk30[0x68];
    AbcFile* abc;
    uint8_t unkA0[8];
    uint64_t globalObjects;
    bool RegisterScrips(bool param);
};

struct LocalObject
{
    GlobalObjectScript* object;
};

GlobalObjectScript* Scaleform_GFx_AS3_InstanceTraits_fl_GlobalObjectScript_ctor(GlobalObjectScript* traits, VMAbcFile* file, VM* vm, void* scriptInfo);
LocalObject* Scaleform_GFx_AS3_InstanceTraits_fl_GlobalObjectScript_MakeInstance(GlobalObjectScript* script, LocalObject* out);
void Scaleform_GFx_AS3_VM_RegisterGlobalObject(Object*,void*);
void Scaleform_HashSetBase_Set_Instances(void* set, void* set2, GlobalObjectScript** object);
void Scaleform_GFx_AS3_Instances_fl_GlobalObjectScript_InitUserDefinedClassTraits(GlobalObjectScript* object);

bool VMAbcFile::RegisterScrips(bool to_execute)
{
    AbcFile* abc = this->abc;
    VM* vm = this->vm;
    uint64_t count = abc->scriptCount;

    for (uint64_t index = 0; index < count; ++index) {
        GlobalObjectScript* result = 0;
        void* scriptInfo = abc->scripts[index];
        GlobalObjectScript* traits = vm->factory->unk50(0x100, 0);
        if (traits) {
            GlobalObjectScript* created = Scaleform_GFx_AS3_InstanceTraits_fl_GlobalObjectScript_ctor(traits, this, vm, scriptInfo);
            if (created)
                result = created;
        }
        if (vm->flagA8) {
            ReleaseRef(result);
            return false;
        }
        LocalObject pickable;
        LocalObject* pick = Scaleform_GFx_AS3_InstanceTraits_fl_GlobalObjectScript_MakeInstance(result, &pickable);
        GlobalObjectScript* inst = pick->object;
        if (vm->flagA8) {
            ReleaseRef(inst);
            ReleaseRef(result);
            return false;
        }
        Scaleform_GFx_AS3_VM_RegisterGlobalObject((Object*)vm, inst);
        Scaleform_HashSetBase_Set_Instances(&globalObjects, &globalObjects, &inst);
        GlobalObjectScript* stable = inst;
        Scaleform_GFx_AS3_Instances_fl_GlobalObjectScript_InitUserDefinedClassTraits(stable);
        ReleaseRef(stable);
        ReleaseRef(result);
    }

    if (to_execute && count != 0) {
        GlobalObject* last = vm->deferredArray[vm->deferredCount - 1];
        last->Execute();
    }
    return vm->flagA8 == 0;
}
}   // namespace ns_Scaleform_GFx_AS3_VMAbcFile_RegisterScrips

// @f4 0x1420c51b0  Scaleform/gfx/as3/as3_traits.cpp:1463
namespace ns_Scaleform_GFx_AS3_ClassTraits_Traits_RegisterSlots {
namespace Scaleform {
namespace GFx {
namespace AS3 {

struct TypeInfo {
    unsigned __int64 Flags;        // +0x00
    unsigned int InstanceSize;     // +0x08
    unsigned short ClassMethodNum; // +0x0c
    const char* Name;              // +0x10
    const char* PkgName;           // +0x18
    const TypeInfo* Parent;        // +0x20
    const TypeInfo* Implements[1]; // +0x28
};

struct ClassInfo {
    const TypeInfo* Type;          // +0x00
    void* Factory;                 // +0x08
    const void* Members[4];        // +0x10..0x2f
};

struct ThunkInfo {
    char data[0x30];
};

extern const ClassInfo Scaleform_GFx_AS3_fl_ObjectCI;
extern const ThunkInfo ti_AS3_All[3];
extern const ThunkInfo f_AS3_All[3];
extern const char str_empty[];

class Traits {
protected:
    char pad00[0x58];
    unsigned __int64 SlotCount;

    void Add2VT(const ClassInfo& ci, const ThunkInfo& ti) throw();
public:
    void RegisterSlots();
};

void Traits::RegisterSlots() {
    for (unsigned int i = 0; i < 3; ++i) {
        Add2VT(Scaleform_GFx_AS3_fl_ObjectCI, ti_AS3_All[i]);
    }
    TypeInfo TNone = { 0, 0, 0, str_empty, str_empty, 0 };
    ClassInfo CNone = { &TNone, 0 };
    for (unsigned int i = 0; i < 3; ++i) {
        Add2VT(CNone, f_AS3_All[i]);
    }
    SlotCount += 6;
}

}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_Traits_RegisterSlots

// @f4 0x1420c5860  Scaleform/gfx/as3/as3_traits.cpp:1188
namespace ns_Scaleform_GFx_AS3_Traits_RegisterWithVT {
// src: PC_PDB_2019 0x1420c5860 (function name, parameter names)
// src: PDB 1.10.155 (class, struct, union, enumeration, member, method and enumerator names, layouts and template arguments of the stand-in types)
namespace Scaleform
{
    // src: PDB 1.10.155 (struct, members Data, Size and Policy; the array of the slot records)
    struct ArrayDefaultPolicy
    {
        unsigned __int64 Capacity;
    };

    // src: PDB 1.10.155 (class template, members Data, Size and Policy, GetSize, operator[])
    template <class T, int Tag, class PolicyType>
    class ArrayLH
    {
    public:
        unsigned __int64 GetSize() const { return Size; }
        T& operator[](unsigned __int64 index) { return Data[index]; }
        const T& operator[](unsigned __int64 index) const { return Data[index]; }

        T* Data;
        unsigned __int64 Size;
        PolicyType Policy;
    };

    namespace GFx
    {
        struct ASStringNode;

        // src: PDB 1.10.155 (class, member pNode, operator==)
        class ASString
        {
        public:
            bool operator==(const ASString& other) const { return pNode == other.pNode; }

            ASStringNode* pNode;
        };

        namespace AS3
        {
            class Object;
            class Traits;
            class Value;
            class VM;
            class VMAbcFile;

            namespace Abc
            {
                struct TraitInfo;
            }

            namespace ClassTraits
            {
                class Traits;
            }

            // src: PDB 1.10.155 (class template, base members RefCount; the gap holds the state word)
            class GASRefCountBase
            {
            public:
                virtual ~GASRefCountBase();

                unsigned char unknown008[0x18];
                mutable unsigned long RefCount;
            };

            namespace Instances
            {
                namespace fl
                {
                    // src: PDB 1.10.155 (class, base, members Kind, IsInterface, VMRef and Uri); the members after Uri
                    // are one gap
                    class Namespace : public GASRefCountBase
                    {
                    public:
                        __int64 Kind : 4;
                        unsigned __int64 IsInterface : 1;
                        VM& VMRef;
                        ASString Uri;
                        unsigned char unknown048[0x30];
                    };
                }
            }

            // src: PDB 1.10.155 (class template, member pObject)
            template <class T>
            class SPtr
            {
            public:
                T* GetPtr() const { return pObject; }
                T& operator*() const { return *pObject; }

            private:
                mutable T* pObject;
            };

            // src: PDB 1.10.155 (class, member Result, the constructors, the destructor)
            class CheckResult
            {
            public:
                CheckResult(bool result) : Result(result) {}
                CheckResult(const CheckResult& other) : Result(other.Result) {}
                ~CheckResult() {}

            private:
                bool Result;
            };

            // src: PDB 1.10.155 (class, member Index, the constructor, operator<, Get, IsValid)
            class AbsoluteIndex
            {
            public:
                explicit AbsoluteIndex(__int64 ind) : Index(ind) {}

                AbsoluteIndex& operator=(const AbsoluteIndex& other)
                {
                    Index = other.Index;
                    return *this;
                }
                bool operator<(unsigned __int64 other)
                {
                    return Index < 0 ? true : static_cast<unsigned __int64>(Index) < other;
                }
                unsigned long Get() const { return static_cast<unsigned long>(Index); }
                bool IsValid() const { return Index >= 0; }

            protected:
                __int64 Index;
            };

            // src: PDB 1.10.155 (class, the bit fields and members, the enumeration BindingType, IsValidCodeBT,
            // GetNamespace, GetBindingType)
            class SlotInfo
            {
            public:
                enum BindingType
                {
                    BT_Unknown = 0,
                    BT_ValueArray = 1,
                    BT_Value = 2,
                    BT_ObjectAS = 3,
                    BT_ObjectCpp = 4,
                    BT_Boolean = 5,
                    BT_Int = 6,
                    BT_UInt = 7,
                    BT_Number = 8,
                    BT_String = 9,
                    BT_ConstChar = 10,
                    BT_Code = 11,
                    BT_Get = 12,
                    BT_Set = 13,
                    BT_GetSet = 14
                };

                static bool IsValidCodeBT(BindingType bt) { return bt == BT_Unknown || bt >= BT_Code; }

                const Instances::fl::Namespace& GetNamespace() const { return *pNs; }
                BindingType GetBindingType() const { return static_cast<BindingType>(BindType); }

                long ReadOnly : 2;
                long DontEnum : 2;
                long DontDelete : 2;
                long Internal : 2;
                long CppBinding : 2;
                long BindType : 5;
                long ValueInd : 17;
                long Padding01;
                SPtr<const Instances::fl::Namespace> pNs;
                SPtr<const ClassTraits::Traits> CTraits;
                SPtr<VMAbcFile> File;
                const Abc::TraitInfo* TI;
            };

            // src: PDB 1.10.155 (class, members FirstOwnSlotNum, Parent, VArray and Set, the nested Pair, GetSlotInfo,
            // FindSlotInfoIndex)
            class Slots
            {
            public:
                const SlotInfo& GetSlotInfo(AbsoluteIndex ind) const
                {
                    if (ind < FirstOwnSlotNum)
                        return Parent->GetSlotInfo(ind);

                    return VArray[ind.Get() - FirstOwnSlotNum].Value;
                }

            protected:
                AbsoluteIndex FindSlotInfoIndex(const ASString& name, const Instances::fl::Namespace& ns) const;

            private:
                struct Pair
                {
                    SPtr<ASStringNode> Key;
                    __int64 Prev;
                    SlotInfo Value;
                };

                unsigned __int64 FirstOwnSlotNum;
                const Slots* Parent;
                ArrayLH<Pair, 332, ArrayDefaultPolicy> VArray;
                void* Set;
            };

            // src: PDB 1.10.155 (class, bases GASRefCountBase and Slots, members FirstOwnSlotInd, GetSlotInfo,
            // RegisterWithVT, Add2VT, UpdateVT, UpdateVT4IM and GetNewBT; the rest as gaps)
            class Traits : public GASRefCountBase, public Slots
            {
            public:
                const SlotInfo& GetSlotInfo(AbsoluteIndex ind) const { return Slots::GetSlotInfo(ind); }

            protected:
                CheckResult RegisterWithVT(const ASString& mn_name, const SlotInfo& nsi, const Value& v, SlotInfo::BindingType bt);

            private:
                void Add2VT(const ASString& mn_name, const Instances::fl::Namespace& mn_ns, const SlotInfo& nsi, const Value& v, SlotInfo::BindingType bt);
                void UpdateVT(const SlotInfo& si, const Value& v, SlotInfo::BindingType new_bt);
                void UpdateVT4IM(const ASString& mn_name, const Instances::fl::Namespace& mn_ns, const Value& v, SlotInfo::BindingType bt);
                static SlotInfo::BindingType GetNewBT(SlotInfo::BindingType bt, SlotInfo::BindingType new_bt);

                AbsoluteIndex FirstOwnSlotInd;
                unsigned char unknown060[0x68];
            };

            // src: PC_PDB_2019 0x1420a8f50 (function name, parameter names)
            // @f4-second-body 0x1420a8f50
            // written after the Scaleform GFx 4.3 source
            SlotInfo::BindingType Traits::GetNewBT(SlotInfo::BindingType bt, SlotInfo::BindingType new_bt)
            {
                if ((bt == SlotInfo::BT_Get && new_bt == SlotInfo::BT_Set) || (bt == SlotInfo::BT_Set && new_bt == SlotInfo::BT_Get))
                    bt = SlotInfo::BT_GetSet;

                return bt;
            }

            // src: PC_PDB_2019 0x1420c5860 (function name, parameter names)
            // written after the Scaleform GFx 4.3 source
            CheckResult Traits::RegisterWithVT(const ASString& mn_name, const SlotInfo& nsi, const Value& v, SlotInfo::BindingType bt)
            {
                bool registered = false;
                const Instances::fl::Namespace& nsRef = nsi.GetNamespace();
                AbsoluteIndex ind = FindSlotInfoIndex(mn_name, nsRef);

                if (ind.IsValid())
                {
                    // an overridden method
                    const SlotInfo& slotRec = GetSlotInfo(ind);
                    const SlotInfo::BindingType curType = slotRec.GetBindingType();

                    if (SlotInfo::IsValidCodeBT(curType))
                    {
                        const SlotInfo::BindingType mergedType = GetNewBT(curType, bt);

                        if (mergedType != bt)
                            Add2VT(mn_name, nsRef, slotRec, v, bt);
                        else
                        {
                            UpdateVT4IM(mn_name, nsRef, v, bt);

                            UpdateVT(slotRec, v, bt);
                        }

                        registered = true;
                    }
                }
                else
                {
                    Add2VT(mn_name, nsRef, nsi, v, bt);
                    registered = true;
                }

                return registered;
            }
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Traits_RegisterWithVT

// @f4 0x1420c59b0  Scaleform/gfx/as3/as3_gc.h:761
void Scaleform_GFx_AS3_RefCountCollector_328_ReinsertToList(int64_t self,int64_t pchild)
{
  if ((*(uint8_t *)(pchild + 0x23) & 1) != 0) {
    *(uint64_t *)(*(int64_t *)(pchild + 0x18) + 0x10) = *(uint64_t *)(pchild + 0x10);
    *(uint64_t *)(*(int64_t *)(pchild + 0x10) + 0x18) = *(uint64_t *)(pchild + 0x18);
    *(uint64_t *)(pchild + 0x18) =
         *(uint64_t *)(*(int64_t *)(*(int64_t *)(self + 0x80) + 0x10) + 0x18);
    *(uint64_t *)(pchild + 0x10) = *(uint64_t *)(*(int64_t *)(self + 0x80) + 0x10);
    *(int64_t *)(*(int64_t *)(*(int64_t *)(self + 0x80) + 0x10) + 0x18) = pchild;
    *(int64_t *)(*(int64_t *)(self + 0x80) + 0x10) = pchild;
  }
  return;
}

// @f4 0x1420c5a10  Scaleform/gfx/as3/as3_valuestack.h:165
namespace ns_Scaleform_GFx_AS3_VSBase_Release0 {
namespace Scaleform { namespace GFx { namespace AS3 {
class Value { public: unsigned __int64 storage[4]; };
class VSBase { public: Value* pCurrent; Value* pStack; void Release0(); };
// src: PC_PDB_2019 0x1420c5a10
void VSBase::Release0() { --pCurrent; }
} } }
}   // namespace ns_Scaleform_GFx_AS3_VSBase_Release0

// @f4 0x1420c5a20  Scaleform/kernel/sf_autoptr.h:68
namespace ns_Scaleform_AutoPtr_Release_Accelerometer {
struct Object;

struct Object
{
    void* m0; // +0x0
    unsigned char m8; // +0x8
};


void* Scaleform_AutoPtr_Release_Accelerometer(Object* apArg1)
{
    void* value = apArg1->m0;
    apArg1->m8 = 0;
    return value;
}
}   // namespace ns_Scaleform_AutoPtr_Release_Accelerometer

// @f4 0x1420c5a30  Scaleform/kernel/sf_autoptr.h:68
namespace ns_Scaleform_AutoPtr_Release_fl_external {
struct Object;

struct Object
{
    void* m0; // +0x0
    unsigned char m8; // +0x8
};


void* Scaleform_AutoPtr_Release_fl_external(Object* apArg1)
{
    void* value = apArg1->m0;
    apArg1->m8 = 0;
    return value;
}
}   // namespace ns_Scaleform_AutoPtr_Release_fl_external

// @f4 0x1420c5a40  Scaleform/kernel/sf_autoptr.h:68
namespace ns_Scaleform_AutoPtr_Release_Geolocation {
struct Object;

struct Object
{
    void* m0; // +0x0
    unsigned char m8; // +0x8
};


void* Scaleform_AutoPtr_Release_Geolocation(Object* apArg1)
{
    void* value = apArg1->m0;
    apArg1->m8 = 0;
    return value;
}
}   // namespace ns_Scaleform_AutoPtr_Release_Geolocation

// @f4 0x1420c5a50  Scaleform/kernel/sf_autoptr.h:68
namespace ns_Scaleform_AutoPtr_Release_WeakPtr {
struct Object;

struct Object
{
    void* m0; // +0x0
    unsigned char m8; // +0x8
};


void* Scaleform_AutoPtr_Release_WeakPtr(Object* apArg1)
{
    void* value = apArg1->m0;
    apArg1->m8 = 0;
    return value;
}
}   // namespace ns_Scaleform_AutoPtr_Release_WeakPtr

// @f4 0x1420c5a60  Scaleform/kernel/sf_autoptr.h:68
namespace ns_Scaleform_AutoPtr_Release_ArrayPOD {
struct Object;

struct Object
{
    void* m0; // +0x0
    unsigned char m8; // +0x8
};


void* Scaleform_AutoPtr_Release_ArrayPOD(Object* apArg1)
{
    void* value = apArg1->m0;
    apArg1->m8 = 0;
    return value;
}
}   // namespace ns_Scaleform_AutoPtr_Release_ArrayPOD

// @f4 0x1420c5a70  Scaleform/kernel/sf_autoptr.h:68
namespace ns_Scaleform_AutoPtr_Scaleform_GFx_AS3_ASVM_Release {
struct Object;

struct Object
{
    void* m0; // +0x0
    unsigned char m8; // +0x8
};


void* Scaleform_AutoPtr_Scaleform_GFx_AS3_ASVM_Release(Object* apArg1)
{
    void* value = apArg1->m0;
    apArg1->m8 = 0;
    return value;
}
}   // namespace ns_Scaleform_AutoPtr_Scaleform_GFx_AS3_ASVM_Release

// @f4 0x1420c5a80  Scaleform/kernel/sf_autoptr.h:68
namespace ns_Scaleform_AutoPtr_Scaleform_GFx_AS3_Abc_Reader_Release {
struct Object;

struct Object
{
    void* m0; // +0x0
    unsigned char m8; // +0x8
};


void* Scaleform_AutoPtr_Scaleform_GFx_AS3_Abc_Reader_Release(Object* apArg1)
{
    void* value = apArg1->m0;
    apArg1->m8 = 0;
    return value;
}
}   // namespace ns_Scaleform_AutoPtr_Scaleform_GFx_AS3_Abc_Reader_Release

// @f4 0x1420c5a90  Scaleform/kernel/sf_autoptr.h:68
namespace ns_Scaleform_AutoPtr_Scaleform_GFx_AS3_VTable_Release {
struct Object;

struct Object
{
    void* m0; // +0x0
    unsigned char m8; // +0x8
};


void* Scaleform_AutoPtr_Scaleform_GFx_AS3_VTable_Release(Object* apArg1)
{
    void* value = apArg1->m0;
    apArg1->m8 = 0;
    return value;
}
}   // namespace ns_Scaleform_AutoPtr_Scaleform_GFx_AS3_VTable_Release

// @f4 0x1420c5aa0  Scaleform/gfx/as3/as3_gc.h:583
namespace ns_Scaleform_GFx_AS3_RefCountBaseGC_328_Release {
struct RefCounted;

struct Counter
{
    uint8_t unk00[0x20];
    uint32_t count;
};
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(RefCounted*);

void Scaleform_GFx_AS3_RefCountBaseGC_328_Release(Counter* self)
{
    uint32_t count = self->count;
    if ((count & 0x3fffff) != 0)
    {
        self->count = count - 1;
        Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal((RefCounted*)self);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_RefCountBaseGC_328_Release

// @f4 0x1420c5ac0  Scaleform/gfx/as3/abc/as3_abc_type.h:310
namespace ns_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Instances_fl_Namespace_Release_AS3_All {
// src: PC_PDB_2019 0x1420c5ac0 (Scaleform::GFx::AS3, SPtr, Instances::fl::Namespace: names in the target's decorated
// name), 0x1420c5aa0 (RefCountBaseGC::Release), 0x1420b51d0 (IsRefCntZero), 0x14208b530 (Decrement),
// 0x1420c6790 (ReleaseInternal)
// src: PDB 1.10.155 (GASRefCountBase, the RefCount field and SPtr's pObject field)
namespace Scaleform
{
namespace GFx
{
namespace AS3
{

template <class T> class SPtr;

template <int>
class RefCountBaseGC
{
    // SPtr is a friend: it calls RefCountBaseGC's private members (inferred from the access).
    template <class C> friend class SPtr;

private:
    bool IsRefCntZero() const { return (RefCount & 0x3fffff) == 0; }
    unsigned int Decrement() const { return --RefCount & 0x3fffff; }
    void ReleaseInternal() const;

    void Release() const
    {
        if (IsRefCntZero())
            return;
        Decrement();
        ReleaseInternal();
    }

    uint8_t unknown000[0x20];
    mutable unsigned long RefCount;
};

class GASRefCountBase : public RefCountBaseGC<328>
{
};

namespace Instances
{
namespace fl
{
class Namespace : public GASRefCountBase
{
};
}
}

template <class T>
class SPtr
{
private:
    void Release();

    T* pObject;
};

template <>
void SPtr<const Instances::fl::Namespace>::Release()
{
    if (pObject)
    {
        if ((uintptr_t)pObject & 1)
            pObject = (const Instances::fl::Namespace*)((uintptr_t)pObject - 1);
        else
            pObject->Release();
    }
}

}
}
}
}   // namespace ns_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Instances_fl_Namespace_Release_AS3_All

// @f4 0x1420c5af0  Scaleform/gfx/as3/abc/as3_abc_type.h:310
namespace ns_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Traits_Release_AS3_All {
// src: PC_PDB_2019 0x1420c5af0

namespace Scaleform {
namespace GFx {
namespace AS3 {
template <int N>
class RefCountBaseGC {
public:
    uint8_t unk00[0x20];
    uint32_t RefCount;

    void Release() const {
        if (RefCount & 0x3FFFFFu) {
            const_cast<RefCountBaseGC<N>*>(this)->RefCount = RefCount - 1;
            ReleaseInternal();
        }
    }
private:
    void ReleaseInternal() const;
};
} // namespace AS3
} // namespace GFx
} // namespace Scaleform

void target(const Scaleform::GFx::AS3::RefCountBaseGC<328>** self) {
    const Scaleform::GFx::AS3::RefCountBaseGC<328>* pObj = *self;
    if (pObj) {
        if (reinterpret_cast<uintptr_t>(pObj) & 1) {
            *self = reinterpret_cast<const Scaleform::GFx::AS3::RefCountBaseGC<328>*>(reinterpret_cast<uintptr_t>(pObj) - 1);
        } else {
            pObj->Release();
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Traits_Release_AS3_All

// @f4 0x1420c5b20  Scaleform/gfx/as3/abc/as3_abc_type.h:310
namespace ns_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_ClassTraits_Traits_Release_AS3_All {
// src: PC_PDB_2019 0x1420c5b20

namespace Scaleform {
namespace GFx {
namespace AS3 {
template <int N>
class RefCountBaseGC {
public:
    uint8_t unk00[0x20];
    uint32_t RefCount;

    void Release() const {
        if (RefCount & 0x3FFFFFu) {
            const_cast<RefCountBaseGC<N>*>(this)->RefCount = RefCount - 1;
            ReleaseInternal();
        }
    }
private:
    void ReleaseInternal() const;
};
} // namespace AS3
} // namespace GFx
} // namespace Scaleform

void target(const Scaleform::GFx::AS3::RefCountBaseGC<328>** self) {
    const Scaleform::GFx::AS3::RefCountBaseGC<328>* pObj = *self;
    if (pObj) {
        if (reinterpret_cast<uintptr_t>(pObj) & 1) {
            *self = reinterpret_cast<const Scaleform::GFx::AS3::RefCountBaseGC<328>*>(reinterpret_cast<uintptr_t>(pObj) - 1);
        } else {
            pObj->Release();
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_ClassTraits_Traits_Release_AS3_All

// @f4 0x1420c5b50  Scaleform/gfx/as3/abc/as3_abc_type.h:310
namespace ns_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_ASStringNode_Release {
struct Counter;

struct RefCounted
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    long refCount;
};

struct Handle
{
    uintptr_t value;
};
void Scaleform_GFx_ASStringNode_ReleaseNode(Counter*);

void Scaleform_GFx_AS3_SPtr_Scaleform_GFx_ASStringNode_Release(Handle* handle)
{
    uintptr_t value = handle->value;
    if (value == 0)
        return;

    if (value & 1)
    {
        handle->value = value - 1;
        return;
    }

    RefCounted* object = (RefCounted*)value;
    if (--object->refCount == 0)
        Scaleform_GFx_ASStringNode_ReleaseNode((Counter*)object);
}
}   // namespace ns_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_ASStringNode_Release

// @f4 0x1420c5b80  Scaleform/gfx/as3/abc/as3_abc_type.h:310
namespace ns_Scaleform_GFx_AS3_SPtr_Release_ClassTraits_fl_system_ApplicationDomain {
// src: PC_PDB_2019 0x1420c5b80

namespace Scaleform {
namespace GFx {
namespace AS3 {
template <int N>
class RefCountBaseGC {
public:
    uint8_t unk00[0x20];
    uint32_t RefCount;

    void Release() const {
        if (RefCount & 0x3FFFFFu) {
            const_cast<RefCountBaseGC<N>*>(this)->RefCount = RefCount - 1;
            ReleaseInternal();
        }
    }
private:
    void ReleaseInternal() const;
};
} // namespace AS3
} // namespace GFx
} // namespace Scaleform

void target(const Scaleform::GFx::AS3::RefCountBaseGC<328>** self) {
    const Scaleform::GFx::AS3::RefCountBaseGC<328>* pObj = *self;
    if (pObj) {
        if (reinterpret_cast<uintptr_t>(pObj) & 1) {
            *self = reinterpret_cast<const Scaleform::GFx::AS3::RefCountBaseGC<328>*>(reinterpret_cast<uintptr_t>(pObj) - 1);
        } else {
            pObj->Release();
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_SPtr_Release_ClassTraits_fl_system_ApplicationDomain

// @f4 0x1420c5bb0  Scaleform/gfx/as3/abc/as3_abc_type.h:310
namespace ns_Scaleform_GFx_AS3_SPtr_Release_Instances_fl_system_ApplicationDomain {
// src: PC_PDB_2019 0x1420c5bb0

namespace Scaleform {
namespace GFx {
namespace AS3 {
template <int N>
class RefCountBaseGC {
public:
    uint8_t unk00[0x20];
    uint32_t RefCount;

    void Release() const {
        if (RefCount & 0x3FFFFFu) {
            const_cast<RefCountBaseGC<N>*>(this)->RefCount = RefCount - 1;
            ReleaseInternal();
        }
    }
private:
    void ReleaseInternal() const;
};
} // namespace AS3
} // namespace GFx
} // namespace Scaleform

void target(const Scaleform::GFx::AS3::RefCountBaseGC<328>** self) {
    const Scaleform::GFx::AS3::RefCountBaseGC<328>* pObj = *self;
    if (pObj) {
        if (reinterpret_cast<uintptr_t>(pObj) & 1) {
            *self = reinterpret_cast<const Scaleform::GFx::AS3::RefCountBaseGC<328>*>(reinterpret_cast<uintptr_t>(pObj) - 1);
        } else {
            pObj->Release();
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_SPtr_Release_Instances_fl_system_ApplicationDomain

// @f4 0x1420c5be0  Scaleform/gfx/as3/abc/as3_abc_type.h:310
namespace ns_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_ClassTraits_fl_Array_Release {
// src: PC_PDB_2019 0x1420c5be0

namespace Scaleform {
namespace GFx {
namespace AS3 {
template <int N>
class RefCountBaseGC {
public:
    uint8_t unk00[0x20];
    uint32_t RefCount;

    void Release() const {
        if (RefCount & 0x3FFFFFu) {
            const_cast<RefCountBaseGC<N>*>(this)->RefCount = RefCount - 1;
            ReleaseInternal();
        }
    }
private:
    void ReleaseInternal() const;
};
} // namespace AS3
} // namespace GFx
} // namespace Scaleform

void target(const Scaleform::GFx::AS3::RefCountBaseGC<328>** self) {
    const Scaleform::GFx::AS3::RefCountBaseGC<328>* pObj = *self;
    if (pObj) {
        if (reinterpret_cast<uintptr_t>(pObj) & 1) {
            *self = reinterpret_cast<const Scaleform::GFx::AS3::RefCountBaseGC<328>*>(reinterpret_cast<uintptr_t>(pObj) - 1);
        } else {
            pObj->Release();
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_ClassTraits_fl_Array_Release

// @f4 0x1420c5c10  Scaleform/gfx/as3/abc/as3_abc_type.h:310
namespace ns_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Instances_fl_Array_Release {
// src: PC_PDB_2019 0x1420c5c10

namespace Scaleform {
namespace GFx {
namespace AS3 {
template <int N>
class RefCountBaseGC {
public:
    uint8_t unk00[0x20];
    uint32_t RefCount;

    void Release() const {
        if (RefCount & 0x3FFFFFu) {
            const_cast<RefCountBaseGC<N>*>(this)->RefCount = RefCount - 1;
            ReleaseInternal();
        }
    }
private:
    void ReleaseInternal() const;
};
} // namespace AS3
} // namespace GFx
} // namespace Scaleform

void target(const Scaleform::GFx::AS3::RefCountBaseGC<328>** self) {
    const Scaleform::GFx::AS3::RefCountBaseGC<328>* pObj = *self;
    if (pObj) {
        if (reinterpret_cast<uintptr_t>(pObj) & 1) {
            *self = reinterpret_cast<const Scaleform::GFx::AS3::RefCountBaseGC<328>*>(reinterpret_cast<uintptr_t>(pObj) - 1);
        } else {
            pObj->Release();
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Instances_fl_Array_Release

// @f4 0x1420c5c40  Scaleform/gfx/as3/abc/as3_abc_type.h:310
namespace ns_Scaleform_GFx_AS3_SPtr_Release_BitmapData {
// src: PC_PDB_2019 0x1420c5c40

namespace Scaleform {
namespace GFx {
namespace AS3 {
template <int N>
class RefCountBaseGC {
public:
    uint8_t unk00[0x20];
    uint32_t RefCount;

    void Release() const {
        if (RefCount & 0x3FFFFFu) {
            const_cast<RefCountBaseGC<N>*>(this)->RefCount = RefCount - 1;
            ReleaseInternal();
        }
    }
private:
    void ReleaseInternal() const;
};
} // namespace AS3
} // namespace GFx
} // namespace Scaleform

void target(const Scaleform::GFx::AS3::RefCountBaseGC<328>** self) {
    const Scaleform::GFx::AS3::RefCountBaseGC<328>* pObj = *self;
    if (pObj) {
        if (reinterpret_cast<uintptr_t>(pObj) & 1) {
            *self = reinterpret_cast<const Scaleform::GFx::AS3::RefCountBaseGC<328>*>(reinterpret_cast<uintptr_t>(pObj) - 1);
        } else {
            pObj->Release();
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_SPtr_Release_BitmapData

// @f4 0x1420c5c70  Scaleform/gfx/as3/abc/as3_abc_type.h:310
namespace ns_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_ClassTraits_fl_Boolean_Release {
// src: PC_PDB_2019 0x1420c5c70

namespace Scaleform {
namespace GFx {
namespace AS3 {
template <int N>
class RefCountBaseGC {
public:
    uint8_t unk00[0x20];
    uint32_t RefCount;

    void Release() const {
        if (RefCount & 0x3FFFFFu) {
            const_cast<RefCountBaseGC<N>*>(this)->RefCount = RefCount - 1;
            ReleaseInternal();
        }
    }
private:
    void ReleaseInternal() const;
};
} // namespace AS3
} // namespace GFx
} // namespace Scaleform

void target(const Scaleform::GFx::AS3::RefCountBaseGC<328>** self) {
    const Scaleform::GFx::AS3::RefCountBaseGC<328>* pObj = *self;
    if (pObj) {
        if (reinterpret_cast<uintptr_t>(pObj) & 1) {
            *self = reinterpret_cast<const Scaleform::GFx::AS3::RefCountBaseGC<328>*>(reinterpret_cast<uintptr_t>(pObj) - 1);
        } else {
            pObj->Release();
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_ClassTraits_fl_Boolean_Release

// @f4 0x1420c5ca0  Scaleform/gfx/as3/abc/as3_abc_type.h:310
namespace ns_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_ClassTraits_fl_Catch_Release {
// src: PC_PDB_2019 0x1420c5ca0

namespace Scaleform {
namespace GFx {
namespace AS3 {
template <int N>
class RefCountBaseGC {
public:
    uint8_t unk00[0x20];
    uint32_t RefCount;

    void Release() const {
        if (RefCount & 0x3FFFFFu) {
            const_cast<RefCountBaseGC<N>*>(this)->RefCount = RefCount - 1;
            ReleaseInternal();
        }
    }
private:
    void ReleaseInternal() const;
};
} // namespace AS3
} // namespace GFx
} // namespace Scaleform

void target(const Scaleform::GFx::AS3::RefCountBaseGC<328>** self) {
    const Scaleform::GFx::AS3::RefCountBaseGC<328>* pObj = *self;
    if (pObj) {
        if (reinterpret_cast<uintptr_t>(pObj) & 1) {
            *self = reinterpret_cast<const Scaleform::GFx::AS3::RefCountBaseGC<328>*>(reinterpret_cast<uintptr_t>(pObj) - 1);
        } else {
            pObj->Release();
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_ClassTraits_fl_Catch_Release

// @f4 0x1420c5cd0  Scaleform/gfx/as3/abc/as3_abc_type.h:310
namespace ns_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_InstanceTraits_fl_Catch_Release {
// src: PC_PDB_2019 0x1420c5cd0

namespace Scaleform {
namespace GFx {
namespace AS3 {
template <int N>
class RefCountBaseGC {
public:
    uint8_t unk00[0x20];
    uint32_t RefCount;

    void Release() const {
        if (RefCount & 0x3FFFFFu) {
            const_cast<RefCountBaseGC<N>*>(this)->RefCount = RefCount - 1;
            ReleaseInternal();
        }
    }
private:
    void ReleaseInternal() const;
};
} // namespace AS3
} // namespace GFx
} // namespace Scaleform

void target(const Scaleform::GFx::AS3::RefCountBaseGC<328>** self) {
    const Scaleform::GFx::AS3::RefCountBaseGC<328>* pObj = *self;
    if (pObj) {
        if (reinterpret_cast<uintptr_t>(pObj) & 1) {
            *self = reinterpret_cast<const Scaleform::GFx::AS3::RefCountBaseGC<328>*>(reinterpret_cast<uintptr_t>(pObj) - 1);
        } else {
            pObj->Release();
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_InstanceTraits_fl_Catch_Release

// @f4 0x1420c5d00  Scaleform/gfx/as3/abc/as3_abc_type.h:310
namespace ns_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Class_Release {
// src: PC_PDB_2019 0x1420c5d00

namespace Scaleform {
namespace GFx {
namespace AS3 {
template <int N>
class RefCountBaseGC {
public:
    uint8_t unk00[0x20];
    uint32_t RefCount;

    void Release() const {
        if (RefCount & 0x3FFFFFu) {
            const_cast<RefCountBaseGC<N>*>(this)->RefCount = RefCount - 1;
            ReleaseInternal();
        }
    }
private:
    void ReleaseInternal() const;
};
} // namespace AS3
} // namespace GFx
} // namespace Scaleform

void target(const Scaleform::GFx::AS3::RefCountBaseGC<328>** self) {
    const Scaleform::GFx::AS3::RefCountBaseGC<328>* pObj = *self;
    if (pObj) {
        if (reinterpret_cast<uintptr_t>(pObj) & 1) {
            *self = reinterpret_cast<const Scaleform::GFx::AS3::RefCountBaseGC<328>*>(reinterpret_cast<uintptr_t>(pObj) - 1);
        } else {
            pObj->Release();
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Class_Release

// @f4 0x1420c5d30  Scaleform/gfx/as3/abc/as3_abc_type.h:310
namespace ns_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_ClassTraits_ClassClass_Release {
// src: PC_PDB_2019 0x1420c5d30

namespace Scaleform {
namespace GFx {
namespace AS3 {
template <int N>
class RefCountBaseGC {
public:
    uint8_t unk00[0x20];
    uint32_t RefCount;

    void Release() const {
        if (RefCount & 0x3FFFFFu) {
            const_cast<RefCountBaseGC<N>*>(this)->RefCount = RefCount - 1;
            ReleaseInternal();
        }
    }
private:
    void ReleaseInternal() const;
};
} // namespace AS3
} // namespace GFx
} // namespace Scaleform

void target(const Scaleform::GFx::AS3::RefCountBaseGC<328>** self) {
    const Scaleform::GFx::AS3::RefCountBaseGC<328>* pObj = *self;
    if (pObj) {
        if (reinterpret_cast<uintptr_t>(pObj) & 1) {
            *self = reinterpret_cast<const Scaleform::GFx::AS3::RefCountBaseGC<328>*>(reinterpret_cast<uintptr_t>(pObj) - 1);
        } else {
            pObj->Release();
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_ClassTraits_ClassClass_Release

// @f4 0x1420c5d60  Scaleform/gfx/as3/abc/as3_abc_type.h:310
namespace ns_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_DisplayObject_Release {
struct Outer;
void Scaleform_RefCountNTSImpl_Release(Outer*);

struct Handle
{
    uintptr_t value;
};

void Scaleform_GFx_AS3_SPtr_Scaleform_GFx_DisplayObject_Release(Handle* handle)
{
    uintptr_t value = handle->value;
    if (value == 0)
        return;
    if (value & 1)
    {
        handle->value = value - 1;
        return;
    }
    Scaleform_RefCountNTSImpl_Release((Outer*)(value));
}
}   // namespace ns_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_DisplayObject_Release

// @f4 0x1420c5d80  Scaleform/gfx/as3/abc/as3_abc_type.h:310
namespace ns_Scaleform_GFx_AS3_SPtr_Release_DisplayObject {
// src: PC_PDB_2019 0x1420c5d80

namespace Scaleform {
namespace GFx {
namespace AS3 {
template <int N>
class RefCountBaseGC {
public:
    uint8_t unk00[0x20];
    uint32_t RefCount;

    void Release() const {
        if (RefCount & 0x3FFFFFu) {
            const_cast<RefCountBaseGC<N>*>(this)->RefCount = RefCount - 1;
            ReleaseInternal();
        }
    }
private:
    void ReleaseInternal() const;
};
} // namespace AS3
} // namespace GFx
} // namespace Scaleform

void target(const Scaleform::GFx::AS3::RefCountBaseGC<328>** self) {
    const Scaleform::GFx::AS3::RefCountBaseGC<328>* pObj = *self;
    if (pObj) {
        if (reinterpret_cast<uintptr_t>(pObj) & 1) {
            *self = reinterpret_cast<const Scaleform::GFx::AS3::RefCountBaseGC<328>*>(reinterpret_cast<uintptr_t>(pObj) - 1);
        } else {
            pObj->Release();
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_SPtr_Release_DisplayObject

// @f4 0x1420c5db0  Scaleform/gfx/as3/abc/as3_abc_type.h:310
namespace ns_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_ClassTraits_fl_Domain_Release {
// src: PC_PDB_2019 0x1420c5db0

namespace Scaleform {
namespace GFx {
namespace AS3 {
template <int N>
class RefCountBaseGC {
public:
    uint8_t unk00[0x20];
    uint32_t RefCount;

    void Release() const {
        if (RefCount & 0x3FFFFFu) {
            const_cast<RefCountBaseGC<N>*>(this)->RefCount = RefCount - 1;
            ReleaseInternal();
        }
    }
private:
    void ReleaseInternal() const;
};
} // namespace AS3
} // namespace GFx
} // namespace Scaleform

void target(const Scaleform::GFx::AS3::RefCountBaseGC<328>** self) {
    const Scaleform::GFx::AS3::RefCountBaseGC<328>* pObj = *self;
    if (pObj) {
        if (reinterpret_cast<uintptr_t>(pObj) & 1) {
            *self = reinterpret_cast<const Scaleform::GFx::AS3::RefCountBaseGC<328>*>(reinterpret_cast<uintptr_t>(pObj) - 1);
        } else {
            pObj->Release();
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_ClassTraits_fl_Domain_Release

// @f4 0x1420c5de0  Scaleform/gfx/as3/abc/as3_abc_type.h:310
namespace ns_Scaleform_GFx_AS3_SPtr_Release_Event {
// src: PC_PDB_2019 0x1420c5de0

namespace Scaleform {
namespace GFx {
namespace AS3 {
template <int N>
class RefCountBaseGC {
public:
    uint8_t unk00[0x20];
    uint32_t RefCount;

    void Release() const {
        if (RefCount & 0x3FFFFFu) {
            const_cast<RefCountBaseGC<N>*>(this)->RefCount = RefCount - 1;
            ReleaseInternal();
        }
    }
private:
    void ReleaseInternal() const;
};
} // namespace AS3
} // namespace GFx
} // namespace Scaleform

void target(const Scaleform::GFx::AS3::RefCountBaseGC<328>** self) {
    const Scaleform::GFx::AS3::RefCountBaseGC<328>* pObj = *self;
    if (pObj) {
        if (reinterpret_cast<uintptr_t>(pObj) & 1) {
            *self = reinterpret_cast<const Scaleform::GFx::AS3::RefCountBaseGC<328>*>(reinterpret_cast<uintptr_t>(pObj) - 1);
        } else {
            pObj->Release();
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_SPtr_Release_Event

// @f4 0x1420c5e10  Scaleform/gfx/as3/abc/as3_abc_type.h:310
namespace ns_Scaleform_GFx_AS3_SPtr_Release_FocusEvent {
// src: PC_PDB_2019 0x1420c5e10

namespace Scaleform {
namespace GFx {
namespace AS3 {
template <int N>
class RefCountBaseGC {
public:
    uint8_t unk00[0x20];
    uint32_t RefCount;

    void Release() const {
        if (RefCount & 0x3FFFFFu) {
            const_cast<RefCountBaseGC<N>*>(this)->RefCount = RefCount - 1;
            ReleaseInternal();
        }
    }
private:
    void ReleaseInternal() const;
};
} // namespace AS3
} // namespace GFx
} // namespace Scaleform

void target(const Scaleform::GFx::AS3::RefCountBaseGC<328>** self) {
    const Scaleform::GFx::AS3::RefCountBaseGC<328>* pObj = *self;
    if (pObj) {
        if (reinterpret_cast<uintptr_t>(pObj) & 1) {
            *self = reinterpret_cast<const Scaleform::GFx::AS3::RefCountBaseGC<328>*>(reinterpret_cast<uintptr_t>(pObj) - 1);
        } else {
            pObj->Release();
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_SPtr_Release_FocusEvent

// @f4 0x1420c5e40  Scaleform/gfx/as3/abc/as3_abc_type.h:310
namespace ns_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_ClassTraits_Function_Release {
// src: PC_PDB_2019 0x1420c5e40

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
namespace InstanceTraits
{
class Function;
}

template <int N>
class RefCountBaseGC
{
public:
    virtual ~RefCountBaseGC();

private:
    template <class>
    friend class SPtr;

    void ReleaseRef()
    {
        if ((RefCount & 0x3FFFFF) != 0)
        {
            --RefCount;
            ReleaseInternal();
        }
    }

    void ReleaseInternal() const;

    void* pCollector;
    void* pPrev;
    void* pNext;
    unsigned int RefCount;
};

namespace InstanceTraits
{
class Function : public RefCountBaseGC<328>
{
};
}

template <class T>
class SPtr
{
private:
    void Release();

    T* pObject;
};

template <class T>
void SPtr<T>::Release()
{
    if (!pObject)
        return;
    if ((unsigned __int64)pObject & 1)
    {
        pObject = (T*)((unsigned __int64)pObject - 1);
        return;
    }
    pObject->ReleaseRef();
}

template class SPtr<InstanceTraits::Function>;
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_ClassTraits_Function_Release

// @f4 0x1420c5e70  Scaleform/gfx/as3/abc/as3_abc_type.h:310
namespace ns_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_InstanceTraits_Function_Release {
// src: PC_PDB_2019 0x1420c5e70

namespace Scaleform {
namespace GFx {
namespace AS3 {
template <int N>
class RefCountBaseGC {
public:
    uint8_t unk00[0x20];
    uint32_t RefCount;

    void Release() const {
        if (RefCount & 0x3FFFFFu) {
            const_cast<RefCountBaseGC<N>*>(this)->RefCount = RefCount - 1;
            ReleaseInternal();
        }
    }
private:
    void ReleaseInternal() const;
};
} // namespace AS3
} // namespace GFx
} // namespace Scaleform

void target(const Scaleform::GFx::AS3::RefCountBaseGC<328>** self) {
    const Scaleform::GFx::AS3::RefCountBaseGC<328>* pObj = *self;
    if (pObj) {
        if (reinterpret_cast<uintptr_t>(pObj) & 1) {
            *self = reinterpret_cast<const Scaleform::GFx::AS3::RefCountBaseGC<328>*>(reinterpret_cast<uintptr_t>(pObj) - 1);
        } else {
            pObj->Release();
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_InstanceTraits_Function_Release

// @f4 0x1420c5ea0  Scaleform/gfx/as3/abc/as3_abc_type.h:310
namespace ns_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_GASRefCountBase_Release {
// src: PC_PDB_2019 0x1420c5ea0

namespace Scaleform {
namespace GFx {
namespace AS3 {
template <int N>
class RefCountBaseGC {
public:
    uint8_t unk00[0x20];
    uint32_t RefCount;

    void Release() const {
        if (RefCount & 0x3FFFFFu) {
            const_cast<RefCountBaseGC<N>*>(this)->RefCount = RefCount - 1;
            ReleaseInternal();
        }
    }
private:
    void ReleaseInternal() const;
};
} // namespace AS3
} // namespace GFx
} // namespace Scaleform

void target(const Scaleform::GFx::AS3::RefCountBaseGC<328>** self) {
    const Scaleform::GFx::AS3::RefCountBaseGC<328>* pObj = *self;
    if (pObj) {
        if (reinterpret_cast<uintptr_t>(pObj) & 1) {
            *self = reinterpret_cast<const Scaleform::GFx::AS3::RefCountBaseGC<328>*>(reinterpret_cast<uintptr_t>(pObj) - 1);
        } else {
            pObj->Release();
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_GASRefCountBase_Release

// @f4 0x1420c5ed0  Scaleform/gfx/as3/abc/as3_abc_type.h:310
namespace ns_Scaleform_GFx_AS3_SPtr_Release_GlobalObject {
// src: PC_PDB_2019 0x1420c5ed0

namespace Scaleform {
namespace GFx {
namespace AS3 {
template <int N>
class RefCountBaseGC {
public:
    uint8_t unk00[0x20];
    uint32_t RefCount;

    void Release() const {
        if (RefCount & 0x3FFFFFu) {
            const_cast<RefCountBaseGC<N>*>(this)->RefCount = RefCount - 1;
            ReleaseInternal();
        }
    }
private:
    void ReleaseInternal() const;
};
} // namespace AS3
} // namespace GFx
} // namespace Scaleform

void target(const Scaleform::GFx::AS3::RefCountBaseGC<328>** self) {
    const Scaleform::GFx::AS3::RefCountBaseGC<328>* pObj = *self;
    if (pObj) {
        if (reinterpret_cast<uintptr_t>(pObj) & 1) {
            *self = reinterpret_cast<const Scaleform::GFx::AS3::RefCountBaseGC<328>*>(reinterpret_cast<uintptr_t>(pObj) - 1);
        } else {
            pObj->Release();
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_SPtr_Release_GlobalObject

// @f4 0x1420c5f00  Scaleform/gfx/as3/abc/as3_abc_type.h:310
namespace ns_Scaleform_GFx_AS3_SPtr_Release_GlobalObjectCPP {
// src: PC_PDB_2019 0x1420c5f00

namespace Scaleform {
namespace GFx {
namespace AS3 {
template <int N>
class RefCountBaseGC {
public:
    uint8_t unk00[0x20];
    uint32_t RefCount;

    void Release() const {
        if (RefCount & 0x3FFFFFu) {
            const_cast<RefCountBaseGC<N>*>(this)->RefCount = RefCount - 1;
            ReleaseInternal();
        }
    }
private:
    void ReleaseInternal() const;
};
} // namespace AS3
} // namespace GFx
} // namespace Scaleform

void target(const Scaleform::GFx::AS3::RefCountBaseGC<328>** self) {
    const Scaleform::GFx::AS3::RefCountBaseGC<328>* pObj = *self;
    if (pObj) {
        if (reinterpret_cast<uintptr_t>(pObj) & 1) {
            *self = reinterpret_cast<const Scaleform::GFx::AS3::RefCountBaseGC<328>*>(reinterpret_cast<uintptr_t>(pObj) - 1);
        } else {
            pObj->Release();
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_SPtr_Release_GlobalObjectCPP

// @f4 0x1420c5f30  Scaleform/gfx/as3/abc/as3_abc_type.h:310
namespace ns_Scaleform_GFx_AS3_SPtr_Release_InstanceTraits_GlobalObjectScript {
// src: PC_PDB_2019 0x1420c5f30

namespace Scaleform {
namespace GFx {
namespace AS3 {
template <int N>
class RefCountBaseGC {
public:
    uint8_t unk00[0x20];
    uint32_t RefCount;

    void Release() const {
        if (RefCount & 0x3FFFFFu) {
            const_cast<RefCountBaseGC<N>*>(this)->RefCount = RefCount - 1;
            ReleaseInternal();
        }
    }
private:
    void ReleaseInternal() const;
};
} // namespace AS3
} // namespace GFx
} // namespace Scaleform

void target(const Scaleform::GFx::AS3::RefCountBaseGC<328>** self) {
    const Scaleform::GFx::AS3::RefCountBaseGC<328>* pObj = *self;
    if (pObj) {
        if (reinterpret_cast<uintptr_t>(pObj) & 1) {
            *self = reinterpret_cast<const Scaleform::GFx::AS3::RefCountBaseGC<328>*>(reinterpret_cast<uintptr_t>(pObj) - 1);
        } else {
            pObj->Release();
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_SPtr_Release_InstanceTraits_GlobalObjectScript

// @f4 0x1420c5f60  Scaleform/gfx/as3/abc/as3_abc_type.h:310
namespace ns_Scaleform_GFx_AS3_SPtr_Release_fl_GlobalObjectScript {
// src: PC_PDB_2019 0x1420c5f60

namespace Scaleform {
namespace GFx {
namespace AS3 {
template <int N>
class RefCountBaseGC {
public:
    uint8_t unk00[0x20];
    uint32_t RefCount;

    void Release() const {
        if (RefCount & 0x3FFFFFu) {
            const_cast<RefCountBaseGC<N>*>(this)->RefCount = RefCount - 1;
            ReleaseInternal();
        }
    }
private:
    void ReleaseInternal() const;
};
} // namespace AS3
} // namespace GFx
} // namespace Scaleform

void target(const Scaleform::GFx::AS3::RefCountBaseGC<328>** self) {
    const Scaleform::GFx::AS3::RefCountBaseGC<328>* pObj = *self;
    if (pObj) {
        if (reinterpret_cast<uintptr_t>(pObj) & 1) {
            *self = reinterpret_cast<const Scaleform::GFx::AS3::RefCountBaseGC<328>*>(reinterpret_cast<uintptr_t>(pObj) - 1);
        } else {
            pObj->Release();
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_SPtr_Release_fl_GlobalObjectScript

// @f4 0x1420c5f90  Scaleform/gfx/as3/abc/as3_abc_type.h:310
namespace ns_Scaleform_GFx_AS3_SPtr_Release_Loader {
// src: PC_PDB_2019 0x1420c5f90

namespace Scaleform {
namespace GFx {
namespace AS3 {
template <int N>
class RefCountBaseGC {
public:
    uint8_t unk00[0x20];
    uint32_t RefCount;

    void Release() const {
        if (RefCount & 0x3FFFFFu) {
            const_cast<RefCountBaseGC<N>*>(this)->RefCount = RefCount - 1;
            ReleaseInternal();
        }
    }
private:
    void ReleaseInternal() const;
};
} // namespace AS3
} // namespace GFx
} // namespace Scaleform

void target(const Scaleform::GFx::AS3::RefCountBaseGC<328>** self) {
    const Scaleform::GFx::AS3::RefCountBaseGC<328>* pObj = *self;
    if (pObj) {
        if (reinterpret_cast<uintptr_t>(pObj) & 1) {
            *self = reinterpret_cast<const Scaleform::GFx::AS3::RefCountBaseGC<328>*>(reinterpret_cast<uintptr_t>(pObj) - 1);
        } else {
            pObj->Release();
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_SPtr_Release_Loader

// @f4 0x1420c5fc0  Scaleform/gfx/as3/abc/as3_abc_type.h:310
namespace ns_Scaleform_GFx_AS3_SPtr_Release_LoaderInfo {
// src: PC_PDB_2019 0x1420c5fc0

namespace Scaleform {
namespace GFx {
namespace AS3 {
template <int N>
class RefCountBaseGC {
public:
    uint8_t unk00[0x20];
    uint32_t RefCount;

    void Release() const {
        if (RefCount & 0x3FFFFFu) {
            const_cast<RefCountBaseGC<N>*>(this)->RefCount = RefCount - 1;
            ReleaseInternal();
        }
    }
private:
    void ReleaseInternal() const;
};
} // namespace AS3
} // namespace GFx
} // namespace Scaleform

void target(const Scaleform::GFx::AS3::RefCountBaseGC<328>** self) {
    const Scaleform::GFx::AS3::RefCountBaseGC<328>* pObj = *self;
    if (pObj) {
        if (reinterpret_cast<uintptr_t>(pObj) & 1) {
            *self = reinterpret_cast<const Scaleform::GFx::AS3::RefCountBaseGC<328>*>(reinterpret_cast<uintptr_t>(pObj) - 1);
        } else {
            pObj->Release();
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_SPtr_Release_LoaderInfo

// @f4 0x1420c5ff0  Scaleform/gfx/as3/abc/as3_abc_type.h:310
namespace ns_Scaleform_GFx_AS3_SPtr_Release_MouseCursorEvent {
namespace Scaleform { namespace GFx { namespace AS3 {

// The garbage-collected reference count of AS3 objects.
template <int Stat>
class RefCountBaseGC {
public:
    enum { RefCount_Mask = 0x3fffff };

    void Release() const
    {
        if ((RefCount & RefCount_Mask) == 0)
            return;
        --RefCount;
        ReleaseInternal();
    }

private:
    void ReleaseInternal() const;

public:
    uint8_t unk00[0x20];
    mutable uint32_t RefCount;   // 0x20
};

class Object : public RefCountBaseGC<328> {};

namespace Instances { namespace fl_gfx {
class MouseCursorEvent : public AS3::Object {};
} }

// A strong reference to a garbage-collected object; the low bit marks a pointer that is not owned.
template <class T>
class SPtr {
private:
    // src: PC_PDB_2019 0x1420c5ff0
    void Release()
    {
        if (pObject) {
            if ((size_t)pObject & 1)
                pObject = (T*)((size_t)pObject - 1);
            else
                pObject->Release();
        }
    }

public:
    T* pObject;
};

template void SPtr<Instances::fl_gfx::MouseCursorEvent>::Release();

} } }
}   // namespace ns_Scaleform_GFx_AS3_SPtr_Release_MouseCursorEvent

// @f4 0x1420c6020  Scaleform/gfx/as3/abc/as3_abc_type.h:310
namespace ns_Scaleform_GFx_AS3_SPtr_Release_Namespace {
// src: PC_PDB_2019 0x1420c6020

namespace Scaleform {
namespace GFx {
namespace AS3 {
template <int N>
class RefCountBaseGC {
public:
    uint8_t unk00[0x20];
    uint32_t RefCount;

    void Release() const {
        if (RefCount & 0x3FFFFFu) {
            const_cast<RefCountBaseGC<N>*>(this)->RefCount = RefCount - 1;
            ReleaseInternal();
        }
    }
private:
    void ReleaseInternal() const;
};
} // namespace AS3
} // namespace GFx
} // namespace Scaleform

void target(const Scaleform::GFx::AS3::RefCountBaseGC<328>** self) {
    const Scaleform::GFx::AS3::RefCountBaseGC<328>* pObj = *self;
    if (pObj) {
        if (reinterpret_cast<uintptr_t>(pObj) & 1) {
            *self = reinterpret_cast<const Scaleform::GFx::AS3::RefCountBaseGC<328>*>(reinterpret_cast<uintptr_t>(pObj) - 1);
        } else {
            pObj->Release();
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_SPtr_Release_Namespace

// @f4 0x1420c6050  Scaleform/gfx/as3/abc/as3_abc_type.h:310
namespace ns_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Instances_fl_Namespace_Release_AS3_All_2 {
// src: PC_PDB_2019 0x1420c6050

namespace Scaleform {
namespace GFx {
namespace AS3 {
template <int N>
class RefCountBaseGC {
public:
    uint8_t unk00[0x20];
    uint32_t RefCount;

    void Release() const {
        if (RefCount & 0x3FFFFFu) {
            const_cast<RefCountBaseGC<N>*>(this)->RefCount = RefCount - 1;
            ReleaseInternal();
        }
    }
private:
    void ReleaseInternal() const;
};
} // namespace AS3
} // namespace GFx
} // namespace Scaleform

void target(const Scaleform::GFx::AS3::RefCountBaseGC<328>** self) {
    const Scaleform::GFx::AS3::RefCountBaseGC<328>* pObj = *self;
    if (pObj) {
        if (reinterpret_cast<uintptr_t>(pObj) & 1) {
            *self = reinterpret_cast<const Scaleform::GFx::AS3::RefCountBaseGC<328>*>(reinterpret_cast<uintptr_t>(pObj) - 1);
        } else {
            pObj->Release();
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Instances_fl_Namespace_Release_AS3_All_2

// @f4 0x1420c6080  Scaleform/gfx/as3/abc/as3_abc_type.h:310
namespace ns_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_NamespaceSet_Release {
// src: PC_PDB_2019 0x1420c6080

namespace Scaleform {
namespace GFx {
namespace AS3 {
template <int N>
class RefCountBaseGC {
public:
    uint8_t unk00[0x20];
    uint32_t RefCount;

    void Release() const {
        if (RefCount & 0x3FFFFFu) {
            const_cast<RefCountBaseGC<N>*>(this)->RefCount = RefCount - 1;
            ReleaseInternal();
        }
    }
private:
    void ReleaseInternal() const;
};
} // namespace AS3
} // namespace GFx
} // namespace Scaleform

void target(const Scaleform::GFx::AS3::RefCountBaseGC<328>** self) {
    const Scaleform::GFx::AS3::RefCountBaseGC<328>* pObj = *self;
    if (pObj) {
        if (reinterpret_cast<uintptr_t>(pObj) & 1) {
            *self = reinterpret_cast<const Scaleform::GFx::AS3::RefCountBaseGC<328>*>(reinterpret_cast<uintptr_t>(pObj) - 1);
        } else {
            pObj->Release();
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_NamespaceSet_Release

// @f4 0x1420c60b0  Scaleform/gfx/as3/abc/as3_abc_type.h:310
namespace ns_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_ClassTraits_fl_Number_Release {
// src: PC_PDB_2019 0x1420c60b0

namespace Scaleform {
namespace GFx {
namespace AS3 {
template <int N>
class RefCountBaseGC {
public:
    uint8_t unk00[0x20];
    uint32_t RefCount;

    void Release() const {
        if (RefCount & 0x3FFFFFu) {
            const_cast<RefCountBaseGC<N>*>(this)->RefCount = RefCount - 1;
            ReleaseInternal();
        }
    }
private:
    void ReleaseInternal() const;
};
} // namespace AS3
} // namespace GFx
} // namespace Scaleform

void target(const Scaleform::GFx::AS3::RefCountBaseGC<328>** self) {
    const Scaleform::GFx::AS3::RefCountBaseGC<328>* pObj = *self;
    if (pObj) {
        if (reinterpret_cast<uintptr_t>(pObj) & 1) {
            *self = reinterpret_cast<const Scaleform::GFx::AS3::RefCountBaseGC<328>*>(reinterpret_cast<uintptr_t>(pObj) - 1);
        } else {
            pObj->Release();
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_ClassTraits_fl_Number_Release

// @f4 0x1420c60e0  Scaleform/gfx/as3/abc/as3_abc_type.h:310
namespace ns_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Object_Release {
// src: PC_PDB_2019 0x1420c60e0

namespace Scaleform {
namespace GFx {
namespace AS3 {
template <int N>
class RefCountBaseGC {
public:
    uint8_t unk00[0x20];
    uint32_t RefCount;

    void Release() const {
        if (RefCount & 0x3FFFFFu) {
            const_cast<RefCountBaseGC<N>*>(this)->RefCount = RefCount - 1;
            ReleaseInternal();
        }
    }
private:
    void ReleaseInternal() const;
};
} // namespace AS3
} // namespace GFx
} // namespace Scaleform

void target(const Scaleform::GFx::AS3::RefCountBaseGC<328>** self) {
    const Scaleform::GFx::AS3::RefCountBaseGC<328>* pObj = *self;
    if (pObj) {
        if (reinterpret_cast<uintptr_t>(pObj) & 1) {
            *self = reinterpret_cast<const Scaleform::GFx::AS3::RefCountBaseGC<328>*>(reinterpret_cast<uintptr_t>(pObj) - 1);
        } else {
            pObj->Release();
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Object_Release

// @f4 0x1420c6110  Scaleform/gfx/as3/abc/as3_abc_type.h:310
namespace ns_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_ClassTraits_fl_Object_Release {
// src: PC_PDB_2019 0x1420c6110

namespace Scaleform {
namespace GFx {
namespace AS3 {
template <int N>
class RefCountBaseGC {
public:
    uint8_t unk00[0x20];
    uint32_t RefCount;

    void Release() const {
        if (RefCount & 0x3FFFFFu) {
            const_cast<RefCountBaseGC<N>*>(this)->RefCount = RefCount - 1;
            ReleaseInternal();
        }
    }
private:
    void ReleaseInternal() const;
};
} // namespace AS3
} // namespace GFx
} // namespace Scaleform

void target(const Scaleform::GFx::AS3::RefCountBaseGC<328>** self) {
    const Scaleform::GFx::AS3::RefCountBaseGC<328>* pObj = *self;
    if (pObj) {
        if (reinterpret_cast<uintptr_t>(pObj) & 1) {
            *self = reinterpret_cast<const Scaleform::GFx::AS3::RefCountBaseGC<328>*>(reinterpret_cast<uintptr_t>(pObj) - 1);
        } else {
            pObj->Release();
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_ClassTraits_fl_Object_Release

// @f4 0x1420c6140  Scaleform/gfx/as3/abc/as3_abc_type.h:310
namespace ns_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Instances_fl_Object_Release {
// src: PC_PDB_2019 0x1420c6140

namespace Scaleform {
namespace GFx {
namespace AS3 {
template <int N>
class RefCountBaseGC {
public:
    uint8_t unk00[0x20];
    uint32_t RefCount;

    void Release() const {
        if (RefCount & 0x3FFFFFu) {
            const_cast<RefCountBaseGC<N>*>(this)->RefCount = RefCount - 1;
            ReleaseInternal();
        }
    }
private:
    void ReleaseInternal() const;
};
} // namespace AS3
} // namespace GFx
} // namespace Scaleform

void target(const Scaleform::GFx::AS3::RefCountBaseGC<328>** self) {
    const Scaleform::GFx::AS3::RefCountBaseGC<328>* pObj = *self;
    if (pObj) {
        if (reinterpret_cast<uintptr_t>(pObj) & 1) {
            *self = reinterpret_cast<const Scaleform::GFx::AS3::RefCountBaseGC<328>*>(reinterpret_cast<uintptr_t>(pObj) - 1);
        } else {
            pObj->Release();
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Instances_fl_Object_Release

// @f4 0x1420c6170  Scaleform/gfx/as3/abc/as3_abc_type.h:310
namespace ns_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_ClassTraits_fl_QName_Release {
// src: PC_PDB_2019 0x1420c6170

namespace Scaleform {
namespace GFx {
namespace AS3 {
template <int N>
class RefCountBaseGC {
public:
    uint8_t unk00[0x20];
    uint32_t RefCount;

    void Release() const {
        if (RefCount & 0x3FFFFFu) {
            const_cast<RefCountBaseGC<N>*>(this)->RefCount = RefCount - 1;
            ReleaseInternal();
        }
    }
private:
    void ReleaseInternal() const;
};
} // namespace AS3
} // namespace GFx
} // namespace Scaleform

void target(const Scaleform::GFx::AS3::RefCountBaseGC<328>** self) {
    const Scaleform::GFx::AS3::RefCountBaseGC<328>* pObj = *self;
    if (pObj) {
        if (reinterpret_cast<uintptr_t>(pObj) & 1) {
            *self = reinterpret_cast<const Scaleform::GFx::AS3::RefCountBaseGC<328>*>(reinterpret_cast<uintptr_t>(pObj) - 1);
        } else {
            pObj->Release();
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_ClassTraits_fl_QName_Release

// @f4 0x1420c61a0  Scaleform/gfx/as3/abc/as3_abc_type.h:310
namespace ns_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_ClassTraits_fl_String_Release {
// src: PC_PDB_2019 0x1420c61a0

namespace Scaleform {
namespace GFx {
namespace AS3 {
template <int N>
class RefCountBaseGC {
public:
    uint8_t unk00[0x20];
    uint32_t RefCount;

    void Release() const {
        if (RefCount & 0x3FFFFFu) {
            const_cast<RefCountBaseGC<N>*>(this)->RefCount = RefCount - 1;
            ReleaseInternal();
        }
    }
private:
    void ReleaseInternal() const;
};
} // namespace AS3
} // namespace GFx
} // namespace Scaleform

void target(const Scaleform::GFx::AS3::RefCountBaseGC<328>** self) {
    const Scaleform::GFx::AS3::RefCountBaseGC<328>* pObj = *self;
    if (pObj) {
        if (reinterpret_cast<uintptr_t>(pObj) & 1) {
            *self = reinterpret_cast<const Scaleform::GFx::AS3::RefCountBaseGC<328>*>(reinterpret_cast<uintptr_t>(pObj) - 1);
        } else {
            pObj->Release();
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_ClassTraits_fl_String_Release

// @f4 0x1420c61d0  Scaleform/gfx/as3/abc/as3_abc_type.h:310
namespace ns_Scaleform_GFx_AS3_SPtr_Release_TextEvent {
// src: PC_PDB_2019 0x1420c61d0

namespace Scaleform {
namespace GFx {
namespace AS3 {
template <int N>
class RefCountBaseGC {
public:
    uint8_t unk00[0x20];
    uint32_t RefCount;

    void Release() const {
        if (RefCount & 0x3FFFFFu) {
            const_cast<RefCountBaseGC<N>*>(this)->RefCount = RefCount - 1;
            ReleaseInternal();
        }
    }
private:
    void ReleaseInternal() const;
};
} // namespace AS3
} // namespace GFx
} // namespace Scaleform

void target(const Scaleform::GFx::AS3::RefCountBaseGC<328>** self) {
    const Scaleform::GFx::AS3::RefCountBaseGC<328>* pObj = *self;
    if (pObj) {
        if (reinterpret_cast<uintptr_t>(pObj) & 1) {
            *self = reinterpret_cast<const Scaleform::GFx::AS3::RefCountBaseGC<328>*>(reinterpret_cast<uintptr_t>(pObj) - 1);
        } else {
            pObj->Release();
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_SPtr_Release_TextEvent

// @f4 0x1420c6200  Scaleform/gfx/as3/abc/as3_abc_type.h:310
namespace ns_Scaleform_GFx_AS3_SPtr_Release_TextEventEx {
// src: PC_PDB_2019 0x1420c6200

namespace Scaleform { namespace GFx { namespace AS3 {

template<class T> class SPtr;

// Base of the garbage-collected reference counted objects: the header fields the
// reference count lives in sit at 0x20, after the vtable and the base bookkeeping.
template<int N> class RefCountBaseGC
{
    template<class T> friend class SPtr;

public:
    uint8_t  Reserved[0x20];  // 0x00 vtable, interfaces and flags
    uint32_t RefCount;        // 0x20 reference count, low 22 bits

private:
    void ReleaseInternal() const;
};

namespace Instances { namespace fl_utils {

class Timer : public RefCountBaseGC<328>
{
};

}}

// Smart pointer owning one reference to a garbage-collected object.
template<class T> class SPtr
{
    T* pObject;  // 0x00

private:
    void Release();
};

template<class T> void SPtr<T>::Release()
{
    T* pObjectRef = pObject;
    if (!pObjectRef)
        return;
    // A parked reference keeps the tag bit set in the stored pointer.
    if ((uintptr_t)pObjectRef & 1)
    {
        pObject = (T*)((uintptr_t)pObjectRef - 1);
        return;
    }
    if (!(pObjectRef->RefCount & 0x3FFFFF))
        return;
    --pObjectRef->RefCount;
    pObjectRef->ReleaseInternal();
}

template class SPtr<Instances::fl_utils::Timer>;

}}}
}   // namespace ns_Scaleform_GFx_AS3_SPtr_Release_TextEventEx

// @f4 0x1420c6230  Scaleform/gfx/as3/abc/as3_abc_type.h:310
namespace ns_Scaleform_GFx_AS3_SPtr_Release_fl_utils {
// src: PC_PDB_2019 0x1420c6230

namespace Scaleform {
namespace GFx {
namespace AS3 {
template <int N>
class RefCountBaseGC {
public:
    uint8_t unk00[0x20];
    uint32_t RefCount;

    void Release() const {
        if (RefCount & 0x3FFFFFu) {
            const_cast<RefCountBaseGC<N>*>(this)->RefCount = RefCount - 1;
            ReleaseInternal();
        }
    }
private:
    void ReleaseInternal() const;
};
} // namespace AS3
} // namespace GFx
} // namespace Scaleform

void target(const Scaleform::GFx::AS3::RefCountBaseGC<328>** self) {
    const Scaleform::GFx::AS3::RefCountBaseGC<328>* pObj = *self;
    if (pObj) {
        if (reinterpret_cast<uintptr_t>(pObj) & 1) {
            *self = reinterpret_cast<const Scaleform::GFx::AS3::RefCountBaseGC<328>*>(reinterpret_cast<uintptr_t>(pObj) - 1);
        } else {
            pObj->Release();
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_SPtr_Release_fl_utils

// @f4 0x1420c6260  Scaleform/gfx/as3/abc/as3_abc_type.h:310
namespace ns_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Traits_Release_AS3_All_2 {
// src: PC_PDB_2019 0x1420c6260

namespace Scaleform {
namespace GFx {
namespace AS3 {
template <int N>
class RefCountBaseGC {
public:
    uint8_t unk00[0x20];
    uint32_t RefCount;

    void Release() const {
        if (RefCount & 0x3FFFFFu) {
            const_cast<RefCountBaseGC<N>*>(this)->RefCount = RefCount - 1;
            ReleaseInternal();
        }
    }
private:
    void ReleaseInternal() const;
};
} // namespace AS3
} // namespace GFx
} // namespace Scaleform

void target(const Scaleform::GFx::AS3::RefCountBaseGC<328>** self) {
    const Scaleform::GFx::AS3::RefCountBaseGC<328>* pObj = *self;
    if (pObj) {
        if (reinterpret_cast<uintptr_t>(pObj) & 1) {
            *self = reinterpret_cast<const Scaleform::GFx::AS3::RefCountBaseGC<328>*>(reinterpret_cast<uintptr_t>(pObj) - 1);
        } else {
            pObj->Release();
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Traits_Release_AS3_All_2

// @f4 0x1420c6290  Scaleform/gfx/as3/abc/as3_abc_type.h:310
namespace ns_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_ClassTraits_Traits_Release_AS3_All_2 {
// src: PC_PDB_2019 0x1420c6290

namespace Scaleform {
namespace GFx {
namespace AS3 {
template <int N>
class RefCountBaseGC {
public:
    uint8_t unk00[0x20];
    uint32_t RefCount;

    void Release() const {
        if (RefCount & 0x3FFFFFu) {
            const_cast<RefCountBaseGC<N>*>(this)->RefCount = RefCount - 1;
            ReleaseInternal();
        }
    }
private:
    void ReleaseInternal() const;
};
} // namespace AS3
} // namespace GFx
} // namespace Scaleform

void target(const Scaleform::GFx::AS3::RefCountBaseGC<328>** self) {
    const Scaleform::GFx::AS3::RefCountBaseGC<328>* pObj = *self;
    if (pObj) {
        if (reinterpret_cast<uintptr_t>(pObj) & 1) {
            *self = reinterpret_cast<const Scaleform::GFx::AS3::RefCountBaseGC<328>*>(reinterpret_cast<uintptr_t>(pObj) - 1);
        } else {
            pObj->Release();
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_ClassTraits_Traits_Release_AS3_All_2

// @f4 0x1420c62c0  Scaleform/gfx/as3/abc/as3_abc_type.h:310
namespace ns_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_InstanceTraits_Traits_Release {
// src: PC_PDB_2019 0x1420c62c0

namespace Scaleform {
namespace GFx {
namespace AS3 {
template <int N>
class RefCountBaseGC {
public:
    uint8_t unk00[0x20];
    uint32_t RefCount;

    void Release() const {
        if (RefCount & 0x3FFFFFu) {
            const_cast<RefCountBaseGC<N>*>(this)->RefCount = RefCount - 1;
            ReleaseInternal();
        }
    }
private:
    void ReleaseInternal() const;
};
} // namespace AS3
} // namespace GFx
} // namespace Scaleform

void target(const Scaleform::GFx::AS3::RefCountBaseGC<328>** self) {
    const Scaleform::GFx::AS3::RefCountBaseGC<328>* pObj = *self;
    if (pObj) {
        if (reinterpret_cast<uintptr_t>(pObj) & 1) {
            *self = reinterpret_cast<const Scaleform::GFx::AS3::RefCountBaseGC<328>*>(reinterpret_cast<uintptr_t>(pObj) - 1);
        } else {
            pObj->Release();
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_InstanceTraits_Traits_Release

// @f4 0x1420c62f0  Scaleform/gfx/as3/abc/as3_abc_type.h:310
namespace ns_Scaleform_GFx_AS3_SPtr_Release_URLLoader {
// src: PC_PDB_2019 0x1420c62f0

namespace Scaleform {
namespace GFx {
namespace AS3 {
template <int N>
class RefCountBaseGC {
public:
    uint8_t unk00[0x20];
    uint32_t RefCount;

    void Release() const {
        if (RefCount & 0x3FFFFFu) {
            const_cast<RefCountBaseGC<N>*>(this)->RefCount = RefCount - 1;
            ReleaseInternal();
        }
    }
private:
    void ReleaseInternal() const;
};
} // namespace AS3
} // namespace GFx
} // namespace Scaleform

void target(const Scaleform::GFx::AS3::RefCountBaseGC<328>** self) {
    const Scaleform::GFx::AS3::RefCountBaseGC<328>* pObj = *self;
    if (pObj) {
        if (reinterpret_cast<uintptr_t>(pObj) & 1) {
            *self = reinterpret_cast<const Scaleform::GFx::AS3::RefCountBaseGC<328>*>(reinterpret_cast<uintptr_t>(pObj) - 1);
        } else {
            pObj->Release();
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_SPtr_Release_URLLoader

// @f4 0x1420c6320  Scaleform/gfx/as3/abc/as3_abc_type.h:310
namespace ns_Scaleform_GFx_AS3_SPtr_Release_URLRequest {
// src: PC_PDB_2019 0x1420c6320

namespace Scaleform {
namespace GFx {
namespace AS3 {
template <int N>
class RefCountBaseGC {
public:
    uint8_t unk00[0x20];
    uint32_t RefCount;

    void Release() const {
        if (RefCount & 0x3FFFFFu) {
            const_cast<RefCountBaseGC<N>*>(this)->RefCount = RefCount - 1;
            ReleaseInternal();
        }
    }
private:
    void ReleaseInternal() const;
};
} // namespace AS3
} // namespace GFx
} // namespace Scaleform

void target(const Scaleform::GFx::AS3::RefCountBaseGC<328>** self) {
    const Scaleform::GFx::AS3::RefCountBaseGC<328>* pObj = *self;
    if (pObj) {
        if (reinterpret_cast<uintptr_t>(pObj) & 1) {
            *self = reinterpret_cast<const Scaleform::GFx::AS3::RefCountBaseGC<328>*>(reinterpret_cast<uintptr_t>(pObj) - 1);
        } else {
            pObj->Release();
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_SPtr_Release_URLRequest

// @f4 0x1420c6350  Scaleform/gfx/as3/abc/as3_abc_type.h:310
namespace ns_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_VMAbcFile_Release {
// src: PC_PDB_2019 0x1420c6350

namespace Scaleform {
namespace GFx {
namespace AS3 {
template <int N>
class RefCountBaseGC {
public:
    uint8_t unk00[0x20];
    uint32_t RefCount;

    void Release() const {
        if (RefCount & 0x3FFFFFu) {
            const_cast<RefCountBaseGC<N>*>(this)->RefCount = RefCount - 1;
            ReleaseInternal();
        }
    }
private:
    void ReleaseInternal() const;
};
} // namespace AS3
} // namespace GFx
} // namespace Scaleform

void target(const Scaleform::GFx::AS3::RefCountBaseGC<328>** self) {
    const Scaleform::GFx::AS3::RefCountBaseGC<328>* pObj = *self;
    if (pObj) {
        if (reinterpret_cast<uintptr_t>(pObj) & 1) {
            *self = reinterpret_cast<const Scaleform::GFx::AS3::RefCountBaseGC<328>*>(reinterpret_cast<uintptr_t>(pObj) - 1);
        } else {
            pObj->Release();
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_VMAbcFile_Release

// @f4 0x1420c6380  Scaleform/gfx/as3/abc/as3_abc_type.h:310
namespace ns_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_VMAppDomain_Release {
// src: PC_PDB_2019 0x1420c6380

namespace Scaleform {
namespace GFx {
namespace AS3 {
template <int N>
class RefCountBaseGC {
public:
    uint8_t unk00[0x20];
    uint32_t RefCount;

    void Release() const {
        if (RefCount & 0x3FFFFFu) {
            const_cast<RefCountBaseGC<N>*>(this)->RefCount = RefCount - 1;
            ReleaseInternal();
        }
    }
private:
    void ReleaseInternal() const;
};
} // namespace AS3
} // namespace GFx
} // namespace Scaleform

void target(const Scaleform::GFx::AS3::RefCountBaseGC<328>** self) {
    const Scaleform::GFx::AS3::RefCountBaseGC<328>* pObj = *self;
    if (pObj) {
        if (reinterpret_cast<uintptr_t>(pObj) & 1) {
            *self = reinterpret_cast<const Scaleform::GFx::AS3::RefCountBaseGC<328>*>(reinterpret_cast<uintptr_t>(pObj) - 1);
        } else {
            pObj->Release();
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_VMAppDomain_Release

// @f4 0x1420c63b0  Scaleform/gfx/as3/abc/as3_abc_type.h:310
namespace ns_Scaleform_GFx_AS3_SPtr_Release_Vector {
// src: PC_PDB_2019 0x1420c63b0

namespace Scaleform {
namespace GFx {
namespace AS3 {
template <int N>
class RefCountBaseGC {
public:
    uint8_t unk00[0x20];
    uint32_t RefCount;

    void Release() const {
        if (RefCount & 0x3FFFFFu) {
            const_cast<RefCountBaseGC<N>*>(this)->RefCount = RefCount - 1;
            ReleaseInternal();
        }
    }
private:
    void ReleaseInternal() const;
};
} // namespace AS3
} // namespace GFx
} // namespace Scaleform

void target(const Scaleform::GFx::AS3::RefCountBaseGC<328>** self) {
    const Scaleform::GFx::AS3::RefCountBaseGC<328>* pObj = *self;
    if (pObj) {
        if (reinterpret_cast<uintptr_t>(pObj) & 1) {
            *self = reinterpret_cast<const Scaleform::GFx::AS3::RefCountBaseGC<328>*>(reinterpret_cast<uintptr_t>(pObj) - 1);
        } else {
            pObj->Release();
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_SPtr_Release_Vector

// @f4 0x1420c63e0  Scaleform/gfx/as3/abc/as3_abc_type.h:310
namespace ns_Scaleform_GFx_AS3_SPtr_Release_ClassTraits_Vector_String {
// src: PC_PDB_2019 0x1420c63e0

namespace Scaleform {
namespace GFx {
namespace AS3 {
template <int N>
class RefCountBaseGC {
public:
    uint8_t unk00[0x20];
    uint32_t RefCount;

    void Release() const {
        if (RefCount & 0x3FFFFFu) {
            const_cast<RefCountBaseGC<N>*>(this)->RefCount = RefCount - 1;
            ReleaseInternal();
        }
    }
private:
    void ReleaseInternal() const;
};
} // namespace AS3
} // namespace GFx
} // namespace Scaleform

void target(const Scaleform::GFx::AS3::RefCountBaseGC<328>** self) {
    const Scaleform::GFx::AS3::RefCountBaseGC<328>* pObj = *self;
    if (pObj) {
        if (reinterpret_cast<uintptr_t>(pObj) & 1) {
            *self = reinterpret_cast<const Scaleform::GFx::AS3::RefCountBaseGC<328>*>(reinterpret_cast<uintptr_t>(pObj) - 1);
        } else {
            pObj->Release();
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_SPtr_Release_ClassTraits_Vector_String

// @f4 0x1420c6410  Scaleform/gfx/as3/abc/as3_abc_type.h:310
namespace ns_Scaleform_GFx_AS3_SPtr_Release_Vector_double {
namespace Scaleform { namespace GFx { namespace AS3 {
template <int Stat>
class RefCountBaseGC {
public:
    void AddRef() { RefCount = (RefCount + 1) & 0x8fbfffff; }
    void Release() {
        if ((RefCount & 0x3fffff) == 0)
            return;
        --RefCount;
        ReleaseInternal();
    }
private:
    void ReleaseInternal() const;
    uint64_t unk00, unk08, unk10, unk18;
public:
    uint32_t RefCount;   // 20
};
class Object : public RefCountBaseGC<328> {};
template <class T> class Pickable { public: Pickable(T* p) : pV(p) {} T* GetPtr() const { return pV; } T* pV; };
template <class T>
class SPtr {
public:
    SPtr(const SPtr& o) : pObject(o.pObject) { if (pObject) pObject->AddRef(); }
    ~SPtr() { Release(); }
    SPtr& operator=(const Pickable<T>& v) {
        if (v.GetPtr() != pObject) {
            Release();
            pObject = v.GetPtr();
        }
        return *this;
    }
    T* GetPtr() const { return pObject; }
    T& operator*() const { return *pObject; }
    T* pObject;
private:
    void Release();
    void ReleaseImpl() {
        if (pObject) {
            if (reinterpret_cast<uintptr_t>(pObject) & 1)
                pObject = reinterpret_cast<T*>(reinterpret_cast<char*>(pObject) - 1);
            else
                pObject->Release();
        }
    }
};
namespace ClassTraits { namespace fl_vec { class Vector_double : public RefCountBaseGC<328> {}; } }
}}}

using namespace Scaleform::GFx::AS3;

// src: PC_PDB_2019 0x1420c6410
template <>
void SPtr<ClassTraits::fl_vec::Vector_double>::Release() {
    ReleaseImpl();
}
}   // namespace ns_Scaleform_GFx_AS3_SPtr_Release_Vector_double

// @f4 0x1420c6440  Scaleform/gfx/as3/abc/as3_abc_type.h:310
namespace ns_Scaleform_GFx_AS3_SPtr_Release_Vector_int {
// src: PC_PDB_2019 0x1420c6440

namespace Scaleform {
namespace GFx {
namespace AS3 {
template <int N>
class RefCountBaseGC {
public:
    uint8_t unk00[0x20];
    uint32_t RefCount;

    void Release() const {
        if (RefCount & 0x3FFFFFu) {
            const_cast<RefCountBaseGC<N>*>(this)->RefCount = RefCount - 1;
            ReleaseInternal();
        }
    }
private:
    void ReleaseInternal() const;
};
} // namespace AS3
} // namespace GFx
} // namespace Scaleform

void target(const Scaleform::GFx::AS3::RefCountBaseGC<328>** self) {
    const Scaleform::GFx::AS3::RefCountBaseGC<328>* pObj = *self;
    if (pObj) {
        if (reinterpret_cast<uintptr_t>(pObj) & 1) {
            *self = reinterpret_cast<const Scaleform::GFx::AS3::RefCountBaseGC<328>*>(reinterpret_cast<uintptr_t>(pObj) - 1);
        } else {
            pObj->Release();
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_SPtr_Release_Vector_int

// @f4 0x1420c6470  Scaleform/gfx/as3/abc/as3_abc_type.h:310
namespace ns_Scaleform_GFx_AS3_SPtr_Release_Vector_uint {
// src: PC_PDB_2019 0x1420c6470

namespace Scaleform {
namespace GFx {
namespace AS3 {
template <int N>
class RefCountBaseGC {
public:
    uint8_t unk00[0x20];
    uint32_t RefCount;

    void Release() const {
        if (RefCount & 0x3FFFFFu) {
            const_cast<RefCountBaseGC<N>*>(this)->RefCount = RefCount - 1;
            ReleaseInternal();
        }
    }
private:
    void ReleaseInternal() const;
};
} // namespace AS3
} // namespace GFx
} // namespace Scaleform

void target(const Scaleform::GFx::AS3::RefCountBaseGC<328>** self) {
    const Scaleform::GFx::AS3::RefCountBaseGC<328>* pObj = *self;
    if (pObj) {
        if (reinterpret_cast<uintptr_t>(pObj) & 1) {
            *self = reinterpret_cast<const Scaleform::GFx::AS3::RefCountBaseGC<328>*>(reinterpret_cast<uintptr_t>(pObj) - 1);
        } else {
            pObj->Release();
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_SPtr_Release_Vector_uint

// @f4 0x1420c64a0  Scaleform/gfx/as3/abc/as3_abc_type.h:310
namespace ns_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_ClassTraits_fl_XML_Release {
// src: PC_PDB_2019 0x1420c64a0

namespace Scaleform {
namespace GFx {
namespace AS3 {
template <int N>
class RefCountBaseGC {
public:
    uint8_t unk00[0x20];
    uint32_t RefCount;

    void Release() const {
        if (RefCount & 0x3FFFFFu) {
            const_cast<RefCountBaseGC<N>*>(this)->RefCount = RefCount - 1;
            ReleaseInternal();
        }
    }
private:
    void ReleaseInternal() const;
};
} // namespace AS3
} // namespace GFx
} // namespace Scaleform

void target(const Scaleform::GFx::AS3::RefCountBaseGC<328>** self) {
    const Scaleform::GFx::AS3::RefCountBaseGC<328>* pObj = *self;
    if (pObj) {
        if (reinterpret_cast<uintptr_t>(pObj) & 1) {
            *self = reinterpret_cast<const Scaleform::GFx::AS3::RefCountBaseGC<328>*>(reinterpret_cast<uintptr_t>(pObj) - 1);
        } else {
            pObj->Release();
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_ClassTraits_fl_XML_Release

// @f4 0x1420c64d0  Scaleform/gfx/as3/abc/as3_abc_type.h:310
namespace ns_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Instances_fl_XML_Release {
// src: PC_PDB_2019 0x1420c64d0

namespace Scaleform {
namespace GFx {
namespace AS3 {
template <int N>
class RefCountBaseGC {
public:
    uint8_t unk00[0x20];
    uint32_t RefCount;

    void Release() const {
        if (RefCount & 0x3FFFFFu) {
            const_cast<RefCountBaseGC<N>*>(this)->RefCount = RefCount - 1;
            ReleaseInternal();
        }
    }
private:
    void ReleaseInternal() const;
};
} // namespace AS3
} // namespace GFx
} // namespace Scaleform

void target(const Scaleform::GFx::AS3::RefCountBaseGC<328>** self) {
    const Scaleform::GFx::AS3::RefCountBaseGC<328>* pObj = *self;
    if (pObj) {
        if (reinterpret_cast<uintptr_t>(pObj) & 1) {
            *self = reinterpret_cast<const Scaleform::GFx::AS3::RefCountBaseGC<328>*>(reinterpret_cast<uintptr_t>(pObj) - 1);
        } else {
            pObj->Release();
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Instances_fl_XML_Release

// @f4 0x1420c6500  Scaleform/gfx/as3/abc/as3_abc_type.h:310
namespace ns_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_ClassTraits_fl_XMLList_Release {
// src: PC_PDB_2019 0x1420c6500

namespace Scaleform {
namespace GFx {
namespace AS3 {
template <int N>
class RefCountBaseGC {
public:
    uint8_t unk00[0x20];
    uint32_t RefCount;

    void Release() const {
        if (RefCount & 0x3FFFFFu) {
            const_cast<RefCountBaseGC<N>*>(this)->RefCount = RefCount - 1;
            ReleaseInternal();
        }
    }
private:
    void ReleaseInternal() const;
};
} // namespace AS3
} // namespace GFx
} // namespace Scaleform

void target(const Scaleform::GFx::AS3::RefCountBaseGC<328>** self) {
    const Scaleform::GFx::AS3::RefCountBaseGC<328>* pObj = *self;
    if (pObj) {
        if (reinterpret_cast<uintptr_t>(pObj) & 1) {
            *self = reinterpret_cast<const Scaleform::GFx::AS3::RefCountBaseGC<328>*>(reinterpret_cast<uintptr_t>(pObj) - 1);
        } else {
            pObj->Release();
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_ClassTraits_fl_XMLList_Release

// @f4 0x1420c6530  Scaleform/gfx/as3/abc/as3_abc_type.h:310
namespace ns_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_XMLSupport_Release {
// src: PC_PDB_2019 0x1420c6530

namespace Scaleform {
namespace GFx {
namespace AS3 {
template <int N>
class RefCountBaseGC {
public:
    uint8_t unk00[0x20];
    uint32_t RefCount;

    void Release() const {
        if (RefCount & 0x3FFFFFu) {
            const_cast<RefCountBaseGC<N>*>(this)->RefCount = RefCount - 1;
            ReleaseInternal();
        }
    }
private:
    void ReleaseInternal() const;
};
} // namespace AS3
} // namespace GFx
} // namespace Scaleform

void target(const Scaleform::GFx::AS3::RefCountBaseGC<328>** self) {
    const Scaleform::GFx::AS3::RefCountBaseGC<328>* pObj = *self;
    if (pObj) {
        if (reinterpret_cast<uintptr_t>(pObj) & 1) {
            *self = reinterpret_cast<const Scaleform::GFx::AS3::RefCountBaseGC<328>*>(reinterpret_cast<uintptr_t>(pObj) - 1);
        } else {
            pObj->Release();
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_XMLSupport_Release

// @f4 0x1420c6560  Scaleform/gfx/as3/abc/as3_abc_type.h:310
namespace ns_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_ClassTraits_fl_int_Release {
// src: PC_PDB_2019 0x1420c6560

namespace Scaleform {
namespace GFx {
namespace AS3 {
template <int N>
class RefCountBaseGC {
public:
    uint8_t unk00[0x20];
    uint32_t RefCount;

    void Release() const {
        if (RefCount & 0x3FFFFFu) {
            const_cast<RefCountBaseGC<N>*>(this)->RefCount = RefCount - 1;
            ReleaseInternal();
        }
    }
private:
    void ReleaseInternal() const;
};
} // namespace AS3
} // namespace GFx
} // namespace Scaleform

void target(const Scaleform::GFx::AS3::RefCountBaseGC<328>** self) {
    const Scaleform::GFx::AS3::RefCountBaseGC<328>* pObj = *self;
    if (pObj) {
        if (reinterpret_cast<uintptr_t>(pObj) & 1) {
            *self = reinterpret_cast<const Scaleform::GFx::AS3::RefCountBaseGC<328>*>(reinterpret_cast<uintptr_t>(pObj) - 1);
        } else {
            pObj->Release();
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_ClassTraits_fl_int_Release

// @f4 0x1420c6590  Scaleform/gfx/as3/abc/as3_abc_type.h:310
namespace ns_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_ClassTraits_fl_uint_Release {
// src: PC_PDB_2019 0x1420c6590

namespace Scaleform {
namespace GFx {
namespace AS3 {
template <int N>
class RefCountBaseGC {
public:
    uint8_t unk00[0x20];
    uint32_t RefCount;

    void Release() const {
        if (RefCount & 0x3FFFFFu) {
            const_cast<RefCountBaseGC<N>*>(this)->RefCount = RefCount - 1;
            ReleaseInternal();
        }
    }
private:
    void ReleaseInternal() const;
};
} // namespace AS3
} // namespace GFx
} // namespace Scaleform

void target(const Scaleform::GFx::AS3::RefCountBaseGC<328>** self) {
    const Scaleform::GFx::AS3::RefCountBaseGC<328>* pObj = *self;
    if (pObj) {
        if (reinterpret_cast<uintptr_t>(pObj) & 1) {
            *self = reinterpret_cast<const Scaleform::GFx::AS3::RefCountBaseGC<328>*>(reinterpret_cast<uintptr_t>(pObj) - 1);
        } else {
            pObj->Release();
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_ClassTraits_fl_uint_Release

// @f4 0x1420c65c0  Scaleform/gfx/GFx_ASString.h:95
namespace ns_Scaleform_GFx_ASStringNode_Release {
struct ASStringNode
{
    char pad00[0x18];
    int count;
    void Release();
};

void Scaleform_GFx_ASStringNode_ReleaseNode(ASStringNode* self);

void ASStringNode::Release()
{
    if (--count == 0)
        Scaleform_GFx_ASStringNode_ReleaseNode(this);
}
}   // namespace ns_Scaleform_GFx_ASStringNode_Release

// @f4 0x1420c65d0  Scaleform/render/Render_Context.h:330
namespace ns_Scaleform_Render_ContextImpl_Entry_Release {
struct Entry
{
    uint64_t pPrev;
    uint64_t pNext;
    void Release();
};

void Scaleform_Render_ContextImpl_Entry_destroyHelper(Entry* object);

void Entry::Release()
{
    if (--pNext == 0)
        Scaleform_Render_ContextImpl_Entry_destroyHelper(this);
}
}   // namespace ns_Scaleform_Render_ContextImpl_Entry_Release

// @f4 0x1420c65e0  Scaleform/gfx/GFx_ImageResource.h:78
namespace ns_Scaleform_GFx_ImageResource_ImageDelegate_Release {
namespace Scaleform {
namespace GFx {

class Resource {
public:
    virtual ~Resource();
    char pad[0x18];
    void Release();
};

class ImageResource : public Resource {
public:
    class ImageDelegate {
    public:
        virtual ~ImageDelegate();
        virtual void Release();
    };
    ImageDelegate Delegate;
};

// src: PC_PDB_2019 0x1420c65e0
void ImageResource::ImageDelegate::Release() {
    reinterpret_cast<ImageResource*>(reinterpret_cast<char*>(this) - offsetof(ImageResource, Delegate))->Release();
}

} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_ImageResource_ImageDelegate_Release

// @f4 0x1420c65f0  Scaleform/gfx/as3/as3_value.cpp:1928
namespace ns_Scaleform_GFx_AS3_STPtr_Release {
struct RefCounted
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t refCount;
};

void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(RefCounted* object);

void Scaleform_GFx_AS3_STPtr_Release(uint64_t* handle)
{
    uint64_t value = *handle;
    if (value == 0)
        return;

    uint64_t masked = value & 0xfffffffffffffff9;
    if (masked & 1)
    {
        uint64_t low = (uint32_t)*handle & 6;
        *handle = low - 1 + masked;
        return;
    }

    RefCounted* object = (RefCounted*)masked;
    uint32_t count = object->refCount;
    if ((count & 0x3fffff) == 0)
        return;

    object->refCount = count - 1;
    Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(object);
}
}   // namespace ns_Scaleform_GFx_AS3_STPtr_Release

// @f4 0x1420c6630  Scaleform/gfx/as3/as3_value.h:1551
namespace ns_Scaleform_GFx_AS3_Value_Release {


struct Value
{
    uint32_t flags;
    uint32_t unk04;
    WeakProxy* item;
    void* unk10;
    void* unk18;
    void Release();
};

struct MemoryHeap
{
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual void unk20() = 0;
    virtual void unk28() = 0;
    virtual void unk30() = 0;
    virtual void unk38() = 0;
    virtual void unk40() = 0;
    virtual void unk48() = 0;
    virtual void unk50() = 0;
    virtual void unk58() = 0;
    virtual void unk60(void* owner) = 0;
};

extern MemoryManager* Scaleform_Memory_pGlobalHeap;
extern "C" void Scaleform_GFx_AS3_Value_ReleaseInternal(Value* holder);

void Value::Release()
{
    uint32_t flags = this->flags;
    int32_t low = (int32_t)(flags & 0x1f);
    if (low <= 9)
        return;

    if (((uint8_t)(flags >> 9) & 1) != 0)
    {
        WeakProxy* item = this->item;
        if (--item->refCount == 0)
            (*reinterpret_cast<MemoryHeap**>(&Scaleform_Memory_pGlobalHeap))->unk60(item);

        this->item = 0;
        this->flags &= 0xfffffde0;
        unk10 = 0;
        unk18 = 0;
    }
    else
    {
        return Scaleform_GFx_AS3_Value_ReleaseInternal(this);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Value_Release

// @f4 0x1420c66d0  Scaleform/gfx/as3/as3_avmdisplayobj.cpp:487
namespace ns_Scaleform_GFx_AS3_AvmDisplayObj_ReleaseAS3Obj {
struct RefCounted;
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(RefCounted*);

struct LocalRefCounted
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t refCount;
};

struct AvmDisplayObj
{
    uint64_t unk00;
    uintptr_t ptr;
    uint64_t unk10;
    void ReleaseAS3Obj();
};

void AvmDisplayObj::ReleaseAS3Obj()
{
    uintptr_t value = ptr;
    if (value != 0)
    {
        if (value & 1)
        {
            ptr = value - 1;
        }
        else
        {
            LocalRefCounted* object = (LocalRefCounted*)value;
            uint32_t count = object->refCount;
            if ((count & 0x3fffff) != 0)
            {
                object->refCount = count - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal((RefCounted*)object);
            }
        }
        ptr = 0;
    }
    unk10 = 0;
}
}   // namespace ns_Scaleform_GFx_AS3_AvmDisplayObj_ReleaseAS3Obj

// @f4 0x1420c6730  Scaleform/gfx/as3/as3_gc.h:189
namespace ns_Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseCall {
extern void Scaleform_GFx_AS3_RefCountCollector_328_AddToList(uint64_t, uint64_t);
extern void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(uint64_t);
extern void Scaleform_GFx_AS3_RefCountCollector_328_RemoveFromRoots(uint64_t, uint64_t);

void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseCall(uint64_t prcc,int64_t *pchild)
{
  int *value1;
  int64_t value2;

  value2 = *pchild;
  value1 = (int *)(value2 + 0x20);
  *value1 = *value1 + -1;
  if ((*(uint32_t *)(value2 + 0x20) & 0x3fffff) == 0) {
    Scaleform_GFx_AS3_RefCountCollector_328_RemoveFromRoots((uint64_t)(prcc), (uint64_t)(*pchild));
    *(uint32_t *)(*pchild + 0x20) = *(uint32_t *)(*pchild + 0x20) | 0x800000;
    Scaleform_GFx_AS3_RefCountCollector_328_AddToList((uint64_t)(prcc), (uint64_t)(*pchild));
    return;
  }
  Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal((uint64_t)(*pchild));
  return;
}
}   // namespace ns_Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseCall

// @f4 0x1420c6890  Scaleform/gfx/as3/as3_object.cpp:175
namespace ns_Scaleform_GFx_AS3_Value_ReleaseInternal {
struct ASStringNode {
    uint8_t ucPad00[0x18];
    int32_t iRefCount;
};

struct RefCountBaseGC {
    uint8_t ucPad00[0x20];
    uint32_t uiRefCount;
};

void Scaleform_GFx_ASStringNode_ReleaseNode(ASStringNode* apNode);
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(const RefCountBaseGC* apObj);

struct Value {
    uint32_t uiFlags;
    uint8_t ucPad04[0x0c];
    union {
        ASStringNode* pStringNode;
        RefCountBaseGC* pObject;
        uintptr_t uiObject1;
    };
    union {
        RefCountBaseGC* pObject2;
        uintptr_t uiObject2;
    };

    void ReleaseGC(RefCountBaseGC* apObj) {
        if (apObj && (apObj->uiRefCount & 0x3fffff) != 0) {
            --apObj->uiRefCount;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(apObj);
        }
    }

    void Scaleform_GFx_AS3_Value_ReleaseInternal();
};

void Value::Scaleform_GFx_AS3_Value_ReleaseInternal() {
    switch (static_cast<int32_t>(uiFlags & 0x1f)) {
    case 0x0a: {
        ASStringNode* pNode = pStringNode;
        if (--pNode->iRefCount == 0) {
            Scaleform_GFx_ASStringNode_ReleaseNode(pNode);
        }
        break;
    }
    case 0x0b:
        if (uiObject1 & 1) {
            uiObject1 -= 1;
        } else {
            ReleaseGC(pObject);
        }
        break;
    case 0x0c:
        if (uiObject1 & 1) {
            uiObject1 -= 1;
        } else {
            ReleaseGC(pObject);
        }
        break;
    case 0x0d:
        if (uiObject1 & 1) {
            uiObject1 -= 1;
        } else {
            ReleaseGC(pObject);
        }
        break;
    case 0x0e:
        if (uiObject1 & 1) {
            uiObject1 -= 1;
        } else {
            ReleaseGC(pObject);
        }
        break;
    case 0x0f:
        if (uiObject1 & 1) {
            uiObject1 -= 1;
        } else {
            ReleaseGC(pObject);
        }
        break;
    case 0x10:
        if (uiObject2 & 1) {
            uiObject2 -= 1;
        } else {
            ReleaseGC(pObject2);
        }
        break;
    case 0x11:
        if (uiObject2 & 1) {
            uiObject2 -= 1;
        } else {
            ReleaseGC(pObject2);
        }
        break;
    default:
        break;
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Value_ReleaseInternal

// @f4 0x1420c6930  Scaleform/gfx/as3/as3_valuestack.h:171
namespace ns_Scaleform_GFx_AS3_VSBase_ReleaseN {
// src: PC_PDB_2019 0x1420c6930

namespace Scaleform
{
    namespace GFx
    {
        namespace AS3
        {
            // An AS3 value: the flags, the bonus data and the value union.
            class Value
            {
            public:
                unsigned long Flags;
                unsigned __int64 Bonus;
                double value[2];
            };

            // A value stack: the current top and the base of the block.
            class VSBase
            {
            public:
                void ReleaseN(unsigned __int64 n);

            private:
                Value* pCurrent;
                Value* pStack;
            };

            // src: PC_PDB_2019 0x1420c6930
            void VSBase::ReleaseN(unsigned __int64 n)
            {
                pCurrent -= n;
            }
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_VSBase_ReleaseN

// @f4 0x1420c6940  Scaleform/render/Render_Context.h:425
// Empty stub: returns immediately without touching any state.
void Scaleform_Render_ContextImpl_EntryData_ReleaseNodes() {
}

// @f4 0x1420c6950  Scaleform/gfx/as3/as3_valuestack.cpp:316
namespace ns_Scaleform_GFx_AS3_ValueRegisterFile_ReleaseReserved {
// src: PDB 1.10.155 (class, struct, union, enumeration, member, method and enumerator names, layouts and template arguments of the stand-in types)
namespace Scaleform
{
// src: PDB 1.10.155 (class and its first slots)
class MemoryHeap
{
public:
    virtual ~MemoryHeap();
    virtual void CreateArena(size_t, void*) = 0;
    virtual void DestroyArena(size_t) = 0;
    virtual bool ArenaIsEmpty(size_t) = 0;
    virtual MemoryHeap* CreateHeap(const char*, const void*) = 0;
    virtual void SetLimitHandler(void*) = 0;
    virtual void SetLimit(size_t) = 0;
    virtual void AddRef() = 0;
    virtual void Release() = 0;
    virtual void* Alloc(size_t, const void*) = 0;
    virtual void* Alloc(size_t, size_t, const void*) = 0;
    virtual void* Realloc(void*, size_t) = 0;
    virtual void Free(void*) = 0;
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Memory::pGlobalHeap (src: PDB 1.10.155)

// src: PDB 1.10.155 (Free)
class Memory
{
public:
    static void Free(void* memory) { Scaleform_Memory_pGlobalHeap->Free(memory); }
};

// src: PDB 1.10.155 (class template and its delete operator)
template <int Tag>
class NewOverrideBase
{
public:
    static void operator delete(void* ptr) { Memory::Free(ptr); }
};

// src: PDB 1.10.155 (struct, member Capacity)
struct ArrayDefaultPolicy
{
    size_t Capacity;
};

// src: PDB 1.10.155 (struct template)
template <class ElemT, int Tag>
struct AllocatorDH
{
};

// src: PDB 1.10.155 (struct template, members Data, Size and Policy)
template <class ElemT, class AllocT, class PolicyT>
struct ArrayDataBase
{
    typedef ElemT ValueType;

    ElemT* Data;
    size_t Size;
    PolicyT Policy;
};

// src: PDB 1.10.155 (struct template, base, member pHeap)
template <class ElemT, class AllocT, class PolicyT>
struct ArrayDataDH : public ArrayDataBase<ElemT, AllocT, PolicyT>
{
    void* pHeap;
};

// src: PDB 1.10.155 (class template, member Data, operator[], IsEmpty)
template <class DataT>
class ArrayBase
{
public:
    typedef typename DataT::ValueType ValueType;

    ValueType& operator[](size_t index) { return Data.Data[index]; }
    const ValueType& operator[](size_t index) const { return Data.Data[index]; }
    bool IsEmpty() const { return Data.Size == 0; }

    DataT Data;
};

// src: PDB 1.10.155 (class template, base)
template <class ElemT, int Tag, class PolicyT>
class ArrayDH : public ArrayBase<ArrayDataDH<ElemT, AllocatorDH<ElemT, Tag>, PolicyT> >
{
};

namespace Alg
{
// src: PDB 1.10.155 (function template Max; it takes its two arguments by value, as the library's does)
template <typename T>
__forceinline const T Max(const T a, const T b)
{
    return (b < a) ? a : b;
}
}

namespace GFx
{
class ASStringManager;

// src: PDB 1.10.155 (struct, members)
struct ASStringNode
{
    const char* pData;
    ASStringManager* pManager;
    ASStringNode* pLower;
    unsigned long RefCount;
    unsigned long HashFlags;
    unsigned int Size;
};

namespace AS3
{
template <int Id>
class RefCountCollector;

// src: PDB 1.10.155 (class template, base, member RefCount and the first three virtual slots); the collector links
// before the count are one gap
template <int Id>
class RefCountBaseGC : public NewOverrideBase<Id>
{
public:
    virtual void ForEachChild_GC(RefCountCollector<Id>*, void (*)(RefCountCollector<Id>*, const RefCountBaseGC<Id>**)) const = 0;
    virtual ~RefCountBaseGC();
    virtual void Finalize_GC();

private:
    unsigned char unknown008[0x18];
    mutable unsigned long RefCount;
};

// src: PDB 1.10.155 (class, base)
class GASRefCountBase : public RefCountBaseGC<328>
{
};

// src: PDB 1.10.155 (class, base)
class Object : public GASRefCountBase
{
public:
    unsigned char unknown028[0x20];
};

class Traits;

namespace Instances
{
namespace fl
{
// src: PDB 1.10.155 (class, base)
class Namespace : public GASRefCountBase
{
public:
    unsigned char unknown028[0x40];
};
}
}

// src: PDB 1.10.155 (class, base, members RefCount and pObject, Release): the proxy a weak value holds
class WeakProxy : public NewOverrideBase<328>
{
public:
    void Release() const
    {
        if (--RefCount == 0)
            delete this;
    }

    mutable int RefCount;
    GASRefCountBase* pObject;
};

// src: PDB 1.10.155 (class, member Index, the constructor from a number, Get)
class AbsoluteIndex
{
public:
    explicit AbsoluteIndex(unsigned __int64 v) : Index(v) {}

    unsigned __int64 Get() const { return Index; }

private:
    unsigned __int64 Index;
};

// src: PDB 1.10.155 (class, members Flags, Bonus and value, the constructor, the destructor, the kind
// enumerators, GetKind, the reference helpers, Release, ReleaseInternal, ReleaseWeakRef)
class Value
{
public:
    enum KindType
    {
        kUndefined = 0,
        kBoolean = 1,
        kInt = 2,
        kUInt = 3,
        kNumber = 4,
        kThunk = 5,
        kMethodInd = 6,
        kVTableInd = 7,
        kInstanceTraits = 8,
        kClassTraits = 9,
        kString = 10,
        kNamespace = 11,
        kObject = 12,
        kClass = 13,
        kFunction = 14,
        kThunkFunction = 15,
        kThunkClosure = 16,
        kVTableIndClosure = 17
    };

    Value() : Flags(0), Bonus() {}

    ~Value() { Release(); }

    // the kind lives in the low five flag bits (a literal, the PDB lacks the mask enumerator)
    KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }

private:
    // src: PDB 1.10.155 (union Extra, member pWeakProxy)
    union Extra
    {
        Extra() : pWeakProxy(0) {}

        WeakProxy* pWeakProxy;
    };

    // src: PDB 1.10.155 (unions V1U and V2U, struct VStruct, union VU)
    union V1U
    {
        ASStringNode* VStr;
        Object* VObj;
        Instances::fl::Namespace* VNs;
    };

    union V2U
    {
        Object* VObj;
        const Traits* pTraits;
    };

    struct VStruct
    {
        V1U _1;
        V2U _2;
    };

    union VU
    {
        VU() {}

        double VNumber;
        VStruct VS;
    };

    // the weak-reference bit is 0x200 (a literal, the PDB lacks the enumerator)
    static bool IsRefCounted(const KindType k) { return k > kClassTraits; }
    bool IsRefCounted() const { return IsRefCounted(GetKind()); }
    bool IsWeakRef() const { return (Flags & 0x200) != 0; }

    void SetKind(KindType v) { Flags = (Flags & ~0x1f) | static_cast<unsigned long>(v); }
    void SetWeakRef(bool v) { Flags = (Flags & ~0x200) | (-static_cast<long>(v) & 0x200); }

    void ReleaseInternal();
    void ReleaseWeakRef();

    // the library declares Release force-inlined
    __forceinline void Release()
    {
        if (IsRefCounted())
        {
            if (IsWeakRef())
                ReleaseWeakRef();
            else
                ReleaseInternal();
        }
    }

    unsigned long Flags;
    Extra Bonus;
    VU value;
};

// src: PC_PDB_2019 0x1420c6b30 (function name)
// @f4-second-body 0x1420c6b30
// The weak reference let go: the proxy's count drops and the value becomes undefined
// written after the Scaleform GFx 4.3 source
void Value::ReleaseWeakRef()
{
    Bonus.pWeakProxy->Release();

    Bonus.pWeakProxy = 0;
    value.VS._1.VObj = 0;
    value.VS._2.VObj = 0;

    SetWeakRef(false);
    SetKind(kUndefined);
}

// src: PDB 1.10.155 (class, members ReservedNum and pRF)
class VRFBase
{
public:
    unsigned short ReservedNum;
    Value* pRF;
};

// src: PDB 1.10.155 (class, base, struct Page, members from MaxReservedPageSize, ReleaseReserved)
class ValueRegisterFile : public VRFBase
{
public:
    // src: PDB 1.10.155 (struct, members, PopSize)
    struct Page
    {
        unsigned short CurrPos;
        unsigned short PageSize;
        unsigned short ReservedNum;
        Value* pCurrent;
        Page* pNext;
        Page* pPrev;
        Value Values[1];

        // the page's stack of reserved counts is kept after its values
        unsigned short PopSize()
        {
            return *(reinterpret_cast<const unsigned short*>(Values + PageSize) + --CurrPos);
        }
    };

    void ReleaseReserved(unsigned short n);

private:
    unsigned short MaxReservedPageSize;
    unsigned short MaxAllocatedPageSize;
    Page* pCurrentPage;
    Page* pReserved;
};

// Lets go n reserved values of the current frame; when the page's last reservation goes, the page is kept for later
// src: PC_PDB_2019 0x1420c6950 (function name, parameter name)
// written after the Scaleform GFx 4.3 source
void ValueRegisterFile::ReleaseReserved(unsigned short n)
{
    for (unsigned short slot = 0; slot < n; ++slot)
        pRF[slot].~Value();

    ReservedNum = ReservedNum - n;
    pRF -= pCurrentPage->PopSize();

    if (ReservedNum == 0 && pCurrentPage->pPrev)
    {
        MaxReservedPageSize = Alg::Max(pCurrentPage->PageSize, MaxReservedPageSize);

        Page* prev = pCurrentPage->pPrev;
        pCurrentPage->pPrev = 0;

        pCurrentPage->pNext = pReserved;
        pReserved = pCurrentPage;

        pCurrentPage = prev;
        pCurrentPage->pNext = 0;

        ReservedNum = pCurrentPage->ReservedNum;
        pRF = pCurrentPage->pCurrent;
    }
}

}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ValueRegisterFile_ReleaseReserved

// @f4 0x1420c6a90  Scaleform/gfx/as3/as3_valuestack.cpp:116
namespace ns_Scaleform_GFx_AS3_ValueStack_ReleaseReserved {
// src: PC_PDB_2019 0x1420c6a90

namespace Scaleform
{
namespace GFx
{
namespace AS3
{

class Value
{
public:
    union VU
    {
        void*          p;
        unsigned long long u[2];
    };
    union Extra
    {
        void*          p;
        unsigned long long u;
    };

    unsigned long Flags;    // +0x00
    Extra         Bonus;    // +0x08
    VU            value;    // +0x10

    Value& operator=(const Value& rhs)
    {
        Flags = rhs.Flags;
        Bonus = rhs.Bonus;
        value = rhs.value;
        return *this;
    }
};

class VSBase
{
public:
    Value* pTop;    // +0x00
    Value* pLimit;  // +0x08
};

class ValueStack : public VSBase
{
public:
    struct Page
    {
        unsigned short Count;    // +0x00
        unsigned short Unused0;  // +0x02
        unsigned int   Unused1;  // +0x04
        Value*         pLimit;   // +0x08
        Value*         pTop;     // +0x10
        Page*          pPrev;    // +0x18
        Page*          pNext;    // +0x20
        Value          Values[1];// +0x28
    };

    Page* pCurrentPage;  // +0x10
    Page* pReserved;     // +0x18

    void ReleaseReserved(Value* first);
};

void ValueStack::ReleaseReserved(Value* first)
{
    pCurrentPage->Count--;
    if (pCurrentPage->Count == 0 && pCurrentPage->pNext)
    {
        Page* pPage = pCurrentPage;
        Value* pOldTop = pTop;
        pCurrentPage = pPage->pNext;
        pCurrentPage->pPrev = 0;
        pTop = pCurrentPage->pTop;
        pLimit = pCurrentPage->pLimit;
        pPage->pPrev = pReserved;
        pReserved = pPage;

        Value* pSrc = pPage->Values;
        if (pSrc <= pOldTop)
        {
            do
            {
                if (++pTop)
                {
                    *pTop = *pSrc;
                    pSrc->Flags = 0;
                }
                ++pSrc;
            } while (pSrc <= pOldTop);
        }
    }
    else
    {
        pLimit = first;
    }
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_ValueStack_ReleaseReserved

// @f4 0x1420c6b30  Scaleform/gfx/as3/as3_object.cpp:161
namespace ns_Scaleform_GFx_AS3_Value_ReleaseWeakRef {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

struct MemoryHeap
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060(uint32_t* refCount);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform { namespace GFx { namespace AS3 {

class Value
{
public:
    struct Extra
    {
        uint32_t* refCount;
    };

    struct VU
    {
        uint64_t unknown000;
        uint64_t unknown008;
    };

    void ReleaseWeakRef();

    unsigned long Flags;
    uint8_t unknown004[0x4];
    Extra Bonus;
    VU value;
};

} } }

void Scaleform::GFx::AS3::Value::ReleaseWeakRef()
{
    uint32_t* refCount = Bonus.refCount;
    if (--*refCount == 0)
    {
        Scaleform_Memory_pGlobalHeap->unknown060(refCount);
    }
    Bonus.refCount = nullptr;
    value.unknown000 = 0;
    value.unknown008 = 0;
    Flags &= 0xfffffde0;
}
}   // namespace ns_Scaleform_GFx_AS3_Value_ReleaseWeakRef

// @f4 0x1420c6be0  Scaleform/gfx/as3/as3_vm.h:243
namespace ns_Scaleform_GFx_AS3_MultinameHash_Remove {
struct Counter;
struct RefCounted;

struct LocalRefCounted {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    int32_t refCount;
};

struct Namespace {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t flags;
};

struct Object {
    LocalRefCounted* object;
    Namespace* holder;
};

void Scaleform_HashSetBase_RemoveAlt_MultinameHash(void* self, Object* pair);
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(RefCounted*);
void Scaleform_GFx_ASStringNode_ReleaseNode(Counter*);

void Scaleform_GFx_AS3_MultinameHash_Remove(void* self, LocalRefCounted** name, Namespace* ns)
{
    LocalRefCounted* object = *name;
    ++object->refCount;

    Object pair;
    pair.object = object;
    pair.holder = ns;

    if (ns != 0)
        ns->flags = (ns->flags + 1) & 0x8fbfffff;

    Scaleform_HashSetBase_RemoveAlt_MultinameHash(self, &pair);

    if (ns != 0 && (reinterpret_cast<uintptr_t>(ns) & 1) == 0)
    {
        uint32_t flags = ns->flags;
        if ((flags & 0x3fffff) != 0)
        {
            ns->flags = flags - 1;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal((RefCounted*)ns);
        }
    }

    if (--object->refCount == 0)
        Scaleform_GFx_ASStringNode_ReleaseNode((Counter*)object);
}
}   // namespace ns_Scaleform_GFx_AS3_MultinameHash_Remove

// @f4 0x1420c6c60  Scaleform/gfx/as3/as3_movieroot.cpp:1172
namespace ns_Scaleform_GFx_AS3_MovieRoot_RemoveActionQueueEntriesFor {
struct Outer;
void Scaleform_RefCountNTSImpl_Release(Outer*);

struct ListEntry {
    ListEntry* next;
    uint64_t unk08;
    void* object;
};

struct MovieRoot {
    uint8_t unk00[0x88];
    ListEntry* buckets[1];
    void RemoveActionQueueEntriesFor(int index, void* object);
};

void MovieRoot::RemoveActionQueueEntriesFor(int lvl, void* dobj)
{
    ListEntry* entry = buckets[lvl * 3];
    while (entry != 0)
    {
        void* current = entry->object;
        if (current == dobj)
        {
            if (current != 0)
                Scaleform_RefCountNTSImpl_Release((Outer*)current);
            entry->object = 0;
        }
        entry = entry->next;
    }
}
}   // namespace ns_Scaleform_GFx_AS3_MovieRoot_RemoveActionQueueEntriesFor

// @f4 0x1420c6cc0  Scaleform/gfx/as3/as3_vm.cpp:2048
extern uint64_t Scaleform_GFx_AS3_VMAppDomain_RemoveChild(uint64_t);

uint8_t Scaleform_GFx_AS3_VM_RemoveAppDomain(int64_t self)
{
  uint8_t removeChild;

  if (*(char *)(self + 10) == '\0') {
    removeChild = (uint8_t)Scaleform_GFx_AS3_VMAppDomain_RemoveChild((uint64_t)(*(uint64_t *)(self + 0x198)));
    return removeChild;
  }
  return 0;
}

// @f4 0x1420c6ce0  Scaleform/kernel/sf_array.h:578
namespace ns_Scaleform_ArrayBase_RemoveAt_Accelerometer {
struct MemoryHeap
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060(void* pointer);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
extern void* memmove_2(void* destination, const void* source, uint64_t size);

void Scaleform_ArrayBase_RemoveAt_Accelerometer(ArrayData* object, uint64_t index)
{
    uint64_t count = object->count;
    if (count == 1)
    {
        if ((object->unknown010 & ~1ull) > 0ull)
        {
            uint64_t* elements = object->elements;
            if (elements != NULL)
            {
                MemoryHeap* allocator = Scaleform_Memory_pGlobalHeap;
                allocator->unknown060(elements);
                object->elements = NULL;
            }
            object->unknown010 = 0;
        }
        object->count = 0;
    }
    else
    {
        uint64_t* elements = object->elements;
        memmove_2(elements + index, elements + index + 1, (count - index) * 8 - 8);
        --object->count;
    }
}
}   // namespace ns_Scaleform_ArrayBase_RemoveAt_Accelerometer

// @f4 0x1420c6d60  Scaleform/kernel/sf_array.h:578
namespace ns_Scaleform_ArrayBase_RemoveAt_fl_external {
struct MemoryHeap
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060(void* pointer);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
extern void* memmove_2(void* destination, const void* source, uint64_t size);

void Scaleform_ArrayBase_RemoveAt_fl_external(ArrayData* object, uint64_t index)
{
    uint64_t count = object->count;
    if (count == 1)
    {
        if ((object->unknown010 & ~1ull) > 0ull)
        {
            uint64_t* elements = object->elements;
            if (elements != NULL)
            {
                MemoryHeap* allocator = Scaleform_Memory_pGlobalHeap;
                allocator->unknown060(elements);
                object->elements = NULL;
            }
            object->unknown010 = 0;
        }
        object->count = 0;
    }
    else
    {
        uint64_t* elements = object->elements;
        memmove_2(elements + index, elements + index + 1, (count - index) * 8 - 8);
        --object->count;
    }
}
}   // namespace ns_Scaleform_ArrayBase_RemoveAt_fl_external

// @f4 0x1420c6de0  Scaleform/kernel/sf_array.h:578
namespace ns_Scaleform_ArrayBase_RemoveAt_Geolocation {
struct MemoryHeap
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060(void* pointer);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
extern void* memmove_2(void* destination, const void* source, uint64_t size);

void Scaleform_ArrayBase_RemoveAt_Geolocation(ArrayData* object, uint64_t index)
{
    uint64_t count = object->count;
    if (count == 1)
    {
        if ((object->unknown010 & ~1ull) > 0ull)
        {
            uint64_t* elements = object->elements;
            if (elements != NULL)
            {
                MemoryHeap* allocator = Scaleform_Memory_pGlobalHeap;
                allocator->unknown060(elements);
                object->elements = NULL;
            }
            object->unknown010 = 0;
        }
        object->count = 0;
    }
    else
    {
        uint64_t* elements = object->elements;
        memmove_2(elements + index, elements + index + 1, (count - index) * 8 - 8);
        --object->count;
    }
}
}   // namespace ns_Scaleform_ArrayBase_RemoveAt_Geolocation

// @f4 0x1420c6e60  Scaleform/kernel/sf_array.h:578
namespace ns_Scaleform_ArrayBase_RemoveAt_GlobalObject {
struct MemoryHeap
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060(void* pointer);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
extern void* memmove_2(void* destination, const void* source, uint64_t size);

void Scaleform_ArrayBase_RemoveAt_GlobalObject(ArrayData* object, uint64_t index)
{
    uint64_t count = object->count;
    if (count == 1)
    {
        if ((object->unknown010 & ~1ull) > 0ull)
        {
            uint64_t* elements = object->elements;
            if (elements != NULL)
            {
                MemoryHeap* allocator = Scaleform_Memory_pGlobalHeap;
                allocator->unknown060(elements);
                object->elements = NULL;
            }
            object->unknown010 = 0;
        }
        object->count = 0;
    }
    else
    {
        uint64_t* elements = object->elements;
        memmove_2(elements + index, elements + index + 1, (count - index) * 8 - 8);
        --object->count;
    }
}
}   // namespace ns_Scaleform_ArrayBase_RemoveAt_GlobalObject

// @f4 0x1420c6ee0  Scaleform/kernel/sf_array.h:578
namespace ns_Scaleform_ArrayBase_RemoveAt_VMAbcFile {
struct MemoryHeap
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060(void* pointer);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
extern void* memmove_2(void* destination, const void* source, uint64_t size);

void Scaleform_ArrayBase_RemoveAt_VMAbcFile(ArrayData* object, uint64_t index)
{
    uint64_t count = object->count;
    if (count == 1)
    {
        if ((object->unknown010 & ~1ull) > 0ull)
        {
            uint64_t* elements = object->elements;
            if (elements != NULL)
            {
                MemoryHeap* allocator = Scaleform_Memory_pGlobalHeap;
                allocator->unknown060(elements);
                object->elements = NULL;
            }
            object->unknown010 = 0;
        }
        object->count = 0;
    }
    else
    {
        uint64_t* elements = object->elements;
        memmove_2(elements + index, elements + index + 1, (count - index) * 8 - 8);
        --object->count;
    }
}
}   // namespace ns_Scaleform_ArrayBase_RemoveAt_VMAbcFile

// @f4 0x1420c6f60  Scaleform/kernel/sf_array.h:578
namespace ns_Scaleform_ArrayBase_RemoveAt_InteractiveObject_323 {
// src: PC_PDB_2019 0x1420c6f60 (declaration types; members are read and written at byte offsets)

void Scaleform_ArrayDataBase_ResizeNoConstruct_InteractiveObject_323(uint8_t*, uint8_t*, uint64_t);
void Scaleform_RefCountNTSImpl_Release(uint8_t*);
void memmove_2(uint64_t, uint64_t, uint64_t);

void Scaleform_ArrayBase_RemoveAt_InteractiveObject_323(uint8_t* self, uint64_t index)
{
    if ((*(uint64_t*)(self + 0x8) == (uint64_t)1)) {
        Scaleform_ArrayDataBase_ResizeNoConstruct_InteractiveObject_323(self, self, (uint64_t)0);
        return;
    } else {
        if ((*(uint64_t*)(((uint8_t*)(uint8_t*)*(uint64_t*)(self) + index * 8)) != (uint64_t)0)) {
            Scaleform_RefCountNTSImpl_Release((uint8_t*)*(uint64_t*)(((uint8_t*)(uint8_t*)*(uint64_t*)(self) + index * 8)));
        }
        memmove_2((*(uint64_t*)(self) + (index * (uint64_t)8)), ((*(uint64_t*)(self) + (index * (uint64_t)8)) + (uint64_t)8), (((*(uint64_t*)(self + 0x8) - index) * (uint64_t)8) + 0xfffffffffffffff8ull));
        *(uint64_t*)(self + 0x8) = (*(uint64_t*)(self + 0x8) - (uint64_t)1);
        return;
    }
}
}   // namespace ns_Scaleform_ArrayBase_RemoveAt_InteractiveObject_323

// @f4 0x1420c6fd0  Scaleform/kernel/sf_array.h:578
namespace ns_Scaleform_ArrayBase_RemoveAt_VMAppDomain {
// src: PC_PDB_2019 0x1420c6fd0 (declaration types; members are read and written at byte offsets)

void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(uint8_t*);
void Scaleform_ArrayDataBase_ResizeNoConstruct_VMAppDomain(uint8_t*, uint8_t*, uint64_t);
void memmove_2(uint64_t, uint64_t, uint64_t);

void Scaleform_ArrayBase_RemoveAt_VMAppDomain(uint8_t* self, uint64_t index)
{
    uint64_t t0;
    uint64_t t1;
    if ((*(uint64_t*)(self + 0x8) == (uint64_t)1)) {
        Scaleform_ArrayDataBase_ResizeNoConstruct_VMAppDomain(self, self, (uint64_t)0);
        return;
    } else {
        t0 = *(uint64_t*)(self);
        t1 = *(uint64_t*)(((uint8_t*)(uint8_t*)t0 + index * 8));
        if ((t1 != (uint64_t)0)) {
            if (((uint8_t)((uint8_t)t1 & (uint8_t)0x1) != (uint8_t)0x0)) {
                *(uint64_t*)((uint8_t*)(uint8_t*)(t0 + (index * (uint64_t)8))) = (t1 + 0xffffffffffffffffull);
            } else {
                if (((*(uint32_t*)((uint8_t*)(uint8_t*)t1 + 0x20) & 0x3fffff) != 0)) {
                    *(uint32_t*)((uint8_t*)(uint8_t*)t1 + 0x20) = (*(uint32_t*)((uint8_t*)(uint8_t*)t1 + 0x20) - 1);
                    Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal((uint8_t*)t1);
                }
            }
        }
        memmove_2((*(uint64_t*)(self) + (index * (uint64_t)8)), ((*(uint64_t*)(self) + (index * (uint64_t)8)) + (uint64_t)8), (((*(uint64_t*)(self + 0x8) - index) * (uint64_t)8) + 0xfffffffffffffff8ull));
        *(uint64_t*)(self + 0x8) = (*(uint64_t*)(self + 0x8) - (uint64_t)1);
        return;
    }
}
}   // namespace ns_Scaleform_ArrayBase_RemoveAt_VMAppDomain

// @f4 0x1420c7060  Scaleform/kernel/sf_array.h:578
namespace ns_Scaleform_ArrayBase_RemoveAt_WeakPtr {
struct MemoryManager;

extern MemoryManager* Scaleform_Memory_pGlobalHeap;

void Scaleform_ArrayDataBase_ResizeNoConstruct_DisplayObject(void* array, void* element, uint64_t unused);
void memmove_2(void* dest, const void* src, size_t size);

struct PtrArray
{
    void** data;
    uint64_t size;
};

void Scaleform_ArrayBase_RemoveAt_WeakPtr(PtrArray* array, uint64_t index)
{
    if (array->size == 1)
    {
        Scaleform_ArrayDataBase_ResizeNoConstruct_DisplayObject(array, array, 0);
        return;
    }

    void* item = array->data[index];
    if (item != 0)
    {
        if (--*(int*)item == 0)
        {
            void* manager = (*&Scaleform_Memory_pGlobalHeap);
            void** vtable = *(void***)manager;
            ((void (*)(void*, void*))vtable[12])(manager, item);
        }
    }

    memmove_2(&array->data[index], &array->data[index + 1], (array->size - index - 1) * 8);
    --array->size;
}
}   // namespace ns_Scaleform_ArrayBase_RemoveAt_WeakPtr

// @f4 0x1420c7240  Scaleform/gfx/as3/as3_vm.cpp:1795
namespace ns_Scaleform_GFx_AS3_VMAppDomain_RemoveChild {
extern "C" void* memmove_2(void* dst, const void* src, size_t n);

namespace Scaleform {
namespace GFx {
namespace AS3 {

class VMAppDomain;

template <class T> struct SPtr {
    T* pObject;
};

struct GASRefCountBase {
    char pad[0x20];
    unsigned refCount;
};

void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void* obj);
void Scaleform_ArrayDataBase_ResizeNoConstruct_VMAppDomain(void* array, const void* newSize, unsigned long long size);

struct DomainArray {
    SPtr<VMAppDomain>* Data;
    unsigned long long Size;
    void RemoveAt(unsigned long long i)
    {
        unsigned long long* slot = (unsigned long long*)&Data[i];
        unsigned long long v = *slot;
        if (v) {
            if (v & 1) {
                *slot = v - 1;
            } else {
                GASRefCountBase* rc = (GASRefCountBase*)v;
                if (rc->refCount & 0x3FFFFF) {
                    rc->refCount--;
                    Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(rc);
                }
            }
        }
        memmove_2(&Data[i], &Data[i + 1], (Size - i - 1) * 8);
        Size--;
    }
};

class VMAppDomain {
public:
    bool RemoveChild(VMAppDomain& childDomain);

    char base[0x28];
    VMAppDomain* ParentDomain;
    char classTraitsSet[0x10];
    DomainArray ChildDomains;
};

// src: PC_PDB_2019 0x1420c7240
bool VMAppDomain::RemoveChild(VMAppDomain& childDomain)
{
    for (unsigned long long i = 0; i < ChildDomains.Size; i++) {
        VMAppDomain* child = ChildDomains.Data[i].pObject;
        if (child == &childDomain) {
            if (ChildDomains.Size == 1) {
                Scaleform_ArrayDataBase_ResizeNoConstruct_VMAppDomain(&ChildDomains, &ChildDomains, 0);
            } else {
                ChildDomains.RemoveAt(i);
            }
            return true;
        }
        if (child->RemoveChild(childDomain))
            return true;
    }
    return false;
}

} } }
}   // namespace ns_Scaleform_GFx_AS3_VMAppDomain_RemoveChild

// @f4 0x1420c7320  Scaleform/gfx/as3/as3_avmdisplayobjcontainer.cpp:119
namespace ns_Scaleform_GFx_AS3_AvmDisplayObjContainer_RemoveChildAt {
namespace Scaleform
{
class RefCountNTSImpl
{
public:
    virtual ~RefCountNTSImpl();
    void AddRef() const { ++RefCount; }
    void Release() const;

private:
    mutable int RefCount;
};

class WeakPtrProxy;

class RefCountWeakSupportImpl : public RefCountNTSImpl
{
    mutable WeakPtrProxy* pWeakProxy;
};

namespace Render
{
class TreeNode;
class TreeContainer;
class Cxform;
class FilterSet;
template <class T> class Matrix2x4;
template <class T> class Matrix3x4;
template <class T> class Matrix4x4;
template <class T> class Rect;
template <class T> class Point;
enum BlendMode : int;
}

namespace GFx
{
class AvmDisplayObjContainerBase;
class AvmInteractiveObjBase;
class AvmSpriteBase;
class AvmTextFieldBase;
class CharacterDef;
class CharacterHandle;
class DisplayObject;
class DisplayObjectBase;
class DrawingContext;
class EventId;
class FontManager;
class InteractiveObject;
class MovieDefImpl;
class MovieDefRootNode;
class ResourceId;

class MovieImpl
{
public:
    void RemoveTopmostLevelCharacter(DisplayObjectBase* child);
};

class ASMovieRootBase
{
public:
    virtual ~ASMovieRootBase();

    // src: reasoned from the movie-root access
    int AVMVersion;
    MovieImpl* pMovieImpl;
};

class AvmDisplayObjBase
{
public:
    virtual ~AvmDisplayObjBase();
    virtual AvmInteractiveObjBase* ToAvmInteractiveObjBase();
    virtual AvmDisplayObjContainerBase* ToAvmDispContainerBase();
    virtual AvmSpriteBase* ToAvmSpriteBase();
    virtual AvmTextFieldBase* ToAvmTextFieldBase();
    virtual bool OnEvent(const EventId&);
    virtual bool OnKeyEvent(const EventId&, unsigned char*);
    virtual bool HasEventHandler(const EventId&) const;
    virtual bool DetachChild(DisplayObjectBase*);
    virtual void ForceShutdown();
    virtual const char* GetDefaultASClassName() const;
    virtual unsigned int CreateASInstance(bool);
    virtual void OnAdded(bool);
    virtual void OnRemoved(bool);
};

// src: PC_PDB_2019 0x1420c7320
class DisplayObjectBase : public RefCountWeakSupportImpl
{
public:
    virtual MovieDefImpl* GetResourceMovieDef() const;
    virtual FontManager* GetFontManager() const;
    virtual CharacterDef* GetCharacterDef() const;
    virtual unsigned int GetVersion() const;
    virtual bool OnEvent(const EventId&);
    virtual void OnEventLoad();
    virtual void OnEventUnload();
    virtual bool OnUnloading();
    virtual void AdvanceFrame(bool, float);
    virtual void Restart();
    virtual const Render::Matrix2x4<float>& GetMatrix() const;
    virtual void SetMatrix(const Render::Matrix2x4<float>&);
    virtual const Render::Matrix3x4<float>& GetMatrix3D() const;
    virtual void SetMatrix3D(const Render::Matrix3x4<float>&);
    virtual void UpdateTransform3D();
    virtual void UpdateViewAndPerspective();
    virtual bool GetViewMatrix3D(Render::Matrix3x4<float>*, bool) const;
    virtual void SetViewMatrix3D(const Render::Matrix3x4<float>&);
    virtual bool GetProjectionMatrix3D(Render::Matrix4x4<float>*, bool) const;
    virtual void SetProjectionMatrix3D(const Render::Matrix4x4<float>&);
    virtual void SetX(double);
    virtual void SetY(double);
    virtual void SetZ(double);
    virtual void SetXScale(double);
    virtual void SetYScale(double);
    virtual void SetZScale(double);
    virtual void SetRotation(double);
    virtual void SetXRotation(double);
    virtual void SetYRotation(double);
    virtual void SetWidth(double);
    virtual void SetHeight(double);
    virtual void SetAlpha(double);
    virtual void SetCxform(const Render::Cxform&);
    virtual void SetVisible(bool);
    virtual bool GetVisible() const;
    virtual void SetRatio(float);
    virtual float GetRatio() const;
    virtual void SetBlendMode(Render::BlendMode);
    virtual void SetFilters(const Render::FilterSet*);
    virtual void SetCacheAsBitmap(bool);
    virtual bool GetCacheAsBitmap() const;
    virtual bool Has3D();
    virtual Render::TreeContainer* GetRenderContainer();
    virtual void SetScrollRect(const Render::Rect<double>*);
    virtual Render::Rect<float> GetBounds(const Render::Matrix2x4<float>&) const;
    virtual Render::Rect<float> GetRectBounds(const Render::Matrix2x4<float>&) const;
    virtual bool PointTestLocal(const Render::Point<float>&, unsigned char) const;
    virtual void SetScale9Grid(const Render::Rect<float>&);
    virtual Render::Rect<float> GetScale9Grid() const;
    virtual void PropagateScale9GridExists();
    virtual InteractiveObject* GetTopParent(bool) const;
    virtual bool GetAcceptAnimMoves() const;
    virtual void SetAcceptAnimMoves(bool);

    AvmDisplayObjBase* GetAvmObj()
    {
        // src: PC_PDB_2019 0x1420c7320
        return reinterpret_cast<AvmDisplayObjBase*>(reinterpret_cast<uint32_t*>(this) + AvmObjOffset);
    }

    bool IsTopmostLevelFlagSet() const
    {
        return (Flags / 32768u) % 2u == 1u;
    }

    bool IsInteractiveObject() const
    {
        return (static_cast<unsigned char>(Flags) / 128u) % 2u == 1u;
    }

    bool IsDisplayObject() const
    {
        return (Flags / 256u) % 2u == 1u;
    }

    // src: reasoned from the display-object flags
    struct CharacterFlags
    {
        unsigned short : 7;
        unsigned short Interactive : 1;
        unsigned short DisplayObject : 1;
        unsigned short : 6;
        unsigned short TopmostLevel : 1;
    };

    class LogBase
    {
    public:
        virtual void LogMessage();
    };

    LogBase Log;
    ASMovieRootBase* pASRoot;
    unsigned int Id;
    int Depth;
    unsigned int CreateFrame;
    InteractiveObject* pParent;
    float LastHitTestX;
    float LastHitTestY;
    Render::TreeNode* pRenNode;
    struct GeomDataType* pGeomData;
    struct PerspectiveDataType* pPerspectiveData;
    struct IndirectTransformDataType* pIndXFormData;
    unsigned short ClipDepth;
    union
    {
        unsigned short Flags;
        CharacterFlags Character;
    };
    unsigned char BlendMode;
    unsigned char AvmObjOffset;
};

class DisplayObject : public DisplayObjectBase
{
public:
    void SetMask(DisplayObject* mask);

    // src: reasoned from timeline detach and mask handling
    enum { TimelineObject = 1 };
    CharacterHandle* pNameHandle;
    DisplayObject* pMaskCharacter;
    struct ScrollRectInfo* pScrollRect;
    unsigned short Flags;
};

class InteractiveObject : public DisplayObject
{
public:
    bool IsInPlayList() const;

    // src: reasoned from the play lists and focus handling
    InteractiveObject* pPlayPrev;
    InteractiveObject* pPlayNext;
    InteractiveObject* pPlayPrevOpt;
    InteractiveObject* pPlayNextOpt;
    InteractiveObject* pNextUnloaded;
    void (*pDisplayCallback)(void*);
    void* pDisplayCallbackUserData;
    unsigned int Flags;
    unsigned short FocusGroupMask;
    unsigned short RollOverCount;
};

class DisplayList
{
public:
    void RemoveEntryAtIndex(DisplayObjectBase* owner, size_t index);

    // src: reasoned from lookup and removal of display list entries
    struct DisplayEntry
    {
        DisplayObjectBase* pCharacter;
        unsigned int TreeIndex;
        unsigned int MaskTreeIndex;
    };

    enum { DepthMappingsInvalid = 3 };
    DisplayEntry* Entries;
    size_t Size;
    size_t Capacity;
    DisplayObject* pCachedChar;
    void* pDepthToIndexMap;
    unsigned short ModId;
    unsigned char Flags;
};

class DisplayObjContainer : public InteractiveObject
{
public:
    MovieDefRootNode* pRootNode; // src: reasoned from AssignRootNode
    DisplayList mDisplayList;
};

class AvmInteractiveObjBase
{
public:
    virtual ~AvmInteractiveObjBase();
};

class AvmDisplayObjContainerBase
{
public:
    virtual ~AvmDisplayObjContainerBase();
};

namespace AS3
{
class AvmDisplayObj : public AvmDisplayObjBase
{
public:
    void OnDetachFromTimeline();

    // src: reasoned from the display object and its script binding
    void* pAS3Obj;
    void* pAppDomain;
    DisplayObject* pDispObj;
    const char* pClassName;
    void* pClass;
    unsigned int Flags;
};

class AvmInteractiveObj : public AvmDisplayObj, public AvmInteractiveObjBase
{
public:
    void MoveBranchInPlayList();

    unsigned int MouseOverCnt; // src: reasoned from DecrementMouseOverCnt
};

// src: PC_PDB_2019 0x1420c7320
class AvmDisplayObjContainer : public AvmInteractiveObj, public AvmDisplayObjContainerBase
{
public:
    DisplayObjectBase* RemoveChildAt(unsigned int index);
};

DisplayObjectBase* AvmDisplayObjContainer::RemoveChildAt(unsigned int index)
{
    if (index >= static_cast<unsigned int>(static_cast<DisplayObjContainer*>(pDispObj)->mDisplayList.Size))
        return nullptr;

    DisplayList& displayList = static_cast<DisplayObjContainer*>(pDispObj)->mDisplayList;
    DisplayObjectBase* child = displayList.Entries[index].pCharacter;
    if (child)
        child->AddRef();

    if (static_cast<unsigned char>(child->Flags >> 8) & 1)
        static_cast<DisplayObject*>(child)->SetMask(nullptr);

    if (child->IsTopmostLevelFlagSet())
        pDispObj->pASRoot->pMovieImpl->RemoveTopmostLevelCharacter(child);

    displayList.RemoveEntryAtIndex(pDispObj, index);
    displayList.Flags |= DisplayList::DepthMappingsInvalid;

    const unsigned short flags = child->Flags;
    const bool isInteractive = (flags / 128u) % 2u == 1u;
    const bool isDisplayObject = (flags / 256u) % 2u == 1u;
    InteractiveObject* interactive = isInteractive ? static_cast<InteractiveObject*>(child) : nullptr;
    DisplayObject* display = isDisplayObject ? static_cast<DisplayObject*>(child) : nullptr;
    AvmDisplayObjBase* avmDisplay;
    if (!display)
        avmDisplay = nullptr;
    else
        avmDisplay = display->GetAvmObj();
    avmDisplay->OnRemoved(false);
    child->pParent = nullptr;

    if (interactive && interactive->IsInPlayList())
        static_cast<AvmInteractiveObj*>(interactive->GetAvmObj()->ToAvmInteractiveObjBase())->MoveBranchInPlayList();

    DisplayObject* displayChild = static_cast<DisplayObject*>(child);
    if (static_cast<unsigned char>(displayChild->Flags) & DisplayObject::TimelineObject)
    {
        displayChild->Flags &= static_cast<unsigned short>(~DisplayObject::TimelineObject);
        displayChild->SetAcceptAnimMoves(false);
        child->CreateFrame = 0;
        AvmDisplayObj* avmChild = static_cast<AvmDisplayObj*>(child->GetAvmObj());
        child->Depth = -1;
        avmChild->OnDetachFromTimeline();
    }

    child->Release();
    return child;
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_AvmDisplayObjContainer_RemoveChildAt

// @f4 0x1420c74a0  Scaleform/gfx/as3/as3_vm.cpp:1860
namespace ns_Scaleform_GFx_AS3_VMAppDomain_RemoveClassTraitValue {
extern void Scaleform_GFx_AS3_MultinameHash_RemoveValue(uint64_t, uint64_t);

void Scaleform_GFx_AS3_VMAppDomain_RemoveClassTraitValue(int64_t self,uint64_t val)
{

  Scaleform_GFx_AS3_MultinameHash_RemoveValue((uint64_t)(self + 0x30), (uint64_t)(&val));
  return;
}
}   // namespace ns_Scaleform_GFx_AS3_VMAppDomain_RemoveClassTraitValue

// @f4 0x1420c74c0  Scaleform/gfx/as3/as3_vm.h:1003
namespace ns_Scaleform_GFx_AS3_VMFile_RemoveClassTraitValue {
struct VMFile;
struct Object2;

struct VMFile
{
    uint8_t pad0[0x30];
    Object2* m30; // +0x30
    void RemoveClassTraitValue(void* apArg2);
};

struct Object2
{
    uint8_t pad0[0x30];
    unsigned char m30; // +0x30
};

void Scaleform_GFx_AS3_MultinameHash_RemoveValue(void*, void*);

void VMFile::RemoveClassTraitValue(void* val)
{
    void* tmp;
    Object2* value = m30;
    tmp = val;
    Scaleform_GFx_AS3_MultinameHash_RemoveValue(&value->m30, &tmp);
}
}   // namespace ns_Scaleform_GFx_AS3_VMFile_RemoveClassTraitValue

// @f4 0x1420c74e0  Scaleform/gfx/GFx_InteractiveObject.h:416
// Empty stub: returns immediately without touching any state.
void Scaleform_GFx_InteractiveObject_RemoveDisplayObject() {
}

// @f4 0x1420c74f0  Scaleform/gfx/as3/as3_gfxvalueimpl.cpp:885
namespace ns_Scaleform_GFx_Value_ObjectInterface_RemoveElements {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Impl {

class SparseArray
{
public:
    uint32_t count000;
    void CutMultipleAt(uint64_t start, uint64_t end, SparseArray * output);
};

}
}

namespace Value {

struct ObjectData
{
    uint8_t unknown000[0x40];
    AS3::Impl::SparseArray array040;
};

class ObjectInterface
{
public:
    bool RemoveElements(void * object, unsigned int index, int count);
};

bool ObjectInterface::RemoveElements(void * pdata, unsigned int idx, int count)
{
    ObjectData * data = (ObjectData *)pdata;
    AS3::Impl::SparseArray * array = &data->array040;
    uint32_t length = array->count000;
    if (idx >= length)
        return false;
    uint32_t limit;
    if (count < 0)
        limit = length - idx;
    else
        limit = (uint32_t)count;
    uint32_t remaining = length - idx;
    if (remaining < limit)
        limit = remaining;
    array->CutMultipleAt(idx, limit, nullptr);
    return true;
}

}
}
}
}   // namespace ns_Scaleform_GFx_Value_ObjectInterface_RemoveElements

// @f4 0x1420c7540  Scaleform/gfx/as3/as3_movieroot.cpp:2876
namespace ns_Scaleform_GFx_AS3_MovieRoot_RemoveFromAccelerometers {
// src: PC_PDB_2019 0x1420c7540
// Finds the accelerometer in the movie's list and clears the slot it found.

namespace Scaleform
{
	namespace GFx
	{
		namespace AS3
		{
			namespace Instances
			{
				namespace fl_sensors
				{
					class Accelerometer
					{
					};
				}
			}

			class MovieRoot
			{
			public:
				void RemoveFromAccelerometers(Instances::fl_sensors::Accelerometer* pAccelerometer);

			private:
				struct AccelerometerArray
				{
					Instances::fl_sensors::Accelerometer** pData;   // 0x0
					unsigned __int64 Size;                          // 0x8
					unsigned __int64 Capacity;                      // 0x10

					unsigned __int64 Find(Instances::fl_sensors::Accelerometer* pItem, unsigned __int64 uiSize) const
					{
						for (unsigned __int64 i = 0; i < uiSize; i++)
						{
							if (pData[i] == pItem)
								return i;
						}

						return (unsigned __int64)-1;
					}
				};

				unsigned char m_unk0[0x478];            // 0x0
				AccelerometerArray* m_pAccelerometers;  // 0x478
			};

			void MovieRoot::RemoveFromAccelerometers(Instances::fl_sensors::Accelerometer* pAccelerometer)
			{
				if (m_pAccelerometers)
				{
					unsigned __int64 size = m_pAccelerometers->Size;
					unsigned __int64 idx = m_pAccelerometers->Find(pAccelerometer, size);

					if (idx != (unsigned __int64)-1)
						m_pAccelerometers->pData[idx] = 0;
				}
			}
		}
	}
}
}   // namespace ns_Scaleform_GFx_AS3_MovieRoot_RemoveFromAccelerometers

// @f4 0x1420c7590  Scaleform/gfx/as3/as3_movieroot.cpp:2981
namespace ns_Scaleform_GFx_AS3_EventChains_RemoveFromChain {
struct MemoryHeap {
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void Unk_05();
    virtual void Unk_06();
    virtual void Unk_07();
    virtual void Unk_08();
    virtual void Unk_09();
    virtual void Unk_0A();
    virtual void Unk_0B();
    virtual void Unk_0C(__int64);
};

extern __int64 Scaleform_Memory_pGlobalHeap;
__int64 Scaleform_GFx_AS3_EventChains_FindObjectIndexInChain(__int64, __int64, __int64, __int64);

void Scaleform_GFx_AS3_EventChains_RemoveFromChain(__int64 obj, int evtId, __int64 value2)
{
    __int64 ptr;
    __int64 value3;
    __int64 value4;
    __int64 value5;
    __int64 value6;
    __int64 value7;
    __int64 ptr2;
    __int64 value8;
    __int64 value9;
    __int64 value10;
    __int64 ptr3;
    __int64 ptr4;
    __int64 ptr5;
    __int64 objectIndexInChain;
    __int64 ptr6;
    __int64 ptr7;
    __int64 ptr8;
    ptr = *(__int64*)obj;
    if (ptr != 0) {
        value3 = *(__int64*)(ptr + 8);
        value4 = evtId & value3;
        value5 = ptr + 16;
        value6 = value4;
        value7 = value4;
        ptr2 = value5 + (value6 << 5);
        if (*(__int64*)ptr2 != -2) {
            if ((*(int*)(ptr2 + 8) & value3) == value4) {
                again:
                value8 = *(int*)(ptr2 + 8);
                if ((value8 & value3) == value4) {
                    if ((unsigned int)value8 == evtId) goto done;
                }
                value7 = *(__int64*)ptr2;
                if (value7 == -1) goto done2;
                ptr2 = ptr + 16 + (value7 << 5);
                goto again;
                done:
                if (value7 >= 0) {
                    value9 = ptr + 24;
                    value10 = value7 << 5;
                    ptr3 = value9 + value10;
                    if (ptr3 != 0) {
                        ptr4 = ptr3 + 8;
                        if (ptr4 != 0) {
                            ptr5 = *(__int64*)ptr4;
                            objectIndexInChain = Scaleform_GFx_AS3_EventChains_FindObjectIndexInChain(obj, ptr5, value2, value10);
                            if (objectIndexInChain != -1) {
                                ptr6 = *(__int64*)ptr5;
                                ptr7 = *(__int64*)(ptr6 + objectIndexInChain * 8);
                                ptr8 = ptr6 + (objectIndexInChain << 3);
                                if (ptr7 != 0) {
                                    *(int*)ptr7 -= 1;
                                    if (*(int*)ptr7 == 0) {
                                        ((MemoryHeap*)Scaleform_Memory_pGlobalHeap)->Unk_0C(ptr7);
                                    }
                                }
                                *(__int64*)ptr8 = 0;
                            }
                        }
                    }
                }
            }
        }
        done2:;
    }
}
}   // namespace ns_Scaleform_GFx_AS3_EventChains_RemoveFromChain

// @f4 0x1420c77c0  Scaleform/gfx/as3/as3_movieroot.cpp:4259
namespace ns_Scaleform_GFx_AS3_MovieRoot_RemoveLoadedMovieDef {
// src: PC_PDB_2019 0x1420c77c0 (Scaleform::GFx::AS3::MovieRoot::RemoveLoadedMovieDef, Scaleform/GFx/AS3/AS3_All.cpp)
// Drops one use of a loaded movie definition; the entry is removed once nothing uses it.

namespace Scaleform {

typedef unsigned __int64 UPInt;
typedef __int64 SPInt;

template <class T, int SID>
struct AllocatorLH {
};

// src: Scaleform SDK (IdentityHash)
template <class C>
class IdentityHash {
public:
    UPInt operator()(const C& data) const { return (UPInt)data; }
};

// src: Scaleform SDK (HashNode)
template <class C, class U, class HashF>
struct HashNode {
    struct NodeHashF {
        template <class K>
        UPInt operator()(const K& data) const { return HashF()(data); }
    };

    struct NodeAltHashF {
        template <class K>
        UPInt operator()(const K& data) const { return HashF()(data); }
    };

    template <class K>
    bool operator==(const K& src) const { return First == src; }

    C First;
    U Second;
};

// src: Scaleform SDK (HashsetNodeEntry)
template <class C, class HashF>
class HashsetNodeEntry {
public:
    bool IsEmpty() const { return NextInChain == -2; }
    UPInt GetCachedHash(UPInt maskValue) const { return HashF()(Value.First) & maskValue; }

    SPInt NextInChain;
    C Value;
};

// src: Scaleform SDK (HashSetBase)
template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase {
public:
    struct TableType {
        UPInt EntryCount;
        UPInt SizeMask;
    };

    Entry& E(UPInt index) { return ((Entry*)(pTable + 1))[index]; }

    template <class K>
    SPInt findIndexCore(const K& key, UPInt hashValue)
    {
        UPInt index = hashValue;
        Entry* e = &E(index);

        if (e->IsEmpty() || (e->GetCachedHash(pTable->SizeMask) != index))
            return -1;

        while (1) {
            if (e->GetCachedHash(pTable->SizeMask) == hashValue && e->Value == key)
                return index;

            index = e->NextInChain;
            if (index == (UPInt)-1)
                break;
            e = &E(index);
        }
        return -1;
    }

    template <class K>
    SPInt findIndexAlt(const K& key)
    {
        if (pTable == 0)
            return -1;
        UPInt hashValue = AltHashF()(key) & pTable->SizeMask;
        return findIndexCore(key, hashValue);
    }

    template <class K>
    C* GetAlt(const K& key)
    {
        SPInt index = findIndexAlt(key);
        if (index >= 0)
            return &E(index).Value;
        return 0;
    }

    template <class K>
    void RemoveAlt(const K& key);

    TableType* pTable;
};

// src: Scaleform SDK (HashIdentityLH, reduced to the container)
template <class C, class U, int SID, class HashF>
class HashIdentityLH {
public:
    typedef HashNode<C, U, HashF> NodeType;
    typedef HashSetBase<NodeType, typename NodeType::NodeHashF, typename NodeType::NodeAltHashF, AllocatorLH<C, SID>,
                        HashsetNodeEntry<NodeType, typename NodeType::NodeHashF> > Container;

    U* Get(const C& key)
    {
        NodeType* p = mHash.GetAlt(key);
        return p ? &p->Second : 0;
    }

    void Remove(const C& key) { mHash.RemoveAlt(key); }

    Container mHash;
};

namespace GFx {

class MovieDefImpl;

namespace AS3 {

class MovieRoot {
public:
    struct LoadedMovieDefInfo {
        void* pLoaderInfo;
        int UseCnt;
    };

    bool RemoveLoadedMovieDef(MovieDefImpl* defImpl);

    char Pad[0x468];
    HashIdentityLH<MovieDefImpl*, LoadedMovieDefInfo, 2, IdentityHash<MovieDefImpl*> > LoadedMovieDefs;
};

bool MovieRoot::RemoveLoadedMovieDef(MovieDefImpl* defImpl)
{
    LoadedMovieDefInfo* pdefInfo = LoadedMovieDefs.Get(defImpl);
    if (pdefInfo && --pdefInfo->UseCnt == 0)
    {
        LoadedMovieDefs.Remove(defImpl);
        return true;
    }
    return false;
}

}
}
}
}   // namespace ns_Scaleform_GFx_AS3_MovieRoot_RemoveLoadedMovieDef

// @f4 0x1420c78d0  Scaleform/gfx/as3/as3_vm.cpp:2091
namespace ns_Scaleform_GFx_AS3_VM_RemoveVMAbcFileWeak {
// memmove import thunk (unnamed in the symbol map)
extern "C" void* memmove_2(void* dest, const void* src, unsigned __int64 count);

namespace Scaleform
{
    typedef unsigned __int64 UPInt;

    struct AllocInfo
    {
        AllocInfo(unsigned statId) : StatId(statId) {}

        unsigned StatId;
    };

    class MemoryHeap
    {
    public:
        virtual ~MemoryHeap();
        virtual void VirtualSlot01();
        virtual void VirtualSlot02();
        virtual void VirtualSlot03();
        virtual void VirtualSlot04();
        virtual void VirtualSlot05();
        virtual void VirtualSlot06();
        virtual void VirtualSlot07();
        virtual void VirtualSlot08();
        virtual void VirtualSlot09();
        virtual void* Alloc(UPInt size, const AllocInfo* info);
        virtual void* Realloc(void* oldPtr, UPInt newSize);
        virtual void Free(void* ptr);
        virtual void VirtualSlot13();
        virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo& info);
    };

    // Memory::pGlobalHeap
    extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

    template <class T, int SID>
    struct AllocatorLH
    {
        static void* Alloc(const void* pheapAddr, UPInt size)
        {
            return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(pheapAddr, size, AllocInfo(SID));
        }
        static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
        static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
        static void Construct(T* p, const T& src) { ::new (p) T(src); }
        static bool IsMovable() { return true; }
        static void Destruct(T* p) { p->~T(); }
        static void DestructArray(T* p, UPInt count)
        {
            p += count - 1;
            for (UPInt i = 0; i < count; ++i, --p)
                p->~T();
        }
    };

    template <class T, int SID>
    struct AllocatorLH_POD
    {
        static void* Alloc(const void* pheapAddr, UPInt size)
        {
            return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(pheapAddr, size, AllocInfo(SID));
        }
        static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
        static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
        static void Construct(T* p, const T& src) { *p = src; }
        static bool IsMovable() { return true; }
        static void Destruct(T*) {}
        static void DestructArray(T*, UPInt) {}
    };

    struct ArrayDefaultPolicy
    {
        enum { Granularity = 4 };

        UPInt GetCapacity() const { return Capacity; }
        void SetCapacity(UPInt capacity) { Capacity = capacity; }
        bool NeverShrinking() const { return false; }

        UPInt Capacity;
    };

    template <class T, class Allocator, class SizePolicy>
    struct ArrayDataBase
    {
        typedef T ValueType;
        typedef Allocator AllocatorType;

        void Reserve(const void* pheapAddr, UPInt newCapacity)
        {
            if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
                return;
            if (newCapacity == 0)
            {
                if (Data)
                {
                    Allocator::Free(Data);
                    Data = 0;
                }
                Policy.SetCapacity(0);
            }
            else
            {
                UPInt gran = SizePolicy::Granularity;
                newCapacity = (newCapacity + gran - 1) / gran * gran;
                if (Data)
                {
                    if (Allocator::IsMovable())
                    {
                        Data = static_cast<T*>(Allocator::Realloc(Data, sizeof(T) * newCapacity));
                    }
                    else
                    {
                        T* newData = static_cast<T*>(Allocator::Alloc(pheapAddr, sizeof(T) * newCapacity));
                        UPInt i, s;
                        s = (Size < newCapacity) ? Size : newCapacity;
                        for (i = 0; i < s; ++i)
                        {
                            Allocator::Construct(&newData[i], Data[i]);
                            Allocator::Destruct(&Data[i]);
                        }
                        for (i = s; i < Size; ++i)
                            Allocator::Destruct(&Data[i]);
                        Allocator::Free(Data);
                        Data = newData;
                    }
                }
                else
                    Data = static_cast<T*>(Allocator::Alloc(pheapAddr, sizeof(T) * newCapacity));
                Policy.SetCapacity(newCapacity);
            }
        }

        void ResizeNoConstruct(UPInt newSize)
        {
            UPInt oldSize = Size;
            if (newSize < oldSize)
            {
                Allocator::DestructArray(Data + newSize, oldSize - newSize);
                if (newSize < (Policy.GetCapacity() >> 1))
                    Reserve(this, newSize);
            }
            else if (newSize > Policy.GetCapacity())
            {
                Reserve(this, newSize + (newSize >> 2));
            }
            Size = newSize;
        }

        ~ArrayDataBase()
        {
            Allocator::DestructArray(Data, Size);
            Allocator::Free(Data);
        }

        T* Data;
        UPInt Size;
        SizePolicy Policy;
    };

    template <class T, class Allocator, class SizePolicy>
    struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy>
    {
        void Resize(UPInt newSize) { this->ResizeNoConstruct(newSize); }
    };

    template <class ArrayData>
    class ArrayBase
    {
    public:
        typedef typename ArrayData::ValueType ValueType;

        UPInt GetSize() const { return Data.Size; }
        ValueType& operator[](UPInt index) { return Data.Data[index]; }
        void Clear() { Data.Resize(0); }

        void RemoveAt(UPInt index)
        {
            if (Data.Size == 1)
            {
                Clear();
            }
            else
            {
                ArrayData::AllocatorType::Destruct(Data.Data + index);
                memmove_2(Data.Data + index, Data.Data + index + 1, (Data.Size - 1 - index) * sizeof(ValueType));
                --Data.Size;
            }
        }

        ArrayData Data;
    };
}

namespace Scaleform
{
    template <class T, int SID = 2, class SizePolicy = ArrayDefaultPolicy>
    class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, SID>, SizePolicy> >
    {
    };

    template <class T, int SID = 2, class SizePolicy = ArrayDefaultPolicy>
    class ArrayLH_POD : public ArrayBase<ArrayData<T, AllocatorLH_POD<T, SID>, SizePolicy> >
    {
    };

    namespace GFx
    {
        namespace AS3
        {
            class VMAbcFile;

            class VM
            {
            public:
                virtual ~VM();

                bool RemoveVMAbcFileWeak(VMAbcFile* f);

                bool Initialized;
                bool InDestructor;
                void* unk10;
                void* unk18;
                void* unk20;
                void* unk28;
                void* unk30;
                void* unk38;
                void* unk40;
                void* unk48;
                void* unk50;
                void* unk58;
                void* unk60;
                void* unk68;
                void* unk70;
                void* unk78;
                void* unk80;
                void* unk88;
                void* unk90;
                void* unk98;
                void* unkA0;
                void* unkA8;
                void* unkB0;
                void* unkB8;
                void* unkC0;
                void* unkC8;
                void* unkD0;
                void* unkD8;
                void* unkE0;
                void* unkE8;
                void* unkF0;
                void* unkF8;
                void* unk100;
                void* unk108;
                void* unk110;
                void* unk118;
                void* unk120;
                void* unk128;
                void* unk130;
                void* unk138;
                void* unk140;
                void* unk148;
                void* unk150;
                void* unk158;
                void* unk160;
                void* unk168;
                void* unk170;
                void* unk178;
                void* unk180;
                void* unk188;
                void* unk190;
                void* unk198;
                void* unk1A0;
                void* unk1A8;
                void* unk1B0;
                void* unk1B8;
                void* unk1C0;
                void* unk1C8;
                void* unk1D0;
                void* unk1D8;
                void* unk1E0;
                void* unk1E8;
                void* unk1F0;
                void* unk1F8;
                void* unk200;
                void* unk208;
                void* unk210;
                void* unk218;
                void* unk220;
                void* unk228;
                void* unk230;
                void* unk238;
                void* unk240;
                void* unk248;
                void* unk250;
                void* unk258;
                void* unk260;
                void* unk268;
                void* unk270;
                void* unk278;
                void* unk280;
                void* unk288;
                void* unk290;
                void* unk298;
                void* unk2A0;
                void* unk2A8;
                void* unk2B0;
                ArrayLH_POD<VMAbcFile*, 329> VMAbcFilesWeak;
            };

            // src: PC_PDB_2019 0x1420c78d0
            bool VM::RemoveVMAbcFileWeak(VMAbcFile* f)
            {
                if (!InDestructor)
                {
                    for (UPInt i = 0; i < VMAbcFilesWeak.GetSize(); ++i)
                    {
                        if (VMAbcFilesWeak[i] == f)
                        {
                            VMAbcFilesWeak.RemoveAt(i);
                            return true;
                        }
                    }
                }
                return false;
            }
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_VM_RemoveVMAbcFileWeak

// @f4 0x1420c7990  Scaleform/gfx/as3/as3_vm.h:247
namespace ns_Scaleform_GFx_AS3_MultinameHash_RemoveValue {
// src: PC_PDB_2019 0x1420c7990 (Scaleform/GFx/AS3/AS3_All.cpp)
// MultinameHash<T>::RemoveValue: walk the entries and remove the first one whose value is v.

namespace Scaleform {

typedef unsigned __int64 UPInt;
typedef __int64 SPInt;

// src: Scaleform SDK (HashNode)
template <class C, class U, class HashF>
struct HashNode
{
    C First;
    U Second;

    struct NodeHashF
    {
    };
    struct NodeAltHashF
    {
    };
};

// src: Scaleform SDK (AllocatorDH)
template <class T, int SID>
struct AllocatorDH
{
};

// src: Scaleform SDK (HashsetCachedNodeEntry)
template <class C, class HashF>
class HashsetCachedNodeEntry
{
public:
    bool IsEmpty() const { return NextInChain == -2; }

    SPInt NextInChain;
    UPInt HashValue;
    C Value;
};

// src: Scaleform SDK (HashSetBase)
template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase
{
public:
    typedef HashSetBase<C, HashF, AltHashF, Allocator, Entry> SelfType;

    struct TableType
    {
        UPInt EntryCount;
        UPInt SizeMask;
    };

    struct ConstIterator
    {
        ConstIterator(const SelfType* h, SPInt i) : pHash(h), Index(i) {}

        const C* operator->() const { return &pHash->E(Index).Value; }

        void operator++()
        {
            if (Index <= (SPInt)pHash->pTable->SizeMask) {
                Index++;
                while ((UPInt)Index <= pHash->pTable->SizeMask && pHash->E(Index).IsEmpty())
                    Index++;
            }
        }

        bool IsEnd() const
        {
            return (pHash == 0) || (pHash->pTable == 0) || (Index > (SPInt)pHash->pTable->SizeMask);
        }

        const SelfType* pHash;
        SPInt Index;
    };

    const Entry& E(UPInt index) const { return ((const Entry*)(pTable + 1))[index]; }

    ConstIterator Begin() const
    {
        if (pTable == 0)
            return ConstIterator(0, 0);
        UPInt i0 = 0;
        while (i0 <= pTable->SizeMask && E(i0).IsEmpty())
            i0++;
        return ConstIterator(this, i0);
    }

    template <class K>
    void RemoveAlt(const K& key);

    TableType* pTable;
};

namespace GFx {
namespace AS3 {

namespace Instances { namespace fl { class Namespace; } }
namespace ClassTraits { class Traits; }

// src: PC_PDB_2019 (MultinameHash)
template <class T, int SID>
class MultinameHash
{
public:
    struct Key
    {
        const Instances::fl::Namespace* Ns;
        const void* Name;

        struct HashFunctor
        {
        };
    };

    typedef HashNode<Key, T, typename Key::HashFunctor> NodeType;
    typedef HashSetBase<NodeType, typename NodeType::NodeHashF, typename NodeType::NodeAltHashF, AllocatorDH<NodeType, SID>,
                        HashsetCachedNodeEntry<NodeType, typename NodeType::NodeHashF> > ContainerType;

    void RemoveValue(const T& v);

    ContainerType Entries;
};

template <class T, int SID>
void MultinameHash<T, SID>::RemoveValue(const T& v)
{
    typename ContainerType::ConstIterator it = Entries.Begin();
    for (; !it.IsEnd(); ++it)
    {
        if (it->Second == v)
        {
            Entries.RemoveAlt(it->First);
            return;
        }
    }
}

template class MultinameHash<ClassTraits::Traits*, 329>;

}
}
}
}   // namespace ns_Scaleform_GFx_AS3_MultinameHash_RemoveValue

// @f4 0x1420c7c80  Scaleform/kernel/sf_array.h:114
namespace ns_Scaleform_ArrayDataBase_Reserve_uchar_AllocatorGH {
namespace Scaleform {
	typedef unsigned __int64 UPInt;

	struct AllocInfo {
		unsigned StatId;
		AllocInfo(unsigned statId = 0) : StatId(statId) {}
	};

	class MemoryHeap {
	public:
		virtual void v0();
		virtual void v1();
		virtual void v2();
		virtual void v3();
		virtual void v4();
		virtual void v5();
		virtual void v6();
		virtual void v7();
		virtual void v8();
		virtual void v9();
		virtual void* Alloc(UPInt size, const AllocInfo* info);
		virtual void* Realloc(void* oldPtr, UPInt newSize);
		virtual void Free(void* ptr);
	};

}

extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap; // Scaleform::Memory::pGlobalHeap

namespace Scaleform {
	class Memory {
	public:
		static void* Alloc(UPInt size, const AllocInfo& info) { return Scaleform_Memory_pGlobalHeap->Alloc(size, &info); }
		static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
		static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
	};

	template <int Stat>
	class AllocatorBaseGH {
	public:
		static void* Alloc(const void*, UPInt size) { return Memory::Alloc(size, AllocInfo(Stat)); }
		static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
		static void Free(void* p) { Memory::Free(p); }
	};

	template <class T, int Stat>
	struct AllocatorGH : AllocatorBaseGH<Stat> {
		static bool IsMovable() { return true; }
	};


	struct ArrayDefaultPolicy {
		UPInt Capacity;
		UPInt GetMinCapacity() const { return 0; }
		UPInt GetGranularity() const { return 4; }
		bool NeverShrinking() const { return 0; }
		UPInt GetCapacity() const { return Capacity; }
		void SetCapacity(UPInt capacity) { Capacity = capacity; }
	};

	template <class T, class Allocator, class SizePolicy>
	struct ArrayDataBase {
		T* Data;
		UPInt Size;
		SizePolicy Policy;

		void Reserve(const void* pheapAddr, UPInt newCapacity);
	};

	// src: PC_PDB_2019 0x1420c7c80
	template <>
	void ArrayDataBase<unsigned char, AllocatorGH<unsigned char, 2>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity)
	{
		if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
			return;
		if (newCapacity < Policy.GetMinCapacity())
			newCapacity = Policy.GetMinCapacity();
		if (newCapacity == 0) {
			if (Data) {
				AllocatorGH<unsigned char, 2>::Free(Data);
				Data = 0;
			}
			Policy.SetCapacity(0);
		} else {
			UPInt gran = Policy.GetGranularity();
			newCapacity = (newCapacity + gran - 1) / gran * gran;
			if (Data)
				Data = (unsigned char*)AllocatorGH<unsigned char, 2>::Realloc(Data, newCapacity);
			else
				Data = (unsigned char*)AllocatorGH<unsigned char, 2>::Alloc(pheapAddr, newCapacity);
			Policy.SetCapacity(newCapacity);
		}
	}
}
}   // namespace ns_Scaleform_ArrayDataBase_Reserve_uchar_AllocatorGH

// @f4 0x1420c7d20  Scaleform/kernel/sf_array.h:114
namespace ns_Scaleform_ArrayDataBase_Reserve_uchar_AllocatorGH_POD {
namespace Scaleform {
typedef unsigned __int64 UPInt;

struct AllocInfo
{
    AllocInfo(unsigned statId) : StatId(statId) {}
    unsigned StatId;
};

// Only the slots this function calls are named.
class MemoryHeap
{
public:
    virtual void Virtual00();
    virtual void Virtual01();
    virtual void Virtual02();
    virtual void Virtual03();
    virtual void Virtual04();
    virtual void Virtual05();
    virtual void Virtual06();
    virtual void Virtual07();
    virtual void Virtual08();
    virtual void Virtual09();
    virtual void* Alloc(UPInt size, const AllocInfo* info);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void Virtual13();
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info);
};

}

// Scaleform::Memory::pGlobalHeap (no symbol in the shared map)
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {

struct ArrayDefaultPolicy
{
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return false; }
    UPInt GetGranularity() const { return 4; }
    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, UPInt newCapacity);

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};
}

namespace Scaleform {
template <class T, int SID>
struct AllocatorGH_POD
{
    static void* Alloc(const void*, UPInt size)
    {
        AllocInfo info(SID);
        return Scaleform_Memory_pGlobalHeap->Alloc(size, &info);
    }
    static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};
}

namespace Scaleform {
// src: PC_PDB_2019 0x1420c7d20
template <>
void ArrayDataBase<unsigned char, AllocatorGH_POD<unsigned char, 2>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity)
{
    typedef AllocatorGH_POD<unsigned char, 2> Allocator;
    if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
        return;
    if (newCapacity == 0) {
        if (Data) {
            Allocator::Free(Data);
            Data = 0;
        }
        Policy.SetCapacity(0);
    } else {
        UPInt gran = Policy.GetGranularity();
        newCapacity = (newCapacity + gran - 1) / gran * gran;
        if (Data) {
            Data = (unsigned char*)Allocator::Realloc(Data, sizeof(unsigned char) * newCapacity);
        } else {
            Data = (unsigned char*)Allocator::Alloc(pheapAddr, sizeof(unsigned char) * newCapacity);
        }
        Policy.SetCapacity(newCapacity);
    }
}
}
}   // namespace ns_Scaleform_ArrayDataBase_Reserve_uchar_AllocatorGH_POD

// @f4 0x1420c7e60  Scaleform/kernel/sf_array.h:114
namespace ns_Scaleform_ArrayDataBase_Reserve_Accelerometer {
namespace Scaleform {

typedef unsigned __int64 UPInt;

struct AllocInfo
{
    AllocInfo(unsigned statId = 0) : StatId(statId) {}
    unsigned StatId;
};

class MemoryHeap
{
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void* Alloc(UPInt size, const AllocInfo* info = 0);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void* AllocAligned(UPInt size, UPInt align, const AllocInfo* info = 0);
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info = 0);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Memory::pGlobalHeap

class Memory
{
public:
    static void* AllocAutoHeap(const void* p, UPInt size, const AllocInfo& info)
    {
        return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(p, size, &info);
    }
    static void* Alloc(UPInt size, const AllocInfo& info) { return Scaleform_Memory_pGlobalHeap->Alloc(size, &info); }
    static void* AllocInHeap(MemoryHeap* heap, UPInt size, const AllocInfo& info) { return heap->Alloc(size, &info); }
    static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};

template <class T, int SID = 2>
struct AllocatorGH
{
    static void* Alloc(const void*, UPInt size) { return Memory::Alloc(size, AllocInfo(SID)); }
    static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
    static void Free(void* p) { Memory::Free(p); }
    static bool IsMovable() { return true; }
};

template <class T, int SID = 2>
struct AllocatorDH
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        return Memory::AllocInHeap(pheapAddr, size, AllocInfo(SID));
    }
    static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
    static void Free(void* p) { Memory::Free(p); }
    static bool IsMovable() { return true; }
};

template <class T, int SID = 2>
struct AllocatorLH
{
    static void* Alloc(const void* pheapAddr, UPInt size) { return Memory::AllocAutoHeap(pheapAddr, size, AllocInfo(SID)); }
    static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
    static void Free(void* p) { Memory::Free(p); }
    static bool IsMovable() { return true; }
};

struct ArrayDefaultPolicy
{
    ArrayDefaultPolicy() : Capacity(0) {}
    UPInt GetGranularity() const { return 4; }
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return 0; }

    UPInt Capacity;
};

template <int MinCapacity = 0, int Granularity = 4, int NeverShrink = 0>
struct ArrayConstPolicy
{
    ArrayConstPolicy() : Capacity(0) {}
    UPInt GetGranularity() const { return Granularity; }
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return NeverShrink != 0; }

    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, UPInt newCapacity)
    {
        if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
            return;

        if (newCapacity == 0)
        {
            if (Data)
            {
                Allocator::Free(Data);
                Data = 0;
            }
            Policy.SetCapacity(0);
        }
        else
        {
            UPInt gran = Policy.GetGranularity();
            newCapacity = (newCapacity + gran - 1) / gran * gran;
            if (Data)
            {
                Data = (T*)Allocator::Realloc(Data, sizeof(T) * newCapacity);
            }
            else
            {
                Data = (T*)Allocator::Alloc(pheapAddr, sizeof(T) * newCapacity);
            }
            Policy.SetCapacity(newCapacity);
        }
    }

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};

}

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_sensors { class Accelerometer; }}}}}
namespace Scaleform {

// src: PC_PDB_2019 0x1420c7e60
template void ArrayDataBase<GFx::AS3::Instances::fl_sensors::Accelerometer*, AllocatorLH<GFx::AS3::Instances::fl_sensors::Accelerometer*, 2>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity);

}
}   // namespace ns_Scaleform_ArrayDataBase_Reserve_Accelerometer

// @f4 0x1420c7f00  Scaleform/kernel/sf_array.h:114
namespace ns_Scaleform_ArrayDataBase_Reserve_fl_external {
namespace Scaleform {
typedef unsigned __int64 UPInt;

struct AllocInfo
{
    AllocInfo(unsigned statId) : StatId(statId) {}
    unsigned StatId;
};

// Only the slots this function calls are named.
class MemoryHeap
{
public:
    virtual void Virtual00();
    virtual void Virtual01();
    virtual void Virtual02();
    virtual void Virtual03();
    virtual void Virtual04();
    virtual void Virtual05();
    virtual void Virtual06();
    virtual void Virtual07();
    virtual void Virtual08();
    virtual void Virtual09();
    virtual void Virtual10();
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void Virtual13();
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info);
};

}

// Scaleform::Memory::pGlobalHeap (no symbol in the shared map)
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {

template <class T, int SID>
struct AllocatorLH
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        AllocInfo info(SID);
        return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(pheapAddr, size, &info);
    }
    static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};

struct ArrayDefaultPolicy
{
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return false; }
    UPInt GetGranularity() const { return 4; }
    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, UPInt newCapacity);

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};
}

namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Instances {
namespace fl_external {
class ExtensionContext;
}
}
}
}
}

namespace Scaleform {
// src: PC_PDB_2019 0x1420c7f00
template <>
void ArrayDataBase<Scaleform::GFx::AS3::Instances::fl_external::ExtensionContext*, AllocatorLH<Scaleform::GFx::AS3::Instances::fl_external::ExtensionContext*, 2>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity)
{
    typedef AllocatorLH<Scaleform::GFx::AS3::Instances::fl_external::ExtensionContext*, 2> Allocator;
    if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
        return;
    if (newCapacity == 0) {
        if (Data) {
            Allocator::Free(Data);
            Data = 0;
        }
        Policy.SetCapacity(0);
    } else {
        UPInt gran = Policy.GetGranularity();
        newCapacity = (newCapacity + gran - 1) / gran * gran;
        if (Data) {
            Data = (Scaleform::GFx::AS3::Instances::fl_external::ExtensionContext**)Allocator::Realloc(Data, sizeof(Scaleform::GFx::AS3::Instances::fl_external::ExtensionContext*) * newCapacity);
        } else {
            Data = (Scaleform::GFx::AS3::Instances::fl_external::ExtensionContext**)Allocator::Alloc(pheapAddr, sizeof(Scaleform::GFx::AS3::Instances::fl_external::ExtensionContext*) * newCapacity);
        }
        Policy.SetCapacity(newCapacity);
    }
}
}
}   // namespace ns_Scaleform_ArrayDataBase_Reserve_fl_external

// @f4 0x1420c7fa0  Scaleform/kernel/sf_array.h:114
namespace ns_Scaleform_ArrayDataBase_Reserve_Geolocation {
namespace Scaleform {
typedef unsigned __int64 UPInt;

struct AllocInfo
{
    AllocInfo(unsigned statId) : StatId(statId) {}
    unsigned StatId;
};

// Only the slots this function calls are named.
class MemoryHeap
{
public:
    virtual void Virtual00();
    virtual void Virtual01();
    virtual void Virtual02();
    virtual void Virtual03();
    virtual void Virtual04();
    virtual void Virtual05();
    virtual void Virtual06();
    virtual void Virtual07();
    virtual void Virtual08();
    virtual void Virtual09();
    virtual void Virtual10();
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void Virtual13();
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info);
};

}

// Scaleform::Memory::pGlobalHeap (no symbol in the shared map)
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {

template <class T, int SID>
struct AllocatorLH
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        AllocInfo info(SID);
        return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(pheapAddr, size, &info);
    }
    static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};

struct ArrayDefaultPolicy
{
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return false; }
    UPInt GetGranularity() const { return 4; }
    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, UPInt newCapacity);

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};
}

namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Instances {
namespace fl_sensors {
class Geolocation;
}
}
}
}
}

namespace Scaleform {
// src: PC_PDB_2019 0x1420c7fa0
template <>
void ArrayDataBase<Scaleform::GFx::AS3::Instances::fl_sensors::Geolocation*, AllocatorLH<Scaleform::GFx::AS3::Instances::fl_sensors::Geolocation*, 2>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity)
{
    typedef AllocatorLH<Scaleform::GFx::AS3::Instances::fl_sensors::Geolocation*, 2> Allocator;
    if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
        return;
    if (newCapacity == 0) {
        if (Data) {
            Allocator::Free(Data);
            Data = 0;
        }
        Policy.SetCapacity(0);
    } else {
        UPInt gran = Policy.GetGranularity();
        newCapacity = (newCapacity + gran - 1) / gran * gran;
        if (Data) {
            Data = (Scaleform::GFx::AS3::Instances::fl_sensors::Geolocation**)Allocator::Realloc(Data, sizeof(Scaleform::GFx::AS3::Instances::fl_sensors::Geolocation*) * newCapacity);
        } else {
            Data = (Scaleform::GFx::AS3::Instances::fl_sensors::Geolocation**)Allocator::Alloc(pheapAddr, sizeof(Scaleform::GFx::AS3::Instances::fl_sensors::Geolocation*) * newCapacity);
        }
        Policy.SetCapacity(newCapacity);
    }
}
}
}   // namespace ns_Scaleform_ArrayDataBase_Reserve_Geolocation

// @f4 0x1420c8040  Scaleform/kernel/sf_array.h:114
namespace ns_Scaleform_ArrayDataBase_Reserve_GlobalObject {
namespace Scaleform {
typedef unsigned __int64 UPInt;

struct AllocInfo
{
    AllocInfo(unsigned statId) : StatId(statId) {}
    unsigned StatId;
};

// Only the slots this function calls are named.
class MemoryHeap
{
public:
    virtual void Virtual00();
    virtual void Virtual01();
    virtual void Virtual02();
    virtual void Virtual03();
    virtual void Virtual04();
    virtual void Virtual05();
    virtual void Virtual06();
    virtual void Virtual07();
    virtual void Virtual08();
    virtual void Virtual09();
    virtual void Virtual10();
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void Virtual13();
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info);
};

}

// Scaleform::Memory::pGlobalHeap (no symbol in the shared map)
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {

template <class T, int SID>
struct AllocatorLH
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        AllocInfo info(SID);
        return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(pheapAddr, size, &info);
    }
    static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};

struct ArrayDefaultPolicy
{
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return false; }
    UPInt GetGranularity() const { return 4; }
    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, UPInt newCapacity);

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};
}

namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Instances {
namespace fl {
class GlobalObject;
}
}
}
}
}

namespace Scaleform {
// src: PC_PDB_2019 0x1420c8040
template <>
void ArrayDataBase<Scaleform::GFx::AS3::Instances::fl::GlobalObject*, AllocatorLH<Scaleform::GFx::AS3::Instances::fl::GlobalObject*, 2>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity)
{
    typedef AllocatorLH<Scaleform::GFx::AS3::Instances::fl::GlobalObject*, 2> Allocator;
    if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
        return;
    if (newCapacity == 0) {
        if (Data) {
            Allocator::Free(Data);
            Data = 0;
        }
        Policy.SetCapacity(0);
    } else {
        UPInt gran = Policy.GetGranularity();
        newCapacity = (newCapacity + gran - 1) / gran * gran;
        if (Data) {
            Data = (Scaleform::GFx::AS3::Instances::fl::GlobalObject**)Allocator::Realloc(Data, sizeof(Scaleform::GFx::AS3::Instances::fl::GlobalObject*) * newCapacity);
        } else {
            Data = (Scaleform::GFx::AS3::Instances::fl::GlobalObject**)Allocator::Alloc(pheapAddr, sizeof(Scaleform::GFx::AS3::Instances::fl::GlobalObject*) * newCapacity);
        }
        Policy.SetCapacity(newCapacity);
    }
}
}
}   // namespace ns_Scaleform_ArrayDataBase_Reserve_GlobalObject

// @f4 0x1420c80e0  Scaleform/kernel/sf_array.h:114
namespace ns_Scaleform_ArrayDataBase_Reserve_State {
namespace Scaleform {
typedef unsigned __int64 UPInt;

struct AllocInfo
{
    AllocInfo(unsigned statId) : StatId(statId) {}
    unsigned StatId;
};

// Only the slots this function calls are named.
class MemoryHeap
{
public:
    virtual void Virtual00();
    virtual void Virtual01();
    virtual void Virtual02();
    virtual void Virtual03();
    virtual void Virtual04();
    virtual void Virtual05();
    virtual void Virtual06();
    virtual void Virtual07();
    virtual void Virtual08();
    virtual void Virtual09();
    virtual void* Alloc(UPInt size, const AllocInfo* info);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void Virtual13();
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info);
};

}

// Scaleform::Memory::pGlobalHeap (no symbol in the shared map)
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {

struct ArrayDefaultPolicy
{
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return false; }
    UPInt GetGranularity() const { return 4; }
    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, UPInt newCapacity);

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};
}

namespace Scaleform {
template <class T, int SID>
struct AllocatorDH
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        AllocInfo info(SID);
        return ((MemoryHeap*)pheapAddr)->Alloc(size, &info);
    }
    static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};
}

namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace TR {
class State;
}
}
}
}

namespace Scaleform {
// src: PC_PDB_2019 0x1420c80e0
template <>
void ArrayDataBase<Scaleform::GFx::AS3::TR::State*, AllocatorDH<Scaleform::GFx::AS3::TR::State*, 328>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity)
{
    typedef AllocatorDH<Scaleform::GFx::AS3::TR::State*, 328> Allocator;
    if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
        return;
    if (newCapacity == 0) {
        if (Data) {
            Allocator::Free(Data);
            Data = 0;
        }
        Policy.SetCapacity(0);
    } else {
        UPInt gran = Policy.GetGranularity();
        newCapacity = (newCapacity + gran - 1) / gran * gran;
        if (Data) {
            Data = (Scaleform::GFx::AS3::TR::State**)Allocator::Realloc(Data, sizeof(Scaleform::GFx::AS3::TR::State*) * newCapacity);
        } else {
            Data = (Scaleform::GFx::AS3::TR::State**)Allocator::Alloc(pheapAddr, sizeof(Scaleform::GFx::AS3::TR::State*) * newCapacity);
        }
        Policy.SetCapacity(newCapacity);
    }
}
}
}   // namespace ns_Scaleform_ArrayDataBase_Reserve_State

// @f4 0x1420c8190  Scaleform/kernel/sf_array.h:114
namespace ns_Scaleform_ArrayDataBase_Reserve_VMAbcFile_329 {
namespace Scaleform {
typedef unsigned __int64 UPInt;

struct AllocInfo
{
    AllocInfo(unsigned statId) : StatId(statId) {}
    unsigned StatId;
};

// Only the slots this function calls are named.
class MemoryHeap
{
public:
    virtual void Virtual00();
    virtual void Virtual01();
    virtual void Virtual02();
    virtual void Virtual03();
    virtual void Virtual04();
    virtual void Virtual05();
    virtual void Virtual06();
    virtual void Virtual07();
    virtual void Virtual08();
    virtual void Virtual09();
    virtual void* Alloc(UPInt size, const AllocInfo* info);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void Virtual13();
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info);
};

}

// Scaleform::Memory::pGlobalHeap (no symbol in the shared map)
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {

struct ArrayDefaultPolicy
{
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return false; }
    UPInt GetGranularity() const { return 4; }
    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, UPInt newCapacity);

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};
}

namespace Scaleform {
template <class T, int SID>
struct AllocatorLH_POD
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        AllocInfo info(SID);
        return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(pheapAddr, size, &info);
    }
    static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};
}

namespace Scaleform {
namespace GFx {
namespace AS3 {
class VMAbcFile;
}
}
}

namespace Scaleform {
// src: PC_PDB_2019 0x1420c8190
template <>
void ArrayDataBase<Scaleform::GFx::AS3::VMAbcFile*, AllocatorLH_POD<Scaleform::GFx::AS3::VMAbcFile*, 329>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity)
{
    typedef AllocatorLH_POD<Scaleform::GFx::AS3::VMAbcFile*, 329> Allocator;
    if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
        return;
    if (newCapacity == 0) {
        if (Data) {
            Allocator::Free(Data);
            Data = 0;
        }
        Policy.SetCapacity(0);
    } else {
        UPInt gran = Policy.GetGranularity();
        newCapacity = (newCapacity + gran - 1) / gran * gran;
        if (Data) {
            Data = (Scaleform::GFx::AS3::VMAbcFile**)Allocator::Realloc(Data, sizeof(Scaleform::GFx::AS3::VMAbcFile*) * newCapacity);
        } else {
            Data = (Scaleform::GFx::AS3::VMAbcFile**)Allocator::Alloc(pheapAddr, sizeof(Scaleform::GFx::AS3::VMAbcFile*) * newCapacity);
        }
        Policy.SetCapacity(newCapacity);
    }
}
}
}   // namespace ns_Scaleform_ArrayDataBase_Reserve_VMAbcFile_329

// @f4 0x1420c8230  Scaleform/kernel/sf_array.h:114
namespace ns_Scaleform_ArrayDataBase_Reserve_Button {
namespace Scaleform {
typedef unsigned __int64 UPInt;

struct AllocInfo
{
    AllocInfo(unsigned statId) : StatId(statId) {}
    unsigned StatId;
};

// Only the slots this function calls are named.
class MemoryHeap
{
public:
    virtual void Virtual00();
    virtual void Virtual01();
    virtual void Virtual02();
    virtual void Virtual03();
    virtual void Virtual04();
    virtual void Virtual05();
    virtual void Virtual06();
    virtual void Virtual07();
    virtual void Virtual08();
    virtual void Virtual09();
    virtual void* Alloc(UPInt size, const AllocInfo* info);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void Virtual13();
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info);
};

}

// Scaleform::Memory::pGlobalHeap (no symbol in the shared map)
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {

struct ArrayDefaultPolicy
{
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return false; }
    UPInt GetGranularity() const { return 4; }
    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, UPInt newCapacity);

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};
}

namespace Scaleform {
template <class T, int SID>
struct AllocatorLH
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        AllocInfo info(SID);
        return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(pheapAddr, size, &info);
    }
    static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};
}

namespace Scaleform {
template <class C>
class Ptr
{
    C* pObject;
};

namespace GFx {
class DisplayObjectBase;

class ButtonRecord;

class Button
{
public:
    struct CharToRec
    {
        Scaleform::Ptr<Scaleform::GFx::DisplayObjectBase> Char;
        const Scaleform::GFx::ButtonRecord* Record;
    };
};
}
}

namespace Scaleform {
// src: PC_PDB_2019 0x1420c8230
template <>
void ArrayDataBase<Scaleform::GFx::Button::CharToRec, AllocatorLH<Scaleform::GFx::Button::CharToRec, 2>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity)
{
    typedef AllocatorLH<Scaleform::GFx::Button::CharToRec, 2> Allocator;
    if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
        return;
    if (newCapacity == 0) {
        if (Data) {
            Allocator::Free(Data);
            Data = 0;
        }
        Policy.SetCapacity(0);
    } else {
        UPInt gran = Policy.GetGranularity();
        newCapacity = (newCapacity + gran - 1) / gran * gran;
        if (Data) {
            Data = (Scaleform::GFx::Button::CharToRec*)Allocator::Realloc(Data, sizeof(Scaleform::GFx::Button::CharToRec) * newCapacity);
        } else {
            Data = (Scaleform::GFx::Button::CharToRec*)Allocator::Alloc(pheapAddr, sizeof(Scaleform::GFx::Button::CharToRec) * newCapacity);
        }
        Policy.SetCapacity(newCapacity);
    }
}
}
}   // namespace ns_Scaleform_ArrayDataBase_Reserve_Button

// @f4 0x1420c82d0  Scaleform/kernel/sf_array.h:114
namespace ns_Scaleform_ArrayDataBase_Reserve_Render_FillStyleType {
namespace Scaleform {
typedef unsigned __int64 UPInt;

struct AllocInfo
{
    AllocInfo(unsigned statId) : StatId(statId) {}
    unsigned StatId;
};

// Only the slots this function calls are named.
class MemoryHeap
{
public:
    virtual void Virtual00();
    virtual void Virtual01();
    virtual void Virtual02();
    virtual void Virtual03();
    virtual void Virtual04();
    virtual void Virtual05();
    virtual void Virtual06();
    virtual void Virtual07();
    virtual void Virtual08();
    virtual void Virtual09();
    virtual void* Alloc(UPInt size, const AllocInfo* info);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void Virtual13();
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info);
};

}

// Scaleform::Memory::pGlobalHeap (no symbol in the shared map)
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {

struct ArrayDefaultPolicy
{
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return false; }
    UPInt GetGranularity() const { return 4; }
    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, UPInt newCapacity);

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};
}

namespace Scaleform {
template <class T, int SID>
struct AllocatorLH
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        AllocInfo info(SID);
        return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(pheapAddr, size, &info);
    }
    static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};
}

namespace Scaleform {
template <class C>
class Ptr
{
    C* pObject;
};

namespace Render {
struct ComplexFill;

struct FillStyleType
{
    unsigned long Color;
    Scaleform::Ptr<Scaleform::Render::ComplexFill> pFill;
};
}
}

namespace Scaleform {
// src: PC_PDB_2019 0x1420c82d0
template <>
void ArrayDataBase<Scaleform::Render::FillStyleType, AllocatorLH<Scaleform::Render::FillStyleType, 2>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity)
{
    typedef AllocatorLH<Scaleform::Render::FillStyleType, 2> Allocator;
    if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
        return;
    if (newCapacity == 0) {
        if (Data) {
            Allocator::Free(Data);
            Data = 0;
        }
        Policy.SetCapacity(0);
    } else {
        UPInt gran = Policy.GetGranularity();
        newCapacity = (newCapacity + gran - 1) / gran * gran;
        if (Data) {
            Data = (Scaleform::Render::FillStyleType*)Allocator::Realloc(Data, sizeof(Scaleform::Render::FillStyleType) * newCapacity);
        } else {
            Data = (Scaleform::Render::FillStyleType*)Allocator::Alloc(pheapAddr, sizeof(Scaleform::Render::FillStyleType) * newCapacity);
        }
        Policy.SetCapacity(newCapacity);
    }
}
}
}   // namespace ns_Scaleform_ArrayDataBase_Reserve_Render_FillStyleType

// @f4 0x1420c8370  Scaleform/kernel/sf_array.h:114
namespace ns_Scaleform_ArrayDataBase_Reserve_LevelInfo {
namespace Scaleform {
typedef unsigned __int64 UPInt;

struct AllocInfo
{
    AllocInfo(unsigned statId) : StatId(statId) {}
    unsigned StatId;
};

// Only the slots this function calls are named.
class MemoryHeap
{
public:
    virtual void Virtual00();
    virtual void Virtual01();
    virtual void Virtual02();
    virtual void Virtual03();
    virtual void Virtual04();
    virtual void Virtual05();
    virtual void Virtual06();
    virtual void Virtual07();
    virtual void Virtual08();
    virtual void Virtual09();
    virtual void* Alloc(UPInt size, const AllocInfo* info);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void Virtual13();
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info);
};

}

// Scaleform::Memory::pGlobalHeap (no symbol in the shared map)
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {

struct ArrayDefaultPolicy
{
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return false; }
    UPInt GetGranularity() const { return 4; }
    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, UPInt newCapacity);

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};
}

namespace Scaleform {
template <class T, int SID>
struct AllocatorLH
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        AllocInfo info(SID);
        return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(pheapAddr, size, &info);
    }
    static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};
}

namespace Scaleform {
template <class C>
class Ptr
{
    C* pObject;
};

namespace GFx {
class InteractiveObject;

class MovieImpl
{
public:
    struct LevelInfo
    {
        int Level;
        Scaleform::Ptr<Scaleform::GFx::InteractiveObject> pSprite;
    };
};
}
}

namespace Scaleform {
// src: PC_PDB_2019 0x1420c8370
template <>
void ArrayDataBase<Scaleform::GFx::MovieImpl::LevelInfo, AllocatorLH<Scaleform::GFx::MovieImpl::LevelInfo, 327>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity)
{
    typedef AllocatorLH<Scaleform::GFx::MovieImpl::LevelInfo, 327> Allocator;
    if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
        return;
    if (newCapacity == 0) {
        if (Data) {
            Allocator::Free(Data);
            Data = 0;
        }
        Policy.SetCapacity(0);
    } else {
        UPInt gran = Policy.GetGranularity();
        newCapacity = (newCapacity + gran - 1) / gran * gran;
        if (Data) {
            Data = (Scaleform::GFx::MovieImpl::LevelInfo*)Allocator::Realloc(Data, sizeof(Scaleform::GFx::MovieImpl::LevelInfo) * newCapacity);
        } else {
            Data = (Scaleform::GFx::MovieImpl::LevelInfo*)Allocator::Alloc(pheapAddr, sizeof(Scaleform::GFx::MovieImpl::LevelInfo) * newCapacity);
        }
        Policy.SetCapacity(newCapacity);
    }
}
}
}   // namespace ns_Scaleform_ArrayDataBase_Reserve_LevelInfo

// @f4 0x1420c8410  Scaleform/kernel/sf_array.h:114
namespace ns_Scaleform_ArrayDataBase_Reserve_MethodInfo_340 {
namespace Scaleform
{
struct AllocInfo
{
    unsigned int StatId;
    AllocInfo() : StatId(0) {}
    AllocInfo(unsigned int sid) : StatId(sid) {}
};

class MemoryHeap
{
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void* Realloc(void* oldPtr, unsigned __int64 newSize);
    virtual void Free(void* ptr);
    virtual void vf13();
    virtual void* AllocAutoHeap(const void* thisPtr, unsigned __int64 size, const AllocInfo* info);
};

struct ArrayDefaultPolicy
{
    unsigned __int64 Capacity;
    unsigned __int64 GetMinCapacity() const { return 0; }
    unsigned __int64 GetGranularity() const { return 4; }
    bool NeverShrinking() const { return false; }
    unsigned __int64 GetCapacity() const { return Capacity; }
    void SetCapacity(unsigned __int64 cap) { Capacity = cap; }
};

template <class T, int SID>
struct AllocatorLH
{
    static void* Alloc(const void* pheapAddr, unsigned __int64 size);
    static void* Realloc(void* p, unsigned __int64 newSize);
    static void Free(void* p);
};

namespace GFx
{
namespace AS3
{
struct MethodInfo
{
    uint8_t data[0x38];
};
}
}

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    T* Data;
    unsigned __int64 Size;
    SizePolicy Policy;

    void Reserve(const void* pheapAddr, unsigned __int64 newCapacity);
};
}

extern "C" Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

template <class T, int SID>
void* Scaleform::AllocatorLH<T, SID>::Alloc(const void* pheapAddr, unsigned __int64 size)
{
    AllocInfo info(SID);
    return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(pheapAddr, size, &info);
}

template <class T, int SID>
void* Scaleform::AllocatorLH<T, SID>::Realloc(void* p, unsigned __int64 newSize)
{
    return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize);
}

template <class T, int SID>
void Scaleform::AllocatorLH<T, SID>::Free(void* p)
{
    Scaleform_Memory_pGlobalHeap->Free(p);
}

// src: PC_PDB_2019 0x1420c8410
void Scaleform::ArrayDataBase<Scaleform::GFx::AS3::MethodInfo, Scaleform::AllocatorLH<Scaleform::GFx::AS3::MethodInfo, 340>, Scaleform::ArrayDefaultPolicy>::Reserve(const void* pheapAddr, unsigned __int64 newCapacity)
{
    if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
        return;

    if (newCapacity < Policy.GetMinCapacity())
        newCapacity = Policy.GetMinCapacity();

    if (newCapacity == 0)
    {
        if (Data)
        {
            Scaleform::AllocatorLH<Scaleform::GFx::AS3::MethodInfo, 340>::Free(Data);
            Data = 0;
        }
        Policy.SetCapacity(0);
    }
    else
    {
        unsigned __int64 gran = Policy.GetGranularity();
        unsigned __int64 newCapacityAligned = (newCapacity + gran - 1) / gran * gran;
        if (Data)
        {
            Data = (Scaleform::GFx::AS3::MethodInfo*)Scaleform::AllocatorLH<Scaleform::GFx::AS3::MethodInfo, 340>::Realloc(Data, sizeof(Scaleform::GFx::AS3::MethodInfo) * newCapacityAligned);
        }
        else
        {
            Data = (Scaleform::GFx::AS3::MethodInfo*)Scaleform::AllocatorLH<Scaleform::GFx::AS3::MethodInfo, 340>::Alloc(pheapAddr, sizeof(Scaleform::GFx::AS3::MethodInfo) * newCapacityAligned);
        }
        Policy.SetCapacity(newCapacityAligned);
    }
}
}   // namespace ns_Scaleform_ArrayDataBase_Reserve_MethodInfo_340

// @f4 0x1420c84b0  Scaleform/kernel/sf_array.h:114
namespace ns_Scaleform_ArrayDataBase_Reserve_SlotContainerType {
namespace Scaleform {
typedef unsigned __int64 UPInt;

struct AllocInfo
{
    AllocInfo(unsigned statId) : StatId(statId) {}
    unsigned StatId;
};

// Only the slots this function calls are named.
class MemoryHeap
{
public:
    virtual void Virtual00();
    virtual void Virtual01();
    virtual void Virtual02();
    virtual void Virtual03();
    virtual void Virtual04();
    virtual void Virtual05();
    virtual void Virtual06();
    virtual void Virtual07();
    virtual void Virtual08();
    virtual void Virtual09();
    virtual void* Alloc(UPInt size, const AllocInfo* info);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void Virtual13();
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info);
};

}

// Scaleform::Memory::pGlobalHeap (no symbol in the shared map)
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {

struct ArrayDefaultPolicy
{
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return false; }
    UPInt GetGranularity() const { return 4; }
    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, UPInt newCapacity);

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};
}

namespace Scaleform {
template <class T, int SID>
struct AllocatorLH
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        AllocInfo info(SID);
        return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(pheapAddr, size, &info);
    }
    static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};
}

namespace Scaleform {
namespace GFx {
struct ASStringNode;
}
}

namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Instances {
namespace fl {
class Namespace;
}
}
}
}
}

namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace ClassTraits {
class Traits;
}
}
}
}

namespace Scaleform {
namespace GFx {
namespace AS3 {
class VMAbcFile;
}
}
}

namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Abc {
class TraitInfo;
}
}
}
}

namespace Scaleform {
template <class C>
class Ptr
{
    C* pObject;
};
}

namespace Scaleform {
namespace GFx {
namespace AS3 {
template <class T>
class SPtr
{
    T* pObject;
};

class SlotInfo
{
public:
    long ReadOnly : 2;
    long DontEnum : 2;
    long DontDelete : 2;
    long Internal : 2;
    long CppBinding : 2;
    long BindType : 5;
    long ValueInd : 17;
    long Padding01;
    Scaleform::GFx::AS3::SPtr<const Scaleform::GFx::AS3::Instances::fl::Namespace> pNs;
    Scaleform::GFx::AS3::SPtr<const Scaleform::GFx::AS3::ClassTraits::Traits> CTraits;
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::VMAbcFile> File;
    const Scaleform::GFx::AS3::Abc::TraitInfo* TI;
};

class SlotContainerType
{
public:
    struct Pair
    {
        Scaleform::Ptr<Scaleform::GFx::ASStringNode> Key;
        __int64 Prev;
        Scaleform::GFx::AS3::SlotInfo Value;
    };
};
}
}
}

namespace Scaleform {
// src: PC_PDB_2019 0x1420c84b0
template <>
void ArrayDataBase<Scaleform::GFx::AS3::SlotContainerType::Pair, AllocatorLH<Scaleform::GFx::AS3::SlotContainerType::Pair, 332>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity)
{
    typedef AllocatorLH<Scaleform::GFx::AS3::SlotContainerType::Pair, 332> Allocator;
    if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
        return;
    if (newCapacity == 0) {
        if (Data) {
            Allocator::Free(Data);
            Data = 0;
        }
        Policy.SetCapacity(0);
    } else {
        UPInt gran = Policy.GetGranularity();
        newCapacity = (newCapacity + gran - 1) / gran * gran;
        if (Data) {
            Data = (Scaleform::GFx::AS3::SlotContainerType::Pair*)Allocator::Realloc(Data, sizeof(Scaleform::GFx::AS3::SlotContainerType::Pair) * newCapacity);
        } else {
            Data = (Scaleform::GFx::AS3::SlotContainerType::Pair*)Allocator::Alloc(pheapAddr, sizeof(Scaleform::GFx::AS3::SlotContainerType::Pair) * newCapacity);
        }
        Policy.SetCapacity(newCapacity);
    }
}
}
}   // namespace ns_Scaleform_ArrayDataBase_Reserve_SlotContainerType

// @f4 0x1420c8550  Scaleform/kernel/sf_array.h:114
namespace ns_Scaleform_ArrayDataBase_Reserve_Slots {
namespace Scaleform {
typedef unsigned __int64 UPInt;

struct AllocInfo
{
    AllocInfo(unsigned statId) : StatId(statId) {}
    unsigned StatId;
};

// Only the slots this function calls are named.
class MemoryHeap
{
public:
    virtual void Virtual00();
    virtual void Virtual01();
    virtual void Virtual02();
    virtual void Virtual03();
    virtual void Virtual04();
    virtual void Virtual05();
    virtual void Virtual06();
    virtual void Virtual07();
    virtual void Virtual08();
    virtual void Virtual09();
    virtual void* Alloc(UPInt size, const AllocInfo* info);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void Virtual13();
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info);
};

}

// Scaleform::Memory::pGlobalHeap (no symbol in the shared map)
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {

struct ArrayDefaultPolicy
{
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return false; }
    UPInt GetGranularity() const { return 4; }
    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, UPInt newCapacity);

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};
}

namespace Scaleform {
template <class T, int SID>
struct AllocatorLH
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        AllocInfo info(SID);
        return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(pheapAddr, size, &info);
    }
    static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};
}

namespace Scaleform {
namespace GFx {
struct ASStringNode;
}
}

namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Instances {
namespace fl {
class Namespace;
}
}
}
}
}

namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace ClassTraits {
class Traits;
}
}
}
}

namespace Scaleform {
namespace GFx {
namespace AS3 {
class VMAbcFile;
}
}
}

namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Abc {
class TraitInfo;
}
}
}
}

namespace Scaleform {
template <class C>
class Ptr
{
    C* pObject;
};
}

namespace Scaleform {
namespace GFx {
namespace AS3 {
template <class T>
class SPtr
{
    T* pObject;
};

class SlotInfo
{
public:
    long ReadOnly : 2;
    long DontEnum : 2;
    long DontDelete : 2;
    long Internal : 2;
    long CppBinding : 2;
    long BindType : 5;
    long ValueInd : 17;
    long Padding01;
    Scaleform::GFx::AS3::SPtr<const Scaleform::GFx::AS3::Instances::fl::Namespace> pNs;
    Scaleform::GFx::AS3::SPtr<const Scaleform::GFx::AS3::ClassTraits::Traits> CTraits;
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::VMAbcFile> File;
    const Scaleform::GFx::AS3::Abc::TraitInfo* TI;
};

class Slots
{
public:
    struct Pair
    {
        Scaleform::Ptr<Scaleform::GFx::ASStringNode> Key;
        __int64 Prev;
        Scaleform::GFx::AS3::SlotInfo Value;
    };
};
}
}
}

namespace Scaleform {
// src: PC_PDB_2019 0x1420c8550
template <>
void ArrayDataBase<Scaleform::GFx::AS3::Slots::Pair, AllocatorLH<Scaleform::GFx::AS3::Slots::Pair, 332>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity)
{
    typedef AllocatorLH<Scaleform::GFx::AS3::Slots::Pair, 332> Allocator;
    if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
        return;
    if (newCapacity == 0) {
        if (Data) {
            Allocator::Free(Data);
            Data = 0;
        }
        Policy.SetCapacity(0);
    } else {
        UPInt gran = Policy.GetGranularity();
        newCapacity = (newCapacity + gran - 1) / gran * gran;
        if (Data) {
            Data = (Scaleform::GFx::AS3::Slots::Pair*)Allocator::Realloc(Data, sizeof(Scaleform::GFx::AS3::Slots::Pair) * newCapacity);
        } else {
            Data = (Scaleform::GFx::AS3::Slots::Pair*)Allocator::Alloc(pheapAddr, sizeof(Scaleform::GFx::AS3::Slots::Pair) * newCapacity);
        }
        Policy.SetCapacity(newCapacity);
    }
}
}
}   // namespace ns_Scaleform_ArrayDataBase_Reserve_Slots

// @f4 0x1420c85f0  Scaleform/kernel/sf_array.h:114
namespace ns_Scaleform_ArrayDataBase_Reserve_Tracer {
namespace Scaleform {
typedef unsigned __int64 UPInt;

struct AllocInfo
{
    AllocInfo(unsigned statId) : StatId(statId) {}
    unsigned StatId;
};

// Only the slots this function calls are named.
class MemoryHeap
{
public:
    virtual void Virtual00();
    virtual void Virtual01();
    virtual void Virtual02();
    virtual void Virtual03();
    virtual void Virtual04();
    virtual void Virtual05();
    virtual void Virtual06();
    virtual void Virtual07();
    virtual void Virtual08();
    virtual void Virtual09();
    virtual void* Alloc(UPInt size, const AllocInfo* info);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void Virtual13();
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info);
};

}

// Scaleform::Memory::pGlobalHeap (no symbol in the shared map)
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {

struct ArrayDefaultPolicy
{
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return false; }
    UPInt GetGranularity() const { return 4; }
    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, UPInt newCapacity);

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};
}

namespace Scaleform {
template <class T, int SID>
struct AllocatorDH_POD
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        AllocInfo info(SID);
        return ((MemoryHeap*)pheapAddr)->Alloc(size, &info);
    }
    static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};
}

namespace Scaleform {
namespace GFx {
namespace AS3 {
class Tracer
{
public:
    struct Recalculate
    {
        unsigned __int64 pos;
        int base;
    };
};
}
}
}

namespace Scaleform {
// src: PC_PDB_2019 0x1420c85f0
template <>
void ArrayDataBase<Scaleform::GFx::AS3::Tracer::Recalculate, AllocatorDH_POD<Scaleform::GFx::AS3::Tracer::Recalculate, 328>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity)
{
    typedef AllocatorDH_POD<Scaleform::GFx::AS3::Tracer::Recalculate, 328> Allocator;
    if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
        return;
    if (newCapacity == 0) {
        if (Data) {
            Allocator::Free(Data);
            Data = 0;
        }
        Policy.SetCapacity(0);
    } else {
        UPInt gran = Policy.GetGranularity();
        newCapacity = (newCapacity + gran - 1) / gran * gran;
        if (Data) {
            Data = (Scaleform::GFx::AS3::Tracer::Recalculate*)Allocator::Realloc(Data, sizeof(Scaleform::GFx::AS3::Tracer::Recalculate) * newCapacity);
        } else {
            Data = (Scaleform::GFx::AS3::Tracer::Recalculate*)Allocator::Alloc(pheapAddr, sizeof(Scaleform::GFx::AS3::Tracer::Recalculate) * newCapacity);
        }
        Policy.SetCapacity(newCapacity);
    }
}
}
}   // namespace ns_Scaleform_ArrayDataBase_Reserve_Tracer

// @f4 0x1420c8690  Scaleform/kernel/sf_array.h:114
namespace ns_Scaleform_ArrayDataBase_Reserve_DisplayObjectBase {
// src: PC_PDB_2019 0x1420c8690

namespace Scaleform {

struct AllocInfo {
    unsigned StatId;
    AllocInfo(unsigned statId = 0) : StatId(statId) {}
};

class MemoryHeap {
public:
    virtual ~MemoryHeap();
    virtual void Pad1();
    virtual void Pad2();
    virtual void Pad3();
    virtual void Pad4();
    virtual void Pad5();
    virtual void Pad6();
    virtual void Pad7();
    virtual void Pad8();
    virtual void Pad9();
    virtual void* Alloc(size_t size, const AllocInfo* info = 0);
    virtual void* Realloc(void* oldPtr, size_t newSize);
    virtual void Free(void* ptr);
};

}

extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {

namespace GFx {
    class DisplayObjectBase;
}

template <class T>
class Ptr {
public:
    T* pObject;
};

template <class T, int SID>
struct AllocatorDH {
    static bool IsMovable() { return true; }
    static void* Alloc(const void* pheapAddr, size_t size) {
        AllocInfo info(SID);
        return const_cast<MemoryHeap*>(static_cast<const MemoryHeap*>(pheapAddr))->Alloc(size, &info);
    }
    static void* Realloc(void* p, size_t newSize) {
        return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize);
    }
    static void Free(void* p) {
        Scaleform_Memory_pGlobalHeap->Free(p);
    }
};

struct ArrayDefaultPolicy {
    size_t Capacity;
    size_t GetGranularity() const { return 4; }
    size_t GetMinCapacity() const { return 0; }
    bool NeverShrinking() const { return false; }
    size_t GetCapacity() const { return Capacity; }
    void SetCapacity(size_t capacity) { Capacity = capacity; }
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase {
    T* Data;
    size_t Size;
    SizePolicy Policy;

    void Reserve(const void* pheapAddr, unsigned __int64 newCapacity) {
        if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity()) {
            return;
        }
        if (newCapacity < Policy.GetMinCapacity()) {
            newCapacity = Policy.GetMinCapacity();
        }
        if (newCapacity == 0) {
            if (Data) {
                Allocator::Free(Data);
                Data = 0;
            }
            Policy.SetCapacity(0);
        } else {
            size_t gran = Policy.GetGranularity();
            size_t newCapacity2 = (newCapacity + gran - 1) / gran * gran;
            if (Data) {
                if (Allocator::IsMovable()) {
                    Data = static_cast<T*>(Allocator::Realloc(Data, sizeof(T) * newCapacity2));
                } else {
                    T* newData = static_cast<T*>(Allocator::Alloc(pheapAddr, sizeof(T) * newCapacity2));
                    Allocator::Free(Data);
                    Data = newData;
                }
            } else {
                Data = static_cast<T*>(Allocator::Alloc(pheapAddr, sizeof(T) * newCapacity2));
            }
            Policy.SetCapacity(newCapacity2);
        }
    }
};

template void ArrayDataBase<Ptr<GFx::DisplayObjectBase>, AllocatorDH<Ptr<GFx::DisplayObjectBase>, 2>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, unsigned __int64 newCapacity);

}
}   // namespace ns_Scaleform_ArrayDataBase_Reserve_DisplayObjectBase

// @f4 0x1420c8740  Scaleform/kernel/sf_array.h:114
namespace ns_Scaleform_ArrayDataBase_Reserve_Ptr_InteractiveObject_AllocatorDH_327 {
namespace Scaleform {
typedef unsigned __int64 UPInt;

struct AllocInfo
{
    AllocInfo(unsigned statId) : StatId(statId) {}
    unsigned StatId;
};

// Only the slots this function calls are named.
class MemoryHeap
{
public:
    virtual void Virtual00();
    virtual void Virtual01();
    virtual void Virtual02();
    virtual void Virtual03();
    virtual void Virtual04();
    virtual void Virtual05();
    virtual void Virtual06();
    virtual void Virtual07();
    virtual void Virtual08();
    virtual void Virtual09();
    virtual void* Alloc(UPInt size, const AllocInfo* info);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void Virtual13();
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info);
};

}

// Scaleform::Memory::pGlobalHeap (no symbol in the shared map)
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {

struct ArrayDefaultPolicy
{
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return false; }
    UPInt GetGranularity() const { return 4; }
    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, UPInt newCapacity);

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};
}

namespace Scaleform {
template <class T, int SID>
struct AllocatorDH
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        AllocInfo info(SID);
        return ((MemoryHeap*)pheapAddr)->Alloc(size, &info);
    }
    static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};
}

namespace Scaleform {
template <class C>
class Ptr
{
    C* pObject;
};

namespace GFx {
class InteractiveObject;
}
}

namespace Scaleform {
// src: PC_PDB_2019 0x1420c8740
template <>
void ArrayDataBase<Scaleform::Ptr<Scaleform::GFx::InteractiveObject>, AllocatorDH<Scaleform::Ptr<Scaleform::GFx::InteractiveObject>, 327>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity)
{
    typedef AllocatorDH<Scaleform::Ptr<Scaleform::GFx::InteractiveObject>, 327> Allocator;
    if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
        return;
    if (newCapacity == 0) {
        if (Data) {
            Allocator::Free(Data);
            Data = 0;
        }
        Policy.SetCapacity(0);
    } else {
        UPInt gran = Policy.GetGranularity();
        newCapacity = (newCapacity + gran - 1) / gran * gran;
        if (Data) {
            Data = (Scaleform::Ptr<Scaleform::GFx::InteractiveObject>*)Allocator::Realloc(Data, sizeof(Scaleform::Ptr<Scaleform::GFx::InteractiveObject>) * newCapacity);
        } else {
            Data = (Scaleform::Ptr<Scaleform::GFx::InteractiveObject>*)Allocator::Alloc(pheapAddr, sizeof(Scaleform::Ptr<Scaleform::GFx::InteractiveObject>) * newCapacity);
        }
        Policy.SetCapacity(newCapacity);
    }
}
}
}   // namespace ns_Scaleform_ArrayDataBase_Reserve_Ptr_InteractiveObject_AllocatorDH_327

// @f4 0x1420c87f0  Scaleform/kernel/sf_array.h:114
namespace ns_Scaleform_ArrayDataBase_Reserve_InteractiveObject_323 {
namespace Scaleform {
typedef unsigned __int64 UPInt;

struct AllocInfo
{
    AllocInfo(unsigned statId) : StatId(statId) {}
    unsigned StatId;
};

// Only the slots this function calls are named.
class MemoryHeap
{
public:
    virtual void Virtual00();
    virtual void Virtual01();
    virtual void Virtual02();
    virtual void Virtual03();
    virtual void Virtual04();
    virtual void Virtual05();
    virtual void Virtual06();
    virtual void Virtual07();
    virtual void Virtual08();
    virtual void Virtual09();
    virtual void Virtual10();
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void Virtual13();
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info);
};

}

// Scaleform::Memory::pGlobalHeap (no symbol in the shared map)
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {

template <class T, int SID>
struct AllocatorLH
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        AllocInfo info(SID);
        return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(pheapAddr, size, &info);
    }
    static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};

struct ArrayDefaultPolicy
{
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return false; }
    UPInt GetGranularity() const { return 4; }
    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, UPInt newCapacity);

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};
}

namespace Scaleform {
namespace GFx {
class InteractiveObject;
}
}

namespace Scaleform {
template <class C>
class Ptr
{
    C* pObject;
};
}

namespace Scaleform {
// src: PC_PDB_2019 0x1420c87f0
template <>
void ArrayDataBase<Scaleform::Ptr<Scaleform::GFx::InteractiveObject>, AllocatorLH<Scaleform::Ptr<Scaleform::GFx::InteractiveObject>, 323>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity)
{
    typedef AllocatorLH<Scaleform::Ptr<Scaleform::GFx::InteractiveObject>, 323> Allocator;
    if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
        return;
    if (newCapacity == 0) {
        if (Data) {
            Allocator::Free(Data);
            Data = 0;
        }
        Policy.SetCapacity(0);
    } else {
        UPInt gran = Policy.GetGranularity();
        newCapacity = (newCapacity + gran - 1) / gran * gran;
        if (Data) {
            Data = (Scaleform::Ptr<Scaleform::GFx::InteractiveObject>*)Allocator::Realloc(Data, sizeof(Scaleform::Ptr<Scaleform::GFx::InteractiveObject>) * newCapacity);
        } else {
            Data = (Scaleform::Ptr<Scaleform::GFx::InteractiveObject>*)Allocator::Alloc(pheapAddr, sizeof(Scaleform::Ptr<Scaleform::GFx::InteractiveObject>) * newCapacity);
        }
        Policy.SetCapacity(newCapacity);
    }
}
}
}   // namespace ns_Scaleform_ArrayDataBase_Reserve_InteractiveObject_323

// @f4 0x1420c8890  Scaleform/kernel/sf_array.h:114
namespace ns_Scaleform_ArrayDataBase_Reserve_GFx_AS3_SPtr_Instances_fl_Namespace_AllocatorGH {
namespace Scaleform {
typedef unsigned __int64 UPInt;

struct AllocInfo
{
    AllocInfo(unsigned statId) : StatId(statId) {}
    unsigned StatId;
};

// Only the slots this function calls are named.
class MemoryHeap
{
public:
    virtual void Virtual00();
    virtual void Virtual01();
    virtual void Virtual02();
    virtual void Virtual03();
    virtual void Virtual04();
    virtual void Virtual05();
    virtual void Virtual06();
    virtual void Virtual07();
    virtual void Virtual08();
    virtual void Virtual09();
    virtual void* Alloc(UPInt size, const AllocInfo* info);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void Virtual13();
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info);
};

}

// Scaleform::Memory::pGlobalHeap (no symbol in the shared map)
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {

struct ArrayDefaultPolicy
{
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return false; }
    UPInt GetGranularity() const { return 4; }
    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, UPInt newCapacity);

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};
}

namespace Scaleform {
template <class T, int SID>
struct AllocatorGH
{
    static void* Alloc(const void*, UPInt size)
    {
        AllocInfo info(SID);
        return Scaleform_Memory_pGlobalHeap->Alloc(size, &info);
    }
    static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};
}

namespace Scaleform {
namespace GFx {
namespace AS3 {
template <class T>
class SPtr
{
    T* pObject;
};

namespace Instances {
namespace fl {
class Namespace;
}
}
}
}
}

namespace Scaleform {
// src: PC_PDB_2019 0x1420c8890
template <>
void ArrayDataBase<Scaleform::GFx::AS3::SPtr<const Scaleform::GFx::AS3::Instances::fl::Namespace>, AllocatorGH<Scaleform::GFx::AS3::SPtr<const Scaleform::GFx::AS3::Instances::fl::Namespace>, 2>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity)
{
    typedef AllocatorGH<Scaleform::GFx::AS3::SPtr<const Scaleform::GFx::AS3::Instances::fl::Namespace>, 2> Allocator;
    if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
        return;
    if (newCapacity == 0) {
        if (Data) {
            Allocator::Free(Data);
            Data = 0;
        }
        Policy.SetCapacity(0);
    } else {
        UPInt gran = Policy.GetGranularity();
        newCapacity = (newCapacity + gran - 1) / gran * gran;
        if (Data) {
            Data = (Scaleform::GFx::AS3::SPtr<const Scaleform::GFx::AS3::Instances::fl::Namespace>*)Allocator::Realloc(Data, sizeof(Scaleform::GFx::AS3::SPtr<const Scaleform::GFx::AS3::Instances::fl::Namespace>) * newCapacity);
        } else {
            Data = (Scaleform::GFx::AS3::SPtr<const Scaleform::GFx::AS3::Instances::fl::Namespace>*)Allocator::Alloc(pheapAddr, sizeof(Scaleform::GFx::AS3::SPtr<const Scaleform::GFx::AS3::Instances::fl::Namespace>) * newCapacity);
        }
        Policy.SetCapacity(newCapacity);
    }
}
}
}   // namespace ns_Scaleform_ArrayDataBase_Reserve_GFx_AS3_SPtr_Instances_fl_Namespace_AllocatorGH

// @f4 0x1420c8930  Scaleform/kernel/sf_array.h:114
namespace ns_Scaleform_ArrayDataBase_Reserve_ASStringNode_340 {
namespace Scaleform {
typedef unsigned __int64 UPInt;

struct AllocInfo
{
    AllocInfo(unsigned statId) : StatId(statId) {}
    unsigned StatId;
};

// Only the slots this function calls are named.
class MemoryHeap
{
public:
    virtual void Virtual00();
    virtual void Virtual01();
    virtual void Virtual02();
    virtual void Virtual03();
    virtual void Virtual04();
    virtual void Virtual05();
    virtual void Virtual06();
    virtual void Virtual07();
    virtual void Virtual08();
    virtual void Virtual09();
    virtual void Virtual10();
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void Virtual13();
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info);
};

}

// Scaleform::Memory::pGlobalHeap (no symbol in the shared map)
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {

template <class T, int SID>
struct AllocatorLH
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        AllocInfo info(SID);
        return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(pheapAddr, size, &info);
    }
    static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};

struct ArrayDefaultPolicy
{
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return false; }
    UPInt GetGranularity() const { return 4; }
    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, UPInt newCapacity);

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};
}

namespace Scaleform {
namespace GFx {
struct ASStringNode;
}
}

namespace Scaleform {
namespace GFx {
namespace AS3 {
template <class T>
class SPtr
{
    T* pObject;
};
}
}
}

namespace Scaleform {
// src: PC_PDB_2019 0x1420c8930
template <>
void ArrayDataBase<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::ASStringNode>, AllocatorLH<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::ASStringNode>, 340>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity)
{
    typedef AllocatorLH<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::ASStringNode>, 340> Allocator;
    if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
        return;
    if (newCapacity == 0) {
        if (Data) {
            Allocator::Free(Data);
            Data = 0;
        }
        Policy.SetCapacity(0);
    } else {
        UPInt gran = Policy.GetGranularity();
        newCapacity = (newCapacity + gran - 1) / gran * gran;
        if (Data) {
            Data = (Scaleform::GFx::AS3::SPtr<Scaleform::GFx::ASStringNode>*)Allocator::Realloc(Data, sizeof(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::ASStringNode>) * newCapacity);
        } else {
            Data = (Scaleform::GFx::AS3::SPtr<Scaleform::GFx::ASStringNode>*)Allocator::Alloc(pheapAddr, sizeof(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::ASStringNode>) * newCapacity);
        }
        Policy.SetCapacity(newCapacity);
    }
}
}
}   // namespace ns_Scaleform_ArrayDataBase_Reserve_ASStringNode_340

// @f4 0x1420c89d0  Scaleform/kernel/sf_array.h:114
namespace ns_Scaleform_ArrayDataBase_Reserve_GFx_AS3_SPtr_Instances_fl_Namespace_AllocatorLH {
namespace Scaleform {
typedef unsigned __int64 UPInt;

struct AllocInfo
{
    AllocInfo(unsigned statId) : StatId(statId) {}
    unsigned StatId;
};

// Only the slots this function calls are named.
class MemoryHeap
{
public:
    virtual void Virtual00();
    virtual void Virtual01();
    virtual void Virtual02();
    virtual void Virtual03();
    virtual void Virtual04();
    virtual void Virtual05();
    virtual void Virtual06();
    virtual void Virtual07();
    virtual void Virtual08();
    virtual void Virtual09();
    virtual void Virtual10();
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void Virtual13();
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info);
};

}

// Scaleform::Memory::pGlobalHeap (no symbol in the shared map)
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {

template <class T, int SID>
struct AllocatorLH
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        AllocInfo info(SID);
        return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(pheapAddr, size, &info);
    }
    static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};

struct ArrayDefaultPolicy
{
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return false; }
    UPInt GetGranularity() const { return 4; }
    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, UPInt newCapacity);

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};
}

namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Instances {
namespace fl {
class Namespace;
}
}
}
}
}

namespace Scaleform {
namespace GFx {
namespace AS3 {
template <class T>
class SPtr
{
    T* pObject;
};
}
}
}

namespace Scaleform {
// src: PC_PDB_2019 0x1420c89d0
template <>
void ArrayDataBase<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::Namespace>, AllocatorLH<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::Namespace>, 2>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity)
{
    typedef AllocatorLH<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::Namespace>, 2> Allocator;
    if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
        return;
    if (newCapacity == 0) {
        if (Data) {
            Allocator::Free(Data);
            Data = 0;
        }
        Policy.SetCapacity(0);
    } else {
        UPInt gran = Policy.GetGranularity();
        newCapacity = (newCapacity + gran - 1) / gran * gran;
        if (Data) {
            Data = (Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::Namespace>*)Allocator::Realloc(Data, sizeof(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::Namespace>) * newCapacity);
        } else {
            Data = (Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::Namespace>*)Allocator::Alloc(pheapAddr, sizeof(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::Namespace>) * newCapacity);
        }
        Policy.SetCapacity(newCapacity);
    }
}
}
}   // namespace ns_Scaleform_ArrayDataBase_Reserve_GFx_AS3_SPtr_Instances_fl_Namespace_AllocatorLH

// @f4 0x1420c8a70  Scaleform/kernel/sf_array.h:114
namespace ns_Scaleform_ArrayDataBase_Reserve_NamespaceSet {
namespace Scaleform {
typedef unsigned __int64 UPInt;

struct AllocInfo
{
    AllocInfo(unsigned statId) : StatId(statId) {}
    unsigned StatId;
};

// Only the slots this function calls are named.
class MemoryHeap
{
public:
    virtual void Virtual00();
    virtual void Virtual01();
    virtual void Virtual02();
    virtual void Virtual03();
    virtual void Virtual04();
    virtual void Virtual05();
    virtual void Virtual06();
    virtual void Virtual07();
    virtual void Virtual08();
    virtual void Virtual09();
    virtual void Virtual10();
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void Virtual13();
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info);
};

}

// Scaleform::Memory::pGlobalHeap (no symbol in the shared map)
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {

template <class T, int SID>
struct AllocatorLH
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        AllocInfo info(SID);
        return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(pheapAddr, size, &info);
    }
    static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};

struct ArrayDefaultPolicy
{
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return false; }
    UPInt GetGranularity() const { return 4; }
    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, UPInt newCapacity);

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};
}

namespace Scaleform {
namespace GFx {
namespace AS3 {
class NamespaceSet;
}
}
}

namespace Scaleform {
namespace GFx {
namespace AS3 {
template <class T>
class SPtr
{
    T* pObject;
};
}
}
}

namespace Scaleform {
// src: PC_PDB_2019 0x1420c8a70
template <>
void ArrayDataBase<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::NamespaceSet>, AllocatorLH<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::NamespaceSet>, 340>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity)
{
    typedef AllocatorLH<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::NamespaceSet>, 340> Allocator;
    if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
        return;
    if (newCapacity == 0) {
        if (Data) {
            Allocator::Free(Data);
            Data = 0;
        }
        Policy.SetCapacity(0);
    } else {
        UPInt gran = Policy.GetGranularity();
        newCapacity = (newCapacity + gran - 1) / gran * gran;
        if (Data) {
            Data = (Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::NamespaceSet>*)Allocator::Realloc(Data, sizeof(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::NamespaceSet>) * newCapacity);
        } else {
            Data = (Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::NamespaceSet>*)Allocator::Alloc(pheapAddr, sizeof(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::NamespaceSet>) * newCapacity);
        }
        Policy.SetCapacity(newCapacity);
    }
}
}
}   // namespace ns_Scaleform_ArrayDataBase_Reserve_NamespaceSet

// @f4 0x1420c8b10  Scaleform/kernel/sf_array.h:114
namespace ns_Scaleform_ArrayDataBase_Reserve_ClassTraits_Traits_340 {
namespace Scaleform {
typedef unsigned __int64 UPInt;

struct AllocInfo
{
    AllocInfo(unsigned statId) : StatId(statId) {}
    unsigned StatId;
};

// Only the slots this function calls are named.
class MemoryHeap
{
public:
    virtual void Virtual00();
    virtual void Virtual01();
    virtual void Virtual02();
    virtual void Virtual03();
    virtual void Virtual04();
    virtual void Virtual05();
    virtual void Virtual06();
    virtual void Virtual07();
    virtual void Virtual08();
    virtual void Virtual09();
    virtual void* Alloc(UPInt size, const AllocInfo* info);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void Virtual13();
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info);
};

}

// Scaleform::Memory::pGlobalHeap (no symbol in the shared map)
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {

struct ArrayDefaultPolicy
{
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return false; }
    UPInt GetGranularity() const { return 4; }
    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, UPInt newCapacity);

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};
}

namespace Scaleform {
template <class T, int SID>
struct AllocatorLH
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        AllocInfo info(SID);
        return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(pheapAddr, size, &info);
    }
    static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};
}

namespace Scaleform {
namespace GFx {
namespace AS3 {
template <class T>
class SPtr
{
    T* pObject;
};

namespace ClassTraits {
class Traits;
}
}
}
}

namespace Scaleform {
// src: PC_PDB_2019 0x1420c8b10
template <>
void ArrayDataBase<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::ClassTraits::Traits>, AllocatorLH<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::ClassTraits::Traits>, 340>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity)
{
    typedef AllocatorLH<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::ClassTraits::Traits>, 340> Allocator;
    if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
        return;
    if (newCapacity == 0) {
        if (Data) {
            Allocator::Free(Data);
            Data = 0;
        }
        Policy.SetCapacity(0);
    } else {
        UPInt gran = Policy.GetGranularity();
        newCapacity = (newCapacity + gran - 1) / gran * gran;
        if (Data) {
            Data = (Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::ClassTraits::Traits>*)Allocator::Realloc(Data, sizeof(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::ClassTraits::Traits>) * newCapacity);
        } else {
            Data = (Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::ClassTraits::Traits>*)Allocator::Alloc(pheapAddr, sizeof(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::ClassTraits::Traits>) * newCapacity);
        }
        Policy.SetCapacity(newCapacity);
    }
}
}
}   // namespace ns_Scaleform_ArrayDataBase_Reserve_ClassTraits_Traits_340

// @f4 0x1420c8bb0  Scaleform/kernel/sf_array.h:114
namespace ns_Scaleform_ArrayDataBase_Reserve_SPtr_VMAbcFile_AllocatorGH {
namespace Scaleform {
typedef unsigned __int64 UPInt;

struct AllocInfo
{
    AllocInfo(unsigned statId) : StatId(statId) {}
    unsigned StatId;
};

// Only the slots this function calls are named.
class MemoryHeap
{
public:
    virtual void Virtual00();
    virtual void Virtual01();
    virtual void Virtual02();
    virtual void Virtual03();
    virtual void Virtual04();
    virtual void Virtual05();
    virtual void Virtual06();
    virtual void Virtual07();
    virtual void Virtual08();
    virtual void Virtual09();
    virtual void* Alloc(UPInt size, const AllocInfo* info);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void Virtual13();
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info);
};

}

// Scaleform::Memory::pGlobalHeap (no symbol in the shared map)
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {

struct ArrayDefaultPolicy
{
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return false; }
    UPInt GetGranularity() const { return 4; }
    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, UPInt newCapacity);

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};
}

namespace Scaleform {
template <class T, int SID>
struct AllocatorGH
{
    static void* Alloc(const void*, UPInt size)
    {
        AllocInfo info(SID);
        return Scaleform_Memory_pGlobalHeap->Alloc(size, &info);
    }
    static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};
}

namespace Scaleform {
namespace GFx {
namespace AS3 {
template <class T>
class SPtr
{
    T* pObject;
};

class VMAbcFile;
}
}
}

namespace Scaleform {
// src: PC_PDB_2019 0x1420c8bb0
template <>
void ArrayDataBase<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::VMAbcFile>, AllocatorGH<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::VMAbcFile>, 2>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity)
{
    typedef AllocatorGH<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::VMAbcFile>, 2> Allocator;
    if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
        return;
    if (newCapacity == 0) {
        if (Data) {
            Allocator::Free(Data);
            Data = 0;
        }
        Policy.SetCapacity(0);
    } else {
        UPInt gran = Policy.GetGranularity();
        newCapacity = (newCapacity + gran - 1) / gran * gran;
        if (Data) {
            Data = (Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::VMAbcFile>*)Allocator::Realloc(Data, sizeof(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::VMAbcFile>) * newCapacity);
        } else {
            Data = (Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::VMAbcFile>*)Allocator::Alloc(pheapAddr, sizeof(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::VMAbcFile>) * newCapacity);
        }
        Policy.SetCapacity(newCapacity);
    }
}
}
}   // namespace ns_Scaleform_ArrayDataBase_Reserve_SPtr_VMAbcFile_AllocatorGH

// @f4 0x1420c8c50  Scaleform/kernel/sf_array.h:114
namespace ns_Scaleform_ArrayDataBase_Reserve_AS3_SPtr_VMAbcFile {
namespace Scaleform {
typedef unsigned __int64 UPInt;

struct AllocInfo
{
    AllocInfo(unsigned statId) : StatId(statId) {}
    unsigned StatId;
};

// Only the slots this function calls are named.
class MemoryHeap
{
public:
    virtual void Virtual00();
    virtual void Virtual01();
    virtual void Virtual02();
    virtual void Virtual03();
    virtual void Virtual04();
    virtual void Virtual05();
    virtual void Virtual06();
    virtual void Virtual07();
    virtual void Virtual08();
    virtual void Virtual09();
    virtual void Virtual10();
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void Virtual13();
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info);
};

}

// Scaleform::Memory::pGlobalHeap (no symbol in the shared map)
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {

template <class T, int SID>
struct AllocatorLH
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        AllocInfo info(SID);
        return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(pheapAddr, size, &info);
    }
    static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};

struct ArrayDefaultPolicy
{
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return false; }
    UPInt GetGranularity() const { return 4; }
    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, UPInt newCapacity);

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};
}

namespace Scaleform {
namespace GFx {
namespace AS3 {
class VMAbcFile;
}
}
}

namespace Scaleform {
namespace GFx {
namespace AS3 {
template <class T>
class SPtr
{
    T* pObject;
};
}
}
}

namespace Scaleform {
// src: PC_PDB_2019 0x1420c8c50
template <>
void ArrayDataBase<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::VMAbcFile>, AllocatorLH<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::VMAbcFile>, 2>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity)
{
    typedef AllocatorLH<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::VMAbcFile>, 2> Allocator;
    if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
        return;
    if (newCapacity == 0) {
        if (Data) {
            Allocator::Free(Data);
            Data = 0;
        }
        Policy.SetCapacity(0);
    } else {
        UPInt gran = Policy.GetGranularity();
        newCapacity = (newCapacity + gran - 1) / gran * gran;
        if (Data) {
            Data = (Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::VMAbcFile>*)Allocator::Realloc(Data, sizeof(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::VMAbcFile>) * newCapacity);
        } else {
            Data = (Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::VMAbcFile>*)Allocator::Alloc(pheapAddr, sizeof(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::VMAbcFile>) * newCapacity);
        }
        Policy.SetCapacity(newCapacity);
    }
}
}
}   // namespace ns_Scaleform_ArrayDataBase_Reserve_AS3_SPtr_VMAbcFile

// @f4 0x1420c8cf0  Scaleform/kernel/sf_array.h:114
namespace ns_Scaleform_ArrayDataBase_Reserve_VMAbcFile_340 {
namespace Scaleform {
typedef unsigned __int64 UPInt;

struct AllocInfo
{
    AllocInfo(unsigned statId) : StatId(statId) {}
    unsigned StatId;
};

// Only the slots this function calls are named.
class MemoryHeap
{
public:
    virtual void Virtual00();
    virtual void Virtual01();
    virtual void Virtual02();
    virtual void Virtual03();
    virtual void Virtual04();
    virtual void Virtual05();
    virtual void Virtual06();
    virtual void Virtual07();
    virtual void Virtual08();
    virtual void Virtual09();
    virtual void* Alloc(UPInt size, const AllocInfo* info);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void Virtual13();
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info);
};

}

// Scaleform::Memory::pGlobalHeap (no symbol in the shared map)
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {

struct ArrayDefaultPolicy
{
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return false; }
    UPInt GetGranularity() const { return 4; }
    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, UPInt newCapacity);

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};
}

namespace Scaleform {
template <class T, int SID>
struct AllocatorLH
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        AllocInfo info(SID);
        return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(pheapAddr, size, &info);
    }
    static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};
}

namespace Scaleform {
namespace GFx {
namespace AS3 {
template <class T>
class SPtr
{
    T* pObject;
};

class VMAbcFile;
}
}
}

namespace Scaleform {
// src: PC_PDB_2019 0x1420c8cf0
template <>
void ArrayDataBase<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::VMAbcFile>, AllocatorLH<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::VMAbcFile>, 340>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity)
{
    typedef AllocatorLH<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::VMAbcFile>, 340> Allocator;
    if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
        return;
    if (newCapacity == 0) {
        if (Data) {
            Allocator::Free(Data);
            Data = 0;
        }
        Policy.SetCapacity(0);
    } else {
        UPInt gran = Policy.GetGranularity();
        newCapacity = (newCapacity + gran - 1) / gran * gran;
        if (Data) {
            Data = (Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::VMAbcFile>*)Allocator::Realloc(Data, sizeof(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::VMAbcFile>) * newCapacity);
        } else {
            Data = (Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::VMAbcFile>*)Allocator::Alloc(pheapAddr, sizeof(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::VMAbcFile>) * newCapacity);
        }
        Policy.SetCapacity(newCapacity);
    }
}
}
}   // namespace ns_Scaleform_ArrayDataBase_Reserve_VMAbcFile_340

// @f4 0x1420c8d90  Scaleform/kernel/sf_array.h:114
namespace ns_Scaleform_ArrayDataBase_Reserve_VMAppDomain {
namespace Scaleform {
typedef unsigned __int64 UPInt;

struct AllocInfo
{
    AllocInfo(unsigned statId) : StatId(statId) {}
    unsigned StatId;
};

// Only the slots this function calls are named.
class MemoryHeap
{
public:
    virtual void Virtual00();
    virtual void Virtual01();
    virtual void Virtual02();
    virtual void Virtual03();
    virtual void Virtual04();
    virtual void Virtual05();
    virtual void Virtual06();
    virtual void Virtual07();
    virtual void Virtual08();
    virtual void Virtual09();
    virtual void Virtual10();
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void Virtual13();
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info);
};

}

// Scaleform::Memory::pGlobalHeap (no symbol in the shared map)
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {

template <class T, int SID>
struct AllocatorLH
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        AllocInfo info(SID);
        return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(pheapAddr, size, &info);
    }
    static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};

struct ArrayDefaultPolicy
{
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return false; }
    UPInt GetGranularity() const { return 4; }
    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, UPInt newCapacity);

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};
}

namespace Scaleform {
namespace GFx {
namespace AS3 {
class VMAppDomain;
}
}
}

namespace Scaleform {
namespace GFx {
namespace AS3 {
template <class T>
class SPtr
{
    T* pObject;
};
}
}
}

namespace Scaleform {
// src: PC_PDB_2019 0x1420c8d90
template <>
void ArrayDataBase<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::VMAppDomain>, AllocatorLH<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::VMAppDomain>, 329>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity)
{
    typedef AllocatorLH<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::VMAppDomain>, 329> Allocator;
    if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
        return;
    if (newCapacity == 0) {
        if (Data) {
            Allocator::Free(Data);
            Data = 0;
        }
        Policy.SetCapacity(0);
    } else {
        UPInt gran = Policy.GetGranularity();
        newCapacity = (newCapacity + gran - 1) / gran * gran;
        if (Data) {
            Data = (Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::VMAppDomain>*)Allocator::Realloc(Data, sizeof(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::VMAppDomain>) * newCapacity);
        } else {
            Data = (Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::VMAppDomain>*)Allocator::Alloc(pheapAddr, sizeof(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::VMAppDomain>) * newCapacity);
        }
        Policy.SetCapacity(newCapacity);
    }
}
}
}   // namespace ns_Scaleform_ArrayDataBase_Reserve_VMAppDomain

// @f4 0x1420c8e30  Scaleform/kernel/sf_array.h:114
namespace ns_Scaleform_ArrayDataBase_Reserve_GFx_AS3_SPtr_Instances_fl_XML_AllocatorLH {
namespace Scaleform {
typedef unsigned __int64 UPInt;

struct AllocInfo
{
    AllocInfo(unsigned statId) : StatId(statId) {}
    unsigned StatId;
};

// Only the slots this function calls are named.
class MemoryHeap
{
public:
    virtual void Virtual00();
    virtual void Virtual01();
    virtual void Virtual02();
    virtual void Virtual03();
    virtual void Virtual04();
    virtual void Virtual05();
    virtual void Virtual06();
    virtual void Virtual07();
    virtual void Virtual08();
    virtual void Virtual09();
    virtual void Virtual10();
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void Virtual13();
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info);
};

}

// Scaleform::Memory::pGlobalHeap (no symbol in the shared map)
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {

template <class T, int SID>
struct AllocatorLH
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        AllocInfo info(SID);
        return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(pheapAddr, size, &info);
    }
    static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};

struct ArrayDefaultPolicy
{
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return false; }
    UPInt GetGranularity() const { return 4; }
    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, UPInt newCapacity);

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};
}

namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Instances {
namespace fl {
class XML;
}
}
}
}
}

namespace Scaleform {
namespace GFx {
namespace AS3 {
template <class T>
class SPtr
{
    T* pObject;
};
}
}
}

namespace Scaleform {
// src: PC_PDB_2019 0x1420c8e30
template <>
void ArrayDataBase<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::XML>, AllocatorLH<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::XML>, 2>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity)
{
    typedef AllocatorLH<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::XML>, 2> Allocator;
    if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
        return;
    if (newCapacity == 0) {
        if (Data) {
            Allocator::Free(Data);
            Data = 0;
        }
        Policy.SetCapacity(0);
    } else {
        UPInt gran = Policy.GetGranularity();
        newCapacity = (newCapacity + gran - 1) / gran * gran;
        if (Data) {
            Data = (Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::XML>*)Allocator::Realloc(Data, sizeof(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::XML>) * newCapacity);
        } else {
            Data = (Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::XML>*)Allocator::Alloc(pheapAddr, sizeof(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::XML>) * newCapacity);
        }
        Policy.SetCapacity(newCapacity);
    }
}
}
}   // namespace ns_Scaleform_ArrayDataBase_Reserve_GFx_AS3_SPtr_Instances_fl_XML_AllocatorLH

// @f4 0x1420c8ed0  Scaleform/kernel/sf_array.h:114
namespace ns_Scaleform_ArrayDataBase_Reserve_WeakPtr_DisplayObject {
namespace Scaleform {
typedef unsigned __int64 UPInt;

struct AllocInfo
{
    AllocInfo(unsigned statId) : StatId(statId) {}
    unsigned StatId;
};

// Only the slots this function calls are named.
class MemoryHeap
{
public:
    virtual void Virtual00();
    virtual void Virtual01();
    virtual void Virtual02();
    virtual void Virtual03();
    virtual void Virtual04();
    virtual void Virtual05();
    virtual void Virtual06();
    virtual void Virtual07();
    virtual void Virtual08();
    virtual void Virtual09();
    virtual void Virtual10();
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void Virtual13();
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info);
};

}

// Scaleform::Memory::pGlobalHeap (no symbol in the shared map)
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {

template <class T, int SID>
struct AllocatorLH
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        AllocInfo info(SID);
        return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(pheapAddr, size, &info);
    }
    static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};

struct ArrayDefaultPolicy
{
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return false; }
    UPInt GetGranularity() const { return 4; }
    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, UPInt newCapacity);

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};
}

namespace Scaleform {
namespace GFx {
class DisplayObject;
}
}

namespace Scaleform {
template <class C>
class Ptr
{
    C* pObject;
};
}

namespace Scaleform {
class WeakPtrProxy;

template <class C>
class WeakPtr
{
    Ptr<WeakPtrProxy> pProxy;
};
}

namespace Scaleform {
// src: PC_PDB_2019 0x1420c8ed0
template <>
void ArrayDataBase<Scaleform::WeakPtr<Scaleform::GFx::DisplayObject>, AllocatorLH<Scaleform::WeakPtr<Scaleform::GFx::DisplayObject>, 2>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity)
{
    typedef AllocatorLH<Scaleform::WeakPtr<Scaleform::GFx::DisplayObject>, 2> Allocator;
    if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
        return;
    if (newCapacity == 0) {
        if (Data) {
            Allocator::Free(Data);
            Data = 0;
        }
        Policy.SetCapacity(0);
    } else {
        UPInt gran = Policy.GetGranularity();
        newCapacity = (newCapacity + gran - 1) / gran * gran;
        if (Data) {
            Data = (Scaleform::WeakPtr<Scaleform::GFx::DisplayObject>*)Allocator::Realloc(Data, sizeof(Scaleform::WeakPtr<Scaleform::GFx::DisplayObject>) * newCapacity);
        } else {
            Data = (Scaleform::WeakPtr<Scaleform::GFx::DisplayObject>*)Allocator::Alloc(pheapAddr, sizeof(Scaleform::WeakPtr<Scaleform::GFx::DisplayObject>) * newCapacity);
        }
        Policy.SetCapacity(newCapacity);
    }
}
}
}   // namespace ns_Scaleform_ArrayDataBase_Reserve_WeakPtr_DisplayObject

// @f4 0x1420c8f70  Scaleform/kernel/sf_array.h:114
namespace ns_Scaleform_ArrayDataBase_Reserve_ASString_323 {
namespace Scaleform {
	typedef unsigned __int64 UPInt;

	struct AllocInfo {
		unsigned StatId;
		AllocInfo(unsigned statId = 0) : StatId(statId) {}
	};

	class MemoryHeap {
	public:
		virtual void v0();
		virtual void v1();
		virtual void v2();
		virtual void v3();
		virtual void v4();
		virtual void v5();
		virtual void v6();
		virtual void v7();
		virtual void v8();
		virtual void v9();
		virtual void v10();
		virtual void* Realloc(void* oldPtr, UPInt newSize);
		virtual void Free(void* ptr);
		virtual void v13();
		virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info);
	};
}

extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap; // Scaleform::Memory::pGlobalHeap

namespace Scaleform {
	class Memory {
	public:
		static void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo& info) { return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(thisPtr, size, &info); }
		static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
		static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
	};

	template <int Stat>
	class AllocatorBaseLH {
	public:
		static void* Alloc(const void* pheapAddr, UPInt size) { return Memory::AllocAutoHeap(pheapAddr, size, AllocInfo(Stat)); }
		static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
		static void Free(void* p) { Memory::Free(p); }
	};

	namespace GFx { class ASString { void* pNode; }; }

	template <class T, int Stat>
	struct AllocatorLH : AllocatorBaseLH<Stat> {
		static bool IsMovable() { return true; }
	};

	struct ArrayDefaultPolicy {
		UPInt Capacity;
		UPInt GetMinCapacity() const { return 0; }
		UPInt GetGranularity() const { return 4; }
		bool NeverShrinking() const { return 0; }
		UPInt GetCapacity() const { return Capacity; }
		void SetCapacity(UPInt capacity) { Capacity = capacity; }
	};

	template <class T, class Allocator, class SizePolicy>
	struct ArrayDataBase {
		T* Data;
		UPInt Size;
		SizePolicy Policy;

		void Reserve(const void* pheapAddr, UPInt newCapacity);
	};

	// src: PC_PDB_2019 0x1420c8f70
	template <>
	void ArrayDataBase<GFx::ASString, AllocatorLH<GFx::ASString, 323>, ArrayDefaultPolicy >::Reserve(const void* pheapAddr, UPInt newCapacity)
	{
		typedef AllocatorLH<GFx::ASString, 323> Alloc;
		if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
			return;
		if (newCapacity < Policy.GetMinCapacity())
			newCapacity = Policy.GetMinCapacity();
		if (newCapacity == 0) {
			if (Data) {
				Alloc::Free(Data);
				Data = 0;
			}
			Policy.SetCapacity(0);
		} else {
			UPInt gran = Policy.GetGranularity();
			UPInt capacity = (newCapacity + gran - 1) / gran * gran;
			if (Data)
				Data = (GFx::ASString*)Alloc::Realloc(Data, sizeof(GFx::ASString) * capacity);
			else
				Data = (GFx::ASString*)Alloc::Alloc(pheapAddr, sizeof(GFx::ASString) * capacity);
			Policy.SetCapacity(capacity);
		}
	}
}
}   // namespace ns_Scaleform_ArrayDataBase_Reserve_ASString_323

// @f4 0x1420c9010  Scaleform/kernel/sf_array.h:114
namespace ns_Scaleform_ArrayDataBase_Reserve_ExceptionInfo {
namespace Scaleform {
typedef unsigned __int64 UPInt;

struct AllocInfo
{
    AllocInfo(unsigned statId) : StatId(statId) {}
    unsigned StatId;
};

// Only the slots this function calls are named.
class MemoryHeap
{
public:
    virtual void Virtual00();
    virtual void Virtual01();
    virtual void Virtual02();
    virtual void Virtual03();
    virtual void Virtual04();
    virtual void Virtual05();
    virtual void Virtual06();
    virtual void Virtual07();
    virtual void Virtual08();
    virtual void Virtual09();
    virtual void* Alloc(UPInt size, const AllocInfo* info);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void Virtual13();
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info);
};

}

// Scaleform::Memory::pGlobalHeap (no symbol in the shared map)
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {

struct ArrayDefaultPolicy
{
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return false; }
    UPInt GetGranularity() const { return 4; }
    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, UPInt newCapacity);

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};
}

namespace Scaleform {
template <class T, int SID>
struct AllocatorLH_POD
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        AllocInfo info(SID);
        return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(pheapAddr, size, &info);
    }
    static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};
}

namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Abc {
class MethodBodyInfo
{
public:
    class ExceptionInfo
    {
    public:
        unsigned long from;
        unsigned long to;
        unsigned long target;
        unsigned long exc_type_ind;
        unsigned long var_name_ind;
    };
};
}
}
}
}

namespace Scaleform {
// src: PC_PDB_2019 0x1420c9010
template <>
void ArrayDataBase<Scaleform::GFx::AS3::Abc::MethodBodyInfo::ExceptionInfo, AllocatorLH_POD<Scaleform::GFx::AS3::Abc::MethodBodyInfo::ExceptionInfo, 338>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity)
{
    typedef AllocatorLH_POD<Scaleform::GFx::AS3::Abc::MethodBodyInfo::ExceptionInfo, 338> Allocator;
    if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
        return;
    if (newCapacity == 0) {
        if (Data) {
            Allocator::Free(Data);
            Data = 0;
        }
        Policy.SetCapacity(0);
    } else {
        UPInt gran = Policy.GetGranularity();
        newCapacity = (newCapacity + gran - 1) / gran * gran;
        if (Data) {
            Data = (Scaleform::GFx::AS3::Abc::MethodBodyInfo::ExceptionInfo*)Allocator::Realloc(Data, sizeof(Scaleform::GFx::AS3::Abc::MethodBodyInfo::ExceptionInfo) * newCapacity);
        } else {
            Data = (Scaleform::GFx::AS3::Abc::MethodBodyInfo::ExceptionInfo*)Allocator::Alloc(pheapAddr, sizeof(Scaleform::GFx::AS3::Abc::MethodBodyInfo::ExceptionInfo) * newCapacity);
        }
        Policy.SetCapacity(newCapacity);
    }
}
}
}   // namespace ns_Scaleform_ArrayDataBase_Reserve_ExceptionInfo

// @f4 0x1420c90b0  Scaleform/kernel/sf_array.h:114
namespace ns_Scaleform_ArrayDataBase_Reserve_AS3_Multiname {
namespace Scaleform {
	typedef unsigned __int64 UPInt;

	struct AllocInfo {
		unsigned StatId;
		AllocInfo(unsigned statId = 0) : StatId(statId) {}
	};

	class MemoryHeap {
	public:
		virtual void v0();
		virtual void v1();
		virtual void v2();
		virtual void v3();
		virtual void v4();
		virtual void v5();
		virtual void v6();
		virtual void v7();
		virtual void v8();
		virtual void v9();
		virtual void v10();
		virtual void* Realloc(void* oldPtr, UPInt newSize);
		virtual void Free(void* ptr);
		virtual void v13();
		virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info);
	};
}

extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap; // Scaleform::Memory::pGlobalHeap

namespace Scaleform {
	class Memory {
	public:
		static void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo& info) { return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(thisPtr, size, &info); }
		static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
		static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
	};

	template <int Stat>
	class AllocatorBaseLH {
	public:
		static void* Alloc(const void* pheapAddr, UPInt size) { return Memory::AllocAutoHeap(pheapAddr, size, AllocInfo(Stat)); }
		static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
		static void Free(void* p) { Memory::Free(p); }
	};

	namespace GFx { namespace AS3 { struct Multiname { char data[0x30]; }; } }

	template <class T, int Stat>
	struct AllocatorLH : AllocatorBaseLH<Stat> {
		static bool IsMovable() { return true; }
	};

	struct ArrayDefaultPolicy {
		UPInt Capacity;
		UPInt GetMinCapacity() const { return 0; }
		UPInt GetGranularity() const { return 4; }
		bool NeverShrinking() const { return false; }
		UPInt GetCapacity() const { return Capacity; }
		void SetCapacity(UPInt capacity) { Capacity = capacity; }
	};

	template <class T, class Allocator, class SizePolicy>
	struct ArrayDataBase {
		T* Data;
		UPInt Size;
		SizePolicy Policy;

		void Reserve(const void* pheapAddr, UPInt newCapacity);
	};

	// src: PC_PDB_2019 0x1420c90b0
	template <>
	void ArrayDataBase<GFx::AS3::Multiname, AllocatorLH<GFx::AS3::Multiname, 2>, ArrayDefaultPolicy >::Reserve(const void* pheapAddr, UPInt newCapacity)
	{
		typedef AllocatorLH<GFx::AS3::Multiname, 2> Alloc;
		if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
			return;
		if (newCapacity < Policy.GetMinCapacity())
			newCapacity = Policy.GetMinCapacity();
		if (newCapacity == 0) {
			if (Data) {
				Alloc::Free(Data);
				Data = 0;
			}
			Policy.SetCapacity(0);
		} else {
			UPInt gran = Policy.GetGranularity();
			UPInt capacity = (newCapacity + gran - 1) / gran * gran;
			if (Data)
				Data = (GFx::AS3::Multiname*)Alloc::Realloc(Data, sizeof(GFx::AS3::Multiname) * capacity);
			else
				Data = (GFx::AS3::Multiname*)Alloc::Alloc(pheapAddr, sizeof(GFx::AS3::Multiname) * capacity);
			Policy.SetCapacity(capacity);
		}
	}
}
}   // namespace ns_Scaleform_ArrayDataBase_Reserve_AS3_Multiname

// @f4 0x1420c9150  Scaleform/kernel/sf_array.h:114
namespace ns_Scaleform_ArrayDataBase_Reserve_AS3_All {
namespace Scaleform {
typedef unsigned __int64 UPInt;

struct AllocInfo
{
    AllocInfo(unsigned statId) : StatId(statId) {}
    unsigned StatId;
};

// Only the slots this function calls are named.
class MemoryHeap
{
public:
    virtual void Virtual00();
    virtual void Virtual01();
    virtual void Virtual02();
    virtual void Virtual03();
    virtual void Virtual04();
    virtual void Virtual05();
    virtual void Virtual06();
    virtual void Virtual07();
    virtual void Virtual08();
    virtual void Virtual09();
    virtual void* Alloc(UPInt size, const AllocInfo* info);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void Virtual13();
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info);
};

}

// Scaleform::Memory::pGlobalHeap (no symbol in the shared map)
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {

struct ArrayDefaultPolicy
{
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return false; }
    UPInt GetGranularity() const { return 4; }
    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, UPInt newCapacity);

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};
}

namespace Scaleform {
template <class T, int SID>
struct AllocatorDH
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        AllocInfo info(SID);
        return ((MemoryHeap*)pheapAddr)->Alloc(size, &info);
    }
    static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};
}

namespace Scaleform {
namespace GFx {
namespace AS3 {
class WeakProxy;
}
}
}

namespace Scaleform {
namespace GFx {
struct ASStringNode;
}
}

namespace Scaleform {
namespace GFx {
namespace AS3 {
class Object;

class Class;
}
}
}

namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Instances {
class Function;
}
}
}
}

namespace Scaleform {
namespace GFx {
namespace AS3 {
struct ThunkInfo;
}
}
}

namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Instances {
class ThunkFunction;
}
}
}
}

namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Instances {
namespace fl {
class Namespace;
}
}
}
}
}

namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace InstanceTraits {
class Traits;
}
}
}
}

namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace ClassTraits {
class Traits;
}
}
}
}

namespace Scaleform {
namespace GFx {
namespace AS3 {
class Traits;

class Value
{
public:
    union Extra
    {
        Scaleform::GFx::AS3::WeakProxy* pWeakProxy;
    };

    union V1U
    {
        bool VBool;
        long VInt;
        unsigned long VUInt;
        Scaleform::GFx::ASStringNode* VStr;
        Scaleform::GFx::AS3::Object* VObj;
        Scaleform::GFx::AS3::Class* VClass;
        Scaleform::GFx::AS3::Instances::Function* VFunct;
        const Scaleform::GFx::AS3::ThunkInfo* VThunk;
        Scaleform::GFx::AS3::Instances::ThunkFunction* VThunkFunct;
        Scaleform::GFx::AS3::Instances::fl::Namespace* VNs;
        Scaleform::GFx::AS3::InstanceTraits::Traits* ITr;
        Scaleform::GFx::AS3::ClassTraits::Traits* CTr;
    };

    union V2U
    {
        Scaleform::GFx::AS3::Object* VObj;
        const Scaleform::GFx::AS3::Traits* pTraits;
    };

    struct VStruct
    {
        Scaleform::GFx::AS3::Value::V1U _1;
        Scaleform::GFx::AS3::Value::V2U _2;
    };

    union VU
    {
        double VNumber;
        Scaleform::GFx::AS3::Value::VStruct VS;
    };

    unsigned long Flags;
    Scaleform::GFx::AS3::Value::Extra Bonus;
    Scaleform::GFx::AS3::Value::VU value;
};
}
}
}

namespace Scaleform {
// src: PC_PDB_2019 0x1420c9150
template <>
void ArrayDataBase<Scaleform::GFx::AS3::Value, AllocatorDH<Scaleform::GFx::AS3::Value, 2>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity)
{
    typedef AllocatorDH<Scaleform::GFx::AS3::Value, 2> Allocator;
    if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
        return;
    if (newCapacity == 0) {
        if (Data) {
            Allocator::Free(Data);
            Data = 0;
        }
        Policy.SetCapacity(0);
    } else {
        UPInt gran = Policy.GetGranularity();
        newCapacity = (newCapacity + gran - 1) / gran * gran;
        if (Data) {
            Data = (Scaleform::GFx::AS3::Value*)Allocator::Realloc(Data, sizeof(Scaleform::GFx::AS3::Value) * newCapacity);
        } else {
            Data = (Scaleform::GFx::AS3::Value*)Allocator::Alloc(pheapAddr, sizeof(Scaleform::GFx::AS3::Value) * newCapacity);
        }
        Policy.SetCapacity(newCapacity);
    }
}
}
}   // namespace ns_Scaleform_ArrayDataBase_Reserve_AS3_All

// @f4 0x1420c91f0  Scaleform/kernel/sf_array.h:114
namespace ns_Scaleform_ArrayDataBase_Reserve_Value_AllocatorGH {
namespace Scaleform {
typedef unsigned __int64 UPInt;

struct AllocInfo
{
    AllocInfo(unsigned statId) : StatId(statId) {}
    unsigned StatId;
};

// Only the slots this function calls are named.
class MemoryHeap
{
public:
    virtual void Virtual00();
    virtual void Virtual01();
    virtual void Virtual02();
    virtual void Virtual03();
    virtual void Virtual04();
    virtual void Virtual05();
    virtual void Virtual06();
    virtual void Virtual07();
    virtual void Virtual08();
    virtual void Virtual09();
    virtual void* Alloc(UPInt size, const AllocInfo* info);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void Virtual13();
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info);
};

}

// Scaleform::Memory::pGlobalHeap (no symbol in the shared map)
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {

struct ArrayDefaultPolicy
{
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return false; }
    UPInt GetGranularity() const { return 4; }
    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, UPInt newCapacity);

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};
}

namespace Scaleform {
template <class T, int SID>
struct AllocatorGH
{
    static void* Alloc(const void*, UPInt size)
    {
        AllocInfo info(SID);
        return Scaleform_Memory_pGlobalHeap->Alloc(size, &info);
    }
    static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};
}

namespace Scaleform {
namespace GFx {
namespace AS3 {
class WeakProxy;
}
}
}

namespace Scaleform {
namespace GFx {
struct ASStringNode;
}
}

namespace Scaleform {
namespace GFx {
namespace AS3 {
class Object;

class Class;
}
}
}

namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Instances {
class Function;
}
}
}
}

namespace Scaleform {
namespace GFx {
namespace AS3 {
struct ThunkInfo;
}
}
}

namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Instances {
class ThunkFunction;
}
}
}
}

namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Instances {
namespace fl {
class Namespace;
}
}
}
}
}

namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace InstanceTraits {
class Traits;
}
}
}
}

namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace ClassTraits {
class Traits;
}
}
}
}

namespace Scaleform {
namespace GFx {
namespace AS3 {
class Traits;

class Value
{
public:
    union Extra
    {
        Scaleform::GFx::AS3::WeakProxy* pWeakProxy;
    };

    union V1U
    {
        bool VBool;
        long VInt;
        unsigned long VUInt;
        Scaleform::GFx::ASStringNode* VStr;
        Scaleform::GFx::AS3::Object* VObj;
        Scaleform::GFx::AS3::Class* VClass;
        Scaleform::GFx::AS3::Instances::Function* VFunct;
        const Scaleform::GFx::AS3::ThunkInfo* VThunk;
        Scaleform::GFx::AS3::Instances::ThunkFunction* VThunkFunct;
        Scaleform::GFx::AS3::Instances::fl::Namespace* VNs;
        Scaleform::GFx::AS3::InstanceTraits::Traits* ITr;
        Scaleform::GFx::AS3::ClassTraits::Traits* CTr;
    };

    union V2U
    {
        Scaleform::GFx::AS3::Object* VObj;
        const Scaleform::GFx::AS3::Traits* pTraits;
    };

    struct VStruct
    {
        Scaleform::GFx::AS3::Value::V1U _1;
        Scaleform::GFx::AS3::Value::V2U _2;
    };

    union VU
    {
        double VNumber;
        Scaleform::GFx::AS3::Value::VStruct VS;
    };

    unsigned long Flags;
    Scaleform::GFx::AS3::Value::Extra Bonus;
    Scaleform::GFx::AS3::Value::VU value;
};
}
}
}

namespace Scaleform {
// src: PC_PDB_2019 0x1420c91f0
template <>
void ArrayDataBase<Scaleform::GFx::AS3::Value, AllocatorGH<Scaleform::GFx::AS3::Value, 2>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity)
{
    typedef AllocatorGH<Scaleform::GFx::AS3::Value, 2> Allocator;
    if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
        return;
    if (newCapacity == 0) {
        if (Data) {
            Allocator::Free(Data);
            Data = 0;
        }
        Policy.SetCapacity(0);
    } else {
        UPInt gran = Policy.GetGranularity();
        newCapacity = (newCapacity + gran - 1) / gran * gran;
        if (Data) {
            Data = (Scaleform::GFx::AS3::Value*)Allocator::Realloc(Data, sizeof(Scaleform::GFx::AS3::Value) * newCapacity);
        } else {
            Data = (Scaleform::GFx::AS3::Value*)Allocator::Alloc(pheapAddr, sizeof(Scaleform::GFx::AS3::Value) * newCapacity);
        }
        Policy.SetCapacity(newCapacity);
    }
}
}
}   // namespace ns_Scaleform_ArrayDataBase_Reserve_Value_AllocatorGH

// @f4 0x1420c9290  Scaleform/kernel/sf_array.h:114
namespace ns_Scaleform_ArrayDataBase_Reserve_AS3_Value {
namespace Scaleform {
typedef unsigned __int64 UPInt;

struct AllocInfo
{
    AllocInfo(unsigned statId) : StatId(statId) {}
    unsigned StatId;
};

// Only the slots this function calls are named.
class MemoryHeap
{
public:
    virtual void Virtual00();
    virtual void Virtual01();
    virtual void Virtual02();
    virtual void Virtual03();
    virtual void Virtual04();
    virtual void Virtual05();
    virtual void Virtual06();
    virtual void Virtual07();
    virtual void Virtual08();
    virtual void Virtual09();
    virtual void* Alloc(UPInt size, const AllocInfo* info);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void Virtual13();
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info);
};

}

// Scaleform::Memory::pGlobalHeap (no symbol in the shared map)
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {

struct ArrayDefaultPolicy
{
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return false; }
    UPInt GetGranularity() const { return 4; }
    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, UPInt newCapacity);

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};
}

namespace Scaleform {
template <class T, int SID>
struct AllocatorLH
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        AllocInfo info(SID);
        return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(pheapAddr, size, &info);
    }
    static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};
}

namespace Scaleform {
namespace GFx {
namespace AS3 {
class WeakProxy;
}
}
}

namespace Scaleform {
namespace GFx {
struct ASStringNode;
}
}

namespace Scaleform {
namespace GFx {
namespace AS3 {
class Object;

class Class;
}
}
}

namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Instances {
class Function;
}
}
}
}

namespace Scaleform {
namespace GFx {
namespace AS3 {
struct ThunkInfo;
}
}
}

namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Instances {
class ThunkFunction;
}
}
}
}

namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Instances {
namespace fl {
class Namespace;
}
}
}
}
}

namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace InstanceTraits {
class Traits;
}
}
}
}

namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace ClassTraits {
class Traits;
}
}
}
}

namespace Scaleform {
namespace GFx {
namespace AS3 {
class Traits;

class Value
{
public:
    union Extra
    {
        Scaleform::GFx::AS3::WeakProxy* pWeakProxy;
    };

    union V1U
    {
        bool VBool;
        long VInt;
        unsigned long VUInt;
        Scaleform::GFx::ASStringNode* VStr;
        Scaleform::GFx::AS3::Object* VObj;
        Scaleform::GFx::AS3::Class* VClass;
        Scaleform::GFx::AS3::Instances::Function* VFunct;
        const Scaleform::GFx::AS3::ThunkInfo* VThunk;
        Scaleform::GFx::AS3::Instances::ThunkFunction* VThunkFunct;
        Scaleform::GFx::AS3::Instances::fl::Namespace* VNs;
        Scaleform::GFx::AS3::InstanceTraits::Traits* ITr;
        Scaleform::GFx::AS3::ClassTraits::Traits* CTr;
    };

    union V2U
    {
        Scaleform::GFx::AS3::Object* VObj;
        const Scaleform::GFx::AS3::Traits* pTraits;
    };

    struct VStruct
    {
        Scaleform::GFx::AS3::Value::V1U _1;
        Scaleform::GFx::AS3::Value::V2U _2;
    };

    union VU
    {
        double VNumber;
        Scaleform::GFx::AS3::Value::VStruct VS;
    };

    unsigned long Flags;
    Scaleform::GFx::AS3::Value::Extra Bonus;
    Scaleform::GFx::AS3::Value::VU value;
};
}
}
}

namespace Scaleform {
// src: PC_PDB_2019 0x1420c9290
template <>
void ArrayDataBase<Scaleform::GFx::AS3::Value, AllocatorLH<Scaleform::GFx::AS3::Value, 2>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity)
{
    typedef AllocatorLH<Scaleform::GFx::AS3::Value, 2> Allocator;
    if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
        return;
    if (newCapacity == 0) {
        if (Data) {
            Allocator::Free(Data);
            Data = 0;
        }
        Policy.SetCapacity(0);
    } else {
        UPInt gran = Policy.GetGranularity();
        newCapacity = (newCapacity + gran - 1) / gran * gran;
        if (Data) {
            Data = (Scaleform::GFx::AS3::Value*)Allocator::Realloc(Data, sizeof(Scaleform::GFx::AS3::Value) * newCapacity);
        } else {
            Data = (Scaleform::GFx::AS3::Value*)Allocator::Alloc(pheapAddr, sizeof(Scaleform::GFx::AS3::Value) * newCapacity);
        }
        Policy.SetCapacity(newCapacity);
    }
}
}
}   // namespace ns_Scaleform_ArrayDataBase_Reserve_AS3_Value

// @f4 0x1420c9330  Scaleform/kernel/sf_array.h:114
namespace ns_Scaleform_ArrayDataBase_Reserve_Value_331 {
namespace Scaleform {
typedef unsigned __int64 UPInt;

struct AllocInfo
{
    AllocInfo(unsigned statId) : StatId(statId) {}
    unsigned StatId;
};

// Only the slots this function calls are named.
class MemoryHeap
{
public:
    virtual void Virtual00();
    virtual void Virtual01();
    virtual void Virtual02();
    virtual void Virtual03();
    virtual void Virtual04();
    virtual void Virtual05();
    virtual void Virtual06();
    virtual void Virtual07();
    virtual void Virtual08();
    virtual void Virtual09();
    virtual void* Alloc(UPInt size, const AllocInfo* info);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void Virtual13();
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info);
};

}

// Scaleform::Memory::pGlobalHeap (no symbol in the shared map)
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {

struct ArrayDefaultPolicy
{
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return false; }
    UPInt GetGranularity() const { return 4; }
    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, UPInt newCapacity);

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};
}

namespace Scaleform {
template <class T, int SID>
struct AllocatorLH
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        AllocInfo info(SID);
        return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(pheapAddr, size, &info);
    }
    static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};
}

namespace Scaleform {
namespace GFx {
namespace AS3 {
class WeakProxy;
}
}
}

namespace Scaleform {
namespace GFx {
struct ASStringNode;
}
}

namespace Scaleform {
namespace GFx {
namespace AS3 {
class Object;

class Class;
}
}
}

namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Instances {
class Function;
}
}
}
}

namespace Scaleform {
namespace GFx {
namespace AS3 {
struct ThunkInfo;
}
}
}

namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Instances {
class ThunkFunction;
}
}
}
}

namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Instances {
namespace fl {
class Namespace;
}
}
}
}
}

namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace InstanceTraits {
class Traits;
}
}
}
}

namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace ClassTraits {
class Traits;
}
}
}
}

namespace Scaleform {
namespace GFx {
namespace AS3 {
class Traits;

class Value
{
public:
    union Extra
    {
        Scaleform::GFx::AS3::WeakProxy* pWeakProxy;
    };

    union V1U
    {
        bool VBool;
        long VInt;
        unsigned long VUInt;
        Scaleform::GFx::ASStringNode* VStr;
        Scaleform::GFx::AS3::Object* VObj;
        Scaleform::GFx::AS3::Class* VClass;
        Scaleform::GFx::AS3::Instances::Function* VFunct;
        const Scaleform::GFx::AS3::ThunkInfo* VThunk;
        Scaleform::GFx::AS3::Instances::ThunkFunction* VThunkFunct;
        Scaleform::GFx::AS3::Instances::fl::Namespace* VNs;
        Scaleform::GFx::AS3::InstanceTraits::Traits* ITr;
        Scaleform::GFx::AS3::ClassTraits::Traits* CTr;
    };

    union V2U
    {
        Scaleform::GFx::AS3::Object* VObj;
        const Scaleform::GFx::AS3::Traits* pTraits;
    };

    struct VStruct
    {
        Scaleform::GFx::AS3::Value::V1U _1;
        Scaleform::GFx::AS3::Value::V2U _2;
    };

    union VU
    {
        double VNumber;
        Scaleform::GFx::AS3::Value::VStruct VS;
    };

    unsigned long Flags;
    Scaleform::GFx::AS3::Value::Extra Bonus;
    Scaleform::GFx::AS3::Value::VU value;
};
}
}
}

namespace Scaleform {
// src: PC_PDB_2019 0x1420c9330
template <>
void ArrayDataBase<Scaleform::GFx::AS3::Value, AllocatorLH<Scaleform::GFx::AS3::Value, 331>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity)
{
    typedef AllocatorLH<Scaleform::GFx::AS3::Value, 331> Allocator;
    if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
        return;
    if (newCapacity == 0) {
        if (Data) {
            Allocator::Free(Data);
            Data = 0;
        }
        Policy.SetCapacity(0);
    } else {
        UPInt gran = Policy.GetGranularity();
        newCapacity = (newCapacity + gran - 1) / gran * gran;
        if (Data) {
            Data = (Scaleform::GFx::AS3::Value*)Allocator::Realloc(Data, sizeof(Scaleform::GFx::AS3::Value) * newCapacity);
        } else {
            Data = (Scaleform::GFx::AS3::Value*)Allocator::Alloc(pheapAddr, sizeof(Scaleform::GFx::AS3::Value) * newCapacity);
        }
        Policy.SetCapacity(newCapacity);
    }
}
}
}   // namespace ns_Scaleform_ArrayDataBase_Reserve_Value_331

// @f4 0x1420c96a0  Scaleform/gfx/as3/as3_valuestack.cpp:274
namespace ns_Scaleform_GFx_AS3_ValueRegisterFile_Reserve {
// src: PC_PDB_2019 0x1420c96a0 (function name, class names)
// src: PDB 1.10.155 (members, helper names, layouts, base classes, enum values)
namespace Scaleform
{
    // src: PDB 1.10.155 (Construct, a header template with out-of-line copies at 0x142051ae0 and 0x142051b00)
    template <class T>
    inline T* Construct(void* p)
    {
        return ::new (p) T();
    }

    namespace GFx
    {
        namespace AS3
        {
            class WeakProxy;

            // src: PDB 1.10.155 (members, Extra, KindType's kUndefined, default constructors)
            class Value
            {
            public:
                enum KindType
                {
                    kUndefined = 0
                };

                union Extra
                {
                    Extra() : pWeakProxy(0) {}

                    WeakProxy* pWeakProxy;
                };

                Value() : Flags(kUndefined) {}

                unsigned long Flags;
                Extra Bonus;
                uint8_t unknown010[0x10];
            };

            // src: PDB 1.10.155 (members)
            class VRFBase
            {
            public:
                unsigned short ReservedNum;
                Value* pRF;
            };

            // src: PDB 1.10.155 (base, members, Page and its members, PushSize, GetSize, NewPage, Reserve)
            class ValueRegisterFile : public VRFBase
            {
            public:
                struct Page
                {
                    // the saved sizes are kept as a stack of words after the page's values
                    void PushSize(unsigned short size)
                    {
                        reinterpret_cast<unsigned short*>(Values + PageSize)[CurrPos++] = size;
                    }

                    unsigned short CurrPos;
                    unsigned short PageSize;
                    unsigned short ReservedNum;
                    Value* pCurrent;
                    Page* pNext;
                    Page* pPrev;
                    Value Values[1];
                };

                void Reserve(unsigned short n);
                unsigned short GetSize() const
                {
                    return static_cast<unsigned short>(ReservedNum - (pRF - pCurrentPage->Values));
                }

            private:
                Page* NewPage(unsigned short pageSize);

                unsigned short MaxReservedPageSize;
                unsigned short MaxAllocatedPageSize;
                Page* pCurrentPage;
                Page* pReserved;
            };

            void ValueRegisterFile::Reserve(unsigned short n)
            {
                unsigned short previousSize = 0;

                if (ReservedNum + n <= pCurrentPage->PageSize)
                {
                    // room left in this page: move the window forward
                    previousSize = GetSize();
                    pRF = pCurrentPage->Values + ReservedNum;
                    ReservedNum += n;
                }
                else
                {
                    // start a new page after the current one, saving the current state in it
                    Page* page = NewPage(n);
                    page->pNext = 0;
                    page->pPrev = pCurrentPage;
                    pCurrentPage->pNext = page;
                    pCurrentPage->ReservedNum = ReservedNum;
                    pCurrentPage->pCurrent = pRF;
                    pCurrentPage = page;
                    pRF = pCurrentPage->Values;
                    ReservedNum = n;
                }

                pCurrentPage->PushSize(previousSize);

                // the reserved registers start out undefined
                for (unsigned int i = 0; i < n; ++i)
                {
                    Construct<Value>(pRF + i);
                }
            }
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ValueRegisterFile_Reserve

// @f4 0x1420c97b0  Scaleform/gfx/as3/as3_valuestack.cpp:80
namespace ns_Scaleform_GFx_AS3_ValueStack_Reserve {
namespace Scaleform { namespace GFx { namespace AS3 {

class Value {
    unsigned long Flags;
    struct Extra { void* pWeakProxy; } Bonus;
    struct VU { uintptr_t first, second; } value;
};

class VSBase {
protected:
    Value* pCurrent;
    Value* pStack;
};

class ValueStack : public VSBase {
    struct Page {
        unsigned short ReservationNum, PageSize;
        Value* pFirst;
        Value* pCurrent;
        Page* pNext;
        Page* pPrev;
        Value Values[1];

        const Value* GetEnd() const { return Values + PageSize; }
    };
    Page* pCurrentPage;
    Page* pReserved;
    Page* NewPage(unsigned short n);
public:
    void Reserve(unsigned short n);
};

// src: PC_PDB_2019 0x1420c97b0
void ValueStack::Reserve(unsigned short n) {
    if (pCurrent + n < pCurrentPage->GetEnd()) {
        pStack = pCurrent + 1;
    } else {
        Page* page = NewPage(n);
        page->pNext = 0;
        page->pPrev = pCurrentPage;
        pCurrentPage->pNext = page;
        pCurrentPage->pCurrent = pCurrent;
        pCurrentPage = page;
        pStack = pCurrentPage->Values;
        pCurrent = pStack - 1;
    }
    // Q14: Count the reservation once, after selecting its page.
    ++pCurrentPage->ReservationNum;
}
}}}
}   // namespace ns_Scaleform_GFx_AS3_ValueStack_Reserve

// @f4 0x1420c9840  Scaleform/kernel/sf_autoptr.h:74
namespace ns_Scaleform_AutoPtr_Reset_Accelerometer {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern int64_t * Scaleform_Memory_pGlobalHeap;

void Scaleform_AutoPtr_Reset_Accelerometer(int64_t *self,uint64_t *p,char owner)
{
  uint64_t *value1;

  value1 = (uint64_t *)*self;
  if (value1 != p) {
    if ((value1 != (uint64_t *)0x0) && ((char)self[1] != '\0')) {
      *(uint8_t *)(self + 1) = 0;
      ((Callback2V)(*(uint64_t *)(*Scaleform_Memory_pGlobalHeap + 0x60)))((uint64_t)(Scaleform_Memory_pGlobalHeap), (uint64_t)(*value1));
      ((Callback2V)(*(uint64_t *)(*Scaleform_Memory_pGlobalHeap + 0x60)))((uint64_t)(Scaleform_Memory_pGlobalHeap), (uint64_t)(value1));
    }
    *self = (int64_t)p;
  }
  if ((p == (uint64_t *)0x0) || (owner == '\0')) {
    *(uint8_t *)(self + 1) = 0;
  }
  else {
    *(uint8_t *)(self + 1) = 1;
  }
  return;
}
}   // namespace ns_Scaleform_AutoPtr_Reset_Accelerometer

// @f4 0x1420c98d0  Scaleform/kernel/sf_autoptr.h:74
namespace ns_Scaleform_AutoPtr_Reset_fl_external {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern int64_t * Scaleform_Memory_pGlobalHeap;

void Scaleform_AutoPtr_Reset_fl_external(int64_t *self,uint64_t *p,char owner)
{
  uint64_t *value1;

  value1 = (uint64_t *)*self;
  if (value1 != p) {
    if ((value1 != (uint64_t *)0x0) && ((char)self[1] != '\0')) {
      *(uint8_t *)(self + 1) = 0;
      ((Callback2V)(*(uint64_t *)(*Scaleform_Memory_pGlobalHeap + 0x60)))((uint64_t)(Scaleform_Memory_pGlobalHeap), (uint64_t)(*value1));
      ((Callback2V)(*(uint64_t *)(*Scaleform_Memory_pGlobalHeap + 0x60)))((uint64_t)(Scaleform_Memory_pGlobalHeap), (uint64_t)(value1));
    }
    *self = (int64_t)p;
  }
  if ((p == (uint64_t *)0x0) || (owner == '\0')) {
    *(uint8_t *)(self + 1) = 0;
  }
  else {
    *(uint8_t *)(self + 1) = 1;
  }
  return;
}
}   // namespace ns_Scaleform_AutoPtr_Reset_fl_external

// @f4 0x1420c9960  Scaleform/kernel/sf_autoptr.h:74
namespace ns_Scaleform_AutoPtr_Reset_Geolocation {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern int64_t * Scaleform_Memory_pGlobalHeap;

void Scaleform_AutoPtr_Reset_Geolocation(int64_t *self,uint64_t *p,char owner)
{
  uint64_t *value1;

  value1 = (uint64_t *)*self;
  if (value1 != p) {
    if ((value1 != (uint64_t *)0x0) && ((char)self[1] != '\0')) {
      *(uint8_t *)(self + 1) = 0;
      ((Callback2V)(*(uint64_t *)(*Scaleform_Memory_pGlobalHeap + 0x60)))((uint64_t)(Scaleform_Memory_pGlobalHeap), (uint64_t)(*value1));
      ((Callback2V)(*(uint64_t *)(*Scaleform_Memory_pGlobalHeap + 0x60)))((uint64_t)(Scaleform_Memory_pGlobalHeap), (uint64_t)(value1));
    }
    *self = (int64_t)p;
  }
  if ((p == (uint64_t *)0x0) || (owner == '\0')) {
    *(uint8_t *)(self + 1) = 0;
  }
  else {
    *(uint8_t *)(self + 1) = 1;
  }
  return;
}
}   // namespace ns_Scaleform_AutoPtr_Reset_Geolocation

// @f4 0x1420c99f0  Scaleform/kernel/sf_autoptr.h:74
namespace ns_Scaleform_AutoPtr_Reset_WeakPtr {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern int64_t * Scaleform_Memory_pGlobalHeap;
extern void Scaleform_ArrayDataBase_dtor_DisplayObject(uint64_t);

void Scaleform_AutoPtr_Reset_WeakPtr(int64_t *self,int64_t p,char owner)
{
  int64_t value1;

  value1 = *self;
  if (value1 != p) {
    if ((value1 != 0) && ((char)self[1] != '\0')) {
      *(uint8_t *)(self + 1) = 0;
      Scaleform_ArrayDataBase_dtor_DisplayObject((uint64_t)(value1));
      ((Callback2V)(*(uint64_t *)(*Scaleform_Memory_pGlobalHeap + 0x60)))((uint64_t)(Scaleform_Memory_pGlobalHeap), (uint64_t)(value1));
    }
    *self = p;
  }
  if ((p == 0) || (owner == '\0')) {
    *(uint8_t *)(self + 1) = 0;
  }
  else {
    *(uint8_t *)(self + 1) = 1;
  }
  return;
}
}   // namespace ns_Scaleform_AutoPtr_Reset_WeakPtr

// @f4 0x1420c9a70  Scaleform/kernel/sf_autoptr.h:74
namespace ns_Scaleform_AutoPtr_Reset_ArrayPOD {
struct Object;
struct Object2;
struct MemoryHeap;

struct Object
{
    Object2* m0; // +0x0
    unsigned char m8; // +0x8
};

struct Object2
{
    void* m0; // +0x0
};

struct MemoryHeap
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

void Scaleform_AutoPtr_Reset_ArrayPOD(Object* apArg1, void* p, unsigned char owner)
{
    void* value3 = apArg1->m0;
    if (apArg1->m0 != p)
    {
        void* value2 = apArg1->m0;
        if (apArg1->m0 != 0 && apArg1->m8 != 0)
        {
            Object2* value = apArg1->m0;
            apArg1->m8 = 0;
            if (value->m0 != 0)
            {
                Scaleform_Memory_pGlobalHeap->vf12(value->m0);
            }
            Scaleform_Memory_pGlobalHeap->vf12(value);
            value2 = value;
        }
        apArg1->m0 = (Object2*)p;
        value3 = value2;
    }
    if (p != 0 && owner != 0)
    {
        apArg1->m8 = 1;
    }
    else
    {
        apArg1->m8 = 0;
    }
}
}   // namespace ns_Scaleform_AutoPtr_Reset_ArrayPOD

// @f4 0x1420c9b00  Scaleform/kernel/sf_autoptr.h:74
namespace ns_Scaleform_AutoPtr_Scaleform_GFx_AS3_ASVM_Reset {
struct Object;
struct ASVM;

struct Object
{
    ASVM* m0; // +0x0
    unsigned char m8; // +0x8
};

struct ASVM
{
    virtual void vf0(int, unsigned char);
};


void Scaleform_AutoPtr_Scaleform_GFx_AS3_ASVM_Reset(Object* apArg1, void* p, unsigned char owner)
{
    if (apArg1->m0 != p)
    {
        if (apArg1->m0 != 0)
        {
            if (apArg1->m8 != 0)
            {
                ASVM* value = apArg1->m0;
                apArg1->m8 = 0;
                value->vf0(1, owner);
            }
        }
        apArg1->m0 = (ASVM*)p;
    }
    if (p != 0)
    {
        if (owner != 0)
        {
            apArg1->m8 = 1;
            return;
        }
    }
    apArg1->m8 = 0;
}
}   // namespace ns_Scaleform_AutoPtr_Scaleform_GFx_AS3_ASVM_Reset

// @f4 0x1420c9b70  Scaleform/kernel/sf_autoptr.h:74
namespace ns_Scaleform_AutoPtr_Scaleform_GFx_AS3_Abc_Reader_Reset {
struct Object;
struct MemoryHeap;

struct Object
{
    void* m0; // +0x0
    unsigned char m8; // +0x8
};

struct MemoryHeap
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*, unsigned char);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

void Scaleform_AutoPtr_Scaleform_GFx_AS3_Abc_Reader_Reset(Object* apArg1, void* p, unsigned char owner)
{
    if (apArg1->m0 != p)
    {
        if (apArg1->m0 != 0)
        {
            if (apArg1->m8 != 0)
            {
                void* value = apArg1->m0;
                apArg1->m8 = 0;
                Scaleform_Memory_pGlobalHeap->vf12(value, owner);
            }
        }
        apArg1->m0 = p;
    }
    if (p != 0)
    {
        if (owner != 0)
        {
            apArg1->m8 = 1;
            return;
        }
    }
    apArg1->m8 = 0;
}
}   // namespace ns_Scaleform_AutoPtr_Scaleform_GFx_AS3_Abc_Reader_Reset

// @f4 0x1420c9bf0  Scaleform/kernel/sf_autoptr.h:74
namespace ns_Scaleform_AutoPtr_Scaleform_GFx_AS3_VTable_Reset {
struct Object;
struct Object2;
struct MemoryHeap;

struct Object
{
    Object2* m0; // +0x0
    unsigned char m8; // +0x8
};

struct Object2
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
    void* m10; // +0x10
};

struct MemoryHeap
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_ConstructorMov_Scaleform_GFx_AS3_Value_DestructArray(void*, void*, unsigned char);

void Scaleform_AutoPtr_Scaleform_GFx_AS3_VTable_Reset(Object* apArg1, void* p, unsigned char owner)
{
    void* value3 = apArg1->m0;
    if (apArg1->m0 != p)
    {
        void* value2 = apArg1->m0;
        if (apArg1->m0 != 0 && apArg1->m8 != 0)
        {
            Object2* value = apArg1->m0;
            apArg1->m8 = 0;
            Scaleform_ConstructorMov_Scaleform_GFx_AS3_Value_DestructArray(value->m8, value->m10, owner);
            Scaleform_Memory_pGlobalHeap->vf12(value->m8);
            Scaleform_Memory_pGlobalHeap->vf12(value);
            value2 = value;
        }
        apArg1->m0 = (Object2*)p;
        value3 = value2;
    }
    if (p != 0 && owner != 0)
    {
        apArg1->m8 = 1;
    }
    else
    {
        apArg1->m8 = 0;
    }
}
}   // namespace ns_Scaleform_AutoPtr_Scaleform_GFx_AS3_VTable_Reset

// @f4 0x1420c9c90  Scaleform/gfx/as3/as3_movieroot.cpp:4551
typedef void (*Callback2V)(uint64_t, uint64_t);
extern void Scaleform_GFx_AS3_MemoryContextImpl_HeapLimit_Collect(void);

void Scaleform_GFx_AS3_MemoryContextImpl_HeapLimit_Reset(int64_t self,int64_t *heap)
{
  Scaleform_GFx_AS3_MemoryContextImpl_HeapLimit_Collect();
  ((Callback2V)(*(uint64_t *)(*heap + 0x30)))((uint64_t)(heap), (uint64_t)(0x20000));
  *(int64_t *)(self + 0x28) = heap[0xc];
  return;
}

// @f4 0x1420c9d20  Scaleform/kernel/sf_array.h:458
namespace ns_Scaleform_ArrayBase_Resize_Button {
void Scaleform_ArrayDataBase_ResizeNoConstruct_Button(void* array, void* owner, uint64_t newSize);

struct CharToRec {
    void* unk00;
    void* unk08;
};

struct ArrayOwner {
    CharToRec* items;
    uint64_t size;
};

void Scaleform_ArrayBase_Resize_Button(ArrayOwner* owner, uint64_t newSize)
{
    uint64_t oldSize = owner->size;
    Scaleform_ArrayDataBase_ResizeNoConstruct_Button(owner, owner, newSize);

    if (newSize > oldSize) {
        CharToRec* item = &owner->items[oldSize];
        uint64_t remaining = newSize - oldSize;
        while (remaining != 0) {
            if (item != 0)
                item->unk00 = 0;
            ++item;
            --remaining;
        }
    }
}
}   // namespace ns_Scaleform_ArrayBase_Resize_Button

// @f4 0x1420c9da0  Scaleform/kernel/sf_array.h:458
namespace ns_Scaleform_ArrayBase_Resize_ASStringNode_340 {
struct Object
{
    void** elements;
    uint64_t count;
};

void Scaleform_ArrayDataBase_ResizeNoConstruct_ASStringNode_340(Object* object, Object* other, uint64_t count);

void Scaleform_ArrayBase_Resize_ASStringNode(Object* object, uint64_t newSize)
{
    uint64_t oldCount = object->count;
    Scaleform_ArrayDataBase_ResizeNoConstruct_ASStringNode_340(object, object, newSize);
    if (newSize > oldCount)
    {
        void** element = object->elements + oldCount;
        uint64_t remaining = newSize - oldCount;
        for (; remaining != 0; --remaining)
        {
            if (element)
                *element = nullptr;
            ++element;
        }
    }
}
}   // namespace ns_Scaleform_ArrayBase_Resize_ASStringNode_340

// @f4 0x1420c9e00  Scaleform/kernel/sf_array.h:458
namespace ns_Scaleform_ArrayBase_Resize_NamespaceSet {
struct Object
{
    void** elements;
    uint64_t count;
};

void Scaleform_ArrayDataBase_ResizeNoConstruct_NamespaceSet(Object* object, Object* other, uint64_t count);

void Scaleform_ArrayBase_Resize_NamespaceSet(Object* object, uint64_t newSize)
{
    uint64_t oldCount = object->count;
    Scaleform_ArrayDataBase_ResizeNoConstruct_NamespaceSet(object, object, newSize);
    if (newSize > oldCount)
    {
        void** element = object->elements + oldCount;
        uint64_t remaining = newSize - oldCount;
        for (; remaining != 0; --remaining)
        {
            if (element)
                *element = nullptr;
            ++element;
        }
    }
}
}   // namespace ns_Scaleform_ArrayBase_Resize_NamespaceSet

// @f4 0x1420c9e70  Scaleform/kernel/sf_array.h:458
namespace ns_Scaleform_ArrayBase_Resize_ArrayDataCC {
struct RefCounted
{
    uint8_t unk00[0x18];
    long refCount;
};

struct Object
{
    RefCounted** data;
    uint64_t size;
    uint64_t unk10;
    RefCounted* fill;
};

void Scaleform_ArrayDataBase_ResizeNoConstruct_ASString_323(Object* array, Object* source, uint64_t count);

void Scaleform_ArrayBase_Resize_ArrayDataCC(Object* array, uint64_t newSize)
{
    uint64_t oldSize = array->size;
    Scaleform_ArrayDataBase_ResizeNoConstruct_ASString_323(array, array, newSize);

    if (newSize > oldSize)
    {
        RefCounted** slot = array->data + oldSize;
        uint64_t remaining = newSize - oldSize;
        while (remaining != 0)
        {
            if (slot != 0)
            {
                RefCounted* fill = array->fill;
                *slot = fill;
                ++fill->refCount;
            }
            ++slot;
            --remaining;
        }
    }
}
}   // namespace ns_Scaleform_ArrayBase_Resize_ArrayDataCC

// @f4 0x1420c9ed0  Scaleform/kernel/sf_array.h:458
namespace ns_Scaleform_ArrayBase_Resize_Value {
namespace Scaleform
{
    namespace GFx
    {
        namespace AS3
        {
            class Value;
        }
    }

    template<class T, unsigned int N>
    class AllocatorDH;

    class ArrayDefaultPolicy;

    template<class T, class A, class P>
    class ArrayDataBase
    {
    public:
        void ResizeNoConstruct(const void* heap, unsigned __int64 newSize);
    };

    template<class T, class A, class P>
    class ArrayDataDH : public ArrayDataBase<T, A, P>
    {
    public:
        uint8_t pad18[0x18];
        const void* pHeap;
    };

    template<class D>
    class ArrayBase
    {
    public:
        D Data;
        void Resize(unsigned __int64 newSize);
    };
}

void Scaleform_ArrayDataBase_ResizeNoConstruct_Value_AllocatorDH(void* obj, const void* heap, unsigned __int64 newSize);

// src: PC_PDB_2019 0x1420c9ed0
void Scaleform::ArrayBase<Scaleform::ArrayDataDH<Scaleform::GFx::AS3::Value, Scaleform::AllocatorDH<Scaleform::GFx::AS3::Value, 2>, Scaleform::ArrayDefaultPolicy> >::Resize(unsigned __int64 newSize)
{
    unsigned __int64 oldSize = *(unsigned __int64*)((uint8_t*)this + 8);
    Scaleform_ArrayDataBase_ResizeNoConstruct_Value_AllocatorDH(this, Data.pHeap, newSize);
    if (newSize > oldSize)
    {
        uint8_t* dest = *(uint8_t**)this + (oldSize << 5);
        unsigned __int64 count = newSize - oldSize;
        if (count != 0)
        {
            do
            {
                if (dest != nullptr)
                {
                    *(uint32_t*)dest = 0;
                    *(uint64_t*)(dest + 8) = 0;
                }
                dest += 0x20;
                --count;
            } while (count != 0);
        }
    }
}
}   // namespace ns_Scaleform_ArrayBase_Resize_Value

// @f4 0x1420c9f50  Scaleform/kernel/sf_array.h:234
namespace ns_Scaleform_ArrayData_Resize_AllocatorGH_POD {
// src: PC_PDB_2019 0x1420c9f50

namespace Scaleform {
template <typename T, int SID>
struct AllocatorGH_POD {};

struct ArrayDefaultPolicy {};

template <typename T, typename Allocator, typename SizePolicy>
struct ArrayDataBase {
    T* Data;
    uint64_t Size;
    uint64_t Capacity;

    void Reserve(const void* pheapAddr, uint64_t newCapacity);
};

template <typename T, typename Allocator, typename SizePolicy>
struct ArrayData : public ArrayDataBase<T, Allocator, SizePolicy> {
    void Resize(uint64_t newSize);
};
} // namespace Scaleform

void target(Scaleform::ArrayData<uint8_t, Scaleform::AllocatorGH_POD<uint8_t, 2>, Scaleform::ArrayDefaultPolicy>* self, uint64_t newSize) {
    if (newSize < self->Size) {
        if (newSize < (self->Capacity >> 1)) {
            self->Reserve(self, newSize);
            self->Size = newSize;
            return;
        }
    } else if (newSize > self->Capacity) {
        self->Reserve(self, newSize + (newSize >> 2));
        self->Size = newSize;
        return;
    }
    self->Size = newSize;
}
}   // namespace ns_Scaleform_ArrayData_Resize_AllocatorGH_POD

// @f4 0x1420ca050  Scaleform/kernel/sf_array.h:234
namespace ns_Scaleform_ArrayData_Resize_Accelerometer {
namespace Scaleform
{
    typedef size_t UPInt;

    class MemoryHeap;

    namespace GFx { namespace AS3 { namespace Instances { namespace fl_sensors { class Accelerometer; } } } }

    template<class T, int SID>
    struct AllocatorLH
    {
        static void Construct(void* p, const T& source)
        {
            ::new (p) T(source);
        }

        static void ConstructArray(void* p, UPInt count)
        {
            T* pdata = static_cast<T*>(p);
            for (UPInt i = 0; i < count; ++i)
                ::new (pdata + i) T;
        }
    };

    struct ArrayDefaultPolicy
    {
        UPInt Capacity;

        UPInt GetCapacity() const { return Capacity; }
    };

    template<class T, class Allocator, class SizePolicy>
    struct ArrayDataBase
    {
        void Reserve(const void* pheapAddr, UPInt newCapacity);

        void ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
        {
            UPInt oldSize = Size;
            if (newSize < oldSize)
            {
                if (newSize < (Policy.GetCapacity() >> 1))
                {
                    Reserve(pheapAddr, newSize);
                }
            }
            else if (newSize > Policy.GetCapacity())
            {
                Reserve(pheapAddr, newSize + (newSize >> 2));
            }
            Size = newSize;
        }

        T*         Data;
        UPInt      Size;
        SizePolicy Policy;
    };

    template<class T, class Allocator, class SizePolicy>
    struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy>
    {
        typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;

        // src: PC_PDB_2019 0x1420ca050
        void Resize(UPInt newSize)
        {
            UPInt oldSize = this->Size;
            BaseType::ResizeNoConstruct(this, newSize);
            if (newSize > oldSize)
                Allocator::ConstructArray(this->Data + oldSize, newSize - oldSize);
        }
    };

    template void ArrayData<GFx::AS3::Instances::fl_sensors::Accelerometer*, AllocatorLH<GFx::AS3::Instances::fl_sensors::Accelerometer*, 2>, ArrayDefaultPolicy>::Resize(UPInt newSize);
}
}   // namespace ns_Scaleform_ArrayData_Resize_Accelerometer

// @f4 0x1420ca0d0  Scaleform/kernel/sf_array.h:234
namespace ns_Scaleform_ArrayData_Resize_fl_external {
namespace Scaleform
{
    typedef size_t UPInt;

    class MemoryHeap;

    namespace GFx { namespace AS3 { namespace Instances { namespace fl_external { class ExtensionContext; } } } }

    template<class T, int SID>
    struct AllocatorLH
    {
        static void Construct(void* p, const T& source)
        {
            ::new (p) T(source);
        }

        static void ConstructArray(void* p, UPInt count)
        {
            T* pdata = static_cast<T*>(p);
            for (UPInt i = 0; i < count; ++i)
                ::new (pdata + i) T;
        }
    };

    struct ArrayDefaultPolicy
    {
        UPInt Capacity;

        UPInt GetCapacity() const { return Capacity; }
    };

    template<class T, class Allocator, class SizePolicy>
    struct ArrayDataBase
    {
        void Reserve(const void* pheapAddr, UPInt newCapacity);

        void ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
        {
            UPInt oldSize = Size;
            if (newSize < oldSize)
            {
                if (newSize < (Policy.GetCapacity() >> 1))
                {
                    Reserve(pheapAddr, newSize);
                }
            }
            else if (newSize > Policy.GetCapacity())
            {
                Reserve(pheapAddr, newSize + (newSize >> 2));
            }
            Size = newSize;
        }

        T*         Data;
        UPInt      Size;
        SizePolicy Policy;
    };

    template<class T, class Allocator, class SizePolicy>
    struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy>
    {
        typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;

        // src: PC_PDB_2019 0x1420ca0d0
        void Resize(UPInt newSize)
        {
            UPInt oldSize = this->Size;
            BaseType::ResizeNoConstruct(this, newSize);
            if (newSize > oldSize)
                Allocator::ConstructArray(this->Data + oldSize, newSize - oldSize);
        }
    };

    template void ArrayData<GFx::AS3::Instances::fl_external::ExtensionContext*, AllocatorLH<GFx::AS3::Instances::fl_external::ExtensionContext*, 2>, ArrayDefaultPolicy>::Resize(UPInt newSize);
}
}   // namespace ns_Scaleform_ArrayData_Resize_fl_external

// @f4 0x1420ca150  Scaleform/kernel/sf_array.h:234
namespace ns_Scaleform_ArrayData_Resize_Geolocation {
namespace Scaleform
{
    typedef size_t UPInt;

    class MemoryHeap;

    namespace GFx { namespace AS3 { namespace Instances { namespace fl_sensors { class Geolocation; } } } }

    template<class T, int SID>
    struct AllocatorLH
    {
        static void Construct(void* p, const T& source)
        {
            ::new (p) T(source);
        }

        static void ConstructArray(void* p, UPInt count)
        {
            T* pdata = static_cast<T*>(p);
            for (UPInt i = 0; i < count; ++i)
                ::new (pdata + i) T;
        }
    };

    struct ArrayDefaultPolicy
    {
        UPInt Capacity;

        UPInt GetCapacity() const { return Capacity; }
    };

    template<class T, class Allocator, class SizePolicy>
    struct ArrayDataBase
    {
        void Reserve(const void* pheapAddr, UPInt newCapacity);

        void ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
        {
            UPInt oldSize = Size;
            if (newSize < oldSize)
            {
                if (newSize < (Policy.GetCapacity() >> 1))
                {
                    Reserve(pheapAddr, newSize);
                }
            }
            else if (newSize > Policy.GetCapacity())
            {
                Reserve(pheapAddr, newSize + (newSize >> 2));
            }
            Size = newSize;
        }

        T*         Data;
        UPInt      Size;
        SizePolicy Policy;
    };

    template<class T, class Allocator, class SizePolicy>
    struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy>
    {
        typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;

        // src: PC_PDB_2019 0x1420ca150
        void Resize(UPInt newSize)
        {
            UPInt oldSize = this->Size;
            BaseType::ResizeNoConstruct(this, newSize);
            if (newSize > oldSize)
                Allocator::ConstructArray(this->Data + oldSize, newSize - oldSize);
        }
    };

    template void ArrayData<GFx::AS3::Instances::fl_sensors::Geolocation*, AllocatorLH<GFx::AS3::Instances::fl_sensors::Geolocation*, 2>, ArrayDefaultPolicy>::Resize(UPInt newSize);
}
}   // namespace ns_Scaleform_ArrayData_Resize_Geolocation

// @f4 0x1420ca1d0  Scaleform/kernel/sf_array.h:234
namespace ns_Scaleform_ArrayData_Resize_GlobalObject {
namespace Scaleform
{
    typedef size_t UPInt;

    class MemoryHeap;

    namespace GFx { namespace AS3 { namespace Instances { namespace fl { class GlobalObject; } } } }

    template<class T, int SID>
    struct AllocatorLH
    {
        static void Construct(void* p, const T& source)
        {
            ::new (p) T(source);
        }

        static void ConstructArray(void* p, UPInt count)
        {
            T* pdata = static_cast<T*>(p);
            for (UPInt i = 0; i < count; ++i)
                ::new (pdata + i) T;
        }
    };

    struct ArrayDefaultPolicy
    {
        UPInt Capacity;

        UPInt GetCapacity() const { return Capacity; }
    };

    template<class T, class Allocator, class SizePolicy>
    struct ArrayDataBase
    {
        void Reserve(const void* pheapAddr, UPInt newCapacity);

        void ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
        {
            UPInt oldSize = Size;
            if (newSize < oldSize)
            {
                if (newSize < (Policy.GetCapacity() >> 1))
                {
                    Reserve(pheapAddr, newSize);
                }
            }
            else if (newSize > Policy.GetCapacity())
            {
                Reserve(pheapAddr, newSize + (newSize >> 2));
            }
            Size = newSize;
        }

        T*         Data;
        UPInt      Size;
        SizePolicy Policy;
    };

    template<class T, class Allocator, class SizePolicy>
    struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy>
    {
        typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;

        // src: PC_PDB_2019 0x1420ca1d0
        void Resize(UPInt newSize)
        {
            UPInt oldSize = this->Size;
            BaseType::ResizeNoConstruct(this, newSize);
            if (newSize > oldSize)
                Allocator::ConstructArray(this->Data + oldSize, newSize - oldSize);
        }
    };

    template void ArrayData<GFx::AS3::Instances::fl::GlobalObject*, AllocatorLH<GFx::AS3::Instances::fl::GlobalObject*, 2>, ArrayDefaultPolicy>::Resize(UPInt newSize);
}
}   // namespace ns_Scaleform_ArrayData_Resize_GlobalObject

// @f4 0x1420ca250  Scaleform/kernel/sf_array.h:234
namespace ns_Scaleform_ArrayData_Resize_VMAbcFile_329 {
namespace Scaleform
{
    typedef size_t UPInt;

    class MemoryHeap;

    namespace GFx { namespace AS3 { class VMAbcFile; } }

    template<class T, int SID>
    struct AllocatorLH_POD
    {
        static void Construct(void* p, const T& source)
        {
            *static_cast<T*>(p) = source;
        }

        static void ConstructArray(void*, UPInt)
        {
        }
    };

    struct ArrayDefaultPolicy
    {
        UPInt Capacity;

        UPInt GetCapacity() const { return Capacity; }
    };

    template<class T, class Allocator, class SizePolicy>
    struct ArrayDataBase
    {
        void Reserve(const void* pheapAddr, UPInt newCapacity);

        void ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
        {
            UPInt oldSize = Size;
            if (newSize < oldSize)
            {
                if (newSize < (Policy.GetCapacity() >> 1))
                {
                    Reserve(pheapAddr, newSize);
                }
            }
            else if (newSize > Policy.GetCapacity())
            {
                Reserve(pheapAddr, newSize + (newSize >> 2));
            }
            Size = newSize;
        }

        T*         Data;
        UPInt      Size;
        SizePolicy Policy;
    };

    template<class T, class Allocator, class SizePolicy>
    struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy>
    {
        typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;

        // src: PC_PDB_2019 0x1420ca250
        void Resize(UPInt newSize)
        {
            UPInt oldSize = this->Size;
            BaseType::ResizeNoConstruct(this, newSize);
            if (newSize > oldSize)
                Allocator::ConstructArray(this->Data + oldSize, newSize - oldSize);
        }
    };

    template void ArrayData<GFx::AS3::VMAbcFile*, AllocatorLH_POD<GFx::AS3::VMAbcFile*, 329>, ArrayDefaultPolicy>::Resize(UPInt newSize);
}
}   // namespace ns_Scaleform_ArrayData_Resize_VMAbcFile_329

// @f4 0x1420ca2d0  Scaleform/kernel/sf_array.h:234
namespace ns_Scaleform_ArrayData_Resize_Button {
namespace Scaleform {

typedef uint64_t UPInt;

struct ArrayDefaultPolicy {
    UPInt Capacity;
};

template <class T, int SID>
struct AllocatorLH {
    static void ConstructArray(void* p, UPInt count)
    {
        T* item = static_cast<T*>(p);
        for (UPInt i = 0; i < count; ++i, ++item) {
            ::new (item) T();
        }
    }
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase {
    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize);

    T* Data;            // 00
    UPInt Size;         // 08
    SizePolicy Policy;  // 10
};

template <class T, class Allocator, class SizePolicy>
struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy> {
    void Resize(UPInt newSize);
};

namespace GFx {

class Character;
class ButtonRecord;

class Button {
public:
    struct CharToRec {
        CharToRec() : CharacterPtr(0) {}

        Character* CharacterPtr;   // 00
        ButtonRecord* Record;      // 08
    };
};

}

typedef ArrayData<GFx::Button::CharToRec, AllocatorLH<GFx::Button::CharToRec, 2>, ArrayDefaultPolicy> CharToRecArray;

// src: PC_PDB_2019 0x1420ca2d0
template <>
void CharToRecArray::Resize(UPInt newSize)
{
    UPInt oldSize = Size;
    ResizeNoConstruct(this, newSize);
    if (newSize > oldSize) {
        AllocatorLH<GFx::Button::CharToRec, 2>::ConstructArray(Data + oldSize, newSize - oldSize);
    }
}

}
}   // namespace ns_Scaleform_ArrayData_Resize_Button

// @f4 0x1420ca340  Scaleform/kernel/sf_array.h:234
namespace ns_Scaleform_ArrayData_Resize_LevelInfo {
struct LevelInfo
{
    uint8_t unknown000[0x8];
    void* unknown008;
};

struct Object
{
    LevelInfo* elements;
    uint64_t count;
};

void Scaleform_ArrayDataBase_ResizeNoConstruct_LevelInfo(Object* object, Object* other, uint64_t count);

void Scaleform_ArrayData_Resize_LevelInfo(Object* object, uint64_t newSize)
{
    uint64_t oldCount = object->count;
    Scaleform_ArrayDataBase_ResizeNoConstruct_LevelInfo(object, object, newSize);
    if (newSize > oldCount)
    {
        LevelInfo* element = object->elements + oldCount;
        uint64_t remaining = newSize - oldCount;
        for (; remaining != 0; --remaining)
        {
            if (element)
                element->unknown008 = nullptr;
            ++element;
        }
    }
}
}   // namespace ns_Scaleform_ArrayData_Resize_LevelInfo

// @f4 0x1420ca3b0  Scaleform/kernel/sf_array.h:234
void Scaleform_ArrayDataBase_ResizeNoConstruct_MethodInfo(uint8_t *, uint8_t *, uint64_t);

void Scaleform_ArrayData_Resize_MethodInfo(uint8_t *self,uint64_t newSize)
{
    uint64_t v1;
    uint64_t *v2;
    int64_t v3;
    uint64_t *v4;

    v1 = *(uint64_t *)(self + 8);
    Scaleform_ArrayDataBase_ResizeNoConstruct_MethodInfo(self,self,newSize);
    if (newSize > v1) {
        v4 = (uint64_t *)(v1 * 0x38 + *(int64_t *)self);
        v3 = newSize - v1;
        if (v3 != 0) {
            v2 = v4 + 3;
            do {
                if (v4 != (uint64_t *)0x0) {
                    *v4 = 0;
                    v2[-2] = 0;
                    v2[-1] = 0;
                    *v2 = 0;
                    v2[1] = 0;
                    v2[2] = 0;
                    v2[3] = 0;
                }
                v4 = v4 + 7;
                v2 = v2 + 7;
                v3 = v3 + -1;
            } while (v3 != 0);
        }
    }
    return;
}

// @f4 0x1420ca430  Scaleform/kernel/sf_array.h:234
namespace ns_Scaleform_ArrayData_Resize_InteractiveObject_323 {
struct Object
{
    void** elements;
    uint64_t count;
};

void Scaleform_ArrayDataBase_ResizeNoConstruct_InteractiveObject_323(Object* object, Object* other, uint64_t count);

void Scaleform_ArrayData_Resize_InteractiveObject_323(Object* object, uint64_t newSize)
{
    uint64_t oldCount = object->count;
    Scaleform_ArrayDataBase_ResizeNoConstruct_InteractiveObject_323(object, object, newSize);
    if (newSize > oldCount)
    {
        void** element = object->elements + oldCount;
        uint64_t remaining = newSize - oldCount;
        for (; remaining != 0; --remaining)
        {
            if (element)
                *element = nullptr;
            ++element;
        }
    }
}
}   // namespace ns_Scaleform_ArrayData_Resize_InteractiveObject_323

// @f4 0x1420ca490  Scaleform/kernel/sf_array.h:234
namespace ns_Scaleform_ArrayData_Resize_ASStringNode {
struct Object
{
    void** elements;
    uint64_t count;
};

void Scaleform_ArrayDataBase_ResizeNoConstruct_ASStringNode_340(Object* object, Object* other, uint64_t count);

void Scaleform_ArrayData_Resize_ASStringNode(Object* object, uint64_t newSize)
{
    uint64_t oldCount = object->count;
    Scaleform_ArrayDataBase_ResizeNoConstruct_ASStringNode_340(object, object, newSize);
    if (newSize > oldCount)
    {
        void** element = object->elements + oldCount;
        uint64_t remaining = newSize - oldCount;
        for (; remaining != 0; --remaining)
        {
            if (element)
                *element = nullptr;
            ++element;
        }
    }
}
}   // namespace ns_Scaleform_ArrayData_Resize_ASStringNode

// @f4 0x1420ca4f0  Scaleform/kernel/sf_array.h:234
namespace ns_Scaleform_ArrayData_Resize_NamespaceSet {
struct Object
{
    void** elements;
    uint64_t count;
};

void Scaleform_ArrayDataBase_ResizeNoConstruct_NamespaceSet(Object* object, Object* other, uint64_t count);

void Scaleform_ArrayData_Resize_NamespaceSet(Object* object, uint64_t newSize)
{
    uint64_t oldCount = object->count;
    Scaleform_ArrayDataBase_ResizeNoConstruct_NamespaceSet(object, object, newSize);
    if (newSize > oldCount)
    {
        void** element = object->elements + oldCount;
        uint64_t remaining = newSize - oldCount;
        for (; remaining != 0; --remaining)
        {
            if (element)
                *element = nullptr;
            ++element;
        }
    }
}
}   // namespace ns_Scaleform_ArrayData_Resize_NamespaceSet

// @f4 0x1420ca550  Scaleform/kernel/sf_array.h:234
namespace ns_Scaleform_ArrayData_Resize_ClassTraits {
struct Object
{
    void** elements;
    uint64_t count;
};

void Scaleform_ArrayDataBase_ResizeNoConstruct_ClassTraits_Traits_340(Object* object, Object* other, uint64_t count);

void Scaleform_ArrayData_Resize_ClassTraits(Object* object, uint64_t newSize)
{
    uint64_t oldCount = object->count;
    Scaleform_ArrayDataBase_ResizeNoConstruct_ClassTraits_Traits_340(object, object, newSize);
    if (newSize > oldCount)
    {
        void** element = object->elements + oldCount;
        uint64_t remaining = newSize - oldCount;
        for (; remaining != 0; --remaining)
        {
            if (element)
                *element = nullptr;
            ++element;
        }
    }
}
}   // namespace ns_Scaleform_ArrayData_Resize_ClassTraits

// @f4 0x1420ca5b0  Scaleform/kernel/sf_array.h:234
namespace ns_Scaleform_ArrayData_Resize_SPtr_VMAbcFile {
struct Object
{
    void** elements;
    uint64_t count;
};

void Scaleform_ArrayDataBase_ResizeNoConstruct_AS3_SPtr_VMAbcFile(Object* object, Object* other, uint64_t count);

void Scaleform_ArrayData_Resize_SPtr_VMAbcFile(Object* object, uint64_t newSize)
{
    uint64_t oldCount = object->count;
    Scaleform_ArrayDataBase_ResizeNoConstruct_AS3_SPtr_VMAbcFile(object, object, newSize);
    if (newSize > oldCount)
    {
        void** element = object->elements + oldCount;
        uint64_t remaining = newSize - oldCount;
        for (; remaining != 0; --remaining)
        {
            if (element)
                *element = nullptr;
            ++element;
        }
    }
}
}   // namespace ns_Scaleform_ArrayData_Resize_SPtr_VMAbcFile

// @f4 0x1420ca610  Scaleform/kernel/sf_array.h:234
namespace ns_Scaleform_ArrayData_Resize_VMAbcFile_340 {
struct Object
{
    void** elements;
    uint64_t count;
};

void Scaleform_ArrayDataBase_ResizeNoConstruct_VMAbcFile_340(Object* object, Object* other, uint64_t count);

void Scaleform_ArrayData_Resize_VMAbcFile_340(Object* object, uint64_t newSize)
{
    uint64_t oldCount = object->count;
    Scaleform_ArrayDataBase_ResizeNoConstruct_VMAbcFile_340(object, object, newSize);
    if (newSize > oldCount)
    {
        void** element = object->elements + oldCount;
        uint64_t remaining = newSize - oldCount;
        for (; remaining != 0; --remaining)
        {
            if (element)
                *element = nullptr;
            ++element;
        }
    }
}
}   // namespace ns_Scaleform_ArrayData_Resize_VMAbcFile_340

// @f4 0x1420ca670  Scaleform/kernel/sf_array.h:234
namespace ns_Scaleform_ArrayData_Resize_VMAppDomain {
struct Object
{
    void** elements;
    uint64_t count;
};

void Scaleform_ArrayDataBase_ResizeNoConstruct_VMAppDomain(Object* object, Object* other, uint64_t count);

void Scaleform_ArrayData_Resize_VMAppDomain(Object* object, uint64_t newSize)
{
    uint64_t oldCount = object->count;
    Scaleform_ArrayDataBase_ResizeNoConstruct_VMAppDomain(object, object, newSize);
    if (newSize > oldCount)
    {
        void** element = object->elements + oldCount;
        uint64_t remaining = newSize - oldCount;
        for (; remaining != 0; --remaining)
        {
            if (element)
                *element = nullptr;
            ++element;
        }
    }
}
}   // namespace ns_Scaleform_ArrayData_Resize_VMAppDomain

// @f4 0x1420ca6d0  Scaleform/kernel/sf_array.h:234
namespace ns_Scaleform_ArrayData_Resize_DisplayObject {
struct Object
{
    void** elements;
    uint64_t count;
};

void Scaleform_ArrayDataBase_ResizeNoConstruct_DisplayObject(Object* object, Object* other, uint64_t count);

void Scaleform_ArrayData_Resize_DisplayObject(Object* object, uint64_t newSize)
{
    uint64_t oldCount = object->count;
    Scaleform_ArrayDataBase_ResizeNoConstruct_DisplayObject(object, object, newSize);
    if (newSize > oldCount)
    {
        void** element = object->elements + oldCount;
        uint64_t remaining = newSize - oldCount;
        for (; remaining != 0; --remaining)
        {
            if (element)
                *element = nullptr;
            ++element;
        }
    }
}
}   // namespace ns_Scaleform_ArrayData_Resize_DisplayObject

// @f4 0x1420ca730  Scaleform/kernel/sf_array.h:234
namespace ns_Scaleform_ArrayData_Resize_Value {
namespace Scaleform
{
    typedef size_t UPInt;

    class MemoryHeap;

    template<class T, int SID>
    struct AllocatorDH
    {
        static void ConstructArray(void* p, UPInt count)
        {
            T* pdata = p;
            for (UPInt i = 0; i < count; ++i)
                ::new (pdata + i) T();
        }
    };

    struct ArrayDefaultPolicy
    {
        UPInt Capacity;
    };

    template<class T, class Allocator, class SizePolicy>
    struct ArrayDataBase
    {
        void ResizeNoConstruct(const void* pheapAddr, UPInt newSize);

        T*         Data;
        UPInt      Size;
        SizePolicy Policy;
    };

    template<class T, class Allocator, class SizePolicy>
    struct ArrayDataDH : ArrayDataBase<T, Allocator, SizePolicy>
    {
        typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;

        void Resize(UPInt newSize)
        {
            UPInt oldSize = this->Size;
            BaseType::ResizeNoConstruct(pHeap, newSize);
            if (newSize > oldSize)
                Allocator::ConstructArray(this->Data + oldSize, newSize - oldSize);
        }

        const MemoryHeap* pHeap;
    };

    template<class ArrayData>
    class ArrayBase
    {
    public:
        void Resize(UPInt newSize) { Data.Resize(newSize); }
        void PopBack(UPInt count = 1) { Data.Resize(Data.Size - count); }

        ArrayData Data;
    };

    template<class T, int SID>
    struct AllocatorGH
    {
        static void ConstructArray(void* p, UPInt count)
        {
            T* pdata = static_cast<T*>(p);
            for (UPInt i = 0; i < count; ++i)
                ::new (pdata + i) T();
        }
    };

    template<class T, class Allocator, class SizePolicy>
    struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy>
    {
        typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;

        // src: PC_PDB_2019 0x1420ca730
        void Resize(UPInt newSize)
        {
            UPInt oldSize = this->Size;
            BaseType::ResizeNoConstruct(this, newSize);
            if (newSize > oldSize)
                Allocator::ConstructArray(this->Data + oldSize, newSize - oldSize);
        }
    };

    template<class T, int SID, class SizePolicy>
    class ArrayDH : public ArrayBase<ArrayDataDH<T, AllocatorDH<T, SID>, SizePolicy> >
    {
    };

    namespace GFx { namespace AS3
    {
        class ValueRegisterFile;
        class VMAbcFile;
        class Traits;

        class Value
        {
        public:
            Value() : Flags(0), Bonus(0) {}

            unsigned long Flags;
            void*         Bonus;
            void*         VS1;
            void*         VS2;
        };

    } }

    template void ArrayData<GFx::AS3::Value, AllocatorGH<GFx::AS3::Value, 2>, ArrayDefaultPolicy>::Resize(UPInt newSize);
}
}   // namespace ns_Scaleform_ArrayData_Resize_Value

// @f4 0x1420ca820  Scaleform/kernel/sf_array.h:364
namespace ns_Scaleform_ArrayDataCC_Resize {
void Scaleform_ArrayDataBase_ResizeNoConstruct_ASString_323(uint8_t *, uint8_t *, uint64_t);

void Scaleform_ArrayDataCC_Resize(uint8_t *self,uint64_t newSize)
{
    int *v1;
    uint64_t v2;
    int64_t v3;
    int64_t *v4;
    int64_t v5;

    v2 = *(uint64_t *)(self + 8);
    Scaleform_ArrayDataBase_ResizeNoConstruct_ASString_323(self,self,newSize);
    if (newSize > v2) {
        v4 = (int64_t *)(*(int64_t *)self + v2 * 8);
        for (v5 = newSize - v2; v5 != 0; v5 = v5 + -1) {
            if (v4 != (int64_t *)0x0) {
                v3 = *(int64_t *)(self + 0x18);
                *v4 = v3;
                v1 = (int *)(v3 + 0x18);
                *v1 = *v1 + 1;
            }
            v4 = v4 + 1;
        }
    }
    return;
}
}   // namespace ns_Scaleform_ArrayDataCC_Resize

// @f4 0x1420ca880  Scaleform/kernel/sf_array.h:298
namespace ns_Scaleform_ArrayDataDH_Resize_DisplayObjectBase {
struct Container {
    void** data;
    uint64_t size;
    uint64_t unk10;
    void* allocator;
};

void Scaleform_ArrayDataBase_ResizeNoConstruct_DisplayObjectBase(void* container, void* arg, uint64_t count);

void Scaleform_ArrayDataDH_Resize_DisplayObjectBase(Container* container, uint64_t newSize)
{
    uint64_t size = container->size;
    Scaleform_ArrayDataBase_ResizeNoConstruct_DisplayObjectBase(container, container->allocator, newSize);

    if (newSize > size)
    {
        void** slot = container->data + size;
        uint64_t remaining = newSize - size;
        while (remaining)
        {
            if (slot)
                *slot = 0;
            ++slot;
            --remaining;
        }
    }
}
}   // namespace ns_Scaleform_ArrayDataDH_Resize_DisplayObjectBase

// @f4 0x1420ca8e0  Scaleform/kernel/sf_array.h:298
namespace ns_Scaleform_ArrayDataDH_Resize_InteractiveObject {
namespace Scaleform
{
    namespace GFx
    {
        class InteractiveObject;
    }

    template<class T>
    class Ptr;

    template<class T, unsigned int N>
    class AllocatorDH;

    class ArrayDefaultPolicy;

    template<class T, class A, class P>
    class ArrayDataBase
    {
    public:
        void ResizeNoConstruct(const void* heap, unsigned __int64 newSize);
    };

    template<class T, class A, class P>
    class ArrayDataDH : public ArrayDataBase<T, A, P>
    {
    public:
        uint8_t pad18[0x18];
        const void* pHeap;
        void Resize(unsigned __int64 newSize);
    };
}

void Scaleform_ArrayDataBase_ResizeNoConstruct_InteractiveObject_AllocatorDH_327(void* obj, const void* heap, unsigned __int64 newSize);

// src: PC_PDB_2019 0x1420ca8e0
void Scaleform::ArrayDataDH<Scaleform::Ptr<Scaleform::GFx::InteractiveObject>, Scaleform::AllocatorDH<Scaleform::Ptr<Scaleform::GFx::InteractiveObject>, 327>, Scaleform::ArrayDefaultPolicy>::Resize(unsigned __int64 newSize)
{
    unsigned __int64 oldSize = *(unsigned __int64*)((uint8_t*)this + 8);
    Scaleform_ArrayDataBase_ResizeNoConstruct_InteractiveObject_AllocatorDH_327(this, pHeap, newSize);
    if (newSize > oldSize)
    {
        unsigned __int64* dest = *(unsigned __int64**)this + oldSize;
        unsigned __int64 count = newSize - oldSize;
        if (count != 0)
        {
            do
            {
                if (dest != nullptr)
                    *dest = 0;
                ++dest;
                --count;
            } while (count != 0);
        }
    }
}
}   // namespace ns_Scaleform_ArrayDataDH_Resize_InteractiveObject

// @f4 0x1420ca940  Scaleform/kernel/sf_array.h:298
namespace ns_Scaleform_ArrayDataDH_Resize_Value {
namespace Scaleform
{
    typedef size_t UPInt;

    class MemoryHeap;

    template<class T, int SID>
    struct AllocatorDH
    {
        static void ConstructArray(void* p, UPInt count)
        {
            T* pdata = static_cast<T*>(p);
            for (UPInt i = 0; i < count; ++i)
                ::new (pdata + i) T();
        }
    };

    struct ArrayDefaultPolicy
    {
        UPInt Capacity;
    };

    template<class T, class Allocator, class SizePolicy>
    struct ArrayDataBase
    {
        void ResizeNoConstruct(const void* pheapAddr, UPInt newSize);

        T*         Data;
        UPInt      Size;
        SizePolicy Policy;
    };

    template<class T, class Allocator, class SizePolicy>
    struct ArrayDataDH : ArrayDataBase<T, Allocator, SizePolicy>
    {
        typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;

        // src: PC_PDB_2019 0x1420ca940
        void Resize(UPInt newSize)
        {
            UPInt oldSize = this->Size;
            BaseType::ResizeNoConstruct(pHeap, newSize);
            if (newSize > oldSize)
                Allocator::ConstructArray(this->Data + oldSize, newSize - oldSize);
        }

        const MemoryHeap* pHeap;
    };

    template<class ArrayData>
    class ArrayBase
    {
    public:
        void Resize(UPInt newSize) { Data.Resize(newSize); }
        void PopBack(UPInt count = 1) { Data.Resize(Data.Size - count); }

        ArrayData Data;
    };

    template<class T, int SID>
    struct AllocatorGH
    {
        static void ConstructArray(void* p, UPInt count)
        {
            T* pdata = static_cast<T*>(p);
            for (UPInt i = 0; i < count; ++i)
                ::new (pdata + i) T();
        }
    };

    template<class T, class Allocator, class SizePolicy>
    struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy>
    {
        typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;

        void Resize(UPInt newSize)
        {
            UPInt oldSize = this->Size;
            BaseType::ResizeNoConstruct(this, newSize);
            if (newSize > oldSize)
                Allocator::ConstructArray(this->Data + oldSize, newSize - oldSize);
        }
    };

    template<class T, int SID, class SizePolicy>
    class ArrayDH : public ArrayBase<ArrayDataDH<T, AllocatorDH<T, SID>, SizePolicy> >
    {
    };

    namespace GFx { namespace AS3
    {
        class ValueRegisterFile;
        class VMAbcFile;
        class Traits;

        class Value
        {
        public:
            Value() : Flags(0), Bonus(0) {}

            unsigned long Flags;
            void*         Bonus;
            void*         VS1;
            void*         VS2;
        };

    } }

    template void ArrayDataDH<GFx::AS3::Value, AllocatorDH<GFx::AS3::Value, 2>, ArrayDefaultPolicy>::Resize(UPInt newSize);
}
}   // namespace ns_Scaleform_ArrayDataDH_Resize_Value

// @f4 0x1420caa30  Scaleform/kernel/sf_array.h:176
namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_uchar_AllocatorGH {
extern "C" void Scaleform_ArrayDataBase_Reserve_uchar_AllocatorGH(ArrData* self, void* heap, uint64_t newCap);

void target(ArrData* self, void* pheapAddr, uint64_t newSize) {
    if (newSize < self->size) {
        if (newSize < (self->cap >> 1)) {
            Scaleform_ArrayDataBase_Reserve_uchar_AllocatorGH(self, pheapAddr, newSize);
        }
    } else if (newSize > self->cap) {
        Scaleform_ArrayDataBase_Reserve_uchar_AllocatorGH(self, pheapAddr, newSize + (newSize >> 2));
    }
    self->size = newSize;
}
}   // namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_uchar_AllocatorGH

// @f4 0x1420caa90  Scaleform/kernel/sf_array.h:176
namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_uchar_AllocatorGH_POD {
extern "C" void Scaleform_ArrayDataBase_Reserve_AllocatorGH_POD(ArrData* self, void* heap, uint64_t newCap);

void target(ArrData* self, void* pheapAddr, uint64_t newSize) {
    if (newSize < self->size) {
        if (newSize < (self->cap >> 1)) {
            Scaleform_ArrayDataBase_Reserve_AllocatorGH_POD(self, pheapAddr, newSize);
        }
    } else if (newSize > self->cap) {
        Scaleform_ArrayDataBase_Reserve_AllocatorGH_POD(self, pheapAddr, newSize + (newSize >> 2));
    }
    self->size = newSize;
}
}   // namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_uchar_AllocatorGH_POD

// @f4 0x1420caaf0  Scaleform/kernel/sf_array.h:176
namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_327_4 {
extern "C" void Scaleform_ArrayDataBase_Reserve_327_4(ArrData* self, void* heap, uint64_t newCap);

void target(ArrData* self, void* pheapAddr, uint64_t newSize) {
    if (newSize < self->size) {
        if (newSize < (self->cap >> 1)) {
            Scaleform_ArrayDataBase_Reserve_327_4(self, pheapAddr, newSize);
        }
    } else if (newSize > self->cap) {
        Scaleform_ArrayDataBase_Reserve_327_4(self, pheapAddr, newSize + (newSize >> 2));
    }
    self->size = newSize;
}
}   // namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_327_4

// @f4 0x1420cab50  Scaleform/kernel/sf_array.h:176
namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_Accelerometer {
extern "C" void Scaleform_ArrayDataBase_Reserve_Accelerometer(ArrData* self, void* heap, uint64_t newCap);

void target(ArrData* self, void* pheapAddr, uint64_t newSize) {
    if (newSize < self->size) {
        if (newSize < (self->cap >> 1)) {
            Scaleform_ArrayDataBase_Reserve_Accelerometer(self, pheapAddr, newSize);
        }
    } else if (newSize > self->cap) {
        Scaleform_ArrayDataBase_Reserve_Accelerometer(self, pheapAddr, newSize + (newSize >> 2));
    }
    self->size = newSize;
}
}   // namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_Accelerometer

// @f4 0x1420cabb0  Scaleform/kernel/sf_array.h:176
namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_fl_external {
extern "C" void Scaleform_ArrayDataBase_Reserve_fl_external(ArrData* self, void* heap, uint64_t newCap);

void target(ArrData* self, void* pheapAddr, uint64_t newSize) {
    if (newSize < self->size) {
        if (newSize < (self->cap >> 1)) {
            Scaleform_ArrayDataBase_Reserve_fl_external(self, pheapAddr, newSize);
        }
    } else if (newSize > self->cap) {
        Scaleform_ArrayDataBase_Reserve_fl_external(self, pheapAddr, newSize + (newSize >> 2));
    }
    self->size = newSize;
}
}   // namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_fl_external

// @f4 0x1420cac10  Scaleform/kernel/sf_array.h:176
extern "C" void Scaleform_ArrayDataBase_Reserve_Geolocation(ArrData* self, void* heap, uint64_t newCap);

void target(ArrData* self, void* heap, uint64_t newSize) {
    if (newSize < self->size) {
        if (newSize < (self->cap >> 1)) {
            Scaleform_ArrayDataBase_Reserve_Geolocation(self, heap, newSize);
        }
    } else if (newSize > self->cap) {
        Scaleform_ArrayDataBase_Reserve_Geolocation(self, heap, newSize + (newSize >> 2));
    }
    self->size = newSize;
}

// @f4 0x1420cac70  Scaleform/kernel/sf_array.h:176
namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_GlobalObject {
extern "C" void Scaleform_ArrayDataBase_Reserve_GlobalObject(ArrData* self, void* heap, uint64_t newCap);

void target(ArrData* self, void* pheapAddr, uint64_t newSize) {
    if (newSize < self->size) {
        if (newSize < (self->cap >> 1)) {
            Scaleform_ArrayDataBase_Reserve_GlobalObject(self, pheapAddr, newSize);
        }
    } else if (newSize > self->cap) {
        Scaleform_ArrayDataBase_Reserve_GlobalObject(self, pheapAddr, newSize + (newSize >> 2));
    }
    self->size = newSize;
}
}   // namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_GlobalObject

// @f4 0x1420cacd0  Scaleform/kernel/sf_array.h:176
namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_State {
extern "C" void Scaleform_ArrayDataBase_Reserve_State(ArrData* self, void* heap, uint64_t newCap);

void target(ArrData* self, void* pheapAddr, uint64_t newSize) {
    if (newSize < self->size) {
        if (newSize < (self->cap >> 1)) {
            Scaleform_ArrayDataBase_Reserve_State(self, pheapAddr, newSize);
        }
    } else if (newSize > self->cap) {
        Scaleform_ArrayDataBase_Reserve_State(self, pheapAddr, newSize + (newSize >> 2));
    }
    self->size = newSize;
}
}   // namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_State

// @f4 0x1420cad30  Scaleform/kernel/sf_array.h:176
namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_VMAbcFile_329 {
extern "C" void Scaleform_ArrayDataBase_Reserve_VMAbcFile(ArrData* self, void* heap, uint64_t newCap);

void target(ArrData* self, void* pheapAddr, uint64_t newSize) {
    if (newSize < self->size) {
        if (newSize < (self->cap >> 1)) {
            Scaleform_ArrayDataBase_Reserve_VMAbcFile(self, pheapAddr, newSize);
        }
    } else if (newSize > self->cap) {
        Scaleform_ArrayDataBase_Reserve_VMAbcFile(self, pheapAddr, newSize + (newSize >> 2));
    }
    self->size = newSize;
}
}   // namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_VMAbcFile_329

// @f4 0x1420cad90  Scaleform/kernel/sf_array.h:176
namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_Button {
// src: PC_PDB_2019 0x1420cad90

namespace Scaleform
{
    class RefCountNTSImpl
    {
    public:
        void Release() const;
    };

    namespace GFx
    {
        class Button
        {
        public:
            // One character-to-record mapping; the record it points at is reference counted.
            struct CharToRec
            {
                RefCountNTSImpl* pCharDef;
                unsigned __int64 Key;

                ~CharToRec()
                {
                    if (pCharDef)
                        pCharDef->Release();
                }
            };
        };
    }

    template <class T, int STAT>
    struct AllocatorLH
    {
    };

    struct ArrayDefaultPolicy
    {
        unsigned __int64 GetCapacity() const { return Capacity; }
        void SetCapacity(unsigned __int64 capacity) { Capacity = capacity; }

        unsigned __int64 Capacity;
    };

    template <class T, class Allocator, class ArrayPolicy>
    class ArrayDataBase
    {
    public:
        void ResizeNoConstruct(void const* pheapAddr, unsigned __int64 newSize);
        void Reserve(void const* pheapAddr, unsigned __int64 newSize);

        ArrayPolicy& GetPolicy() { return Policy; }

        T*               Data;
        unsigned __int64 Size;
        ArrayPolicy      Policy;
    };

    template <class T, class Allocator, class ArrayPolicy>
    void ArrayDataBase<T, Allocator, ArrayPolicy>::ResizeNoConstruct(void const* pheapAddr,
                                                                     unsigned __int64 newSize)
    {
        if (newSize < Size)
        {
            // Destroy the records past the new size, last one first.
            unsigned __int64 count = Size - newSize;
            T* p = Data + newSize;
            p += count - 1;
            while (count)
            {
                p->~T();
                --p;
                --count;
            }
            // Give the memory back when the array has become less than half full.
            if (newSize < Policy.GetCapacity() / 2)
                Reserve(pheapAddr, newSize);
            Size = newSize;
            return;
        }
        // Grow if the new size does not fit the current capacity.
        if (newSize > Policy.GetCapacity())
        {
            Reserve(pheapAddr, newSize + (newSize >> 2));
            Size = newSize;
            return;
        }
        Size = newSize;
    }

    template void ArrayDataBase<GFx::Button::CharToRec,
                                AllocatorLH<GFx::Button::CharToRec, 2>,
                                ArrayDefaultPolicy>::ResizeNoConstruct(void const*, unsigned __int64);
}
}   // namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_Button

// @f4 0x1420cae50  Scaleform/kernel/sf_array.h:176
namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_Render_FillStyleType {
void Scaleform_RefCountImpl_Release(void* object);   // Scaleform::RefCountVImpl::Release

namespace Scaleform {

template<class T, int N> struct AllocatorLH {};
struct ArrayDefaultPolicy { uint64_t Capacity; };

namespace Render {
struct FillStyleType
{
    ~FillStyleType()
    {
        if (pFill)
            Scaleform_RefCountImpl_Release(pFill);
    }
    uint64_t Type;
    void* pFill;
};
}

template<class T, class A, class P>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, uint64_t newCapacity);
    void ResizeNoConstruct(const void* pheapAddr, uint64_t newSize);
    T* Data;
    uint64_t Size;
    P Policy;
};

// src: PC_PDB_2019 0x1420cae50
template<>
void ArrayDataBase<Render::FillStyleType, AllocatorLH<Render::FillStyleType, 2>, ArrayDefaultPolicy>::ResizeNoConstruct(const void* pheapAddr, uint64_t newSize)
{
    uint64_t oldSize = Size;
    if (newSize < oldSize)
    {
        uint64_t count = oldSize - newSize;
        Render::FillStyleType* p = Data + newSize - 1 + count;
        while (count != 0)
        {
            p->~FillStyleType();
            --p;
            --count;
        }
        if (newSize < (Policy.Capacity >> 1))
            Reserve(pheapAddr, newSize);
    }
    else if (newSize > Policy.Capacity)
    {
        Reserve(pheapAddr, newSize + (newSize >> 2));
    }
    Size = newSize;
}

}
}   // namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_Render_FillStyleType

// @f4 0x1420caf10  Scaleform/kernel/sf_array.h:176
namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_LevelInfo {
// Scaleform array storage (SF_Array.h): resizing an array without constructing new elements; shrinking destroys
// the dropped elements (last first) and may release memory, growing reserves 25% extra.

namespace Scaleform {

typedef unsigned __int64 UPInt;

struct AllocInfo
{
    AllocInfo(unsigned statId = 0) : StatId(statId) {}
    unsigned StatId;
};

class MemoryHeap
{
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void* Alloc(UPInt size, const AllocInfo* info = 0);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void* AllocAligned(UPInt size, UPInt align, const AllocInfo* info = 0);
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info = 0);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Memory::pGlobalHeap

class Memory
{
public:
    static void* AllocAutoHeap(const void* p, UPInt size, const AllocInfo& info)
    {
        return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(p, size, &info);
    }
    static void* Alloc(UPInt size, const AllocInfo& info) { return Scaleform_Memory_pGlobalHeap->Alloc(size, &info); }
    static void* AllocInHeap(MemoryHeap* heap, UPInt size, const AllocInfo& info) { return heap->Alloc(size, &info); }
    static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};

class RefCountNTSImpl
{
public:
    void Release() const;
};

template <class C>
class Ptr
{
public:
    ~Ptr()
    {
        if (pObject)
            pObject->Release();
    }

    C* pObject;
};

template <class T, int SID = 2>
struct AllocatorGH
{
    static void* Alloc(const void*, UPInt size) { return Memory::Alloc(size, AllocInfo(SID)); }
    static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
    static void Free(void* p) { Memory::Free(p); }
    static bool IsMovable() { return true; }
    static void Destruct(T* p) { p->~T(); }
    static void DestructArray(T* p, UPInt count)
    {
        p += count - 1;
        for (UPInt i = 0; i < count; ++i, --p)
            p->~T();
    }
};

template <class T, int SID = 2>
struct AllocatorDH
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        return Memory::AllocInHeap(pheapAddr, size, AllocInfo(SID));
    }
    static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
    static void Free(void* p) { Memory::Free(p); }
    static bool IsMovable() { return true; }
    static void Destruct(T* p) { p->~T(); }
    static void DestructArray(T* p, UPInt count)
    {
        p += count - 1;
        for (UPInt i = 0; i < count; ++i, --p)
            p->~T();
    }
};

template <class T, int SID = 2>
struct AllocatorLH
{
    static void* Alloc(const void* pheapAddr, UPInt size) { return Memory::AllocAutoHeap(pheapAddr, size, AllocInfo(SID)); }
    static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
    static void Free(void* p) { Memory::Free(p); }
    static bool IsMovable() { return true; }
    static void Destruct(T* p) { p->~T(); }
    static void DestructArray(T* p, UPInt count)
    {
        p += count - 1;
        for (UPInt i = 0; i < count; ++i, --p)
            p->~T();
    }
};

struct ArrayDefaultPolicy
{
    ArrayDefaultPolicy() : Capacity(0) {}
    UPInt GetGranularity() const { return 4; }
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return 0; }

    UPInt Capacity;
};

template <int MinCapacity = 0, int Granularity = 4, int NeverShrink = 0>
struct ArrayConstPolicy
{
    ArrayConstPolicy() : Capacity(0) {}
    UPInt GetGranularity() const { return Granularity; }
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return NeverShrink != 0; }

    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, UPInt newCapacity)
    {
        if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
            return;

        if (newCapacity == 0)
        {
            if (Data)
            {
                Allocator::Free(Data);
                Data = 0;
            }
            Policy.SetCapacity(0);
        }
        else
        {
            UPInt gran = Policy.GetGranularity();
            newCapacity = (newCapacity + gran - 1) / gran * gran;
            if (Data)
            {
                Data = (T*)Allocator::Realloc(Data, sizeof(T) * newCapacity);
            }
            else
            {
                Data = (T*)Allocator::Alloc(pheapAddr, sizeof(T) * newCapacity);
            }
            Policy.SetCapacity(newCapacity);
        }
    }

    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
    {
        UPInt oldSize = Size;
        if (newSize < oldSize)
        {
            Allocator::DestructArray(Data + newSize, oldSize - newSize);
            if (newSize < (Policy.GetCapacity() >> 1))
                Reserve(pheapAddr, newSize);
        }
        else if (newSize > Policy.GetCapacity())
        {
            Reserve(pheapAddr, newSize + (newSize >> 2));
        }
        Size = newSize;
    }

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};

namespace GFx {
class MovieImpl
{
public:
    struct LevelInfo
    {
        int Level;
        Ptr<RefCountNTSImpl> pSprite;
    };
};
}

// src: PC_PDB_2019 0x1420caf10
template void ArrayDataBase<GFx::MovieImpl::LevelInfo, AllocatorLH<GFx::MovieImpl::LevelInfo, 327>, ArrayDefaultPolicy>::ResizeNoConstruct(const void* pheapAddr, UPInt newSize);

}
}   // namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_LevelInfo

// @f4 0x1420cafd0  Scaleform/kernel/sf_array.h:176
namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_MethodInfo_340 {
namespace Scaleform {

typedef unsigned __int64 UPInt;

class MemoryHeap
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void* Alloc(UPInt size, const void* info);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
};

}

extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Scaleform::Memory::pGlobalHeap

namespace Scaleform {

class Memory
{
public:
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};

template <class T, int N> struct AllocatorLH {};

struct ArrayDefaultPolicy
{
    UPInt Capacity;
    UPInt GetMinCapacity() const { return 0; }
    bool NeverShrinking() const { return false; }
    UPInt GetCapacity() const { return Capacity; }
};

struct HeapBuffer
{
    void* Data;
    UPInt Size;
    ArrayDefaultPolicy Policy;
    ~HeapBuffer() throw() { Memory::Free(Data); }
};

namespace GFx { namespace AS3 {

struct MethodInfo
{
    char pad00[8];
    HeapBuffer first;     // 0x08
    HeapBuffer second;    // 0x20
};

} }

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    T* Data;
    UPInt Size;
    SizePolicy Policy;

    void Reserve(const void* pheapAddr, UPInt newCapacity);
    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize);
};

// src: PC_PDB_2019 0x1420cafd0
template <>
void ArrayDataBase<GFx::AS3::MethodInfo, AllocatorLH<GFx::AS3::MethodInfo, 340>, ArrayDefaultPolicy>::ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
{
    if (newSize < Size)
    {
        UPInt count = Size - newSize;
        GFx::AS3::MethodInfo* p = Data + newSize - 1 + count;
        for (; count != 0; count--, p--)
            p->~MethodInfo();
        if (newSize < (Policy.GetCapacity() >> 1))
            Reserve(pheapAddr, newSize);
    }
    else if (newSize > Policy.GetCapacity())
    {
        Reserve(pheapAddr, newSize + (newSize >> 2));
    }
    Size = newSize;
}

}
}   // namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_MethodInfo_340

// @f4 0x1420cb240  Scaleform/kernel/sf_array.h:176
namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_Tracer {
extern "C" void Scaleform_ArrayDataBase_Reserve_Tracer(ArrData* self, void* heap, uint64_t newCap);

void target(ArrData* self, void* pheapAddr, uint64_t newSize) {
    if (newSize < self->size) {
        if (newSize < (self->cap >> 1)) {
            Scaleform_ArrayDataBase_Reserve_Tracer(self, pheapAddr, newSize);
        }
    } else if (newSize > self->cap) {
        Scaleform_ArrayDataBase_Reserve_Tracer(self, pheapAddr, newSize + (newSize >> 2));
    }
    self->size = newSize;
}
}   // namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_Tracer

// @f4 0x1420cb2a0  Scaleform/kernel/sf_array.h:176
namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_DisplayObjectBase {
// Scaleform array storage (SF_Array.h): resizing an array without constructing new elements; shrinking destroys
// the dropped elements (last first) and may release memory, growing reserves 25% extra.

namespace Scaleform {

typedef unsigned __int64 UPInt;

struct AllocInfo
{
    AllocInfo(unsigned statId = 0) : StatId(statId) {}
    unsigned StatId;
};

class MemoryHeap
{
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void* Alloc(UPInt size, const AllocInfo* info = 0);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void* AllocAligned(UPInt size, UPInt align, const AllocInfo* info = 0);
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info = 0);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Memory::pGlobalHeap

class Memory
{
public:
    static void* AllocAutoHeap(const void* p, UPInt size, const AllocInfo& info)
    {
        return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(p, size, &info);
    }
    static void* Alloc(UPInt size, const AllocInfo& info) { return Scaleform_Memory_pGlobalHeap->Alloc(size, &info); }
    static void* AllocInHeap(MemoryHeap* heap, UPInt size, const AllocInfo& info) { return heap->Alloc(size, &info); }
    static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};

class RefCountNTSImpl
{
public:
    void Release() const;
};

template <class C>
class Ptr
{
public:
    ~Ptr()
    {
        if (pObject)
            pObject->Release();
    }

    C* pObject;
};

template <class T, int SID = 2>
struct AllocatorGH
{
    static void* Alloc(const void*, UPInt size) { return Memory::Alloc(size, AllocInfo(SID)); }
    static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
    static void Free(void* p) { Memory::Free(p); }
    static bool IsMovable() { return true; }
    static void Destruct(T* p) { p->~T(); }
    static void DestructArray(T* p, UPInt count)
    {
        p += count - 1;
        for (UPInt i = 0; i < count; ++i, --p)
            p->~T();
    }
};

template <class T, int SID = 2>
struct AllocatorDH
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        return Memory::AllocInHeap((MemoryHeap*)pheapAddr, size, AllocInfo(SID));
    }
    static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
    static void Free(void* p) { Memory::Free(p); }
    static bool IsMovable() { return true; }
    static void Destruct(T* p) { p->~T(); }
    static void DestructArray(T* p, UPInt count)
    {
        p += count - 1;
        for (UPInt i = 0; i < count; ++i, --p)
            p->~T();
    }
};

template <class T, int SID = 2>
struct AllocatorLH
{
    static void* Alloc(const void* pheapAddr, UPInt size) { return Memory::AllocAutoHeap(pheapAddr, size, AllocInfo(SID)); }
    static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
    static void Free(void* p) { Memory::Free(p); }
    static bool IsMovable() { return true; }
    static void Destruct(T* p) { p->~T(); }
    static void DestructArray(T* p, UPInt count)
    {
        p += count - 1;
        for (UPInt i = 0; i < count; ++i, --p)
            p->~T();
    }
};

struct ArrayDefaultPolicy
{
    ArrayDefaultPolicy() : Capacity(0) {}
    UPInt GetGranularity() const { return 4; }
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return 0; }

    UPInt Capacity;
};

template <int MinCapacity = 0, int Granularity = 4, int NeverShrink = 0>
struct ArrayConstPolicy
{
    ArrayConstPolicy() : Capacity(0) {}
    UPInt GetGranularity() const { return Granularity; }
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return NeverShrink != 0; }

    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, UPInt newCapacity)
    {
        if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
            return;

        if (newCapacity == 0)
        {
            if (Data)
            {
                Allocator::Free(Data);
                Data = 0;
            }
            Policy.SetCapacity(0);
        }
        else
        {
            UPInt gran = Policy.GetGranularity();
            newCapacity = (newCapacity + gran - 1) / gran * gran;
            if (Data)
            {
                Data = (T*)Allocator::Realloc(Data, sizeof(T) * newCapacity);
            }
            else
            {
                Data = (T*)Allocator::Alloc(pheapAddr, sizeof(T) * newCapacity);
            }
            Policy.SetCapacity(newCapacity);
        }
    }

    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
    {
        UPInt oldSize = Size;
        if (newSize < oldSize)
        {
            Allocator::DestructArray(Data + newSize, oldSize - newSize);
            if (newSize < (Policy.GetCapacity() >> 1))
                Reserve(pheapAddr, newSize);
        }
        else if (newSize > Policy.GetCapacity())
        {
            Reserve(pheapAddr, newSize + (newSize >> 2));
        }
        Size = newSize;
    }

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};

namespace GFx {
class DisplayObjectBase : public RefCountNTSImpl
{
};
}

// src: PC_PDB_2019 0x1420cb2a0
template void ArrayDataBase<Ptr<GFx::DisplayObjectBase>, AllocatorDH<Ptr<GFx::DisplayObjectBase>, 2>, ArrayDefaultPolicy>::ResizeNoConstruct(const void* pheapAddr, UPInt newSize);

}
}   // namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_DisplayObjectBase

// @f4 0x1420cb350  Scaleform/kernel/sf_array.h:176
namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_Ptr_InteractiveObject_AllocatorDH_327 {
struct InteractiveObjectPtr {
    void* pObject;
};

struct ArrayDefaultPolicy {
    unsigned __int64 Capacity;
};

struct ArrayDataBase {
    InteractiveObjectPtr* Data;
    unsigned __int64 Size;
    ArrayDefaultPolicy Policy;
};

extern "C" {
void Scaleform_ArrayDataBase_Reserve_Ptr_InteractiveObject_AllocatorDH_327(void* thisPtr, const void* pheapAddr, unsigned __int64 capacity);
void Scaleform_RefCountNTSImpl_Release(void* object);
}

// src: PC_PDB_2019 0x1420cb350
// Scaleform::ArrayDataBase<Scaleform::Ptr<Scaleform::GFx::InteractiveObject>,
//   Scaleform::AllocatorDH<Scaleform::Ptr<Scaleform::GFx::InteractiveObject>,327>,
//   Scaleform::ArrayDefaultPolicy>::ResizeNoConstruct
void Scaleform_ArrayDataBase_ResizeNoConstruct_InteractiveObject_AllocatorDH_327(ArrayDataBase* array, const void* pheapAddr, unsigned __int64 newSize)
{
    unsigned __int64 oldSize = newSize;
    if (newSize < array->Size)
    {
        unsigned __int64 count = array->Size - newSize;
        InteractiveObjectPtr* item = &array->Data[newSize - 1 + count];
        while (count != 0)
        {
            if (item->pObject != nullptr)
                Scaleform_RefCountNTSImpl_Release(item->pObject);
            --item;
            --count;
        }
        if (oldSize < (array->Policy.Capacity >> 1))
        {
            ArrayDataBase* self = array;
            Scaleform_ArrayDataBase_Reserve_Ptr_InteractiveObject_AllocatorDH_327(array, pheapAddr, newSize);
            self->Size = oldSize;
            return;
        }
        array->Size = oldSize;
        return;
    }
    if (oldSize > array->Policy.Capacity)
    {
        newSize += newSize >> 2;
        ArrayDataBase* self = array;
        Scaleform_ArrayDataBase_Reserve_Ptr_InteractiveObject_AllocatorDH_327(array, pheapAddr, newSize);
        self->Size = oldSize;
        return;
    }
    array->Size = oldSize;
}
}   // namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_Ptr_InteractiveObject_AllocatorDH_327

// @f4 0x1420cb400  Scaleform/kernel/sf_array.h:176
namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_InteractiveObject_323 {
// src: PC_PDB_2019 0x1420cb400
namespace Scaleform {

class RefCountNTSImpl;

class ArrayDefaultPolicy {
public:
    unsigned __int64 Capacity;
};

namespace GFx {
class InteractiveObject;
}

template <class T>
class Ptr {
public:
    T* pObject;
};

template <class T, int HeapID>
class AllocatorLH {
};

template <class T, class Alloc, class Policy>
class ArrayDataBase {
public:
    T* Data;
    unsigned __int64 Size;
    Policy PolicyData;

    void ResizeNoConstruct(void const* pheapAddr, unsigned __int64 newSize);
};

} // namespace Scaleform

extern "C" void Scaleform_ArrayDataBase_Reserve_InteractiveObject_323(void* self, void const* pheapAddr, unsigned __int64 newSize);
extern "C" void Scaleform_RefCountNTSImpl_Release(void* object);

// src: PC_PDB_2019 0x1420cb400
void Scaleform::ArrayDataBase<Scaleform::Ptr<Scaleform::GFx::InteractiveObject>,
                              Scaleform::AllocatorLH<Scaleform::Ptr<Scaleform::GFx::InteractiveObject>, 323>,
                              Scaleform::ArrayDefaultPolicy>::ResizeNoConstruct(void const* pheapAddr,
                                                                                unsigned __int64 newSize)
{
    unsigned __int64 size = Size;
    if (newSize < size) {
        unsigned __int64 count = size - newSize;
        Ptr<GFx::InteractiveObject>* item = &Data[newSize - 1 + count];
        for (; count != 0; --count) {
            if (item->pObject != nullptr)
                Scaleform_RefCountNTSImpl_Release(item->pObject);
            --item;
        }
        if (newSize < (PolicyData.Capacity >> 1))
            Scaleform_ArrayDataBase_Reserve_InteractiveObject_323(this, pheapAddr, newSize);
    } else {
        if (newSize > PolicyData.Capacity)
            Scaleform_ArrayDataBase_Reserve_InteractiveObject_323(this, pheapAddr, newSize + (newSize >> 2));
    }
    Size = newSize;
}
}   // namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_InteractiveObject_323

// @f4 0x1420cb4b0  Scaleform/kernel/sf_array.h:176
namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_GFx_AS3_SPtr_Instances_fl_Namespace_AllocatorGH {
namespace Scaleform {
typedef unsigned __int64 UPInt;

struct AllocInfo
{
    AllocInfo(unsigned statId) : StatId(statId) {}
    unsigned StatId;
};

// Only the slots this function calls are named.
class MemoryHeap
{
public:
    virtual void Virtual00();
    virtual void Virtual01();
    virtual void Virtual02();
    virtual void Virtual03();
    virtual void Virtual04();
    virtual void Virtual05();
    virtual void Virtual06();
    virtual void Virtual07();
    virtual void Virtual08();
    virtual void Virtual09();
    virtual void* Alloc(UPInt size, const AllocInfo* info);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void Virtual13();
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info);
};

}

// Scaleform::Memory::pGlobalHeap (no symbol in the shared map)
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {

struct ArrayDefaultPolicy
{
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return false; }
    UPInt GetGranularity() const { return 4; }
    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, UPInt newCapacity);
    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize);

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};
}

namespace Scaleform {
template <class T, int SID>
struct AllocatorGH
{
    static void* Alloc(const void*, UPInt size)
    {
        AllocInfo info(SID);
        return Scaleform_Memory_pGlobalHeap->Alloc(size, &info);
    }
    static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
    static void DestructArray(T* p, UPInt count)
    {
        p += count - 1;
        for (UPInt i = 0; i < count; ++i, --p)
            p->~T();
    }
};
}

namespace Scaleform {
namespace GFx {
namespace AS3 {
template <class T>
class SPtr
{
public:
    ~SPtr()
    {
        if (pObject) {
            if ((UPInt)pObject & 1)
                pObject = (T*)((UPInt)pObject - 1);
            else
                pObject->Release();
        }
    }

private:
    T* pObject;
};

template <int Stat>
class RefCountCollector;

template <int Stat>
class RefCountBaseGC
{
public:
    enum { Mask = 0x3FFFFF };

    virtual ~RefCountBaseGC();
    void Release() const
    {
        if ((RefCount & Mask) == 0)
            return;
        --RefCount;
        ReleaseInternal();
    }

private:
    void ReleaseInternal() const;

    union {
        RefCountCollector<Stat>* _pRCC;
        UPInt pRCCRaw;
    };
    union {
        const RefCountBaseGC* pNext;
        const RefCountBaseGC* pNextRoot;
    };
    union {
        const RefCountBaseGC* pPrev;
        const RefCountBaseGC* pPrevRoot;
    };
    mutable unsigned long RefCount;
};

// Only the base this function needs.
class GASRefCountBase : public Scaleform::GFx::AS3::RefCountBaseGC<328>
{
};
}
}
}

namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Instances {
namespace fl {
// Only the base this function needs.
class Namespace : public Scaleform::GFx::AS3::GASRefCountBase
{
};
}
}
}
}
}

namespace Scaleform {
// src: PC_PDB_2019 0x1420cb4b0
template <>
void ArrayDataBase<Scaleform::GFx::AS3::SPtr<const Scaleform::GFx::AS3::Instances::fl::Namespace>, AllocatorGH<Scaleform::GFx::AS3::SPtr<const Scaleform::GFx::AS3::Instances::fl::Namespace>, 2>, ArrayDefaultPolicy>::ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
{
    typedef AllocatorGH<Scaleform::GFx::AS3::SPtr<const Scaleform::GFx::AS3::Instances::fl::Namespace>, 2> Allocator;
    UPInt oldSize = Size;
    if (newSize < oldSize) {
        Allocator::DestructArray(Data + newSize, oldSize - newSize);
        if (newSize < (Policy.GetCapacity() >> 1))
            Reserve(pheapAddr, newSize);
    } else if (newSize > Policy.GetCapacity()) {
        Reserve(pheapAddr, newSize + (newSize >> 2));
    }
    Size = newSize;
}
}
}   // namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_GFx_AS3_SPtr_Instances_fl_Namespace_AllocatorGH

// @f4 0x1420cb580  Scaleform/kernel/sf_array.h:176
namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_ASStringNode_340 {
struct Counter;

struct RefCounted
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t refCount;
};

struct PointerArray
{
    void** data;
    uint64_t size;
    uint64_t capacity;
};
void Scaleform_GFx_ASStringNode_ReleaseNode(Counter*);
void Scaleform_ArrayDataBase_Reserve_SPtr(PointerArray* array, void* allocator, uint64_t newCapacity);

void Scaleform_ArrayDataBase_ResizeNoConstruct_ASStringNode_340(PointerArray* array, void* pheapAddr, uint64_t newSize)
{
    uint64_t oldSize = array->size;
    if (newSize < oldSize)
    {
        uint64_t count = oldSize - newSize;
        void** slot = array->data + (newSize - 1) + count;
        while (count != 0)
        {
            uintptr_t value = (uintptr_t)*slot;
            if (value != 0)
            {
                if ((value & 1) != 0)
                    *slot = (void*)(value - 1);
                else
                {
                    RefCounted* object = (RefCounted*)value;
                    if (--object->refCount == 0)
                        Scaleform_GFx_ASStringNode_ReleaseNode((Counter*)object);
                }
            }
            --slot;
            --count;
        }
        if (newSize < (array->capacity >> 1))
            Scaleform_ArrayDataBase_Reserve_SPtr(array, pheapAddr, newSize);
        array->size = newSize;
    }
    else
    {
        if (newSize > array->capacity)
        {
            Scaleform_ArrayDataBase_Reserve_SPtr(array, pheapAddr, newSize + (newSize >> 2));
            array->size = newSize;
        }
        else
        {
            array->size = newSize;
        }
    }
}
}   // namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_ASStringNode_340

// @f4 0x1420cb640  Scaleform/kernel/sf_array.h:176
namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_GFx_AS3_SPtr_Instances_fl_Namespace_AllocatorLH {
namespace Scaleform {
typedef unsigned __int64 UPInt;

struct AllocInfo
{
    AllocInfo(unsigned statId) : StatId(statId) {}
    unsigned StatId;
};

// Only the slots this function calls are named.
class MemoryHeap
{
public:
    virtual void Virtual00();
    virtual void Virtual01();
    virtual void Virtual02();
    virtual void Virtual03();
    virtual void Virtual04();
    virtual void Virtual05();
    virtual void Virtual06();
    virtual void Virtual07();
    virtual void Virtual08();
    virtual void Virtual09();
    virtual void* Alloc(UPInt size, const AllocInfo* info);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void Virtual13();
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info);
};

}

// Scaleform::Memory::pGlobalHeap (no symbol in the shared map)
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {

struct ArrayDefaultPolicy
{
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return false; }
    UPInt GetGranularity() const { return 4; }
    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, UPInt newCapacity);
    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize);

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};
}

namespace Scaleform {
template <class T, int SID>
struct AllocatorLH
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        AllocInfo info(SID);
        return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(pheapAddr, size, &info);
    }
    static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
    static void DestructArray(T* p, UPInt count)
    {
        p += count - 1;
        for (UPInt i = 0; i < count; ++i, --p)
            p->~T();
    }
};
}

namespace Scaleform {
namespace GFx {
namespace AS3 {
template <class T>
class SPtr
{
public:
    ~SPtr()
    {
        if (pObject) {
            if ((UPInt)pObject & 1)
                pObject = (T*)((UPInt)pObject - 1);
            else
                pObject->Release();
        }
    }

private:
    T* pObject;
};

template <int Stat>
class RefCountCollector;

template <int Stat>
class RefCountBaseGC
{
public:
    enum { Mask = 0x3FFFFF };

    virtual ~RefCountBaseGC();
    void Release() const
    {
        if ((RefCount & Mask) == 0)
            return;
        --RefCount;
        ReleaseInternal();
    }

private:
    void ReleaseInternal() const;

    union {
        RefCountCollector<Stat>* _pRCC;
        UPInt pRCCRaw;
    };
    union {
        const RefCountBaseGC* pNext;
        const RefCountBaseGC* pNextRoot;
    };
    union {
        const RefCountBaseGC* pPrev;
        const RefCountBaseGC* pPrevRoot;
    };
    mutable unsigned long RefCount;
};

// Only the base this function needs.
class GASRefCountBase : public Scaleform::GFx::AS3::RefCountBaseGC<328>
{
};
}
}
}

namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Instances {
namespace fl {
// Only the base this function needs.
class Namespace : public Scaleform::GFx::AS3::GASRefCountBase
{
};
}
}
}
}
}

namespace Scaleform {
// src: PC_PDB_2019 0x1420cb640
template <>
void ArrayDataBase<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::Namespace>, AllocatorLH<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::Namespace>, 2>, ArrayDefaultPolicy>::ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
{
    typedef AllocatorLH<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::Namespace>, 2> Allocator;
    UPInt oldSize = Size;
    if (newSize < oldSize) {
        Allocator::DestructArray(Data + newSize, oldSize - newSize);
        if (newSize < (Policy.GetCapacity() >> 1))
            Reserve(pheapAddr, newSize);
    } else if (newSize > Policy.GetCapacity()) {
        Reserve(pheapAddr, newSize + (newSize >> 2));
    }
    Size = newSize;
}
}
}   // namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_GFx_AS3_SPtr_Instances_fl_Namespace_AllocatorLH

// @f4 0x1420cb710  Scaleform/kernel/sf_array.h:176
namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_NamespaceSet {
namespace Scaleform {
typedef unsigned __int64 UPInt;

struct AllocInfo
{
    AllocInfo(unsigned statId) : StatId(statId) {}
    unsigned StatId;
};

// Only the slots this function calls are named.
class MemoryHeap
{
public:
    virtual void Virtual00();
    virtual void Virtual01();
    virtual void Virtual02();
    virtual void Virtual03();
    virtual void Virtual04();
    virtual void Virtual05();
    virtual void Virtual06();
    virtual void Virtual07();
    virtual void Virtual08();
    virtual void Virtual09();
    virtual void* Alloc(UPInt size, const AllocInfo* info);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void Virtual13();
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info);
};

}

// Scaleform::Memory::pGlobalHeap (no symbol in the shared map)
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {

struct ArrayDefaultPolicy
{
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return false; }
    UPInt GetGranularity() const { return 4; }
    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, UPInt newCapacity);
    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize);

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};
}

namespace Scaleform {
template <class T, int SID>
struct AllocatorLH
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        AllocInfo info(SID);
        return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(pheapAddr, size, &info);
    }
    static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
    static void DestructArray(T* p, UPInt count)
    {
        p += count - 1;
        for (UPInt i = 0; i < count; ++i, --p)
            p->~T();
    }
};
}

namespace Scaleform {
namespace GFx {
namespace AS3 {
template <class T>
class SPtr
{
public:
    ~SPtr()
    {
        if (pObject) {
            if ((UPInt)pObject & 1)
                pObject = (T*)((UPInt)pObject - 1);
            else
                pObject->Release();
        }
    }

private:
    T* pObject;
};

template <int Stat>
class RefCountCollector;

template <int Stat>
class RefCountBaseGC
{
public:
    enum { Mask = 0x3FFFFF };

    virtual ~RefCountBaseGC();
    void Release() const
    {
        if ((RefCount & Mask) == 0)
            return;
        --RefCount;
        ReleaseInternal();
    }

private:
    void ReleaseInternal() const;

    union {
        RefCountCollector<Stat>* _pRCC;
        UPInt pRCCRaw;
    };
    union {
        const RefCountBaseGC* pNext;
        const RefCountBaseGC* pNextRoot;
    };
    union {
        const RefCountBaseGC* pPrev;
        const RefCountBaseGC* pPrevRoot;
    };
    mutable unsigned long RefCount;
};

// Only the base this function needs.
class GASRefCountBase : public Scaleform::GFx::AS3::RefCountBaseGC<328>
{
};

// Only the base this function needs.
class NamespaceSet : public Scaleform::GFx::AS3::GASRefCountBase
{
};
}
}
}

namespace Scaleform {
// src: PC_PDB_2019 0x1420cb710
template <>
void ArrayDataBase<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::NamespaceSet>, AllocatorLH<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::NamespaceSet>, 340>, ArrayDefaultPolicy>::ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
{
    typedef AllocatorLH<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::NamespaceSet>, 340> Allocator;
    UPInt oldSize = Size;
    if (newSize < oldSize) {
        Allocator::DestructArray(Data + newSize, oldSize - newSize);
        if (newSize < (Policy.GetCapacity() >> 1))
            Reserve(pheapAddr, newSize);
    } else if (newSize > Policy.GetCapacity()) {
        Reserve(pheapAddr, newSize + (newSize >> 2));
    }
    Size = newSize;
}
}
}   // namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_NamespaceSet

// @f4 0x1420cb7e0  Scaleform/kernel/sf_array.h:176
namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_ClassTraits_Traits_340 {
namespace Scaleform
{
typedef size_t UPInt;

namespace GFx
{
namespace AS3
{
template <int Stat>
class RefCountBaseGC
{
public:
    void Release() const
    {
        if ((RefCount & 0x3fffff) != 0)
        {
            --RefCount;
            ReleaseInternal();
        }
    }

private:
    void ReleaseInternal() const;

public:
    void* pRCCNext;
    void* pRCCPrev;
    void* pNextToKill;
    void* pPrevToKill;
    mutable unsigned int RefCount;
};

namespace ClassTraits
{
class Traits : public RefCountBaseGC<328>
{
};
}

template <class T>
class SPtr
{
public:
    ~SPtr()
    {
        if (pObject)
        {
            if (reinterpret_cast<UPInt>(pObject) & 1)
            {
                pObject = reinterpret_cast<T*>(reinterpret_cast<UPInt>(pObject) - 1);
            }
            else
            {
                pObject->Release();
            }
        }
    }

    T* pObject;
};
}
}

template <class T, int SID>
struct AllocatorLH
{
    static void DestructArray(T* data, UPInt count)
    {
        data += count - 1;
        for (UPInt i = 0; i < count; ++i, --data)
        {
            data->~T();
        }
    }
};

struct ArrayDefaultPolicy
{
    UPInt GetCapacity() const { return Capacity; }

    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
class ArrayDataBase
{
public:
    void Reserve(const void* pheapAddr, UPInt newCapacity);
    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize);

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};

typedef GFx::AS3::SPtr<GFx::AS3::ClassTraits::Traits> TraitsPtr;

// src: PC_PDB_2019 0x1420cb7e0
template <>
void ArrayDataBase<TraitsPtr, AllocatorLH<TraitsPtr, 340>, ArrayDefaultPolicy>::ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
{
    UPInt oldSize = Size;
    if (newSize < oldSize)
    {
        AllocatorLH<TraitsPtr, 340>::DestructArray(Data + newSize, oldSize - newSize);
        if (newSize < (Policy.GetCapacity() >> 1))
        {
            Reserve(pheapAddr, newSize);
        }
    }
    else if (newSize > Policy.GetCapacity())
    {
        Reserve(pheapAddr, newSize + (newSize >> 2));
    }
    Size = newSize;
}
}
}   // namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_ClassTraits_Traits_340

// @f4 0x1420cb8b0  Scaleform/kernel/sf_array.h:176
namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_SPtr_VMAbcFile_AllocatorGH {
namespace Scaleform {
typedef unsigned __int64 UPInt;

struct AllocInfo
{
    AllocInfo(unsigned statId) : StatId(statId) {}
    unsigned StatId;
};

// Only the slots this function calls are named.
class MemoryHeap
{
public:
    virtual void Virtual00();
    virtual void Virtual01();
    virtual void Virtual02();
    virtual void Virtual03();
    virtual void Virtual04();
    virtual void Virtual05();
    virtual void Virtual06();
    virtual void Virtual07();
    virtual void Virtual08();
    virtual void Virtual09();
    virtual void* Alloc(UPInt size, const AllocInfo* info);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void Virtual13();
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info);
};

}

// Scaleform::Memory::pGlobalHeap (no symbol in the shared map)
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {

struct ArrayDefaultPolicy
{
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return false; }
    UPInt GetGranularity() const { return 4; }
    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, UPInt newCapacity);
    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize);

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};
}

namespace Scaleform {
template <class T, int SID>
struct AllocatorGH
{
    static void* Alloc(const void*, UPInt size)
    {
        AllocInfo info(SID);
        return Scaleform_Memory_pGlobalHeap->Alloc(size, &info);
    }
    static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
    static void DestructArray(T* p, UPInt count)
    {
        p += count - 1;
        for (UPInt i = 0; i < count; ++i, --p)
            p->~T();
    }
};
}

namespace Scaleform {
namespace GFx {
namespace AS3 {
template <class T>
class SPtr
{
public:
    ~SPtr()
    {
        if (pObject) {
            if ((UPInt)pObject & 1)
                pObject = (T*)((UPInt)pObject - 1);
            else
                pObject->Release();
        }
    }

private:
    T* pObject;
};

template <int Stat>
class RefCountCollector;

template <int Stat>
class RefCountBaseGC
{
public:
    enum { Mask = 0x3FFFFF };

    virtual ~RefCountBaseGC();
    void Release() const
    {
        if ((RefCount & Mask) == 0)
            return;
        --RefCount;
        ReleaseInternal();
    }

private:
    void ReleaseInternal() const;

    union {
        RefCountCollector<Stat>* _pRCC;
        UPInt pRCCRaw;
    };
    union {
        const RefCountBaseGC* pNext;
        const RefCountBaseGC* pNextRoot;
    };
    union {
        const RefCountBaseGC* pPrev;
        const RefCountBaseGC* pPrevRoot;
    };
    mutable unsigned long RefCount;
};

// Only the base this function needs.
class GASRefCountBase : public Scaleform::GFx::AS3::RefCountBaseGC<328>
{
};

// Only the base this function needs.
class VMFile : public Scaleform::GFx::AS3::GASRefCountBase
{
};

// Only the base this function needs.
class VMAbcFile : public Scaleform::GFx::AS3::VMFile
{
};
}
}
}

namespace Scaleform {
// src: PC_PDB_2019 0x1420cb8b0
template <>
void ArrayDataBase<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::VMAbcFile>, AllocatorGH<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::VMAbcFile>, 2>, ArrayDefaultPolicy>::ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
{
    typedef AllocatorGH<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::VMAbcFile>, 2> Allocator;
    UPInt oldSize = Size;
    if (newSize < oldSize) {
        Allocator::DestructArray(Data + newSize, oldSize - newSize);
        if (newSize < (Policy.GetCapacity() >> 1))
            Reserve(pheapAddr, newSize);
    } else if (newSize > Policy.GetCapacity()) {
        Reserve(pheapAddr, newSize + (newSize >> 2));
    }
    Size = newSize;
}
}
}   // namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_SPtr_VMAbcFile_AllocatorGH

// @f4 0x1420cb980  Scaleform/kernel/sf_array.h:176
namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_AS3_SPtr_VMAbcFile {
namespace Scaleform {
typedef unsigned __int64 UPInt;

struct AllocInfo
{
    AllocInfo(unsigned statId) : StatId(statId) {}
    unsigned StatId;
};

// Only the slots this function calls are named.
class MemoryHeap
{
public:
    virtual void Virtual00();
    virtual void Virtual01();
    virtual void Virtual02();
    virtual void Virtual03();
    virtual void Virtual04();
    virtual void Virtual05();
    virtual void Virtual06();
    virtual void Virtual07();
    virtual void Virtual08();
    virtual void Virtual09();
    virtual void* Alloc(UPInt size, const AllocInfo* info);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void Virtual13();
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info);
};

}

// Scaleform::Memory::pGlobalHeap (no symbol in the shared map)
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {

struct ArrayDefaultPolicy
{
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return false; }
    UPInt GetGranularity() const { return 4; }
    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, UPInt newCapacity);
    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize);

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};
}

namespace Scaleform {
template <class T, int SID>
struct AllocatorLH
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        AllocInfo info(SID);
        return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(pheapAddr, size, &info);
    }
    static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
    static void DestructArray(T* p, UPInt count)
    {
        p += count - 1;
        for (UPInt i = 0; i < count; ++i, --p)
            p->~T();
    }
};
}

namespace Scaleform {
namespace GFx {
namespace AS3 {
template <class T>
class SPtr
{
public:
    ~SPtr()
    {
        if (pObject) {
            if ((UPInt)pObject & 1)
                pObject = (T*)((UPInt)pObject - 1);
            else
                pObject->Release();
        }
    }

private:
    T* pObject;
};

template <int Stat>
class RefCountCollector;

template <int Stat>
class RefCountBaseGC
{
public:
    enum { Mask = 0x3FFFFF };

    virtual ~RefCountBaseGC();
    void Release() const
    {
        if ((RefCount & Mask) == 0)
            return;
        --RefCount;
        ReleaseInternal();
    }

private:
    void ReleaseInternal() const;

    union {
        RefCountCollector<Stat>* _pRCC;
        UPInt pRCCRaw;
    };
    union {
        const RefCountBaseGC* pNext;
        const RefCountBaseGC* pNextRoot;
    };
    union {
        const RefCountBaseGC* pPrev;
        const RefCountBaseGC* pPrevRoot;
    };
    mutable unsigned long RefCount;
};

// Only the base this function needs.
class GASRefCountBase : public Scaleform::GFx::AS3::RefCountBaseGC<328>
{
};

// Only the base this function needs.
class VMFile : public Scaleform::GFx::AS3::GASRefCountBase
{
};

// Only the base this function needs.
class VMAbcFile : public Scaleform::GFx::AS3::VMFile
{
};
}
}
}

namespace Scaleform {
// src: PC_PDB_2019 0x1420cb980
template <>
void ArrayDataBase<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::VMAbcFile>, AllocatorLH<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::VMAbcFile>, 2>, ArrayDefaultPolicy>::ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
{
    typedef AllocatorLH<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::VMAbcFile>, 2> Allocator;
    UPInt oldSize = Size;
    if (newSize < oldSize) {
        Allocator::DestructArray(Data + newSize, oldSize - newSize);
        if (newSize < (Policy.GetCapacity() >> 1))
            Reserve(pheapAddr, newSize);
    } else if (newSize > Policy.GetCapacity()) {
        Reserve(pheapAddr, newSize + (newSize >> 2));
    }
    Size = newSize;
}
}
}   // namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_AS3_SPtr_VMAbcFile

// @f4 0x1420cba50  Scaleform/kernel/sf_array.h:176
namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_VMAbcFile_340 {
namespace Scaleform {

struct ArrayDefaultPolicy {
    size_t GetCapacity() const { return Capacity; }

    size_t Capacity;
};

template <class T, int SID>
struct AllocatorLH {
    static void DestructArray(T* p, size_t count) {
        p += count - 1;
        for (size_t i = 0; i < count; ++i, --p) {
            p->~T();
        }
    }
};

namespace GFx {
namespace AS3 {

template <int STAT>
class RefCountBaseGC {
public:
    void Release() const {
        if ((RefCount & 0x3FFFFFu) != 0) {
            --RefCount;
            ReleaseInternal();
        }
    }

private:
    void ReleaseInternal() const;

    uint8_t pad00[0x20];
    mutable uint32_t RefCount;
};

class VMAbcFile : public RefCountBaseGC<328> {
};

template <class T>
class SPtr {
public:
    ~SPtr() {
        if (pObject) {
            if ((reinterpret_cast<uintptr_t>(pObject) & 1u) != 0) {
                pObject = reinterpret_cast<T*>(reinterpret_cast<uintptr_t>(pObject) - 1);
            } else {
                pObject->Release();
            }
        }
    }

    T* pObject;
};

}  // namespace AS3
}  // namespace GFx

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase {
    void Reserve(const void* pheapAddr, size_t newCapacity);
    void ResizeNoConstruct(const void* pheapAddr, size_t newSize);

    T* Data;
    size_t Size;
    SizePolicy Policy;
};

// src: PC_PDB_2019 0x1420cba50
template <class T, class Allocator, class SizePolicy>
void ArrayDataBase<T, Allocator, SizePolicy>::ResizeNoConstruct(const void* pheapAddr, size_t newSize) {
    size_t oldSize = Size;
    if (newSize < oldSize) {
        Allocator::DestructArray(Data + newSize, oldSize - newSize);
        if (newSize < (Policy.GetCapacity() >> 1)) {
            Reserve(pheapAddr, newSize);
        }
    } else if (newSize > Policy.GetCapacity()) {
        Reserve(pheapAddr, newSize + (newSize >> 2));
    }
    Size = newSize;
}

template void ArrayDataBase<
    GFx::AS3::SPtr<GFx::AS3::VMAbcFile>,
    AllocatorLH<GFx::AS3::SPtr<GFx::AS3::VMAbcFile>, 340>,
    ArrayDefaultPolicy>::ResizeNoConstruct(const void* pheapAddr, size_t newSize);

}  // namespace Scaleform
}   // namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_VMAbcFile_340

// @f4 0x1420cbb20  Scaleform/kernel/sf_array.h:176
namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_VMAppDomain {
namespace Scaleform {
typedef unsigned __int64 UPInt;

struct AllocInfo
{
    AllocInfo(unsigned statId) : StatId(statId) {}
    unsigned StatId;
};

// Only the slots this function calls are named.
class MemoryHeap
{
public:
    virtual void Virtual00();
    virtual void Virtual01();
    virtual void Virtual02();
    virtual void Virtual03();
    virtual void Virtual04();
    virtual void Virtual05();
    virtual void Virtual06();
    virtual void Virtual07();
    virtual void Virtual08();
    virtual void Virtual09();
    virtual void* Alloc(UPInt size, const AllocInfo* info);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void Virtual13();
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info);
};

}

// Scaleform::Memory::pGlobalHeap (no symbol in the shared map)
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {

struct ArrayDefaultPolicy
{
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return false; }
    UPInt GetGranularity() const { return 4; }
    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, UPInt newCapacity);
    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize);

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};
}

namespace Scaleform {
template <class T, int SID>
struct AllocatorLH
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        AllocInfo info(SID);
        return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(pheapAddr, size, &info);
    }
    static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
    static void DestructArray(T* p, UPInt count)
    {
        p += count - 1;
        for (UPInt i = 0; i < count; ++i, --p)
            p->~T();
    }
};
}

namespace Scaleform {
namespace GFx {
namespace AS3 {
template <class T>
class SPtr
{
public:
    ~SPtr()
    {
        if (pObject) {
            if ((UPInt)pObject & 1)
                pObject = (T*)((UPInt)pObject - 1);
            else
                pObject->Release();
        }
    }

private:
    T* pObject;
};

template <int Stat>
class RefCountCollector;

template <int Stat>
class RefCountBaseGC
{
public:
    enum { Mask = 0x3FFFFF };

    virtual ~RefCountBaseGC();
    void Release() const
    {
        if ((RefCount & Mask) == 0)
            return;
        --RefCount;
        ReleaseInternal();
    }

private:
    void ReleaseInternal() const;

    union {
        RefCountCollector<Stat>* _pRCC;
        UPInt pRCCRaw;
    };
    union {
        const RefCountBaseGC* pNext;
        const RefCountBaseGC* pNextRoot;
    };
    union {
        const RefCountBaseGC* pPrev;
        const RefCountBaseGC* pPrevRoot;
    };
    mutable unsigned long RefCount;
};

// Only the base this function needs.
class GASRefCountBase : public Scaleform::GFx::AS3::RefCountBaseGC<328>
{
};

// Only the base this function needs.
class VMAppDomain : public Scaleform::GFx::AS3::GASRefCountBase
{
};
}
}
}

namespace Scaleform {
// src: PC_PDB_2019 0x1420cbb20
template <>
void ArrayDataBase<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::VMAppDomain>, AllocatorLH<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::VMAppDomain>, 329>, ArrayDefaultPolicy>::ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
{
    typedef AllocatorLH<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::VMAppDomain>, 329> Allocator;
    UPInt oldSize = Size;
    if (newSize < oldSize) {
        Allocator::DestructArray(Data + newSize, oldSize - newSize);
        if (newSize < (Policy.GetCapacity() >> 1))
            Reserve(pheapAddr, newSize);
    } else if (newSize > Policy.GetCapacity()) {
        Reserve(pheapAddr, newSize + (newSize >> 2));
    }
    Size = newSize;
}
}
}   // namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_VMAppDomain

// @f4 0x1420cbbf0  Scaleform/kernel/sf_array.h:176
namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_GFx_AS3_SPtr_Instances_fl_XML_AllocatorLH {
namespace Scaleform {
typedef unsigned __int64 UPInt;

struct AllocInfo
{
    AllocInfo(unsigned statId) : StatId(statId) {}
    unsigned StatId;
};

// Only the slots this function calls are named.
class MemoryHeap
{
public:
    virtual void Virtual00();
    virtual void Virtual01();
    virtual void Virtual02();
    virtual void Virtual03();
    virtual void Virtual04();
    virtual void Virtual05();
    virtual void Virtual06();
    virtual void Virtual07();
    virtual void Virtual08();
    virtual void Virtual09();
    virtual void* Alloc(UPInt size, const AllocInfo* info);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void Virtual13();
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info);
};

}

// Scaleform::Memory::pGlobalHeap (no symbol in the shared map)
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {

struct ArrayDefaultPolicy
{
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return false; }
    UPInt GetGranularity() const { return 4; }
    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, UPInt newCapacity);
    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize);

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};
}

namespace Scaleform {
template <class T, int SID>
struct AllocatorLH
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        AllocInfo info(SID);
        return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(pheapAddr, size, &info);
    }
    static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
    static void DestructArray(T* p, UPInt count)
    {
        p += count - 1;
        for (UPInt i = 0; i < count; ++i, --p)
            p->~T();
    }
};
}

namespace Scaleform {
namespace GFx {
namespace AS3 {
template <class T>
class SPtr
{
public:
    ~SPtr()
    {
        if (pObject) {
            if ((UPInt)pObject & 1)
                pObject = (T*)((UPInt)pObject - 1);
            else
                pObject->Release();
        }
    }

private:
    T* pObject;
};

template <int Stat>
class RefCountCollector;

template <int Stat>
class RefCountBaseGC
{
public:
    enum { Mask = 0x3FFFFF };

    virtual ~RefCountBaseGC();
    void Release() const
    {
        if ((RefCount & Mask) == 0)
            return;
        --RefCount;
        ReleaseInternal();
    }

private:
    void ReleaseInternal() const;

    union {
        RefCountCollector<Stat>* _pRCC;
        UPInt pRCCRaw;
    };
    union {
        const RefCountBaseGC* pNext;
        const RefCountBaseGC* pNextRoot;
    };
    union {
        const RefCountBaseGC* pPrev;
        const RefCountBaseGC* pPrevRoot;
    };
    mutable unsigned long RefCount;
};

// Only the base this function needs.
class GASRefCountBase : public Scaleform::GFx::AS3::RefCountBaseGC<328>
{
};

// Only the base this function needs.
class Object : public Scaleform::GFx::AS3::GASRefCountBase
{
};

// Only the base this function needs.
class Instance : public Scaleform::GFx::AS3::Object
{
};
}
}
}

namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Instances {
namespace fl {
// Only the base this function needs.
class Object : public Scaleform::GFx::AS3::Instance
{
};

// Only the base this function needs.
class XML : public Scaleform::GFx::AS3::Instances::fl::Object
{
};
}
}
}
}
}

namespace Scaleform {
// src: PC_PDB_2019 0x1420cbbf0
template <>
void ArrayDataBase<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::XML>, AllocatorLH<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::XML>, 2>, ArrayDefaultPolicy>::ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
{
    typedef AllocatorLH<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::XML>, 2> Allocator;
    UPInt oldSize = Size;
    if (newSize < oldSize) {
        Allocator::DestructArray(Data + newSize, oldSize - newSize);
        if (newSize < (Policy.GetCapacity() >> 1))
            Reserve(pheapAddr, newSize);
    } else if (newSize > Policy.GetCapacity()) {
        Reserve(pheapAddr, newSize + (newSize >> 2));
    }
    Size = newSize;
}
}
}   // namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_GFx_AS3_SPtr_Instances_fl_XML_AllocatorLH

// @f4 0x1420cbcc0  Scaleform/kernel/sf_array.h:176
namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_WeakPtr_DisplayObject {
// Scaleform array storage (SF_Array.h): resizing an array without constructing new elements; shrinking destroys
// the dropped elements (last first) and may release memory, growing reserves 25% extra.

namespace Scaleform {

typedef unsigned __int64 UPInt;

struct AllocInfo
{
    AllocInfo(unsigned statId = 0) : StatId(statId) {}
    unsigned StatId;
};

class MemoryHeap
{
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void* Alloc(UPInt size, const AllocInfo* info = 0);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void* AllocAligned(UPInt size, UPInt align, const AllocInfo* info = 0);
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info = 0);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Memory::pGlobalHeap

class Memory
{
public:
    static void* AllocAutoHeap(const void* p, UPInt size, const AllocInfo& info)
    {
        return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(p, size, &info);
    }
    static void* Alloc(UPInt size, const AllocInfo& info) { return Scaleform_Memory_pGlobalHeap->Alloc(size, &info); }
    static void* AllocInHeap(MemoryHeap* heap, UPInt size, const AllocInfo& info) { return heap->Alloc(size, &info); }
    static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};

class RefCountNTSImpl
{
public:
    void Release() const;
};

template <class C>
class Ptr
{
public:
    ~Ptr()
    {
        if (pObject)
            pObject->Release();
    }

    C* pObject;
};

template <class T, int SID = 2>
struct AllocatorGH
{
    static void* Alloc(const void*, UPInt size) { return Memory::Alloc(size, AllocInfo(SID)); }
    static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
    static void Free(void* p) { Memory::Free(p); }
    static bool IsMovable() { return true; }
    static void Destruct(T* p) { p->~T(); }
    static void DestructArray(T* p, UPInt count)
    {
        p += count - 1;
        for (UPInt i = 0; i < count; ++i, --p)
            p->~T();
    }
};

template <class T, int SID = 2>
struct AllocatorDH
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        return Memory::AllocInHeap((MemoryHeap*)pheapAddr, size, AllocInfo(SID));
    }
    static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
    static void Free(void* p) { Memory::Free(p); }
    static bool IsMovable() { return true; }
    static void Destruct(T* p) { p->~T(); }
    static void DestructArray(T* p, UPInt count)
    {
        p += count - 1;
        for (UPInt i = 0; i < count; ++i, --p)
            p->~T();
    }
};

template <class T, int SID = 2>
struct AllocatorLH
{
    static void* Alloc(const void* pheapAddr, UPInt size) { return Memory::AllocAutoHeap(pheapAddr, size, AllocInfo(SID)); }
    static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
    static void Free(void* p) { Memory::Free(p); }
    static bool IsMovable() { return true; }
    static void Destruct(T* p) { p->~T(); }
    static void DestructArray(T* p, UPInt count)
    {
        p += count - 1;
        for (UPInt i = 0; i < count; ++i, --p)
            p->~T();
    }
};

struct ArrayDefaultPolicy
{
    ArrayDefaultPolicy() : Capacity(0) {}
    UPInt GetGranularity() const { return 4; }
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return 0; }

    UPInt Capacity;
};

template <int MinCapacity = 0, int Granularity = 4, int NeverShrink = 0>
struct ArrayConstPolicy
{
    ArrayConstPolicy() : Capacity(0) {}
    UPInt GetGranularity() const { return Granularity; }
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return NeverShrink != 0; }

    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, UPInt newCapacity)
    {
        if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
            return;

        if (newCapacity == 0)
        {
            if (Data)
            {
                Allocator::Free(Data);
                Data = 0;
            }
            Policy.SetCapacity(0);
        }
        else
        {
            UPInt gran = Policy.GetGranularity();
            newCapacity = (newCapacity + gran - 1) / gran * gran;
            if (Data)
            {
                Data = (T*)Allocator::Realloc(Data, sizeof(T) * newCapacity);
            }
            else
            {
                Data = (T*)Allocator::Alloc(pheapAddr, sizeof(T) * newCapacity);
            }
            Policy.SetCapacity(newCapacity);
        }
    }

    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
    {
        UPInt oldSize = Size;
        if (newSize < oldSize)
        {
            Allocator::DestructArray(Data + newSize, oldSize - newSize);
            if (newSize < (Policy.GetCapacity() >> 1))
                Reserve(pheapAddr, newSize);
        }
        else if (newSize > Policy.GetCapacity())
        {
            Reserve(pheapAddr, newSize + (newSize >> 2));
        }
        Size = newSize;
    }

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};

class WeakPtrProxy
{
public:
    void Release()
    {
        if (--RefCount == 0)
            Memory::Free(this);
    }

    int RefCount;
    void* pObject;
};

template <class C>
class WeakPtr
{
public:
    Ptr<WeakPtrProxy> pProxy;
};

namespace GFx { class DisplayObject; }

// src: PC_PDB_2019 0x1420cbcc0
template void ArrayDataBase<WeakPtr<GFx::DisplayObject>, AllocatorLH<WeakPtr<GFx::DisplayObject>, 2>, ArrayDefaultPolicy>::ResizeNoConstruct(const void* pheapAddr, UPInt newSize);

}
}   // namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_WeakPtr_DisplayObject

// @f4 0x1420cbd80  Scaleform/kernel/sf_array.h:176
namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_ASString_323 {
// Scaleform::ArrayDataBase<GFx::ASString, AllocatorLH<GFx::ASString, 323>, ArrayDefaultPolicy>::ResizeNoConstruct
// src: PC_PDB_2019 0x1420cbd80 (Scaleform/GFx/AS3/AS3_All.cpp); body as in the Scaleform SDK (SF_ArrayBase.h).

namespace Scaleform
{
    typedef size_t UPInt;

    namespace GFx
    {
        // src: Scaleform SDK (ASStringNode, reduced)
        class ASStringNode
        {
        public:
            void AddRef() { ++RefCount; }
            void Release()
            {
                if (--RefCount == 0)
                    ReleaseNode();
            }
            void ReleaseNode();

            const char* pData;          // 00
            void* pManager;             // 08
            ASStringNode* pNextAlloc;   // 10
            unsigned int RefCount;      // 18
        };

        // src: Scaleform SDK (ASString, reduced)
        class ASString
        {
        public:
            ~ASString() { pNode->Release(); }

            ASStringNode* pNode;
        };
    }

    // src: Scaleform SDK (AllocatorBaseLH / AllocatorLH, reduced)
    template <class T, int SID>
    struct AllocatorLH
    {
        static void DestructArray(T* p, UPInt count)
        {
            p += count - 1;
            for (UPInt i = 0; i < count; ++i, --p)
                p->~T();
        }
    };

    // src: Scaleform SDK (ArrayDefaultPolicy)
    struct ArrayDefaultPolicy
    {
        UPInt GetCapacity() const { return Capacity; }

        UPInt Capacity;
    };

    // src: Scaleform SDK (ArrayDataBase, reduced)
    template <class T, class Allocator, class SizePolicy>
    struct ArrayDataBase
    {
        void Reserve(const void* pheapAddr, UPInt newCapacity);

        void ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
        {
            UPInt oldSize = Size;

            if (newSize < oldSize)
            {
                Allocator::DestructArray(Data + newSize, oldSize - newSize);
                if (newSize < (Policy.GetCapacity() >> 1))
                {
                    Reserve(pheapAddr, newSize);
                }
            }
            else if (newSize > Policy.GetCapacity())
            {
                Reserve(pheapAddr, newSize + (newSize >> 2));
            }
            Size = newSize;
        }

        T* Data;             // 00
        UPInt Size;          // 08
        SizePolicy Policy;   // 10
    };

    template void ArrayDataBase<GFx::ASString, AllocatorLH<GFx::ASString, 323>, ArrayDefaultPolicy>::ResizeNoConstruct(const void*, UPInt);
}
}   // namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_ASString_323

// @f4 0x1420cbe30  Scaleform/kernel/sf_array.h:176
namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_ExceptionInfo {
extern "C" void Scaleform_ArrayDataBase_Reserve_ExceptionInfo(ArrData* self, void* heap, uint64_t newCap);

void target(ArrData* self, void* pheapAddr, uint64_t newSize) {
    if (newSize < self->size) {
        if (newSize < (self->cap >> 1)) {
            Scaleform_ArrayDataBase_Reserve_ExceptionInfo(self, pheapAddr, newSize);
        }
    } else if (newSize > self->cap) {
        Scaleform_ArrayDataBase_Reserve_ExceptionInfo(self, pheapAddr, newSize + (newSize >> 2));
    }
    self->size = newSize;
}
}   // namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_ExceptionInfo

// @f4 0x1420cbe90  Scaleform/kernel/sf_array.h:176
namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_AS3_Multiname {
// src: PC_PDB_2019 0x1420cbe90
// Scaleform ArrayDataBase<AS3::Multiname>::ResizeNoConstruct: shrinking destroys the dropped multinames
// (last first) and gives memory back once under half the capacity; growing past the capacity reserves 25% extra;
// then the size is set.

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
class Multiname
{
public:
    ~Multiname();

    uint8_t data[0x30];
};
}
}

template <class T, int SID>
struct AllocatorLH
{
    static void DestructArray(T* p, unsigned __int64 count)
    {
        p += count - 1;
        for (unsigned __int64 i = 0; i < count; ++i, --p)
            p->~T();
    }
};

struct ArrayDefaultPolicy
{
    unsigned __int64 GetCapacity() const { return Capacity; }

    unsigned __int64 Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, unsigned __int64 newCapacity);
    void ResizeNoConstruct(const void* pheapAddr, unsigned __int64 newSize);

    T* Data;
    unsigned __int64 Size;
    SizePolicy Policy;
};

typedef GFx::AS3::Multiname StrokeStyle;

template <>
void ArrayDataBase<StrokeStyle, AllocatorLH<StrokeStyle, 2>, ArrayDefaultPolicy>::ResizeNoConstruct(
    const void* pheapAddr, unsigned __int64 newSize)
{
    unsigned __int64 oldSize = Size;
    if (newSize < oldSize)
    {
        AllocatorLH<StrokeStyle, 2>::DestructArray(Data + newSize, oldSize - newSize);
        if (newSize < (Policy.GetCapacity() >> 1))
            Reserve(pheapAddr, newSize);
    }
    else if (newSize > Policy.GetCapacity())
    {
        Reserve(pheapAddr, newSize + (newSize >> 2));
    }
    Size = newSize;
}
}
}   // namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_AS3_Multiname

// @f4 0x1420cbf50  Scaleform/kernel/sf_array.h:176
namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_AS3_All {
// src: PC_PDB_2019 0x1420cbf50
// Scaleform ArrayDataBase<AS3::Value, AllocatorDH>::ResizeNoConstruct: shrinking destroys the dropped values
// and gives memory back once under half the capacity; growing past the capacity reserves 25% extra; then the size
// is set.

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
class Value
{
public:
    uint8_t data[0x20];
};
}
}

template <class T>
struct ConstructorMov
{
    static void DestructArray(T* p, unsigned __int64 count);
};

template <class T, int SID>
struct AllocatorDH : ConstructorMov<T>
{
};

struct ArrayDefaultPolicy
{
    unsigned __int64 GetCapacity() const { return Capacity; }

    unsigned __int64 Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, unsigned __int64 newCapacity);
    void ResizeNoConstruct(const void* pheapAddr, unsigned __int64 newSize);

    T* Data;
    unsigned __int64 Size;
    SizePolicy Policy;
};

typedef GFx::AS3::Value StrokeStyle;

template <>
void ArrayDataBase<StrokeStyle, AllocatorDH<StrokeStyle, 2>, ArrayDefaultPolicy>::ResizeNoConstruct(
    const void* pheapAddr, unsigned __int64 newSize)
{
    unsigned __int64 oldSize = Size;
    if (newSize < oldSize)
    {
        AllocatorDH<StrokeStyle, 2>::DestructArray(Data + newSize, oldSize - newSize);
        if (newSize < (Policy.GetCapacity() >> 1))
            Reserve(pheapAddr, newSize);
    }
    else if (newSize > Policy.GetCapacity())
    {
        Reserve(pheapAddr, newSize + (newSize >> 2));
    }
    Size = newSize;
}
}
}   // namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_AS3_All

// @f4 0x1420cbff0  Scaleform/kernel/sf_array.h:176
namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_Value_AllocatorGH {
// src: PC_PDB_2019 0x1420cbff0
// Scaleform ArrayDataBase<AS3::Value, AllocatorGH>::ResizeNoConstruct: shrinking destroys the dropped values
// and gives memory back once under half the capacity; growing past the capacity reserves 25% extra; then the size
// is set.

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
class Value
{
public:
    uint8_t data[0x20];
};
}
}

template <class T>
struct ConstructorMov
{
    static void DestructArray(T* p, unsigned __int64 count);
};

template <class T, int SID>
struct AllocatorGH : ConstructorMov<T>
{
};

struct ArrayDefaultPolicy
{
    unsigned __int64 GetCapacity() const { return Capacity; }

    unsigned __int64 Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, unsigned __int64 newCapacity);
    void ResizeNoConstruct(const void* pheapAddr, unsigned __int64 newSize);

    T* Data;
    unsigned __int64 Size;
    SizePolicy Policy;
};

typedef GFx::AS3::Value StrokeStyle;

template <>
void ArrayDataBase<StrokeStyle, AllocatorGH<StrokeStyle, 2>, ArrayDefaultPolicy>::ResizeNoConstruct(
    const void* pheapAddr, unsigned __int64 newSize)
{
    unsigned __int64 oldSize = Size;
    if (newSize < oldSize)
    {
        AllocatorGH<StrokeStyle, 2>::DestructArray(Data + newSize, oldSize - newSize);
        if (newSize < (Policy.GetCapacity() >> 1))
            Reserve(pheapAddr, newSize);
    }
    else if (newSize > Policy.GetCapacity())
    {
        Reserve(pheapAddr, newSize + (newSize >> 2));
    }
    Size = newSize;
}
}
}   // namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_Value_AllocatorGH

// @f4 0x1420cc090  Scaleform/kernel/sf_array.h:176
namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_AS3_Value {
// src: PC_PDB_2019 0x1420cc090
// Scaleform ArrayDataBase<Value, AllocatorLH>::ResizeNoConstruct: shrinking destroys the dropped elements
// and gives memory back once under half the capacity; growing past the capacity reserves 25% extra; then the size
// is set.

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
class Value
{
public:
    uint8_t data[0x20];
};
}
}

template <class T>
struct ConstructorMov
{
    static void DestructArray(T* p, unsigned __int64 count);
};

template <class T, int SID>
struct AllocatorLH : ConstructorMov<T>
{
};

struct ArrayDefaultPolicy
{
    unsigned __int64 GetCapacity() const { return Capacity; }

    unsigned __int64 Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, unsigned __int64 newCapacity);
    void ResizeNoConstruct(const void* pheapAddr, unsigned __int64 newSize);

    T* Data;
    unsigned __int64 Size;
    SizePolicy Policy;
};

typedef GFx::AS3::Value StrokeStyle;

template <>
void ArrayDataBase<StrokeStyle, AllocatorLH<StrokeStyle, 2>, ArrayDefaultPolicy>::ResizeNoConstruct(
    const void* pheapAddr, unsigned __int64 newSize)
{
    unsigned __int64 oldSize = Size;
    if (newSize < oldSize)
    {
        AllocatorLH<StrokeStyle, 2>::DestructArray(Data + newSize, oldSize - newSize);
        if (newSize < (Policy.GetCapacity() >> 1))
            Reserve(pheapAddr, newSize);
    }
    else if (newSize > Policy.GetCapacity())
    {
        Reserve(pheapAddr, newSize + (newSize >> 2));
    }
    Size = newSize;
}
}
}   // namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_AS3_Value

// @f4 0x1420cc130  Scaleform/kernel/sf_array.h:176
namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_Value_331 {
namespace Scaleform {

template <class T, int N> struct AllocatorLH {};
struct ArrayDefaultPolicy { uint64_t Capacity; };

namespace GFx { namespace AS3 {
class Value { public: char data[0x20]; };
} }

template <class T>
struct ConstructorMov
{
    static void DestructArray(T* p, uint64_t count);
};

template <class T, class A, class P>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, uint64_t newCapacity);
    void ResizeNoConstruct(const void* pheapAddr, uint64_t newSize);
    T* Data;
    uint64_t Size;
    P Policy;
};

// src: PC_PDB_2019 0x1420cc130
template <>
void ArrayDataBase<GFx::AS3::Value, AllocatorLH<GFx::AS3::Value, 331>, ArrayDefaultPolicy>::ResizeNoConstruct(const void* pheapAddr, uint64_t newSize)
{
    uint64_t oldSize = Size;
    if (newSize < oldSize)
    {
        ConstructorMov<GFx::AS3::Value>::DestructArray(Data + newSize, oldSize - newSize);
        if (newSize < (Policy.Capacity >> 1))
            Reserve(pheapAddr, newSize);
    }
    else if (newSize > Policy.Capacity)
    {
        Reserve(pheapAddr, newSize + (newSize >> 2));
    }
    Size = newSize;
}

}
}   // namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_Value_331

// @f4 0x1420cc1d0  Scaleform/kernel/sf_array.h:176
namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_Value_AllocatorGH_CPP {
namespace Scaleform {
typedef unsigned __int64 UPInt;
struct ArrayDefaultPolicy {
    UPInt GetCapacity() const { return Capacity; }
    UPInt Capacity;
};
template <class T>
class ConstructorCPP {
public:
    static void DestructArray(T* p, UPInt count);
};
template <class T, int SID>
struct AllocatorGH_CPP : public ConstructorCPP<T> {};
template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase {
    void Reserve(const void* pheapAddr, UPInt newCapacity);
    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize);
    T* Data;
    UPInt Size;
    SizePolicy Policy;
};
namespace GFx { class Value {
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
}; }
}

using namespace Scaleform;

// src: PC_PDB_2019 0x1420cc1d0
template <>
void ArrayDataBase<GFx::Value, AllocatorGH_CPP<GFx::Value, 2>, ArrayDefaultPolicy>::ResizeNoConstruct(const void* pheapAddr, UPInt newSize) {
    UPInt oldSize = Size;
    if (newSize < oldSize) {
        AllocatorGH_CPP<GFx::Value, 2>::DestructArray(Data + newSize, oldSize - newSize);
        if (newSize < (Policy.GetCapacity() >> 1))
            Reserve(pheapAddr, newSize);
    } else if (newSize > Policy.GetCapacity()) {
        Reserve(pheapAddr, newSize + (newSize >> 2));
    }
    Size = newSize;
}
}   // namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_Value_AllocatorGH_CPP

// @f4 0x1420cc270  Scaleform/kernel/sf_array.h:176
namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_AllocatorDH_POD_328 {
extern "C" void Scaleform_ArrayDataBase_Reserve_AllocatorDH_POD_328(ArrData* self, void* heap, uint64_t newCap);

void target(ArrData* self, void* pheapAddr, uint64_t newSize) {
    if (newSize < self->size) {
        if (newSize < (self->cap >> 1)) {
            Scaleform_ArrayDataBase_Reserve_AllocatorDH_POD_328(self, pheapAddr, newSize);
        }
    } else if (newSize > self->cap) {
        Scaleform_ArrayDataBase_Reserve_AllocatorDH_POD_328(self, pheapAddr, newSize + (newSize >> 2));
    }
    self->size = newSize;
}
}   // namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_AllocatorDH_POD_328

// @f4 0x1420cc2d0  Scaleform/kernel/sf_array.h:176
namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_AllocatorLH_POD_338 {
extern "C" void Scaleform_ArrayDataBase_Reserve_AllocatorLH_POD_338(ArrData* self, void* heap, uint64_t newCap);

void target(ArrData* self, void* pheapAddr, uint64_t newSize) {
    if (newSize < self->size) {
        if (newSize < (self->cap >> 1)) {
            Scaleform_ArrayDataBase_Reserve_AllocatorLH_POD_338(self, pheapAddr, newSize);
        }
    } else if (newSize > self->cap) {
        Scaleform_ArrayDataBase_Reserve_AllocatorLH_POD_338(self, pheapAddr, newSize + (newSize >> 2));
    }
    self->size = newSize;
}
}   // namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_AllocatorLH_POD_338

// @f4 0x1420cc330  Scaleform/gfx/GFx_PlayerImpl.h:436
namespace ns_Scaleform_GFx_MovieImpl_ReturnValueHolder_ResizeStringArray {
struct Object;


struct ValueArray
{
    ASStringNode** data;
    uint64_t count;
    uint64_t unk10;
    ASStringNode* object;
};

struct ReturnValueHolder
{
    uint64_t CharBuffer;
    uint64_t unk08;
    ValueArray StringArray;
    void ResizeStringArray(uint32_t requestedCount);
};
void Scaleform_ArrayDataBase_ResizeNoConstruct_ASString_323(Object*,Object*,uint64_t);

void ReturnValueHolder::ResizeStringArray(uint32_t n)
{
    ValueArray* array = &StringArray;
    uint64_t size = array->count;
    if (n < 1)
        n = 1;
    uint64_t count = n;
    Scaleform_ArrayDataBase_ResizeNoConstruct_ASString_323((Object*)array, (Object*)array, n);
    if (count > size)
    {
        ASStringNode** dest = array->data + size;
        count -= size;
        if (count != 0)
        {
            do
            {
                if (dest != 0)
                {
                    ASStringNode* object = array->object;
                    *dest = object;
                    ++object->RefCount;
                }
                ++dest;
                --count;
            } while (count != 0);
        }
    }
}
}   // namespace ns_Scaleform_GFx_MovieImpl_ReturnValueHolder_ResizeStringArray

// @f4 0x1420cc770  Scaleform/gfx/as3/as3_vm.cpp:2201
void Scaleform_GFx_AS3_MultinameHash_Add(uint64_t, int64_t, uint64_t, uint64_t);
int64_t Scaleform_GFx_AS3_MultinameHash_Get_ASString(int64_t *a1,uint64_t *a2,uint64_t a3);
int64_t Scaleform_GFx_AS3_VMAppDomain_GetClassTrait_ASString(void *a1);
uint64_t Scaleform_GFx_AS3_Instances_fl_GlobalObjectCPP_GetClassTraits(int64_t a1,uint64_t * __restrict a2,int64_t a3);

int64_t Scaleform_GFx_AS3_VM_Resolve2ClassTraits_ASString(int64_t self,uint64_t name,uint64_t ns,int64_t appDomain)
{
  int64_t *pl1;
  int64_t classTraits;
  int64_t h20;
  void *domainPtr = *(void **)(appDomain + 0x28);

  if ((((domainPtr != 0) && (pl1 = (int64_t *)Scaleform_GFx_AS3_VMAppDomain_GetClassTrait_ASString(domainPtr), pl1 != (int64_t *)0x0)) || (pl1 = (int64_t *)Scaleform_GFx_AS3_MultinameHash_Get_ASString((int64_t *)(appDomain + 0x30),(uint64_t *)(name),ns), pl1 != (int64_t *)0x0 )) && (*pl1)) {
    return *pl1;
  }
  classTraits = Scaleform_GFx_AS3_Instances_fl_GlobalObjectCPP_GetClassTraits(*(uint64_t *)(0x290 + self),(uint64_t *)(name),ns);
  if (!classTraits) {
    return classTraits;
  }
  h20 = classTraits;
  Scaleform_GFx_AS3_MultinameHash_Add(*(int64_t *)(0x198 + self) + 0x30,name,ns,(uint64_t)(&h20));
  return classTraits;
}

// @f4 0x1420ccf40  Scaleform/gfx/GFx_DisplayObject.h:557
// Empty stub: returns immediately without touching any state.
void Scaleform_GFx_DisplayObjectBase_Restart() {
}

// @f4 0x1420cd1f0  Scaleform/render/render_shapedatadefs.h:240
// Empty stub: returns immediately without touching any state.
void Scaleform_Render_ShapeDataInterface_Rewind() {
}

// @f4 0x1420cd200  Scaleform/kernel/sf_hash.h:82
uint64_t Scaleform_FixedSizeHash_unsigned_long_SDBM_Hash(const void* object, uint64_t count, uint64_t hash)
{
    while (count != 0) {
        uint8_t value = static_cast<const uint8_t*>(object)[--count];
        hash = hash * 0x1003f + value;
    }
    return hash;
}

// @f4 0x1420cd230  Scaleform/kernel/sf_hash.h:82
uint64_t Scaleform_FixedSizeHash_Scaleform_GFx_AS3_GASRefCountBase_SDBM_Hash(const void* object, uint64_t count, uint64_t hash)
{
    while (count != 0) {
        uint8_t value = static_cast<const uint8_t*>(object)[--count];
        hash = hash * 0x1003f + value;
    }
    return hash;
}

// @f4 0x1420cd260  Scaleform/kernel/sf_hash.h:82
uint64_t Scaleform_FixedSizeHash_SDBM_Hash_AbcMultinameHash(const void* object, uint64_t count, uint64_t hash)
{
    while (count != 0) {
        uint8_t value = static_cast<const uint8_t*>(object)[--count];
        hash = hash * 0x1003f + value;
    }
    return hash;
}

// @f4 0x1420cd290  Scaleform/kernel/sf_hash.h:82
uint64_t Scaleform_FixedSizeHash_SDBM_Hash_GASRefCountBase(const void* object, uint64_t count, uint64_t hash)
{
    while (count != 0) {
        uint8_t value = static_cast<const uint8_t*>(object)[--count];
        hash = hash * 0x1003f + value;
    }
    return hash;
}

// @f4 0x1420cd2c0  Scaleform/kernel/sf_hash.h:82
uint64_t Scaleform_FixedSizeHash_SDBM_Hash_GlobalObjectScript(const void* object, uint64_t count, uint64_t hash)
{
    while (count != 0) {
        uint8_t value = static_cast<const uint8_t*>(object)[--count];
        hash = hash * 0x1003f + value;
    }
    return hash;
}

// @f4 0x1420cd2f0  Scaleform/kernel/sf_hash.h:82
uint64_t Scaleform_FixedSizeHash_Scaleform_GFx_ASString_SDBM_Hash(const void* object, uint64_t count, uint64_t hash)
{
    while (count != 0) {
        uint8_t value = static_cast<const uint8_t*>(object)[--count];
        hash = hash * 0x1003f + value;
    }
    return hash;
}

// @f4 0x1420cd320  Scaleform/kernel/sf_hash.h:82
uint64_t Scaleform_FixedSizeHash_Scaleform_GFx_AS3_Abc_MbiInd_SDBM_Hash(const void* object, uint64_t count, uint64_t hash)
{
    while (count != 0) {
        uint8_t value = static_cast<const uint8_t*>(object)[--count];
        hash = hash * 0x1003f + value;
    }
    return hash;
}

// @f4 0x1420cd350  Scaleform/gfx/as3/as3_value.cpp:1295
uint64_t Scaleform_GFx_AS3_Value_HashFunctor_SDBM_Hash(const void* object, uint64_t count, uint64_t hash)
{
    while (count != 0) {
        uint8_t value = static_cast<const uint8_t*>(object)[--count];
        hash = hash * 0x1003f + value;
    }
    return hash;
}

// @f4 0x1420cd710  Scaleform/kernel/SF_Std.h:47
void itoa_s(void*, void*);

void* Scaleform_SFitoa(void* apArg1, void* apArg2)
{
    itoa_s(apArg1, apArg2);
    return apArg2;
}

// @f4 0x1420cd730  Scaleform/kernel/SF_Std.h:286
extern "C" int _vsnprintf_s(char* buffer, size_t sizeOfBuffer, size_t count, const char* format, va_list args);

int64_t Scaleform_SFsprintf(char* buffer, size_t bufferSize, const char* format, ...)
{
    va_list args;
    va_start(args, format);
    int result = _vsnprintf_s(buffer, bufferSize, (size_t)-1, format, args);
    va_end(args);

    if (result == -1) {
        buffer[bufferSize - 1] = 0;
        return (int64_t)(bufferSize - 1);
    }
    return result;
}

// @f4 0x1420cd7d0  Scaleform/gfx/as3/as3_gc.h:215
namespace ns_Scaleform_GFx_AS3_RefCountBaseGC_328_ScanInUseCall {
namespace Scaleform { namespace GFx { namespace AS3 {

template<int SIZE> class RefCountCollector;

template<int SIZE> class RefCountBaseGC
{
public:
    virtual ~RefCountBaseGC();

    bool IsMarked() const { return (refCount & 0x70000000) != 0; }
    void ClearMark() { refCount &= ~0x70000000; }

    uint64_t unk08;
    RefCountBaseGC* prev;           // 0x10
    RefCountBaseGC* next;           // 0x18
    union                           // 0x20
    {
        mutable unsigned int refCount;
        struct
        {
            unsigned int count : 22;
            unsigned int buffered : 1;
            unsigned int unkBit23 : 1;
            unsigned int inList : 1;
            unsigned int unkBits25 : 3;
            unsigned int state : 3;
            unsigned int unkBit31 : 1;
        } bits;
    };
};
template<int SIZE> class RefCountCollector
{
public:
    void AddToList(const RefCountBaseGC<SIZE>* object);
    void ReinsertToList(const RefCountBaseGC<SIZE>* object);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48, unk50, unk58;
    uint64_t unk60, unk68, unk70, unk78;
    RefCountBaseGC<SIZE>* currentRoot;      // 0x80
};

// Visitor of the cycle collector: gives back the reference the parent holds on the child and moves a listed child
// to the end of the current list.
void Scaleform_GFx_AS3_RefCountBaseGC_328_ScanInUseCall(RefCountCollector<328>* prcc, RefCountBaseGC<328>* const* pchild)
{
    ++(*pchild)->refCount;
    if ((*pchild)->IsMarked())
    {
        (*pchild)->ClearMark();
        RefCountBaseGC<328>* object = *pchild;
        if (object->bits.inList)
        {
            object->next->prev = object->prev;
            object->prev->next = object->next;
            object->next = prcc->currentRoot->prev->next;
            object->prev = prcc->currentRoot->prev;
            prcc->currentRoot->prev->next = object;
            prcc->currentRoot->prev = object;
        }
    }
}

} } }
}   // namespace ns_Scaleform_GFx_AS3_RefCountBaseGC_328_ScanInUseCall

// @f4 0x1420cd850  Scaleform/gfx/as3/as3_gc.h:227
namespace ns_Scaleform_GFx_AS3_RefCountBaseGC_328_ScanTempInUseCall {
namespace Scaleform { namespace GFx { namespace AS3 {

template<int SIZE> class RefCountCollector;

template<int SIZE> class RefCountBaseGC
{
public:
    virtual ~RefCountBaseGC();

    unsigned int GetState() const { return (refCount >> 28) & 7; }
    void SetState(unsigned int newState) { refCount &= 0x8fffffff; refCount |= newState << 28; }

    uint64_t unk08;
    RefCountBaseGC* prev;           // 0x10
    RefCountBaseGC* next;           // 0x18
    union                           // 0x20
    {
        mutable unsigned int refCount;
        struct
        {
            unsigned int count : 22;
            unsigned int buffered : 1;
            unsigned int unkBit23 : 1;
            unsigned int inList : 1;
            unsigned int unkBits25 : 3;
            unsigned int state : 3;
            unsigned int unkBit31 : 1;
        } bits;
    };
};
template<int SIZE> class RefCountCollector
{
public:
    void AddToList(const RefCountBaseGC<SIZE>* object);
    void ReinsertToList(const RefCountBaseGC<SIZE>* object);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48, unk50, unk58;
    uint64_t unk60, unk68, unk70, unk78;
    RefCountBaseGC<SIZE>* currentRoot;      // 0x80
};

// Visitor of the cycle collector: gives back the reference the parent holds on the child and lists a child that
// still takes part in the collection again.
void Scaleform_GFx_AS3_RefCountBaseGC_328_ScanTempInUseCall(RefCountCollector<328>* prcc, RefCountBaseGC<328>* const* pchild)
{
    ++(*pchild)->refCount;
    const unsigned int state = (*pchild)->GetState();
    if (state != 5 && state != 0)
    {
        (*pchild)->SetState(5);
        prcc->ReinsertToList(*pchild);
    }
}

} } }
}   // namespace ns_Scaleform_GFx_AS3_RefCountBaseGC_328_ScanTempInUseCall

// @f4 0x1420cd8a0  Scaleform/gfx/as3/as3_movieroot.cpp:1474
namespace ns_Scaleform_GFx_AS3_MovieRoot_ScheduleGC {
struct ASRefCountCollector
{
    uint8_t unk00[0xe0];
    uint32_t CollectionScheduledFlags;
};

struct MemoryContextImpl
{
    uint8_t unk00[0x20];
    ASRefCountCollector* ASGC;
};

struct MovieRoot
{
    uint8_t unk00[0x40];
    MemoryContextImpl* MemContext;
};

void Scaleform_GFx_AS3_MovieRoot_ScheduleGC(MovieRoot* outer, unsigned int gcFlags)
{
    switch (gcFlags)
    {
    case 0:
        gcFlags = 8;
        break;
    case 1:
        gcFlags = 0x10;
        break;
    case 2:
        gcFlags = 0x20;
        break;
    default:
        gcFlags = 0;
        break;
    }

    MemoryContextImpl* middle = outer->MemContext;
    ASRefCountCollector* inner = middle->ASGC;
    inner->CollectionScheduledFlags = (gcFlags & 0xfffffffb) | 8;
}
}   // namespace ns_Scaleform_GFx_AS3_MovieRoot_ScheduleGC

// @f4 0x1420cd8e0  Scaleform/gfx/as3/as3_socketbuffer.cpp:40
namespace ns_Scaleform_GFx_AS3_SocketBuffer_Seek {
// src: PC_PDB_2019 0x1420cd8e0
namespace Scaleform {
namespace GFx {
namespace AS3 {

class SocketBuffer {
public:
    virtual int Seek(int offset, int origin);
private:
    __int64 unk08;
    __int64 unk10;
    __int64 unk18;
    __int64 unk20;
    int readPosition;
};

int SocketBuffer::Seek(int offset, int origin) {
    readPosition = offset;
    return offset;
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_SocketBuffer_Seek

// @f4 0x1420cd8f0  Scaleform/gfx/as3/as3_socketbuffer.cpp:161
namespace ns_Scaleform_GFx_AS3_SocketBuffer_SeekToBegin {
struct SocketBuffer;

struct SocketBuffer
{
    virtual void vf0();
    virtual void GetFilePath();
    virtual void IsValid();
    virtual void IsWritable();
    virtual void Tell();
    virtual void LTell();
    virtual void GetLength();
    virtual void LGetLength();
    virtual void GetErrorCode();
    virtual void Write();
    virtual void Read();
    virtual void SkipBytes();
    virtual void BytesAvailable();
    virtual void Flush();
    virtual void Seek(int, int);
};


void Scaleform_GFx_AS3_SocketBuffer_SeekToBegin(SocketBuffer* apArg1)
{
    apArg1->Seek(0, 0);
}
}   // namespace ns_Scaleform_GFx_AS3_SocketBuffer_SeekToBegin

// @f4 0x1420cd920  Scaleform/kernel/sf_bitset.h:74
// src: reasoned (bit array: set or clear one bit of self->m_pBits[index >> 3])

struct Bits
{
    unsigned char* m_pBits;      // +0x00
};

void Scaleform_FixedBitSetBase_Scaleform_AllocatorDH_unsigned_char_341_Set(Bits* self, unsigned int index, bool set)
{
    if (set)
        self->m_pBits[index >> 3] |= (unsigned char)(1 << (index & 7));
    else
        self->m_pBits[index >> 3] &= (unsigned char)~(1 << (index & 7));
}

// @f4 0x1420cd970  Scaleform/kernel/sf_bitset.h:68
struct BitArray
{
    uint8_t* data;
};

void Scaleform_FixedBitSetBase_Scaleform_AllocatorLH_unsigned_char_323_Set(const BitArray* array, uint32_t index)
{
    array->data[index >> 3] |= static_cast<uint8_t>(1U << (index & 7));
}

// @f4 0x1420cd990  Scaleform/kernel/sf_hash.h:1295
namespace ns_Scaleform_Hash_Set_Object {
struct StackObj20
{
    void* m0; // +0x0
    void* m8; // +0x8
};

void Scaleform_HashSetBase_Set_DynAttrsKey(void*, void*, void*);

void Scaleform_Hash_Set_Object(void* apArg1, void* key, void* value)
{
    StackObj20 e;
    e.m8 = value;
    e.m0 = key;
    Scaleform_HashSetBase_Set_DynAttrsKey(apArg1, apArg1, &e);
}
}   // namespace ns_Scaleform_Hash_Set_Object

// @f4 0x1420cd9b0  Scaleform/kernel/sf_hash.h:1295
namespace ns_Scaleform_Hash_Set_MultinameHash {
struct StackObj20
{
    void* m0; // +0x0
    void* m8; // +0x8
};

struct Object;

struct Object
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
};

void Scaleform_HashSetBase_Set_MultinameHash(Object*, void*, void*);

void Scaleform_Hash_Set_MultinameHash(Object* apArg1, void* key, void* apArg3)
{
    StackObj20 e;
    e.m0 = key;
    void* value = apArg1->m8;
    e.m8 = apArg3;
    Scaleform_HashSetBase_Set_MultinameHash(apArg1, value, &e);
}
}   // namespace ns_Scaleform_Hash_Set_MultinameHash

// @f4 0x1420cd9e0  Scaleform/kernel/sf_hash.h:1295
namespace ns_Scaleform_Hash_Set_MovieImpl {
struct Node
{
    uint8_t unk00[0x18];
    int32_t refCount;
    uint32_t hash;
};

struct NodeValue
{
    Node* node;
    uint64_t value;
};

struct Entry
{
    int64_t next;
    NodeValue data;
};

struct Table
{
    uint64_t unk00;
    uint64_t mask;
    Entry entries[1];
};

struct Context
{
    Table* table;
    uint64_t Scaleform_Hash_Set_MovieImpl(Node** __restrict keyPtr, uint64_t* valuePtr) throw();
};

struct Local
{
    Node** keyPtr;
    uint64_t* valuePtr;
};

extern "C" void Scaleform_GFx_ASStringNode_ReleaseNode(Node* node);
extern "C" uint64_t Scaleform_HashSetBase_add_HashNode_GFx_ASString_AS3_All_2(Context* first, Context* second, Local* args, uint64_t hash) throw();
uint64_t Context::Scaleform_Hash_Set_MovieImpl(Node** keyPtr, uint64_t* valuePtr)
{
    Node* __restrict key = *keyPtr;
    Table* table = this->table;
    uint64_t* value = valuePtr;
    uint64_t hash = key->hash;
    Context* self = this;
    Local e;
    (&e.keyPtr)[0] = keyPtr;
    e.valuePtr = valuePtr;

    if (table == 0)
        goto fail;

    uint64_t mask = table->mask;
    uint64_t index = mask & hash;
    int64_t slot = (int64_t)index;
    Entry* entry = &table->entries[index];

    if ((&entry->next)[0] == -2)
        goto fail;

    Node* node = entry->data.node;
    if (((&node->hash)[0] & mask) != index)
        goto fail;

    for (;;)
    {
        node = entry->data.node;
        if (((&node->hash)[0] & mask) == index && node == key)
        {
            if (slot < 0)
                goto fail;
            key->refCount++;
            NodeValue* data = &table->entries[slot].data;
            Node* old = data->node;
            if (--old->refCount == 0)
                Scaleform_GFx_ASStringNode_ReleaseNode(old);
            (&data->node)[0] = key;
            uint64_t result = *value;
            (&data->value)[0] = result;
            return result;
        }
        int64_t next = (&entry->next)[0];
        if (-1 == next)
            goto fail;
        slot = next;
        entry = &*((&table->entries)[0] + next);
    }

fail:
    return Scaleform_HashSetBase_add_HashNode_GFx_ASString_AS3_All_2(self, self, &e, hash);
}
}   // namespace ns_Scaleform_Hash_Set_MovieImpl
