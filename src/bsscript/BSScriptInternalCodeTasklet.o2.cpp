// Functions of bsscript/BSScriptInternalCodeTasklet in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <new>
#include "BSFixedString.h"
#include <utility>
#include <intrin.h>
#include "MemoryManager.h"
#include "shared/FixedString.h"
#include "shared/MessageObject.h"
#include "shared/StringHandle.h"

// @f4 0x142784e90  bsscript/BSScriptErrorLogger.h:164
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_231cc2d7_GetErrorMsg {
extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern StringHandle BSFixedString_QEmptyString_empty;
extern char str_empty;
extern void atexit_BSFixedString_QEmptyString_empty_address();

void BSFixedString_ctor_char(StringHandle* handle, const char* text);
void atexit_atonexit(void (*function)());
void BSScriptInternalCodeTasklet_lambda_231cc2d7_operator_call(void* owner, StringHandle* name);
void* BSFixedString_operator_assign(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* BSScript_Internal_CachedErrorMessageImpl_lambda_231cc2d7_GetErrorMsg(MessageObject* object, void* arMessage)
{
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, &str_empty);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty_address);
    }
    if (object->name.field_0 == BSFixedString_QEmptyString_empty.field_0) {
        BSScriptInternalCodeTasklet_lambda_231cc2d7_operator_call(object->owner, &object->name);
    }
    return BSFixedString_operator_assign(arMessage, &object->name);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_231cc2d7_GetErrorMsg

// @f4 0x142784f10  bsscript/BSScriptErrorLogger.h:164
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_2694ca28_GetErrorMsg {
struct CodeTasklet {
    void* field_00;
    void* field_08;
    void* pStack;
};

struct NameHolder {
    CodeTasklet* context;
};

struct MessageObject {
    void* vtable;
    NameHolder* holder;
    FixedString message;
};

extern FixedString BSFixedString_QEmptyString_empty;
extern unsigned int BSFixedString_QEmptyString_local_static_guard;
extern char str_empty;
extern char str_Cannot_remove_values_from_an_array_with;
void BSFixedString_ctor_char(FixedString* string, const char* text);
void atexit_BSFixedString_QEmptyString_empty();
int atexit_atonexit(void (*function)());
void BSFixedString_operator_shl(FixedString* destination, const char* text);
FixedString* BSFixedString_operator_assign(FixedString* destination, FixedString* source);
void BSScript_FormatError_Stack(void* sink, const char* format, int count, char* buffer, int size);

// Builds a cached text on first use, formats the object's message if it is still the default, and copies it to the result.
FixedString* BSScript_Internal_CachedErrorMessageImpl_lambda_2694ca28_GetErrorMsg(MessageObject* cached, FixedString* arMessage)
{
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, &str_empty);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty);
    }
    if (cached->message.data == BSFixedString_QEmptyString_empty.data) {
        char buffer[1024];
        BSScript_FormatError_Stack(cached->holder->context->pStack, &str_Cannot_remove_values_from_an_array_with, 2, buffer, 1024);
        BSFixedString_operator_shl(&cached->message, buffer);
    }
    return BSFixedString_operator_assign(arMessage, &cached->message);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_2694ca28_GetErrorMsg

// @f4 0x142784fc0  bsscript/BSScriptErrorLogger.h:164
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_2a657124_GetErrorMsg {
struct InternedText;

struct BSFixedString
{
    const InternedText* pData;
};

struct ErrorFormatter;
struct ScriptExecutionState;

struct ScriptErrorContext
{
    virtual ~ScriptErrorContext();
    ScriptExecutionState* state;
    ErrorFormatter* formatter;
};

extern BSFixedString BSFixedString_QEmptyString_empty;
extern uint32_t BSFixedString_QEmptyString_local_static_guard;

void BSFixedString_ctor_char(BSFixedString* destination, const char* text);
BSFixedString* BSFixedString_operator_assign(BSFixedString* destination, const BSFixedString* source);
void BSScript_FormatError_Stack(ErrorFormatter* formatter, const char* message, int32_t severity, char* buffer, uint32_t capacity);
void BSFixedString_operator_shl(BSFixedString* destination, const char* text);
void atexit_BSFixedString_QEmptyString_empty();
int atexit_atonexit(void (*cleanup)());

inline const BSFixedString& EmptyMessage()
{
    const uint32_t initialized = 1;
    if (!(BSFixedString_QEmptyString_local_static_guard & initialized))
    {
        BSFixedString_QEmptyString_local_static_guard |= initialized;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, "");
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty);
    }
    return BSFixedString_QEmptyString_empty;
}

struct CachedErrorMessage
{
    virtual ~CachedErrorMessage();
    ScriptErrorContext* const* context;
    BSFixedString message;

    BSFixedString* BSScript_Internal_CachedErrorMessageImpl_lambda_2a657124_GetErrorMsg(BSFixedString* output);
};

BSFixedString* CachedErrorMessage::BSScript_Internal_CachedErrorMessageImpl_lambda_2a657124_GetErrorMsg(BSFixedString* arMessage)
{
    if (message.pData == EmptyMessage().pData)
    {
        char buffer[1024];
        BSScript_FormatError_Stack((*context)->formatter, "Cannot add values to an array with a negative or zero count", 2, buffer, sizeof(buffer));
        BSFixedString_operator_shl(&message, buffer);
    }

    return BSFixedString_operator_assign(arMessage, &message);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_2a657124_GetErrorMsg

// @f4 0x142785070  bsscript/BSScriptErrorLogger.h:164
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_31d42345_GetErrorMsg {
struct CodeTasklet {
    void* field_00;
    void* field_08;
    void* pStack;
};

struct NameHolder {
    CodeTasklet* context;
};

struct MessageObject {
    void* vtable;
    NameHolder* holder;
    FixedString message;
};

extern FixedString BSFixedString_QEmptyString_empty;
extern unsigned int BSFixedString_QEmptyString_local_static_guard;
extern char str_empty;
extern char str_Cannot_create_a_struct_into_a_non_struct;
void BSFixedString_ctor_char(FixedString* string, const char* text);
void atexit_BSFixedString_QEmptyString_empty();
int atexit_atonexit(void (*function)());
void BSFixedString_operator_shl(FixedString* destination, const char* text);
FixedString* BSFixedString_operator_assign(FixedString* destination, FixedString* source);
void BSScript_FormatError_Stack(void* sink, const char* format, int count, char* buffer, int size);

// Builds a cached text on first use, formats the object's message if it is still the default, and copies it to the result.
FixedString* BSScript_Internal_CachedErrorMessageImpl_lambda_31d42345_GetErrorMsg(MessageObject* cached, FixedString* arMessage)
{
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, &str_empty);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty);
    }
    if (cached->message.data == BSFixedString_QEmptyString_empty.data) {
        char buffer[1024];
        BSScript_FormatError_Stack(cached->holder->context->pStack, &str_Cannot_create_a_struct_into_a_non_struct, 2, buffer, 1024);
        BSFixedString_operator_shl(&cached->message, buffer);
    }
    return BSFixedString_operator_assign(arMessage, &cached->message);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_31d42345_GetErrorMsg

// @f4 0x142785120  bsscript/BSScriptErrorLogger.h:164
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_37c06a68_GetErrorMsg {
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

struct ErrorMessageSource {
    void* unk00;
    void* unk08;
    void* translator;
};

extern void BSScript_FormatError_Stack(void* translator, const char* key, int flags, char* buffer, int bufferSize);
extern void BSFixedString_operator_assign(BSFixedString* out, const BSFixedString* source);
extern "C" int atexit_atonexit(void (*function)());
void atexit_BSFixedString_QEmptyString_empty_address();
extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern BSFixedString BSFixedString_QEmptyString_empty;
extern const char str_empty[];

// Lazily translated error message, cached in a BSFixedString.  src: reasoned name (string literal below)
class CachedErrorMessage {
public:
    void GetMessage(BSFixedString* out);
    void* vtable;
    ErrorMessageSource** source;
    BSFixedString message;
};

// src: reasoned name ("Boolean values cannot be greater than another")
void CachedErrorMessage::GetMessage(BSFixedString* arMessage)
{
    if (!(BSFixedString_QEmptyString_local_static_guard & 1)) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_QEmptyString_empty.BSFixedString::BSFixedString(str_empty);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty_address);
    }
    if (message == BSFixedString_QEmptyString_empty) {
        char buffer[0x400];
        BSScript_FormatError_Stack((*source)->translator, "Boolean values cannot be greater than another", 2, buffer, 0x400);
        message = buffer;
    }
    BSFixedString_operator_assign(arMessage, &message);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_37c06a68_GetErrorMsg

// @f4 0x1427851d0  bsscript/BSScriptErrorLogger.h:164
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_38168a79_GetErrorMsg {
extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern StringHandle BSFixedString_QEmptyString_empty;
extern char str_empty;
extern void atexit_BSFixedString_QEmptyString_empty_address();

void BSFixedString_ctor_char(StringHandle* handle, const char* text);
void atexit_atonexit(void (*function)());
void BSScriptInternalCodeTasklet_lambda_38168a79_operator_call(void* owner, StringHandle* name);
void* BSFixedString_operator_assign(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* BSScript_Internal_CachedErrorMessageImpl_lambda_38168a79_GetErrorMsg(MessageObject* object, void* arMessage)
{
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, &str_empty);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty_address);
    }
    if (object->name.field_0 == BSFixedString_QEmptyString_empty.field_0) {
        BSScriptInternalCodeTasklet_lambda_38168a79_operator_call(object->owner, &object->name);
    }
    return BSFixedString_operator_assign(arMessage, &object->name);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_38168a79_GetErrorMsg

// @f4 0x142785250  bsscript/BSScriptErrorLogger.h:164
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_3961a85e_GetErrorMsg {
extern const unsigned char str_empty[];   // string data the shared empty name is built from
extern const char str_Array_remove_count_must_be_an_integer[];            // "Array remove count must be an integer"
extern unsigned BSFixedString_QEmptyString_local_static_guard;                // one-time-initialization guard of the shared empty name

// A script string: one handle to a reference-counted character buffer. // src: CommonLibF4
class BSFixedString
{
public:
	const char* _data;
};

extern BSFixedString BSFixedString_QEmptyString_empty;           // the shared empty script string

// The script call stack that holds the operands of the failed comparison. // src: PDB 1.10.155
class BSScriptStack;

// The tasklet the failing comparison ran in. // src: PDB 1.10.155
struct CodeTasklet
{
	void* vfptr;                 // +0x00
	void* pad08;                 // +0x08
	BSScriptStack* pStack;       // +0x10 the tasklet's call stack
};

// The lambda the message template captured: it keeps the tasklet. // src: PDB 1.10.155
struct StackErrorReporter
{
	CodeTasklet* __this;       // +0x00 the captured tasklet
};

// A script error message formatted on first use and cached afterwards. // src: PDB 1.10.155
struct CachedArrayErrorMessage
{
	void* vfptr;                 // +0x00 ICachedErrorMessage's vtable
	StackErrorReporter* Functor; // +0x08
	BSFixedString sCachedValue;  // +0x10
};

void BSFixedString_ctor_char(BSFixedString* apString, const unsigned char* apSource);  // BSFixedString::BSFixedString
void BSFixedString_operator_shl(BSFixedString* apString, const char* apText);            // BSFixedString::operator<<
void BSFixedString_operator_assign(BSFixedString* apTarget, const BSFixedString* arSource); // BSFixedString::operator=
void BSScript_FormatError_Stack(BSScriptStack* apStack, const char* apFormat, int aeSeverity,
	char* apBuffer, unsigned int auiBufferSize);                            // BSScript::FormatError
void atexit_atonexit(void (*apCallback)(void));                               // atexit
void atexit_BSFixedString_QEmptyString_empty();                                                       // dynamic atexit destructor for 'empty'

// CachedErrorMessageImpl<lambda>::GetErrorMsg // src: PDB 1.10.155
// Formats the array-remove error the first time it is asked and caches the text.
void BSScript_Internal_CachedErrorMessageImpl_lambda_3961a85e_GetErrorMsg(CachedArrayErrorMessage* apError, BSFixedString* arMessage)
{
	if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0)
	{
		BSFixedString_QEmptyString_local_static_guard |= 1;
		BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, str_empty);
		atexit_atonexit(atexit_BSFixedString_QEmptyString_empty);
	}

	{
		char apOut[1024];

		if (apError->sCachedValue._data == BSFixedString_QEmptyString_empty._data)
		{
			BSScript_FormatError_Stack(apError->Functor->__this->pStack, str_Array_remove_count_must_be_an_integer, 2, apOut, 0x400);
			BSFixedString_operator_shl(&apError->sCachedValue, apOut);
		}
	}

	return BSFixedString_operator_assign(arMessage, &apError->sCachedValue);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_3961a85e_GetErrorMsg

// @f4 0x142785300  bsscript/BSScriptErrorLogger.h:164
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_3b3fc679_GetErrorMsg {
extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern StringHandle BSFixedString_QEmptyString_empty;
extern char str_empty;
extern void atexit_BSFixedString_QEmptyString_empty_address();

void BSFixedString_ctor_char(StringHandle* handle, const char* text);
void atexit_atonexit(void (*function)());
void BSScriptInternalCodeTasklet_lambda_3b3fc679_operator_call(void* owner, StringHandle* name);
void* BSFixedString_operator_assign(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* BSScript_Internal_CachedErrorMessageImpl_lambda_3b3fc679_GetErrorMsg(MessageObject* object, void* arMessage)
{
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, &str_empty);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty_address);
    }
    if (object->name.field_0 == BSFixedString_QEmptyString_empty.field_0) {
        BSScriptInternalCodeTasklet_lambda_3b3fc679_operator_call(object->owner, &object->name);
    }
    return BSFixedString_operator_assign(arMessage, &object->name);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_3b3fc679_GetErrorMsg

// @f4 0x142785380  bsscript/BSScriptErrorLogger.h:164
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_3d8bdbfe_GetErrorMsg {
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

struct ErrorMessageSource {
    void* unk00;
    void* unk08;
    void* translator;
};

extern void BSScript_FormatError_Stack(void* translator, const char* key, int flags, char* buffer, int bufferSize);
extern void BSFixedString_operator_assign(BSFixedString* out, const BSFixedString* source);
extern "C" int atexit_atonexit(void (*function)());
void atexit_BSFixedString_QEmptyString_empty_address();
extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern BSFixedString BSFixedString_QEmptyString_empty;
extern const char str_empty[];

// Lazily translated error message, cached in a BSFixedString.  src: reasoned name (string literal below)
class CachedErrorMessage {
public:
    void GetMessage(BSFixedString* out);
    void* vtable;
    ErrorMessageSource** source;
    BSFixedString message;
};

// src: reasoned name ("Struct values cannot be less than another")
void CachedErrorMessage::GetMessage(BSFixedString* arMessage)
{
    if (!(BSFixedString_QEmptyString_local_static_guard & 1)) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_QEmptyString_empty.BSFixedString::BSFixedString(str_empty);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty_address);
    }
    if (message == BSFixedString_QEmptyString_empty) {
        char buffer[0x400];
        BSScript_FormatError_Stack((*source)->translator, "Struct values cannot be less than another", 2, buffer, 0x400);
        message = buffer;
    }
    BSFixedString_operator_assign(arMessage, &message);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_3d8bdbfe_GetErrorMsg

// @f4 0x142785430  bsscript/BSScriptErrorLogger.h:164
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_3ec8a23c_GetErrorMsg {
struct CodeTasklet {
    void* field_00;
    void* field_08;
    void* pStack;
};

struct NameHolder {
    CodeTasklet* context;
};

struct MessageObject {
    void* vtable;
    NameHolder* holder;
    FixedString message;
};

extern FixedString BSFixedString_QEmptyString_empty;
extern unsigned int BSFixedString_QEmptyString_local_static_guard;
extern char str_empty;
extern char str_Variable_isn_t_a_struct_and_therefore_ha;
void BSFixedString_ctor_char(FixedString* string, const char* text);
void atexit_BSFixedString_QEmptyString_empty();
int atexit_atonexit(void (*function)());
void BSFixedString_operator_shl(FixedString* destination, const char* text);
FixedString* BSFixedString_operator_assign(FixedString* destination, FixedString* source);
void BSScript_FormatError_Stack(void* sink, const char* format, int count, char* buffer, int size);

// Builds a cached text on first use, formats the object's message if it is still the default, and copies it to the result.
FixedString* BSScript_Internal_CachedErrorMessageImpl_lambda_3ec8a23c_GetErrorMsg(MessageObject* cached, FixedString* arMessage)
{
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, &str_empty);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty);
    }
    if (cached->message.data == BSFixedString_QEmptyString_empty.data) {
        char buffer[1024];
        BSScript_FormatError_Stack(cached->holder->context->pStack, &str_Variable_isn_t_a_struct_and_therefore_ha, 2, buffer, 1024);
        BSFixedString_operator_shl(&cached->message, buffer);
    }
    return BSFixedString_operator_assign(arMessage, &cached->message);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_3ec8a23c_GetErrorMsg

