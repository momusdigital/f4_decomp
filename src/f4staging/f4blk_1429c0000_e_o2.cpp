// src/f4staging/f4blk_1429c0000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include <stdlib.h>

// @f4 0x1429ce000
namespace f4m_1429ce000 {
extern "C" float DAT_1459d6ff8;
extern "C" float DAT_1459d74e0;
extern "C" float DAT_1459d74e4;
extern "C" float DAT_1459d74e8;

// src: reasoned name - copies the source float into the three component globals.
void FUN_1429ce000()
{
    float v = DAT_1459d6ff8;
    DAT_1459d74e0 = v;
    DAT_1459d74e4 = v;
    DAT_1459d74e8 = v;
}
}   // namespace f4m_1429ce000

// @f4 0x1429ce030
namespace f4m_1429ce030 {
extern "C" float DAT_1436ea150;
extern "C" float DAT_1459d74d0;
extern "C" float DAT_1459d74d4;
extern "C" float DAT_1459d74d8;

// src: reasoned name - copies the source float into the three component globals.
void FUN_1429ce030()
{
    float v = DAT_1436ea150;
    DAT_1459d74d0 = v;
    DAT_1459d74d4 = v;
    DAT_1459d74d8 = v;
}
}   // namespace f4m_1429ce030

// @f4 0x1429ce060
namespace f4m_1429ce060 {
extern unsigned char DAT_1438cd038[];
void FUN_142b6a340();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_1429ce060() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142b6a340);
}
}   // namespace f4m_1429ce060

// @f4 0x1429ce090
namespace f4m_1429ce090 {
extern unsigned char DAT_1438cd028[];
void FUN_141b10910(void*);

void FUN_1429ce090()
{
    FUN_141b10910(DAT_1438cd028);
}
}   // namespace f4m_1429ce090

// @f4 0x1429ce0a0
namespace f4m_1429ce0a0 {
void FUN_142b6a3a0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_1429ce0a0()
{
    FUN_142936bcc(FUN_142b6a3a0);
}
}   // namespace f4m_1429ce0a0

// @f4 0x1429ce0b0
namespace f4m_1429ce0b0 {
void FUN_142b6a3b0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_1429ce0b0()
{
    FUN_142936bcc(FUN_142b6a3b0);
}
}   // namespace f4m_1429ce0b0

// @f4 0x1429ce0c0
namespace f4m_1429ce0c0 {
void FUN_142b6a3c0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_1429ce0c0()
{
    FUN_142936bcc(FUN_142b6a3c0);
}
}   // namespace f4m_1429ce0c0

// @f4 0x1429ce0d0
namespace f4m_1429ce0d0 {
void FUN_142b6a3d0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_1429ce0d0()
{
    FUN_142936bcc(FUN_142b6a3d0);
}
}   // namespace f4m_1429ce0d0

// @f4 0x1429ce0e0
namespace f4m_1429ce0e0 {
void FUN_142b6a3e0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_1429ce0e0()
{
    FUN_142936bcc(FUN_142b6a3e0);
}
}   // namespace f4m_1429ce0e0

// @f4 0x1429ce0f0
namespace f4m_1429ce0f0 {
void FUN_142b6a3f0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_1429ce0f0()
{
    FUN_142936bcc(FUN_142b6a3f0);
}
}   // namespace f4m_1429ce0f0

// @f4 0x1429ce100
namespace f4m_1429ce100 {
extern unsigned char DAT_1459d75d0[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_1429ce100()
{
	FUN_1414a5bf0(DAT_1459d75d0, 0);
}
}   // namespace f4m_1429ce100

// @f4 0x1429ce170
namespace f4m_1429ce170 {
extern float DAT_1436eabdc;
extern float DAT_1459d75d8;

float FUN_1429ce170()
{
    DAT_1459d75d8 = 1.0f / DAT_1436eabdc;
    return 1.0f / DAT_1436eabdc;
}
}   // namespace f4m_1429ce170

// @f4 0x1429ce190
namespace f4m_1429ce190 {
extern "C" float DAT_1459d75d8;
extern "C" float DAT_1459d75f0;
extern "C" float DAT_1459d75f4;
extern "C" float DAT_1459d75f8;

// src: reasoned name - copies the source float into the three component globals.
void FUN_1429ce190()
{
    float v = DAT_1459d75d8;
    DAT_1459d75f0 = v;
    DAT_1459d75f4 = v;
    DAT_1459d75f8 = v;
}
}   // namespace f4m_1429ce190

// @f4 0x1429ce1c0
namespace f4m_1429ce1c0 {
extern "C" float DAT_1436eabdc;
extern "C" float DAT_1459d75e0;
extern "C" float DAT_1459d75e4;
extern "C" float DAT_1459d75e8;

// src: reasoned name - copies the source float into the three component globals.
void FUN_1429ce1c0()
{
    float v = DAT_1436eabdc;
    DAT_1459d75e0 = v;
    DAT_1459d75e4 = v;
    DAT_1459d75e8 = v;
}
}   // namespace f4m_1429ce1c0

// @f4 0x1429ce1f0
namespace f4m_1429ce1f0 {
extern unsigned char DAT_1438cd038[];
void FUN_142b6a440();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_1429ce1f0() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142b6a440);
}
}   // namespace f4m_1429ce1f0

