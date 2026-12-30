// Functions of Scaleform/gfx/GFx_Input in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <intrin.h>
#include <string.h>
#include "shared/Scaleform_ArrayDataBase_GetCapacity_ButtonActionBase_Object.h"

// @f4 0x14220ac20  Scaleform/gfx/GFx_Input.cpp:125
namespace ns_Scaleform_GFx_InputEventsQueue_ctor {
struct InputEventsQueue;

struct InputEventsQueue
{
    uint8_t pad0[0x1f40];
    void* m1f40; // +0x1f40
    void* m1f48; // +0x1f48
    uint8_t pad1f50[0x8];
    int m1f58; // +0x1f58
};


InputEventsQueue* Scaleform_GFx_InputEventsQueue_ctor(InputEventsQueue* apArg1)
{
    apArg1->m1f40 = 0;
    apArg1->m1f48 = 0;
    apArg1->m1f58 = 0;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_InputEventsQueue_ctor

// @f4 0x14220ac40  Scaleform/gfx/GFx_Input.cpp:28
namespace ns_Scaleform_GFx_MouseState_ctor {
struct MouseState
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint32_t unk40;
    uint32_t unk44;
    uint32_t unk48;
    uint8_t unk4c;
};

MouseState* Scaleform_GFx_MouseState_ctor(MouseState* object)
{
    memset(object, 0, 0x30);
    object->unk4c &= 0xe0;
    object->unk44 = 0;
    object->unk48 = 0;
    object->unk30 = 0;
    object->unk38 = 0;
    object->unk40 = 0xffffffff;
    return object;
}
}   // namespace ns_Scaleform_GFx_MouseState_ctor

// @f4 0x14220ac80  Scaleform/kernel/sf_array.h:487
namespace ns_Scaleform_ArrayBase_operator_index_WeakPtr {
namespace Scaleform {

namespace GFx { class InteractiveObject; }

template <class C> class WeakPtr
{
public:
    void* pProxy;
};

// Stands in for ArrayBase<ArrayData<WeakPtr<GFx::InteractiveObject>, AllocatorLH<..., 2>, ArrayDefaultPolicy> >.
class InteractiveObjectWeakArray
{
public:
    WeakPtr<GFx::InteractiveObject>& Scaleform_ArrayBase_operator_index_WeakPtr(unsigned __int64 index);

    WeakPtr<GFx::InteractiveObject>* Data;
    unsigned __int64                 Size;
    unsigned __int64                 Policy;
};

// src: PC_PDB_2019 0x14220ac80
// ArrayBase::operator[]: returns the element at index (no bounds check in release).
WeakPtr<GFx::InteractiveObject>& InteractiveObjectWeakArray::Scaleform_ArrayBase_operator_index_WeakPtr(unsigned __int64 index)
{
    return Data[index];
}

}
}   // namespace ns_Scaleform_ArrayBase_operator_index_WeakPtr

// @f4 0x14220ac90  Scaleform/gfx/GFx_Input.cpp:273
namespace ns_Scaleform_GFx_InputEventsQueue_AddAccelerometerEvent {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace Scaleform { namespace GFx { class InputEventsQueue; } }

void Scaleform_GFx_InputEventsQueue_AddAccelerometerEvent(Scaleform::GFx::InputEventsQueue* object, int type, double first, double second, double third, double fourth);

namespace Scaleform { namespace GFx {

class InputEventsQueueEntry
{
public:
    uint32_t unknown000;
    uint8_t unknown004[4];
    int unknown008;
    double unknown010;
    double unknown018;
    double unknown020;
    double unknown028;
};

class InputEventsQueue
{
    friend void ns_Scaleform_GFx_InputEventsQueue_AddAccelerometerEvent::Scaleform_GFx_InputEventsQueue_AddAccelerometerEvent(InputEventsQueue* object, int type, double first, double second, double third, double fourth);
protected:
    InputEventsQueueEntry* AddEmptyQueueEntry();
};

} }

void Scaleform_GFx_InputEventsQueue_AddAccelerometerEvent(Scaleform::GFx::InputEventsQueue* object, int idAcc, double timestamp, double accelerationX, double accelerationY, double accelerationZ)
{
    Scaleform::GFx::InputEventsQueueEntry* entry = object->AddEmptyQueueEntry();
    entry->unknown000 = 5;
    entry->unknown008 = idAcc;
    entry->unknown010 = timestamp;
    entry->unknown018 = accelerationX;
    entry->unknown020 = accelerationY;
    entry->unknown028 = accelerationZ;
}
}   // namespace ns_Scaleform_GFx_InputEventsQueue_AddAccelerometerEvent

// @f4 0x14220acf0  Scaleform/gfx/GFx_Input.cpp:141
namespace ns_Scaleform_GFx_InputEventsQueue_AddEmptyQueueEntry {
struct InputEventsQueue
{
    uint8_t unk00[0x1f40];
    uint64_t head;
    uint64_t tail;
    uint8_t* AddEmptyQueueEntry();
};

uint8_t*InputEventsQueue::AddEmptyQueueEntry()
{
    if (this->tail == 0x64)
    {
        ++head;
        uint64_t next = head;
        this->tail = 0x63;
        if (next == 0x64)
            next = 0;
        head = next;
    }

    uint64_t tail = this->tail;
    uint64_t index = head + tail;
    if (index >= 0x64)
        index -= 0x64;

    this->tail = tail + 1;

    return (uint8_t*)this + index * 0x50;
}
}   // namespace ns_Scaleform_GFx_InputEventsQueue_AddEmptyQueueEntry

// @f4 0x14220ad60  Scaleform/gfx/GFx_Input.cpp:222
namespace ns_Scaleform_GFx_InputEventsQueue_AddGamePadAnalogEvent {
struct EventData
{
    uint32_t type;
    uint32_t unk04;
    uint32_t value;
    float    x;
    float    y;
    uint8_t  flag;
};

EventData* Scaleform_GFx_InputEventsQueue_AddEmptyQueueEntry(void* self);

void Scaleform_GFx_InputEventsQueue_AddGamePadAnalogEvent(void* self, unsigned long code, float analogx, float analogy, uint8_t controllerIdx)
{
    EventData* data = Scaleform_GFx_InputEventsQueue_AddEmptyQueueEntry(self);
    data->type = 4;
    data->value = code;
    data->flag = controllerIdx;
    data->x = analogx;
    data->y = analogy;
}
}   // namespace ns_Scaleform_GFx_InputEventsQueue_AddGamePadAnalogEvent

// @f4 0x14220adb0  Scaleform/gfx/GFx_Input.cpp:285
namespace ns_Scaleform_GFx_InputEventsQueue_AddGeolocationEvent {
struct RingBuffer;

struct Node {
    int type;
    int unk04;
    int value;
    int unk0c;
    double a;
    double b;
    double c;
    double d;
    double e;
    double f;
    double g;
    double h;
};
uint8_t* Scaleform_GFx_InputEventsQueue_AddEmptyQueueEntry(RingBuffer*);

Node* Scaleform_GFx_InputEventsQueue_AddGeolocationEvent(void* context, int idGeo, double latitude, double longitude,
                              double altitude, double hAccuracy, double vAccuracy, double speed, double heading, double timestamp)
{
    Node* node = reinterpret_cast<Node*>(Scaleform_GFx_InputEventsQueue_AddEmptyQueueEntry(reinterpret_cast<RingBuffer*>(context)));
    node->type = 6;
    node->value = idGeo;
    node->a = latitude;
    node->b = longitude;
    node->c = altitude;
    node->d = hAccuracy;
    node->e = vAccuracy;
    node->f = speed;
    node->g = heading;
    node->h = timestamp;
    return node;
}
}   // namespace ns_Scaleform_GFx_InputEventsQueue_AddGeolocationEvent

// @f4 0x14220ae40  Scaleform/gfx/GFx_Input.cpp:208
namespace ns_Scaleform_GFx_InputEventsQueue_AddKeyEvent {
struct KeyModifiers
{
    unsigned char States;
};

struct InputEventsQueueEntry
{
    unsigned long EventType;
    unsigned long m_4;
    unsigned long WcharCode;
    unsigned long Code;
    unsigned char Ascii;
    unsigned char SpecialKeysState;
    unsigned char KeyboardIndex;
    unsigned char IsKeyDown;
};

struct InputEventsQueue
{
    char Queue[0x1F40];
    unsigned __int64 StartPos;
    unsigned __int64 UsedEntries;
    char LastMousePos[0x20];
    unsigned long LastMousePosMask;

