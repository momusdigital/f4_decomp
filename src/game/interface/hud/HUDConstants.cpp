// Functions of game/interface/hud/HUDConstants in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint3.h"
#include <intrin.h>
#include "shared/FixedString.h"

// @f4 0x142a79080  game/interface/hud/HUDConstants.cpp:42
namespace ns_init_HUDCRC32_HDT_FLASH_METER {
class BSFixedString;

extern BSFixedString HUDCRC32_HDT_FLASH_METER;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_HUDCRC32_HDT_FLASH_METER();

// src: The initializer's string literal supplies the name.
void InitializeHdtFlashMeterFixedString()
{
    BSFixedString_ctor_char(&HUDCRC32_HDT_FLASH_METER, "HDT_FLASH_METER");
    atexit_atonexit(atexit_HUDCRC32_HDT_FLASH_METER);
}
}   // namespace ns_init_HUDCRC32_HDT_FLASH_METER

// @f4 0x142a790b0  game/interface/hud/HUDConstants.cpp:40
namespace ns_init_HUDCRC32_HDT_HIDE_METER {
class BSFixedString;

extern BSFixedString HUDCRC32_HDT_HIDE_METER;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_HUDCRC32_HDT_HIDE_METER();

// src: The initializer's string literal supplies the name.
void InitializeHdtHideMeterFixedString()
{
    BSFixedString_ctor_char(&HUDCRC32_HDT_HIDE_METER, "HDT_HIDE_METER");
    atexit_atonexit(atexit_HUDCRC32_HDT_HIDE_METER);
}
}   // namespace ns_init_HUDCRC32_HDT_HIDE_METER

// @f4 0x142a790e0  game/interface/hud/HUDConstants.cpp:46
namespace ns_init_HUDCRC32_HDT_HIDE_STEALTH_METER {
class BSFixedString;

extern BSFixedString HUDCRC32_HDT_HIDE_STEALTH_METER;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_HUDCRC32_HDT_HIDE_STEALTH_METER();

// src: The initializer's string literal supplies the name.
void InitializeHdtHideStealthMeterFixedString()
{
    BSFixedString_ctor_char(&HUDCRC32_HDT_HIDE_STEALTH_METER, "HDT_HIDE_STEALTH_METER");
    atexit_atonexit(atexit_HUDCRC32_HDT_HIDE_STEALTH_METER);
}
}   // namespace ns_init_HUDCRC32_HDT_HIDE_STEALTH_METER

// @f4 0x142a79110  game/interface/hud/HUDConstants.cpp:35
namespace ns_init_HUDCRC32_HDT_HIDE_SUBTITLE {
class BSFixedString;

extern BSFixedString HUDCRC32_HDT_HIDE_SUBTITLE;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_HUDCRC32_HDT_HIDE_SUBTITLE();

// src: The initializer's string literal supplies the name.
void InitializeHdtHideSubtitleFixedString()
{
    BSFixedString_ctor_char(&HUDCRC32_HDT_HIDE_SUBTITLE, "HDT_HIDE_SUBTITLE");
    atexit_atonexit(atexit_HUDCRC32_HDT_HIDE_SUBTITLE);
}
}   // namespace ns_init_HUDCRC32_HDT_HIDE_SUBTITLE

