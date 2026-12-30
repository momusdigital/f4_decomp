// Functions of Scaleform/gfx/GFx_PlayerImpl in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <new>
#include <intrin.h>
#include <math.h>
#include <string.h>

// @f4 0x1421088e0  Scaleform/kernel/sf_array.h:176
namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_ASIntervalTimerIntf {
extern void Scaleform_RefCountImpl_Release(void* ptr);

struct PointerArray;
extern void Scaleform_ArrayDataBase_Reserve_ASIntervalTimerIntf(PointerArray* arr, void* allocator, size_t newCapacity);

struct PointerItem {
    void* ptr;

    ~PointerItem() {
        if (ptr) {
            Scaleform_RefCountImpl_Release(ptr);
        }
    }
};

struct PointerArray {
    PointerItem* data;
    size_t size;
    size_t capacity;
};

static void DestructArray(PointerItem* p, size_t count) {
    p += count - 1;
    for (size_t i = 0; i < count; ++i, --p) {
        p->~PointerItem();
    }
}

void Scaleform_ArrayDataBase_ResizeNoConstruct_ASIntervalTimerIntf(PointerArray* arr, void* pheapAddr, size_t newSize) {
    size_t oldSize = arr->size;
    if (newSize < oldSize) {
        DestructArray(arr->data + newSize, oldSize - newSize);
        if (newSize < (arr->capacity >> 1)) {
            Scaleform_ArrayDataBase_Reserve_ASIntervalTimerIntf(arr, pheapAddr, newSize);
        }
    } else if (newSize > arr->capacity) {
        Scaleform_ArrayDataBase_Reserve_ASIntervalTimerIntf(arr, pheapAddr, newSize + (newSize >> 2));
    }
    arr->size = newSize;
}
}   // namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_ASIntervalTimerIntf

// @f4 0x142108990  Scaleform/kernel/sf_array.h:176
namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_Ptr_InteractiveObject {
extern void Scaleform_RefCountNTSImpl_Release(void* ptr);

struct PointerArray;
extern void Scaleform_ArrayDataBase_Reserve_Ptr_InteractiveObject(PointerArray* arr, void* allocator, size_t newCapacity);

struct PointerItem {
    void* ptr;

    ~PointerItem() {
        if (ptr) {
            Scaleform_RefCountNTSImpl_Release(ptr);
        }
    }
};

struct PointerArray {
    PointerItem* data;
    size_t size;
    size_t capacity;
};

static void DestructArray(PointerItem* p, size_t count) {
    p += count - 1;
    for (size_t i = 0; i < count; ++i, --p) {
        p->~PointerItem();
    }
}

void Scaleform_ArrayDataBase_ResizeNoConstruct_Ptr_InteractiveObject(PointerArray* arr, void* pheapAddr, size_t newSize) {
    size_t oldSize = arr->size;
    if (newSize < oldSize) {
        DestructArray(arr->data + newSize, oldSize - newSize);
        if (newSize < (arr->capacity >> 1)) {
            Scaleform_ArrayDataBase_Reserve_Ptr_InteractiveObject(arr, pheapAddr, newSize);
        }
    } else if (newSize > arr->capacity) {
        Scaleform_ArrayDataBase_Reserve_Ptr_InteractiveObject(arr, pheapAddr, newSize + (newSize >> 2));
    }
    arr->size = newSize;
}
}   // namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_Ptr_InteractiveObject

// @f4 0x142108a40  Scaleform/kernel/sf_array.h:176
namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_Ptr_InteractiveObject_AllocatorLH_327 {
extern void Scaleform_RefCountNTSImpl_Release(void* ptr);

struct PointerArray;
extern void Scaleform_ArrayDataBase_Reserve_Ptr_GFx_InteractiveObject_327(PointerArray* arr, void* allocator, size_t newCapacity);

struct PointerItem {
    void* ptr;

    ~PointerItem() {
        if (ptr) {
            Scaleform_RefCountNTSImpl_Release(ptr);
        }
    }
};

struct PointerArray {
    PointerItem* data;
    size_t size;
    size_t capacity;
};

static void DestructArray(PointerItem* p, size_t count) {
    p += count - 1;
    for (size_t i = 0; i < count; ++i, --p) {
        p->~PointerItem();
    }
}

void Scaleform_ArrayDataBase_ResizeNoConstruct_Ptr_InteractiveObject_327(PointerArray* arr, void* pheapAddr, size_t newSize) {
    size_t oldSize = arr->size;
    if (newSize < oldSize) {
        DestructArray(arr->data + newSize, oldSize - newSize);
        if (newSize < (arr->capacity >> 1)) {
            Scaleform_ArrayDataBase_Reserve_Ptr_GFx_InteractiveObject_327(arr, pheapAddr, newSize);
        }
    } else if (newSize > arr->capacity) {
        Scaleform_ArrayDataBase_Reserve_Ptr_GFx_InteractiveObject_327(arr, pheapAddr, newSize + (newSize >> 2));
    }
    arr->size = newSize;
}
}   // namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_Ptr_InteractiveObject_AllocatorLH_327

// @f4 0x142108ea0  Scaleform/gfx/GFx_PlayerImpl.cpp:1191
namespace ns_Scaleform_GFx_MovieImpl_RestoreViewport {
struct MovieImpl;

struct Member110_Object
{
	char data[0x8];
};

struct MovieImpl
{
	char pad00[0x88];
	unsigned __int64 u88;
	char pad90[0x80];
	Member110_Object k110;
};

void Scaleform_GFx_MovieImpl_ResetViewportMatrix();
void Scaleform_Render_TreeNode_SetMatrix(unsigned __int64, void*);

void Scaleform_GFx_MovieImpl_RestoreViewport(MovieImpl* apThis)
{
	Scaleform_GFx_MovieImpl_ResetViewportMatrix();
	Scaleform_Render_TreeNode_SetMatrix(apThis->u88, &apThis->k110);
}
}   // namespace ns_Scaleform_GFx_MovieImpl_RestoreViewport

// @f4 0x142108f20  Scaleform/gfx/GFx_PlayerImpl.cpp:4968
namespace ns_Scaleform_GFx_MovieImpl_ScheduleGC {
// Scaleform_GFx_MovieImpl_ScheduleGC: calls virtual function 12 of the object held at +0x18.
// src: reasoned (name unknown)
class ASMovieRootBase {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();  // 60
};

struct MovieImpl {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    ASMovieRootBase* inner;  // 18

    void Scaleform_GFx_MovieImpl_ScheduleGC();
};

void MovieImpl::Scaleform_GFx_MovieImpl_ScheduleGC()
{
    inner->Unk0C();
}
}   // namespace ns_Scaleform_GFx_MovieImpl_ScheduleGC

// @f4 0x142108f30  Scaleform/gfx/GFx_PlayerImpl.cpp:734
namespace ns_Scaleform_GFx_MovieImpl_SetASMovieRoot {
struct MovieImpl;

struct MovieImpl
{
	char pad00[0x18];
	unsigned __int64 u18;
	char pad20[0x2fb8];
	unsigned __int64 u2fd8;
    void SetASMovieRoot(unsigned __int64 auiArg1);
};

void Scaleform_RefCountImpl_AddRef(unsigned __int64);
void Scaleform_RefCountImpl_Release(unsigned __int64);

void MovieImpl::SetASMovieRoot(unsigned __int64 pasmgr)
{
	if (pasmgr)
	{
	Scaleform_RefCountImpl_AddRef(pasmgr);
	}
	unsigned __int64 u2fd82 = u2fd8;
	if (u2fd82)
	{
	Scaleform_RefCountImpl_Release(u2fd82);
	}
	u2fd8 = pasmgr;
	if (pasmgr)
	{
	Scaleform_RefCountImpl_AddRef(pasmgr);
	}
	unsigned __int64 u182 = u18;
	if (u182)
	{
	Scaleform_RefCountImpl_Release(u182);
	}
	unsigned __int64 u2fd83 = u2fd8;
	u18 = u2fd83;
}
}   // namespace ns_Scaleform_GFx_MovieImpl_SetASMovieRoot

// @f4 0x142109000  Scaleform/gfx/GFx_PlayerImpl.h:775
// src: REASONED sets or clears one field bit according to the requested state.
void SetDwordBitAt2F80Mask40(uint32_t* fields, bool enabled) {
    if (enabled) {
        fields[3040] |= 0x40;
    } else {
        fields[3040] &= ~0x40;
    }
}

// @f4 0x142109020  Scaleform/render/Render_Color.h:248
namespace ns_Scaleform_Render_Color_SetAlpha {
struct Color
{
    uint8_t unk00[0x3];
    uint8_t value; // 0x03
    void SetAlpha(uint8_t value);
};

// Sets the 8-bit field at offset 0x3.
void Color::SetAlpha(uint8_t a)
{
    this->value = a;
}
}   // namespace ns_Scaleform_Render_Color_SetAlpha

// @f4 0x142109030  Scaleform/gfx/GFx_PlayerImpl.cpp:1024
namespace ns_Scaleform_GFx_MovieImpl_SetBackgroundAlpha {
void Scaleform_Render_TreeRoot_SetBackgroundColor(void* object, void* field);

struct MovieImpl
{
    void Scaleform_GFx_MovieImpl_SetBackgroundAlpha(float value);

    char pad000[0x88];
    void* target;               // 0x88
    char pad090[0x21c8 - 0x90];
    uint8_t field21c8[3];       // 0x21c8
    uint8_t alpha;              // 0x21cb
};

static inline uint8_t Min_(uint8_t a, uint8_t b) { return a < b ? a : b; }
void MovieImpl::Scaleform_GFx_MovieImpl_SetBackgroundAlpha(float value)
{
    uint8_t scaled = (uint8_t)(uint32_t)(value * 255.0f);
    alpha = Min_(scaled, (uint8_t)0xff);
    Scaleform_Render_TreeRoot_SetBackgroundColor(target, field21c8);
}
}   // namespace ns_Scaleform_GFx_MovieImpl_SetBackgroundAlpha

// @f4 0x142109070  Scaleform/gfx/GFx_PlayerImpl.cpp:1018
namespace ns_Scaleform_GFx_MovieImpl_SetBackgroundColor {
void Scaleform_Render_TreeRoot_SetBackgroundColor(void* target, const uint32_t* value);

// Reasoned: stores the setting (0x21c8) and passes it to the target at 0x88.
struct MovieImpl
{
    void Scaleform_GFx_MovieImpl_SetBackgroundColor(const uint32_t* value);

    uint8_t  unk0000[0x88];
    void*    target;  // 0x88
    uint8_t  unk0090[0x2138];
    uint32_t setting; // 0x21c8
};

void MovieImpl::Scaleform_GFx_MovieImpl_SetBackgroundColor(const uint32_t* color)
{
    uint32_t& s = setting;
    s = *color;
    Scaleform_Render_TreeRoot_SetBackgroundColor(target, &s);
}
}   // namespace ns_Scaleform_GFx_MovieImpl_SetBackgroundColor

// @f4 0x142109090  Scaleform/render/Render_TreeNode.h:612
namespace ns_Scaleform_Render_TreeRoot_SetBackgroundColor {
namespace Scaleform { namespace Render {

class Color
{
public:
    Color() {}
    Color(const Color& o) : Raw(o.Raw) {}
    bool operator!=(Color c) const { return Raw != c.Raw; }
    void operator=(const Color& o) { Raw = o.Raw; }
    unsigned long Raw;
};

namespace ContextImpl {

class EntryData
{
public:
    char pad00[0xcc];
    Color BackgroundColor;              // 0xcc
};

class EntryPage;

struct EntryPageSlots
{
    char pad00[0x28];
    EntryData* data[1];                 // 0x28
};

struct EntryPageHeader
{
    char pad00[0x20];
    EntryPageSlots* owner;              // 0x20
};

class Entry
{
public:
    EntryData* getReadOnlyData() const
    {
        EntryPageHeader* page = (EntryPageHeader*)((uintptr_t)this & ~(uintptr_t)0xfff);
        int64_t offset = (char*)this - (char*)page - 0x38;
        unsigned int index = (unsigned int)(offset / 0x38);
        return page->owner->data[index];
    }

protected:
    EntryData* getWritableData(unsigned int changeBits);

    char pad00[0x38];
};

}

class TreeContainer : public ContextImpl::Entry
{
};

class TreeRoot : public TreeContainer
{
public:
    void SetBackgroundColor(const Color& color);
};

// src: PC_PDB_2019 0x142109090
void TreeRoot::SetBackgroundColor(const Color& color)
{
    if (getReadOnlyData()->BackgroundColor != color)
        getWritableData(0x1000)->BackgroundColor = color;
}

} }
}   // namespace ns_Scaleform_Render_TreeRoot_SetBackgroundColor