    void Scaleform_GFx_InputEventsQueue_AddKeyEvent(unsigned long code, unsigned char ascii, unsigned long wcharCode, bool isKeyDown, KeyModifiers specialKeysState, unsigned char keyboardIndex);
};

extern InputEventsQueueEntry* Scaleform_GFx_InputEventsQueue_AddEmptyQueueEntry(InputEventsQueue* queue);

// src: PC_PDB_2019 0x14220ae40
void InputEventsQueue::Scaleform_GFx_InputEventsQueue_AddKeyEvent(unsigned long code, unsigned char ascii, unsigned long wcharCode, bool isKeyDown, KeyModifiers specialKeysState, unsigned char keyboardIndex)
{
    InputEventsQueueEntry* entry = Scaleform_GFx_InputEventsQueue_AddEmptyQueueEntry(this);
    entry->EventType = 1;
    (&entry->Code)[0] = code;
    entry->Ascii = ascii;
    entry->WcharCode = wcharCode;
    entry->SpecialKeysState = specialKeysState.States;
    entry->KeyboardIndex = keyboardIndex;
    entry->IsKeyDown = isKeyDown;
}
}   // namespace ns_Scaleform_GFx_InputEventsQueue_AddKeyEvent

// @f4 0x14220aea0  Scaleform/gfx/GFx_Input.cpp:173
namespace ns_Scaleform_GFx_InputEventsQueue_AddMouseButtonEvent {
struct RingBuffer;

struct Object {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint16_t unk10;
    uint8_t unk12;
    uint8_t unk13;
    uint8_t unk14;
};

struct InputEventsQueue {
    uint8_t unk00[0x1f58];
    uint32_t mask;
    Object* AddMouseButtonEvent(unsigned int index, float* pos, unsigned int buttonsSt, uint8_t flags);
};

extern float real_00800000;
uint8_t* Scaleform_GFx_InputEventsQueue_AddEmptyQueueEntry(RingBuffer*);

Object* InputEventsQueue::AddMouseButtonEvent(unsigned int mouseIndex, float* pos, unsigned int buttonsSt, uint8_t flags)
{
    float x = pos[0];
    if (x != real_00800000)
        mask &= ~(1 << mouseIndex);

    Object* entry = reinterpret_cast<Object*>(Scaleform_GFx_InputEventsQueue_AddEmptyQueueEntry(reinterpret_cast<RingBuffer*>(this)));
    entry->unk00 = 0;
    entry->unk14 = (uint8_t)mouseIndex;
    entry->unk08 = *(uint32_t*)pos;
    entry->unk0c = *(uint32_t*)((uint8_t*)pos + 4);
    entry->unk10 = (uint16_t)buttonsSt;
    entry->unk13 = flags;
    return entry;
}
}   // namespace ns_Scaleform_GFx_InputEventsQueue_AddMouseButtonEvent

// @f4 0x14220af20  Scaleform/gfx/GFx_Input.cpp:161
struct Slot
{
    uint32_t x;
    uint32_t y;
};

struct Container
{
    uint8_t unk00[0x1f50];
    Slot slots[1];
    uint32_t mask;
};

void Scaleform_GFx_InputEventsQueue_AddMouseMove(Container* container, uint32_t index, const Slot* value)
{
    if (index < 1)
    {
        container->mask |= 1u << index;
        container->slots[index].x = value->x;
        container->slots[index].y = value->y;
    }
}

// @f4 0x14220af60  Scaleform/gfx/GFx_Input.cpp:189
namespace ns_Scaleform_GFx_InputEventsQueue_AddMouseWheel {
struct RingBuffer;

extern float real_00800000;

struct Object {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint16_t unk10;
    uint8_t  unk12;
    uint8_t  unk13;
    uint8_t  unk14;
};

struct InputEventsQueue {
    uint8_t unk00[0x1f58];
    uint32_t mask;
    Object* AddMouseWheel(unsigned int index, const float* value, int flags);
};
uint8_t* Scaleform_GFx_InputEventsQueue_AddEmptyQueueEntry(RingBuffer*);

Object* InputEventsQueue::AddMouseWheel(unsigned int mouseIndex, const float* pos, int delta)
{
    float v = pos[0];
    if (v != real_00800000)
        mask &= ~(1u << mouseIndex);

    Object* entry = reinterpret_cast<Object*>(Scaleform_GFx_InputEventsQueue_AddEmptyQueueEntry(reinterpret_cast<RingBuffer*>(this)));
    entry->unk00 = 0;
    entry->unk14 = (uint8_t)mouseIndex;
    entry->unk08 = *(const uint32_t*)pos;
    entry->unk0c = *(const uint32_t*)((const uint8_t*)pos + 4);
    entry->unk12 = (uint8_t)delta;
    entry->unk10 = 0;
    entry->unk13 = 0x20;
    return entry;
}
}   // namespace ns_Scaleform_GFx_InputEventsQueue_AddMouseWheel

// @f4 0x14220afe0  Scaleform/gfx/GFx_Input.cpp:301
namespace ns_Scaleform_GFx_InputEventsQueue_AddStatusEvent {
namespace Scaleform
{
	class String;