// @f4 0x1429ce220
namespace f4m_1429ce220 {
extern unsigned char DAT_1438cd028[];
void FUN_141b10910(void*);

void FUN_1429ce220()
{
    FUN_141b10910(DAT_1438cd028);
}
}   // namespace f4m_1429ce220

// @f4 0x1429ce230
namespace f4m_1429ce230 {
void FUN_142b6a4a0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_1429ce230()
{
    FUN_142936bcc(FUN_142b6a4a0);
}
}   // namespace f4m_1429ce230

// @f4 0x1429ce240
namespace f4m_1429ce240 {
void FUN_142b6a4b0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_1429ce240()
{
    FUN_142936bcc(FUN_142b6a4b0);
}
}   // namespace f4m_1429ce240

// @f4 0x1429ce250
namespace f4m_1429ce250 {
void FUN_142b6a4c0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_1429ce250()
{
    FUN_142936bcc(FUN_142b6a4c0);
}
}   // namespace f4m_1429ce250

// @f4 0x1429ce260
namespace f4m_1429ce260 {
extern float DAT_1459d7624;
extern float DAT_142c494e8;
extern float DAT_1459d7630;

void FUN_1429ce260()
{
	DAT_1459d7630 = DAT_142c494e8 * DAT_1459d7624;
}
}   // namespace f4m_1429ce260

// @f4 0x1429ce280
namespace f4m_1429ce280 {
extern float DAT_1436ead40;
extern float DAT_1459d7624;

void FUN_1429ce280()
{
    DAT_1459d7624 = DAT_1436ead40;
}
}   // namespace f4m_1429ce280

// @f4 0x1429ce2a0
namespace f4m_1429ce2a0 {
extern unsigned char DAT_1459d7618[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_1429ce2a0()
{
	FUN_1414a5bf0(DAT_1459d7618, 0);
}
}   // namespace f4m_1429ce2a0

// @f4 0x1429ce2b0
namespace f4m_1429ce2b0 {
extern float DAT_1436ead48;
extern float DAT_1459d7620;

float FUN_1429ce2b0()
{
    DAT_1459d7620 = 1.0f / DAT_1436ead48;
    return 1.0f / DAT_1436ead48;
}
}   // namespace f4m_1429ce2b0

// @f4 0x1429ce2d0
namespace f4m_1429ce2d0 {
extern float DAT_1459d7630;
extern float DAT_1459d7634;

void FUN_1429ce2d0()
{
    DAT_1459d7634 = DAT_1459d7630;
}
}   // namespace f4m_1429ce2d0

// @f4 0x1429ce2f0
namespace f4m_1429ce2f0 {
extern float DAT_1459d7624;
extern float DAT_1459d7628;

void FUN_1429ce2f0()
{
    DAT_1459d7628 = DAT_1459d7624;
}
}   // namespace f4m_1429ce2f0

// @f4 0x1429ce310
namespace f4m_1429ce310 {
extern float DAT_1459d7624;
extern float DAT_1459d762c;

void FUN_1429ce310()
{
    DAT_1459d762c = DAT_1459d7624;
}
}   // namespace f4m_1429ce310

// @f4 0x1429ce330
namespace f4m_1429ce330 {
extern "C" float DAT_1459d7620;
extern "C" float DAT_1459d7650;
extern "C" float DAT_1459d7654;
extern "C" float DAT_1459d7658;

// src: reasoned name - copies the source float into the three component globals.
void FUN_1429ce330()
{
    float v = DAT_1459d7620;
    DAT_1459d7650 = v;
    DAT_1459d7654 = v;
    DAT_1459d7658 = v;
}
}   // namespace f4m_1429ce330

// @f4 0x1429ce360
namespace f4m_1429ce360 {
extern float DAT_1436ead48;
extern float DAT_1459d7640;
extern float DAT_1459d7644;
extern float DAT_1459d7648;

// Stores one shared float constant into three consecutive float globals.
void FUN_1429ce360()
{
    DAT_1459d7640 = DAT_1436ead48;
    DAT_1459d7644 = DAT_1436ead48;
    DAT_1459d7648 = DAT_1436ead48;
}
}   // namespace f4m_1429ce360

// @f4 0x1429ce390
namespace f4m_1429ce390 {
extern unsigned char DAT_1438cd038[];
void FUN_142b6aa10();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_1429ce390() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142b6aa10);
}
}   // namespace f4m_1429ce390

