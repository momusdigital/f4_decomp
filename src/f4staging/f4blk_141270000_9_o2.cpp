// src/f4staging/f4blk_141270000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSTArray.h"

// @f4 0x141279010
namespace f4m_141279010 {
struct Manager;
extern Manager* DAT_145a601b0;
void FUN_14127a3e0(Manager*);

struct Listener;
struct ListenerMethods {
    void* precedingMethods[4];
    void (*Notify)(Listener*);
};
struct Listener {
    const ListenerMethods* methods;
};

struct ListenerArray {
    uint32_t capacityFlags;
    union {
        Listener* inlineEntries[32];
        Listener** heapEntries;
    } storage;
    uint32_t count;


};
struct ListenerGroup {
    unsigned char groupState[0xf0];
    ListenerArray listeners;
    void FUN_141279010();
};

void ListenerGroup::FUN_141279010()
{
    FUN_14127a3e0(DAT_145a601b0);
    const uint32_t count = listeners.count;
    Listener** current;
    if (!count)
        current = 0;
    else if (listeners.capacityFlags & 0x80000000u)
        current = listeners.storage.inlineEntries;
    else
        current = listeners.storage.heapEntries;

    Listener** end = 0;
    if (count) {
        Listener** entries;
        if (listeners.capacityFlags & 0x80000000u)
            entries = listeners.storage.inlineEntries;
        else
            entries = listeners.storage.heapEntries;
        end = entries + count;
    }
    for (; current != end; ++current) {
        Listener* listener = *current;
        listener->methods->Notify(listener);
    }
}
}   // namespace f4m_141279010

// @f4 0x1412790b0
namespace f4m_1412790b0 {
extern void* DAT_145a60bf8;
extern void* DAT_145a60c10;
extern void* DAT_145a64308;
extern void* DAT_1458cec18;
extern void* DAT_145a644e0;
extern float DAT_143782628;

struct HUDDataBase {
    uint8_t pad00[0x18];
    void* MessageType;
    uint8_t pad20[0x10];
    BSFixedString FixedStringData;
};

struct HUDData {
    HUDDataBase base;
};

struct HUDModeType {
    void* Name;
};

struct ColorUpdateEvent {
    uint8_t Value;
};

struct ColorUpdateEventSource {
    uint8_t pad00[0x10];
};

class HUDMenu_2790b0;

extern void FUN_141279160(HUDMenu_2790b0* thisPtr, const HUDData& arHUDData);
extern const HUDModeType& FUN_140a50500();
extern ColorUpdateEventSource* FUN_140a56d50(void* a1, void* a2);
extern void FUN_140bbf320(ColorUpdateEventSource* source, const ColorUpdateEvent& event);
extern void* FUN_140ae5ca0(const BSFixedString& name);

class HUDMenu_2790b0 {
public:
    bool OnHUDMessage(const HUDData& arHUDData);
};

// src: PC_PDB_2019 0x1412790b0
bool HUDMenu_2790b0::OnHUDMessage(const HUDData& arHUDData)
{
    void* messageType = arHUDData.base.MessageType;

    if (messageType == DAT_145a60bf8) {
        FUN_141279160(this, arHUDData);
        const HUDModeType& mode = FUN_140a50500();
        if (*(void**)&arHUDData.base.FixedStringData == mode.Name) {
            ColorUpdateEvent event = {};
            ColorUpdateEventSource* source = (ColorUpdateEventSource*)DAT_145a64308;
            if (!source) {
                source = FUN_140a56d50(&DAT_145a644e0, (uint8_t*)DAT_1458cec18 + 0x10);
                DAT_145a64308 = source;
            }
            FUN_140bbf320((ColorUpdateEventSource*)((uint8_t*)source + 0x10), event);
        }
        return true;
    }

    if (messageType == DAT_145a60c10) {
        void* renderer = FUN_140ae5ca0(*(const BSFixedString*)((uint8_t*)this + 0x48));
        if (renderer)
            *(float*)((uint8_t*)renderer + 0x48) = DAT_143782628;
        return true;
    }

    return false;
}
}   // namespace f4m_1412790b0

// @f4 0x141279230
namespace f4m_141279230 {
// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
uint32_t FUN_141279230(char* p0, char* p1)
{
    char* v1 = *reinterpret_cast<char**>(p1);
    char* v2 = *reinterpret_cast<char**>((v1 + 0xE8));
    char* v3 = *reinterpret_cast<char**>(v2);
    (*reinterpret_cast<void (***)(char*, char*, char*)>(v2))[5](v2, (p0 + 0x118), p0);
    return 0;
}
}   // namespace f4m_141279230