	namespace GFx
	{
		class InputEventsQueueEntry
		{
		public:
			uint32_t type;
			uint32_t pad04;
			String* code;
			String* level;
			String* extensionId;
			String* contextId;
		};

		class InputEventsQueue
		{
		public:
			void AddStatusEvent(String* code, String* level, String* extensionId, String* contextId);
		};

		extern InputEventsQueueEntry* Scaleform_GFx_InputEventsQueue_AddEmptyQueueEntry(InputEventsQueue* queue);

		// src: PC_PDB_2019 0x14220afe0
		void InputEventsQueue::AddStatusEvent(String* code, String* level, String* extensionId, String* contextId)
		{
			InputEventsQueueEntry* entry = Scaleform_GFx_InputEventsQueue_AddEmptyQueueEntry(this);
			entry->type = 7;
			(&entry->code)[0] = code;
			entry->level = level;
			entry->extensionId = extensionId;
			entry->contextId = contextId;
		}
	}
}
}   // namespace ns_Scaleform_GFx_InputEventsQueue_AddStatusEvent

// @f4 0x14220b080  Scaleform/gfx/GFx_Input.cpp:440
namespace ns_Scaleform_GFx_EventId_ConvertKeyCodeToAscii {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_Input.cpp, EventId::ConvertKeyCodeToAscii
// src: PC_PDB_2019 0x14220b080

typedef unsigned char UByte;
typedef unsigned long UInt32;

namespace Scaleform {

class KeyModifiers {
public:
    UByte States;
    bool IsShiftPressed() const { return (States & 0x01) != 0; }
    bool IsCapsToggled() const  { return (States & 0x08) != 0; }
};

namespace GFx {

extern const UByte ascii1[80];
extern const UByte asciiShift1[80];
extern const UByte ascii2[40];
extern const UByte asciiShift2[40];

class EventId {
public:
    UInt32 Id;
    UInt32 WcharCode;
    UInt32 KeyCode;
    UByte  AsciiCode;
    UByte  unk0d, unk0e, unk0f;
    UByte  RollOverCnt;
    char   ControllerIndex;
    KeyModifiers KeysState;
    UByte ConvertKeyCodeToAscii() const;
};

}  // namespace GFx
}  // namespace Scaleform

UByte Scaleform::GFx::EventId::ConvertKeyCodeToAscii() const
{
    UByte asciiCode = 0;
    bool shift = KeysState.IsShiftPressed();
    if (KeysState.IsCapsToggled())
        shift = !shift;

    if (KeyCode >= 32 && KeyCode <= 80 + 32)
    {
        if (!shift)
            asciiCode = ascii1[KeyCode - 32];
        else
            asciiCode = asciiShift1[KeyCode - 32];
    }
    else if (KeyCode >= 186 && KeyCode <= 80 + 186)
    {
        if (!shift)
            asciiCode = ascii2[KeyCode - 186];
        else
            asciiCode = asciiShift2[KeyCode - 186];
    }
    return asciiCode;
}
}   // namespace ns_Scaleform_GFx_EventId_ConvertKeyCodeToAscii

// @f4 0x14220b0f0  Scaleform/gfx/GFx_Input.cpp:412
namespace ns_Scaleform_GFx_EventId_ConvertToButtonKeyCode {
struct EventId {
    unsigned long long unk00;
    unsigned int keyCode;
    unsigned char asciiCode;
};

// src: PC_PDB_2019 0x14220b0f0
int LocalFn(const EventId* ev) {
    int res = 0;
    switch (ev->keyCode) {
    case 37: res = 1; break;
    case 39: res = 2; break;
    case 36: res = 3; break;
    case 35: res = 4; break;
    case 45: res = 5; break;
    case 46: res = 6; break;
    case 8:  res = 8; break;
    case 13: res = 13; break;
    case 38: res = 14; break;
    case 40: res = 15; break;
    case 33: res = 16; break;
    case 34: res = 17; break;
    case 9:  res = 18; break;
    case 27: res = 19; break;
    default:
        if (ev->asciiCode >= 0x20) {
            res = ev->asciiCode;
        }
        break;
    }
    return res;
}
}   // namespace ns_Scaleform_GFx_EventId_ConvertToButtonKeyCode

// @f4 0x14220b220  Scaleform/kernel/sf_allocator.h:359
namespace ns_Scaleform_ConstructorMov_Destruct_WeakPtr {
// src: REASONED: the weak-pointer slot destructor — drops the last strong reference through
// the global reference manager; the map's own name is a template instantiation.

class WeakPtrProxy
{
public:
    int m_refCount;   // +0x00
};

class MemoryHeap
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
    virtual void Slot10();
    virtual void Slot11();
    virtual void Release(WeakPtrProxy* pTarget);   // +0x60
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

struct WeakPtrTo
{
    WeakPtrProxy* pObject;   // +0x00
};

void Scaleform_ConstructorMov_Destruct_WeakPtr(WeakPtrTo* p)
{
    WeakPtrProxy* pTarget = p->pObject;
    if (!pTarget)
        return;
    if (--pTarget->m_refCount != 0)
        return;
    Scaleform_Memory_pGlobalHeap->Release(pTarget);
}
}   // namespace ns_Scaleform_ConstructorMov_Destruct_WeakPtr

// @f4 0x14220b240  Scaleform/gfx/GFx_Input.h:225
namespace ns_Scaleform_GFx_InputEventsQueueEntry_GetAccelerometerEntry {
// An object whose second word is handed out by address.
struct InputEventsQueueEntry
{
    uint64_t unk00; // 000
    uint64_t u_statusEntry_Code; // 008
    uint64_t* GetAccelerometerEntry();
};

// Returns the address of the object's field at 0x08.
uint64_t* InputEventsQueueEntry::GetAccelerometerEntry()
{
    return &u_statusEntry_Code;
}
}   // namespace ns_Scaleform_GFx_InputEventsQueueEntry_GetAccelerometerEntry

// @f4 0x14220b250  Scaleform/kernel/sf_array.h:100
uint64_t Scaleform_ArrayDataBase_GetCapacity_WeakPtr(Scaleform_ArrayDataBase_GetCapacity_ButtonActionBase_Object *object)
{
    return object->unk10;
}

// @f4 0x14220b260  Scaleform/gfx/GFx_Input.cpp:312
namespace ns_Scaleform_GFx_InputEventsQueue_GetEntry {
namespace Scaleform
{
    namespace Render
    {
        template <typename T>
        struct Point
        {
            T x;
            T y;
        };
    }