// @f4 0x142109130  Scaleform/gfx/GFx_PlayerImpl.h:795
namespace ns_Scaleform_GFx_MovieImpl_SetCaptureThread {
struct MovieImpl;

struct MovieImpl
{
    uint8_t pad0[0x2fe0];
    unsigned char m2fe0; // +0x2fe0
};

void Scaleform_Render_ContextImpl_Context_SetCaptureThreadId(void*);

void Scaleform_GFx_MovieImpl_SetCaptureThread(MovieImpl* apArg1)
{
    Scaleform_Render_ContextImpl_Context_SetCaptureThreadId(&apArg1->m2fe0);
}
}   // namespace ns_Scaleform_GFx_MovieImpl_SetCaptureThread

// @f4 0x142109140  Scaleform/render/Render_Color.h:202
// Copies one 32-bit value from the source word to the destination word.
void Scaleform_Render_Color_SetColor_GFx_PlayerImpl(int* dst, const int* src)
{
    *dst = *src;
}

// @f4 0x142109150  Scaleform/render/Render_Color.h:207
namespace ns_Scaleform_Render_Color_SetColor_uchar {
struct Color;

struct Color
{
	unsigned char u0;
	unsigned char u1;
	unsigned char u2;
	unsigned char u3;
    void SetColor(unsigned char auiArg1, unsigned char auiArg2, unsigned char auiArg3, unsigned char auiArg4);
};

void Color::SetColor(unsigned char r, unsigned char g, unsigned char b, unsigned char a)
{
	u2 = (unsigned char)r;
	u1 = (unsigned char)g;
	u3 = (unsigned char)((unsigned char)a);
	u0 = (unsigned char)b;
}
}   // namespace ns_Scaleform_Render_Color_SetColor_uchar

// @f4 0x142109170  Scaleform/render/Render_Color.h:205
// Stores a value through the given pointer.
void Scaleform_Render_Color_SetColor_ulong(int *target, int value)
{
    *target = value;
}

// @f4 0x142109180  Scaleform/gfx/GFx_PlayerImpl.h:682
// Reasoned: a mode at 0x2224 clamped to 1.
struct Scaleform_GFx_MovieImpl_SetControllerCount_Object
{
    void Scaleform_GFx_MovieImpl_SetControllerCount(uint32_t mode);

    uint8_t  unk0000[0x2224];
    uint32_t mode; // 0x2224
};

void Scaleform_GFx_MovieImpl_SetControllerCount_Object::Scaleform_GFx_MovieImpl_SetControllerCount(uint32_t value)
{
    mode = value <= 1 ? value : 1;
}

// @f4 0x1421091a0  Scaleform/gfx/GFx_PlayerImpl.cpp:3844
uint8_t Scaleform_GFx_MovieImpl_SetControllerFocusGroup(uint64_t self, uint64_t controllerIdx, uint64_t focusGroupIndex)
{
    if (!(static_cast<uint32_t>(controllerIdx) >= 16)) {
        if (!(static_cast<uint32_t>(focusGroupIndex) >= 16)) {
            *reinterpret_cast<uint8_t*>(static_cast<uint64_t>(static_cast<uint32_t>(controllerIdx)) + self + 0x2f54) = static_cast<uint8_t>(focusGroupIndex);
            const uint32_t value2 = *reinterpret_cast<const uint32_t*>(self + 0x2f50);
            if (!(static_cast<uint32_t>(focusGroupIndex) < value2)) {
                *reinterpret_cast<uint32_t*>(self + 0x2f50) = static_cast<uint32_t>(focusGroupIndex + 0x1);
                return 1;
            }
            return 1;
        }
        return 0;
    }
    return 0;
}

// @f4 0x1421091d0  Scaleform/gfx/GFx_Input.h:396
// An object with a preferred value at +0x40 (-1 when unset) and the value in use at +0x44.
struct PreferredValue
{
	void* unk00;
	void* unk08;
	void* unk10;
	void* unk18;
	void* unk20;
	void* unk28;
	void* unk30;
	void* unk38;
	int m_preferred;  // 40
	int m_current;    // 44

	void Scaleform_GFx_MouseState_SetCursorType(int a_fallback);
};

// Uses the preferred value when it is set, otherwise the fallback.
void PreferredValue::Scaleform_GFx_MouseState_SetCursorType(int a_fallback)
{
	m_current = (m_preferred == -1) ? a_fallback : m_preferred;
}

// @f4 0x1421091e0  Scaleform/gfx/GFx_LoaderImpl.h:276
namespace ns_Scaleform_GFx_StateBagImpl_SetDelegate {
extern "C" void Scaleform_RefCountImpl_AddRef(void* self);
extern "C" void Scaleform_RefCountImpl_Release(void* self);

struct StateBagImpl {
    uint8_t unk00[0x20];
    void* pDelegate;
};

extern "C" void Scaleform_GFx_StateBagImpl_SetDelegate(StateBagImpl* self, void* pdelegate)
{
    if (pdelegate != nullptr) {
        Scaleform_RefCountImpl_AddRef(pdelegate);
    }
    if (self->pDelegate != nullptr) {
        Scaleform_RefCountImpl_Release(self->pDelegate);
    }
    self->pDelegate = pdelegate;
}
}   // namespace ns_Scaleform_GFx_StateBagImpl_SetDelegate

// @f4 0x142109220  Scaleform/gfx/GFx_PlayerImpl.cpp:2211
namespace ns_Scaleform_GFx_MovieImpl_SetDragState {
namespace Scaleform {
namespace Render {
template<class T>
class Point {
public:
    T x;
    T y;
    inline Point() {}
    inline Point(const Point<T>& pt) { SetPoint(pt); }
    inline void SetPoint(T x2, T y2) { x = x2; y = y2; }
    inline void SetPoint(const Point<T>& pt) { SetPoint(pt.x, pt.y); }
    inline const Point<T>& operator=(const Point<T>& pt) { SetPoint(pt); return *this; }
};
typedef Point<float> PointF;
}
namespace GFx {
class InteractiveObject;

class MovieImpl {
public:
    struct DragState {
        InteractiveObject* pCharacter;
        InteractiveObject* pTopmostEntity;
        bool LockCenter;
        bool Bound;
        Render::PointF BoundLT;
        Render::PointF BoundRB;
        Render::PointF CenterDelta;
        unsigned MouseIndex;
    };

    char pad00[0x28c8];
    DragState CurrentDragStates[1];

    void SetDragState(const DragState& st);
};

// src: PC_PDB_2019 0x142109220
void MovieImpl::SetDragState(const DragState& st)
{
    CurrentDragStates[st.MouseIndex] = st;
}
}
}
}   // namespace ns_Scaleform_GFx_MovieImpl_SetDragState

// @f4 0x1421092c0  Scaleform/gfx/GFx_PlayerImpl.cpp:2223
struct Scaleform_GFx_MovieImpl_SetDragStateTopmostEntity_Entry
{
    void*   object;
    uint8_t unk08[0x28];
};

// Reasoned: sets the object of entry i (48-byte entries at 0x28d0).
struct Scaleform_GFx_MovieImpl_SetDragStateTopmostEntity_Table
{
    void Scaleform_GFx_MovieImpl_SetDragStateTopmostEntity(uint32_t index, void* object);

    uint8_t             unk0000[0x28d0];
    Scaleform_GFx_MovieImpl_SetDragStateTopmostEntity_Entry entries[1]; // 0x28d0
};

void Scaleform_GFx_MovieImpl_SetDragStateTopmostEntity_Table::Scaleform_GFx_MovieImpl_SetDragStateTopmostEntity(uint32_t index, void* object)
{
    entries[index].object = object;
}

// @f4 0x1421092e0  Scaleform/gfx/GFx_PlayerImpl.h:762
namespace ns_Scaleform_GFx_MovieImpl_SetEdgeAAMode {
// Scaleform_GFx_MovieImpl_SetEdgeAAMode: passes the call on to the object held at +0x88.
// src: reasoned (name unknown)
struct TreeRoot {
    uint64_t unk00;  // 00

    void Scaleform_Render_TreeNode_SetEdgeAAMode();
};

struct MovieImpl {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    TreeRoot* inner;  // 88

    void Scaleform_GFx_MovieImpl_SetEdgeAAMode();
};

void MovieImpl::Scaleform_GFx_MovieImpl_SetEdgeAAMode()
{
    inner->Scaleform_Render_TreeNode_SetEdgeAAMode();
}
}   // namespace ns_Scaleform_GFx_MovieImpl_SetEdgeAAMode

// @f4 0x1421092f0  Scaleform/gfx/GFx_PlayerImpl.cpp:305
namespace ns_Scaleform_GFx_Movie_SetExternalInterfaceRetVal {
struct ASMovieRootBase {
    virtual void a0();
    virtual void a1();
    virtual void a2();
    virtual void a3();
    virtual void a4();
    virtual void a5();
    virtual void a6();
    virtual void a7();
    virtual void a8();
    virtual void a9();
    virtual void a10();
    virtual void a11();
    virtual void a12();
    virtual void a13();
    virtual void a14();
    virtual void a15();
    virtual void a16();
    virtual void a17();
    virtual void a18();
    virtual void a19();
    virtual void a20();
    virtual void a21();
    virtual void a22();
    virtual void a23();
    virtual void a24();
    virtual void a25();
    virtual void a26();
    virtual void a27();
    virtual void a28();
    virtual void a29();
    virtual void a30();
    virtual void a31();
    virtual void a32();
    virtual void a33();
    virtual void a34();
    virtual void a35();
    virtual void a36();
    virtual void a37();
    virtual void a38();
    virtual void a39();
    virtual void a40();
    virtual void target();
};
struct Movie {
    char m_pad[0x18];
    ASMovieRootBase* pASMovieRoot;
    void SetExternalInterfaceRetVal();
};

void Movie::SetExternalInterfaceRetVal() { pASMovieRoot->target(); }
}   // namespace ns_Scaleform_GFx_Movie_SetExternalInterfaceRetVal

// @f4 0x142109420  Scaleform/gfx/GFx_PlayerImpl.cpp:5708
namespace ns_Scaleform_GFx_MovieImpl_SetGeolocationInterval {
typedef uint64_t vfunc_t(...);

namespace Scaleform {
namespace GFx {
class MovieImpl;
}
}
namespace Scaleform {
namespace GFx {
class MovieImpl {
public:
    void SetGeolocationInterval(int geolocationId, int interval);
};
}
}

uint8_t Scaleform_RefCountImpl_Release(int64_t *);

// src: PC_PDB_2019 0x142109420
void Scaleform::GFx::MovieImpl::SetGeolocationInterval(int geolocationId, int interval)
{
    uint8_t *self = (uint8_t *)this;
    struct { int64_t *v; } w_v1;

    w_v1.v = (int64_t *)(*(vfunc_t *)(*(vfunc_t **)(*(int64_t *)(self + 0x10) + 0x18)))(self + 0x10,0xb);
    if (w_v1.v != (int64_t *)0x0) {
        (*(vfunc_t *)(*(vfunc_t **)(*w_v1.v + 0x28)))(w_v1.v,geolocationId,interval);
        Scaleform_RefCountImpl_Release(w_v1.v);
    }
    return;
}
}   // namespace ns_Scaleform_GFx_MovieImpl_SetGeolocationInterval

// @f4 0x1421094a0  Scaleform/gfx/GFx_PlayerImpl.cpp:4831
namespace ns_Scaleform_GFx_MovieImpl_SetIMECandidateListStyle {
namespace Scaleform {
struct MemoryHeap {
    virtual void v00(); virtual void v08(); virtual void v10(); virtual void v18();
    virtual void v20(); virtual void v28(); virtual void v30(); virtual void v38();
    virtual void v40(); virtual void v48();
    virtual void* Alloc(unsigned __int64 size, const void* info); // +0x50
};

struct Viewport {
    int f00, f04, f08, f0c, f10, f14, f18, f1c, f20, f24, f28; // 0x2c bytes

    static void* operator new(unsigned __int64 sz, MemoryHeap* h) {
        return h->Alloc(sz, 0);
    }
    static void operator delete(void*, MemoryHeap*) {}
};

struct MovieImpl {
    char pad00[0x40];
    MemoryHeap* pHeap;              // +0x40
    char pad48[0x2F40];
    Viewport* pViewport;  // +0x2F88

    void SetViewport(const Viewport& vp);
};

void MovieImpl::SetViewport(const Viewport& st) {
    if (!pViewport) {
        pViewport = new (pHeap) Viewport(st);
    } else {
        *pViewport = st;
    }
}
}
}   // namespace ns_Scaleform_GFx_MovieImpl_SetIMECandidateListStyle

