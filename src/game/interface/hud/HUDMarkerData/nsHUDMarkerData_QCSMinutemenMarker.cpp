#include "f4_common.h"
inline void* operator new(size_t, void* aPlace) { return aPlace; }
inline void operator delete(void*, void*) {}

// Marker object created once and registered.  src: string "MinutemenMarker".
struct _BSFixedStringCS_ctor_char {
    __declspec(nothrow) _BSFixedStringCS_ctor_char(const char* name);
    const char* name;
};

extern "C" {
extern _BSFixedStringCS_ctor_char MinutemenMarkerStr;
extern int S79_HUDMarkerData;
extern char atexit_nsHUDMarkerData_QCSMinutemenMarker_MinutemenMarkerStr;
__declspec(nothrow) void atexit_atonexit(char* aRegistry);
}

_BSFixedStringCS_ctor_char& GetMinutemenMarker()
{
    const int guard = S79_HUDMarkerData;
    if ((guard & 1) == 0) {
        S79_HUDMarkerData = guard | 1;
        new (&MinutemenMarkerStr) _BSFixedStringCS_ctor_char("MinutemenMarker");
        atexit_atonexit(&atexit_nsHUDMarkerData_QCSMinutemenMarker_MinutemenMarkerStr);
    }
    return MinutemenMarkerStr;
}