// @f4 0x1427854e0  bsscript/BSScriptErrorLogger.h:164
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_5442fb5b_GetErrorMsg {
extern int BSFixedString_QEmptyString_local_static_guard;
extern BSFixedString BSFixedString_QEmptyString_empty;
extern char str_empty[];
extern char atexit_BSFixedString_QEmptyString_empty_address[];

void BSFixedString_ctor_char(BSFixedString* object, const char* text);
void BSFixedString_operator_shl(BSFixedString* object, const char* text);
BSFixedString& BSFixedString_operator_assign(BSFixedString* destination, const BSFixedString* source);
void atexit_atonexit(void* destructor);
void BSScript_FormatError_Stack(void* formatter, const char* reason, int kind, char* buffer, int size);

struct CodeTasklet {
    char pad[0x10];
    void* pStack;
};

struct MessageOuter {
    CodeTasklet* inner;
};

struct CachedErrorMessage {
    void* vtable;
    MessageOuter* outer;
    BSFixedString cachedMessage;
};

BSFixedString& BSScript_Internal_CachedErrorMessageImpl_lambda_5442fb5b_GetErrorMsg(CachedErrorMessage* self, BSFixedString& arMessage)
{
    int initialized = BSFixedString_QEmptyString_local_static_guard;
    if (!(initialized & 1)) {
        BSFixedString_QEmptyString_local_static_guard = initialized | 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, str_empty);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty_address);
    }
    if (self->cachedMessage.pData == BSFixedString_QEmptyString_empty.pData) {
        char buffer[0x400];
        MessageOuter* outer = self->outer;
        CodeTasklet* inner = outer->inner;
        BSScript_FormatError_Stack(inner->pStack, "Struct variable name must be a string", 2, buffer, 0x400);
        BSFixedString_operator_shl(&self->cachedMessage, buffer);
    }
    return BSFixedString_operator_assign(&arMessage, &self->cachedMessage);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_5442fb5b_GetErrorMsg

// @f4 0x142785590  bsscript/BSScriptErrorLogger.h:164
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_55b0c554_GetErrorMsg {
struct CodeTasklet {
    void* field_00;
    void* field_08;
    void* pStack;
};

struct NameHolder {
    CodeTasklet* context;
};

struct MessageObject {
    void* vtable;
    NameHolder* holder;
    FixedString message;
};

extern FixedString BSFixedString_QEmptyString_empty;
extern unsigned int BSFixedString_QEmptyString_local_static_guard;
extern char str_empty;
extern char str_Cannot_access_a_member_variable_of_a_non;
void BSFixedString_ctor_char(FixedString* string, const char* text);
void atexit_BSFixedString_QEmptyString_empty();
int atexit_atonexit(void (*function)());
void BSFixedString_operator_shl(FixedString* destination, const char* text);
FixedString* BSFixedString_operator_assign(FixedString* destination, FixedString* source);
void BSScript_FormatError_Stack(void* sink, const char* format, int count, char* buffer, int size);

// Builds a cached text on first use, formats the object's message if it is still the default, and copies it to the result.
FixedString* BSScript_Internal_CachedErrorMessageImpl_lambda_55b0c554_GetErrorMsg(MessageObject* cached, FixedString* arMessage)
{
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, &str_empty);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty);
    }
    if (cached->message.data == BSFixedString_QEmptyString_empty.data) {
        char buffer[1024];
        BSScript_FormatError_Stack(cached->holder->context->pStack, &str_Cannot_access_a_member_variable_of_a_non, 2, buffer, 1024);
        BSFixedString_operator_shl(&cached->message, buffer);
    }
    return BSFixedString_operator_assign(arMessage, &cached->message);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_55b0c554_GetErrorMsg

// @f4 0x142785640  bsscript/BSScriptErrorLogger.h:164
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_5752f5e0_GetErrorMsg {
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

struct ErrorMessageSource {
    void* unk00;
    void* unk08;
    void* translator;
};

extern void BSScript_FormatError_Stack(void* translator, const char* key, int flags, char* buffer, int bufferSize);
extern void BSFixedString_operator_assign(BSFixedString* out, const BSFixedString* source);
extern "C" int atexit_atonexit(void (*function)());
void atexit_BSFixedString_QEmptyString_empty_address();
extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern BSFixedString BSFixedString_QEmptyString_empty;
extern const char str_empty[];

// Lazily translated error message, cached in a BSFixedString.  src: reasoned name (string literal below)
class CachedErrorMessage {
public:
    void GetMessage(BSFixedString* out);
    void* vtable;
    ErrorMessageSource** source;
    BSFixedString message;
};

// src: reasoned name ("Boolean values cannot be less than another")
void CachedErrorMessage::GetMessage(BSFixedString* arMessage)
{
    if (!(BSFixedString_QEmptyString_local_static_guard & 1)) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_QEmptyString_empty.BSFixedString::BSFixedString(str_empty);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty_address);
    }
    if (message == BSFixedString_QEmptyString_empty) {
        char buffer[0x400];
        BSScript_FormatError_Stack((*source)->translator, "Boolean values cannot be less than another", 2, buffer, 0x400);
        message = buffer;
    }
    BSFixedString_operator_assign(arMessage, &message);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_5752f5e0_GetErrorMsg

// @f4 0x1427856f0  bsscript/BSScriptErrorLogger.h:164
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_59e0bd90_GetErrorMsg {
extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern StringHandle BSFixedString_QEmptyString_empty;
extern char str_empty;
extern void atexit_BSFixedString_QEmptyString_empty_address();

void BSFixedString_ctor_char(StringHandle* handle, const char* text);
void atexit_atonexit(void (*function)());
void BSScriptInternalCodeTasklet_lambda_59e0bd90_operator_call(void* owner, StringHandle* name);
void* BSFixedString_operator_assign(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* BSScript_Internal_CachedErrorMessageImpl_lambda_59e0bd90_GetErrorMsg(MessageObject* object, void* arMessage)
{
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, &str_empty);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty_address);
    }
    if (object->name.field_0 == BSFixedString_QEmptyString_empty.field_0) {
        BSScriptInternalCodeTasklet_lambda_59e0bd90_operator_call(object->owner, &object->name);
    }
    return BSFixedString_operator_assign(arMessage, &object->name);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_59e0bd90_GetErrorMsg

// @f4 0x142785770  bsscript/BSScriptErrorLogger.h:164
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_65e3ac93_GetErrorMsg {
struct InternedText;

struct BSFixedString
{
    const InternedText* pData;
};

struct ErrorFormatter;
struct ScriptExecutionState;

struct ScriptErrorContext
{
    virtual ~ScriptErrorContext();
    ScriptExecutionState* state;
    ErrorFormatter* formatter;
};

extern BSFixedString BSFixedString_QEmptyString_empty;
extern uint32_t BSFixedString_QEmptyString_local_static_guard;

void BSFixedString_ctor_char(BSFixedString* destination, const char* text);
BSFixedString* BSFixedString_operator_assign(BSFixedString* destination, const BSFixedString* source);
void BSScript_FormatError_Stack(ErrorFormatter* formatter, const char* message, int32_t severity, char* buffer, uint32_t capacity);
void BSFixedString_operator_shl(BSFixedString* destination, const char* text);
void atexit_BSFixedString_QEmptyString_empty();
int atexit_atonexit(void (*cleanup)());

inline const BSFixedString& EmptyMessage()
{
    const uint32_t initialized = 1;
    if (!(BSFixedString_QEmptyString_local_static_guard & initialized))
    {
        BSFixedString_QEmptyString_local_static_guard |= initialized;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, "");
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty);
    }
    return BSFixedString_QEmptyString_empty;
}

struct CachedErrorMessage
{
    virtual ~CachedErrorMessage();
    ScriptErrorContext* const* context;
    BSFixedString message;

    BSFixedString* BSScript_Internal_CachedErrorMessageImpl_lambda_65e3ac93_GetErrorMsg(BSFixedString* output);
};

BSFixedString* CachedErrorMessage::BSScript_Internal_CachedErrorMessageImpl_lambda_65e3ac93_GetErrorMsg(BSFixedString* arMessage)
{
    if (message.pData == EmptyMessage().pData)
    {
        char buffer[1024];
        BSScript_FormatError_Stack((*context)->formatter, "Arrays cannot be greater than another", 2, buffer, sizeof(buffer));
        BSFixedString_operator_shl(&message, buffer);
    }

    return BSFixedString_operator_assign(arMessage, &message);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_65e3ac93_GetErrorMsg

// @f4 0x142785820  bsscript/BSScriptErrorLogger.h:164
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_6cc2429a_GetErrorMsg {
struct CodeTasklet {
    void* field_00;
    void* field_08;
    void* pStack;
};

struct NameHolder {
    CodeTasklet* context;
};

struct MessageObject {
    void* vtable;
    NameHolder* holder;
    FixedString message;
};

extern FixedString BSFixedString_QEmptyString_empty;
extern unsigned int BSFixedString_QEmptyString_local_static_guard;
extern char str_empty;
extern char str_Cannot_create_an_array_into_a_non_array;
void BSFixedString_ctor_char(FixedString* string, const char* text);
void atexit_BSFixedString_QEmptyString_empty();
int atexit_atonexit(void (*function)());
void BSFixedString_operator_shl(FixedString* destination, const char* text);
FixedString* BSFixedString_operator_assign(FixedString* destination, FixedString* source);
void BSScript_FormatError_Stack(void* sink, const char* format, int count, char* buffer, int size);

// Builds a cached text on first use, formats the object's message if it is still the default, and copies it to the result.
FixedString* BSScript_Internal_CachedErrorMessageImpl_lambda_6cc2429a_GetErrorMsg(MessageObject* cached, FixedString* arMessage)
{
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, &str_empty);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty);
    }
    if (cached->message.data == BSFixedString_QEmptyString_empty.data) {
        char buffer[1024];
        BSScript_FormatError_Stack(cached->holder->context->pStack, &str_Cannot_create_an_array_into_a_non_array, 2, buffer, 1024);
        BSFixedString_operator_shl(&cached->message, buffer);
    }
    return BSFixedString_operator_assign(arMessage, &cached->message);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_6cc2429a_GetErrorMsg

// @f4 0x1427858d0  bsscript/BSScriptErrorLogger.h:164
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_713d9943_GetErrorMsg {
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

struct ErrorMessageSource {
    void* unk00;
    void* unk08;
    void* translator;
};

extern void BSScript_FormatError_Stack(void* translator, const char* key, int flags, char* buffer, int bufferSize);
extern void BSFixedString_operator_assign(BSFixedString* out, const BSFixedString* source);
extern "C" int atexit_atonexit(void (*function)());
void atexit_BSFixedString_QEmptyString_empty_address();
extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern BSFixedString BSFixedString_QEmptyString_empty;
extern const char str_empty[];

// Lazily translated error message, cached in a BSFixedString.  src: reasoned name (string literal below)
class CachedErrorMessage {
public:
    void GetMessage(BSFixedString* out);
    void* vtable;
    ErrorMessageSource** source;
    BSFixedString message;
};

// src: reasoned name ("Array remove position must be an integer")
void CachedErrorMessage::GetMessage(BSFixedString* arMessage)
{
    if (!(BSFixedString_QEmptyString_local_static_guard & 1)) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_QEmptyString_empty.BSFixedString::BSFixedString(str_empty);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty_address);
    }
    if (message == BSFixedString_QEmptyString_empty) {
        char buffer[0x400];
        BSScript_FormatError_Stack((*source)->translator, "Array remove position must be an integer", 2, buffer, 0x400);
        message = buffer;
    }
    BSFixedString_operator_assign(arMessage, &message);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_713d9943_GetErrorMsg

// @f4 0x142785980  bsscript/BSScriptErrorLogger.h:164
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_71627b81_GetErrorMsg {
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

struct ErrorMessageSource {
    void* unk00;
    void* unk08;
    void* translator;
};

extern void BSScript_FormatError_Stack(void* translator, const char* key, int flags, char* buffer, int bufferSize);
extern void BSFixedString_operator_assign(BSFixedString* out, const BSFixedString* source);
extern "C" int atexit_atonexit(void (*function)());
void atexit_BSFixedString_QEmptyString_empty_address();
extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern BSFixedString BSFixedString_QEmptyString_empty;
extern const char str_empty[];

// Lazily translated error message, cached in a BSFixedString.  src: reasoned name (string literal below)
class CachedErrorMessage {
public:
    void GetMessage(BSFixedString* out);
    void* vtable;
    ErrorMessageSource** source;
    BSFixedString message;
};

// src: reasoned name ("Variable isn't an array and cannot be searched")
void CachedErrorMessage::GetMessage(BSFixedString* arMessage)
{
    if (!(BSFixedString_QEmptyString_local_static_guard & 1)) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_QEmptyString_empty.BSFixedString::BSFixedString(str_empty);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty_address);
    }
    if (message == BSFixedString_QEmptyString_empty) {
        char buffer[0x400];
        BSScript_FormatError_Stack((*source)->translator, "Variable isn't an array and cannot be searched", 2, buffer, 0x400);
        message = buffer;
    }
    BSFixedString_operator_assign(arMessage, &message);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_71627b81_GetErrorMsg

// @f4 0x142785a30  bsscript/BSScriptErrorLogger.h:164
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_732bf4c6_GetErrorMsg {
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

struct ErrorMessageSource {
    void* unk00;
    void* unk08;
    void* translator;
};

extern void BSScript_FormatError_Stack(void* translator, const char* key, int flags, char* buffer, int bufferSize);
extern void BSFixedString_operator_assign(BSFixedString* out, const BSFixedString* source);
extern "C" int atexit_atonexit(void (*function)());
void atexit_BSFixedString_QEmptyString_empty_address();
extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern BSFixedString BSFixedString_QEmptyString_empty;
extern const char str_empty[];

// Lazily translated error message, cached in a BSFixedString.  src: reasoned name (string literal below)
class CachedErrorMessage {
public:
    void GetMessage(BSFixedString* out);
    void* vtable;
    ErrorMessageSource** source;
    BSFixedString message;
};

// src: reasoned name ("Boolean values cannot be less than another")
void CachedErrorMessage::GetMessage(BSFixedString* arMessage)
{
    if (!(BSFixedString_QEmptyString_local_static_guard & 1)) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_QEmptyString_empty.BSFixedString::BSFixedString(str_empty);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty_address);
    }
    if (message == BSFixedString_QEmptyString_empty) {
        char buffer[0x400];
        BSScript_FormatError_Stack((*source)->translator, "Boolean values cannot be less than another", 2, buffer, 0x400);
        message = buffer;
    }
    BSFixedString_operator_assign(arMessage, &message);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_732bf4c6_GetErrorMsg

