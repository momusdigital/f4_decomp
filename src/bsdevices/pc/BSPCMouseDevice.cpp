// Functions of bsdevices/pc/BSPCMouseDevice in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"
#include "types/BSInputEventQueue.h"

// @f4 0x141b2f370  bsdevices/pc/BSPCMouseDevice.cpp:21
namespace ns_BSPCMouseDevice_Initialize {
// src: PC_PDB_2019 0x141b2f370
class BSPCMouseDevice
{
public:
    virtual void Initialize();
    virtual void Poll();
    virtual void Shutdown();
    virtual void IsConnected();
    virtual void Unk_04();
    virtual void Reset();  // src: reasoned from the device initialization call
};

// src: PC_PDB_2019 0x141b2f370
void BSPCMouseDevice::Initialize()
{
    Reset();
}
}   // namespace ns_BSPCMouseDevice_Initialize

// @f4 0x141b2f380  bsdevices/pc/BSPCMouseDevice.cpp:33
namespace ns_BSPCMouseDevice_Poll {

extern "C" BSInputEventQueue* BSTSingletonSDMBase_pinstanceS_BSInputEventQueue;

class BSInputDevice {
public:
    virtual ~BSInputDevice();
    int m_deviceType;
    int m_deviceId;

protected:
    void CreateButtonEvent(int keyCode, float dt, bool down, bool prevDown);
    void CreateButtonEvent(int keyCode, float dt, float val, float prevVal);
};

class BSPCMouseDevice : public BSInputDevice {
public:
    unsigned char m_f10[0x60];
    unsigned char m_prevButtons;
    unsigned char m_curButtons;
    short m_wheel;
    int m_dx;
    int m_dy;
    int m_cursorX;
    int m_cursorY;

    virtual void Poll(float dt);
};

void BSPCMouseDevice::Poll(float afPollDelta) {
    if (m_dx != 0 || m_dy != 0) {
        BSTSingletonSDMBase_pinstanceS_BSInputEventQueue->AddMouseMoveEvent(m_deviceId, m_dx, m_dy);
    }
    unsigned int mask = 1;
    for (int i = 0; i < 5; ++i) {
        bool down = (m_prevButtons & mask) != 0;
        bool cur = (m_curButtons & mask) != 0;
        if (down || cur) {
            CreateButtonEvent(i, afPollDelta, down, cur);
        }
        mask = (mask << 1) | (mask >> 31);
    }
    if (m_wheel != 0) {
        CreateButtonEvent(m_wheel > 0 ? 0x800 : 0x900, afPollDelta, 0.0f, (float)m_wheel);
        CreateButtonEvent(m_wheel > 0 ? 0x800 : 0x900, afPollDelta, (float)m_wheel, 0.0f);
    }
    if (m_cursorX != -1 && m_cursorY != -1) {
        BSTSingletonSDMBase_pinstanceS_BSInputEventQueue->AddCursorMoveEvent(m_deviceId, m_cursorX, m_cursorY);
    }
    m_wheel = 0;
    m_dx = 0;
    m_dy = 0;
    m_cursorX = -1;
    m_cursorY = -1;
    m_prevButtons = m_curButtons;
}
}   // namespace ns_BSPCMouseDevice_Poll

// @f4 0x141b2f4d0  bsdevices/pc/BSPCMouseDevice.cpp:27
class BSPCMouseDevice;

void BSPCMouseDevice_Shutdown(BSPCMouseDevice*)
{
}

// @f4 0x141b2f4e0  bsdevices/pc/BSPCMouseDevice.cpp:102
struct Slot {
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
    void*    object; // 0x70
    uint32_t count;  // 0x78
    uint32_t id1;    // 0x7c
    uint32_t id2;    // 0x80

    void BSPCMouseDevice_ClearInputState();
};

void Slot::BSPCMouseDevice_ClearInputState()
{
    object = 0;
    id1 = 0xffffffff;
    id2 = 0xffffffff;
    memset(&count, 0, 4);
}

// @f4 0x141b2f500  bsdevices/pc/BSPCMouseDevice.cpp:63
struct Event
{
    char pad00[0x18];
    uint16_t type;      // 0x18
    char pad1a[2];
    uint16_t flags;     // 0x1c
    uint16_t value;     // 0x1e
    char pad20[4];
    int32_t dx;         // 0x24
    int32_t dy;         // 0x28
};

struct State
{
    char pad00[0x71];
    uint8_t bits;       // 0x71
    uint16_t current;   // 0x72
    int32_t x;          // 0x74
    int32_t y;          // 0x78

    void BSPCMouseDevice_ProcessWinPCRawInput(Event* e);
};

void State::BSPCMouseDevice_ProcessWinPCRawInput(Event* e)
{
    if (e->flags & 1)
        bits |= 1;
    if (e->flags & 2)
        bits &= ~1;
    if (e->flags & 4)
        bits |= 2;
    if (e->flags & 8)
        bits &= ~2;
    if (e->flags & 0x10)
        bits |= 4;
    if (e->flags & 0x20)
        bits &= ~4;
    if (e->flags & 0x40)
        bits |= 8;
    if (e->flags & 0x80)
        bits &= ~8;
    if (e->flags & 0x100)
        bits |= 0x10;
    if (e->flags & 0x200)
        bits &= ~0x10;
    if (e->flags == 0x400)
        current = e->value;
    if (e->type == 0)
    {
        x += e->dx;
        y += e->dy;
    }
}

// @f4 0x141b2f5a0  bsdevices/pc/BSPCMouseDevice.cpp:94
namespace ns_BSPCMouseDevice_ProcessWinPCStandardInput {
// src: reasoned; four 16-bit values passed by value (two are used)
struct Point16 {
    short x;
    short y;
    short z;
    short w;
};

// src: reasoned layout: two 32-bit coordinates at +0x7c
struct BSPCMouseDevice {
    char unk00[0x7c];
    int uiCurrCursorPosX;   // 7c
    int uiCurrCursorPosY;   // 80
    void ProcessWinPCStandardInput(void* unused, Point16 point);
};

// src: reasoned; widens and stores the two coordinates. Name unknown.
void BSPCMouseDevice::ProcessWinPCStandardInput(void* awParam, Point16 alParam)
{
    uiCurrCursorPosX = alParam.x;
    uiCurrCursorPosY = alParam.y;
}
}   // namespace ns_BSPCMouseDevice_ProcessWinPCStandardInput

// @f4 0x141b2f5c0  bsdevices/pc/BSPCMouseDevice.cpp:117
namespace ns_BSPCMouseDevice_PerFrameReset {
struct BSPCMouseDevice;

#pragma pack(push, 1)
struct BSPCMouseDevice
{
	char pad00[0x70];
	unsigned char byPrevButtonFlags;
	unsigned char byCurrButtonFlags;
	unsigned short sWheelDelta;
	unsigned __int64 u74;
	unsigned __int64 u7c;
    void PerFrameReset();
};
#pragma pack(pop)

void BSPCMouseDevice::PerFrameReset()
{
	u7c = 0xffffffffffffffff;
	sWheelDelta = 0;
	u74 = 0;
	unsigned char u712 = byCurrButtonFlags;
	byPrevButtonFlags = (unsigned char)u712;
}
}   // namespace ns_BSPCMouseDevice_PerFrameReset
