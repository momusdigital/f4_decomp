// Functions of bsscript/BSScriptInternalVirtualMachine in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include "BSSpinLock.h"
#include <intrin.h>

// @f4 0x14274c550  bsscript/BSScriptInternalVirtualMachine.cpp:4669
// Builds the text of the object behind the context.  src: reasoned name
struct SourceVTable {
    void* unknown[1];
    void (*GetText)(void* self, class BSFixedString* text);  // 0x08
};

// A one-pointer string value.  src: reasoned name
class BSFixedString {
public:
    BSFixedString& operator=(const char* text) throw();
    ~BSFixedString() throw();

    void* data;
};

// Initialises an empty string.  src: reasoned name
extern "C" void BSFixedString_ctor(BSFixedString* self);

// Returns the string characters.  src: reasoned name
extern "C" char* BSFixedString_QString(BSFixedString* self);

// Formats the text into the buffer.  src: reasoned name
extern "C" void BSScript_FormatError_BSScriptErrorLogger(const char* text, int32_t index, char* buffer, int32_t size);

// The object whose text is built.  src: reasoned name
struct Source {
    SourceVTable* vtable;  // 0x00
};

// The context: the object and the index that goes with it.  src: reasoned name
struct Context {
    Source* source;   // 0x00
    int32_t* index;   // 0x08
};

// Builds the display text of the object.  src: reasoned name
void Context_BuildText(Context* self, BSFixedString* arsError)
{
    BSFixedString temp;
    BSFixedString_ctor(&temp);

    self->source->vtable->GetText(self->source, &temp);

    const char* text = BSFixedString_QString(&temp);
    char serrorText[0x400];
    BSScript_FormatError_BSScriptErrorLogger(text, *self->index, serrorText, 0x400);

    *arsError = serrorText;
}