// @f4 0x142785ae0  bsscript/BSScriptErrorLogger.h:164
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_7aeb830e_GetErrorMsg {
extern const unsigned char str_empty[];   // string data the shared empty name is built from
extern const char str_Arrays_cannot_be_greater_than_another[];            // "Arrays cannot be greater than another"
extern unsigned BSFixedString_QEmptyString_local_static_guard;                // one-time-initialization guard of the shared empty name

// A script string: one handle to a reference-counted character buffer. // src: CommonLibF4
class BSFixedString
{
public:
	const char* _data;
};

extern BSFixedString BSFixedString_QEmptyString_empty;           // the shared empty script string

// The script call stack that holds the operands of the failed comparison. // src: PDB 1.10.155
class BSScriptStack;

// The tasklet the failing comparison ran in. // src: PDB 1.10.155
struct CodeTasklet
{
	void* vfptr;                 // +0x00
	void* pad08;                 // +0x08
	BSScriptStack* pStack;       // +0x10 the tasklet's call stack
};

// The lambda the message template captured: it keeps the tasklet. // src: PDB 1.10.155
struct StackErrorReporter
{
	CodeTasklet* __this;       // +0x00 the captured tasklet
};

// A script error message formatted on first use and cached afterwards. // src: PDB 1.10.155
struct CachedArrayErrorMessage
{
	void* vfptr;                 // +0x00 ICachedErrorMessage's vtable
	StackErrorReporter* Functor; // +0x08
	BSFixedString sCachedValue;  // +0x10
};

void BSFixedString_ctor_char(BSFixedString* apString, const unsigned char* apSource);  // BSFixedString::BSFixedString
void BSFixedString_operator_shl(BSFixedString* apString, const char* apText);            // BSFixedString::operator<<
void BSFixedString_operator_assign(BSFixedString* apTarget, const BSFixedString* arSource); // BSFixedString::operator=
void BSScript_FormatError_Stack(BSScriptStack* apStack, const char* apFormat, int aeSeverity,
	char* apBuffer, unsigned int auiBufferSize);                            // BSScript::FormatError
void atexit_atonexit(void (*apCallback)(void));                               // atexit
void atexit_BSFixedString_QEmptyString_empty();                                                       // dynamic atexit destructor for 'empty'

// CachedArrayErrorMessage::GetErrorMsg // src: PDB 1.10.155
// Formats "Arrays cannot be greater than another" the first time it is asked and caches the text.
void BSScript_Internal_CachedErrorMessageImpl_lambda_7aeb830e_GetErrorMsg(CachedArrayErrorMessage* apError, BSFixedString* arMessage)
{
	if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0)
	{
		BSFixedString_QEmptyString_local_static_guard |= 1;
		BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, str_empty);
		atexit_atonexit(atexit_BSFixedString_QEmptyString_empty);
	}

	{
		char apOut[1024];

		if (apError->sCachedValue._data == BSFixedString_QEmptyString_empty._data)
		{
			BSScript_FormatError_Stack(apError->Functor->__this->pStack, str_Arrays_cannot_be_greater_than_another, 2, apOut, 0x400);
			BSFixedString_operator_shl(&apError->sCachedValue, apOut);
		}
	}

	return BSFixedString_operator_assign(arMessage, &apError->sCachedValue);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_7aeb830e_GetErrorMsg

// @f4 0x142785b90  bsscript/BSScriptErrorLogger.h:164
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_7b19da4d_GetErrorMsg {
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

struct ErrorMessageSource {
    void* unk00;
    void* unk08;
    void* translator;
};

extern void BSScript_FormatError_Stack(void* translator, const char* key, int flags, char* buffer, int bufferSize);
extern void BSFixedString_operator_assign(BSFixedString* out, const BSFixedString* source);
extern "C" int atexit_atonexit(void (*function)());
void atexit_BSFixedString_QEmptyString_empty_address();
extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern BSFixedString BSFixedString_QEmptyString_empty;
extern const char str_empty[];

// Lazily translated error message, cached in a BSFixedString.  src: reasoned name (string literal below)
class CachedErrorMessage {
public:
    void GetMessage(BSFixedString* out);
    void* vtable;
    ErrorMessageSource** source;
    BSFixedString message;
};

// src: reasoned name ("Cannot compare non-identical types")
void CachedErrorMessage::GetMessage(BSFixedString* arMessage)
{
    if (!(BSFixedString_QEmptyString_local_static_guard & 1)) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_QEmptyString_empty.BSFixedString::BSFixedString(str_empty);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty_address);
    }
    if (message == BSFixedString_QEmptyString_empty) {
        char buffer[0x400];
        BSScript_FormatError_Stack((*source)->translator, "Cannot compare non-identical types", 2, buffer, 0x400);
        message = buffer;
    }
    BSFixedString_operator_assign(arMessage, &message);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_7b19da4d_GetErrorMsg

// @f4 0x142785c40  bsscript/BSScriptErrorLogger.h:164
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_7ee7fcb4_GetErrorMsg {
extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern StringHandle BSFixedString_QEmptyString_empty;
extern char str_empty;
extern void atexit_BSFixedString_QEmptyString_empty_address();

void BSFixedString_ctor_char(StringHandle* handle, const char* text);
void atexit_atonexit(void (*function)());
void BSScriptInternalCodeTasklet_lambda_7ee7fcb4_operator_call(void* owner, StringHandle* name);
void* BSFixedString_operator_assign(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* BSScript_Internal_CachedErrorMessageImpl_lambda_7ee7fcb4_GetErrorMsg(MessageObject* object, void* arMessage)
{
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, &str_empty);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty_address);
    }
    if (object->name.field_0 == BSFixedString_QEmptyString_empty.field_0) {
        BSScriptInternalCodeTasklet_lambda_7ee7fcb4_operator_call(object->owner, &object->name);
    }
    return BSFixedString_operator_assign(arMessage, &object->name);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_7ee7fcb4_GetErrorMsg

// @f4 0x142785cc0  bsscript/BSScriptErrorLogger.h:164
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_82350808_GetErrorMsg {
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

struct ErrorMessageSource {
    void* unk00;
    void* unk08;
    void* translator;
};

extern void BSScript_FormatError_Stack(void* translator, const char* key, int flags, char* buffer, int bufferSize);
extern void BSFixedString_operator_assign(BSFixedString* out, const BSFixedString* source);
extern "C" int atexit_atonexit(void (*function)());
void atexit_BSFixedString_QEmptyString_empty_address();
extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern BSFixedString BSFixedString_QEmptyString_empty;
extern const char str_empty[];

// Lazily translated error message, cached in a BSFixedString.  src: reasoned name (string literal below)
class CachedErrorMessage {
public:
    void GetMessage(BSFixedString* out);
    void* vtable;
    ErrorMessageSource** source;
    BSFixedString message;
};

// src: reasoned name ("Cannot set an object to a non-string state")
void CachedErrorMessage::GetMessage(BSFixedString* arMessage)
{
    if (!(BSFixedString_QEmptyString_local_static_guard & 1)) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_QEmptyString_empty.BSFixedString::BSFixedString(str_empty);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty_address);
    }
    if (message == BSFixedString_QEmptyString_empty) {
        char buffer[0x400];
        BSScript_FormatError_Stack((*source)->translator, "Cannot set an object to a non-string state", 2, buffer, 0x400);
        message = buffer;
    }
    BSFixedString_operator_assign(arMessage, &message);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_82350808_GetErrorMsg

// @f4 0x142785d70  bsscript/BSScriptErrorLogger.h:164
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_87f131a2_GetErrorMsg {
extern int32_t BSFixedString_QEmptyString_local_static_guard;
extern void* BSFixedString_QEmptyString_empty;
extern char str_empty;
extern char atexit_BSFixedString_QEmptyString_empty_address;
extern char str_Self_variable_is_read_only_cannot_assign;

extern void BSFixedString_ctor_char(void*, const char*);
extern void atexit_atonexit(void*);
extern void BSScript_FormatError_Stack(void*, const char*, int, char*, int);
extern void BSFixedString_operator_shl(void*, const char*);
extern void BSFixedString_operator_assign(void*, void*);

struct Str {
    void* ptr;
};

struct CodeTasklet {
    char pad00[0x10];
    void* pStack;
};

struct Holder {
    CodeTasklet* node;
};

struct Self {
    char pad00[8];
    Holder* holder;
    Str str;
};

struct BSFixedString {
    Str str;
};

void BSScript_Internal_CachedErrorMessageImpl_lambda_87f131a2_GetErrorMsg(Self* self, BSFixedString* arMessage)
{
    int32_t guard = BSFixedString_QEmptyString_local_static_guard;
    if (!(guard & 1)) {
        BSFixedString_QEmptyString_local_static_guard = guard | 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, &str_empty);
        atexit_atonexit(&atexit_BSFixedString_QEmptyString_empty_address);
    }

    if (self->str.ptr == BSFixedString_QEmptyString_empty) {
        char buffer[0x400];
        CodeTasklet* node = self->holder->node;
        BSScript_FormatError_Stack(node->pStack, &str_Self_variable_is_read_only_cannot_assign, 2, buffer, 0x400);
        BSFixedString_operator_shl(&self->str, buffer);
    }

    BSFixedString_operator_assign(arMessage, &self->str);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_87f131a2_GetErrorMsg

// @f4 0x142785e20  bsscript/BSScriptErrorLogger.h:164
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_8862c08c_GetErrorMsg {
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

struct ErrorMessageSource {
    void* unk00;
    void* unk08;
    void* translator;
};

extern void BSScript_FormatError_Stack(void* translator, const char* key, int flags, char* buffer, int bufferSize);
extern void BSFixedString_operator_assign(BSFixedString* out, const BSFixedString* source);
extern "C" int atexit_atonexit(void (*function)());
void atexit_BSFixedString_QEmptyString_empty_address();
extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern BSFixedString BSFixedString_QEmptyString_empty;
extern const char str_empty[];

// Lazily translated error message, cached in a BSFixedString.  src: reasoned name (string literal below)
class CachedErrorMessage {
public:
    void GetMessage(BSFixedString* out);
    void* vtable;
    ErrorMessageSource** source;
    BSFixedString message;
};

// src: reasoned name ("Arrays cannot be less than another")
void CachedErrorMessage::GetMessage(BSFixedString* arMessage)
{
    if (!(BSFixedString_QEmptyString_local_static_guard & 1)) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_QEmptyString_empty.BSFixedString::BSFixedString(str_empty);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty_address);
    }
    if (message == BSFixedString_QEmptyString_empty) {
        char buffer[0x400];
        BSScript_FormatError_Stack((*source)->translator, "Arrays cannot be less than another", 2, buffer, 0x400);
        message = buffer;
    }
    BSFixedString_operator_assign(arMessage, &message);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_8862c08c_GetErrorMsg

// @f4 0x142785ed0  bsscript/BSScriptErrorLogger.h:164
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_8f75d074_GetErrorMsg {
struct BSFixedString { const char* value; };
struct CodeTasklet { void* context; void* source; void* arguments; };
struct ErrorSource { CodeTasklet* details; };
struct CachedErrorMessage
{
    void* dispatch;
    ErrorSource* source;
    BSFixedString message;

    BSFixedString* BSScript_Internal_CachedErrorMessageImpl_lambda_8f75d074_GetErrorMsg(BSFixedString* result);
};

extern BSFixedString BSFixedString_QEmptyString_empty;
extern int32_t BSFixedString_QEmptyString_local_static_guard;
extern const char str_empty[];
extern const char str_Variable_isn_t_an_array_and_cannot_be_in[];
void atexit_BSFixedString_QEmptyString_empty();
void atexit_atonexit(void (*cleanup)());
void BSFixedString_ctor_char(BSFixedString*, const char*);
void BSFixedString_operator_shl(BSFixedString*, const char*);
BSFixedString* BSFixedString_operator_assign(BSFixedString*, const BSFixedString*);
void BSScript_FormatError_Stack(void*, const char*, uint32_t, char*, uint32_t);

BSFixedString* CachedErrorMessage::BSScript_Internal_CachedErrorMessageImpl_lambda_8f75d074_GetErrorMsg(BSFixedString* arMessage)
{
    if (!(BSFixedString_QEmptyString_local_static_guard & 1))
    {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, str_empty);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty);
    }
    if (message.value == BSFixedString_QEmptyString_empty.value)
    {
        char buffer[1024];
        BSScript_FormatError_Stack(source->details->arguments, str_Variable_isn_t_an_array_and_cannot_be_in, 2, buffer, sizeof(buffer));
        BSFixedString_operator_shl(&message, buffer);
    }
    return BSFixedString_operator_assign(arMessage, &message);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_8f75d074_GetErrorMsg

// @f4 0x142785f80  bsscript/BSScriptErrorLogger.h:164
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_8faa52d4_GetErrorMsg {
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

struct ErrorMessageSource {
    void* unk00;
    void* unk08;
    void* translator;
};

extern void BSScript_FormatError_Stack(void* translator, const char* key, int flags, char* buffer, int bufferSize);
extern void BSFixedString_operator_assign(BSFixedString* out, const BSFixedString* source);
extern "C" int atexit_atonexit(void (*function)());
void atexit_BSFixedString_QEmptyString_empty_address();
extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern BSFixedString BSFixedString_QEmptyString_empty;
extern const char str_empty[];

// Lazily translated error message, cached in a BSFixedString.  src: reasoned name (string literal below)
class CachedErrorMessage {
public:
    void GetMessage(BSFixedString* out);
    void* vtable;
    ErrorMessageSource** source;
    BSFixedString message;
};

// src: reasoned name ("Array size must be an integer")
void CachedErrorMessage::GetMessage(BSFixedString* arMessage)
{
    if (!(BSFixedString_QEmptyString_local_static_guard & 1)) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_QEmptyString_empty.BSFixedString::BSFixedString(str_empty);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty_address);
    }
    if (message == BSFixedString_QEmptyString_empty) {
        char buffer[0x400];
        BSScript_FormatError_Stack((*source)->translator, "Array size must be an integer", 2, buffer, 0x400);
        message = buffer;
    }
    BSFixedString_operator_assign(arMessage, &message);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_8faa52d4_GetErrorMsg

// @f4 0x142786030  bsscript/BSScriptErrorLogger.h:164
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_9685fa74_GetErrorMsg {
struct StringEntry;
struct ErrorContext;

struct BSFixedString
{
    StringEntry* pData;
};

struct CachedErrorMessage
{
    const void* dispatch;
    ErrorContext* context;
    BSFixedString message;

    BSFixedString* BSScript_Internal_CachedErrorMessageImpl_lambda_9685fa74_GetErrorMsg(BSFixedString* output);
};

extern BSFixedString BSFixedString_QEmptyString_empty;
extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern const char str_empty[];

void BSFixedString_ctor_char(BSFixedString* string, const char* text);
BSFixedString* BSFixedString_operator_assign(BSFixedString* output, const BSFixedString* source);
void BSScriptInternalCodeTasklet_lambda_9685fa74_operator_call(ErrorContext* context, BSFixedString* message);
int atexit_atonexit(void (*cleanup)());
void atexit_BSFixedString_QEmptyString_empty();

BSFixedString* CachedErrorMessage::BSScript_Internal_CachedErrorMessageImpl_lambda_9685fa74_GetErrorMsg(BSFixedString* arMessage)
{
    if (!(BSFixedString_QEmptyString_local_static_guard & 1))
    {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, str_empty);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty);
    }
    if (message.pData == BSFixedString_QEmptyString_empty.pData)
        BSScriptInternalCodeTasklet_lambda_9685fa74_operator_call(context, &message);
    return BSFixedString_operator_assign(arMessage, &message);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_9685fa74_GetErrorMsg

// @f4 0x1427860b0  bsscript/BSScriptErrorLogger.h:164
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_99f4dfdd_GetErrorMsg {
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

struct ErrorMessageSource {
    void* unk00;
    void* unk08;
    void* translator;
};

extern void BSScript_FormatError_Stack(void* translator, const char* key, int flags, char* buffer, int bufferSize);
extern void BSFixedString_operator_assign(BSFixedString* out, const BSFixedString* source);
extern "C" int atexit_atonexit(void (*function)());
void atexit_BSFixedString_QEmptyString_empty_address();
extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern BSFixedString BSFixedString_QEmptyString_empty;
extern const char str_empty[];

// Lazily translated error message, cached in a BSFixedString.  src: reasoned name (string literal below)
class CachedErrorMessage {
public:
    void GetMessage(BSFixedString* out);
    void* vtable;
    ErrorMessageSource** source;
    BSFixedString message;
};

// src: reasoned name ("Cannot compare non-identical types")
void CachedErrorMessage::GetMessage(BSFixedString* arMessage)
{
    if (!(BSFixedString_QEmptyString_local_static_guard & 1)) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_QEmptyString_empty.BSFixedString::BSFixedString(str_empty);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty_address);
    }
    if (message == BSFixedString_QEmptyString_empty) {
        char buffer[0x400];
        BSScript_FormatError_Stack((*source)->translator, "Cannot compare non-identical types", 2, buffer, 0x400);
        message = buffer;
    }
    BSFixedString_operator_assign(arMessage, &message);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_99f4dfdd_GetErrorMsg

// @f4 0x142786210  bsscript/BSScriptErrorLogger.h:164
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_aa90b4a2_GetErrorMsg {
extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern StringHandle BSFixedString_QEmptyString_empty;
extern char str_empty;
extern void atexit_BSFixedString_QEmptyString_empty_address();

void BSFixedString_ctor_char(StringHandle* handle, const char* text);
void atexit_atonexit(void (*function)());
void BSScriptInternalCodeTasklet_lambda_aa90b4a2_operator_call(void* owner, StringHandle* name);
void* BSFixedString_operator_assign(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* BSScript_Internal_CachedErrorMessageImpl_lambda_aa90b4a2_GetErrorMsg(MessageObject* object, void* arMessage)
{
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, &str_empty);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty_address);
    }
    if (object->name.field_0 == BSFixedString_QEmptyString_empty.field_0) {
        BSScriptInternalCodeTasklet_lambda_aa90b4a2_operator_call(object->owner, &object->name);
    }
    return BSFixedString_operator_assign(arMessage, &object->name);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_aa90b4a2_GetErrorMsg

// @f4 0x142786340  bsscript/BSScriptErrorLogger.h:164
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_b223b0b0_GetErrorMsg {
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

struct ErrorMessageSource {
    void* unk00;
    void* unk08;
    void* translator;
};

extern void BSScript_FormatError_Stack(void* translator, const char* key, int flags, char* buffer, int bufferSize);
extern void BSFixedString_operator_assign(BSFixedString* out, const BSFixedString* source);
extern "C" int atexit_atonexit(void (*function)());
void atexit_BSFixedString_QEmptyString_empty_address();
extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern BSFixedString BSFixedString_QEmptyString_empty;
extern const char str_empty[];

// Lazily translated error message, cached in a BSFixedString.  src: reasoned name (string literal below)
class CachedErrorMessage {
public:
    void GetMessage(BSFixedString* out);
    void* vtable;
    ErrorMessageSource** source;
    BSFixedString message;
};

// src: reasoned name ("Array insert position must be an integer")
void CachedErrorMessage::GetMessage(BSFixedString* arMessage)
{
    if (!(BSFixedString_QEmptyString_local_static_guard & 1)) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_QEmptyString_empty.BSFixedString::BSFixedString(str_empty);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty_address);
    }
    if (message == BSFixedString_QEmptyString_empty) {
        char buffer[0x400];
        BSScript_FormatError_Stack((*source)->translator, "Array insert position must be an integer", 2, buffer, 0x400);
        message = buffer;
    }
    BSFixedString_operator_assign(arMessage, &message);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_b223b0b0_GetErrorMsg

// @f4 0x1427863f0  bsscript/BSScriptErrorLogger.h:164
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_b27aa35e_GetErrorMsg {
extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern StringHandle BSFixedString_QEmptyString_empty;
extern char str_empty;
extern void atexit_BSFixedString_QEmptyString_empty_address();

void BSFixedString_ctor_char(StringHandle* handle, const char* text);
void atexit_atonexit(void (*function)());
void BSScriptInternalCodeTasklet_lambda_b27aa35e_operator_call(void* owner, StringHandle* name);
void* BSFixedString_operator_assign(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* BSScript_Internal_CachedErrorMessageImpl_lambda_b27aa35e_GetErrorMsg(MessageObject* object, void* arMessage)
{
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, &str_empty);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty_address);
    }
    if (object->name.field_0 == BSFixedString_QEmptyString_empty.field_0) {
        BSScriptInternalCodeTasklet_lambda_b27aa35e_operator_call(object->owner, &object->name);
    }
    return BSFixedString_operator_assign(arMessage, &object->name);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_b27aa35e_GetErrorMsg

// @f4 0x142786470  bsscript/BSScriptErrorLogger.h:164
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_b32fc1ec_GetErrorMsg {
struct StringEntry;
struct ErrorFormatter;

struct BSFixedString
{
    StringEntry* pData;
};

struct ScriptErrorContext
{
    void* vtable;
    void* scriptState;
    ErrorFormatter* formatter;
};

struct CachedErrorMessage
{
    void* vtable;
    ScriptErrorContext** context;
    BSFixedString message;

    BSFixedString* BSScript_Internal_CachedErrorMessageImpl_lambda_b32fc1ec_GetErrorMsg(BSFixedString* output);
};

extern BSFixedString BSFixedString_QEmptyString_empty;
extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern const char str_empty[];

void BSFixedString_ctor_char(BSFixedString* string, const char* text);
void BSFixedString_operator_shl(BSFixedString* string, const char* text);
BSFixedString* BSFixedString_operator_assign(BSFixedString* output, const BSFixedString* source);
void BSScript_FormatError_Stack(ErrorFormatter* formatter, const char* format, int32_t severity,
                   char* buffer, uint32_t capacity);
int atexit_atonexit(void (*callback)());
void atexit_BSFixedString_QEmptyString_empty();

BSFixedString* CachedErrorMessage::BSScript_Internal_CachedErrorMessageImpl_lambda_b32fc1ec_GetErrorMsg(BSFixedString* arMessage)
{
    if (!(BSFixedString_QEmptyString_local_static_guard & 1))
    {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, str_empty);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty);
    }
    if (message.pData == BSFixedString_QEmptyString_empty.pData)
    {
        char buffer[1024];
        BSScript_FormatError_Stack((*context)->formatter, "Array start index must be an integer", 2, buffer, sizeof(buffer));
        BSFixedString_operator_shl(&message, buffer);
    }
    return BSFixedString_operator_assign(arMessage, &message);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_b32fc1ec_GetErrorMsg

// @f4 0x142786680  bsscript/BSScriptErrorLogger.h:164
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_be5583c8_GetErrorMsg {
extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern StringHandle BSFixedString_QEmptyString_empty;
extern char str_empty;
extern void atexit_BSFixedString_QEmptyString_empty_address();

void BSFixedString_ctor_char(StringHandle* handle, const char* text);
void atexit_atonexit(void (*function)());
void BSScriptInternalCodeTasklet_lambda_be5583c8_operator_call(void* owner, StringHandle* name);
void* BSFixedString_operator_assign(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* BSScript_Internal_CachedErrorMessageImpl_lambda_be5583c8_GetErrorMsg(MessageObject* object, void* arMessage)
{
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, &str_empty);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty_address);
    }
    if (object->name.field_0 == BSFixedString_QEmptyString_empty.field_0) {
        BSScriptInternalCodeTasklet_lambda_be5583c8_operator_call(object->owner, &object->name);
    }
    return BSFixedString_operator_assign(arMessage, &object->name);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_be5583c8_GetErrorMsg

// @f4 0x142786700  bsscript/BSScriptErrorLogger.h:164
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_c27e0645_GetErrorMsg {
struct StringEntry;
struct ErrorFormatter;

struct BSFixedString
{
    StringEntry* pData;
};

struct ScriptErrorContext
{
    void* vtable;
    void* scriptState;
    ErrorFormatter* formatter;
};

struct CachedErrorMessage
{
    void* vtable;
    ScriptErrorContext** context;
    BSFixedString message;

    BSFixedString* BSScript_Internal_CachedErrorMessageImpl_lambda_c27e0645_GetErrorMsg(BSFixedString* output);
};

extern BSFixedString BSFixedString_QEmptyString_empty;
extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern const char str_empty[];

void BSFixedString_ctor_char(BSFixedString* string, const char* text);
void BSFixedString_operator_shl(BSFixedString* string, const char* text);
BSFixedString* BSFixedString_operator_assign(BSFixedString* output, const BSFixedString* source);
void BSScript_FormatError_Stack(ErrorFormatter* formatter, const char* format, int32_t severity,
                   char* buffer, uint32_t capacity);
int atexit_atonexit(void (*callback)());
void atexit_BSFixedString_QEmptyString_empty();

BSFixedString* CachedErrorMessage::BSScript_Internal_CachedErrorMessageImpl_lambda_c27e0645_GetErrorMsg(BSFixedString* arMessage)
{
    if (!(BSFixedString_QEmptyString_local_static_guard & 1))
    {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, "");
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty);
    }
    if (message.pData == BSFixedString_QEmptyString_empty.pData)
    {
        char buffer[1024];
        BSScript_FormatError_Stack((*context)->formatter, "Type of element to find doesn't match array element type", 2, buffer, sizeof(buffer));
        BSFixedString_operator_shl(&message, buffer);
    }
    return BSFixedString_operator_assign(arMessage, &message);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_c27e0645_GetErrorMsg

// @f4 0x1427867b0  bsscript/BSScriptErrorLogger.h:164
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_c78f3e46_GetErrorMsg {
extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern StringHandle BSFixedString_QEmptyString_empty;
extern char str_empty;
extern void atexit_BSFixedString_QEmptyString_empty_address();

void BSFixedString_ctor_char(StringHandle* handle, const char* text);
void atexit_atonexit(void (*function)());
void BSScriptInternalCodeTasklet_lambda_c78f3e46_operator_call(void* owner, StringHandle* name);
void* BSFixedString_operator_assign(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* BSScript_Internal_CachedErrorMessageImpl_lambda_c78f3e46_GetErrorMsg(MessageObject* object, void* arMessage)
{
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, &str_empty);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty_address);
    }
    if (object->name.field_0 == BSFixedString_QEmptyString_empty.field_0) {
        BSScriptInternalCodeTasklet_lambda_c78f3e46_operator_call(object->owner, &object->name);
    }
    return BSFixedString_operator_assign(arMessage, &object->name);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_c78f3e46_GetErrorMsg

// @f4 0x142786830  bsscript/BSScriptErrorLogger.h:164
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_c940b58b_GetErrorMsg {
struct CodeTasklet {
    void* field_00;
    void* field_08;
    void* pStack;
};

struct NameHolder {
    CodeTasklet* context;
};

struct MessageObject {
    void* vtable;
    NameHolder* holder;
    FixedString message;
};

extern FixedString BSFixedString_QEmptyString_empty;
extern unsigned int BSFixedString_QEmptyString_local_static_guard;
extern char str_empty;
extern char str_Variable_isn_t_an_array_of_structs_and_c;
void BSFixedString_ctor_char(FixedString* string, const char* text);
void atexit_BSFixedString_QEmptyString_empty();
int atexit_atonexit(void (*function)());
void BSFixedString_operator_shl(FixedString* destination, const char* text);
FixedString* BSFixedString_operator_assign(FixedString* destination, FixedString* source);
void BSScript_FormatError_Stack(void* sink, const char* format, int count, char* buffer, int size);

// Builds a cached text on first use, formats the object's message if it is still the default, and copies it to the result.
FixedString* BSScript_Internal_CachedErrorMessageImpl_lambda_c940b58b_GetErrorMsg(MessageObject* cached, FixedString* arMessage)
{
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, &str_empty);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty);
    }
    if (cached->message.data == BSFixedString_QEmptyString_empty.data) {
        char buffer[1024];
        BSScript_FormatError_Stack(cached->holder->context->pStack, &str_Variable_isn_t_an_array_of_structs_and_c, 2, buffer, 1024);
        BSFixedString_operator_shl(&cached->message, buffer);
    }
    return BSFixedString_operator_assign(arMessage, &cached->message);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_c940b58b_GetErrorMsg