// @f4 0x142109790  Scaleform/gfx/GFx_PlayerImpl.cpp:3661
namespace ns_Scaleform_GFx_MovieImpl_SetKeyboardListener {
struct MovieImpl;

struct MovieImpl
{
    uint8_t pad0[0x2230];
    unsigned char m2230; // +0x2230
    void SetKeyboardListener();
};

void Scaleform_GFx_KeyboardState_SetListener(void*);

void MovieImpl::SetKeyboardListener()
{
    Scaleform_GFx_KeyboardState_SetListener(&m2230);
}
}   // namespace ns_Scaleform_GFx_MovieImpl_SetKeyboardListener

// @f4 0x1421097a0  Scaleform/gfx/GFx_PlayerImpl.cpp:184
// An object holding two pointers at +0x10 and +0x18 and a flag byte at +0x20.
struct PairAndFlag
{
	void* unk00;
	void* unk08;
	void* m_first;   // 10
	void* m_second;  // 18
	bool m_flag;     // 20

	void Scaleform_GFx_ASUserData_SetLastObjectValue(void* a_first, void* a_second, bool a_flag);
};

// Sets both pointers and the flag.
void PairAndFlag::Scaleform_GFx_ASUserData_SetLastObjectValue(void* a_first, void* a_second, bool a_flag)
{
	m_first = a_first;
	m_second = a_second;
	m_flag = a_flag;
}

// @f4 0x142109ac0  Scaleform/gfx/GFx_PlayerImpl.cpp:4367
namespace ns_Scaleform_GFx_MovieImpl_SetModalClip {
struct MemoryManager;

struct ManagerVtbl;

struct Manager
{
    ManagerVtbl* vtbl;
};

struct ManagerVtbl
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
    void (*unk60)(Manager* self, void* block);
};

extern MemoryManager* Scaleform_Memory_pGlobalHeap;

struct CharacterHandle
{
    int refCount;
};

struct Sprite
{
    uint8_t unk00[0x70];
    CharacterHandle* block;   // 70
};

struct Slot
{
    uint8_t unk00[0x28];
    CharacterHandle* block;   // 28
    uint8_t unk30[0x30];
};

struct MovieImpl
{
    uint8_t unk00[0x2958];
    Slot slots[15];  // 2958
    uint8_t unk2ef8[0x5c];
    uint8_t slotIndex[16];     // 2f54
    void SetModalClip(Sprite* source, uint32_t index);
};

void Scaleform_GFx_CharacterHandle_dtor(void* block);
CharacterHandle* Scaleform_GFx_DisplayObject_CreateCharacterHandle(Sprite* source);

static inline void Release(CharacterHandle* block)
{
    if (block != 0)
    {
        if (--block->refCount <= 0)
        {
            Scaleform_GFx_CharacterHandle_dtor(block);
            Manager* manager = (Manager*)Scaleform_Memory_pGlobalHeap;
            manager->vtbl->unk60(manager, block);
        }
    }
}

void MovieImpl::SetModalClip(Sprite* pmovie, uint32_t controllerIdx)
{
    Slot* slot = &slots[slotIndex[controllerIdx]];
    if (pmovie == 0)
    {
        Release(slot->block);
        slot->block = 0;
        return;
    }
    CharacterHandle* block = pmovie->block;
    if (block == 0)
    {
        block = Scaleform_GFx_DisplayObject_CreateCharacterHandle(pmovie);
    }
    if (block != 0)
    {
        ++block->refCount;
    }
    Release(slot->block);
    slot->block = block;
}
}   // namespace ns_Scaleform_GFx_MovieImpl_SetModalClip

// @f4 0x142109b90  Scaleform/gfx/GFx_PlayerImpl.h:674
// Reasoned: a mode at 0x2220 clamped to 1.
struct Scaleform_GFx_MovieImpl_SetMouseCursorCount_Object
{
    void Scaleform_GFx_MovieImpl_SetMouseCursorCount(uint32_t mode);

    uint8_t  unk0000[0x2220];
    uint32_t mode; // 0x2220
};

void Scaleform_GFx_MovieImpl_SetMouseCursorCount_Object::Scaleform_GFx_MovieImpl_SetMouseCursorCount(uint32_t value)
{
    mode = value <= 1 ? value : 1;
}

// @f4 0x142109bb0  Scaleform/gfx/GFx_PlayerImpl.h:873
namespace ns_Scaleform_GFx_MovieImpl_SetMovieDefImpl {
struct MovieDefImpl {
    void Scaleform_GFx_Resource_AddRef() throw();
    void Scaleform_GFx_Resource_Release() throw();
};

struct MovieImpl {
    char pad[0x48];
    MovieDefImpl* ref;   // 0x48
    void Scaleform_GFx_MovieImpl_SetMovieDefImpl(MovieDefImpl* newRef);
};

void MovieImpl::Scaleform_GFx_MovieImpl_SetMovieDefImpl(MovieDefImpl* p)
{
    if (p)
        p->Scaleform_GFx_Resource_AddRef();
    if (ref)
        ref->Scaleform_GFx_Resource_Release();
    ref = p;
}
}   // namespace ns_Scaleform_GFx_MovieImpl_SetMovieDefImpl

// @f4 0x142109bf0  Scaleform/gfx/GFx_PlayerImpl.cpp:5588
namespace ns_Scaleform_GFx_MovieImpl_SetMultitouchInputMode {
// src: PC_PDB_2019 0x142109bf0
// Scaleform::GFx::MovieImpl::SetMultitouchInputMode

// Scaleform::RefCountVImpl::Release, bound to 0x14210ec90 by the shared symbol map.
extern "C" void Scaleform_RefCountImpl_Release(void* object);

class MultitouchInterface {
public:
    virtual ~MultitouchInterface();
    virtual void AddRef();
    virtual void GetRefCount();
    virtual bool SetMultitouchInputMode(int mode);
};

class StateBag {
public:
    virtual ~StateBag();
    virtual void AddRef();
    virtual void GetRefCount();
    virtual MultitouchInterface* GetInterface(int id);
};

struct MmtCtx {
    MultitouchInterface* interface;
};

namespace Scaleform { namespace GFx {

class MovieImpl {
public:
    enum MultitouchInputMode {
        MIM_NoMultitouch,
        MIM_OneFinger,
        MIM_MultipleFinger
    };

    void SetMultitouchInputMode(MultitouchInputMode mode);

private:
    char _movieBase[0x10];
    StateBag _objectInterface;
    char _fields[0x3110 - 0x10 - sizeof(StateBag)];
    MultitouchInputMode MultitouchMode;
};

// src: PC_PDB_2019 0x142109bf0
void MovieImpl::SetMultitouchInputMode(MultitouchInputMode mode)
{
    MmtCtx ctx;
    ctx.interface = _objectInterface.GetInterface(7);
    if (ctx.interface) {
        if (ctx.interface->SetMultitouchInputMode(mode))
            MultitouchMode = mode;
        Scaleform_RefCountImpl_Release(ctx.interface);
    }
}

} }
}   // namespace ns_Scaleform_GFx_MovieImpl_SetMultitouchInputMode

// @f4 0x142109d50  Scaleform/gfx/GFx_PlayerImpl.cpp:3695
namespace ns_Scaleform_GFx_MovieImpl_SetPause {
// src: PC_PDB_2019 0x142109d50 (function name, parameter name)
// src: PDB 1.10.155 (class, member and layout of the stand-in types; the gaps and virtual slots are named by offset)
namespace Scaleform
{
    // src: PDB 1.10.155 (class Timer, GetTicks)
    class Timer
    {
    public:
        static unsigned __int64 GetTicks();
    };

    namespace GFx
    {
        // src: PDB 1.10.155 (class, members pPlayNext, SetPause as a virtual)
        class InteractiveObject
        {
        public:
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
            virtual void unknown290();
            virtual void unknown298();
            virtual void unknown2a0();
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
            virtual void SetPause(bool pause);

            unsigned char unknown300[0x90 - 0x8];
            InteractiveObject* pPlayNext;
        };

        // src: PDB 1.10.155 (flag test and set helpers of the library)
        template <unsigned flagBit, class T>
        inline bool G_IsFlagSet(T flags)
        {
            return (flags & flagBit) != 0;
        }

        template <unsigned flagBit, class T>
        inline void G_SetFlag(T& flags, bool state)
        {
            if (state)
                flags |= flagBit;
            else
                flags &= ~flagBit;
        }

        // src: PDB 1.10.155 (class, members StartTickMs, PauseTickMs, pPlayListHead, Flags; SetPause)
        class MovieImpl
        {
        public:
            enum
            {
                Flag_Paused = 0x100000
            };

            virtual void SetPause(bool pause);

            unsigned char unknown008[0x2918 - 0x8];
            unsigned __int64 StartTickMs;
            unsigned __int64 PauseTickMs;
            unsigned char unknown2928[0x2f68 - 0x2928];
            InteractiveObject* pPlayListHead;
            unsigned char unknown2f70[0x2f80 - 0x2f70];
            unsigned long Flags;
        };

        void MovieImpl::SetPause(bool pause)
        {
            if ((G_IsFlagSet<Flag_Paused>(Flags) && pause) || (!G_IsFlagSet<Flag_Paused>(Flags) && !pause))
                return;
            G_SetFlag<Flag_Paused>(Flags, pause);
            if (pause)
                PauseTickMs = Timer::GetTicks() / 1000;
            else
                StartTickMs += (Timer::GetTicks() / 1000 - PauseTickMs);

            InteractiveObject* pnextCh = 0;
            for (InteractiveObject* pcurCh = pPlayListHead; pcurCh; pcurCh = pnextCh)
            {
                pnextCh = pcurCh->pPlayNext;
                pcurCh->SetPause(pause);
            }
        }
    }
}
}   // namespace ns_Scaleform_GFx_MovieImpl_SetPause

// @f4 0x142109e40  Scaleform/gfx/GFx_PlayerImpl.cpp:3724
namespace ns_Scaleform_GFx_MovieImpl_SetPlayState {
struct Arg;
// Takes the forwarded argument.  src: reasoned name
struct InteractiveObject {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Unknown07();
    virtual void Unknown08();
    virtual void Unknown09();
    virtual void Unknown10();
    virtual void Unknown11();
    virtual void Unknown12();
    virtual void Unknown13();
    virtual void Unknown14();
    virtual void Unknown15();
    virtual void Unknown16();
    virtual void Unknown17();
    virtual void Unknown18();
    virtual void Unknown19();
    virtual void Unknown20();
    virtual void Unknown21();
    virtual void Unknown22();
    virtual void Unknown23();
    virtual void Unknown24();
    virtual void Unknown25();
    virtual void Unknown26();
    virtual void Unknown27();
    virtual void Unknown28();
    virtual void Unknown29();
    virtual void Unknown30();
    virtual void Unknown31();
    virtual void Unknown32();
    virtual void Unknown33();
    virtual void Unknown34();
    virtual void Unknown35();
    virtual void Unknown36();
    virtual void Unknown37();
    virtual void Unknown38();
    virtual void Unknown39();
    virtual void Unknown40();
    virtual void Unknown41();
    virtual void Unknown42();
    virtual void Unknown43();
    virtual void Unknown44();
    virtual void Unknown45();
    virtual void Unknown46();
    virtual void Unknown47();
    virtual void Unknown48();
    virtual void Unknown49();
    virtual void Unknown50();
    virtual void Unknown51();
    virtual void Unknown52();
    virtual void Unknown53();
    virtual void Unknown54();
    virtual void Unknown55();
    virtual void Unknown56();
    virtual void Unknown57();
    virtual void Unknown58();
    virtual void Unknown59();
    virtual void Unknown60();
    virtual void Unknown61();
    virtual void Unknown62();
    virtual void Unknown63();
    virtual void Unknown64();
    virtual void Unknown65();
    virtual void Unknown66();
    virtual void Unknown67();
    virtual void Unknown68();
    virtual void Unknown69();
    virtual void Unknown70();
    virtual void Unknown71();
    virtual void Unknown72();
    virtual void Unknown73();
    virtual void Unknown74();
    virtual void Unknown75();
    virtual void Unknown76();
    virtual void Unknown77();
    virtual void Unknown78();
    virtual void Unknown79();
    virtual void Unknown80();
    virtual void Unknown81();
    virtual void Unknown82();
    virtual void Unknown83();
    virtual void Unknown84();
    virtual void Unknown85();
    virtual void Unknown86();
    virtual void Unknown87();
    virtual void Unknown88();
    virtual void Unknown89();
    virtual void Unknown90();
    virtual void Unknown91();
    virtual void Unknown92();
    virtual void Unknown93();
    virtual void Unknown94();
    virtual void Unknown95();
    virtual void Unknown96();
    virtual void Unknown97();
    virtual void Unknown98();
    virtual void Unknown99();
    virtual void Unknown100();
    virtual void Unknown101();
    virtual void Unknown102();
    virtual void Unknown103();
    virtual void Unknown104();
    virtual void Unknown105();
    virtual void Unknown106();
    virtual void Unknown107();
    virtual void Unknown108();
    virtual void Unknown109();
    virtual void Unknown110();
    virtual void Unknown111();
    virtual void Unknown112();
    virtual void Unknown113();
    virtual void Handle(Arg* arg) = 0;  // vtable +0x390
};

// An object with an optional part at +0x50.  src: reasoned name
struct MovieImpl {
    char unknown000[0x50];
    InteractiveObject* part;