// @f4 0x1429ce3c0
namespace f4m_1429ce3c0 {
extern unsigned char DAT_1438cd028[];
void FUN_141b10910(void*);

void FUN_1429ce3c0()
{
    FUN_141b10910(DAT_1438cd028);
}
}   // namespace f4m_1429ce3c0

// @f4 0x1429ce3d0
namespace f4m_1429ce3d0 {
void FUN_142b6aa70();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_1429ce3d0()
{
    FUN_142936bcc(FUN_142b6aa70);
}
}   // namespace f4m_1429ce3d0

// @f4 0x1429ce3e0
namespace f4m_1429ce3e0 {
void FUN_142b6aa80();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_1429ce3e0()
{
    FUN_142936bcc(FUN_142b6aa80);
}
}   // namespace f4m_1429ce3e0

// @f4 0x1429ce3f0
namespace f4m_1429ce3f0 {
void FUN_142b6aa90();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_1429ce3f0()
{
    FUN_142936bcc(FUN_142b6aa90);
}
}   // namespace f4m_1429ce3f0

// @f4 0x1429ce400
namespace f4m_1429ce400 {
void FUN_142b6aaa0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_1429ce400()
{
    FUN_142936bcc(FUN_142b6aaa0);
}
}   // namespace f4m_1429ce400

// @f4 0x1429ce410
namespace f4m_1429ce410 {
void FUN_142b6aab0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_1429ce410()
{
    FUN_142936bcc(FUN_142b6aab0);
}
}   // namespace f4m_1429ce410

// @f4 0x1429ce420
namespace f4m_1429ce420 {
void FUN_142b6aac0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_1429ce420()
{
    FUN_142936bcc(FUN_142b6aac0);
}
}   // namespace f4m_1429ce420

// @f4 0x1429ce430
namespace f4m_1429ce430 {
extern float DAT_1459d95f0;
extern float DAT_142c494e8;
extern float DAT_1459d95ec;

void FUN_1429ce430()
{
	DAT_1459d95ec = DAT_142c494e8 * DAT_1459d95f0;
}
}   // namespace f4m_1429ce430

// @f4 0x1429ce450
namespace f4m_1429ce450 {
extern float DAT_1436eadf8;
extern float DAT_1459d95f0;

void FUN_1429ce450()
{
    DAT_1459d95f0 = DAT_1436eadf8;
}
}   // namespace f4m_1429ce450