// @f4 0x1412792f0
namespace f4m_1412792f0 {
void FUN_142110390(void*, const char*, int);

void FUN_1412792f0(void* apArg1)
{
    FUN_142110390(apArg1, "GetButtonFromUserEvent", 0);
    FUN_142110390(apArg1, "PlaySound", 1);
}
}   // namespace f4m_1412792f0

// @f4 0x1412796d0
namespace f4m_1412796d0 {
char* FUN_140ae5ca0(char*);
extern float DAT_143782628;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_1412796d0(char* arg0)
{
    char* result1 = FUN_140ae5ca0((arg0 + 0x48));
    if (result1 != 0) {
        float value2 = DAT_143782628;
        *reinterpret_cast<float*>((result1 + 0x48)) = value2;
    }
}
}   // namespace f4m_1412796d0

// @f4 0x141279700
namespace f4m_141279700 {
struct Listener;

struct ListenerArrayStorage
{
    Listener** entries;
    uint32_t capacity;
};

struct ListenerArray
{
    ListenerArrayStorage storage;
    uint32_t size;
};

struct ListenerOwner
{
    bool FUN_141279700(Listener* const& listener) const;

    const ListenerArray& Listeners() const
    {
        return *reinterpret_cast<const ListenerArray*>(
            reinterpret_cast<const unsigned char*>(this) + 0x200);
    }
};

bool ListenerOwner::FUN_141279700(Listener* const& listener) const
{
    const uint32_t count = Listeners().size;
    uint32_t match = UINT32_MAX;
    uint32_t index = 0;
    if (count != 0)
    {
        size_t byteOffset = 0;
        do
        {
            if (match != UINT32_MAX)
                break;
            const unsigned char* entries = reinterpret_cast<const unsigned char*>(Listeners().storage.entries);
            if (*reinterpret_cast<Listener* const*>(entries + byteOffset) == listener)
                match = index;
            byteOffset += sizeof(Listener*);
        } while (++index < count);
    }
    return match != UINT32_MAX;
}
}   // namespace f4m_141279700

// @f4 0x141279770
namespace f4m_141279770 {
struct Node_141279770
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28(void* context);
};

struct SmallArray_141279770
{
    uint32_t capacityAndStorage;
    uint32_t unk04;
    union
    {
        Node_141279770** heapEntries;
        Node_141279770* inlineStorage[32];
    };
    uint32_t count;

    Node_141279770** begin()
    {
        if (!count)
            return 0;
        if (capacityAndStorage & 0x80000000)
            return inlineStorage;
        return heapEntries;
    }

    Node_141279770** end()
    {
        if (!count)
            return 0;
        Node_141279770** entries;
        if (capacityAndStorage & 0x80000000)
            entries = inlineStorage;
        else
            entries = heapEntries;
        return entries + count;
    }
};

struct Buffer_141279770
{
    uint64_t unk00;
    uint64_t unk08;
};

struct Owner_141279770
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
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    SmallArray_141279770 array;
    Buffer_141279770 buffer;
};

extern "C" uint8_t* DAT_145a601b0;
extern "C" uint8_t DAT_145a60e90;
extern "C" uint8_t* DAT_145a60e70;
extern "C" uint8_t* DAT_1458cec18;
extern "C" uint8_t DAT_1458d42d0;
extern "C" uint8_t* DAT_1458d42c0;

extern "C" void FUN_140a4f390(void* allocator, void* buffer);
extern "C" void* FUN_140a28d70(void* type, void* context);
extern "C" void FUN_141285b40(void* sink, void** local);
extern "C" void* FUN_1401636d0(void* type, void* context);
extern "C" void FUN_140164320(void* sink, uint16_t* flags);

// src: PC_PDB_2019 0x141279770
void FUN_141279770(Owner_141279770* self)
{
    Buffer_141279770* buffer = &self->buffer;
    FUN_140a4f390(DAT_145a601b0 + 0x140, buffer);

    Node_141279770** it = self->array.begin();
    Node_141279770** end = self->array.end();
    for (; it != end; ++it)
        (*it)->unk28(buffer);

    {
        uint8_t* sink = DAT_145a60e70;
        void* local = buffer;
        if (!sink) {
            sink = (uint8_t *)(FUN_140a28d70(&DAT_145a60e90, DAT_1458cec18 + 0x10));
            DAT_145a60e70 = sink;
        }
        FUN_141285b40(sink + 0x10, &local);
    }

    {
        uint8_t* sink = DAT_1458d42c0;
        struct PickRefStateChangedEvent { char type[2]; };
        PickRefStateChangedEvent flags;
        flags.type[0] = 1;
        flags.type[1] = 1;
        if (!sink) {
            sink = (uint8_t *)(FUN_1401636d0(&DAT_1458d42d0, DAT_1458cec18 + 0x10));
            DAT_1458d42c0 = sink;
        }
        FUN_140164320(sink + 0x10, (uint16_t*)&flags);
    }
}
}   // namespace f4m_141279770

