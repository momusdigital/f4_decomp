#include "f4_common.h"
inline void* operator new(size_t, void* aPlace) { return aPlace; }
inline void operator delete(void*, void*) {}

// Lazily-named animation event.  src: string "IMovementSetSprinting"
struct BSFixedString {
    __declspec(nothrow) BSFixedString(const char* text);
};

extern "C" {
extern BSFixedString IMovementSetSprinting_QClassType_typeString;
extern int IMovementSetSprinting_QClassType_local_static_guard;
extern char atexit_IMovementSetSprinting_QClassType_typeString;
__declspec(nothrow) void atexit_atonexit(char* aRegistry);
}

struct MovementControllerAI {
    virtual void onUnused0() = 0;
    virtual void onUnused1() = 0;
    virtual void onEvent(BSFixedString& aName) = 0;
};

void MovementControllerAI_GetInterface_IMovementSetSprinting_MovementControllerNPC_2(MovementControllerAI* self)
{
    const int guard = IMovementSetSprinting_QClassType_local_static_guard;
    if ((guard & 1) == 0) {
        IMovementSetSprinting_QClassType_local_static_guard = guard | 1;
        new (&IMovementSetSprinting_QClassType_typeString) BSFixedString("IMovementSetSprinting");
        atexit_atonexit(&atexit_IMovementSetSprinting_QClassType_typeString);
    }
    self->onEvent(IMovementSetSprinting_QClassType_typeString);
}