// @f4 0x142786af0  bsscript/BSScriptErrorLogger.h:164
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_dc3cd416_GetErrorMsg {
extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern StringHandle BSFixedString_QEmptyString_empty;
extern char str_empty;
extern void atexit_BSFixedString_QEmptyString_empty_address();

void BSFixedString_ctor_char(StringHandle* handle, const char* text);
void atexit_atonexit(void (*function)());
void BSScriptInternalCodeTasklet_lambda_dc3cd416_operator_call(void* owner, StringHandle* name);
void* BSFixedString_operator_assign(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* BSScript_Internal_CachedErrorMessageImpl_lambda_dc3cd416_GetErrorMsg(MessageObject* object, void* arMessage)
{
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, &str_empty);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty_address);
    }
    if (object->name.field_0 == BSFixedString_QEmptyString_empty.field_0) {
        BSScriptInternalCodeTasklet_lambda_dc3cd416_operator_call(object->owner, &object->name);
    }
    return BSFixedString_operator_assign(arMessage, &object->name);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_dc3cd416_GetErrorMsg

// @f4 0x142786b70  bsscript/BSScriptErrorLogger.h:164
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_de09c78a_GetErrorMsg {
struct CodeTasklet {
    void* field_00;
    void* field_08;
    void* pStack;
};

struct NameHolder {
    CodeTasklet* context;
};

struct MessageObject {
    void* vtable;
    NameHolder* holder;
    FixedString message;
};

extern FixedString BSFixedString_QEmptyString_empty;
extern unsigned int BSFixedString_QEmptyString_local_static_guard;
extern char str_empty;
extern char str_Cannot_insert_a_value_into_an_array_with;
void BSFixedString_ctor_char(FixedString* string, const char* text);
void atexit_BSFixedString_QEmptyString_empty();
int atexit_atonexit(void (*function)());
void BSFixedString_operator_shl(FixedString* destination, const char* text);
FixedString* BSFixedString_operator_assign(FixedString* destination, FixedString* source);
void BSScript_FormatError_Stack(void* sink, const char* format, int count, char* buffer, int size);

// Builds a cached text on first use, formats the object's message if it is still the default, and copies it to the result.
FixedString* BSScript_Internal_CachedErrorMessageImpl_lambda_de09c78a_GetErrorMsg(MessageObject* cached, FixedString* arMessage)
{
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, &str_empty);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty);
    }
    if (cached->message.data == BSFixedString_QEmptyString_empty.data) {
        char buffer[1024];
        BSScript_FormatError_Stack(cached->holder->context->pStack, &str_Cannot_insert_a_value_into_an_array_with, 2, buffer, 1024);
        BSFixedString_operator_shl(&cached->message, buffer);
    }
    return BSFixedString_operator_assign(arMessage, &cached->message);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_de09c78a_GetErrorMsg

// @f4 0x142786c20  bsscript/BSScriptErrorLogger.h:164
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_df72233b_GetErrorMsg {
extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern StringHandle BSFixedString_QEmptyString_empty;
extern char str_empty;
extern void atexit_BSFixedString_QEmptyString_empty_address();

void BSFixedString_ctor_char(StringHandle* handle, const char* text);
void atexit_atonexit(void (*function)());
void BSScriptInternalCodeTasklet_lambda_df72233b_operator_call(void* owner, StringHandle* name);
void* BSFixedString_operator_assign(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* BSScript_Internal_CachedErrorMessageImpl_lambda_df72233b_GetErrorMsg(MessageObject* object, void* arMessage)
{
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, &str_empty);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty_address);
    }
    if (object->name.field_0 == BSFixedString_QEmptyString_empty.field_0) {
        BSScriptInternalCodeTasklet_lambda_df72233b_operator_call(object->owner, &object->name);
    }
    return BSFixedString_operator_assign(arMessage, &object->name);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_df72233b_GetErrorMsg

// @f4 0x142786e00  bsscript/BSScriptErrorLogger.h:164
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_e6f311dd_GetErrorMsg {
// The interned string this unit builds and returns.  src: reasoned name (BSFixedString)
struct BSFixedString {
    const char* data;  // +0x00
};

// The reporter: the object that owns the diagnostic message.  src: reasoned name
struct ErrorContext {
    char pad00[0x08];
    void** provider;        // +0x08
    BSFixedString message;  // +0x10
};

// The "array element index must be an integer" text.  src: string in the executable
extern "C" char str_empty[];

// The format text handed to the formatter.  src: string in the executable
extern "C" char str_Array_element_index_must_be_an_integer[];

// The interned message the whole program shares, and the flag that guards its
// one-time construction.  src: reasoned name (function-local static)
extern "C" char* BSFixedString_QEmptyString_empty;
extern "C" int BSFixedString_QEmptyString_local_static_guard;

// The runtime's exit-handler table.  src: CRT
extern "C" char atexit_BSFixedString_QEmptyString_empty_address[];

// Constructs an interned string from text.  src: reasoned name
extern "C" void BSFixedString_ctor_char(void* self, const char* text);

// Registers the message's destructor with the runtime.  src: CRT
extern "C" int atexit_atonexit(void* table);

// Formats the detailed message for the offending element.  src: reasoned name
extern "C" void BSScript_FormatError_Stack(void* owner, const char* format, int argument, char* buffer, uint32_t size);

// Assigns text to an interned string.  src: reasoned name
extern "C" void BSFixedString_operator_shl(void* self, const char* text);

// Assigns one interned string to another.  src: reasoned name
extern "C" void BSFixedString_operator_assign(void* dest, const void* source);

// Builds the "array element index must be an integer" diagnostic and hands the
// caller the message.  src: reasoned name
void BSScript_Internal_CachedErrorMessageImpl_lambda_e6f311dd_GetErrorMsg(ErrorContext* self, BSFixedString* arMessage)
{
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0)
    {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, str_empty);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty_address);
    }

    if (self->message.data == BSFixedString_QEmptyString_empty)
    {
        char buffer[0x400];
        BSScript_FormatError_Stack(*reinterpret_cast<void**>(static_cast<char*>(*self->provider) + 0x10),
                      str_Array_element_index_must_be_an_integer, 2, buffer, sizeof(buffer));
        BSFixedString_operator_shl(&self->message, buffer);
    }

    BSFixedString_operator_assign(arMessage, &self->message);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_e6f311dd_GetErrorMsg