    namespace GFx
    {
        class InputEventsQueueEntry
        {
        public:
            enum QueueEntryType
            {
                QE_Mouse = 0
            };

            struct MouseEntry
            {
                float PosX;
                float PosY;
                uint16_t ButtonsState;
                int8_t WheelScrollDelta;
                uint8_t Flags;
                uint8_t MouseIndex;
            };

            union Entry
            {
                MouseEntry mouseEntry;
                uint64_t raw[9];
            };

            QueueEntryType t;
            Entry u;
        };

        class InputEventsQueue
        {
        public:
            enum { Queue_Length = 100 };

            InputEventsQueueEntry Queue[Queue_Length];
            size_t StartPos;
            size_t UsedEntries;
            Render::Point<float> LastMousePos[1];
            uint32_t LastMousePosMask;

            const InputEventsQueueEntry* GetEntry();
        };

        // src: PC_PDB_2019 0x14220b260
        const InputEventsQueueEntry* InputEventsQueue::GetEntry()
        {
            if (UsedEntries == 0)
            {
                if ((LastMousePosMask & 1) != 0)
                {
                    size_t idx = StartPos;
                    if (idx >= Queue_Length)
                        idx -= Queue_Length;
                    UsedEntries = 1;
                    InputEventsQueueEntry* pe = &Queue[idx];
                    pe->t = InputEventsQueueEntry::QE_Mouse;
                    pe->u.mouseEntry.MouseIndex = 0;
                    pe->u.mouseEntry.PosX = LastMousePos[0].x;
                    uint32_t yBits = *(const uint32_t*)&LastMousePos[0].y;
                    pe->u.mouseEntry.ButtonsState = 0;
                    *(uint32_t*)&pe->u.mouseEntry.PosY = yBits;
                    pe->u.mouseEntry.Flags = 0x40;
                    LastMousePosMask &= ~1u;
                }
                if (UsedEntries == 0)
                    return nullptr;
            }

            size_t pos = StartPos;
            size_t next = pos + 1;
            --UsedEntries;
            if (next == Queue_Length)
                next = 0;
            StartPos = next;
            return &Queue[pos];
        }
    }
}
}   // namespace ns_Scaleform_GFx_InputEventsQueue_GetEntry

// @f4 0x14220b310  Scaleform/gfx/GFx_Input.h:222
namespace ns_Scaleform_GFx_InputEventsQueueEntry_GetGamePadAnalogEntry {
// An object whose second word is handed out by address.
struct InputEventsQueueEntry
{
    uint64_t unk00; // 000
    uint64_t u_statusEntry_Code; // 008
    uint64_t* GetGamePadAnalogEntry();
};

// Returns the address of the object's field at 0x08.
uint64_t* InputEventsQueueEntry::GetGamePadAnalogEntry()
{
    return &u_statusEntry_Code;
}
}   // namespace ns_Scaleform_GFx_InputEventsQueueEntry_GetGamePadAnalogEntry

// @f4 0x14220b320  Scaleform/gfx/GFx_Input.h:228
namespace ns_Scaleform_GFx_InputEventsQueueEntry_GetGeolocationEntry {
// An object whose second word is handed out by address.
struct InputEventsQueueEntry
{
    uint64_t unk00; // 000
    uint64_t unk08; // 008
    uint64_t* GetGeolocationEntry();
};

// Returns the address of the object's field at 0x08.
uint64_t* InputEventsQueueEntry::GetGeolocationEntry()
{
    return &unk08;
}
}   // namespace ns_Scaleform_GFx_InputEventsQueueEntry_GetGeolocationEntry

// @f4 0x14220b330  Scaleform/gfx/GFx_Input.h:213
namespace ns_Scaleform_GFx_InputEventsQueueEntry_GetKeyEntry {
// An object whose second word is handed out by address.
struct InputEventsQueueEntry
{
    uint64_t unk00; // 000
    uint64_t unk08; // 008
    uint64_t* GetKeyEntry();
};

// Returns the address of the object's field at 0x08.
uint64_t* InputEventsQueueEntry::GetKeyEntry()
{
    return &unk08;
}
}   // namespace ns_Scaleform_GFx_InputEventsQueueEntry_GetKeyEntry

// @f4 0x14220b480  Scaleform/kernel/sf_array.h:114
namespace ns_Scaleform_ArrayDataBase_Reserve_WeakPtr_InteractiveObject {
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
class WeakPtrProxy;

template <class C>
class WeakPtr
{
    Ptr<WeakPtrProxy> pProxy;
};
}

namespace Scaleform {
// src: PC_PDB_2019 0x14220b480
template <>
void ArrayDataBase<Scaleform::WeakPtr<Scaleform::GFx::InteractiveObject>, AllocatorLH<Scaleform::WeakPtr<Scaleform::GFx::InteractiveObject>, 2>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity)
{
    typedef AllocatorLH<Scaleform::WeakPtr<Scaleform::GFx::InteractiveObject>, 2> Allocator;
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
            Data = (Scaleform::WeakPtr<Scaleform::GFx::InteractiveObject>*)Allocator::Realloc(Data, sizeof(Scaleform::WeakPtr<Scaleform::GFx::InteractiveObject>) * newCapacity);
        } else {
            Data = (Scaleform::WeakPtr<Scaleform::GFx::InteractiveObject>*)Allocator::Alloc(pheapAddr, sizeof(Scaleform::WeakPtr<Scaleform::GFx::InteractiveObject>) * newCapacity);
        }
        Policy.SetCapacity(newCapacity);
    }
}
}
}   // namespace ns_Scaleform_ArrayDataBase_Reserve_WeakPtr_InteractiveObject