// @f4 0x1429ce470
namespace f4m_1429ce470 {
extern unsigned char DAT_1459d95e0[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_1429ce470()
{
	FUN_1414a5bf0(DAT_1459d95e0, 0);
}
}   // namespace f4m_1429ce470

// @f4 0x1429ce480
namespace f4m_1429ce480 {
class BSFixedString;

extern BSFixedString DAT_1459d9608;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142b6aad0();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_1429ce480()
{
    FUN_141b41d40(&DAT_1459d9608, "WaterCurrentGeometryNode");
    FUN_142936bcc(FUN_142b6aad0);
}
}   // namespace f4m_1429ce480

// @f4 0x1429ce4b0
namespace f4m_1429ce4b0 {
extern float DAT_1436eae00;
extern float DAT_1459d95e8;

float FUN_1429ce4b0()
{
    DAT_1459d95e8 = 1.0f / DAT_1436eae00;
    return 1.0f / DAT_1436eae00;
}
}   // namespace f4m_1429ce4b0

// @f4 0x1429ce4d0
namespace f4m_1429ce4d0 {
extern float DAT_1459d95ec;
extern float DAT_1459d9600;

void FUN_1429ce4d0()
{
    DAT_1459d9600 = DAT_1459d95ec;
}
}   // namespace f4m_1429ce4d0

// @f4 0x1429ce4f0
namespace f4m_1429ce4f0 {
extern float DAT_1459d95ec;
extern float DAT_1459d95f4;

void FUN_1429ce4f0()
{
    DAT_1459d95f4 = DAT_1459d95ec;
}
}   // namespace f4m_1429ce4f0

// @f4 0x1429ce510
namespace f4m_1429ce510 {
extern float DAT_1459d95f0;
extern float DAT_1459d95f8;

void FUN_1429ce510()
{
    DAT_1459d95f8 = DAT_1459d95f0;
}
}   // namespace f4m_1429ce510

// @f4 0x1429ce530
namespace f4m_1429ce530 {
extern float DAT_1459d95f0;
extern float DAT_1459d95fc;

void FUN_1429ce530()
{
    DAT_1459d95fc = DAT_1459d95f0;
}
}   // namespace f4m_1429ce530

// @f4 0x1429ce610
namespace f4m_1429ce610 {
extern "C" float DAT_1459d95e8;
extern "C" float DAT_1459d9620;
extern "C" float DAT_1459d9624;
extern "C" float DAT_1459d9628;

// src: reasoned name - copies the source float into the three component globals.
void FUN_1429ce610()
{
    float v = DAT_1459d95e8;
    DAT_1459d9620 = v;
    DAT_1459d9624 = v;
    DAT_1459d9628 = v;
}
}   // namespace f4m_1429ce610

// @f4 0x1429ce640
namespace f4m_1429ce640 {
extern "C" float DAT_1436eae00;
extern "C" float DAT_1459d9610;
extern "C" float DAT_1459d9614;
extern "C" float DAT_1459d9618;

// src: reasoned name - copies the source float into the three component globals.
void FUN_1429ce640()
{
    float v = DAT_1436eae00;
    DAT_1459d9610 = v;
    DAT_1459d9614 = v;
    DAT_1459d9618 = v;
}
}   // namespace f4m_1429ce640

// @f4 0x1429ce670
namespace f4m_1429ce670 {
extern unsigned char DAT_1438cd038[];
void FUN_142b6ab60();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_1429ce670() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142b6ab60);
}
}   // namespace f4m_1429ce670

// @f4 0x1429ce6a0
namespace f4m_1429ce6a0 {
extern unsigned char DAT_1438cd028[];
void FUN_141b10910(void*);

void FUN_1429ce6a0()
{
    FUN_141b10910(DAT_1438cd028);
}
}   // namespace f4m_1429ce6a0

// @f4 0x1429ce6b0
namespace f4m_1429ce6b0 {
void FUN_142b6abc0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_1429ce6b0()
{
    FUN_142936bcc(FUN_142b6abc0);
}
}   // namespace f4m_1429ce6b0

// @f4 0x1429ce6c0
namespace f4m_1429ce6c0 {
void FUN_142b6abd0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_1429ce6c0()
{
    FUN_142936bcc(FUN_142b6abd0);
}
}   // namespace f4m_1429ce6c0

// @f4 0x1429ce6d0
namespace f4m_1429ce6d0 {
void FUN_142b6abe0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_1429ce6d0()
{
    FUN_142936bcc(FUN_142b6abe0);
}
}   // namespace f4m_1429ce6d0

// @f4 0x1429ce6e0
namespace f4m_1429ce6e0 {
extern "C" {
void FUN_141ba6400(void* a, const char* name, void* c);
extern uint8_t DAT_1459d9660;
extern uint8_t DAT_145c08fe8;
}

// src: string REFRSyncController; registers this Gamebryo type.
void RegisterType_REFRSyncController()
{
    FUN_141ba6400(&DAT_1459d9660, "REFRSyncController", &DAT_145c08fe8);
}
}   // namespace f4m_1429ce6e0

// @f4 0x1429ce700
namespace f4m_1429ce700 {
extern float DAT_1459d964c;
extern float DAT_142c494e8;
extern float DAT_1459d9658;

void FUN_1429ce700()
{
	DAT_1459d9658 = DAT_142c494e8 * DAT_1459d964c;
}
}   // namespace f4m_1429ce700

// @f4 0x1429ce720
namespace f4m_1429ce720 {
extern float DAT_1436eae78;
extern float DAT_1459d964c;

void FUN_1429ce720()
{
    DAT_1459d964c = DAT_1436eae78;
}
}   // namespace f4m_1429ce720