// @f4 0x142786eb0  bsscript/BSScriptErrorLogger.h:164
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_e70861b1_GetErrorMsg {
struct CodeTasklet {
    void* field_00;
    void* field_08;
    void* pStack;
};

struct NameHolder {
    CodeTasklet* context;
};

struct CachedErrorMessage {
    void* vtable;
    NameHolder* holder;
    FixedString message;
};

extern FixedString BSFixedString_QEmptyString_empty;
extern unsigned int BSFixedString_QEmptyString_local_static_guard;
extern char str_empty;
extern char str_Variable_isn_t_an_array_and_cannot_be_re;
void BSFixedString_ctor_char(FixedString* string, const char* text);
void atexit_BSFixedString_QEmptyString_empty();
int atexit_atonexit(void (*function)());
void BSFixedString_operator_shl(FixedString* destination, const char* text);
FixedString* BSFixedString_operator_assign(FixedString* destination, FixedString* source);
void BSScript_FormatError_Stack(void* sink, const char* format, int count, char* buffer, int size);

// Builds the cached error text on first use and copies it to the result.
FixedString* BSScript_Internal_CachedErrorMessageImpl_lambda_e70861b1_GetErrorMsg(CachedErrorMessage* cached, FixedString* arMessage)
{
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, &str_empty);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty);
    }
    if (cached->message.data == BSFixedString_QEmptyString_empty.data) {
        char buffer[1024];
        BSScript_FormatError_Stack(cached->holder->context->pStack, &str_Variable_isn_t_an_array_and_cannot_be_re, 2, buffer, 1024);
        BSFixedString_operator_shl(&cached->message, buffer);
    }
    return BSFixedString_operator_assign(arMessage, &cached->message);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_e70861b1_GetErrorMsg

// @f4 0x1427870c0  bsscript/BSScriptErrorLogger.h:164
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_f096702f_GetErrorMsg {
extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern StringHandle BSFixedString_QEmptyString_empty;
extern char str_empty;
extern void atexit_BSFixedString_QEmptyString_empty_address();

void BSFixedString_ctor_char(StringHandle* handle, const char* text);
void atexit_atonexit(void (*function)());
void BSScriptInternalCodeTasklet_lambda_f096702f_operator_call(void* owner, StringHandle* name);
void* BSFixedString_operator_assign(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* BSScript_Internal_CachedErrorMessageImpl_lambda_f096702f_GetErrorMsg(MessageObject* object, void* arMessage)
{
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, &str_empty);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty_address);
    }
    if (object->name.field_0 == BSFixedString_QEmptyString_empty.field_0) {
        BSScriptInternalCodeTasklet_lambda_f096702f_operator_call(object->owner, &object->name);
    }
    return BSFixedString_operator_assign(arMessage, &object->name);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_f096702f_GetErrorMsg

// @f4 0x1427872a0  bsscript/BSScriptErrorLogger.h:164
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_fffb0ebd_GetErrorMsg {
struct CodeTasklet {
    void* field_00;
    void* field_08;
    void* pStack;
};

struct NameHolder {
    CodeTasklet* context;
};

struct MessageObject {
    void* vtable;
    NameHolder* holder;
    FixedString message;
};

extern FixedString BSFixedString_QEmptyString_empty;
extern unsigned int BSFixedString_QEmptyString_local_static_guard;
extern char str_empty;
extern char str_Variable_isn_t_an_array_and_cannot_be_re;
void BSFixedString_ctor_char(FixedString* string, const char* text);
void atexit_BSFixedString_QEmptyString_empty();
int atexit_atonexit(void (*function)());
void BSFixedString_operator_shl(FixedString* destination, const char* text);
FixedString* BSFixedString_operator_assign(FixedString* destination, FixedString* source);
void BSScript_FormatError_Stack(void* sink, const char* format, int count, char* buffer, int size);

// Builds a cached text on first use, formats the object's message if it is still the default, and copies it to the result.
FixedString* BSScript_Internal_CachedErrorMessageImpl_lambda_fffb0ebd_GetErrorMsg(MessageObject* cached, FixedString* arMessage)
{
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, &str_empty);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty);
    }
    if (cached->message.data == BSFixedString_QEmptyString_empty.data) {
        char buffer[1024];
        BSScript_FormatError_Stack(cached->holder->context->pStack, &str_Variable_isn_t_an_array_and_cannot_be_re, 2, buffer, 1024);
        BSFixedString_operator_shl(&cached->message, buffer);
    }
    return BSFixedString_operator_assign(arMessage, &cached->message);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_fffb0ebd_GetErrorMsg

// @f4 0x1427873f0  bsscript/BSScriptArray.h:86
namespace ns_BSScript_Array_InsertElement {
bool BSTArrayBase_InsertUninitialized(BSTArrayBase* base, const BSTArrayBase::IAllocatorFunctor& allocator, void* items, uint32_t capacity, uint32_t index, uint32_t itemSize);

namespace BSScript
{
    class ObjectTypeInfo;

    struct TypeInfo
    {
        union
        {
            int eRawType;
            ObjectTypeInfo* pComplexTypeInfo;
        } uData;

        TypeInfo() throw() { uData.pComplexTypeInfo = 0; uData.eRawType = 0; }
    };

    class Variable
    {
    public:
        Variable() throw() : uiValue(0) {}
        Variable(Variable&& aRhs) throw() : uiValue(0)
        {
            std::swap(aRhs.VarType, VarType);
            std::swap(aRhs.uiValue, uiValue);
        }

        TypeInfo VarType;
        unsigned __int64 uiValue;
    };

    class BSIntrusiveRefCounted
    {
    public:
        volatile long uiRefCount;
    };

    class Array : public BSIntrusiveRefCounted
    {
    public:
        void InsertElement(unsigned int auiPos, Variable&& arNewValue);

        struct VariableArray
        {
            BSTArrayHeapAllocator allocator;
            BSTArrayBase base;

            bool InsertUninitialized(uint32_t index) throw()
            {
                uint32_t cap = allocator.capacity;
                BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
                return BSTArrayBase_InsertUninitialized(&base, functor, allocator.data, cap, index, sizeof(Variable));
            }
        };

        TypeInfo ElementType;               // 0x08
        BSSpinLock ElementsLock;            // 0x10
        VariableArray ElementsA;            // 0x18
    };
}

// src: PC_PDB_2019 0x1427873f0
void BSScript::Array::InsertElement(unsigned int auiPos, Variable&& arNewValue)
{
    if (ElementsA.InsertUninitialized(auiPos))
    {
        Variable* slot = static_cast<Variable*>(ElementsA.allocator.data) + auiPos;
        if (slot)
        {
            new (slot) Variable(std::move(arNewValue));
        }
    }
}
}   // namespace ns_BSScript_Array_InsertElement

// @f4 0x142787480  bscore/BSTArray.inl:1024
namespace ns_BSTArray_BSScript_Variable_BSTArrayHeapAllocator_InsertUninitialized {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_BSScript_Variable_BSTArrayHeapAllocator_InsertUninitialized(uint32_t count);
};

void BSTArrayBase_InsertUninitialized(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, void* data, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Changes the array to the count, growing through the allocator.
void Array::BSTArray_BSScript_Variable_BSTArrayHeapAllocator_InsertUninitialized(uint32_t aiIndex)
{
    uint32_t oldCapacity = capacity;
    void* oldData = data;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_InsertUninitialized(this, functor, oldData, oldCapacity, aiIndex, 16);
}
}   // namespace ns_BSTArray_BSScript_Variable_BSTArrayHeapAllocator_InsertUninitialized

// @f4 0x1427874e0  bscore/BSTArray.inl:1478
namespace ns_BSTArray_BSScript_Variable_BSTArrayHeapAllocator_MoveItems {
struct BSScript_Variable;  // BSScript::Variable

// BSTArray<BSScript::Variable, BSTArrayHeapAllocator>
struct BSScript_VariableArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSScript_VariableArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, 16  /* sizeof(BSScript::Variable) */);
}
}   // namespace ns_BSTArray_BSScript_Variable_BSTArrayHeapAllocator_MoveItems

// @f4 0x142787580  bsscript/BSScriptStack.h:341
namespace ns_BSScript_Stack_QReturnValue {
struct Variable {
    uint32_t type;   // 00
    char pad04[4];
    void* data;      // 08
};
struct Object {
    char pad00[0x70];
    char member[1];  // 70
};
void BSScript_Variable_Assign(Variable* value, void* member);

// Builds the value from the member at +0x70.
Variable* BSScript_Stack_QReturnValue(Object* object, Variable* value)
{
    *reinterpret_cast<uint64_t*>(value) = 0;
    value->type = 0;
    value->data = 0;
    BSScript_Variable_Assign(value, object->member);
    return value;
}
}   // namespace ns_BSScript_Stack_QReturnValue

// @f4 0x1427875b0  bscore/BSTArray.inl:1040
namespace ns_BSTArray_BSScript_Variable_BSTArrayHeapAllocator_Remove {
// One script value: its type (a raw type id or a pointer to a complex type) and the raw value.  src: PDB 1.10.155
namespace BSScript
{
	struct Variable
	{
		struct TypeInfo
		{
			void* uData; // union of a raw type enum and a complex type pointer
		};

		TypeInfo VarType;
		uint64_t uiValue;
	};
}

// The engine's dynamic array of script values: the heap block first, then the element count.  src: PDB 1.10.155
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
	T* pBuffer() { return static_cast<T*>(data); }
};

// Releases one script value's contents.  src: PDB 1.10.155
void BSScript_Variable_Cleanup(BSScript::Variable* value);

// BSTArray<BSScript::Variable, BSTArrayHeapAllocator>::Remove  // src: PDB 1.10.155
void BSTArray_BSScript_Variable_BSTArrayHeapAllocator_Remove(BSTArray<BSScript::Variable, BSTArrayHeapAllocator>* array, unsigned int aiIndex, unsigned int aiHowMany)
{
	unsigned int iSize = array->size;
	if (aiHowMany == iSize) {
		BSScript::Variable* pBuffer = array->pBuffer();
		if (pBuffer != nullptr) {
			if (iSize != 0) {
				for (__int64 i = iSize; i != 0; --i)
					BSScript_Variable_Cleanup(pBuffer++);
			}
			array->size = 0;
		}
	} else {
		BSScript::Variable* pBuffer = array->pBuffer() + aiIndex;
		if (aiHowMany != 0) {
			for (__int64 j = aiHowMany; j != 0; --j)
				BSScript_Variable_Cleanup(pBuffer++);
		}
		array->MoveItems(array->pBuffer(), aiIndex, aiIndex + aiHowMany, array->size - aiIndex - aiHowMany, sizeof(BSScript::Variable));
		array->size -= aiHowMany;
	}
}
}   // namespace ns_BSTArray_BSScript_Variable_BSTArrayHeapAllocator_Remove

// @f4 0x142787680  bscore/BSTArray.inl:1173
namespace ns_BSTArray_BSScript_Variable_BSTArrayHeapAllocator_RemoveLast {
struct Entry {
    char data[0x10];
};
struct Array {
    Entry* data;  // 00
    char pad08[8];
    uint32_t count;         // 10
};
void BSScript_Variable_Cleanup(Entry* entry);

// Destroys the last entry and drops it.
void BSTArray_BSScript_Variable_BSTArrayHeapAllocator_RemoveLast(Array* array)
{
    BSScript_Variable_Cleanup(&array->data[array->count - 1]);
    --array->count;
}
}   // namespace ns_BSTArray_BSScript_Variable_BSTArrayHeapAllocator_RemoveLast

// @f4 0x1427876b0  bsscript/BSScriptArray.h:95
namespace ns_BSScript_Array_RemoveLastElement {
struct ScriptValue {
    uint64_t type;
    uint64_t payload;
};

void BSScript_Variable_Cleanup(ScriptValue*);

struct Array {
    uint64_t stackState[3];
    ScriptValue* ElementsA_pBuffer;
    uint32_t ElementsA_iAllocSize;
    uint32_t storageFlags;
    uint32_t ElementsA_iSize;

    void BSScript_Array_RemoveLastElement();
};

void Array::BSScript_Array_RemoveLastElement()
{
    BSScript_Variable_Cleanup(&ElementsA_pBuffer[ElementsA_iSize - 1]);
    --ElementsA_iSize;
}
}   // namespace ns_BSScript_Array_RemoveLastElement

// @f4 0x1427876e0  bscore/BSTArray.inl:451
namespace ns_BSTArray_BSScript_Variable_BSTArrayHeapAllocator_SetAllocSize {
struct BSScript_Variable;  // BSScript::Variable
// BSTArrayBase::SetAllocSize  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_SetAllocSize(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t newSize, uint32_t itemSize);

// BSTArray<BSScript::Variable, BSTArrayHeapAllocator>
struct BSScript_VariableArray : BSTArrayHeapAllocator, BSTArrayBase {
    void SetAllocSize(uint32_t newSize);  // BSTArray::SetAllocSize  // src: modding community (Buffout 4 PDB)
};

// Grows or shrinks the block to room for newSize items.
void BSScript_VariableArray::SetAllocSize(uint32_t aiAllocSize)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    BSTArrayBase_SetAllocSize(*this, allocator, currentCapacity, aiAllocSize, 16  /* sizeof(BSScript::Variable) */);
}
}   // namespace ns_BSTArray_BSScript_Variable_BSTArrayHeapAllocator_SetAllocSize

// @f4 0x142787810  VC/functional:239
namespace ns_std_Func_impl_Copy_lambda_14bc8f35 {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_lambda_14bc8f35;

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer), size, 8);
    }
    volatile uint32_t unused;
};

// The stored function object: the vtable followed by the lambda's four captures.
struct ScriptArrayCallbackImpl4 {
    const void* vtable;
    void* capture0;
    void* capture1;
    void* capture2;
    void* capture3;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_14bc8f35ebd88d5bb2deba19bd34df54>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Copy): copies the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl4* ThreadScrapFunction_14bc8f35_Copy(const ScriptArrayCallbackImpl4* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl4* copy = static_cast<ScriptArrayCallbackImpl4*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl4*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl4)));
    }
    if (copy) {
        copy->vtable = &std_Func_impl_vftable_lambda_14bc8f35;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
        copy->capture2 = impl->capture2;
        copy->capture3 = impl->capture3;
    }
    return copy;
}
}   // namespace ns_std_Func_impl_Copy_lambda_14bc8f35

// @f4 0x1427878a0  VC/functional:239
namespace ns_std_Func_impl_Copy_lambda_16114c1d {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_lambda_16114c1d;

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer), size, 8);
    }
    volatile uint32_t unused;
};

// The stored function object: the vtable followed by the lambda's three captures.
struct ScriptArrayCallbackImpl3 {
    const void* vtable;
    void* capture0;
    void* capture1;
    void* capture2;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_16114c1d7b79d596669e1fd2b8827eef>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Copy): copies the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl3* ThreadScrapFunction_16114c1d_Copy(const ScriptArrayCallbackImpl3* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl3* copy = static_cast<ScriptArrayCallbackImpl3*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl3*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl3)));
    }
    if (copy) {
        copy->vtable = &std_Func_impl_vftable_lambda_16114c1d;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
        copy->capture2 = impl->capture2;
    }
    return copy;
}
}   // namespace ns_std_Func_impl_Copy_lambda_16114c1d

// @f4 0x142787930  VC/functional:239
namespace ns_std_Func_impl_Copy_lambda_4651b87c {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_lambda_4651b87c;

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer), size, 8);
    }
    volatile uint32_t unused;
};

// The stored function object: the vtable followed by the lambda's two captures.
struct ScriptArrayCallbackImpl2 {
    const void* vtable;
    void* capture0;
    void* capture1;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_4651b87cc57a2dfcf69d0bfe8de014d9>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Copy): copies the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl2* ThreadScrapFunction_4651b87c_Copy(const ScriptArrayCallbackImpl2* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl2* copy = static_cast<ScriptArrayCallbackImpl2*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl2*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl2)));
    }
    if (copy) {
        copy->vtable = &std_Func_impl_vftable_lambda_4651b87c;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
    }
    return copy;
}
}   // namespace ns_std_Func_impl_Copy_lambda_4651b87c

// @f4 0x1427879b0  VC/functional:239
namespace ns_std_Func_impl_Copy_lambda_76127435 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_76127435...>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 0: _Copy (VS2012 <functional>: clone the empty lambda into the given storage or a fresh thread
// scrap heap block).

extern const void* std_Func_impl_vftable_lambda_76127435;   // the _Func_impl vtable
extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void* ScrapHeap_Allocate(void* heap, size_t size, uint32_t alignment);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    void* allocate(size_t count)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer), count * 0x10, 8);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct Lambda76127435
{
};

