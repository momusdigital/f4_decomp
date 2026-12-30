// Functions of Scaleform/gfx/GFx_Event in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <string.h>
#include <stdint.h>
#include <emmintrin.h>
#include <xmmintrin.h>

// @f4 0x1421acf90  Scaleform/gfx/GFx_Event.cpp:25
namespace ns_Scaleform_GFx_KeyboardState_KeyQueue_ctor {
// src: PC_PDB_2019 0x1421acf90
namespace Scaleform { namespace GFx {

class KeyboardState
{
public:
    class KeyQueue
    {
    public:
        struct KeyRecord
        {
            unsigned int  KeyCode;
            unsigned int  CharCode;
            unsigned int  Modifiers;
            unsigned char Flags;
            bool          Down;
            unsigned short Sequence;
        };

        enum { QueueSize = 100 };

        KeyRecord    Buffer[QueueSize];
        unsigned int PutIdx;
        unsigned int GetIdx;
        unsigned int Count;

        KeyQueue();
    };
};

KeyboardState::KeyQueue::KeyQueue()
{
    KeyRecord *p = Buffer;
    for (int i = QueueSize - 1; i >= 0; i--)
        (p++)->Down = false;

    PutIdx = GetIdx = 0;
    Count = 0;

    memset(Buffer, 0, sizeof(Buffer));
}

}}
}   // namespace ns_Scaleform_GFx_KeyboardState_KeyQueue_ctor

// @f4 0x1421acff0  Scaleform/gfx/GFx_Event.cpp:70
namespace ns_Scaleform_GFx_KeyboardState_ctor {
extern void* Scaleform_GFx_KeyboardState_vftable;

namespace Scaleform {

class RefCountImplCore {
public:
	RefCountImplCore() : RefCount(1) {}
	virtual ~RefCountImplCore();
	volatile int RefCount;
};

class __declspec(novtable) RefCountImpl : public RefCountImplCore {
public:
	RefCountImpl() { *reinterpret_cast<void**>(this) = &Scaleform_GFx_KeyboardState_vftable; }
};

template <class C, int Stat>
class __declspec(novtable) RefCountBase : public RefCountImpl {
public:
	RefCountBase() {}
};

namespace GFx {

class KeyModifiers {
public:
	unsigned char States;
	KeyModifiers() : States(0) {}
};

class __declspec(novtable) KeyboardState : public RefCountBase<KeyboardState, 2> {
public:
	class IListener;
	struct KeyRecord {
		unsigned int wcharCode;
		unsigned int code;
		unsigned int event;
		unsigned char ascii;
		KeyModifiers specialKeysState;
		unsigned char keyboardIndex;
	};
	class KeyQueue {
	public:
		enum { KeyQueueSize = 100 };
		KeyRecord Buffer[KeyQueueSize];
		unsigned PutIdx;
		unsigned GetIdx;
		unsigned Count;
		KeyQueue() { ResetState(); }
		void ResetState() { PutIdx = 0; GetIdx = 0; Count = 0; memset(Buffer, 0, sizeof(Buffer)); }
	};

	KeyboardState();
	void ResetState() { memset(Keymap, 0, sizeof(Keymap)); memset(Toggled, 0, sizeof(Toggled)); }

	IListener* pListener;
	KeyQueue KeyQueue;
	unsigned char KeyboardIndex;
	unsigned char Keymap[29];
	bool Toggled[3];
};

// src: PC_PDB_2019 0x1421acff0
KeyboardState::KeyboardState()
{
	pListener = 0;
	KeyboardIndex = 0;
	ResetState();
}

}
}
}   // namespace ns_Scaleform_GFx_KeyboardState_ctor

