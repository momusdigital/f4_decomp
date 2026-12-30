// Functions of Scaleform/render/Render_DrawableImage in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include <xmmintrin.h>
#include <emmintrin.h>
#include <intrin.h>
#include <new>
#include <string.h>
#include <stddef.h>
#include "shared/ArrData.h"
#include "shared/Matrix.h"
#include "shared/ObjectSlot.h"
#include "shared/Scaleform_ArrayDataBase_GetCapacity_ButtonActionBase_Object.h"
#include "shared/Filter.h"

// @f4 0x1422d0be0  Scaleform/kernel/SF_RefCount.h:409
namespace ns_Scaleform_Ptr_Scaleform_Render_ImageBase_ctor_Render_DrawableImage {
struct RefCountVImpl {
    virtual void unk00();
    virtual void AddRef();
};

struct Source {
    RefCountVImpl* ref;
};

struct Holder {
    RefCountVImpl* ref;
};

Holder* Scaleform_Ptr_Scaleform_Render_ImageBase_ctor_Render_DrawableImage(Holder* holder, Source* src)
{
    RefCountVImpl* previous = src->ref;
    if (previous != 0)
        previous->AddRef();
    holder->ref = src->ref;
    return holder;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_Render_ImageBase_ctor_Render_DrawableImage

// @f4 0x1422d0c50  Scaleform/render/Render_DrawableImage_Queue.h:320
namespace ns_Scaleform_Render_DICommandQueue_AddCommand_DICommand_ApplyFilter {
namespace Scaleform {
namespace Render {

class Lock;

struct DICommand_SourceRect_2d0c50
{
    uint8_t pad00[0x30];
};

struct Filter;

template <class T>
struct Ptr_2d0c50
{
    T* pV;
};

struct DICommand_ApplyFilter
{
    DICommand_SourceRect_2d0c50 base;
    uint8_t pad30[0x18];
    Ptr_2d0c50<Filter> pFilter;
};

class DICommandQueue
{
public:
    bool AddCommand(const DICommand_ApplyFilter& src) throw();

private:
    uint8_t pad00[0x70];
    Lock* QueueLock;
    uint8_t pad78[0x68];
};

}
}

extern "C" void* Scaleform_Render_DICommandQueue_allocCommandFromPage(void* queue, unsigned int size, void* lock) throw();
extern "C" void Scaleform_Render_DICommand_SourceRect_ctor_DICommand_SourceRect(void* command, const void* src) throw();
extern "C" void Scaleform_RefCountImpl_AddRef(void* obj) throw();

extern char Scaleform_Render_DICommand_ApplyFilter_vftable;

// src: PC_PDB_2019 0x1422d0c50
bool Scaleform::Render::DICommandQueue::AddCommand(const Scaleform::Render::DICommand_ApplyFilter& src) throw()
{
    void* command = Scaleform_Render_DICommandQueue_allocCommandFromPage(this, 0x38, &QueueLock);
    if (command != 0) {
        Scaleform_Render_DICommand_SourceRect_ctor_DICommand_SourceRect(command, &src);
        *(void**)command = &Scaleform_Render_DICommand_ApplyFilter_vftable;
        void* filter = *(void**)((uint8_t*)&src + 0x30);
        if (filter != 0) {
            Scaleform_RefCountImpl_AddRef(filter);
        }
        *(void**)((uint8_t*)command + 0x30) = *(void**)((uint8_t*)&src + 0x30);
        return true;
    }
    return false;
}
}   // namespace ns_Scaleform_Render_DICommandQueue_AddCommand_DICommand_ApplyFilter

// @f4 0x1422d0cc0  Scaleform/render/Render_DrawableImage_Queue.h:320
namespace ns_Scaleform_Render_DICommandQueue_AddCommand_DICommand_Clear {
namespace Scaleform {

class Lock {
public:
    char data[0x28];
};

struct RefObj {
    virtual void v0();
    virtual void AddRef();      // src: reasoned
};

namespace Render {

extern char Scaleform_Render_DICommand_vftable[];   // src: reasoned
extern char Scaleform_Render_DICommand_Clear_vftable[];   // src: reasoned

struct DICommand_Clear {
    void* vtbl;
    RefObj* pTexture; unsigned FillColor;
    DICommand_Clear(const DICommand_Clear& src) throw()
    {
        vtbl = Scaleform_Render_DICommand_vftable;
        if (src.pTexture) {
            src.pTexture->AddRef();
        }
        pTexture = src.pTexture;
        vtbl = Scaleform_Render_DICommand_Clear_vftable;
        FillColor = src.FillColor;
    }
};

class DICommandQueue {
public:
    void* Scaleform_Render_DICommandQueue_allocCommandFromPage(unsigned size, Lock* lock) throw();   // src: PDB

    char pad[0x70];
    Lock QueueLock;
};

}

// src: PC_PDB_2019 0x1422d0cc0
bool Scaleform_Render_DICommandQueue_AddCommand_DICommand_Clear(Render::DICommandQueue* queue, const Render::DICommand_Clear& src)
{
    void* mem = queue->Scaleform_Render_DICommandQueue_allocCommandFromPage(sizeof(Render::DICommand_Clear), &queue->QueueLock);
    if (mem) {
        new (mem) Render::DICommand_Clear(src);
        return true;
    }
    return false;
}

}
}   // namespace ns_Scaleform_Render_DICommandQueue_AddCommand_DICommand_Clear

// @f4 0x1422d0d40  Scaleform/render/Render_DrawableImage_Queue.h:320
namespace ns_Scaleform_Render_DICommandQueue_AddCommand_DICommand_Compare {
// Stand-ins for the render module's own headers: the layouts this function depends on.
// src: PC_PDB_2019 (class layouts from the symbols of the 2019 development build)

namespace Scaleform {

// The platform mutex the queue guards its command sets with.
class Mutex
{
public:
    Mutex();
    ~Mutex();
    void DoLock();
    void Unlock();
private:
    void*    OSMutex[5];
};

class WaitCondition
{
public:
    WaitCondition();
    ~WaitCondition();
    void Wait();
    void NotifyAll();
private:
    void*    Handle;
};

// A lock that keeps its own mutex, for the fine-grained guards around the queue's page list.
class Lock
{
public:
    Lock();
    ~Lock();
    void DoLock();
    void Unlock();
private:
    Mutex    MutexObject;
    unsigned int  LockCount;
    unsigned int  ThreadId;
    void*    pContext;
    void*    pEvent;
};

template<class T>
class ListNode
{
public:
    ListNode*   pPrev;
    ListNode*   pNext;
};

// The reference count every render object starts with.
template<class T, int StatType = 2>
class RefCountBase
{
public:
    RefCountBase();
    virtual ~RefCountBase();
    void AddRef();
    void Release();
private:
    int     RefCount;
};

namespace Render {

class DICommandSet;
class ThreadCommandQueue;

class DrawableImage
{
public:
    virtual void Release();
    virtual void AddRef();
};

template<class T> class Rect  { public: T x1, y1, x2, y2; };
template<class T> class Point { public: T x, y; };

// A counted pointer: taking it on adds a reference to the object it points at.
template<class T>
class Ptr
{
public:
    Ptr() {}
    Ptr(const Ptr& src)
    {
        if (src.pObject)
            src.pObject->AddRef();
        pObject = src.pObject;
    }
    Ptr& operator=(const Ptr& src)
    {
        if (src.pObject)
            src.pObject->AddRef();
        pObject = src.pObject;
        return *this;
    }
    T* GetPtr() const { return pObject; }
private:
    T*      pObject;
};

// The virtual table the render module publishes for a compare command.
extern const void* const Scaleform_Render_DICommand_Compare_vftable[];

// A queued image command: its virtual table, the images and the rectangle it reads.
struct DICommand_SourceRect
{
    DICommand_SourceRect(const DICommand_SourceRect& src);

    const void* const*   pVftable;              // 0x00
    Ptr<DrawableImage>   pSourceImage1;         // 0x08
    Ptr<DrawableImage>   pSourceImage2;         // 0x10
    Rect<int>            SourceRect;            // 0x18
    Point<int>           SourcePoint;           // 0x28
};

// Compares two images against each other and writes the result into the destination.
struct DICommand_Compare : public DICommand_SourceRect
{
    DICommand_Compare(const DICommand_Compare& src) throw()
        : DICommand_SourceRect(src)
    {
        pVftable = Scaleform_Render_DICommand_Compare_vftable;
        pImageCompare1 = src.pImageCompare1;
    }

    Ptr<DrawableImage>   pImageCompare1;        // 0x30
};

class DICommandQueue : public RefCountBase<DICommandQueue>, public ListNode<DICommandQueue>
{
public:
    template<class C>
    bool AddCommand(const C& src);

protected:
    void* allocCommandFromPage(unsigned int size, Lock* plock);

private:
    Mutex                CommandSetMutex;          // 0x20
    WaitCondition        CommandSetWC;             // 0x48
    DICommandSet*        pRTCommands;              // 0x50
    Ptr<DrawableImage>   pCPUModifiedImageList;    // 0x58
    Ptr<DrawableImage>   pGPUModifiedImageList;    // 0x60
    ThreadCommandQueue*  pRTCommandQueue;          // 0x68
public:
    Lock                 QueueLock;                // 0x70
};

// Allocates room for one more command in the current page of the queue and copies the given
// command into it. The page is owned by the queue, so the command is built in place and nothing
// is freed when the queue runs dry.
// src: PC_PDB_2019 0x1422d0d40
template<class C>
bool DICommandQueue::AddCommand(const C& src)
{
    C* pcmd = (C*)allocCommandFromPage(sizeof(C), &QueueLock);
    if (pcmd)
    {
        new (pcmd) C(src);
        return true;
    }
    return false;
}

template bool DICommandQueue::AddCommand<DICommand_Compare>(const DICommand_Compare& src);

} // namespace Render
} // namespace Scaleform
}   // namespace ns_Scaleform_Render_DICommandQueue_AddCommand_DICommand_Compare

// @f4 0x1422d0db0  Scaleform/render/Render_DrawableImage_Queue.h:320
namespace ns_Scaleform_Render_DICommandQueue_AddCommand_DICommand_CopyChannel {
struct DICommandQueue
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t pPrev;
    uint64_t pNext;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t CommandSetMutex_pHandlers;
    uint64_t unk38;
    uint64_t CommandSetMutex_pImpl;
    uint64_t CommandSetWC;
    uint64_t pRTCommands;
    uint64_t pCPUModifiedImageList;
    uint64_t pGPUModifiedImageList;
    uint64_t pRTCommandQueue;
    uint64_t unk70;
};

struct DICommand_CopyChannel
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint32_t value1;
    uint32_t value2;
};

struct Result
{
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint32_t value1;
    uint32_t value2;
};

extern uint8_t Scaleform_Render_DICommand_CopyChannel_vftable;
void* Scaleform_Render_DICommandQueue_allocCommandFromPage(void*, uint32_t, void*);
void Scaleform_Render_DICommand_SourceRect_ctor_DICommand_SourceRect(Result* result, DICommand_CopyChannel* source);

bool Scaleform_Render_DICommandQueue_AddCommand_DICommand_CopyChannel(DICommandQueue* context, DICommand_CopyChannel* src)
{
    Result* result = reinterpret_cast<Result*>(Scaleform_Render_DICommandQueue_allocCommandFromPage(context, 0x38, &context->unk70));
    if (result != 0)
    {
        Scaleform_Render_DICommand_SourceRect_ctor_DICommand_SourceRect(result, src);
        result->vtable = &Scaleform_Render_DICommand_CopyChannel_vftable;
        result->value1 = src->value1;
        result->value2 = src->value2;
        return true;
    }
    return false;
}
}   // namespace ns_Scaleform_Render_DICommandQueue_AddCommand_DICommand_CopyChannel

// @f4 0x1422d0e20  Scaleform/render/Render_DrawableImage_Queue.h:320
namespace ns_Scaleform_Render_DICommandQueue_AddCommand_DICommand_CreateTexture {
namespace Scaleform {

class Lock {
public:
    char data[0x28];
};

struct RefObj {
    virtual void v0();
    virtual void AddRef();      // src: reasoned
};

namespace Render {

extern char Scaleform_Render_DICommand_vftable[];   // src: reasoned
extern char Scaleform_Render_DICommand_CreateTexture_vftable[];   // src: reasoned

struct DICommand_CreateTexture {
    void* vtbl;
    RefObj* pTexture;
    DICommand_CreateTexture(const DICommand_CreateTexture& src) throw()
    {
        vtbl = Scaleform_Render_DICommand_vftable;
        if (src.pTexture) {
            src.pTexture->AddRef();
        }
        pTexture = src.pTexture;
        vtbl = Scaleform_Render_DICommand_CreateTexture_vftable;
    }
};

class DICommandQueue {
public:
    void* Scaleform_Render_DICommandQueue_allocCommandFromPage(unsigned size, Lock* lock) throw();   // src: PDB

    char pad[0x70];
    Lock QueueLock;
};

}

// src: PC_PDB_2019 0x1422d0e20
bool Scaleform_Render_DICommandQueue_AddCommand_DICommand_CreateTexture(Render::DICommandQueue* queue, const Render::DICommand_CreateTexture& src)
{
    void* mem = queue->Scaleform_Render_DICommandQueue_allocCommandFromPage(sizeof(Render::DICommand_CreateTexture), &queue->QueueLock);
    if (mem) {
        new (mem) Render::DICommand_CreateTexture(src);
        return true;
    }
    return false;
}

}
}   // namespace ns_Scaleform_Render_DICommandQueue_AddCommand_DICommand_CreateTexture

// @f4 0x1422d0e90  Scaleform/render/Render_DrawableImage_Queue.h:320
namespace ns_Scaleform_Render_DICommandQueue_AddCommand_DICommand_Draw {
void* Scaleform_Render_DICommandQueue_allocCommandFromPage(void* parent, uint32_t size, void* field);
void Scaleform_Render_DICommand_Draw_ctor(void* object, void* arg);

struct DICommandQueue
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t pPrev;
    uint64_t pNext;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t CommandSetMutex_pHandlers;
    uint64_t unk38;
    uint64_t CommandSetMutex_pImpl;
    uint64_t CommandSetWC;
    uint64_t pRTCommands;
    uint64_t pCPUModifiedImageList;
    uint64_t pGPUModifiedImageList;
    uint64_t pRTCommandQueue;
    void* QueueLock_cs_DebugInfo;
    bool AddCommand(void* arg);
};

bool DICommandQueue::AddCommand(void* src)
{
    void* created = Scaleform_Render_DICommandQueue_allocCommandFromPage(this, 0x30, &QueueLock_cs_DebugInfo);
    if (created != 0) {
        Scaleform_Render_DICommand_Draw_ctor(created, src);
        return true;
    }
    return false;
}
}   // namespace ns_Scaleform_Render_DICommandQueue_AddCommand_DICommand_Draw

// @f4 0x1422d0ed0  Scaleform/render/Render_DrawableImage_Queue.h:320
namespace ns_Scaleform_Render_DICommandQueue_AddCommand_DICommand_FillRect {
void* Scaleform_Render_DICommandQueue_allocCommandFromPage(void* owner, uint32_t key, void* storage);
void Scaleform_Render_DICommand_FillRect_ctor_DICommand_FillRect(void* entry, void* value);

struct DICommandQueue
{
    void* unk00;
    void* unk08;
    void* pPrev;
    void* pNext;
    void* unk20;
    void* unk28;
    void* CommandSetMutex_pHandlers;
    void* unk38;
    void* CommandSetMutex_pImpl;
    void* CommandSetWC;
    void* pRTCommands;
    void* pCPUModifiedImageList;
    void* pGPUModifiedImageList;
    void* pRTCommandQueue;
    void* storage;
    bool AddCommand(void* value);
};

bool DICommandQueue::AddCommand(void* src)
{
    void* entry = Scaleform_Render_DICommandQueue_allocCommandFromPage(this, 0x28, &storage);
    if (entry != 0) {
        Scaleform_Render_DICommand_FillRect_ctor_DICommand_FillRect(entry, src);
        return true;
    }
    return false;
}
}   // namespace ns_Scaleform_Render_DICommandQueue_AddCommand_DICommand_FillRect

// @f4 0x1422d0f20  Scaleform/render/Render_DrawableImage_Queue.h:320
namespace ns_Scaleform_Render_DICommandQueue_AddCommand_DICommand_GetColorBoundsRect {
void* Scaleform_Render_DICommandQueue_allocCommandFromPage(void* owner, uint32_t key, void* storage);
void Scaleform_Render_DICommand_GetColorBoundsRect_ctor_DICommand_GetColorBoundsRect(void* entry, void* value);

struct DICommandQueue
{
    void* unk00;
    void* unk08;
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
    void* storage;
    bool AddCommand(void* value);
};

bool DICommandQueue::AddCommand(void* src)
{
    void* entry = Scaleform_Render_DICommandQueue_allocCommandFromPage(this, 0x28, &storage);
    if (entry != 0) {
        Scaleform_Render_DICommand_GetColorBoundsRect_ctor_DICommand_GetColorBoundsRect(entry, src);
        return true;
    }
    return false;
}
}   // namespace ns_Scaleform_Render_DICommandQueue_AddCommand_DICommand_GetColorBoundsRect

// @f4 0x1422d0f70  Scaleform/render/Render_DrawableImage_Queue.h:320
namespace ns_Scaleform_Render_DICommandQueue_AddCommand_DICommand_GetPixels {
void* Scaleform_Render_DICommandQueue_allocCommandFromPage(void* parent, uint32_t size, void* field);
void Scaleform_Render_DICommand_GetPixels_ctor_DICommand_GetPixels(void* object, void* arg);

struct DICommandQueue
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t pPrev;
    uint64_t pNext;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t CommandSetMutex_pHandlers;
    uint64_t unk38;
    uint64_t CommandSetMutex_pImpl;
    uint64_t CommandSetWC;
    uint64_t pRTCommands;
    uint64_t pCPUModifiedImageList;
    uint64_t pGPUModifiedImageList;
    uint64_t pRTCommandQueue;
    void* QueueLock_cs_DebugInfo;
    bool AddCommand(void* arg);
};

bool DICommandQueue::AddCommand(void* src)
{
    void* created = Scaleform_Render_DICommandQueue_allocCommandFromPage(this, 0x30, &QueueLock_cs_DebugInfo);
    if (created != 0) {
        Scaleform_Render_DICommand_GetPixels_ctor_DICommand_GetPixels(created, src);
        return true;
    }
    return false;
}
}   // namespace ns_Scaleform_Render_DICommandQueue_AddCommand_DICommand_GetPixels

// @f4 0x1422d0fb0  Scaleform/render/Render_DrawableImage_Queue.h:320
namespace ns_Scaleform_Render_DICommandQueue_AddCommand_DICommand_Histogram {
void* Scaleform_Render_DICommandQueue_allocCommandFromPage(void* owner, uint32_t key, void* storage);
void Scaleform_Render_DICommand_Histogram_ctor_DICommand_Histogram(void* entry, void* value);

struct DICommandQueue
{
    void* unk00;
    void* unk08;
    void* pPrev;
    void* pNext;
    void* unk20;
    void* unk28;
    void* CommandSetMutex_pHandlers;
    void* unk38;
    void* CommandSetMutex_pImpl;
    void* CommandSetWC;
    void* pRTCommands;
    void* pCPUModifiedImageList;
    void* pGPUModifiedImageList;
    void* pRTCommandQueue;
    void* storage;
    bool AddCommand(void* value);
};

bool DICommandQueue::AddCommand(void* src)
{
    void* entry = Scaleform_Render_DICommandQueue_allocCommandFromPage(this, 0x28, &storage);
    if (entry != 0) {
        Scaleform_Render_DICommand_Histogram_ctor_DICommand_Histogram(entry, src);
        return true;
    }
    return false;
}
}   // namespace ns_Scaleform_Render_DICommandQueue_AddCommand_DICommand_Histogram

// @f4 0x1422d0ff0  Scaleform/render/Render_DrawableImage_Queue.h:320
namespace ns_Scaleform_Render_DICommandQueue_AddCommand_DICommand_HitTest {
namespace Scaleform {

class Lock {
public:
    char data[0x28];
};

namespace Render {

struct DICommand_HitTest {
    DICommand_HitTest(const DICommand_HitTest& src) throw();   // src: PDB
    char data[0x48];
};

class DICommandQueue {
public:
    void* Scaleform_Render_DICommandQueue_allocCommandFromPage(unsigned size, Lock* lock) throw();   // src: PDB

    char pad[0x70];
    Lock QueueLock;
};

}

// src: PC_PDB_2019 0x1422d0ff0
bool Scaleform_Render_DICommandQueue_AddCommand_DICommand_HitTest(Render::DICommandQueue* queue, const Render::DICommand_HitTest& src)
{
    void* mem = queue->Scaleform_Render_DICommandQueue_allocCommandFromPage(sizeof(Render::DICommand_HitTest), &queue->QueueLock);
    if (mem) {
        new (mem) Render::DICommand_HitTest(src);
        return true;
    }
    return false;
}

}
}   // namespace ns_Scaleform_Render_DICommandQueue_AddCommand_DICommand_HitTest

// @f4 0x1422d1030  Scaleform/render/Render_DrawableImage_Queue.h:320
namespace ns_Scaleform_Render_DICommandQueue_AddCommand_DICommand_Merge {
struct DICommandQueue;
struct DICommand;
struct DICommand_Merge;
struct Lock;

struct DICommandQueue
{
    uint8_t pad0[0x70];
    void* m70;
};

struct DICommand
{
    unsigned char* m0;
    uint8_t pad8[0x28];
    int m30;
    int m34;
    int m38;
    int m3c;
};

struct DICommand_Merge
{
    uint8_t pad0[0x30];
    int RedMultiplier;
    int GreenMultiplier;
    int BlueMultiplier;
    int AlphaMultiplier;
};

extern unsigned char Scaleform_Render_DICommand_Merge_vftable[];

void* Scaleform_Render_DICommandQueue_allocCommandFromPage(void*, int, void*);
void Scaleform_Render_DICommand_SourceRect_ctor_DICommand_SourceRect(void*, void*);

bool Scaleform_Render_DICommandQueue_AddCommand_DICommand_Merge(DICommandQueue* apArg1, DICommand_Merge* src)
{
    void* result = Scaleform_Render_DICommandQueue_allocCommandFromPage(apArg1, 0x40, &apArg1->m70);
    if (result != 0)
    {
        Scaleform_Render_DICommand_SourceRect_ctor_DICommand_SourceRect(result, src);
        ((DICommand*)result)->m0 = Scaleform_Render_DICommand_Merge_vftable;
        ((DICommand*)result)->m30 = src->RedMultiplier;
        ((DICommand*)result)->m34 = src->GreenMultiplier;
        ((DICommand*)result)->m38 = src->BlueMultiplier;
        ((DICommand*)result)->m3c = src->AlphaMultiplier;
        return true;
    }
    return false;
}
}   // namespace ns_Scaleform_Render_DICommandQueue_AddCommand_DICommand_Merge

// @f4 0x1422d10a0  Scaleform/render/Render_DrawableImage_Queue.h:320
namespace ns_Scaleform_Render_DICommandQueue_AddCommand_DICommand_Noise {
void* Scaleform_Render_DICommandQueue_allocCommandFromPage(void* owner, uint32_t key, void* storage);
void Scaleform_Render_DICommand_Noise_ctor_DICommand_Noise(void* entry, void* value);

struct DICommandQueue
{
    void* unk00;
    void* unk08;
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
    void* storage;
    bool AddCommand(void* value);
};

bool DICommandQueue::AddCommand(void* src)
{
    void* entry = Scaleform_Render_DICommandQueue_allocCommandFromPage(this, 0x28, &storage);
    if (entry != 0) {
        Scaleform_Render_DICommand_Noise_ctor_DICommand_Noise(entry, src);
        return true;
    }
    return false;
}
}   // namespace ns_Scaleform_Render_DICommandQueue_AddCommand_DICommand_Noise

// @f4 0x1422d10e0  Scaleform/render/Render_DrawableImage_Queue.h:320
namespace ns_Scaleform_Render_DICommandQueue_AddCommand_DICommand_PaletteMap {
struct DICommandQueue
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
    uint8_t unk70;
    bool AddCommand(void* arg);
};
void* Scaleform_Render_DICommandQueue_allocCommandFromPage(void*,uint32_t,void*);
void Scaleform_Render_DICommand_PaletteMap_ctor_DICommand_PaletteMap(void* result, void* arg);

bool DICommandQueue::AddCommand(void* src)
{
    void* result = Scaleform_Render_DICommandQueue_allocCommandFromPage(this, 0x40, &unk70);
    if (result != 0)
    {
        Scaleform_Render_DICommand_PaletteMap_ctor_DICommand_PaletteMap(result, src);
        return true;
    }
    return false;
}
}   // namespace ns_Scaleform_Render_DICommandQueue_AddCommand_DICommand_PaletteMap

// @f4 0x1422d1120  Scaleform/render/Render_DrawableImage_Queue.h:320
namespace ns_Scaleform_Render_DICommandQueue_AddCommand_DICommand_PerlinNoise {
struct DICommandQueue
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
    bool AddCommand(void* value);
};

void* Scaleform_Render_DICommandQueue_allocCommandFromPage(void* site, uint32_t size, void* storage);
void Scaleform_Render_DICommand_PerlinNoise_ctor_DICommand_PerlinNoise(void* item, void* value);

bool DICommandQueue::AddCommand(void* src)
{
    void* item = Scaleform_Render_DICommandQueue_allocCommandFromPage(this, 0xb0, &unk70);
    if (item != 0)
    {
        Scaleform_Render_DICommand_PerlinNoise_ctor_DICommand_PerlinNoise(item, src);
        return true;
    }
    return false;
}
}   // namespace ns_Scaleform_Render_DICommandQueue_AddCommand_DICommand_PerlinNoise

// @f4 0x1422d1160  Scaleform/render/Render_DrawableImage_Queue.h:320
namespace ns_Scaleform_Render_DICommandQueue_AddCommand_DICommand_PixelDissolve {
struct DICommandQueue;

struct DICommandQueue
{
    uint8_t pad0[0x70];
    unsigned char m70;
    bool AddCommand(void* apArg2);
};

void Scaleform_Render_DICommand_PixelDissolve_ctor(void*, void*);
void* Scaleform_Render_DICommandQueue_allocCommandFromPage(DICommandQueue*, int, void*);

bool DICommandQueue::AddCommand(void* src)
{
    void* result = Scaleform_Render_DICommandQueue_allocCommandFromPage(this, 0x48, &m70);
    if (result != 0)
    {
        Scaleform_Render_DICommand_PixelDissolve_ctor(result, src);
        return true;
    }
    return false;
}
}   // namespace ns_Scaleform_Render_DICommandQueue_AddCommand_DICommand_PixelDissolve

// @f4 0x1422d11a0  Scaleform/render/Render_DrawableImage_Queue.h:320
namespace ns_Scaleform_Render_DICommandQueue_AddCommand_DICommand_Scroll {
struct Result;
struct Source;

struct DICommandQueue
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
};

struct DICommand_Scroll
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint32_t value1;
    uint32_t value2;
};

struct LocalResult
{
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint32_t value1;
    uint32_t value2;
};

extern uint8_t Scaleform_Render_DICommand_Scroll_vftable;
void* Scaleform_Render_DICommandQueue_allocCommandFromPage(void*, uint32_t, void*);
void Scaleform_Render_DICommand_SourceRect_ctor_DICommand_SourceRect(Result*, Source*);

bool Scaleform_Render_DICommandQueue_AddCommand_DICommand_Scroll(DICommandQueue* context, DICommand_Scroll* src)
{
    LocalResult* result = reinterpret_cast<LocalResult*>(Scaleform_Render_DICommandQueue_allocCommandFromPage(context, 0x38, &context->unk70));
    if (result != 0)
    {
        Scaleform_Render_DICommand_SourceRect_ctor_DICommand_SourceRect(reinterpret_cast<Result*>(result), reinterpret_cast<Source*>(src));
        result->vtable = &Scaleform_Render_DICommand_Scroll_vftable;
        result->value1 = src->value1;
        result->value2 = src->value2;
        return true;
    }
    return false;
}
}   // namespace ns_Scaleform_Render_DICommandQueue_AddCommand_DICommand_Scroll

// @f4 0x1422d1200  Scaleform/render/Render_DrawableImage_Queue.h:320
namespace ns_Scaleform_Render_DICommandQueue_AddCommand_DICommand_SetPixel32 {
struct DICommandQueue
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t pPrev;
    uint64_t pNext;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t CommandSetMutex_pHandlers;
    uint64_t unk38;
    uint64_t CommandSetMutex_pImpl;
    uint64_t CommandSetWC;
    uint64_t pRTCommands;
    uint64_t pCPUModifiedImageList;
    uint64_t pGPUModifiedImageList;
    uint64_t pRTCommandQueue;
    void* QueueLock_cs_DebugInfo;
    bool AddCommand(void* value);
};
void* Scaleform_Render_DICommandQueue_allocCommandFromPage(void*,uint32_t,void*);
void Scaleform_Render_DICommand_SetPixel32_ctor_DICommand_SetPixel32(void* entry, void* value);

bool DICommandQueue::AddCommand(void* src)
{
    void* entry = Scaleform_Render_DICommandQueue_allocCommandFromPage(this, 0x20, (void*)&QueueLock_cs_DebugInfo);
    if (entry != 0) {
        Scaleform_Render_DICommand_SetPixel32_ctor_DICommand_SetPixel32(entry, src);
        return true;
    }
    return false;
}
}   // namespace ns_Scaleform_Render_DICommandQueue_AddCommand_DICommand_SetPixel32

// @f4 0x1422d1240  Scaleform/render/Render_DrawableImage_Queue.h:320
namespace ns_Scaleform_Render_DICommandQueue_AddCommand_DICommand_SetPixels {
void* Scaleform_Render_DICommandQueue_allocCommandFromPage(void* parent, uint32_t size, void* field);
void Scaleform_Render_DICommand_SetPixels_ctor_DICommand_SetPixels(void* object, void* arg);

struct DICommandQueue
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t pPrev;
    uint64_t pNext;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t CommandSetMutex_pHandlers;
    uint64_t unk38;
    uint64_t CommandSetMutex_pImpl;
    uint64_t CommandSetWC;
    uint64_t pRTCommands;
    uint64_t pCPUModifiedImageList;
    uint64_t pGPUModifiedImageList;
    uint64_t pRTCommandQueue;
    void* unk70;
    bool AddCommand(void* arg);
};

bool DICommandQueue::AddCommand(void* src)
{
    void* created = Scaleform_Render_DICommandQueue_allocCommandFromPage(this, 0x30, &unk70);
    if (created != 0) {
        Scaleform_Render_DICommand_SetPixels_ctor_DICommand_SetPixels(created, src);
        return true;
    }
    return false;
}
}   // namespace ns_Scaleform_Render_DICommandQueue_AddCommand_DICommand_SetPixels

// @f4 0x1422d1290  Scaleform/render/Render_DrawableImage_Queue.h:307
namespace ns_Scaleform_Render_DICommandQueue_AddCommand_NTS_DICommand_ApplyFilter {
struct DICommandQueue;
struct Object2;
struct DICommand_ApplyFilter;

struct DICommandQueue
{
    uint8_t pad0[0x70];
    unsigned char m70;
    bool AddCommand_NTS(DICommand_ApplyFilter* apArg2);
};

struct Object2
{
    void* m0;
    uint8_t pad8[0x28];
    void* m30;
};

struct DICommand_ApplyFilter
{
    uint8_t pad0[0x30];
    void* pFilter_pObject;
};

extern unsigned char Scaleform_Render_DICommand_ApplyFilter_vftable[];
void Scaleform_RefCountImpl_AddRef(void*);
void Scaleform_Render_DICommand_SourceRect_ctor_DICommand_SourceRect(void*, void*);
void* Scaleform_Render_DICommandQueue_allocCommandFromPage(void*, int, void*);

bool DICommandQueue::AddCommand_NTS(DICommand_ApplyFilter* src)
{
    Object2* result = (Object2*)(Scaleform_Render_DICommandQueue_allocCommandFromPage(this, 0x38, &m70));
    if (result != 0)
    {
        Scaleform_Render_DICommand_SourceRect_ctor_DICommand_SourceRect(result, src);
        result->m0 = Scaleform_Render_DICommand_ApplyFilter_vftable;
        if (src->pFilter_pObject != 0)
        {
            Scaleform_RefCountImpl_AddRef(src->pFilter_pObject);
        }
        result->m30 = src->pFilter_pObject;
        return true;
    }
    return false;
}
}   // namespace ns_Scaleform_Render_DICommandQueue_AddCommand_NTS_DICommand_ApplyFilter

// @f4 0x1422d1300  Scaleform/render/Render_DrawableImage_Queue.h:307
namespace ns_Scaleform_Render_DICommandQueue_AddCommand_NTS_DICommand_Clear {
namespace Scaleform {

class Lock {
public:
    char data[0x28];
};

struct RefObj {
    virtual void v0();
    virtual void AddRef();      // src: reasoned
};

namespace Render {

extern char Scaleform_Render_DICommand_vftable[];   // src: reasoned
extern char Scaleform_Render_DICommand_Clear_vftable[];   // src: reasoned

struct DICommand_Clear {
    void* vtbl;
    RefObj* pTexture; unsigned FillColor;
    DICommand_Clear(const DICommand_Clear& src) throw()
    {
        vtbl = Scaleform_Render_DICommand_vftable;
        if (src.pTexture) {
            src.pTexture->AddRef();
        }
        pTexture = src.pTexture;
        vtbl = Scaleform_Render_DICommand_Clear_vftable;
        FillColor = src.FillColor;
    }
};

class DICommandQueue {
public:
    void* Scaleform_Render_DICommandQueue_allocCommandFromPage(unsigned size, Lock* lock) throw();   // src: PDB

    char pad[0x70];
    Lock QueueLock;
};

}

// src: PC_PDB_2019 0x1422d1300
bool Scaleform_Render_DICommandQueue_AddCommand_NTS_DICommand_Clear(Render::DICommandQueue* queue, const Render::DICommand_Clear& src)
{
    void* mem = queue->Scaleform_Render_DICommandQueue_allocCommandFromPage(sizeof(Render::DICommand_Clear), &queue->QueueLock);
    if (mem) {
        new (mem) Render::DICommand_Clear(src);
        return true;
    }
    return false;
}

}
}   // namespace ns_Scaleform_Render_DICommandQueue_AddCommand_NTS_DICommand_Clear

// @f4 0x1422d1370  Scaleform/render/Render_DrawableImage_Queue.h:307
namespace ns_Scaleform_Render_DICommandQueue_AddCommand_NTS_DICommand_ColorTransform {
namespace Scaleform {

class Lock {
public:
    char data[0x28];
};

namespace Render {

extern char Scaleform_Render_DICommand_ColorTransform_vftable[];   // src: reasoned

struct DICommand_SourceRect {
    void* vtbl;
    char body[0x28];
    DICommand_SourceRect(const DICommand_SourceRect& src) throw();   // src: PDB
};

struct DICommand_ColorTransform : DICommand_SourceRect {
    struct CxT { unsigned long long a[4]; } Cx;
    DICommand_ColorTransform(const DICommand_ColorTransform& src) throw()
        : DICommand_SourceRect(src)
    {
        vtbl = Scaleform_Render_DICommand_ColorTransform_vftable;
        Cx = src.Cx;
    }
};

class DICommandQueue {
public:
    void* Scaleform_Render_DICommandQueue_allocCommandFromPage(unsigned size, Lock* lock) throw();   // src: PDB

    char pad[0x70];
    Lock QueueLock;
};

}

// src: PC_PDB_2019 0x1422d1370
bool Scaleform_Render_DICommandQueue_AddCommand_NTS_DICommand_ColorTransform(Render::DICommandQueue* queue, const Render::DICommand_ColorTransform& src)
{
    void* mem = queue->Scaleform_Render_DICommandQueue_allocCommandFromPage(sizeof(Render::DICommand_ColorTransform), &queue->QueueLock);
    if (mem) {
        new (mem) Render::DICommand_ColorTransform(src);
        return true;
    }
    return false;
}

}
}   // namespace ns_Scaleform_Render_DICommandQueue_AddCommand_NTS_DICommand_ColorTransform

// @f4 0x1422d1450  Scaleform/render/Render_DrawableImage_Queue.h:307
namespace ns_Scaleform_Render_DICommandQueue_AddCommand_NTS_DICommand_CopyChannel {
struct Result;
struct Source;

struct DICommandQueue
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t pPrev;
    uint64_t pNext;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t CommandSetMutex_pHandlers;
    uint64_t unk38;
    uint64_t CommandSetMutex_pImpl;
    uint64_t CommandSetWC;
    uint64_t pRTCommands;
    uint64_t pCPUModifiedImageList;
    uint64_t pGPUModifiedImageList;
    uint64_t pRTCommandQueue;
    uint64_t QueueLock_cs_DebugInfo;
};

struct DICommand_CopyChannel
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint32_t value1;
    uint32_t value2;
};

struct LocalResult
{
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint32_t value1;
    uint32_t value2;
};

extern uint8_t Scaleform_Render_DICommand_CopyChannel_vftable;
void* Scaleform_Render_DICommandQueue_allocCommandFromPage(void*, uint32_t, void*);
void Scaleform_Render_DICommand_SourceRect_ctor_DICommand_SourceRect(Result*, Source*);

bool Scaleform_Render_DICommandQueue_AddCommand_NTS_DICommand_CopyChannel(DICommandQueue* context, DICommand_CopyChannel* src)
{
    LocalResult* result = reinterpret_cast<LocalResult*>(Scaleform_Render_DICommandQueue_allocCommandFromPage(context, 0x38, &context->QueueLock_cs_DebugInfo));
    if (result != 0)
    {
        Scaleform_Render_DICommand_SourceRect_ctor_DICommand_SourceRect(reinterpret_cast<Result*>(result), reinterpret_cast<Source*>(src));
        result->vtable = &Scaleform_Render_DICommand_CopyChannel_vftable;
        result->value1 = src->value1;
        result->value2 = src->value2;
        return true;
    }
    return false;
}
}   // namespace ns_Scaleform_Render_DICommandQueue_AddCommand_NTS_DICommand_CopyChannel

// @f4 0x1422d1530  Scaleform/render/Render_DrawableImage_Queue.h:307
namespace ns_Scaleform_Render_DICommandQueue_AddCommand_NTS_DICommand_CreateTexture {
namespace Scaleform {

class Lock {
public:
    char data[0x28];
};

struct RefObj {
    virtual void v0();
    virtual void AddRef();      // src: reasoned
};

namespace Render {

extern char Scaleform_Render_DICommand_vftable[];   // src: reasoned
extern char Scaleform_Render_DICommand_CreateTexture_vftable[];   // src: reasoned

struct DICommand_CreateTexture {
    void* vtbl;
    RefObj* pTexture;
    DICommand_CreateTexture(const DICommand_CreateTexture& src) throw()
    {
        vtbl = Scaleform_Render_DICommand_vftable;
        if (src.pTexture) {
            src.pTexture->AddRef();
        }
        pTexture = src.pTexture;
        vtbl = Scaleform_Render_DICommand_CreateTexture_vftable;
    }
};

class DICommandQueue {
public:
    void* Scaleform_Render_DICommandQueue_allocCommandFromPage(unsigned size, Lock* lock) throw();   // src: PDB

    char pad[0x70];
    Lock QueueLock;
};

}

// src: PC_PDB_2019 0x1422d1530
bool Scaleform_Render_DICommandQueue_AddCommand_NTS_DICommand_CreateTexture(Render::DICommandQueue* queue, const Render::DICommand_CreateTexture& src)
{
    void* mem = queue->Scaleform_Render_DICommandQueue_allocCommandFromPage(sizeof(Render::DICommand_CreateTexture), &queue->QueueLock);
    if (mem) {
        new (mem) Render::DICommand_CreateTexture(src);
        return true;
    }
    return false;
}

}
}   // namespace ns_Scaleform_Render_DICommandQueue_AddCommand_NTS_DICommand_CreateTexture

// @f4 0x1422d15a0  Scaleform/render/Render_DrawableImage_Queue.h:307
namespace ns_Scaleform_Render_DICommandQueue_AddCommand_NTS_DICommand_Draw {
void* Scaleform_Render_DICommandQueue_allocCommandFromPage(void* parent, uint32_t size, void* field);
void Scaleform_Render_DICommand_Draw_ctor(void* object, void* arg);

struct DICommandQueue
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t pPrev;
    uint64_t pNext;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t CommandSetMutex_pHandlers;
    uint64_t unk38;
    uint64_t CommandSetMutex_pImpl;
    uint64_t CommandSetWC;
    uint64_t pRTCommands;
    uint64_t pCPUModifiedImageList;
    uint64_t pGPUModifiedImageList;
    uint64_t pRTCommandQueue;
    void* unk70;
    bool AddCommand_NTS(void* arg);
};

bool DICommandQueue::AddCommand_NTS(void* src)
{
    void* created = Scaleform_Render_DICommandQueue_allocCommandFromPage(this, 0x30, &unk70);
    if (created != 0) {
        Scaleform_Render_DICommand_Draw_ctor(created, src);
        return true;
    }
    return false;
}
}   // namespace ns_Scaleform_Render_DICommandQueue_AddCommand_NTS_DICommand_Draw

// @f4 0x1422d1620  Scaleform/render/Render_DrawableImage_Queue.h:307
namespace ns_Scaleform_Render_DICommandQueue_AddCommand_NTS_DICommand_FloodFill {
struct DICommand_FloodFill
{
    uint64_t unk00;
    void* object;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
};

struct Result
{
    void* vtable;
    void* object;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
};

extern uint8_t Scaleform_Render_DICommand_vftable;
extern "C" uint8_t Scaleform_Render_DICommand_FloodFill_vftable;

void* Scaleform_Render_DICommandQueue_allocCommandFromPage(void* owner, uint32_t size, void* allocator);

bool Scaleform_Render_DICommandQueue_AddCommand_NTS_DICommand_FloodFill(char* owner, DICommand_FloodFill* src)
{
    Result* result = (Result*)Scaleform_Render_DICommandQueue_allocCommandFromPage(owner, 0x20, owner + 0x70);
    if (result)
    {
        result->vtable = &Scaleform_Render_DICommand_vftable;

        void* object = src->object;
        if (object)
        {
            void** vtbl = *(void***)object;
            ((void (*)(void*))vtbl[1])(object);
        }

        result->object = src->object;
        result->vtable = &Scaleform_Render_DICommand_FloodFill_vftable;

        uint32_t field10 = src->unk10;
        uint32_t field14 = src->unk14;
        result->unk10 = field10;
        result->unk14 = field14;
        result->unk18 = src->unk18;

        return true;
    }
    return false;
}
}   // namespace ns_Scaleform_Render_DICommandQueue_AddCommand_NTS_DICommand_FloodFill

// @f4 0x1422d16a0  Scaleform/render/Render_DrawableImage_Queue.h:307
namespace ns_Scaleform_Render_DICommandQueue_AddCommand_NTS_DICommand_GetColorBoundsRect {
void* Scaleform_Render_DICommandQueue_allocCommandFromPage(void* owner, uint32_t key, void* storage);
void Scaleform_Render_DICommand_GetColorBoundsRect_ctor_DICommand_GetColorBoundsRect(void* entry, void* value);

struct DICommandQueue
{
    void* unk00;
    void* unk08;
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
    void* storage;
    bool AddCommand_NTS(void* value);
};

bool DICommandQueue::AddCommand_NTS(void* src)
{
    void* entry = Scaleform_Render_DICommandQueue_allocCommandFromPage(this, 0x28, &storage);
    if (entry != 0) {
        Scaleform_Render_DICommand_GetColorBoundsRect_ctor_DICommand_GetColorBoundsRect(entry, src);
        return true;
    }
    return false;
}
}   // namespace ns_Scaleform_Render_DICommandQueue_AddCommand_NTS_DICommand_GetColorBoundsRect

// @f4 0x1422d16e0  Scaleform/render/Render_DrawableImage_Queue.h:307
namespace ns_Scaleform_Render_DICommandQueue_AddCommand_NTS_DICommand_GetPixel32 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace Scaleform {

class Lock
{
public:
    virtual void unknown000();
    virtual void unknown008();
};

namespace Render {

struct DICommand_GetPixel32
{
    void* unknown000;
    Lock* lock;
    uint32_t unknown010;
    uint32_t unknown014;
    uint64_t unknown018;
};

class DICommandQueue
{
    uint8_t unknown000[0x70];
    Lock queueLock;
protected:
    void* allocCommandFromPage(uint32_t size, Lock* lock);
public:
    bool AddCommand_NTS(const DICommand_GetPixel32& command);
};

}
}

extern unsigned char Scaleform_Render_DICommand_vftable[];
extern unsigned char Scaleform_Render_DICommand_GetPixel32_vftable[];

bool Scaleform::Render::DICommandQueue::AddCommand_NTS(const DICommand_GetPixel32& src)
{
    void* memory = allocCommandFromPage(0x20, &queueLock);
    if (memory != NULL)
    {
        DICommand_GetPixel32* target = (DICommand_GetPixel32*)memory;
        target->unknown000 = Scaleform_Render_DICommand_vftable;
        if (src.lock != NULL)
            src.lock->unknown008();
        target->lock = src.lock;
        target->unknown000 = Scaleform_Render_DICommand_GetPixel32_vftable;
        target->unknown010 = src.unknown010;
        target->unknown014 = src.unknown014;
        target->unknown018 = src.unknown018;
        return true;
    }
    return false;
}
}   // namespace ns_Scaleform_Render_DICommandQueue_AddCommand_NTS_DICommand_GetPixel32

// @f4 0x1422d1760  Scaleform/render/Render_DrawableImage_Queue.h:307
namespace ns_Scaleform_Render_DICommandQueue_AddCommand_NTS_DICommand_GetPixels {
void* Scaleform_Render_DICommandQueue_allocCommandFromPage(void* parent, uint32_t size, void* field);
void Scaleform_Render_DICommand_GetPixels_ctor_DICommand_GetPixels(void* object, void* arg);

struct DICommandQueue
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t pPrev;
    uint64_t pNext;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t CommandSetMutex_pHandlers;
    uint64_t unk38;
    uint64_t CommandSetMutex_pImpl;
    uint64_t CommandSetWC;
    uint64_t pRTCommands;
    uint64_t pCPUModifiedImageList;
    uint64_t pGPUModifiedImageList;
    uint64_t pRTCommandQueue;
    void* unk70;
    bool AddCommand_NTS(void* arg);
};

bool DICommandQueue::AddCommand_NTS(void* src)
{
    void* created = Scaleform_Render_DICommandQueue_allocCommandFromPage(this, 0x30, &unk70);
    if (created != 0) {
        Scaleform_Render_DICommand_GetPixels_ctor_DICommand_GetPixels(created, src);
        return true;
    }
    return false;
}
}   // namespace ns_Scaleform_Render_DICommandQueue_AddCommand_NTS_DICommand_GetPixels

// @f4 0x1422d17a0  Scaleform/render/Render_DrawableImage_Queue.h:307
namespace ns_Scaleform_Render_DICommandQueue_AddCommand_NTS_DICommand_Histogram {
void* Scaleform_Render_DICommandQueue_allocCommandFromPage(void* owner, uint32_t key, void* storage);
void Scaleform_Render_DICommand_Histogram_ctor_DICommand_Histogram(void* entry, void* value);

struct DICommandQueue
{
    void* unk00;
    void* unk08;
    void* pPrev;
    void* pNext;
    void* unk20;
    void* unk28;
    void* CommandSetMutex_pHandlers;
    void* unk38;
    void* CommandSetMutex_pImpl;
    void* CommandSetWC;
    void* pRTCommands;
    void* pCPUModifiedImageList;
    void* pGPUModifiedImageList;
    void* pRTCommandQueue;
    void* storage;
    bool AddCommand_NTS(void* value);
};

bool DICommandQueue::AddCommand_NTS(void* src)
{
    void* entry = Scaleform_Render_DICommandQueue_allocCommandFromPage(this, 0x28, &storage);
    if (entry != 0) {
        Scaleform_Render_DICommand_Histogram_ctor_DICommand_Histogram(entry, src);
        return true;
    }
    return false;
}
}   // namespace ns_Scaleform_Render_DICommandQueue_AddCommand_NTS_DICommand_Histogram

// @f4 0x1422d17e0  Scaleform/render/Render_DrawableImage_Queue.h:307
namespace ns_Scaleform_Render_DICommandQueue_AddCommand_NTS_DICommand_HitTest {
namespace Scaleform {

class Lock {
public:
    char data[0x28];
};

namespace Render {

struct DICommand_HitTest {
    DICommand_HitTest(const DICommand_HitTest& src) throw();   // src: PDB
    char data[0x48];
};

class DICommandQueue {
public:
    void* Scaleform_Render_DICommandQueue_allocCommandFromPage(unsigned size, Lock* lock) throw();   // src: PDB

    char pad[0x70];
    Lock QueueLock;
};

}

// src: PC_PDB_2019 0x1422d0ff0
bool Scaleform_Render_DICommandQueue_AddCommand_NTS_DICommand_HitTest(Render::DICommandQueue* queue, const Render::DICommand_HitTest& src)
{
    void* mem = queue->Scaleform_Render_DICommandQueue_allocCommandFromPage(sizeof(Render::DICommand_HitTest), &queue->QueueLock);
    if (mem) {
        new (mem) Render::DICommand_HitTest(src);
        return true;
    }
    return false;
}

}
}   // namespace ns_Scaleform_Render_DICommandQueue_AddCommand_NTS_DICommand_HitTest

// @f4 0x1422d1820  Scaleform/render/Render_DrawableImage_Queue.h:307
// src: PC_PDB_2019 0x1422d1820 (declaration types; members are read and written at byte offsets)

extern uint8_t Scaleform_Render_DICommand_Merge_vftable[];
uint8_t* Scaleform_Render_DICommandQueue_allocCommandFromPage(uint8_t*, uint32_t, uint8_t*);
void Scaleform_Render_DICommand_SourceRect_ctor_DICommand_SourceRect(uint8_t*, uint8_t*);

bool Scaleform_Render_DICommandQueue_AddCommand_NTS_DICommand_Merge(uint8_t* self, uint8_t* src)
{
    uint8_t* allocCommandFromPage = Scaleform_Render_DICommandQueue_allocCommandFromPage(self, 0x40, (self + 0x70));
    if (((uint64_t)allocCommandFromPage != (uint64_t)0)) {
        Scaleform_Render_DICommand_SourceRect_ctor_DICommand_SourceRect(allocCommandFromPage, src);
        *(uint64_t*)(allocCommandFromPage) = (uint64_t)Scaleform_Render_DICommand_Merge_vftable;
        *(uint32_t*)(allocCommandFromPage + 0x30) = *(uint32_t*)(src + 0x30);
        *(uint32_t*)(allocCommandFromPage + 0x34) = *(uint32_t*)(src + 0x34);
        *(uint32_t*)(allocCommandFromPage + 0x38) = *(uint32_t*)(src + 0x38);
        *(uint32_t*)(allocCommandFromPage + 0x3c) = *(uint32_t*)(src + 0x3c);
        return (uint8_t)0x1 != 0;
    } else {
        return allocCommandFromPage != 0;
    }
}

// @f4 0x1422d1890  Scaleform/render/Render_DrawableImage_Queue.h:307
namespace ns_Scaleform_Render_DICommandQueue_AddCommand_NTS_DICommand_Noise {
void* Scaleform_Render_DICommandQueue_allocCommandFromPage(void* owner, uint32_t key, void* storage);
void Scaleform_Render_DICommand_Noise_ctor_DICommand_Noise(void* entry, void* value);

struct DICommandQueue
{
    void* unk00;
    void* unk08;
    void* pPrev;
    void* pNext;
    void* unk20;
    void* unk28;
    void* CommandSetMutex_pHandlers;
    void* unk38;
    void* CommandSetMutex_pImpl;
    void* CommandSetWC;
    void* pRTCommands;
    void* pCPUModifiedImageList;
    void* pGPUModifiedImageList;
    void* pRTCommandQueue;
    void* storage;
    bool AddCommand_NTS(void* value);
};

bool DICommandQueue::AddCommand_NTS(void* src)
{
    void* entry = Scaleform_Render_DICommandQueue_allocCommandFromPage(this, 0x28, &storage);
    if (entry != 0) {
        Scaleform_Render_DICommand_Noise_ctor_DICommand_Noise(entry, src);
        return true;
    }
    return false;
}
}   // namespace ns_Scaleform_Render_DICommandQueue_AddCommand_NTS_DICommand_Noise

// @f4 0x1422d18d0  Scaleform/render/Render_DrawableImage_Queue.h:307
namespace ns_Scaleform_Render_DICommandQueue_AddCommand_NTS_DICommand_PaletteMap {
struct DICommandQueue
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
    uint8_t unk70;
    bool AddCommand_NTS(void* arg);
};
void* Scaleform_Render_DICommandQueue_allocCommandFromPage(void*,uint32_t,void*);
void Scaleform_Render_DICommand_PaletteMap_ctor_DICommand_PaletteMap(void* result, void* arg);

bool DICommandQueue::AddCommand_NTS(void* src)
{
    void* result = Scaleform_Render_DICommandQueue_allocCommandFromPage(this, 0x40, &unk70);
    if (result != 0)
    {
        Scaleform_Render_DICommand_PaletteMap_ctor_DICommand_PaletteMap(result, src);
        return true;
    }
    return false;
}
}   // namespace ns_Scaleform_Render_DICommandQueue_AddCommand_NTS_DICommand_PaletteMap

// @f4 0x1422d1910  Scaleform/render/Render_DrawableImage_Queue.h:307
namespace ns_Scaleform_Render_DICommandQueue_AddCommand_NTS_DICommand_PerlinNoise {
struct DICommandQueue
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t pPrev;
    uint64_t pNext;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t CommandSetMutex_pHandlers;
    uint64_t unk38;
    uint64_t CommandSetMutex_pImpl;
    uint64_t CommandSetWC;
    uint64_t pRTCommands;
    uint64_t pCPUModifiedImageList;
    uint64_t pGPUModifiedImageList;
    uint64_t pRTCommandQueue;
    uint64_t QueueLock_cs_DebugInfo;
    bool AddCommand_NTS(void* value);
};

void* Scaleform_Render_DICommandQueue_allocCommandFromPage(void* site, uint32_t size, void* storage);
void Scaleform_Render_DICommand_PerlinNoise_ctor_DICommand_PerlinNoise(void* item, void* value);

bool DICommandQueue::AddCommand_NTS(void* src)
{
    void* item = Scaleform_Render_DICommandQueue_allocCommandFromPage(this, 0xb0, &QueueLock_cs_DebugInfo);
    if (item != 0)
    {
        Scaleform_Render_DICommand_PerlinNoise_ctor_DICommand_PerlinNoise(item, src);
        return true;
    }
    return false;
}
}   // namespace ns_Scaleform_Render_DICommandQueue_AddCommand_NTS_DICommand_PerlinNoise

// @f4 0x1422d1950  Scaleform/render/Render_DrawableImage_Queue.h:307
namespace ns_Scaleform_Render_DICommandQueue_AddCommand_NTS_DICommand_PixelDissolve {
namespace Scaleform {

class Lock {
public:
    char data[0x28];
};

namespace Render {

struct DICommand_PixelDissolve {
    DICommand_PixelDissolve(const DICommand_PixelDissolve& src) throw();   // src: PDB
    char data[0x48];
};

class DICommandQueue {
public:
    void* Scaleform_Render_DICommandQueue_allocCommandFromPage(unsigned size, Lock* lock) throw();   // src: PDB

    char pad[0x70];
    Lock QueueLock;
};

}

// src: PC_PDB_2019 0x1422d0ff0
bool Scaleform_Render_DICommandQueue_AddCommand_NTS_DICommand_PixelDissolve(Render::DICommandQueue* queue, const Render::DICommand_PixelDissolve& src)
{
    void* mem = queue->Scaleform_Render_DICommandQueue_allocCommandFromPage(sizeof(Render::DICommand_PixelDissolve), &queue->QueueLock);
    if (mem) {
        new (mem) Render::DICommand_PixelDissolve(src);
        return true;
    }
    return false;
}

}
}   // namespace ns_Scaleform_Render_DICommandQueue_AddCommand_NTS_DICommand_PixelDissolve

// @f4 0x1422d1990  Scaleform/render/Render_DrawableImage_Queue.h:307
namespace ns_Scaleform_Render_DICommandQueue_AddCommand_NTS_DICommand_Scroll {
struct Result;
struct Source;

struct DICommandQueue
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t pPrev;
    uint64_t pNext;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t CommandSetMutex_pHandlers;
    uint64_t unk38;
    uint64_t CommandSetMutex_pImpl;
    uint64_t CommandSetWC;
    uint64_t pRTCommands;
    uint64_t pCPUModifiedImageList;
    uint64_t pGPUModifiedImageList;
    uint64_t pRTCommandQueue;
    uint64_t QueueLock_cs_DebugInfo;
};

struct DICommand_Scroll
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint32_t value1;
    uint32_t value2;
};

struct LocalResult
{
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint32_t value1;
    uint32_t value2;
};

extern uint8_t Scaleform_Render_DICommand_Scroll_vftable;
void* Scaleform_Render_DICommandQueue_allocCommandFromPage(void*, uint32_t, void*);
void Scaleform_Render_DICommand_SourceRect_ctor_DICommand_SourceRect(Result*, Source*);

bool Scaleform_Render_DICommandQueue_AddCommand_NTS_DICommand_Scroll(DICommandQueue* context, DICommand_Scroll* src)
{
    LocalResult* result = reinterpret_cast<LocalResult*>(Scaleform_Render_DICommandQueue_allocCommandFromPage(context, 0x38, &context->QueueLock_cs_DebugInfo));
    if (result != 0)
    {
        Scaleform_Render_DICommand_SourceRect_ctor_DICommand_SourceRect(reinterpret_cast<Result*>(result), reinterpret_cast<Source*>(src));
        result->vtable = &Scaleform_Render_DICommand_Scroll_vftable;
        result->value1 = src->value1;
        result->value2 = src->value2;
        return true;
    }
    return false;
}
}   // namespace ns_Scaleform_Render_DICommandQueue_AddCommand_NTS_DICommand_Scroll

// @f4 0x1422d19f0  Scaleform/render/Render_DrawableImage_Queue.h:307
namespace ns_Scaleform_Render_DICommandQueue_AddCommand_NTS_DICommand_SetPixel32 {
struct DICommandQueue
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t pPrev;
    uint64_t pNext;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t CommandSetMutex_pHandlers;
    uint64_t unk38;
    uint64_t CommandSetMutex_pImpl;
    uint64_t CommandSetWC;
    uint64_t pRTCommands;
    uint64_t pCPUModifiedImageList;
    uint64_t pGPUModifiedImageList;
    uint64_t pRTCommandQueue;
    void* QueueLock_cs_DebugInfo;
    bool AddCommand_NTS(void* value);
};
void* Scaleform_Render_DICommandQueue_allocCommandFromPage(void*,uint32_t,void*);
void Scaleform_Render_DICommand_SetPixel32_ctor_DICommand_SetPixel32(void* entry, void* value);

bool DICommandQueue::AddCommand_NTS(void* src)
{
    void* entry = Scaleform_Render_DICommandQueue_allocCommandFromPage(this, 0x20, (void*)&QueueLock_cs_DebugInfo);
    if (entry != 0) {
        Scaleform_Render_DICommand_SetPixel32_ctor_DICommand_SetPixel32(entry, src);
        return true;
    }
    return false;
}
}   // namespace ns_Scaleform_Render_DICommandQueue_AddCommand_NTS_DICommand_SetPixel32

// @f4 0x1422d1a30  Scaleform/render/Render_DrawableImage_Queue.h:307
namespace ns_Scaleform_Render_DICommandQueue_AddCommand_NTS_DICommand_SetPixels {
void* Scaleform_Render_DICommandQueue_allocCommandFromPage(void* parent, uint32_t size, void* field);
void Scaleform_Render_DICommand_SetPixels_ctor_DICommand_SetPixels(void* object, void* arg);

struct DICommandQueue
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
    void* unk70;
    bool AddCommand_NTS(void* arg);
};

bool DICommandQueue::AddCommand_NTS(void* src)
{
    void* created = Scaleform_Render_DICommandQueue_allocCommandFromPage(this, 0x30, &unk70);
    if (created != 0) {
        Scaleform_Render_DICommand_SetPixels_ctor_DICommand_SetPixels(created, src);
        return true;
    }
    return false;
}
}   // namespace ns_Scaleform_Render_DICommandQueue_AddCommand_NTS_DICommand_SetPixels

// @f4 0x1422d1a70  Scaleform/render/Render_DrawableImage_Queue.h:307
namespace ns_Scaleform_Render_DICommandQueue_AddCommand_NTS_DICommand_Threshold {
namespace Scaleform {

class Lock {
public:
    char data[0x28];
};

namespace Render {

extern char Scaleform_Render_DICommand_Threshold_vftable[];   // src: reasoned

struct DICommand_SourceRect {
    void* vtbl;
    char body[0x28];
    DICommand_SourceRect(const DICommand_SourceRect& src) throw();   // src: PDB
};

struct DICommand_Fill : DICommand_SourceRect {
    unsigned a, b, c, d;
    unsigned char e;
    DICommand_Fill(const DICommand_Fill& src) throw()
        : DICommand_SourceRect(src)
    {
        vtbl = Scaleform_Render_DICommand_Threshold_vftable;
        a = src.a;
        b = src.b;
        c = src.c;
        d = src.d;
        e = src.e;
    }
};

class DICommandQueue {
public:
    void* Scaleform_Render_DICommandQueue_allocCommandFromPage(unsigned size, Lock* lock) throw();   // src: PDB

    char pad[0x70];
    Lock QueueLock;
};

}

// src: PC_PDB_2019 0x1422d1a70
bool Scaleform_Render_DICommandQueue_AddCommand_NTS_DICommand_Threshold(Render::DICommandQueue* queue, const Render::DICommand_Fill& src)
{
    void* mem = queue->Scaleform_Render_DICommandQueue_allocCommandFromPage(sizeof(Render::DICommand_Fill), &queue->QueueLock);
    if (mem) {
        new (mem) Render::DICommand_Fill(src);
        return true;
    }
    return false;
}

}
}   // namespace ns_Scaleform_Render_DICommandQueue_AddCommand_NTS_DICommand_Threshold

// @f4 0x1422d1ae0  Scaleform/kernel/sf_allocator.h:73
namespace ns_Scaleform_Construct_Scaleform_Render_DICommand_ApplyFilter {
struct Object;
struct DICommand_ApplyFilter;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x28];
    void* m30; // +0x30
};

struct DICommand_ApplyFilter
{
    uint8_t pad0[0x30];
    void* pFilter_pObject; // +0x30
};

extern unsigned char Scaleform_Render_DICommand_ApplyFilter_vftable[];
void Scaleform_RefCountImpl_AddRef(void*);
void Scaleform_Render_DICommand_SourceRect_ctor_DICommand_SourceRect(void*, void*);

void* Scaleform_Construct_Scaleform_Render_DICommand_ApplyFilter(Object* p, DICommand_ApplyFilter* source)
{
    if (p != 0)
    {
        Scaleform_Render_DICommand_SourceRect_ctor_DICommand_SourceRect(p, source);
        p->m0 = Scaleform_Render_DICommand_ApplyFilter_vftable;
        if (source->pFilter_pObject != 0)
        {
            Scaleform_RefCountImpl_AddRef(source->pFilter_pObject);
        }
        p->m30 = source->pFilter_pObject;
        return p;
    }
    return 0;
}
}   // namespace ns_Scaleform_Construct_Scaleform_Render_DICommand_ApplyFilter

// @f4 0x1422d1b40  Scaleform/kernel/sf_allocator.h:73
namespace ns_Scaleform_Construct_Scaleform_Render_DICommand_Clear {
struct Object;
struct DICommand_Clear;
struct DrawableImage;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    int m10; // +0x10
};

struct DICommand_Clear
{
    uint8_t pad0[0x8];
    DrawableImage* pImage_pObject; // +0x8
    int FillColor_Raw; // +0x10
};

struct DrawableImage
{
    virtual void vf0();
    virtual void vf1(DICommand_Clear*);
};

extern unsigned char Scaleform_Render_DICommand_vftable[];
extern unsigned char Scaleform_Render_DICommand_Clear_vftable[];

void* Scaleform_Construct_Scaleform_Render_DICommand_Clear(Object* p, DICommand_Clear* source)
{
    if (p != 0)
    {
        p->m0 = Scaleform_Render_DICommand_vftable;
        if (source->pImage_pObject != 0)
        {
            source->pImage_pObject->vf1(source);
        }
        p->m8 = source->pImage_pObject;
        p->m0 = Scaleform_Render_DICommand_Clear_vftable;
        p->m10 = source->FillColor_Raw;
        return p;
    }
    return 0;
}
}   // namespace ns_Scaleform_Construct_Scaleform_Render_DICommand_Clear

// @f4 0x1422d1bb0  Scaleform/kernel/sf_allocator.h:73
namespace ns_Scaleform_Construct_Scaleform_Render_DICommand_ColorTransform {
struct Object;
struct DICommand_ColorTransform;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x28];
    void* m30; // +0x30
    void* m38; // +0x38
    void* m40; // +0x40
    void* m48; // +0x48
};

struct DICommand_ColorTransform
{
    uint8_t pad0[0x30];
    void* m30; // +0x30
    void* m38; // +0x38
    void* m40; // +0x40
    void* m48; // +0x48
};

extern unsigned char Scaleform_Render_DICommand_ColorTransform_vftable[];
void Scaleform_Render_DICommand_SourceRect_ctor_DICommand_SourceRect(void*, void*);

void* Scaleform_Construct_Scaleform_Render_DICommand_ColorTransform(Object* p, DICommand_ColorTransform* source)
{
    if (p != 0)
    {
        Scaleform_Render_DICommand_SourceRect_ctor_DICommand_SourceRect(p, source);
        p->m0 = Scaleform_Render_DICommand_ColorTransform_vftable;
        p->m30 = source->m30;
        p->m38 = source->m38;
        p->m40 = source->m40;
        p->m48 = source->m48;
        return p;
    }
    return 0;
}
}   // namespace ns_Scaleform_Construct_Scaleform_Render_DICommand_ColorTransform

// @f4 0x1422d1c10  Scaleform/kernel/sf_allocator.h:73
namespace ns_Scaleform_Construct_Scaleform_Render_DICommand_Compare {
struct Object;
struct DICommand_Compare;
struct DrawableImage;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x28];
    void* m30; // +0x30
};

struct DICommand_Compare
{
    uint8_t pad0[0x30];
    DrawableImage* pImageCompare1_pObject; // +0x30
};

struct DrawableImage
{
    virtual void vf0();
    virtual void vf1();
};

extern unsigned char Scaleform_Render_DICommand_Compare_vftable[];
void Scaleform_Render_DICommand_SourceRect_ctor_DICommand_SourceRect(void*, void*);

void* Scaleform_Construct_Scaleform_Render_DICommand_Compare(Object* p, DICommand_Compare* source)
{
    if (p != 0)
    {
        Scaleform_Render_DICommand_SourceRect_ctor_DICommand_SourceRect(p, source);
        p->m0 = Scaleform_Render_DICommand_Compare_vftable;
        if (source->pImageCompare1_pObject != 0)
        {
            source->pImageCompare1_pObject->vf1();
        }
        p->m30 = source->pImageCompare1_pObject;
        return p;
    }
    return 0;
}
}   // namespace ns_Scaleform_Construct_Scaleform_Render_DICommand_Compare

// @f4 0x1422d1c70  Scaleform/kernel/sf_allocator.h:73
namespace ns_Scaleform_Construct_Scaleform_Render_DICommand_CopyChannel {
struct Object;
struct DICommand_CopyChannel;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x28];
    int m30; // +0x30
    int m34; // +0x34
};

struct DICommand_CopyChannel
{
    uint8_t pad0[0x30];
    int SourceChannel; // +0x30
    int DestChannel; // +0x34
};

extern unsigned char Scaleform_Render_DICommand_CopyChannel_vftable[];
void Scaleform_Render_DICommand_SourceRect_ctor_DICommand_SourceRect(void*, void*);

void* Scaleform_Construct_Scaleform_Render_DICommand_CopyChannel(Object* p, DICommand_CopyChannel* source)
{
    if (p != 0)
    {
        Scaleform_Render_DICommand_SourceRect_ctor_DICommand_SourceRect(p, source);
        p->m0 = Scaleform_Render_DICommand_CopyChannel_vftable;
        p->m30 = source->SourceChannel;
        p->m34 = source->DestChannel;
        return p;
    }
    return 0;
}
}   // namespace ns_Scaleform_Construct_Scaleform_Render_DICommand_CopyChannel

// @f4 0x1422d1cc0  Scaleform/kernel/sf_allocator.h:73
namespace ns_Scaleform_Construct_Scaleform_Render_DICommand_CopyPixels {
struct Object;
struct DICommand_CopyPixels;
struct DrawableImage;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x28];
    void* m30; // +0x30
    int m38; // +0x38
    int m3c; // +0x3c
    unsigned char m40; // +0x40
};

struct DICommand_CopyPixels
{
    uint8_t pad0[0x30];
    DrawableImage* m30; // +0x30
    int m38; // +0x38
    int m3c; // +0x3c
    unsigned char m40; // +0x40
};

struct DrawableImage
{
    virtual void vf0();
    virtual void vf1();
};

extern unsigned char Scaleform_Render_DICommand_CopyPixels_vftable[];
void Scaleform_Render_DICommand_SourceRect_ctor_DICommand_SourceRect(void*, void*);

void* Scaleform_Construct_Scaleform_Render_DICommand_CopyPixels(Object* p, DICommand_CopyPixels* source)
{
    if (p != 0)
    {
        Scaleform_Render_DICommand_SourceRect_ctor_DICommand_SourceRect(p, source);
        p->m0 = Scaleform_Render_DICommand_CopyPixels_vftable;
        if (source->m30 != 0)
        {
            source->m30->vf1();
        }
        p->m30 = source->m30;
        int value = source->m3c;
        p->m38 = source->m38;
        p->m3c = value;
        p->m40 = source->m40;
        return p;
    }
    return 0;
}
}   // namespace ns_Scaleform_Construct_Scaleform_Render_DICommand_CopyPixels

// @f4 0x1422d1d30  Scaleform/kernel/sf_allocator.h:73
namespace ns_Scaleform_Construct_Scaleform_Render_DICommand_CreateTexture {
struct Object;
struct DICommand_CreateTexture;
struct DrawableImage;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
};

struct DICommand_CreateTexture
{
    uint8_t pad0[0x8];
    DrawableImage* m8; // +0x8
};

struct DrawableImage
{
    virtual void vf0();
    virtual void* vf1(DICommand_CreateTexture*);
};

extern unsigned char Scaleform_Render_DICommand_vftable[];
extern unsigned char Scaleform_Render_DICommand_CreateTexture_vftable[];

void* Scaleform_Construct_Scaleform_Render_DICommand_CreateTexture(Object* p, DICommand_CreateTexture* source)
{
    if (p != 0)
    {
        p->m0 = Scaleform_Render_DICommand_vftable;
        if (source->m8 != 0)
        {
            source->m8->vf1(source);
        }
        p->m8 = source->m8;
        p->m0 = Scaleform_Render_DICommand_CreateTexture_vftable;
        return p;
    }
    return 0;
}
}   // namespace ns_Scaleform_Construct_Scaleform_Render_DICommand_CreateTexture

// @f4 0x1422d1db0  Scaleform/kernel/sf_allocator.h:73
namespace ns_Scaleform_Construct_Scaleform_Render_DICommand_FloodFill {
struct Object;
struct DICommand_FloodFill;
struct DrawableImage;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    int m10; // +0x10
    int m14; // +0x14
    int m18; // +0x18
};

struct DICommand_FloodFill
{
    uint8_t pad0[0x8];
    DrawableImage* m8; // +0x8
    int m10; // +0x10
    int m14; // +0x14
    int m18; // +0x18
};

struct DrawableImage
{
    virtual void vf0();
    virtual void vf1(DICommand_FloodFill*);
};

extern unsigned char Scaleform_Render_DICommand_vftable[];
extern unsigned char Scaleform_Render_DICommand_FloodFill_vftable[];

void* Scaleform_Construct_Scaleform_Render_DICommand_FloodFill(Object* p, DICommand_FloodFill* source)
{
    if (p != 0)
    {
        p->m0 = Scaleform_Render_DICommand_vftable;
        if (source->m8 != 0)
        {
            source->m8->vf1(source);
        }
        p->m8 = source->m8;
        p->m0 = Scaleform_Render_DICommand_FloodFill_vftable;
        int value = source->m14;
        p->m10 = source->m10;
        p->m14 = value;
        p->m18 = source->m18;
        return p;
    }
    return 0;
}
}   // namespace ns_Scaleform_Construct_Scaleform_Render_DICommand_FloodFill

// @f4 0x1422d1e30  Scaleform/kernel/sf_allocator.h:73
namespace ns_Scaleform_Construct_Scaleform_Render_DICommand_GetPixel32 {
struct Object;
struct DICommand_GetPixel32;
struct DrawableImage;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    int m10; // +0x10
    int m14; // +0x14
    void* m18; // +0x18
};

struct DICommand_GetPixel32
{
    uint8_t pad0[0x8];
    DrawableImage* m8; // +0x8
    int X; // +0x10
    int Y; // +0x14
    void* Result; // +0x18
};

struct DrawableImage
{
    virtual void vf0();
    virtual void* vf1(DICommand_GetPixel32*);
};

extern unsigned char Scaleform_Render_DICommand_vftable[];
extern unsigned char Scaleform_Render_DICommand_GetPixel32_vftable[];

void* Scaleform_Construct_Scaleform_Render_DICommand_GetPixel32(Object* p, DICommand_GetPixel32* source)
{
    if (p != 0)
    {
        p->m0 = Scaleform_Render_DICommand_vftable;
        if (source->m8 != 0)
        {
            source->m8->vf1(source);
        }
        p->m8 = source->m8;
        p->m0 = Scaleform_Render_DICommand_GetPixel32_vftable;
        p->m10 = source->X;
        p->m14 = source->Y;
        p->m18 = source->Result;
        return p;
    }
    return 0;
}
}   // namespace ns_Scaleform_Construct_Scaleform_Render_DICommand_GetPixel32

// @f4 0x1422d1ed0  Scaleform/kernel/sf_allocator.h:73
namespace ns_Scaleform_Construct_Scaleform_Render_DICommand_Merge {
struct Object;
struct DICommand_Merge;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x28];
    int m30; // +0x30
    int m34; // +0x34
    int m38; // +0x38
    int m3c; // +0x3c
};

struct DICommand_Merge
{
    uint8_t pad0[0x30];
    int RedMultiplier; // +0x30
    int GreenMultiplier; // +0x34
    int BlueMultiplier; // +0x38
    int AlphaMultiplier; // +0x3c
};

extern unsigned char Scaleform_Render_DICommand_Merge_vftable[];
void Scaleform_Render_DICommand_SourceRect_ctor_DICommand_SourceRect(void*, void*);

void* Scaleform_Construct_Scaleform_Render_DICommand_Merge(Object* p, DICommand_Merge* source)
{
    if (p != 0)
    {
        Scaleform_Render_DICommand_SourceRect_ctor_DICommand_SourceRect(p, source);
        p->m0 = Scaleform_Render_DICommand_Merge_vftable;
        p->m30 = source->RedMultiplier;
        p->m34 = source->GreenMultiplier;
        p->m38 = source->BlueMultiplier;
        p->m3c = source->AlphaMultiplier;
        return p;
    }
    return 0;
}
}   // namespace ns_Scaleform_Construct_Scaleform_Render_DICommand_Merge

// @f4 0x1422d1f70  Scaleform/kernel/sf_allocator.h:73
namespace ns_Scaleform_Construct_Scaleform_Render_DICommand_Scroll {
struct Object;
struct DICommand_Scroll;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x28];
    int m30; // +0x30
    int m34; // +0x34
};

struct DICommand_Scroll
{
    uint8_t pad0[0x30];
    int X; // +0x30
    int Y; // +0x34
};

extern unsigned char Scaleform_Render_DICommand_Scroll_vftable[];
void Scaleform_Render_DICommand_SourceRect_ctor_DICommand_SourceRect(void*, void*);

void* Scaleform_Construct_Scaleform_Render_DICommand_Scroll(Object* p, DICommand_Scroll* source)
{
    if (p != 0)
    {
        Scaleform_Render_DICommand_SourceRect_ctor_DICommand_SourceRect(p, source);
        p->m0 = Scaleform_Render_DICommand_Scroll_vftable;
        p->m30 = source->X;
        p->m34 = source->Y;
        return p;
    }
    return 0;
}
}   // namespace ns_Scaleform_Construct_Scaleform_Render_DICommand_Scroll

// @f4 0x1422d1fe0  Scaleform/kernel/sf_allocator.h:73
namespace ns_Scaleform_Construct_Scaleform_Render_DICommand_Threshold {
struct Object;
struct DICommand_Threshold;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x28];
    int m30; // +0x30
    int m34; // +0x34
    int m38; // +0x38
    int m3c; // +0x3c
    unsigned char m40; // +0x40
};

struct DICommand_Threshold
{
    uint8_t pad0[0x30];
    int Operation; // +0x30
    int Threshold; // +0x34
    int ThresholdColor; // +0x38
    int Mask; // +0x3c
    unsigned char CopySource; // +0x40
};

extern unsigned char Scaleform_Render_DICommand_Threshold_vftable[];
void Scaleform_Render_DICommand_SourceRect_ctor_DICommand_SourceRect(void*, void*);

void* Scaleform_Construct_Scaleform_Render_DICommand_Threshold(Object* p, DICommand_Threshold* source)
{
    if (p != 0)
    {
        Scaleform_Render_DICommand_SourceRect_ctor_DICommand_SourceRect(p, source);
        p->m0 = Scaleform_Render_DICommand_Threshold_vftable;
        p->m30 = source->Operation;
        p->m34 = source->Threshold;
        p->m38 = source->ThresholdColor;
        p->m3c = source->Mask;
        p->m40 = source->CopySource;
        return p;
    }
    return 0;
}
}   // namespace ns_Scaleform_Construct_Scaleform_Render_DICommand_Threshold

// @f4 0x1422d2070  Scaleform/render/Render_DrawableImage.cpp:605
namespace ns_Scaleform_Render_DrawableImage_addCommand_DICommand_ApplyFilter {
struct DrawableImage;
struct DrawableImageContext;
struct Context;
struct DICommand_ApplyFilter;

struct DrawableImage
{
    uint8_t pad0[0x50];
    void* pQueue; // +0x50
    uint8_t pad58[0x58];
    DrawableImageContext* pContext; // +0xb0
    void addCommand(DICommand_ApplyFilter* apArg2);
};

struct DrawableImageContext
{
    uint8_t pad0[0x148];
    Context* pControlContext; // +0x148
};

struct Context
{
    uint8_t pad0[0x93];
    unsigned char DIChangesRequired; // +0x93
};

struct DICommand_ApplyFilter
{
    virtual void vf0();
    virtual void GetType();
    virtual void GetCPUCaps();
    virtual unsigned char GetRenderCaps();
};

void Scaleform_Render_DICommandQueue_AddCommand_DICommand_ApplyFilter(void*, void*);
void Scaleform_Render_DICommandQueue_ExecuteCommandsAndWait(void*);
unsigned char Scaleform_Render_DICommand_ExecuteSWOnAddCommand(void*, DrawableImage*);

void DrawableImage::addCommand(DICommand_ApplyFilter* cmd)
{
    if (pContext != 0)
    {
        if (pContext->pControlContext != 0)
        {
            pContext->pControlContext->DIChangesRequired = 1;
        }
    }
    if ((Scaleform_Render_DICommand_ExecuteSWOnAddCommand(cmd, this)) == 0)
    {
        Scaleform_Render_DICommandQueue_AddCommand_DICommand_ApplyFilter(pQueue, cmd);
        if ((cmd->GetRenderCaps() & 0x10) != 0)
        {
            Scaleform_Render_DICommandQueue_ExecuteCommandsAndWait(pQueue);
        }
    }
}
}   // namespace ns_Scaleform_Render_DrawableImage_addCommand_DICommand_ApplyFilter

// @f4 0x1422d20e0  Scaleform/render/Render_DrawableImage.cpp:605
namespace ns_Scaleform_Render_DrawableImage_addCommand_DICommand_Clear {
struct DrawableImage;
struct DrawableImageContext;
struct Context;
struct DICommand_Clear;

struct DrawableImage
{
    uint8_t pad0[0x50];
    void* pQueue; // +0x50
    uint8_t pad58[0x58];
    DrawableImageContext* pContext; // +0xb0
    void addCommand(DICommand_Clear* apArg2);
};

struct DrawableImageContext
{
    uint8_t pad0[0x148];
    Context* pControlContext; // +0x148
};

struct Context
{
    uint8_t pad0[0x93];
    unsigned char DIChangesRequired; // +0x93
};

struct DICommand_Clear
{
    virtual void vf0();
    virtual void GetType();
    virtual void GetCPUCaps();
    virtual unsigned char GetRenderCaps();
};

void Scaleform_Render_DICommandQueue_AddCommand_DICommand_Clear(void*, void*);
void Scaleform_Render_DICommandQueue_ExecuteCommandsAndWait(void*);
unsigned char Scaleform_Render_DICommand_ExecuteSWOnAddCommand(void*, DrawableImage*);

void DrawableImage::addCommand(DICommand_Clear* cmd)
{
    if (pContext != 0)
    {
        if (pContext->pControlContext != 0)
        {
            pContext->pControlContext->DIChangesRequired = 1;
        }
    }
    if ((Scaleform_Render_DICommand_ExecuteSWOnAddCommand(cmd, this)) == 0)
    {
        Scaleform_Render_DICommandQueue_AddCommand_DICommand_Clear(pQueue, cmd);
        if ((cmd->GetRenderCaps() & 0x10) != 0)
        {
            Scaleform_Render_DICommandQueue_ExecuteCommandsAndWait(pQueue);
        }
    }
}
}   // namespace ns_Scaleform_Render_DrawableImage_addCommand_DICommand_Clear

// @f4 0x1422d2150  Scaleform/render/Render_DrawableImage.cpp:605
namespace ns_Scaleform_Render_DrawableImage_addCommand_DICommand_ColorTransform {
struct DrawableImage;
struct DrawableImageContext;
struct Context;
struct DICommand_ColorTransform;

struct DrawableImage
{
    uint8_t pad0[0x50];
    void* pQueue; // +0x50
    uint8_t pad58[0x58];
    DrawableImageContext* pContext; // +0xb0
    void addCommand(DICommand_ColorTransform* apArg2);
};

struct DrawableImageContext
{
    uint8_t pad0[0x148];
    Context* pControlContext; // +0x148
};

struct Context
{
    uint8_t pad0[0x93];
    unsigned char DIChangesRequired; // +0x93
};

struct DICommand_ColorTransform
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual unsigned char vf3();
};

void Scaleform_Render_DICommandQueue_AddCommand_NTS_DICommand_ColorTransform(void*, void*);
void Scaleform_Render_DICommandQueue_ExecuteCommandsAndWait(void*);
unsigned char Scaleform_Render_DICommand_ExecuteSWOnAddCommand(void*, DrawableImage*);

void DrawableImage::addCommand(DICommand_ColorTransform* cmd)
{
    if (pContext != 0)
    {
        if (pContext->pControlContext != 0)
        {
            pContext->pControlContext->DIChangesRequired = 1;
        }
    }
    if ((Scaleform_Render_DICommand_ExecuteSWOnAddCommand(cmd, this)) == 0)
    {
        Scaleform_Render_DICommandQueue_AddCommand_NTS_DICommand_ColorTransform(pQueue, cmd);
        if ((cmd->vf3() & 0x10) != 0)
        {
            Scaleform_Render_DICommandQueue_ExecuteCommandsAndWait(pQueue);
        }
    }
}
}   // namespace ns_Scaleform_Render_DrawableImage_addCommand_DICommand_ColorTransform

// @f4 0x1422d21c0  Scaleform/render/Render_DrawableImage.cpp:605
namespace ns_Scaleform_Render_DrawableImage_addCommand_DICommand_Compare {
struct DrawableImage;
struct DrawableImageContext;
struct Context;
struct DICommand_Compare;

struct DrawableImage
{
    uint8_t pad0[0x50];
    void* m50; // +0x50
    uint8_t pad58[0x58];
    DrawableImageContext* mb0; // +0xb0
    void addCommand(DICommand_Compare* apArg2);
};

struct DrawableImageContext
{
    uint8_t pad0[0x148];
    Context* pControlContext; // +0x148
};

struct Context
{
    uint8_t pad0[0x93];
    unsigned char DIChangesRequired; // +0x93
};

struct DICommand_Compare
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual unsigned char vf3();
};

void Scaleform_Render_DICommandQueue_AddCommand_DICommand_Compare(void*, void*);
void Scaleform_Render_DICommandQueue_ExecuteCommandsAndWait(void*);
unsigned char Scaleform_Render_DICommand_ExecuteSWOnAddCommand(void*, DrawableImage*);

void DrawableImage::addCommand(DICommand_Compare* cmd)
{
    if (mb0 != 0)
    {
        if (mb0->pControlContext != 0)
        {
            mb0->pControlContext->DIChangesRequired = 1;
        }
    }
    if ((Scaleform_Render_DICommand_ExecuteSWOnAddCommand(cmd, this)) == 0)
    {
        Scaleform_Render_DICommandQueue_AddCommand_DICommand_Compare(m50, cmd);
        if ((cmd->vf3() & 0x10) != 0)
        {
            Scaleform_Render_DICommandQueue_ExecuteCommandsAndWait(m50);
        }
    }
}
}   // namespace ns_Scaleform_Render_DrawableImage_addCommand_DICommand_Compare

// @f4 0x1422d2230  Scaleform/render/Render_DrawableImage.cpp:605
namespace ns_Scaleform_Render_DrawableImage_addCommand_DICommand_CopyChannel {
struct DrawableImage;
struct DrawableImageContext;
struct Context;
struct DICommandQueue;
struct Object5;
struct DICommand_CopyChannel;

struct DrawableImage
{
    uint8_t pad0[0x50];
    DICommandQueue* m50; // +0x50
    uint8_t pad58[0x58];
    DrawableImageContext* mb0; // +0xb0
    void addCommand(DICommand_CopyChannel* apArg2);
};

struct DrawableImageContext
{
    uint8_t pad0[0x148];
    Context* pControlContext; // +0x148
};

struct Context
{
    uint8_t pad0[0x93];
    unsigned char DIChangesRequired; // +0x93
};

struct DICommandQueue
{
    uint8_t pad0[0x70];
    unsigned char m70; // +0x70
};

struct Object5
{
    void* m0; // +0x0
    uint8_t pad8[0x28];
    int m30; // +0x30
    int m34; // +0x34
};

struct DICommand_CopyChannel
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual unsigned char vf3();
    uint8_t pad8[0x28];
    int m30; // +0x30
    int m34; // +0x34
};

extern unsigned char Scaleform_Render_DICommand_CopyChannel_vftable[];
void Scaleform_Render_DICommand_SourceRect_ctor_DICommand_SourceRect(Object5*, void*);
void Scaleform_Render_DICommandQueue_ExecuteCommandsAndWait(void*);
unsigned char Scaleform_Render_DICommand_ExecuteSWOnAddCommand(void*, DrawableImage*);
Object5* Scaleform_Render_DICommandQueue_allocCommandFromPage(void*, int, void*);

void DrawableImage::addCommand(DICommand_CopyChannel* cmd)
{
    if (mb0 != 0)
    {
        if (mb0->pControlContext != 0)
        {
            mb0->pControlContext->DIChangesRequired = 1;
        }
    }
    unsigned char result = Scaleform_Render_DICommand_ExecuteSWOnAddCommand(cmd, this);
    if (result == 0)
    {
        Object5* result2 = Scaleform_Render_DICommandQueue_allocCommandFromPage(m50, 0x38, &m50->m70);
        if (result2 != 0)
        {
            Scaleform_Render_DICommand_SourceRect_ctor_DICommand_SourceRect(result2, cmd);
            result2->m0 = Scaleform_Render_DICommand_CopyChannel_vftable;
            result2->m30 = cmd->m30;
            result2->m34 = cmd->m34;
        }
        unsigned char result4 = cmd->vf3();
        if ((result4 & 0x10) != 0)
        {
            Scaleform_Render_DICommandQueue_ExecuteCommandsAndWait(m50);
        }
    }
}
}   // namespace ns_Scaleform_Render_DrawableImage_addCommand_DICommand_CopyChannel

// @f4 0x1422d22e0  Scaleform/render/Render_DrawableImage.cpp:605
namespace ns_Scaleform_Render_DrawableImage_addCommand_DICommand_CopyPixels {
struct DrawableImage;
struct DrawableImageContext;
struct Context;
struct DICommand_CopyPixels;

struct DrawableImage
{
    uint8_t pad0[0x50];
    void* m50; // +0x50
    uint8_t pad58[0x58];
    DrawableImageContext* mb0; // +0xb0
    void addCommand(DICommand_CopyPixels* apArg2);
};

struct DrawableImageContext
{
    uint8_t pad0[0x148];
    Context* pControlContext; // +0x148
};

struct Context
{
    uint8_t pad0[0x93];
    unsigned char DIChangesRequired; // +0x93
};

struct DICommand_CopyPixels
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual unsigned char vf3();
};

void Scaleform_Render_DICommandQueue_AddCommand_NTS_DICommand_CopyPixels(void*, void*);
void Scaleform_Render_DICommandQueue_ExecuteCommandsAndWait(void*);
unsigned char Scaleform_Render_DICommand_ExecuteSWOnAddCommand(void*, DrawableImage*);

void DrawableImage::addCommand(DICommand_CopyPixels* cmd)
{
    if (mb0 != 0)
    {
        if (mb0->pControlContext != 0)
        {
            mb0->pControlContext->DIChangesRequired = 1;
        }
    }
    if ((Scaleform_Render_DICommand_ExecuteSWOnAddCommand(cmd, this)) == 0)
    {
        Scaleform_Render_DICommandQueue_AddCommand_NTS_DICommand_CopyPixels(m50, cmd);
        if ((cmd->vf3() & 0x10) != 0)
        {
            Scaleform_Render_DICommandQueue_ExecuteCommandsAndWait(m50);
        }
    }
}
}   // namespace ns_Scaleform_Render_DrawableImage_addCommand_DICommand_CopyPixels

// @f4 0x1422d2350  Scaleform/render/Render_DrawableImage.cpp:605
namespace ns_Scaleform_Render_DrawableImage_addCommand_DICommand_CreateTexture {
struct DrawableImage;
struct DrawableImageContext;
struct Context;
struct DICommand_CreateTexture;

struct DrawableImage
{
    uint8_t pad0[0x50];
    void* m50; // +0x50
    uint8_t pad58[0x58];
    DrawableImageContext* mb0; // +0xb0
    void addCommand(DICommand_CreateTexture* apArg2);
};

struct DrawableImageContext
{
    uint8_t pad0[0x148];
    Context* pControlContext; // +0x148
};

struct Context
{
    uint8_t pad0[0x93];
    unsigned char DIChangesRequired; // +0x93
};

struct DICommand_CreateTexture
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual unsigned char vf3();
};

void Scaleform_Render_DICommandQueue_AddCommand_DICommand_CreateTexture(void*, void*);
void Scaleform_Render_DICommandQueue_ExecuteCommandsAndWait(void*);
unsigned char Scaleform_Render_DICommand_ExecuteSWOnAddCommand(void*, DrawableImage*);

void DrawableImage::addCommand(DICommand_CreateTexture* cmd)
{
    if (mb0 != 0)
    {
        if (mb0->pControlContext != 0)
        {
            mb0->pControlContext->DIChangesRequired = 1;
        }
    }
    if ((Scaleform_Render_DICommand_ExecuteSWOnAddCommand(cmd, this)) == 0)
    {
        Scaleform_Render_DICommandQueue_AddCommand_DICommand_CreateTexture(m50, cmd);
        if ((cmd->vf3() & 0x10) != 0)
        {
            Scaleform_Render_DICommandQueue_ExecuteCommandsAndWait(m50);
        }
    }
}
}   // namespace ns_Scaleform_Render_DrawableImage_addCommand_DICommand_CreateTexture

// @f4 0x1422d23c0  Scaleform/render/Render_DrawableImage.cpp:605
namespace ns_Scaleform_Render_DrawableImage_addCommand_DICommand_Draw {
struct DrawableImage;
struct DrawableImageContext;
struct Context;
struct DICommandQueue;
struct DICommand_Draw;

struct DrawableImage
{
    uint8_t pad0[0x50];
    DICommandQueue* m50; // +0x50
    uint8_t pad58[0x58];
    DrawableImageContext* mb0; // +0xb0
    void addCommand(DICommand_Draw* apArg2);
};

struct DrawableImageContext
{
    uint8_t pad0[0x148];
    Context* pControlContext; // +0x148
};

struct Context
{
    uint8_t pad0[0x93];
    unsigned char DIChangesRequired; // +0x93
};

struct DICommandQueue
{
    uint8_t pad0[0x70];
    unsigned char m70; // +0x70
};

struct DICommand_Draw
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual unsigned char vf3();
};

void Scaleform_Render_DICommand_Draw_ctor(void*, void*);
void Scaleform_Render_DICommandQueue_ExecuteCommandsAndWait(void*);
unsigned char Scaleform_Render_DICommand_ExecuteSWOnAddCommand(void*, DrawableImage*);
void* Scaleform_Render_DICommandQueue_allocCommandFromPage(void*, int, void*);

void DrawableImage::addCommand(DICommand_Draw* cmd)
{
    if (mb0 != 0)
    {
        if (mb0->pControlContext != 0)
        {
            mb0->pControlContext->DIChangesRequired = 1;
        }
    }
    unsigned char result = Scaleform_Render_DICommand_ExecuteSWOnAddCommand(cmd, this);
    if (result == 0)
    {
        void* result2 = Scaleform_Render_DICommandQueue_allocCommandFromPage(m50, 0x30, &m50->m70);
        if (result2 != 0)
        {
            Scaleform_Render_DICommand_Draw_ctor(result2, cmd);
        }
        unsigned char result4 = cmd->vf3();
        if ((result4 & 0x10) != 0)
        {
            Scaleform_Render_DICommandQueue_ExecuteCommandsAndWait(m50);
        }
    }
}
}   // namespace ns_Scaleform_Render_DrawableImage_addCommand_DICommand_Draw

// @f4 0x1422d2450  Scaleform/render/Render_DrawableImage.cpp:605
namespace ns_Scaleform_Render_DrawableImage_addCommand_DICommand_FillRect {
struct DrawableImage;
struct DrawableImageContext;
struct Context;
struct DICommandQueue;
struct DICommand_FillRect;

struct DrawableImage
{
    uint8_t pad0[0x50];
    DICommandQueue* m50; // +0x50
    uint8_t pad58[0x58];
    DrawableImageContext* mb0; // +0xb0
    void addCommand(DICommand_FillRect* apArg2);
};

struct DrawableImageContext
{
    uint8_t pad0[0x148];
    Context* pControlContext; // +0x148
};

struct Context
{
    uint8_t pad0[0x93];
    unsigned char DIChangesRequired; // +0x93
};

struct DICommandQueue
{
    uint8_t pad0[0x70];
    unsigned char m70; // +0x70
};

struct DICommand_FillRect
{
    virtual void vf0();
    virtual void GetType();
    virtual void GetCPUCaps();
    virtual unsigned char GetRenderCaps();
};

void Scaleform_Render_DICommand_FillRect_ctor_DICommand_FillRect(void*, void*);
void Scaleform_Render_DICommandQueue_ExecuteCommandsAndWait(void*);
unsigned char Scaleform_Render_DICommand_ExecuteSWOnAddCommand(void*, DrawableImage*);
void* Scaleform_Render_DICommandQueue_allocCommandFromPage(void*, int, void*);

void DrawableImage::addCommand(DICommand_FillRect* cmd)
{
    if (mb0 != 0)
    {
        if (mb0->pControlContext != 0)
        {
            mb0->pControlContext->DIChangesRequired = 1;
        }
    }
    unsigned char result = Scaleform_Render_DICommand_ExecuteSWOnAddCommand(cmd, this);
    if (result == 0)
    {
        void* result2 = Scaleform_Render_DICommandQueue_allocCommandFromPage(m50, 0x28, &m50->m70);
        if (result2 != 0)
        {
            Scaleform_Render_DICommand_FillRect_ctor_DICommand_FillRect(result2, cmd);
        }
        unsigned char result4 = cmd->GetRenderCaps();
        if ((result4 & 0x10) != 0)
        {
            Scaleform_Render_DICommandQueue_ExecuteCommandsAndWait(m50);
        }
    }
}
}   // namespace ns_Scaleform_Render_DrawableImage_addCommand_DICommand_FillRect

// @f4 0x1422d24e0  Scaleform/render/Render_DrawableImage.cpp:605
namespace ns_Scaleform_Render_DrawableImage_addCommand_DICommand_FloodFill {
struct DrawableImage;
struct DrawableImageContext;
struct Context;
struct DICommand_FloodFill;

struct DrawableImage
{
    uint8_t pad0[0x50];
    void* m50; // +0x50
    uint8_t pad58[0x58];
    DrawableImageContext* mb0; // +0xb0
    void addCommand(DICommand_FloodFill* apArg2);
};

struct DrawableImageContext
{
    uint8_t pad0[0x148];
    Context* pControlContext; // +0x148
};

struct Context
{
    uint8_t pad0[0x93];
    unsigned char DIChangesRequired; // +0x93
};

struct DICommand_FloodFill
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual unsigned char vf3();
};

void Scaleform_Render_DICommandQueue_AddCommand_NTS_DICommand_FloodFill(void*, void*);
void Scaleform_Render_DICommandQueue_ExecuteCommandsAndWait(void*);
unsigned char Scaleform_Render_DICommand_ExecuteSWOnAddCommand(void*, DrawableImage*);

void DrawableImage::addCommand(DICommand_FloodFill* cmd)
{
    if (mb0 != 0)
    {
        if (mb0->pControlContext != 0)
        {
            mb0->pControlContext->DIChangesRequired = 1;
        }
    }
    if ((Scaleform_Render_DICommand_ExecuteSWOnAddCommand(cmd, this)) == 0)
    {
        Scaleform_Render_DICommandQueue_AddCommand_NTS_DICommand_FloodFill(m50, cmd);
        if ((cmd->vf3() & 0x10) != 0)
        {
            Scaleform_Render_DICommandQueue_ExecuteCommandsAndWait(m50);
        }
    }
}
}   // namespace ns_Scaleform_Render_DrawableImage_addCommand_DICommand_FloodFill

// @f4 0x1422d2550  Scaleform/render/Render_DrawableImage.cpp:605
namespace ns_Scaleform_Render_DrawableImage_addCommand_DICommand_GetColorBoundsRect {
struct DrawableImage;
struct DrawableImageContext;
struct Context;
struct DICommandQueue;
struct DICommand_GetColorBoundsRect;

struct DrawableImage
{
    uint8_t pad0[0x50];
    DICommandQueue* m50; // +0x50
    uint8_t pad58[0x58];
    DrawableImageContext* mb0; // +0xb0
    void addCommand(DICommand_GetColorBoundsRect* apArg2);
};

struct DrawableImageContext
{
    uint8_t pad0[0x148];
    Context* pControlContext; // +0x148
};

struct Context
{
    uint8_t pad0[0x93];
    unsigned char DIChangesRequired; // +0x93
};

struct DICommandQueue
{
    uint8_t pad0[0x70];
    unsigned char m70; // +0x70
};

struct DICommand_GetColorBoundsRect
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual unsigned char vf3();
};

void Scaleform_Render_DICommand_GetColorBoundsRect_ctor_DICommand_GetColorBoundsRect(void*, void*);
void Scaleform_Render_DICommandQueue_ExecuteCommandsAndWait(void*);
unsigned char Scaleform_Render_DICommand_ExecuteSWOnAddCommand(void*, DrawableImage*);
void* Scaleform_Render_DICommandQueue_allocCommandFromPage(void*, int, void*);

void DrawableImage::addCommand(DICommand_GetColorBoundsRect* cmd)
{
    if (mb0 != 0)
    {
        if (mb0->pControlContext != 0)
        {
            mb0->pControlContext->DIChangesRequired = 1;
        }
    }
    unsigned char result = Scaleform_Render_DICommand_ExecuteSWOnAddCommand(cmd, this);
    if (result == 0)
    {
        void* result2 = Scaleform_Render_DICommandQueue_allocCommandFromPage(m50, 0x28, &m50->m70);
        if (result2 != 0)
        {
            Scaleform_Render_DICommand_GetColorBoundsRect_ctor_DICommand_GetColorBoundsRect(result2, cmd);
        }
        unsigned char result4 = cmd->vf3();
        if ((result4 & 0x10) != 0)
        {
            Scaleform_Render_DICommandQueue_ExecuteCommandsAndWait(m50);
        }
    }
}
}   // namespace ns_Scaleform_Render_DrawableImage_addCommand_DICommand_GetColorBoundsRect

// @f4 0x1422d25e0  Scaleform/render/Render_DrawableImage.cpp:605
namespace ns_Scaleform_Render_DrawableImage_addCommand_DICommand_GetPixel32 {
struct DrawableImage;
struct DrawableImageContext;
struct Context;
struct DICommand_GetPixel32;

struct DrawableImage
{
    uint8_t pad0[0x50];
    void* m50; // +0x50
    uint8_t pad58[0x58];
    DrawableImageContext* mb0; // +0xb0
    void addCommand(DICommand_GetPixel32* apArg2);
};

struct DrawableImageContext
{
    uint8_t pad0[0x148];
    Context* pControlContext; // +0x148
};

struct Context
{
    uint8_t pad0[0x93];
    unsigned char DIChangesRequired; // +0x93
};

struct DICommand_GetPixel32
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual unsigned char vf3();
};

void Scaleform_Render_DICommandQueue_AddCommand_NTS_DICommand_GetPixel32(void*, void*);
void Scaleform_Render_DICommandQueue_ExecuteCommandsAndWait(void*);
unsigned char Scaleform_Render_DICommand_ExecuteSWOnAddCommand(void*, DrawableImage*);

void DrawableImage::addCommand(DICommand_GetPixel32* cmd)
{
    if (mb0 != 0)
    {
        if (mb0->pControlContext != 0)
        {
            mb0->pControlContext->DIChangesRequired = 1;
        }
    }
    if ((Scaleform_Render_DICommand_ExecuteSWOnAddCommand(cmd, this)) == 0)
    {
        Scaleform_Render_DICommandQueue_AddCommand_NTS_DICommand_GetPixel32(m50, cmd);
        if ((cmd->vf3() & 0x10) != 0)
        {
            Scaleform_Render_DICommandQueue_ExecuteCommandsAndWait(m50);
        }
    }
}
}   // namespace ns_Scaleform_Render_DrawableImage_addCommand_DICommand_GetPixel32

// @f4 0x1422d2650  Scaleform/render/Render_DrawableImage.cpp:605
namespace ns_Scaleform_Render_DrawableImage_addCommand_DICommand_GetPixels {
struct DrawableImage;
struct DrawableImageContext;
struct Context;
struct DICommandQueue;
struct DICommand_GetPixels;

struct DrawableImage
{
    uint8_t pad0[0x50];
    DICommandQueue* m50; // +0x50
    uint8_t pad58[0x58];
    DrawableImageContext* mb0; // +0xb0
    void addCommand(DICommand_GetPixels* apArg2);
};

struct DrawableImageContext
{
    uint8_t pad0[0x148];
    Context* pControlContext; // +0x148
};

struct Context
{
    uint8_t pad0[0x93];
    unsigned char DIChangesRequired; // +0x93
};

struct DICommandQueue
{
    uint8_t pad0[0x70];
    unsigned char m70; // +0x70
};

struct DICommand_GetPixels
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual unsigned char vf3();
};

void Scaleform_Render_DICommand_GetPixels_ctor_DICommand_GetPixels(void*, void*);
void Scaleform_Render_DICommandQueue_ExecuteCommandsAndWait(void*);
unsigned char Scaleform_Render_DICommand_ExecuteSWOnAddCommand(void*, DrawableImage*);
void* Scaleform_Render_DICommandQueue_allocCommandFromPage(void*, int, void*);

void DrawableImage::addCommand(DICommand_GetPixels* cmd)
{
    if (mb0 != 0)
    {
        if (mb0->pControlContext != 0)
        {
            mb0->pControlContext->DIChangesRequired = 1;
        }
    }
    unsigned char result = Scaleform_Render_DICommand_ExecuteSWOnAddCommand(cmd, this);
    if (result == 0)
    {
        void* result2 = Scaleform_Render_DICommandQueue_allocCommandFromPage(m50, 0x30, &m50->m70);
        if (result2 != 0)
        {
            Scaleform_Render_DICommand_GetPixels_ctor_DICommand_GetPixels(result2, cmd);
        }
        unsigned char result4 = cmd->vf3();
        if ((result4 & 0x10) != 0)
        {
            Scaleform_Render_DICommandQueue_ExecuteCommandsAndWait(m50);
        }
    }
}
}   // namespace ns_Scaleform_Render_DrawableImage_addCommand_DICommand_GetPixels

// @f4 0x1422d26e0  Scaleform/render/Render_DrawableImage.cpp:605
namespace ns_Scaleform_Render_DrawableImage_addCommand_DICommand_Histogram {
struct DrawableImage;
struct DrawableImageContext;
struct Context;
struct DICommandQueue;
struct DICommand_Histogram;

struct DrawableImage
{
    uint8_t pad0[0x50];
    DICommandQueue* m50; // +0x50
    uint8_t pad58[0x58];
    DrawableImageContext* mb0; // +0xb0
    void addCommand(DICommand_Histogram* apArg2);
};

struct DrawableImageContext
{
    uint8_t pad0[0x148];
    Context* pControlContext; // +0x148
};

struct Context
{
    uint8_t pad0[0x93];
    unsigned char DIChangesRequired; // +0x93
};

struct DICommandQueue
{
    uint8_t pad0[0x70];
    unsigned char m70; // +0x70
};

struct DICommand_Histogram
{
    virtual void vf0();
    virtual void GetType();
    virtual void GetCPUCaps();
    virtual unsigned char GetRenderCaps();
};

void Scaleform_Render_DICommand_Histogram_ctor_DICommand_Histogram(void*, void*);
void Scaleform_Render_DICommandQueue_ExecuteCommandsAndWait(void*);
unsigned char Scaleform_Render_DICommand_ExecuteSWOnAddCommand(void*, DrawableImage*);
void* Scaleform_Render_DICommandQueue_allocCommandFromPage(void*, int, void*);

void DrawableImage::addCommand(DICommand_Histogram* cmd)
{
    if (mb0 != 0)
    {
        if (mb0->pControlContext != 0)
        {
            mb0->pControlContext->DIChangesRequired = 1;
        }
    }
    unsigned char result = Scaleform_Render_DICommand_ExecuteSWOnAddCommand(cmd, this);
    if (result == 0)
    {
        void* result2 = Scaleform_Render_DICommandQueue_allocCommandFromPage(m50, 0x28, &m50->m70);
        if (result2 != 0)
        {
            Scaleform_Render_DICommand_Histogram_ctor_DICommand_Histogram(result2, cmd);
        }
        unsigned char result4 = cmd->GetRenderCaps();
        if ((result4 & 0x10) != 0)
        {
            Scaleform_Render_DICommandQueue_ExecuteCommandsAndWait(m50);
        }
    }
}
}   // namespace ns_Scaleform_Render_DrawableImage_addCommand_DICommand_Histogram

// @f4 0x1422d2770  Scaleform/render/Render_DrawableImage.cpp:605
namespace ns_Scaleform_Render_DrawableImage_addCommand_DICommand_HitTest {
struct DrawableImage;
struct DrawableImageContext;
struct Context;
struct DICommandQueue;
struct DICommand_HitTest;

struct DrawableImage
{
    uint8_t pad0[0x50];
    DICommandQueue* m50; // +0x50
    uint8_t pad58[0x58];
    DrawableImageContext* mb0; // +0xb0
    void addCommand(DICommand_HitTest* apArg2);
};

struct DrawableImageContext
{
    uint8_t pad0[0x148];
    Context* pControlContext; // +0x148
};

struct Context
{
    uint8_t pad0[0x93];
    unsigned char DIChangesRequired; // +0x93
};

struct DICommandQueue
{
    uint8_t pad0[0x70];
    unsigned char m70; // +0x70
};

struct DICommand_HitTest
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual unsigned char vf3();
};

void Scaleform_Render_DICommand_HitTest_ctor_DICommand_HitTest(void*, void*);
void Scaleform_Render_DICommandQueue_ExecuteCommandsAndWait(void*);
unsigned char Scaleform_Render_DICommand_ExecuteSWOnAddCommand(void*, DrawableImage*);
void* Scaleform_Render_DICommandQueue_allocCommandFromPage(void*, int, void*);

void DrawableImage::addCommand(DICommand_HitTest* cmd)
{
    if (mb0 != 0)
    {
        if (mb0->pControlContext != 0)
        {
            mb0->pControlContext->DIChangesRequired = 1;
        }
    }
    unsigned char result = Scaleform_Render_DICommand_ExecuteSWOnAddCommand(cmd, this);
    if (result == 0)
    {
        void* result2 = Scaleform_Render_DICommandQueue_allocCommandFromPage(m50, 0x48, &m50->m70);
        if (result2 != 0)
        {
            Scaleform_Render_DICommand_HitTest_ctor_DICommand_HitTest(result2, cmd);
        }
        unsigned char result4 = cmd->vf3();
        if ((result4 & 0x10) != 0)
        {
            Scaleform_Render_DICommandQueue_ExecuteCommandsAndWait(m50);
        }
    }
}
}   // namespace ns_Scaleform_Render_DrawableImage_addCommand_DICommand_HitTest

// @f4 0x1422d2800  Scaleform/render/Render_DrawableImage.cpp:605
namespace ns_Scaleform_Render_DrawableImage_addCommand_DICommand_Merge {
struct DrawableImage;
struct DrawableImageContext;
struct Context;
struct DICommand_Merge;

struct DrawableImage
{
    uint8_t pad0[0x50];
    void* m50; // +0x50
    uint8_t pad58[0x58];
    DrawableImageContext* mb0; // +0xb0
    void addCommand(DICommand_Merge* apArg2);
};

struct DrawableImageContext
{
    uint8_t pad0[0x148];
    Context* pControlContext; // +0x148
};

struct Context
{
    uint8_t pad0[0x93];
    unsigned char DIChangesRequired; // +0x93
};

struct DICommand_Merge
{
    virtual void vf0();
    virtual void GetType();
    virtual void GetCPUCaps();
    virtual unsigned char GetRenderCaps();
};

void Scaleform_Render_DICommandQueue_AddCommand_DICommand_Merge(void*, void*);
void Scaleform_Render_DICommandQueue_ExecuteCommandsAndWait(void*);
unsigned char Scaleform_Render_DICommand_ExecuteSWOnAddCommand(void*, DrawableImage*);

void DrawableImage::addCommand(DICommand_Merge* cmd)
{
    if (mb0 != 0)
    {
        if (mb0->pControlContext != 0)
        {
            mb0->pControlContext->DIChangesRequired = 1;
        }
    }
    if ((Scaleform_Render_DICommand_ExecuteSWOnAddCommand(cmd, this)) == 0)
    {
        Scaleform_Render_DICommandQueue_AddCommand_DICommand_Merge(m50, cmd);
        if ((cmd->GetRenderCaps() & 0x10) != 0)
        {
            Scaleform_Render_DICommandQueue_ExecuteCommandsAndWait(m50);
        }
    }
}
}   // namespace ns_Scaleform_Render_DrawableImage_addCommand_DICommand_Merge

// @f4 0x1422d2870  Scaleform/render/Render_DrawableImage.cpp:605
namespace ns_Scaleform_Render_DrawableImage_addCommand_DICommand_Noise {
struct DrawableImage;
struct DrawableImageContext;
struct Context;
struct DICommandQueue;
struct DICommand_Noise;

struct DrawableImage
{
    uint8_t pad0[0x50];
    DICommandQueue* m50; // +0x50
    uint8_t pad58[0x58];
    DrawableImageContext* mb0; // +0xb0
    void addCommand(DICommand_Noise* apArg2);
};

struct DrawableImageContext
{
    uint8_t pad0[0x148];
    Context* pControlContext; // +0x148
};

struct Context
{
    uint8_t pad0[0x93];
    unsigned char DIChangesRequired; // +0x93
};

struct DICommandQueue
{
    uint8_t pad0[0x70];
    unsigned char m70; // +0x70
};

struct DICommand_Noise
{
    virtual void vf0();
    virtual void GetType();
    virtual void GetCPUCaps();
    virtual unsigned char GetRenderCaps();
};

void Scaleform_Render_DICommand_Noise_ctor_DICommand_Noise(void*, void*);
void Scaleform_Render_DICommandQueue_ExecuteCommandsAndWait(void*);
unsigned char Scaleform_Render_DICommand_ExecuteSWOnAddCommand(void*, DrawableImage*);
void* Scaleform_Render_DICommandQueue_allocCommandFromPage(void*, int, void*);

void DrawableImage::addCommand(DICommand_Noise* cmd)
{
    if (mb0 != 0)
    {
        if (mb0->pControlContext != 0)
        {
            mb0->pControlContext->DIChangesRequired = 1;
        }
    }
    unsigned char result = Scaleform_Render_DICommand_ExecuteSWOnAddCommand(cmd, this);
    if (result == 0)
    {
        void* result2 = Scaleform_Render_DICommandQueue_allocCommandFromPage(m50, 0x28, &m50->m70);
        if (result2 != 0)
        {
            Scaleform_Render_DICommand_Noise_ctor_DICommand_Noise(result2, cmd);
        }
        unsigned char result4 = cmd->GetRenderCaps();
        if ((result4 & 0x10) != 0)
        {
            Scaleform_Render_DICommandQueue_ExecuteCommandsAndWait(m50);
        }
    }
}
}   // namespace ns_Scaleform_Render_DrawableImage_addCommand_DICommand_Noise

// @f4 0x1422d2900  Scaleform/render/Render_DrawableImage.cpp:605
namespace ns_Scaleform_Render_DrawableImage_addCommand_DICommand_PaletteMap {
struct DrawableImage;
struct DrawableImageContext;
struct Context;
struct DICommandQueue;
struct DICommand_PaletteMap;

struct DrawableImage
{
    uint8_t pad0[0x50];
    DICommandQueue* m50; // +0x50
    uint8_t pad58[0x58];
    DrawableImageContext* mb0; // +0xb0
    void addCommand(DICommand_PaletteMap* apArg2);
};

struct DrawableImageContext
{
    uint8_t pad0[0x148];
    Context* pControlContext; // +0x148
};

struct Context
{
    uint8_t pad0[0x93];
    unsigned char DIChangesRequired; // +0x93
};

struct DICommandQueue
{
    uint8_t pad0[0x70];
    unsigned char m70; // +0x70
};

struct DICommand_PaletteMap
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual unsigned char vf3();
};

void Scaleform_Render_DICommand_PaletteMap_ctor_DICommand_PaletteMap(void*, void*);
void Scaleform_Render_DICommandQueue_ExecuteCommandsAndWait(void*);
unsigned char Scaleform_Render_DICommand_ExecuteSWOnAddCommand(void*, DrawableImage*);
void* Scaleform_Render_DICommandQueue_allocCommandFromPage(void*, int, void*);

void DrawableImage::addCommand(DICommand_PaletteMap* cmd)
{
    if (mb0 != 0)
    {
        if (mb0->pControlContext != 0)
        {
            mb0->pControlContext->DIChangesRequired = 1;
        }
    }
    unsigned char result = Scaleform_Render_DICommand_ExecuteSWOnAddCommand(cmd, this);
    if (result == 0)
    {
        void* result2 = Scaleform_Render_DICommandQueue_allocCommandFromPage(m50, 0x40, &m50->m70);
        if (result2 != 0)
        {
            Scaleform_Render_DICommand_PaletteMap_ctor_DICommand_PaletteMap(result2, cmd);
        }
        unsigned char result4 = cmd->vf3();
        if ((result4 & 0x10) != 0)
        {
            Scaleform_Render_DICommandQueue_ExecuteCommandsAndWait(m50);
        }
    }
}
}   // namespace ns_Scaleform_Render_DrawableImage_addCommand_DICommand_PaletteMap

// @f4 0x1422d2990  Scaleform/render/Render_DrawableImage.cpp:605
namespace ns_Scaleform_Render_DrawableImage_addCommand_DICommand_PerlinNoise {
struct DrawableImage;
struct DrawableImageContext;
struct Context;
struct DICommandQueue;
struct DICommand_PerlinNoise;

struct DrawableImage
{
    uint8_t pad0[0x50];
    DICommandQueue* m50; // +0x50
    uint8_t pad58[0x58];
    DrawableImageContext* mb0; // +0xb0
    void addCommand(DICommand_PerlinNoise* apArg2);
};

struct DrawableImageContext
{
    uint8_t pad0[0x148];
    Context* pControlContext; // +0x148
};

struct Context
{
    uint8_t pad0[0x93];
    unsigned char DIChangesRequired; // +0x93
};

struct DICommandQueue
{
    uint8_t pad0[0x70];
    unsigned char m70; // +0x70
};

struct DICommand_PerlinNoise
{
    virtual void vf0();
    virtual void GetType();
    virtual void GetCPUCaps();
    virtual unsigned char GetRenderCaps();
};

void Scaleform_Render_DICommand_PerlinNoise_ctor_DICommand_PerlinNoise(void*, void*);
void Scaleform_Render_DICommandQueue_ExecuteCommandsAndWait(void*);
unsigned char Scaleform_Render_DICommand_ExecuteSWOnAddCommand(void*, DrawableImage*);
void* Scaleform_Render_DICommandQueue_allocCommandFromPage(void*, int, void*);

void DrawableImage::addCommand(DICommand_PerlinNoise* cmd)
{
    if (mb0 != 0)
    {
        if (mb0->pControlContext != 0)
        {
            mb0->pControlContext->DIChangesRequired = 1;
        }
    }
    unsigned char result = Scaleform_Render_DICommand_ExecuteSWOnAddCommand(cmd, this);
    if (result == 0)
    {
        void* result2 = Scaleform_Render_DICommandQueue_allocCommandFromPage(m50, 0xb0, &m50->m70);
        if (result2 != 0)
        {
            Scaleform_Render_DICommand_PerlinNoise_ctor_DICommand_PerlinNoise(result2, cmd);
        }
        unsigned char result4 = cmd->GetRenderCaps();
        if ((result4 & 0x10) != 0)
        {
            Scaleform_Render_DICommandQueue_ExecuteCommandsAndWait(m50);
        }
    }
}
}   // namespace ns_Scaleform_Render_DrawableImage_addCommand_DICommand_PerlinNoise

// @f4 0x1422d2a20  Scaleform/render/Render_DrawableImage.cpp:605
namespace ns_Scaleform_Render_DrawableImage_addCommand_DICommand_PixelDissolve {
struct DrawableImage;
struct DrawableImageContext;
struct Context;
struct DICommandQueue;
struct DICommand_PixelDissolve;

struct DrawableImage
{
    uint8_t pad0[0x50];
    DICommandQueue* m50; // +0x50
    uint8_t pad58[0x58];
    DrawableImageContext* mb0; // +0xb0
    void addCommand(DICommand_PixelDissolve* apArg2);
};

struct DrawableImageContext
{
    uint8_t pad0[0x148];
    Context* pControlContext; // +0x148
};

struct Context
{
    uint8_t pad0[0x93];
    unsigned char DIChangesRequired; // +0x93
};

struct DICommandQueue
{
    uint8_t pad0[0x70];
    unsigned char m70; // +0x70
};

struct DICommand_PixelDissolve
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual unsigned char vf3();
};

void Scaleform_Render_DICommand_PixelDissolve_ctor(void*, void*);
void Scaleform_Render_DICommandQueue_ExecuteCommandsAndWait(void*);
unsigned char Scaleform_Render_DICommand_ExecuteSWOnAddCommand(void*, DrawableImage*);
void* Scaleform_Render_DICommandQueue_allocCommandFromPage(void*, int, void*);

void DrawableImage::addCommand(DICommand_PixelDissolve* cmd)
{
    if (mb0 != 0)
    {
        if (mb0->pControlContext != 0)
        {
            mb0->pControlContext->DIChangesRequired = 1;
        }
    }
    unsigned char result = Scaleform_Render_DICommand_ExecuteSWOnAddCommand(cmd, this);
    if (result == 0)
    {
        void* result2 = Scaleform_Render_DICommandQueue_allocCommandFromPage(m50, 0x48, &m50->m70);
        if (result2 != 0)
        {
            Scaleform_Render_DICommand_PixelDissolve_ctor(result2, cmd);
        }
        unsigned char result4 = cmd->vf3();
        if ((result4 & 0x10) != 0)
        {
            Scaleform_Render_DICommandQueue_ExecuteCommandsAndWait(m50);
        }
    }
}
}   // namespace ns_Scaleform_Render_DrawableImage_addCommand_DICommand_PixelDissolve

// @f4 0x1422d2ab0  Scaleform/render/Render_DrawableImage.cpp:605
namespace ns_Scaleform_Render_DrawableImage_addCommand_DICommand_Scroll {
struct DrawableImage;
struct DrawableImageContext;
struct Context;
struct DICommandQueue;
struct Object5;
struct DICommand_Scroll;

struct DrawableImage
{
    uint8_t pad0[0x50];
    DICommandQueue* m50; // +0x50
    uint8_t pad58[0x58];
    DrawableImageContext* mb0; // +0xb0
    void addCommand(DICommand_Scroll* apArg2);
};

struct DrawableImageContext
{
    uint8_t pad0[0x148];
    Context* pControlContext; // +0x148
};

struct Context
{
    uint8_t pad0[0x93];
    unsigned char DIChangesRequired; // +0x93
};

struct DICommandQueue
{
    uint8_t pad0[0x70];
    unsigned char m70; // +0x70
};

struct Object5
{
    void* m0; // +0x0
    uint8_t pad8[0x28];
    int m30; // +0x30
    int m34; // +0x34
};

struct DICommand_Scroll
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual unsigned char vf3();
    uint8_t pad8[0x28];
    int m30; // +0x30
    int m34; // +0x34
};

extern unsigned char Scaleform_Render_DICommand_Scroll_vftable[];
void Scaleform_Render_DICommand_SourceRect_ctor_DICommand_SourceRect(Object5*, void*);
void Scaleform_Render_DICommandQueue_ExecuteCommandsAndWait(void*);
unsigned char Scaleform_Render_DICommand_ExecuteSWOnAddCommand(void*, DrawableImage*);
Object5* Scaleform_Render_DICommandQueue_allocCommandFromPage(void*, int, void*);

void DrawableImage::addCommand(DICommand_Scroll* cmd)
{
    if (mb0 != 0)
    {
        if (mb0->pControlContext != 0)
        {
            mb0->pControlContext->DIChangesRequired = 1;
        }
    }
    unsigned char result = Scaleform_Render_DICommand_ExecuteSWOnAddCommand(cmd, this);
    if (result == 0)
    {
        Object5* result2 = Scaleform_Render_DICommandQueue_allocCommandFromPage(m50, 0x38, &m50->m70);
        if (result2 != 0)
        {
            Scaleform_Render_DICommand_SourceRect_ctor_DICommand_SourceRect(result2, cmd);
            result2->m0 = Scaleform_Render_DICommand_Scroll_vftable;
            result2->m30 = cmd->m30;
            result2->m34 = cmd->m34;
        }
        unsigned char result4 = cmd->vf3();
        if ((result4 & 0x10) != 0)
        {
            Scaleform_Render_DICommandQueue_ExecuteCommandsAndWait(m50);
        }
    }
}
}   // namespace ns_Scaleform_Render_DrawableImage_addCommand_DICommand_Scroll

// @f4 0x1422d2b60  Scaleform/render/Render_DrawableImage.cpp:605
namespace ns_Scaleform_Render_DrawableImage_addCommand_DICommand_SetPixel32 {
struct DrawableImage;
struct DrawableImageContext;
struct Context;
struct DICommandQueue;
struct DICommand_SetPixel32;

struct DrawableImage
{
    uint8_t pad0[0x50];
    DICommandQueue* m50; // +0x50
    uint8_t pad58[0x58];
    DrawableImageContext* mb0; // +0xb0
    void addCommand(DICommand_SetPixel32* apArg2);
};

struct DrawableImageContext
{
    uint8_t pad0[0x148];
    Context* pControlContext; // +0x148
};

struct Context
{
    uint8_t pad0[0x93];
    unsigned char DIChangesRequired; // +0x93
};

struct DICommandQueue
{
    uint8_t pad0[0x70];
    unsigned char m70; // +0x70
};

struct DICommand_SetPixel32
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual unsigned char vf3();
};

void Scaleform_Render_DICommand_SetPixel32_ctor_DICommand_SetPixel32(void*, void*);
void Scaleform_Render_DICommandQueue_ExecuteCommandsAndWait(void*);
unsigned char Scaleform_Render_DICommand_ExecuteSWOnAddCommand(void*, DrawableImage*);
void* Scaleform_Render_DICommandQueue_allocCommandFromPage(void*, int, void*);

void DrawableImage::addCommand(DICommand_SetPixel32* cmd)
{
    if (mb0 != 0)
    {
        if (mb0->pControlContext != 0)
        {
            mb0->pControlContext->DIChangesRequired = 1;
        }
    }
    unsigned char result = Scaleform_Render_DICommand_ExecuteSWOnAddCommand(cmd, this);
    if (result == 0)
    {
        void* result2 = Scaleform_Render_DICommandQueue_allocCommandFromPage(m50, 0x20, &m50->m70);
        if (result2 != 0)
        {
            Scaleform_Render_DICommand_SetPixel32_ctor_DICommand_SetPixel32(result2, cmd);
        }
        unsigned char result4 = cmd->vf3();
        if ((result4 & 0x10) != 0)
        {
            Scaleform_Render_DICommandQueue_ExecuteCommandsAndWait(m50);
        }
    }
}
}   // namespace ns_Scaleform_Render_DrawableImage_addCommand_DICommand_SetPixel32

// @f4 0x1422d2bf0  Scaleform/render/Render_DrawableImage.cpp:605
namespace ns_Scaleform_Render_DrawableImage_addCommand_DICommand_SetPixels {
struct DrawableImage;
struct DrawableImageContext;
struct Context;
struct DICommandQueue;
struct DICommand_SetPixels;

struct DrawableImage
{
    uint8_t pad0[0x50];
    DICommandQueue* m50; // +0x50
    uint8_t pad58[0x58];
    DrawableImageContext* mb0; // +0xb0
    void addCommand(DICommand_SetPixels* apArg2);
};

struct DrawableImageContext
{
    uint8_t pad0[0x148];
    Context* pControlContext; // +0x148
};

struct Context
{
    uint8_t pad0[0x93];
    unsigned char DIChangesRequired; // +0x93
};

struct DICommandQueue
{
    uint8_t pad0[0x70];
    unsigned char m70; // +0x70
};

struct DICommand_SetPixels
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual unsigned char vf3();
};

void Scaleform_Render_DICommand_SetPixels_ctor_DICommand_SetPixels(void*, void*);
void Scaleform_Render_DICommandQueue_ExecuteCommandsAndWait(void*);
unsigned char Scaleform_Render_DICommand_ExecuteSWOnAddCommand(void*, DrawableImage*);
void* Scaleform_Render_DICommandQueue_allocCommandFromPage(void*, int, void*);

void DrawableImage::addCommand(DICommand_SetPixels* cmd)
{
    if (mb0 != 0)
    {
        if (mb0->pControlContext != 0)
        {
            mb0->pControlContext->DIChangesRequired = 1;
        }
    }
    unsigned char result = Scaleform_Render_DICommand_ExecuteSWOnAddCommand(cmd, this);
    if (result == 0)
    {
        void* result2 = Scaleform_Render_DICommandQueue_allocCommandFromPage(m50, 0x30, &m50->m70);
        if (result2 != 0)
        {
            Scaleform_Render_DICommand_SetPixels_ctor_DICommand_SetPixels(result2, cmd);
        }
        unsigned char result4 = cmd->vf3();
        if ((result4 & 0x10) != 0)
        {
            Scaleform_Render_DICommandQueue_ExecuteCommandsAndWait(m50);
        }
    }
}
}   // namespace ns_Scaleform_Render_DrawableImage_addCommand_DICommand_SetPixels

// @f4 0x1422d2c80  Scaleform/render/Render_DrawableImage.cpp:605
namespace ns_Scaleform_Render_DrawableImage_addCommand_DICommand_Threshold {
struct DrawableImage;
struct DrawableImageContext;
struct Context;
struct DICommand_Threshold;

struct DrawableImage
{
    uint8_t pad0[0x50];
    void* m50; // +0x50
    uint8_t pad58[0x58];
    DrawableImageContext* mb0; // +0xb0
    void addCommand(DICommand_Threshold* apArg2);
};

struct DrawableImageContext
{
    uint8_t pad0[0x148];
    Context* pControlContext; // +0x148
};

struct Context
{
    uint8_t pad0[0x93];
    unsigned char DIChangesRequired; // +0x93
};

struct DICommand_Threshold
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual unsigned char vf3();
};

void Scaleform_Render_DICommandQueue_AddCommand_NTS_DICommand_Threshold(void*, void*);
void Scaleform_Render_DICommandQueue_ExecuteCommandsAndWait(void*);
unsigned char Scaleform_Render_DICommand_ExecuteSWOnAddCommand(void*, DrawableImage*);

void DrawableImage::addCommand(DICommand_Threshold* cmd)
{
    if (mb0 != 0)
    {
        if (mb0->pControlContext != 0)
        {
            mb0->pControlContext->DIChangesRequired = 1;
        }
    }
    if ((Scaleform_Render_DICommand_ExecuteSWOnAddCommand(cmd, this)) == 0)
    {
        Scaleform_Render_DICommandQueue_AddCommand_NTS_DICommand_Threshold(m50, cmd);
        if ((cmd->vf3() & 0x10) != 0)
        {
            Scaleform_Render_DICommandQueue_ExecuteCommandsAndWait(m50);
        }
    }
}
}   // namespace ns_Scaleform_Render_DrawableImage_addCommand_DICommand_Threshold

// @f4 0x1422d2d70
namespace ns_Scaleform_Render_DICommandImpl_ctor_DICommand_Clear {
struct Object;
struct Object2;
struct RefCountVImpl;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
};

struct Object2
{
    uint8_t pad0[0x8];
    RefCountVImpl* m8; // +0x8
};

struct RefCountVImpl
{
    virtual void vf0();
    virtual void AddRef(Object2*);
};

extern unsigned char Scaleform_Render_DICommand_vftable[];
extern unsigned char Scaleform_Render_DICommandImpl_vftable_DICommand_Clear[];

void* Scaleform_Render_DICommandImpl_ctor_DICommand_Clear(Object* apArg1, Object2* apArg2)
{
    apArg1->m0 = Scaleform_Render_DICommand_vftable;
    if (apArg2->m8 != 0)
    {
        apArg2->m8->AddRef(apArg2);
    }
    apArg1->m8 = apArg2->m8;
    apArg1->m0 = Scaleform_Render_DICommandImpl_vftable_DICommand_Clear;
    return apArg1;
}
}   // namespace ns_Scaleform_Render_DICommandImpl_ctor_DICommand_Clear

// @f4 0x1422d2dc0  Scaleform/render/Render_DrawableImage_Queue.h:181
namespace ns_Scaleform_Render_DICommandImpl_ctor_DICommand_Clear_DrawableImage {
typedef void (*Callback1V)(uint64_t);
extern uint8_t Scaleform_Render_DICommand_vftable[];
extern uint8_t Scaleform_Render_DICommandImpl_vftable_DICommand_Clear[];

uint64_t * Scaleform_Render_DICommandImpl_ctor_DICommand_Clear_DrawableImage(uint64_t *self,int64_t *image)
{
  *self = reinterpret_cast<uint64_t>(Scaleform_Render_DICommand_vftable);
  if (image != (int64_t *)0x0) {
    ((Callback1V)(*(uint64_t *)(*image + 8)))((uint64_t)(image));
  }
  self[1] = (uint64_t)image;
  *self = reinterpret_cast<uint64_t>(Scaleform_Render_DICommandImpl_vftable_DICommand_Clear);
  return self;
}
}   // namespace ns_Scaleform_Render_DICommandImpl_ctor_DICommand_Clear_DrawableImage

// @f4 0x1422d2e10
namespace ns_Scaleform_Render_DICommandImpl_ctor_DICommand_CreateTexture {
struct Object;
struct Object2;
struct RefCountVImpl;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
};

struct Object2
{
    uint8_t pad0[0x8];
    RefCountVImpl* m8; // +0x8
};

struct RefCountVImpl
{
    virtual void vf0();
    virtual void AddRef(Object2*);
};

extern unsigned char Scaleform_Render_DICommand_vftable[];
extern unsigned char Scaleform_Render_DICommandImpl_vftable_DICommand_CreateTexture[];

void* Scaleform_Render_DICommandImpl_ctor_DICommand_CreateTexture(Object* apArg1, Object2* apArg2)
{
    apArg1->m0 = Scaleform_Render_DICommand_vftable;
    if (apArg2->m8 != 0)
    {
        apArg2->m8->AddRef(apArg2);
    }
    apArg1->m8 = apArg2->m8;
    apArg1->m0 = Scaleform_Render_DICommandImpl_vftable_DICommand_CreateTexture;
    return apArg1;
}
}   // namespace ns_Scaleform_Render_DICommandImpl_ctor_DICommand_CreateTexture

// @f4 0x1422d2e60  Scaleform/render/Render_DrawableImage_Queue.h:181
namespace ns_Scaleform_Render_DICommandImpl_ctor_DICommand_CreateTexture_DrawableImage {
typedef void (*Callback1V)(uint64_t);
extern uint8_t Scaleform_Render_DICommand_vftable[];
extern uint8_t Scaleform_Render_DICommandImpl_vftable_DICommand_CreateTexture[];

uint64_t * Scaleform_Render_DICommandImpl_ctor_DICommand_CreateTexture_DrawableImage(uint64_t *self,int64_t *image)
{
  *self = reinterpret_cast<uint64_t>(Scaleform_Render_DICommand_vftable);
  if (image != (int64_t *)0x0) {
    ((Callback1V)(*(uint64_t *)(*image + 8)))((uint64_t)(image));
  }
  self[1] = (uint64_t)image;
  *self = reinterpret_cast<uint64_t>(Scaleform_Render_DICommandImpl_vftable_DICommand_CreateTexture);
  return self;
}
}   // namespace ns_Scaleform_Render_DICommandImpl_ctor_DICommand_CreateTexture_DrawableImage

// @f4 0x1422d2eb0
namespace ns_Scaleform_Render_DICommandImpl_ctor_DICommand_Draw {
struct Object;
struct Object2;
struct RefCountVImpl;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
};

struct Object2
{
    uint8_t pad0[0x8];
    RefCountVImpl* m8; // +0x8
};

struct RefCountVImpl
{
    virtual void vf0();
    virtual void AddRef(Object2*);
};

extern unsigned char Scaleform_Render_DICommand_vftable[];
extern unsigned char Scaleform_Render_DICommandImpl_vftable_DICommand_Draw[];

void* Scaleform_Render_DICommandImpl_ctor_DICommand_Draw(Object* apArg1, Object2* apArg2)
{
    apArg1->m0 = Scaleform_Render_DICommand_vftable;
    if (apArg2->m8 != 0)
    {
        apArg2->m8->AddRef(apArg2);
    }
    apArg1->m8 = apArg2->m8;
    apArg1->m0 = Scaleform_Render_DICommandImpl_vftable_DICommand_Draw;
    return apArg1;
}
}   // namespace ns_Scaleform_Render_DICommandImpl_ctor_DICommand_Draw

// @f4 0x1422d2f00  Scaleform/render/Render_DrawableImage_Queue.h:181
namespace ns_Scaleform_Render_DICommandImpl_ctor_DICommand_Draw_DrawableImage {
typedef void (*Callback1V)(uint64_t);
extern uint8_t Scaleform_Render_DICommand_vftable[];
extern uint8_t Scaleform_Render_DICommandImpl_vftable_DICommand_Draw[];

uint64_t * Scaleform_Render_DICommandImpl_ctor_DICommand_Draw_DrawableImage(uint64_t *self,int64_t *image)
{
  *self = reinterpret_cast<uint64_t>(Scaleform_Render_DICommand_vftable);
  if (image != (int64_t *)0x0) {
    ((Callback1V)(*(uint64_t *)(*image + 8)))((uint64_t)(image));
  }
  self[1] = (uint64_t)image;
  *self = reinterpret_cast<uint64_t>(Scaleform_Render_DICommandImpl_vftable_DICommand_Draw);
  return self;
}
}   // namespace ns_Scaleform_Render_DICommandImpl_ctor_DICommand_Draw_DrawableImage

// @f4 0x1422d2f50
namespace ns_Scaleform_Render_DICommandImpl_ctor_DICommand_FillRect {
struct Object;
struct Object2;
struct RefCountVImpl;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
};

struct Object2
{
    uint8_t pad0[0x8];
    RefCountVImpl* m8; // +0x8
};

struct RefCountVImpl
{
    virtual void vf0();
    virtual void AddRef(Object2*);
};

extern unsigned char Scaleform_Render_DICommand_vftable[];
extern unsigned char Scaleform_Render_DICommandImpl_vftable_DICommand_FillRect[];

void* Scaleform_Render_DICommandImpl_ctor_DICommand_FillRect(Object* apArg1, Object2* apArg2)
{
    apArg1->m0 = Scaleform_Render_DICommand_vftable;
    if (apArg2->m8 != 0)
    {
        apArg2->m8->AddRef(apArg2);
    }
    apArg1->m8 = apArg2->m8;
    apArg1->m0 = Scaleform_Render_DICommandImpl_vftable_DICommand_FillRect;
    return apArg1;
}
}   // namespace ns_Scaleform_Render_DICommandImpl_ctor_DICommand_FillRect

// @f4 0x1422d2fa0  Scaleform/render/Render_DrawableImage_Queue.h:181
namespace ns_Scaleform_Render_DICommandImpl_ctor_DICommand_FillRect_DrawableImage {
typedef void (*Callback1V)(uint64_t);
extern uint8_t Scaleform_Render_DICommand_vftable[];
extern uint8_t Scaleform_Render_DICommandImpl_vftable_DICommand_FillRect[];

uint64_t * Scaleform_Render_DICommandImpl_ctor_DICommand_FillRect_DrawableImage(uint64_t *self,int64_t *image)
{
  *self = reinterpret_cast<uint64_t>(Scaleform_Render_DICommand_vftable);
  if (image != (int64_t *)0x0) {
    ((Callback1V)(*(uint64_t *)(*image + 8)))((uint64_t)(image));
  }
  self[1] = (uint64_t)image;
  *self = reinterpret_cast<uint64_t>(Scaleform_Render_DICommandImpl_vftable_DICommand_FillRect);
  return self;
}
}   // namespace ns_Scaleform_Render_DICommandImpl_ctor_DICommand_FillRect_DrawableImage

// @f4 0x1422d2ff0
namespace ns_Scaleform_Render_DICommandImpl_ctor_DICommand_FloodFill {
struct Object;
struct Object2;
struct RefCountVImpl;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
};

struct Object2
{
    uint8_t pad0[0x8];
    RefCountVImpl* m8; // +0x8
};

struct RefCountVImpl
{
    virtual void vf0();
    virtual void AddRef(Object2*);
};

extern unsigned char Scaleform_Render_DICommand_vftable[];
extern unsigned char Scaleform_Render_DICommandImpl_vftable_DICommand_FloodFill[];

void* Scaleform_Render_DICommandImpl_ctor_DICommand_FloodFill(Object* apArg1, Object2* apArg2)
{
    apArg1->m0 = Scaleform_Render_DICommand_vftable;
    if (apArg2->m8 != 0)
    {
        apArg2->m8->AddRef(apArg2);
    }
    apArg1->m8 = apArg2->m8;
    apArg1->m0 = Scaleform_Render_DICommandImpl_vftable_DICommand_FloodFill;
    return apArg1;
}
}   // namespace ns_Scaleform_Render_DICommandImpl_ctor_DICommand_FloodFill

// @f4 0x1422d3040  Scaleform/render/Render_DrawableImage_Queue.h:181
namespace ns_Scaleform_Render_DICommandImpl_ctor_DICommand_FloodFill_DrawableImage {
typedef void (*Callback1V)(uint64_t);
extern uint8_t Scaleform_Render_DICommand_vftable[];
extern uint8_t Scaleform_Render_DICommandImpl_vftable_DICommand_FloodFill[];

uint64_t * Scaleform_Render_DICommandImpl_ctor_DICommand_FloodFill_DrawableImage(uint64_t *self,int64_t *image)
{
  *self = reinterpret_cast<uint64_t>(Scaleform_Render_DICommand_vftable);
  if (image != (int64_t *)0x0) {
    ((Callback1V)(*(uint64_t *)(*image + 8)))((uint64_t)(image));
  }
  self[1] = (uint64_t)image;
  *self = reinterpret_cast<uint64_t>(Scaleform_Render_DICommandImpl_vftable_DICommand_FloodFill);
  return self;
}
}   // namespace ns_Scaleform_Render_DICommandImpl_ctor_DICommand_FloodFill_DrawableImage

// @f4 0x1422d3090
namespace ns_Scaleform_Render_DICommandImpl_ctor_DICommand_GetColorBoundsRect {
struct Object;
struct Object2;
struct RefCountVImpl;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
};

struct Object2
{
    uint8_t pad0[0x8];
    RefCountVImpl* m8; // +0x8
};

struct RefCountVImpl
{
    virtual void vf0();
    virtual void AddRef(Object2*);
};

extern unsigned char Scaleform_Render_DICommand_vftable[];
extern unsigned char Scaleform_Render_DICommandImpl_vftable_DICommand_GetColorBoundsRect[];

void* Scaleform_Render_DICommandImpl_ctor_DICommand_GetColorBoundsRect(Object* apArg1, Object2* apArg2)
{
    apArg1->m0 = Scaleform_Render_DICommand_vftable;
    if (apArg2->m8 != 0)
    {
        apArg2->m8->AddRef(apArg2);
    }
    apArg1->m8 = apArg2->m8;
    apArg1->m0 = Scaleform_Render_DICommandImpl_vftable_DICommand_GetColorBoundsRect;
    return apArg1;
}
}   // namespace ns_Scaleform_Render_DICommandImpl_ctor_DICommand_GetColorBoundsRect

// @f4 0x1422d30e0  Scaleform/render/Render_DrawableImage_Queue.h:181
namespace ns_Scaleform_Render_DICommandImpl_ctor_DICommand_GetColorBoundsRect_DrawableImage {
typedef void (*Callback1V)(uint64_t);
extern uint8_t Scaleform_Render_DICommand_vftable[];
extern uint8_t Scaleform_Render_DICommandImpl_vftable_DICommand_GetColorBoundsRect[];

uint64_t * Scaleform_Render_DICommandImpl_ctor_DICommand_GetColorBoundsRect_DrawableImage(uint64_t *self,int64_t *image)
{
  *self = reinterpret_cast<uint64_t>(Scaleform_Render_DICommand_vftable);
  if (image != (int64_t *)0x0) {
    ((Callback1V)(*(uint64_t *)(*image + 8)))((uint64_t)(image));
  }
  self[1] = (uint64_t)image;
  *self = reinterpret_cast<uint64_t>(Scaleform_Render_DICommandImpl_vftable_DICommand_GetColorBoundsRect);
  return self;
}
}   // namespace ns_Scaleform_Render_DICommandImpl_ctor_DICommand_GetColorBoundsRect_DrawableImage

// @f4 0x1422d3130
namespace ns_Scaleform_Render_DICommandImpl_ctor_DICommand_GetPixel32 {
struct Object;
struct Object2;
struct RefCountVImpl;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
};

struct Object2
{
    uint8_t pad0[0x8];
    RefCountVImpl* m8; // +0x8
};

struct RefCountVImpl
{
    virtual void vf0();
    virtual void AddRef(Object2*);
};

extern unsigned char Scaleform_Render_DICommand_vftable[];
extern unsigned char Scaleform_Render_DICommandImpl_vftable_DICommand_GetPixel32[];

void* Scaleform_Render_DICommandImpl_ctor_DICommand_GetPixel32(Object* apArg1, Object2* apArg2)
{
    apArg1->m0 = Scaleform_Render_DICommand_vftable;
    if (apArg2->m8 != 0)
    {
        apArg2->m8->AddRef(apArg2);
    }
    apArg1->m8 = apArg2->m8;
    apArg1->m0 = Scaleform_Render_DICommandImpl_vftable_DICommand_GetPixel32;
    return apArg1;
}
}   // namespace ns_Scaleform_Render_DICommandImpl_ctor_DICommand_GetPixel32

// @f4 0x1422d3180  Scaleform/render/Render_DrawableImage_Queue.h:181
namespace ns_Scaleform_Render_DICommandImpl_ctor_DICommand_GetPixel32_DrawableImage {
typedef void (*Callback1V)(uint64_t);
extern uint8_t Scaleform_Render_DICommand_vftable[];
extern uint8_t Scaleform_Render_DICommandImpl_vftable_DICommand_GetPixel32[];

uint64_t * Scaleform_Render_DICommandImpl_ctor_DICommand_GetPixel32_DrawableImage(uint64_t *self,int64_t *image)
{
  *self = reinterpret_cast<uint64_t>(Scaleform_Render_DICommand_vftable);
  if (image != (int64_t *)0x0) {
    ((Callback1V)(*(uint64_t *)(*image + 8)))((uint64_t)(image));
  }
  self[1] = (uint64_t)image;
  *self = reinterpret_cast<uint64_t>(Scaleform_Render_DICommandImpl_vftable_DICommand_GetPixel32);
  return self;
}
}   // namespace ns_Scaleform_Render_DICommandImpl_ctor_DICommand_GetPixel32_DrawableImage

// @f4 0x1422d31d0
namespace ns_Scaleform_Render_DICommandImpl_ctor_DICommand_GetPixels {
struct Object;
struct Object2;
struct RefCountVImpl;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
};

struct Object2
{
    uint8_t pad0[0x8];
    RefCountVImpl* m8; // +0x8
};

struct RefCountVImpl
{
    virtual void vf0();
    virtual void AddRef(Object2*);
};

extern unsigned char Scaleform_Render_DICommand_vftable[];
extern unsigned char Scaleform_Render_DICommandImpl_vftable_DICommand_GetPixels[];

void* Scaleform_Render_DICommandImpl_ctor_DICommand_GetPixels(Object* apArg1, Object2* apArg2)
{
    apArg1->m0 = Scaleform_Render_DICommand_vftable;
    if (apArg2->m8 != 0)
    {
        apArg2->m8->AddRef(apArg2);
    }
    apArg1->m8 = apArg2->m8;
    apArg1->m0 = Scaleform_Render_DICommandImpl_vftable_DICommand_GetPixels;
    return apArg1;
}
}   // namespace ns_Scaleform_Render_DICommandImpl_ctor_DICommand_GetPixels

// @f4 0x1422d3220  Scaleform/render/Render_DrawableImage_Queue.h:181
namespace ns_Scaleform_Render_DICommandImpl_ctor_DICommand_GetPixels_DrawableImage {
typedef void (*Callback1V)(uint64_t);
extern uint8_t Scaleform_Render_DICommand_vftable[];
extern uint8_t Scaleform_Render_DICommandImpl_vftable_DICommand_GetPixels[];

uint64_t * Scaleform_Render_DICommandImpl_ctor_DICommand_GetPixels_DrawableImage(uint64_t *self,int64_t *image)
{
  *self = reinterpret_cast<uint64_t>(Scaleform_Render_DICommand_vftable);
  if (image != (int64_t *)0x0) {
    ((Callback1V)(*(uint64_t *)(*image + 8)))((uint64_t)(image));
  }
  self[1] = (uint64_t)image;
  *self = reinterpret_cast<uint64_t>(Scaleform_Render_DICommandImpl_vftable_DICommand_GetPixels);
  return self;
}
}   // namespace ns_Scaleform_Render_DICommandImpl_ctor_DICommand_GetPixels_DrawableImage

// @f4 0x1422d3270
namespace ns_Scaleform_Render_DICommandImpl_ctor_DICommand_Histogram {
struct Object;
struct Object2;
struct RefCountVImpl;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
};

struct Object2
{
    uint8_t pad0[0x8];
    RefCountVImpl* m8; // +0x8
};

struct RefCountVImpl
{
    virtual void vf0();
    virtual void AddRef(Object2*);
};

extern unsigned char Scaleform_Render_DICommand_vftable[];
extern unsigned char Scaleform_Render_DICommandImpl_vftable_DICommand_Histogram[];

void* Scaleform_Render_DICommandImpl_ctor_DICommand_Histogram(Object* apArg1, Object2* apArg2)
{
    apArg1->m0 = Scaleform_Render_DICommand_vftable;
    if (apArg2->m8 != 0)
    {
        apArg2->m8->AddRef(apArg2);
    }
    apArg1->m8 = apArg2->m8;
    apArg1->m0 = Scaleform_Render_DICommandImpl_vftable_DICommand_Histogram;
    return apArg1;
}
}   // namespace ns_Scaleform_Render_DICommandImpl_ctor_DICommand_Histogram

// @f4 0x1422d32c0  Scaleform/render/Render_DrawableImage_Queue.h:181
namespace ns_Scaleform_Render_DICommandImpl_ctor_DICommand_Histogram_DrawableImage {
typedef void (*Callback1V)(uint64_t);
extern uint8_t Scaleform_Render_DICommand_vftable[];
extern uint8_t Scaleform_Render_DICommandImpl_vftable_DICommand_Histogram[];

uint64_t * Scaleform_Render_DICommandImpl_ctor_DICommand_Histogram_DrawableImage(uint64_t *self,int64_t *image)
{
  *self = reinterpret_cast<uint64_t>(Scaleform_Render_DICommand_vftable);
  if (image != (int64_t *)0x0) {
    ((Callback1V)(*(uint64_t *)(*image + 8)))((uint64_t)(image));
  }
  self[1] = (uint64_t)image;
  *self = reinterpret_cast<uint64_t>(Scaleform_Render_DICommandImpl_vftable_DICommand_Histogram);
  return self;
}
}   // namespace ns_Scaleform_Render_DICommandImpl_ctor_DICommand_Histogram_DrawableImage

// @f4 0x1422d3310
namespace ns_Scaleform_Render_DICommandImpl_ctor_DICommand_HitTest {
struct Object;
struct Object2;
struct RefCountVImpl;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
};

struct Object2
{
    uint8_t pad0[0x8];
    RefCountVImpl* m8; // +0x8
};

struct RefCountVImpl
{
    virtual void vf0();
    virtual void AddRef(Object2*);
};

extern unsigned char Scaleform_Render_DICommand_vftable[];
extern unsigned char Scaleform_Render_DICommandImpl_vftable_DICommand_HitTest[];

void* Scaleform_Render_DICommandImpl_ctor_DICommand_HitTest(Object* apArg1, Object2* apArg2)
{
    apArg1->m0 = Scaleform_Render_DICommand_vftable;
    if (apArg2->m8 != 0)
    {
        apArg2->m8->AddRef(apArg2);
    }
    apArg1->m8 = apArg2->m8;
    apArg1->m0 = Scaleform_Render_DICommandImpl_vftable_DICommand_HitTest;
    return apArg1;
}
}   // namespace ns_Scaleform_Render_DICommandImpl_ctor_DICommand_HitTest

// @f4 0x1422d3360  Scaleform/render/Render_DrawableImage_Queue.h:181
namespace ns_Scaleform_Render_DICommandImpl_ctor_DICommand_HitTest_DrawableImage {
typedef void (*Callback1V)(uint64_t);
extern uint8_t Scaleform_Render_DICommand_vftable[];
extern uint8_t Scaleform_Render_DICommandImpl_vftable_DICommand_HitTest[];

uint64_t * Scaleform_Render_DICommandImpl_ctor_DICommand_HitTest_DrawableImage(uint64_t *self,int64_t *image)
{
  *self = reinterpret_cast<uint64_t>(Scaleform_Render_DICommand_vftable);
  if (image != (int64_t *)0x0) {
    ((Callback1V)(*(uint64_t *)(*image + 8)))((uint64_t)(image));
  }
  self[1] = (uint64_t)image;
  *self = reinterpret_cast<uint64_t>(Scaleform_Render_DICommandImpl_vftable_DICommand_HitTest);
  return self;
}
}   // namespace ns_Scaleform_Render_DICommandImpl_ctor_DICommand_HitTest_DrawableImage

// @f4 0x1422d33b0
namespace ns_Scaleform_Render_DICommandImpl_ctor_DICommand_Noise {
struct Object;
struct Object2;
struct RefCountVImpl;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
};

struct Object2
{
    uint8_t pad0[0x8];
    RefCountVImpl* m8; // +0x8
};

struct RefCountVImpl
{
    virtual void vf0();
    virtual void AddRef(Object2*);
};

extern unsigned char Scaleform_Render_DICommand_vftable[];
extern unsigned char Scaleform_Render_DICommandImpl_vftable_DICommand_Noise[];

void* Scaleform_Render_DICommandImpl_ctor_DICommand_Noise(Object* apArg1, Object2* apArg2)
{
    apArg1->m0 = Scaleform_Render_DICommand_vftable;
    if (apArg2->m8 != 0)
    {
        apArg2->m8->AddRef(apArg2);
    }
    apArg1->m8 = apArg2->m8;
    apArg1->m0 = Scaleform_Render_DICommandImpl_vftable_DICommand_Noise;
    return apArg1;
}
}   // namespace ns_Scaleform_Render_DICommandImpl_ctor_DICommand_Noise

// @f4 0x1422d3400  Scaleform/render/Render_DrawableImage_Queue.h:181
namespace ns_Scaleform_Render_DICommandImpl_ctor_DICommand_Noise_DrawableImage {
typedef void (*Callback1V)(uint64_t);
extern uint8_t Scaleform_Render_DICommand_vftable[];
extern uint8_t Scaleform_Render_DICommandImpl_vftable_DICommand_Noise[];

uint64_t * Scaleform_Render_DICommandImpl_ctor_DICommand_Noise_DrawableImage(uint64_t *self,int64_t *image)
{
  *self = reinterpret_cast<uint64_t>(Scaleform_Render_DICommand_vftable);
  if (image != (int64_t *)0x0) {
    ((Callback1V)(*(uint64_t *)(*image + 8)))((uint64_t)(image));
  }
  self[1] = (uint64_t)image;
  *self = reinterpret_cast<uint64_t>(Scaleform_Render_DICommandImpl_vftable_DICommand_Noise);
  return self;
}
}   // namespace ns_Scaleform_Render_DICommandImpl_ctor_DICommand_Noise_DrawableImage

// @f4 0x1422d3450
namespace ns_Scaleform_Render_DICommandImpl_ctor_DICommand_PerlinNoise {
struct Object;
struct Object2;
struct RefCountVImpl;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
};

struct Object2
{
    uint8_t pad0[0x8];
    RefCountVImpl* m8; // +0x8
};

struct RefCountVImpl
{
    virtual void vf0();
    virtual void AddRef(Object2*);
};

extern unsigned char Scaleform_Render_DICommand_vftable[];
extern unsigned char Scaleform_Render_DICommandImpl_vftable_DICommand_PerlinNoise[];

void* Scaleform_Render_DICommandImpl_ctor_DICommand_PerlinNoise(Object* apArg1, Object2* apArg2)
{
    apArg1->m0 = Scaleform_Render_DICommand_vftable;
    if (apArg2->m8 != 0)
    {
        apArg2->m8->AddRef(apArg2);
    }
    apArg1->m8 = apArg2->m8;
    apArg1->m0 = Scaleform_Render_DICommandImpl_vftable_DICommand_PerlinNoise;
    return apArg1;
}
}   // namespace ns_Scaleform_Render_DICommandImpl_ctor_DICommand_PerlinNoise

// @f4 0x1422d34a0  Scaleform/render/Render_DrawableImage_Queue.h:181
namespace ns_Scaleform_Render_DICommandImpl_ctor_DICommand_PerlinNoise_DrawableImage {
typedef void (*Callback1V)(uint64_t);
extern uint8_t Scaleform_Render_DICommand_vftable[];
extern uint8_t Scaleform_Render_DICommandImpl_vftable_DICommand_PerlinNoise[];

uint64_t * Scaleform_Render_DICommandImpl_ctor_DICommand_PerlinNoise_DrawableImage(uint64_t *self,int64_t *image)
{
  *self = reinterpret_cast<uint64_t>(Scaleform_Render_DICommand_vftable);
  if (image != (int64_t *)0x0) {
    ((Callback1V)(*(uint64_t *)(*image + 8)))((uint64_t)(image));
  }
  self[1] = (uint64_t)image;
  *self = reinterpret_cast<uint64_t>(Scaleform_Render_DICommandImpl_vftable_DICommand_PerlinNoise);
  return self;
}
}   // namespace ns_Scaleform_Render_DICommandImpl_ctor_DICommand_PerlinNoise_DrawableImage

// @f4 0x1422d34f0
namespace ns_Scaleform_Render_DICommandImpl_ctor_DICommand_PixelDissolve {
struct Object;
struct Object2;
struct RefCountVImpl;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
};

struct Object2
{
    uint8_t pad0[0x8];
    RefCountVImpl* m8; // +0x8
};

struct RefCountVImpl
{
    virtual void vf0();
    virtual void AddRef(Object2*);
};

extern unsigned char Scaleform_Render_DICommand_vftable[];
extern unsigned char Scaleform_Render_DICommandImpl_vftable_DICommand_PixelDissolve[];

void* Scaleform_Render_DICommandImpl_ctor_DICommand_PixelDissolve(Object* apArg1, Object2* apArg2)
{
    apArg1->m0 = Scaleform_Render_DICommand_vftable;
    if (apArg2->m8 != 0)
    {
        apArg2->m8->AddRef(apArg2);
    }
    apArg1->m8 = apArg2->m8;
    apArg1->m0 = Scaleform_Render_DICommandImpl_vftable_DICommand_PixelDissolve;
    return apArg1;
}
}   // namespace ns_Scaleform_Render_DICommandImpl_ctor_DICommand_PixelDissolve

// @f4 0x1422d3540  Scaleform/render/Render_DrawableImage_Queue.h:181
namespace ns_Scaleform_Render_DICommandImpl_ctor_DICommand_PixelDissolve_DrawableImage {
typedef void (*Callback1V)(uint64_t);
extern uint8_t Scaleform_Render_DICommand_vftable[];
extern uint8_t Scaleform_Render_DICommandImpl_vftable_DICommand_PixelDissolve[];

uint64_t * Scaleform_Render_DICommandImpl_ctor_DICommand_PixelDissolve_DrawableImage(uint64_t *self,int64_t *image)
{
  *self = reinterpret_cast<uint64_t>(Scaleform_Render_DICommand_vftable);
  if (image != (int64_t *)0x0) {
    ((Callback1V)(*(uint64_t *)(*image + 8)))((uint64_t)(image));
  }
  self[1] = (uint64_t)image;
  *self = reinterpret_cast<uint64_t>(Scaleform_Render_DICommandImpl_vftable_DICommand_PixelDissolve);
  return self;
}
}   // namespace ns_Scaleform_Render_DICommandImpl_ctor_DICommand_PixelDissolve_DrawableImage

// @f4 0x1422d3590
namespace ns_Scaleform_Render_DICommandImpl_ctor_DICommand_SetPixel32 {
struct Object;
struct Object2;
struct RefCountVImpl;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
};

struct Object2
{
    uint8_t pad0[0x8];
    RefCountVImpl* m8; // +0x8
};

struct RefCountVImpl
{
    virtual void vf0();
    virtual void AddRef(Object2*);
};

extern unsigned char Scaleform_Render_DICommand_vftable[];
extern unsigned char Scaleform_Render_DICommandImpl_vftable_DICommand_SetPixel32[];

void* Scaleform_Render_DICommandImpl_ctor_DICommand_SetPixel32(Object* apArg1, Object2* apArg2)
{
    apArg1->m0 = Scaleform_Render_DICommand_vftable;
    if (apArg2->m8 != 0)
    {
        apArg2->m8->AddRef(apArg2);
    }
    apArg1->m8 = apArg2->m8;
    apArg1->m0 = Scaleform_Render_DICommandImpl_vftable_DICommand_SetPixel32;
    return apArg1;
}
}   // namespace ns_Scaleform_Render_DICommandImpl_ctor_DICommand_SetPixel32

// @f4 0x1422d35e0  Scaleform/render/Render_DrawableImage_Queue.h:181
namespace ns_Scaleform_Render_DICommandImpl_ctor_DICommand_SetPixel32_DrawableImage {
typedef void (*Callback1V)(uint64_t);
extern uint8_t Scaleform_Render_DICommand_vftable[];
extern uint8_t Scaleform_Render_DICommandImpl_vftable_DICommand_SetPixel32[];

uint64_t * Scaleform_Render_DICommandImpl_ctor_DICommand_SetPixel32_DrawableImage(uint64_t *self,int64_t *image)
{
  *self = reinterpret_cast<uint64_t>(Scaleform_Render_DICommand_vftable);
  if (image != (int64_t *)0x0) {
    ((Callback1V)(*(uint64_t *)(*image + 8)))((uint64_t)(image));
  }
  self[1] = (uint64_t)image;
  *self = reinterpret_cast<uint64_t>(Scaleform_Render_DICommandImpl_vftable_DICommand_SetPixel32);
  return self;
}
}   // namespace ns_Scaleform_Render_DICommandImpl_ctor_DICommand_SetPixel32_DrawableImage

// @f4 0x1422d3630
namespace ns_Scaleform_Render_DICommandImpl_ctor_DICommand_SetPixels {
struct Object;
struct Object2;
struct RefCountVImpl;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
};

struct Object2
{
    uint8_t pad0[0x8];
    RefCountVImpl* m8; // +0x8
};

struct RefCountVImpl
{
    virtual void vf0();
    virtual void AddRef(Object2*);
};

extern unsigned char Scaleform_Render_DICommand_vftable[];
extern unsigned char Scaleform_Render_DICommandImpl_vftable_DICommand_SetPixels[];

void* Scaleform_Render_DICommandImpl_ctor_DICommand_SetPixels(Object* apArg1, Object2* apArg2)
{
    apArg1->m0 = Scaleform_Render_DICommand_vftable;
    if (apArg2->m8 != 0)
    {
        apArg2->m8->AddRef(apArg2);
    }
    apArg1->m8 = apArg2->m8;
    apArg1->m0 = Scaleform_Render_DICommandImpl_vftable_DICommand_SetPixels;
    return apArg1;
}
}   // namespace ns_Scaleform_Render_DICommandImpl_ctor_DICommand_SetPixels

// @f4 0x1422d3680  Scaleform/render/Render_DrawableImage_Queue.h:181
namespace ns_Scaleform_Render_DICommandImpl_ctor_DICommand_SetPixels_DrawableImage {
typedef void (*Callback1V)(uint64_t);
extern uint8_t Scaleform_Render_DICommand_vftable[];
extern uint8_t Scaleform_Render_DICommandImpl_vftable_DICommand_SetPixels[];

uint64_t * Scaleform_Render_DICommandImpl_ctor_DICommand_SetPixels_DrawableImage(uint64_t *self,int64_t *image)
{
  *self = reinterpret_cast<uint64_t>(Scaleform_Render_DICommand_vftable);
  if (image != (int64_t *)0x0) {
    ((Callback1V)(*(uint64_t *)(*image + 8)))((uint64_t)(image));
  }
  self[1] = (uint64_t)image;
  *self = reinterpret_cast<uint64_t>(Scaleform_Render_DICommandImpl_vftable_DICommand_SetPixels);
  return self;
}
}   // namespace ns_Scaleform_Render_DICommandImpl_ctor_DICommand_SetPixels_DrawableImage

// @f4 0x1422d36d0
namespace ns_Scaleform_Render_DICommand_SourceRectImpl_ctor_DICommand_ApplyFilter_DICommand_SourceRectImpl {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_Render_DICommand_SourceRectImpl_vftable_DICommand_ApplyFilter[];
void Scaleform_Render_DICommand_SourceRect_ctor_DICommand_SourceRect(void*);

void* Scaleform_Render_DICommand_SourceRectImpl_ctor_DICommand_ApplyFilter(Object* apArg1)
{
    Scaleform_Render_DICommand_SourceRect_ctor_DICommand_SourceRect(apArg1);
    apArg1->m0 = Scaleform_Render_DICommand_SourceRectImpl_vftable_DICommand_ApplyFilter;
    return apArg1;
}
}   // namespace ns_Scaleform_Render_DICommand_SourceRectImpl_ctor_DICommand_ApplyFilter_DICommand_SourceRectImpl

// @f4 0x1422d3700  Scaleform/render/Render_DrawableImage_Queue.h:469
namespace ns_Scaleform_Render_DICommand_SourceRectImpl_ctor_DICommand_ApplyFilter_DrawableImage {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

// DICommand's vtable (the image has no symbol for it)
extern const void* const Scaleform_Render_DICommand_vftable[];
// DICommand_SourceRectImpl<DICommand_ApplyFilter>'s vtable (no symbol either)
extern const void* const Scaleform_Render_DICommand_SourceRectImpl_vftable_DICommand_ApplyFilter[];

namespace Scaleform {
namespace Render {
class Image
{
public:
    virtual ~Image();
    virtual void AddRef();
    virtual void Release();
};

class DrawableImage : public Image
{
};
}

template <class C>
class Ptr
{
public:
    ~Ptr()
    {
        if (pObject) {
            pObject->Release();
        }
    }
    C* pObject;
};

namespace Render {
template <class T>
class Rect
{
public:
    T x1, y1, x2, y2;
};

template <class T>
class Point
{
public:
    T x, y;
};

struct DICommand
{
    ~DICommand() { vtable = Scaleform_Render_DICommand_vftable; }
    const void* const* vtable;
    Ptr<DrawableImage> pImage;
};

struct DICommand_SourceRect : DICommand
{
    DICommand_SourceRect(DrawableImage* image, DrawableImage* source, const Rect<long>& sr, const Point<long>& dp);
    Ptr<DrawableImage> pSource;
    Rect<long> SourceRect;
    Point<long> DestPoint;
};

template <class B>
struct DICommand_SourceRectImpl : DICommand_SourceRect
{
    DICommand_SourceRectImpl(DrawableImage* image, DrawableImage* source, const Rect<long>& sr, const Point<long>& dp);
    ~DICommand_SourceRectImpl() {}
};

struct DICommand_ApplyFilter;

// src: PC_PDB_2019 0x1422d3700
template <>
DICommand_SourceRectImpl<DICommand_ApplyFilter>::DICommand_SourceRectImpl(DrawableImage* image, DrawableImage* source, const Rect<long>& sr, const Point<long>& dp)
    : DICommand_SourceRect(image, source, sr, dp)
{
    vtable = Scaleform_Render_DICommand_SourceRectImpl_vftable_DICommand_ApplyFilter;
}
}
}
}   // namespace ns_Scaleform_Render_DICommand_SourceRectImpl_ctor_DICommand_ApplyFilter_DrawableImage

// @f4 0x1422d3730
namespace ns_Scaleform_Render_DICommand_SourceRectImpl_ctor_DICommand_ColorTransform_DICommand_SourceRectImpl {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_Render_DICommand_SourceRectImpl_vftable_DICommand_ColorTransform[];
void Scaleform_Render_DICommand_SourceRect_ctor_DICommand_SourceRect(void*);

void* Scaleform_Render_DICommand_SourceRectImpl_ctor_DICommand_ColorTransform(Object* apArg1)
{
    Scaleform_Render_DICommand_SourceRect_ctor_DICommand_SourceRect(apArg1);
    apArg1->m0 = Scaleform_Render_DICommand_SourceRectImpl_vftable_DICommand_ColorTransform;
    return apArg1;
}
}   // namespace ns_Scaleform_Render_DICommand_SourceRectImpl_ctor_DICommand_ColorTransform_DICommand_SourceRectImpl

// @f4 0x1422d3760  Scaleform/render/Render_DrawableImage_Queue.h:469
namespace ns_Scaleform_Render_DICommand_SourceRectImpl_ctor_DICommand_ColorTransform_DrawableImage {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

// DICommand's vtable (the image has no symbol for it)
extern const void* const Scaleform_Render_DICommand_vftable[];
// DICommand_SourceRectImpl<DICommand_ColorTransform>'s vtable (no symbol either)
extern const void* const Scaleform_Render_DICommand_SourceRectImpl_vftable_DICommand_ColorTransform[];

namespace Scaleform {
namespace Render {
class Image
{
public:
    virtual ~Image();
    virtual void AddRef();
    virtual void Release();
};

class DrawableImage : public Image
{
};
}

template <class C>
class Ptr
{
public:
    ~Ptr()
    {
        if (pObject) {
            pObject->Release();
        }
    }
    C* pObject;
};

namespace Render {
template <class T>
class Rect
{
public:
    T x1, y1, x2, y2;
};

template <class T>
class Point
{
public:
    T x, y;
};

struct DICommand
{
    ~DICommand() { vtable = Scaleform_Render_DICommand_vftable; }
    const void* const* vtable;
    Ptr<DrawableImage> pImage;
};

struct DICommand_SourceRect : DICommand
{
    DICommand_SourceRect(DrawableImage* image, DrawableImage* source, const Rect<long>& sr, const Point<long>& dp);
    Ptr<DrawableImage> pSource;
    Rect<long> SourceRect;
    Point<long> DestPoint;
};

template <class B>
struct DICommand_SourceRectImpl : DICommand_SourceRect
{
    DICommand_SourceRectImpl(DrawableImage* image, DrawableImage* source, const Rect<long>& sr, const Point<long>& dp);
    ~DICommand_SourceRectImpl() {}
};

struct DICommand_ColorTransform;

// src: PC_PDB_2019 0x1422d3760
template <>
DICommand_SourceRectImpl<DICommand_ColorTransform>::DICommand_SourceRectImpl(DrawableImage* image, DrawableImage* source, const Rect<long>& sr, const Point<long>& dp)
    : DICommand_SourceRect(image, source, sr, dp)
{
    vtable = Scaleform_Render_DICommand_SourceRectImpl_vftable_DICommand_ColorTransform;
}
}
}
}   // namespace ns_Scaleform_Render_DICommand_SourceRectImpl_ctor_DICommand_ColorTransform_DrawableImage

// @f4 0x1422d3790
namespace ns_Scaleform_Render_DICommand_SourceRectImpl_ctor_DICommand_Compare_DICommand_SourceRectImpl {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_Render_DICommand_SourceRectImpl_vftable_DICommand_Compare[];
void Scaleform_Render_DICommand_SourceRect_ctor_DICommand_SourceRect(void*);

void* Scaleform_Render_DICommand_SourceRectImpl_ctor_DICommand_Compare(Object* apArg1)
{
    Scaleform_Render_DICommand_SourceRect_ctor_DICommand_SourceRect(apArg1);
    apArg1->m0 = Scaleform_Render_DICommand_SourceRectImpl_vftable_DICommand_Compare;
    return apArg1;
}
}   // namespace ns_Scaleform_Render_DICommand_SourceRectImpl_ctor_DICommand_Compare_DICommand_SourceRectImpl

// @f4 0x1422d37c0  Scaleform/render/Render_DrawableImage_Queue.h:469
namespace ns_Scaleform_Render_DICommand_SourceRectImpl_ctor_DICommand_Compare_DrawableImage {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

// DICommand's vtable (the image has no symbol for it)
extern const void* const Scaleform_Render_DICommand_vftable[];
// DICommand_SourceRectImpl<DICommand_Compare>'s vtable (no symbol either)
extern const void* const Scaleform_Render_DICommand_SourceRectImpl_vftable_DICommand_Compare[];

namespace Scaleform {
namespace Render {
class Image
{
public:
    virtual ~Image();
    virtual void AddRef();
    virtual void Release();
};

class DrawableImage : public Image
{
};
}

template <class C>
class Ptr
{
public:
    ~Ptr()
    {
        if (pObject) {
            pObject->Release();
        }
    }
    C* pObject;
};

namespace Render {
template <class T>
class Rect
{
public:
    T x1, y1, x2, y2;
};

template <class T>
class Point
{
public:
    T x, y;
};

struct DICommand
{
    ~DICommand() { vtable = Scaleform_Render_DICommand_vftable; }
    const void* const* vtable;
    Ptr<DrawableImage> pImage;
};

struct DICommand_SourceRect : DICommand
{
    DICommand_SourceRect(DrawableImage* image, DrawableImage* source, const Rect<long>& sr, const Point<long>& dp);
    Ptr<DrawableImage> pSource;
    Rect<long> SourceRect;
    Point<long> DestPoint;
};

template <class B>
struct DICommand_SourceRectImpl : DICommand_SourceRect
{
    DICommand_SourceRectImpl(DrawableImage* image, DrawableImage* source, const Rect<long>& sr, const Point<long>& dp);
    ~DICommand_SourceRectImpl() {}
};

struct DICommand_Compare;

// src: PC_PDB_2019 0x1422d37c0
template <>
DICommand_SourceRectImpl<DICommand_Compare>::DICommand_SourceRectImpl(DrawableImage* image, DrawableImage* source, const Rect<long>& sr, const Point<long>& dp)
    : DICommand_SourceRect(image, source, sr, dp)
{
    vtable = Scaleform_Render_DICommand_SourceRectImpl_vftable_DICommand_Compare;
}
}
}
}   // namespace ns_Scaleform_Render_DICommand_SourceRectImpl_ctor_DICommand_Compare_DrawableImage

// @f4 0x1422d37f0
namespace ns_Scaleform_Render_DICommand_SourceRectImpl_ctor_DICommand_CopyChannel_DICommand_SourceRectImpl {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_Render_DICommand_SourceRectImpl_vftable_DICommand_CopyChannel[];
void Scaleform_Render_DICommand_SourceRect_ctor_DICommand_SourceRect(void*);

void* Scaleform_Render_DICommand_SourceRectImpl_ctor_DICommand_CopyChannel(Object* apArg1)
{
    Scaleform_Render_DICommand_SourceRect_ctor_DICommand_SourceRect(apArg1);
    apArg1->m0 = Scaleform_Render_DICommand_SourceRectImpl_vftable_DICommand_CopyChannel;
    return apArg1;
}
}   // namespace ns_Scaleform_Render_DICommand_SourceRectImpl_ctor_DICommand_CopyChannel_DICommand_SourceRectImpl

// @f4 0x1422d3820  Scaleform/render/Render_DrawableImage_Queue.h:469
namespace ns_Scaleform_Render_DICommand_SourceRectImpl_ctor_DICommand_CopyChannel_DrawableImage {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

// DICommand's vtable (the image has no symbol for it)
extern const void* const Scaleform_Render_DICommand_vftable[];
// DICommand_SourceRectImpl<DICommand_CopyChannel>'s vtable (no symbol either)
extern const void* const Scaleform_Render_DICommand_SourceRectImpl_vftable_DICommand_CopyChannel[];

namespace Scaleform {
namespace Render {
class Image
{
public:
    virtual ~Image();
    virtual void AddRef();
    virtual void Release();
};

class DrawableImage : public Image
{
};
}

template <class C>
class Ptr
{
public:
    ~Ptr()
    {
        if (pObject) {
            pObject->Release();
        }
    }
    C* pObject;
};

namespace Render {
template <class T>
class Rect
{
public:
    T x1, y1, x2, y2;
};

template <class T>
class Point
{
public:
    T x, y;
};

struct DICommand
{
    ~DICommand() { vtable = Scaleform_Render_DICommand_vftable; }
    const void* const* vtable;
    Ptr<DrawableImage> pImage;
};

struct DICommand_SourceRect : DICommand
{
    DICommand_SourceRect(DrawableImage* image, DrawableImage* source, const Rect<long>& sr, const Point<long>& dp);
    Ptr<DrawableImage> pSource;
    Rect<long> SourceRect;
    Point<long> DestPoint;
};

template <class B>
struct DICommand_SourceRectImpl : DICommand_SourceRect
{
    DICommand_SourceRectImpl(DrawableImage* image, DrawableImage* source, const Rect<long>& sr, const Point<long>& dp);
    ~DICommand_SourceRectImpl() {}
};

struct DICommand_CopyChannel;

// src: PC_PDB_2019 0x1422d3820
template <>
DICommand_SourceRectImpl<DICommand_CopyChannel>::DICommand_SourceRectImpl(DrawableImage* image, DrawableImage* source, const Rect<long>& sr, const Point<long>& dp)
    : DICommand_SourceRect(image, source, sr, dp)
{
    vtable = Scaleform_Render_DICommand_SourceRectImpl_vftable_DICommand_CopyChannel;
}
}
}
}   // namespace ns_Scaleform_Render_DICommand_SourceRectImpl_ctor_DICommand_CopyChannel_DrawableImage

// @f4 0x1422d3850
namespace ns_Scaleform_Render_DICommand_SourceRectImpl_ctor_DICommand_CopyPixels_DICommand_SourceRectImpl {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_Render_DICommand_SourceRectImpl_vftable_DICommand_CopyPixels[];
void Scaleform_Render_DICommand_SourceRect_ctor_DICommand_SourceRect(void*);

void* Scaleform_Render_DICommand_SourceRectImpl_ctor_DICommand_CopyPixels(Object* apArg1)
{
    Scaleform_Render_DICommand_SourceRect_ctor_DICommand_SourceRect(apArg1);
    apArg1->m0 = Scaleform_Render_DICommand_SourceRectImpl_vftable_DICommand_CopyPixels;
    return apArg1;
}
}   // namespace ns_Scaleform_Render_DICommand_SourceRectImpl_ctor_DICommand_CopyPixels_DICommand_SourceRectImpl

// @f4 0x1422d3880  Scaleform/render/Render_DrawableImage_Queue.h:469
namespace ns_Scaleform_Render_DICommand_SourceRectImpl_ctor_DICommand_CopyPixels_DrawableImage {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

// DICommand's vtable (the image has no symbol for it)
extern const void* const Scaleform_Render_DICommand_vftable[];
// DICommand_SourceRectImpl<DICommand_CopyPixels>'s vtable (no symbol either)
extern const void* const Scaleform_Render_DICommand_SourceRectImpl_vftable_DICommand_CopyPixels[];

namespace Scaleform {
namespace Render {
class Image
{
public:
    virtual ~Image();
    virtual void AddRef();
    virtual void Release();
};

class DrawableImage : public Image
{
};
}

template <class C>
class Ptr
{
public:
    ~Ptr()
    {
        if (pObject) {
            pObject->Release();
        }
    }
    C* pObject;
};

namespace Render {
template <class T>
class Rect
{
public:
    T x1, y1, x2, y2;
};

template <class T>
class Point
{
public:
    T x, y;
};

struct DICommand
{
    ~DICommand() { vtable = Scaleform_Render_DICommand_vftable; }
    const void* const* vtable;
    Ptr<DrawableImage> pImage;
};

struct DICommand_SourceRect : DICommand
{
    DICommand_SourceRect(DrawableImage* image, DrawableImage* source, const Rect<long>& sr, const Point<long>& dp);
    Ptr<DrawableImage> pSource;
    Rect<long> SourceRect;
    Point<long> DestPoint;
};

template <class B>
struct DICommand_SourceRectImpl : DICommand_SourceRect
{
    DICommand_SourceRectImpl(DrawableImage* image, DrawableImage* source, const Rect<long>& sr, const Point<long>& dp);
    ~DICommand_SourceRectImpl() {}
};

struct DICommand_CopyPixels;

// src: PC_PDB_2019 0x1422d3880
template <>
DICommand_SourceRectImpl<DICommand_CopyPixels>::DICommand_SourceRectImpl(DrawableImage* image, DrawableImage* source, const Rect<long>& sr, const Point<long>& dp)
    : DICommand_SourceRect(image, source, sr, dp)
{
    vtable = Scaleform_Render_DICommand_SourceRectImpl_vftable_DICommand_CopyPixels;
}
}
}
}   // namespace ns_Scaleform_Render_DICommand_SourceRectImpl_ctor_DICommand_CopyPixels_DrawableImage

// @f4 0x1422d38b0
namespace ns_Scaleform_Render_DICommand_SourceRectImpl_ctor_DICommand_Merge_DICommand_SourceRectImpl {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_Render_DICommand_SourceRectImpl_vftable_DICommand_Merge[];
void Scaleform_Render_DICommand_SourceRect_ctor_DICommand_SourceRect(void*);

void* Scaleform_Render_DICommand_SourceRectImpl_ctor_DICommand_Merge_DICommand_SourceRectImpl(Object* apArg1)
{
    Scaleform_Render_DICommand_SourceRect_ctor_DICommand_SourceRect(apArg1);
    apArg1->m0 = Scaleform_Render_DICommand_SourceRectImpl_vftable_DICommand_Merge;
    return apArg1;
}
}   // namespace ns_Scaleform_Render_DICommand_SourceRectImpl_ctor_DICommand_Merge_DICommand_SourceRectImpl

// @f4 0x1422d38e0  Scaleform/render/Render_DrawableImage_Queue.h:469
namespace ns_Scaleform_Render_DICommand_SourceRectImpl_ctor_DICommand_Merge_DrawableImage {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_Render_DICommand_SourceRectImpl_vftable_DICommand_Merge[];
void Scaleform_Render_DICommand_SourceRect_ctor_DrawableImage(void*, void*, void*, void*, void*);

void* Scaleform_Render_DICommand_SourceRectImpl_ctor_DrawableImage(Object* apArg1, void* image, void* source, void* sr, void* dp)
{
    Scaleform_Render_DICommand_SourceRect_ctor_DrawableImage(apArg1, image, source, sr, dp);
    apArg1->m0 = Scaleform_Render_DICommand_SourceRectImpl_vftable_DICommand_Merge;
    return apArg1;
}
}   // namespace ns_Scaleform_Render_DICommand_SourceRectImpl_ctor_DICommand_Merge_DrawableImage

// @f4 0x1422d3910
namespace ns_Scaleform_Render_DICommand_SourceRectImpl_ctor_DICommand_PaletteMap_DICommand_SourceRectImpl {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_Render_DICommand_SourceRectImpl_vftable_DICommand_PaletteMap[];
void Scaleform_Render_DICommand_SourceRect_ctor_DICommand_SourceRect(void*);

void* Scaleform_Render_DICommand_SourceRectImpl_ctor_DICommand_PaletteMap(Object* apArg1)
{
    Scaleform_Render_DICommand_SourceRect_ctor_DICommand_SourceRect(apArg1);
    apArg1->m0 = Scaleform_Render_DICommand_SourceRectImpl_vftable_DICommand_PaletteMap;
    return apArg1;
}
}   // namespace ns_Scaleform_Render_DICommand_SourceRectImpl_ctor_DICommand_PaletteMap_DICommand_SourceRectImpl

// @f4 0x1422d3940  Scaleform/render/Render_DrawableImage_Queue.h:469
namespace ns_Scaleform_Render_DICommand_SourceRectImpl_ctor_DICommand_PaletteMap_DrawableImage {
// src: PC_PDB_2019 0x1422d3940

namespace Scaleform
{
namespace Render
{

class DrawableImage
{
};

template <typename T>
class Rect
{
    T x1;
    T y1;
    T x2;
    T y2;
};

template <typename T>
class Point
{
    T x;
    T y;
};

class DICommand_SourceRect
{
public:
    DICommand_SourceRect(DrawableImage* image, DrawableImage* source, const Rect<long>& sr, const Point<long>& dp);
};

extern void* Scaleform_Render_DICommand_SourceRectImpl_vftable_DICommand_PaletteMap;

template <typename T>
class DICommand_SourceRectImpl : public DICommand_SourceRect
{
public:
    DICommand_SourceRectImpl(DrawableImage* image, DrawableImage* source, const Rect<long>& sr, const Point<long>& dp);
};

template <typename T>
DICommand_SourceRectImpl<T>::DICommand_SourceRectImpl(DrawableImage* image, DrawableImage* source, const Rect<long>& sr, const Point<long>& dp)
    : DICommand_SourceRect(image, source, sr, dp)
{
    *reinterpret_cast<void**>(this) = &Scaleform_Render_DICommand_SourceRectImpl_vftable_DICommand_PaletteMap;
}

template class DICommand_SourceRectImpl<int>;

} // namespace Render
} // namespace Scaleform
}   // namespace ns_Scaleform_Render_DICommand_SourceRectImpl_ctor_DICommand_PaletteMap_DrawableImage

// @f4 0x1422d3970
namespace ns_Scaleform_Render_DICommand_SourceRectImpl_ctor_DICommand_Scroll_DICommand_SourceRectImpl {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_Render_DICommand_SourceRectImpl_vftable_DICommand_Scroll[];
void Scaleform_Render_DICommand_SourceRect_ctor_DICommand_SourceRect(void*);

void* Scaleform_Render_DICommand_SourceRectImpl_ctor_DICommand_Scroll(Object* apArg1)
{
    Scaleform_Render_DICommand_SourceRect_ctor_DICommand_SourceRect(apArg1);
    apArg1->m0 = Scaleform_Render_DICommand_SourceRectImpl_vftable_DICommand_Scroll;
    return apArg1;
}
}   // namespace ns_Scaleform_Render_DICommand_SourceRectImpl_ctor_DICommand_Scroll_DICommand_SourceRectImpl

// @f4 0x1422d39a0  Scaleform/render/Render_DrawableImage_Queue.h:469
namespace ns_Scaleform_Render_DICommand_SourceRectImpl_ctor_DICommand_Scroll_DrawableImage {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

// DICommand's vtable (the image has no symbol for it)
extern const void* const Scaleform_Render_DICommand_vftable[];
// DICommand_SourceRectImpl<DICommand_Scroll>'s vtable (no symbol either)
extern const void* const Scaleform_Render_DICommand_SourceRectImpl_vftable_DICommand_Scroll[];

namespace Scaleform {
namespace Render {
class Image
{
public:
    virtual ~Image();
    virtual void AddRef();
    virtual void Release();
};

class DrawableImage : public Image
{
};
}

template <class C>
class Ptr
{
public:
    ~Ptr()
    {
        if (pObject) {
            pObject->Release();
        }
    }
    C* pObject;
};

namespace Render {
template <class T>
class Rect
{
public:
    T x1, y1, x2, y2;
};

template <class T>
class Point
{
public:
    T x, y;
};

struct DICommand
{
    ~DICommand() { vtable = Scaleform_Render_DICommand_vftable; }
    const void* const* vtable;
    Ptr<DrawableImage> pImage;
};

struct DICommand_SourceRect : DICommand
{
    DICommand_SourceRect(DrawableImage* image, DrawableImage* source, const Rect<long>& sr, const Point<long>& dp);
    Ptr<DrawableImage> pSource;
    Rect<long> SourceRect;
    Point<long> DestPoint;
};

template <class B>
struct DICommand_SourceRectImpl : DICommand_SourceRect
{
    DICommand_SourceRectImpl(DrawableImage* image, DrawableImage* source, const Rect<long>& sr, const Point<long>& dp);
    ~DICommand_SourceRectImpl() {}
};

struct DICommand_Scroll;

// src: PC_PDB_2019 0x1422d39a0
template <>
DICommand_SourceRectImpl<DICommand_Scroll>::DICommand_SourceRectImpl(DrawableImage* image, DrawableImage* source, const Rect<long>& sr, const Point<long>& dp)
    : DICommand_SourceRect(image, source, sr, dp)
{
    vtable = Scaleform_Render_DICommand_SourceRectImpl_vftable_DICommand_Scroll;
}
}
}
}   // namespace ns_Scaleform_Render_DICommand_SourceRectImpl_ctor_DICommand_Scroll_DrawableImage

// @f4 0x1422d39d0
namespace ns_Scaleform_Render_DICommand_SourceRectImpl_ctor_DICommand_Threshold_DICommand_SourceRectImpl {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_Render_DICommand_SourceRectImpl_vftable_DICommand_Threshold[];
void Scaleform_Render_DICommand_SourceRect_ctor_DICommand_SourceRect(void*);

void* Scaleform_Render_DICommand_SourceRectImpl_ctor_DICommand_Threshold(Object* apArg1)
{
    Scaleform_Render_DICommand_SourceRect_ctor_DICommand_SourceRect(apArg1);
    apArg1->m0 = Scaleform_Render_DICommand_SourceRectImpl_vftable_DICommand_Threshold;
    return apArg1;
}
}   // namespace ns_Scaleform_Render_DICommand_SourceRectImpl_ctor_DICommand_Threshold_DICommand_SourceRectImpl

// @f4 0x1422d3a00  Scaleform/render/Render_DrawableImage_Queue.h:469
namespace ns_Scaleform_Render_DICommand_SourceRectImpl_ctor_DICommand_Threshold_DrawableImage {
// src: PC_PDB_2019 0x1422d3a00

namespace Scaleform {
namespace Render {

struct DICommand_Threshold {};

class DrawableImage {};

template<class T> class Point {
public:
    T x;
    T y;
};

template<class T> class RectData {
public:
    T Left;
    T Top;
    T Right;
    T Bottom;
};

template<class T> class Rect : public RectData<T> {};

class DICommand_SourceRect {
public:
    void* vptr;
    DICommand_SourceRect(DrawableImage* image, DrawableImage* source, Rect<long> const& sr, Point<long> const& dp);
};

extern void* Scaleform_Render_DICommand_SourceRectImpl_vftable_DICommand_Threshold;

template<class T>
class DICommand_SourceRectImpl : public DICommand_SourceRect {
public:
    DICommand_SourceRectImpl(DrawableImage* image, DrawableImage* source, Rect<long> const& sr, Point<long> const& dp);
};

template<class T>
DICommand_SourceRectImpl<T>::DICommand_SourceRectImpl(DrawableImage* image, DrawableImage* source, Rect<long> const& sr, Point<long> const& dp)
    : DICommand_SourceRect(image, source, sr, dp)
{
    this->vptr = &Scaleform_Render_DICommand_SourceRectImpl_vftable_DICommand_Threshold;
}

template class DICommand_SourceRectImpl<DICommand_Threshold>;

} // namespace Render
} // namespace Scaleform
}   // namespace ns_Scaleform_Render_DICommand_SourceRectImpl_ctor_DICommand_Threshold_DrawableImage

// @f4 0x1422d3a50  Scaleform/kernel/SF_RefCount.h:397
void Scaleform_RefCountImpl_AddRef(void* object);

ObjectSlot* Scaleform_Ptr_Scaleform_Render_DICommandQueue_ctor(ObjectSlot* slot, void* replacement)
{
    if (replacement)
        Scaleform_RefCountImpl_AddRef(replacement);
    slot->object = replacement;
    return slot;
}

// @f4 0x1422d3ab0  Scaleform/kernel/SF_RefCount.h:402
namespace ns_Scaleform_Ptr_Scaleform_Render_DrawableImage_ctor {
struct RefCountVImpl {
    virtual void unk00();
    virtual void AddRef();
};

struct Source {
    RefCountVImpl* ref;
};

struct Holder {
    RefCountVImpl* ref;
};

Holder* Scaleform_Ptr_Scaleform_Render_DrawableImage_ctor(Holder* holder, Source* src)
{
    RefCountVImpl* previous = src->ref;
    if (previous != 0)
        previous->AddRef();
    holder->ref = src->ref;
    return holder;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_Render_DrawableImage_ctor

// @f4 0x1422d3af0  Scaleform/kernel/SF_RefCount.h:397
namespace ns_Scaleform_Ptr_Scaleform_Render_DrawableImage_ctor_2 {
struct DrawableImage
{
    virtual void unknown000();
    virtual void unknown008();
};


ObjectSlot* Scaleform_Ptr_Scaleform_Render_DrawableImage_ctor_2(ObjectSlot* slot, DrawableImage* pobj)
{
    if (pobj)
        pobj->unknown008();
    slot->object = pobj;
    return slot;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_Render_DrawableImage_ctor_2

// @f4 0x1422d3b60  Scaleform/kernel/SF_RefCount.h:402
void Scaleform_RefCountImpl_AddRef(void* object);

ObjectSlot* Scaleform_Ptr_Scaleform_Render_Filter_ctor_Render_DrawableImage(ObjectSlot* destination, ObjectSlot* source)
{
    void* object = source->object;
    if (object)
        Scaleform_RefCountImpl_AddRef(object);
    destination->object = source->object;
    return destination;
}

// @f4 0x1422d3ba0  Scaleform/kernel/SF_RefCount.h:397
void Scaleform_RefCountImpl_AddRef(void* object);

ObjectSlot* Scaleform_Ptr_Scaleform_Render_Filter_ctor_Render_DrawableImage_2(ObjectSlot* slot, void* replacement)
{
    if (replacement)
        Scaleform_RefCountImpl_AddRef(replacement);
    slot->object = replacement;
    return slot;
}

// @f4 0x1422d3be0  Scaleform/kernel/SF_RefCount.h:397
namespace ns_Scaleform_Ptr_Scaleform_Render_ImageBase_ctor_Render_DrawableImage_2 {
struct ImageBase
{
    virtual void unknown000();
    virtual void unknown008();
};


ObjectSlot* Scaleform_Ptr_Scaleform_Render_ImageBase_ctor_Render_DrawableImage_2(ObjectSlot* slot, ImageBase* pobj)
{
    if (pobj)
        pobj->unknown008();
    slot->object = pobj;
    return slot;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_Render_ImageBase_ctor_Render_DrawableImage_2

// @f4 0x1422d3d00
namespace ns_Scaleform_Render_DICommand_ctor_Render_DrawableImage {
extern uint8_t Scaleform_Render_DICommand_vftable;

struct RefCountVImpl
{
    virtual void unk00();
    virtual void AddRef();
};

struct DICommand
{
    uint64_t unk00;
    RefCountVImpl* object;
};

struct Target
{
    void* vtable;
    RefCountVImpl* object;
};

Target* Scaleform_Render_DICommand_ctor_Render_DrawableImage(Target* self, DICommand* source)
{
    self->vtable = &Scaleform_Render_DICommand_vftable;

    RefCountVImpl* object = source->object;
    if (object != 0)
        object->AddRef();

    self->object = source->object;
    return self;
}
}   // namespace ns_Scaleform_Render_DICommand_ctor_Render_DrawableImage

// @f4 0x1422d3d40  Scaleform/render/Render_DrawableImage_Queue.h:135
namespace ns_Scaleform_Render_DICommand_ctor_DrawableImage {
struct DrawableImage
{
    virtual void unk00();
    virtual void AddRef();
};

struct DICommand
{
    void* vtable;
    DrawableImage* object;
};

extern uint8_t Scaleform_Render_DICommand_vftable;

DICommand* Scaleform_Render_DICommand_ctor_DrawableImage(DICommand* self, DrawableImage* image)
{
    self->vtable = &Scaleform_Render_DICommand_vftable;

    if (image != 0)
        image->AddRef();

    self->object = image;
    return self;
}
}   // namespace ns_Scaleform_Render_DICommand_ctor_DrawableImage

// @f4 0x1422d3d90
namespace ns_Scaleform_Render_DICommand_ApplyFilter_ctor_DICommand_ApplyFilter {
struct DICommand_ApplyFilter;
struct Object2;

struct DICommand_ApplyFilter
{
    void* m0; // +0x0
    uint8_t pad8[0x28];
    void* pFilter; // +0x30
};

struct Object2
{
    uint8_t pad0[0x30];
    void* m30; // +0x30
};

extern unsigned char Scaleform_Render_DICommand_ApplyFilter_vftable[];
void Scaleform_RefCountImpl_AddRef(void*);
void Scaleform_Render_DICommand_SourceRect_ctor_DICommand_SourceRect(void*, void*);

void* Scaleform_Render_DICommand_ApplyFilter_ctor_DICommand_ApplyFilter(DICommand_ApplyFilter* apArg1, Object2* apArg2)
{
    Scaleform_Render_DICommand_SourceRect_ctor_DICommand_SourceRect(apArg1, apArg2);
    apArg1->m0 = Scaleform_Render_DICommand_ApplyFilter_vftable;
    if (apArg2->m30 != 0)
    {
        Scaleform_RefCountImpl_AddRef(apArg2->m30);
    }
    apArg1->pFilter = apArg2->m30;
    return apArg1;
}
}   // namespace ns_Scaleform_Render_DICommand_ApplyFilter_ctor_DICommand_ApplyFilter

// @f4 0x1422d3de0  Scaleform/render/Render_DrawableImage_Queue.h:511
namespace ns_Scaleform_Render_DICommand_ApplyFilter_ctor_DrawableImage {
extern uint8_t Scaleform_Render_DICommand_ApplyFilter_vftable;

void Scaleform_Render_DICommand_SourceRect_ctor_DrawableImage(void* self, void* arg2, void* arg3, void* arg4, void* arg5);
void Scaleform_RefCountImpl_AddRef(void* object);

struct DICommand_ApplyFilter
{
    void* unk00;
    void* pImage;
    void* pSource;
    void* unk18;
    void* unk20;
    void* DestPoint;
    void* pFilter;
};

DICommand_ApplyFilter* Scaleform_Render_DICommand_ApplyFilter_ctor_DrawableImage(DICommand_ApplyFilter* self, void* image, void* source, void* sr, void* dp, void* filter)
{
    Scaleform_Render_DICommand_SourceRect_ctor_DrawableImage(self, image, source, sr, dp);
    self->unk00 = &Scaleform_Render_DICommand_ApplyFilter_vftable;
    if (filter != 0)
        Scaleform_RefCountImpl_AddRef(filter);
    self->pFilter = filter;
    return self;
}
}   // namespace ns_Scaleform_Render_DICommand_ApplyFilter_ctor_DrawableImage

// @f4 0x1422d3e30
namespace ns_Scaleform_Render_DICommand_Clear_ctor_DICommand_Clear {
struct DICommand_Clear;
struct Object2;
struct RefCountVImpl;

struct DICommand_Clear
{
    void* m0; // +0x0
    void* pImage; // +0x8
    int FillColor; // +0x10
};

struct Object2
{
    uint8_t pad0[0x8];
    RefCountVImpl* m8; // +0x8
    int m10; // +0x10
};

struct RefCountVImpl
{
    virtual void vf0();
    virtual void AddRef(Object2*);
};

extern unsigned char Scaleform_Render_DICommand_vftable[];
extern unsigned char Scaleform_Render_DICommand_Clear_vftable[];

void* Scaleform_Render_DICommand_Clear_ctor_DICommand_Clear(DICommand_Clear* apArg1, Object2* apArg2)
{
    apArg1->m0 = Scaleform_Render_DICommand_vftable;
    if (apArg2->m8 != 0)
    {
        apArg2->m8->AddRef(apArg2);
    }
    apArg1->pImage = apArg2->m8;
    apArg1->m0 = Scaleform_Render_DICommand_Clear_vftable;
    apArg1->FillColor = apArg2->m10;
    return apArg1;
}
}   // namespace ns_Scaleform_Render_DICommand_Clear_ctor_DICommand_Clear

// @f4 0x1422d3e80  Scaleform/render/Render_DrawableImage_Queue.h:421
namespace ns_Scaleform_Render_DICommand_Clear_ctor_DrawableImage {
typedef void (*Callback1V)(uint64_t);
extern uint8_t Scaleform_Render_DICommand_vftable[];
extern uint8_t Scaleform_Render_DICommand_Clear_vftable[];

uint64_t * Scaleform_Render_DICommand_Clear_ctor_DrawableImage(uint64_t *self,int64_t *image,uint32_t *color)
{
  *self = reinterpret_cast<uint64_t>(Scaleform_Render_DICommand_vftable);
  if (image != (int64_t *)0x0) {
    ((Callback1V)(*(uint64_t *)(*image + 8)))((uint64_t)(image));
  }
  self[1] = (uint64_t)image;
  *self = reinterpret_cast<uint64_t>(Scaleform_Render_DICommand_Clear_vftable);
  *(uint32_t *)(self + 2) = *color;
  return self;
}
}   // namespace ns_Scaleform_Render_DICommand_Clear_ctor_DrawableImage

// @f4 0x1422d3ee0
namespace ns_Scaleform_Render_DICommand_ColorTransform_ctor_DICommand_ColorTransform {
struct DICommand_ColorTransform;
struct Object2;

struct DICommand_ColorTransform
{
    void* m0; // +0x0
    uint8_t pad8[0x28];
    void* m30; // +0x30
    void* m38; // +0x38
    void* m40; // +0x40
    void* m48; // +0x48
};

struct Object2
{
    uint8_t pad0[0x30];
    void* m30; // +0x30
    void* m38; // +0x38
    void* m40; // +0x40
    void* m48; // +0x48
};

extern unsigned char Scaleform_Render_DICommand_ColorTransform_vftable[];
void Scaleform_Render_DICommand_SourceRect_ctor_DICommand_SourceRect(void*, void*);

void* Scaleform_Render_DICommand_ColorTransform_ctor_DICommand_ColorTransform(DICommand_ColorTransform* apArg1, Object2* apArg2)
{
    Scaleform_Render_DICommand_SourceRect_ctor_DICommand_SourceRect(apArg1, apArg2);
    apArg1->m0 = Scaleform_Render_DICommand_ColorTransform_vftable;
    apArg1->m30 = apArg2->m30;
    apArg1->m38 = apArg2->m38;
    apArg1->m40 = apArg2->m40;
    apArg1->m48 = apArg2->m48;
    return apArg1;
}
}   // namespace ns_Scaleform_Render_DICommand_ColorTransform_ctor_DICommand_ColorTransform

// @f4 0x1422d3f30  Scaleform/render/Render_DrawableImage_Queue.h:626
namespace ns_Scaleform_Render_DICommand_ColorTransform_ctor_DrawableImage {
typedef void (*Callback)(__int64);
extern unsigned char Scaleform_Render_DICommand_vftable[];
extern unsigned char Scaleform_Render_DICommand_SourceRect_vftable[];
extern unsigned char Scaleform_Render_DICommand_ColorTransform_vftable[];

__int64 Scaleform_Render_DICommand_ColorTransform_ctor_DrawableImage(__int64 obj, __int64 image, __int64 rect, __int64 cxform)
{
    unsigned int value = *(int*)rect;
    unsigned int value2 = *(int*)(rect + 4);
    *(__int64*)obj = (__int64)Scaleform_Render_DICommand_vftable;
    if (image != 0) {
        ((Callback)*(__int64*)((char*)*(__int64*)image + 8))(image);
    }
    *(__int64*)(obj + 8) = image;
    *(__int64*)obj = (__int64)Scaleform_Render_DICommand_SourceRect_vftable;
    if (image != 0) {
        ((Callback)*(__int64*)((char*)*(__int64*)image + 8))(image);
    }
    *(__int64*)(obj + 0x10) = image;
    unsigned int value3 = *(int*)rect;
    unsigned int value4 = *(int*)(rect + 0xc);
    unsigned int value5 = *(int*)(rect + 8);
    unsigned int value6 = *(int*)(rect + 4);
    *(int*)(obj + 0x18) = value3;
    *(int*)(obj + 0x1c) = value6;
    *(int*)(obj + 0x20) = value5;
    *(int*)(obj + 0x24) = value4;
    *(int*)(obj + 0x28) = value;
    *(int*)(obj + 0x2c) = value2;
    *(__int64*)obj = (__int64)Scaleform_Render_DICommand_ColorTransform_vftable;
    _mm_storeu_ps((float*)(obj + 0x30), *(__m128*)cxform);
    _mm_storeu_ps((float*)(obj + 0x40), *(__m128*)(cxform + 0x10));
    return obj;
}
}   // namespace ns_Scaleform_Render_DICommand_ColorTransform_ctor_DrawableImage

// @f4 0x1422d3ff0
namespace ns_Scaleform_Render_DICommand_Compare_ctor_DICommand_Compare {
struct DICommand_Compare;
struct Object2;
struct RefCountVImpl;

struct DICommand_Compare
{
    void* m0; // +0x0
    uint8_t pad8[0x28];
    void* pImageCompare1; // +0x30
};

struct Object2
{
    uint8_t pad0[0x30];
    RefCountVImpl* m30; // +0x30
};

struct RefCountVImpl
{
    virtual void vf0();
    virtual void AddRef();
};

extern unsigned char Scaleform_Render_DICommand_Compare_vftable[];
void Scaleform_Render_DICommand_SourceRect_ctor_DICommand_SourceRect(void*, void*);

void* Scaleform_Render_DICommand_Compare_ctor_DICommand_Compare(DICommand_Compare* apArg1, Object2* apArg2)
{
    Scaleform_Render_DICommand_SourceRect_ctor_DICommand_SourceRect(apArg1, apArg2);
    apArg1->m0 = Scaleform_Render_DICommand_Compare_vftable;
    if (apArg2->m30 != 0)
    {
        apArg2->m30->AddRef();
    }
    apArg1->pImageCompare1 = apArg2->m30;
    return apArg1;
}
}   // namespace ns_Scaleform_Render_DICommand_Compare_ctor_DICommand_Compare

// @f4 0x1422d4040  Scaleform/render/Render_DrawableImage_Queue.h:642
namespace ns_Scaleform_Render_DICommand_Compare_ctor_DrawableImage {
struct DrawableImage;
struct Object2;
struct DICommand_Compare;
struct Object4;
struct Object5;

struct Object2
{
    int m0;
    int m4;
};

struct DrawableImage
{
    virtual void vf0();
    virtual void vf1() throw();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual Object2* vf5(Object2*, Object4*, Object5*) throw();
};

struct Object4
{
    virtual void vf0();
    virtual void AddRef() throw();
};

struct Object5
{
    virtual void vf0();
    virtual void AddRef() throw();
};

extern unsigned char Scaleform_Render_DICommand_vftable[];
extern unsigned char Scaleform_Render_DICommand_SourceRect_vftable[];
extern unsigned char Scaleform_Render_DICommand_Compare_vftable[];

struct DICommand_Compare
{
    void* volatile m0;
    void* volatile m8;
    void* volatile m10;
    void* volatile m18;
    volatile int m20;
    volatile int m24;
    void* volatile m28;
    void* volatile m30;

    DICommand_Compare* Scaleform_Render_DICommand_Compare_ctor_DrawableImage(DrawableImage* apArg2, Object4* apArg3, Object5* apArg4);
};

static __forceinline Object4* addref4(Object4* p)
{
    if (p != 0)
    {
        p->AddRef();
    }
    return p;
}

DICommand_Compare* DICommand_Compare::Scaleform_Render_DICommand_Compare_ctor_DrawableImage(DrawableImage* image, Object4* cmp0, Object5* cmp1)
{
    Object2 tmp;
    Object2* result = image->vf5(&tmp, cmp0, cmp1);
    int value2 = result->m0;
    int value3 = result->m4;
    this->m0 = Scaleform_Render_DICommand_vftable;
    image->vf1();
    this->m8 = image;
    this->m0 = Scaleform_Render_DICommand_SourceRect_vftable;
    this->m10 = addref4(cmp0);
    this->m20 = value2;
    this->m18 = 0;
    this->m24 = value3;
    this->m28 = 0;
    this->m0 = Scaleform_Render_DICommand_Compare_vftable;
    if (cmp1 != 0)
    {
        cmp1->AddRef();
    }
    this->m30 = cmp1;
    return this;
}
}   // namespace ns_Scaleform_Render_DICommand_Compare_ctor_DrawableImage

// @f4 0x1422d4100
namespace ns_Scaleform_Render_DICommand_CopyChannel_ctor_DICommand_CopyChannel {
struct DICommand_CopyChannel;
struct Object2;

struct DICommand_CopyChannel
{
    void* m0; // +0x0
    uint8_t pad8[0x28];
    int m30; // +0x30
    int m34; // +0x34
};

struct Object2
{
    uint8_t pad0[0x30];
    int m30; // +0x30
    int m34; // +0x34
};

extern unsigned char Scaleform_Render_DICommand_CopyChannel_vftable[];
void Scaleform_Render_DICommand_SourceRect_ctor_DICommand_SourceRect(void*, void*);

void* Scaleform_Render_DICommand_CopyChannel_ctor(DICommand_CopyChannel* apArg1, Object2* apArg2)
{
    Scaleform_Render_DICommand_SourceRect_ctor_DICommand_SourceRect(apArg1, apArg2);
    apArg1->m0 = Scaleform_Render_DICommand_CopyChannel_vftable;
    apArg1->m30 = apArg2->m30;
    apArg1->m34 = apArg2->m34;
    return apArg1;
}
}   // namespace ns_Scaleform_Render_DICommand_CopyChannel_ctor_DICommand_CopyChannel

// @f4 0x1422d4140  Scaleform/render/Render_DrawableImage_Queue.h:561
namespace ns_Scaleform_Render_DICommand_CopyChannel_ctor_DrawableImage {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

// DICommand's vtable (the image has no symbol for it)
extern const void* const Scaleform_Render_DICommand_vftable[];
// DICommand_CopyChannel's vtable (no symbol either)
extern const void* const Scaleform_Render_DICommand_CopyChannel_vftable[];

namespace Scaleform {
namespace Render {
class Image
{
public:
    virtual ~Image();
    virtual void AddRef();
    virtual void Release();
};

class DrawableImage : public Image
{
public:
    enum ChannelBits
    {
        Channel_Red = 1,
        Channel_Green = 2,
        Channel_Blue = 4,
        Channel_Alpha = 8
    };
};
}

template <class C>
class Ptr
{
public:
    ~Ptr()
    {
        if (pObject) {
            pObject->Release();
        }
    }
    C* pObject;
};

namespace Render {
template <class T>
class Rect
{
public:
    T x1, y1, x2, y2;
};

template <class T>
class Point
{
public:
    T x, y;
};

struct DICommand
{
    ~DICommand() { vtable = Scaleform_Render_DICommand_vftable; }
    const void* const* vtable;
    Ptr<DrawableImage> pImage;
};

struct DICommand_SourceRect : DICommand
{
    DICommand_SourceRect(DrawableImage* image, DrawableImage* source, const Rect<long>& sr, const Point<long>& dp);
    Ptr<DrawableImage> pSource;
    Rect<long> SourceRect;
    Point<long> DestPoint;
};

template <class B>
struct DICommand_SourceRectImpl : DICommand_SourceRect
{
    DICommand_SourceRectImpl(DrawableImage* image, DrawableImage* source, const Rect<long>& sr, const Point<long>& dp)
        : DICommand_SourceRect(image, source, sr, dp)
    {
    }
    ~DICommand_SourceRectImpl() {}
};

struct DICommand_CopyChannel : DICommand_SourceRectImpl<DICommand_CopyChannel>
{
    DICommand_CopyChannel(DrawableImage* image, DrawableImage* source, const Rect<long>& sr, const Point<long>& dp, DrawableImage::ChannelBits sourceChannel, DrawableImage::ChannelBits destChannel);
    DrawableImage::ChannelBits SourceChannel;
    DrawableImage::ChannelBits DestChannel;
};

// src: PC_PDB_2019 0x1422d4140
DICommand_CopyChannel::DICommand_CopyChannel(DrawableImage* image, DrawableImage* source, const Rect<long>& sr, const Point<long>& dp, DrawableImage::ChannelBits sourceChannel, DrawableImage::ChannelBits destChannel)
    : DICommand_SourceRectImpl<DICommand_CopyChannel>(image, source, sr, dp)
{
    vtable = Scaleform_Render_DICommand_CopyChannel_vftable;
    SourceChannel = sourceChannel;
    DestChannel = destChannel;
}
}
}
}   // namespace ns_Scaleform_Render_DICommand_CopyChannel_ctor_DrawableImage

// @f4 0x1422d4180
namespace ns_Scaleform_Render_DICommand_CopyPixels_ctor_DICommand_CopyPixels {
struct DICommand_CopyPixels;
struct Object2;
struct RefCountVImpl;

struct DICommand_CopyPixels
{
    void* m0; // +0x0
    uint8_t pad8[0x28];
    void* m30; // +0x30
    int m38; // +0x38
    int m3c; // +0x3c
    unsigned char m40; // +0x40
};

struct Object2
{
    uint8_t pad0[0x30];
    RefCountVImpl* m30; // +0x30
    int m38; // +0x38
    int m3c; // +0x3c
    unsigned char m40; // +0x40
};

struct RefCountVImpl
{
    virtual void vf0();
    virtual void AddRef();
};

extern unsigned char Scaleform_Render_DICommand_CopyPixels_vftable[];
void Scaleform_Render_DICommand_SourceRect_ctor_DICommand_SourceRect(void*, void*);

void* Scaleform_Render_DICommand_CopyPixels_ctor(DICommand_CopyPixels* apArg1, Object2* apArg2)
{
    Scaleform_Render_DICommand_SourceRect_ctor_DICommand_SourceRect(apArg1, apArg2);
    apArg1->m0 = Scaleform_Render_DICommand_CopyPixels_vftable;
    if (apArg2->m30 != 0)
    {
        apArg2->m30->AddRef();
    }
    apArg1->m30 = apArg2->m30;
    int value = apArg2->m3c;
    apArg1->m38 = apArg2->m38;
    apArg1->m3c = value;
    apArg1->m40 = apArg2->m40;
    return apArg1;
}
}   // namespace ns_Scaleform_Render_DICommand_CopyPixels_ctor_DICommand_CopyPixels

// @f4 0x1422d41e0  Scaleform/render/Render_DrawableImage_Queue.h:590
namespace ns_Scaleform_Render_DICommand_CopyPixels_ctor_DrawableImage {
extern const void* const Scaleform_Render_DICommand_CopyPixels_vftable[];

namespace Scaleform {

template <class T>
class Ptr
{
public:
    explicit Ptr(T* object)
    {
        if (object)
            object->AddRef();
        pObject = object;
    }

private:
    T* pObject;
};

namespace Render {

class DrawableImage
{
public:
    virtual ~DrawableImage();
    virtual void AddRef();
};

template <class T>
class Point
{
public:
    Point(T xValue, T yValue) : x(xValue), y(yValue) {}
    Point(const Point& other) : x(other.x), y(other.y) {}
    T x;
    T y;
};

template <class T>
class RectData
{
    T x1;
    T y1;
    T x2;
    T y2;
};

template <class T>
class Rect : public RectData<T>
{
};

struct DICommand_SourceRect
{
    DICommand_SourceRect(DrawableImage* image, DrawableImage* source,
        const Rect<long>& sourceRect, const Point<long>& destPoint);

    const void* const* commandOperations;
    DrawableImage* pImage;
    DrawableImage* pSource;
    Rect<long> SourceRect;
    Point<long> DestPoint;
};

template <class T>
struct DICommand_SourceRectImpl : DICommand_SourceRect
{
    DICommand_SourceRectImpl(DrawableImage* image, DrawableImage* source,
        const Rect<long>& sourceRect, const Point<long>& destPoint)
        : DICommand_SourceRect(image, source, sourceRect, destPoint)
    {
        commandOperations = Scaleform_Render_DICommand_CopyPixels_vftable;
    }
};

struct DICommand_CopyPixels : DICommand_SourceRectImpl<DICommand_CopyPixels>
{
    DICommand_CopyPixels(DrawableImage* image, DrawableImage* source,
        const Rect<long>& sourceRect, const Point<long>& destPoint,
        DrawableImage* alphaSource, const Point<long>* alphaPoint, bool mergeAlpha);

    Ptr<DrawableImage> pAlphaSource;
    Point<long> AlphaPoint;
    bool MergeAlpha;
};

// src: PC_PDB_2019 0x1422d41e0
DICommand_CopyPixels::DICommand_CopyPixels(DrawableImage* image, DrawableImage* source,
    const Rect<long>& sourceRect, const Point<long>& destPoint,
    DrawableImage* alphaSource, const Point<long>* alphaPoint, bool mergeAlpha)
    : DICommand_SourceRectImpl<DICommand_CopyPixels>(image, source, sourceRect, destPoint),
      pAlphaSource(alphaSource), AlphaPoint(alphaPoint ? *alphaPoint : Point<long>(0, 0)),
      MergeAlpha(mergeAlpha)
{
}

}
}
}   // namespace ns_Scaleform_Render_DICommand_CopyPixels_ctor_DrawableImage

// @f4 0x1422d4270
namespace ns_Scaleform_Render_DICommand_CreateTexture_ctor_DICommand_CreateTexture {
struct DICommand_CreateTexture;
struct Object2;
struct RefCountVImpl;

struct DICommand_CreateTexture
{
    void* m0; // +0x0
    void* pImage; // +0x8
};

struct Object2
{
    uint8_t pad0[0x8];
    RefCountVImpl* m8; // +0x8
};

struct RefCountVImpl
{
    virtual void vf0();
    virtual void AddRef(Object2*);
};

extern unsigned char Scaleform_Render_DICommand_vftable[];
extern unsigned char Scaleform_Render_DICommand_CreateTexture_vftable[];

void* Scaleform_Render_DICommand_CreateTexture_ctor_DICommand_CreateTexture(DICommand_CreateTexture* apArg1, Object2* apArg2)
{
    apArg1->m0 = Scaleform_Render_DICommand_vftable;
    if (apArg2->m8 != 0)
    {
        apArg2->m8->AddRef(apArg2);
    }
    apArg1->pImage = apArg2->m8;
    apArg1->m0 = Scaleform_Render_DICommand_CreateTexture_vftable;
    return apArg1;
}
}   // namespace ns_Scaleform_Render_DICommand_CreateTexture_ctor_DICommand_CreateTexture

// @f4 0x1422d42c0  Scaleform/render/Render_DrawableImage_Queue.h:404
namespace ns_Scaleform_Render_DICommand_CreateTexture_ctor_DrawableImage {
typedef void (*Callback1V)(uint64_t);
extern uint8_t Scaleform_Render_DICommand_vftable[];
extern uint8_t Scaleform_Render_DICommand_CreateTexture_vftable[];

uint64_t * Scaleform_Render_DICommand_CreateTexture_ctor_DrawableImage(uint64_t *self,int64_t *image)
{
  *self = reinterpret_cast<uint64_t>(Scaleform_Render_DICommand_vftable);
  if (image != (int64_t *)0x0) {
    ((Callback1V)(*(uint64_t *)(*image + 8)))((uint64_t)(image));
  }
  self[1] = (uint64_t)image;
  *self = reinterpret_cast<uint64_t>(Scaleform_Render_DICommand_CreateTexture_vftable);
  return self;
}
}   // namespace ns_Scaleform_Render_DICommand_CreateTexture_ctor_DrawableImage

// @f4 0x1422d4390  Scaleform/render/Render_DrawableImage_Queue.h:532
namespace ns_Scaleform_Render_DICommand_Draw_ctor_DrawableImage {
// Render::DICommandImpl<DICommand_Draw, DICommand> vftable
extern const void* const Scaleform_Render_DICommand_Draw_vftable[];

namespace Scaleform
{
    template <class C>
    class Ptr
    {
    public:
        Ptr(C* p)
        {
            if (p)
                p->AddRef();
            pObject = p;
        }

        C* pObject;
    };

    namespace Render
    {
        class TreeRoot;

        template <class T>
        class RectData
        {
        public:
            T x1, y1, x2, y2;
        };

        template <class T>
        class Rect : public RectData<T>
        {
        public:
            Rect() { this->x1 = 0; this->y1 = 0; this->x2 = 0; this->y2 = 0; }
            void SetRect(T l, T t, T r, T b) { this->x1 = l; this->y1 = t; this->x2 = r; this->y2 = b; }
        };

        // stand-in: only the reference count is reached here
        class DrawableImage
        {
        public:
            virtual ~DrawableImage();
            virtual void AddRef();
        };

        struct DICommand
        {
            DICommand(DrawableImage* image) : pImage(image) {}
            virtual ~DICommand();

            Ptr<DrawableImage> pImage;
        };

        // The game's DICommandImpl<DICommand_Draw, DICommand> vftable (Scaleform_Render_DICommand_Draw_vftable) has no
        // symbol-map name, so the derived ctor stores it by hand.
        template <class D, class B>
        struct __declspec(novtable) DICommandImpl : public B
        {
            DICommandImpl(DrawableImage* image) : B(image) {}
        };

        struct DICommand_Draw : public DICommandImpl<DICommand_Draw, DICommand>
        {
            DICommand_Draw(DrawableImage* image, TreeRoot* root, const Rect<long>* clipRect);

            TreeRoot* pRoot;
            Rect<long> ClipRect;
            bool HasClipRect;
        };

        // src: PC_PDB_2019 0x1422d4390
        DICommand_Draw::DICommand_Draw(DrawableImage* image, TreeRoot* root, const Rect<long>* clipRect)
            : DICommandImpl<DICommand_Draw, DICommand>(image), pRoot((*reinterpret_cast<const void* const**>(this) = Scaleform_Render_DICommand_Draw_vftable, root)), HasClipRect(clipRect != 0)
        {
            if (clipRect)
                ClipRect.SetRect(clipRect->x1, clipRect->y1, clipRect->x2, clipRect->y2);
        }
    }
}
}   // namespace ns_Scaleform_Render_DICommand_Draw_ctor_DrawableImage

// @f4 0x1422d4430
namespace ns_Scaleform_Render_DICommand_FillRect_ctor_DICommand_FillRect {
struct DICommand_FillRect;
struct Object2;
struct RefCountVImpl;

struct DICommand_FillRect
{
    void* m0; // +0x0
    void* pImage; // +0x8
    int ApplyRect_x1; // +0x10
    int ApplyRect_y1; // +0x14
    int ApplyRect_x2; // +0x18
    int ApplyRect_y2; // +0x1c
    int FillColor; // +0x20
};

struct Object2
{
    uint8_t pad0[0x8];
    RefCountVImpl* m8; // +0x8
    int m10; // +0x10
    int m14; // +0x14
    int m18; // +0x18
    int m1c; // +0x1c
    int m20; // +0x20
};

struct RefCountVImpl
{
    virtual void vf0();
    virtual void AddRef(Object2*);
};

extern unsigned char Scaleform_Render_DICommand_vftable[];
extern unsigned char Scaleform_Render_DICommand_FillRect_vftable[];

void* Scaleform_Render_DICommand_FillRect_ctor_DICommand_FillRect(DICommand_FillRect* apArg1, Object2* apArg2)
{
    apArg1->m0 = Scaleform_Render_DICommand_vftable;
    if (apArg2->m8 != 0)
    {
        apArg2->m8->AddRef(apArg2);
    }
    apArg1->pImage = apArg2->m8;
    apArg1->m0 = Scaleform_Render_DICommand_FillRect_vftable;
    int value = apArg2->m1c;
    int value2 = apArg2->m18;
    int value3 = apArg2->m14;
    apArg1->ApplyRect_x1 = apArg2->m10;
    apArg1->ApplyRect_y1 = value3;
    apArg1->ApplyRect_x2 = value2;
    apArg1->ApplyRect_y2 = value;
    apArg1->FillColor = apArg2->m20;
    return apArg1;
}
}   // namespace ns_Scaleform_Render_DICommand_FillRect_ctor_DICommand_FillRect

// @f4 0x1422d44a0  Scaleform/render/Render_DrawableImage_Queue.h:665
namespace ns_Scaleform_Render_DICommand_FillRect_ctor_DrawableImage {
struct DICommand_FillRect;
struct DrawableImage;
struct Object3;
struct Object4;

struct DICommand_FillRect
{
    void* m0; // +0x0
    void* pImage; // +0x8
    int ApplyRect_x1; // +0x10
    int ApplyRect_y1; // +0x14
    int ApplyRect_x2; // +0x18
    int ApplyRect_y2; // +0x1c
    int FillColor; // +0x20
};

struct DrawableImage
{
    virtual void vf0();
    virtual void AddRef(DrawableImage*, void*, void*);
};

struct Object3
{
    int m0; // +0x0
    int m4; // +0x4
    int m8; // +0x8
    int mc; // +0xc
};

struct Object4
{
    int m0; // +0x0
};

extern unsigned char Scaleform_Render_DICommand_vftable[];
extern unsigned char Scaleform_Render_DICommand_FillRect_vftable[];

void* Scaleform_Render_DICommand_FillRect_ctor_DrawableImage(DICommand_FillRect* apArg1, DrawableImage* image, Object3* rect, Object4* color)
{
    apArg1->m0 = Scaleform_Render_DICommand_vftable;
    if (image != 0)
    {
        image->AddRef(image, rect, color);
    }
    apArg1->pImage = image;
    apArg1->m0 = Scaleform_Render_DICommand_FillRect_vftable;
    int value = rect->mc;
    int value2 = rect->m8;
    int value3 = rect->m4;
    apArg1->ApplyRect_x1 = rect->m0;
    apArg1->ApplyRect_y1 = value3;
    apArg1->ApplyRect_x2 = value2;
    apArg1->ApplyRect_y2 = value;
    apArg1->FillColor = color->m0;
    return apArg1;
}
}   // namespace ns_Scaleform_Render_DICommand_FillRect_ctor_DrawableImage

// @f4 0x1422d4520
namespace ns_Scaleform_Render_DICommand_FloodFill_ctor_DICommand_FloodFill {
struct DICommand_FloodFill;
struct Object2;
struct RefCountVImpl;

struct DICommand_FloodFill
{
    void* m0; // +0x0
    void* pImage; // +0x8
    int Pt_x; // +0x10
    int Pt_y; // +0x14
    int FillColor; // +0x18
};

struct Object2
{
    uint8_t pad0[0x8];
    RefCountVImpl* m8; // +0x8
    int m10; // +0x10
    int m14; // +0x14
    int m18; // +0x18
};

struct RefCountVImpl
{
    virtual void vf0();
    virtual void AddRef(Object2*);
};

extern unsigned char Scaleform_Render_DICommand_vftable[];
extern unsigned char Scaleform_Render_DICommand_FloodFill_vftable[];

void* Scaleform_Render_DICommand_FloodFill_ctor_DICommand_FloodFill(DICommand_FloodFill* apArg1, Object2* apArg2)
{
    apArg1->m0 = Scaleform_Render_DICommand_vftable;
    if (apArg2->m8 != 0)
    {
        apArg2->m8->AddRef(apArg2);
    }
    apArg1->pImage = apArg2->m8;
    apArg1->m0 = Scaleform_Render_DICommand_FloodFill_vftable;
    int value = apArg2->m14;
    apArg1->Pt_x = apArg2->m10;
    apArg1->Pt_y = value;
    apArg1->FillColor = apArg2->m18;
    return apArg1;
}
}   // namespace ns_Scaleform_Render_DICommand_FloodFill_ctor_DICommand_FloodFill

// @f4 0x1422d4580  Scaleform/render/Render_DrawableImage_Queue.h:684
namespace ns_Scaleform_Render_DICommand_FloodFill_ctor_DrawableImage {
struct DICommand_FloodFill;
struct DrawableImage;
struct Object3;
struct Object4;

struct DICommand_FloodFill
{
    void* m0; // +0x0
    void* pImage; // +0x8
    int m10; // +0x10
    int m14; // +0x14
    int m18; // +0x18
};

struct DrawableImage
{
    virtual void vf0();
    virtual void vf1(DrawableImage*, void*, void*);
};

struct Object3
{
    int m0; // +0x0
    int m4; // +0x4
};

struct Object4
{
    int m0; // +0x0
};

extern unsigned char Scaleform_Render_DICommand_vftable[];
extern unsigned char Scaleform_Render_DICommand_FloodFill_vftable[];

void* Scaleform_Render_DICommand_FloodFill_ctor_DrawableImage(DICommand_FloodFill* apArg1, DrawableImage* image, Object3* pt, Object4* color)
{
    apArg1->m0 = Scaleform_Render_DICommand_vftable;
    if (image != 0)
    {
        image->vf1(image, pt, color);
    }
    apArg1->pImage = image;
    apArg1->m0 = Scaleform_Render_DICommand_FloodFill_vftable;
    int value = pt->m4;
    apArg1->m10 = pt->m0;
    apArg1->m14 = value;
    apArg1->m18 = color->m0;
    return apArg1;
}
}   // namespace ns_Scaleform_Render_DICommand_FloodFill_ctor_DrawableImage

// @f4 0x1422d4600
namespace ns_Scaleform_Render_DICommand_GetColorBoundsRect_ctor_DICommand_GetColorBoundsRect {
struct RefCountVImpl
{
    virtual void unknown000();
    virtual void AddRef();
};

struct DICommand_GetColorBoundsRect
{
    uint8_t unknown000[8];
    RefCountVImpl* unknown008;
    uint32_t unknown010;
    uint32_t unknown014;
    uint8_t unknown018;
    uint8_t unknown019[7];
    void* unknown020;
};

struct Target
{
    unsigned char* unknown000;
    void* unknown008;
    uint32_t unknown010;
    uint32_t unknown014;
    uint8_t unknown018;
    uint8_t unknown019[7];
    void* unknown020;
};

extern unsigned char Scaleform_Render_DICommand_vftable[];
extern unsigned char Scaleform_Render_DICommand_GetColorBoundsRect_vftable[];

Target* Scaleform_Render_DICommand_GetColorBoundsRect_ctor_DICommand_GetColorBoundsRect(Target* object, const DICommand_GetColorBoundsRect& source)
{
    object->unknown000 = Scaleform_Render_DICommand_vftable;
    RefCountVImpl* base = source.unknown008;
    if (base != NULL)
    {
        base->AddRef();
    }
    object->unknown008 = source.unknown008;
    object->unknown000 = Scaleform_Render_DICommand_GetColorBoundsRect_vftable;
    object->unknown010 = source.unknown010;
    object->unknown014 = source.unknown014;
    object->unknown018 = source.unknown018;
    object->unknown020 = source.unknown020;
    return object;
}
}   // namespace ns_Scaleform_Render_DICommand_GetColorBoundsRect_ctor_DICommand_GetColorBoundsRect

// @f4 0x1422d4670  Scaleform/render/Render_DrawableImage_Queue.h:703
namespace ns_Scaleform_Render_DICommand_GetColorBoundsRect_ctor_DrawableImage {
typedef void (*Callback1V)(uint64_t);
extern uint8_t Scaleform_Render_DICommand_vftable[];
extern uint8_t Scaleform_Render_DICommand_GetColorBoundsRect_vftable[];

uint64_t * Scaleform_Render_DICommand_GetColorBoundsRect_ctor_DrawableImage(uint64_t *self,int64_t *image,unsigned long mask,unsigned long color, bool findColor,uint64_t result)
{
  *self = reinterpret_cast<uint64_t>(Scaleform_Render_DICommand_vftable);
  if (image != (int64_t *)0x0) {
    ((Callback1V)(*(uint64_t *)(*image + 8)))((uint64_t)(image));
  }
  self[1] = (uint64_t)image;
  *(uint32_t *)(self + 2) = mask;
  *self = reinterpret_cast<uint64_t>(Scaleform_Render_DICommand_GetColorBoundsRect_vftable);
  *(uint32_t *)((int64_t)self + 0x14) = color;
  *(uint8_t *)(self + 3) = findColor;
  self[4] = result;
  if ((char)image[9] == '\0') {
    *(uint8_t *)((int64_t)self + 0x13) = 0;
  }
  return self;
}
}   // namespace ns_Scaleform_Render_DICommand_GetColorBoundsRect_ctor_DrawableImage

// @f4 0x1422d46f0
namespace ns_Scaleform_Render_DICommand_GetPixel32_ctor_DICommand_GetPixel32 {
struct DICommand_GetPixel32;
struct Object2;
struct RefCountVImpl;

struct DICommand_GetPixel32
{
    void* m0; // +0x0
    void* pImage; // +0x8
    int m10; // +0x10
    int m14; // +0x14
    void* m18; // +0x18
};

struct Object2
{
    uint8_t pad0[0x8];
    RefCountVImpl* m8; // +0x8
    int m10; // +0x10
    int m14; // +0x14
    void* m18; // +0x18
};

struct RefCountVImpl
{
    virtual void vf0();
    virtual void AddRef(Object2*);
};

extern unsigned char Scaleform_Render_DICommand_vftable[];
extern unsigned char Scaleform_Render_DICommand_GetPixel32_vftable[];

void* Scaleform_Render_DICommand_GetPixel32_ctor_DICommand_GetPixel32(DICommand_GetPixel32* apArg1, Object2* apArg2)
{
    apArg1->m0 = Scaleform_Render_DICommand_vftable;
    if (apArg2->m8 != 0)
    {
        apArg2->m8->AddRef(apArg2);
    }
    apArg1->pImage = apArg2->m8;
    apArg1->m0 = Scaleform_Render_DICommand_GetPixel32_vftable;
    apArg1->m10 = apArg2->m10;
    apArg1->m14 = apArg2->m14;
    apArg1->m18 = apArg2->m18;
    return apArg1;
}
}   // namespace ns_Scaleform_Render_DICommand_GetPixel32_ctor_DICommand_GetPixel32

// @f4 0x1422d4750  Scaleform/render/Render_DrawableImage_Queue.h:725
namespace ns_Scaleform_Render_DICommand_GetPixel32_ctor_DrawableImage {
struct DICommand_GetPixel32;
struct DrawableImage;

struct DICommand_GetPixel32
{
    void* m0; // +0x0
    void* m8; // +0x8
    int m10; // +0x10
    int m14; // +0x14
    void* m18; // +0x18
};

struct DrawableImage
{
    virtual void vf0();
    virtual void AddRef(DrawableImage*, int, int);
};

extern unsigned char Scaleform_Render_DICommand_vftable[];
extern unsigned char Scaleform_Render_DICommand_GetPixel32_vftable[];

void* Scaleform_Render_DICommand_GetPixel32_ctor_DrawableImage(DICommand_GetPixel32* apArg1, DrawableImage* image, long x, long y, void* result)
{
    apArg1->m0 = Scaleform_Render_DICommand_vftable;
    if (image != 0)
    {
        image->AddRef(image, x, y);
    }
    (&apArg1->m8)[0] = image;
    apArg1->m10 = x;
    apArg1->m0 = Scaleform_Render_DICommand_GetPixel32_vftable;
    apArg1->m18 = result;
    apArg1->m14 = y;
    return apArg1;
}
}   // namespace ns_Scaleform_Render_DICommand_GetPixel32_ctor_DrawableImage

// @f4 0x1422d47c0
namespace ns_Scaleform_Render_DICommand_GetPixels_ctor_DICommand_GetPixels {
struct RefCountVImpl {
    virtual void vf0();
    virtual void AddRef();
};

struct DICommand_GetPixels {
    void* m0;
    RefCountVImpl* m8;
    int m10;
    int m14;
    int m18;
    int m1c;
    void* m20;
    bool* m28;

    void* Scaleform_Render_DICommand_GetPixels_ctor_DICommand_GetPixels(const DICommand_GetPixels& that);
};

extern unsigned char Scaleform_Render_DICommand_vftable[];
extern unsigned char Scaleform_Render_DICommand_GetPixels_vftable[];

void* DICommand_GetPixels::Scaleform_Render_DICommand_GetPixels_ctor_DICommand_GetPixels(const DICommand_GetPixels& that) {
    m0 = Scaleform_Render_DICommand_vftable;
    if (that.m8) {
        that.m8->AddRef();
    }
    m8 = that.m8;
    m0 = Scaleform_Render_DICommand_GetPixels_vftable;
    int t10 = that.m10;
    int t1c = that.m1c;
    int t18 = that.m18;
    int t14 = that.m14;
    m10 = t10;
    m14 = t14;
    m18 = t18;
    m1c = t1c;
    m20 = that.m20;
    m28 = that.m28;
    return this;
}
}   // namespace ns_Scaleform_Render_DICommand_GetPixels_ctor_DICommand_GetPixels

// @f4 0x1422d4840  Scaleform/render/Render_DrawableImage_Queue.h:744
namespace ns_Scaleform_Render_DICommand_GetPixels_ctor_DrawableImage {
typedef void (*Callback1V)(uint64_t);
extern uint8_t Scaleform_Render_DICommand_vftable[];
extern uint8_t Scaleform_Render_DICommand_GetPixels_vftable[];

uint64_t * Scaleform_Render_DICommand_GetPixels_ctor_DrawableImage(uint64_t *self,int64_t *image,uint32_t *srcRect,uint64_t provider, uint64_t result)
{
  uint32_t value1;
  uint32_t value2;
  uint32_t value3;

  *self = reinterpret_cast<uint64_t>(Scaleform_Render_DICommand_vftable);
  if (image != (int64_t *)0x0) {
    ((Callback1V)(*(uint64_t *)(*image + 8)))((uint64_t)(image));
  }
  self[1] = (uint64_t)image;
  *self = reinterpret_cast<uint64_t>(Scaleform_Render_DICommand_GetPixels_vftable);
  value1 = srcRect[3];
  value2 = srcRect[2];
  value3 = srcRect[1];
  *(uint32_t *)(self + 2) = *srcRect;
  *(uint32_t *)((int64_t)self + 0x14) = value3;
  *(uint32_t *)(self + 3) = value2;
  *(uint32_t *)((int64_t)self + 0x1c) = value1;
  self[5] = result;
  self[4] = provider;
  return self;
}
}   // namespace ns_Scaleform_Render_DICommand_GetPixels_ctor_DrawableImage

// @f4 0x1422d48d0
namespace ns_Scaleform_Render_DICommand_Histogram_ctor_DICommand_Histogram {
struct DICommand_Histogram;
struct Object2;
struct RefCountVImpl;

struct DICommand_Histogram
{
    void* m0; // +0x0
    void* pImage; // +0x8
    int SourceRect_x1; // +0x10
    int SourceRect_y1; // +0x14
    int SourceRect_x2; // +0x18
    int SourceRect_y2; // +0x1c
    void* Result; // +0x20
};

struct Object2
{
    uint8_t pad0[0x8];
    RefCountVImpl* m8; // +0x8
    int m10; // +0x10
    int m14; // +0x14
    int m18; // +0x18
    int m1c; // +0x1c
    void* m20; // +0x20
};

struct RefCountVImpl
{
    virtual void vf0();
    virtual void AddRef(Object2*);
};

extern unsigned char Scaleform_Render_DICommand_vftable[];
extern unsigned char Scaleform_Render_DICommand_Histogram_vftable[];

void* Scaleform_Render_DICommand_Histogram_ctor_DICommand_Histogram(DICommand_Histogram* apArg1, Object2* apArg2)
{
    apArg1->m0 = Scaleform_Render_DICommand_vftable;
    if (apArg2->m8 != 0)
    {
        apArg2->m8->AddRef(apArg2);
    }
    apArg1->pImage = apArg2->m8;
    apArg1->m0 = Scaleform_Render_DICommand_Histogram_vftable;
    int value = apArg2->m1c;
    int value2 = apArg2->m18;
    int value3 = apArg2->m14;
    apArg1->SourceRect_x1 = apArg2->m10;
    apArg1->SourceRect_y1 = value3;
    apArg1->SourceRect_x2 = value2;
    apArg1->SourceRect_y2 = value;
    apArg1->Result = apArg2->m20;
    return apArg1;
}
}   // namespace ns_Scaleform_Render_DICommand_Histogram_ctor_DICommand_Histogram

// @f4 0x1422d4940  Scaleform/render/Render_DrawableImage_Queue.h:770
namespace ns_Scaleform_Render_DICommand_Histogram_ctor_DrawableImage {
typedef void (*Callback1V)(uint64_t);
extern uint8_t Scaleform_Render_DICommand_vftable[];
extern uint8_t Scaleform_Render_DICommand_Histogram_vftable[];

uint64_t * Scaleform_Render_DICommand_Histogram_ctor_DrawableImage(uint64_t *self,int64_t *image,uint32_t *srcRect,uint64_t result)
{
  uint32_t value1;
  uint32_t value2;
  uint32_t value3;

  *self = reinterpret_cast<uint64_t>(Scaleform_Render_DICommand_vftable);
  if (image != (int64_t *)0x0) {
    ((Callback1V)(*(uint64_t *)(*image + 8)))((uint64_t)(image));
  }
  self[1] = (uint64_t)image;
  *self = reinterpret_cast<uint64_t>(Scaleform_Render_DICommand_Histogram_vftable);
  value1 = srcRect[3];
  value2 = srcRect[2];
  value3 = srcRect[1];
  *(uint32_t *)(self + 2) = *srcRect;
  *(uint32_t *)((int64_t)self + 0x14) = value3;
  *(uint32_t *)(self + 3) = value2;
  *(uint32_t *)((int64_t)self + 0x1c) = value1;
  self[4] = result;
  return self;
}
}   // namespace ns_Scaleform_Render_DICommand_Histogram_ctor_DrawableImage

// @f4 0x1422d49c0
namespace ns_Scaleform_Render_DICommand_HitTest_ctor_DICommand_HitTest {
typedef uint64_t vfunc_t(...);

extern uint8_t Scaleform_Render_DICommand_vftable;
extern uint8_t Scaleform_Render_DICommand_HitTest_vftable;

uint8_t * Scaleform_Render_DICommand_HitTest_ctor_DICommand_HitTest(uint8_t *self,uint8_t *a1)
{
    uint32_t v1;
    uint32_t v2;
    uint32_t v3;

    *(uint8_t ***)self = (uint8_t **)(&Scaleform_Render_DICommand_vftable);
    if (*(int64_t **)(a1 + 8) != (int64_t *)0x0) {
        (*(vfunc_t *)(*(vfunc_t **)(**(int64_t **)(a1 + 8) + 8)))(*(int64_t **)(a1 + 8));
    }
    *(uint64_t *)(self + 8) = *(uint64_t *)(a1 + 8);
    *(uint8_t ***)self = (uint8_t **)(&Scaleform_Render_DICommand_HitTest_vftable);
    if (*(int64_t **)(a1 + 0x10) != (int64_t *)0x0) {
        (*(vfunc_t *)(*(vfunc_t **)(**(int64_t **)(a1 + 0x10) + 8)))(*(int64_t **)(a1 + 0x10));
    }
    *(uint64_t *)(self + 0x10) = *(uint64_t *)(a1 + 0x10);
    v2 = *(uint32_t *)(a1 + 0x24);
    v1 = *(uint32_t *)(a1 + 0x1c);
    v3 = *(uint32_t *)(a1 + 0x20);
    *(uint32_t *)(self + 0x18) = *(uint32_t *)(a1 + 0x18);
    *(uint32_t *)(self + 0x1c) = v1;
    *(uint32_t *)(self + 0x20) = v3;
    *(uint32_t *)(self + 0x24) = v2;
    v1 = *(uint32_t *)(a1 + 0x2c);
    *(uint32_t *)(self + 0x28) = *(uint32_t *)(a1 + 0x28);
    *(uint32_t *)(self + 0x2c) = v1;
    v1 = *(uint32_t *)(a1 + 0x34);
    *(uint32_t *)(self + 0x30) = *(uint32_t *)(a1 + 0x30);
    *(uint32_t *)(self + 0x34) = v1;
    *(uint32_t *)(self + 0x38) = *(uint32_t *)(a1 + 0x38);
    *(uint32_t *)(self + 0x3c) = *(uint32_t *)(a1 + 0x3c);
    *(uint64_t *)(self + 0x40) = *(uint64_t *)(a1 + 0x40);
    return self;
}
}   // namespace ns_Scaleform_Render_DICommand_HitTest_ctor_DICommand_HitTest

// @f4 0x1422d4a70  Scaleform/render/Render_DrawableImage_Queue.h:794
namespace ns_Scaleform_Render_DICommand_HitTest_ctor_Rect {
struct DICommand_HitTest;
struct DrawableImage;
struct Object3;
struct Object4;

struct DICommand_HitTest
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
    int32_t m18; // +0x18
    unsigned int m1c; // +0x1c
    int m20; // +0x20
    int m24; // +0x24
    int m28; // +0x28
    int m2c; // +0x2c
    uint8_t pad30[0x8];
    int m38; // +0x38
    int m3c; // +0x3c
    void* m40; // +0x40
    void* Scaleform_Render_DICommand_HitTest_ctor_Rect(DrawableImage* apArg2, Object4* apArg3, Object3* apArg4, unsigned int apArg5, void* apArg6);
};

struct DrawableImage
{
    virtual void vf0();
    virtual void AddRef(DrawableImage*, void*, void*);
};

struct Object3
{
    int m0; // +0x0
    int m4; // +0x4
    int m8; // +0x8
    int mc; // +0xc
};

struct Object4
{
    int m0; // +0x0
    int m4; // +0x4
};

extern unsigned char Scaleform_Render_DICommand_vftable[];
extern bool Scaleform_Render_DICommand_HitTest_vftable[];

void* DICommand_HitTest::Scaleform_Render_DICommand_HitTest_ctor_Rect(DrawableImage* image, Object4* firstPoint, Object3* secondImage, unsigned int alphaThreshold, void* __restrict result)
{
    this->m0 = Scaleform_Render_DICommand_vftable;
    if (0 != image)
    {
        image->AddRef(image, firstPoint, secondImage);
    }
    this->m8 = image;
    this->m0 = Scaleform_Render_DICommand_HitTest_vftable;
    this->m10 = 0;
    int value2;
    int value3 = secondImage->mc;
    value2 = secondImage->m4;
    int value4 = secondImage->m8;
    this->m18 = secondImage->m0;
    this->m1c = value2;
    this->m20 = value4;
    this->m24 = value3;
    int value6 = firstPoint->m4;
    this->m28 = firstPoint->m0;
    this->m2c = value6;
    this->m38 = alphaThreshold;
    this->m40 = result;
    this->m3c = 0;
    return this;
}
}   // namespace ns_Scaleform_Render_DICommand_HitTest_ctor_Rect

// @f4 0x1422d4b20  Scaleform/render/Render_DrawableImage_Queue.h:800
namespace ns_Scaleform_Render_DICommand_HitTest_ctor_ImageBase {
typedef void (*Callback1V)(uint64_t);
extern uint8_t Scaleform_Render_DICommand_vftable[];
extern uint8_t Scaleform_Render_DICommand_HitTest_vftable[];

uint64_t * Scaleform_Render_DICommand_HitTest_ctor_ImageBase(uint64_t *self,int64_t *image,int64_t *secondImage,uint32_t *firstPoint, uint32_t *secondPoint,uint32_t firstThreshold,uint32_t secondThreshold,uint64_t result)
{
  uint32_t value1;

  *self = reinterpret_cast<uint64_t>(Scaleform_Render_DICommand_vftable);
  if (image != (int64_t *)0x0) {
    ((Callback1V)(*(uint64_t *)(*image + 8)))((uint64_t)(image));
  }
  self[1] = (uint64_t)image;
  *self = reinterpret_cast<uint64_t>(Scaleform_Render_DICommand_HitTest_vftable);
  if (secondImage != (int64_t *)0x0) {
    ((Callback1V)(*(uint64_t *)(*secondImage + 8)))((uint64_t)(secondImage));
  }
  self[2] = (uint64_t)secondImage;
  self[3] = 0;
  self[4] = 0;
  value1 = firstPoint[1];
  *(uint32_t *)(self + 5) = *firstPoint;
  *(uint32_t *)((int64_t)self + 0x2c) = value1;
  value1 = secondPoint[1];
  *(uint32_t *)(self + 6) = *secondPoint;
  *(uint32_t *)((int64_t)self + 0x34) = value1;
  *(uint32_t *)(self + 7) = firstThreshold;
  *(uint32_t *)((int64_t)self + 0x3c) = secondThreshold;
  self[8] = result;
  return self;
}
}   // namespace ns_Scaleform_Render_DICommand_HitTest_ctor_ImageBase

// @f4 0x1422d4bd0
namespace ns_Scaleform_Render_DICommand_Merge_ctor_DICommand_Merge {
struct DICommand_Merge;
struct Object2;

struct DICommand_Merge
{
    void* m0; // +0x0
    uint8_t pad8[0x28];
    int RedMultiplier; // +0x30
    int GreenMultiplier; // +0x34
    int BlueMultiplier; // +0x38
    int AlphaMultiplier; // +0x3c
};

struct Object2
{
    uint8_t pad0[0x30];
    int m30; // +0x30
    int m34; // +0x34
    int m38; // +0x38
    int m3c; // +0x3c
};

extern unsigned char Scaleform_Render_DICommand_Merge_vftable[];
void Scaleform_Render_DICommand_SourceRect_ctor_DICommand_SourceRect(void*, void*);

void* Scaleform_Render_DICommand_Merge_ctor_DICommand_Merge(DICommand_Merge* apArg1, Object2* apArg2)
{
    Scaleform_Render_DICommand_SourceRect_ctor_DICommand_SourceRect(apArg1, apArg2);
    apArg1->m0 = Scaleform_Render_DICommand_Merge_vftable;
    apArg1->RedMultiplier = apArg2->m30;
    apArg1->GreenMultiplier = apArg2->m34;
    apArg1->BlueMultiplier = apArg2->m38;
    apArg1->AlphaMultiplier = apArg2->m3c;
    return apArg1;
}
}   // namespace ns_Scaleform_Render_DICommand_Merge_ctor_DICommand_Merge

// @f4 0x1422d4c20  Scaleform/render/Render_DrawableImage_Queue.h:833
namespace ns_Scaleform_Render_DICommand_Merge_ctor_DrawableImage {
struct DICommand_Merge;

struct DICommand_Merge
{
    void* m0; // +0x0
    uint8_t pad8[0x28];
    int RedMultiplier; // +0x30
    int GreenMultiplier; // +0x34
    int BlueMultiplier; // +0x38
    int AlphaMultiplier; // +0x3c
};

extern unsigned char Scaleform_Render_DICommand_Merge_vftable[];
void Scaleform_Render_DICommand_SourceRect_ctor_DrawableImage(void*, void*, void*, void*, void*);

void* Scaleform_Render_DICommand_Merge_ctor_DrawableImage(DICommand_Merge* apArg1, void* image, void* source, void* sr, void* dp, unsigned int rmul, unsigned int gmul, unsigned int bmul, unsigned int amul)
{
    Scaleform_Render_DICommand_SourceRect_ctor_DrawableImage(apArg1, image, source, sr, dp);
    apArg1->m0 = Scaleform_Render_DICommand_Merge_vftable;
    apArg1->RedMultiplier = rmul;
    apArg1->GreenMultiplier = gmul;
    apArg1->BlueMultiplier = bmul;
    apArg1->AlphaMultiplier = amul;
    return apArg1;
}
}   // namespace ns_Scaleform_Render_DICommand_Merge_ctor_DrawableImage

// @f4 0x1422d4c70
namespace ns_Scaleform_Render_DICommand_Noise_ctor_DICommand_Noise {
struct DICommand_Noise;
struct Object2;
struct RefCountVImpl;

struct DICommand_Noise
{
    void* m0; // +0x0
    void* pImage; // +0x8
    int RandomSeed; // +0x10
    int Low; // +0x14
    int High; // +0x18
    int ChannelMask; // +0x1c
    unsigned char GrayScale; // +0x20
};

struct Object2
{
    uint8_t pad0[0x8];
    RefCountVImpl* m8; // +0x8
    int m10; // +0x10
    int m14; // +0x14
    int m18; // +0x18
    int m1c; // +0x1c
    unsigned char m20; // +0x20
};

struct RefCountVImpl
{
    virtual void vf0();
    virtual void AddRef(Object2*);
};

extern unsigned char Scaleform_Render_DICommand_vftable[];
extern unsigned char Scaleform_Render_DICommand_Noise_vftable[];

void* Scaleform_Render_DICommand_Noise_ctor_DICommand_Noise(DICommand_Noise* apArg1, Object2* apArg2)
{
    apArg1->m0 = Scaleform_Render_DICommand_vftable;
    if (apArg2->m8 != 0)
    {
        apArg2->m8->AddRef(apArg2);
    }
    apArg1->pImage = apArg2->m8;
    apArg1->m0 = Scaleform_Render_DICommand_Noise_vftable;
    apArg1->RandomSeed = apArg2->m10;
    apArg1->Low = apArg2->m14;
    apArg1->High = apArg2->m18;
    apArg1->ChannelMask = apArg2->m1c;
    apArg1->GrayScale = apArg2->m20;
    return apArg1;
}
}   // namespace ns_Scaleform_Render_DICommand_Noise_ctor_DICommand_Noise

// @f4 0x1422d4ce0  Scaleform/render/Render_DrawableImage_Queue.h:854
namespace ns_Scaleform_Render_DICommand_Noise_ctor_DrawableImage {
typedef void (*Callback1V)(uint64_t);
extern uint8_t Scaleform_Render_DICommand_vftable[];
extern uint8_t Scaleform_Render_DICommand_Noise_vftable[];

uint64_t * Scaleform_Render_DICommand_Noise_ctor_DrawableImage(uint64_t *self,int64_t *image,uint32_t randomSeed,uint32_t low, uint32_t high,uint32_t channelMask,bool grayscale)
{
  *self = reinterpret_cast<uint64_t>(Scaleform_Render_DICommand_vftable);
  if (image != (int64_t *)0x0) {
    ((Callback1V)(*(uint64_t *)(*image + 8)))((uint64_t)(image));
  }
  self[1] = (uint64_t)image;
  *(uint32_t *)(self + 2) = randomSeed;
  *self = reinterpret_cast<uint64_t>(Scaleform_Render_DICommand_Noise_vftable);
  *(uint32_t *)(self + 3) = high;
  *(uint32_t *)((int64_t)self + 0x14) = low;
  *(uint32_t *)((int64_t)self + 0x1c) = channelMask;
  *(uint8_t *)(self + 4) = grayscale;
  return self;
}
}   // namespace ns_Scaleform_Render_DICommand_Noise_ctor_DrawableImage

// @f4 0x1422d4d60  Scaleform/render/Render_DrawableImage_Queue.h:893
namespace ns_Scaleform_Render_DICommand_PaletteMap_ctor_DICommand_PaletteMap {
// src: PC_PDB_2019 0x1422d4d60

extern "C" char Scaleform_Render_DICommand_PaletteMap_vftable[];

namespace Scaleform {

class MemoryHeap {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void* Alloc(unsigned size, unsigned flags);
    virtual void v11();
    virtual void Free(void* p);
};

}

extern "C" Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {
namespace Render {

struct DICommand_SourceRect {
    void* vptr;                  // +0x00
    void* pImage;                // +0x08
    void* pSource;               // +0x10
    int rect[4];                 // +0x18
    int pt[2];                   // +0x28
    unsigned long* Channels;     // +0x30
    unsigned int ChannelMask;    // +0x38

    DICommand_SourceRect(DICommand_SourceRect const& other);
};

struct DICommand_PaletteMap : DICommand_SourceRect {
    DICommand_PaletteMap(DICommand_PaletteMap const& other);
};

DICommand_PaletteMap::DICommand_PaletteMap(DICommand_PaletteMap const& other)
    : DICommand_SourceRect(other)
{
    vptr = Scaleform_Render_DICommand_PaletteMap_vftable;
    ChannelMask = other.ChannelMask;
    Channels = (unsigned long*)Scaleform_Memory_pGlobalHeap->Alloc(0x1000, 0);
    memcpy(Channels, other.Channels, 0x1000);
}

}
}
}   // namespace ns_Scaleform_Render_DICommand_PaletteMap_ctor_DICommand_PaletteMap

// @f4 0x1422d4e30  Scaleform/render/Render_DrawableImage_Queue.h:877
namespace ns_Scaleform_Render_DICommand_PaletteMap_ctor_DrawableImage {
namespace Scaleform {
class MemoryHeap {
    struct Operations {
        void *beforeAlloc[10];
        void *(*Alloc)(MemoryHeap *, size_t, const void *);
    } *operations;
public:
    void *Alloc(size_t bytes) { return operations->Alloc(this, bytes, 0); }
};
extern MemoryHeap *Scaleform_Memory_pGlobalHeap;
namespace Render {
class DrawableImage;
template<class T> class Rect { T x1,y1,x2,y2; };
template<class T> class Point { T x,y; };
struct DICommand_SourceRect {
    const void *operations;
    DrawableImage *pImage, *pSource;
    Rect<long> SourceRect;
    Point<long> DestPoint;
    DICommand_SourceRect(DrawableImage *, DrawableImage *, const Rect<long>&, const Point<long>&);
};
template<class Command> struct DICommand_SourceRectImpl : DICommand_SourceRect {
    DICommand_SourceRectImpl(DrawableImage *image, DrawableImage *source, const Rect<long>& sr, const Point<long>& dp)
        : DICommand_SourceRect(image,source,sr,dp) {}
};
extern const void *const Scaleform_Render_DICommand_PaletteMap_vftable[];
struct DICommand_PaletteMap : DICommand_SourceRectImpl<DICommand_PaletteMap> {
    unsigned long *Channels;
    unsigned ChannelMask;
    DICommand_PaletteMap(DrawableImage *,DrawableImage *,const Rect<long>&,const Point<long>&,unsigned long **);
};
// src: PC_PDB_2019 0x1422d4e30
DICommand_PaletteMap::DICommand_PaletteMap(DrawableImage *image, DrawableImage *source, const Rect<long>& sr,
                                           const Point<long>& dp, unsigned long **channels)
    : DICommand_SourceRectImpl<DICommand_PaletteMap>(image,source,sr,dp), ChannelMask(0) {
    operations = Scaleform_Render_DICommand_PaletteMap_vftable;
    Channels = static_cast<unsigned long *>(Scaleform_Memory_pGlobalHeap->Alloc(4096));
    memset(Channels,0,4096);
    for (unsigned i=0;i<4;++i) {
        if (channels[i]) {
            ChannelMask |= 1u << i;
            memcpy(Channels + 256*i, channels[i], 256*sizeof(unsigned long));
        }
    }
}
}
}
}   // namespace ns_Scaleform_Render_DICommand_PaletteMap_ctor_DrawableImage

// @f4 0x1422d50f0  Scaleform/render/Render_DrawableImage_Queue.h:945
namespace ns_Scaleform_Render_DICommand_PerlinNoise_ctor_DICommand_PerlinNoise {
struct DICommand_PerlinNoise;
struct Object2;
struct RefCountVImpl;

struct DICommand_PerlinNoise
{
    void* m0;
    void* pImage;
    int FrequencyX;
    int FrequencyY;
    int NumOctaves;
    int RandomSeed;
    uint8_t Stitch;
    uint8_t FractalNoise;
    uint8_t pad22[0x2];
    int ChannelMask;
    uint8_t GrayScale;
    uint8_t pad29[0x3];
    uint32_t m2c[32];
    uint32_t OffsetCount;
};

struct Object2
{
    uint8_t pad0[0x8];
    RefCountVImpl* m8;
    int m10;
    int m14;
    int m18;
    int m1c;
    uint8_t m20;
    uint8_t m21;
    uint8_t pad22[0x2];
    int m24;
    uint8_t m28;
    uint8_t pad29[0x3];
    uint32_t m2c[32];
    uint32_t mac;
};

struct RefCountVImpl
{
    virtual void vf0();
    virtual void AddRef(Object2*);
};

extern "C" void* Scaleform_Render_DICommand_vftable;
extern "C" void* Scaleform_Render_DICommand_PerlinNoise_vftable;

void* Scaleform_Render_DICommand_PerlinNoise_ctor_DICommand_PerlinNoise(DICommand_PerlinNoise* apArg1, Object2* other)
{
    apArg1->m0 = &Scaleform_Render_DICommand_vftable;
    if (other->m8 != 0)
    {
        other->m8->AddRef(other);
    }
    apArg1->pImage = other->m8;
    apArg1->m0 = &Scaleform_Render_DICommand_PerlinNoise_vftable;
    apArg1->FrequencyX = other->m10;
    apArg1->FrequencyY = other->m14;
    apArg1->NumOctaves = other->m18;
    apArg1->RandomSeed = other->m1c;
    apArg1->Stitch = other->m20;
    apArg1->FractalNoise = other->m21;
    apArg1->ChannelMask = other->m24;
    apArg1->GrayScale = other->m28;
    apArg1->OffsetCount = other->mac;
    if (other->mac != 0)
    {
        uint64_t size = (uint64_t)other->mac << 2;
        if (size > 0x80)
            size = 0x80;
        memcpy(apArg1->m2c, other->m2c, size);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_Render_DICommand_PerlinNoise_ctor_DICommand_PerlinNoise

// @f4 0x1422d51b0  Scaleform/render/Render_DrawableImage_Queue.h:935
namespace ns_Scaleform_Render_DICommand_PerlinNoise_ctor_DrawableImage {
struct DICommand_PerlinNoise;
struct DrawableImage;

struct DICommand_PerlinNoise
{
    void* m0; // +0x0
    void* pImage; // +0x8
    float FrequencyX; // +0x10
    float FrequencyY; // +0x14
    int NumOctaves; // +0x18
    int RandomSeed; // +0x1c
    unsigned char Stitch; // +0x20
    unsigned char FractalNoise; // +0x21
    uint8_t pad22[0x2];
    int ChannelMask; // +0x24
    unsigned char GrayScale; // +0x28
    uint8_t pad29[0x3];
    unsigned char m2c; // +0x2c
    uint8_t pad2d[0x7f];
    int OffsetCount; // +0xac
};

struct DrawableImage
{
    virtual void vf0();
    virtual void* AddRef();
};

extern unsigned char Scaleform_Render_DICommand_vftable[];
extern unsigned char Scaleform_Render_DICommand_PerlinNoise_vftable[];
void* memcpy_2(void*, void*, unsigned __int64);

void* Scaleform_Render_DICommand_PerlinNoise_ctor_DrawableImage(DICommand_PerlinNoise* apArg1, DrawableImage* image, float frequencyX, float frequencyY, unsigned int octaves, unsigned int seed, bool stitch, bool fractal, unsigned int channels, bool grayScale, void* offsets, unsigned int offsetCount)
{
    apArg1->m0 = Scaleform_Render_DICommand_vftable;
    if (image != 0)
    {
        image->AddRef();
    }
    (&apArg1->pImage)[0] = image;
    apArg1->FrequencyX = frequencyX;
    apArg1->FrequencyY = frequencyY;
    apArg1->m0 = Scaleform_Render_DICommand_PerlinNoise_vftable;
    apArg1->NumOctaves = octaves;
    apArg1->RandomSeed = seed;
    apArg1->Stitch = stitch;
    apArg1->FractalNoise = fractal;
    apArg1->ChannelMask = channels;
    apArg1->GrayScale = grayScale;
    apArg1->OffsetCount = ((unsigned int)offsetCount < 0x10 ? offsetCount : 0x10);
    if (offsetCount != 0)
    {
        memcpy_2(&apArg1->m2c, offsets, ((unsigned __int64)(unsigned int)offsetCount) << 2);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_Render_DICommand_PerlinNoise_ctor_DrawableImage

// @f4 0x1422d5290
namespace ns_Scaleform_Render_DICommand_PixelDissolve_ctor_DICommand_PixelDissolve {
typedef uint64_t vfunc_t(...);

extern uint8_t Scaleform_Render_DICommand_vftable;
extern uint8_t Scaleform_Render_DICommand_PixelDissolve_vftable;

uint8_t * Scaleform_Render_DICommand_PixelDissolve_ctor(uint8_t *self,uint8_t *a1)
{
    uint32_t v1;
    uint32_t v2;
    uint32_t v3;

    *(uint8_t ***)self = (uint8_t **)(&Scaleform_Render_DICommand_vftable);
    if (*(int64_t **)(a1 + 8) != (int64_t *)0x0) {
        (*(vfunc_t *)(*(vfunc_t **)(**(int64_t **)(a1 + 8) + 8)))(*(int64_t **)(a1 + 8));
    }
    *(uint64_t *)(self + 8) = *(uint64_t *)(a1 + 8);
    *(uint8_t ***)self = (uint8_t **)(&Scaleform_Render_DICommand_PixelDissolve_vftable);
    if (*(int64_t **)(a1 + 0x10) != (int64_t *)0x0) {
        (*(vfunc_t *)(*(vfunc_t **)(**(int64_t **)(a1 + 0x10) + 8)))(*(int64_t **)(a1 + 0x10));
    }
    *(uint64_t *)(self + 0x10) = *(uint64_t *)(a1 + 0x10);
    v2 = *(uint32_t *)(a1 + 0x24);
    v1 = *(uint32_t *)(a1 + 0x1c);
    v3 = *(uint32_t *)(a1 + 0x20);
    *(uint32_t *)(self + 0x18) = *(uint32_t *)(a1 + 0x18);
    *(uint32_t *)(self + 0x1c) = v1;
    *(uint32_t *)(self + 0x20) = v3;
    *(uint32_t *)(self + 0x24) = v2;
    v1 = *(uint32_t *)(a1 + 0x2c);
    *(uint32_t *)(self + 0x28) = *(uint32_t *)(a1 + 0x28);
    *(uint32_t *)(self + 0x2c) = v1;
    *(uint32_t *)(self + 0x30) = *(uint32_t *)(a1 + 0x30);
    *(uint32_t *)(self + 0x34) = *(uint32_t *)(a1 + 0x34);
    *(uint32_t *)(self + 0x38) = *(uint32_t *)(a1 + 0x38);
    *(uint64_t *)(self + 0x40) = *(uint64_t *)(a1 + 0x40);
    return self;
}
}   // namespace ns_Scaleform_Render_DICommand_PixelDissolve_ctor_DICommand_PixelDissolve

// @f4 0x1422d53f0
namespace ns_Scaleform_Render_DICommand_Scroll_ctor_DICommand_Scroll {
struct DICommand_Scroll;
struct Object2;

struct DICommand_Scroll
{
    void* m0; // +0x0
    uint8_t pad8[0x28];
    int m30; // +0x30
    int m34; // +0x34
};

struct Object2
{
    uint8_t pad0[0x30];
    int m30; // +0x30
    int m34; // +0x34
};

extern unsigned char Scaleform_Render_DICommand_Scroll_vftable[];
void Scaleform_Render_DICommand_SourceRect_ctor_DICommand_SourceRect(void*, void*);

void* Scaleform_Render_DICommand_Scroll_ctor(DICommand_Scroll* apArg1, Object2* apArg2)
{
    Scaleform_Render_DICommand_SourceRect_ctor_DICommand_SourceRect(apArg1, apArg2);
    apArg1->m0 = Scaleform_Render_DICommand_Scroll_vftable;
    apArg1->m30 = apArg2->m30;
    apArg1->m34 = apArg2->m34;
    return apArg1;
}
}   // namespace ns_Scaleform_Render_DICommand_Scroll_ctor_DICommand_Scroll

// @f4 0x1422d54e0
namespace ns_Scaleform_Render_DICommand_SetPixel32_ctor_DICommand_SetPixel32 {
struct DICommand_SetPixel32;
struct Object2;
struct RefCountVImpl;

struct DICommand_SetPixel32
{
    void* m0; // +0x0
    void* pImage; // +0x8
    int X; // +0x10
    int Y; // +0x14
    int Fill; // +0x18
    unsigned char OverwriteAlpha; // +0x1c
    unsigned char m1d; // +0x1d
};

struct Object2
{
    uint8_t pad0[0x8];
    RefCountVImpl* m8; // +0x8
    int m10; // +0x10
    int m14; // +0x14
    int m18; // +0x18
    unsigned char m1c; // +0x1c
    unsigned char m1d; // +0x1d
};

struct RefCountVImpl
{
    virtual void vf0();
    virtual void AddRef(Object2*);
};

extern unsigned char Scaleform_Render_DICommand_vftable[];
extern unsigned char Scaleform_Render_DICommand_SetPixel32_vftable[];

void* Scaleform_Render_DICommand_SetPixel32_ctor_DICommand_SetPixel32(DICommand_SetPixel32* apArg1, Object2* apArg2)
{
    apArg1->m0 = Scaleform_Render_DICommand_vftable;
    if (apArg2->m8 != 0)
    {
        apArg2->m8->AddRef(apArg2);
    }
    apArg1->pImage = apArg2->m8;
    apArg1->m0 = Scaleform_Render_DICommand_SetPixel32_vftable;
    apArg1->X = apArg2->m10;
    apArg1->Y = apArg2->m14;
    apArg1->Fill = apArg2->m18;
    apArg1->OverwriteAlpha = apArg2->m1c;
    apArg1->m1d = apArg2->m1d;
    return apArg1;
}
}   // namespace ns_Scaleform_Render_DICommand_SetPixel32_ctor_DICommand_SetPixel32

// @f4 0x1422d5550  Scaleform/render/Render_DrawableImage_Queue.h:1000
namespace ns_Scaleform_Render_DICommand_SetPixel32_ctor_DrawableImage {
struct DICommand_SetPixel32;
struct DrawableImage;
struct Object3;

struct DICommand_SetPixel32
{
    void* m0; // +0x0
    void* pImage; // +0x8
    int m10; // +0x10
    int m14; // +0x14
    int m18; // +0x18
    unsigned char m1c; // +0x1c
};

struct DrawableImage
{
    virtual void vf0();
    virtual void AddRef(DrawableImage*, int, int);
};

struct Object3
{
    int m0; // +0x0
};

extern unsigned char Scaleform_Render_DICommand_vftable[];
extern unsigned char Scaleform_Render_DICommand_SetPixel32_vftable[];

void* Scaleform_Render_DICommand_SetPixel32_ctor_DrawableImage(DICommand_SetPixel32* apArg1, DrawableImage* image, unsigned long x, unsigned long y, Object3* fill, bool alpha)
{
    apArg1->m0 = Scaleform_Render_DICommand_vftable;
    if (image != 0)
    {
        image->AddRef(image, x, y);
    }
    (&apArg1->pImage)[0] = image;
    apArg1->m10 = x;
    apArg1->m14 = y;
    apArg1->m0 = Scaleform_Render_DICommand_SetPixel32_vftable;
    (&apArg1->m18)[0] = fill->m0;
    apArg1->m1c = alpha;
    return apArg1;
}
}   // namespace ns_Scaleform_Render_DICommand_SetPixel32_ctor_DrawableImage

// @f4 0x1422d55d0
namespace ns_Scaleform_Render_DICommand_SetPixels_ctor_DICommand_SetPixels {
typedef uint64_t vfunc_t(...);

extern uint8_t Scaleform_Render_DICommand_vftable;
extern uint8_t Scaleform_Render_DICommand_SetPixels_vftable;

uint8_t * Scaleform_Render_DICommand_SetPixels_ctor_DICommand_SetPixels(uint8_t *self,uint8_t *a1)
{
    uint32_t v1;
    uint32_t v2;
    uint32_t v3;

    *(uint8_t ***)self = (uint8_t **)(&Scaleform_Render_DICommand_vftable);
    if (*(int64_t **)(a1 + 8) != (int64_t *)0x0) {
        (*(vfunc_t *)(*(vfunc_t **)(**(int64_t **)(a1 + 8) + 8)))(*(int64_t **)(a1 + 8));
    }
    *(uint64_t *)(self + 8) = *(uint64_t *)(a1 + 8);
    *(uint8_t ***)self = (uint8_t **)(&Scaleform_Render_DICommand_SetPixels_vftable);
    v1 = *(uint32_t *)(a1 + 0x1c);
    v2 = *(uint32_t *)(a1 + 0x18);
    v3 = *(uint32_t *)(a1 + 0x14);
    *(uint32_t *)(self + 0x10) = *(uint32_t *)(a1 + 0x10);
    *(uint32_t *)(self + 0x14) = v3;
    *(uint32_t *)(self + 0x18) = v2;
    *(uint32_t *)(self + 0x1c) = v1;
    *(uint64_t *)(self + 0x20) = *(uint64_t *)(a1 + 0x20);
    *(uint64_t *)(self + 0x28) = *(uint64_t *)(a1 + 0x28);
    return self;
}
}   // namespace ns_Scaleform_Render_DICommand_SetPixels_ctor_DICommand_SetPixels

// @f4 0x1422d5650  Scaleform/render/Render_DrawableImage_Queue.h:1019
namespace ns_Scaleform_Render_DICommand_SetPixels_ctor_DrawableImage {
typedef void (*Callback1V)(uint64_t);
extern uint8_t Scaleform_Render_DICommand_vftable[];
extern uint8_t Scaleform_Render_DICommand_SetPixels_vftable[];

uint64_t * Scaleform_Render_DICommand_SetPixels_ctor_DrawableImage(uint64_t *self,int64_t *image,uint32_t *destRect,uint64_t provider, uint64_t result)
{
  uint32_t value1;
  uint32_t value2;
  uint32_t value3;

  *self = reinterpret_cast<uint64_t>(Scaleform_Render_DICommand_vftable);
  if (image != (int64_t *)0x0) {
    ((Callback1V)(*(uint64_t *)(*image + 8)))((uint64_t)(image));
  }
  self[1] = (uint64_t)image;
  *self = reinterpret_cast<uint64_t>(Scaleform_Render_DICommand_SetPixels_vftable);
  value1 = destRect[3];
  value2 = destRect[2];
  value3 = destRect[1];
  *(uint32_t *)(self + 2) = *destRect;
  *(uint32_t *)((int64_t)self + 0x14) = value3;
  *(uint32_t *)(self + 3) = value2;
  *(uint32_t *)((int64_t)self + 0x1c) = value1;
  self[5] = result;
  self[4] = provider;
  return self;
}
}   // namespace ns_Scaleform_Render_DICommand_SetPixels_ctor_DrawableImage

// @f4 0x1422d56e0
namespace ns_Scaleform_Render_DICommand_SourceRect_ctor_DICommand_SourceRect {
typedef uint64_t vfunc_t(...);

extern uint8_t Scaleform_Render_DICommand_vftable;
extern uint8_t Scaleform_Render_DICommand_SourceRect_vftable;

uint8_t * Scaleform_Render_DICommand_SourceRect_ctor_DICommand_SourceRect(uint8_t *self,uint8_t *a1)
{
    uint32_t v1;
    uint32_t v2;
    uint32_t v3;

    *(uint8_t ***)self = (uint8_t **)(&Scaleform_Render_DICommand_vftable);
    if (*(int64_t **)(a1 + 8) != (int64_t *)0x0) {
        (*(vfunc_t *)(*(vfunc_t **)(**(int64_t **)(a1 + 8) + 8)))(*(int64_t **)(a1 + 8));
    }
    *(uint64_t *)(self + 8) = *(uint64_t *)(a1 + 8);
    *(uint8_t ***)self = (uint8_t **)(&Scaleform_Render_DICommand_SourceRect_vftable);
    if (*(int64_t **)(a1 + 0x10) != (int64_t *)0x0) {
        (*(vfunc_t *)(*(vfunc_t **)(**(int64_t **)(a1 + 0x10) + 8)))(*(int64_t **)(a1 + 0x10));
    }
    *(uint64_t *)(self + 0x10) = *(uint64_t *)(a1 + 0x10);
    v2 = *(uint32_t *)(a1 + 0x24);
    v1 = *(uint32_t *)(a1 + 0x1c);
    v3 = *(uint32_t *)(a1 + 0x20);
    *(uint32_t *)(self + 0x18) = *(uint32_t *)(a1 + 0x18);
    *(uint32_t *)(self + 0x1c) = v1;
    *(uint32_t *)(self + 0x20) = v3;
    *(uint32_t *)(self + 0x24) = v2;
    v1 = *(uint32_t *)(a1 + 0x2c);
    *(uint32_t *)(self + 0x28) = *(uint32_t *)(a1 + 0x28);
    *(uint32_t *)(self + 0x2c) = v1;
    return self;
}
}   // namespace ns_Scaleform_Render_DICommand_SourceRect_ctor_DICommand_SourceRect

// @f4 0x1422d5770  Scaleform/render/Render_DrawableImage_Queue.h:443
namespace ns_Scaleform_Render_DICommand_SourceRect_ctor_DrawableImage {
namespace Scaleform {
namespace Render {

extern void* Scaleform_Render_DICommand_vftable;
extern void* Scaleform_Render_DICommand_SourceRect_vftable;

class DrawableImage {
public:
    virtual void Release();
    virtual void AddRef();
};

template<class T> class Ptr {
public:
    T* pObject;
    Ptr(T* p) { if (p) p->AddRef(); pObject = p; }
};

template<class T> class Point {
public:
    T x;
    T y;
    Point(T px, T py) : x(px), y(py) {}
};

template<class T> class RectData {
public:
    T Left;
    T Top;
    T Right;
    T Bottom;
    RectData(T l, T t, T r, T b) : Left(l), Top(t), Right(r), Bottom(b) {}
};

template<class T> class Rect : public RectData<T> {
public:
    Rect(T l, T t, T r, T b) : RectData<T>(l, t, r, b) {}
};

class DICommandBase {
public:
    void* vptr;
    DICommandBase() : vptr(&Scaleform_Render_DICommand_vftable) {}
};

class DICommand : public DICommandBase {
public:
    Ptr<DrawableImage> pImage;
    DICommand(DrawableImage* image, void* vt) : pImage(image) { vptr = vt; }
};

class DICommand_SourceRect : public DICommand {
public:
    Ptr<DrawableImage> pSource;
    Rect<long> SourceRect;
    Point<long> DestPoint;
    DICommand_SourceRect(DrawableImage* image, DrawableImage* source, Rect<long> const& sr, Point<long> const& dp);
};

// src: PC_PDB_2019 0x1422d5770
DICommand_SourceRect::DICommand_SourceRect(DrawableImage* image, DrawableImage* source, Rect<long> const& sr, Point<long> const& dp)
    : DICommand(image, &Scaleform_Render_DICommand_SourceRect_vftable), pSource(source),
      SourceRect(sr.Left, sr.Top, sr.Right, sr.Bottom),
      DestPoint(dp.x, dp.y)
{
}

} // namespace Render
} // namespace Scaleform
}   // namespace ns_Scaleform_Render_DICommand_SourceRect_ctor_DrawableImage

// @f4 0x1422d5810
namespace ns_Scaleform_Render_DICommand_Threshold_ctor_DICommand_Threshold {
struct DICommand_Threshold;
struct Object2;

struct DICommand_Threshold
{
    void* m0; // +0x0
    uint8_t pad8[0x28];
    int m30; // +0x30
    int m34; // +0x34
    int m38; // +0x38
    int m3c; // +0x3c
    unsigned char m40; // +0x40
};

struct Object2
{
    uint8_t pad0[0x30];
    int m30; // +0x30
    int m34; // +0x34
    int m38; // +0x38
    int m3c; // +0x3c
    unsigned char m40; // +0x40
};

extern unsigned char Scaleform_Render_DICommand_Threshold_vftable[];
void Scaleform_Render_DICommand_SourceRect_ctor_DICommand_SourceRect(void*, void*);

void* Scaleform_Render_DICommand_Threshold_ctor_DICommand_Threshold(DICommand_Threshold* apArg1, Object2* apArg2)
{
    Scaleform_Render_DICommand_SourceRect_ctor_DICommand_SourceRect(apArg1, apArg2);
    apArg1->m0 = Scaleform_Render_DICommand_Threshold_vftable;
    apArg1->m30 = apArg2->m30;
    apArg1->m34 = apArg2->m34;
    apArg1->m38 = apArg2->m38;
    apArg1->m3c = apArg2->m3c;
    apArg1->m40 = apArg2->m40;
    return apArg1;
}
}   // namespace ns_Scaleform_Render_DICommand_Threshold_ctor_DICommand_Threshold

// @f4 0x1422d5860  Scaleform/render/Render_DrawableImage_Queue.h:1069
namespace ns_Scaleform_Render_DICommand_Threshold_ctor_DrawableImage {
struct DICommand_Threshold;

struct DICommand_Threshold
{
    void* m0; // +0x0
    uint8_t pad8[0x28];
    int m30; // +0x30
    int m34; // +0x34
    int m38; // +0x38
    int m3c; // +0x3c
    unsigned char m40; // +0x40
};

extern unsigned char Scaleform_Render_DICommand_Threshold_vftable[];
void Scaleform_Render_DICommand_SourceRect_ctor_DrawableImage(void*, void*, void*, void*, void*);

void* Scaleform_Render_DICommand_Threshold_ctor_DrawableImage(DICommand_Threshold* apArg1, void* image, void* source, void* sr, void* dp, int op, unsigned int th, unsigned int col, unsigned int mask, bool copySource)
{
    Scaleform_Render_DICommand_SourceRect_ctor_DrawableImage(apArg1, image, source, sr, dp);
    apArg1->m0 = Scaleform_Render_DICommand_Threshold_vftable;
    apArg1->m30 = op;
    apArg1->m34 = th;
    apArg1->m38 = col;
    apArg1->m3c = mask;
    apArg1->m40 = copySource;
    return apArg1;
}
}   // namespace ns_Scaleform_Render_DICommand_Threshold_ctor_DrawableImage

// @f4 0x1422d5bc0  Scaleform/render/Render_DrawableImage.cpp:37
namespace ns_Scaleform_Render_DrawableImageContext_ctor {
// src: PC_PDB_2019 0x1422d5bc0 (declaration types; members are read and written at byte offsets)

extern uint64_t Scaleform_Memory_pGlobalHeap;
extern uint8_t Scaleform_RefCountImplCore_vftable[];
extern uint8_t Scaleform_Render_DrawableImageContext_vftable_RefCountBase[];
extern uint8_t Scaleform_Render_DrawableImageContext_vftable_ContextImpl[];
uint8_t* Scaleform_Lock_ctor(uint8_t*, uint32_t);
uint8_t* Scaleform_Render_ContextImpl_Context_ctor(uint8_t*, uint8_t*);
uint8_t* Scaleform_Render_DICommandQueue_ctor(uint8_t*, uint8_t*);
void Scaleform_RefCountImpl_Release(uint8_t*);
void Scaleform_Render_ContextImpl_Context_AddCaptureNotify(uint8_t*, uint8_t*);

struct Vol_148_uint64_t
{
    uint8_t pad0[0x148];
    uint64_t volatile f;
};

struct Vol_8_uint32_t
{
    uint8_t pad0[0x8];
    uint32_t volatile f;
};

uint64_t Scaleform_Render_DrawableImageContext_ctor(uint8_t* self, uint64_t controlContext, uint64_t commandQueue, uint64_t i)
{
    uint32_t h8;
    uint8_t* v0;
    uint8_t* v1;
    uint8_t* v2;
    uint8_t* v3;
    uint64_t t0;
    uint64_t t1;
    uint64_t r2;
    uint8_t* t3;
    uint8_t* r4;
    uint64_t t5;
    uint64_t t6;
    uint64_t r7;
    uint8_t* t8;
    uint8_t* r9;
    *(uint64_t*)(self) = (uint64_t)Scaleform_RefCountImplCore_vftable;
    ((Vol_8_uint32_t*)(self))->f = 1;
    *(uint64_t*)(self + 0x28) = (uint64_t)0;
    ((Vol_148_uint64_t*)(self))->f = controlContext;
    *(uint64_t*)(self + 0x30) = (uint64_t)0;
    *(uint64_t*)(self) = (uint64_t)Scaleform_Render_DrawableImageContext_vftable_RefCountBase;
    *(uint64_t*)(self + 0x150) = commandQueue;
    *(uint64_t*)(self + 0x10) = (uint64_t)Scaleform_Render_DrawableImageContext_vftable_ContextImpl;
    Scaleform_Lock_ctor((self + 0x158), 0);
    *(uint64_t*)(self + 0x180) = (uint64_t)0;
    *(uint64_t*)(self + 0x188) = (uint64_t)0;
    *(uint64_t*)(self + 0x190) = (uint64_t)0;
    *(uint64_t*)(self + 0x198) = (uint64_t)0;
    *(uint64_t*)(self + 0x1a0) = *(uint64_t*)((uint8_t*)(uint8_t*)i);
    *(uint64_t*)(self + 0x1a8) = *(uint64_t*)((uint8_t*)(uint8_t*)i + 0x8);
    *(uint64_t*)(self + 0x1b0) = *(uint64_t*)((uint8_t*)(uint8_t*)i + 0x10);
    *(uint64_t*)(self + 0x1b8) = *(uint64_t*)((uint8_t*)(uint8_t*)i + 0x18);
    if (((uint64_t)(self + 0x38) != (uint64_t)0)) {
        t0 = Scaleform_Memory_pGlobalHeap;
        t1 = *(uint64_t*)((uint8_t*)(uint8_t*)t0);
        r2 = ((uint64_t (*)(uint64_t, uint8_t*))*(uint8_t**)((uint8_t*)(uint8_t*)t1 + 0x78))(t0, self);
        t3 = *(uint8_t**)((uint8_t*)(uint8_t*)t1 + 0x78);
        r4 = Scaleform_Render_ContextImpl_Context_ctor((self + 0x38), (uint8_t*)r2);
        v0 = (self + 0x38);
        v1 = r4;
    } else {
        v0 = 0;
        v1 = 0;
    }
    *(uint64_t*)(self + 0x30) = (uint64_t)v1;
    t5 = Scaleform_Memory_pGlobalHeap;
    h8 = 2;
    t6 = *(uint64_t*)((uint8_t*)(uint8_t*)t5);
    r7 = ((uint64_t (*)(uint64_t, uint8_t*, uint32_t, uint8_t*))*(uint8_t**)((uint8_t*)(uint8_t*)t6 + 0x70))(t5, self, 0xf0, (uint8_t*)&h8);
    t8 = *(uint8_t**)((uint8_t*)(uint8_t*)t6 + 0x70);
    if ((r7 != (uint64_t)0)) {
        r9 = Scaleform_Render_DICommandQueue_ctor((uint8_t*)r7, self);
        v2 = r9;
        v3 = r9;
    } else {
        v2 = 0;
        v3 = 0;
    }
    if ((*(uint64_t*)(self + 0x198) != (uint64_t)0)) {
        Scaleform_RefCountImpl_Release((uint8_t*)*(uint64_t*)(self + 0x198));
    }
    *(uint64_t*)(self + 0x198) = (uint64_t)v2;
    if ((((uint64_t*)(self + 0x148))[0] != (uint64_t)0)) {
        Scaleform_Render_ContextImpl_Context_AddCaptureNotify((uint8_t*)*(uint64_t*)(self + 0x148), (self + 0x10));
    }
    return (uint64_t)self;
}
}   // namespace ns_Scaleform_Render_DrawableImageContext_ctor

// @f4 0x1422d62d0
namespace ns_Scaleform_Render_DICommand_ApplyFilter_dtor {
extern uint8_t Scaleform_Render_DICommand_vftable;

struct DrawableImage {
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
};

void Scaleform_RefCountImpl_Release(void* item);

struct DICommand_ApplyFilter {
    void* vtable;
    DrawableImage* pImage;
    DrawableImage* pSource;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t DestPoint;
    void* pFilter;
};

void Scaleform_Render_DICommand_ApplyFilter_dtor(DICommand_ApplyFilter* self)
{
    if (self->pFilter)
        Scaleform_RefCountImpl_Release(self->pFilter);

    if (self->pSource)
        self->pSource->unk10();

    void** slot = &self->vtable;
    *slot++ = &Scaleform_Render_DICommand_vftable;
    DrawableImage* item = (DrawableImage*)*slot;
    if (item)
        item->unk10();
}
}   // namespace ns_Scaleform_Render_DICommand_ApplyFilter_dtor

// @f4 0x1422d6380
namespace ns_Scaleform_Render_DICommand_Compare_dtor {
struct DrawableImage
{
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
};

struct DICommand_Compare
{
    void* vtable;
    DrawableImage* field08;
    DrawableImage* field10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    DrawableImage* field30;
};

extern uint8_t Scaleform_Render_DICommand_vftable;

void Scaleform_Render_DICommand_Compare_dtor(DICommand_Compare* object)
{
    if (object->field30)
        object->field30->unk10();
    if (object->field10)
        object->field10->unk10();
    void** slot = &object->vtable;
    *slot = &Scaleform_Render_DICommand_vftable;
    DrawableImage* child = object->field08;
    if (child)
        child->unk10();
}
}   // namespace ns_Scaleform_Render_DICommand_Compare_dtor

// @f4 0x1422d6410
namespace ns_Scaleform_Render_DICommand_CopyPixels_dtor {
struct DrawableImage
{
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
};

struct DICommand_CopyPixels
{
    void* vtable;
    DrawableImage* field08;
    DrawableImage* field10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    DrawableImage* field30;
};

extern uint8_t Scaleform_Render_DICommand_vftable;

void Scaleform_Render_DICommand_CopyPixels_dtor(DICommand_CopyPixels* object)
{
    if (object->field30)
        object->field30->unk10();
    if (object->field10)
        object->field10->unk10();
    void** slot = &object->vtable;
    *slot = &Scaleform_Render_DICommand_vftable;
    DrawableImage* child = object->field08;
    if (child)
        child->unk10();
}
}   // namespace ns_Scaleform_Render_DICommand_CopyPixels_dtor

// @f4 0x1422d6600  Scaleform/render/Render_DrawableImage_Queue.h:899
namespace ns_Scaleform_Render_DICommand_PaletteMap_dtor {
// src: PC_PDB_2019 0x1422d6600

namespace Scaleform {

class MemoryHeap {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void Free(void* p);
};

}

extern "C" Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;
extern "C" char Scaleform_Render_DICommand_PaletteMap_vftable[];
extern "C" char Scaleform_Render_DICommand_vftable[];

namespace Scaleform {
namespace Render {

class RefCountImpl {
public:
    virtual void dtor();
    virtual void AddRef();
    virtual void Release();
};

struct Ptr {
    RefCountImpl* pObject;
    void Release() {
        if (pObject) {
            pObject->Release();
        }
    }
};

struct DICommand {
    void* vptr;                 // +0x00
    Ptr pImage;                 // +0x08
    Ptr pSource;                // +0x10
    int rect[4];                // +0x18
    int pt[2];                  // +0x28
    unsigned long* Channels;    // +0x30
    unsigned int ChannelMask;   // +0x38
};

struct DICommand_PaletteMap {
    void* vptr;                 // +0x00
    Ptr pImage;                 // +0x08
    Ptr pSource;                // +0x10
    int rect[4];                // +0x18
    int pt[2];                  // +0x28
    unsigned long* Channels;    // +0x30
    unsigned int ChannelMask;   // +0x38

    ~DICommand_PaletteMap();
};

}
}

// src: PC_PDB_2019 0x1422d6600
Scaleform::Render::DICommand_PaletteMap::~DICommand_PaletteMap() {
    unsigned long* ch = Channels;
    vptr = Scaleform_Render_DICommand_PaletteMap_vftable;
    if (ch) {
        Scaleform_Memory_pGlobalHeap->Free(ch);
    }
    Channels = 0;
    pSource.Release();
    vptr = Scaleform_Render_DICommand_vftable;
    pImage.Release();
}
}   // namespace ns_Scaleform_Render_DICommand_PaletteMap_dtor

// @f4 0x1422d69c0  Scaleform/render/Render_DrawableImage.cpp:45
namespace ns_Scaleform_Render_DrawableImageContext_dtor {
struct DrawableImageContext;
struct MemoryHeap;

struct DrawableImageContext
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    void* m10; // +0x10
    uint8_t pad18[0x18];
    void* RContext; // +0x30
    uint8_t pad38[0x110];
    void* pControlContext; // +0x148
    uint8_t pad150[0x8];
    unsigned char m158; // +0x158
    uint8_t pad159[0x27];
    void* TreeRootKillList_Data_Data; // +0x180
    uint8_t pad188[0x10];
    void* Queue; // +0x198
};

struct MemoryHeap
{
    virtual void vf0();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void vf9();
    virtual void vf10();
    virtual void Realloc();
    virtual void Free(void*);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
extern unsigned char Scaleform_Render_DrawableImageContext_vftable_RefCountBase[];
extern unsigned char Scaleform_Render_DrawableImageContext_vftable_ContextImpl[];
void Scaleform_RefCountImplCore_dtor(DrawableImageContext*);
void Scaleform_RefCountImpl_Release(void*);
void Scaleform_Lock_dtor(void*);
void Scaleform_Render_ContextImpl_Context_dtor(void*);
void Scaleform_Render_ContextImpl_ContextCaptureNotify_dtor(void*);
void Scaleform_Render_ContextImpl_Context_RemoveCaptureNotify(void*, void*);
void Scaleform_Render_DrawableImageContext_processTreeRootKillList(DrawableImageContext*);

void Scaleform_Render_DrawableImageContext_dtor(DrawableImageContext* apArg1)
{
    apArg1->m0 = Scaleform_Render_DrawableImageContext_vftable_RefCountBase;
    apArg1->m10 = Scaleform_Render_DrawableImageContext_vftable_ContextImpl;
    if (apArg1->RContext != 0)
    {
        Scaleform_Render_DrawableImageContext_processTreeRootKillList(apArg1);
        Scaleform_Render_ContextImpl_Context_dtor(apArg1->RContext);
        apArg1->RContext = 0;
    }
    if (apArg1->pControlContext != 0)
    {
        Scaleform_Render_ContextImpl_Context_RemoveCaptureNotify(apArg1->pControlContext, &apArg1->m10);
    }
    if (apArg1->Queue != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->Queue);
    }
    Scaleform_Memory_pGlobalHeap->Free(apArg1->TreeRootKillList_Data_Data);
    Scaleform_Lock_dtor(&apArg1->m158);
    Scaleform_Render_ContextImpl_ContextCaptureNotify_dtor(&apArg1->m10);
    Scaleform_RefCountImplCore_dtor(apArg1);
}
}   // namespace ns_Scaleform_Render_DrawableImageContext_dtor

// @f4 0x1422d6a80  Scaleform/kernel/SF_RefCount.h:462
namespace ns_Scaleform_Ptr_Scaleform_Render_DICommandQueue_operator_assign_Render_DrawableImage {
// src: PC_PDB_2019 0x1422d6a80
namespace Scaleform
{
	namespace Render
	{
		class DICommandQueue;
	}
	void Scaleform_RefCountImpl_Release(void* apObject);

	template <typename T>
	class Ptr
	{
	public:
		T* m_p;

		const Ptr& operator=(T& arObject);
	};

	template <typename T>
	const Ptr<T>& Ptr<T>::operator=(T& arObject)
	{
		if (m_p != 0)
			Scaleform_RefCountImpl_Release(m_p);
		m_p = &arObject;
		return *this;
	}

	template class Ptr<Render::DICommandQueue>;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_Render_DICommandQueue_operator_assign_Render_DrawableImage

// @f4 0x1422d6ac0  Scaleform/kernel/SF_RefCount.h:447
namespace ns_Scaleform_Ptr_Scaleform_Render_DICommandQueue_operator_assign_Render_DrawableImage_2 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
};

struct Object2
{
    void* m0; // +0x0
};

void Scaleform_RefCountImpl_AddRef(void*, Object*);
void Scaleform_RefCountImpl_Release(void*);

void* Scaleform_Ptr_Scaleform_Render_DICommandQueue_operator_assign(Object2* apArg1, Object* src)
{
    if (src->m0 != 0)
    {
        Scaleform_RefCountImpl_AddRef(src->m0, src);
    }
    if (apArg1->m0 != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->m0);
    }
    apArg1->m0 = src->m0;
    return apArg1;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_Render_DICommandQueue_operator_assign_Render_DrawableImage_2

// @f4 0x1422d6b00  Scaleform/kernel/SF_RefCount.h:447
namespace ns_Scaleform_Ptr_Scaleform_Render_DrawableImage_operator_assign {
struct Object;
struct RefCountVImpl;
struct Object3;
struct DrawableImage;

struct Object
{
    RefCountVImpl* m0; // +0x0
};

struct RefCountVImpl
{
    virtual void vf0();
    virtual void AddRef(Object*);
};

struct Object3
{
    DrawableImage* m0; // +0x0
};

struct DrawableImage
{
    virtual void vf0();
    virtual void AddRef();
    virtual void Release();
};


void* Scaleform_Ptr_Scaleform_Render_DrawableImage_operator_assign(Object3* apArg1, Object* src)
{
    if (src->m0 != 0)
    {
        src->m0->AddRef(src);
    }
    if (apArg1->m0 != 0)
    {
        apArg1->m0->Release();
    }
    apArg1->m0 = (DrawableImage*)src->m0;
    return apArg1;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_Render_DrawableImage_operator_assign

// @f4 0x1422d6b40  Scaleform/kernel/SF_RefCount.h:455
namespace ns_Scaleform_Ptr_Scaleform_Render_DrawableImage_operator_assign_2 {
struct DrawableImage
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
};

struct ObjectSlot
{
    DrawableImage* object;
};

ObjectSlot* Scaleform_Ptr_Scaleform_Render_DrawableImage_operator_assign_2(ObjectSlot* slot, DrawableImage* psrc)
{
    if (psrc)
        psrc->unknown008();
    DrawableImage* previous = slot->object;
    if (previous)
        previous->unknown010();
    slot->object = psrc;
    return slot;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_Render_DrawableImage_operator_assign_2

// @f4 0x1422d6b80  Scaleform/kernel/SF_RefCount.h:455
namespace ns_Scaleform_Ptr_Scaleform_Render_DrawableImageContext_operator_assign {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void Scaleform_RefCountImpl_AddRef(void*, void*);
void Scaleform_RefCountImpl_Release(void*);

void* Scaleform_Ptr_Scaleform_Render_DrawableImageContext_operator_assign(Object* apArg1, void* psrc)
{
    if (psrc != 0)
    {
        Scaleform_RefCountImpl_AddRef(psrc, psrc);
    }
    if (apArg1->m0 != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->m0);
    }
    apArg1->m0 = psrc;
    return apArg1;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_Render_DrawableImageContext_operator_assign

// @f4 0x1422d6cb0
namespace ns_Scaleform_Render_DICommandImpl_scalar_deleting_dtor_DICommand_Clear {
struct Object;
struct DrawableImage;

struct Object
{
    void* m0; // +0x0
    DrawableImage* m8; // +0x8
};

struct DrawableImage
{
    virtual void vf0();
    virtual void AddRef();
    virtual void Release(int);
};

extern unsigned char Scaleform_Render_DICommand_vftable[];
void operator_delete_BGSAIWorldLocation(void*);

void* Scaleform_Render_DICommandImpl_scalar_deleting_dtor_DICommand_Clear(Object* apArg1, int apArg2)
{
    apArg1->m0 = Scaleform_Render_DICommand_vftable;
    if (apArg1->m8 != 0)
    {
        apArg1->m8->Release(apArg2);
    }
    if ((apArg2 & 1) != 0)
    {
        operator_delete_BGSAIWorldLocation(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_Render_DICommandImpl_scalar_deleting_dtor_DICommand_Clear

// @f4 0x1422d6d00
namespace ns_Scaleform_Render_DICommandImpl_scalar_deleting_dtor_DICommand_CreateTexture {
struct Object;
struct DrawableImage;

struct Object
{
    void* m0; // +0x0
    DrawableImage* m8; // +0x8
};

struct DrawableImage
{
    virtual void vf0();
    virtual void AddRef();
    virtual void Release(int);
};

extern unsigned char Scaleform_Render_DICommand_vftable[];
void operator_delete_BGSAIWorldLocation(void*);

void* Scaleform_Render_DICommandImpl_scalar_deleting_dtor_DICommand_CreateTexture(Object* apArg1, int apArg2)
{
    apArg1->m0 = Scaleform_Render_DICommand_vftable;
    if (apArg1->m8 != 0)
    {
        apArg1->m8->Release(apArg2);
    }
    if ((apArg2 & 1) != 0)
    {
        operator_delete_BGSAIWorldLocation(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_Render_DICommandImpl_scalar_deleting_dtor_DICommand_CreateTexture

// @f4 0x1422d6d50
namespace ns_Scaleform_Render_DICommandImpl_scalar_deleting_dtor_DICommand_Draw {
struct Object;
struct DrawableImage;

struct Object
{
    void* m0; // +0x0
    DrawableImage* m8; // +0x8
};

struct DrawableImage
{
    virtual void vf0();
    virtual void AddRef();
    virtual void Release(int);
};

extern unsigned char Scaleform_Render_DICommand_vftable[];
void operator_delete_BGSAIWorldLocation(void*);

void* Scaleform_Render_DICommandImpl_scalar_deleting_dtor_DICommand_Draw(Object* apArg1, int apArg2)
{
    apArg1->m0 = Scaleform_Render_DICommand_vftable;
    if (apArg1->m8 != 0)
    {
        apArg1->m8->Release(apArg2);
    }
    if ((apArg2 & 1) != 0)
    {
        operator_delete_BGSAIWorldLocation(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_Render_DICommandImpl_scalar_deleting_dtor_DICommand_Draw

// @f4 0x1422d6da0
namespace ns_Scaleform_Render_DICommandImpl_scalar_deleting_dtor_DICommand_FillRect {
struct Object;
struct DrawableImage;

struct Object
{
    void* m0; // +0x0
    DrawableImage* m8; // +0x8
};

struct DrawableImage
{
    virtual void vf0();
    virtual void AddRef();
    virtual void Release(int);
};

extern unsigned char Scaleform_Render_DICommand_vftable[];
void operator_delete_BGSAIWorldLocation(void*);

void* Scaleform_Render_DICommandImpl_scalar_deleting_dtor_DICommand_FillRect(Object* apArg1, int apArg2)
{
    apArg1->m0 = Scaleform_Render_DICommand_vftable;
    if (apArg1->m8 != 0)
    {
        apArg1->m8->Release(apArg2);
    }
    if ((apArg2 & 1) != 0)
    {
        operator_delete_BGSAIWorldLocation(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_Render_DICommandImpl_scalar_deleting_dtor_DICommand_FillRect

// @f4 0x1422d6df0
namespace ns_Scaleform_Render_DICommandImpl_scalar_deleting_dtor_DICommand_FloodFill {
struct Object;
struct DrawableImage;

struct Object
{
    void* m0; // +0x0
    DrawableImage* m8; // +0x8
};

struct DrawableImage
{
    virtual void vf0();
    virtual void AddRef();
    virtual void Release(int);
};

extern unsigned char Scaleform_Render_DICommand_vftable[];
void operator_delete_BGSAIWorldLocation(void*);

void* Scaleform_Render_DICommandImpl_scalar_deleting_dtor_DICommand_FloodFill(Object* apArg1, int apArg2)
{
    apArg1->m0 = Scaleform_Render_DICommand_vftable;
    if (apArg1->m8 != 0)
    {
        apArg1->m8->Release(apArg2);
    }
    if ((apArg2 & 1) != 0)
    {
        operator_delete_BGSAIWorldLocation(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_Render_DICommandImpl_scalar_deleting_dtor_DICommand_FloodFill

// @f4 0x1422d6e40
namespace ns_Scaleform_Render_DICommandImpl_scalar_deleting_dtor_DICommand_GetColorBoundsRect {
struct Object;
struct DrawableImage;

struct Object
{
    void* m0; // +0x0
    DrawableImage* m8; // +0x8
};

struct DrawableImage
{
    virtual void vf0();
    virtual void AddRef();
    virtual void Release(int);
};

extern unsigned char Scaleform_Render_DICommand_vftable[];
void operator_delete_BGSAIWorldLocation(void*);

void* Scaleform_Render_DICommandImpl_scalar_deleting_dtor_DICommand_GetColorBoundsRect(Object* apArg1, int apArg2)
{
    apArg1->m0 = Scaleform_Render_DICommand_vftable;
    if (apArg1->m8 != 0)
    {
        apArg1->m8->Release(apArg2);
    }
    if ((apArg2 & 1) != 0)
    {
        operator_delete_BGSAIWorldLocation(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_Render_DICommandImpl_scalar_deleting_dtor_DICommand_GetColorBoundsRect

// @f4 0x1422d6e90
namespace ns_Scaleform_Render_DICommandImpl_scalar_deleting_dtor_DICommand_GetPixel32 {
struct Object;
struct DrawableImage;

struct Object
{
    void* m0; // +0x0
    DrawableImage* m8; // +0x8
};

struct DrawableImage
{
    virtual void vf0();
    virtual void AddRef();
    virtual void Release(int);
};

extern unsigned char Scaleform_Render_DICommand_vftable[];
void operator_delete_BGSAIWorldLocation(void*);

void* Scaleform_Render_DICommandImpl_scalar_deleting_dtor_DICommand_GetPixel32(Object* apArg1, int apArg2)
{
    apArg1->m0 = Scaleform_Render_DICommand_vftable;
    if (apArg1->m8 != 0)
    {
        apArg1->m8->Release(apArg2);
    }
    if ((apArg2 & 1) != 0)
    {
        operator_delete_BGSAIWorldLocation(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_Render_DICommandImpl_scalar_deleting_dtor_DICommand_GetPixel32

// @f4 0x1422d6ee0
namespace ns_Scaleform_Render_DICommandImpl_scalar_deleting_dtor_DICommand_GetPixels {
struct Object;
struct DrawableImage;

struct Object
{
    void* m0; // +0x0
    DrawableImage* m8; // +0x8
};

struct DrawableImage
{
    virtual void vf0();
    virtual void AddRef();
    virtual void vf2(int);
};

extern unsigned char Scaleform_Render_DICommand_vftable[];
void operator_delete_BGSAIWorldLocation(void*);

void* Scaleform_Render_DICommandImpl_scalar_deleting_dtor_DICommand_GetPixels(Object* apArg1, int apArg2)
{
    apArg1->m0 = Scaleform_Render_DICommand_vftable;
    if (apArg1->m8 != 0)
    {
        apArg1->m8->vf2(apArg2);
    }
    if ((apArg2 & 1) != 0)
    {
        operator_delete_BGSAIWorldLocation(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_Render_DICommandImpl_scalar_deleting_dtor_DICommand_GetPixels

// @f4 0x1422d6f30
namespace ns_Scaleform_Render_DICommandImpl_scalar_deleting_dtor_DICommand_Histogram {
struct Object;
struct DrawableImage;

struct Object
{
    void* m0; // +0x0
    DrawableImage* m8; // +0x8
};

struct DrawableImage
{
    virtual void vf0();
    virtual void AddRef();
    virtual void Release(int);
};

extern unsigned char Scaleform_Render_DICommand_vftable[];
void operator_delete_BGSAIWorldLocation(void*);

void* Scaleform_Render_DICommandImpl_scalar_deleting_dtor_DICommand_Histogram(Object* apArg1, int apArg2)
{
    apArg1->m0 = Scaleform_Render_DICommand_vftable;
    if (apArg1->m8 != 0)
    {
        apArg1->m8->Release(apArg2);
    }
    if ((apArg2 & 1) != 0)
    {
        operator_delete_BGSAIWorldLocation(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_Render_DICommandImpl_scalar_deleting_dtor_DICommand_Histogram

// @f4 0x1422d6f80
namespace ns_Scaleform_Render_DICommandImpl_scalar_deleting_dtor_DICommand_HitTest {
struct Object;
struct DrawableImage;

struct Object
{
    void* m0; // +0x0
    DrawableImage* m8; // +0x8
};

struct DrawableImage
{
    virtual void vf0();
    virtual void AddRef();
    virtual void Release(int);
};

extern unsigned char Scaleform_Render_DICommand_vftable[];
void operator_delete_BGSAIWorldLocation(void*);

void* Scaleform_Render_DICommandImpl_scalar_deleting_dtor_DICommand_HitTest(Object* apArg1, int apArg2)
{
    apArg1->m0 = Scaleform_Render_DICommand_vftable;
    if (apArg1->m8 != 0)
    {
        apArg1->m8->Release(apArg2);
    }
    if ((apArg2 & 1) != 0)
    {
        operator_delete_BGSAIWorldLocation(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_Render_DICommandImpl_scalar_deleting_dtor_DICommand_HitTest

// @f4 0x1422d6fd0
namespace ns_Scaleform_Render_DICommandImpl_scalar_deleting_dtor_DICommand_Noise {
struct Object;
struct DrawableImage;

struct Object
{
    void* m0; // +0x0
    DrawableImage* m8; // +0x8
};

struct DrawableImage
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2(int);
};

extern unsigned char Scaleform_Render_DICommand_vftable[];
void operator_delete_BGSAIWorldLocation(void*);

void* Scaleform_Render_DICommandImpl_scalar_deleting_dtor_DICommand_Noise(Object* apArg1, int apArg2)
{
    apArg1->m0 = Scaleform_Render_DICommand_vftable;
    if (apArg1->m8 != 0)
    {
        apArg1->m8->vf2(apArg2);
    }
    if ((apArg2 & 1) != 0)
    {
        operator_delete_BGSAIWorldLocation(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_Render_DICommandImpl_scalar_deleting_dtor_DICommand_Noise

// @f4 0x1422d7020
namespace ns_Scaleform_Render_DICommandImpl_scalar_deleting_dtor_DICommand_PerlinNoise {
struct Object;
struct DrawableImage;

struct Object
{
    void* m0; // +0x0
    DrawableImage* m8; // +0x8
};

struct DrawableImage
{
    virtual void vf0();
    virtual void AddRef();
    virtual void Release(int);
};

extern unsigned char Scaleform_Render_DICommand_vftable[];
void operator_delete_BGSAIWorldLocation(void*);

void* Scaleform_Render_DICommandImpl_scalar_deleting_dtor_DICommand_PerlinNoise(Object* apArg1, int apArg2)
{
    apArg1->m0 = Scaleform_Render_DICommand_vftable;
    if (apArg1->m8 != 0)
    {
        apArg1->m8->Release(apArg2);
    }
    if ((apArg2 & 1) != 0)
    {
        operator_delete_BGSAIWorldLocation(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_Render_DICommandImpl_scalar_deleting_dtor_DICommand_PerlinNoise

// @f4 0x1422d7070
namespace ns_Scaleform_Render_DICommandImpl_scalar_deleting_dtor_DICommand_PixelDissolve {
struct Object;
struct DrawableImage;

struct Object
{
    void* m0; // +0x0
    DrawableImage* m8; // +0x8
};

struct DrawableImage
{
    virtual void vf0();
    virtual void AddRef();
    virtual void Release(int);
};

extern unsigned char Scaleform_Render_DICommand_vftable[];
void operator_delete_BGSAIWorldLocation(void*);

void* Scaleform_Render_DICommandImpl_scalar_deleting_dtor_DICommand_PixelDissolve(Object* apArg1, int apArg2)
{
    apArg1->m0 = Scaleform_Render_DICommand_vftable;
    if (apArg1->m8 != 0)
    {
        apArg1->m8->Release(apArg2);
    }
    if ((apArg2 & 1) != 0)
    {
        operator_delete_BGSAIWorldLocation(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_Render_DICommandImpl_scalar_deleting_dtor_DICommand_PixelDissolve

// @f4 0x1422d70c0
namespace ns_Scaleform_Render_DICommandImpl_scalar_deleting_dtor_DICommand_SetPixel32 {
struct Object;
struct DrawableImage;

struct Object
{
    void* m0; // +0x0
    DrawableImage* m8; // +0x8
};

struct DrawableImage
{
    virtual void vf0();
    virtual void AddRef();
    virtual void Release(int);
};

extern unsigned char Scaleform_Render_DICommand_vftable[];
void operator_delete_BGSAIWorldLocation(void*);

void* Scaleform_Render_DICommandImpl_scalar_deleting_dtor_DICommand_SetPixel32(Object* apArg1, int apArg2)
{
    apArg1->m0 = Scaleform_Render_DICommand_vftable;
    if (apArg1->m8 != 0)
    {
        apArg1->m8->Release(apArg2);
    }
    if ((apArg2 & 1) != 0)
    {
        operator_delete_BGSAIWorldLocation(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_Render_DICommandImpl_scalar_deleting_dtor_DICommand_SetPixel32

// @f4 0x1422d7110
namespace ns_Scaleform_Render_DICommandImpl_scalar_deleting_dtor_DICommand_SetPixels {
struct Object;
struct DrawableImage;

struct Object
{
    void* m0; // +0x0
    DrawableImage* m8; // +0x8
};

struct DrawableImage
{
    virtual void vf0();
    virtual void AddRef();
    virtual void Release(int);
};

extern unsigned char Scaleform_Render_DICommand_vftable[];
void operator_delete_BGSAIWorldLocation(void*);

void* Scaleform_Render_DICommandImpl_scalar_deleting_dtor_DICommand_SetPixels(Object* apArg1, int apArg2)
{
    apArg1->m0 = Scaleform_Render_DICommand_vftable;
    if (apArg1->m8 != 0)
    {
        apArg1->m8->Release(apArg2);
    }
    if ((apArg2 & 1) != 0)
    {
        operator_delete_BGSAIWorldLocation(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_Render_DICommandImpl_scalar_deleting_dtor_DICommand_SetPixels

// @f4 0x1422d74c0
namespace ns_Scaleform_RefCountBase_scalar_deleting_dtor_DrawableImageContext {
struct MemoryHeap;

struct MemoryHeap
{
    virtual void vf0();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void vf9();
    virtual void vf10();
    virtual void Realloc();
    virtual void Free(void*);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_RefCountImplCore_dtor(void*, int);

void* Scaleform_RefCountBase_scalar_deleting_dtor_DrawableImageContext(void* apArg1, int apArg2)
{
    Scaleform_RefCountImplCore_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->Free(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_RefCountBase_scalar_deleting_dtor_DrawableImageContext

// @f4 0x1422d7500
void operator_delete_BGSAIWorldLocation(void*);
void Scaleform_Render_ContextImpl_Context_dtor(void*, int);

void* Scaleform_Render_ContextImpl_Context_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_Render_ContextImpl_Context_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        operator_delete_BGSAIWorldLocation(apArg1);
    }
    return apArg1;
}

// @f4 0x1422d7530
namespace ns_Scaleform_Render_DICommand_scalar_deleting_dtor {
struct DICommand;
struct DrawableImage;

struct DICommand
{
    void* m0; // +0x0
    DrawableImage* m8; // +0x8
};

struct DrawableImage
{
    virtual void vf0();
    virtual void AddRef();
    virtual void Release(int);
};

extern unsigned char Scaleform_Render_DICommand_vftable[];
void operator_delete_BGSAIWorldLocation(void*);

void* Scaleform_Render_DICommand_scalar_deleting_dtor(DICommand* apArg1, int apArg2)
{
    apArg1->m0 = Scaleform_Render_DICommand_vftable;
    if (apArg1->m8 != 0)
    {
        apArg1->m8->Release(apArg2);
    }
    if ((apArg2 & 1) != 0)
    {
        operator_delete_BGSAIWorldLocation(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_Render_DICommand_scalar_deleting_dtor

// @f4 0x1422d7580
namespace ns_Scaleform_Render_DICommand_ApplyFilter_scalar_deleting_dtor {

struct DrawableImage
{
    virtual void vf0() = 0;
    virtual void AddRef() = 0;
    virtual void Release() = 0;
};

struct DICommand_ApplyFilter
{
    void* vftable;
    DrawableImage* pImage;
    DrawableImage* pSource;
    uint8_t pad18[0x18];
    Filter* pFilter;

    void* Scaleform_Render_DICommand_ApplyFilter_scalar_deleting_dtor(uint32_t flags);
};

extern void* Scaleform_Render_DICommand_vftable[];
void Scaleform_RefCountImpl_Release(Filter*);
void operator_delete_BGSAIWorldLocation(void*);

void* DICommand_ApplyFilter::Scaleform_Render_DICommand_ApplyFilter_scalar_deleting_dtor(uint32_t flags)
{
    if (pFilter != 0)
        Scaleform_RefCountImpl_Release(pFilter);
    if (pSource != 0)
        pSource->Release();
    ((void**)this)[0] = Scaleform_Render_DICommand_vftable;
    if (pImage != 0)
        pImage->Release();
    if ((flags & 1u) != 0u)
        operator_delete_BGSAIWorldLocation(this);
    return this;
}
}   // namespace ns_Scaleform_Render_DICommand_ApplyFilter_scalar_deleting_dtor

// @f4 0x1422d75f0
namespace ns_Scaleform_Render_DICommand_Clear_scalar_deleting_dtor {
struct DICommand_Clear;
struct DrawableImage;

struct DICommand_Clear
{
    void* m0; // +0x0
    DrawableImage* pImage; // +0x8
};

struct DrawableImage
{
    virtual void vf0();
    virtual void AddRef();
    virtual void Release(int);
};

extern unsigned char Scaleform_Render_DICommand_vftable[];
void operator_delete_BGSAIWorldLocation(void*);

void* Scaleform_Render_DICommand_Clear_scalar_deleting_dtor(DICommand_Clear* apArg1, int apArg2)
{
    apArg1->m0 = Scaleform_Render_DICommand_vftable;
    if (apArg1->pImage != 0)
    {
        apArg1->pImage->Release(apArg2);
    }
    if ((apArg2 & 1) != 0)
    {
        operator_delete_BGSAIWorldLocation(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_Render_DICommand_Clear_scalar_deleting_dtor

// @f4 0x1422d76a0
namespace ns_Scaleform_Render_DICommand_Compare_scalar_deleting_dtor {
struct DICommand_Compare;
struct DrawableImage;
struct Object3;
struct Object4;

struct DICommand_Compare
{
    void* m0;
    Object4* m8;
    Object3* m10;
    uint8_t pad18[0x18];
    DrawableImage* m30;
};

struct DrawableImage
{
    virtual void vf0();
    virtual void AddRef();
    virtual void Release(int);
};

struct Object3
{
    virtual void vf0();
    virtual void AddRef();
    virtual void Release();
};

struct Object4
{
    virtual void vf0();
    virtual void AddRef();
    virtual void Release();
};

extern unsigned char Scaleform_Render_DICommand_vftable[];
extern "C" void operator_delete_BGSAIWorldLocation(void*);

void* Scaleform_Render_DICommand_Compare_scalar_deleting_dtor(DICommand_Compare* apArg1, int apArg2)
{
    if (apArg1->m30 != 0)
    {
        apArg1->m30->Release(apArg2);
    }
    if (apArg1->m10 != 0)
    {
        apArg1->m10->Release();
    }
    (&apArg1->m0)[0] = &Scaleform_Render_DICommand_vftable;
    if (apArg1->m8 != 0)
    {
        apArg1->m8->Release();
    }
    if ((apArg2 & 1) != 0)
    {
        operator_delete_BGSAIWorldLocation(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_Render_DICommand_Compare_scalar_deleting_dtor

// @f4 0x1422d7770
namespace ns_Scaleform_Render_DICommand_CopyPixels_scalar_deleting_dtor {
void FreeDefaultAlignedAllocation(void* apMemory);

namespace Scaleform {
namespace Render {

class DrawableImage {
public:
    virtual ~DrawableImage();
    virtual void AddRef();
    virtual void Release();
};

// Holder that releases its image when cleared.
struct DrawableImagePtr {
    DrawableImage* pObject;

    void Clear()
    {
        if (pObject)
            pObject->Release();
    }
};

// Vtable of DICommand.
extern const void* Scaleform_Render_DICommand_vftable[];

struct DICommand_CopyPixels {
    const void* const* vtable;
    DrawableImagePtr pImage;        // 08
    DrawableImagePtr pSource;       // 10
    int32_t SourceRect[4];          // 18
    int32_t DestPoint[2];           // 28
    DrawableImagePtr pAlphaSource;  // 30
    int32_t AlphaPoint[2];          // 38
    bool MergeAlpha;                // 40

    void* Scaleform_Render_DICommand_CopyPixels_scalar_deleting_dtor(unsigned int flags);
};

// Scalar deleting destructor: releases the alpha source, the source and the target image, then frees the command.
void* DICommand_CopyPixels::Scaleform_Render_DICommand_CopyPixels_scalar_deleting_dtor(unsigned int flags)
{
    pAlphaSource.Clear();
    pSource.Clear();
    vtable = Scaleform_Render_DICommand_vftable;
    pImage.Clear();
    if (flags & 1)
        FreeDefaultAlignedAllocation(this);
    return this;
}

}
}
}   // namespace ns_Scaleform_Render_DICommand_CopyPixels_scalar_deleting_dtor

// @f4 0x1422d77e0
namespace ns_Scaleform_Render_DICommand_CreateTexture_scalar_deleting_dtor {
struct DICommand_CreateTexture;
struct DrawableImage;

struct DICommand_CreateTexture
{
    void* m0; // +0x0
    DrawableImage* m8; // +0x8
};

struct DrawableImage
{
    virtual void vf0();
    virtual void AddRef();
    virtual void Release(int);
};

extern unsigned char Scaleform_Render_DICommand_vftable[];
void operator_delete_BGSAIWorldLocation(void*);

void* Scaleform_Render_DICommand_CreateTexture_scalar_deleting_dtor(DICommand_CreateTexture* apArg1, int apArg2)
{
    apArg1->m0 = Scaleform_Render_DICommand_vftable;
    if (apArg1->m8 != 0)
    {
        apArg1->m8->Release(apArg2);
    }
    if ((apArg2 & 1) != 0)
    {
        operator_delete_BGSAIWorldLocation(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_Render_DICommand_CreateTexture_scalar_deleting_dtor

// @f4 0x1422d7830
namespace ns_Scaleform_Render_DICommand_Draw_scalar_deleting_dtor {
struct DICommand_Draw;
struct DrawableImage;

struct DICommand_Draw
{
    void* m0; // +0x0
    DrawableImage* pImage; // +0x8
};

struct DrawableImage
{
    virtual void vf0();
    virtual void AddRef();
    virtual void Release(int);
};

extern unsigned char Scaleform_Render_DICommand_vftable[];
void operator_delete_BGSAIWorldLocation(void*);

void* Scaleform_Render_DICommand_Draw_scalar_deleting_dtor(DICommand_Draw* apArg1, int apArg2)
{
    apArg1->m0 = Scaleform_Render_DICommand_vftable;
    if (apArg1->pImage != 0)
    {
        apArg1->pImage->Release(apArg2);
    }
    if ((apArg2 & 1) != 0)
    {
        operator_delete_BGSAIWorldLocation(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_Render_DICommand_Draw_scalar_deleting_dtor

// @f4 0x1422d7880
namespace ns_Scaleform_Render_DICommand_FillRect_scalar_deleting_dtor {
struct DICommand_FillRect;
struct DrawableImage;

struct DICommand_FillRect
{
    void* m0; // +0x0
    DrawableImage* pImage; // +0x8
};

struct DrawableImage
{
    virtual void vf0();
    virtual void AddRef();
    virtual void Release(int);
};

extern unsigned char Scaleform_Render_DICommand_vftable[];
void operator_delete_BGSAIWorldLocation(void*);

void* Scaleform_Render_DICommand_FillRect_scalar_deleting_dtor(DICommand_FillRect* apArg1, int apArg2)
{
    apArg1->m0 = Scaleform_Render_DICommand_vftable;
    if (apArg1->pImage != 0)
    {
        apArg1->pImage->Release(apArg2);
    }
    if ((apArg2 & 1) != 0)
    {
        operator_delete_BGSAIWorldLocation(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_Render_DICommand_FillRect_scalar_deleting_dtor

// @f4 0x1422d78d0
namespace ns_Scaleform_Render_DICommand_FloodFill_scalar_deleting_dtor {
struct DICommand_FloodFill;
struct DrawableImage;

struct DICommand_FloodFill
{
    void* m0; // +0x0
    DrawableImage* m8; // +0x8
};

struct DrawableImage
{
    virtual void vf0();
    virtual void AddRef();
    virtual void Release(int);
};

extern unsigned char Scaleform_Render_DICommand_vftable[];
void operator_delete_BGSAIWorldLocation(void*);

void* Scaleform_Render_DICommand_FloodFill_scalar_deleting_dtor(DICommand_FloodFill* apArg1, int apArg2)
{
    apArg1->m0 = Scaleform_Render_DICommand_vftable;
    if (apArg1->m8 != 0)
    {
        apArg1->m8->Release(apArg2);
    }
    if ((apArg2 & 1) != 0)
    {
        operator_delete_BGSAIWorldLocation(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_Render_DICommand_FloodFill_scalar_deleting_dtor

// @f4 0x1422d7920
namespace ns_Scaleform_Render_DICommand_GetColorBoundsRect_scalar_deleting_dtor {
struct DICommand_GetColorBoundsRect;
struct DrawableImage;

struct DICommand_GetColorBoundsRect
{
    void* m0; // +0x0
    DrawableImage* m8; // +0x8
};

struct DrawableImage
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2(int);
};

extern unsigned char Scaleform_Render_DICommand_vftable[];
void operator_delete_BGSAIWorldLocation(void*);

void* Scaleform_Render_DICommand_GetColorBoundsRect_scalar_deleting_dtor(DICommand_GetColorBoundsRect* apArg1, int apArg2)
{
    apArg1->m0 = Scaleform_Render_DICommand_vftable;
    if (apArg1->m8 != 0)
    {
        apArg1->m8->vf2(apArg2);
    }
    if ((apArg2 & 1) != 0)
    {
        operator_delete_BGSAIWorldLocation(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_Render_DICommand_GetColorBoundsRect_scalar_deleting_dtor

// @f4 0x1422d7970
namespace ns_Scaleform_Render_DICommand_GetPixel32_scalar_deleting_dtor {
struct DICommand_GetPixel32;
struct DrawableImage;

struct DICommand_GetPixel32
{
    void* m0; // +0x0
    DrawableImage* m8; // +0x8
};

struct DrawableImage
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2(int);
};

extern unsigned char Scaleform_Render_DICommand_vftable[];
void operator_delete_BGSAIWorldLocation(void*);

void* Scaleform_Render_DICommand_GetPixel32_scalar_deleting_dtor(DICommand_GetPixel32* apArg1, int apArg2)
{
    apArg1->m0 = Scaleform_Render_DICommand_vftable;
    if (apArg1->m8 != 0)
    {
        apArg1->m8->vf2(apArg2);
    }
    if ((apArg2 & 1) != 0)
    {
        operator_delete_BGSAIWorldLocation(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_Render_DICommand_GetPixel32_scalar_deleting_dtor

// @f4 0x1422d79c0
namespace ns_Scaleform_Render_DICommand_GetPixels_scalar_deleting_dtor {
struct DICommand_GetPixels;
struct DrawableImage;

struct DICommand_GetPixels
{
    void* m0; // +0x0
    DrawableImage* m8; // +0x8
};

struct DrawableImage
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2(int);
};

extern unsigned char Scaleform_Render_DICommand_vftable[];
void operator_delete_BGSAIWorldLocation(void*);

void* Scaleform_Render_DICommand_GetPixels_scalar_deleting_dtor(DICommand_GetPixels* apArg1, int apArg2)
{
    apArg1->m0 = Scaleform_Render_DICommand_vftable;
    if (apArg1->m8 != 0)
    {
        apArg1->m8->vf2(apArg2);
    }
    if ((apArg2 & 1) != 0)
    {
        operator_delete_BGSAIWorldLocation(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_Render_DICommand_GetPixels_scalar_deleting_dtor

// @f4 0x1422d7a10
namespace ns_Scaleform_Render_DICommand_Histogram_scalar_deleting_dtor {
struct DICommand_Histogram;
struct DrawableImage;

struct DICommand_Histogram
{
    void* m0; // +0x0
    DrawableImage* pImage; // +0x8
};

struct DrawableImage
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2(int);
};

extern unsigned char Scaleform_Render_DICommand_vftable[];
void operator_delete_BGSAIWorldLocation(void*);

void* Scaleform_Render_DICommand_Histogram_scalar_deleting_dtor(DICommand_Histogram* apArg1, int apArg2)
{
    apArg1->m0 = Scaleform_Render_DICommand_vftable;
    if (apArg1->pImage != 0)
    {
        apArg1->pImage->vf2(apArg2);
    }
    if ((apArg2 & 1) != 0)
    {
        operator_delete_BGSAIWorldLocation(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_Render_DICommand_Histogram_scalar_deleting_dtor

// @f4 0x1422d7b20
namespace ns_Scaleform_Render_DICommand_Noise_scalar_deleting_dtor {
struct DICommand_Noise;
struct DrawableImage;

struct DICommand_Noise
{
    void* m0; // +0x0
    DrawableImage* pImage; // +0x8
};

struct DrawableImage
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2(int);
};

extern unsigned char Scaleform_Render_DICommand_vftable[];
void operator_delete_BGSAIWorldLocation(void*);

void* Scaleform_Render_DICommand_Noise_scalar_deleting_dtor(DICommand_Noise* apArg1, int apArg2)
{
    apArg1->m0 = Scaleform_Render_DICommand_vftable;
    if (apArg1->pImage != 0)
    {
        apArg1->pImage->vf2(apArg2);
    }
    if ((apArg2 & 1) != 0)
    {
        operator_delete_BGSAIWorldLocation(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_Render_DICommand_Noise_scalar_deleting_dtor

// @f4 0x1422d7b70
void operator_delete_BGSAIWorldLocation(void*);
void Scaleform_Render_DICommand_PaletteMap_dtor(void*, int);

void* Scaleform_Render_DICommand_PaletteMap_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_Render_DICommand_PaletteMap_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        operator_delete_BGSAIWorldLocation(apArg1);
    }
    return apArg1;
}

// @f4 0x1422d7ba0
namespace ns_Scaleform_Render_DICommand_PerlinNoise_scalar_deleting_dtor {
struct DICommand_PerlinNoise;
struct DrawableImage;

struct DICommand_PerlinNoise
{
    void* m0; // +0x0
    DrawableImage* pImage; // +0x8
};

struct DrawableImage
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2(int);
};

extern unsigned char Scaleform_Render_DICommand_vftable[];
void operator_delete_BGSAIWorldLocation(void*);

void* Scaleform_Render_DICommand_PerlinNoise_scalar_deleting_dtor(DICommand_PerlinNoise* apArg1, int apArg2)
{
    apArg1->m0 = Scaleform_Render_DICommand_vftable;
    if (apArg1->pImage != 0)
    {
        apArg1->pImage->vf2(apArg2);
    }
    if ((apArg2 & 1) != 0)
    {
        operator_delete_BGSAIWorldLocation(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_Render_DICommand_PerlinNoise_scalar_deleting_dtor

// @f4 0x1422d7cb0
namespace ns_Scaleform_Render_DICommand_SetPixel32_scalar_deleting_dtor {
struct DICommand_SetPixel32;
struct DrawableImage;

struct DICommand_SetPixel32
{
    void* m0; // +0x0
    DrawableImage* m8; // +0x8
};

struct DrawableImage
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2(int);
};

extern unsigned char Scaleform_Render_DICommand_vftable[];
void operator_delete_BGSAIWorldLocation(void*);

void* Scaleform_Render_DICommand_SetPixel32_scalar_deleting_dtor(DICommand_SetPixel32* apArg1, int apArg2)
{
    apArg1->m0 = Scaleform_Render_DICommand_vftable;
    if (apArg1->m8 != 0)
    {
        apArg1->m8->vf2(apArg2);
    }
    if ((apArg2 & 1) != 0)
    {
        operator_delete_BGSAIWorldLocation(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_Render_DICommand_SetPixel32_scalar_deleting_dtor

// @f4 0x1422d7d00
namespace ns_Scaleform_Render_DICommand_SetPixels_scalar_deleting_dtor {
struct DICommand_SetPixels;
struct DrawableImage;

struct DICommand_SetPixels
{
    void* m0; // +0x0
    DrawableImage* m8; // +0x8
};

struct DrawableImage
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2(int);
};

extern unsigned char Scaleform_Render_DICommand_vftable[];
void operator_delete_BGSAIWorldLocation(void*);

void* Scaleform_Render_DICommand_SetPixels_scalar_deleting_dtor(DICommand_SetPixels* apArg1, int apArg2)
{
    apArg1->m0 = Scaleform_Render_DICommand_vftable;
    if (apArg1->m8 != 0)
    {
        apArg1->m8->vf2(apArg2);
    }
    if ((apArg2 & 1) != 0)
    {
        operator_delete_BGSAIWorldLocation(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_Render_DICommand_SetPixels_scalar_deleting_dtor

// @f4 0x1422d7e10
namespace ns_Scaleform_Render_DestroyDrawableImageThreadCommand_scalar_deleting_dtor {
struct MemoryHeap;

struct MemoryHeap
{
    virtual void vf0();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void vf9();
    virtual void vf10();
    virtual void Realloc();
    virtual void Free(void*);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_RefCountImplCore_dtor(void*, int);

void* Scaleform_Render_DestroyDrawableImageThreadCommand_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_RefCountImplCore_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->Free(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_Render_DestroyDrawableImageThreadCommand_scalar_deleting_dtor

// @f4 0x1422d7e50
namespace ns_Scaleform_Render_DrawableImage_scalar_deleting_dtor {
struct MemoryHeap;

struct MemoryHeap
{
    virtual void vf0();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void vf9();
    virtual void vf10();
    virtual void Realloc();
    virtual void Free(void*);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_Render_DrawableImage_dtor(void*, int);

void* Scaleform_Render_DrawableImage_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_Render_DrawableImage_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->Free(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_Render_DrawableImage_scalar_deleting_dtor

// @f4 0x1422d7e90
namespace ns_Scaleform_Render_DrawableImageContext_scalar_deleting_dtor {
struct MemoryHeap;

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
void Scaleform_Render_DrawableImageContext_dtor(void*, int);

void* Scaleform_Render_DrawableImageContext_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_Render_DrawableImageContext_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_Render_DrawableImageContext_scalar_deleting_dtor

// @f4 0x1422d7ed0  Scaleform/render/Render_ShapeDataFloatMP.h:31
namespace ns_Scaleform_Render_ShapeDataFloatMP_AddFillStyle {
namespace Scaleform {

class RefCountVImpl;

}

void Scaleform_RefCountImpl_AddRef(Scaleform::RefCountVImpl* p) throw();    // RefCountVImpl::AddRef

namespace Scaleform {

struct ArrayDefaultPolicy
{
    ArrayDefaultPolicy() : Capacity(0) {}
    size_t Capacity;
};

template <class T, int Stat>
struct AllocatorLH
{
};

template <class T, class Allocator, class Policy>
struct ArrayDataBase
{
    void ResizeNoConstruct(const void* heapAddr, size_t newSize) throw();
    void PushBack(const T& val)
    {
        ResizeNoConstruct(this, Size + 1);
        new (Data + Size - 1) T(val);
    }

    T* Data;
    size_t Size;
    Policy policy;
};

namespace Render {

struct FillStyleType
{
    FillStyleType(const FillStyleType& src) throw() : Color(src.Color)
    {
        if (src.pFill)
            Scaleform_RefCountImpl_AddRef(src.pFill);
        pFill = src.pFill;
    }

    uint32_t Color;
    RefCountVImpl* pFill;
};

struct ShapeDataFloat
{
    char pad00[0x18];
    ArrayDataBase<FillStyleType, AllocatorLH<FillStyleType, 2>, ArrayDefaultPolicy> FillStyles;    // 0x18
};

class ShapeDataFloatMP
{
public:
    unsigned int AddFillStyle(const FillStyleType& fill);

    char pad00[0x88];
    ShapeDataFloat* pData;      // 0x88
};

// src: PC_PDB_2019 0x1422d7ed0
unsigned int ShapeDataFloatMP::AddFillStyle(const FillStyleType& fill)
{
    ShapeDataFloat* d = pData;
    d->FillStyles.PushBack(fill);
    return (unsigned int)d->FillStyles.Size;
}

}}
}   // namespace ns_Scaleform_Render_ShapeDataFloatMP_AddFillStyle

// @f4 0x1422d8270  Scaleform/kernel/sf_array.h:457
namespace ns_Scaleform_ArrayBase_Clear_TreeRoot {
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

struct Object
{
    void* pointer;
    uint64_t unknown008;
    uint64_t unknown010;
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

void Scaleform_ArrayBase_Clear_TreeRoot(Object* object)
{
    if (object->unknown008 <= 0ull || (object->unknown010 & ~1ull) <= 0ull)
    {
        object->unknown008 = 0ull;
        return;
    }
    if (object->pointer != NULL)
    {
        Scaleform_Memory_pGlobalHeap->unknown060(object->pointer);
        object->pointer = NULL;
    }
    object->unknown010 = 0ull;
    object->unknown008 = 0ull;
}
}   // namespace ns_Scaleform_ArrayBase_Clear_TreeRoot

// @f4 0x1422d82d0  Scaleform/kernel/SF_RefCount.h:521
namespace ns_Scaleform_Ptr_Scaleform_Render_DICommandQueue_Clear {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void Scaleform_RefCountImpl_Release(void*);

void Scaleform_Ptr_Scaleform_Render_DICommandQueue_Clear(Object* apArg1)
{
    if (apArg1->m0 != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->m0);
    }
    apArg1->m0 = 0;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_Render_DICommandQueue_Clear

// @f4 0x1422d8300  Scaleform/kernel/SF_RefCount.h:521
namespace ns_Scaleform_Ptr_Scaleform_Render_ImageBase_Clear {
struct Object;
struct RefCountVImpl;

struct Object
{
    RefCountVImpl* m0; // +0x0
};

struct RefCountVImpl
{
    virtual void vf0();
    virtual void AddRef();
    virtual void Release();
};


void Scaleform_Ptr_Scaleform_Render_ImageBase_Clear(Object* apArg1)
{
    if (apArg1->m0 != 0)
    {
        apArg1->m0->Release();
    }
    apArg1->m0 = 0;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_Render_ImageBase_Clear

// @f4 0x1422d8a60  Scaleform/render/Render_DrawableImage.cpp:431
// BGSAIWorldLocation virtual slot 20: the base location always reports false.
bool Scaleform_Render_DrawableImage_Decode()
{
    return false;
}

// @f4 0x1422d8a70  Scaleform/kernel/sf_allocator.h:359
// Empty stub: returns immediately without touching any state.
void Scaleform_ConstructorMov_Scaleform_Render_TreeRoot_Destruct() {
}

// @f4 0x1422d8a80  Scaleform/kernel/sf_allocator.h:365
// Empty stub: returns immediately without touching any state.
void Scaleform_ConstructorMov_Scaleform_Render_TreeRoot_DestructArray() {
}

// @f4 0x1422d9190  Scaleform/render/Render_DrawableImage_Queue.h:595
// Empty stub: returns immediately without touching any state.
void Scaleform_Render_DICommand_CopyPixels_Execute() {
}

// @f4 0x1422d91a0  Scaleform/render/Render_DrawableImage.cpp:200
namespace ns_Scaleform_Render_DestroyDrawableImageThreadCommand_Execute {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace Scaleform
{
namespace Render
{

struct DrawableImage
{
    virtual void unknown000(int);
};

struct DestroyDrawableImageThreadCommand
{
    uint8_t unknown000[0x10];
    DrawableImage* unknown010;
};

}
}

void Scaleform_Render_DestroyDrawableImageThreadCommand_Execute(Scaleform::Render::DestroyDrawableImageThreadCommand* object)
{
    Scaleform::Render::DrawableImage* image = object->unknown010;
    if (image != NULL)
        image->unknown000(1);
}
}   // namespace ns_Scaleform_Render_DestroyDrawableImageThreadCommand_Execute

// @f4 0x1422d91c0  Scaleform/render/Render_DrawableImage_Queue.h:163
// Empty stub: returns immediately without touching any state.
void Scaleform_Render_DICommand_ExecuteDiscard() {
}

// @f4 0x1422d91d0  Scaleform/render/Render_DrawableImage_Queue.h:156
// Empty stub: returns immediately without touching any state.
void Scaleform_Render_DICommand_ExecuteHW() {
}

// @f4 0x1422d91e0  Scaleform/render/Render_DrawableImage_Queue.h:494
// Empty stub: returns immediately without touching any state.
void Scaleform_Render_DICommand_SourceRectImpl_ExecuteHWCopyAction_DICommand_ApplyFilter() {
}

// @f4 0x1422d91f0  Scaleform/render/Render_DrawableImage_Queue.h:494
// Empty stub: returns immediately without touching any state.
void Scaleform_Render_DICommand_SourceRectImpl_ExecuteHWCopyAction_DICommand_ColorTransform() {
}

// @f4 0x1422d9200  Scaleform/render/Render_DrawableImage_Queue.h:494
// Empty stub: returns immediately without touching any state.
void Scaleform_Render_DICommand_SourceRectImpl_ExecuteHWCopyAction_DICommand_Compare() {
}

// @f4 0x1422d9210  Scaleform/render/Render_DrawableImage_Queue.h:494
// Empty stub: returns immediately without touching any state.
void Scaleform_Render_DICommand_SourceRectImpl_ExecuteHWCopyAction_DICommand_CopyChannel() {
}

// @f4 0x1422d9220  Scaleform/render/Render_DrawableImage_Queue.h:494
// Empty stub: returns immediately without touching any state.
void Scaleform_Render_DICommand_SourceRectImpl_ExecuteHWCopyAction_DICommand_CopyPixels() {
}

// @f4 0x1422d9230  Scaleform/render/Render_DrawableImage_Queue.h:494
// Empty stub: returns immediately without touching any state.
void Scaleform_Render_DICommand_SourceRectImpl_ExecuteHWCopyAction_DICommand_Merge() {
}

// @f4 0x1422d9240  Scaleform/render/Render_DrawableImage_Queue.h:494
// Empty stub: returns immediately without touching any state.
void Scaleform_Render_DICommand_SourceRectImpl_ExecuteHWCopyAction_DICommand_PaletteMap() {
}

// @f4 0x1422d9250  Scaleform/render/Render_DrawableImage_Queue.h:494
// Empty stub: returns immediately without touching any state.
void Scaleform_Render_DICommand_SourceRectImpl_ExecuteHWCopyAction_DICommand_Scroll() {
}

// @f4 0x1422d9260  Scaleform/render/Render_DrawableImage_Queue.h:494
// Empty stub: returns immediately without touching any state.
void Scaleform_Render_DICommand_SourceRectImpl_ExecuteHWCopyAction_DICommand_Threshold() {
}

// @f4 0x1422d9270  Scaleform/render/Render_DrawableImage_Queue.h:478
namespace ns_Scaleform_Render_DICommand_SourceRectImpl_ExecuteHWGetImages_DICommand_ApplyFilter {
namespace Scaleform
{
    typedef int SInt32;

    template<class C>
    class Ptr
    {
    public:
        C* GetPtr() const { return pObject; }

        C* pObject;
    };

    namespace Render
    {
        class DrawableImage;

        template<class T>
        class Size
        {
        public:
            Size(T w, T h) : Width(w), Height(h) {}

            const Size& operator=(const Size& sz)
            {
                Width = sz.Width;
                Height = sz.Height;
                return *this;
            }

            T Width;
            T Height;
        };

        template<class T>
        class Rect
        {
        public:
            T x1;
            T y1;
            T x2;
            T y2;
        };

        template<class T>
        class Point
        {
        public:
            T x;
            T y;
        };

        struct DICommand
        {
            virtual ~DICommand();
            virtual void VirtualSlot01();
            virtual void VirtualSlot02();
            virtual void VirtualSlot03();
            virtual void VirtualSlot04();
            virtual void VirtualSlot05();
            virtual void VirtualSlot06();
            virtual void VirtualSlot07();
            virtual void VirtualSlot08();
            virtual void VirtualSlot09();
            virtual void VirtualSlot10();
            virtual bool GetRequireSourceRead() const;

            Ptr<DrawableImage> pImage;
        };

        struct DICommand_SourceRect : public DICommand
        {
            Ptr<DrawableImage> pSource;
            Rect<SInt32> SourceRect;
            Point<SInt32> DestPoint;
        };

        template<class B>
        struct DICommand_SourceRectImpl : public DICommand_SourceRect
        {
            virtual void ExecuteHWGetImages(DrawableImage** images, Size<float>* readOffsets) const;
        };

        // The destination image is read first when the command needs it, then the source image.
        // src: PC_PDB_2019 0x1422d9270
        template<class B>
        void DICommand_SourceRectImpl<B>::ExecuteHWGetImages(DrawableImage** images, Size<float>* readOffsets) const
        {
            unsigned i = 0;
            if (GetRequireSourceRead())
            {
                images[i] = pImage.GetPtr();
                readOffsets[i] = Size<float>((float)DestPoint.x, (float)DestPoint.y);
                i++;
            }
            images[i] = pSource.GetPtr();
            readOffsets[i] = Size<float>((float)SourceRect.x1, (float)SourceRect.y1);
        }

        struct DICommand_ApplyFilter;
        template void DICommand_SourceRectImpl<DICommand_ApplyFilter>::ExecuteHWGetImages(DrawableImage** images, Size<float>* readOffsets) const;
    }
}
}   // namespace ns_Scaleform_Render_DICommand_SourceRectImpl_ExecuteHWGetImages_DICommand_ApplyFilter

// @f4 0x1422d9300  Scaleform/render/Render_DrawableImage_Queue.h:478
namespace ns_Scaleform_Render_DICommand_SourceRectImpl_ExecuteHWGetImages_DICommand_ColorTransform {
namespace Scaleform
{
    typedef int SInt32;

    template<class C>
    class Ptr
    {
    public:
        C* GetPtr() const { return pObject; }

        C* pObject;
    };

    namespace Render
    {
        class DrawableImage;

        template<class T>
        class Size
        {
        public:
            Size(T w, T h) : Width(w), Height(h) {}

            const Size& operator=(const Size& sz)
            {
                Width = sz.Width;
                Height = sz.Height;
                return *this;
            }

            T Width;
            T Height;
        };

        template<class T>
        class Rect
        {
        public:
            T x1;
            T y1;
            T x2;
            T y2;
        };

        template<class T>
        class Point
        {
        public:
            T x;
            T y;
        };

        struct DICommand
        {
            virtual ~DICommand();
            virtual void VirtualSlot01();
            virtual void VirtualSlot02();
            virtual void VirtualSlot03();
            virtual void VirtualSlot04();
            virtual void VirtualSlot05();
            virtual void VirtualSlot06();
            virtual void VirtualSlot07();
            virtual void VirtualSlot08();
            virtual void VirtualSlot09();
            virtual void VirtualSlot10();
            virtual bool GetRequireSourceRead() const;

            Ptr<DrawableImage> pImage;
        };

        struct DICommand_SourceRect : public DICommand
        {
            Ptr<DrawableImage> pSource;
            Rect<SInt32> SourceRect;
            Point<SInt32> DestPoint;
        };

        template<class B>
        struct DICommand_SourceRectImpl : public DICommand_SourceRect
        {
            virtual void ExecuteHWGetImages(DrawableImage** images, Size<float>* readOffsets) const;
        };

        // The destination image is read first when the command needs it, then the source image.
        // src: PC_PDB_2019 0x1422d9300
        template<class B>
        void DICommand_SourceRectImpl<B>::ExecuteHWGetImages(DrawableImage** images, Size<float>* readOffsets) const
        {
            unsigned i = 0;
            if (GetRequireSourceRead())
            {
                images[i] = pImage.GetPtr();
                readOffsets[i] = Size<float>((float)DestPoint.x, (float)DestPoint.y);
                i++;
            }
            images[i] = pSource.GetPtr();
            readOffsets[i] = Size<float>((float)SourceRect.x1, (float)SourceRect.y1);
        }

        struct DICommand_ColorTransform;
        template void DICommand_SourceRectImpl<DICommand_ColorTransform>::ExecuteHWGetImages(DrawableImage** images, Size<float>* readOffsets) const;
    }
}
}   // namespace ns_Scaleform_Render_DICommand_SourceRectImpl_ExecuteHWGetImages_DICommand_ColorTransform

// @f4 0x1422d9390  Scaleform/render/Render_DrawableImage_Queue.h:478
namespace ns_Scaleform_Render_DICommand_SourceRectImpl_ExecuteHWGetImages_DICommand_Compare {
namespace Scaleform { namespace Render {

class DrawableImage;

// Width/Height pair as used for image sizes.
template<class T>
class Size
{
public:
    T Width;
    T Height;
};

// Command base: the interface slots the derived drawable-image commands are
// entered through. Only the query slot used below is called from this file.
class DICommand
{
public:
    virtual ~DICommand();
    virtual void V01();
    virtual void V02();
    virtual void V03();
    virtual void V04();
    virtual void V05();
    virtual void V06();
    virtual void V07();
    virtual void V08();
    virtual void V09();
    virtual void V10();
    // True when the command holds two source rectangles instead of one.
    virtual bool HasSecondSourceRect() const;
};

// A source-rectangle drawable-image command: the two images it draws from and
// the size each of them is read back as.
class DICommand_SourceRect : public DICommand
{
public:
    DrawableImage* pImageFirst;   // 0x08
    DrawableImage* pImageSecond;  // 0x10
    Size<int>      SecondSize;    // 0x18
    int            Reserved0;     // 0x20
    int            Reserved1;     // 0x24
    Size<int>      FirstSize;     // 0x28
};

struct DICommand_Compare
{
};

template<class T>
class DICommand_SourceRectImpl : public DICommand_SourceRect
{
public:
    virtual void ExecuteHWGetImages(DrawableImage** images, Size<float>* readOffsets) const;
};

// src: PC_PDB_2019 0x1422d9390
template<class T>
void DICommand_SourceRectImpl<T>::ExecuteHWGetImages(DrawableImage** images, Size<float>* readOffsets) const
{
    Size<float>* __restrict offsets = readOffsets;
    unsigned index = 0;

    // A command with two source rectangles yields its first image first.
    if (HasSecondSourceRect())
    {
        images[0] = pImageFirst;
        offsets[0].Width = (float)FirstSize.Width;
        offsets[0].Height = (float)FirstSize.Height;
        index = 1;
    }
    images[index] = pImageSecond;
    offsets[index].Width = (float)SecondSize.Width;
    offsets[index].Height = (float)SecondSize.Height;
}

template class DICommand_SourceRectImpl<DICommand_Compare>;

}}
}   // namespace ns_Scaleform_Render_DICommand_SourceRectImpl_ExecuteHWGetImages_DICommand_Compare

// @f4 0x1422d9420  Scaleform/render/Render_DrawableImage_Queue.h:478
namespace ns_Scaleform_Render_DICommand_SourceRectImpl_ExecuteHWGetImages_DICommand_CopyChannel {
namespace Scaleform
{
    typedef int SInt32;

    template<class C>
    class Ptr
    {
    public:
        C* GetPtr() const { return pObject; }

        C* pObject;
    };

    namespace Render
    {
        class DrawableImage;

        template<class T>
        class Size
        {
        public:
            Size(T w, T h) : Width(w), Height(h) {}

            const Size& operator=(const Size& sz)
            {
                Width = sz.Width;
                Height = sz.Height;
                return *this;
            }

            T Width;
            T Height;
        };

        template<class T>
        class Rect
        {
        public:
            T x1;
            T y1;
            T x2;
            T y2;
        };

        template<class T>
        class Point
        {
        public:
            T x;
            T y;
        };

        struct DICommand
        {
            virtual ~DICommand();
            virtual void VirtualSlot01();
            virtual void VirtualSlot02();
            virtual void VirtualSlot03();
            virtual void VirtualSlot04();
            virtual void VirtualSlot05();
            virtual void VirtualSlot06();
            virtual void VirtualSlot07();
            virtual void VirtualSlot08();
            virtual void VirtualSlot09();
            virtual void VirtualSlot10();
            virtual bool GetRequireSourceRead() const;

            Ptr<DrawableImage> pImage;
        };

        struct DICommand_SourceRect : public DICommand
        {
            Ptr<DrawableImage> pSource;
            Rect<SInt32> SourceRect;
            Point<SInt32> DestPoint;
        };

        template<class B>
        struct DICommand_SourceRectImpl : public DICommand_SourceRect
        {
            virtual void ExecuteHWGetImages(DrawableImage** images, Size<float>* readOffsets) const;
        };

        // The destination image is read first when the command needs it, then the source image.
        // src: PC_PDB_2019 0x1422d9420
        template<class B>
        void DICommand_SourceRectImpl<B>::ExecuteHWGetImages(DrawableImage** images, Size<float>* readOffsets) const
        {
            unsigned i = 0;
            if (GetRequireSourceRead())
            {
                images[i] = pImage.GetPtr();
                readOffsets[i] = Size<float>((float)DestPoint.x, (float)DestPoint.y);
                i++;
            }
            images[i] = pSource.GetPtr();
            readOffsets[i] = Size<float>((float)SourceRect.x1, (float)SourceRect.y1);
        }

        struct DICommand_CopyChannel;
        template void DICommand_SourceRectImpl<DICommand_CopyChannel>::ExecuteHWGetImages(DrawableImage** images, Size<float>* readOffsets) const;
    }
}
}   // namespace ns_Scaleform_Render_DICommand_SourceRectImpl_ExecuteHWGetImages_DICommand_CopyChannel

// @f4 0x1422d94b0  Scaleform/render/Render_DrawableImage_Queue.h:478
namespace ns_Scaleform_Render_DICommand_SourceRectImpl_ExecuteHWGetImages_DICommand_CopyPixels {
namespace Scaleform
{
    typedef int SInt32;

    template<class C>
    class Ptr
    {
    public:
        C* GetPtr() const { return pObject; }

        C* pObject;
    };

    namespace Render
    {
        class DrawableImage;

        template<class T>
        class Size
        {
        public:
            Size(T w, T h) : Width(w), Height(h) {}

            const Size& operator=(const Size& sz)
            {
                Width = sz.Width;
                Height = sz.Height;
                return *this;
            }

            T Width;
            T Height;
        };

        template<class T>
        class Rect
        {
        public:
            T x1;
            T y1;
            T x2;
            T y2;
        };

        template<class T>
        class Point
        {
        public:
            T x;
            T y;
        };

        struct DICommand
        {
            virtual ~DICommand();
            virtual void VirtualSlot01();
            virtual void VirtualSlot02();
            virtual void VirtualSlot03();
            virtual void VirtualSlot04();
            virtual void VirtualSlot05();
            virtual void VirtualSlot06();
            virtual void VirtualSlot07();
            virtual void VirtualSlot08();
            virtual void VirtualSlot09();
            virtual void VirtualSlot10();
            virtual bool GetRequireSourceRead() const;

            Ptr<DrawableImage> pImage;
        };

        struct DICommand_SourceRect : public DICommand
        {
            Ptr<DrawableImage> pSource;
            Rect<SInt32> SourceRect;
            Point<SInt32> DestPoint;
        };

        template<class B>
        struct DICommand_SourceRectImpl : public DICommand_SourceRect
        {
            virtual void ExecuteHWGetImages(DrawableImage** images, Size<float>* readOffsets) const;
        };

        // The destination image is read first when the command needs it, then the source image.
        // src: PC_PDB_2019 0x1422d94b0
        template<class B>
        void DICommand_SourceRectImpl<B>::ExecuteHWGetImages(DrawableImage** images, Size<float>* readOffsets) const
        {
            unsigned i = 0;
            if (GetRequireSourceRead())
            {
                images[i] = pImage.GetPtr();
                readOffsets[i] = Size<float>((float)DestPoint.x, (float)DestPoint.y);
                i++;
            }
            images[i] = pSource.GetPtr();
            readOffsets[i] = Size<float>((float)SourceRect.x1, (float)SourceRect.y1);
        }

        struct DICommand_CopyPixels;
        template void DICommand_SourceRectImpl<DICommand_CopyPixels>::ExecuteHWGetImages(DrawableImage** images, Size<float>* readOffsets) const;
    }
}
}   // namespace ns_Scaleform_Render_DICommand_SourceRectImpl_ExecuteHWGetImages_DICommand_CopyPixels

// @f4 0x1422d9540  Scaleform/render/Render_DrawableImage_Queue.h:478
namespace ns_Scaleform_Render_DICommand_SourceRectImpl_ExecuteHWGetImages_DICommand_Merge {
namespace Scaleform
{
    typedef int SInt32;

    template<class C>
    class Ptr
    {
    public:
        C* GetPtr() const { return pObject; }

        C* pObject;
    };

    namespace Render
    {
        class DrawableImage;

        template<class T>
        class Size
        {
        public:
            Size(T w, T h) : Width(w), Height(h) {}

            const Size& operator=(const Size& sz)
            {
                Width = sz.Width;
                Height = sz.Height;
                return *this;
            }

            T Width;
            T Height;
        };

        template<class T>
        class Rect
        {
        public:
            T x1;
            T y1;
            T x2;
            T y2;
        };

        template<class T>
        class Point
        {
        public:
            T x;
            T y;
        };

        struct DICommand
        {
            virtual ~DICommand();
            virtual void VirtualSlot01();
            virtual void VirtualSlot02();
            virtual void VirtualSlot03();
            virtual void VirtualSlot04();
            virtual void VirtualSlot05();
            virtual void VirtualSlot06();
            virtual void VirtualSlot07();
            virtual void VirtualSlot08();
            virtual void VirtualSlot09();
            virtual void VirtualSlot10();
            virtual bool GetRequireSourceRead() const;

            Ptr<DrawableImage> pImage;
        };

        struct DICommand_SourceRect : public DICommand
        {
            Ptr<DrawableImage> pSource;
            Rect<SInt32> SourceRect;
            Point<SInt32> DestPoint;
        };

        template<class B>
        struct DICommand_SourceRectImpl : public DICommand_SourceRect
        {
            virtual void ExecuteHWGetImages(DrawableImage** images, Size<float>* readOffsets) const;
        };

        // The destination image is read first when the command needs it, then the source image.
        // src: PC_PDB_2019 0x1422d9540
        template<class B>
        void DICommand_SourceRectImpl<B>::ExecuteHWGetImages(DrawableImage** images, Size<float>* readOffsets) const
        {
            unsigned i = 0;
            if (GetRequireSourceRead())
            {
                images[i] = pImage.GetPtr();
                readOffsets[i] = Size<float>((float)DestPoint.x, (float)DestPoint.y);
                i++;
            }
            images[i] = pSource.GetPtr();
            readOffsets[i] = Size<float>((float)SourceRect.x1, (float)SourceRect.y1);
        }

        struct DICommand_Merge;
        template void DICommand_SourceRectImpl<DICommand_Merge>::ExecuteHWGetImages(DrawableImage** images, Size<float>* readOffsets) const;
    }
}
}   // namespace ns_Scaleform_Render_DICommand_SourceRectImpl_ExecuteHWGetImages_DICommand_Merge

// @f4 0x1422d95d0  Scaleform/render/Render_DrawableImage_Queue.h:478
namespace ns_Scaleform_Render_DICommand_SourceRectImpl_ExecuteHWGetImages_DICommand_PaletteMap {
namespace Scaleform
{
    typedef int SInt32;

    template<class C>
    class Ptr
    {
    public:
        C* GetPtr() const { return pObject; }

        C* pObject;
    };

    namespace Render
    {
        class DrawableImage;

        template<class T>
        class Size
        {
        public:
            Size(T w, T h) : Width(w), Height(h) {}

            const Size& operator=(const Size& sz)
            {
                Width = sz.Width;
                Height = sz.Height;
                return *this;
            }

            T Width;
            T Height;
        };

        template<class T>
        class Rect
        {
        public:
            T x1;
            T y1;
            T x2;
            T y2;
        };

        template<class T>
        class Point
        {
        public:
            T x;
            T y;
        };

        struct DICommand
        {
            virtual ~DICommand();
            virtual void VirtualSlot01();
            virtual void VirtualSlot02();
            virtual void VirtualSlot03();
            virtual void VirtualSlot04();
            virtual void VirtualSlot05();
            virtual void VirtualSlot06();
            virtual void VirtualSlot07();
            virtual void VirtualSlot08();
            virtual void VirtualSlot09();
            virtual void VirtualSlot10();
            virtual bool GetRequireSourceRead() const;

            Ptr<DrawableImage> pImage;
        };

        struct DICommand_SourceRect : public DICommand
        {
            Ptr<DrawableImage> pSource;
            Rect<SInt32> SourceRect;
            Point<SInt32> DestPoint;
        };

        template<class B>
        struct DICommand_SourceRectImpl : public DICommand_SourceRect
        {
            virtual void ExecuteHWGetImages(DrawableImage** images, Size<float>* readOffsets) const;
        };

        // The destination image is read first when the command needs it, then the source image.
        // src: PC_PDB_2019 0x1422d95d0
        template<class B>
        void DICommand_SourceRectImpl<B>::ExecuteHWGetImages(DrawableImage** images, Size<float>* readOffsets) const
        {
            unsigned i = 0;
            if (GetRequireSourceRead())
            {
                images[i] = pImage.GetPtr();
                readOffsets[i] = Size<float>((float)DestPoint.x, (float)DestPoint.y);
                i++;
            }
            images[i] = pSource.GetPtr();
            readOffsets[i] = Size<float>((float)SourceRect.x1, (float)SourceRect.y1);
        }

        struct DICommand_PaletteMap;
        template void DICommand_SourceRectImpl<DICommand_PaletteMap>::ExecuteHWGetImages(DrawableImage** images, Size<float>* readOffsets) const;
    }
}
}   // namespace ns_Scaleform_Render_DICommand_SourceRectImpl_ExecuteHWGetImages_DICommand_PaletteMap

// @f4 0x1422d9660  Scaleform/render/Render_DrawableImage_Queue.h:478
namespace ns_Scaleform_Render_DICommand_SourceRectImpl_ExecuteHWGetImages_DICommand_Scroll {
namespace Scaleform
{
    template <class C>
    class Ptr
    {
    public:
        C* GetPtr() const { return pObject; }

        C* pObject;
    };

    namespace Render
    {
        class DrawableImage;

        template <class T>
        class Size
        {
        public:
            Size(T width, T height) : Width(width), Height(height) {}
            Size& operator=(const Size& other)
            {
                Width = other.Width;
                Height = other.Height;
                return *this;
            }

            T Width;
            T Height;
        };

        template <class T>
        class Point
        {
        public:
            T x;
            T y;
        };

        template <class T>
        class Rect
        {
        public:
            T x1, y1, x2, y2;
        };

        struct DICommand
        {
            virtual ~DICommand();
            virtual void VSlot01();
            virtual void VSlot02();
            virtual void VSlot03();
            virtual void VSlot04();
            virtual void VSlot05();
            virtual void VSlot06();
            virtual void VSlot07();
            virtual void VSlot08();
            virtual void VSlot09();
            virtual void VSlot10();
            virtual bool RequiresSourceImage() const;
            virtual void ExecuteHWGetImages(DrawableImage** images, Size<float>* readOffsets) const;

            Ptr<DrawableImage> pImage;  // +0x08
        };

        struct DICommand_SourceRect : public DICommand
        {
            Ptr<DrawableImage> pSource;  // +0x10
            Rect<int> SourceRect;        // +0x18
            Point<int> DestPoint;        // +0x28
        };

        struct DICommand_Scroll;

        template <class T>
        struct DICommand_SourceRectImpl : public DICommand_SourceRect
        {
            virtual void ExecuteHWGetImages(DrawableImage** images, Size<float>* readOffsets) const;
        };

        // src: PC_PDB_2019 0x1422d9660
        template <>
        void DICommand_SourceRectImpl<DICommand_Scroll>::ExecuteHWGetImages(DrawableImage** images, Size<float>* readOffsets) const
        {
            unsigned int index = 0;
            if (RequiresSourceImage())
            {
                images[0] = pImage.GetPtr();
                readOffsets[0] = Size<float>(static_cast<float>(DestPoint.x), static_cast<float>(DestPoint.y));
                index = 1;
            }
            images[index] = pSource.GetPtr();
            readOffsets[index] = Size<float>(static_cast<float>(SourceRect.x1), static_cast<float>(SourceRect.y1));
        }
    }
}
}   // namespace ns_Scaleform_Render_DICommand_SourceRectImpl_ExecuteHWGetImages_DICommand_Scroll

// @f4 0x1422d96f0  Scaleform/render/Render_DrawableImage_Queue.h:478
namespace ns_Scaleform_Render_DICommand_SourceRectImpl_ExecuteHWGetImages_DICommand_Threshold {
namespace Scaleform
{
    typedef int SInt32;

    template<class C>
    class Ptr
    {
    public:
        C* GetPtr() const { return pObject; }

        C* pObject;
    };

    namespace Render
    {
        class DrawableImage;

        template<class T>
        class Size
        {
        public:
            Size(T w, T h) : Width(w), Height(h) {}

            const Size& operator=(const Size& sz)
            {
                Width = sz.Width;
                Height = sz.Height;
                return *this;
            }

            T Width;
            T Height;
        };

        template<class T>
        class Rect
        {
        public:
            T x1;
            T y1;
            T x2;
            T y2;
        };

        template<class T>
        class Point
        {
        public:
            T x;
            T y;
        };

        struct DICommand
        {
            virtual ~DICommand();
            virtual void VirtualSlot01();
            virtual void VirtualSlot02();
            virtual void VirtualSlot03();
            virtual void VirtualSlot04();
            virtual void VirtualSlot05();
            virtual void VirtualSlot06();
            virtual void VirtualSlot07();
            virtual void VirtualSlot08();
            virtual void VirtualSlot09();
            virtual void VirtualSlot10();
            virtual bool GetRequireSourceRead() const;

            Ptr<DrawableImage> pImage;
        };

        struct DICommand_SourceRect : public DICommand
        {
            Ptr<DrawableImage> pSource;
            Rect<SInt32> SourceRect;
            Point<SInt32> DestPoint;
        };

        template<class B>
        struct DICommand_SourceRectImpl : public DICommand_SourceRect
        {
            virtual void ExecuteHWGetImages(DrawableImage** images, Size<float>* readOffsets) const;
        };

        // The destination image is read first when the command needs it, then the source image.
        // src: PC_PDB_2019 0x1422d96f0
        template<class B>
        void DICommand_SourceRectImpl<B>::ExecuteHWGetImages(DrawableImage** images, Size<float>* readOffsets) const
        {
            unsigned i = 0;
            if (GetRequireSourceRead())
            {
                images[i] = pImage.GetPtr();
                readOffsets[i] = Size<float>((float)DestPoint.x, (float)DestPoint.y);
                i++;
            }
            images[i] = pSource.GetPtr();
            readOffsets[i] = Size<float>((float)SourceRect.x1, (float)SourceRect.y1);
        }

        struct DICommand_Threshold;
        template void DICommand_SourceRectImpl<DICommand_Threshold>::ExecuteHWGetImages(DrawableImage** images, Size<float>* readOffsets) const;
    }
}
}   // namespace ns_Scaleform_Render_DICommand_SourceRectImpl_ExecuteHWGetImages_DICommand_Threshold

// @f4 0x1422d9780  Scaleform/render/Render_DrawableImage.cpp:125
namespace ns_Scaleform_Render_DrawableImageContext_ExecuteNextCapture {
struct DrawableImageContext
{
    uint8_t unk00[0x30];
    void* RContext;
};

void Scaleform_Render_ContextImpl_Context_NextCapture(void* ptr, void* arg, int flags);

void Scaleform_Render_DrawableImageContext_ExecuteNextCapture(DrawableImageContext* holder, void* notify)
{
    void* ptr = holder->RContext;
    if (ptr != 0)
        Scaleform_Render_ContextImpl_Context_NextCapture(ptr, notify, 0);
}
}   // namespace ns_Scaleform_Render_DrawableImageContext_ExecuteNextCapture

// @f4 0x1422d97a0  Scaleform/render/Render_DrawableImage_Queue.h:159
// Empty stub: returns immediately without touching any state.
void Scaleform_Render_DICommand_ExecuteSW() {
}

// @f4 0x1422d9a30  Scaleform/render/Render_DrawableImage.h:317
void* Scaleform_Render_DrawableImage_GetAsImage(void* value)
{
    return value;
}

// @f4 0x1422d9a40  Scaleform/render/Render_DrawableImage_Queue.h:514
namespace ns_Scaleform_Render_DICommand_ApplyFilter_GetCPUCaps {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int Scaleform_Render_DICommand_ApplyFilter_GetCPUCaps();
};

int BGSActionData::Scaleform_Render_DICommand_ApplyFilter_GetCPUCaps() {
    return 0;
}
}   // namespace ns_Scaleform_Render_DICommand_ApplyFilter_GetCPUCaps

// @f4 0x1422d9a50  Scaleform/render/Render_DrawableImage_Queue.h:424
// Slot 60 of NiFloatInterpolator (RTTI): always returns true.
int Scaleform_Render_DICommand_Clear_GetCPUCaps()
{
    return 1;
}

// @f4 0x1422d9a60  Scaleform/render/Render_DrawableImage_Queue.h:629
namespace ns_Scaleform_Render_DICommand_ColorTransform_GetCPUCaps {
namespace Scaleform { namespace Render {
struct DICommand {
    virtual ~DICommand();
    virtual unsigned GetCPUCaps() const;
};
template <class T>
struct DICommand_SourceRectImpl : public DICommand {
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};
struct DICommand_ColorTransform : public DICommand_SourceRectImpl<DICommand_ColorTransform> {
    virtual unsigned GetCPUCaps() const;
};
}}

// src: PC_PDB_2019 0x1422d9a60
unsigned Scaleform::Render::DICommand_ColorTransform::GetCPUCaps() const {
    return 1;
}
}   // namespace ns_Scaleform_Render_DICommand_ColorTransform_GetCPUCaps

// @f4 0x1422d9a70  Scaleform/render/Render_DrawableImage_Queue.h:651
// Slot 60 of NiFloatInterpolator (RTTI): always returns true.
int Scaleform_Render_DICommand_Compare_GetCPUCaps()
{
    return 1;
}

// @f4 0x1422d9a80  Scaleform/render/Render_DrawableImage_Queue.h:566
// Slot 60 of NiFloatInterpolator (RTTI): always returns true.
int Scaleform_Render_DICommand_CopyChannel_GetCPUCaps()
{
    return 1;
}

// @f4 0x1422d9a90  Scaleform/render/Render_DrawableImage_Queue.h:593
// Slot 60 of NiFloatInterpolator (RTTI): always returns true.
int Scaleform_Render_DICommand_CopyPixels_GetCPUCaps()
{
    return 1;
}

// @f4 0x1422d9aa0  Scaleform/render/Render_DrawableImage_Queue.h:407
namespace ns_Scaleform_Render_DICommand_CreateTexture_GetCPUCaps {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int Scaleform_Render_DICommand_CreateTexture_GetCPUCaps();
};

int BGSActionData::Scaleform_Render_DICommand_CreateTexture_GetCPUCaps() {
    return 0;
}
}   // namespace ns_Scaleform_Render_DICommand_CreateTexture_GetCPUCaps

// @f4 0x1422d9ab0  Scaleform/render/Render_DrawableImage_Queue.h:538
namespace ns_Scaleform_Render_DICommand_Draw_GetCPUCaps {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int Scaleform_Render_DICommand_Draw_GetCPUCaps();
};

int BGSActionData::Scaleform_Render_DICommand_Draw_GetCPUCaps() {
    return 0;
}
}   // namespace ns_Scaleform_Render_DICommand_Draw_GetCPUCaps

// @f4 0x1422d9ac0  Scaleform/render/Render_DrawableImage_Queue.h:668
// Slot 60 of NiFloatInterpolator (RTTI): always returns true.
int Scaleform_Render_DICommand_FillRect_GetCPUCaps()
{
    return 1;
}

// @f4 0x1422d9ad0  Scaleform/render/Render_DrawableImage_Queue.h:687
// Slot 60 of NiFloatInterpolator (RTTI): always returns true.
int Scaleform_Render_DICommand_FloodFill_GetCPUCaps()
{
    return 1;
}

// @f4 0x1422d9ae0  Scaleform/render/Render_DrawableImage_Queue.h:710
namespace ns_Scaleform_Render_DICommand_GetColorBoundsRect_GetCPUCaps {
namespace Scaleform { namespace Render {
class DICommand_GetPixels { public: virtual unsigned int GetCPUCaps() const; };
// src: PC_PDB_2019 0x1422d9ae0
unsigned int DICommand_GetPixels::GetCPUCaps() const { return 0x31; }
} }
}   // namespace ns_Scaleform_Render_DICommand_GetColorBoundsRect_GetCPUCaps

// @f4 0x1422d9af0  Scaleform/render/Render_DrawableImage_Queue.h:729
namespace ns_Scaleform_Render_DICommand_GetPixel32_GetCPUCaps {
namespace Scaleform { namespace Render {
class DICommand_GetPixel32 { public: virtual unsigned int GetCPUCaps() const; };
// src: PC_PDB_2019 0x1422d9af0
unsigned int DICommand_GetPixel32::GetCPUCaps() const { return 0x31; }
} }
}   // namespace ns_Scaleform_Render_DICommand_GetPixel32_GetCPUCaps

// @f4 0x1422d9b00  Scaleform/render/Render_DrawableImage_Queue.h:756
namespace ns_Scaleform_Render_DICommand_GetPixels_GetCPUCaps {
namespace Scaleform
{
namespace Render
{

// Hit-test command of the drawable-image command queue; declares only what this file needs.
struct DICommand_HitTest
{
    virtual unsigned int GetCPUCaps() const;
};

} // namespace Render
} // namespace Scaleform

// src: PC_PDB_2019 0x1422d9b00
unsigned int Scaleform::Render::DICommand_HitTest::GetCPUCaps() const
{
    return 0x31;
}
}   // namespace ns_Scaleform_Render_DICommand_GetPixels_GetCPUCaps

// @f4 0x1422d9b10  Scaleform/render/Render_DrawableImage_Queue.h:774
// src: PC_PDB_2019 0x1422d9b10
// Returns the CPU capability mask (constant for this build).
unsigned int Scaleform_Render_DICommand_Histogram_GetCPUCaps()
{
    return 0x31u;
}

// @f4 0x1422d9b20  Scaleform/render/Render_DrawableImage_Queue.h:814
// src: PC_PDB_2019 0x1422d9b20
// Scaleform::Render::DICommand_Noise::GetCPUCaps() const
unsigned int Scaleform_Render_DICommand_HitTest_GetCPUCaps()
{
    return 0x31u;
}

// @f4 0x1422d9b30  Scaleform/render/Render_DrawableImage_Queue.h:836
// Slot 60 of NiFloatInterpolator (RTTI): always returns true.
int Scaleform_Render_DICommand_Merge_GetCPUCaps()
{
    return 1;
}

// @f4 0x1422d9b40  Scaleform/render/Render_DrawableImage_Queue.h:857
// Slot 60 of NiFloatInterpolator (RTTI): always returns true.
int Scaleform_Render_DICommand_Noise_GetCPUCaps()
{
    return 1;
}

// @f4 0x1422d9b50  Scaleform/render/Render_DrawableImage_Queue.h:906
// Slot 60 of NiFloatInterpolator (RTTI): always returns true.
int Scaleform_Render_DICommand_PaletteMap_GetCPUCaps()
{
    return 1;
}

// @f4 0x1422d9b60  Scaleform/render/Render_DrawableImage_Queue.h:951
// Slot 60 of NiFloatInterpolator (RTTI): always returns true.
int Scaleform_Render_DICommand_PerlinNoise_GetCPUCaps()
{
    return 1;
}

// @f4 0x1422d9b70  Scaleform/render/Render_DrawableImage_Queue.h:983
// src: PC_PDB_2019 0x1422d9b70
// Returns the CPU capability mask reported by the pixel-dissolve draw command.
unsigned int Scaleform_Render_DICommand_PixelDissolve_GetCPUCaps()
{
    return 0x11u;
}

// @f4 0x1422d9b80  Scaleform/render/Render_DrawableImage_Queue.h:1049
// Slot 60 of NiFloatInterpolator (RTTI): always returns true.
int Scaleform_Render_DICommand_Scroll_GetCPUCaps()
{
    return 1;
}

// @f4 0x1422d9b90  Scaleform/render/Render_DrawableImage_Queue.h:1004
// Slot 60 of NiFloatInterpolator (RTTI): always returns true.
int Scaleform_Render_DICommand_SetPixel32_GetCPUCaps()
{
    return 1;
}

// @f4 0x1422d9ba0  Scaleform/render/Render_DrawableImage_Queue.h:1030
// Scaleform::Render::DICommand_Threshold::GetCPUCaps
// Returns the CPU capability mask reported to the Scaleform renderer.
unsigned int Scaleform_Render_DICommand_SetPixels_GetCPUCaps() // src: PC_PDB_2019 0x1422d9ba0
{
    return 0x11;
}

// @f4 0x1422d9bb0  Scaleform/render/Render_DrawableImage_Queue.h:1072
// Slot 60 of NiFloatInterpolator (RTTI): always returns true.
int Scaleform_Render_DICommand_Threshold_GetCPUCaps()
{
    return 1;
}

// @f4 0x1422d9bc0  Scaleform/kernel/sf_array.h:100
uint64_t Scaleform_ArrayDataBase_GetCapacity_TreeRoot(Scaleform_ArrayDataBase_GetCapacity_ButtonActionBase_Object *object)
{
    return object->unk10;
}

// @f4 0x1422d9d40  Scaleform/render/Render_DrawableImage.h:306
struct Record
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    unsigned __int64 unk20;
    unsigned __int64 unk28;
    unsigned __int64 unk30;
    int value;
};
int Scaleform_Render_DrawableImage_GetFormat(const Record* record)
{
    return record->value;
}

// @f4 0x1422d9d50  Scaleform/render/Render_HAL.h:693
namespace ns_Scaleform_Render_HAL_GetHALState {
// src: PC_PDB_2019 0x1422d9d50
namespace Scaleform {
namespace Render {
class HAL {
public:
    unsigned int GetHALState() const;
};
}
}

unsigned int Scaleform::Render::HAL::GetHALState() const
{
    return *reinterpret_cast<const unsigned int*>(reinterpret_cast<const char*>(this) + 0x10);
}
}   // namespace ns_Scaleform_Render_HAL_GetHALState

// @f4 0x1422d9d60  Scaleform/render/Render_DrawableImage.h:305
namespace ns_Scaleform_Render_DrawableImage_GetImageType {
namespace Scaleform {
namespace Render {

class DrawableImage
{
public:
    virtual unsigned int GetMipmapCount() const;
};

// src: PC_PDB_2019 0x1422d9d60
unsigned int DrawableImage::GetMipmapCount() const
{
    return 6;
}

} // namespace Render
} // namespace Scaleform
}   // namespace ns_Scaleform_Render_DrawableImage_GetImageType

// @f4 0x1422d9d70  Scaleform/render/Render_DrawableImage.h:309
// Slot 60 of NiFloatInterpolator (RTTI): always returns true.
int Scaleform_Render_DrawableImage_GetMipmapCount()
{
    return 1;
}

// @f4 0x1422d9ef0  Scaleform/render/Render_DrawableImage.cpp:832
namespace ns_Scaleform_Render_DrawableImage_GetPixel {
struct Object;

struct Object
{
    uint8_t pad0[0x3];
    unsigned char m3; // +0x3
};

void Scaleform_Render_DrawableImage_GetPixel32(void*, void*);

void* Scaleform_Render_DrawableImage_GetPixel(void* apArg1, Object* apArg2)
{
    Scaleform_Render_DrawableImage_GetPixel32(apArg1, apArg2);
    apArg2->m3 = 0;
    return apArg2;
}
}   // namespace ns_Scaleform_Render_DrawableImage_GetPixel

// @f4 0x1422da0d0  Scaleform/render/Render_DrawableImage.cpp:59
namespace ns_Scaleform_Render_DrawableImageContext_GetRenderInterfacesRT {
struct ThreadCommandQueue {
    virtual void unk00();
    virtual void PushThreadCommand();
    virtual void GetRenderInterfaces();
};

struct DrawableImageContext {
    uint8_t unk000[0x150];
    ThreadCommandQueue* pRTCommandQueue;
    uint8_t unk158[0x48];
    void* IDefaults_pTextureManager;
    void* IDefaults_pHAL;
    void* IDefaults_pRenderer2D;
    void* IDefaults_RenderThreadID;
};

struct Interfaces {
    void* pTextureManager;
    void* pHAL;
    void* pRenderer2D;
    void* RenderThreadID;
};

void Scaleform_Render_DrawableImageContext_GetRenderInterfacesRT(DrawableImageContext* source, Interfaces* p)
{
    source->pRTCommandQueue->GetRenderInterfaces();

    if (source->IDefaults_pTextureManager != 0)
        p->pTextureManager = source->IDefaults_pTextureManager;
    if (source->IDefaults_pHAL != 0)
        p->pHAL = source->IDefaults_pHAL;
    if (source->IDefaults_pRenderer2D != 0)
        p->pRenderer2D = source->IDefaults_pRenderer2D;
    if (source->IDefaults_RenderThreadID != 0)
        p->RenderThreadID = source->IDefaults_RenderThreadID;
}
}   // namespace ns_Scaleform_Render_DrawableImageContext_GetRenderInterfacesRT

// @f4 0x1422da140  Scaleform/render/Render_DrawableImage.h:171
namespace ns_Scaleform_Render_DrawableImage_GetRenderTarget {
struct DrawableImage;

struct DrawableImage
{
    uint8_t pad0[0xb8];
    void* mb8; // +0xb8
};


void* Scaleform_Render_DrawableImage_GetRenderTarget(DrawableImage* apArg1)
{
    return apArg1->mb8;
}
}   // namespace ns_Scaleform_Render_DrawableImage_GetRenderTarget

// @f4 0x1422da150  Scaleform/render/Render_DrawableImage_Queue.h:500
// BGSAIWorldLocation virtual slot 20: the base location always reports false.
bool Scaleform_Render_DICommand_SourceRectImpl_GetRequireSourceRead_DICommand_ApplyFilter()
{
    return false;
}

// @f4 0x1422da160  Scaleform/render/Render_DrawableImage_Queue.h:500
// BGSAIWorldLocation virtual slot 20: the base location always reports false.
bool Scaleform_Render_DICommand_SourceRectImpl_GetRequireSourceRead_DICommand_ColorTransform()
{
    return false;
}

// @f4 0x1422da170  Scaleform/render/Render_DrawableImage_Queue.h:500
// BGSAIWorldLocation virtual slot 20: the base location always reports false.
bool Scaleform_Render_DICommand_SourceRectImpl_GetRequireSourceRead_DICommand_Compare()
{
    return false;
}

// @f4 0x1422da180  Scaleform/render/Render_DrawableImage_Queue.h:500
// BGSAIWorldLocation virtual slot 20: the base location always reports false.
bool Scaleform_Render_DICommand_SourceRectImpl_GetRequireSourceRead_DICommand_CopyChannel()
{
    return false;
}

// @f4 0x1422da190  Scaleform/render/Render_DrawableImage_Queue.h:500
// BGSAIWorldLocation virtual slot 20: the base location always reports false.
bool Scaleform_Render_DICommand_SourceRectImpl_GetRequireSourceRead_DICommand_CopyPixels()
{
    return false;
}

// @f4 0x1422da1a0  Scaleform/render/Render_DrawableImage_Queue.h:500
// BGSAIWorldLocation virtual slot 20: the base location always reports false.
bool Scaleform_Render_DICommand_SourceRectImpl_GetRequireSourceRead_DICommand_Merge()
{
    return false;
}

// @f4 0x1422da1b0  Scaleform/render/Render_DrawableImage_Queue.h:500
// BGSAIWorldLocation virtual slot 20: the base location always reports false.
bool Scaleform_Render_DICommand_SourceRectImpl_GetRequireSourceRead_DICommand_PaletteMap()
{
    return false;
}

// @f4 0x1422da1c0  Scaleform/render/Render_DrawableImage_Queue.h:500
// BGSAIWorldLocation virtual slot 20: the base location always reports false.
bool Scaleform_Render_DICommand_SourceRectImpl_GetRequireSourceRead_DICommand_Scroll()
{
    return false;
}

// @f4 0x1422da1d0  Scaleform/render/Render_DrawableImage_Queue.h:500
// BGSAIWorldLocation virtual slot 20: the base location always reports false.
bool Scaleform_Render_DICommand_SourceRectImpl_GetRequireSourceRead_DICommand_Threshold()
{
    return false;
}

// @f4 0x1422da1e0  Scaleform/render/Render_DrawableImage_Queue.h:520
// BGSAIWorldLocation virtual slot 20: the base location always reports false.
bool Scaleform_Render_DICommand_ApplyFilter_GetRequireSourceRead()
{
    return false;
}

// @f4 0x1422da1f0  Scaleform/render/Render_DrawableImage_Queue.h:631
// Constant affirmative answer for the interior-cell world location query.
bool Scaleform_Render_DICommand_ColorTransform_GetRequireSourceRead()
{
    return true;
}

// @f4 0x1422da200  Scaleform/render/Render_DrawableImage_Queue.h:653
namespace ns_Scaleform_Render_DICommand_Compare_GetRequireSourceRead {
// src: PC_PDB_2019 0x1422da200
// A compare command needs its source image read for the blend stage when the
// image it samples is one of the two images taking part in the comparison.


namespace Scaleform { namespace Render {

class Image
{
public:
    virtual ~Image();
};

class DrawableImage : public Image
{
public:
    virtual ~DrawableImage();
};

// Smart pointer: the wrapped object sits at offset 0.
template<class T>
class Ptr
{
public:
    T* pObject;                          // 0x00
    operator T*() const { return pObject; }
};

class DICommand_SourceRectImpl
{
public:
    DrawableImage* pSource;              // 0x08
    DrawableImage* pImage;               // 0x10
    int            iRectLeft;            // 0x18
    int            iRectTop;             // 0x1c
    int            iRectRight;           // 0x20
    int            iRectBottom;          // 0x24
    int            iUnknown28;           // 0x28
    int            iUnknown2c;           // 0x2c
};

class DICommand_Compare : public DICommand_SourceRectImpl
{
public:
    virtual bool GetRequireSourceRead() const;

    Ptr<DrawableImage> pImageCompare1;   // 0x30
};

bool DICommand_Compare::GetRequireSourceRead() const
{
    return pImage == pSource || pImageCompare1 == pSource;
}

}} // namespace Scaleform::Render
}   // namespace ns_Scaleform_Render_DICommand_Compare_GetRequireSourceRead

// @f4 0x1422da220  Scaleform/render/Render_DrawableImage_Queue.h:569
// Constant affirmative answer for the interior-cell world location query.
bool Scaleform_Render_DICommand_CopyChannel_GetRequireSourceRead()
{
    return true;
}

// @f4 0x1422da230  Scaleform/render/Render_DrawableImage_Queue.h:600
// Constant affirmative answer for the interior-cell world location query.
bool Scaleform_Render_DICommand_CopyPixels_GetRequireSourceRead()
{
    return true;
}

// @f4 0x1422da240  Scaleform/render/Render_DrawableImage_Queue.h:838
// Constant affirmative answer for the interior-cell world location query.
bool Scaleform_Render_DICommand_Merge_GetRequireSourceRead()
{
    return true;
}

// @f4 0x1422da250  Scaleform/render/Render_DrawableImage_Queue.h:908
namespace ns_Scaleform_Render_DICommand_PaletteMap_GetRequireSourceRead {
struct DICommand_PaletteMap;

struct DICommand_PaletteMap
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
    void* m10; // +0x10
};


bool Scaleform_Render_DICommand_PaletteMap_GetRequireSourceRead(DICommand_PaletteMap* apArg1)
{
    return (apArg1->m8 == apArg1->m10);
}
}   // namespace ns_Scaleform_Render_DICommand_PaletteMap_GetRequireSourceRead

// @f4 0x1422da260  Scaleform/render/Render_DrawableImage_Queue.h:1052
// Constant affirmative answer for the interior-cell world location query.
bool Scaleform_Render_DICommand_Scroll_GetRequireSourceRead()
{
    return true;
}

// @f4 0x1422da270  Scaleform/render/Render_DrawableImage_Queue.h:1074
struct Obj
{
    char pad[64];
    unsigned char f;
};

unsigned char Scaleform_Render_DICommand_Threshold_GetRequireSourceRead(Obj* p)
{
    return p->f;
}

// @f4 0x1422da280  Scaleform/kernel/sf_array.h:451
class EnchantmentItem;

// src: RTTI ?$ConcreteFormFactory@VEnchantmentItem@@$0BI@ ($0BI@ = 0x18 = 24).
// The factory is polymorphic, so the vtable pointer occupies offset 0 and the
// form it hands out lives in the pointer at offset 8.
template <class T, int FormType>
class ConcreteFormFactory
{
public:
    virtual ~ConcreteFormFactory();
    virtual void *Scaleform_ArrayBase_GetSize_TreeRoot();

    void *form;
};

void *ConcreteFormFactory<EnchantmentItem, 24>::Scaleform_ArrayBase_GetSize_TreeRoot()
{
    return form;
}

// @f4 0x1422da290  Scaleform/render/Render_DrawableImage_Queue.h:183
namespace ns_Scaleform_Render_DICommandImpl_GetSize_DICommand_Clear {
namespace Scaleform { namespace Render {
class DICommand_Draw; class DICommand;
template<class Command,class Base> class DICommandImpl { public: virtual unsigned int GetSize() const; };
// src: PC_PDB_2019 0x1422da290
template<> unsigned int DICommandImpl<DICommand_Draw,DICommand>::GetSize() const { return 24; }
} }
}   // namespace ns_Scaleform_Render_DICommandImpl_GetSize_DICommand_Clear

// @f4 0x1422da2a0  Scaleform/render/Render_DrawableImage_Queue.h:183
namespace ns_Scaleform_Render_DICommandImpl_GetSize_DICommand_CreateTexture {
namespace Scaleform { namespace Render {

struct DICommand_CreateTexture {};

struct DICommand
{
    virtual ~DICommand() {}
    virtual unsigned int GetSize() const = 0;
};

template <typename T, typename Base>
class DICommandImpl : public Base
{
public:
    // src: PC_PDB_2019 0x1422da2a0
    virtual unsigned int GetSize() const;
};

template <typename T, typename Base>
unsigned int DICommandImpl<T, Base>::GetSize() const
{
    return 16u;
}

template class DICommandImpl<DICommand_CreateTexture, DICommand>;

} }
}   // namespace ns_Scaleform_Render_DICommandImpl_GetSize_DICommand_CreateTexture

// @f4 0x1422da2b0  Scaleform/render/Render_DrawableImage_Queue.h:183
namespace ns_Scaleform_Render_DICommandImpl_GetSize_DICommand_Draw {
namespace Scaleform {
namespace Render {

struct DICommand
{
    virtual unsigned int GetSize() const = 0;
};

struct DICommand_FloodFill : DICommand
{
};

template <typename T, typename Base>
struct DICommandImpl : Base
{
    virtual unsigned int GetSize() const;
};

// src: PC_PDB_2019 0x1422da2b0
unsigned int DICommandImpl<DICommand_FloodFill, DICommand>::GetSize() const
{
    return 0x30;
}

} // namespace Render
} // namespace Scaleform
}   // namespace ns_Scaleform_Render_DICommandImpl_GetSize_DICommand_Draw

// @f4 0x1422da2c0  Scaleform/render/Render_DrawableImage_Queue.h:183
namespace ns_Scaleform_Render_DICommandImpl_GetSize_DICommand_FillRect {
namespace Scaleform { namespace Render {
class DICommand_FillRect; class DICommand;
template<class Command,class Base> class DICommandImpl { public: virtual unsigned int GetSize() const; };
// src: PC_PDB_2019 0x1422da2c0
template<> unsigned int DICommandImpl<DICommand_FillRect,DICommand>::GetSize() const { return 40; }
} }
}   // namespace ns_Scaleform_Render_DICommandImpl_GetSize_DICommand_FillRect

// @f4 0x1422da2d0  Scaleform/render/Render_DrawableImage_Queue.h:183
// Size in bytes of a DICommand_GetPixel32 command record.
unsigned int Scaleform_Render_DICommandImpl_GetSize_DICommand_FloodFill()
{
    return 0x20u;
}

// @f4 0x1422da2e0  Scaleform/render/Render_DrawableImage_Queue.h:183
namespace ns_Scaleform_Render_DICommandImpl_GetSize_DICommand_GetColorBoundsRect {
namespace Scaleform { namespace Render {
class DICommand_GetColorBoundsRect; class DICommand;
template<class Command,class Base> class DICommandImpl { public: virtual unsigned int GetSize() const; };
// src: PC_PDB_2019 0x1422da2e0
template<> unsigned int DICommandImpl<DICommand_GetColorBoundsRect,DICommand>::GetSize() const { return 40; }
} }
}   // namespace ns_Scaleform_Render_DICommandImpl_GetSize_DICommand_GetColorBoundsRect

// @f4 0x1422da2f0  Scaleform/render/Render_DrawableImage_Queue.h:183
// Scaleform_Render_DICommandImpl_GetSize_DICommand_GetPixel32: returns the fixed size of the command record.
// src: PC_PDB_2019 0x1422da2f0
unsigned int Scaleform_Render_DICommandImpl_GetSize_DICommand_GetPixel32()
{
    return 0x20;
}

// @f4 0x1422da300  Scaleform/render/Render_DrawableImage_Queue.h:183
unsigned int Scaleform_Render_DICommandImpl_GetSize_DICommand_GetPixels()
{
    return 0x30u;
}

// @f4 0x1422da310  Scaleform/render/Render_DrawableImage_Queue.h:183
// Scaleform::Render::DICommandImpl<Scaleform::Render::DICommand_Noise,
// Scaleform::Render::DICommand>::GetSize() const
// Returns the fixed command size (0x28 bytes).
// src: PC_PDB_2019 0x1422da310
unsigned int Scaleform_Render_DICommandImpl_GetSize_DICommand_Histogram()
{
    return 40u;
}

// @f4 0x1422da320  Scaleform/render/Render_DrawableImage_Queue.h:183
unsigned int Scaleform_Render_DICommandImpl_GetSize_DICommand_HitTest()
{
    return 0x48u;
}

// @f4 0x1422da330  Scaleform/render/Render_DrawableImage_Queue.h:183
// 6 bytes: mov eax, 0x28; ret. Returns the fixed command size.
unsigned int Scaleform_Render_DICommandImpl_GetSize_DICommand_Noise()
{
    return 40u;
}

// @f4 0x1422da340  Scaleform/render/Render_DrawableImage_Queue.h:183
namespace ns_Scaleform_Render_DICommandImpl_GetSize_DICommand_PerlinNoise {
namespace Scaleform { namespace Render {
class DICommand_PerlinNoise; class DICommand;
template<class Command,class Base> class DICommandImpl { public: virtual unsigned int GetSize() const; };
// src: PC_PDB_2019 0x1422da340
template<> unsigned int DICommandImpl<DICommand_PerlinNoise,DICommand>::GetSize() const { return 176; }
} }
}   // namespace ns_Scaleform_Render_DICommandImpl_GetSize_DICommand_PerlinNoise

// @f4 0x1422da350  Scaleform/render/Render_DrawableImage_Queue.h:183
namespace ns_Scaleform_Render_DICommandImpl_GetSize_DICommand_PixelDissolve {
namespace Scaleform {
namespace Render {

struct DICommand {
    virtual ~DICommand();
};

struct DICommand_SetPixels : DICommand {
};

template <typename T, typename B>
class DICommandImpl : public B {
public:
    virtual unsigned int GetSize() const;
};

} // namespace Render
} // namespace Scaleform

// src: PC_PDB_2019 0x1422da350
unsigned int Scaleform::Render::DICommandImpl<Scaleform::Render::DICommand_SetPixels,
                                              Scaleform::Render::DICommand>::GetSize() const
{
    return 0x48u;
}
}   // namespace ns_Scaleform_Render_DICommandImpl_GetSize_DICommand_PixelDissolve

// @f4 0x1422da360  Scaleform/render/Render_DrawableImage_Queue.h:183
// src: PC_PDB_2019 0x1422da360
// Scaleform::Render::DICommandImpl<Scaleform::Render::DICommand_SetPixel32,Scaleform::Render::DICommand>::GetSize() const
unsigned int Scaleform_Render_DICommandImpl_GetSize_DICommand_SetPixel32()
{
    return 32u;
}

// @f4 0x1422da370  Scaleform/render/Render_DrawableImage_Queue.h:183
namespace ns_Scaleform_Render_DICommandImpl_GetSize_DICommand_SetPixels {
namespace Scaleform { namespace Render {
class DICommand_ColorTransform;
template<class Command> class DICommand_SourceRectImpl { public: virtual unsigned int GetSize() const; };
// src: PC_PDB_2019 0x1422da370
template<> unsigned int DICommand_SourceRectImpl<DICommand_ColorTransform>::GetSize() const { return 48; }
} }
}   // namespace ns_Scaleform_Render_DICommandImpl_GetSize_DICommand_SetPixels

// @f4 0x1422da380  Scaleform/render/Render_DrawableImage_Queue.h:471
// Returns the size reported by the source-rectangle command.
unsigned int Scaleform_Render_DICommand_SourceRectImpl_GetSize_DICommand_ApplyFilter()
{
    return 0x38;
}

// @f4 0x1422da390  Scaleform/render/Render_DrawableImage_Queue.h:471
namespace ns_Scaleform_Render_DICommand_SourceRectImpl_GetSize_DICommand_ColorTransform {
namespace Scaleform {
namespace Render {

struct DICommand_CopyChannel {};

template <class Channel>
struct DICommand_SourceRectImpl {
    virtual unsigned int GetSize() const;
};

// src: PC_PDB_2019 0x1422da390
unsigned int DICommand_SourceRectImpl<DICommand_CopyChannel>::GetSize() const {
    return 0x50;
}

} // namespace Render
} // namespace Scaleform
}   // namespace ns_Scaleform_Render_DICommand_SourceRectImpl_GetSize_DICommand_ColorTransform

// @f4 0x1422da3a0  Scaleform/render/Render_DrawableImage_Queue.h:471
// Scaleform_Render_DICommand_SourceRectImpl_GetSize_DICommand_Compare: returns the size of a DICommand_SourceRectImpl draw command.
// src: PC_PDB_2019 0x1422da3a0
unsigned int Scaleform_Render_DICommand_SourceRectImpl_GetSize_DICommand_Compare()
{
    return 0x38;
}

// @f4 0x1422da3b0  Scaleform/render/Render_DrawableImage_Queue.h:471
namespace ns_Scaleform_Render_DICommand_SourceRectImpl_GetSize_DICommand_CopyChannel {
namespace Scaleform { namespace Render {
class DICommand_Merge;
template<class Command> class DICommand_SourceRectImpl { public: virtual unsigned int GetSize() const; };
// src: PC_PDB_2019 0x1422da3b0
template<> unsigned int DICommand_SourceRectImpl<DICommand_Merge>::GetSize() const { return 56; }
} }
}   // namespace ns_Scaleform_Render_DICommand_SourceRectImpl_GetSize_DICommand_CopyChannel

// @f4 0x1422da3c0  Scaleform/render/Render_DrawableImage_Queue.h:471
// Scaleform::Render::DICommand_SourceRectImpl<Scaleform::Render::DICommand_CopyPixels>::GetSize
// Returns the fixed byte size of this draw-image command (0x48).
// src: PC_PDB_2019 0x1422da3c0
unsigned int Scaleform_Render_DICommand_SourceRectImpl_GetSize_DICommand_CopyPixels()
{
    return 0x48u;
}

// @f4 0x1422da3d0  Scaleform/render/Render_DrawableImage_Queue.h:471
namespace ns_Scaleform_Render_DICommand_SourceRectImpl_GetSize_DICommand_Merge {
namespace Scaleform {
namespace Render {

struct DICommand_Scroll {
    uint8_t data[0x40];
};

template <typename T>
struct DICommand_SourceRectImpl {
    virtual unsigned int GetSize() const;
};

// src: PC_PDB_2019 0x1422da3d0
template <typename T>
unsigned int DICommand_SourceRectImpl<T>::GetSize() const {
    return sizeof(T);
}

template unsigned int DICommand_SourceRectImpl<DICommand_Scroll>::GetSize() const;

}  // namespace Render
}  // namespace Scaleform
}   // namespace ns_Scaleform_Render_DICommand_SourceRectImpl_GetSize_DICommand_Merge

// @f4 0x1422da3e0  Scaleform/render/Render_DrawableImage_Queue.h:471
// src: PC_PDB_2019 0x1422da3e0
// Scaleform::Render::DICommand_SourceRectImpl<Scaleform::Render::DICommand_PaletteMap>::GetSize() const
// Virtual accessor returning the (constant) command size.
unsigned int Scaleform_Render_DICommand_SourceRectImpl_GetSize_DICommand_PaletteMap()
{
    return 0x40;
}

// @f4 0x1422da3f0  Scaleform/render/Render_DrawableImage_Queue.h:471
namespace ns_Scaleform_Render_DICommand_SourceRectImpl_GetSize_DICommand_Scroll {
namespace Scaleform { namespace Render {
class DICommand_Threshold;
template<class Command> class DICommand_SourceRectImpl { public: virtual unsigned int GetSize() const; };
// src: PC_PDB_2019 0x1422da3f0
template<> unsigned int DICommand_SourceRectImpl<DICommand_Threshold>::GetSize() const { return 56; }
} }
}   // namespace ns_Scaleform_Render_DICommand_SourceRectImpl_GetSize_DICommand_Scroll

// @f4 0x1422da400  Scaleform/render/Render_DrawableImage_Queue.h:471
namespace ns_Scaleform_Render_DICommand_SourceRectImpl_GetSize_DICommand_Threshold {
namespace Scaleform {
namespace Render {

struct DICommand_Threshold {};

struct DICommand_SourceRect {
    unsigned char data[48];
};

template <class T>
struct DICommand_SourceRectImpl : DICommand_SourceRect {
    virtual unsigned int GetSize() const;
};

// src: PC_PDB_2019 0x1422da400
unsigned int DICommand_SourceRectImpl<DICommand_Threshold>::GetSize() const {
    return 72u;
}

} // namespace Render
} // namespace Scaleform
}   // namespace ns_Scaleform_Render_DICommand_SourceRectImpl_GetSize_DICommand_Threshold

// @f4 0x1422da410  Scaleform/render/Render_DrawableImage.h:308
namespace ns_Scaleform_Render_DrawableImage_GetSize {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x3c];
    int m3c; // +0x3c
    int m40; // +0x40
};

struct Object2
{
    int m0; // +0x0
    int m4; // +0x4
};


Object2* Scaleform_Render_DrawableImage_GetSize(Object* apArg1, Object2* apArg2)
{
    apArg2->m0 = apArg1->m3c;
    apArg2->m4 = apArg1->m40;
    return apArg2;
}
}   // namespace ns_Scaleform_Render_DrawableImage_GetSize

// @f4 0x1422da420  Scaleform/render/Render_DrawableImage_Queue.h:145
namespace ns_Scaleform_Render_DICommand_GetSourceImages {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int Scaleform_Render_DICommand_GetSourceImages();
};

int BGSActionData::Scaleform_Render_DICommand_GetSourceImages() {
    return 0;
}
}   // namespace ns_Scaleform_Render_DICommand_GetSourceImages

// @f4 0x1422da430  Scaleform/render/Render_DrawableImage_Queue.h:645
namespace ns_Scaleform_Render_DICommand_Compare_GetSourceImages {
// src: PC_PDB_2019 0x1422da430
// Reports the source images of a drawable-image compare command: the image
// being compared and the image it is compared against, in that order.


namespace Scaleform { namespace Render {

class Image
{
public:
    virtual ~Image();
};

class DrawableImage : public Image
{
public:
    virtual ~DrawableImage();
};

// Smart pointer: the wrapped object sits at offset 0.
template<class T>
class Ptr
{
public:
    T* pObject;                          // 0x00
    operator T*() const { return pObject; }
};

// The source images of one command, filled in by GetSourceImages.
struct DISourceImages
{
    Image* pImages[2];                   // 0x00
};

class DICommand_SourceRectImpl
{
public:
    int    iCommand;                     // 0x08
    int    iFlags;                       // 0x0c
    Ptr<Image> pImage;                   // 0x10
    int    iRectLeft;                    // 0x18
    int    iRectTop;                     // 0x1c
    int    iRectRight;                   // 0x20
    int    iRectBottom;                  // 0x24
    int    iUnknown28;                   // 0x28
    int    iUnknown2c;                   // 0x2c
};

class DICommand_Compare : public DICommand_SourceRectImpl
{
public:
    virtual unsigned int GetSourceImages(DISourceImages* ps) const;

    Ptr<DrawableImage> pImageCompare1;   // 0x30
};

unsigned int DICommand_Compare::GetSourceImages(DISourceImages* ps) const
{
    ps->pImages[0] = pImage;
    ps->pImages[1] = pImageCompare1;
    return 2;
}

}} // namespace Scaleform::Render
}   // namespace ns_Scaleform_Render_DICommand_Compare_GetSourceImages

// @f4 0x1422da450  Scaleform/render/Render_DrawableImage_Queue.h:606
namespace ns_Scaleform_Render_DICommand_CopyPixels_GetSourceImages {
struct DICommand_CopyPixels;
struct DISourceImages;

struct DICommand_CopyPixels
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
    uint8_t pad18[0x18];
    void* m30; // +0x30
};

struct DISourceImages
{
    void* m0; // +0x0
    void* m8; // +0x8
};


int Scaleform_Render_DICommand_CopyPixels_GetSourceImages(DICommand_CopyPixels* apArg1, DISourceImages* ps)
{
    ps->m0 = apArg1->m10;
    if (apArg1->m30 != 0)
    {
        ps->m8 = apArg1->m30;
        return 2;
    }
    return 1;
}
}   // namespace ns_Scaleform_Render_DICommand_CopyPixels_GetSourceImages

// @f4 0x1422da470  Scaleform/render/Render_DrawableImage_Queue.h:804
namespace ns_Scaleform_Render_DICommand_HitTest_GetSourceImages {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

namespace Scaleform {
namespace Render {

struct Image;

struct DISourceImages
{
    Image* unknown000;
};

struct DICommand_HitTest
{
    uint8_t unknown000[0x10];
    Image* SecondImage;

    unsigned int GetSourceImages(DISourceImages* ps) const;
};

unsigned int DICommand_HitTest::GetSourceImages(DISourceImages* ps) const
{
    if (SecondImage != nullptr)
    {
        ps->unknown000 = SecondImage;
        return 1;
    }
    return 0;
}

}
}
}   // namespace ns_Scaleform_Render_DICommand_HitTest_GetSourceImages

// @f4 0x1422da490  Scaleform/render/Render_DrawableImage_Queue.h:977
namespace ns_Scaleform_Render_DICommand_PixelDissolve_GetSourceImages {
struct DICommand_PixelDissolve;
struct DISourceImages;

struct DICommand_PixelDissolve
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
};

struct DISourceImages
{
    void* m0; // +0x0
};


int Scaleform_Render_DICommand_PixelDissolve_GetSourceImages(DICommand_PixelDissolve* apArg1, DISourceImages* ps)
{
    ps->m0 = apArg1->m10;
    return 1;
}
}   // namespace ns_Scaleform_Render_DICommand_PixelDissolve_GetSourceImages

// @f4 0x1422da4a0  Scaleform/render/Render_DrawableImage_Queue.h:447
namespace ns_Scaleform_Render_DICommand_SourceRect_GetSourceImages {
struct DICommand_SourceRect;
struct DISourceImages;

struct DICommand_SourceRect
{
    uint8_t pad0[0x10];
    void* pSource; // +0x10
};

struct DISourceImages
{
    void* m0; // +0x0
};


int Scaleform_Render_DICommand_SourceRect_GetSourceImages(DICommand_SourceRect* apArg1, DISourceImages* ps)
{
    ps->m0 = apArg1->pSource;
    return 1;
}
}   // namespace ns_Scaleform_Render_DICommand_SourceRect_GetSourceImages

// @f4 0x1422da4b0  Scaleform/render/Render_DrawableImage.cpp:417
namespace ns_Scaleform_Render_DrawableImage_GetTexture {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace Scaleform {
namespace Render {

class Texture;
class TextureManager;

class Image
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual int unknown018();
    virtual void unknown020();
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
    virtual Texture* unknown0a8(TextureManager* manager);
};

class DrawableImage
{
public:
    uint8_t unknown000[0x10];
    Texture* texture;
    uint8_t unknown018[0x90];
    Image* image;
};

}
}

Scaleform::Render::Texture* Scaleform_Render_DrawableImage_GetTexture(Scaleform::Render::DrawableImage* object, Scaleform::Render::TextureManager* pmanager)
{
    if (object->image != NULL && object->image->unknown018() != 0 && object->image->unknown018() != 7)
        return object->image->unknown0a8(pmanager);
    return object->texture;
}
}   // namespace ns_Scaleform_Render_DrawableImage_GetTexture

// @f4 0x1422da520  Scaleform/render/Render_DrawableImage_Queue.h:513
// Fixed result: always reports four.
int Scaleform_Render_DICommand_ApplyFilter_GetType()
{
    return 4;
}

// @f4 0x1422da530  Scaleform/render/Render_DrawableImage_Queue.h:423
// src: RTTI, NiColorInterpolator, virtual function slot 63.
int Scaleform_Render_DICommand_Clear_GetType()
{
    return 3;
}

// @f4 0x1422da540  Scaleform/render/Render_DrawableImage_Queue.h:628
// Virtual slot 1 of CombatBlackboardMember<CombatBlackboardMemberBase, NiPointer<CombatCoverLocation>>:
// a constant accessor returning 8.
int Scaleform_Render_DICommand_ColorTransform_GetType()
{
    return 8;
}

// @f4 0x1422da550  Scaleform/render/Render_DrawableImage_Queue.h:650
// Returns the command type of a compare command.
int Scaleform_Render_DICommand_Compare_GetType()
{
    return 9;
}

// @f4 0x1422da560  Scaleform/render/Render_DrawableImage_Queue.h:565
// src: PC_PDB_2019 0x1422da560
// Scaleform::Render::DICommand_CreateTexture::GetType() const
// Returns the DICommandType constant for a texture-creation command.
unsigned int Scaleform_Render_DICommand_CopyChannel_GetType()
{
    return 6u;
}

// @f4 0x1422da570  Scaleform/render/Render_DrawableImage_Queue.h:592
namespace ns_Scaleform_Render_DICommand_CopyPixels_GetType {
namespace Scaleform { namespace Render {
enum DICommandType { CopyPixels = 7 };
class DICommand_CopyPixels { public: virtual DICommandType GetType() const; };
// src: PC_PDB_2019 0x1422da570
DICommandType DICommand_CopyPixels::GetType() const { return CopyPixels; }
} }
}   // namespace ns_Scaleform_Render_DICommand_CopyPixels_GetType

// @f4 0x1422da580  Scaleform/render/Render_DrawableImage_Queue.h:406
// Scaleform_Render_DICommand_CreateTexture_GetType: 6 bytes, original name
// Scaleform::Render::DICommand_FillRect::GetType (PC_PDB_2019 0x1422da580).
// Returns the DICommandType enum value for a filled-rectangle command.
int Scaleform_Render_DICommand_CreateTexture_GetType()
{
    return 2;
}

// @f4 0x1422da590  Scaleform/render/Render_DrawableImage_Queue.h:537
namespace ns_Scaleform_Render_DICommand_Draw_GetType {
// The command type ids used by the display-list command enum.
enum DICommandType {
    DICT_Draw = 5
};

// Scaleform_Render_DICommand_Draw_GetType: return the command-type id for a draw command.
int Scaleform_Render_DICommand_Draw_GetType()
{
    return DICT_Draw;
}
}   // namespace ns_Scaleform_Render_DICommand_Draw_GetType

// @f4 0x1422da5a0  Scaleform/render/Render_DrawableImage_Queue.h:667
namespace ns_Scaleform_Render_DICommand_FillRect_GetType {
// src: PC_PDB_2019 0x1422da5a0

namespace Scaleform {
namespace Render {

enum DICommandType {
    DICT_GetColorBoundsRect = 10
};

struct DICommand {
    virtual ~DICommand() {}
    virtual DICommandType GetType() const = 0;
};

struct DICommand_GetColorBoundsRect : DICommand {
    unsigned long Mask;
    unsigned long SearchColor;
    bool FindColor;
    void* Result;

    virtual DICommandType GetType() const;
};

DICommandType DICommand_GetColorBoundsRect::GetType() const
{
    return DICT_GetColorBoundsRect;
}

} // namespace Render
} // namespace Scaleform
}   // namespace ns_Scaleform_Render_DICommand_FillRect_GetType

// @f4 0x1422da5b0  Scaleform/render/Render_DrawableImage_Queue.h:686
// Scaleform_Render_DICommand_FloodFill_GetType: virtual getter returning the FloodFill command type constant.
// src: PC_PDB_2019 0x1422da5b0
int Scaleform_Render_DICommand_FloodFill_GetType()
{
    return 0xb;
}

// @f4 0x1422da5c0  Scaleform/render/Render_DrawableImage_Queue.h:709
namespace ns_Scaleform_Render_DICommand_GetColorBoundsRect_GetType {
namespace Scaleform { namespace Render {
enum DICommandType { GetPixels = 12 };
class DICommand_GetPixels { public: virtual DICommandType GetType() const; };
// src: PC_PDB_2019 0x1422da5c0
DICommandType DICommand_GetPixels::GetType() const { return GetPixels; }
} }
}   // namespace ns_Scaleform_Render_DICommand_GetColorBoundsRect_GetType

// @f4 0x1422da5d0  Scaleform/render/Render_DrawableImage_Queue.h:728
namespace ns_Scaleform_Render_DICommand_GetPixel32_GetType {
namespace Scaleform { namespace Render {
enum DICommandType { GetPixel32 = 13 };
class DICommand_GetPixel32 { public: virtual DICommandType GetType() const; };
// src: PC_PDB_2019 0x1422da5d0
DICommandType DICommand_GetPixel32::GetType() const { return GetPixel32; }
} }
}   // namespace ns_Scaleform_Render_DICommand_GetPixel32_GetType

// @f4 0x1422da5e0  Scaleform/render/Render_DrawableImage_Queue.h:755
// Returns the DICommandType value 14 (DICommand_HitTest's command type).
int Scaleform_Render_DICommand_GetPixels_GetType()
{
    return 14;
}

// @f4 0x1422da5f0  Scaleform/render/Render_DrawableImage_Queue.h:773
// Scaleform::Render::DICommand_Histogram::GetType
// Returns the Histogram command type (DICommandType value 15).
// src: PC_PDB_2019 0x1422da5f0
int Scaleform_Render_DICommand_Histogram_GetType()
{
    return 15;
}

// @f4 0x1422da600  Scaleform/render/Render_DrawableImage_Queue.h:813
// Scaleform::Render::DICommand_Noise::GetType returns the DICommandType
// constant for the noise draw command (value 0x10).
int Scaleform_Render_DICommand_HitTest_GetType()
{
    return 0x10;
}

// @f4 0x1422da610  Scaleform/render/Render_DrawableImage_Queue.h:835
namespace ns_Scaleform_Render_DICommand_Merge_GetType {
// src: PC_PDB_2019 0x1422da610
// Scaleform::Render::DICommand_Merge::GetType
enum DICommandType {
    DICT_Merge = 0x11
};

DICommandType Scaleform_Render_DICommand_Merge_GetType()
{
    return DICT_Merge;
}
}   // namespace ns_Scaleform_Render_DICommand_Merge_GetType

// @f4 0x1422da620  Scaleform/render/Render_DrawableImage_Queue.h:856
namespace ns_Scaleform_Render_DICommand_Noise_GetType {
// src: PC_PDB_2019 0x1422da620
// Scaleform::Render::DICommand_PerlinNoise::GetType
enum DICommandType {
    DICT_PerlinNoise = 0x12
};

DICommandType Scaleform_Render_DICommand_Noise_GetType()
{
    return DICT_PerlinNoise;
}
}   // namespace ns_Scaleform_Render_DICommand_Noise_GetType

// @f4 0x1422da630  Scaleform/render/Render_DrawableImage_Queue.h:905
namespace ns_Scaleform_Render_DICommand_PaletteMap_GetType {
namespace Scaleform { namespace Render {
enum DICommandType { PaletteMap = 19 };
class DICommand_PaletteMap { public: virtual DICommandType GetType() const; };
// src: PC_PDB_2019 0x1422da630
DICommandType DICommand_PaletteMap::GetType() const { return PaletteMap; }
} }
}   // namespace ns_Scaleform_Render_DICommand_PaletteMap_GetType

// @f4 0x1422da640  Scaleform/render/Render_DrawableImage_Queue.h:950
namespace ns_Scaleform_Render_DICommand_PerlinNoise_GetType {
// src: PC_PDB_2019 0x1422da640

namespace Scaleform
{
namespace Render
{

enum class DICommandType
{
    Scroll = 0x14,
};

class DICommand_Scroll
{
public:
    virtual DICommandType GetType() const;
};

} // namespace Render
} // namespace Scaleform

Scaleform::Render::DICommandType Scaleform::Render::DICommand_Scroll::GetType() const
{
    return Scaleform::Render::DICommandType::Scroll;
}
}   // namespace ns_Scaleform_Render_DICommand_PerlinNoise_GetType

// @f4 0x1422da650  Scaleform/render/Render_DrawableImage_Queue.h:982
namespace ns_Scaleform_Render_DICommand_PixelDissolve_GetType {
namespace Scaleform {
namespace Render {

enum DICommandType {
    DICT_PixelDissolve = 0x15
};

struct DICommand_PixelDissolve {
    virtual DICommandType GetType() const;
};

} // namespace Render
} // namespace Scaleform

// src: PC_PDB_2019 0x1422da650
Scaleform::Render::DICommandType Scaleform::Render::DICommand_PixelDissolve::GetType() const
{
    return DICT_PixelDissolve;
}
}   // namespace ns_Scaleform_Render_DICommand_PixelDissolve_GetType

// @f4 0x1422da660  Scaleform/render/Render_DrawableImage_Queue.h:1048
namespace ns_Scaleform_Render_DICommand_Scroll_GetType {
namespace Scaleform {
namespace Render {

enum DICommandType {
    DICommandType_SetPixels = 0x18
};

class DICommand_SetPixels {
public:
    virtual DICommandType GetType() const;
};

// src: PC_PDB_2019 0x1422da660
DICommandType DICommand_SetPixels::GetType() const
{
    return DICommandType_SetPixels;
}

} // namespace Render
} // namespace Scaleform
}   // namespace ns_Scaleform_Render_DICommand_Scroll_GetType

// @f4 0x1422da670  Scaleform/render/Render_DrawableImage_Queue.h:1003
namespace ns_Scaleform_Render_DICommand_SetPixel32_GetType {
namespace Scaleform { namespace Render {
enum DICommandType { SetPixel32 = 22 };
class DICommand_SetPixel32 { public: virtual DICommandType GetType() const; };
// src: PC_PDB_2019 0x1422da670
DICommandType DICommand_SetPixel32::GetType() const { return SetPixel32; }
} }
}   // namespace ns_Scaleform_Render_DICommand_SetPixel32_GetType

// @f4 0x1422da680  Scaleform/render/Render_DrawableImage_Queue.h:1029
namespace ns_Scaleform_Render_DICommand_SetPixels_GetType {
namespace Scaleform { namespace Render {
enum DICommandType { Threshold = 23 };
class DICommand_Threshold { public: virtual DICommandType GetType() const; };
// src: PC_PDB_2019 0x1422da680
DICommandType DICommand_Threshold::GetType() const { return Threshold; }
} }
}   // namespace ns_Scaleform_Render_DICommand_SetPixels_GetType

// @f4 0x1422da690  Scaleform/render/Render_DrawableImage_Queue.h:1071
namespace ns_Scaleform_Render_DICommand_Threshold_GetType {
namespace Scaleform {
namespace Render {

enum DICommandType {
    DICommandType_Threshold = 0x19
};

class DICommand_Threshold {
public:
    virtual DICommandType GetType() const;
};

// src: PC_PDB_2019 0x1422da690
DICommandType DICommand_Threshold::GetType() const
{
    return DICommandType_Threshold;
}

} // namespace Render
} // namespace Scaleform
}   // namespace ns_Scaleform_Render_DICommand_Threshold_GetType

// @f4 0x1422da6a0  Scaleform/render/Render_DrawableImage.h:307
namespace ns_Scaleform_Render_DrawableImage_GetUse {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int Scaleform_Render_DrawableImage_GetUse();
};

int BGSActionData::Scaleform_Render_DrawableImage_GetUse() {
    return 0;
}
}   // namespace ns_Scaleform_Render_DrawableImage_GetUse

// @f4 0x1422daf20  Scaleform/render/Render_DrawableImage.cpp:925
namespace ns_Scaleform_Render_DrawableImage_Noise {
struct Context;

struct ContextVtable
{
    void* unk00;
    void* unk08;
    void* unk10;
    uint8_t (*unk18)(Context* context);
};

struct DICommandQueue
{
    uint8_t unk00[0x70];
    uint8_t unk70;
};

struct InnerC
{
    uint8_t unk00[0x93];
    uint8_t flag;
};

struct DrawableImageContext
{
    uint8_t unk00[0x148];
    InnerC* pControlContext;
};

struct DrawableImage
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    uint8_t unk20[0x48];
    DICommandQueue* allocator;
    uint8_t unk58[0x58];
    DrawableImageContext* inner;
};

struct Context
{
    const ContextVtable* header;
    DrawableImage* obj;
    uint32_t a2;
    uint32_t a3;
    uint32_t a4;
    uint32_t a5;
    uint8_t a6;
};

extern uint8_t Scaleform_Render_DICommand_vftable;
extern "C" const ContextVtable Scaleform_Render_DICommand_Noise_vftable;

extern bool Scaleform_Render_DICommand_ExecuteSWOnAddCommand(Context* context, DrawableImage* obj);
void* Scaleform_Render_DICommandQueue_allocCommandFromPage(void*,uint32_t,void*);
void Scaleform_Render_DICommandQueue_ExecuteCommandsAndWait(void*);

void Scaleform_Render_DrawableImage_Noise(DrawableImage* obj, uint32_t randomSeed, uint32_t low, uint32_t high, uint32_t channelMask, bool grayscale)
{
    Context context;
    context.header = reinterpret_cast<const ContextVtable*>(&Scaleform_Render_DICommand_vftable);
    if (obj != 0)
        obj->unk08();
    context.obj = obj;
    context.a5 = channelMask;
    context.header = &Scaleform_Render_DICommand_Noise_vftable;
    context.a6 = grayscale;
    context.a2 = randomSeed;
    context.a3 = low;
    context.a4 = high;

    DrawableImageContext* inner = obj->inner;
    if (inner != 0 && inner->pControlContext != 0)
        inner->pControlContext->flag = 1;

    if (!Scaleform_Render_DICommand_ExecuteSWOnAddCommand(&context, obj))
    {
        DICommandQueue* alloc = obj->allocator;
        Context* entry = (Context*)Scaleform_Render_DICommandQueue_allocCommandFromPage(alloc, 0x28, (void*)&alloc->unk70);
        if (entry != 0)
        {
            entry->header = reinterpret_cast<const ContextVtable*>(&Scaleform_Render_DICommand_vftable);
            if (context.obj != 0)
                context.obj->unk08();
            entry->obj = context.obj;
            entry->header = &Scaleform_Render_DICommand_Noise_vftable;
            entry->a2 = context.a2;
            entry->a3 = context.a3;
            entry->a4 = context.a4;
            entry->a5 = context.a5;
            entry->a6 = context.a6;
        }
        uint8_t flags = context.header->unk18(&context);
        if ((flags & 0x10) != 0)
            Scaleform_Render_DICommandQueue_ExecuteCommandsAndWait(obj->allocator);
    }

    DrawableImage* toRelease = context.obj;
    context.header = reinterpret_cast<const ContextVtable*>(&Scaleform_Render_DICommand_vftable);
    if (toRelease != 0)
        toRelease->unk10();
}
}   // namespace ns_Scaleform_Render_DrawableImage_Noise

// @f4 0x1422db070  Scaleform/render/Render_DrawableImage.cpp:74
namespace ns_Scaleform_Render_DrawableImageContext_OnCapture {
void Scaleform_Render_ContextImpl_Context_Capture(void* ptr);
void Scaleform_Render_DICommandQueue_OnCapture(void* ptr);
void* Scaleform_Render_DrawableImageContext_processTreeRootKillList(void* ptr);

struct DrawableImageContext
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t pPrev;
    void* pNext;
    uint64_t pOwnedContext;
    uint64_t RContext;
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
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t pControlContext;
    uint64_t pRTCommandQueue;
    uint64_t TreeRootKillListLock_cs_DebugInfo;
    uint64_t unk160;
    uint64_t TreeRootKillListLock_cs_OwningThread;
    uint64_t TreeRootKillListLock_cs_LockSemaphore;
    uint64_t TreeRootKillListLock_cs_SpinCount;
    uint64_t TreeRootKillList_Data_Data;
    void* TreeRootKillList_Data_Size;
};

void* Scaleform_Render_DrawableImageContext_OnCapture(DrawableImageContext* owner)
{
    if (owner->pNext)
        Scaleform_Render_ContextImpl_Context_Capture(owner->pNext);

    if (owner->TreeRootKillList_Data_Size)
        Scaleform_Render_DICommandQueue_OnCapture(owner->TreeRootKillList_Data_Size);

    return Scaleform_Render_DrawableImageContext_processTreeRootKillList(reinterpret_cast<char*>(owner) - 0x10);
}
}   // namespace ns_Scaleform_Render_DrawableImageContext_OnCapture

// @f4 0x1422db0b0  Scaleform/render/Render_DrawableImage.cpp:83
namespace ns_Scaleform_Render_DrawableImageContext_OnNextCapture {
struct DrawableImageContext;

struct DrawableImageContext
{
    uint8_t pad0[0x20];
    void* pNext; // +0x20
    uint8_t pad28[0x160];
    void* TreeRootKillList_Data_Size; // +0x188
};

void Scaleform_Render_ContextImpl_Context_NextCapture(void*, void*, int);
void Scaleform_Render_DICommandQueue_OnNextCapture(void*, void*);

void Scaleform_Render_DrawableImageContext_OnNextCapture(DrawableImageContext* apArg1, void* notify)
{
    if (apArg1->pNext != 0)
    {
        Scaleform_Render_ContextImpl_Context_NextCapture(apArg1->pNext, notify, 0);
    }
    if (apArg1->TreeRootKillList_Data_Size != 0)
    {
        Scaleform_Render_DICommandQueue_OnNextCapture(apArg1->TreeRootKillList_Data_Size, notify);
    }
}
}   // namespace ns_Scaleform_Render_DrawableImageContext_OnNextCapture

// @f4 0x1422db0f0  Scaleform/render/Render_DrawableImage.cpp:91
namespace ns_Scaleform_Render_DrawableImageContext_OnShutdown {
struct DrawableImageContext;

void Scaleform_Render_DICommandQueue_ExecuteCommandsAndWait(void* resource);
void Scaleform_Render_DICommandQueue_DiscardCommands(void* resource);
void Scaleform_RefCountImpl_Release(void* resource);
void* Scaleform_Render_DrawableImageContext_processTreeRootKillList(void*);
void Scaleform_Render_ContextImpl_Context_dtor(void* handle);
void Scaleform_Render_ContextImpl_Context_Shutdown(void* handle, uint32_t flags);

struct DrawableImageContext {
    uint8_t unk00[0x20];
    void* pNext;
    uint8_t unk28[0x110];
    void* unk138;
    uint8_t unk140[0x48];
    void* TreeRootKillList_Data_Size;
};

void Scaleform_Render_DrawableImageContext_OnShutdown(DrawableImageContext* owner, bool waitFlag)
{
    void* resource = owner->TreeRootKillList_Data_Size;
    bool doRelease = waitFlag;
    if (resource) {
        if (waitFlag)
            Scaleform_Render_DICommandQueue_ExecuteCommandsAndWait(resource);
        else
            Scaleform_Render_DICommandQueue_DiscardCommands(resource);
        resource = owner->TreeRootKillList_Data_Size;
        if (resource)
            Scaleform_RefCountImpl_Release(resource);
        owner->TreeRootKillList_Data_Size = 0;
    }

    owner->unk138 = 0;
    if (owner->pNext) {
        Scaleform_Render_DrawableImageContext_processTreeRootKillList((void*)((DrawableImageContext*)((uint8_t*)owner - 0x10)));
        void* handle = owner->pNext;
        if (doRelease) {
            Scaleform_Render_ContextImpl_Context_dtor(handle);
            owner->pNext = 0;
        } else {
            Scaleform_Render_ContextImpl_Context_Shutdown(handle, 0);
        }
    }
}
}   // namespace ns_Scaleform_Render_DrawableImageContext_OnShutdown

// @f4 0x1422db5e0  Scaleform/kernel/sf_array.h:242
namespace ns_Scaleform_ArrayData_PushBack_TreeRoot {
namespace Scaleform
{
    typedef size_t UPInt;

    class MemoryHeap;

    namespace Render { class TreeRoot; }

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

        // src: PC_PDB_2019 0x1422db5e0
        void PushBack(const T& val)
        {
            BaseType::ResizeNoConstruct(this, this->Size + 1);
            Allocator::Construct(this->Data + this->Size - 1, val);
        }
    };

    template void ArrayData<Render::TreeRoot*, AllocatorLH<Render::TreeRoot*, 2>, ArrayDefaultPolicy>::PushBack(Render::TreeRoot* const& val);
}
}   // namespace ns_Scaleform_ArrayData_PushBack_TreeRoot

// @f4 0x1422db660  Scaleform/render/Render_ShapeDataFloatMP.h:70
namespace ns_Scaleform_Render_ShapeDataFloatMP_RectanglePath {
namespace Scaleform {

struct ArrayDefaultPolicy {};
template <class T, int Stat, class Policy> class Array;

namespace Render {

template <class Container>
class ShapeDataFloatTempl
{
public:
    void MoveTo(float x, float y);
    void LineTo(float x, float y);
    void EndPath();
    void ClosePath()
    {
        if (LastX != StartX || LastY != StartY)
            LineTo(StartX, StartY);
    }

    char pad00[0x54];
    float StartX;       // 0x54
    float StartY;       // 0x58
    float LastX;        // 0x5c
    float LastY;        // 0x60
};

typedef ShapeDataFloatTempl<Array<unsigned char, 2, ArrayDefaultPolicy> > ShapeDataFloat;

class ShapeDataFloatMP
{
public:
    void RectanglePath(float x1, float y1, float x2, float y2);

    char pad00[0x88];
    ShapeDataFloat* pData;      // 0x88
};

// src: PC_PDB_2019 0x1422db660
void ShapeDataFloatMP::RectanglePath(float x1, float y1, float x2, float y2)
{
    pData->MoveTo(x1, y1);
    pData->LineTo(x2, y1);
    pData->LineTo(x2, y2);
    pData->LineTo(x1, y2);
    pData->ClosePath();
    pData->EndPath();
}

}}
}   // namespace ns_Scaleform_Render_ShapeDataFloatMP_RectanglePath

// @f4 0x1422db890  Scaleform/kernel/sf_array.h:114
namespace ns_Scaleform_ArrayDataBase_Reserve_TreeRoot {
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
namespace Render {
class TreeRoot;
}
}

namespace Scaleform {
// src: PC_PDB_2019 0x1422db890
template <>
void ArrayDataBase<Scaleform::Render::TreeRoot*, AllocatorLH<Scaleform::Render::TreeRoot*, 2>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity)
{
    typedef AllocatorLH<Scaleform::Render::TreeRoot*, 2> Allocator;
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
            Data = (Scaleform::Render::TreeRoot**)Allocator::Realloc(Data, sizeof(Scaleform::Render::TreeRoot*) * newCapacity);
        } else {
            Data = (Scaleform::Render::TreeRoot**)Allocator::Alloc(pheapAddr, sizeof(Scaleform::Render::TreeRoot*) * newCapacity);
        }
        Policy.SetCapacity(newCapacity);
    }
}
}
}   // namespace ns_Scaleform_ArrayDataBase_Reserve_TreeRoot

// @f4 0x1422db930  Scaleform/kernel/sf_array.h:234
namespace ns_Scaleform_ArrayData_Resize_TreeRoot {
namespace Scaleform
{
    typedef size_t UPInt;

    class MemoryHeap;

    namespace Render { class TreeRoot; }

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

        // src: PC_PDB_2019 0x1422db930
        void Resize(UPInt newSize)
        {
            UPInt oldSize = this->Size;
            BaseType::ResizeNoConstruct(this, newSize);
            if (newSize > oldSize)
                Allocator::ConstructArray(this->Data + oldSize, newSize - oldSize);
        }
    };

    template void ArrayData<Render::TreeRoot*, AllocatorLH<Render::TreeRoot*, 2>, ArrayDefaultPolicy>::Resize(UPInt newSize);
}
}   // namespace ns_Scaleform_ArrayData_Resize_TreeRoot

// @f4 0x1422db9b0  Scaleform/kernel/sf_array.h:176
extern "C" void Scaleform_ArrayDataBase_Reserve_TreeRoot(ArrData* self, void* heap, uint64_t newCap);

void target(ArrData* self, void* heap, uint64_t newSize) {
    if (newSize < self->size) {
        if (newSize < (self->cap >> 1)) {
            Scaleform_ArrayDataBase_Reserve_TreeRoot(self, heap, newSize);
        }
    } else if (newSize > self->cap) {
        Scaleform_ArrayDataBase_Reserve_TreeRoot(self, heap, newSize + (newSize >> 2));
    }
    self->size = newSize;
}

// @f4 0x1422dc0f0  Scaleform/render/Render_DrawableImage.cpp:440
namespace ns_Scaleform_Render_DrawableImage_TextureLost {
struct DrawableImage
{
    uint8_t unk00[0xb8];
    void* unkB8;
};

struct RenderBuffer
{
    virtual void unk00();
    virtual void AddRef();
    virtual void Release();
};

void Scaleform_Render_DrawableImage_TextureLost(DrawableImage* owner, int reason)
{
    if (reason == 1)
    {
        RenderBuffer* handler = (RenderBuffer*)owner->unkB8;
        if (handler != 0)
            handler->Release();
        owner->unkB8 = 0;
    }
}
}   // namespace ns_Scaleform_Render_DrawableImage_TextureLost

// @f4 0x1422dc4d0  Scaleform/render/Render_DrawableImage.cpp:380
namespace ns_Scaleform_Render_DrawableImage_createTextureFromManager {
// src: Scaleform GFx 4.3.28, Src/Render/Render_DrawableImage.cpp, DrawableImage::createTextureFromManager
//      Kernel/SF_Alg.h (Max, UpperPowerOfTwo)
// src: PC_PDB_2019 0x1422dc4d0

namespace Scaleform {

typedef unsigned int   UInt32;
typedef unsigned short UInt16;

namespace Alg
{
    template<typename T> inline const T Max(const T a, const T b) { return (a < b) ? b : a; }
    template<typename T> inline const T UpperPowerOfTwo(T val)
    {
        T n(1);
        while (n < val)
            n *= T(2);
        return n;
    }
    template<> inline const UInt32 UpperPowerOfTwo(UInt32 val)
    {
        val--;
        val |= val >> 1;
        val |= val >> 2;
        val |= val >> 4;
        val |= val >> 8;
        val |= val >> 16;
        val++;
        return val;
    }
}

template<class C> class Ptr
{
public:
    C* pObject;
    Ptr() : pObject(0) {}
    ~Ptr() { if (pObject) pObject->Release(); }
    C* GetPtr() const { return pObject; }
    operator C*() const { return pObject; }
    const Ptr<C>& operator=(C& src)
    {
        if (pObject) pObject->Release();
        pObject = &src;
        return *this;
    }
};

namespace Render {

typedef int ImageFormat;

enum ImageUse
{
    ImageUse_RenderTarget    = 0x0080,
    ImageUse_MapRenderThread = 0x0400
};

template<class T> struct Size
{
    T Width, Height;
    Size() {}
    Size(T w, T h) : Width(w), Height(h) {}
    void SetWidth(T w) { Width = w; }
    void SetHeight(T h) { Height = h; }
};
typedef Size<UInt32> ImageSize;

class RenderTarget { public: virtual void r0(); virtual void r1(); virtual void Release(); };
class Image;
class ImageBase;
class Texture;

class TextureManager
{
public:
    virtual void t0();
    virtual Texture* CreateTexture(ImageFormat format, unsigned mipLevels, const ImageSize& size,
                                   unsigned use, ImageBase* pimage, Image* image = 0);
    virtual void t2(); virtual void t3();
    virtual bool IsNonPow2Supported(ImageFormat format, UInt16 use);
    virtual void t5(); virtual void t6(); virtual void t7(); virtual void t8(); virtual void t9();
    virtual void t10(); virtual void t11(); virtual void t12();
    virtual ImageFormat GetDrawableImageFormat();
};

class HAL
{
public:
    virtual void h0(); virtual void h1(); virtual void h2(); virtual void h3(); virtual void h4();
    virtual void h5(); virtual void h6(); virtual void h7(); virtual void h8(); virtual void h9();
    virtual void h10(); virtual void h11(); virtual void h12(); virtual void h13(); virtual void h14();
    virtual void h15(); virtual void h16(); virtual void h17(); virtual void h18(); virtual void h19();
    virtual void h20();
    virtual RenderTarget* CreateRenderTarget(Texture* texture, bool needsStencil);
};

class ImageBase { public: virtual ~ImageBase(); };

class Image : public ImageBase
{
public:
    char pad[0x20];
    void initTexture_NoAddRef(Texture* ptexture);
};

class DrawableImage : public Image
{
public:
    char        listNode[16];
    ImageFormat Format;
    ImageSize   ISize;
    char        pad1[0xa8 - 0x44];
    Ptr<ImageBase>   pDelegateImage;
    char        pad2[8];
    Ptr<RenderTarget> pRT;
    char        pad3[16];
    bool createTextureFromManager(HAL* phal, TextureManager* tmanager);
};

bool DrawableImage::createTextureFromManager(HAL* phal, TextureManager* tmanager)
{
    ImageSize texSize = ImageSize(Alg::Max<unsigned>(ISize.Width, 1u), Alg::Max<unsigned>(ISize.Height, 1u));

    bool forcePOT = !tmanager->IsNonPow2Supported(tmanager->GetDrawableImageFormat(), ImageUse_RenderTarget|ImageUse_MapRenderThread);

    if (forcePOT)
    {
        texSize.SetWidth(Alg::UpperPowerOfTwo(texSize.Width));
        texSize.SetHeight(Alg::UpperPowerOfTwo(texSize.Height));
    }

    Texture* texture =
        tmanager->CreateTexture(Format, 1, texSize,
                                ImageUse_RenderTarget|ImageUse_MapRenderThread,
                                pDelegateImage ? pDelegateImage.GetPtr() : this);
    if (!texture)
        return false;
    initTexture_NoAddRef(texture);

    pRT = *phal->CreateRenderTarget(texture, false);
    if (!pRT)
        return false;

    return true;
}

}}
}   // namespace ns_Scaleform_Render_DrawableImage_createTextureFromManager

// @f4 0x1422dcad0  Scaleform/render/Render_DrawableImage.cpp:623
namespace ns_Scaleform_Render_DrawableImage_getMappedData {
struct DrawableImage;
struct Fence;

struct DrawableImage
{
    uint8_t pad0[0x58];
    unsigned char m58; // +0x58
    uint8_t pad59[0x67];
    Fence* mc0; // +0xc0
    void* getMappedData();
};

struct Fence
{
    void* Data; // +0x0
    uint8_t pad8[0x2];
    unsigned char HasData; // +0xa
};

unsigned char Scaleform_Render_FenceImpl_IsPending(void*, int);
void Scaleform_Render_Fence_Release(void*);
void Scaleform_Render_FenceImpl_WaitFence(void*, int);

void* DrawableImage::getMappedData()
{
    if (mc0 != 0)
    {
        if (mc0->HasData != 0)
        {
            if (mc0->Data != 0)
            {
                if ((Scaleform_Render_FenceImpl_IsPending(mc0->Data, 1)) != 0)
                {
                    if (mc0->HasData != 0)
                    {
                        if (mc0->Data != 0)
                        {
                            Scaleform_Render_FenceImpl_WaitFence(mc0->Data, 1);
                        }
                    }
                }
            }
        }
    }
    if (mc0 != 0)
    {
        Scaleform_Render_Fence_Release(mc0);
    }
    mc0 = 0;
    return &m58;
}
}   // namespace ns_Scaleform_Render_DrawableImage_getMappedData

// @f4 0x1422dcdd0  Scaleform/render/Render_DrawableImage.cpp:333
namespace ns_Scaleform_Render_DrawableImage_isMapped {
// src: PC_PDB_2019 0x1422dcdd0
// Scaleform::Render::DrawableImage::isMapped
// Tells whether the image currently holds mapped system memory.

namespace Scaleform
{
namespace Render
{
    class DrawableImage
    {
    protected:
        bool isMapped() const;

    private:
        // The Render::Image base and the DrawableImage list node that precede the
        // state word in the object; this accessor reads only the state word.
        unsigned char m_inheritedState[0x44];
        volatile unsigned int DrawableImageState;   // 0x44
    };
}
}

bool Scaleform::Render::DrawableImage::isMapped() const
{
    return (DrawableImageState & 3) != 0;
}
}   // namespace ns_Scaleform_Render_DrawableImage_isMapped

// @f4 0x1422dd210  Scaleform/render/Render_DrawableImage.cpp:576
namespace ns_Scaleform_Render_DrawableImage_updateRenderTargetRT {
extern "C" {
void __declspec(dllimport) EnterCriticalSection(void* lock);
void __declspec(dllimport) LeaveCriticalSection(void* lock);
}

// Stand-in for the render manager. The two virtual functions used here occupy
// vftable slots 14 (0x70) and 15 (0x78).
struct Texture {
    virtual void v00() {}
    virtual void Initialize() {}
    virtual void IsValid() {}
    virtual void GetImage() {}
    virtual void GetFormat() {}
    virtual void GetImageFormat() {}
    virtual void GetTextureSize() {}
    virtual void GetUVGenMatrix() {}
    virtual void ImageLost() {}
    virtual void LoseManager() {}
    virtual void LoseTextureData() {}
    virtual void ReleaseHWTextures() {}
    virtual void ApplyTexture() {}
    virtual void Map() {}
    virtual void invalidateSurfaces() {}
    virtual void updateRenderTargetSurface(void* surface, void* info) {}
};

struct CommandQueue {
    char reserved[0x70];
    char lock[0x28];
};

// Object at DrawableImageContext + 0x150; slot 2 fills in the render info.
struct ThreadCommandQueue {
    virtual void p00() {}
    virtual void p01() {}
    virtual void getRenderInfo(void* rifs) {}
};

struct DrawableImageContext {
    char reserved0[0x150];
    ThreadCommandQueue* provider;
    char reserved1[0x48];
    void* override0;
    void* override1;
    void* override2;
    void* override3;
};

struct RenderTarget {
    char reserved[0x20];
    void* surface;
};

struct RenderInfo {
    void* f0;
    void* f1;
    void* f2;
    void* f3;
};

namespace Scaleform { namespace Render {

struct DrawableImage {
    char reserved0[0x10];
    Texture* volatile pManager;         // 0x10
    char reserved1[0x2c];
    volatile uint32_t DrawableImageState;     // 0x44
    char reserved2[0x8];
    CommandQueue* pQueue;                     // 0x50
    char reserved3[0x58];
    DrawableImageContext* pContext;           // 0xb0
    RenderTarget* pRT;                        // 0xb8
    char reserved4[0x40];

    // src: PC_PDB_2019 0x1422dd210
protected: void updateRenderTargetRT();
};

void DrawableImage::updateRenderTargetRT()
{
    if (!this->pManager)
        return;

    CommandQueue* queue = this->pQueue;
    EnterCriticalSection(&queue->lock);
    if (this->DrawableImageState & 3u) {
        if (this->pManager) {
            this->pManager->invalidateSurfaces();
            this->DrawableImageState &= ~3u;
        }
    }
    LeaveCriticalSection(&queue->lock);

    DrawableImageContext* context = this->pContext;
    RenderInfo rifs = {};
    RenderInfo* info = &rifs;
    context->provider->getRenderInfo(info);
    if (context->override0)
        info->f0 = context->override0;
    if (context->override1)
        info->f1 = context->override1;
    if (context->override2)
        info->f2 = context->override2;
    if (context->override3)
        info->f3 = context->override3;

    this->pManager->updateRenderTargetSurface(this->pRT->surface, info->f1);
}

} }
}   // namespace ns_Scaleform_Render_DrawableImage_updateRenderTargetRT

// @f4 0x142b24130  Scaleform/kernel/sf_array.h:100
// A 3x3 rotation matrix stored as three padded rows.  src: modding community (NiMatrix3)
struct NiMatrix3 {
    float entry[3][4];
};

extern NiMatrix3 Scaleform_Render_Matrix3x4_float_Identity;

// Sets the global matrix to identity.
void init_Scaleform_Render_Matrix3x4_float_Identity_Render_DrawableImage()
{
    memset(&Scaleform_Render_Matrix3x4_float_Identity, 0, sizeof(Scaleform_Render_Matrix3x4_float_Identity));
    Scaleform_Render_Matrix3x4_float_Identity.entry[0][0] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity.entry[1][1] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity.entry[2][2] = 1.0f;
}

// @f4 0x142b24170  Scaleform/kernel/sf_array.h:100
extern Matrix Scaleform_Render_Matrix4x4_float_Identity;

// Sets the global matrix at 0x1465819b0 to the identity.
void init_Scaleform_Render_Matrix4x4_float_Identity_Render_DrawableImage()
{
    memset(&Scaleform_Render_Matrix4x4_float_Identity, 0, sizeof(Scaleform_Render_Matrix4x4_float_Identity));
    Scaleform_Render_Matrix4x4_float_Identity.m[0][0] = 1.0f;
    Scaleform_Render_Matrix4x4_float_Identity.m[1][1] = 1.0f;
    Scaleform_Render_Matrix4x4_float_Identity.m[2][2] = 1.0f;
    Scaleform_Render_Matrix4x4_float_Identity.m[3][3] = 1.0f;
}
