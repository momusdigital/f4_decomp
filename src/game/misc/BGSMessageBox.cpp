// Functions of game/misc/BGSMessageBox in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <emmintrin.h>
#include <xmmintrin.h>
#include "BSTArray.h"
#include <string.h>
#include "BSScrapArray.h"
#include "MemoryManager.h"
#include <new>
#include "BSUntypedPointerHandle_21_5.h"
#include "BSPointerHandle.h"
#include "TESObjectREFR.h"
#include <stdlib.h>

// @f4 0x140caad50
namespace ns_BSTEventSink_BSCoreMessage_Event_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

namespace BSCoreMessage {
    struct Event;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UEvent@BSCoreMessage@@@@)
template <>
class BSTEventSink<BSCoreMessage::Event> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<BSCoreMessage::Event>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<BSCoreMessage::Event>* object, unsigned int flags)
{
    object->BSTEventSink<BSCoreMessage::Event>::~BSTEventSink();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTEventSink_BSCoreMessage_Event_scalar_deleting_dtor

// @f4 0x140caada0
namespace ns_BGSGameWarningsHandler_GameWarningsSink_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

namespace BSCoreMessage {
    struct Event;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UEvent@BSCoreMessage@@@@)
template <>
class BSTEventSink<BSCoreMessage::Event> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (.?AVGameWarningsSink@BGSGameWarningsHandler@@)
namespace BGSGameWarningsHandler {
    class GameWarningsSink : public BSTEventSink<BSCoreMessage::Event> {
    public:
        virtual ~GameWarningsSink() {}
    };
}

// src: RTTI (slot 0 of BGSGameWarningsHandler::GameWarningsSink's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BGSGameWarningsHandler::GameWarningsSink* object, unsigned int flags)
{
    object->BGSGameWarningsHandler::GameWarningsSink::~GameWarningsSink();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BGSGameWarningsHandler_GameWarningsSink_scalar_deleting_dtor

// @f4 0x140caae00  game/misc/BGSMessageBox.cpp:137
void BGSMessageBox_ctor(uint32_t, char*, const char*);
extern uint8_t bBlockMessageBoxes_uValue_str;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t BGSGameWarningsHandler_GameWarningsSink_ProcessEvent(char* self, char* arEvent)
{
    uint8_t value1 = bBlockMessageBoxes_uValue_str;
    if (value1 == 0) {
        uint32_t value2 = *reinterpret_cast<uint32_t*>(arEvent);
        if (value2 != 0) {
            if (value2 == 8) {
                char* value3 = *reinterpret_cast<char**>((arEvent + 0x8));
                BGSMessageBox_ctor(4, value3, "ERROR");
            }
            return 0;
        }
        char* value6 = *reinterpret_cast<char**>((arEvent + 0x8));
        BGSMessageBox_ctor(4, value6, "ASSERT");
    }
    return 0;
}

// @f4 0x142a9b040  Scaleform/src/kernel/sf_array.h:61
extern float Scaleform_Render_Matrix3x4_float_Identity[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            Scaleform_Render_Matrix3x4_float_Identity[row][col] = 0.0f;
    Scaleform_Render_Matrix3x4_float_Identity[0][0] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity[1][1] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity[2][2] = 1.0f;
}

// @f4 0x142a9b090  game/misc/BGSMessageBox.cpp:161
void atexit_BGSGameWarningsHandler_GWSInstance();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object BGSGameWarningsHandler_GWSInstance is statically initialised with the BGSGameWarningsHandler::GameWarningsSink vtable)
// Registers the exit-time destructor of that BGSGameWarningsHandler::GameWarningsSink object.
int RegisterExitDestructor_BGSGameWarningsHandler_GameWarningsSink()
{
    return atexit_atonexit(atexit_BGSGameWarningsHandler_GWSInstance);
}

// @f4 0x142bd7540
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char BSTEventSink_BSCoreMessage_Event_vftable;
extern void* BGSGameWarningsHandler_GWSInstance;

void atexit_BGSGameWarningsHandler_GWSInstance()
{
    BGSGameWarningsHandler_GWSInstance = &BSTEventSink_BSCoreMessage_Event_vftable;
}
