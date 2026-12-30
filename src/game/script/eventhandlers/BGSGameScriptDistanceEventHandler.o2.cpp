// Functions of game/script/eventhandlers/BGSGameScriptDistanceEventHandler in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "MemoryManager.h"
#include <functional>
#include <utility>
#include <new>

// @f4 0x14147ece0  bsscript/BSScriptErrorLogger.h:164
// BSFixedString: one pooled string pointer; equality compares the pointers.  src: symbol map (ctor/operator= names)
class BSFixedString {
public:
    BSFixedString(const char* string);
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();
    BSFixedString& operator=(const char* string);
    bool operator==(const BSFixedString& other) const { return data == other.data; }
    const char* data;
};

int FormatTextBuffer(char* buffer, size_t bufferSize, const char* format, ...);
extern void BSFixedString_operator_assign(BSFixedString* out, const BSFixedString* source);
extern "C" int atexit_atonexit(void (*function)());
void atexit_BSFixedString_QEmptyString_empty();
extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern BSFixedString BSFixedString_QEmptyString_empty;
extern const char str_empty[];
extern const char str_Object_with_save_ID_0x_016I64X_is_missin_12[];

// Lazily formatted script error message, cached in a BSFixedString.  src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda_7bc3597ff58c6b9197f232777dc06e11>
class CachedErrorMessage {
public:
    void GetMessage(BSFixedString* out);
    void* vtable;
    const uint64_t** capture;
    BSFixedString message;
};

// src: RTTI (virtual slot 1 of CachedErrorMessageImpl<lambda_7bc3597f...>; format "Object with save ID 0x%016I64X is missing, ...")
void CachedErrorMessage::GetMessage(BSFixedString* arMessage)
{
    if (!(BSFixedString_QEmptyString_local_static_guard & 1)) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_QEmptyString_empty.BSFixedString::BSFixedString(str_empty);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty);
    }
    if (message == BSFixedString_QEmptyString_empty) {
        char buffer[0x400];
        FormatTextBuffer(buffer, 0x400, str_Object_with_save_ID_0x_016I64X_is_missin_12, **capture);
        message = buffer;
    }
    BSFixedString_operator_assign(arMessage, &message);
}