// @f4 0x142a79140  game/interface/hud/HUDConstants.cpp:22
namespace ns_init_HUDCRC32_HDT_INVALID {
extern unsigned char HUDCRC32_HDT_INVALID[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_HUDCRC32_HDT_INVALID();

void init_HUDCRC32_HDT_INVALID()
{
    BSFixedString_ctor(HUDCRC32_HDT_INVALID);
    atexit_atonexit(atexit_HUDCRC32_HDT_INVALID);
}
}   // namespace ns_init_HUDCRC32_HDT_INVALID

// @f4 0x142a79160  game/interface/hud/HUDConstants.cpp:43
namespace ns_init_HUDCRC32_HDT_LOCATION_DISCOVERED {
class BSFixedString;

extern BSFixedString HUDCRC32_HDT_LOCATION_DISCOVERED;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_HUDCRC32_HDT_LOCATION_DISCOVERED();

// src: The initializer's string literal supplies the name.
void InitializeHdtLocationDiscoveredFixedString()
{
    BSFixedString_ctor_char(&HUDCRC32_HDT_LOCATION_DISCOVERED, "HDT_LOCATION_DISCOVERED");
    atexit_atonexit(atexit_HUDCRC32_HDT_LOCATION_DISCOVERED);
}
}   // namespace ns_init_HUDCRC32_HDT_LOCATION_DISCOVERED

// @f4 0x142a79190  game/interface/hud/HUDConstants.cpp:29
namespace ns_init_HUDCRC32_HDT_OBJECTIVE_ADDED {
class BSFixedString;

extern BSFixedString HUDCRC32_HDT_OBJECTIVE_ADDED;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_HUDCRC32_HDT_OBJECTIVE_ADDED();

// src: The initializer's string literal supplies the name.
void InitializeHdtObjectiveAddedFixedString()
{
    BSFixedString_ctor_char(&HUDCRC32_HDT_OBJECTIVE_ADDED, "HDT_OBJECTIVE_ADDED");
    atexit_atonexit(atexit_HUDCRC32_HDT_OBJECTIVE_ADDED);
}
}   // namespace ns_init_HUDCRC32_HDT_OBJECTIVE_ADDED

// @f4 0x142a791c0  game/interface/hud/HUDConstants.cpp:30
namespace ns_init_HUDCRC32_HDT_OBJECTIVE_COMPLETED {
class BSFixedString;

extern BSFixedString HUDCRC32_HDT_OBJECTIVE_COMPLETED;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_HUDCRC32_HDT_OBJECTIVE_COMPLETED();

// src: The initializer's string literal supplies the name.
void InitializeHdtObjectiveCompletedFixedString()
{
    BSFixedString_ctor_char(&HUDCRC32_HDT_OBJECTIVE_COMPLETED, "HDT_OBJECTIVE_COMPLETED");
    atexit_atonexit(atexit_HUDCRC32_HDT_OBJECTIVE_COMPLETED);
}
}   // namespace ns_init_HUDCRC32_HDT_OBJECTIVE_COMPLETED

// @f4 0x142a791f0  game/interface/hud/HUDConstants.cpp:31
class BSFixedString;

extern BSFixedString HUDCRC32_HDT_OBJECTIVE_FAILED;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_HUDCRC32_HDT_OBJECTIVE_FAILED();

// src: The initializer's string literal supplies the name.
void InitializeHdtObjectiveFailedFixedString()
{
    BSFixedString_ctor_char(&HUDCRC32_HDT_OBJECTIVE_FAILED, "HDT_OBJECTIVE_FAILED");
    atexit_atonexit(atexit_HUDCRC32_HDT_OBJECTIVE_FAILED);
}

// @f4 0x142a79220  game/interface/hud/HUDConstants.cpp:25
namespace ns_init_HUDCRC32_HDT_QUEST_ADDED {
class BSFixedString;

extern BSFixedString HUDCRC32_HDT_QUEST_ADDED;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_HUDCRC32_HDT_QUEST_ADDED();

// src: The initializer's string literal supplies the name.
void InitializeHdtQuestAddedFixedString()
{
    BSFixedString_ctor_char(&HUDCRC32_HDT_QUEST_ADDED, "HDT_QUEST_ADDED");
    atexit_atonexit(atexit_HUDCRC32_HDT_QUEST_ADDED);
}
}   // namespace ns_init_HUDCRC32_HDT_QUEST_ADDED

// @f4 0x142a79250  game/interface/hud/HUDConstants.cpp:26
namespace ns_init_HUDCRC32_HDT_QUEST_COMPLETED {
class BSFixedString;

extern BSFixedString HUDCRC32_HDT_QUEST_COMPLETED;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_HUDCRC32_HDT_QUEST_COMPLETED();

// src: The initializer's string literal supplies the name.
void InitializeHdtQuestCompletedFixedString()
{
    BSFixedString_ctor_char(&HUDCRC32_HDT_QUEST_COMPLETED, "HDT_QUEST_COMPLETED");
    atexit_atonexit(atexit_HUDCRC32_HDT_QUEST_COMPLETED);
}
}   // namespace ns_init_HUDCRC32_HDT_QUEST_COMPLETED

// @f4 0x142a79280  game/interface/hud/HUDConstants.cpp:27
namespace ns_init_HUDCRC32_HDT_QUEST_FAILED {
extern FixedString HUDCRC32_HDT_QUEST_FAILED;
void BSFixedString_ctor_char(FixedString* string, const char* text);

void atexit_HUDCRC32_HDT_QUEST_FAILED();
int atexit_atonexit(void (*cleanup)());

int init_HUDCRC32_HDT_QUEST_FAILED()
{
    BSFixedString_ctor_char(&HUDCRC32_HDT_QUEST_FAILED, "HDT_QUEST_FAILED");
    return atexit_atonexit(atexit_HUDCRC32_HDT_QUEST_FAILED);
}
}   // namespace ns_init_HUDCRC32_HDT_QUEST_FAILED

// @f4 0x142a792b0  game/interface/hud/HUDConstants.cpp:41
namespace ns_init_HUDCRC32_HDT_REFRESH_METERS {
class BSFixedString;

extern BSFixedString HUDCRC32_HDT_REFRESH_METERS;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_HUDCRC32_HDT_REFRESH_METERS();

// src: The initializer's string literal supplies the name.
void InitializeHdtRefreshMetersFixedString()
{
    BSFixedString_ctor_char(&HUDCRC32_HDT_REFRESH_METERS, "HDT_REFRESH_METERS");
    atexit_atonexit(atexit_HUDCRC32_HDT_REFRESH_METERS);
}
}   // namespace ns_init_HUDCRC32_HDT_REFRESH_METERS

// @f4 0x142a792e0  game/interface/hud/HUDConstants.cpp:38
namespace ns_init_HUDCRC32_HDT_SET_FORCE_SHOW_METER {
class BSFixedString;

extern BSFixedString HUDCRC32_HDT_SET_FORCE_SHOW_METER;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_HUDCRC32_HDT_SET_FORCE_SHOW_METER();

// src: The initializer's string literal supplies the name.
void InitializeHdtSetForceShowMeterFixedString()
{
    BSFixedString_ctor_char(&HUDCRC32_HDT_SET_FORCE_SHOW_METER, "HDT_SET_FORCE_SHOW_METER");
    atexit_atonexit(atexit_HUDCRC32_HDT_SET_FORCE_SHOW_METER);
}
}   // namespace ns_init_HUDCRC32_HDT_SET_FORCE_SHOW_METER

// @f4 0x142a79310  game/interface/hud/HUDConstants.cpp:33
namespace ns_init_HUDCRC32_HDT_SET_MODE {
class BSFixedString;

extern BSFixedString HUDCRC32_HDT_SET_MODE;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_HUDCRC32_HDT_SET_MODE();

// src: The initializer's string literal supplies the name.
void InitializeHdtSetModeFixedString()
{
    BSFixedString_ctor_char(&HUDCRC32_HDT_SET_MODE, "HDT_SET_MODE");
    atexit_atonexit(atexit_HUDCRC32_HDT_SET_MODE);
}
}   // namespace ns_init_HUDCRC32_HDT_SET_MODE

// @f4 0x142a79340  game/interface/hud/HUDConstants.cpp:37
namespace ns_init_HUDCRC32_HDT_SHOW_HIT_MARKER {
class BSFixedString;

extern BSFixedString HUDCRC32_HDT_SHOW_HIT_MARKER;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_HUDCRC32_HDT_SHOW_HIT_MARKER();

// src: The initializer's string literal supplies the name.
void InitializeHdtShowHitMarkerFixedString()
{
    BSFixedString_ctor_char(&HUDCRC32_HDT_SHOW_HIT_MARKER, "HDT_SHOW_HIT_MARKER");
    atexit_atonexit(atexit_HUDCRC32_HDT_SHOW_HIT_MARKER);
}
}   // namespace ns_init_HUDCRC32_HDT_SHOW_HIT_MARKER

// @f4 0x142a79370  game/interface/hud/HUDConstants.cpp:44
class BSFixedString;

extern BSFixedString HUDCRC32_HDT_SHOW_LOCATION;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_HUDCRC32_HDT_SHOW_LOCATION();

// src: The initializer's string literal supplies the name.
void InitializeHdtShowLocationFixedString()
{
    BSFixedString_ctor_char(&HUDCRC32_HDT_SHOW_LOCATION, "HDT_SHOW_LOCATION");
    atexit_atonexit(atexit_HUDCRC32_HDT_SHOW_LOCATION);
}

// @f4 0x142a793a0  game/interface/hud/HUDConstants.cpp:45
namespace ns_init_HUDCRC32_HDT_SHOW_STEALTH_METER {
class BSFixedString;

extern BSFixedString HUDCRC32_HDT_SHOW_STEALTH_METER;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_HUDCRC32_HDT_SHOW_STEALTH_METER();

// src: The initializer's string literal supplies the name.
void InitializeHdtShowStealthMeterFixedString()
{
    BSFixedString_ctor_char(&HUDCRC32_HDT_SHOW_STEALTH_METER, "HDT_SHOW_STEALTH_METER");
    atexit_atonexit(atexit_HUDCRC32_HDT_SHOW_STEALTH_METER);
}
}   // namespace ns_init_HUDCRC32_HDT_SHOW_STEALTH_METER

// @f4 0x142a793d0  game/interface/hud/HUDConstants.cpp:34
namespace ns_init_HUDCRC32_HDT_SHOW_SUBTITLE {
class BSFixedString;

extern BSFixedString HUDCRC32_HDT_SHOW_SUBTITLE;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_HUDCRC32_HDT_SHOW_SUBTITLE();

// src: The initializer's string literal supplies the name.
void InitializeHdtShowSubtitleFixedString()
{
    BSFixedString_ctor_char(&HUDCRC32_HDT_SHOW_SUBTITLE, "HDT_SHOW_SUBTITLE");
    atexit_atonexit(atexit_HUDCRC32_HDT_SHOW_SUBTITLE);
}
}   // namespace ns_init_HUDCRC32_HDT_SHOW_SUBTITLE

// @f4 0x142a79400  game/interface/hud/HUDConstants.cpp:36
namespace ns_init_HUDCRC32_HDT_UPDATE_HUD_OPACITY {
class BSFixedString;

extern BSFixedString HUDCRC32_HDT_UPDATE_HUD_OPACITY;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_HUDCRC32_HDT_UPDATE_HUD_OPACITY();

// src: The initializer's string literal supplies the name.
void InitializeHdtUpdateHudOpacityFixedString()
{
    BSFixedString_ctor_char(&HUDCRC32_HDT_UPDATE_HUD_OPACITY, "HDT_UPDATE_HUD_OPACITY");
    atexit_atonexit(atexit_HUDCRC32_HDT_UPDATE_HUD_OPACITY);
}
}   // namespace ns_init_HUDCRC32_HDT_UPDATE_HUD_OPACITY

// @f4 0x142bc84a0
namespace ns_atexit_HUDCRC32_HDT_FLASH_METER {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char HUDCRC32_HDT_FLASH_METER;
void BSFixedString_dtor(void *object);

void atexit_HUDCRC32_HDT_FLASH_METER() { BSFixedString_dtor(&HUDCRC32_HDT_FLASH_METER); }
}   // namespace ns_atexit_HUDCRC32_HDT_FLASH_METER

// @f4 0x142bc84b0
namespace ns_atexit_HUDCRC32_HDT_HIDE_METER {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char HUDCRC32_HDT_HIDE_METER;
void BSFixedString_dtor(void *object);

void atexit_HUDCRC32_HDT_HIDE_METER() { BSFixedString_dtor(&HUDCRC32_HDT_HIDE_METER); }
}   // namespace ns_atexit_HUDCRC32_HDT_HIDE_METER

// @f4 0x142bc84c0
namespace ns_atexit_HUDCRC32_HDT_HIDE_STEALTH_METER {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char HUDCRC32_HDT_HIDE_STEALTH_METER;
void BSFixedString_dtor(void *object);

void atexit_HUDCRC32_HDT_HIDE_STEALTH_METER() { BSFixedString_dtor(&HUDCRC32_HDT_HIDE_STEALTH_METER); }
}   // namespace ns_atexit_HUDCRC32_HDT_HIDE_STEALTH_METER

// @f4 0x142bc84d0
namespace ns_atexit_HUDCRC32_HDT_HIDE_SUBTITLE {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char HUDCRC32_HDT_HIDE_SUBTITLE;
void BSFixedString_dtor(void *object);

void atexit_HUDCRC32_HDT_HIDE_SUBTITLE() { BSFixedString_dtor(&HUDCRC32_HDT_HIDE_SUBTITLE); }
}   // namespace ns_atexit_HUDCRC32_HDT_HIDE_SUBTITLE

// @f4 0x142bc84e0
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char HUDCRC32_HDT_INVALID;
void BSFixedString_dtor(void *object);

void atexit_HUDCRC32_HDT_INVALID() { BSFixedString_dtor(&HUDCRC32_HDT_INVALID); }

// @f4 0x142bc84f0
namespace ns_atexit_HUDCRC32_HDT_LOCATION_DISCOVERED {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char HUDCRC32_HDT_LOCATION_DISCOVERED;
void BSFixedString_dtor(void *object);

void atexit_HUDCRC32_HDT_LOCATION_DISCOVERED() { BSFixedString_dtor(&HUDCRC32_HDT_LOCATION_DISCOVERED); }
}   // namespace ns_atexit_HUDCRC32_HDT_LOCATION_DISCOVERED

// @f4 0x142bc8500
namespace ns_atexit_HUDCRC32_HDT_OBJECTIVE_ADDED {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char HUDCRC32_HDT_OBJECTIVE_ADDED;
void BSFixedString_dtor(void *object);

void atexit_HUDCRC32_HDT_OBJECTIVE_ADDED() { BSFixedString_dtor(&HUDCRC32_HDT_OBJECTIVE_ADDED); }
}   // namespace ns_atexit_HUDCRC32_HDT_OBJECTIVE_ADDED

// @f4 0x142bc8510
namespace ns_atexit_HUDCRC32_HDT_OBJECTIVE_COMPLETED {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char HUDCRC32_HDT_OBJECTIVE_COMPLETED;
void BSFixedString_dtor(void *object);

void atexit_HUDCRC32_HDT_OBJECTIVE_COMPLETED() { BSFixedString_dtor(&HUDCRC32_HDT_OBJECTIVE_COMPLETED); }
}   // namespace ns_atexit_HUDCRC32_HDT_OBJECTIVE_COMPLETED

// @f4 0x142bc8520
namespace ns_atexit_HUDCRC32_HDT_OBJECTIVE_FAILED {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char HUDCRC32_HDT_OBJECTIVE_FAILED;
void BSFixedString_dtor(void *object);

void atexit_HUDCRC32_HDT_OBJECTIVE_FAILED() { BSFixedString_dtor(&HUDCRC32_HDT_OBJECTIVE_FAILED); }
}   // namespace ns_atexit_HUDCRC32_HDT_OBJECTIVE_FAILED

// @f4 0x142bc8530
namespace ns_atexit_HUDCRC32_HDT_QUEST_ADDED {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char HUDCRC32_HDT_QUEST_ADDED;
void BSFixedString_dtor(void *object);

void atexit_HUDCRC32_HDT_QUEST_ADDED() { BSFixedString_dtor(&HUDCRC32_HDT_QUEST_ADDED); }
}   // namespace ns_atexit_HUDCRC32_HDT_QUEST_ADDED

// @f4 0x142bc8540
namespace ns_atexit_HUDCRC32_HDT_QUEST_COMPLETED {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char HUDCRC32_HDT_QUEST_COMPLETED;
void BSFixedString_dtor(void *object);

void atexit_HUDCRC32_HDT_QUEST_COMPLETED() { BSFixedString_dtor(&HUDCRC32_HDT_QUEST_COMPLETED); }
}   // namespace ns_atexit_HUDCRC32_HDT_QUEST_COMPLETED

// @f4 0x142bc8550
namespace ns_atexit_HUDCRC32_HDT_QUEST_FAILED {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char HUDCRC32_HDT_QUEST_FAILED;
void BSFixedString_dtor(void *object);

void atexit_HUDCRC32_HDT_QUEST_FAILED() { BSFixedString_dtor(&HUDCRC32_HDT_QUEST_FAILED); }
}   // namespace ns_atexit_HUDCRC32_HDT_QUEST_FAILED

// @f4 0x142bc8560
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char HUDCRC32_HDT_REFRESH_METERS;
void BSFixedString_dtor(void *object);

void atexit_HUDCRC32_HDT_REFRESH_METERS() { BSFixedString_dtor(&HUDCRC32_HDT_REFRESH_METERS); }

// @f4 0x142bc8570
namespace ns_atexit_HUDCRC32_HDT_SET_FORCE_SHOW_METER {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char HUDCRC32_HDT_SET_FORCE_SHOW_METER;
void BSFixedString_dtor(void *object);

void atexit_HUDCRC32_HDT_SET_FORCE_SHOW_METER() { BSFixedString_dtor(&HUDCRC32_HDT_SET_FORCE_SHOW_METER); }
}   // namespace ns_atexit_HUDCRC32_HDT_SET_FORCE_SHOW_METER

// @f4 0x142bc8580
namespace ns_atexit_HUDCRC32_HDT_SET_MODE {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char HUDCRC32_HDT_SET_MODE;
void BSFixedString_dtor(void *object);

void atexit_HUDCRC32_HDT_SET_MODE() { BSFixedString_dtor(&HUDCRC32_HDT_SET_MODE); }
}   // namespace ns_atexit_HUDCRC32_HDT_SET_MODE

// @f4 0x142bc8590
namespace ns_atexit_HUDCRC32_HDT_SHOW_HIT_MARKER {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char HUDCRC32_HDT_SHOW_HIT_MARKER;
void BSFixedString_dtor(void *object);

void atexit_HUDCRC32_HDT_SHOW_HIT_MARKER() { BSFixedString_dtor(&HUDCRC32_HDT_SHOW_HIT_MARKER); }
}   // namespace ns_atexit_HUDCRC32_HDT_SHOW_HIT_MARKER

// @f4 0x142bc85a0
namespace ns_atexit_HUDCRC32_HDT_SHOW_LOCATION {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char HUDCRC32_HDT_SHOW_LOCATION;
void BSFixedString_dtor(void *object);

void atexit_HUDCRC32_HDT_SHOW_LOCATION() { BSFixedString_dtor(&HUDCRC32_HDT_SHOW_LOCATION); }
}   // namespace ns_atexit_HUDCRC32_HDT_SHOW_LOCATION

// @f4 0x142bc85b0
namespace ns_atexit_HUDCRC32_HDT_SHOW_STEALTH_METER {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char HUDCRC32_HDT_SHOW_STEALTH_METER;
void BSFixedString_dtor(void *object);

void atexit_HUDCRC32_HDT_SHOW_STEALTH_METER() { BSFixedString_dtor(&HUDCRC32_HDT_SHOW_STEALTH_METER); }
}   // namespace ns_atexit_HUDCRC32_HDT_SHOW_STEALTH_METER

// @f4 0x142bc85c0
namespace ns_atexit_HUDCRC32_HDT_SHOW_SUBTITLE {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char HUDCRC32_HDT_SHOW_SUBTITLE;
void BSFixedString_dtor(void *object);

void atexit_HUDCRC32_HDT_SHOW_SUBTITLE() { BSFixedString_dtor(&HUDCRC32_HDT_SHOW_SUBTITLE); }
}   // namespace ns_atexit_HUDCRC32_HDT_SHOW_SUBTITLE

// @f4 0x142bc85d0
namespace ns_atexit_HUDCRC32_HDT_UPDATE_HUD_OPACITY {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char HUDCRC32_HDT_UPDATE_HUD_OPACITY;
void BSFixedString_dtor(void *object);

void atexit_HUDCRC32_HDT_UPDATE_HUD_OPACITY() { BSFixedString_dtor(&HUDCRC32_HDT_UPDATE_HUD_OPACITY); }
}   // namespace ns_atexit_HUDCRC32_HDT_UPDATE_HUD_OPACITY