// @f4 0x1429ce740
namespace f4m_1429ce740 {
extern unsigned char DAT_1459d9640[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_1429ce740()
{
	FUN_1414a5bf0(DAT_1459d9640, 0);
}
}   // namespace f4m_1429ce740

// @f4 0x1429ce750
namespace f4m_1429ce750 {
extern float DAT_1436eae80;
extern float DAT_1459d9648;

float FUN_1429ce750()
{
    DAT_1459d9648 = 1.0f / DAT_1436eae80;
    return 1.0f / DAT_1436eae80;
}
}   // namespace f4m_1429ce750

// @f4 0x1429ce770
namespace f4m_1429ce770 {
extern float DAT_1459d9658;
extern float DAT_1459d965c;

void FUN_1429ce770()
{
    DAT_1459d965c = DAT_1459d9658;
}
}   // namespace f4m_1429ce770

// @f4 0x1429ce790
namespace f4m_1429ce790 {
extern float DAT_1459d964c;
extern float DAT_1459d9650;

void FUN_1429ce790()
{
    DAT_1459d9650 = DAT_1459d964c;
}
}   // namespace f4m_1429ce790

// @f4 0x1429ce7b0
namespace f4m_1429ce7b0 {
extern float DAT_1459d964c;
extern float DAT_1459d9654;

void FUN_1429ce7b0()
{
    DAT_1459d9654 = DAT_1459d964c;
}
}   // namespace f4m_1429ce7b0

// @f4 0x1429ce7d0
namespace f4m_1429ce7d0 {
extern "C" float DAT_1459d9648;
extern "C" float DAT_1459d9680;
extern "C" float DAT_1459d9684;
extern "C" float DAT_1459d9688;

// src: reasoned name - copies the source float into the three component globals.
void FUN_1429ce7d0()
{
    float v = DAT_1459d9648;
    DAT_1459d9680 = v;
    DAT_1459d9684 = v;
    DAT_1459d9688 = v;
}
}   // namespace f4m_1429ce7d0

// @f4 0x1429ce800
namespace f4m_1429ce800 {
extern "C" float DAT_1436eae80;
extern "C" float DAT_1459d9670;
extern "C" float DAT_1459d9674;
extern "C" float DAT_1459d9678;

// src: reasoned name - copies the source float into the three component globals.
void FUN_1429ce800()
{
    float v = DAT_1436eae80;
    DAT_1459d9670 = v;
    DAT_1459d9674 = v;
    DAT_1459d9678 = v;
}
}   // namespace f4m_1429ce800

// @f4 0x1429ce830
namespace f4m_1429ce830 {
extern unsigned char DAT_1438cd038[];
void FUN_142b6abf0();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_1429ce830() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142b6abf0);
}
}   // namespace f4m_1429ce830

// @f4 0x1429ce860
namespace f4m_1429ce860 {
extern unsigned char DAT_1438cd028[];
void FUN_141b10910(void*);

void FUN_1429ce860()
{
    FUN_141b10910(DAT_1438cd028);
}
}   // namespace f4m_1429ce860

// @f4 0x1429ce870
namespace f4m_1429ce870 {
void FUN_142b6ac50();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_1429ce870()
{
    FUN_142936bcc(FUN_142b6ac50);
}
}   // namespace f4m_1429ce870

// @f4 0x1429ce880
namespace f4m_1429ce880 {
void FUN_142b6ac60();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_1429ce880()
{
    FUN_142936bcc(FUN_142b6ac60);
}
}   // namespace f4m_1429ce880

// @f4 0x1429ce890
namespace f4m_1429ce890 {
void FUN_142b6ac70();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_1429ce890()
{
    FUN_142936bcc(FUN_142b6ac70);
}
}   // namespace f4m_1429ce890

// @f4 0x1429ce8a0
namespace f4m_1429ce8a0 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int DAT_146a8c9c0;   // memory context id of the running thread
extern INISettingCollection* DAT_145edb528;   // the INISettingCollection singleton
extern Setting DAT_1436eaf70;   // INISetting "iWaterNoiseResolution:Water"
void FUN_140024120();   // creates the INISettingCollection singleton on first use
void FUN_142b6ac80();   // the setting's atexit destructor
int FUN_142936bcc(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "iWaterNoiseResolution:Water": registers it with the INISettingCollection.
// src: STRING "iWaterNoiseResolution:Water" (the key of the setting at DAT_1436eaf70)
void InitINISetting_iWaterNoiseResolution_Water()
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    DAT_145edb528->Add(&DAT_1436eaf70);
    DAT_146a8c9c0 = uiSaved;
    FUN_142936bcc(FUN_142b6ac80);
}
}   // namespace f4m_1429ce8a0

