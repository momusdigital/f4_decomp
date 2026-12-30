#include "f4_common.h"

// Placement new is used only to run a constructor on a pre-existing global object.
inline void* operator new(size_t, void* place) { return place; }
inline void operator delete(void*, void*) {}

// A BSFixedString is a single pointer to the interned, reference-counted text.
class BSFixedString {
public:
    const char* text;
    __declspec(nothrow) BSFixedString(const char* s);
    __declspec(nothrow) BSFixedString& operator=(const char* s);
};

int FormatTextBuffer(char* buffer, unsigned __int64 size, const char* format, ...);

extern "C" {
extern BSFixedString BSFixedString_QEmptyString_empty;
extern int BSFixedString_QEmptyString_local_static_guard;
extern const char str_empty[];
extern char atexit_BSFixedString_QEmptyString_empty;
int atexit_atonexit(char* registry);
BSFixedString& BSFixedString_operator_assign(BSFixedString& target, const BSFixedString& source);
}

// The argument supplied to the message generator: a pointer to a holder whose
// first field points at the structure holding the maximum chain length.
struct ChainSettings {
    unsigned int maxChainLength;
};
struct MessageFunctor {
    ChainSettings* settings;
};

// src: RTTI owner ?$CachedErrorMessageImpl@V<lambda_7e875a23bccc241edab49fff33e92007>@@@Internal@BSScript,
// virtual function slot 1 (GetErrorMessage).
namespace BSScript {
namespace Internal {

struct CachedErrorMessageImpl_lambda7e875a23 {
    void* vtable;
    MessageFunctor* functor;
    BSFixedString cachedMessage;

    BSFixedString& GetErrorMessage(BSFixedString& result);
};

BSFixedString& CachedErrorMessageImpl_lambda7e875a23::GetErrorMessage(BSFixedString& arMessage)
{
    const int guard = BSFixedString_QEmptyString_local_static_guard;
    if ((guard & 1) == 0) {
        BSFixedString_QEmptyString_local_static_guard = guard | 1;
        new (&BSFixedString_QEmptyString_empty) BSFixedString(str_empty);
        atexit_atonexit(&atexit_BSFixedString_QEmptyString_empty);
    }

    if (cachedMessage.text == BSFixedString_QEmptyString_empty.text) {
        char formatted[1024];
        FormatTextBuffer(formatted, sizeof(formatted),
                         "Limiting max chain length to %u - %u is too large",
                         128u, functor->settings->maxChainLength);
        cachedMessage = formatted;
    }

    return BSFixedString_operator_assign(arMessage, cachedMessage);
}

} // namespace Internal
} // namespace BSScript