    void Scaleform_GFx_MovieImpl_SetPlayState(Arg* arg);
};

// Forwards the argument to the part, if there is one.
void MovieImpl::Scaleform_GFx_MovieImpl_SetPlayState(Arg* s)
{
    if (part)
        part->Handle(s);
}
}   // namespace ns_Scaleform_GFx_MovieImpl_SetPlayState

// @f4 0x142109e60  Scaleform/render/render_point3.h:37
namespace ns_Scaleform_Render_Point3_float_SetPoint {
// Three floats.
struct Point3
{
	float x;  // 00
	float y;  // 04
	float z;  // 08

	void Scaleform_Render_Point3_float_SetPoint(float a_x, float a_y, float a_z);
};

// Sets the three components.
void Point3::Scaleform_Render_Point3_float_SetPoint(float x2, float y2, float z2)
{
	x = x2;
	y = y2;
	z = z2;
}
}   // namespace ns_Scaleform_Render_Point3_float_SetPoint

// @f4 0x142109e70  Scaleform/render/Render_ScreenToWorld.h:44
struct Value
{
    float element1;
    float element2;
    float element3;
    float element4;
    float element5;
    float element6;
    float element7;
    float element8;
    float element9;
    float element10;
    float element11;
    float element12;
    float element13;
    float element14;
    float element15;
    float element16;
};

struct Destination
{
    char prefix[16];
    Value value;
};

void Scaleform_Render_ScreenToWorld_SetProjection(Destination* destination, const Value* source)
{
    destination->value.element1 = source->element1;
    destination->value.element2 = source->element2;
    destination->value.element3 = source->element3;
    destination->value.element4 = source->element4;
    destination->value.element5 = source->element5;
    destination->value.element6 = source->element6;
    destination->value.element7 = source->element7;
    destination->value.element8 = source->element8;
    destination->value.element9 = source->element9;
    destination->value.element10 = source->element10;
    destination->value.element11 = source->element11;
    destination->value.element12 = source->element12;
    destination->value.element13 = source->element13;
    destination->value.element14 = source->element14;
    destination->value.element15 = source->element15;
    destination->value.element16 = source->element16;
}

// @f4 0x142109ed0  Scaleform/gfx/GFx_PlayerImpl.cpp:1297
extern "C" void Scaleform_GFx_MovieImpl_SetProjectionMatrix3D(void* self, void* arg)
{
    void* obj = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0x18);
    void** vtable = *reinterpret_cast<void***>(obj);
    typedef void* (*GetFunc)(void*, void*);
    void* result = reinterpret_cast<GetFunc>(vtable[0x10])(obj, nullptr);
    if (result != nullptr) {
        void** rvtable = *reinterpret_cast<void***>(result);
        typedef void (*CallFunc)(void*, void*);
        CallFunc call = reinterpret_cast<CallFunc>(rvtable[7]);
        call(result, arg);
    }
}

// @f4 0x142109fa0  Scaleform/gfx/GFx_PlayerImpl.h:760
struct Scaleform__GFx__MovieImpl
{
    void SetSafeRect(float x, float y, float width, float height)
    {
        ((float*)this)[0x100 / 4] = x;
        (((float*)this))[0x104 / 4] = y;
        ((float*)this)[0x108 / 4] = width;
        ((float*)this)[0x10c / 4] = height;
    }
};

void Scaleform_GFx_MovieImpl_SetSafeRect(void* apThis, const Scaleform__GFx__MovieImpl* arLocation)
{
    Scaleform__GFx__MovieImpl* pThis;
    pThis = (Scaleform__GFx__MovieImpl*)apThis;
    float x;
    x = ((float*)arLocation)[0];
    pThis->SetSafeRect(x, ((((float*)arLocation))[1]), (((float*)arLocation)[2]), (((float*)arLocation)[3]));
}

// @f4 0x142109fd0  Scaleform/gfx/GFx_PlayerImpl.h:1216
// src: REASONED sets or clears one field bit according to the requested state.
void SetDwordBitAt2F80Mask4000(uint32_t* fields, bool enabled) {
    if (enabled) {
        fields[3040] |= 0x4000;
    } else {
        fields[3040] &= ~0x4000;
    }
}

// @f4 0x14210a100  Scaleform/gfx/GFx_Input.h:428
namespace ns_Scaleform_GFx_MouseState_SetTopmostEntity {
class MemoryHeap
{
public:
    virtual void v00();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void v09();
    virtual void v0a();
    virtual void Realloc();
    virtual void Free(void* block);     // 0x60
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
inline MemoryHeap& GetAllocator_14210a100() { return *Scaleform_Memory_pGlobalHeap; }

namespace Scaleform {

class WeakPtrProxy
{
public:
    int32_t RefCount;
    void Release()
    {
        if (--RefCount == 0)
            GetAllocator_14210a100().Free(this);
    }
};

class RefCountWeakSupportImpl
{
public:
    virtual ~RefCountWeakSupportImpl();
    WeakPtrProxy* CreateWeakProxy() const;
};

namespace GFx {

class InteractiveObject : public RefCountWeakSupportImpl
{
};

template <class T>
class WeakPtr
{
public:
    WeakPtr& operator=(const WeakPtr& other)
    {
        if (other.pProxy)
            other.pProxy->RefCount++;
        if (pProxy)
            pProxy->Release();
        pProxy = other.pProxy;
        return *this;
    }
    void Assign(WeakPtrProxy* proxy)
    {
        if (pProxy)
            pProxy->Release();
        pProxy = proxy;
    }

    WeakPtrProxy* pProxy;
};

class MouseState
{
public:
    void SetTopmostEntity(InteractiveObject* pch);

    WeakPtr<InteractiveObject> TopmostEntity;
    WeakPtr<InteractiveObject> PrevTopmostEntity;
    WeakPtr<InteractiveObject> ActiveEntity;
    char pad18[0x34];
    bool TopmostEntityIsNull : 1;
    bool PrevTopmostEntityWasNull : 1;
    bool MouseInsideEntityLast : 1;
    bool MouseMoved : 1;
    bool Activated : 1;
};

// src: PC_PDB_2019 0x14210a100
void MouseState::SetTopmostEntity(InteractiveObject* pch)
{
    PrevTopmostEntity = TopmostEntity;
    PrevTopmostEntityWasNull = TopmostEntityIsNull;
    if (pch)
        TopmostEntity.Assign(pch->CreateWeakProxy());
    else
        TopmostEntity.Assign(0);
    TopmostEntityIsNull = !pch;
}

}
}
}   // namespace ns_Scaleform_GFx_MouseState_SetTopmostEntity

// @f4 0x14210a1d0  Scaleform/gfx/GFx_PlayerImpl.h:850
namespace ns_Scaleform_GFx_MovieImpl_SetUserData {
struct MovieImpl {
    char m_pad_0x0[0x2228];
    void* m_value;
};

void Scaleform_GFx_MovieImpl_SetUserData(MovieImpl* self, void* ud) { self->m_value = ud; }
}   // namespace ns_Scaleform_GFx_MovieImpl_SetUserData

// @f4 0x14210a1e0  Scaleform/gfx/GFx_PlayerImpl.cpp:223
namespace ns_Scaleform_GFx_Movie_SetVariable {
struct ASMovieRootBase {
    virtual void a0();
    virtual void a1();
    virtual void a2();
    virtual void a3();
    virtual void a4();
    virtual void a5();
    virtual void a6();
    virtual void a7();
    virtual void a8();
    virtual void a9();
    virtual void a10();
    virtual void a11();
    virtual void a12();
    virtual void a13();
    virtual void a14();
    virtual void a15();
    virtual void a16();
    virtual void a17();
    virtual void a18();
    virtual void a19();
    virtual void a20();
    virtual void a21();
    virtual void a22();
    virtual void a23();
    virtual void a24();
    virtual void a25();
    virtual void a26();
    virtual void a27();
    virtual void a28();
    virtual void a29();
    virtual void a30();
    virtual void a31();
    virtual void a32();
    virtual void a33();
    virtual void a34();
    virtual void a35();
    virtual void a36();
    virtual void a37();
    virtual void a38();
    virtual void a39();
    virtual void a40();
    virtual void a41();
    virtual void a42();
    virtual void a43();
    virtual void a44();
    virtual void a45();
    virtual void a46();
    virtual void a47();
    virtual void a48();
    virtual void target();
};
struct Movie {
    char m_pad[0x18];
    ASMovieRootBase* pASMovieRoot;
    void SetVariable();
};

void Movie::SetVariable() { pASMovieRoot->target(); }
}   // namespace ns_Scaleform_GFx_Movie_SetVariable

// @f4 0x14210a1f0  Scaleform/gfx/GFx_PlayerImpl.cpp:230
class Scaleform_GFx_Movie_SetVariableArray_Target
{
public:
    virtual void Unk000();
    virtual void Unk001();
    virtual void Unk002();
    virtual void Unk003();
    virtual void Unk004();
    virtual void Unk005();
    virtual void Unk006();
    virtual void Unk007();
    virtual void Unk008();
    virtual void Unk009();
    virtual void Unk00A();
    virtual void Unk00B();
    virtual void Unk00C();
    virtual void Unk00D();
    virtual void Unk00E();
    virtual void Unk00F();
    virtual void Unk010();
    virtual void Unk011();
    virtual void Unk012();
    virtual void Unk013();
    virtual void Unk014();
    virtual void Unk015();
    virtual void Unk016();
    virtual void Unk017();
    virtual void Unk018();
    virtual void Unk019();
    virtual void Unk01A();
    virtual void Unk01B();
    virtual void Unk01C();
    virtual void Unk01D();
    virtual void Unk01E();
    virtual void Unk01F();
    virtual void Unk020();
    virtual void Unk021();
    virtual void Unk022();
    virtual void Unk023();
    virtual void Unk024();
    virtual void Unk025();
    virtual void Unk026();
    virtual void Unk027();
    virtual void Unk028();
    virtual void Unk029();
    virtual void Unk02A();
    virtual void Unk02B();
    virtual void Unk02C();
    virtual void Unk02D();
    virtual void Unk02E();
    virtual void Unk02F();
    virtual void Unk030();
    virtual void Unk031();
    virtual void Unk032();    virtual void* Handle(void* a, void* b, void* c, void* d); // 0x198
};

// Reasoned: forwards to the object at 0x18.
struct Scaleform_GFx_Movie_SetVariableArray_Forwarder
{
    void* Scaleform_GFx_Movie_SetVariableArray(void* a, void* b, void* c, void* d);