// @f4 0x1429ce900
namespace f4m_1429ce900 {
extern unsigned char DAT_1459d9698[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_1429ce900()
{
	FUN_1414a5bf0(DAT_1459d9698, 0);
}
}   // namespace f4m_1429ce900

// @f4 0x1429ce910
namespace f4m_1429ce910 {
extern void* DAT_1436eaf90;
extern void* DAT_142c8a328[];
void FUN_140151bd0(unsigned char aucType, void* apFactory);
void FUN_142b6acc0();
int FUN_142936bcc(void (*apFunc)());

void FUN_1429ce910()
{
	FUN_140151bd0(0x57, &DAT_1436eaf90);
	DAT_1436eaf90 = DAT_142c8a328;
	FUN_142936bcc(FUN_142b6acc0);
}
}   // namespace f4m_1429ce910

// @f4 0x1429ce960
namespace f4m_1429ce960 {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

extern unsigned char DAT_1459d96b0[];
void FUN_14284c680(void*);

void FUN_1429ce960()
{
    FUN_14284c680(DAT_1459d96b0);
}
}   // namespace f4m_1429ce960

// @f4 0x1429ce970
namespace f4m_1429ce970 {
class NiTexture;

template <class T>
class NiPointer
{
public:
    T* m_pObject;
};

namespace BSGraphics
{
    struct Texture;
}

struct ImageSpaceLUTData
{
    enum
    {
        MAX_TEXTURES = 4
    };