// @f4 0x1412798b0
namespace f4m_1412798b0 {
struct ColorUpdateEvent {
    uint8_t value;
};

// src: PDB 1.10.155
class HUDComponentBase {
public:
    virtual void vfunc00();
    virtual void vfunc08();
    virtual void vfunc10();
    virtual void vfunc18();
    virtual void vfunc20();
    virtual void vfunc28();
    virtual void updateColor();
};

struct ComponentPtr {
    HUDComponentBase* ptr;
    HUDComponentBase* operator->() const { return this->ptr; }
};

struct ColorEventSource {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t eventSource;
};

template <class T, uint32_t N>
struct BSTSmallArrayStorage {
    uint32_t capacity;
    uint32_t pad;
    union {
        T* heap;
        T local[N];
    } buffer;
};

template <class T, uint32_t N>
struct BSTSmallArray : BSTSmallArrayStorage<T, N>, BSTArrayBase {
    T* getData() {
        return (this->capacity & 0x80000000u) ? this->buffer.local : this->buffer.heap;
    }
    static T* first(BSTSmallArray* array, uint32_t count) {
        return count == 0 ? nullptr : array->getData();
    }
    static T* last(BSTSmallArray* array, uint64_t count, T* empty) {
        return (uint32_t)count == 0 ? empty : array->getData() + count;
    }
};

struct GameMenuBase {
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
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
};

struct UserEventEnabledEventSink {
    uint64_t vtable;
};

struct RequestHUDModesEventSink {
    uint64_t vtable;
};

// src: PDB 1.10.155
class HUDMenu : public GameMenuBase, public UserEventEnabledEventSink, public RequestHUDModesEventSink {
public:
    BSTSmallArray<ComponentPtr, 32> HUDObjectsA;

    void SetHUDColor();
};

extern "C" {
extern ColorEventSource* DAT_145a64308;
extern unsigned char DAT_145a644e0[];
extern unsigned char* DAT_1458cec18;
ColorEventSource* FUN_140a56d50(void* storage, void* killer);
void FUN_140bbf320(void* source, const ColorUpdateEvent* event);
}

// src: PC_PDB_2019 0x1412798b0
void HUDMenu::SetHUDColor()
{
    ComponentPtr* end;
    ComponentPtr* begin;
    HUDMenu* menu = this;
    ColorUpdateEvent event = {};
    ColorEventSource* source = DAT_145a64308;
    if (source == nullptr) {
        source = FUN_140a56d50(DAT_145a644e0, DAT_1458cec18 + 0x10);
        DAT_145a64308 = source;
    }
    FUN_140bbf320(&source->eventSource, &event);

    uint32_t count = menu->HUDObjectsA.size;
    begin = BSTSmallArray<ComponentPtr, 32>::first(&menu->HUDObjectsA, count);
    end = nullptr;
    end = BSTSmallArray<ComponentPtr, 32>::last(&menu->HUDObjectsA, (uint64_t)count, end);
    for (; begin != end; ++begin) {
        (*begin)->updateColor();
    }
}
}   // namespace f4m_1412798b0

// @f4 0x141279980
namespace f4m_141279980 {
struct Arg1;

struct Arg1
{
	unsigned int u0;
	unsigned char u4;
	char pad05[0x3];
	unsigned int u8;
};

unsigned __int64 FUN_140a50380();
void FUN_140ae1ff0(unsigned __int64);
void FUN_140ae2030(unsigned __int64);

unsigned int FUN_141279980(void*, Arg1* apArg1)
{
	if (apArg1->u8 != 2)
	{
	if (!(apArg1->u0 & 1))
	{
	if ((apArg1->u4 & 1))
	{
	unsigned __int64 r0 = FUN_140a50380();
	FUN_140ae1ff0(r0);
	return 0;
	}
	}
	if ((apArg1->u0 & 1))
	{
	unsigned __int64 r2 = FUN_140a50380();
	FUN_140ae2030(r2);
	}
	}
	return 0;
}
}   // namespace f4m_141279980