    uint8_t         unk00[0x18];
    Scaleform_GFx_Movie_SetVariableArray_Target* target; // 0x18
};

void* Scaleform_GFx_Movie_SetVariableArray_Forwarder::Scaleform_GFx_Movie_SetVariableArray(void* a, void* b, void* c, void* d)
{
    return target->Handle(a, b, c, d);
}

// @f4 0x14210a200  Scaleform/gfx/GFx_PlayerImpl.cpp:236
namespace ns_Scaleform_GFx_Movie_SetVariableArraySize {
struct ASMovieRootBase {
    virtual void a0();
    virtual void a1();
    virtual void a2();
    virtual void a3();
    virtual void a4();
    virtual void a5();
    virtual void a6();
    virtual void a7();
    virtual void a8();
    virtual void a9();
    virtual void a10();
    virtual void a11();
    virtual void a12();
    virtual void a13();
    virtual void a14();
    virtual void a15();
    virtual void a16();
    virtual void a17();
    virtual void a18();
    virtual void a19();
    virtual void a20();
    virtual void a21();
    virtual void a22();
    virtual void a23();
    virtual void a24();
    virtual void a25();
    virtual void a26();
    virtual void a27();
    virtual void a28();
    virtual void a29();
    virtual void a30();
    virtual void a31();
    virtual void a32();
    virtual void a33();
    virtual void a34();
    virtual void a35();
    virtual void a36();
    virtual void a37();
    virtual void a38();
    virtual void a39();
    virtual void a40();
    virtual void a41();
    virtual void a42();
    virtual void a43();
    virtual void a44();
    virtual void a45();
    virtual void a46();
    virtual void a47();
    virtual void a48();
    virtual void a49();
    virtual void a50();
    virtual void a51();
    virtual void target();
};
struct Movie {
    char m_pad[0x18];
    ASMovieRootBase* pASMovieRoot;
    void SetVariableArraySize();
};

void Movie::SetVariableArraySize() { pASMovieRoot->target(); }
}   // namespace ns_Scaleform_GFx_Movie_SetVariableArraySize

// @f4 0x14210a210  Scaleform/gfx/GFx_PlayerImpl.h:768
// src: REASONED sets or clears one field bit according to the requested state.
void SetDwordBitAt2F80Mask4(uint32_t* fields, bool enabled) {
    if (enabled) {
        fields[3040] |= 0x4;
    } else {
        fields[3040] &= ~0x4;
    }
}

// @f4 0x14210a230  Scaleform/render/Render_ScreenToWorld.h:43
struct Scaleform_Render_ScreenToWorld_SetView_Src {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
    uint32_t unk20;
    uint32_t unk24;
    uint32_t unk28;
    uint32_t unk2c;
};

struct Scaleform_Render_ScreenToWorld_SetView_Dst {
    uint8_t unk00[0x50];
    uint32_t unk50;
    uint32_t unk54;
    uint32_t unk58;
    uint32_t unk5c;
    uint32_t unk60;
    uint32_t unk64;
    uint32_t unk68;
    uint32_t unk6c;
    uint32_t unk70;
    uint32_t unk74;
    uint32_t unk78;
    uint32_t unk7c;
};

extern "C" void Scaleform_Render_ScreenToWorld_SetView(Scaleform_Render_ScreenToWorld_SetView_Dst* self, Scaleform_Render_ScreenToWorld_SetView_Src* src)
{
    self->unk50 = src->unk00;
    self->unk54 = src->unk04;
    self->unk58 = src->unk08;
    self->unk5c = src->unk0c;
    self->unk60 = src->unk10;
    self->unk64 = src->unk14;
    self->unk68 = src->unk18;
    self->unk6c = src->unk1c;
    self->unk70 = src->unk20;
    self->unk74 = src->unk24;
    self->unk78 = src->unk28;
    self->unk7c = src->unk2c;
}

// @f4 0x14210a280  Scaleform/gfx/GFx_PlayerImpl.cpp:1321
// The state a snapshot hands to the handler.  src: reasoned name
struct Snapshot {
    int32_t p00;
    int32_t p04;
    int32_t p08;
    int32_t p0C;
    int32_t p10;
    int32_t p14;
    int32_t p18;
    int32_t p1C;
    int32_t p20;
    int32_t p24;
    int32_t serial;
    float p2C;
    float p30;

    Snapshot() {}

    Snapshot& operator=(const Snapshot& other)
    {
        p00 = other.p00;
        p04 = other.p04;
        p08 = other.p08;
        p0C = other.p0C;
        p10 = other.p10;
        p14 = other.p14;
        serial = other.serial;
        p18 = other.p18;
        p1C = other.p1C;
        p20 = other.p20;
        p24 = other.p24;
        p2C = other.p2C;
        p30 = other.p30;
        return *this;
    }
};

class SnapshotSource {
public:
    virtual void slot00();
    virtual void slot08();
    virtual void slot10();
    virtual void slot18();
    virtual void slot20();
    virtual void slot28();
    virtual void slot30();
    virtual void slot38();
    virtual void slot40();
    virtual void slot48();
    virtual void slot50();
    virtual void slot58();
    virtual void takeSnapshot(const Snapshot& snapshot);
    void update(uint32_t value);

    uint8_t padding[0x98];
    Snapshot snapshot;
    uint8_t padding2[0x18];
    uint32_t pEC;
};

// Records the new value, snapshots the state and hands it to the handler.  src: reasoned name
void SnapshotSource::update(uint32_t value)
{
    this->pEC = value;
    Snapshot copy;
    copy = snapshot;
    ++snapshot.serial;
    takeSnapshot(copy);
}

// @f4 0x14210a330  Scaleform/gfx/GFx_PlayerImpl.cpp:1281
extern "C" void Scaleform_GFx_MovieImpl_SetViewMatrix3D(void* self, void* arg)
{
    void* obj = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0x18);
    void** vtbl = *reinterpret_cast<void***>(obj);
    typedef void* (__fastcall *Fn80)(void*, void*);
    void* result = reinterpret_cast<Fn80>(vtbl[0x10])(obj, nullptr);
    if (result != nullptr) {
        void** rvtbl = *reinterpret_cast<void***>(result);
        typedef void (__fastcall *Fn50)(void*, void*);
        reinterpret_cast<Fn50>(rvtbl[0x0a])(result, arg);
    }
}

// @f4 0x14210a370  Scaleform/gfx/GFx_PlayerImpl.cpp:1309
namespace ns_Scaleform_GFx_MovieImpl_SetViewScaleMode {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_PlayerImpl.cpp, MovieImpl::SetViewScaleMode (line 1308)
// src: Scaleform GFx 4.3.28, Src/Render/Render_Viewport.h (Viewport), Src/GFx/GFx_Event.h (Event, ClippingEvent)
// src: PC_PDB_2019 0x14210a370
namespace Scaleform {
namespace GFx {

namespace Movie {
enum ScaleModeType
{
    SM_NoScale = 0,
    SM_ShowAll = 1
};
}
using Movie::ScaleModeType;
using Movie::SM_NoScale;

struct Viewport
{
    int      BufferWidth, BufferHeight;
    int      Left, Top;
    int      Width, Height;
    int      ScissorLeft, ScissorTop;
    int      ScissorWidth, ScissorHeight;
    unsigned Flags;
    float    Scale[2];

    Viewport() {}
    Viewport(const Viewport& o)
    {
        BufferWidth = o.BufferWidth; BufferHeight = o.BufferHeight;
        Left = o.Left; Top = o.Top;
        Width = o.Width; Height = o.Height;
        Flags = o.Flags;
        ScissorLeft = o.ScissorLeft; ScissorTop = o.ScissorTop;
        ScissorWidth = o.ScissorWidth;
        Scale[0] = o.Scale[0]; Scale[1] = o.Scale[1];
        ScissorHeight = o.ScissorHeight;
    }
};

class Event
{
public:
    enum EventType
    {
        EnableClipping = 0x18,
        DisableClipping = 0x19
    };
    Event(EventType t) : Type(t), Flag(0) {}
    EventType     Type;
    unsigned char Flag;
};

class ClippingEvent : public Event
{
public:
    ClippingEvent(EventType eventType) : Event(eventType) {}
};

class MovieImpl;

class UserEventHandler
{
public:
    virtual void vf0();
    virtual void HandleEvent(MovieImpl* pmovie, const Event& event);
};

class MovieImpl
{
public:
    virtual void vf0(); virtual void vf1(); virtual void vf2(); virtual void vf3();
    virtual void vf4(); virtual void vf5(); virtual void vf6(); virtual void vf7();
    virtual void vf8(); virtual void vf9(); virtual void vf10(); virtual void vf11();
    virtual void SetViewport(const Viewport& vp);
    void SetViewScaleMode(ScaleModeType scaleMode);

    unsigned char     pad00[0xa0 - 8];
    Viewport          mViewport;
    unsigned char     pad01[0xe8 - 0xa0 - sizeof(Viewport)];
    ScaleModeType     ViewScaleMode;
    unsigned char     pad02[0x228 - 0xec];
    UserEventHandler* pUserEventHandler;
};


void MovieImpl::SetViewScaleMode(ScaleModeType scaleMode)
{
    if (pUserEventHandler)
    {
        pUserEventHandler->HandleEvent(this, ClippingEvent(scaleMode == SM_NoScale ? Event::DisableClipping : Event::EnableClipping));
    }
    ViewScaleMode = scaleMode;
    Viewport v(mViewport);
    ++mViewport.Flags;
    SetViewport(v);
}

}
}
}   // namespace ns_Scaleform_GFx_MovieImpl_SetViewScaleMode

// @f4 0x14210a460  Scaleform/gfx/GFx_PlayerImpl.cpp:966
namespace ns_Scaleform_GFx_MovieImpl_SetViewport {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_PlayerImpl.cpp, MovieImpl::SetViewport
// src: PC_PDB_2019 0x14210a460

extern "C" int memcmp(const void*, const void*, size_t);

namespace Scaleform { namespace Render {

struct Viewport
{
    int   BufferWidth, BufferHeight;
    int   Left, Top, Width, Height;
    int   ScissorLeft, ScissorTop, ScissorWidth, ScissorHeight;
    unsigned Flags;
};

template<typename T>
struct Rect
{
    T x1, y1, x2, y2;
    Rect() {}
    Rect(const Rect& r) : x1(r.x1), y1(r.y1), x2(r.x2), y2(r.y2) {}
    bool operator == (const Rect& r) const
    {
        return x1 == r.x1 && x2 == r.x2 && y1 == r.y1 && y2 == r.y2;
    }
    bool operator != (const Rect& r) const { return !(*this == r); }
};
typedef Rect<float> RectF;

struct Matrix2x4F { float M[2][4]; };
struct Color { unsigned Raw; };

class TreeNode
{
public:
    void Scaleform_Render_TreeNode_SetMatrix(const Matrix2x4F& m);
    void SetMatrix(const Matrix2x4F& m) { Scaleform_Render_TreeNode_SetMatrix(m); }
};

class TreeRoot : public TreeNode
{
public:
    void Scaleform_Render_TreeRoot_SetViewport(const Viewport& vp);
    void Scaleform_Render_TreeRoot_SetBackgroundColor(const Color& c);
    void SetViewport(const Viewport& vp) { Scaleform_Render_TreeRoot_SetViewport(vp); }
    void SetBackgroundColor(const Color& c) { Scaleform_Render_TreeRoot_SetBackgroundColor(c); }
};

}}

namespace Scaleform { namespace GFx {

struct Viewport : public Render::Viewport
{
    float Scale, AspectRatio;
};

class ASMovieRootBase
{
public:
    virtual void FUN_s0();
    virtual void FUN_s1();
    virtual void FUN_s2();
    virtual void FUN_s3();
    virtual void FUN_s4();
    virtual void FUN_s5();
    virtual void FUN_s6();
    virtual void FUN_s7();
    virtual void FUN_s8();
    virtual void FUN_s9();
    virtual void FUN_s10();
    virtual void FUN_s11();
    virtual void FUN_s12();
    virtual void FUN_s13();
    virtual void FUN_s14();
    virtual void FUN_s15();
    virtual void FUN_s16();
    virtual void FUN_s17();
    virtual void FUN_s18();
    virtual void NotifyOnResize();
};

template<unsigned mask> inline void G_SetFlag(unsigned& flags, bool value)
{
    if(value)
        flags |= mask;
    else
        flags &= ~mask;
}

class MovieImpl
{
public:
    enum { SM_NoScale = 0, SM_ShowAll = 1, SM_ExactFit = 2, SM_NoBorder = 3 };
    virtual void SetViewport(const Viewport& viewDesc);
    void Scaleform_GFx_MovieImpl_UpdateViewport();
    void UpdateViewport() { Scaleform_GFx_MovieImpl_UpdateViewport(); }

    char                  pad0[0x10];
    ASMovieRootBase*      pASMovieRoot;
    char                  pad1[0x68];
    Render::TreeRoot*     pRenderRoot;
    char                  pad2[0x10];
    Viewport              mViewport;
    float                 PixelScale;
    float                 ViewScaleX, ViewScaleY, ViewOffsetX, ViewOffsetY;
    int                   ViewScaleMode;
    int                   ViewAlignment;
    Render::RectF         VisibleFrameRect;
    char                  pad3[0x10];
    Render::Matrix2x4F    ViewportMatrix;
    char                  pad4[0x2098];
    Render::Color         BackgroundColor;
    char                  pad5[0xdb4];
    unsigned              Flags;
};

void MovieImpl::SetViewport(const Viewport& viewDesc)
{
    if(memcmp(&viewDesc, &mViewport, sizeof(mViewport)) == 0)
        return;

    int   prevLeft = mViewport.Left;
    int   prevTop = mViewport.Top;
    int   prevWidth = mViewport.Width;
    int   prevHeight = mViewport.Height;
    float prevScale = mViewport.Scale;
    float prevRatio = mViewport.AspectRatio;

    G_SetFlag<1>(Flags, true);
    mViewport = viewDesc;

    Render::RectF prevVisRect = VisibleFrameRect;
    UpdateViewport();

    if(prevVisRect != VisibleFrameRect ||
        (ViewScaleMode == SM_NoScale &&
            (prevWidth != mViewport.Width || prevHeight != mViewport.Height ||
             prevLeft != mViewport.Left || prevTop != mViewport.Top ||
             prevScale != mViewport.Scale || prevRatio != mViewport.AspectRatio)) ||
        (ViewScaleMode != SM_ExactFit &&
            (prevWidth != mViewport.Width ||
             prevHeight != mViewport.Height || prevRatio != mViewport.AspectRatio)))
    {
        pASMovieRoot->NotifyOnResize();
    }
    pRenderRoot->SetViewport(mViewport);
    pRenderRoot->SetBackgroundColor(BackgroundColor);
    pRenderRoot->SetMatrix(ViewportMatrix);
}

}}
}   // namespace ns_Scaleform_GFx_MovieImpl_SetViewport