// @f4 0x14220b520  Scaleform/gfx/GFx_Input.cpp:33
void Scaleform_GFx_MouseState_ResetState(int64_t self)
{
  *(uint8_t *)(self + 0x4c) = *(uint8_t *)(self + 0x4c) & 0xe0;
  *(uint32_t *)(self + 0x40) = 0xffffffff;
  *(uint64_t *)(self + 0x44) = 0;
  *(uint64_t *)(self + 0x30) = 0;
  *(uint64_t *)(self + 0x38) = 0;
  return;
}

// @f4 0x14220b540  Scaleform/kernel/sf_array.h:458
namespace ns_Scaleform_ArrayBase_Resize_WeakPtr {
namespace Scaleform {
namespace GFx { class InteractiveObject; }
struct ArrayDefaultPolicy {};
template <class C>
class WeakPtr {
public:
    WeakPtr() : pProxy(0) {}
    void* pProxy;
};
template <class T, int SID>
struct AllocatorLH {
    static void Construct(T* p) { ::new (p) T(); }
    static void ConstructArray(T* p, size_t count) {
        for (size_t i = 0; i < count; ++i, ++p)
            Construct(p);
    }
};
template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase {
    void ResizeNoConstruct(const void* pheapAddr, size_t newSize);
    T* Data;
    size_t Size;
    SizePolicy Policy;
};
template <class T, class Allocator, class SizePolicy>
struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy> {
    typedef T ValueType;
    void Resize(size_t newSize) {
        size_t oldSize = this->Size;
        this->ResizeNoConstruct(this, newSize);
        if (newSize > oldSize)
            Allocator::ConstructArray(this->Data + oldSize, newSize - oldSize);
    }
};
template <class ArrayDataT>
class ArrayBase {
public:
    void Resize(size_t newSize);
    ArrayDataT Data;
};
}

using namespace Scaleform;
typedef WeakPtr<GFx::InteractiveObject> WeakObj;
typedef ArrayData<WeakObj, AllocatorLH<WeakObj, 2>, ArrayDefaultPolicy> WeakArrayData;

// src: PC_PDB_2019 0x14220b540
template <>
void ArrayBase<WeakArrayData>::Resize(size_t newSize) {
    Data.Resize(newSize);
}
}   // namespace ns_Scaleform_ArrayBase_Resize_WeakPtr

// @f4 0x14220b5a0  Scaleform/kernel/sf_array.h:234
namespace ns_Scaleform_ArrayData_Resize_WeakPtr_InteractiveObject {
struct Object
{
    void** elements;
    uint64_t count;
};

void Scaleform_ArrayDataBase_ResizeNoConstruct_WeakPtr_InteractiveObject(Object* object, Object* other, uint64_t count);

void Scaleform_ArrayData_Resize_WeakPtr_InteractiveObject(Object* object, uint64_t newSize)
{
    uint64_t oldCount = object->count;
    Scaleform_ArrayDataBase_ResizeNoConstruct_WeakPtr_InteractiveObject(object, object, newSize);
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
}   // namespace ns_Scaleform_ArrayData_Resize_WeakPtr_InteractiveObject

// @f4 0x14220b600  Scaleform/kernel/sf_array.h:176
namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_WeakPtr_InteractiveObject {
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

namespace GFx { class InteractiveObject; }

// src: PC_PDB_2019 0x14220b600
template void ArrayDataBase<WeakPtr<GFx::InteractiveObject>, AllocatorLH<WeakPtr<GFx::InteractiveObject>, 2>, ArrayDefaultPolicy>::ResizeNoConstruct(const void* pheapAddr, UPInt newSize);

}
}   // namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_WeakPtr_InteractiveObject