struct Lambda76127435FuncImpl
{
    template <class Other>
    Lambda76127435FuncImpl(const Other& func, const BSTThreadScrapSTLAllocator& al = BSTThreadScrapSTLAllocator())
        : vftable(&std_Func_impl_vftable_lambda_76127435), callee(func), allocator(al)
    {
    }
    Lambda76127435FuncImpl* _Copy(void* where);

    const void* vftable;
    Lambda76127435 callee;
    BSTThreadScrapSTLAllocator allocator;
};

Lambda76127435FuncImpl* Lambda76127435FuncImpl::_Copy(void* _Where)
{
    if (_Where == 0)
        _Where = allocator.allocate(1);
    new (_Where) Lambda76127435FuncImpl(callee);
    return static_cast<Lambda76127435FuncImpl*>(_Where);
}
}   // namespace ns_std_Func_impl_Copy_lambda_76127435

// @f4 0x142787a20  VC/functional:239
namespace ns_std_Func_impl_Copy_lambda_a448cbea {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_a448cbea...>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 0: _Copy (VS2012 <functional>: clone the empty lambda into the given storage or a fresh thread
// scrap heap block).

extern const void* std_Func_impl_vftable_lambda_a448cbea;   // the _Func_impl vtable
extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void* ScrapHeap_Allocate(void* heap, size_t size, uint32_t alignment);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    void* allocate(size_t count)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer), count * 0x10, 8);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct Lambdaa448cbea
{
};

struct Lambdaa448cbeaFuncImpl
{
    template <class Other>
    Lambdaa448cbeaFuncImpl(const Other& func, const BSTThreadScrapSTLAllocator& al = BSTThreadScrapSTLAllocator())
        : vftable(&std_Func_impl_vftable_lambda_a448cbea), callee(func), allocator(al)
    {
    }
    Lambdaa448cbeaFuncImpl* _Copy(void* where);

    const void* vftable;
    Lambdaa448cbea callee;
    BSTThreadScrapSTLAllocator allocator;
};

Lambdaa448cbeaFuncImpl* Lambdaa448cbeaFuncImpl::_Copy(void* _Where)
{
    if (_Where == 0)
        _Where = allocator.allocate(1);
    new (_Where) Lambdaa448cbeaFuncImpl(callee);
    return static_cast<Lambdaa448cbeaFuncImpl*>(_Where);
}
}   // namespace ns_std_Func_impl_Copy_lambda_a448cbea

// @f4 0x142787a90  VC/functional:239
namespace ns_std_Func_impl_Copy_lambda_b39e6330 {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_lambda_b39e6330;

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer), size, 8);
    }
    volatile uint32_t unused;
};

// The stored function object: the vtable followed by the lambda's two captures.
struct ScriptArrayCallbackImpl2 {
    const void* vtable;
    void* capture0;
    void* capture1;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_b39e63306dfe21c8d851a1aba608fa50>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Copy): copies the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl2* ThreadScrapFunction_b39e6330_Copy(const ScriptArrayCallbackImpl2* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl2* copy = static_cast<ScriptArrayCallbackImpl2*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl2*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl2)));
    }
    if (copy) {
        copy->vtable = &std_Func_impl_vftable_lambda_b39e6330;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
    }
    return copy;
}
}   // namespace ns_std_Func_impl_Copy_lambda_b39e6330

// @f4 0x142787b10  VC/functional:239
namespace ns_std_Func_impl_Copy_lambda_c295031e {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_c295031e...>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 0: _Copy (VS2012 <functional>: clone the empty lambda into the given storage or a fresh thread
// scrap heap block).

extern const void* std_Func_impl_vftable_lambda_c295031e;   // the _Func_impl vtable
extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void* ScrapHeap_Allocate(void* heap, size_t size, uint32_t alignment);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    void* allocate(size_t count)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer), count * 0x10, 8);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct Lambdac295031e
{
};

struct Lambdac295031eFuncImpl
{
    template <class Other>
    Lambdac295031eFuncImpl(const Other& func, const BSTThreadScrapSTLAllocator& al = BSTThreadScrapSTLAllocator())
        : vftable(&std_Func_impl_vftable_lambda_c295031e), callee(func), allocator(al)
    {
    }
    Lambdac295031eFuncImpl* _Copy(void* where);

    const void* vftable;
    Lambdac295031e callee;
    BSTThreadScrapSTLAllocator allocator;
};

Lambdac295031eFuncImpl* Lambdac295031eFuncImpl::_Copy(void* _Where)
{
    if (_Where == 0)
        _Where = allocator.allocate(1);
    new (_Where) Lambdac295031eFuncImpl(callee);
    return static_cast<Lambdac295031eFuncImpl*>(_Where);
}
}   // namespace ns_std_Func_impl_Copy_lambda_c295031e

// @f4 0x142787b80  VC/functional:239
namespace ns_std_Func_impl_Copy_lambda_d2f89bfd {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_d2f89bfd...>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 0: _Copy (VS2012 <functional>: clone the empty lambda into the given storage or a fresh thread
// scrap heap block).

extern const void* std_Func_impl_vftable_lambda_d2f89bfd;   // the _Func_impl vtable
extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void* ScrapHeap_Allocate(void* heap, size_t size, uint32_t alignment);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    void* allocate(size_t count)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer), count * 0x10, 8);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct Lambdad2f89bfd
{
};

struct Lambdad2f89bfdFuncImpl
{
    template <class Other>
    Lambdad2f89bfdFuncImpl(const Other& func, const BSTThreadScrapSTLAllocator& al = BSTThreadScrapSTLAllocator())
        : vftable(&std_Func_impl_vftable_lambda_d2f89bfd), callee(func), allocator(al)
    {
    }
    Lambdad2f89bfdFuncImpl* _Copy(void* where);

    const void* vftable;
    Lambdad2f89bfd callee;
    BSTThreadScrapSTLAllocator allocator;
};

Lambdad2f89bfdFuncImpl* Lambdad2f89bfdFuncImpl::_Copy(void* _Where)
{
    if (_Where == 0)
        _Where = allocator.allocate(1);
    new (_Where) Lambdad2f89bfdFuncImpl(callee);
    return static_cast<Lambdad2f89bfdFuncImpl*>(_Where);
}
}   // namespace ns_std_Func_impl_Copy_lambda_d2f89bfd

// @f4 0x142787bf0  VC/functional:239
namespace ns_std_Func_impl_Delete_this_lambda_14bc8f35 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_14bc8f35...>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 4: _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then hand
// the block back to the thread scrap heap).

extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void ScrapHeap_Deallocate(void* heap, void* block);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        ScrapHeap_Deallocate(MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer), block);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct Lambda14bc8f35FuncImpl
{
    virtual Lambda14bc8f35FuncImpl* _Copy(void* where) = 0;
    virtual Lambda14bc8f35FuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambda14bc8f35FuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambda14bc8f35FuncImpl::_Delete_this(bool _Deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (_Deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_lambda_14bc8f35

// @f4 0x142787c50  VC/functional:239
namespace ns_std_Func_impl_Delete_this_lambda_16114c1d {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_16114c1d...>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 4: _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then hand
// the block back to the thread scrap heap).

extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void ScrapHeap_Deallocate(void* heap, void* block);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        ScrapHeap_Deallocate(MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer), block);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct Lambda16114c1dFuncImpl
{
    virtual Lambda16114c1dFuncImpl* _Copy(void* where) = 0;
    virtual Lambda16114c1dFuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambda16114c1dFuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambda16114c1dFuncImpl::_Delete_this(bool _Deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (_Deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_lambda_16114c1d

// @f4 0x142787cb0  VC/functional:239
namespace ns_std_Func_impl_Delete_this_lambda_4651b87c {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_4651b87c...>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 4: _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then hand
// the block back to the thread scrap heap).

extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void ScrapHeap_Deallocate(void* heap, void* block);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        ScrapHeap_Deallocate(MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer), block);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct Lambda4651b87cFuncImpl
{
    virtual Lambda4651b87cFuncImpl* _Copy(void* where) = 0;
    virtual Lambda4651b87cFuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambda4651b87cFuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambda4651b87cFuncImpl::_Delete_this(bool _Deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (_Deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_lambda_4651b87c

// @f4 0x142787d10  VC/functional:239
namespace ns_std_Func_impl_Delete_this_lambda_76127435 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_76127435...>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 4: _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then hand
// the block back to the thread scrap heap).

extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void ScrapHeap_Deallocate(void* heap, void* block);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        ScrapHeap_Deallocate(MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer), block);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct Lambda76127435FuncImpl
{
    virtual Lambda76127435FuncImpl* _Copy(void* where) = 0;
    virtual Lambda76127435FuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambda76127435FuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambda76127435FuncImpl::_Delete_this(bool _Deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (_Deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_lambda_76127435

// @f4 0x142787d70  VC/functional:239
namespace ns_std_Func_impl_Delete_this_lambda_a448cbea {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_a448cbea...>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 4: _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then hand
// the block back to the thread scrap heap).

extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void ScrapHeap_Deallocate(void* heap, void* block);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        ScrapHeap_Deallocate(MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer), block);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct Lambdaa448cbeaFuncImpl
{
    virtual Lambdaa448cbeaFuncImpl* _Copy(void* where) = 0;
    virtual Lambdaa448cbeaFuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambdaa448cbeaFuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambdaa448cbeaFuncImpl::_Delete_this(bool _Deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (_Deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_lambda_a448cbea

// @f4 0x142787dd0  VC/functional:239
namespace ns_std_Func_impl_Delete_this_lambda_b39e6330 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_b39e6330...>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 4: _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then hand
// the block back to the thread scrap heap).

extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void ScrapHeap_Deallocate(void* heap, void* block);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        ScrapHeap_Deallocate(MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer), block);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct Lambdab39e6330FuncImpl
{
    virtual Lambdab39e6330FuncImpl* _Copy(void* where) = 0;
    virtual Lambdab39e6330FuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambdab39e6330FuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambdab39e6330FuncImpl::_Delete_this(bool _Deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (_Deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_lambda_b39e6330

// @f4 0x142787e30  VC/functional:239
namespace ns_std_Func_impl_Delete_this_lambda_c295031e {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_c295031e...>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 4: _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then hand
// the block back to the thread scrap heap).

extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void ScrapHeap_Deallocate(void* heap, void* block);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        ScrapHeap_Deallocate(MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer), block);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct Lambdac295031eFuncImpl
{
    virtual Lambdac295031eFuncImpl* _Copy(void* where) = 0;
    virtual Lambdac295031eFuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambdac295031eFuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambdac295031eFuncImpl::_Delete_this(bool _Deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (_Deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_lambda_c295031e

// @f4 0x142787e90  VC/functional:239
namespace ns_std_Func_impl_Delete_this_lambda_d2f89bfd {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_d2f89bfd...>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 4: _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then hand
// the block back to the thread scrap heap).

extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void ScrapHeap_Deallocate(void* heap, void* block);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        ScrapHeap_Deallocate(MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer), block);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct Lambdad2f89bfdFuncImpl
{
    virtual Lambdad2f89bfdFuncImpl* _Copy(void* where) = 0;
    virtual Lambdad2f89bfdFuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambdad2f89bfdFuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambdad2f89bfdFuncImpl::_Delete_this(bool _Deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (_Deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_lambda_d2f89bfd

// @f4 0x142787ef0  VC/functional:239
namespace ns_std_Func_impl_Do_call_lambda_14bc8f35 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSScriptInternalCodeTasklet_lambda_14bc8f35_operator_call(void*);

void std_Func_impl_Do_call_lambda_14bc8f35(Object* apArg1)
{
    BSScriptInternalCodeTasklet_lambda_14bc8f35_operator_call(&apArg1->m8);
}
}   // namespace ns_std_Func_impl_Do_call_lambda_14bc8f35

// @f4 0x142787f00  VC/functional:239
namespace ns_std_Func_impl_Do_call_lambda_16114c1d {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSScriptInternalCodeTasklet_lambda_16114c1d_operator_call(void*);

void std_Func_impl_Do_call_lambda_16114c1d(Object* apArg1)
{
    BSScriptInternalCodeTasklet_lambda_16114c1d_operator_call(&apArg1->m8);
}
}   // namespace ns_std_Func_impl_Do_call_lambda_16114c1d

// @f4 0x142787f10  VC/functional:239
// src: reasoned (the captured form)
struct Form
{
    uint64_t unk00;
    uint32_t formID; // 0x08
};

int32_t BSScript_TypeInfo_GetRawType(Form* form);                                            // the form's kind
void    BSScript_Internal_CodeTasklet_GetArrayElement(void* vm, void* variable, uint32_t formID, void** result);       // binds the variable

// src: reasoned (the lambda object of a std::function: captures at 0x08 and 0x10)
struct BindLambda
{
    void* std_Func_impl_Do_call_lambda_4651b87c(void* variable);

    void*           vtable;
    Form* form; // 0x08
    void*           vm;   // 0x10
};

// The std::function call: binds the variable to the captured form (id 0 unless the form is of kind 3).
void* BindLambda::std_Func_impl_Do_call_lambda_4651b87c(void* variable)
{
    Form* f = form;
    uint32_t formID = BSScript_TypeInfo_GetRawType(f) == 3 ? f->formID : 0;
    void* result = NULL;
    BSScript_Internal_CodeTasklet_GetArrayElement(vm, variable, formID, &result);
    return result;
}

// @f4 0x142787f70  VC/functional:239
namespace ns_std_Func_impl_Do_call_lambda_76127435 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSScriptInternalCodeTasklet_lambda_76127435_operator_call(void*);

void std_Func_impl_Do_call_lambda_76127435(Object* apArg1)
{
    BSScriptInternalCodeTasklet_lambda_76127435_operator_call(&apArg1->m8);
}
}   // namespace ns_std_Func_impl_Do_call_lambda_76127435

// @f4 0x142787f80  VC/functional:239
namespace ns_std_Func_impl_Do_call_lambda_a448cbea {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSScriptInternalCodeTasklet_lambda_a448cbea_operator_call(void*);

void std_Func_impl_Do_call_lambda_a448cbea(Object* apArg1)
{
    BSScriptInternalCodeTasklet_lambda_a448cbea_operator_call(&apArg1->m8);
}
}   // namespace ns_std_Func_impl_Do_call_lambda_a448cbea

// @f4 0x142787f90  VC/functional:239
namespace ns_std_Func_impl_Do_call_lambda_b39e6330 {
// An interned engine string: just the pointer to its shared block.  src: RTTI
class BSFixedString {
public:
    ~BSFixedString() throw();

private:
    void* m_data;
};

// Builds the default (empty) string.  src: traced callee
extern "C" void* BSFixedString_ctor(BSFixedString* string);

// Assigns the string stored in a tagged source record.  src: traced callee
extern "C" void BSScript_ByteCode_Argument_GetStringLiteral(void* source, BSFixedString* string);

// Looks the name up in the owner's table and returns the record.  src: traced callee
extern "C" void BSScript_Internal_CodeTasklet_GetStructVariable(void* table, void* key, BSFixedString* name, void** result);

// The object that owns the name source and the lookup table.  src: reasoned name
struct NameOwner {
    char pad00[8];
    void* source;   // +0x08
    void* table;    // +0x10
};

// Resolves a key to the record stored under its name.  src: reasoned name
void* std_Func_impl_Do_call_lambda_b39e6330(NameOwner* self, void* _V0)
{
    void* result;
    {
        BSFixedString name;
        BSFixedString_ctor(&name);

        BSScript_ByteCode_Argument_GetStringLiteral(self->source, &name);

        result = NULL;
        BSScript_Internal_CodeTasklet_GetStructVariable(self->table, _V0, &name, &result);
    }

    return result;
}
}   // namespace ns_std_Func_impl_Do_call_lambda_b39e6330

// @f4 0x142788000  VC/functional:239
namespace ns_std_Func_impl_Do_call_lambda_c295031e {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSScriptInternalCodeTasklet_lambda_c295031e_operator_call(void*);

void std_Func_impl_Do_call_lambda_c295031e(Object* apArg1)
{
    BSScriptInternalCodeTasklet_lambda_c295031e_operator_call(&apArg1->m8);
}
}   // namespace ns_std_Func_impl_Do_call_lambda_c295031e

// @f4 0x142788010  VC/functional:239
namespace ns_std_Func_impl_Do_call_lambda_d2f89bfd {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSScriptInternalCodeTasklet_lambda_d2f89bfd_operator_call(void*);

void std_Func_impl_Do_call_lambda_d2f89bfd(Object* apArg1)
{
    BSScriptInternalCodeTasklet_lambda_d2f89bfd_operator_call(&apArg1->m8);
}
}   // namespace ns_std_Func_impl_Do_call_lambda_d2f89bfd

// @f4 0x142788020  VC/functional:515
namespace ns_std_Func_class_Empty_BSScript_Variable_BSScriptInternalCodeTasklet {
class NiRefObject {
public:
    bool IsNull();

    void* vtable;
    uint8_t pad8[0x10];
    void* reference;
};

bool NiRefObject::IsNull()
{
    return reference == 0;
}
}   // namespace ns_std_Func_class_Empty_BSScript_Variable_BSScriptInternalCodeTasklet

// @f4 0x142788030  VC/functional:515
namespace ns_std_Func_class_Empty_BSScript_Variable_BSScriptInternalCodeTasklet_2 {
class NiRefObject {
public:
    bool std_Func_class_Empty_Variable();

    void* vtable;
    uint8_t pad8[0x10];
    void* reference;
};

bool NiRefObject::std_Func_class_Empty_Variable()
{
    return reference == 0;
}
}   // namespace ns_std_Func_class_Empty_BSScript_Variable_BSScriptInternalCodeTasklet_2

// @f4 0x142788040  VC/xrefwrap:326
// Returns its argument unchanged.
void* std_Callable_base_lambda_14bc8f35_0_Get_BSScriptInternalCodeTasklet(void* value)
{
    return value;
}

// @f4 0x142788050  VC/xrefwrap:321
// Returns its argument unchanged.
void* std_Callable_base_lambda_14bc8f35_0_Get_BSScriptInternalCodeTasklet_2(void* value)
{
    return value;
}

// @f4 0x142788060  VC/xrefwrap:326
// Returns its argument unchanged.
void* std_Callable_base_lambda_16114c1d_0_Get_BSScriptInternalCodeTasklet(void* value)
{
    return value;
}

// @f4 0x142788070  VC/xrefwrap:321
// Returns its argument unchanged.
void* std_Callable_base_lambda_16114c1d_0_Get_BSScriptInternalCodeTasklet_2(void* value)
{
    return value;
}

// @f4 0x142788080  VC/xrefwrap:326
// Returns its argument unchanged.
void* std_Callable_base_lambda_4651b87c_0_Get_BSScriptInternalCodeTasklet(void* value)
{
    return value;
}

// @f4 0x142788090  VC/xrefwrap:321
// Returns its argument unchanged.
void* std_Callable_base_lambda_4651b87c_0_Get_BSScriptInternalCodeTasklet_2(void* value)
{
    return value;
}

// @f4 0x1427880a0  VC/xrefwrap:326
// Returns its argument unchanged.
void* std_Callable_base_lambda_76127435_0_Get_BSScriptInternalCodeTasklet(void* value)
{
    return value;
}

// @f4 0x1427880b0  VC/xrefwrap:321
// Returns its argument unchanged.
void* std_Callable_base_lambda_76127435_0_Get_BSScriptInternalCodeTasklet_2(void* value)
{
    return value;
}

// @f4 0x1427880c0  VC/xrefwrap:326
// Returns its argument unchanged.
void* std_Callable_base_lambda_a448cbea_0_Get_BSScriptInternalCodeTasklet(void* value)
{
    return value;
}

// @f4 0x1427880d0  VC/xrefwrap:321
// std_Callable_base_lambda_a448cbea_0_Get_BSScriptInternalCodeTasklet_2: hands its argument back unchanged.
void* std_Callable_base_lambda_a448cbea_0_Get_BSScriptInternalCodeTasklet_2(void* self)
{
    return self;
}

// @f4 0x1427880e0  VC/xrefwrap:326
void* std_Callable_base_lambda_b39e6330_0_Get_BSScriptInternalCodeTasklet(void* self) {
    return self;
}

// @f4 0x1427880f0  VC/xrefwrap:321
void* std_Callable_base_lambda_b39e6330_0_Get_BSScriptInternalCodeTasklet_2(void* self) {
    return self;
}

// @f4 0x142788100  VC/xrefwrap:326
void* std_Callable_base_lambda_c295031e_0_Get_BSScriptInternalCodeTasklet(void* self) {
    return self;
}

// @f4 0x142788110  VC/xrefwrap:321
void* std_Callable_base_lambda_c295031e_0_Get_BSScriptInternalCodeTasklet_2(void* self) {
    return self;
}

// @f4 0x142788120  VC/xrefwrap:326
void* std_Callable_base_lambda_d2f89bfd_0_Get_BSScriptInternalCodeTasklet(void* self) {
    return self;
}

// @f4 0x142788130  VC/xrefwrap:321
void* std_Callable_base_lambda_d2f89bfd_0_Get_BSScriptInternalCodeTasklet_2(void* self) {
    return self;
}

// @f4 0x142788140  VC/functional:239
namespace ns_std_Func_impl_Get_lambda_14bc8f35 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_lambda_14bc8f35(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_lambda_14bc8f35

// @f4 0x142788150  VC/functional:239
namespace ns_std_Func_impl_Get_lambda_16114c1d {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_lambda_16114c1d(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_lambda_16114c1d

// @f4 0x142788160  VC/functional:239
namespace ns_std_Func_impl_Get_lambda_4651b87c {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_lambda_4651b87c(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_lambda_4651b87c

// @f4 0x142788170  VC/functional:239
namespace ns_std_Func_impl_Get_lambda_76127435 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_lambda_76127435(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_lambda_76127435

// @f4 0x142788180  VC/functional:239
namespace ns_std_Func_impl_Get_lambda_a448cbea {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_lambda_a448cbea(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_lambda_a448cbea

// @f4 0x142788190  VC/functional:239
namespace ns_std_Func_impl_Get_lambda_b39e6330 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_lambda_b39e6330(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_lambda_b39e6330

// @f4 0x1427881a0  VC/functional:239
namespace ns_std_Func_impl_Get_lambda_c295031e {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_lambda_c295031e(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_lambda_c295031e

// @f4 0x1427881b0  VC/functional:239
namespace ns_std_Func_impl_Get_lambda_d2f89bfd {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_lambda_d2f89bfd(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_lambda_d2f89bfd

// @f4 0x1427881c0  VC/functional:515
namespace ns_std_Func_class_Local_BSScript_Variable_BSScriptInternalCodeTasklet {
class NiPointer {
public:
    bool std_Func_class_Local_BSScript_Variable_BSScriptInternalCodeTasklet();

    void* vtable;
    uint8_t pad8[0x10];
    void* pointer;
};

bool NiPointer::std_Func_class_Local_BSScript_Variable_BSScriptInternalCodeTasklet()
{
    return pointer == this;
}
}   // namespace ns_std_Func_class_Local_BSScript_Variable_BSScriptInternalCodeTasklet

// @f4 0x1427881d0  VC/functional:515
namespace ns_std_Func_class_Local_BSScript_Variable_BSScriptInternalCodeTasklet_2 {
class NiPointer {
public:
    bool std_Func_class_Local_BSScript_Variable_BSScriptInternalCodeTasklet_2();

    void* vtable;
    uint8_t pad8[0x10];
    void* pointer;
};

bool NiPointer::std_Func_class_Local_BSScript_Variable_BSScriptInternalCodeTasklet_2()
{
    return pointer == this;
}
}   // namespace ns_std_Func_class_Local_BSScript_Variable_BSScriptInternalCodeTasklet_2

// @f4 0x1427881e0  VC/functional:515
namespace ns_std_Func_class_Local_bool_Variable {
class NiPointer {
public:
    bool std_Func_class_Local_bool_Variable();

    void* vtable;
    uint8_t pad8[0x10];
    void* pointer;
};

bool NiPointer::std_Func_class_Local_bool_Variable()
{
    return pointer == this;
}
}   // namespace ns_std_Func_class_Local_bool_Variable

// @f4 0x1427881f0  VC/functional:239
namespace ns_std_Func_impl_Move_lambda_14bc8f35 {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_lambda_14bc8f35;

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer), size, 8);
    }
    volatile uint32_t unused;
};

// The stored function object: the vtable followed by the lambda's four captures.
struct ScriptArrayCallbackImpl4 {
    const void* vtable;
    void* capture0;
    void* capture1;
    void* capture2;
    void* capture3;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_14bc8f35ebd88d5bb2deba19bd34df54>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Move): moves the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl4* ThreadScrapFunction_14bc8f35_Move(const ScriptArrayCallbackImpl4* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl4* copy = static_cast<ScriptArrayCallbackImpl4*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl4*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl4)));
    }
    if (copy) {
        copy->vtable = &std_Func_impl_vftable_lambda_14bc8f35;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
        copy->capture2 = impl->capture2;
        copy->capture3 = impl->capture3;
    }
    return copy;
}
}   // namespace ns_std_Func_impl_Move_lambda_14bc8f35

// @f4 0x142788280  VC/functional:239
namespace ns_std_Func_impl_Move_lambda_16114c1d {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_lambda_16114c1d;

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer), size, 8);
    }
    volatile uint32_t unused;
};

// The stored function object: the vtable followed by the lambda's three captures.
struct ScriptArrayCallbackImpl3 {
    const void* vtable;
    void* capture0;
    void* capture1;
    void* capture2;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_16114c1d7b79d596669e1fd2b8827eef>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Move): moves the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl3* ThreadScrapFunction_16114c1d_Move(const ScriptArrayCallbackImpl3* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl3* copy = static_cast<ScriptArrayCallbackImpl3*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl3*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl3)));
    }
    if (copy) {
        copy->vtable = &std_Func_impl_vftable_lambda_16114c1d;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
        copy->capture2 = impl->capture2;
    }
    return copy;
}
}   // namespace ns_std_Func_impl_Move_lambda_16114c1d

// @f4 0x142788310  VC/functional:239
namespace ns_std_Func_impl_Move_lambda_4651b87c {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_lambda_4651b87c;

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer), size, 8);
    }
    volatile uint32_t unused;
};

// The stored function object: the vtable followed by the lambda's two captures.
struct ScriptArrayCallbackImpl2 {
    const void* vtable;
    void* capture0;
    void* capture1;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_4651b87cc57a2dfcf69d0bfe8de014d9>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Move): moves the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl2* ThreadScrapFunction_4651b87c_Move(const ScriptArrayCallbackImpl2* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl2* copy = static_cast<ScriptArrayCallbackImpl2*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl2*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl2)));
    }
    if (copy) {
        copy->vtable = &std_Func_impl_vftable_lambda_4651b87c;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
    }
    return copy;
}
}   // namespace ns_std_Func_impl_Move_lambda_4651b87c

// @f4 0x142788390  VC/functional:239
namespace ns_std_Func_impl_Move_lambda_76127435 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_76127435...>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 1: _Move (VS2012 <functional>: clone the empty lambda into the given storage or a fresh thread
// scrap heap block).

extern const void* std_Func_impl_vftable_lambda_76127435;   // the _Func_impl vtable
extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void* ScrapHeap_Allocate(void* heap, size_t size, uint32_t alignment);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    void* allocate(size_t count)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer), count * 0x10, 8);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct Lambda76127435
{
};

struct Lambda76127435FuncImpl
{
    template <class Other>
    Lambda76127435FuncImpl(const Other& func, const BSTThreadScrapSTLAllocator& al = BSTThreadScrapSTLAllocator())
        : vftable(&std_Func_impl_vftable_lambda_76127435), callee(func), allocator(al)
    {
    }
    Lambda76127435FuncImpl* _Move(void* where);

    const void* vftable;
    Lambda76127435 callee;
    BSTThreadScrapSTLAllocator allocator;
};

Lambda76127435FuncImpl* Lambda76127435FuncImpl::_Move(void* _Where)
{
    if (_Where == 0)
        _Where = allocator.allocate(1);
    new (_Where) Lambda76127435FuncImpl(callee);
    return static_cast<Lambda76127435FuncImpl*>(_Where);
}
}   // namespace ns_std_Func_impl_Move_lambda_76127435

// @f4 0x142788400  VC/functional:239
namespace ns_std_Func_impl_Move_lambda_a448cbea {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_a448cbea...>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 1: _Move (VS2012 <functional>: clone the empty lambda into the given storage or a fresh thread
// scrap heap block).

extern const void* std_Func_impl_vftable_lambda_a448cbea;   // the _Func_impl vtable
extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void* ScrapHeap_Allocate(void* heap, size_t size, uint32_t alignment);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    void* allocate(size_t count)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer), count * 0x10, 8);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct Lambdaa448cbea
{
};

struct Lambdaa448cbeaFuncImpl
{
    template <class Other>
    Lambdaa448cbeaFuncImpl(const Other& func, const BSTThreadScrapSTLAllocator& al = BSTThreadScrapSTLAllocator())
        : vftable(&std_Func_impl_vftable_lambda_a448cbea), callee(func), allocator(al)
    {
    }
    Lambdaa448cbeaFuncImpl* _Move(void* where);

    const void* vftable;
    Lambdaa448cbea callee;
    BSTThreadScrapSTLAllocator allocator;
};

Lambdaa448cbeaFuncImpl* Lambdaa448cbeaFuncImpl::_Move(void* _Where)
{
    if (_Where == 0)
        _Where = allocator.allocate(1);
    new (_Where) Lambdaa448cbeaFuncImpl(callee);
    return static_cast<Lambdaa448cbeaFuncImpl*>(_Where);
}
}   // namespace ns_std_Func_impl_Move_lambda_a448cbea

// @f4 0x142788470  VC/functional:239
namespace ns_std_Func_impl_Move_lambda_b39e6330 {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_lambda_b39e6330;

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer), size, 8);
    }
    volatile uint32_t unused;
};

// The stored function object: the vtable followed by the lambda's two captures.
struct ScriptArrayCallbackImpl2 {
    const void* vtable;
    void* capture0;
    void* capture1;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_b39e63306dfe21c8d851a1aba608fa50>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Move): moves the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl2* ThreadScrapFunction_b39e6330_Move(const ScriptArrayCallbackImpl2* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl2* copy = static_cast<ScriptArrayCallbackImpl2*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl2*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl2)));
    }
    if (copy) {
        copy->vtable = &std_Func_impl_vftable_lambda_b39e6330;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
    }
    return copy;
}
}   // namespace ns_std_Func_impl_Move_lambda_b39e6330

// @f4 0x1427884f0  VC/functional:239
namespace ns_std_Func_impl_Move_lambda_c295031e {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_c295031e...>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 1: _Move (VS2012 <functional>: clone the empty lambda into the given storage or a fresh thread
// scrap heap block).

extern const void* std_Func_impl_vftable_lambda_c295031e;   // the _Func_impl vtable
extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void* ScrapHeap_Allocate(void* heap, size_t size, uint32_t alignment);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    void* allocate(size_t count)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer), count * 0x10, 8);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct Lambdac295031e
{
};

struct Lambdac295031eFuncImpl
{
    template <class Other>
    Lambdac295031eFuncImpl(const Other& func, const BSTThreadScrapSTLAllocator& al = BSTThreadScrapSTLAllocator())
        : vftable(&std_Func_impl_vftable_lambda_c295031e), callee(func), allocator(al)
    {
    }
    Lambdac295031eFuncImpl* _Move(void* where);

    const void* vftable;
    Lambdac295031e callee;
    BSTThreadScrapSTLAllocator allocator;
};

Lambdac295031eFuncImpl* Lambdac295031eFuncImpl::_Move(void* _Where)
{
    if (_Where == 0)
        _Where = allocator.allocate(1);
    new (_Where) Lambdac295031eFuncImpl(callee);
    return static_cast<Lambdac295031eFuncImpl*>(_Where);
}
}   // namespace ns_std_Func_impl_Move_lambda_c295031e

// @f4 0x142788560  VC/functional:239
namespace ns_std_Func_impl_Move_lambda_d2f89bfd {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_d2f89bfd...>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 1: _Move (VS2012 <functional>: clone the empty lambda into the given storage or a fresh thread
// scrap heap block).

extern const void* std_Func_impl_vftable_lambda_d2f89bfd;   // the _Func_impl vtable
extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void* ScrapHeap_Allocate(void* heap, size_t size, uint32_t alignment);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    void* allocate(size_t count)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer), count * 0x10, 8);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct Lambdad2f89bfd
{
};