// @f4 0x14210a6b0  Scaleform/gfx/GFx_PlayerImpl.cpp:3735
namespace ns_Scaleform_GFx_MovieImpl_SetVisible {
struct Arg;
// Takes the forwarded argument.  src: reasoned name
struct DisplayObjectBase {
    virtual void Unknown00();
    virtual void CreateRenderNode();
    virtual void GetMatrix();
    virtual void SetMatrix();
    virtual void GetMatrix3D();
    virtual void SetMatrix3D();
    virtual void GetProjectionMatrix3D();
    virtual void SetProjectionMatrix3D();
    virtual void ClearProjectionMatrix3D();
    virtual void GetViewMatrix3D();
    virtual void SetViewMatrix3D();
    virtual void ClearViewMatrix3D();
    virtual void UpdateViewAndPerspective();
    virtual void UpdateTransform3D();
    virtual void Has3D();
    virtual void GetBlendMode();
    virtual void SetBlendMode();
    virtual void GetRatio();
    virtual void SetRatio();
    virtual void SetScale9Grid();
    virtual void PropagateScale9GridExists();
    virtual void SetX();
    virtual void GetX();
    virtual void SetY();
    virtual void GetY();
    virtual void SetZ();
    virtual void GetZ();
    virtual void SetXScale();
    virtual void GetXScale();
    virtual void SetYScale();
    virtual void GetYScale();
    virtual void SetZScale();
    virtual void GetZScale();
    virtual void SetRotation();
    virtual void GetRotation();
    virtual void SetXRotation();
    virtual void GetXRotation();
    virtual void SetYRotation();
    virtual void GetYRotation();
    virtual void SetFOV();
    virtual void GetFOV();
    virtual void SetFocalLength();
    virtual void GetFocalLength();
    virtual void SetProjectionCenter();
    virtual void GetProjectionCenter();
    virtual void SetWidth();
    virtual void GetWidth();
    virtual void SetHeight();
    virtual void GetHeight();
    virtual void GetMouseX();
    virtual void GetMouseY();
    virtual void GetAcceptAnimMoves();
    virtual void GetContinueAnimationFlag();
    virtual void SetAcceptAnimMoves();
    virtual void GetCacheAsBitmap();
    virtual void SetCacheAsBitmap();
    virtual void SetFilters();
    virtual void GetFilters();
    virtual void Handle(Arg* arg) = 0;  // vtable +0x1d0
};

// An object with an optional part at +0x50.  src: reasoned name
struct MovieImpl {
    char unknown000[0x50];
    DisplayObjectBase* part;

    void Scaleform_GFx_MovieImpl_SetVisible(Arg* arg);
};

// Forwards the argument to the part, if there is one.
void MovieImpl::Scaleform_GFx_MovieImpl_SetVisible(Arg* visible)
{
    if (part)
        part->Handle(visible);
}
}   // namespace ns_Scaleform_GFx_MovieImpl_SetVisible

// @f4 0x14210a6d0  Scaleform/render/render_types2d.h:458
struct Object;

struct Object
{
	float f0;
	char pad04[0x4];
	float f8;
};

void Scaleform_Render_Rect_float_SetWidth(Object* apThis, float afArg1)
{
	apThis->f8 = afArg1 + apThis->f0;
}

// @f4 0x14210a6e0  Scaleform/gfx/GFx_PlayerImpl.h:798
namespace ns_Scaleform_GFx_MovieImpl_ShutdownRendering {
struct MovieImpl;

struct MovieImpl
{
    uint8_t pad0[0x2fe0];
    unsigned char m2fe0; // +0x2fe0
};

void Scaleform_Render_ContextImpl_Context_Shutdown(void*);

void Scaleform_GFx_MovieImpl_ShutdownRendering(MovieImpl* apArg1)
{
    Scaleform_Render_ContextImpl_Context_Shutdown(&apArg1->m2fe0);
}
}   // namespace ns_Scaleform_GFx_MovieImpl_ShutdownRendering

// @f4 0x14210a6f0  Scaleform/gfx/GFx_PlayerImpl.cpp:3359
namespace ns_Scaleform_GFx_MovieImpl_ShutdownTimers {
class ASIntervalTimerIntf
{
public:
    virtual void unknown000();
    virtual void Start();
    virtual void Invoke();
    virtual void IsActive();
    virtual void Clear();
};

struct MovieImpl
{
    uint8_t unknown000[0x2928];
    ASIntervalTimerIntf** elements;
    uint64_t IntervalTimers_Data_Size;
    void ShutdownTimers();
};

void Scaleform_ArrayDataBase_ResizeNoConstruct_ASIntervalTimerIntf(ASIntervalTimerIntf*** array, ASIntervalTimerIntf*** begin, uint32_t flags);

void MovieImpl::ShutdownTimers()
{
    uint64_t count = IntervalTimers_Data_Size;
    for (uint64_t index = 0; index < count; ++index)
        elements[index]->Clear();
    Scaleform_ArrayDataBase_ResizeNoConstruct_ASIntervalTimerIntf(&elements, &elements, 0);
}
}   // namespace ns_Scaleform_GFx_MovieImpl_ShutdownTimers

// @f4 0x14210a750  Scaleform/gfx/GFx_PlayerImpl.cpp:3368
namespace ns_Scaleform_GFx_MovieImpl_ShutdownTimersForMovieDef {
struct ASIntervalTimerIntf {
    virtual void v0(); virtual void Start(); virtual void Invoke(); virtual void IsActive(); virtual void Clear();
    virtual bool Process(void* owner, void* arg);
};

void Scaleform_RefCountImpl_Release(ASIntervalTimerIntf* h);

struct MovieImpl {
    char pad[0x2928];
    ASIntervalTimerIntf** handlers;
    uint64_t count;

    void Scaleform_GFx_MovieImpl_ShutdownTimersForMovieDef(void* arg);
};

void MovieImpl::Scaleform_GFx_MovieImpl_ShutdownTimersForMovieDef(void* defimpl)
{
    uint64_t n = count;
    for (uint64_t i = 0; i < n; ++i) {
        if (handlers[i]->Process(this, defimpl)) {
            ASIntervalTimerIntf* h = handlers[i];
            ASIntervalTimerIntf** slot = &handlers[i];
            if (h)
                Scaleform_RefCountImpl_Release(h);
            *slot = 0;
        }
    }
}
}   // namespace ns_Scaleform_GFx_MovieImpl_ShutdownTimersForMovieDef

// @f4 0x14210a800  Scaleform/gfx/GFx_PlayerImpl.cpp:2229
uint32_t Scaleform_GFx_MovieImpl_StopDrag(uint64_t self, uint64_t mouseIndex)
{
    *reinterpret_cast<uint64_t*>(self + ((static_cast<uint64_t>(static_cast<uint32_t>(mouseIndex)) + (static_cast<uint64_t>(static_cast<uint32_t>(mouseIndex)) * 2) + static_cast<uint64_t>(static_cast<uint32_t>(mouseIndex)) + (static_cast<uint64_t>(static_cast<uint32_t>(mouseIndex)) * 2)) * 8) + 0x28c8) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(self + ((static_cast<uint64_t>(static_cast<uint32_t>(mouseIndex)) + (static_cast<uint64_t>(static_cast<uint32_t>(mouseIndex)) * 2) + static_cast<uint64_t>(static_cast<uint32_t>(mouseIndex)) + (static_cast<uint64_t>(static_cast<uint32_t>(mouseIndex)) * 2)) * 8) + 0x28d0) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint32_t*>(self + ((static_cast<uint64_t>(static_cast<uint32_t>(mouseIndex)) + (static_cast<uint64_t>(static_cast<uint32_t>(mouseIndex)) * 2) + static_cast<uint64_t>(static_cast<uint32_t>(mouseIndex)) + (static_cast<uint64_t>(static_cast<uint32_t>(mouseIndex)) * 2)) * 8) + 0x28f4) = 0xffffffffu;
    return 0;
}

// @f4 0x14210a830  Scaleform/gfx/GFx_PlayerImpl.cpp:2237
void Scaleform_GFx_MovieImpl_StopDragCharacter(uint64_t self, uint64_t ch)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(self + 0x28c8);
    if (!(value1 != ch)) {
        *reinterpret_cast<uint32_t*>(self + 0x28f4) = 0xffffffffu;
        *reinterpret_cast<uint64_t*>(self + 0x28c8) = static_cast<uint64_t>(0);
        *reinterpret_cast<uint64_t*>(self + 0x28d0) = static_cast<uint64_t>(0);
    }
}

// @f4 0x14210a860  Scaleform/gfx/GFx_PlayerImpl.cpp:4963
// Scaleform_GFx_MovieImpl_SuspendGC: calls virtual function 11 of the object held at +0x18.
// src: reasoned (name unknown)
class Inner_14210a860 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();  // 58
};

struct Object_14210a860 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    Inner_14210a860* inner;  // 18

    void Scaleform_GFx_MovieImpl_SuspendGC();
};

void Object_14210a860::Scaleform_GFx_MovieImpl_SuspendGC()
{
    inner->Unk0B();
}

// @f4 0x14210a870  Scaleform/kernel/sf_alg.h:911
// Swap the two bytes of a 16-bit value (endian conversion).
uint32_t Scaleform_Alg_ByteUtil_SwapOrder_ushort(uint16_t value) {
    return (uint16_t)((value << 8) | (value >> 8));
}

// @f4 0x14210ab00  Scaleform/gfx/GFx_PlayerImpl.cpp:5385
namespace ns_Scaleform_GFx_Value_ToStringW {
struct StringNode_14210ab00 {
    uint64_t header;
    volatile long refCount;
    char text[4];
};

struct StringRef_14210ab00 {
    uintptr_t tagged;
    StringNode_14210ab00* Node() const { return (StringNode_14210ab00*)(tagged & ~(uintptr_t)3); }
};

struct MemoryHeap {
    virtual void V00(); virtual void CreateArena(); virtual void DestroyArena(); virtual void ArenaIsEmpty();
    virtual void CreateHeap(); virtual void SetLimitHandler(); virtual void SetLimit(); virtual void AddRef();
    virtual void Release(); virtual void V09(); virtual void V0A(); virtual void Realloc();
    virtual void Free(void* block);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

struct String_14210ab00 {
    uintptr_t tagged;
};

struct Value {
    uint64_t pObjectInterface;
    uint32_t Type;
    uint32_t pad0c;
    void* mValue;
    String_14210ab00* ToStringW(String_14210ab00* result, void* context);
};

StringRef_14210ab00* Scaleform_GFx_Value_ToString(Value* value, StringRef_14210ab00* out, void* context);
void Scaleform_UTF8Util_DecodeString(String_14210ab00* out, const char* text, intptr_t length);
void Scaleform_SFwcscpy(String_14210ab00* out, void* context, void* object);

// src: reasoned
String_14210ab00* Value::ToStringW(String_14210ab00* pwstr, void* len) {
    if ((Type & 0x8f) != 7) {
        StringRef_14210ab00 temp;
        Scaleform_UTF8Util_DecodeString(pwstr, Scaleform_GFx_Value_ToString(this, &temp, len)->Node()->text, -1);
        StringNode_14210ab00* node = temp.Node();
        long previous = _InterlockedExchangeAdd(&node->refCount, -1);
        uint32_t newCount = (uint32_t)(previous - 1);
        if (newCount == 0) Scaleform_Memory_pGlobalHeap->Free(node);
    } else {
        Scaleform_SFwcscpy(pwstr, len, mValue);
    }
    return pwstr;
}
}   // namespace ns_Scaleform_GFx_Value_ToStringW

// @f4 0x14210b800  Scaleform/gfx/GFx_PlayerImpl.cpp:5807
namespace ns_Scaleform_GFx_MovieImpl_UnregisterFonts {
// One 0x10-byte entry of the keyed table.  src: reasoned name
struct FontDesc {
    void* pMovieDef;        // +0x00
    char pad08[8];
};

// The keyed table: data and a 64-bit count.  src: reasoned name
struct EntryTable {
    FontDesc* data;      // +0x00
    uint64_t count;   // +0x08
};

// One node of the intrusive list; next lives at +0x10 and the payload at +0x38.
// src: reasoned name
struct Node {
    char pad00[8];
    void* link;       // +0x08
    Node* next;       // +0x10
    char pad18[0x20];
    void* payload;    // +0x38
};

// The container holding the table, the list head node and the dirty flags.
// src: reasoned name
struct MovieImpl {
    char pad00[0x68];
    Node head;                 // +0x68
    char padA8[0x2f84 - 0xa8];
    uint32_t flags;            // +0x2f84
    char pad2f88[0x2f98 - 0x2f88];
    EntryTable table;          // +0x2f98
    void UnregisterFonts(void* key);
};

extern "C" void Scaleform_ArrayBase_RemoveAt_FontDesc(EntryTable* table, uint64_t index);
extern "C" void Scaleform_GFx_FontManager_CleanCacheFor(void* payload, void* key);

// Recovers the containing node from its embedded link.  src: reasoned name
static __forceinline Node* NodeFromLink(void* link)
{
    return link != NULL ? (Node*)((char*)link - 8) : NULL;
}

// Removes every table entry with the key, then notifies the list.
// src: reasoned name
void MovieImpl::UnregisterFonts(void* pdefImpl)
{
    uint64_t index = 0;
    while (index < table.count) {
        if (table.data[index].pMovieDef == pdefImpl) {
            Scaleform_ArrayBase_RemoveAt_FontDesc(&table, index);
            continue;
        }
        ++index;
    }

    for (Node* node = head.next; node != NodeFromLink(&head.link); node = node->next)
        Scaleform_GFx_FontManager_CleanCacheFor(node->payload, pdefImpl);

    flags |= 2;
}
}   // namespace ns_Scaleform_GFx_MovieImpl_UnregisterFonts

// @f4 0x14210b8b0  Scaleform/gfx/GFx_PlayerImpl.cpp:5678
class State
{
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual bool Apply(uint32_t value);