// @f4 0x14220b6c0  Scaleform/gfx/GFx_Input.cpp:107
namespace ns_Scaleform_GFx_MouseState_SetMouseButtonDownEntity {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_Input.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x14220b6c0
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef UInt8               UByte;
typedef unsigned short      UInt16;
}
inline void*   operator new        (Scaleform::UPInt n, void *ptr)   { return ptr; (n); }
inline void    operator delete     (void *ptr, void *ptr2)           ;
namespace Scaleform {
enum StatBasicValues
{
    StatGroup_Default              = 0,
    StatGroup_Core                 = 16,
    Stat_Mem                       = StatGroup_Default + 1,
    Stat_Default_Mem               = Stat_Mem + 1,
    StatHeap_Start                 =  StatGroup_Core,
    Stat_MaxId         = 64 << 6,
    Stat_EntryCount    = 512,
    HeapId_Default     = 1
};
enum StatGroup
{
    StatGroup_Renderer             = 1 << 6,
    StatGroup_RenderGen            = 2 << 6,
    StatGroup_GFxFontCache         = 3 << 6,
    StatGroup_GFxMovieData         = 4 << 6,
    StatGroup_GFxMovieView         = 5 << 6,
    StatGroup_GFxRenderCache       = 6 << 6,
    StatGroup_GFxPlayer            = 7 << 6,
    StatGroup_GFxIME               = 8 << 6,
    StatGroup_GFxAmp               = 9 << 6,
    Stat_Image_Mem = Stat_Default_Mem + 1,
    Stat_String_Mem,
    Stat_Debug_Mem,
        Stat_DebugHUD_Mem,
        Stat_DebugTracker_Mem,
        Stat_StatBag_Mem,
};
}
namespace Scaleform { namespace GFx {
enum StatMovieView
{
    StatMV_Default = StatGroup_GFxMovieView,
    StatMV_Mem,
      StatMV_MovieClip_Mem,
      StatMV_ActionScript_Mem,
          StatMV_ASString_Mem,
      StatMV_Text_Mem,
      StatMV_XML_Mem,
      StatMV_Other_Mem,
      StatMV_VM,
        StatMV_VM_VM_Mem,
        StatMV_VM_CallFrame_Mem,
        StatMV_VM_VTable_Mem,
        StatMV_VM_SlotInfo_Mem,
            StatMV_VM_SlotInfoHash_Mem,
        StatMV_VM_CTraits_Mem,
        StatMV_VM_Class_Mem,
        StatMV_VM_ITraits_Mem,
        StatMV_VM_Instance_Mem,
        StatMV_VM_AbcFile_Mem,
        StatMV_VM_AbcConstPool_Mem,
        StatMV_VM_VMAbcFile_Mem,
        StatMV_VM_Tracer_Mem,
    StatMV_Tks,
      StatMV_Advance_Tks,
        StatMV_Action_Tks,
          StatMV_Seek_Tks,
        StatMV_Timeline_Tks,
        StatMV_Input_Tks,
            StatMV_Mouse_Tks,
      StatMV_ScriptCommunication_Tks,
        StatMV_GetVariable_Tks,
        StatMV_SetVariable_Tks,
        StatMV_Invoke_Tks,
          StatMV_InvokeAction_Tks,
      StatMV_Display_Tks,
        StatMV_FontThrash_Tks,
        StatMV_GradientGen_Tks,
        StatMV_FontMiss_Tks,
    StatMV_Counters,
      StatMV_Invoke_Cnt,
      StatMV_MCAdvance_Cnt,
      StatMV_Tessellate_Cnt
};
}}
namespace Scaleform {
template<class T>
struct ListNode
{
};
}
namespace Scaleform {
class SysAllocBase
{
};
class SysAllocPaged : public SysAllocBase
{
};
}
namespace Scaleform {
struct AllocInfo
{
};
}
namespace Scaleform {
class MemoryHeap : public ListNode<MemoryHeap>
{
public:
    struct HeapDesc
    {
    };
    struct LimitHandler
    {
    };
protected:
    virtual ~MemoryHeap() ;
public:
    virtual void CreateArena(UPInt arena, SysAllocPaged* sysAlloc) = 0;
    virtual void DestroyArena(UPInt arena) = 0;
    virtual bool ArenaIsEmpty(UPInt arena) = 0;
    virtual MemoryHeap* CreateHeap(const char* name,
                                   const HeapDesc& desc) = 0;
    virtual void    SetLimitHandler(LimitHandler* handler) = 0;
    virtual void    SetLimit(UPInt newLimit) = 0;
    virtual void    AddRef() = 0;
    virtual void    Release() = 0;
    virtual void*   Alloc(UPInt size, const AllocInfo* info = 0) = 0;
    virtual void*   Alloc(UPInt size, UPInt align, const AllocInfo* info = 0) = 0;
    virtual void*   Realloc(void* oldPtr, UPInt newSize) = 0;
    virtual void    Free(void* ptr) = 0;
};
}
namespace Scaleform {
class Memory
{
public:
    static MemoryHeap *Scaleform_Memory_pGlobalHeap;
    static void         __stdcall Free(void *p)                    { return Scaleform_Memory_pGlobalHeap->Free(p); }
};
struct MemAddressStub { };
typedef MemAddressStub* MemAddressPtr;
template<int Stat>
class NewOverrideBase
{
public:
              void operator delete(void *p) { ; Scaleform::Memory::Free((p)); }
};
}
namespace Scaleform {
class   WeakPtrProxy;
class RefCountImplCore
{
};
class RefCountNTSImplCore
{
};
class RefCountImpl : public RefCountImplCore
{
};
class RefCountVImpl : public RefCountImplCore
{
};
class RefCountNTSImpl : public RefCountNTSImplCore
{
};
class RefCountWeakSupportImpl : public RefCountNTSImpl
{
public:
    WeakPtrProxy*  CreateWeakProxy() const;
};
template<class Base, int StatType>
class RefCountBaseStatImpl : public Base
{
};
template<class C, int Stat>
class RefCountBaseWeakSupport : public RefCountBaseStatImpl<RefCountWeakSupportImpl, Stat>
{
};
template<class C>
class Ptr
{
protected:
    C   *pObject;
public:
    inline Ptr() : pObject(0)
    { }
    inline const Ptr<C>& operator = (C &src)
    {
        if (pObject) pObject->Release();
        pObject = &src;
        return *this;
    }
    inline void    Clear()
    {
        if (pObject) pObject->Release();
        pObject = 0;
    }
};
class WeakPtrProxy : public NewOverrideBase<Stat_Default_Mem>
{
public:
    inline void  Release()
    {
        RefCount--;
        if (RefCount == 0)
            delete this;
    }
private:
    int                         RefCount;
};
template<class C>
class WeakPtr
{
public:
    inline void    operator = (C* ptr)
    {
        if (ptr)
        {
            pProxy = *ptr->CreateWeakProxy();
        }
        else
        {
            pProxy.Clear();
        }
    }
private:
    mutable Ptr<WeakPtrProxy> pProxy;
};
}
namespace Scaleform {
template<int SID = Stat_Default_Mem>
class AllocatorBaseLH
{
};
template<int SID = Stat_Default_Mem>
class AllocatorBaseDH
{
};
template<int SID = Stat_Default_Mem>
class AllocatorBaseGH
{
};
template<class T>
class ConstructorPOD
{
};
template<class T>
class ConstructorMov
{
public:
    static void Construct(void* p)
    {
        ::new(p) T;
    }
    static void ConstructArray(void* p, UPInt count)
    {
        UByte* pdata = (UByte*)p;
        for (UPInt i=0; i< count; ++i, pdata += sizeof(T))
            Construct(pdata);
    }
};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH     : AllocatorBaseLH<SID>, ConstructorMov<T> {};
}
namespace Scaleform {
struct ArrayDefaultPolicy
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
    typedef T                                           ValueType;
    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize);
    ValueType*  Data;
    UPInt       Size;
};
template<class T, class Allocator, class SizePolicy> struct ArrayData :
ArrayDataBase<T, Allocator, SizePolicy>
{
    typedef ArrayDataBase<T, Allocator, SizePolicy>     BaseType;
    void Resize(UPInt newSize)
    {
        UPInt oldSize = this->Size;
        BaseType::ResizeNoConstruct(this, newSize);
        if(newSize > oldSize)
            Allocator::ConstructArray(this->Data + oldSize, newSize - oldSize);
    }
};
template<class ArrayData> class ArrayBase
{
public:
    typedef typename ArrayData::ValueType       ValueType;
    UPInt   GetSize()       const       { return Data.Size;  }
    void    Resize(UPInt newSize)       { Data.Resize(newSize); }
    ValueType& operator [] (UPInt index)
    {
        return Data.Data[index];
    }
protected:
    ArrayData   Data;
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, SID>, SizePolicy> >
{
};
}
namespace Scaleform { namespace GFx {
template<class Derived>
class LogBase
{
};
}}
namespace Scaleform {
namespace GFx {
class DisplayObjectBase : public RefCountBaseWeakSupport<DisplayObjectBase, StatMV_MovieClip_Mem>,
                          public LogBase<DisplayObjectBase>
{
};
class DisplayObject : public DisplayObjectBase
{
};
}}
namespace Scaleform { namespace GFx {
class InteractiveObject : public DisplayObject
{
};
}}
namespace Scaleform { namespace GFx {
class InputEventsQueueEntry
{
};
class MouseState
{
protected:
    mutable WeakPtr<InteractiveObject>    TopmostEntity;
    mutable WeakPtr<InteractiveObject>    PrevTopmostEntity;
    mutable WeakPtr<InteractiveObject>    ActiveEntity;
    mutable ArrayLH<WeakPtr<InteractiveObject> > MouseButtonDownEntities;
public:
    void SetMouseButtonDownEntity(unsigned buttonIdx, InteractiveObject* pch);
};
}}
namespace Scaleform { namespace GFx {
void MouseState::SetMouseButtonDownEntity(unsigned buttonIdx, InteractiveObject* pch)
{
    if (buttonIdx >= MouseButtonDownEntities.GetSize())
        MouseButtonDownEntities.Resize(buttonIdx + 1);
    MouseButtonDownEntities[buttonIdx] = pch;
}
}}
}   // namespace ns_Scaleform_GFx_MouseState_SetMouseButtonDownEntity