struct Lambdad2f89bfdFuncImpl
{
    template <class Other>
    Lambdad2f89bfdFuncImpl(const Other& func, const BSTThreadScrapSTLAllocator& al = BSTThreadScrapSTLAllocator())
        : vftable(&std_Func_impl_vftable_lambda_d2f89bfd), callee(func), allocator(al)
    {
    }
    Lambdad2f89bfdFuncImpl* _Move(void* where);

    const void* vftable;
    Lambdad2f89bfd callee;
    BSTThreadScrapSTLAllocator allocator;
};

Lambdad2f89bfdFuncImpl* Lambdad2f89bfdFuncImpl::_Move(void* _Where)
{
    if (_Where == 0)
        _Where = allocator.allocate(1);
    new (_Where) Lambdad2f89bfdFuncImpl(callee);
    return static_cast<Lambdad2f89bfdFuncImpl*>(_Where);
}
}   // namespace ns_std_Func_impl_Move_lambda_d2f89bfd

// @f4 0x142788620  VC/functional:239
// src: reasoned name

extern unsigned char lambda_14bc8f35_RTTI_Type_Descriptor[];

void* std_Func_impl_Target_type_lambda_14bc8f35()
{
    return lambda_14bc8f35_RTTI_Type_Descriptor;
}

// @f4 0x142788630  VC/functional:239
// src: reasoned name

extern unsigned char lambda_16114c1d_RTTI_Type_Descriptor[];

void* std_Func_impl_Target_type_lambda_16114c1d()
{
    return lambda_16114c1d_RTTI_Type_Descriptor;
}

// @f4 0x142788640  VC/functional:239
// src: reasoned name

extern unsigned char lambda_4651b87c_RTTI_Type_Descriptor[];

void* std_Func_impl_Target_type_lambda_4651b87c()
{
    return lambda_4651b87c_RTTI_Type_Descriptor;
}

// @f4 0x142788650  VC/functional:239
// src: RTTI - virtual slot 3 of std::_Func_impl, the _Target_type() accessor:
// it returns the type_info of the stored closure type, which is data.
extern "C" char lambda_76127435_RTTI_Type_Descriptor;

void* std_Func_impl_Target_type_lambda_76127435()
{
    return &lambda_76127435_RTTI_Type_Descriptor;
}

// @f4 0x142788660  VC/functional:239
// src: reasoned name

extern unsigned char lambda_a448cbea_RTTI_Type_Descriptor[];

void* std_Func_impl_Target_type_lambda_a448cbea()
{
    return lambda_a448cbea_RTTI_Type_Descriptor;
}

// @f4 0x142788670  VC/functional:239
// src: reasoned name

extern unsigned char lambda_b39e6330_RTTI_Type_Descriptor[];

void* std_Func_impl_Target_type_lambda_b39e6330()
{
    return lambda_b39e6330_RTTI_Type_Descriptor;
}

// @f4 0x142788680  VC/functional:239
// src: reasoned name

extern unsigned char lambda_c295031e_RTTI_Type_Descriptor[];

void* std_Func_impl_Target_type_lambda_c295031e()
{
    return lambda_c295031e_RTTI_Type_Descriptor;
}

// @f4 0x142788690  VC/functional:239
// src: reasoned name

extern unsigned char lambda_d2f89bfd_RTTI_Type_Descriptor[];

void* std_Func_impl_Target_type_lambda_d2f89bfd()
{
    return lambda_d2f89bfd_RTTI_Type_Descriptor;
}

// @f4 0x1427886a0  VC/functional:515
namespace ns_std_Func_class_Tidy_BSScript_Variable_BSScriptInternalCodeTasklet {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void std_Func_class_Tidy_BSScript_Variable_BSScriptInternalCodeTasklet(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(block != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace ns_std_Func_class_Tidy_BSScript_Variable_BSScriptInternalCodeTasklet

// @f4 0x1427886d0  VC/functional:515
namespace ns_std_Func_class_Tidy_BSScript_Variable_BSScriptInternalCodeTasklet_2 {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void std_Func_class_Tidy_BSScript_Variable_BSScriptInternalCodeTasklet_2(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(block != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace ns_std_Func_class_Tidy_BSScript_Variable_BSScriptInternalCodeTasklet_2

// @f4 0x142788700  VC/functional:515
namespace ns_std_Func_class_Tidy_bool_Variable {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void std_Func_class_Tidy_bool_Variable(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(block != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace ns_std_Func_class_Tidy_bool_Variable

// @f4 0x142788730  bscore/bstscrapstlallocator.h:105
namespace ns_BSTThreadScrapSTLAllocator_allocate_lambda_14bc8f35 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate_lambda_14bc8f35(ScrapAllocator*, size_t aiCount)
{
    const size_t bytes = aiCount * 48;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    return ScrapHeap_Allocate(heap, bytes, 8);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_allocate_lambda_14bc8f35

// @f4 0x142788780  bscore/bstscrapstlallocator.h:105
namespace ns_BSTThreadScrapSTLAllocator_allocate_lambda_16114c1d {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate_lambda_16114c1d(ScrapAllocator*, size_t aiCount)
{
    const size_t bytes = aiCount * 40;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    return ScrapHeap_Allocate(heap, bytes, 8);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_allocate_lambda_16114c1d

// @f4 0x1427887d0  bscore/bstscrapstlallocator.h:105
namespace ns_BSTThreadScrapSTLAllocator_allocate_lambda_4651b87c {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate_lambda_4651b87c(ScrapAllocator*, size_t aiCount)
{
    const size_t bytes = aiCount * 32;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    return ScrapHeap_Allocate(heap, bytes, 8);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_allocate_lambda_4651b87c

// @f4 0x142788820  bscore/bstscrapstlallocator.h:105
namespace ns_BSTThreadScrapSTLAllocator_allocate_lambda_76127435 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate_lambda_76127435(ScrapAllocator*, size_t aiCount)
{
    const size_t bytes = aiCount * 16;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    return ScrapHeap_Allocate(heap, bytes, 8);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_allocate_lambda_76127435

// @f4 0x142788870  bscore/bstscrapstlallocator.h:105
namespace ns_BSTThreadScrapSTLAllocator_allocate_lambda_a448cbea {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate_lambda_a448cbea(ScrapAllocator*, size_t aiCount)
{
    const size_t bytes = aiCount * 16;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    return ScrapHeap_Allocate(heap, bytes, 8);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_allocate_lambda_a448cbea

// @f4 0x1427888c0  bscore/bstscrapstlallocator.h:105
namespace ns_BSTThreadScrapSTLAllocator_allocate_lambda_b39e6330 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate_lambda_b39e6330(ScrapAllocator*, size_t aiCount)
{
    const size_t bytes = aiCount * 32;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    return ScrapHeap_Allocate(heap, bytes, 8);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_allocate_lambda_b39e6330

// @f4 0x142788910  bscore/bstscrapstlallocator.h:105
namespace ns_BSTThreadScrapSTLAllocator_allocate_lambda_c295031e {
struct MemoryManager;
struct ScrapHeap;
struct ScratchAllocator;
struct Entry
{
    void* key;
    void* value;
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
void* ScrapHeap_Allocate(ScrapHeap* heap, size_t bytes, size_t alignment);

void* BSTThreadScrapSTLAllocator_allocate_lambda_c295031e(ScratchAllocator*, size_t aiCount)
{
    size_t bytes = aiCount * sizeof(Entry);
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer), bytes, __alignof(Entry));
}
}   // namespace ns_BSTThreadScrapSTLAllocator_allocate_lambda_c295031e

// @f4 0x142788960  bscore/bstscrapstlallocator.h:105
namespace ns_BSTThreadScrapSTLAllocator_allocate_lambda_d2f89bfd {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate_lambda_d2f89bfd(ScrapAllocator*, size_t aiCount)
{
    const size_t bytes = aiCount * 16;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    return ScrapHeap_Allocate(heap, bytes, 8);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_allocate_lambda_d2f89bfd

// @f4 0x1427889b0  bscore/bstscrapstlallocator.h:114
namespace ns_BSTThreadScrapSTLAllocator_deallocate_lambda_14bc8f35 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTThreadScrapSTLAllocator_deallocate_lambda_14bc8f35(ScrapAllocator*, void* apPointer)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    ScrapHeap_Deallocate(heap, apPointer);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_deallocate_lambda_14bc8f35

// @f4 0x142788a00  bscore/bstscrapstlallocator.h:114
namespace ns_BSTThreadScrapSTLAllocator_deallocate_lambda_16114c1d {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTThreadScrapSTLAllocator_deallocate_lambda_16114c1d(ScrapAllocator*, void* apPointer)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    ScrapHeap_Deallocate(heap, apPointer);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_deallocate_lambda_16114c1d

// @f4 0x142788a50  bscore/bstscrapstlallocator.h:114
namespace ns_BSTThreadScrapSTLAllocator_deallocate_lambda_4651b87c {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTThreadScrapSTLAllocator_deallocate_lambda_4651b87c(ScrapAllocator*, void* apPointer)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    ScrapHeap_Deallocate(heap, apPointer);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_deallocate_lambda_4651b87c

// @f4 0x142788aa0  bscore/bstscrapstlallocator.h:114
namespace ns_BSTThreadScrapSTLAllocator_deallocate_lambda_76127435 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTThreadScrapSTLAllocator_deallocate_lambda_76127435(ScrapAllocator*, void* apPointer)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    ScrapHeap_Deallocate(heap, apPointer);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_deallocate_lambda_76127435

// @f4 0x142788af0  bscore/bstscrapstlallocator.h:114
namespace ns_BSTThreadScrapSTLAllocator_deallocate_lambda_a448cbea {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTThreadScrapSTLAllocator_deallocate_lambda_a448cbea(ScrapAllocator*, void* apPointer)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    ScrapHeap_Deallocate(heap, apPointer);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_deallocate_lambda_a448cbea

// @f4 0x142788b40  bscore/bstscrapstlallocator.h:114
namespace ns_BSTThreadScrapSTLAllocator_deallocate_lambda_b39e6330 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTThreadScrapSTLAllocator_deallocate_lambda_b39e6330(ScrapAllocator*, void* apPointer)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    ScrapHeap_Deallocate(heap, apPointer);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_deallocate_lambda_b39e6330

// @f4 0x142788b90  bscore/bstscrapstlallocator.h:114
namespace ns_BSTThreadScrapSTLAllocator_deallocate_lambda_c295031e {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTThreadScrapSTLAllocator_deallocate_lambda_c295031e(ScrapAllocator*, void* apPointer)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    ScrapHeap_Deallocate(heap, apPointer);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_deallocate_lambda_c295031e

// @f4 0x142788be0  bscore/bstscrapstlallocator.h:114
namespace ns_BSTThreadScrapSTLAllocator_deallocate_lambda_d2f89bfd {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTThreadScrapSTLAllocator_deallocate_lambda_d2f89bfd(ScrapAllocator*, void* apPointer)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    ScrapHeap_Deallocate(heap, apPointer);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_deallocate_lambda_d2f89bfd

// @f4 0x142b48ff0  bsscript/bsscriptconstants.h:46
class BSFixedString;

extern BSFixedString sBaseObjectNameC_BSScriptInternalCodeTasklet;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sBaseObjectNameC_BSScriptInternalCodeTasklet();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sBaseObjectNameC_BSScriptInternalCodeTasklet()
{
    BSFixedString_ctor_char(&sBaseObjectNameC_BSScriptInternalCodeTasklet, "ScriptObject");
    atexit_atonexit(atexit_BSScript_Constants_sBaseObjectNameC_BSScriptInternalCodeTasklet);
}

// @f4 0x142b49020  bsscript/bsscriptconstants.h:42
namespace ns_init_BSScript_Constants_sEmptyStateNameC_BSScriptInternalCodeTasklet {
extern unsigned char str_empty[];
extern unsigned char sEmptyStateNameC_BSScriptInternalCodeTasklet[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sEmptyStateNameC_BSScriptInternalCodeTasklet();

void init_BSScript_Constants_sEmptyStateNameC_BSScriptInternalCodeTasklet()
{
    BSFixedString_ctor_char(sEmptyStateNameC_BSScriptInternalCodeTasklet, str_empty);
    atexit_atonexit(atexit_BSScript_Constants_sEmptyStateNameC_BSScriptInternalCodeTasklet);
}
}   // namespace ns_init_BSScript_Constants_sEmptyStateNameC_BSScriptInternalCodeTasklet

// @f4 0x142b49050  bsscript/bsscriptconstants.h:45
namespace ns_init_BSScript_Constants_sSelfVarNameC_BSScriptInternalCodeTasklet {
class BSFixedString;

extern BSFixedString sSelfVarNameC_BSScriptInternalCodeTasklet;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sSelfVarNameC_BSScriptInternalCodeTasklet();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sSelfVarNameC_BSScriptInternalCodeTasklet()
{
    BSFixedString_ctor_char(&sSelfVarNameC_BSScriptInternalCodeTasklet, "self");
    atexit_atonexit(atexit_BSScript_Constants_sSelfVarNameC_BSScriptInternalCodeTasklet);
}
}   // namespace ns_init_BSScript_Constants_sSelfVarNameC_BSScriptInternalCodeTasklet

// @f4 0x142b49080  bsscript/bsscriptconstants.h:44
namespace ns_init_BSScript_Constants_sStateVarNameC_BSScriptInternalCodeTasklet {
class BSFixedString;

extern BSFixedString sStateVarNameC_BSScriptInternalCodeTasklet;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sStateVarNameC_BSScriptInternalCodeTasklet();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sStateVarNameC_BSScriptInternalCodeTasklet()
{
    BSFixedString_ctor_char(&sStateVarNameC_BSScriptInternalCodeTasklet, "::State");
    atexit_atonexit(atexit_BSScript_Constants_sStateVarNameC_BSScriptInternalCodeTasklet);
}
}   // namespace ns_init_BSScript_Constants_sStateVarNameC_BSScriptInternalCodeTasklet

// @f4 0x142b490b0  bsscript/bsscriptconstants.h:43
namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BSScriptInternalCodeTasklet {
extern unsigned char str_empty[];
extern unsigned char sUngroupedPropertyGroupNameC_BSScriptInternalCodeTasklet[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BSScriptInternalCodeTasklet();

void init_BSScript_Constants_sUngroupedPropertyGroupNameC_BSScriptInternalCodeTasklet()
{
    BSFixedString_ctor_char(sUngroupedPropertyGroupNameC_BSScriptInternalCodeTasklet, str_empty);
    atexit_atonexit(atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BSScriptInternalCodeTasklet);
}
}   // namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BSScriptInternalCodeTasklet

// @f4 0x142c07b10
namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BSScriptInternalCodeTasklet {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sBaseObjectNameC_BSScriptInternalCodeTasklet;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sBaseObjectNameC_BSScriptInternalCodeTasklet() { BSFixedString_dtor(&sBaseObjectNameC_BSScriptInternalCodeTasklet); }
}   // namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BSScriptInternalCodeTasklet

// @f4 0x142c07b20
namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BSScriptInternalCodeTasklet {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sEmptyStateNameC_BSScriptInternalCodeTasklet;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sEmptyStateNameC_BSScriptInternalCodeTasklet() { BSFixedString_dtor(&sEmptyStateNameC_BSScriptInternalCodeTasklet); }
}   // namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BSScriptInternalCodeTasklet

// @f4 0x142c07b30
namespace ns_atexit_BSScript_Constants_sSelfVarNameC_BSScriptInternalCodeTasklet {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sSelfVarNameC_BSScriptInternalCodeTasklet;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sSelfVarNameC_BSScriptInternalCodeTasklet() { BSFixedString_dtor(&sSelfVarNameC_BSScriptInternalCodeTasklet); }
}   // namespace ns_atexit_BSScript_Constants_sSelfVarNameC_BSScriptInternalCodeTasklet

// @f4 0x142c07b40
namespace ns_atexit_BSScript_Constants_sStateVarNameC_BSScriptInternalCodeTasklet {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sStateVarNameC_BSScriptInternalCodeTasklet;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sStateVarNameC_BSScriptInternalCodeTasklet() { BSFixedString_dtor(&sStateVarNameC_BSScriptInternalCodeTasklet); }
}   // namespace ns_atexit_BSScript_Constants_sStateVarNameC_BSScriptInternalCodeTasklet

// @f4 0x142c07b50
namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BSScriptInternalCodeTasklet {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUngroupedPropertyGroupNameC_BSScriptInternalCodeTasklet;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BSScriptInternalCodeTasklet() { BSFixedString_dtor(&sUngroupedPropertyGroupNameC_BSScriptInternalCodeTasklet); }
}   // namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BSScriptInternalCodeTasklet