    void Scaleform_RefCountImpl_Release();
};

class StateBag
{
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual State* GetStateAddRef(uint32_t type);
};

struct StateRef
{
    State* object;
};

struct StateOwner
{
    uint8_t unk00[0x10];
    StateBag states;

    bool Scaleform_GFx_MovieImpl_UnregisterGeolocation(uint32_t value);
};

bool StateOwner::Scaleform_GFx_MovieImpl_UnregisterGeolocation(uint32_t value)
{
    StateRef state = {states.GetStateAddRef(0xb)};
    if (state.object)
    {
        bool result = state.object->Apply(value);
        state.object->Scaleform_RefCountImpl_Release();
        return result;
    }
    return false;
}

// @f4 0x14210b910  Scaleform/gfx/GFx_PlayerImpl.cpp:5458
namespace ns_Scaleform_GFx_MovieImpl_UpdateAllDrawingContexts {
extern "C" void Scaleform_GFx_DrawingContext_UpdateRenderNode(void* self);

struct MovieImpl {
    uint8_t unk00[0x2fb0];
    uint64_t unk2fb0;
    uint64_t unk2fb8;
};

struct Node {
    uint8_t unk00[0x18];
    Node* next;
    uint8_t unk20[0xac];
    uint8_t flagsCC;
};

extern "C" void Scaleform_GFx_MovieImpl_UpdateAllDrawingContexts(MovieImpl* self)
{
    Node* node = reinterpret_cast<Node*>(self->unk2fb8);
    uint8_t* p = reinterpret_cast<uint8_t*>(self) + 0x2fb0;
    while (true) {
        uint8_t* base = (p != nullptr) ? (p - 0x10) : nullptr;
        if (node == reinterpret_cast<Node*>(base)) {
            break;
        }
        if (node->flagsCC & 0x80) {
            Scaleform_GFx_DrawingContext_UpdateRenderNode(node);
        }
        node = node->next;
    }
}
}   // namespace ns_Scaleform_GFx_MovieImpl_UpdateAllDrawingContexts

// @f4 0x14210b960  Scaleform/gfx/GFx_PlayerImpl.cpp:5450
namespace ns_Scaleform_GFx_MovieImpl_UpdateAllRenderNodes {
struct ListLink {
    struct DrawingContext* prev;
    struct DrawingContext* next;
};

struct SceneNodeBase {
    uint64_t unk00;
    uint64_t unk08;
};

struct DrawingContext : public SceneNodeBase, public ListLink {
    uint8_t unk20[0xac];
    uint8_t States;
};

void Scaleform_GFx_DrawingContext_UpdateRenderNode(DrawingContext* node);
struct MovieImpl;
void Scaleform_GFx_MovieImpl_UpdateFocusRectRenderNodes(MovieImpl* world);

struct MovieImpl {
    void Scaleform_GFx_MovieImpl_UpdateAllRenderNodes();

    uint8_t unk00[0x2f64];
    bool dirty;
    uint8_t unk2f65[0x4b];
    ListLink nodes;
};

// Updates every flagged node, then the world when dirty.
void MovieImpl::Scaleform_GFx_MovieImpl_UpdateAllRenderNodes() {
    ListLink* sentinel = &nodes;
    for (DrawingContext* node = nodes.next; node != static_cast<DrawingContext*>(sentinel); node = node->next) {
        if (node->States & 0x80) {
            Scaleform_GFx_DrawingContext_UpdateRenderNode(node);
        }
    }
    if (dirty) {
        Scaleform_GFx_MovieImpl_UpdateFocusRectRenderNodes(this);
    }
}
}   // namespace ns_Scaleform_GFx_MovieImpl_UpdateAllRenderNodes

// @f4 0x14210c0b0  Scaleform/gfx/GFx_PlayerImpl.cpp:5771
namespace ns_Scaleform_GFx_MovieImpl_UpdateTransformParent {
struct IndirectTransPair {
    void* TransformParent;
    void* Obj;
    uint64_t OriginalParent;
    uint32_t OrigParentDepth;
    uint32_t unk1c;
};

struct RefCounted {
    uint64_t unk00;
    uint64_t refCount;
};

struct MovieImpl {
    uint8_t unk0000[0x3128];
    IndirectTransPair* MovieLevels_Data_Data;
    uint64_t MovieLevels_Data_Size;
    void UpdateTransformParent(void* key, void* source);
};

void* Scaleform_GFx_DisplayObjectBase_GetRenderNode(void* source);
void Scaleform_Render_ContextImpl_Entry_destroyHelper(void* object);

void MovieImpl::UpdateTransformParent(void* obj, void* transfParent)
{
    uint64_t count = MovieLevels_Data_Size;
    void* newObject = 0;
    uint64_t index = 0;
    if (count != 0) {
        IndirectTransPair* entries = MovieLevels_Data_Data;
        do {
            if (entries[index].Obj == obj) {
                IndirectTransPair* entry = &entries[index];
                if (transfParent != 0) {
                    newObject = Scaleform_GFx_DisplayObjectBase_GetRenderNode(transfParent);
                    if (newObject != 0)
                        ((RefCounted*)newObject)->refCount++;
                }
                void* oldObject = entry->TransformParent;
                if (oldObject != 0) {
                    if (--((RefCounted*)oldObject)->refCount == 0)
                        Scaleform_Render_ContextImpl_Entry_destroyHelper(oldObject);
                }
                entry->TransformParent = newObject;
                entry->OrigParentDepth = -1;
                break;
            }
        } while (++index < count);
    }
}
}   // namespace ns_Scaleform_GFx_MovieImpl_UpdateTransformParent

// @f4 0x14210c140  Scaleform/gfx/GFx_PlayerImpl.cpp:1259
namespace ns_Scaleform_GFx_MovieImpl_UpdateViewAndPerspective {
class DisplayObjectBase {
public:
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
    virtual void s11();
    virtual void Refresh();
};

struct LevelInfo {
    uint64_t key;
    DisplayObjectBase* pSprite;
};

struct MovieImpl {
    uint8_t pad0[0x58];
    LevelInfo* entries;
    uint64_t count;
    uint8_t pad1[0xf0 - 0x68];
    float currentX;
    float currentY;
    float targetX;
    float targetY;
    void UpdateViewAndPerspective();
};

void MovieImpl::UpdateViewAndPerspective()
{
    if (targetX == currentX && targetY == currentY)
        return;
    for (uint32_t i = 0; i < count; ++i) {
        DisplayObjectBase* child = entries[i].pSprite;
        if (child)
            child->Refresh();
    }
}
}   // namespace ns_Scaleform_GFx_MovieImpl_UpdateViewAndPerspective

// @f4 0x14210c1b0  Scaleform/gfx/GFx_PlayerImpl.cpp:1030
namespace ns_Scaleform_GFx_MovieImpl_UpdateViewport {
// src: Scaleform GFx 4.3.28, GFx/GFx_PlayerImpl.cpp, MovieImpl::UpdateViewport
// src: PC_PDB_2019 0x14210c1b0
namespace Scaleform {

namespace Render {

template<typename T>
class __declspec(align(16)) Rect
{
public:
    T x1, y1, x2, y2;
    Rect() {}
    Rect(T xx1, T yy1, T xx2, T yy2) : x1(xx1), y1(yy1), x2(xx2), y2(yy2) {}
    Rect(const Rect& r) : x1(r.x1), y1(r.y1), x2(r.x2), y2(r.y2) {}
    Rect& operator = (const Rect& r) { x1 = r.x1; y1 = r.y1; x2 = r.x2; y2 = r.y2; return *this; }
    T Width() const  { return x2 - x1; }
    T Height() const { return y2 - y1; }
    void SetWidth(T w)  { x2 = x1 + w; }
    void SetHeight(T h) { y2 = y1 + h; }
    bool operator != (const Rect& r) const { return ((x1 != r.x1) || (x2 != r.x2) || (y1 != r.y1) || (y2 != r.y2)); }
};
typedef Rect<float> RectF;

template <typename T> T TwipsToPixels(T x) { return T((x) / T(20.)); }
template <typename T> T PixelsToTwips(T x) { return T((x) * T(20.)); }
template <> inline float  TwipsToPixels(float x)  { return x * 0.05f; }
template <> inline double TwipsToPixels(double x) { return x * 0.05;  }

} // Render

namespace Alg {
template<class T> inline T Max(const T& a, const T& b) { return (b < a) ? a : b; }
}

namespace GFx {

using Render::RectF;
using Render::TwipsToPixels;
using Render::PixelsToTwips;

struct MovieDataHeaderHolder
{
    char pad[0x60];
    RectF FrameRect;
};
struct MovieDataDef
{
    char pad[0x40];
    MovieDataHeaderHolder* pData;
};
struct MovieBindData
{
    char pad[0x18];
    MovieDataDef* pDataDef;
};
struct MovieDefImpl
{
    char pad[0x38];
    MovieBindData* pBindData;
    const RectF& GetFrameRectInTwips() const { return pBindData->pDataDef->pData->FrameRect; }
};

class Viewport
{
public:
    int BufferWidth, BufferHeight;
    int Left, Top;
    int Width, Height;
    int ScissorLeft, ScissorTop;
    int ScissorWidth, ScissorHeight;
    unsigned Flags;
    float Scale;
    float AspectRatio;
};

class MovieImpl
{
public:
    enum ScaleModeType { SM_NoScale, SM_ShowAll, SM_ExactFit, SM_NoBorder };
    enum AlignType
    {
        Align_Center, Align_TopCenter, Align_BottomCenter, Align_CenterLeft, Align_CenterRight,
        Align_TopLeft, Align_TopRight, Align_BottomLeft, Align_BottomRight
    };

    char pad0[0x48];
    MovieDefImpl* pMainMovieDef;
    char pad1[0xa0 - 0x50];
    Viewport mViewport;
    float PixelScale;
    float ViewScaleX;
    float ViewScaleY;
    float ViewOffsetX;
    float ViewOffsetY;
    ScaleModeType ViewScaleMode;
    AlignType ViewAlignment;
    RectF VisibleFrameRect;