    BSFixedString pFilenameA[MAX_TEXTURES];
    float fWeightA[MAX_TEXTURES];
    NiPointer<NiTexture> spTextureA[MAX_TEXTURES];
    BSGraphics::Texture* pTextureA[MAX_TEXTURES];
};

// The static itself: 16-byte aligned because it is a 112-byte global object.
__declspec(align(16)) extern uint8_t DAT_1459d9710[];

void FUN_141b41ca0(BSFixedString* str);
void FUN_142b6ad10();

// src: PC_PDB_2019 0x1429ce970
void FUN_1429ce970()
{
    BSFixedString* pFilename = (BSFixedString*)DAT_1459d9710;
    for (int i = 3; i >= 0; i--)
        FUN_141b41ca0(pFilename++);

    ImageSpaceLUTData* p = (ImageSpaceLUTData*)DAT_1459d9710;

    for (unsigned int i = 0; i < 4; i++)
        p->spTextureA[i].m_pObject = 0;

    for (unsigned int i = 0; i < 4; i++)
    {
        p->fWeightA[i] = 0.0f;
        p->pTextureA[i] = 0;
    }

    atexit(FUN_142b6ad10);
}
}   // namespace f4m_1429ce970

// @f4 0x1429ce9f0
namespace f4m_1429ce9f0 {
extern void* DAT_1436eb070;
extern void* DAT_142c8a6d8[];
void FUN_140151bd0(unsigned char aucType, void* apFactory);
void FUN_142b6ad80();
int FUN_142936bcc(void (*apFunc)());

void FUN_1429ce9f0()
{
	FUN_140151bd0(0x39, &DAT_1436eb070);
	DAT_1436eb070 = DAT_142c8a6d8;
	FUN_142936bcc(FUN_142b6ad80);
}
}   // namespace f4m_1429ce9f0

// @f4 0x1429cead0
namespace f4m_1429cead0 {
extern int DAT_1459d97e4;

void FUN_1429cead0()
{
    DAT_1459d97e4 = 0;
}
}   // namespace f4m_1429cead0

// @f4 0x1429ceae0
namespace f4m_1429ceae0 {
extern int DAT_1459d97dc;

void FUN_1429ceae0()
{
    DAT_1459d97dc = 0;
}
}   // namespace f4m_1429ceae0

// @f4 0x1429ceaf0
namespace f4m_1429ceaf0 {
extern float DAT_1459d9788;
extern float DAT_142c494e8;
extern float DAT_1459d9794;

void FUN_1429ceaf0()
{
	DAT_1459d9794 = DAT_142c494e8 * DAT_1459d9788;
}
}   // namespace f4m_1429ceaf0

// @f4 0x1429ceb10
namespace f4m_1429ceb10 {
extern float DAT_1436eb1e0;
extern float DAT_1459d9788;

void FUN_1429ceb10()
{
    DAT_1459d9788 = DAT_1436eb1e0;
}
}   // namespace f4m_1429ceb10

// @f4 0x1429ceb30
namespace f4m_1429ceb30 {
extern unsigned char DAT_1459d9780[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_1429ceb30()
{
	FUN_1414a5bf0(DAT_1459d9780, 0);
}
}   // namespace f4m_1429ceb30

// @f4 0x1429ceb40
namespace f4m_1429ceb40 {
extern unsigned char DAT_1459d97a0[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142b6ae80();

void FUN_1429ceb40()
{
    FUN_1402d1b70(DAT_1459d97a0, "WorldSpaceDLC03_DO", 0x4a, "World space for Far Harbor");
    FUN_142936bcc(FUN_142b6ae80);
}
}   // namespace f4m_1429ceb40

// @f4 0x1429ceb80
namespace f4m_1429ceb80 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int DAT_146a8c9c0;   // memory context id of the running thread
extern INISettingCollection* DAT_145edb528;   // the INISettingCollection singleton
extern Setting DAT_1436eb298;   // INISetting "bCheckCellOffsetsOnInit:General"
void FUN_140024120();   // creates the INISettingCollection singleton on first use
void FUN_142b6ae90();   // the setting's atexit destructor
int FUN_142936bcc(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bCheckCellOffsetsOnInit:General": registers it with the INISettingCollection.
// src: STRING "bCheckCellOffsetsOnInit:General" (the key of the setting at DAT_1436eb298)
void InitINISetting_bCheckCellOffsetsOnInit_General()
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    DAT_145edb528->Add(&DAT_1436eb298);
    DAT_146a8c9c0 = uiSaved;
    FUN_142936bcc(FUN_142b6ae90);
}
}   // namespace f4m_1429ceb80

// @f4 0x1429cebe0
namespace f4m_1429cebe0 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int DAT_146a8c9c0;   // memory context id of the running thread
extern INISettingCollection* DAT_145edb528;   // the INISettingCollection singleton
extern Setting DAT_1436eb250;   // INISetting "bDisableLargeRefs:General"
void FUN_140024120();   // creates the INISettingCollection singleton on first use
void FUN_142b6aed0();   // the setting's atexit destructor
int FUN_142936bcc(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bDisableLargeRefs:General": registers it with the INISettingCollection.
// src: STRING "bDisableLargeRefs:General" (the key of the setting at DAT_1436eb250)
void InitINISetting_bDisableLargeRefs_General()
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    DAT_145edb528->Add(&DAT_1436eb250);
    DAT_146a8c9c0 = uiSaved;
    FUN_142936bcc(FUN_142b6aed0);
}
}   // namespace f4m_1429cebe0

// @f4 0x1429cec40
namespace f4m_1429cec40 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int DAT_146a8c9c0;   // memory context id of the running thread
extern INISettingCollection* DAT_145edb528;   // the INISettingCollection singleton
extern Setting DAT_1436eb268;   // INISetting "bExternalLODDataFiles:General"
void FUN_140024120();   // creates the INISettingCollection singleton on first use
void FUN_142b6af10();   // the setting's atexit destructor
int FUN_142936bcc(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bExternalLODDataFiles:General": registers it with the INISettingCollection.
// src: STRING "bExternalLODDataFiles:General" (the key of the setting at DAT_1436eb268)
void InitINISetting_bExternalLODDataFiles_General()
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    DAT_145edb528->Add(&DAT_1436eb268);
    DAT_146a8c9c0 = uiSaved;
    FUN_142936bcc(FUN_142b6af10);
}
}   // namespace f4m_1429cec40

// @f4 0x1429ceca0
namespace f4m_1429ceca0 {
extern float DAT_1436eb220;
extern float DAT_1459d979c;

float FUN_1429ceca0()
{
    DAT_1459d979c = 1.0f / DAT_1436eb220;
    return 1.0f / DAT_1436eb220;
}
}   // namespace f4m_1429ceca0

// @f4 0x1429ced30
namespace f4m_1429ced30 {
extern float DAT_1459d9794;
extern float DAT_1459d9798;

void FUN_1429ced30()
{
    DAT_1459d9798 = DAT_1459d9794;
}
}   // namespace f4m_1429ced30

// @f4 0x1429ced50
namespace f4m_1429ced50 {
extern float DAT_1459d9788;
extern float DAT_1459d978c;

void FUN_1429ced50()
{
    DAT_1459d978c = DAT_1459d9788;
}
}   // namespace f4m_1429ced50

// @f4 0x1429ced70
namespace f4m_1429ced70 {
extern float DAT_1459d9788;
extern float DAT_1459d9790;

void FUN_1429ced70()
{
    DAT_1459d9790 = DAT_1459d9788;
}
}   // namespace f4m_1429ced70