// @f4 0x141279c60
namespace f4m_141279c60 {
void FUN_140a2b300(char*, char*);
void FUN_140b325a0(char*);
extern char DAT_142d15358[];
extern char DAT_142d879b8[];
extern char DAT_142d87a68[];
extern char DAT_142d87ab8[];
extern char* DAT_145a60e70;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_141279c60(char* arg0)
{
    *reinterpret_cast<char**>(arg0) = DAT_142d879b8;
    *reinterpret_cast<char**>((arg0 + 0x10)) = DAT_142d87a68;
    *reinterpret_cast<char**>((arg0 + 0xE0)) = DAT_142d87ab8;
    char* value1 = DAT_145a60e70;
    if (value1 != 0) {
        FUN_140a2b300((value1 + 0x10), (arg0 + 0xE0));
    }
    char* value4 = *reinterpret_cast<char**>((arg0 + 0xE8));
    if (value4 != 0) {
        char* value5 = *reinterpret_cast<char**>(value4);
        (*reinterpret_cast<void (***)(char*, uint32_t)>(value4))[0](value4, 1);
    }
    *reinterpret_cast<char**>((arg0 + 0xE0)) = DAT_142d15358;
    FUN_140b325a0(arg0);
}
}   // namespace f4m_141279c60

// @f4 0x141279d10
namespace f4m_141279d10 {
extern "C" void FUN_14210eed0(void* self, float time, uint64_t flags);

struct FUN_141279d10_Sub {
    void* vtable;
};

struct FUN_141279d10_Self {
    uint8_t unk00[0xE8];
    FUN_141279d10_Sub* sub;
};

extern "C" void FUN_141279d10(FUN_141279d10_Self* self, float time, uint64_t flags)
{
    FUN_141279d10_Sub* sub = self->sub;
    void** vtable = *reinterpret_cast<void***>(sub);
    typedef void (*VFunc)(FUN_141279d10_Sub*);
    reinterpret_cast<VFunc>(vtable[4])(sub);
    FUN_14210eed0(self, time, flags);
}
}   // namespace f4m_141279d10

// @f4 0x141279d60
namespace f4m_141279d60 {
// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
uint32_t FUN_141279d60(char* p0, char* p1)
{
    char* v1 = *reinterpret_cast<char**>((p0 + 0x8));
    char* v2 = *reinterpret_cast<char**>(p1);
    char* v3 = *reinterpret_cast<char**>(v1);
    (*reinterpret_cast<void (***)(char*, char*)>(v1))[5](v1, v2);
    return 0;
}
}   // namespace f4m_141279d60

// @f4 0x141279d80
namespace f4m_141279d80 {
struct Object;
struct Owner;
Owner* FUN_14127dc50(Object* object);
void FUN_141287c30(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_141279d80(Object* object)
{
    FUN_141287c30(FUN_14127dc50(object), object);
}
}   // namespace f4m_141279d80

// @f4 0x141279db0
namespace f4m_141279db0 {
struct Object;
struct Owner;
Owner* FUN_14127dc50(Object* object);
void FUN_141288ca0(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_141279db0(Object* object)
{
    FUN_141288ca0(FUN_14127dc50(object), object);
}
}   // namespace f4m_141279db0

// @f4 0x141279de0
namespace f4m_141279de0 {
struct Manager;

// The scratch value the call fills in.  src: reasoned name
struct Scratch {
    void* value;
};

Manager* FUN_14127dc50();
void FUN_141285840(Manager* manager, Scratch* scratch);

// Runs the step on the current manager.
void FUN_141279de0()
{
    Scratch scratch;
    FUN_141285840(FUN_14127dc50(), &scratch);
}
}   // namespace f4m_141279de0

// @f4 0x141279e10
namespace f4m_141279e10 {
struct Object;
struct Owner;
Owner* FUN_14127dcf0(Object* object);
void FUN_141287a80(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_141279e10(Object* object)
{
    FUN_141287a80(FUN_14127dcf0(object), object);
}
}   // namespace f4m_141279e10

// @f4 0x141279e40
namespace f4m_141279e40 {
struct Object;
struct Owner;
Owner* FUN_14127dcf0(Object* object);
void FUN_141288b00(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_141279e40(Object* object)
{
    FUN_141288b00(FUN_14127dcf0(object), object);
}
}   // namespace f4m_141279e40

// @f4 0x141279e70
namespace f4m_141279e70 {
struct Manager;

// The scratch value the call fills in.  src: reasoned name
struct Scratch {
    void* value;
};

Manager* FUN_14127dcf0();
void FUN_141285540(Manager* manager, Scratch* scratch);

// Runs the step on the current manager.
void FUN_141279e70()
{
    Scratch scratch;
    FUN_141285540(FUN_14127dcf0(), &scratch);
}
}   // namespace f4m_141279e70
