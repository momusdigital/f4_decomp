// Functions of Scaleform/render/Render_FontCacheHandle in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include <windows.h>
#include "shared/Matrix3x4.h"

// @f4 0x142423be0  Scaleform/render/Render_FontCacheHandle.cpp:82
namespace ns_Scaleform_Render_FontCacheHandleManager_destroyFontList_NTS {
struct ListHead {
	ListHead* next;
	ListHead* prev;
};

struct FontCacheHandle {
	FontCacheHandle* next;
	FontCacheHandle* prev;
	void* unk10;
	void* unk18;
};

struct FontCacheHandleManager {
	uint8_t unk00[0x38];
	ListHead lists[1];
	uint8_t unk48[0x18];
	void* unk60;
    void destroyFontList_NTS(int index);
};

extern void* Scaleform_Memory_pGlobalHeap;

void Scaleform_RefCountImpl_Release(void*);
void Scaleform_Render_GlyphCache_CleanUpFont(void* owner, FontCacheHandle* node);
void Scaleform_Render_GlyphCache_MergeCacheSlots(void* owner);

void FontCacheHandleManager::destroyFontList_NTS(int type)
{
	ListHead* head = &lists[type];
	FontCacheHandle* node = (FontCacheHandle*)head->prev;
	if ((ListHead*)node == head)
		return;

	bool notified = false;
	while (true) {
		FontCacheHandle* nextNode = node->prev;
		if (type != 1) {
			void* unk = node->unk18;
			*(void**)((uint8_t*)unk + 0x30) = 0;
			void* old = (void*)_InterlockedExchange64((long long*)((uint8_t*)node->unk18 + 0x28), 0);
			if (old != 0)
				Scaleform_RefCountImpl_Release(old);
			node->unk18 = 0;
		} else {
			void* ctx = unk60;
			if (ctx != 0) {
				Scaleform_Render_GlyphCache_CleanUpFont(ctx, node);
				notified = true;
			}
		}
		void* mgr = Scaleform_Memory_pGlobalHeap;
		(*(void(**)(void*, FontCacheHandle*))(*(uint8_t**)mgr + 0x60))(mgr, node);
		node = nextNode;
		if (nextNode == (FontCacheHandle*)head)
			break;
	}

	head->next = head;
	head->prev = head;
	if (notified)
		Scaleform_Render_GlyphCache_MergeCacheSlots(unk60);
}
}   // namespace ns_Scaleform_Render_FontCacheHandleManager_destroyFontList_NTS

// @f4 0x142423cb0  Scaleform/render/Render_FontCacheHandle.cpp:62
// src: Scaleform GFx 4.3.28, Src/Render/Render_FontCacheHandle.cpp, FontCacheHandleManager::fontLost
// src: PC_PDB_2019 0x142423cb0
namespace Scaleform {

typedef unsigned __int64 UPInt;

struct CRITICAL_SECTION {
    void* DebugInfo;
    long LockCount;
    long RecursionCount;
    void* OwningThread;
    void* LockSemaphore;
    unsigned __int64 SpinCount;
};
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION*);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION*);

class Lock {
public:
    CRITICAL_SECTION cs;
    void DoLock() { EnterCriticalSection(&cs); }
    void Unlock() { LeaveCriticalSection(&cs); }
    class Locker {
    public:
        Lock* pLock;
        inline Locker(Lock* plock) { pLock = plock; pLock->DoLock(); }
        inline ~Locker() { pLock->Unlock(); }
    };
};

template<class T>
struct ListNode
{
    union {
        T*    pPrev;
        void* pVoidPrev;
    };
    union {
        T*    pNext;
        void* pVoidNext;
    };

    void RemoveNode()
    {
        pPrev->pNext = pNext;
        pNext->pPrev = pPrev;
        pPrev = reinterpret_cast<T*>(~UPInt(0));
        pNext = reinterpret_cast<T*>(~UPInt(0));
    }
};

template<class T, class B = T> class List
{
public:
    typedef T ValueType;

    List()
    {
        Root.pNext = Root.pPrev = (ValueType*)&Root;
    }

    void PushBack(ValueType* p)
    {
        p->pPrev          =  Root.pPrev;
        p->pNext          = (ValueType*)&Root;
        Root.pPrev->pNext =  p;
        Root.pPrev        =  p;
    }

    bool IsEmpty() const { return Root.pVoidNext == (const T*)(const B*)&Root; }
    ValueType* GetFirst() { return Root.pNext; }

private:
    ListNode<B> Root;
};

namespace Render {

class MemoryHeap;
class GlyphCache;
class Font;
class FontCacheHandleManager;

class FontCacheHandle : public ListNode<FontCacheHandle>
{
public:
    FontCacheHandleManager*  pManager;
    Font*                    pFont;
};

class FontCacheHandleRef
{
public:
    void*             pManager;
    FontCacheHandle*  pFontHandle;
};

class FontCacheHandleManager
{
public:
    virtual ~FontCacheHandleManager() {}

    void fontLost(FontCacheHandleRef* href);

private:
    enum FontListType
    {
        Font_LiveList,
        Font_KillList,
        Font_List_Count
    };

    Lock* getLock() { return &FontLock; }

private:
    char                    pad0[8];
    Lock                    FontLock;
    List<FontCacheHandle>   Fonts[Font_List_Count];
    MemoryHeap*             pRenderHeap;
    GlyphCache*             pCache;
};

void FontCacheHandleManager::fontLost(FontCacheHandleRef* href)
{
    Lock::Locker scopeLock(getLock());

    FontCacheHandle* handle = href->pFontHandle;
    if (!handle)
        return;

    handle->RemoveNode();
    Fonts[Font_KillList].PushBack(handle);
    handle->pFont = 0;
}

}}

// @f4 0x142423d50  Scaleform/render/Render_FontCacheHandle.cpp:25
void Scaleform_Render_FontCacheHandleManager_fontLost(void *old, void *slot);
void Scaleform_RefCountImpl_Release(void *old);

void Scaleform_Render_FontCacheHandleRef_releaseFont(void *object) {
  __int64 old = _InterlockedExchange64(reinterpret_cast<__int64 *>(object), 0);
  if (old) {
    Scaleform_Render_FontCacheHandleManager_fontLost(reinterpret_cast<void *>(old), object);
    Scaleform_RefCountImpl_Release(reinterpret_cast<void *>(old));
  }
}

// @f4 0x142b37e50  Scaleform/kernel/sf_array.h:61
extern Matrix3x4 Scaleform_Render_Matrix3x4_float_Identity;

// src: reasoned name, twin of 0x142b212d0 (zeroes a 3x4 float matrix and sets its diagonal to 1)
void InitIdentityMatrix()
{
    memset(&Scaleform_Render_Matrix3x4_float_Identity, 0, sizeof(Scaleform_Render_Matrix3x4_float_Identity));
    Scaleform_Render_Matrix3x4_float_Identity.rows[0][0] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity.rows[1][1] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity.rows[2][2] = 1.0f;
}