// @f4 0x1421ad0a0
namespace ns_Scaleform_RefCountBase_scalar_deleting_dtor_KeyboardState {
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

void* Scaleform_RefCountBase_scalar_deleting_dtor_KeyboardState(void* apArg1, int apArg2)
{
    Scaleform_RefCountImplCore_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->Free(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_RefCountBase_scalar_deleting_dtor_KeyboardState

// @f4 0x1421ad0e0
namespace ns_Scaleform_GFx_KeyboardState_scalar_deleting_dtor {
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

void* Scaleform_GFx_KeyboardState_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_RefCountImplCore_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->Free(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_KeyboardState_scalar_deleting_dtor

// @f4 0x1421ad130  Scaleform/gfx/GFx_Event.cpp:52
// src: PC_PDB_2019 0x1421ad130

struct Entry
{
    unsigned int ui0;       // +0
    unsigned short us4;     // +4
    char cPad0[2];
    unsigned int ui8;       // +8
    unsigned char ucC;      // +0xC
    unsigned char ucD;      // +0xD
    char cPad1[2];
};

class Reader
{
public:
    Entry m_aEntries[0x64];    // 0x0
    char cPad0[4];             // 0x640
    unsigned int uiIndex;      // 0x644
    unsigned int uiCount;      // 0x648

    bool ReadEntry(unsigned short* pusVal4, unsigned char* pucValC, unsigned int* puiVal0,
                   unsigned int* puiVal8, unsigned char* pucValD);
};

bool Reader::ReadEntry(unsigned short* pusVal4, unsigned char* pucValC, unsigned int* puiVal0,
                       unsigned int* puiVal8, unsigned char* pucValD)
{
    if (this->uiCount > 0)
    {
    *pusVal4 = this->m_aEntries[this->uiIndex].us4;
    *pucValC = this->m_aEntries[this->uiIndex].ucC;
    *puiVal0 = this->m_aEntries[this->uiIndex].ui0;
    *puiVal8 = this->m_aEntries[this->uiIndex].ui8;

    if (pucValD)
        *pucValD = this->m_aEntries[this->uiIndex].ucD;

    this->uiIndex++;
    this->uiIndex = (this->uiIndex >= 0x64) ? 0 : this->uiIndex;
    this->uiCount--;

    return true;
    }

    return false;
}

// @f4 0x1421ad1d0  Scaleform/gfx/GFx_Event.cpp:119
namespace ns_Scaleform_GFx_KeyboardState_GetKeyModifiers {
namespace Scaleform {

class KeyModifiers
{
public:
    enum
    {
        Key_ShiftPressed = 0x01,
        Key_CtrlPressed = 0x02,
        Key_AltPressed = 0x04,
        Key_CapsToggled = 0x08,
        Key_NumToggled = 0x10,
        Key_ScrollToggled = 0x20
    };

    unsigned char States;

    KeyModifiers() : States(0) {}

    void SetShiftPressed(bool v = true) { if (v) States |= Key_ShiftPressed; else States &= ~Key_ShiftPressed; }
    void SetCtrlPressed(bool v = true) { if (v) States |= Key_CtrlPressed; else States &= ~Key_CtrlPressed; }
    void SetAltPressed(bool v = true) { if (v) States |= Key_AltPressed; else States &= ~Key_AltPressed; }
    void SetCapsToggled(bool v = true) { if (v) States |= Key_CapsToggled; else States &= ~Key_CapsToggled; }
    void SetNumToggled(bool v = true) { if (v) States |= Key_NumToggled; else States &= ~Key_NumToggled; }
    void SetScrollToggled(bool v = true) { if (v) States |= Key_ScrollToggled; else States &= ~Key_ScrollToggled; }
};

namespace GFx {

class KeyboardState
{
public:
    unsigned char Pad[0x664];
    unsigned char KeyboardIndex;
    unsigned char Keymap[29];
    bool Toggled[3];

    bool IsKeyDown(unsigned code) const
    {
        return (Keymap[code >> 3] & (1 << (code & 7))) != 0;
    }

    KeyModifiers GetKeyModifiers() const;
};

// src: PC_PDB_2019 0x1421ad1d0
KeyModifiers KeyboardState::GetKeyModifiers() const
{
    KeyModifiers mods;
    mods.SetAltPressed(IsKeyDown(18));
    mods.SetCtrlPressed(IsKeyDown(17));
    mods.SetShiftPressed(IsKeyDown(16));
    mods.SetNumToggled(Toggled[0]);
    mods.SetCapsToggled(Toggled[1]);
    mods.SetScrollToggled(Toggled[2]);
    return mods;
}

}
}
}   // namespace ns_Scaleform_GFx_KeyboardState_GetKeyModifiers

// @f4 0x1421ad240  Scaleform/gfx/GFx_Event.cpp:185
namespace ns_Scaleform_GFx_KeyboardState_GetQueueEntry {
struct KeyboardState;

struct KeyboardState
{
    uint8_t pad0[0x18];
    unsigned char m18; // +0x18
    void GetQueueEntry();
};

void Scaleform_GFx_KeyboardState_KeyQueue_Get(void*);

void KeyboardState::GetQueueEntry()
{
    Scaleform_GFx_KeyboardState_KeyQueue_Get(&m18);
}
}   // namespace ns_Scaleform_GFx_KeyboardState_GetQueueEntry

// @f4 0x1421ad250  Scaleform/gfx/GFx_Event.cpp:85
namespace ns_Scaleform_GFx_KeyboardState_IsKeyDown {
namespace Scaleform { namespace GFx {
class KeyboardState {
public:
    enum { KeysCount = 229 };
    bool IsKeyDown(int code) const;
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
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1a0;
    uint64_t unk1a8;
    uint64_t unk1b0;
    uint64_t unk1b8;
    uint64_t unk1c0;
    uint64_t unk1c8;
    uint64_t unk1d0;
    uint64_t unk1d8;
    uint64_t unk1e0;
    uint64_t unk1e8;
    uint64_t unk1f0;
    uint64_t unk1f8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2a0;
    uint64_t unk2a8;
    uint64_t unk2b0;
    uint64_t unk2b8;
    uint64_t unk2c0;
    uint64_t unk2c8;
    uint64_t unk2d0;
    uint64_t unk2d8;
    uint64_t unk2e0;
    uint64_t unk2e8;
    uint64_t unk2f0;
    uint64_t unk2f8;
    uint64_t unk300;
    uint64_t unk308;
    uint64_t unk310;
    uint64_t unk318;
    uint64_t unk320;
    uint64_t unk328;
    uint64_t unk330;
    uint64_t unk338;
    uint64_t unk340;
    uint64_t unk348;
    uint64_t unk350;
    uint64_t unk358;
    uint64_t unk360;
    uint64_t unk368;
    uint64_t unk370;
    uint64_t unk378;
    uint64_t unk380;
    uint64_t unk388;
    uint64_t unk390;
    uint64_t unk398;
    uint64_t unk3a0;
    uint64_t unk3a8;
    uint64_t unk3b0;
    uint64_t unk3b8;
    uint64_t unk3c0;
    uint64_t unk3c8;
    uint64_t unk3d0;
    uint64_t unk3d8;
    uint64_t unk3e0;
    uint64_t unk3e8;
    uint64_t unk3f0;
    uint64_t unk3f8;
    uint64_t unk400;
    uint64_t unk408;
    uint64_t unk410;
    uint64_t unk418;
    uint64_t unk420;
    uint64_t unk428;
    uint64_t unk430;
    uint64_t unk438;
    uint64_t unk440;
    uint64_t unk448;
    uint64_t unk450;
    uint64_t unk458;
    uint64_t unk460;
    uint64_t unk468;
    uint64_t unk470;
    uint64_t unk478;
    uint64_t unk480;
    uint64_t unk488;
    uint64_t unk490;
    uint64_t unk498;
    uint64_t unk4a0;
    uint64_t unk4a8;
    uint64_t unk4b0;
    uint64_t unk4b8;
    uint64_t unk4c0;
    uint64_t unk4c8;
    uint64_t unk4d0;
    uint64_t unk4d8;
    uint64_t unk4e0;
    uint64_t unk4e8;
    uint64_t unk4f0;
    uint64_t unk4f8;
    uint64_t unk500;
    uint64_t unk508;
    uint64_t unk510;
    uint64_t unk518;
    uint64_t unk520;
    uint64_t unk528;
    uint64_t unk530;
    uint64_t unk538;
    uint64_t unk540;
    uint64_t unk548;
    uint64_t unk550;
    uint64_t unk558;
    uint64_t unk560;
    uint64_t unk568;
    uint64_t unk570;
    uint64_t unk578;
    uint64_t unk580;
    uint64_t unk588;
    uint64_t unk590;
    uint64_t unk598;
    uint64_t unk5a0;
    uint64_t unk5a8;
    uint64_t unk5b0;
    uint64_t unk5b8;
    uint64_t unk5c0;
    uint64_t unk5c8;
    uint64_t unk5d0;
    uint64_t unk5d8;
    uint64_t unk5e0;
    uint64_t unk5e8;
    uint64_t unk5f0;
    uint64_t unk5f8;
    uint64_t unk600;
    uint64_t unk608;
    uint64_t unk610;
    uint64_t unk618;
    uint64_t unk620;
    uint64_t unk628;
    uint64_t unk630;
    uint64_t unk638;
    uint64_t unk640;
    uint64_t unk648;
    uint64_t unk650;
    uint64_t unk658;
    uint32_t unk660;
    uint8_t unk664;
    uint8_t Keymap[(KeysCount + 7) / 8];   // 665
};
}}

// src: PC_PDB_2019 0x1421ad250
bool Scaleform::GFx::KeyboardState::IsKeyDown(int code) const {
    if (code < 0 || code >= KeysCount)
        return false;
    int byteIndex = code >> 3;
    int bitIndex = code - (byteIndex << 3);
    uint8_t mask = static_cast<uint8_t>(1 << bitIndex);
    return (Keymap[byteIndex] & mask) ? true : false;
}
}   // namespace ns_Scaleform_GFx_KeyboardState_IsKeyDown

// @f4 0x1421ad290  Scaleform/gfx/GFx_Event.cpp:105
struct SettingsObject
{
    uint8_t unk000[0x682];
    uint8_t field682;
    uint8_t field683;
    uint8_t field684;
};

uint8_t Scaleform_GFx_KeyboardState_IsKeyToggled(SettingsObject* object, int id)
{
    switch (id)
    {
    case 0x14:
        return object->field683;
    case 0x90:
        return object->field682;
    case 0x91:
        return object->field684;
    default:
        return 0;
    }
}

// @f4 0x1421ad2c0  Scaleform/gfx/GFx_Event.cpp:191
namespace ns_Scaleform_GFx_KeyboardState_NotifyListeners {
namespace Scaleform
{
    class RefCountImplCore
    {
    public:
        virtual ~RefCountImplCore();

        volatile int RefCount;
    };

    namespace GFx
    {
        class InteractiveObject;

        class EventId
        {
        public:
            enum IdCode
            {
                Event_KeyDown = 0x40,
                Event_KeyUp = 0x80
            };

            uint32_t Id;
            uint32_t WcharCode;
            uint32_t KeyCode;
            uint32_t TouchID;
            uint8_t  RollOverCnt;
            char     KeyboardIndex;
            uint8_t  KeysState;
            char     MouseWheelDelta;
        };

        class KeyboardState : public RefCountImplCore
        {
        public:
            class IListener
            {
            public:
                virtual ~IListener() {}
                virtual void OnKeyDown(InteractiveObject* pmovie, const EventId& evt, int keyMask) = 0;
                virtual void OnKeyUp(InteractiveObject* pmovie, const EventId& evt, int keyMask) = 0;
            };

            void NotifyListeners(InteractiveObject* pmovie, const EventId& evt, int keyMask) const;

            IListener* pListener;
        };

        // src: PC_PDB_2019 0x1421ad2c0
        void KeyboardState::NotifyListeners(InteractiveObject* pmovie, const EventId& evt, int keyMask) const
        {
            if (pListener)
            {
                if (evt.Id == EventId::Event_KeyDown)
                    pListener->OnKeyDown(pmovie, evt, keyMask);
                else if (evt.Id == EventId::Event_KeyUp)
                    pListener->OnKeyUp(pmovie, evt, keyMask);
            }
        }
    }
}
}   // namespace ns_Scaleform_GFx_KeyboardState_NotifyListeners

// @f4 0x1421ad2f0  Scaleform/gfx/GFx_Event.cpp:38
namespace ns_Scaleform_GFx_KeyboardState_KeyQueue_Put {
struct KeyQueue;

struct KeyQueue
{
    uint8_t pad0[0x640];
    unsigned int m640; // +0x640
    uint8_t pad644[0x4];
    unsigned int m648; // +0x648
    void Put(short apArg2, unsigned char apArg3, unsigned long apArg4, int apArg5, unsigned char apArg6);
};


void KeyQueue::Put(short code, unsigned char ascii, unsigned long wcharCode, int event, unsigned char specialKeysState)
{
    if (m648 < 0x64)
    {
        (*(unsigned short*)((uint8_t*)this + (((unsigned __int64)(unsigned int)m640) + ((unsigned __int64)(unsigned int)m640)) * 8 + 0x4)) = code;
        (*(unsigned char*)((uint8_t*)this + (((unsigned __int64)(unsigned int)m640) + ((unsigned __int64)(unsigned int)m640)) * 8 + 0xc)) = ascii;
        (*(int*)((uint8_t*)this + (((unsigned __int64)(unsigned int)m640) + ((unsigned __int64)(unsigned int)m640)) * 8)) = wcharCode;
        (*(int*)((uint8_t*)this + (((unsigned __int64)(unsigned int)m640) + ((unsigned __int64)(unsigned int)m640)) * 8 + 0x8)) = event;
        (*(unsigned char*)((uint8_t*)this + (((unsigned __int64)(unsigned int)m640) + ((unsigned __int64)(unsigned int)m640)) * 8 + 0xd)) = specialKeysState;
        ++m640;
        int value2 = (m640 >= 0x64 ? 0 : m640);
        ++m648;
        m640 = value2;
    }
}
}   // namespace ns_Scaleform_GFx_KeyboardState_KeyQueue_Put

// @f4 0x1421ad380  Scaleform/gfx/GFx_Event.cpp:30
namespace ns_Scaleform_GFx_KeyboardState_KeyQueue_ResetState {
struct KeyQueue;

struct KeyQueue
{
    uint8_t pad0[0x640];
    void* m640; // +0x640
    int m648; // +0x648
    void ResetState();
};

void memset_2(KeyQueue*, int, int);

void KeyQueue::ResetState()
{
    m640 = 0;
    m648 = 0;
    memset_2(this, 0, 0x640);
}
}   // namespace ns_Scaleform_GFx_KeyboardState_KeyQueue_ResetState

// @f4 0x1421ad3a0  Scaleform/gfx/GFx_Event.cpp:78
namespace ns_Scaleform_GFx_KeyboardState_ResetState {
namespace Scaleform
{

// Intrusive reference-counted base: vfptr at 0x00, the count at 0x08.
class RefCountBase
{
public:
    virtual ~RefCountBase();

    unsigned int RefCount;      // 08
};

struct KeyModifiers
{
    unsigned char States;
};

namespace GFx
{

class EventId;
class InteractiveObject;

class KeyboardState : public RefCountBase
{
public:
    class IListener
    {
    public:
        virtual ~IListener();

        virtual void OnKeyDown(InteractiveObject* movie, const EventId& eventId, int keyMask) = 0;
        virtual void OnKeyUp(InteractiveObject* movie, const EventId& eventId, int keyMask) = 0;
        virtual void Update(const EventId& eventId) = 0;
    };

    // Ring buffer of the key strokes that the movie has not consumed yet.
    struct KeyQueue
    {
        enum { KeyQueueSize = 100 };

        struct KeyRecord
        {
            unsigned int wcharCode;     // 00
            short code;                 // 04
            int event;                  // 08  Event::EventType
            unsigned char ascii;        // 0c
            KeyModifiers keyMods;       // 0d
        };

        void ResetState()
        {
            PutIdx = 0;
            GetIdx = 0;
            Count = 0;
            memset(Buffer, 0, sizeof(Buffer));
        }

        KeyRecord Buffer[KeyQueueSize];     // 000
        unsigned int PutIdx;                // 640
        unsigned int GetIdx;                // 644
        unsigned int Count;                 // 648
    };

    void ResetState();

    IListener* pListener;           // 10
    KeyQueue KeyQueue;              // 18
    unsigned char KeyboardIndex;    // 664
    unsigned char Keymap[29];       // 665, one bit per key code
    bool Toggled[3];                // 682
};

// src: PC_PDB_2019 0x1421ad3a0
void KeyboardState::ResetState()
{
    KeyQueue.ResetState();
    memset(Keymap, 0, sizeof(Keymap));
    memset(Toggled, 0, sizeof(Toggled));
}

}
}
}   // namespace ns_Scaleform_GFx_KeyboardState_ResetState

// @f4 0x1421ad4b0  Scaleform/gfx/GFx_Event.cpp:147
namespace ns_Scaleform_GFx_KeyboardState_SetKeyDown {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace Scaleform
{
class KeyModifiers
{
public:
    uint8_t unknown000;
};
}

namespace Scaleform { namespace GFx { namespace Event {
enum EventType
{
    EventType_KeyDown = 5
};
}}}

namespace Scaleform { namespace GFx {

class KeyboardState
{
public:
    class KeyQueue
    {
    public:
        void Put(short, unsigned char, unsigned long, Scaleform::GFx::Event::EventType, Scaleform::KeyModifiers);

    private:
        uint8_t unknown000[0x10];
    };

    void SetKeyDown(int, unsigned char, Scaleform::KeyModifiers, bool);

private:
    uint8_t unknown000[0x18];
    KeyQueue queue;
    uint8_t unknown028[0x63d];
    uint8_t keyDown[0xe5];
};

}}

void Scaleform::GFx::KeyboardState::SetKeyDown(int code, unsigned char ascii, Scaleform::KeyModifiers mods, bool putInQueue)
{
    if ((unsigned int)code > 0xe4)
        return;
    int byteIndex = code >> 3;
    keyDown[byteIndex] |= (uint8_t)(1 << (code - (byteIndex << 3)));
    if (putInQueue)
        queue.Put((short)code, ascii, 0, Scaleform::GFx::Event::EventType_KeyDown, mods);
}
}   // namespace ns_Scaleform_GFx_KeyboardState_SetKeyDown

// @f4 0x1421ad510  Scaleform/gfx/GFx_Event.cpp:131
namespace ns_Scaleform_GFx_KeyboardState_SetKeyToggled {
struct KeyboardState
{
    uint8_t unk000[0x682];
    uint8_t field682;
    uint8_t field683;
    uint8_t field684;
    void SetKeyToggled(int type, bool value);
};

void KeyboardState::SetKeyToggled(int code, bool toggle)
{
    switch (code)
    {
    case 0x14:
        field683 = toggle;
        break;
    case 0x90:
        field682 = toggle;
        break;
    case 0x91:
        field684 = toggle;
        break;
    }
}
}   // namespace ns_Scaleform_GFx_KeyboardState_SetKeyToggled

// @f4 0x1421ad540  Scaleform/gfx/GFx_Event.cpp:163
namespace ns_Scaleform_GFx_KeyboardState_SetKeyUp {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace Scaleform
{
    class KeyModifiers
    {
    public:
        uint8_t unknown000;
    };

    namespace GFx
    {
        namespace Event
        {
            enum EventType
            {
                EventType_KeyUp = 6
            };
        }

        class KeyboardState
        {
        public:
            class KeyQueue
            {
            public:
                void Put(short key, unsigned char charCode, unsigned long nativeKeyCode, Event::EventType type, KeyModifiers modifiers);
            };

            void SetKeyUp(int key, unsigned char charCode, KeyModifiers modifiers, bool queueEvent);

            uint8_t unknown000[0x18];
            KeyQueue keyStateDown;
            uint8_t unknown019[0x64C];
            uint8_t keyDown[0x20];
        };
    }
}

void Scaleform::GFx::KeyboardState::SetKeyUp(int code, unsigned char ascii, Scaleform::KeyModifiers mods, bool putInQueue)
{
    if ((unsigned int)code <= 0xe4)
    {
        int byteIndex = code >> 3;
        unsigned char bitMask = (unsigned char)~(1 << (code - byteIndex * 8));
        keyDown[byteIndex] &= bitMask;
        if (putInQueue)
            keyStateDown.Put((short)code, ascii, 0, Event::EventType_KeyUp, mods);
    }
}
}   // namespace ns_Scaleform_GFx_KeyboardState_SetKeyUp

// @f4 0x1421ad5a0  Scaleform/gfx/GFx_Event.cpp:220
struct Obj
{
    char pad[16];
    __int64 f;
    void Scaleform_GFx_KeyboardState_SetListener(__int64 v);
};

void Obj::Scaleform_GFx_KeyboardState_SetListener(__int64 v)
{
    f = v;
}

// @f4 0x1421ad5b0  Scaleform/kernel/sf_keycodes.h:210
struct FlagsByte
{
    uint8_t flags;
};

void Scaleform_KeyModifiers_SetNumToggled(FlagsByte* obj, uint8_t set)
{
    if (set)
        obj->flags |= 0x10;
    else
        obj->flags &= 0xef;
}

// @f4 0x1421ad5c0  Scaleform/kernel/sf_keycodes.h:211
namespace ns_Scaleform_KeyModifiers_SetScrollToggled {
// src: PC_PDB_2019 0x1421ad5c0

namespace Scaleform
{
    // The keyboard modifier state: one byte of toggled and held keys.
    class KeyModifiers
    {
    public:
        void SetScrollToggled(bool v);

        unsigned char States;
    };

    // src: PC_PDB_2019 0x1421ad5c0
    void KeyModifiers::SetScrollToggled(bool v)
    {
        if (v)
            States |= 0x20;
        else
            States &= (unsigned char)~0x20;
    }
}
}   // namespace ns_Scaleform_KeyModifiers_SetScrollToggled

// @f4 0x1421ad5d0  Scaleform/kernel/sf_keycodes.h:206
struct FlagByte
{
    uint8_t flags;
};

void Scaleform_KeyModifiers_SetShiftPressed(FlagByte* object, bool set)
{
    if (set)
        object->flags |= 1;
    else
        object->flags &= 0xfe;
}

// @f4 0x1421ad5e0  Scaleform/gfx/GFx_Event.cpp:204
namespace ns_Scaleform_GFx_KeyboardState_UpdateListeners {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace Scaleform { namespace GFx {

class EventId
{
};

class ListenerNode
{
public:
    virtual void unknown000() = 0;
    virtual void unknown008() = 0;
    virtual void unknown010() = 0;
    virtual void unknown018() = 0;
};

class KeyboardState
{
public:
    void UpdateListeners(const EventId& event);
    uint8_t unknown000[0x10];
    ListenerNode* listener;
};

void KeyboardState::UpdateListeners(const EventId& evt)
{
    ListenerNode* node = listener;
    if (node != NULL)
        node->unknown018();
}

} }
}   // namespace ns_Scaleform_GFx_KeyboardState_UpdateListeners

// @f4 0x142b19a70  Scaleform/kernel/sf_hash.h:518
// A 3x3 rotation matrix stored as three padded rows.  src: modding community (NiMatrix3)
struct NiMatrix3 {
    float entry[3][4];
};

extern NiMatrix3 Scaleform_Render_Matrix3x4_float_Identity;

// Sets the global matrix to identity.
void init_Scaleform_Render_Matrix3x4_float_Identity_GFx_Event()
{
    memset(&Scaleform_Render_Matrix3x4_float_Identity, 0, sizeof(Scaleform_Render_Matrix3x4_float_Identity));
    Scaleform_Render_Matrix3x4_float_Identity.entry[0][0] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity.entry[1][1] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity.entry[2][2] = 1.0f;
}