    void ResetViewportMatrix();   // ResetViewportMatrix
    void Scaleform_GFx_MovieImpl_UpdateViewAndPerspective();   // UpdateViewAndPerspective
    void UpdateViewport();
};

void MovieImpl::UpdateViewport()
{
    RectF prevVisibleFrameRect = VisibleFrameRect;
    float prevViewOffsetX       = ViewOffsetX;
    float prevViewOffsetY       = ViewOffsetY;
    float prevViewScaleX        = ViewScaleX;
    float prevViewScaleY        = ViewScaleY;
    float prevPixelScale        = PixelScale;

    if (pMainMovieDef)
    {
        RectF viewportRect(PixelsToTwips(float(mViewport.Left)),
            PixelsToTwips(float(mViewport.Top)),
            PixelsToTwips(float(mViewport.Left + mViewport.Width)),
            PixelsToTwips(float(mViewport.Top + mViewport.Height)));
        const float viewWidth = viewportRect.Width();
        const float viewHeight = viewportRect.Height();
        const float frameWidth = pMainMovieDef->GetFrameRectInTwips().Width();
        const float frameHeight = pMainMovieDef->GetFrameRectInTwips().Height();
        switch(ViewScaleMode)
        {
        case SM_NoScale:
            {
                const float scaledViewWidth  = viewWidth * mViewport.AspectRatio * mViewport.Scale;
                const float scaledViewHieght = viewHeight * mViewport.Scale;

                switch(ViewAlignment)
                {
                case Align_Center:
                    VisibleFrameRect.x1 = (float)PixelsToTwips((int)TwipsToPixels(frameWidth/2 - scaledViewWidth/2));
                    VisibleFrameRect.y1  = (float)PixelsToTwips((int)TwipsToPixels(frameHeight/2 - scaledViewHieght/2));
                    break;
                case Align_TopLeft:
                    VisibleFrameRect.x1 = 0;
                    VisibleFrameRect.y1  = 0;
                    break;
                case Align_TopCenter:
                    VisibleFrameRect.x1 = (float)PixelsToTwips((int)TwipsToPixels(frameWidth/2 - scaledViewWidth/2));
                    VisibleFrameRect.y1  = 0;
                    break;
                case Align_TopRight:
                    VisibleFrameRect.x1 = frameWidth - scaledViewWidth;
                    VisibleFrameRect.y1  = 0;
                    break;
                case Align_BottomLeft:
                    VisibleFrameRect.x1 = 0;
                    VisibleFrameRect.y1  = frameHeight - scaledViewHieght;
                    break;
                case Align_BottomCenter:
                    VisibleFrameRect.x1 = (float)PixelsToTwips((int)TwipsToPixels(frameWidth/2 - scaledViewWidth/2));
                    VisibleFrameRect.y1  = frameHeight - scaledViewHieght;
                    break;
                case Align_BottomRight:
                    VisibleFrameRect.x1 = frameWidth - scaledViewWidth;
                    VisibleFrameRect.y1  = frameHeight - scaledViewHieght;
                    break;
                case Align_CenterLeft:
                    VisibleFrameRect.x1 = 0;
                    VisibleFrameRect.y1  = (float)PixelsToTwips((int)TwipsToPixels(frameHeight/2 - scaledViewHieght/2));
                    break;
                case Align_CenterRight:
                    VisibleFrameRect.x1 = frameWidth - scaledViewWidth;
                    VisibleFrameRect.y1  = (float)PixelsToTwips((int)TwipsToPixels(frameHeight/2 - scaledViewHieght/2));
                    break;
                }
                VisibleFrameRect.SetWidth(scaledViewWidth);
                VisibleFrameRect.SetHeight(scaledViewHieght);
                ViewOffsetX = TwipsToPixels(VisibleFrameRect.x1);
                ViewOffsetY = TwipsToPixels(VisibleFrameRect.y1);
                ViewScaleX = mViewport.AspectRatio * mViewport.Scale;
                ViewScaleY = mViewport.Scale;
                break;
            }
        case SM_ShowAll:
        case SM_NoBorder:
            {
                const float viewWidthWithRatio = viewWidth * mViewport.AspectRatio;
                if ((ViewScaleMode == SM_ShowAll && viewWidthWithRatio/frameWidth < viewHeight/frameHeight) ||
                    (ViewScaleMode == SM_NoBorder && viewWidthWithRatio/frameWidth > viewHeight/frameHeight))
                {
                    float visibleHeight = frameWidth * viewHeight / viewWidthWithRatio;
                    VisibleFrameRect.x1 = 0;
                    VisibleFrameRect.y1 = frameHeight/2 - visibleHeight/2;
                    VisibleFrameRect.SetWidth(frameWidth);
                    VisibleFrameRect.SetHeight(visibleHeight);

                    ViewOffsetX = 0;
                    ViewOffsetY = TwipsToPixels(VisibleFrameRect.y1);
                    ViewScaleX = viewWidth ? (frameWidth / viewWidth) : 0.0f;
                    ViewScaleY = ViewScaleX / mViewport.AspectRatio;
                }
                else
                {
                    float visibleWidth = frameHeight * viewWidthWithRatio / viewHeight;
                    VisibleFrameRect.x1 = frameWidth/2 - visibleWidth/2;
                    VisibleFrameRect.y1 = 0;
                    VisibleFrameRect.SetWidth(visibleWidth);
                    VisibleFrameRect.SetHeight(frameHeight);

                    ViewOffsetX = TwipsToPixels(VisibleFrameRect.x1);
                    ViewOffsetY = 0;
                    ViewScaleY = viewHeight ? (frameHeight / viewHeight) : 0.0f;
                    ViewScaleX = ViewScaleY * mViewport.AspectRatio;
                }
            }
            break;
        case SM_ExactFit:
            VisibleFrameRect.x1 = VisibleFrameRect.y1 = 0;
            VisibleFrameRect.SetWidth(frameWidth);
            VisibleFrameRect.SetHeight(frameHeight);
            ViewOffsetX = ViewOffsetY = 0;
            ViewScaleX = viewWidth  ? (VisibleFrameRect.Width() / viewWidth) : 0.0f;
            ViewScaleY = viewHeight ? (VisibleFrameRect.Height() / viewHeight) : 0.0f;
            break;
        }
        PixelScale = Alg::Max((ViewScaleX == 0) ? 0.005f : 1.0f/ViewScaleX,
                           (ViewScaleY == 0) ? 0.005f : 1.0f/ViewScaleY);
    }
    else
    {
        ViewOffsetX = ViewOffsetY = 0;
        ViewScaleX = ViewScaleY = 1.0f;
        PixelScale = TwipsToPixels(float(20.0f));
    }

    ResetViewportMatrix();

    if (prevVisibleFrameRect != VisibleFrameRect || prevViewOffsetX != ViewOffsetX ||
        prevViewOffsetY      != ViewOffsetY      || prevViewScaleX  != ViewScaleX  ||
        prevViewScaleY       != ViewScaleY       || prevPixelScale  != PixelScale)
    {
        Scaleform_GFx_MovieImpl_UpdateViewAndPerspective();
    }
}

}}
}   // namespace ns_Scaleform_GFx_MovieImpl_UpdateViewport

// @f4 0x14210c8f0  Scaleform/render/Render_Matrix3x4.h:804
namespace ns_Scaleform_Render_Matrix3x4_float_View {
namespace Scaleform
{
namespace Render
{

template<typename T>
class Point3
{
public:
    T Dot(const Point3& p) const { return x * p.x + y * p.y + z * p.z; }

    // Sets this point to the cross product a x b.
    void Cross(const Point3& a, const Point3& b)
    {
        x = a.y * b.z - a.z * b.y;
        y = a.z * b.x - a.x * b.z;
        z = a.x * b.y - a.y * b.x;
    }

    void Normalize()
    {
        T length = sqrt(x * x + y * y + z * z);
        x /= length;
        y /= length;
        z /= length;
    }

    T x;
    T y;
    T z;
};

template<typename T>
class Matrix3x4
{
public:
    // View (camera) matrix for a camera at eyePt looking along zAxis, with upVec giving the up direction.
    // src: PC_PDB_2019 0x14210c8f0
    void View(const Point3<T>& eyePt, const Point3<T>& zAxis, const Point3<T>& upVec)
    {
        Point3<T> xAxis;
        xAxis.Cross(upVec, zAxis);
        xAxis.Normalize();
        Point3<T> yAxis;
        yAxis.Cross(zAxis, xAxis);

        M[0][0] = xAxis.x;
        M[0][1] = xAxis.y;
        M[0][2] = xAxis.z;
        M[0][3] = -xAxis.Dot(eyePt);
        M[1][0] = yAxis.x;
        M[1][1] = yAxis.y;
        M[1][2] = yAxis.z;
        M[1][3] = -yAxis.Dot(eyePt);
        M[2][0] = zAxis.x;
        M[2][1] = zAxis.y;
        M[2][2] = zAxis.z;
        M[2][3] = -zAxis.Dot(eyePt);
    }

    T M[3][4];
};

template void Matrix3x4<float>::View(const Point3<float>& eyePt, const Point3<float>& zAxis, const Point3<float>& upVec);

}
}
}   // namespace ns_Scaleform_Render_Matrix3x4_float_View

// @f4 0x14210cad0  Scaleform/render/Render_Matrix3x4.h:795
float sqrtf_2(float, float, float);
uint64_t Scaleform_Render_Matrix3x4_float_View(uint64_t, uint64_t, uint64_t, uint64_t);

uint64_t Scaleform_Render_Matrix3x4_float_ViewLH(uint64_t self, uint64_t eyePt, uint64_t lookAtPt, uint64_t upVec)
{
    struct LocalHelperState1 {
        float value1;
        float value2;
        float value3;
    };
    LocalHelperState1 localState1;
    const float value201 = *reinterpret_cast<const float*>(lookAtPt);
    const float value301 = *reinterpret_cast<const float*>(lookAtPt + 0x4);
    const float value361 = *reinterpret_cast<const float*>(eyePt);
    const float value581 = *reinterpret_cast<const float*>(eyePt + 0x4);
    const float value631 = *reinterpret_cast<const float*>(lookAtPt + 0x8);
    const float value731 = *reinterpret_cast<const float*>(eyePt + 0x8);
    const float callResult1031 = sqrtf_2(((((value201 - value361) * (value201 - value361)) + ((value301 - value581) * (value301 - value581))) + ((value631 - value731) * (value631 - value731))), ((value301 - value581) * (value301 - value581)), ((value631 - value731) * (value631 - value731)));
    localState1.value1 = ((value201 - value361) / callResult1031);
    localState1.value2 = ((value301 - value581) / callResult1031);
    localState1.value3 = ((value631 - value731) / callResult1031);
    const uint64_t callResult1541 = Scaleform_Render_Matrix3x4_float_View(self, eyePt, reinterpret_cast<uintptr_t>(&localState1), upVec);
    return callResult1541;
}

// @f4 0x14210cb90  Scaleform/render/Render_Matrix3x4.h:785
float sqrtf_2(float, float, float);
uint64_t Scaleform_Render_Matrix3x4_float_View(uint64_t, uint64_t, uint64_t, uint64_t);

uint64_t Scaleform_Render_Matrix3x4_float_ViewRH(uint64_t self, uint64_t eyePt, uint64_t lookAtPt, uint64_t upVec)
{
    struct LocalHelperState1 {
        float value1;
        float value2;
        float value3;
    };
    LocalHelperState1 localState1;
    const float value201 = *reinterpret_cast<const float*>(eyePt);
    const float value291 = *reinterpret_cast<const float*>(eyePt + 0x4);
    const float value341 = *reinterpret_cast<const float*>(lookAtPt);
    const float value571 = *reinterpret_cast<const float*>(lookAtPt + 0x4);
    const float value631 = *reinterpret_cast<const float*>(eyePt + 0x8);
    const float value731 = *reinterpret_cast<const float*>(lookAtPt + 0x8);
    const float callResult1031 = sqrtf_2(((((value201 - value341) * (value201 - value341)) + ((value291 - value571) * (value291 - value571))) + ((value631 - value731) * (value631 - value731))), ((value291 - value571) * (value291 - value571)), ((value631 - value731) * (value631 - value731)));
    localState1.value1 = ((value201 - value341) / callResult1031);
    localState1.value2 = ((value291 - value571) / callResult1031);
    localState1.value3 = ((value631 - value731) / callResult1031);
    const uint64_t callResult1541 = Scaleform_Render_Matrix3x4_float_View(self, eyePt, reinterpret_cast<uintptr_t>(&localState1), upVec);
    return callResult1541;
}

// @f4 0x142b152c0  Scaleform/kernel/sf_array.h:100
// A 3x3 rotation matrix stored as three padded rows.  src: modding community (NiMatrix3)
struct NiMatrix3 {
    float entry[3][4];
};

extern NiMatrix3 Scaleform_Render_Matrix3x4_float_Identity;

// Sets the global matrix to identity.
void init_Scaleform_Render_Matrix3x4_float_Identity_GFx_PlayerImpl()
{
    memset(&Scaleform_Render_Matrix3x4_float_Identity, 0, sizeof(Scaleform_Render_Matrix3x4_float_Identity));
    Scaleform_Render_Matrix3x4_float_Identity.entry[0][0] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity.entry[1][1] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity.entry[2][2] = 1.0f;
}