// @f4 0x1429cedf0
namespace f4m_1429cedf0 {
class BSFixedString;

extern BSFixedString DAT_1459d97f0;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142b6afe0();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_1429cedf0()
{
    FUN_141b41d40(&DAT_1459d97f0, "LowMaxHeightNode");
    FUN_142936bcc(FUN_142b6afe0);
}
}   // namespace f4m_1429cedf0

// @f4 0x1429cee20
namespace f4m_1429cee20 {
extern unsigned char DAT_1459d97e8[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142b6aff0();

void FUN_1429cee20()
{
    FUN_141b41d40(DAT_1459d97e8, "Data\\MaxHeights");
    FUN_142936bcc(FUN_142b6aff0);
}
}   // namespace f4m_1429cee20

// @f4 0x1429cee50
namespace f4m_1429cee50 {
extern unsigned char DAT_1436eb240[];
void FUN_140151bd0(unsigned char, void*);
void FUN_142936bcc(void (*)());
void FUN_142b6b000();

void FUN_1429cee50()
{
    FUN_140151bd0(0x4a, DAT_1436eb240);
    FUN_142936bcc(FUN_142b6b000);
}
}   // namespace f4m_1429cee50

// @f4 0x1429cee80
namespace f4m_1429cee80 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern GameSettingCollectionForRegistration* DAT_1458e1030;
extern unsigned char DAT_1436eb2c8[];
void FUN_1400240b0();
void FUN_142b6b030();
int FUN_142936bcc(void (*callback)());

// src: string uDefaultLevelZone01max; registers the game setting and its exit handler.
int RegisteruDefaultLevelZone01max() {
    const uint32_t previousCategory = DAT_146a8c9c0;
    DAT_146a8c9c0 = 99;
    FUN_1400240b0();
    DAT_1458e1030->Register(DAT_1436eb2c8);
    DAT_146a8c9c0 = previousCategory;
    return FUN_142936bcc(FUN_142b6b030);
}
}   // namespace f4m_1429cee80

// @f4 0x1429ceee0
namespace f4m_1429ceee0 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;

class StaticRegistry {
public:
    virtual void Unknown0();
    virtual void Register(void* entry);
};

extern StaticRegistry* DAT_1458e1030;
extern char DAT_1436eb2b0[];
void FUN_1400240b0();
void FUN_142b6b070();
int FUN_142936bcc(void (*func)());

// src: reasoned name (static initializer: registers an entry under a scoped thread context, then queues its cleanup)
int RegisterStaticEntry_1436eb2b0()
{
    uint32_t savedContext = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_1400240b0();
    DAT_1458e1030->Register(DAT_1436eb2b0);
    DAT_146a8c9c0 = savedContext;
    return FUN_142936bcc(FUN_142b6b070);
}
}   // namespace f4m_1429ceee0

// @f4 0x1429cef40
namespace f4m_1429cef40 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern GameSettingCollectionForRegistration* DAT_1458e1030;
extern unsigned char DAT_1436eb2f8[];
void FUN_1400240b0();
void FUN_142b6b0b0();
int FUN_142936bcc(void (*callback)());

// src: string uDefaultLevelZone02max; registers the game setting and its exit handler.
int RegisteruDefaultLevelZone02max() {
    const uint32_t previousCategory = DAT_146a8c9c0;
    DAT_146a8c9c0 = 99;
    FUN_1400240b0();
    DAT_1458e1030->Register(DAT_1436eb2f8);
    DAT_146a8c9c0 = previousCategory;
    return FUN_142936bcc(FUN_142b6b0b0);
}
}   // namespace f4m_1429cef40

// @f4 0x1429cefa0
namespace f4m_1429cefa0 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern GameSettingCollectionForRegistration* DAT_1458e1030;
extern unsigned char DAT_1436eb2e0[];
void FUN_1400240b0();
void FUN_142b6b0f0();
int FUN_142936bcc(void (*callback)());

// src: string uDefaultLevelZone02min; registers the game setting and its exit handler.
int RegisteruDefaultLevelZone02min() {
    const uint32_t previousCategory = DAT_146a8c9c0;
    DAT_146a8c9c0 = 99;
    FUN_1400240b0();
    DAT_1458e1030->Register(DAT_1436eb2e0);
    DAT_146a8c9c0 = previousCategory;
    return FUN_142936bcc(FUN_142b6b0f0);
}
}   // namespace f4m_1429cefa0