// @f4 0x14220b7b0  Scaleform/gfx/GFx_Input.cpp:51
namespace ns_Scaleform_GFx_MouseState_UpdateState {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_Input.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x14220b7b0
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef char                SInt8;
typedef unsigned char       UInt8;
typedef unsigned short      UInt16;
}
namespace Scaleform {
enum StatBasicValues
{
    StatGroup_Default              = 0,
    StatGroup_Core                 = 16,
    Stat_Mem                       = StatGroup_Default + 1,
    Stat_Default_Mem               = Stat_Mem + 1,
    StatHeap_Start                 =  StatGroup_Core,
    Stat_MaxId         = 64 << 6,
    Stat_EntryCount    = 512,
    HeapId_Default     = 1
};
enum StatGroup
{
    StatGroup_Renderer             = 1 << 6,
    StatGroup_RenderGen            = 2 << 6,
    StatGroup_GFxFontCache         = 3 << 6,
    StatGroup_GFxMovieData         = 4 << 6,
    StatGroup_GFxMovieView         = 5 << 6,
    StatGroup_GFxRenderCache       = 6 << 6,
    StatGroup_GFxPlayer            = 7 << 6,
    StatGroup_GFxIME               = 8 << 6,
    StatGroup_GFxAmp               = 9 << 6,
    Stat_Image_Mem = Stat_Default_Mem + 1,
    Stat_String_Mem,
    Stat_Debug_Mem,
        Stat_DebugHUD_Mem,
        Stat_DebugTracker_Mem,
        Stat_StatBag_Mem,
};
}
namespace Scaleform { namespace GFx {
enum StatMovieView
{
    StatMV_Default = StatGroup_GFxMovieView,
    StatMV_Mem,
      StatMV_MovieClip_Mem,
      StatMV_ActionScript_Mem,
          StatMV_ASString_Mem,
      StatMV_Text_Mem,
      StatMV_XML_Mem,
      StatMV_Other_Mem,
      StatMV_VM,
        StatMV_VM_VM_Mem,
        StatMV_VM_CallFrame_Mem,
        StatMV_VM_VTable_Mem,
        StatMV_VM_SlotInfo_Mem,
            StatMV_VM_SlotInfoHash_Mem,
        StatMV_VM_CTraits_Mem,
        StatMV_VM_Class_Mem,
        StatMV_VM_ITraits_Mem,
        StatMV_VM_Instance_Mem,
        StatMV_VM_AbcFile_Mem,
        StatMV_VM_AbcConstPool_Mem,
        StatMV_VM_VMAbcFile_Mem,
        StatMV_VM_Tracer_Mem,
    StatMV_Tks,
      StatMV_Advance_Tks,
        StatMV_Action_Tks,
          StatMV_Seek_Tks,
        StatMV_Timeline_Tks,
        StatMV_Input_Tks,
            StatMV_Mouse_Tks,
      StatMV_ScriptCommunication_Tks,
        StatMV_GetVariable_Tks,
        StatMV_SetVariable_Tks,
        StatMV_Invoke_Tks,
          StatMV_InvokeAction_Tks,
      StatMV_Display_Tks,
        StatMV_FontThrash_Tks,
        StatMV_GradientGen_Tks,
        StatMV_FontMiss_Tks,
    StatMV_Counters,
      StatMV_Invoke_Cnt,
      StatMV_MCAdvance_Cnt,
      StatMV_Tessellate_Cnt
};
}}
namespace Scaleform {
template<class T>
struct ListNode
{
};
}
namespace Scaleform {
class MemoryHeap : public ListNode<MemoryHeap>
{
};
}
namespace Scaleform {
struct MemAddressStub { };
typedef MemAddressStub* MemAddressPtr;
}
namespace Scaleform {
class   WeakPtrProxy;
class RefCountImplCore
{
};
class RefCountNTSImplCore
{
};
class RefCountImpl : public RefCountImplCore
{
};
class RefCountVImpl : public RefCountImplCore
{
};
class RefCountNTSImpl : public RefCountNTSImplCore
{
};
class RefCountWeakSupportImpl : public RefCountNTSImpl
{
};
template<class Base, int StatType>
class RefCountBaseStatImpl : public Base
{
};
template<class C, int Stat>
class RefCountBaseWeakSupport : public RefCountBaseStatImpl<RefCountWeakSupportImpl, Stat>
{
};
template<class C>
class Ptr
{
protected:
    C   *pObject;
};
template<class C>
class WeakPtr
{
private:
    mutable Ptr<WeakPtrProxy> pProxy;
};
}
namespace Scaleform {
template<int SID = Stat_Default_Mem>
class AllocatorBaseLH
{
};
template<int SID = Stat_Default_Mem>
class AllocatorBaseDH
{
};
template<class T>
class ConstructorMov
{
};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH     : AllocatorBaseLH<SID>, ConstructorMov<T> {};
}
namespace Scaleform {
struct ArrayDefaultPolicy
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
    typedef T                                           ValueType;
    ValueType*  Data;
    UPInt       Size;
    SizePolicy  Policy;
};
template<class T, class Allocator, class SizePolicy> struct ArrayData :
ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class ArrayData> class ArrayBase
{
protected:
    ArrayData   Data;
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, SID>, SizePolicy> >
{
};
}
namespace Scaleform { namespace Render {
template <class T>
class Point
{
public:
    T   x;
    T   y;
    inline Point(T x2, T y2)           { SetPoint(x2,y2); }
    inline void SetPoint(T x2, T y2)           { x=x2; y=y2; }
    inline void SetPoint(const Point<T> &pt)   { SetPoint(pt.x, pt.y); }
    inline const Point<T>& operator = (const Point<T> &pt) { SetPoint(pt); return *this; }
};
template <class T>
class RectData
{
};
typedef Point<float> PointF;
}}
namespace Scaleform { namespace Render {
template <typename T>
class Matrix2x4Data
{
};
template <typename T>
class Matrix2x4 : public Matrix2x4Data<T>
{
};
typedef Matrix2x4<float> Matrix2F;
}}
namespace Scaleform {
namespace GFx {
using Render::PointF;
}}
namespace Scaleform { namespace GFx {
template<class Derived>
class LogBase
{
};
}}
namespace Scaleform {
namespace GFx {
class DisplayObjectBase : public RefCountBaseWeakSupport<DisplayObjectBase, StatMV_MovieClip_Mem>,
                          public LogBase<DisplayObjectBase>
{
};
class DisplayObject : public DisplayObjectBase
{
};
}}
namespace Scaleform { namespace GFx {
class InteractiveObject : public DisplayObject
{
};
}}
namespace Scaleform { namespace GFx {
class InputEventsQueueEntry
{
public:
    typedef UInt16 ButtonsStateType;
    enum MouseButtonFlags
    {
        MouseButton_Released = 0x80,
        MouseButton_Move     = 0x40,
        MouseButton_Wheel    = 0x20
    };
    enum QueueEntryType
    {
        QE_Mouse,
        QE_Key,
        QE_Touch,
        QE_Gesture,
        QE_AnalogGamePad,
		QE_Accelerometer,
		QE_Geolocation,
		QE_Status
    } t;
    struct MouseEntry
    {
        float               PosX, PosY;
        ButtonsStateType    ButtonsState;
        SInt8               WheelScrollDelta;
        UInt8               Flags;
        PointF GetPosition() const   { return PointF(PosX, PosY); }
        bool IsButtonsStateChanged() const  { return ButtonsState != 0; }
        bool IsAnyButtonReleased() const
        {
            return !(Flags & MouseButton_Move) &&
                (Flags & MouseButton_Released) && ButtonsState != 0;
        }
        bool IsMouseWheel() const     { return (Flags & MouseButton_Wheel) != 0; }
    };
    struct KeyEntry
    {
    };
    struct GamePadAnalogEntry
    {
    };
    struct TouchEntry
    {
    };
    struct GestureEntry
    {
    };
	struct AccelerometerEntry
    {
        double  Timestamp;
    };
	struct GeolocationEntry
    {
    };
	struct StatusEntry
    {
    };
    union Entry
    {
        MouseEntry      mouseEntry;
        KeyEntry        keyEntry;
        TouchEntry      touchEntry;
        GestureEntry    gestureEntry;
        GamePadAnalogEntry  gamepadAnalogEntry;
		AccelerometerEntry accelerometerEntry;
		GeolocationEntry geolocationEntry;
		StatusEntry statusEntry;
    } u;
    const MouseEntry& GetMouseEntry() const { return u.mouseEntry; }
};
class InputEventsQueue
{
public:
    typedef InputEventsQueueEntry                    QueueEntry;
};
class MouseState
{
public:
    typedef UInt16 ButtonsStateType;
    enum MouseButtonMask
    {
        MouseButton_Left   = 1,
        MouseButton_Right  = 2,
        MouseButton_Middle = 4,
        MouseButton_MaxNum = (sizeof(ButtonsStateType)*8),
        MouseButton_LastButton = (1 << (MouseButton_MaxNum - 1)),
        MouseButton_AllMask    = ((1 << MouseButton_MaxNum) - 1)
    };
protected:
    mutable WeakPtr<InteractiveObject>    TopmostEntity;
    mutable WeakPtr<InteractiveObject>    PrevTopmostEntity;
    mutable WeakPtr<InteractiveObject>    ActiveEntity;
    mutable ArrayLH<WeakPtr<InteractiveObject> > MouseButtonDownEntities;
    unsigned    CurButtonsState;
    unsigned    PrevButtonsState;
    PointF      LastPosition;
    unsigned    mPresetCursorType;
    unsigned    CursorType;
    int         WheelDelta;
    bool        TopmostEntityIsNull           :1;
    bool        PrevTopmostEntityWasNull      :1;
    bool        MouseInsideEntityLast         :1;
    bool        MouseMoved                    :1;
    bool        Activated                     :1;
public:
    void UpdateState(const InputEventsQueue::QueueEntry&);
};
}}
namespace Scaleform { namespace GFx {
void MouseState::UpdateState(const InputEventsQueue::QueueEntry& qe)
{
    Activated = true;
    PrevButtonsState = CurButtonsState;
    if (qe.GetMouseEntry().IsButtonsStateChanged())
    {
        if (qe.GetMouseEntry().IsAnyButtonReleased())
        {
            CurButtonsState &= (~(qe.GetMouseEntry().ButtonsState & MouseButton_AllMask));
        }
        else
        {
            unsigned bs = qe.GetMouseEntry().ButtonsState;
            CurButtonsState |= (bs & MouseButton_AllMask);
        }
    }
    if (qe.GetMouseEntry().IsMouseWheel())
        WheelDelta = qe.GetMouseEntry().WheelScrollDelta;
    else
        WheelDelta = 0;
    if (((int)qe.GetMouseEntry().GetPosition().x != (int)LastPosition.x ||
        (int)qe.GetMouseEntry().GetPosition().y != (int)LastPosition.y))
        MouseMoved = true;
    else
        MouseMoved = false;
    LastPosition  = qe.GetMouseEntry().GetPosition();
}
}}
}   // namespace ns_Scaleform_GFx_MouseState_UpdateState

// @f4 0x142b1b100  Scaleform/kernel/sf_hash.h:518
// A 3x3 rotation matrix stored as three padded rows.  src: modding community (NiMatrix3)
struct NiMatrix3 {
    float entry[3][4];
};

extern NiMatrix3 Scaleform_Render_Matrix3x4_float_Identity;

// Sets the global matrix to identity.
void init_Scaleform_Render_Matrix3x4_float_Identity_GFx_Input()
{
    memset(&Scaleform_Render_Matrix3x4_float_Identity, 0, sizeof(Scaleform_Render_Matrix3x4_float_Identity));
    Scaleform_Render_Matrix3x4_float_Identity.entry[0][0] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity.entry[1][1] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity.entry[2][2] = 1.0f;
}
