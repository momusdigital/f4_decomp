// Functions of bsscript/BSScriptCompiledScriptLoader in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <stdint.h>
#include "MemoryManager.h"
#include <string.h>
#include "BSFixedString.h"
#include "BSTArray.h"
#include <stdio.h>
#include <atomic>
#include <new>
#include <stddef.h>
#include "BSScrapArray.h"
#include "shared/BlockTree.h"
#include "shared/BucketNode.h"
#include "shared/ChainTarget.h"
#include "shared/DatabaseHandles.h"
#include "shared/FixedStr.h"
#include "shared/FixedString.h"
#include "shared/HashEntry.h"
#include "shared/HashMap.h"
#include "shared/HashMapCtl.h"
#include "shared/InitObject.h"
#include "shared/Member10_Object.h"
#include "shared/Member18_Object.h"
#include "shared/Member38_Object.h"
#include "shared/Member8_Object.h"
#include "shared/MessageObject.h"
#include "shared/ScatterEntry.h"
#include "shared/ScatterTable.h"
#include "shared/StringHandle.h"
#include "shared/TableEntry.h"
#include "shared/TreeBlock.h"
#include "shared/HashTable.h"
#include "shared/BSTScatterTableDefaultKVStorage.h"
#include "types/ScrapHeap.h"
#include "types/BSTObjectArenaScrapAlloc.h"
#include "enums/BSContainer.h"
#include "enums/BSScript_Internal.h"

// @f4 0x14271d990  bsscript/BSScriptCompiledScriptLoader.cpp:34
namespace ns_BSScript_CompiledScriptLoader_ctor {
// src: PC_PDB_2019 0x14271d990

namespace BSScript {
    class ErrorLogger;
    class IStore;

    struct ILoader {
        virtual ~ILoader();
    };

    template <class T, class RefCount = void>
    class BSTSmartPointer {
    public:
        T* m_ptr;
        BSTSmartPointer() : m_ptr(0) {}
    };

    namespace Internal {
        class ReadableStringTable {
        public:
            char pad[24];
            ReadableStringTable() throw();
        };
    }

    class CompiledScriptLoader : public ILoader {
    public:
        ErrorLogger& rErrorHandler;
        BSTSmartPointer<IStore> pScriptStore;
        Internal::ReadableStringTable StringTable;
        unsigned char ucFileMajorVersion;
        unsigned char ucFileMinorVersion;
        unsigned char ucLoadFlags;

        CompiledScriptLoader(ErrorLogger& arErrorHandler, bool abLoadDebugInfo, bool abLoadDocStrings);
    };

    CompiledScriptLoader::CompiledScriptLoader(ErrorLogger& arErrorHandler, bool abLoadDebugInfo, bool abLoadDocStrings)
        : rErrorHandler(arErrorHandler),
          pScriptStore(),
          StringTable(),
          ucFileMajorVersion(0),
          ucFileMinorVersion(0),
          ucLoadFlags(0)
    {
        if (abLoadDebugInfo) {
            ucLoadFlags |= 1;
        }
        if (abLoadDocStrings) {
            ucLoadFlags |= 2;
        }
    }
}
}   // namespace ns_BSScript_CompiledScriptLoader_ctor

// @f4 0x14271db30  bsscript/BSScriptCompiledScriptLoader.cpp:52
namespace ns_BSScript_CompiledScriptLoader_SetScriptStore {
struct IStore
{
    virtual void Release(int flags) = 0;

    long uiRefCount;
};

struct CompiledScriptLoader
{
    uint64_t unk00;
    uint64_t rErrorHandler;
    IStore* pScriptStore;
};

void BSScript_CompiledScriptLoader_SetScriptStore(CompiledScriptLoader* holder, IStore** apNewStore)
{
    IStore* incoming = *apNewStore;
    IStore* previous = holder->pScriptStore;

    if (incoming != previous)
    {
        if (incoming != 0)
            _InterlockedIncrement(&incoming->uiRefCount);

        holder->pScriptStore = incoming;

        if (previous != 0 && _InterlockedDecrement(&previous->uiRefCount) == 0)
            previous->Release(1);
    }
}
}   // namespace ns_BSScript_CompiledScriptLoader_SetScriptStore

// @f4 0x14271dd40  bsscript/BSScriptCompiledScriptLoader.cpp:119
namespace ns_BSScript_CompiledScriptLoader_ReadDocString {
// ReadableStringTable subobject of the loader (src: PDB 1.10.155)
struct ReadableStringTable {
    char pad[0x1a];
};

// BSScript::CompiledScriptLoader layout (src: PDB 1.10.155)
struct BSScript_CompiledScriptLoader {
    char pad0[0x10];                        // +0x00
    void* pScriptStore;                     // +0x10
    ReadableStringTable StringTable;        // +0x18
    unsigned char ucLoadFlags;              // +0x32
};

// Data declarations from DECLS.txt
extern const unsigned char str_empty[]; // empty string literal (src: STRING "")
extern unsigned char BSFixedString_QEmptyString_empty[];       // static BSFixedString empty (src: PDB 1.10.155)
extern unsigned int BSFixedString_QEmptyString_local_static_guard;          // static guard (src: PDB 1.10.155)

// BSScript::Internal::ReadableStringTable::ReadString  // src: PDB 1.10.155
extern char __fastcall BSScript_Internal_ReadableStringTable_ReadString(void* a_this, void* a_pScriptStore, BSFixedString* a_arsString);
// BSScript::Internal::ReadableStringTable::SkipString  // src: PDB 1.10.155
extern char __fastcall BSScript_Internal_ReadableStringTable_SkipString(void* a_this, void* a_pScriptStore);

// Function declarations (using a_this instead of 'this' to avoid reserved keyword)
extern BSFixedString& __fastcall BSFixedString_ctor_char(BSFixedString* a_this, const char* src);       // BSFixedString::BSFixedString
extern BSFixedString& __fastcall BSFixedString_operator_assign(BSFixedString* a_this, BSFixedString* a_rhs); // BSFixedString::operator=
extern void __fastcall atexit_atonexit(void (__cdecl *)(void));                              // atexit
extern void __cdecl atexit_BSFixedString_QEmptyString_empty(void);                                                     // atexit destructor thunk

// BSScript::CompiledScriptLoader::ReadDocString  // src: PDB 1.10.155
char __fastcall BSScript_CompiledScriptLoader_ReadDocString(char* a_this, BSFixedString* arsString)
{
    unsigned char ucLoadFlags = ((BSScript_CompiledScriptLoader*)a_this)->ucLoadFlags;
    if ((ucLoadFlags & 1) != 0 && (ucLoadFlags & 2) != 0)
    {
        // ReadString(&this->StringTable, this->pScriptStore, arsString)
        return BSScript_Internal_ReadableStringTable_ReadString(&((BSScript_CompiledScriptLoader*)a_this)->StringTable, ((BSScript_CompiledScriptLoader*)a_this)->pScriptStore, arsString);
    }

    unsigned char pScriptStore2 = BSScript_Internal_ReadableStringTable_SkipString(&((BSScript_CompiledScriptLoader*)a_this)->StringTable, ((BSScript_CompiledScriptLoader*)a_this)->pScriptStore);

    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0)
    {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_ctor_char((BSFixedString*)BSFixedString_QEmptyString_empty, (const char*)str_empty);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty);
    }

    BSFixedString_operator_assign(arsString, (BSFixedString*)BSFixedString_QEmptyString_empty);
    return pScriptStore2;
}
}   // namespace ns_BSScript_CompiledScriptLoader_ReadDocString

// @f4 0x14271e3f0  bsscript/BSScriptCompiledScriptLoader.cpp:277
namespace ns_BSScript_CompiledScriptLoader_ReadStringTable {
struct CompiledScriptLoader;
struct IStore;

struct CompiledScriptLoader
{
    uint8_t pad0[0x8];
    void* rErrorHandler; // +0x8
    IStore* pScriptStore; // +0x10
    unsigned char m18; // +0x18
    int ReadStringTable();
};

struct IStore
{
    virtual void vf0();
    virtual void GetSize();
    virtual void GetPosition();
    virtual void Seek();
    virtual void Read();
    virtual void Write();
    virtual void Open();
    virtual void Close();
    virtual void* StoreName();
};

struct StackObj20
{
    void* m0; // +0x0
    void* m8; // +0x8
};

extern unsigned char BSScript_Internal_CachedErrorMessageImpl_char_vftable[];
extern unsigned char str_Failed_to_read_string_table[];
void* BSFixedString_ctor(void*);
void* BSFixedString_dtor(void*);
void* BSFixedString_QString(void*);
void* BSScript_ICachedErrorMessage_ctor(void*);
void* BSScript_ICachedErrorMessage_dtor(void*);
void* BSScript_ErrorLogger_PostCachedError_char(void*, void*, void*, int);
unsigned char BSScript_Internal_ReadableStringTable_Init(void*, void*, int);

int CompiledScriptLoader::ReadStringTable()
{
    StackObj20 tmp;
    unsigned char tmp2[16];
    unsigned char result = BSScript_Internal_ReadableStringTable_Init(&m18, pScriptStore, BSScript::Internal::Small);
    void* value10 = this;
    if (result == 0)
    {
        void* result2 = pScriptStore->StoreName();
        void* result3 = BSFixedString_QString(result2);
        void* value4 = rErrorHandler;
        BSScript_ICachedErrorMessage_ctor(&tmp);
        tmp.m0 = BSScript_Internal_CachedErrorMessageImpl_char_vftable;
        tmp.m8 = str_Failed_to_read_string_table;
        BSFixedString_ctor(tmp2);
        BSScript_ErrorLogger_PostCachedError_char(value4, &tmp, result3, 2);
        BSFixedString_dtor(tmp2);
        BSScript_ICachedErrorMessage_dtor(&tmp);
        value10 = value4;
    }
    return result;
}
}   // namespace ns_BSScript_CompiledScriptLoader_ReadStringTable

// @f4 0x142724640  bsscript/BSScriptCompiledScriptLoader.cpp:74
namespace ns_BSScriptCompiledScriptLoader_lambda_de202769_operator_call {
extern char str_Cannot_load_class_s_without_a_store[];
int __stdcall FormatTextBuffer(char* buffer, size_t bufferSize, const char* format, ...);
void BSFixedString_operator_shl(void*, const char*);

void BSScriptCompiledScriptLoader_lambda_de202769_operator_call(void* apArg1, void* arsError)
{
    void* v1 = *(void**)apArg1;
    void* v2 = *(void**)v1;
    char serror[1024];
    FormatTextBuffer(serror, sizeof(serror), str_Cannot_load_class_s_without_a_store, v2);
    BSFixedString_operator_shl(arsError, serror);
}
}   // namespace ns_BSScriptCompiledScriptLoader_lambda_de202769_operator_call

// @f4 0x1427246a0  bsscript/BSScriptCompiledScriptLoader.cpp:86
namespace ns_BSScriptCompiledScriptLoader_lambda_2f1b5f21_operator_call {
extern char str_Cannot_open_store_for_class_s_missing_fi[];
int __stdcall FormatTextBuffer(char* buffer, size_t bufferSize, const char* format, ...);
void BSFixedString_operator_shl(void*, const char*);

void BSScriptCompiledScriptLoader_lambda_2f1b5f21_operator_call(void* apArg1, void* arsError)
{
    void* v1 = *(void**)apArg1;
    void* v2 = *(void**)v1;
    char serror[1024];
    FormatTextBuffer(serror, sizeof(serror), str_Cannot_open_store_for_class_s_missing_fi, v2);
    BSFixedString_operator_shl(arsError, serror);
}
}   // namespace ns_BSScriptCompiledScriptLoader_lambda_2f1b5f21_operator_call

// @f4 0x142724700  bsscript/BSScriptCompiledScriptLoader.cpp:181
namespace ns_BSScriptCompiledScriptLoader_lambda_0ea3f818_operator_call {
extern char str_Version_number_is_too_new_Expected_u_u_o[];
struct Reader {
    const uint8_t* position;
};
void BSsprintf_char_uint64(char* buffer, uint32_t size, const char* format, ...);
void BSFixedString_operator_shl(void* message, const char* text);

// Builds the message (format at 0x14307c2a0) for the two bytes at +0x30 of the reader's position.
void BSScriptCompiledScriptLoader_lambda_0ea3f818_operator_call(Reader* reader, void* arsError)
{
    char serrorString[0x400];
    BSsprintf_char_uint64(serrorString, 0x400, str_Version_number_is_too_new_Expected_u_u_o, 3, 9, reader->position[0x30], reader->position[0x31]);
    BSFixedString_operator_shl(arsError, serrorString);
}
}   // namespace ns_BSScriptCompiledScriptLoader_lambda_0ea3f818_operator_call

// @f4 0x142724780  bsscript/BSScriptCompiledScriptLoader.cpp:196
namespace ns_BSScriptCompiledScriptLoader_lambda_8e0f4ac9_operator_call {
// A one-pointer string value.  src: reasoned name
class BSFixedString {
public:
    BSFixedString& operator=(const char* text) throw();

    void* data;
};

// A version record: a 0x30-byte header followed by the major and minor bytes.
// src: reasoned name
struct VersionRecord {
    char pad00[0x30];  // +0x00
    uint8_t major;     // +0x30
    uint8_t minor;     // +0x31
};

// The "version too old" format string.  src: a string in the executable
extern "C" char str_Version_number_is_too_old_Expected_3_0_o[];

// Formats text into a caller buffer.  src: reasoned name
int FormatTextBuffer(char* buffer, size_t bufferSize, const char* format, ...);

// Builds the "version number is too old" message for the record behind the
// handle.  src: a string in the executable
void BuildVersionMessage(void** handle, BSFixedString* arsError)
{
    VersionRecord* record = (VersionRecord*)*handle;
    char serrorString[0x400];
    FormatTextBuffer(serrorString, 0x400, str_Version_number_is_too_old_Expected_3_0_o, record->major, record->minor);
    *arsError = serrorString;
}
}   // namespace ns_BSScriptCompiledScriptLoader_lambda_8e0f4ac9_operator_call

// @f4 0x1427247e0  bsscript/BSScriptCompiledScriptLoader.cpp:217
namespace ns_BSScriptCompiledScriptLoader_lambda_c5582e3d_operator_call {
extern char str_Game_ID_number_doesn_t_match_Expected_0x[];
struct Reader {
    const uint16_t* position;
};
void BSsprintf_char_uint64(char* buffer, uint32_t size, const char* format, ...);
void BSFixedString_operator_shl(void* message, const char* text);

// Builds the message (format at 0x14307c320) for the 16-bit value at the reader's position.
void BSScriptCompiledScriptLoader_lambda_c5582e3d_operator_call(Reader* reader, void* arsError)
{
    char serrorString[0x400];
    BSsprintf_char_uint64(serrorString, 0x400, str_Game_ID_number_doesn_t_match_Expected_0x, 2, *reader->position);
    BSFixedString_operator_shl(arsError, serrorString);
}
}   // namespace ns_BSScriptCompiledScriptLoader_lambda_c5582e3d_operator_call

// @f4 0x142724850  bsscript/BSScriptCompiledScriptLoader.cpp:489
namespace ns_BSScriptCompiledScriptLoader_lambda_ad73c806_operator_call {
extern uint8_t str_Warning_Property_s_in_group_info_s_appea[];
uint64_t BSFixedString_QString(uint64_t);
void BSsprintf_char_uint64(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);
void BSFixedString_operator_shl(uint64_t, uint64_t);

void BSScriptCompiledScriptLoader_lambda_ad73c806_operator_call(uint64_t *self,uint64_t arsWarning)

{
  uint64_t string;
  uint64_t string2;
  uint64_t string3;
  uint8_t swarningText [1024];

  string = BSFixedString_QString((uint64_t)(self[1]));
  string2 = BSFixedString_QString((uint64_t)(self[1] + 8));
  string3 = BSFixedString_QString((uint64_t)(*self));
  BSsprintf_char_uint64((uint64_t)(swarningText),(uint64_t)(0x400),(uint64_t)(str_Warning_Property_s_in_group_info_s_appea),(uint64_t)(string3),(uint64_t)(string2),(uint64_t)(string));
  BSFixedString_operator_shl((uint64_t)(arsWarning),(uint64_t)(swarningText));
  return;
}
}   // namespace ns_BSScriptCompiledScriptLoader_lambda_ad73c806_operator_call

// @f4 0x1427248f0  bsscript/BSScriptCompiledScriptLoader.cpp:513
namespace ns_BSScriptCompiledScriptLoader_lambda_f393b1d3_operator_call {
extern "C" const char* BSFixedString_QString(void* self);
extern "C" int BSsprintf_char_uint64(char* buffer, size_t size, const char* format, ...);
extern "C" void* BSFixedString_operator_shl(void* self, const char* str);
extern "C" const char str_Warning_Property_group_s_appears_more_th[];

struct BSScriptCompiledScriptLoader_lambda_f393b1d3_operator_call_Struct {
    void* unk00;
};

extern "C" void* BSScriptCompiledScriptLoader_lambda_f393b1d3_operator_call(BSScriptCompiledScriptLoader_lambda_f393b1d3_operator_call_Struct* self, void* arsWarning)
{
    const char* a = BSFixedString_QString(self->unk00);
    const char* b = BSFixedString_QString(reinterpret_cast<uint8_t*>(self->unk00) + 8);
    char swarningText[0x400];
    BSsprintf_char_uint64(swarningText, 0x400, str_Warning_Property_group_s_appears_more_th, b, a);
    return BSFixedString_operator_shl(arsWarning, swarningText);
}
}   // namespace ns_BSScriptCompiledScriptLoader_lambda_f393b1d3_operator_call

// @f4 0x142724990  bsscript/BSScriptCompiledScriptLoader.cpp:607
namespace ns_BSScriptCompiledScriptLoader_lambda_73eb13ee_operator_call {
class BSFixedString
{
public:
    BSFixedString& operator=(const char* string);

    const char* data;
};

int FormatTextBuffer(char* buffer, size_t size, const char* format, ...);
const char* BSFixedString_QString(void* name);

struct Owner
{
    char pad[8];
    char name[8];       // 0x08
};

struct Info
{
    void* varName;              // 0x00
    Owner* owner;     // 0x08

    void BSScriptCompiledScriptLoader_lambda_73eb13ee_operator_call(BSFixedString* result);
};

void Info::BSScriptCompiledScriptLoader_lambda_73eb13ee_operator_call(BSFixedString* arsWarning)
{
    char swarningText[0x400];
    const char* objectName = BSFixedString_QString(owner);
    const char* structName = BSFixedString_QString(owner->name);
    const char* name = BSFixedString_QString(varName);
    FormatTextBuffer(swarningText, sizeof(swarningText), "Warning: Var \"%s\" in struct order info \"%s\" for object \"%s\" appears more then once. Ignoring second appearance", name, structName, objectName);
    *arsWarning = swarningText;
}
}   // namespace ns_BSScriptCompiledScriptLoader_lambda_73eb13ee_operator_call

// @f4 0x142724a30  bsscript/BSScriptCompiledScriptLoader.cpp:631
namespace ns_BSScriptCompiledScriptLoader_lambda_23f83189_operator_call {
int FormatTextBuffer(char* buffer, size_t size, const char* format, ...);

extern const char str_Warning_Struct_order_info_s_appears_more[]; // the "%s %s"-style format

const char* BSFixedString_QString(const void* str); // the text of a fixed string
void        BSFixedString_operator_shl(void* str, const char* text); // sets a fixed string

// src: reasoned (two names)
struct NamePair
{
    uint8_t first[8];  // 0x00
    uint8_t second[8]; // 0x08
};

// src: reasoned
struct Holder
{
    void BSScriptCompiledScriptLoader_lambda_23f83189_operator_call(void* out) const;

    NamePair* names; // 0x00
};

// Formats the two names into the output string.
void Holder::BSScriptCompiledScriptLoader_lambda_23f83189_operator_call(void* arsWarning) const
{
    const char* first = BSFixedString_QString(names->first);
    const char* second = BSFixedString_QString(names->second);
    char swarningText[0x400];
    FormatTextBuffer(swarningText, sizeof(swarningText), str_Warning_Struct_order_info_s_appears_more, second, first);
    BSFixedString_operator_shl(arsWarning, swarningText);
}
}   // namespace ns_BSScriptCompiledScriptLoader_lambda_23f83189_operator_call

// @f4 0x142724ac0  bsscript/BSScriptCompiledScriptLoader.cpp:736
namespace ns_BSScriptCompiledScriptLoader_lambda_7ebb8ff6_operator_call {
struct NamedHandle {
    void* name;
};

struct FixedNameString;

extern const char str_Unable_to_find_object_s[];
const char* BSFixedString_QString(void* name);
int BSsprintf_char_uint64(char* buffer, size_t bufferSize, const char* format, ...);
void BSFixedString_operator_shl(FixedNameString* out, const char* text);

// Formats the handle's name into a fixed string
// src: reasoned name
void BSScriptCompiledScriptLoader_lambda_7ebb8ff6_operator_call(NamedHandle* handle, FixedNameString* arsError)
{
    char serrorString[0x400];
    BSsprintf_char_uint64(serrorString, sizeof(serrorString), str_Unable_to_find_object_s, BSFixedString_QString(handle->name));
    BSFixedString_operator_shl(arsError, serrorString);
}
}   // namespace ns_BSScriptCompiledScriptLoader_lambda_7ebb8ff6_operator_call

// @f4 0x142724b30  bsscript/BSScriptCompiledScriptLoader.cpp:815
namespace ns_BSScriptCompiledScriptLoader_lambda_6d057e03_operator_call {

struct ScriptObject
{
    uint8_t objectState[0xc0];
    FixedString name;
};

const char* BSFixedString_QString(const FixedString* string);
void BSsprintf_char_uint64(char* buffer, size_t capacity, const char* format, ...);
void BSFixedString_operator_shl(FixedString* string, const char* text);

struct DuplicateProperty
{
    const FixedString* property;
    const ScriptObject* owner;

    void BSScriptCompiledScriptLoader_lambda_6d057e03_operator_call(FixedString* result) const;
};

void DuplicateProperty::BSScriptCompiledScriptLoader_lambda_6d057e03_operator_call(FixedString* arsError) const
{
    const char* ownerName = BSFixedString_QString(&owner->name);
    const char* propertyName = BSFixedString_QString(property);
    char serrorString[1024];
    BSsprintf_char_uint64(serrorString, sizeof(serrorString), "Duplicate property \"%s\" in object \"%s\"", propertyName, ownerName);
    BSFixedString_operator_shl(arsError, serrorString);
}
}   // namespace ns_BSScriptCompiledScriptLoader_lambda_6d057e03_operator_call

// @f4 0x142724bd0  bsscript/BSScriptCompiledScriptLoader.cpp:851
namespace ns_BSScriptCompiledScriptLoader_lambda_4d2c9b90_operator_call {
extern "C" void* BSFixedString_QString(void* self);
extern "C" int BSsprintf_char_uint64(char* buffer, size_t size, const char* format, ...);
extern "C" void* BSFixedString_operator_shl(void* self, const char* str);
extern "C" const char str_Duplicate_variable_s_in_object_s[];

extern "C" void BSScriptCompiledScriptLoader_lambda_4d2c9b90_operator_call(void* self, void* arsError)
{
    char serrorString[0x400];
    void* a = BSFixedString_QString(reinterpret_cast<uint8_t*>(*reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 8)) + 0xC0);
    void* b = BSFixedString_QString(*reinterpret_cast<void**>(self));
    BSsprintf_char_uint64(serrorString, 0x400, str_Duplicate_variable_s_in_object_s, b, a);
    BSFixedString_operator_shl(arsError, serrorString);
}
}   // namespace ns_BSScriptCompiledScriptLoader_lambda_4d2c9b90_operator_call

// @f4 0x142724c70  bsscript/BSScriptCompiledScriptLoader.cpp:866
namespace ns_BSScriptCompiledScriptLoader_lambda_67b458e3_operator_call {
// src: the imports' mangled names
class BSFixedString
{
public:
    BSFixedString& operator=(const char* text);
    void* data;
};
int FormatTextBuffer(char* buffer, uint64_t size, const char* format, ...);

const char* BSFixedString_QString(const void* name); // the text of a name

extern const char str_Variable_s_in_object_s_cannot_have_a_non[]; // "Variable \"%s\" in object \"%s\" cannot have a non-constant initial value"

struct BSScriptCompiledScriptLoader_lambda_67b458e3_operator_call_Object
{
    uint8_t unk00[0xc0];
    uint8_t name[8]; // 0xc0
};

// Reasoned: the error for a script variable whose initial value is not constant.
struct BSScriptCompiledScriptLoader_lambda_67b458e3_operator_call_Variable
{
    void*                 name;   // 0x00
    BSScriptCompiledScriptLoader_lambda_67b458e3_operator_call_Object* object; // 0x08

    void BSScriptCompiledScriptLoader_lambda_67b458e3_operator_call(BSFixedString& message) const;
};

void BSScriptCompiledScriptLoader_lambda_67b458e3_operator_call_Variable::BSScriptCompiledScriptLoader_lambda_67b458e3_operator_call(BSFixedString& arsError) const
{
    char serrorString[0x400];
    FormatTextBuffer(serrorString, sizeof(serrorString), str_Variable_s_in_object_s_cannot_have_a_non, BSFixedString_QString(name), BSFixedString_QString(object->name));
    arsError = serrorString;
}
}   // namespace ns_BSScriptCompiledScriptLoader_lambda_67b458e3_operator_call

// @f4 0x142724d10  bsscript/BSScriptCompiledScriptLoader.cpp:904
namespace ns_BSScriptCompiledScriptLoader_lambda_71bc88c4_operator_call {
extern "C" void* BSFixedString_QString(void* self);
extern "C" void BSFixedString_operator_shl(void* self, const char* text);
extern "C" int BSsprintf_char_uint64(char* buffer, size_t size, const char* format, ...);
extern "C" const char str_Duplicate_property_s_in_object_s[];

struct Cls {
    void* unk00;
    void* unk08;
};

extern "C" void BSScriptCompiledScriptLoader_lambda_71bc88c4_operator_call(Cls* self, void* arsError)
{
    char serrorString[0x400];
    void* a = BSFixedString_QString(static_cast<uint8_t*>(self->unk08) + 0xC0);
    void* b = BSFixedString_QString(self->unk00);
    BSsprintf_char_uint64(serrorString, 0x400, str_Duplicate_property_s_in_object_s, b, a);
    BSFixedString_operator_shl(arsError, serrorString);
}
}   // namespace ns_BSScriptCompiledScriptLoader_lambda_71bc88c4_operator_call

// @f4 0x142724da0  bsscript/BSScriptCompiledScriptLoader.cpp:940
namespace ns_BSScriptCompiledScriptLoader_lambda_b541d196_operator_call {
struct Object {
    char pad00[0xc0];
    char name[8];  // C0
};
const char* BSFixedString_QString(void* name);
void BSsprintf_char_uint64(char* buffer, uint32_t size, const char* format, ...);
void BSFixedString_operator_shl(void* message, const char* text);

// Builds the "Duplicate empty state" message for the object's name.
void BSScriptCompiledScriptLoader_lambda_b541d196_operator_call(Object** object, void* arsError)
{
    char serrorString[0x400];
    BSsprintf_char_uint64(serrorString, 0x400, "Duplicate empty state in object \"%s\"", BSFixedString_QString((*object)->name));
    BSFixedString_operator_shl(arsError, serrorString);
}
}   // namespace ns_BSScriptCompiledScriptLoader_lambda_b541d196_operator_call

// @f4 0x142724e10  bsscript/BSScriptCompiledScriptLoader.cpp:962
namespace ns_BSScriptCompiledScriptLoader_lambda_53122849_operator_call {
extern char str_Duplicate_state_s_in_object_s[];
struct Owner {
    char pad00[0xc0];
    char name[8];  // C0
};
struct Context {
    void* name;            // 00
    Owner* owner;       // 08
};
const char* BSFixedString_QString(void* name);
void BSsprintf_char_uint64(char* buffer, uint32_t size, const char* format, ...);
void BSFixedString_operator_shl(void* message, const char* text);

// Builds the message (format at 0x143082a00) for the context's name and its owner's name.
void BSScriptCompiledScriptLoader_lambda_53122849_operator_call(Context* context, void* arsError)
{
    char serrorString[0x400];
    BSsprintf_char_uint64(serrorString, 0x400, str_Duplicate_state_s_in_object_s, BSFixedString_QString(context->name), BSFixedString_QString(context->owner->name));
    BSFixedString_operator_shl(arsError, serrorString);
}
}   // namespace ns_BSScriptCompiledScriptLoader_lambda_53122849_operator_call

// @f4 0x142724ea0  bsscript/BSScriptCompiledScriptLoader.cpp:986
namespace ns_BSScriptCompiledScriptLoader_lambda_17f62e19_operator_call {
class BSFixedString
{
public:
    BSFixedString& operator=(const char* string);

    const char* data;
};

int FormatTextBuffer(char* buffer, size_t size, const char* format, ...);
const char* BSFixedString_QString(void* object);

struct ScriptObject
{
    char pad00[0xC0];
    char name[8];       // 0xC0
};

void BSScriptCompiledScriptLoader_lambda_17f62e19_operator_call(ScriptObject** object, BSFixedString* arsError)
{
    char serrorString[0x400];
    FormatTextBuffer(serrorString, 0x400, "Object \"%s\" must have at least the empty state", BSFixedString_QString((*object)->name));
    *arsError = serrorString;
}
}   // namespace ns_BSScriptCompiledScriptLoader_lambda_17f62e19_operator_call

// @f4 0x142724f10  bsscript/BSScriptCompiledScriptLoader.cpp:1035
namespace ns_BSScriptCompiledScriptLoader_lambda_c7ee88db_operator_call {
extern "C" const char* BSFixedString_QString(const void* self);
extern "C" int BSsprintf_char_uint64(char* buffer, size_t size, const char* format, ...);
extern "C" void* BSFixedString_operator_shl(void* self, const char* str);

struct Struct {
    const void* unk00;
    const void* unk08;
    const void* unk10;
};

extern "C" void* BSScriptCompiledScriptLoader_lambda_c7ee88db_operator_call(Struct* self, void* arsError)
{
    const char* a = BSFixedString_QString(self->unk10);
    const char* b = BSFixedString_QString(self->unk08);
    const char* c = BSFixedString_QString(self->unk00);
    char serrorString[0x400];
    BSsprintf_char_uint64(serrorString, 0x400, "Duplicate variable \"%s\" in struct \"%s\" in object \"%s\"", c, b, a);
    return BSFixedString_operator_shl(arsError, serrorString);
}
}   // namespace ns_BSScriptCompiledScriptLoader_lambda_c7ee88db_operator_call

// @f4 0x142724fc0  bsscript/BSScriptCompiledScriptLoader.cpp:1050
namespace ns_BSScriptCompiledScriptLoader_lambda_eb086da3_operator_call {
extern char str_Variable_s_in_struct_s_in_object_s_canno[];
struct Context {
    void* a;  // 00
    void* b;  // 08
    void* c;  // 10
};
const char* BSFixedString_QString(void* name);
void BSsprintf_char_uint64(char* buffer, uint32_t size, const char* format, ...);
void BSFixedString_operator_shl(void* message, const char* text);

// Builds the message (format at 0x14307ce50) for the context's three names.
void BSScriptCompiledScriptLoader_lambda_eb086da3_operator_call(Context* context, void* arsError)
{
    char serrorString[0x400];
    BSsprintf_char_uint64(serrorString, 0x400, str_Variable_s_in_struct_s_in_object_s_canno, BSFixedString_QString(context->a), BSFixedString_QString(context->b), BSFixedString_QString(context->c));
    BSFixedString_operator_shl(arsError, serrorString);
}
}   // namespace ns_BSScriptCompiledScriptLoader_lambda_eb086da3_operator_call

// @f4 0x142725070  bsscript/BSScriptCompiledScriptLoader.cpp:1286
namespace ns_BSScriptCompiledScriptLoader_lambda_6d40ed7e_operator_call {
extern char str_Duplicate_function_s_in_state_s[];
struct Context {
    void* name;   // 00
    void* other;  // 08
};
const char* BSFixedString_QString(void* name);
void BSsprintf_char_uint64(char* buffer, uint32_t size, const char* format, ...);
void BSFixedString_operator_shl(void* message, const char* text);

// Builds the message (format at 0x143082940) for the context's two names.
void BSScriptCompiledScriptLoader_lambda_6d40ed7e_operator_call(Context* context, void* arsError)
{
    char serrorString[0x400];
    BSsprintf_char_uint64(serrorString, 0x400, str_Duplicate_function_s_in_state_s, BSFixedString_QString(context->name), BSFixedString_QString(context->other));
    BSFixedString_operator_shl(arsError, serrorString);
}
}   // namespace ns_BSScriptCompiledScriptLoader_lambda_6d40ed7e_operator_call

// @f4 0x142725100  bsscript/BSScriptCompiledScriptLoader.cpp:1297
namespace ns_BSScriptCompiledScriptLoader_lambda_495adafd_operator_call {
struct NamedHandle {
    void* name;
};

struct FixedNameString;

extern const char str_Duplicate_static_function_s[];
const char* BSFixedString_QString(void* name);
int BSsprintf_char_uint64(char* buffer, size_t bufferSize, const char* format, ...);
void BSFixedString_operator_shl(FixedNameString* out, const char* text);

// Formats the handle's name into a fixed string
// src: reasoned name
void BSScriptCompiledScriptLoader_lambda_495adafd_operator_call(NamedHandle* handle, FixedNameString* arsError)
{
    char serrorString[0x400];
    BSsprintf_char_uint64(serrorString, sizeof(serrorString), str_Duplicate_static_function_s, BSFixedString_QString(handle->name));
    BSFixedString_operator_shl(arsError, serrorString);
}
}   // namespace ns_BSScriptCompiledScriptLoader_lambda_495adafd_operator_call

// @f4 0x142725160  bsscript/BSScriptCompiledScriptLoader.cpp:1350
namespace ns_BSScriptCompiledScriptLoader_lambda_2581fa4f_operator_call {
struct NamedHandle {
    void* name;
};

struct FixedNameString;

extern const char str_Native_function_s_cannot_have_locals[];
const char* BSFixedString_QString(void* name);
int BSsprintf_char_uint64(char* buffer, size_t bufferSize, const char* format, ...);
void BSFixedString_operator_shl(FixedNameString* out, const char* text);

// Formats the handle's name into a fixed string
// src: reasoned name
void BSScriptCompiledScriptLoader_lambda_2581fa4f_operator_call(NamedHandle* handle, FixedNameString* arsError)
{
    char serrorString[0x400];
    BSsprintf_char_uint64(serrorString, sizeof(serrorString), str_Native_function_s_cannot_have_locals, BSFixedString_QString(handle->name));
    BSFixedString_operator_shl(arsError, serrorString);
}
}   // namespace ns_BSScriptCompiledScriptLoader_lambda_2581fa4f_operator_call

// @f4 0x1427251c0  bsscript/BSScriptCompiledScriptLoader.cpp:1360
namespace ns_BSScriptCompiledScriptLoader_lambda_48fabceb_operator_call {
struct NamedHandle {
    void* name;
};

struct FixedNameString;

extern const char str_Native_function_s_cannot_have_code[];
const char* BSFixedString_QString(void* name);
int BSsprintf_char_uint64(char* buffer, size_t bufferSize, const char* format, ...);
void BSFixedString_operator_shl(FixedNameString* out, const char* text);

// Formats the handle's name into a fixed string
// src: reasoned name
void BSScriptCompiledScriptLoader_lambda_48fabceb_operator_call(NamedHandle* handle, FixedNameString* arsError)
{
    char serrorString[0x400];
    BSsprintf_char_uint64(serrorString, sizeof(serrorString), str_Native_function_s_cannot_have_code, BSFixedString_QString(handle->name));
    BSFixedString_operator_shl(arsError, serrorString);
}
}   // namespace ns_BSScriptCompiledScriptLoader_lambda_48fabceb_operator_call

// @f4 0x142725230  bsscript/BSScriptCompiledScriptLoader.cpp:1435
namespace ns_BSScriptCompiledScriptLoader_lambda_eca80361_operator_call {
const char* BSFixedString_QString(const BSFixedString* str);
void BSFixedString_operator_shl(BSFixedString* str, const char* text);
int BSsprintf_char_uint64(char* buffer, size_t size, const char* format, ...);
extern BSFixedString sEmptyStateNameC_BSScriptCompiledScriptLoader;
extern const char str_Function_s_in_s_does_not_match_signature[];

// Reports a state-name conflict while loading a compiled script: names both states, or "<empty state>" for the
// empty one, and writes the formatted message into the error string.
struct StateConflictReporter {
    const BSFixedString* thisState;
    const BSFixedString* otherState;
    const BSFixedString* name;

    void operator()(BSFixedString& arsError) const;
};

// src: PC_PDB_2019 0x142725230
void StateConflictReporter::operator()(BSFixedString& arsError) const
{
    char sthisStateName[0x400];
    char sotherStateName[0x400];
    char serrorString[0x400];
    if (thisState->pData == sEmptyStateNameC_BSScriptCompiledScriptLoader.pData) {
        strcpy_s(sthisStateName, 0x400, "<empty state>");
    } else {
        BSsprintf_char_uint64(sthisStateName, 0x400, "state \"%s\"", BSFixedString_QString(thisState));
    }
    if (otherState->pData == sEmptyStateNameC_BSScriptCompiledScriptLoader.pData) {
        strcpy_s(sotherStateName, 0x400, "<empty state>");
    } else {
        BSsprintf_char_uint64(sotherStateName, 0x400, "state \"%s\"", BSFixedString_QString(otherState));
    }
    BSsprintf_char_uint64(serrorString, 0x400, str_Function_s_in_s_does_not_match_signature, BSFixedString_QString(name), sthisStateName, sotherStateName);
    BSFixedString_operator_shl(&arsError, serrorString);
}
}   // namespace ns_BSScriptCompiledScriptLoader_lambda_eca80361_operator_call

// @f4 0x142725480  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_BSScriptCompiledScriptLoader {
bool BSTScatterTableKernel_GetAt_BSScriptCompiledScriptLoader(HashMapCtl* map, BucketNode** apTable, unsigned int auiHashValue,
                   const unsigned long long* aKey, unsigned long long* aValue)
{
    BucketNode* hit = NULL;
    if (apTable != NULL) {
        unsigned int m = map->bucketCount - 1;
        unsigned long long idx = (unsigned long long)(m & auiHashValue);
        BucketNode* nd = (BucketNode*)((unsigned char*)apTable + idx * 3ULL * 8ULL);
        if (nd != NULL && nd->next != NULL) {
            unsigned long long key = *aKey;
            do {
                if (nd->key == key) {
                    hit = nd;
                    break;
                }
                nd = nd->next;
            } while (nd != NULL && nd != map->end);
        }
    }
    bool found = (hit != NULL);
    if (found) {
        *aValue = hit->value;
    }
    return found;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSScriptCompiledScriptLoader

// @f4 0x1427254f0  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSFixedString_BSScript_BSScriptCompiledScriptLoader {
bool BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSFixedString_BSScript_BSScriptCompiledScriptLoader(HashMapCtl* map, BucketNode** apTable, unsigned int auiHashValue,
                   const unsigned long long* aKey, unsigned long long* aValue)
{
    BucketNode* hit = NULL;
    if (apTable != NULL) {
        unsigned int m = map->bucketCount - 1;
        unsigned long long idx = (unsigned long long)(m & auiHashValue);
        BucketNode* nd = (BucketNode*)((unsigned char*)apTable + idx * 3ULL * 8ULL);
        if (nd != NULL && nd->next != NULL) {
            unsigned long long key = *aKey;
            do {
                if (nd->key == key) {
                    hit = nd;
                    break;
                }
                nd = nd->next;
            } while (nd != NULL && nd != map->end);
        }
    }
    bool found = (hit != NULL);
    if (found) {
        *aValue = hit->value;
    }
    return found;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSFixedString_BSScript_BSScriptCompiledScriptLoader

// @f4 0x142725560  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_BSTScrapHashMap_UnlinkedTypes_Function_NoOpPreviousValueFunctor {

struct HashTableHeader
{
    unsigned int pad00;         // 00
    unsigned int capacity;      // 04
    unsigned long long pad08;   // 08
    HashEntry* sentinel;        // 10
};

bool BSTScatterTableKernel_GetAt_BSTScrapHashMap_UnlinkedTypes_Function_NoOpPreviousValueFunctor(HashTableHeader* table, HashEntry* apTable, unsigned int auiHashValue, const unsigned long long* aKey)
{
    HashEntry* found = 0;
    if (apTable) {
        HashEntry* entry = &apTable[auiHashValue & (table->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *aKey) {
                    found = entry;
                    break;
                }
                entry = entry->next;
                if (!entry) {
                    break;
                }
            } while (entry != table->sentinel);
        }
    }
    return found ? true : false;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScrapHashMap_UnlinkedTypes_Function_NoOpPreviousValueFunctor

// @f4 0x1427255d0  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_UnlinkedTypes_Function_NoOpPreviousValueFunctor {

struct HashTableHeader
{
    unsigned int pad00;         // 00
    unsigned int capacity;      // 04
    unsigned long long pad08;   // 08
    HashEntry* sentinel;        // 10
};

bool BSTScatterTableKernel_GetAt_UnlinkedTypes_Function_NoOpPreviousValueFunctor(HashTableHeader* table, HashEntry* apTable, unsigned int auiHashValue, const unsigned long long* aKey)
{
    HashEntry* found = 0;
    if (apTable) {
        HashEntry* entry = &apTable[auiHashValue & (table->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *aKey) {
                    found = entry;
                    break;
                }
                entry = entry->next;
                if (!entry) {
                    break;
                }
            } while (entry != table->sentinel);
        }
    }
    return found ? true : false;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_UnlinkedTypes_Function_NoOpPreviousValueFunctor

// @f4 0x142725640  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_BSScript_UnlinkedTypes_ObjStruct_BSTScatterTableScrapAllocator {
struct Entry {
    void* name;
    uint64_t value;
    void* object;
};

struct Table {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    void* allocator;
    Entry* entries;
};

typedef void (*Callback)(Entry* entry, uint64_t* value);

extern void ScrapHeap_Deallocate(void* allocator, void* memory);
extern void BSFixedString_dtor(Entry* entry);

// Runs a callback on each live entry, releases it and optionally frees the entry storage.
void BSTScatterTableBase_KillTable_BSScript_UnlinkedTypes_ObjStruct_BSTScatterTableScrapAllocator(Table* table, Callback aFunctor, bool abFreeMemory)
{
    Entry* entry = table->entries;
    if (entry) {
        uint32_t remaining = table->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->object) {
                    aFunctor(entry, &entry->value);
                    entry->object = 0;
                    BSFixedString_dtor(entry);
                }
                ++entry;
            } while (remaining != 0);
        }
        if (abFreeMemory) {
            ScrapHeap_Deallocate(table->allocator, table->entries);
            table->count = 0;
            table->entries = 0;
        }
    } else {
        table->count = 0;
    }
    table->field_08 = table->count;
    table->field_0c = table->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_BSScript_UnlinkedTypes_ObjStruct_BSTScatterTableScrapAllocator

// @f4 0x1427256e0  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_BSScript_UnlinkedTypes_Property_BSTScatterTableScrapAllocator {
struct Entry {
    void* name;
    uint64_t value;
    void* object;
};

struct Table {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    void* allocator;
    Entry* entries;
};

typedef void (*Callback)(Entry* entry, uint64_t* value);

extern void ScrapHeap_Deallocate(void* allocator, void* memory);
extern void BSFixedString_dtor(Entry* entry);

// Runs a callback on each live entry, releases it and optionally frees the entry storage.
void BSTScatterTableBase_KillTable_BSScript_UnlinkedTypes_Property_BSTScatterTableScrapAllocator(Table* table, Callback aFunctor, bool abFreeMemory)
{
    Entry* entry = table->entries;
    if (entry) {
        uint32_t remaining = table->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->object) {
                    aFunctor(entry, &entry->value);
                    entry->object = 0;
                    BSFixedString_dtor(entry);
                }
                ++entry;
            } while (remaining != 0);
        }
        if (abFreeMemory) {
            ScrapHeap_Deallocate(table->allocator, table->entries);
            table->count = 0;
            table->entries = 0;
        }
    } else {
        table->count = 0;
    }
    table->field_08 = table->count;
    table->field_0c = table->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_BSScript_UnlinkedTypes_Property_BSTScatterTableScrapAllocator

// @f4 0x142725780  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_BSTScrapHashMap_Function {
struct Entry {
    void* name;
    uint64_t value;
    void* object;
};

struct Table {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    void* allocator;
    Entry* entries;
};

typedef void (*Callback)(Entry* entry, uint64_t* value);

extern void ScrapHeap_Deallocate(void* allocator, void* memory);
extern void BSFixedString_dtor(Entry* entry);

// Runs a callback on each live entry, releases it and optionally frees the entry storage.
void BSTScatterTableBase_KillTable_BSTScrapHashMap_Function(Table* table, Callback aFunctor, bool abFreeMemory)
{
    Entry* entry = table->entries;
    if (entry) {
        uint32_t remaining = table->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->object) {
                    aFunctor(entry, &entry->value);
                    entry->object = 0;
                    BSFixedString_dtor(entry);
                }
                ++entry;
            } while (remaining != 0);
        }
        if (abFreeMemory) {
            ScrapHeap_Deallocate(table->allocator, table->entries);
            table->count = 0;
            table->entries = 0;
        }
    } else {
        table->count = 0;
    }
    table->field_08 = table->count;
    table->field_0c = table->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_BSTScrapHashMap_Function

// @f4 0x142725820  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_BSScript_UnlinkedTypes_Function_BSTScatterTableScrapAllocator {
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,
//     BSScript::UnlinkedTypes::Function *,BSTScatterTableDefaultKVStorage,
//     BSTScatterTableDefaultHashPolicy<BSFixedString>,
//     BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString,
//     BSScript::UnlinkedTypes::Function *,BSTScatterTableDefaultKVStorage> >,8> >::KillTable
// src: PDB 1.10.155

namespace BSScript { namespace UnlinkedTypes { struct Function; } }


// BSTScatterTableEntry<BSFixedString, BSScript::UnlinkedTypes::Function *,
//     BSTScatterTableDefaultKVStorage> // src: PDB 1.10.155
struct KillTableEntry
{
    BSFixedString Key;                 // +0
    BSScript::UnlinkedTypes::Function *Value; // +8
    KillTableEntry *pNext;                    // +0x10
};

// The scatter table base for this instantiation. // src: PDB 1.10.155
struct KillTableScatterTable
{
    char pad_0;                   // +0
    unsigned int uiSize;          // +4
    unsigned int uiFree;          // +8
    unsigned int uiLastFree;      // +0xC
    KillTableEntry *pTerminator;  // +0x10
    void *pThreadScrapHeap;       // +0x18
    KillTableEntry *pTable;       // +0x20
};

typedef void (__fastcall *KillTableFunctor)(const BSFixedString *key,
                                            BSScript::UnlinkedTypes::Function *const *value);

void __fastcall BSFixedString_dtor(BSFixedString *str);  // BSFixedString::~BSFixedString // src: PDB 1.10.155
void __fastcall ScrapHeap_Deallocate(void *pHeap, void *pMemory);  // ScrapHeap::Deallocate // src: PDB 1.10.155

void __fastcall BSTScatterTableBase_KillTable_BSScript_UnlinkedTypes_Function_BSTScatterTableScrapAllocator(KillTableScatterTable *table, KillTableFunctor aFunctor, bool abFreeMemory)
{
    KillTableEntry *pTable = table->pTable;
    if (pTable != nullptr)
    {
        unsigned int i = table->uiSize;
        for (; i != 0; ++pTable)
        {
            --i;
            if (pTable->pNext != nullptr)
            {
                aFunctor(&pTable->Key, &pTable->Value);
                pTable->pNext = nullptr;
                BSFixedString_dtor(&pTable->Key);
            }
        }
        if (abFreeMemory)
        {
            ScrapHeap_Deallocate(table->pThreadScrapHeap, table->pTable);
            table->uiSize = 0;
            table->pTable = nullptr;
        }
    }
    else
    {
        table->uiSize = 0;
    }
    unsigned int uiSize = table->uiSize;
    table->uiFree = uiSize;
    table->uiLastFree = uiSize;
}
}   // namespace ns_BSTScatterTableBase_KillTable_BSScript_UnlinkedTypes_Function_BSTScatterTableScrapAllocator

// @f4 0x1427258c0  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_ObjVariable {
// src: symbol map (destructor symbol)
struct BSFixedString
{
    ~BSFixedString();
    const char* data;   // 0x00
};

// One chained hash-map slot with two string handles.  src: reasoned name
struct MapEntry
{
    BSFixedString key;              // 0x00
    BSFixedString value;            // 0x08
    uint64_t unk10;
    MapEntry* next;       // 0x18
};

// src: reasoned name
struct HashMap
{
    uint32_t unk00;                 // 0x00
    uint32_t count;                 // 0x04
    uint32_t unk08;                 // 0x08
    uint32_t unk0c;                 // 0x0c
    uint32_t unk10;                 // 0x10
    uint32_t unk14;                 // 0x14
    void* allocator;                // 0x18
    MapEntry* buckets;    // 0x20
};

typedef void (*EntryCallback)(MapEntry* entry, BSFixedString* value);

void ScrapHeap_Deallocate(void* allocator, void* memory);

void BSTScatterTableBase_KillTable_ObjVariable(HashMap* map, EntryCallback aFunctor, bool abFreeMemory)
{
    MapEntry* entry = map->buckets;
    if (entry != 0) {
        uint32_t remaining = map->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->next != 0) {
                    aFunctor(entry, &entry->value);
                    entry->next = 0;
                    entry->value.~BSFixedString();
                    entry->key.~BSFixedString();
                }
                ++entry;
            } while (remaining != 0);
        }
        if (abFreeMemory) {
            ScrapHeap_Deallocate(map->allocator, map->buckets);
            map->count = 0;
            map->buckets = 0;
        }
    } else {
        map->count = 0;
    }
    map->unk08 = map->count;
    map->unk0c = map->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_ObjVariable

// @f4 0x142725980  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_ByteCode {
extern "C" void BSFixedString_dtor(void* self);
extern "C" void ScrapHeap_Deallocate(void* a, void* b);

struct Cls {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint8_t unk10[8];
    void* unk18;
    void* unk20;
};

struct Elem {
    uint8_t unk00[8];
    uint32_t unk08;
    uint8_t unk0c[0xc];
    void* unk18;
};

extern "C" void BSTScatterTableBase_KillTable_ByteCode(Cls* self, void (*aFunctor)(void*, void*), uint8_t abFreeMemory)
{
    Elem* elem = static_cast<Elem*>(self->unk20);
    if (elem != nullptr) {
        uint32_t count = self->unk04;
        if (count != 0) {
            do {
                --count;
                if (elem->unk18 != nullptr) {
                    aFunctor(elem, &elem->unk08);
                    elem->unk18 = nullptr;
                    std::atomic_signal_fence(std::memory_order_seq_cst);
                    uint32_t v = elem->unk08;
                    uint32_t d = v - 1;
                    if (d <= 1 || v == 8) {
                        BSFixedString_dtor(&elem->unk0c);
                    }
                    BSFixedString_dtor(elem);
                }
                elem = reinterpret_cast<Elem*>(reinterpret_cast<uint8_t*>(elem) + 0x20);
            } while (count != 0);
        }
        if (abFreeMemory != 0) {
            ScrapHeap_Deallocate(self->unk18, self->unk20);
            self->unk04 = 0;
            self->unk20 = nullptr;
        }
    } else {
        self->unk04 = 0;
    }
    uint32_t n = self->unk04;
    self->unk08 = n;
    self->unk0c = n;
}
}   // namespace ns_BSTScatterTableBase_KillTable_ByteCode

// @f4 0x142725a50  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_BSScript_UnlinkedTypes_Function_BSContainer {
extern "C" void BSScript_UnlinkedTypes_Function_dtor(void* self);
extern "C" void ScrapHeap_Deallocate(void* a, void* b);
extern "C" void BSFixedString_dtor(void* self);

struct Cls {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint8_t unk10[8];
    void* unk18;
    void* unk20;
};

struct Elem {
    uint8_t unk00[8];
    void* unk08;
    void* unk10;
};

extern "C" void BSTScatterTableBase_KillTable_BSScript_UnlinkedTypes_Function_BSContainer(Cls* self, void* aFunctor, uint8_t abFreeMemory)
{
    Elem* rbx = static_cast<Elem*>(self->unk20);
    uint32_t r14d = 0;
    uint8_t r15b = abFreeMemory;
    if (rbx != nullptr) {
        uint32_t edi = self->unk04;
        if (edi != 0) {
            do {
                --edi;
                if (rbx->unk10 != nullptr) {
                    void* rbp = rbx->unk08;
                    if (rbp != nullptr) {
                        BSScript_UnlinkedTypes_Function_dtor(rbp);
                        ScrapHeap_Deallocate(*reinterpret_cast<void**>(static_cast<uint8_t*>(rbp) - 8), static_cast<uint8_t*>(rbp) - 8);
                    }
                    rbx->unk10 = nullptr;
                    BSFixedString_dtor(rbx);
                }
                rbx = reinterpret_cast<Elem*>(reinterpret_cast<uint8_t*>(rbx) + 0x18);
            } while (edi != 0);
        }
        if (r15b != 0) {
            ScrapHeap_Deallocate(self->unk18, self->unk20);
            self->unk04 = r14d;
            self->unk20 = nullptr;
        }
    } else {
        self->unk04 = r14d;
    }
    uint32_t eax = self->unk04;
    self->unk08 = eax;
    self->unk0c = eax;
}
}   // namespace ns_BSTScatterTableBase_KillTable_BSScript_UnlinkedTypes_Function_BSContainer

// @f4 0x142725b00  bsscript/BSScriptErrorLogger.h:249
namespace ns_BSScript_ErrorLogger_PostError_char_28 {
extern "C" {
extern uint8_t BSScript_Internal_CachedErrorMessageImpl_char_vftable[];
void BSScript_ICachedErrorMessage_ctor(void* ptr);
void BSFixedString_ctor(void* ptr);
void BSScript_ErrorLogger_PostCachedError_char(void* self, void* tmp, void* arg2, uint32_t arg3);
void BSFixedString_dtor(void* ptr);
void BSScript_ICachedErrorMessage_dtor(void* ptr);
}

void BSScript_ErrorLogger_PostError_char_28(void* self, void* aFunctorOrString, void* apFilename, uint32_t aSeverity) {
    void* tmp[4];
    BSScript_ICachedErrorMessage_ctor(tmp);
    tmp[1] = aFunctorOrString;
    tmp[0] = BSScript_Internal_CachedErrorMessageImpl_char_vftable;
    BSFixedString_ctor(tmp + 2);
    BSScript_ErrorLogger_PostCachedError_char(self, tmp, apFilename, aSeverity);
    BSFixedString_dtor(tmp + 2);
    BSScript_ICachedErrorMessage_dtor(tmp);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_char_28

// @f4 0x142725b90  bsscript/BSScriptErrorLogger.h:249
namespace ns_BSScript_ErrorLogger_PostError_char_34 {
extern "C" {
extern uint8_t BSScript_Internal_CachedErrorMessageImpl_char_vftable[];
void BSScript_ICachedErrorMessage_ctor(void* ptr);
void BSFixedString_ctor(void* ptr);
void BSScript_ErrorLogger_PostCachedError_char(void* self, void* tmp, void* arg2, uint32_t arg3);
void BSFixedString_dtor(void* ptr);
void BSScript_ICachedErrorMessage_dtor(void* ptr);
}

void BSScript_ErrorLogger_PostError_char_34(void* self, void* aFunctorOrString, void* apFilename, uint32_t aSeverity) {
    void* tmp[4];
    BSScript_ICachedErrorMessage_ctor(tmp);
    tmp[1] = aFunctorOrString;
    tmp[0] = BSScript_Internal_CachedErrorMessageImpl_char_vftable;
    BSFixedString_ctor(tmp + 2);
    BSScript_ErrorLogger_PostCachedError_char(self, tmp, apFilename, aSeverity);
    BSFixedString_dtor(tmp + 2);
    BSScript_ICachedErrorMessage_dtor(tmp);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_char_34

// @f4 0x142725c20  bsscript/BSScriptErrorLogger.h:249
namespace ns_BSScript_ErrorLogger_PostError_char_35 {
extern "C" {
extern uint8_t BSScript_Internal_CachedErrorMessageImpl_char_vftable[];
void BSScript_ICachedErrorMessage_ctor(void* ptr);
void BSFixedString_ctor(void* ptr);
void BSScript_ErrorLogger_PostCachedError_char(void* self, void* tmp, void* arg2, uint32_t arg3);
void BSFixedString_dtor(void* ptr);
void BSScript_ICachedErrorMessage_dtor(void* ptr);
}

void BSScript_ErrorLogger_PostError_char_35(void* self, void* aFunctorOrString, void* apFilename, uint32_t aSeverity) {
    void* tmp[4];
    BSScript_ICachedErrorMessage_ctor(tmp);
    tmp[1] = aFunctorOrString;
    tmp[0] = BSScript_Internal_CachedErrorMessageImpl_char_vftable;
    BSFixedString_ctor(tmp + 2);
    BSScript_ErrorLogger_PostCachedError_char(self, tmp, apFilename, aSeverity);
    BSFixedString_dtor(tmp + 2);
    BSScript_ICachedErrorMessage_dtor(tmp);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_char_35

// @f4 0x142725cb0  bsscript/BSScriptErrorLogger.h:249
namespace ns_BSScript_ErrorLogger_PostError_char_37_BSScriptCompiledScriptLoader {
extern "C" {
extern uint8_t BSScript_Internal_CachedErrorMessageImpl_char_vftable[];
void BSScript_ICachedErrorMessage_ctor(void* ptr);
void BSFixedString_ctor(void* ptr);
void BSScript_ErrorLogger_PostCachedError_char(void* self, void* tmp, void* arg2, uint32_t arg3);
void BSFixedString_dtor(void* ptr);
void BSScript_ICachedErrorMessage_dtor(void* ptr);
}

void BSScript_ErrorLogger_PostError_char_37_BSScriptCompiledScriptLoader(void* self, void* aFunctorOrString, void* apFilename, uint32_t aSeverity) {
    void* tmp[4];
    BSScript_ICachedErrorMessage_ctor(tmp);
    tmp[1] = aFunctorOrString;
    tmp[0] = BSScript_Internal_CachedErrorMessageImpl_char_vftable;
    BSFixedString_ctor(tmp + 2);
    BSScript_ErrorLogger_PostCachedError_char(self, tmp, apFilename, aSeverity);
    BSFixedString_dtor(tmp + 2);
    BSScript_ICachedErrorMessage_dtor(tmp);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_char_37_BSScriptCompiledScriptLoader

// @f4 0x142725d40  bsscript/BSScriptErrorLogger.h:249
namespace ns_BSScript_ErrorLogger_PostError_char_38 {
extern "C" {
extern uint8_t BSScript_Internal_CachedErrorMessageImpl_char_vftable[];
void BSScript_ICachedErrorMessage_ctor(void* ptr);
void BSFixedString_ctor(void* ptr);
void BSScript_ErrorLogger_PostCachedError_char(void* self, void* tmp, void* arg2, uint32_t arg3);
void BSFixedString_dtor(void* ptr);
void BSScript_ICachedErrorMessage_dtor(void* ptr);
}

void BSScript_ErrorLogger_PostError_char_38(void* self, void* aFunctorOrString, void* apFilename, uint32_t aSeverity) {
    void* tmp[4];
    BSScript_ICachedErrorMessage_ctor(tmp);
    tmp[1] = aFunctorOrString;
    tmp[0] = BSScript_Internal_CachedErrorMessageImpl_char_vftable;
    BSFixedString_ctor(tmp + 2);
    BSScript_ErrorLogger_PostCachedError_char(self, tmp, apFilename, aSeverity);
    BSFixedString_dtor(tmp + 2);
    BSScript_ICachedErrorMessage_dtor(tmp);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_char_38

// @f4 0x142725dd0  bsscript/BSScriptErrorLogger.h:249
namespace ns_BSScript_ErrorLogger_PostError_char_39 {
extern "C" {
extern uint8_t BSScript_Internal_CachedErrorMessageImpl_char_vftable[];
void BSScript_ICachedErrorMessage_ctor(void* ptr);
void BSFixedString_ctor(void* ptr);
void BSScript_ErrorLogger_PostCachedError_char(void* self, void* tmp, void* arg2, uint32_t arg3);
void BSFixedString_dtor(void* ptr);
void BSScript_ICachedErrorMessage_dtor(void* ptr);
}

void BSScript_ErrorLogger_PostError_char_39(void* self, void* aFunctorOrString, void* apFilename, uint32_t aSeverity) {
    void* tmp[4];
    BSScript_ICachedErrorMessage_ctor(tmp);
    tmp[1] = aFunctorOrString;
    tmp[0] = BSScript_Internal_CachedErrorMessageImpl_char_vftable;
    BSFixedString_ctor(tmp + 2);
    BSScript_ErrorLogger_PostCachedError_char(self, tmp, apFilename, aSeverity);
    BSFixedString_dtor(tmp + 2);
    BSScript_ICachedErrorMessage_dtor(tmp);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_char_39

// @f4 0x142725e60  bsscript/BSScriptErrorLogger.h:249
namespace ns_BSScript_ErrorLogger_PostError_char_40 {
extern "C" {
extern uint8_t BSScript_Internal_CachedErrorMessageImpl_char_vftable[];
void BSScript_ICachedErrorMessage_ctor(void* ptr);
void BSFixedString_ctor(void* ptr);
void BSScript_ErrorLogger_PostCachedError_char(void* self, void* tmp, void* arg2, uint32_t arg3);
void BSFixedString_dtor(void* ptr);
void BSScript_ICachedErrorMessage_dtor(void* ptr);
}

void BSScript_ErrorLogger_PostError_char_40(void* self, void* aFunctorOrString, void* apFilename, uint32_t aSeverity) {
    void* tmp[4];
    BSScript_ICachedErrorMessage_ctor(tmp);
    tmp[1] = aFunctorOrString;
    tmp[0] = BSScript_Internal_CachedErrorMessageImpl_char_vftable;
    BSFixedString_ctor(tmp + 2);
    BSScript_ErrorLogger_PostCachedError_char(self, tmp, apFilename, aSeverity);
    BSFixedString_dtor(tmp + 2);
    BSScript_ICachedErrorMessage_dtor(tmp);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_char_40

// @f4 0x142725ef0  bsscript/BSScriptErrorLogger.h:249
namespace ns_BSScript_ErrorLogger_PostError_char_41_BSScriptCompiledScriptLoader {
// BSFixedString-style cached message text.
struct CachedString {
    const char* data;
};

// Stack-built BSScript::Internal::CachedErrorMessageImpl<const char*>: vtable, captured text, cached message.
// src: RTTI
struct CachedErrorMessage {
    const void* const* vtable;
    const char* capture;
    CachedString message;
};

void BSScript_ICachedErrorMessage_ctor(CachedErrorMessage* message);
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessage* message);
void BSFixedString_ctor(CachedString* text);
void BSFixedString_dtor(CachedString* text);

extern const void* BSScript_Internal_CachedErrorMessageImpl_char_vftable[];

struct ErrorLogger {
    void BSScript_ErrorLogger_PostCachedError_char(CachedErrorMessage* message, const void* context, int severity);
    void PostError(const char* text, const void* context, int severity);
};

// Wraps a plain C string in a cached error message, logs it and destroys the message again.
void ErrorLogger::PostError(const char* aFunctorOrString, const void* apFilename, int aSeverity)
{
    CachedErrorMessage message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = BSScript_Internal_CachedErrorMessageImpl_char_vftable;
    message.capture = aFunctorOrString;
    BSFixedString_ctor(&message.message);
    BSScript_ErrorLogger_PostCachedError_char(&message, apFilename, aSeverity);
    BSFixedString_dtor(&message.message);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_char_41_BSScriptCompiledScriptLoader

// @f4 0x142725f80  bsscript/BSScriptErrorLogger.h:249
namespace ns_BSScript_ErrorLogger_PostError_char_42 {
extern "C" {
extern uint8_t BSScript_Internal_CachedErrorMessageImpl_char_vftable[];
void BSScript_ICachedErrorMessage_ctor(void* ptr);
void BSFixedString_ctor(void* ptr);
void BSScript_ErrorLogger_PostCachedError_char(void* self, void* tmp, void* arg2, uint32_t arg3);
void BSFixedString_dtor(void* ptr);
void BSScript_ICachedErrorMessage_dtor(void* ptr);
}

void BSScript_ErrorLogger_PostError_char_42(void* self, void* aFunctorOrString, void* apFilename, uint32_t aSeverity) {
    void* tmp[4];
    BSScript_ICachedErrorMessage_ctor(tmp);
    tmp[1] = aFunctorOrString;
    tmp[0] = BSScript_Internal_CachedErrorMessageImpl_char_vftable;
    BSFixedString_ctor(tmp + 2);
    BSScript_ErrorLogger_PostCachedError_char(self, tmp, apFilename, aSeverity);
    BSFixedString_dtor(tmp + 2);
    BSScript_ICachedErrorMessage_dtor(tmp);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_char_42

// @f4 0x142726010  bsscript/BSScriptErrorLogger.h:249
namespace ns_BSScript_ErrorLogger_PostError_char_43 {
extern "C" {
extern uint8_t BSScript_Internal_CachedErrorMessageImpl_char_vftable[];
void BSScript_ICachedErrorMessage_ctor(void* ptr);
void BSFixedString_ctor(void* ptr);
void BSScript_ErrorLogger_PostCachedError_char(void* self, void* tmp, void* arg2, uint32_t arg3);
void BSFixedString_dtor(void* ptr);
void BSScript_ICachedErrorMessage_dtor(void* ptr);
}

void BSScript_ErrorLogger_PostError_char_43(void* self, void* aFunctorOrString, void* apFilename, uint32_t aSeverity) {
    void* tmp[4];
    BSScript_ICachedErrorMessage_ctor(tmp);
    tmp[1] = aFunctorOrString;
    tmp[0] = BSScript_Internal_CachedErrorMessageImpl_char_vftable;
    BSFixedString_ctor(tmp + 2);
    BSScript_ErrorLogger_PostCachedError_char(self, tmp, apFilename, aSeverity);
    BSFixedString_dtor(tmp + 2);
    BSScript_ICachedErrorMessage_dtor(tmp);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_char_43

// @f4 0x1427260a0  bsscript/BSScriptErrorLogger.h:249
namespace ns_BSScript_ErrorLogger_PostError_char_44_BSScriptCompiledScriptLoader {
extern "C" {
extern uint8_t BSScript_Internal_CachedErrorMessageImpl_char_vftable[];
void BSScript_ICachedErrorMessage_ctor(void* ptr);
void BSFixedString_ctor(void* ptr);
void BSScript_ErrorLogger_PostCachedError_char(void* self, void* tmp, void* arg2, uint32_t arg3);
void BSFixedString_dtor(void* ptr);
void BSScript_ICachedErrorMessage_dtor(void* ptr);
}

void BSScript_ErrorLogger_PostError_char_44_BSScriptCompiledScriptLoader(void* self, void* aFunctorOrString, void* apFilename, uint32_t aSeverity) {
    void* tmp[4];
    BSScript_ICachedErrorMessage_ctor(tmp);
    tmp[1] = aFunctorOrString;
    tmp[0] = BSScript_Internal_CachedErrorMessageImpl_char_vftable;
    BSFixedString_ctor(tmp + 2);
    BSScript_ErrorLogger_PostCachedError_char(self, tmp, apFilename, aSeverity);
    BSFixedString_dtor(tmp + 2);
    BSScript_ICachedErrorMessage_dtor(tmp);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_char_44_BSScriptCompiledScriptLoader

// @f4 0x142726130  bsscript/BSScriptErrorLogger.h:249
namespace ns_BSScript_ErrorLogger_PostError_char_45_BSScriptCompiledScriptLoader {
extern "C" {
extern uint8_t BSScript_Internal_CachedErrorMessageImpl_char_vftable[];
void BSScript_ICachedErrorMessage_ctor(void* ptr);
void BSFixedString_ctor(void* ptr);
void BSScript_ErrorLogger_PostCachedError_char(void* self, void* tmp, void* arg2, uint32_t arg3);
void BSFixedString_dtor(void* ptr);
void BSScript_ICachedErrorMessage_dtor(void* ptr);
}

void BSScript_ErrorLogger_PostError_char_45_BSScriptCompiledScriptLoader(void* self, void* aFunctorOrString, void* apFilename, uint32_t aSeverity) {
    void* tmp[4];
    BSScript_ICachedErrorMessage_ctor(tmp);
    tmp[1] = aFunctorOrString;
    tmp[0] = BSScript_Internal_CachedErrorMessageImpl_char_vftable;
    BSFixedString_ctor(tmp + 2);
    BSScript_ErrorLogger_PostCachedError_char(self, tmp, apFilename, aSeverity);
    BSFixedString_dtor(tmp + 2);
    BSScript_ICachedErrorMessage_dtor(tmp);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_char_45_BSScriptCompiledScriptLoader

// @f4 0x1427261c0  bsscript/BSScriptErrorLogger.h:249
namespace ns_BSScript_ErrorLogger_PostError_char_46 {
extern "C" {
extern uint8_t BSScript_Internal_CachedErrorMessageImpl_char_vftable[];
void BSScript_ICachedErrorMessage_ctor(void* ptr);
void BSFixedString_ctor(void* ptr);
void BSScript_ErrorLogger_PostCachedError_char(void* self, void* tmp, void* arg2, uint32_t arg3);
void BSFixedString_dtor(void* ptr);
void BSScript_ICachedErrorMessage_dtor(void* ptr);
}

void BSScript_ErrorLogger_PostError_char_46(void* self, void* aFunctorOrString, void* apFilename, uint32_t aSeverity) {
    void* tmp[4];
    BSScript_ICachedErrorMessage_ctor(tmp);
    tmp[1] = aFunctorOrString;
    tmp[0] = BSScript_Internal_CachedErrorMessageImpl_char_vftable;
    BSFixedString_ctor(tmp + 2);
    BSScript_ErrorLogger_PostCachedError_char(self, tmp, apFilename, aSeverity);
    BSFixedString_dtor(tmp + 2);
    BSScript_ICachedErrorMessage_dtor(tmp);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_char_46

// @f4 0x142726250  bsscript/BSScriptErrorLogger.h:249
namespace ns_BSScript_ErrorLogger_PostError_char_47 {
extern "C" {
extern uint8_t BSScript_Internal_CachedErrorMessageImpl_char_vftable[];
void BSScript_ICachedErrorMessage_ctor(void* ptr);
void BSFixedString_ctor(void* ptr);
void BSScript_ErrorLogger_PostCachedError_char(void* self, void* tmp, void* arg2, uint32_t arg3);
void BSFixedString_dtor(void* ptr);
void BSScript_ICachedErrorMessage_dtor(void* ptr);
}

void BSScript_ErrorLogger_PostError_char_47(void* self, void* aFunctorOrString, void* apFilename, uint32_t aSeverity) {
    void* tmp[4];
    BSScript_ICachedErrorMessage_ctor(tmp);
    tmp[1] = aFunctorOrString;
    tmp[0] = BSScript_Internal_CachedErrorMessageImpl_char_vftable;
    BSFixedString_ctor(tmp + 2);
    BSScript_ErrorLogger_PostCachedError_char(self, tmp, apFilename, aSeverity);
    BSFixedString_dtor(tmp + 2);
    BSScript_ICachedErrorMessage_dtor(tmp);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_char_47

// @f4 0x1427262e0  bsscript/BSScriptErrorLogger.h:249
namespace ns_BSScript_ErrorLogger_PostError_char_48 {
extern "C" {
extern uint8_t BSScript_Internal_CachedErrorMessageImpl_char_vftable[];
void BSScript_ICachedErrorMessage_ctor(void* ptr);
void BSFixedString_ctor(void* ptr);
void BSScript_ErrorLogger_PostCachedError_char(void* self, void* tmp, void* arg2, uint32_t arg3);
void BSFixedString_dtor(void* ptr);
void BSScript_ICachedErrorMessage_dtor(void* ptr);
}

void BSScript_ErrorLogger_PostError_char_48(void* self, void* aFunctorOrString, void* apFilename, uint32_t aSeverity) {
    void* tmp[4];
    BSScript_ICachedErrorMessage_ctor(tmp);
    tmp[1] = aFunctorOrString;
    tmp[0] = BSScript_Internal_CachedErrorMessageImpl_char_vftable;
    BSFixedString_ctor(tmp + 2);
    BSScript_ErrorLogger_PostCachedError_char(self, tmp, apFilename, aSeverity);
    BSFixedString_dtor(tmp + 2);
    BSScript_ICachedErrorMessage_dtor(tmp);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_char_48

// @f4 0x142726370  bsscript/BSScriptErrorLogger.h:249
namespace ns_BSScript_ErrorLogger_PostError_char_49 {
extern "C" {
extern uint8_t BSScript_Internal_CachedErrorMessageImpl_char_vftable[];
void BSScript_ICachedErrorMessage_ctor(void* ptr);
void BSFixedString_ctor(void* ptr);
void BSScript_ErrorLogger_PostCachedError_char(void* self, void* tmp, void* arg2, uint32_t arg3);
void BSFixedString_dtor(void* ptr);
void BSScript_ICachedErrorMessage_dtor(void* ptr);
}

void BSScript_ErrorLogger_PostError_char_49(void* self, void* aFunctorOrString, void* apFilename, uint32_t aSeverity) {
    void* tmp[4];
    BSScript_ICachedErrorMessage_ctor(tmp);
    tmp[1] = aFunctorOrString;
    tmp[0] = BSScript_Internal_CachedErrorMessageImpl_char_vftable;
    BSFixedString_ctor(tmp + 2);
    BSScript_ErrorLogger_PostCachedError_char(self, tmp, apFilename, aSeverity);
    BSFixedString_dtor(tmp + 2);
    BSScript_ICachedErrorMessage_dtor(tmp);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_char_49

// @f4 0x142726400  bsscript/BSScriptErrorLogger.h:249
namespace ns_BSScript_ErrorLogger_PostError_char_51 {
extern "C" {
extern uint8_t BSScript_Internal_CachedErrorMessageImpl_char_vftable[];
void BSScript_ICachedErrorMessage_ctor(void* ptr);
void BSFixedString_ctor(void* ptr);
void BSScript_ErrorLogger_PostCachedError_char(void* self, void* tmp, void* arg2, uint32_t arg3);
void BSFixedString_dtor(void* ptr);
void BSScript_ICachedErrorMessage_dtor(void* ptr);
}

void BSScript_ErrorLogger_PostError_char_51(void* self, void* aFunctorOrString, void* apFilename, uint32_t aSeverity) {
    void* tmp[4];
    BSScript_ICachedErrorMessage_ctor(tmp);
    tmp[1] = aFunctorOrString;
    tmp[0] = BSScript_Internal_CachedErrorMessageImpl_char_vftable;
    BSFixedString_ctor(tmp + 2);
    BSScript_ErrorLogger_PostCachedError_char(self, tmp, apFilename, aSeverity);
    BSFixedString_dtor(tmp + 2);
    BSScript_ICachedErrorMessage_dtor(tmp);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_char_51

// @f4 0x142726490  bsscript/BSScriptErrorLogger.h:249
namespace ns_BSScript_ErrorLogger_PostError_char_52_BSScriptCompiledScriptLoader {
extern "C" {
extern uint8_t BSScript_Internal_CachedErrorMessageImpl_char_vftable[];
void BSScript_ICachedErrorMessage_ctor(void* ptr);
void BSFixedString_ctor(void* ptr);
void BSScript_ErrorLogger_PostCachedError_char(void* self, void* tmp, void* arg2, uint32_t arg3);
void BSFixedString_dtor(void* ptr);
void BSScript_ICachedErrorMessage_dtor(void* ptr);
}

void BSScript_ErrorLogger_PostError_char_52_BSScriptCompiledScriptLoader(void* self, void* aFunctorOrString, void* apFilename, uint32_t aSeverity) {
    void* tmp[4];
    BSScript_ICachedErrorMessage_ctor(tmp);
    tmp[1] = aFunctorOrString;
    tmp[0] = BSScript_Internal_CachedErrorMessageImpl_char_vftable;
    BSFixedString_ctor(tmp + 2);
    BSScript_ErrorLogger_PostCachedError_char(self, tmp, apFilename, aSeverity);
    BSFixedString_dtor(tmp + 2);
    BSScript_ICachedErrorMessage_dtor(tmp);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_char_52_BSScriptCompiledScriptLoader

// @f4 0x142726520  bsscript/BSScriptErrorLogger.h:249
namespace ns_BSScript_ErrorLogger_PostError_char_53_BSScriptCompiledScriptLoader {
extern "C" {
extern uint8_t BSScript_Internal_CachedErrorMessageImpl_char_vftable[];
void BSScript_ICachedErrorMessage_ctor(void* ptr);
void BSFixedString_ctor(void* ptr);
void BSScript_ErrorLogger_PostCachedError_char(void* self, void* tmp, void* arg2, uint32_t arg3);
void BSFixedString_dtor(void* ptr);
void BSScript_ICachedErrorMessage_dtor(void* ptr);
}

void BSScript_ErrorLogger_PostError_char_53_BSScriptCompiledScriptLoader(void* self, void* aFunctorOrString, void* apFilename, uint32_t aSeverity) {
    void* tmp[4];
    BSScript_ICachedErrorMessage_ctor(tmp);
    tmp[1] = aFunctorOrString;
    tmp[0] = BSScript_Internal_CachedErrorMessageImpl_char_vftable;
    BSFixedString_ctor(tmp + 2);
    BSScript_ErrorLogger_PostCachedError_char(self, tmp, apFilename, aSeverity);
    BSFixedString_dtor(tmp + 2);
    BSScript_ICachedErrorMessage_dtor(tmp);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_char_53_BSScriptCompiledScriptLoader

// @f4 0x1427265b0  bsscript/BSScriptErrorLogger.h:249
namespace ns_BSScript_ErrorLogger_PostError_char_55_BSScriptCompiledScriptLoader {
extern "C" {
extern uint8_t BSScript_Internal_CachedErrorMessageImpl_char_vftable[];
void BSScript_ICachedErrorMessage_ctor(void* ptr);
void BSFixedString_ctor(void* ptr);
void BSScript_ErrorLogger_PostCachedError_char(void* self, void* tmp, void* arg2, uint32_t arg3);
void BSFixedString_dtor(void* ptr);
void BSScript_ICachedErrorMessage_dtor(void* ptr);
}

void BSScript_ErrorLogger_PostError_char_55_BSScriptCompiledScriptLoader(void* self, void* aFunctorOrString, void* apFilename, uint32_t aSeverity) {
    void* tmp[4];
    BSScript_ICachedErrorMessage_ctor(tmp);
    tmp[1] = aFunctorOrString;
    tmp[0] = BSScript_Internal_CachedErrorMessageImpl_char_vftable;
    BSFixedString_ctor(tmp + 2);
    BSScript_ErrorLogger_PostCachedError_char(self, tmp, apFilename, aSeverity);
    BSFixedString_dtor(tmp + 2);
    BSScript_ICachedErrorMessage_dtor(tmp);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_char_55_BSScriptCompiledScriptLoader

// @f4 0x142726640  bsscript/BSScriptErrorLogger.h:249
namespace ns_BSScript_ErrorLogger_PostError_char_56_BSScriptCompiledScriptLoader {
extern "C" {
extern uint8_t BSScript_Internal_CachedErrorMessageImpl_char_vftable[];
void BSScript_ICachedErrorMessage_ctor(void* ptr);
void BSFixedString_ctor(void* ptr);
void BSScript_ErrorLogger_PostCachedError_char(void* self, void* tmp, void* arg2, uint32_t arg3);
void BSFixedString_dtor(void* ptr);
void BSScript_ICachedErrorMessage_dtor(void* ptr);
}

void BSScript_ErrorLogger_PostError_char_56_BSScriptCompiledScriptLoader(void* self, void* aFunctorOrString, void* apFilename, uint32_t aSeverity) {
    void* tmp[4];
    BSScript_ICachedErrorMessage_ctor(tmp);
    tmp[1] = aFunctorOrString;
    tmp[0] = BSScript_Internal_CachedErrorMessageImpl_char_vftable;
    BSFixedString_ctor(tmp + 2);
    BSScript_ErrorLogger_PostCachedError_char(self, tmp, apFilename, aSeverity);
    BSFixedString_dtor(tmp + 2);
    BSScript_ICachedErrorMessage_dtor(tmp);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_char_56_BSScriptCompiledScriptLoader

// @f4 0x1427266d0  bsscript/BSScriptErrorLogger.h:249
namespace ns_BSScript_ErrorLogger_PostError_char_57_BSScriptCompiledScriptLoader {
extern "C" {
extern uint8_t BSScript_Internal_CachedErrorMessageImpl_char_vftable[];
void BSScript_ICachedErrorMessage_ctor(void* ptr);
void BSFixedString_ctor(void* ptr);
void BSScript_ErrorLogger_PostCachedError_char(void* self, void* tmp, void* arg2, uint32_t arg3);
void BSFixedString_dtor(void* ptr);
void BSScript_ICachedErrorMessage_dtor(void* ptr);
}

void BSScript_ErrorLogger_PostError_char_57_BSScriptCompiledScriptLoader(void* self, void* aFunctorOrString, void* apFilename, uint32_t aSeverity) {
    void* tmp[4];
    BSScript_ICachedErrorMessage_ctor(tmp);
    tmp[1] = aFunctorOrString;
    tmp[0] = BSScript_Internal_CachedErrorMessageImpl_char_vftable;
    BSFixedString_ctor(tmp + 2);
    BSScript_ErrorLogger_PostCachedError_char(self, tmp, apFilename, aSeverity);
    BSFixedString_dtor(tmp + 2);
    BSScript_ICachedErrorMessage_dtor(tmp);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_char_57_BSScriptCompiledScriptLoader

// @f4 0x142726760  bsscript/BSScriptErrorLogger.h:249
namespace ns_BSScript_ErrorLogger_PostError_char_59 {
extern "C" {
extern uint8_t BSScript_Internal_CachedErrorMessageImpl_char_vftable[];
void BSScript_ICachedErrorMessage_ctor(void* ptr);
void BSFixedString_ctor(void* ptr);
void BSScript_ErrorLogger_PostCachedError_char(void* self, void* tmp, void* arg2, uint32_t arg3);
void BSFixedString_dtor(void* ptr);
void BSScript_ICachedErrorMessage_dtor(void* ptr);
}

void BSScript_ErrorLogger_PostError_char_59(void* self, void* aFunctorOrString, void* apFilename, uint32_t aSeverity) {
    void* tmp[4];
    BSScript_ICachedErrorMessage_ctor(tmp);
    tmp[1] = aFunctorOrString;
    tmp[0] = BSScript_Internal_CachedErrorMessageImpl_char_vftable;
    BSFixedString_ctor(tmp + 2);
    BSScript_ErrorLogger_PostCachedError_char(self, tmp, apFilename, aSeverity);
    BSFixedString_dtor(tmp + 2);
    BSScript_ICachedErrorMessage_dtor(tmp);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_char_59

// @f4 0x1427267f0  bsscript/BSScriptErrorLogger.h:249
namespace ns_BSScript_ErrorLogger_PostError_char_71 {
extern "C" {
extern uint8_t BSScript_Internal_CachedErrorMessageImpl_char_vftable[];
void BSScript_ICachedErrorMessage_ctor(void* ptr);
void BSFixedString_ctor(void* ptr);
void BSScript_ErrorLogger_PostCachedError_char(void* self, void* tmp, void* arg2, uint32_t arg3);
void BSFixedString_dtor(void* ptr);
void BSScript_ICachedErrorMessage_dtor(void* ptr);
}

void BSScript_ErrorLogger_PostError_char_71(void* self, void* aFunctorOrString, void* apFilename, uint32_t aSeverity) {
    void* tmp[4];
    BSScript_ICachedErrorMessage_ctor(tmp);
    tmp[1] = aFunctorOrString;
    tmp[0] = BSScript_Internal_CachedErrorMessageImpl_char_vftable;
    BSFixedString_ctor(tmp + 2);
    BSScript_ErrorLogger_PostCachedError_char(self, tmp, apFilename, aSeverity);
    BSFixedString_dtor(tmp + 2);
    BSScript_ICachedErrorMessage_dtor(tmp);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_char_71

// @f4 0x142726880  bsscript/BSScriptErrorLogger.h:249
namespace ns_BSScript_ErrorLogger_PostError_lambda_0ea3f818 {
// A cached script error message: an interface pointer and the text the error
// was built from.  src: RTTI (the vtable installed here is a
// CachedErrorMessageImpl instantiation).
struct CachedErrorMessage
{
    const void* vtable;
    const char* text;
};

// A counted reference to the script runtime's error logger.  src: reasoned name
// (the constructor takes a global singleton and bumps a tagged refcount).
struct LoggerReference
{
    void* logger;
    void* reserved;
};

extern const unsigned char BSScript_Internal_CachedErrorMessageImpl_lambda_0ea3f818_vftable[];

void BSScript_ICachedErrorMessage_ctor(CachedErrorMessage* message);
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessage* message);
void BSScript_ErrorLogger_PostCachedError_char(void* logger, CachedErrorMessage* message, const char* text, int severity);
void BSFixedString_ctor(LoggerReference* reference);
void BSFixedString_dtor(LoggerReference* reference);

// src: reasoned name - reports a script error built from a text and a severity
// through the logger, holding the logger reference while the message is posted.
void ReportScriptError(void* logger, const char* aFunctorOrString, const char* apFilename, int aSeverity)
{
    CachedErrorMessage message;
    LoggerReference reference;

    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = BSScript_Internal_CachedErrorMessageImpl_lambda_0ea3f818_vftable;
    message.text = aFunctorOrString;

    BSFixedString_ctor(&reference);
    BSScript_ErrorLogger_PostCachedError_char(logger, &message, apFilename, aSeverity);
    BSFixedString_dtor(&reference);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_lambda_0ea3f818

// @f4 0x142726910  bsscript/BSScriptErrorLogger.h:249
namespace ns_BSScript_ErrorLogger_PostError_lambda_17f62e19 {
extern "C" {
extern uint8_t BSScript_Internal_CachedErrorMessageImpl_lambda_17f62e19_vftable[];
void BSScript_ICachedErrorMessage_ctor(void* ptr);
void BSFixedString_ctor(void* ptr);
void BSScript_ErrorLogger_PostCachedError_char(void* self, void* tmp, void* arg2, uint32_t arg3);
void BSFixedString_dtor(void* ptr);
void BSScript_ICachedErrorMessage_dtor(void* ptr);
}

void BSScript_ErrorLogger_PostError_lambda_17f62e19(void* self, void* aFunctorOrString, void* apFilename, uint32_t aSeverity) {
    void* tmp[4];
    BSScript_ICachedErrorMessage_ctor(tmp);
    tmp[1] = aFunctorOrString;
    tmp[0] = BSScript_Internal_CachedErrorMessageImpl_lambda_17f62e19_vftable;
    BSFixedString_ctor(tmp + 2);
    BSScript_ErrorLogger_PostCachedError_char(self, tmp, apFilename, aSeverity);
    BSFixedString_dtor(tmp + 2);
    BSScript_ICachedErrorMessage_dtor(tmp);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_lambda_17f62e19

// @f4 0x1427269a0  bsscript/BSScriptErrorLogger.h:249
namespace ns_BSScript_ErrorLogger_PostError_lambda_23f83189 {
extern "C" {
extern uint8_t BSScript_Internal_CachedErrorMessageImpl_lambda_23f83189_vftable[];
void BSScript_ICachedErrorMessage_ctor(void* ptr);
void BSFixedString_ctor(void* ptr);
void BSScript_ErrorLogger_PostCachedError_char(void* self, void* tmp, void* arg2, uint32_t arg3);
void BSFixedString_dtor(void* ptr);
void BSScript_ICachedErrorMessage_dtor(void* ptr);
}

void BSScript_ErrorLogger_PostError_lambda_23f83189(void* self, void* aFunctorOrString, void* apFilename, uint32_t aSeverity) {
    void* tmp[4];
    BSScript_ICachedErrorMessage_ctor(tmp);
    tmp[1] = aFunctorOrString;
    tmp[0] = BSScript_Internal_CachedErrorMessageImpl_lambda_23f83189_vftable;
    BSFixedString_ctor(tmp + 2);
    BSScript_ErrorLogger_PostCachedError_char(self, tmp, apFilename, aSeverity);
    BSFixedString_dtor(tmp + 2);
    BSScript_ICachedErrorMessage_dtor(tmp);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_lambda_23f83189

// @f4 0x142726a30  bsscript/BSScriptErrorLogger.h:249
namespace ns_BSScript_ErrorLogger_PostError_lambda_2581fa4f {
extern "C" {
extern uint8_t BSScript_Internal_CachedErrorMessageImpl_lambda_2581fa4f_vftable[];
void BSScript_ICachedErrorMessage_ctor(void* ptr);
void BSFixedString_ctor(void* ptr);
void BSScript_ErrorLogger_PostCachedError_char(void* self, void* tmp, void* arg2, uint32_t arg3);
void BSFixedString_dtor(void* ptr);
void BSScript_ICachedErrorMessage_dtor(void* ptr);
}

void BSScript_ErrorLogger_PostError_lambda_2581fa4f(void* self, void* aFunctorOrString, void* apFilename, uint32_t aSeverity) {
    void* tmp[4];
    BSScript_ICachedErrorMessage_ctor(tmp);
    tmp[1] = aFunctorOrString;
    tmp[0] = BSScript_Internal_CachedErrorMessageImpl_lambda_2581fa4f_vftable;
    BSFixedString_ctor(tmp + 2);
    BSScript_ErrorLogger_PostCachedError_char(self, tmp, apFilename, aSeverity);
    BSFixedString_dtor(tmp + 2);
    BSScript_ICachedErrorMessage_dtor(tmp);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_lambda_2581fa4f

// @f4 0x142726ac0  bsscript/BSScriptErrorLogger.h:236
namespace ns_BSScript_ErrorLogger_PostError_lambda_2f1b5f21 {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_2f1b5f21_vftable;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor(void* object);
void BSFixedString_dtor(void* object);
void BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void BSScript_ErrorLogger_PostError_lambda_2f1b5f21(void* logger, void* aFunctorOrString, uint32_t aSeverity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_2f1b5f21_vftable;
    message.lambda = aFunctorOrString;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(logger, &message, aSeverity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_lambda_2f1b5f21

// @f4 0x142726b40  bsscript/BSScriptErrorLogger.h:249
namespace ns_BSScript_ErrorLogger_PostError_lambda_48fabceb {
extern "C" {
extern uint8_t BSScript_Internal_CachedErrorMessageImpl_lambda_48fabceb_vftable[];
void BSScript_ICachedErrorMessage_ctor(void* ptr);
void BSFixedString_ctor(void* ptr);
void BSScript_ErrorLogger_PostCachedError_char(void* self, void* tmp, void* arg2, uint32_t arg3);
void BSFixedString_dtor(void* ptr);
void BSScript_ICachedErrorMessage_dtor(void* ptr);
}

void BSScript_ErrorLogger_PostError_lambda_48fabceb(void* self, void* aFunctorOrString, void* apFilename, uint32_t aSeverity) {
    void* tmp[4];
    BSScript_ICachedErrorMessage_ctor(tmp);
    tmp[1] = aFunctorOrString;
    tmp[0] = BSScript_Internal_CachedErrorMessageImpl_lambda_48fabceb_vftable;
    BSFixedString_ctor(tmp + 2);
    BSScript_ErrorLogger_PostCachedError_char(self, tmp, apFilename, aSeverity);
    BSFixedString_dtor(tmp + 2);
    BSScript_ICachedErrorMessage_dtor(tmp);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_lambda_48fabceb

// @f4 0x142726bd0  bsscript/BSScriptErrorLogger.h:249
namespace ns_BSScript_ErrorLogger_PostError_lambda_495adafd {
extern "C" {
extern uint8_t BSScript_Internal_CachedErrorMessageImpl_lambda_495adafd_vftable[];
void BSScript_ICachedErrorMessage_ctor(void* ptr);
void BSFixedString_ctor(void* ptr);
void BSScript_ErrorLogger_PostCachedError_char(void* self, void* tmp, void* arg2, uint32_t arg3);
void BSFixedString_dtor(void* ptr);
void BSScript_ICachedErrorMessage_dtor(void* ptr);
}

void BSScript_ErrorLogger_PostError_lambda_495adafd(void* self, void* aFunctorOrString, void* apFilename, uint32_t aSeverity) {
    void* tmp[4];
    BSScript_ICachedErrorMessage_ctor(tmp);
    tmp[1] = aFunctorOrString;
    tmp[0] = BSScript_Internal_CachedErrorMessageImpl_lambda_495adafd_vftable;
    BSFixedString_ctor(tmp + 2);
    BSScript_ErrorLogger_PostCachedError_char(self, tmp, apFilename, aSeverity);
    BSFixedString_dtor(tmp + 2);
    BSScript_ICachedErrorMessage_dtor(tmp);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_lambda_495adafd

// @f4 0x142726c60  bsscript/BSScriptErrorLogger.h:249
namespace ns_BSScript_ErrorLogger_PostError_lambda_4d2c9b90 {
extern "C" {
extern uint8_t BSScript_Internal_CachedErrorMessageImpl_lambda_4d2c9b90_vftable[];
void BSScript_ICachedErrorMessage_ctor(void* ptr);
void BSFixedString_ctor(void* ptr);
void BSScript_ErrorLogger_PostCachedError_char(void* self, void* tmp, void* arg2, uint32_t arg3);
void BSFixedString_dtor(void* ptr);
void BSScript_ICachedErrorMessage_dtor(void* ptr);
}

void BSScript_ErrorLogger_PostError_lambda_4d2c9b90(void* self, void* aFunctorOrString, void* apFilename, uint32_t aSeverity) {
    void* tmp[4];
    BSScript_ICachedErrorMessage_ctor(tmp);
    tmp[1] = aFunctorOrString;
    tmp[0] = BSScript_Internal_CachedErrorMessageImpl_lambda_4d2c9b90_vftable;
    BSFixedString_ctor(tmp + 2);
    BSScript_ErrorLogger_PostCachedError_char(self, tmp, apFilename, aSeverity);
    BSFixedString_dtor(tmp + 2);
    BSScript_ICachedErrorMessage_dtor(tmp);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_lambda_4d2c9b90

// @f4 0x142726cf0  bsscript/BSScriptErrorLogger.h:249
namespace ns_BSScript_ErrorLogger_PostError_lambda_53122849 {
extern "C" {
extern uint8_t BSScript_Internal_CachedErrorMessageImpl_lambda_53122849_vftable[];
void BSScript_ICachedErrorMessage_ctor(void* ptr);
void BSFixedString_ctor(void* ptr);
void BSScript_ErrorLogger_PostCachedError_char(void* self, void* tmp, void* arg2, uint32_t arg3);
void BSFixedString_dtor(void* ptr);
void BSScript_ICachedErrorMessage_dtor(void* ptr);
}

void BSScript_ErrorLogger_PostError_lambda_53122849(void* self, void* aFunctorOrString, void* apFilename, uint32_t aSeverity) {
    void* tmp[4];
    BSScript_ICachedErrorMessage_ctor(tmp);
    tmp[1] = aFunctorOrString;
    tmp[0] = BSScript_Internal_CachedErrorMessageImpl_lambda_53122849_vftable;
    BSFixedString_ctor(tmp + 2);
    BSScript_ErrorLogger_PostCachedError_char(self, tmp, apFilename, aSeverity);
    BSFixedString_dtor(tmp + 2);
    BSScript_ICachedErrorMessage_dtor(tmp);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_lambda_53122849

// @f4 0x142726d80  bsscript/BSScriptErrorLogger.h:249
namespace ns_BSScript_ErrorLogger_PostError_lambda_67b458e3 {
extern "C" {
extern uint8_t BSScript_Internal_CachedErrorMessageImpl_lambda_67b458e3_vftable[];
void BSScript_ICachedErrorMessage_ctor(void* ptr);
void BSFixedString_ctor(void* ptr);
void BSScript_ErrorLogger_PostCachedError_char(void* self, void* tmp, void* arg2, uint32_t arg3);
void BSFixedString_dtor(void* ptr);
void BSScript_ICachedErrorMessage_dtor(void* ptr);
}

void BSScript_ErrorLogger_PostError_lambda_67b458e3(void* self, void* aFunctorOrString, void* apFilename, uint32_t aSeverity) {
    void* tmp[4];
    BSScript_ICachedErrorMessage_ctor(tmp);
    tmp[1] = aFunctorOrString;
    tmp[0] = BSScript_Internal_CachedErrorMessageImpl_lambda_67b458e3_vftable;
    BSFixedString_ctor(tmp + 2);
    BSScript_ErrorLogger_PostCachedError_char(self, tmp, apFilename, aSeverity);
    BSFixedString_dtor(tmp + 2);
    BSScript_ICachedErrorMessage_dtor(tmp);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_lambda_67b458e3

// @f4 0x142726e10  bsscript/BSScriptErrorLogger.h:249
namespace ns_BSScript_ErrorLogger_PostError_lambda_6d057e03 {
extern "C" {
extern uint8_t BSScript_Internal_CachedErrorMessageImpl_lambda_6d057e03_vftable[];
void BSScript_ICachedErrorMessage_ctor(void* ptr);
void BSFixedString_ctor(void* ptr);
void BSScript_ErrorLogger_PostCachedError_char(void* self, void* tmp, void* arg2, uint32_t arg3);
void BSFixedString_dtor(void* ptr);
void BSScript_ICachedErrorMessage_dtor(void* ptr);
}

void BSScript_ErrorLogger_PostError_lambda_6d057e03(void* self, void* aFunctorOrString, void* apFilename, uint32_t aSeverity) {
    void* tmp[4];
    BSScript_ICachedErrorMessage_ctor(tmp);
    tmp[1] = aFunctorOrString;
    tmp[0] = BSScript_Internal_CachedErrorMessageImpl_lambda_6d057e03_vftable;
    BSFixedString_ctor(tmp + 2);
    BSScript_ErrorLogger_PostCachedError_char(self, tmp, apFilename, aSeverity);
    BSFixedString_dtor(tmp + 2);
    BSScript_ICachedErrorMessage_dtor(tmp);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_lambda_6d057e03

// @f4 0x142726ea0  bsscript/BSScriptErrorLogger.h:249
namespace ns_BSScript_ErrorLogger_PostError_lambda_6d40ed7e {
extern "C" {
extern uint8_t BSScript_Internal_CachedErrorMessageImpl_lambda_6d40ed7e_vftable[];
void BSScript_ICachedErrorMessage_ctor(void* ptr);
void BSFixedString_ctor(void* ptr);
void BSScript_ErrorLogger_PostCachedError_char(void* self, void* tmp, void* arg2, uint32_t arg3);
void BSFixedString_dtor(void* ptr);
void BSScript_ICachedErrorMessage_dtor(void* ptr);
}

void BSScript_ErrorLogger_PostError_lambda_6d40ed7e(void* self, void* aFunctorOrString, void* apFilename, uint32_t aSeverity) {
    void* tmp[4];
    BSScript_ICachedErrorMessage_ctor(tmp);
    tmp[1] = aFunctorOrString;
    tmp[0] = BSScript_Internal_CachedErrorMessageImpl_lambda_6d40ed7e_vftable;
    BSFixedString_ctor(tmp + 2);
    BSScript_ErrorLogger_PostCachedError_char(self, tmp, apFilename, aSeverity);
    BSFixedString_dtor(tmp + 2);
    BSScript_ICachedErrorMessage_dtor(tmp);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_lambda_6d40ed7e

// @f4 0x142726f30  bsscript/BSScriptErrorLogger.h:249
namespace ns_BSScript_ErrorLogger_PostError_lambda_71bc88c4 {
extern "C" {
extern uint8_t BSScript_Internal_CachedErrorMessageImpl_lambda_71bc88c4_vftable[];
void BSScript_ICachedErrorMessage_ctor(void* ptr);
void BSFixedString_ctor(void* ptr);
void BSScript_ErrorLogger_PostCachedError_char(void* self, void* tmp, void* arg2, uint32_t arg3);
void BSFixedString_dtor(void* ptr);
void BSScript_ICachedErrorMessage_dtor(void* ptr);
}

void BSScript_ErrorLogger_PostError_lambda_71bc88c4(void* self, void* aFunctorOrString, void* apFilename, uint32_t aSeverity) {
    void* tmp[4];
    BSScript_ICachedErrorMessage_ctor(tmp);
    tmp[1] = aFunctorOrString;
    tmp[0] = BSScript_Internal_CachedErrorMessageImpl_lambda_71bc88c4_vftable;
    BSFixedString_ctor(tmp + 2);
    BSScript_ErrorLogger_PostCachedError_char(self, tmp, apFilename, aSeverity);
    BSFixedString_dtor(tmp + 2);
    BSScript_ICachedErrorMessage_dtor(tmp);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_lambda_71bc88c4

// @f4 0x142726fc0  bsscript/BSScriptErrorLogger.h:249
namespace ns_BSScript_ErrorLogger_PostError_lambda_73eb13ee {
extern "C" {
extern uint8_t BSScript_Internal_CachedErrorMessageImpl_lambda_73eb13ee_vftable[];
void BSScript_ICachedErrorMessage_ctor(void* ptr);
void BSFixedString_ctor(void* ptr);
void BSScript_ErrorLogger_PostCachedError_char(void* self, void* tmp, void* arg2, uint32_t arg3);
void BSFixedString_dtor(void* ptr);
void BSScript_ICachedErrorMessage_dtor(void* ptr);
}

void BSScript_ErrorLogger_PostError_lambda_73eb13ee(void* self, void* aFunctorOrString, void* apFilename, uint32_t aSeverity) {
    void* tmp[4];
    BSScript_ICachedErrorMessage_ctor(tmp);
    tmp[1] = aFunctorOrString;
    tmp[0] = BSScript_Internal_CachedErrorMessageImpl_lambda_73eb13ee_vftable;
    BSFixedString_ctor(tmp + 2);
    BSScript_ErrorLogger_PostCachedError_char(self, tmp, apFilename, aSeverity);
    BSFixedString_dtor(tmp + 2);
    BSScript_ICachedErrorMessage_dtor(tmp);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_lambda_73eb13ee

// @f4 0x142727050  bsscript/BSScriptErrorLogger.h:249
namespace ns_BSScript_ErrorLogger_PostError_lambda_7ebb8ff6 {
// Giant lambda functor vtable via the DAT address form (claim 155/180 rule).
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_7ebb8ff6_vftable;

extern void BSScript_ICachedErrorMessage_ctor(void*, void*);
extern void BSFixedString_ctor(void*);
extern void BSScript_ErrorLogger_PostCachedError_char(void*, void*, void*, uint32_t);
extern void BSFixedString_dtor(void*);
extern void BSScript_ICachedErrorMessage_dtor(void*);

// 0x10-byte stack object A: functor vtable + capture.
struct FunA {
    void* vtbl;             // +0x00
    void* cap;              // +0x08
};

// 0x10-byte stack object B (helper-initialized, helper-cleaned).
struct FunB {
    char bytes[0x10];
};

void BSScript_ErrorLogger_PostError_lambda_7ebb8ff6(void* self, void* aFunctorOrString, void* apFilename, uint32_t aSeverity)
{
    FunA a;
    BSScript_ICachedErrorMessage_ctor(&a, aFunctorOrString);
    a.cap = aFunctorOrString;
    a.vtbl = &BSScript_Internal_CachedErrorMessageImpl_lambda_7ebb8ff6_vftable;
    FunB b;
    BSFixedString_ctor(&b);
    BSScript_ErrorLogger_PostCachedError_char(self, &a, apFilename, aSeverity);
    BSFixedString_dtor(&b);
    BSScript_ICachedErrorMessage_dtor(&a);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_lambda_7ebb8ff6

// @f4 0x1427270e0  bsscript/BSScriptErrorLogger.h:249
namespace ns_BSScript_ErrorLogger_PostError_lambda_8e0f4ac9 {
extern "C" {
extern uint8_t BSScript_Internal_CachedErrorMessageImpl_lambda_8e0f4ac9_vftable[];
void BSScript_ICachedErrorMessage_ctor(void* ptr);
void BSFixedString_ctor(void* ptr);
void BSScript_ErrorLogger_PostCachedError_char(void* self, void* tmp, void* arg2, uint32_t arg3);
void BSFixedString_dtor(void* ptr);
void BSScript_ICachedErrorMessage_dtor(void* ptr);
}

void BSScript_ErrorLogger_PostError_lambda_8e0f4ac9(void* self, void* aFunctorOrString, void* apFilename, uint32_t aSeverity) {
    void* tmp[4];
    BSScript_ICachedErrorMessage_ctor(tmp);
    tmp[1] = aFunctorOrString;
    tmp[0] = BSScript_Internal_CachedErrorMessageImpl_lambda_8e0f4ac9_vftable;
    BSFixedString_ctor(tmp + 2);
    BSScript_ErrorLogger_PostCachedError_char(self, tmp, apFilename, aSeverity);
    BSFixedString_dtor(tmp + 2);
    BSScript_ICachedErrorMessage_dtor(tmp);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_lambda_8e0f4ac9

// @f4 0x142727170  bsscript/BSScriptErrorLogger.h:249
namespace ns_BSScript_ErrorLogger_PostError_lambda_ad73c806 {
extern "C" {
extern uint8_t BSScript_Internal_CachedErrorMessageImpl_lambda_ad73c806_vftable[];
void BSScript_ICachedErrorMessage_ctor(void* ptr);
void BSFixedString_ctor(void* ptr);
void BSScript_ErrorLogger_PostCachedError_char(void* self, void* tmp, void* arg2, uint32_t arg3);
void BSFixedString_dtor(void* ptr);
void BSScript_ICachedErrorMessage_dtor(void* ptr);
}

void BSScript_ErrorLogger_PostError_lambda_ad73c806(void* self, void* aFunctorOrString, void* apFilename, uint32_t aSeverity) {
    void* tmp[4];
    BSScript_ICachedErrorMessage_ctor(tmp);
    tmp[1] = aFunctorOrString;
    tmp[0] = BSScript_Internal_CachedErrorMessageImpl_lambda_ad73c806_vftable;
    BSFixedString_ctor(tmp + 2);
    BSScript_ErrorLogger_PostCachedError_char(self, tmp, apFilename, aSeverity);
    BSFixedString_dtor(tmp + 2);
    BSScript_ICachedErrorMessage_dtor(tmp);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_lambda_ad73c806

// @f4 0x142727200  bsscript/BSScriptErrorLogger.h:249
namespace ns_BSScript_ErrorLogger_PostError_lambda_b541d196 {
extern "C" {
extern uint8_t BSScript_Internal_CachedErrorMessageImpl_lambda_b541d196_vftable[];
void BSScript_ICachedErrorMessage_ctor(void* ptr);
void BSFixedString_ctor(void* ptr);
void BSScript_ErrorLogger_PostCachedError_char(void* self, void* tmp, void* arg2, uint32_t arg3);
void BSFixedString_dtor(void* ptr);
void BSScript_ICachedErrorMessage_dtor(void* ptr);
}

void BSScript_ErrorLogger_PostError_lambda_b541d196(void* self, void* aFunctorOrString, void* apFilename, uint32_t aSeverity) {
    void* tmp[4];
    BSScript_ICachedErrorMessage_ctor(tmp);
    tmp[1] = aFunctorOrString;
    tmp[0] = BSScript_Internal_CachedErrorMessageImpl_lambda_b541d196_vftable;
    BSFixedString_ctor(tmp + 2);
    BSScript_ErrorLogger_PostCachedError_char(self, tmp, apFilename, aSeverity);
    BSFixedString_dtor(tmp + 2);
    BSScript_ICachedErrorMessage_dtor(tmp);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_lambda_b541d196

// @f4 0x142727290  bsscript/BSScriptErrorLogger.h:249
namespace ns_BSScript_ErrorLogger_PostError_lambda_c5582e3d {
extern "C" {
extern uint8_t BSScript_Internal_CachedErrorMessageImpl_lambda_c5582e3d_vftable[];
void BSScript_ICachedErrorMessage_ctor(void* ptr);
void BSFixedString_ctor(void* ptr);
void BSScript_ErrorLogger_PostCachedError_char(void* self, void* tmp, void* arg2, uint32_t arg3);
void BSFixedString_dtor(void* ptr);
void BSScript_ICachedErrorMessage_dtor(void* ptr);
}

void BSScript_ErrorLogger_PostError_lambda_c5582e3d(void* self, void* aFunctorOrString, void* apFilename, uint32_t aSeverity) {
    void* tmp[4];
    BSScript_ICachedErrorMessage_ctor(tmp);
    tmp[1] = aFunctorOrString;
    tmp[0] = BSScript_Internal_CachedErrorMessageImpl_lambda_c5582e3d_vftable;
    BSFixedString_ctor(tmp + 2);
    BSScript_ErrorLogger_PostCachedError_char(self, tmp, apFilename, aSeverity);
    BSFixedString_dtor(tmp + 2);
    BSScript_ICachedErrorMessage_dtor(tmp);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_lambda_c5582e3d

// @f4 0x142727320  bsscript/BSScriptErrorLogger.h:249
namespace ns_BSScript_ErrorLogger_PostError_lambda_c7ee88db {
extern "C" {
extern uint8_t BSScript_Internal_CachedErrorMessageImpl_lambda_c7ee88db_vftable[];
void BSScript_ICachedErrorMessage_ctor(void* ptr);
void BSFixedString_ctor(void* ptr);
void BSScript_ErrorLogger_PostCachedError_char(void* self, void* tmp, void* arg2, uint32_t arg3);
void BSFixedString_dtor(void* ptr);
void BSScript_ICachedErrorMessage_dtor(void* ptr);
}

void BSScript_ErrorLogger_PostError_lambda_c7ee88db(void* self, void* aFunctorOrString, void* apFilename, uint32_t aSeverity) {
    void* tmp[4];
    BSScript_ICachedErrorMessage_ctor(tmp);
    tmp[1] = aFunctorOrString;
    tmp[0] = BSScript_Internal_CachedErrorMessageImpl_lambda_c7ee88db_vftable;
    BSFixedString_ctor(tmp + 2);
    BSScript_ErrorLogger_PostCachedError_char(self, tmp, apFilename, aSeverity);
    BSFixedString_dtor(tmp + 2);
    BSScript_ICachedErrorMessage_dtor(tmp);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_lambda_c7ee88db

// @f4 0x1427273b0  bsscript/BSScriptErrorLogger.h:236
namespace ns_BSScript_ErrorLogger_PostError_lambda_de202769 {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_de202769_vftable;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor(void* object);
void BSFixedString_dtor(void* object);
void BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void BSScript_ErrorLogger_PostError_lambda_de202769(void* logger, void* aFunctorOrString, uint32_t aSeverity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_de202769_vftable;
    message.lambda = aFunctorOrString;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(logger, &message, aSeverity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_lambda_de202769

// @f4 0x142727430  bsscript/BSScriptErrorLogger.h:249
namespace ns_BSScript_ErrorLogger_PostError_lambda_eb086da3 {
extern "C" {
extern uint8_t BSScript_Internal_CachedErrorMessageImpl_lambda_eb086da3_vftable[];
void BSScript_ICachedErrorMessage_ctor(void* ptr);
void BSFixedString_ctor(void* ptr);
void BSScript_ErrorLogger_PostCachedError_char(void* self, void* tmp, void* arg2, uint32_t arg3);
void BSFixedString_dtor(void* ptr);
void BSScript_ICachedErrorMessage_dtor(void* ptr);
}

void BSScript_ErrorLogger_PostError_lambda_eb086da3(void* self, void* aFunctorOrString, void* apFilename, uint32_t aSeverity) {
    void* tmp[4];
    BSScript_ICachedErrorMessage_ctor(tmp);
    tmp[1] = aFunctorOrString;
    tmp[0] = BSScript_Internal_CachedErrorMessageImpl_lambda_eb086da3_vftable;
    BSFixedString_ctor(tmp + 2);
    BSScript_ErrorLogger_PostCachedError_char(self, tmp, apFilename, aSeverity);
    BSFixedString_dtor(tmp + 2);
    BSScript_ICachedErrorMessage_dtor(tmp);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_lambda_eb086da3

// @f4 0x1427274c0  bsscript/BSScriptErrorLogger.h:249
namespace ns_BSScript_ErrorLogger_PostError_lambda_eca80361 {
extern "C" {
extern uint8_t BSScript_Internal_CachedErrorMessageImpl_lambda_eca80361_vftable[];
void BSScript_ICachedErrorMessage_ctor(void* ptr);
void BSFixedString_ctor(void* ptr);
void BSScript_ErrorLogger_PostCachedError_char(void* self, void* tmp, void* arg2, uint32_t arg3);
void BSFixedString_dtor(void* ptr);
void BSScript_ICachedErrorMessage_dtor(void* ptr);
}

void BSScript_ErrorLogger_PostError_lambda_eca80361(void* self, void* aFunctorOrString, void* apFilename, uint32_t aSeverity) {
    void* tmp[4];
    BSScript_ICachedErrorMessage_ctor(tmp);
    tmp[1] = aFunctorOrString;
    tmp[0] = BSScript_Internal_CachedErrorMessageImpl_lambda_eca80361_vftable;
    BSFixedString_ctor(tmp + 2);
    BSScript_ErrorLogger_PostCachedError_char(self, tmp, apFilename, aSeverity);
    BSFixedString_dtor(tmp + 2);
    BSScript_ICachedErrorMessage_dtor(tmp);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_lambda_eca80361

// @f4 0x142727550  bsscript/BSScriptErrorLogger.h:249
namespace ns_BSScript_ErrorLogger_PostError_lambda_f393b1d3 {
extern "C" {
extern uint8_t BSScript_Internal_CachedErrorMessageImpl_lambda_f393b1d3_vftable[];
void BSScript_ICachedErrorMessage_ctor(void* ptr);
void BSFixedString_ctor(void* ptr);
void BSScript_ErrorLogger_PostCachedError_char(void* self, void* tmp, void* arg2, uint32_t arg3);
void BSFixedString_dtor(void* ptr);
void BSScript_ICachedErrorMessage_dtor(void* ptr);
}

void BSScript_ErrorLogger_PostError_lambda_f393b1d3(void* self, void* aFunctorOrString, void* apFilename, uint32_t aSeverity) {
    void* tmp[4];
    BSScript_ICachedErrorMessage_ctor(tmp);
    tmp[1] = aFunctorOrString;
    tmp[0] = BSScript_Internal_CachedErrorMessageImpl_lambda_f393b1d3_vftable;
    BSFixedString_ctor(tmp + 2);
    BSScript_ErrorLogger_PostCachedError_char(self, tmp, apFilename, aSeverity);
    BSFixedString_dtor(tmp + 2);
    BSScript_ICachedErrorMessage_dtor(tmp);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_lambda_f393b1d3

// @f4 0x1427275e0  bssystem/BSStorage.h:177
namespace ns_BSStorage_Read_int64 {
class BSStorage {
public:
    virtual void Unk00();
    virtual void GetSize();
    virtual void GetPosition();
    virtual void Seek();
    virtual int Read(uint32_t size, void* out);  // slot 4
};

// Reads 8 bytes through slot 4, storing them only on success.
int BSStorage_Read_int64(BSStorage* reader, uint64_t* arkValue)
{
    uint64_t value;
    int result = reader->Read(8, &value);
    if (!result) {
        *arkValue = value;
    }
    return result;
}
}   // namespace ns_BSStorage_Read_int64

// @f4 0x142727610  bscore/bstbtree.h:966
namespace ns_BSTBTreePolicy_Search_BSFixedString_BSTScrapSet {
// B-tree lookup: binary search on the key hashes of a node's 6 keys, then
// descend into the matching child until a leaf or a hit.
// src: reasoned name (B-tree node with keys[6], children[7], keyCount).
struct Node
{
    uint64_t keys[6];
    Node* children[7];
    uint32_t keyCount;
};

extern uint64_t BSFixedString_QString(const uint64_t& key);

bool BSTBTreePolicy_Search_BSFixedString_BSTScrapSet(Node* apNode, const uint64_t& arKey)
{
    do
    {
        uint32_t count = apNode->keyCount;
        uint32_t lo = 0;
        uint32_t hi = count;
        while (lo < hi)
        {
            uint32_t mid = (lo + hi) >> 1;
            uint64_t keyHash = BSFixedString_QString(arKey);
            if (keyHash <= BSFixedString_QString(apNode->keys[mid]))
                hi = mid;
            else
                lo = mid + 1;
        }
        if (hi < count && apNode->keys[hi] == arKey)
            return true;
        apNode = apNode->children[hi];
    } while (apNode);
    return false;
}
}   // namespace ns_BSTBTreePolicy_Search_BSFixedString_BSTScrapSet

// @f4 0x1427276d0  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_uchar_BSScriptCompiledScriptLoader {
extern "C" void BSFixedString_ctor_2(BSFixedString* dst, const BSFixedString* src);

struct ScatterEntry;
extern "C" void BSTScatterTableKernel_ConstructEntry_uchar_BSTScatterTableScrapAllocator(ScatterEntry* dst, ScatterEntry* next, const BSFixedString* key, const uint8_t* value);

struct ScatterEntry {
    BSFixedString key;
    uint8_t value;
    ScatterEntry* next;
    __forceinline ScatterEntry(ScatterEntry* nextEntry, const BSFixedString& newKey, const uint8_t& newValue) {
        BSFixedString_ctor_2(&key, &newKey);
        value = newValue;
        next = nextEntry;
    }
};

struct ScatterTable;
extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_uchar_BSTScatterTableScrapAllocator(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, void* key, uint32_t seed);

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;
    bool SetAt(ScatterEntry* entries, uint32_t hash, const BSFixedString* key, const uint8_t* value);
};

// src: PC_PDB_2019 0x1427276d0
bool ScatterTable::SetAt(ScatterEntry* entries, uint32_t auiHashValue, const BSFixedString* aKey, const uint8_t* aValue) {
    bool result = false;
    if (entries) {
        ScatterEntry* entry = &entries[auiHashValue & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry(sentinel, *aKey, *aValue);
            --freeCount;
            result = true;
        } else {
            ScatterEntry* cur = entry;
            do {
                if (cur->key.pData == aKey->pData) {
                    cur->value = *aValue;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_uchar_BSTScatterTableScrapAllocator(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_uint64(&existingHash, entry->key.pData, 0);
                    ScatterEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        BSTScatterTableKernel_ConstructEntry_uchar_BSTScatterTableScrapAllocator(freeEntry, entry->next, aKey, aValue);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry), entry, sizeof(ScatterEntry));
                        home->next = freeEntry;
                        BSTScatterTableKernel_ConstructEntry_uchar_BSTScatterTableScrapAllocator(entry, sentinel, aKey, aValue);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_uchar_BSScriptCompiledScriptLoader

// @f4 0x142727840  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_BSScriptCompiledScriptLoader {
// BSFixedString: a pooled engine string, one pointer wide; the copy constructor is bound by name.
class BSFixedString
{
public:
	BSFixedString(const BSFixedString& a_other) throw();

	const char* m_data;
};

// One slot of a scatter table keyed by an engine string: key, value, next in chain (the sentinel ends a chain,
// null marks a free slot).
struct ScatterEntry
{
	BSFixedString m_key;           // 00
	void* m_value;                 // 08
	ScatterEntry* m_next;     // 10

	ScatterEntry(const BSFixedString& a_key, void* const& a_value, ScatterEntry* a_next) :
		m_key(a_key), m_value(a_value), m_next(a_next)
	{
	}
};

// CRC-32 of a 64-bit value into a_result.
void BSCRC32_GenerateCRC_uint64(unsigned int* a_result, unsigned long long a_value, unsigned int a_seed);

// Builds an entry in place (null-tested) from its next link, key and value.
void BSTScatterTableKernel_ConstructEntry_BSTScrapHashMap_Function(ScatterEntry* a_entry, ScatterEntry* a_next, const BSFixedString& a_key, void* const& a_value);

struct ScatterTable
{
	uint32_t unk00;                // 00
	uint32_t m_size;               // 04
	uint32_t m_free;               // 08
	uint32_t m_lastFree;           // 0C
	ScatterEntry* m_eolPtr;   // 10

	ScatterEntry* BSTScatterTableKernel_GetNewEntry_BSTScrapHashMap_Function(ScatterEntry* a_entries);

	// The entry holding the key in the chain that starts at a_start, or null.
	ScatterEntry* Find(ScatterEntry* a_start, const BSFixedString& a_key) const
	{
		ScatterEntry* iter = a_start;
		do {
			if (iter->m_key.m_data == a_key.m_data) {
				return iter;
			}
			iter = iter->m_next;
		} while (iter != m_eolPtr);
		return 0;
	}
	bool BSTScatterTableKernel_SetAt_BSScriptCompiledScriptLoader(ScatterEntry* a_entries, unsigned int a_hash, const BSFixedString& a_key, void* const& a_value);
};

// Inserts or overwrites the value for a key whose hash is given; moves an entry that sits outside its own chain.
bool ScatterTable::BSTScatterTableKernel_SetAt_BSScriptCompiledScriptLoader(ScatterEntry* a_entries, unsigned int auiHashValue, const BSFixedString& aKey, void* const& aValue)
{
	bool inserted = false;
	if (a_entries) {
		ScatterEntry* entry = &a_entries[auiHashValue & (m_size - 1)];
		if (!entry->m_next) {
			new (entry) ScatterEntry(aKey, aValue, m_eolPtr);
			--m_free;
			inserted = true;
		} else {
			ScatterEntry* found = Find(entry, aKey);
			if (found) {
				found->m_value = aValue;
				inserted = true;
			} else {
				ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BSTScrapHashMap_Function(a_entries);
				if (freeEntry) {
					unsigned int hash;
					BSCRC32_GenerateCRC_uint64(&hash, (unsigned long long)entry->m_key.m_data, 0);
					ScatterEntry* home = &a_entries[hash & (m_size - 1)];
					if (entry == home) {
						BSTScatterTableKernel_ConstructEntry_BSTScrapHashMap_Function(freeEntry, entry->m_next, aKey, aValue);
						entry->m_next = freeEntry;
					} else {
						ScatterEntry* prev = home;
						while (prev->m_next != entry) {
							prev = prev->m_next;
						}
						memcpy_s(freeEntry, sizeof(ScatterEntry), entry, sizeof(ScatterEntry));
						prev->m_next = freeEntry;
						BSTScatterTableKernel_ConstructEntry_BSTScrapHashMap_Function(entry, m_eolPtr, aKey, aValue);
					}
					inserted = true;
				}
			}
		}
	}
	return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSScriptCompiledScriptLoader

// @f4 0x1427279b0  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_BSScript_BSScriptCompiledScriptLoader {
// BSFixedString: a pooled engine string, one pointer wide; the copy constructor is bound by name.
class BSFixedString
{
public:
	BSFixedString(const BSFixedString& a_other) throw();

	const char* m_data;
};

// One slot of a scatter table keyed by an engine string: key, value, next in chain (the sentinel ends a chain,
// null marks a free slot).
struct ScatterEntry
{
	BSFixedString m_key;           // 00
	void* m_value;                 // 08
	ScatterEntry* m_next;     // 10

	ScatterEntry(const BSFixedString& a_key, void* const& a_value, ScatterEntry* a_next) :
		m_key(a_key), m_value(a_value), m_next(a_next)
	{
	}
};

// CRC-32 of a 64-bit value into a_result.
void BSCRC32_GenerateCRC_uint64(unsigned int* a_result, unsigned long long a_value, unsigned int a_seed);

// Builds an entry in place (null-tested) from its next link, key and value.
void BSTScatterTableKernel_ConstructEntry_UnlinkedTypes_Function(ScatterEntry* a_entry, ScatterEntry* a_next, const BSFixedString& a_key, void* const& a_value);

struct ScatterTable
{
	uint32_t unk00;                // 00
	uint32_t m_size;               // 04
	uint32_t m_free;               // 08
	uint32_t m_lastFree;           // 0C
	ScatterEntry* m_eolPtr;   // 10

	ScatterEntry* BSTScatterTableKernel_GetNewEntry_UnlinkedTypes_Function(ScatterEntry* a_entries);

	// The entry holding the key in the chain that starts at a_start, or null.
	ScatterEntry* Find(ScatterEntry* a_start, const BSFixedString& a_key) const
	{
		ScatterEntry* iter = a_start;
		do {
			if (iter->m_key.m_data == a_key.m_data) {
				return iter;
			}
			iter = iter->m_next;
		} while (iter != m_eolPtr);
		return 0;
	}
	bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_BSScript_BSScriptCompiledScriptLoader(ScatterEntry* a_entries, unsigned int a_hash, const BSFixedString& a_key, void* const& a_value);
};

// Inserts or overwrites the value for a key whose hash is given; moves an entry that sits outside its own chain.
bool ScatterTable::BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_BSScript_BSScriptCompiledScriptLoader(ScatterEntry* a_entries, unsigned int auiHashValue, const BSFixedString& aKey, void* const& aValue)
{
	bool inserted = false;
	if (a_entries) {
		ScatterEntry* entry = &a_entries[auiHashValue & (m_size - 1)];
		if (!entry->m_next) {
			new (entry) ScatterEntry(aKey, aValue, m_eolPtr);
			--m_free;
			inserted = true;
		} else {
			ScatterEntry* found = Find(entry, aKey);
			if (found) {
				found->m_value = aValue;
				inserted = true;
			} else {
				ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_UnlinkedTypes_Function(a_entries);
				if (freeEntry) {
					unsigned int hash;
					BSCRC32_GenerateCRC_uint64(&hash, (unsigned long long)entry->m_key.m_data, 0);
					ScatterEntry* home = &a_entries[hash & (m_size - 1)];
					if (entry == home) {
						BSTScatterTableKernel_ConstructEntry_UnlinkedTypes_Function(freeEntry, entry->m_next, aKey, aValue);
						entry->m_next = freeEntry;
					} else {
						ScatterEntry* prev = home;
						while (prev->m_next != entry) {
							prev = prev->m_next;
						}
						memcpy_s(freeEntry, sizeof(ScatterEntry), entry, sizeof(ScatterEntry));
						prev->m_next = freeEntry;
						BSTScatterTableKernel_ConstructEntry_UnlinkedTypes_Function(entry, m_eolPtr, aKey, aValue);
					}
					inserted = true;
				}
			}
		}
	}
	return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_BSScript_BSScriptCompiledScriptLoader

// @f4 0x142727b20  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_BSScript_BSScriptCompiledScriptLoader_2 {
struct Argument { uint64_t unk00[2]; };
extern "C" {
void BSFixedString_ctor_2(FixedStr* dst, const FixedStr* src);
void BSScript_ByteCode_Argument_ctor(Argument* dst, const Argument* src);
void BSScript_ByteCode_Argument_operator_assign_BSScriptByteCode(Argument* dst, const Argument* src);
}
struct ScatterEntry;
struct ScatterTable;

extern "C" {
void BSTScatterTableKernel_ConstructEntry_ByteCode(ScatterEntry* dst, ScatterEntry* next, const FixedStr* key, const Argument* value);
}
extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_ByteCode(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, const void* key, uint32_t seed);

struct ScatterEntry {
    FixedStr key;
    Argument value;
    ScatterEntry* next;

    __forceinline ScatterEntry(ScatterEntry* nextEntry, const FixedStr& newKey, const Argument& newValue) {
        BSFixedString_ctor_2(&key, &newKey); BSScript_ByteCode_Argument_ctor(&value, &newValue); next = nextEntry;
    }
};

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;

    bool SetAt(ScatterEntry* entries, uint32_t hash, const FixedStr* key, const Argument* value);
};

// src: PC_PDB_2019 0x142727b20
bool ScatterTable::SetAt(ScatterEntry* entries, uint32_t auiHashValue, const FixedStr* aKey, const Argument* aValue) {
    bool result = false;
    if (entries) {
        ScatterEntry* entry = &entries[auiHashValue & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry(sentinel, *aKey, *aValue);
            --freeCount;
            result = true;
        } else {
            ScatterEntry* cur = entry;
            do {
                if (cur->key.pData == aKey->pData) {
                    BSScript_ByteCode_Argument_operator_assign_BSScriptByteCode(&cur->value, aValue);
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_ByteCode(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_uint64(&existingHash, entry->key.pData, 0);
                    ScatterEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        BSTScatterTableKernel_ConstructEntry_ByteCode(freeEntry, entry->next, aKey, aValue);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry), entry, sizeof(ScatterEntry));
                        home->next = freeEntry;
                        BSTScatterTableKernel_ConstructEntry_ByteCode(entry, sentinel, aKey, aValue);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_BSScript_BSScriptCompiledScriptLoader_2

// @f4 0x142727c90  bscore/BSTScatterTable.h:527
namespace ns_BSTScatterTableKernel_SetAtIfNotPresent_ObjStruct {
extern "C" void BSFixedString_ctor_2(FixedStr* dst, const FixedStr* src);

struct ScatterEntry;
extern "C" void BSTScatterTableKernel_ConstructEntry_ObjStruct(ScatterEntry* dst, ScatterEntry* next, const FixedStr* key, const uint64_t* value);

struct ScatterEntry {
    FixedStr key;
    uint64_t value;
    ScatterEntry* next;
    __forceinline ScatterEntry(ScatterEntry* nextEntry, const FixedStr& newKey, const uint64_t& newValue) {
        BSFixedString_ctor_2(&key, &newKey);
        value = newValue;
        next = nextEntry;
    }
};

struct ScatterTable;
extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_ObjStruct(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, void* key, uint32_t seed);

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;
    int SetAtIfNotPresent(ScatterEntry* entries, uint32_t hash, const FixedStr* key, const uint64_t* value);
};

// src: PC_PDB_2019 0x142727c90
int ScatterTable::SetAtIfNotPresent(ScatterEntry* entries, uint32_t auiHashValue, const FixedStr* aKey, const uint64_t* aValue) {
    int result = 0;
    if (entries) {
        ScatterEntry* entry = &entries[auiHashValue & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry(sentinel, *aKey, *aValue);
            --freeCount;
            result = 1;
        } else {
            ScatterEntry* cur = entry;
            do {
                if (cur->key.pData == aKey->pData) {
                    result = -1;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_ObjStruct(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_uint64(&existingHash, entry->key.pData, 0);
                    ScatterEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        BSTScatterTableKernel_ConstructEntry_ObjStruct(freeEntry, entry->next, aKey, aValue);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry), entry, sizeof(ScatterEntry));
                        home->next = freeEntry;
                        BSTScatterTableKernel_ConstructEntry_ObjStruct(entry, sentinel, aKey, aValue);
                    }
                    result = 1;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAtIfNotPresent_ObjStruct

// @f4 0x142727e00  bscore/BSTScatterTable.h:527
namespace ns_BSTScatterTableKernel_SetAtIfNotPresent_Property {
extern "C" void BSFixedString_ctor_2(FixedStr* dst, const FixedStr* src);

struct ScatterEntry;
extern "C" void BSTScatterTableKernel_ConstructEntry_Property(ScatterEntry* dst, ScatterEntry* next, const FixedStr* key, const uint64_t* value);

struct ScatterEntry {
    FixedStr key;
    uint64_t value;
    ScatterEntry* next;
    __forceinline ScatterEntry(ScatterEntry* nextEntry, const FixedStr& newKey, const uint64_t& newValue) {
        BSFixedString_ctor_2(&key, &newKey);
        value = newValue;
        next = nextEntry;
    }
};

struct ScatterTable;
extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_Property(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, void* key, uint32_t seed);

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;
    int SetAtIfNotPresent(ScatterEntry* entries, uint32_t hash, const FixedStr* key, const uint64_t* value);
};

// src: PC_PDB_2019 0x142727e00
int ScatterTable::SetAtIfNotPresent(ScatterEntry* entries, uint32_t auiHashValue, const FixedStr* aKey, const uint64_t* aValue) {
    int result = 0;
    if (entries) {
        ScatterEntry* entry = &entries[auiHashValue & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry(sentinel, *aKey, *aValue);
            --freeCount;
            result = 1;
        } else {
            ScatterEntry* cur = entry;
            do {
                if (cur->key.pData == aKey->pData) {
                    result = -1;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_Property(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_uint64(&existingHash, entry->key.pData, 0);
                    ScatterEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        BSTScatterTableKernel_ConstructEntry_Property(freeEntry, entry->next, aKey, aValue);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry), entry, sizeof(ScatterEntry));
                        home->next = freeEntry;
                        BSTScatterTableKernel_ConstructEntry_Property(entry, sentinel, aKey, aValue);
                    }
                    result = 1;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAtIfNotPresent_Property

// @f4 0x142727f70  bscore/BSTScatterTable.h:527
namespace ns_BSTScatterTableKernel_SetAtIfNotPresent_ObjVariable {
extern "C" {
void* __fastcall BSFixedString_ctor_2(void* dst, const void* src);
void* __fastcall BSTScatterTableKernel_GetNewEntry_ObjVariable(void* table, void* entries);
void __fastcall BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);
void __fastcall BSTScatterTableKernel_ConstructEntry_ObjVariable(void* dst, void* next, const void* key, const void* val);
}

struct BSFixedString {
    const char* pData;
    __forceinline BSFixedString(const BSFixedString& o) { BSFixedString_ctor_2(this, &o); }
};
struct ObjVariable {
    BSFixedString name;
    uint32_t f08;
    uint8_t f0c;
    uint8_t pad0d[3];
    __forceinline ObjVariable(const ObjVariable& o) : name(o.name), f08(o.f08), f0c(o.f0c) {}
};
struct ScatterEntry {
    BSFixedString key;
    ObjVariable val;
    ScatterEntry* next;
    __forceinline ScatterEntry(const BSFixedString& k, const ObjVariable& v, ScatterEntry* n)
        : key(k), val(v), next(n) {}
};

struct ScatterTable {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0c;
    ScatterEntry* sentinel;

    // src: PC_PDB_2019 0x142727f70
    int SetAtIfNotPresent(ScatterEntry* entries, uint32_t hash, const BSFixedString& key, const ObjVariable& val, void* functor);
};

int ScatterTable::SetAtIfNotPresent(ScatterEntry* entries, uint32_t auiHashValue, const BSFixedString& aKey, const ObjVariable& aValue, void* arPreviousValueHandler) {
    (void)arPreviousValueHandler;
    int result = 0;
    if (entries) {
        ScatterEntry* slot = &entries[(capacity - 1) & auiHashValue];
        if (!slot->next) {
            new (slot) ScatterEntry(aKey, aValue, sentinel);
            --freeCount;
            result = 1;
        } else {
            ScatterEntry* cur = slot;
            const char* k = aKey.pData;
            bool found = false;
            do {
                if (cur->key.pData == k) {
                    found = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (found) {
                result = -1;
            } else {
                ScatterEntry* spare = reinterpret_cast<ScatterEntry*>(BSTScatterTableKernel_GetNewEntry_ObjVariable(this, entries));
                if (spare) {
                    uint32_t homeHash;
                    BSCRC32_GenerateCRC_uint64(&homeHash, reinterpret_cast<uint64_t>(slot->key.pData), 0);
                    ScatterEntry* home = &entries[(capacity - 1) & homeHash];
                    if (slot == home) {
                        BSTScatterTableKernel_ConstructEntry_ObjVariable(spare, slot->next, &aKey, &aValue);
                        slot->next = spare;
                    } else {
                        ScatterEntry* prev = home;
                        while (prev->next != slot) {
                            prev = prev->next;
                        }
                        memcpy_s(spare, sizeof(ScatterEntry), slot, sizeof(ScatterEntry));
                        prev->next = spare;
                        BSTScatterTableKernel_ConstructEntry_ObjVariable(slot, sentinel, &aKey, &aValue);
                    }
                    result = 1;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAtIfNotPresent_ObjVariable

// @f4 0x1427280e0  bscore/BSTScatterTable.h:1098
namespace ns_BSTScatterTableBase_SetAtIfNotPresentImpl_BSFixedString_BSScript_UnlinkedTypes_BSScriptCompiledScriptLoader {
// Scatter-table header; only the table pointer is read here. src: PDB 1.10.155
struct ScatterTable
{
    char gap0;
    int uiSize;
    int uiFree;
    int uiLastFree;
    void* pTerminator;
    void* pThreadScrapHeap;
    void* pTable;
};

void BSCRC32_GenerateCRC_uint64(unsigned int* out, unsigned __int64 data, unsigned int seed);
int BSTScatterTableKernel_SetAtIfNotPresent_ObjStruct(ScatterTable* table, void* pTable, unsigned int hash, const BSFixedString* key,
                  void* const* value, void* previousValue);
void BSTScatterTableBase_Rehash_ObjStruct(ScatterTable* table);

// BSTScatterTableBase<...>::SetAtIfNotPresentImpl. src: PDB 1.10.155
bool BSTScatterTableBase_SetAtIfNotPresentImpl_BSFixedString_BSScript_UnlinkedTypes_BSScriptCompiledScriptLoader(ScatterTable* table, const BSFixedString* aKey, void* const* aValue,
                   void* arPreviousValue)
{
    unsigned int computedHash;
    BSCRC32_GenerateCRC_uint64(&computedHash, (unsigned __int64)aKey->pData, 0);
    unsigned int hash = computedHash;
    int status;
    for (status = BSTScatterTableKernel_SetAtIfNotPresent_ObjStruct(table, table->pTable, hash, aKey, aValue, arPreviousValue);
         status == 0;
         status = BSTScatterTableKernel_SetAtIfNotPresent_ObjStruct(table, table->pTable, hash, aKey, aValue, arPreviousValue))
    {
        BSTScatterTableBase_Rehash_ObjStruct(table);
    }
    return status == 1;
}
}   // namespace ns_BSTScatterTableBase_SetAtIfNotPresentImpl_BSFixedString_BSScript_UnlinkedTypes_BSScriptCompiledScriptLoader

// @f4 0x142728180  bscore/BSTScatterTable.h:1098
namespace ns_BSTScatterTableBase_SetAtIfNotPresentImpl_BSFixedString_BSScript_UnlinkedTypes_BSScriptCompiledScriptLoader_2 {
void BSCRC32_GenerateCRC_uint64(uint32_t* a_hash, uint64_t a_key, uint32_t a_seed);

struct HashMap
{
    uint32_t unk00;     // 00
    uint32_t capacity;  // 04
    uint64_t unk08;     // 08
    void* sentinel;     // 10
    uint64_t unk18;     // 18
    void* entries;      // 20

    int BSTScatterTableKernel_SetAtIfNotPresent_Property(void* a_entries, uint32_t a_hash, void** a_key, void* a_value, void* a_extra);
    void BSTScatterTableBase_Rehash_Property();
    static uint32_t CalculateHash(void* a_key)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC_uint64(&hash, (uint64_t)a_key, 0);
        return hash;
    }

    bool BSTScatterTableBase_SetAtIfNotPresentImpl_BSFixedString_BSScript_UnlinkedTypes_BSScriptCompiledScriptLoader_2(void** a_key, void* a_value, void* a_extra);
};

bool HashMap::BSTScatterTableBase_SetAtIfNotPresentImpl_BSFixedString_BSScript_UnlinkedTypes_BSScriptCompiledScriptLoader_2(void** aKey, void* aValue, void* arPreviousValue)
{
    uint32_t hash = CalculateHash(*aKey);
    int result = BSTScatterTableKernel_SetAtIfNotPresent_Property(entries, hash, aKey, aValue, arPreviousValue);
    while (result == 0) {
        BSTScatterTableBase_Rehash_Property();
        result = BSTScatterTableKernel_SetAtIfNotPresent_Property(entries, hash, aKey, aValue, arPreviousValue);
    }
    return result == 1;
}
}   // namespace ns_BSTScatterTableBase_SetAtIfNotPresentImpl_BSFixedString_BSScript_UnlinkedTypes_BSScriptCompiledScriptLoader_2

// @f4 0x142728220  bscore/BSTScatterTable.h:1098
namespace ns_BSTScatterTableBase_SetAtIfNotPresentImpl_BSFixedString_BSScript_UnlinkedTypes_BSScriptCompiledScriptLoader_3 {
void BSCRC32_GenerateCRC_uint64(uint32_t* a_hash, uint64_t a_key, uint32_t a_seed);

struct HashMap
{
    uint32_t unk00;     // 00
    uint32_t capacity;  // 04
    uint64_t unk08;     // 08
    void* sentinel;     // 10
    uint64_t unk18;     // 18
    void* entries;      // 20

    int BSTScatterTableKernel_SetAtIfNotPresent_ObjVariable(void* a_entries, uint32_t a_hash, void** a_key, void* a_value, void* a_extra);
    void BSTScatterTableBase_Rehash_ObjVariable();
    static uint32_t CalculateHash(void* a_key)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC_uint64(&hash, (uint64_t)a_key, 0);
        return hash;
    }

    bool BSTScatterTableBase_SetAtIfNotPresentImpl_BSFixedString_BSScript_UnlinkedTypes_BSScriptCompiledScriptLoader_3(void** a_key, void* a_value, void* a_extra);
};

bool HashMap::BSTScatterTableBase_SetAtIfNotPresentImpl_BSFixedString_BSScript_UnlinkedTypes_BSScriptCompiledScriptLoader_3(void** aKey, void* aValue, void* arPreviousValue)
{
    uint32_t hash = CalculateHash(*aKey);
    int result = BSTScatterTableKernel_SetAtIfNotPresent_ObjVariable(entries, hash, aKey, aValue, arPreviousValue);
    while (result == 0) {
        BSTScatterTableBase_Rehash_ObjVariable();
        result = BSTScatterTableKernel_SetAtIfNotPresent_ObjVariable(entries, hash, aKey, aValue, arPreviousValue);
    }
    return result == 1;
}
}   // namespace ns_BSTScatterTableBase_SetAtIfNotPresentImpl_BSFixedString_BSScript_UnlinkedTypes_BSScriptCompiledScriptLoader_3

// @f4 0x1427282c0  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_uchar_BSScriptCompiledScriptLoader {
void BSTScatterTableBase_Rehash_uchar_BSTScatterTableScrapAllocator(ScatterTable* table);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_uchar_BSScriptCompiledScriptLoader(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_uchar_BSScriptCompiledScriptLoader(ScatterTable* table, const uint64_t* aKey, uint64_t aValue, uint64_t arPreviousValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_uchar_BSScriptCompiledScriptLoader(table, table->entries, keyHash, aKey, aValue, arPreviousValue)) {
        BSTScatterTableBase_Rehash_uchar_BSTScatterTableScrapAllocator(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_uchar_BSScriptCompiledScriptLoader

// @f4 0x142728350  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_BSScriptCompiledScriptLoader {
void BSTScatterTableBase_Rehash_BSTScrapHashMap_Function(ScatterTable* table);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_BSScriptCompiledScriptLoader(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_BSScriptCompiledScriptLoader(ScatterTable* table, const uint64_t* aKey, uint64_t aValue, uint64_t arPreviousValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BSScriptCompiledScriptLoader(table, table->entries, keyHash, aKey, aValue, arPreviousValue)) {
        BSTScatterTableBase_Rehash_BSTScrapHashMap_Function(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSScriptCompiledScriptLoader

// @f4 0x1427283e0  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_BSScript_BSScriptCompiledScriptLoader {
void BSTScatterTableBase_Rehash_UnlinkedTypes_Function(ScatterTable* table);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_BSScript_BSScriptCompiledScriptLoader(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_BSScript_BSScriptCompiledScriptLoader(ScatterTable* table, const uint64_t* aKey, uint64_t aValue, uint64_t arPreviousValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_BSScript_BSScriptCompiledScriptLoader(table, table->entries, keyHash, aKey, aValue, arPreviousValue)) {
        BSTScatterTableBase_Rehash_UnlinkedTypes_Function(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_BSScript_BSScriptCompiledScriptLoader

// @f4 0x142728470  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_BSScript_BSScriptCompiledScriptLoader_2 {
struct TableKey;
struct TableValue;


struct PointerTable
{
    uint32_t growthPolicy;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t nextFreeIndex;
    TableEntry* sentinel;
    void* allocator;
    TableEntry* entries;
};

void BSCRC32_GenerateCRC_uint64(uint32_t* hash, const void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_BSScript_BSScriptCompiledScriptLoader_2(PointerTable* table, TableEntry* entries, uint32_t hash,
    TableKey* const* key, const TableValue* value, bool* inserted);
void BSTScatterTableBase_Rehash_ByteCode(PointerTable* table);

void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_BSScript_BSScriptCompiledScriptLoader_2(PointerTable* table, TableKey* const* aKey, const TableValue* aValue, bool* arPreviousValue)
{
    uint32_t computedHash;
    BSCRC32_GenerateCRC_uint64(&computedHash, *aKey, 0);
    const uint32_t hash = computedHash;
    while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_BSScript_BSScriptCompiledScriptLoader_2(table, table->entries, hash, aKey, aValue, arPreviousValue))
        BSTScatterTableBase_Rehash_ByteCode(table);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_BSScript_BSScriptCompiledScriptLoader_2

// @f4 0x142728570  bscore/bstbtree.h:1214
namespace ns_BSTBTree_ctor_BSFixedString_uint {
void BSTObjectArenaScrapAllocBase_ctor(BlockTree* tree);
TreeBlock* BSTObjectArenaScrapAlloc_Allocate(BlockTree* tree, uint32_t blockSize);

// Sets up an empty tree with one root block.
BlockTree* BSTBTree_ctor_BSFixedString_uint(BlockTree* tree)
{
	BSTObjectArenaScrapAllocBase_ctor(tree);
	tree->depth = 6;
	tree->size = 0;
	tree->root = NULL;
	tree->cursor = NULL;
	TreeBlock* root = BSTObjectArenaScrapAlloc_Allocate(tree, 0x80);
	root->count = 0;
	root->parent = NULL;
	tree->root = root;
	return tree;
}
}   // namespace ns_BSTBTree_ctor_BSFixedString_uint

// @f4 0x1427285c0  bscore/bstbtree.h:227
namespace ns_BSTBTreePolicy_ctor_BSFixedString_uint {
void BSTObjectArenaScrapAllocBase_ctor(BlockTree* tree);
TreeBlock* BSTObjectArenaScrapAlloc_Allocate(BlockTree* tree, uint32_t blockSize);

// Sets up an empty tree with one root block.
BlockTree* BSTBTreePolicy_ctor_BSFixedString_uint(BlockTree* tree)
{
	BSTObjectArenaScrapAllocBase_ctor(tree);
	tree->depth = 6;
	tree->size = 0;
	tree->root = NULL;
	tree->cursor = NULL;
	TreeBlock* root = BSTObjectArenaScrapAlloc_Allocate(tree, 0x80);
	root->count = 0;
	root->parent = NULL;
	tree->root = root;
	return tree;
}
}   // namespace ns_BSTBTreePolicy_ctor_BSFixedString_uint

// @f4 0x142728610  bscore/bstscraphashmap.h:63
namespace ns_BSTDefaultScrapScatterTable_ctor_UnlinkedTypes_ObjStruct_uint {
void BSTScatterTableBase_ctor_BSFixedString_BSScript_UnlinkedTypes_ObjStruct_BSScriptCompiledScriptLoader(void* apThis);

void* BSTDefaultScrapScatterTable_ctor_UnlinkedTypes_ObjStruct_uint(void* apThis)
{
	BSTScatterTableBase_ctor_BSFixedString_BSScript_UnlinkedTypes_ObjStruct_BSScriptCompiledScriptLoader(apThis);
	return apThis;
}
}   // namespace ns_BSTDefaultScrapScatterTable_ctor_UnlinkedTypes_ObjStruct_uint

// @f4 0x142728630  bscore/bstscraphashmap.h:63
namespace ns_BSTDefaultScrapScatterTable_ctor_UnlinkedTypes_Property_uint {
void BSTScatterTableBase_ctor_BSFixedString_BSScript_UnlinkedTypes_Property_BSScriptCompiledScriptLoader(void* apThis);

void* BSTDefaultScrapScatterTable_ctor_UnlinkedTypes_Property_uint(void* apThis)
{
	BSTScatterTableBase_ctor_BSFixedString_BSScript_UnlinkedTypes_Property_BSScriptCompiledScriptLoader(apThis);
	return apThis;
}
}   // namespace ns_BSTDefaultScrapScatterTable_ctor_UnlinkedTypes_Property_uint

// @f4 0x142728650  bscore/bstscraphashmap.h:63
namespace ns_BSTDefaultScrapScatterTable_ctor_BSTScrapHashMap_UnlinkedTypes_Function_uint {
void BSTScatterTableBase_ctor_BSFixedString_BSTScrapHashMap_BSScriptCompiledScriptLoader(void* apThis);

void* BSTDefaultScrapScatterTable_ctor_BSTScrapHashMap_UnlinkedTypes_Function_uint(void* apThis)
{
	BSTScatterTableBase_ctor_BSFixedString_BSTScrapHashMap_BSScriptCompiledScriptLoader(apThis);
	return apThis;
}
}   // namespace ns_BSTDefaultScrapScatterTable_ctor_BSTScrapHashMap_UnlinkedTypes_Function_uint

// @f4 0x142728670  bscore/bstscraphashmap.h:61
namespace ns_BSTDefaultScrapScatterTable_ctor_UnlinkedTypes_Function {
extern const char BSTScatterTableKernel_deadbeef_UnlinkedTypes_Function[];
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(char* storage, int* flag);
uint64_t MemoryManager_GetThreadScrapHeap(char* storage);

struct Handle {
    uint64_t value;
    uint64_t extra;
};

struct Entry {
    int field_00;
    uint32_t field_04;
    uint32_t field_08;
    uint32_t field_0c;
    const void* field_10;
    Handle handle;
};

Entry* BSTDefaultScrapScatterTable_ctor_UnlinkedTypes_Function(Entry* entry)
{
    entry->field_10 = BSTScatterTableKernel_deadbeef_UnlinkedTypes_Function;
    entry->field_04 = 0;
    entry->field_08 = 0;
    entry->field_0c = 0;
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    Handle handle = {MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer), 0};
    entry->handle = handle;
    return entry;
}
}   // namespace ns_BSTDefaultScrapScatterTable_ctor_UnlinkedTypes_Function

// @f4 0x1427286d0  bscore/bstscraphashmap.h:63
namespace ns_BSTDefaultScrapScatterTable_ctor_UnlinkedTypes_ObjVariable_uint {
void BSTScatterTableBase_ctor_BSFixedString_BSScript_UnlinkedTypes_BSScriptCompiledScriptLoader(void* apThis);

void* BSTDefaultScrapScatterTable_ctor_ObjVariable(void* apThis)
{
	BSTScatterTableBase_ctor_BSFixedString_BSScript_UnlinkedTypes_BSScriptCompiledScriptLoader(apThis);
	return apThis;
}
}   // namespace ns_BSTDefaultScrapScatterTable_ctor_UnlinkedTypes_ObjVariable_uint

// @f4 0x1427286f0  bscore/bstscraphashmap.h:61
namespace ns_BSTDefaultScrapScatterTable_ctor_BSScript_UnlinkedTypes_ObjVariable {
extern char MemoryManager_Instance_cbuffer[];      // cbuffer
extern uint32_t MemoryManager_Instance_uiinitFence;    // uiinitFence
extern uint32_t BSTScatterTableKernel_deadbeef_ObjVariable;    // deadbeef sentinel


class MemoryManager {
public:
    ScrapHeap* GetThreadScrapHeap() throw();
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return *(MemoryManager*)MemoryManager_Instance_cbuffer;
    }
protected:
    static void UpdateInitState(char*, uint32_t*) throw();
};

namespace BSScript { namespace UnlinkedTypes { struct ObjVariable { uint32_t type; uint64_t value; }; } }

template <class K> struct BSTScatterTableDefaultHashPolicy {};
template <class K, class V, class S> struct BSTScatterTableEntry
{
    K key;
    V value;
    BSTScatterTableEntry* next;
};
template <class E> class BSTScatterTableScrapAllocator
{
public:
    BSTScatterTableScrapAllocator() : pHeap(MemoryManager::GetSingleton().GetThreadScrapHeap()) {}
    ScrapHeap* pHeap;
    E* pEntries;
};
template <class K, class V, class S, class H, class A, int N> struct BSTScatterTableTraits
{
    typedef K key_type;
    typedef V mapped_type;
    typedef BSTScatterTableEntry<K, V, S> entry_type;
    typedef A allocator_type;
};

template <class Traits> class BSTScatterTableKernel
{
public:
    typedef typename Traits::entry_type entry_type;
    uint32_t pad00;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    entry_type* pSentinel;

    BSTScatterTableKernel(uint32_t auiSize)
    {
        uint32_t capacity;
        if (auiSize) {
            capacity = 1;
            uint32_t n = 31;
            while (capacity < auiSize) {
                if (n-- == 0)
                    break;
                capacity += capacity;
            }
        } else {
            capacity = 0;
        }
        uiSize = capacity;
        uiFree = capacity;
        pSentinel = (entry_type*)&BSTScatterTableKernel_deadbeef_ObjVariable;
        uiLastFree = capacity;
    }
};

template <class Traits> class BSTScatterTableBase
    : public BSTScatterTableKernel<Traits>, public Traits::allocator_type
{
protected:
    BSTScatterTableBase(uint32_t auiSize) : BSTScatterTableKernel<Traits>(auiSize)
    {
        typename Traits::entry_type* table = auiSize
            ? (typename Traits::entry_type*)this->pHeap->Allocate((size_t)this->uiSize * sizeof(typename Traits::entry_type), 16)
            : 0;
        this->pEntries = table;
        if (auiSize && table) {
            uint32_t count = this->uiSize;
            if (count) {
                do {
                    table->next = 0;
                    ++table;
                } while (--count);
            }
        }
    }
};

template <class K, class V> class BSTDefaultScrapScatterTable
    : public BSTScatterTableBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage,
        BSTScatterTableDefaultHashPolicy<K>,
        BSTScatterTableScrapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> >
{
protected:
    BSTDefaultScrapScatterTable();
};

// src: PC_PDB_2019 0x1427286f0
template <>
BSTDefaultScrapScatterTable<BSFixedString, BSScript::UnlinkedTypes::ObjVariable>::BSTDefaultScrapScatterTable()
    : BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BSScript::UnlinkedTypes::ObjVariable, BSTScatterTableDefaultKVStorage,
        BSTScatterTableDefaultHashPolicy<BSFixedString>,
        BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, BSScript::UnlinkedTypes::ObjVariable, BSTScatterTableDefaultKVStorage> >, 8> >(0)
{
}
}   // namespace ns_BSTDefaultScrapScatterTable_ctor_BSScript_UnlinkedTypes_ObjVariable

// @f4 0x142728750  bscore/bstscraphashmap.h:61
namespace ns_BSTDefaultScrapScatterTable_BSFixedString_BSFixedString_ctor_BSScriptCompiledScriptLoader {
extern const char BSTScatterTableKernel_deadbeef_BSTScatterTableTraits_BSFixedString_BSTScatterTableDefaultKVStorage[];
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(char* storage, int* flag);
uint64_t MemoryManager_GetThreadScrapHeap(char* storage);

struct Handle {
    uint64_t value;
    uint64_t extra;
};

struct Entry {
    int field_00;
    uint32_t field_04;
    uint32_t field_08;
    uint32_t field_0c;
    const void* field_10;
    Handle handle;
};

Entry* BSTDefaultScrapScatterTable_BSFixedString_BSFixedString_ctor_BSScriptCompiledScriptLoader(Entry* entry)
{
    entry->field_10 = BSTScatterTableKernel_deadbeef_BSTScatterTableTraits_BSFixedString_BSTScatterTableDefaultKVStorage;
    entry->field_04 = 0;
    entry->field_08 = 0;
    entry->field_0c = 0;
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    Handle handle = {MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer), 0};
    entry->handle = handle;
    return entry;
}
}   // namespace ns_BSTDefaultScrapScatterTable_BSFixedString_BSFixedString_ctor_BSScriptCompiledScriptLoader

// @f4 0x1427287b0  bscore/bstscraphashmap.h:61
namespace ns_BSTDefaultScrapScatterTable_ctor_ByteCode {
extern const char BSTScatterTableKernel_deadbeef_ByteCode[];
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(char* storage, int* flag);
uint64_t MemoryManager_GetThreadScrapHeap(char* storage);

struct Handle {
    uint64_t value;
    uint64_t extra;
};

struct Entry {
    int field_00;
    uint32_t field_04;
    uint32_t field_08;
    uint32_t field_0c;
    const void* field_10;
    Handle handle;
};

Entry* BSTDefaultScrapScatterTable_ctor_ByteCode(Entry* entry)
{
    entry->field_10 = BSTScatterTableKernel_deadbeef_ByteCode;
    entry->field_04 = 0;
    entry->field_08 = 0;
    entry->field_0c = 0;
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    Handle handle = {MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer), 0};
    entry->handle = handle;
    return entry;
}
}   // namespace ns_BSTDefaultScrapScatterTable_ctor_ByteCode

// @f4 0x142728810  bscore/bsthashmap.h:153
namespace ns_BSTHashMapBase_ctor_BSFixedString_BSScript_UnlinkedTypes_ObjStruct_BSTDefaultScrapScatterTable_uint {
void BSTScatterTableBase_ctor_BSFixedString_BSScript_UnlinkedTypes_ObjStruct_BSScriptCompiledScriptLoader(void*);

void* BSTHashMapBase_ctor_BSFixedString_BSScript_UnlinkedTypes_ObjStruct_BSTDefaultScrapScatterTable_uint(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    BSTScatterTableBase_ctor_BSFixedString_BSScript_UnlinkedTypes_ObjStruct_BSScriptCompiledScriptLoader(ptr);
    return apArg1;
}
}   // namespace ns_BSTHashMapBase_ctor_BSFixedString_BSScript_UnlinkedTypes_ObjStruct_BSTDefaultScrapScatterTable_uint

// @f4 0x142728830  bscore/bsthashmap.h:153
namespace ns_BSTHashMapBase_ctor_BSFixedString_BSScript_UnlinkedTypes_Property_BSTDefaultScrapScatterTable_uint {
void BSTScatterTableBase_ctor_BSFixedString_BSScript_UnlinkedTypes_Property_BSScriptCompiledScriptLoader(void*);

void* BSTHashMapBase_ctor_BSFixedString_BSScript_UnlinkedTypes_Property_BSTDefaultScrapScatterTable_uint(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    BSTScatterTableBase_ctor_BSFixedString_BSScript_UnlinkedTypes_Property_BSScriptCompiledScriptLoader(ptr);
    return apArg1;
}
}   // namespace ns_BSTHashMapBase_ctor_BSFixedString_BSScript_UnlinkedTypes_Property_BSTDefaultScrapScatterTable_uint

// @f4 0x142728850  bscore/bsthashmap.h:153
namespace ns_BSTHashMapBase_ctor_BSFixedString_BSTScrapHashMap_BSScript_UnlinkedTypes_Function_BSTDefaultScrapScatterTable_uint {
// BSTScatterTableBase<...> constructor  // src: PDB 1.10.155
void BSTScatterTableBase_ctor_BSFixedString_BSTScrapHashMap_BSScriptCompiledScriptLoader(void* table, unsigned int baseSize);

// BSTHashMapBase<...>  // src: PDB 1.10.155
struct BSTHashMapBase
{
    char traitsBase[8];
    char table[1]; // BSTDefaultScrapScatterTable<...> at offset 8

    BSTHashMapBase* BSTHashMapBase_ctor_BSFixedString_BSTScrapHashMap_BSScript_UnlinkedTypes_Function_BSTDefaultScrapScatterTable_uint(unsigned int auiBaseSize);
};

BSTHashMapBase* BSTHashMapBase::BSTHashMapBase_ctor_BSFixedString_BSTScrapHashMap_BSScript_UnlinkedTypes_Function_BSTDefaultScrapScatterTable_uint(unsigned int auiBaseSize)
{
    BSTHashMapBase* self = this;
    BSTScatterTableBase_ctor_BSFixedString_BSTScrapHashMap_BSScriptCompiledScriptLoader(&this->table, auiBaseSize);
    return self;
}
}   // namespace ns_BSTHashMapBase_ctor_BSFixedString_BSTScrapHashMap_BSScript_UnlinkedTypes_Function_BSTDefaultScrapScatterTable_uint

// @f4 0x142728870  bscore/bsthashmap.h:151
namespace ns_BSTHashMapBase_ctor_UnlinkedTypes_Function {
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern uint8_t BSTScatterTableKernel_deadbeef_UnlinkedTypes_Function;

void MemoryManager_UpdateInitState(void*, int*);
uint64_t MemoryManager_GetThreadScrapHeap(void*);

// Initializes the object and takes its database handle.
InitObject* BSTHashMapBase_ctor_UnlinkedTypes_Function(InitObject* self)
{
    self->vtable = &BSTScatterTableKernel_deadbeef_UnlinkedTypes_Function;
    self->unk0c = 0;
    self->unk10 = 0;
    self->unk14 = 0;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    DatabaseHandles handles;
    handles.handle = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    handles.unk08 = 0;
    self->handles = handles;
    return self;
}
}   // namespace ns_BSTHashMapBase_ctor_UnlinkedTypes_Function

// @f4 0x1427288d0  bscore/bsthashmap.h:153
namespace ns_BSTHashMapBase_ctor_BSFixedString_BSScript_UnlinkedTypes_ObjVariable_BSTDefaultScrapScatterTable_uint {
void BSTScatterTableBase_ctor_BSFixedString_BSScript_UnlinkedTypes_BSScriptCompiledScriptLoader(void*);

void* BSTHashMapBase_ctor_BSFixedString_BSScript_UnlinkedTypes_ObjVariable_BSTDefaultScrapScatterTable_uint(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    BSTScatterTableBase_ctor_BSFixedString_BSScript_UnlinkedTypes_BSScriptCompiledScriptLoader(ptr);
    return apArg1;
}
}   // namespace ns_BSTHashMapBase_ctor_BSFixedString_BSScript_UnlinkedTypes_ObjVariable_BSTDefaultScrapScatterTable_uint

// @f4 0x1427288f0  bscore/bsthashmap.h:151
namespace ns_BSTHashMapBase_ctor_BSScriptCompiledScriptLoader {
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern uint8_t BSTScatterTableKernel_deadbeef_ObjVariable;

void MemoryManager_UpdateInitState(void*, int*);
uint64_t MemoryManager_GetThreadScrapHeap(void*);

// Initializes the object and takes its database handle.
InitObject* BSTHashMapBase_ctor_BSScriptCompiledScriptLoader(InitObject* self)
{
    self->vtable = &BSTScatterTableKernel_deadbeef_ObjVariable;
    self->unk0c = 0;
    self->unk10 = 0;
    self->unk14 = 0;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    DatabaseHandles handles;
    handles.handle = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    handles.unk08 = 0;
    self->handles = handles;
    return self;
}
}   // namespace ns_BSTHashMapBase_ctor_BSScriptCompiledScriptLoader

// @f4 0x142728950  bscore/bsthashmap.h:153
namespace ns_BSTHashMapBase_ctor_BSFixedString_BSTBTreePolicy_BSTScrapSet_Entry_BSTObjectArenaScrapAlloc_128_0_uint {
void BSTObjectArenaScrapAllocBase_ctor(BlockTree* tree);
TreeBlock* BSTObjectArenaScrapAlloc_Allocate(BlockTree* tree, uint32_t blockSize);

// Sets up an empty tree with one root block.
BlockTree* BSTHashMapBase_ctor_BSFixedString_BSTBTreePolicy_BSTScrapSet_Entry_BSTObjectArenaScrapAlloc_128_0_uint(BlockTree* tree)
{
	BSTObjectArenaScrapAllocBase_ctor(tree);
	tree->depth = 6;
	tree->size = 0;
	tree->root = NULL;
	tree->cursor = NULL;
	TreeBlock* root = BSTObjectArenaScrapAlloc_Allocate(tree, 0x80);
	root->count = 0;
	root->parent = NULL;
	tree->root = root;
	return tree;
}
}   // namespace ns_BSTHashMapBase_ctor_BSFixedString_BSTBTreePolicy_BSTScrapSet_Entry_BSTObjectArenaScrapAlloc_128_0_uint

// @f4 0x1427289a0  bscore/bsthashmap.h:151
namespace ns_BSTHashMapBase_ctor_BSFixedString_BSTDefaultScrapScatterTable {
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern uint8_t BSTScatterTableKernel_deadbeef_BSTScatterTableTraits_BSFixedString_BSTScatterTableDefaultKVStorage;

void MemoryManager_UpdateInitState(void*, int*);
uint64_t MemoryManager_GetThreadScrapHeap(void*);

// Initializes the object and takes its database handle.
InitObject* BSTHashMapBase_ctor_BSFixedString_BSTDefaultScrapScatterTable(InitObject* self)
{
    self->vtable = &BSTScatterTableKernel_deadbeef_BSTScatterTableTraits_BSFixedString_BSTScatterTableDefaultKVStorage;
    self->unk0c = 0;
    self->unk10 = 0;
    self->unk14 = 0;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    DatabaseHandles handles;
    handles.handle = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    handles.unk08 = 0;
    self->handles = handles;
    return self;
}
}   // namespace ns_BSTHashMapBase_ctor_BSFixedString_BSTDefaultScrapScatterTable

// @f4 0x142728a00  bscore/bsthashmap.h:151
namespace ns_BSTHashMapBase_ctor_ByteCode {
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern uint8_t BSTScatterTableKernel_deadbeef_ByteCode;

void MemoryManager_UpdateInitState(void*, int*);
uint64_t MemoryManager_GetThreadScrapHeap(void*);

// Initializes the object and takes its database handle.
InitObject* BSTHashMapBase_ctor_ByteCode(InitObject* self)
{
    self->vtable = &BSTScatterTableKernel_deadbeef_ByteCode;
    self->unk0c = 0;
    self->unk10 = 0;
    self->unk14 = 0;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    DatabaseHandles handles;
    handles.handle = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    handles.unk08 = 0;
    self->handles = handles;
    return self;
}
}   // namespace ns_BSTHashMapBase_ctor_ByteCode

// @f4 0x142728a60  bscore/BSTScatterTable.h:1012
namespace ns_BSTScatterTableBase_ctor_BSFixedString_BSScript_UnlinkedTypes_ObjStruct_BSScriptCompiledScriptLoader {
struct MemoryManager {
    ScrapHeap* GetThreadScrapHeap();
};
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
extern uint32_t BSTScatterTableKernel_deadbeef_ObjStruct;
extern void MemoryManager_UpdateInitState(MemoryManager* mgr, int32_t* initFlag);
extern void* ScrapHeap_Allocate(ScrapHeap* heap, size_t size, uint32_t align);

struct ScrapEntry {
    uint64_t payload[2];
    ScrapEntry* next;
};

struct ScrapStorage {
    ScrapHeap* heap;
    ScrapEntry* entries;

    ScrapStorage() {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        heap = MemoryManager_Instance_cbuffer.GetThreadScrapHeap();
    }
};

struct ScrapTable {
    uint32_t headerFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    void* sentinel;
    ScrapStorage storage;

    void ClearEntries() {
        ScrapEntry* e = storage.entries;
        if (e != 0) {
            for (uint32_t n = capacity; n != 0; --n, ++e) {
                e->next = 0;
            }
        }
    }

    // src: reasoned name (construct BSTScrapHashMap on thread scrap heap, entry stride 0x18)
    ScrapTable(uint32_t initialSize);
};

static inline uint32_t CalcPow2Cap(uint32_t initialSize) {
    uint32_t cap;
    if (initialSize != 0) {
        cap = 1;
        uint32_t shifts = 0x1f;
        while (cap < initialSize && shifts-- != 0) {
            cap += cap;
        }
    } else {
        cap = 0;
    }
    return cap;
}

ScrapTable::ScrapTable(uint32_t auiSize)
    : capacity(CalcPow2Cap(auiSize)),
      freeCount(capacity),
      sentinel(&BSTScatterTableKernel_deadbeef_ObjStruct),
      lastFreeIndex(capacity)
{
    storage.entries = auiSize != 0
        ? static_cast<ScrapEntry*>(ScrapHeap_Allocate(storage.heap, static_cast<size_t>(capacity) * sizeof(ScrapEntry), 0x10))
        : 0;
    if (auiSize != 0) {
        ClearEntries();
    }
}
}   // namespace ns_BSTScatterTableBase_ctor_BSFixedString_BSScript_UnlinkedTypes_ObjStruct_BSScriptCompiledScriptLoader

// @f4 0x142728b50  bscore/BSTScatterTable.h:1012
namespace ns_BSTScatterTableBase_ctor_BSFixedString_BSScript_UnlinkedTypes_Property_BSScriptCompiledScriptLoader {
struct MemoryManager {
    ScrapHeap* GetThreadScrapHeap();
};
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
extern uint32_t BSTScatterTableKernel_deadbeef_Property;
extern void MemoryManager_UpdateInitState(MemoryManager* mgr, int32_t* initFlag);
extern void* ScrapHeap_Allocate(ScrapHeap* heap, size_t size, uint32_t align);

struct ScrapEntry {
    uint64_t payload[2];
    ScrapEntry* next;
};

struct ScrapStorage {
    ScrapHeap* heap;
    ScrapEntry* entries;

    ScrapStorage() {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        heap = MemoryManager_Instance_cbuffer.GetThreadScrapHeap();
    }
};

struct ScrapTable {
    uint32_t headerFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    void* sentinel;
    ScrapStorage storage;

    void ClearEntries() {
        ScrapEntry* e = storage.entries;
        if (e != 0) {
            for (uint32_t n = capacity; n != 0; --n, ++e) {
                e->next = 0;
            }
        }
    }

    // src: reasoned name (construct BSTScrapHashMap on thread scrap heap, entry stride 0x18)
    ScrapTable(uint32_t initialSize);
};

static inline uint32_t CalcPow2Cap(uint32_t initialSize) {
    uint32_t cap;
    if (initialSize != 0) {
        cap = 1;
        uint32_t shifts = 0x1f;
        while (cap < initialSize && shifts-- != 0) {
            cap += cap;
        }
    } else {
        cap = 0;
    }
    return cap;
}

ScrapTable::ScrapTable(uint32_t auiSize)
    : capacity(CalcPow2Cap(auiSize)),
      freeCount(capacity),
      sentinel(&BSTScatterTableKernel_deadbeef_Property),
      lastFreeIndex(capacity)
{
    storage.entries = auiSize != 0
        ? static_cast<ScrapEntry*>(ScrapHeap_Allocate(storage.heap, static_cast<size_t>(capacity) * sizeof(ScrapEntry), 0x10))
        : 0;
    if (auiSize != 0) {
        ClearEntries();
    }
}
}   // namespace ns_BSTScatterTableBase_ctor_BSFixedString_BSScript_UnlinkedTypes_Property_BSScriptCompiledScriptLoader

// @f4 0x142728c40  bscore/BSTScatterTable.h:1012
namespace ns_BSTScatterTableBase_ctor_BSFixedString_BSTScrapHashMap_BSScriptCompiledScriptLoader {
struct MemoryManager {
    ScrapHeap* GetThreadScrapHeap();
};
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
extern uint32_t BSTScatterTableKernel_deadbeef_BSTScrapHashMap_Function;
extern void MemoryManager_UpdateInitState(MemoryManager* mgr, int32_t* initFlag);
extern void* ScrapHeap_Allocate(ScrapHeap* heap, size_t size, uint32_t align);

struct ScrapEntry {
    uint64_t payload[2];
    ScrapEntry* next;
};

struct ScrapStorage {
    ScrapHeap* heap;
    ScrapEntry* entries;

    ScrapStorage() {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        heap = MemoryManager_Instance_cbuffer.GetThreadScrapHeap();
    }
};

struct ScrapTable {
    uint32_t headerFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    void* sentinel;
    ScrapStorage storage;

    void ClearEntries() {
        ScrapEntry* e = storage.entries;
        if (e != 0) {
            for (uint32_t n = capacity; n != 0; --n, ++e) {
                e->next = 0;
            }
        }
    }

    // src: reasoned name (construct BSTScrapHashMap on thread scrap heap, entry stride 0x18)
    ScrapTable(uint32_t initialSize);
};

static inline uint32_t CalcPow2Cap(uint32_t initialSize) {
    uint32_t cap;
    if (initialSize != 0) {
        cap = 1;
        uint32_t shifts = 0x1f;
        while (cap < initialSize && shifts-- != 0) {
            cap += cap;
        }
    } else {
        cap = 0;
    }
    return cap;
}

ScrapTable::ScrapTable(uint32_t auiSize)
    : capacity(CalcPow2Cap(auiSize)),
      freeCount(capacity),
      sentinel(&BSTScatterTableKernel_deadbeef_BSTScrapHashMap_Function),
      lastFreeIndex(capacity)
{
    storage.entries = auiSize != 0
        ? static_cast<ScrapEntry*>(ScrapHeap_Allocate(storage.heap, static_cast<size_t>(capacity) * sizeof(ScrapEntry), 0x10))
        : 0;
    if (auiSize != 0) {
        ClearEntries();
    }
}
}   // namespace ns_BSTScatterTableBase_ctor_BSFixedString_BSTScrapHashMap_BSScriptCompiledScriptLoader

// @f4 0x142728d30  bscore/BSTScatterTable.h:1004
namespace ns_BSTScatterTableBase_ctor_UnlinkedTypes_Function {
extern unsigned char BSTScatterTableKernel_deadbeef_UnlinkedTypes_Function[];
extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;

extern "C" void MemoryManager_UpdateInitState(void* cbuffer, void* initFence);
extern "C" void* MemoryManager_GetThreadScrapHeap(void* cbuffer);

struct ScatterEntry;
struct ScrapHeap;

struct ScatterKernel
{
    char reserved;
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    ScatterEntry* pTerminator;
};

struct ScrapAllocator
{
    ScrapHeap* pThreadScrapHeap;
};

struct BSTScatterTableBase_ctor_UnlinkedTypes_Function : ScatterKernel, ScrapAllocator
{
    ScatterEntry* volatile pTable;

    BSTScatterTableBase_ctor_UnlinkedTypes_Function();
};

// Initializes an empty scatter table with the shared scrap heap.
BSTScatterTableBase_ctor_UnlinkedTypes_Function::BSTScatterTableBase_ctor_UnlinkedTypes_Function()
{
    pTerminator = (ScatterEntry*)BSTScatterTableKernel_deadbeef_UnlinkedTypes_Function;
    uiSize = 0;
    uiFree = 0;
    uiLastFree = 0;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    pThreadScrapHeap = (ScrapHeap*)MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    pTable = nullptr;
}
}   // namespace ns_BSTScatterTableBase_ctor_UnlinkedTypes_Function

// @f4 0x142728d90  bscore/BSTScatterTable.h:1012
namespace ns_BSTScatterTableBase_ctor_BSFixedString_BSScript_UnlinkedTypes_BSScriptCompiledScriptLoader {
struct MemoryManager {
    ScrapHeap* GetThreadScrapHeap();
};
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
extern uint32_t BSTScatterTableKernel_deadbeef_ObjVariable;
extern void MemoryManager_UpdateInitState(MemoryManager* mgr, int32_t* initFlag);
extern void* ScrapHeap_Allocate(ScrapHeap* heap, size_t size, uint32_t align);

struct ScrapEntry {
    uint64_t payload[3];
    ScrapEntry* next;
};

struct ScrapStorage {
    ScrapHeap* heap;
    ScrapEntry* entries;

    ScrapStorage() {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        heap = MemoryManager_Instance_cbuffer.GetThreadScrapHeap();
    }
};

struct ScrapTable {
    uint32_t headerFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    void* sentinel;
    ScrapStorage storage;

    void ClearEntries() {
        ScrapEntry* e = storage.entries;
        if (e != 0) {
            for (uint32_t n = capacity; n != 0; --n, ++e) {
                e->next = 0;
            }
        }
    }

    // src: reasoned name (construct BSTScrapHashMap on thread scrap heap, entry stride 0x20)
    ScrapTable(uint32_t initialSize);
};

static inline uint32_t CalcPow2Cap(uint32_t initialSize) {
    uint32_t cap;
    if (initialSize != 0) {
        cap = 1;
        uint32_t shifts = 0x1f;
        while (cap < initialSize && shifts-- != 0) {
            cap += cap;
        }
    } else {
        cap = 0;
    }
    return cap;
}

ScrapTable::ScrapTable(uint32_t auiSize)
    : capacity(CalcPow2Cap(auiSize)),
      freeCount(capacity),
      sentinel(&BSTScatterTableKernel_deadbeef_ObjVariable),
      lastFreeIndex(capacity)
{
    storage.entries = auiSize != 0
        ? static_cast<ScrapEntry*>(ScrapHeap_Allocate(storage.heap, static_cast<size_t>(capacity) * sizeof(ScrapEntry), 0x10))
        : 0;
    if (auiSize != 0) {
        ClearEntries();
    }
}
}   // namespace ns_BSTScatterTableBase_ctor_BSFixedString_BSScript_UnlinkedTypes_BSScriptCompiledScriptLoader

// @f4 0x142728e80  bscore/BSTScatterTable.h:1004
namespace ns_BSTScatterTableBase_ctor_BSFixedString_BSScript_UnlinkedTypes_BSScriptCompiledScriptLoader_2 {
extern const char BSTScatterTableKernel_deadbeef_ObjVariable[];
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(char* storage, int* flag);
uint64_t MemoryManager_GetThreadScrapHeap(char* storage);

struct Handle {
    uint64_t value;
    uint64_t extra;
};

struct Entry {
    int field_00;
    uint32_t field_04;
    uint32_t field_08;
    uint32_t field_0c;
    const void* field_10;
    Handle handle;
};

Entry* BSTScatterTableBase_ctor_BSFixedString_BSScript_UnlinkedTypes_BSScriptCompiledScriptLoader_2(Entry* entry)
{
    entry->field_10 = BSTScatterTableKernel_deadbeef_ObjVariable;
    entry->field_04 = 0;
    entry->field_08 = 0;
    entry->field_0c = 0;
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    Handle handle = {MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer), 0};
    entry->handle = handle;
    return entry;
}
}   // namespace ns_BSTScatterTableBase_ctor_BSFixedString_BSScript_UnlinkedTypes_BSScriptCompiledScriptLoader_2

// @f4 0x142728ee0  bscore/BSTScatterTable.h:1004
namespace ns_BSTScatterTableBase_ctor_BSFixedString_BSTScatterTableDefaultKVStorage_BSTScatterTableScrapAllocator {
extern const char BSTScatterTableKernel_deadbeef_BSTScatterTableTraits_BSFixedString_BSTScatterTableDefaultKVStorage[];
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(char* storage, int* flag);
uint64_t MemoryManager_GetThreadScrapHeap(char* storage);

struct Handle {
    uint64_t value;
    uint64_t extra;
};

struct Entry {
    int field_00;
    uint32_t field_04;
    uint32_t field_08;
    uint32_t field_0c;
    const void* field_10;
    Handle handle;
};

Entry* BSTScatterTableBase_ctor_BSFixedString_BSTScatterTableDefaultKVStorage_BSTScatterTableScrapAllocator(Entry* entry)
{
    entry->field_10 = BSTScatterTableKernel_deadbeef_BSTScatterTableTraits_BSFixedString_BSTScatterTableDefaultKVStorage;
    entry->field_04 = 0;
    entry->field_08 = 0;
    entry->field_0c = 0;
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    Handle handle = {MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer), 0};
    entry->handle = handle;
    return entry;
}
}   // namespace ns_BSTScatterTableBase_ctor_BSFixedString_BSTScatterTableDefaultKVStorage_BSTScatterTableScrapAllocator

// @f4 0x142728f40  bscore/BSTScatterTable.h:1004
namespace ns_BSTScatterTableBase_ctor_ByteCode {
extern const char BSTScatterTableKernel_deadbeef_ByteCode[];
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(char* storage, int* flag);
uint64_t MemoryManager_GetThreadScrapHeap(char* storage);

struct Handle {
    uint64_t value;
    uint64_t extra;
};

struct Entry {
    int field_00;
    uint32_t field_04;
    uint32_t field_08;
    uint32_t field_0c;
    const void* field_10;
    Handle handle;
};

Entry* BSTScatterTableBase_ctor_ByteCode(Entry* entry)
{
    entry->field_10 = BSTScatterTableKernel_deadbeef_ByteCode;
    entry->field_04 = 0;
    entry->field_08 = 0;
    entry->field_0c = 0;
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    Handle handle = {MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer), 0};
    entry->handle = handle;
    return entry;
}
}   // namespace ns_BSTScatterTableBase_ctor_ByteCode

// @f4 0x142728fa0  bscore/BSTScatterTable.h:1611
namespace ns_BSTScatterTableDefaultKVStorage_BSFixedString_unsigned_char_ctor {
extern "C" {
    void BSFixedString_ctor_2(void* this_ptr);
}

struct BSFixedString {
    uint64_t unk_field_0;
    uint8_t unk_field_8;
};

BSFixedString* BSTScatterTableDefaultKVStorage_BSFixedString_unsigned_char_ctor(BSFixedString* self, void* aKey, const BSFixedString* aValue) {
    BSFixedString_ctor_2(self);
    uint8_t val = static_cast<uint8_t>(aValue->unk_field_0 & 0xFF);
    self->unk_field_8 = val;
    return self;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_BSFixedString_unsigned_char_ctor

// @f4 0x142728fd0  bscore/BSTScatterTable.h:1611
namespace ns_BSTScatterTableDefaultKVStorage_ctor_ObjStruct {
void BSFixedString_ctor_2(void*, void*, void*);

void* BSTScatterTableDefaultKVStorage_ctor_ObjStruct(void* apArg1, void* aKey, void* aValue)
{
    BSFixedString_ctor_2(apArg1, aKey, aValue);
    *(void**)((uint8_t*)apArg1 + 8) = *(void**)(aValue);
    return apArg1;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_ctor_ObjStruct

// @f4 0x142729000  bscore/BSTScatterTable.h:1611
namespace ns_BSTScatterTableDefaultKVStorage_ctor_Property {
void BSFixedString_ctor_2(void*, void*, void*);

void* BSTScatterTableDefaultKVStorage_ctor_Property(void* apArg1, void* aKey, void* aValue)
{
    BSFixedString_ctor_2(apArg1, aKey, aValue);
    *(void**)((uint8_t*)apArg1 + 8) = *(void**)(aValue);
    return apArg1;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_ctor_Property

// @f4 0x142729030  bscore/BSTScatterTable.h:1611
namespace ns_BSTScatterTableDefaultKVStorage_ctor_BSTScrapHashMap_Function {
void BSFixedString_ctor_2(void*, void*, void*);

void* BSTScatterTableDefaultKVStorage_ctor_BSTScrapHashMap_Function(void* apArg1, void* aKey, void* aValue)
{
    BSFixedString_ctor_2(apArg1, aKey, aValue);
    *(void**)((uint8_t*)apArg1 + 8) = *(void**)(aValue);
    return apArg1;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_ctor_BSTScrapHashMap_Function

// @f4 0x142729060  bscore/BSTScatterTable.h:1611
namespace ns_BSTScatterTableDefaultKVStorage_ctor_UnlinkedTypes_Function {
void BSFixedString_ctor_2(void*, void*, void*);

void* BSTScatterTableDefaultKVStorage_ctor_UnlinkedTypes_Function(void* apArg1, void* aKey, void* aValue)
{
    BSFixedString_ctor_2(apArg1, aKey, aValue);
    *(void**)((uint8_t*)apArg1 + 8) = *(void**)(aValue);
    return apArg1;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_ctor_UnlinkedTypes_Function

// @f4 0x142729090  bscore/BSTScatterTable.h:1611
namespace ns_BSTScatterTableDefaultKVStorage_ctor_ObjVariable {
// A BSFixedString holds a pool entry pointer; copying one goes through the engine's copy constructor.
class BSFixedString {
public:
    void* pData;
    BSFixedString(BSFixedString const& aOther);
};

namespace BSScript {
namespace UnlinkedTypes {

struct ObjVariable {
    BSFixedString sType;
    unsigned int uiUserFlags;
    bool bIsConst;
};

} // namespace UnlinkedTypes
} // namespace BSScript

template <class TKey, class TValue>
struct BSTScatterTableDefaultKVStorage {
    TKey Key;
    TValue Value;
    BSTScatterTableDefaultKVStorage(TKey const& aKey, TValue const& aValue);
};

// src: PC_PDB_2019 0x142729090
BSTScatterTableDefaultKVStorage<BSFixedString, BSScript::UnlinkedTypes::ObjVariable>::BSTScatterTableDefaultKVStorage(
    BSFixedString const& aKey,
    BSScript::UnlinkedTypes::ObjVariable const& aValue)
    : Key(aKey), Value(aValue)
{
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_ctor_ObjVariable

// @f4 0x1427290e0  bscore/BSTScatterTable.h:1611
namespace ns_BSTScatterTableDefaultKVStorage_ctor_ByteCode {
struct Object {
    char head[8];
    char value[1];  // 08
};
void BSFixedString_ctor_2(Object* object);
void BSScript_ByteCode_Argument_ctor(void* value, void* source);

// Constructs the object (BSFixedString_ctor_2) with its value at +8 built from the source.
Object* BSTScatterTableDefaultKVStorage_ctor_ByteCode(Object* object, void* aKey, void* aValue)
{
    BSFixedString_ctor_2(object);
    BSScript_ByteCode_Argument_ctor(object->value, aValue);
    return object;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_ctor_ByteCode

// @f4 0x142729110  bscore/BSTScatterTable.h:70
namespace ns_BSTScatterTableEntry_ctor_BSFixedString_uchar {

struct Object
{
    BSFixedString first;
    uint8_t flag;
    uint8_t unknown009[0x7];
    uint64_t value;
};

void BSFixedString_ctor_2(BSFixedString* self, BSFixedString* source);

Object* BSTScatterTableEntry_ctor_BSFixedString_uchar(Object* object, uint64_t apNext, BSFixedString* aKey, const bool& aValue)
{
    BSFixedString_ctor_2(&object->first, aKey);
    object->flag = aValue;
    object->value = apNext;
    return object;
}
}   // namespace ns_BSTScatterTableEntry_ctor_BSFixedString_uchar

// @f4 0x142729150  bscore/BSTScatterTable.h:70
namespace ns_BSTScatterTableEntry_ctor_ObjStruct {
extern "C" {
void BSFixedString_ctor_2(void* dst, const void* src);
}

struct PairItem {
    const char* name;
    uint64_t val;
    uint64_t unk10;

    PairItem* BSTScatterTableEntry_ctor_ObjStruct(uint64_t a, const void* s, const uint64_t& v);
};

PairItem* PairItem::BSTScatterTableEntry_ctor_ObjStruct(uint64_t apNext, const void* aKey, const uint64_t& aValue) {
    BSFixedString_ctor_2(&name, aKey);
    val = aValue;
    unk10 = apNext;
    return this;
}
}   // namespace ns_BSTScatterTableEntry_ctor_ObjStruct

// @f4 0x142729190  bscore/BSTScatterTable.h:70
namespace ns_BSTScatterTableEntry_ctor_Property {
extern "C" {
void BSFixedString_ctor_2(void* dst, const void* src);
}

struct PairItem {
    const char* name;
    uint64_t val;
    uint64_t unk10;

    PairItem* BSTScatterTableEntry_ctor_Property(uint64_t a, const void* s, const uint64_t& v);
};

PairItem* PairItem::BSTScatterTableEntry_ctor_Property(uint64_t apNext, const void* aKey, const uint64_t& aValue) {
    BSFixedString_ctor_2(&name, aKey);
    val = aValue;
    unk10 = apNext;
    return this;
}
}   // namespace ns_BSTScatterTableEntry_ctor_Property

// @f4 0x1427291d0  bscore/BSTScatterTable.h:70
namespace ns_BSTScatterTableEntry_ctor_BSTScrapHashMap_Function {
extern "C" {
void BSFixedString_ctor_2(void* dst, const void* src);
}

struct PairItem {
    const char* name;
    uint64_t val;
    uint64_t unk10;

    PairItem* BSTScatterTableEntry_ctor_BSTScrapHashMap_Function(uint64_t a, const void* s, const uint64_t& v);
};

PairItem* PairItem::BSTScatterTableEntry_ctor_BSTScrapHashMap_Function(uint64_t apNext, const void* aKey, const uint64_t& aValue) {
    BSFixedString_ctor_2(&name, aKey);
    val = aValue;
    unk10 = apNext;
    return this;
}
}   // namespace ns_BSTScatterTableEntry_ctor_BSTScrapHashMap_Function

// @f4 0x142729210  bscore/BSTScatterTable.h:70
namespace ns_BSTScatterTableEntry_ctor_UnlinkedTypes_Function {
extern "C" {
void BSFixedString_ctor_2(void* dst, const void* src);
}

struct PairItem {
    const char* name;
    uint64_t val;
    uint64_t unk10;

    PairItem* BSTScatterTableEntry_ctor_UnlinkedTypes_Function(uint64_t a, const void* s, const uint64_t& v);
};

PairItem* PairItem::BSTScatterTableEntry_ctor_UnlinkedTypes_Function(uint64_t apNext, const void* aKey, const uint64_t& aValue) {
    BSFixedString_ctor_2(&name, aKey);
    val = aValue;
    unk10 = apNext;
    return this;
}
}   // namespace ns_BSTScatterTableEntry_ctor_UnlinkedTypes_Function

// @f4 0x142729250  bscore/BSTScatterTable.h:70
namespace ns_BSTScatterTableEntry_ctor_ObjVariable {
class BSFixedString
{
public:
    BSFixedString(const BSFixedString& arRhs);
    const char* pData;
};

namespace BSScript { namespace UnlinkedTypes {
struct ObjVariable
{
    BSFixedString kName;
    uint32_t uiType;
    bool bFlag;
};
}}


template <class K, class V, class S> class BSTScatterTableEntry
{
public:
    BSTScatterTableEntry(BSTScatterTableEntry* apNext, const K& aKey, const V& aValue);

    K kKey;
    V kValue;
    BSTScatterTableEntry* pNext;
};

// src: PC_PDB_2019 0x142729250
template <class K, class V, class S> BSTScatterTableEntry<K, V, S>::BSTScatterTableEntry(BSTScatterTableEntry* apNext, const K& aKey, const V& aValue)
    : kKey(aKey), kValue(aValue), pNext(apNext)
{
}

template BSTScatterTableEntry<BSFixedString, BSScript::UnlinkedTypes::ObjVariable, BSTScatterTableDefaultKVStorage>::BSTScatterTableEntry(
    BSTScatterTableEntry*, const BSFixedString&, const BSScript::UnlinkedTypes::ObjVariable&);
}   // namespace ns_BSTScatterTableEntry_ctor_ObjVariable

// @f4 0x1427292b0  bscore/BSTScatterTable.h:70
namespace ns_BSTScatterTableEntry_ctor_ByteCode {
extern "C" void BSFixedString_ctor_2(void *guard, void *lock);
extern "C" void BSScript_ByteCode_Argument_ctor(void *payload, void *value);

struct GuardedStub
{
    void *lock;
    void *payload;
    void *unk10;
    void *value;

    // src: reasoned name - arms the guard, initialises the payload beside it and stores the value that belongs to it.
    GuardedStub *Initialise(void *value_, void *lock_, void *payload_);
};

GuardedStub *GuardedStub::Initialise(void *apNext, void *aKey, void *aValue)
{
    BSFixedString_ctor_2(this, aKey);
    BSScript_ByteCode_Argument_ctor(&this->payload, aValue);
    this->value = apNext;
    return this;
}
}   // namespace ns_BSTScatterTableEntry_ctor_ByteCode

// @f4 0x1427294c0  bscore/bstscraphashmap.h:32
namespace ns_BSTScatterTableScrapAllocator_ctor_ObjStruct {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_GetThreadScrapHeap(void*);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTScatterTableScrapAllocator_ctor_ObjStruct(void* apArg1)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* result = MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer);
    *reinterpret_cast<void**>(apArg1) = result;
    return apArg1;
}
}   // namespace ns_BSTScatterTableScrapAllocator_ctor_ObjStruct

// @f4 0x142729500  bscore/bstscraphashmap.h:32
namespace ns_BSTScatterTableScrapAllocator_ctor_Property {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_GetThreadScrapHeap(void*);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTScatterTableScrapAllocator_ctor_Property(void* apArg1)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* result = MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer);
    *reinterpret_cast<void**>(apArg1) = result;
    return apArg1;
}
}   // namespace ns_BSTScatterTableScrapAllocator_ctor_Property

// @f4 0x142729540  bscore/bstscraphashmap.h:32
namespace ns_BSTScatterTableScrapAllocator_ctor_BSTScrapHashMap_Function {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_GetThreadScrapHeap(void*);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTScatterTableScrapAllocator_ctor_BSTScrapHashMap_Function(void* apArg1)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* result = MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer);
    *reinterpret_cast<void**>(apArg1) = result;
    return apArg1;
}
}   // namespace ns_BSTScatterTableScrapAllocator_ctor_BSTScrapHashMap_Function

// @f4 0x142729580  bscore/bstscraphashmap.h:32
namespace ns_BSTScatterTableScrapAllocator_ctor_UnlinkedTypes_Function {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_GetThreadScrapHeap(void*);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTScatterTableScrapAllocator_ctor_UnlinkedTypes_Function(void* apArg1)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* result = MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer);
    *reinterpret_cast<void**>(apArg1) = result;
    return apArg1;
}
}   // namespace ns_BSTScatterTableScrapAllocator_ctor_UnlinkedTypes_Function

// @f4 0x1427295c0  bscore/bstscraphashmap.h:32
namespace ns_BSTScatterTableScrapAllocator_ctor_ObjVariable {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_GetThreadScrapHeap(void*);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTScatterTableScrapAllocator_ctor_ObjVariable(void* apArg1)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* result = MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer);
    *reinterpret_cast<void**>(apArg1) = result;
    return apArg1;
}
}   // namespace ns_BSTScatterTableScrapAllocator_ctor_ObjVariable

// @f4 0x142729600  bscore/bstscraphashmap.h:32
namespace ns_BSTScatterTableScrapAllocator_ctor_ByteCode {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_GetThreadScrapHeap(void*);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTScatterTableScrapAllocator_ctor_ByteCode(void* apArg1)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* result = MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer);
    *reinterpret_cast<void**>(apArg1) = result;
    return apArg1;
}
}   // namespace ns_BSTScatterTableScrapAllocator_ctor_ByteCode

// @f4 0x142729640  bscore/bstscraphashmap.h:83
namespace ns_BSTScrapHashMap_BSFixedString_BSScript_UnlinkedTypes_ObjStruct_ctor_uint {
void BSTScatterTableBase_ctor_BSFixedString_BSScript_UnlinkedTypes_ObjStruct_BSScriptCompiledScriptLoader(void*);

void* BSTScrapHashMap_BSFixedString_BSScript_UnlinkedTypes_ObjStruct_ctor_uint(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    BSTScatterTableBase_ctor_BSFixedString_BSScript_UnlinkedTypes_ObjStruct_BSScriptCompiledScriptLoader(ptr);
    return apArg1;
}
}   // namespace ns_BSTScrapHashMap_BSFixedString_BSScript_UnlinkedTypes_ObjStruct_ctor_uint

// @f4 0x142729660  bscore/bstscraphashmap.h:83
namespace ns_BSTScrapHashMap_BSFixedString_BSScript_UnlinkedTypes_Property_ctor_uint {
void BSTScatterTableBase_ctor_BSFixedString_BSScript_UnlinkedTypes_Property_BSScriptCompiledScriptLoader(void*);

void* BSTScrapHashMap_BSFixedString_BSScript_UnlinkedTypes_Property_ctor_uint(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    BSTScatterTableBase_ctor_BSFixedString_BSScript_UnlinkedTypes_Property_BSScriptCompiledScriptLoader(ptr);
    return apArg1;
}
}   // namespace ns_BSTScrapHashMap_BSFixedString_BSScript_UnlinkedTypes_Property_ctor_uint

// @f4 0x142729680  bscore/bstscraphashmap.h:83
namespace ns_BSTScrapHashMap_ctor_UnlinkedTypes_Function_uint {
void BSTScatterTableBase_ctor_BSFixedString_BSTScrapHashMap_BSScriptCompiledScriptLoader(void*);

void* BSTScrapHashMap_ctor_UnlinkedTypes_Function_uint(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    BSTScatterTableBase_ctor_BSFixedString_BSTScrapHashMap_BSScriptCompiledScriptLoader(ptr);
    return apArg1;
}
}   // namespace ns_BSTScrapHashMap_ctor_UnlinkedTypes_Function_uint

// @f4 0x1427296a0  bscore/bstscraphashmap.h:81
namespace ns_BSTScrapHashMap_BSFixedString_BSScript_UnlinkedTypes_Function_ctor {
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern uint8_t BSTScatterTableKernel_deadbeef_UnlinkedTypes_Function;

void MemoryManager_UpdateInitState(void*, int*);
uint64_t MemoryManager_GetThreadScrapHeap(void*);

// Initializes the object and takes its database handle.
InitObject* BSTScrapHashMap_BSFixedString_BSScript_UnlinkedTypes_Function_ctor(InitObject* self)
{
    self->vtable = &BSTScatterTableKernel_deadbeef_UnlinkedTypes_Function;
    self->unk0c = 0;
    self->unk10 = 0;
    self->unk14 = 0;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    DatabaseHandles handles;
    handles.handle = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    handles.unk08 = 0;
    self->handles = handles;
    return self;
}
}   // namespace ns_BSTScrapHashMap_BSFixedString_BSScript_UnlinkedTypes_Function_ctor

// @f4 0x142729700  bscore/bstscraphashmap.h:83
namespace ns_BSTScrapHashMap_BSFixedString_BSScript_UnlinkedTypes_ObjVariable_ctor_uint {
void BSTScatterTableBase_ctor_BSFixedString_BSScript_UnlinkedTypes_BSScriptCompiledScriptLoader(void*);

void* BSTScrapHashMap_BSFixedString_BSScript_UnlinkedTypes_ObjVariable_ctor_uint(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    BSTScatterTableBase_ctor_BSFixedString_BSScript_UnlinkedTypes_BSScriptCompiledScriptLoader(ptr);
    return apArg1;
}
}   // namespace ns_BSTScrapHashMap_BSFixedString_BSScript_UnlinkedTypes_ObjVariable_ctor_uint

// @f4 0x142729720  bscore/bstscraphashmap.h:81
namespace ns_BSTScrapHashMap_BSFixedString_BSScript_UnlinkedTypes_ObjVariable_ctor_BSScriptCompiledScriptLoader {
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern uint8_t BSTScatterTableKernel_deadbeef_ObjVariable;

void MemoryManager_UpdateInitState(void*, int*);
uint64_t MemoryManager_GetThreadScrapHeap(void*);

// Initializes the object and takes its database handle.
InitObject* BSTScrapHashMap_BSFixedString_BSScript_UnlinkedTypes_ObjVariable_ctor_BSScriptCompiledScriptLoader(InitObject* self)
{
    self->vtable = &BSTScatterTableKernel_deadbeef_ObjVariable;
    self->unk0c = 0;
    self->unk10 = 0;
    self->unk14 = 0;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    DatabaseHandles handles;
    handles.handle = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    handles.unk08 = 0;
    self->handles = handles;
    return self;
}
}   // namespace ns_BSTScrapHashMap_BSFixedString_BSScript_UnlinkedTypes_ObjVariable_ctor_BSScriptCompiledScriptLoader

// @f4 0x142729780  bscore/bstscraphashmap.h:81
namespace ns_BSTScrapHashMap_BSFixedString_BSFixedString_ctor_BSScriptCompiledScriptLoader {
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern uint8_t BSTScatterTableKernel_deadbeef_BSTScatterTableTraits_BSFixedString_BSTScatterTableDefaultKVStorage;

void MemoryManager_UpdateInitState(void*, int*);
uint64_t MemoryManager_GetThreadScrapHeap(void*);

// Initializes the object and takes its database handle.
InitObject* BSTScrapHashMap_BSFixedString_BSFixedString_ctor_BSScriptCompiledScriptLoader(InitObject* self)
{
    self->vtable = &BSTScatterTableKernel_deadbeef_BSTScatterTableTraits_BSFixedString_BSTScatterTableDefaultKVStorage;
    self->unk0c = 0;
    self->unk10 = 0;
    self->unk14 = 0;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    DatabaseHandles handles;
    handles.handle = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    handles.unk08 = 0;
    self->handles = handles;
    return self;
}
}   // namespace ns_BSTScrapHashMap_BSFixedString_BSFixedString_ctor_BSScriptCompiledScriptLoader

// @f4 0x1427297e0  bscore/bstscraphashmap.h:81
namespace ns_BSTScrapHashMap_BSFixedString_BSScript_ByteCode_Argument_ctor {
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern uint8_t BSTScatterTableKernel_deadbeef_ByteCode;

void MemoryManager_UpdateInitState(void*, int*);
uint64_t MemoryManager_GetThreadScrapHeap(void*);

// Initializes the object and takes its database handle.
InitObject* BSTScrapHashMap_BSFixedString_BSScript_ByteCode_Argument_ctor(InitObject* self)
{
    self->vtable = &BSTScatterTableKernel_deadbeef_ByteCode;
    self->unk0c = 0;
    self->unk10 = 0;
    self->unk14 = 0;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    DatabaseHandles handles;
    handles.handle = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    handles.unk08 = 0;
    self->handles = handles;
    return self;
}
}   // namespace ns_BSTScrapHashMap_BSFixedString_BSScript_ByteCode_Argument_ctor

// @f4 0x142729840  bscore/bstscrapset.h:49
namespace ns_BSTScrapSet_BSFixedString_ctor_uint {
void BSTObjectArenaScrapAllocBase_ctor(BlockTree* tree);
TreeBlock* BSTObjectArenaScrapAlloc_Allocate(BlockTree* tree, uint32_t blockSize);

// Sets up an empty tree with one root block.
BlockTree* BSTScrapSet_BSFixedString_ctor_uint(BlockTree* tree)
{
	BSTObjectArenaScrapAllocBase_ctor(tree);
	tree->depth = 6;
	tree->size = 0;
	tree->root = NULL;
	tree->cursor = NULL;
	TreeBlock* root = BSTObjectArenaScrapAlloc_Allocate(tree, 0x80);
	root->count = 0;
	root->parent = NULL;
	tree->root = root;
	return tree;
}
}   // namespace ns_BSTScrapSet_BSFixedString_ctor_uint

// @f4 0x1427298b0  bsscript/BSScriptErrorLogger.h:159
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_0ea3f818_ctor {
extern void* BSScript_Internal_CachedErrorMessageImpl_lambda_0ea3f818_vftable[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor(void* apMember);

void** BSScript_Internal_CachedErrorMessageImpl_lambda_0ea3f818_ctor(void** apThis, void* aFunctor)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = aFunctor;
	*apThis = BSScript_Internal_CachedErrorMessageImpl_lambda_0ea3f818_vftable;
	BSFixedString_ctor(apThis + 2);
	return apThis;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_0ea3f818_ctor

// @f4 0x1427298f0  bsscript/BSScriptErrorLogger.h:159
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_17f62e19_ctor {
extern void* BSScript_Internal_CachedErrorMessageImpl_lambda_17f62e19_vftable[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor(void* apMember);

void** BSScript_Internal_CachedErrorMessageImpl_lambda_17f62e19_ctor(void** apThis, void* aFunctor)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = aFunctor;
	*apThis = BSScript_Internal_CachedErrorMessageImpl_lambda_17f62e19_vftable;
	BSFixedString_ctor(apThis + 2);
	return apThis;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_17f62e19_ctor

// @f4 0x142729930  bsscript/BSScriptErrorLogger.h:159
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_23f83189_ctor {
extern void* BSScript_Internal_CachedErrorMessageImpl_lambda_23f83189_vftable[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor(void* apMember);

void** BSScript_Internal_CachedErrorMessageImpl_lambda_23f83189_ctor(void** apThis, void* aFunctor)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = aFunctor;
	*apThis = BSScript_Internal_CachedErrorMessageImpl_lambda_23f83189_vftable;
	BSFixedString_ctor(apThis + 2);
	return apThis;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_23f83189_ctor

// @f4 0x142729970  bsscript/BSScriptErrorLogger.h:159
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_2581fa4f_ctor {
extern void* BSScript_Internal_CachedErrorMessageImpl_lambda_2581fa4f_vftable[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor(void* apMember);

void** BSScript_Internal_CachedErrorMessageImpl_lambda_2581fa4f_ctor(void** apThis, void* aFunctor)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = aFunctor;
	*apThis = BSScript_Internal_CachedErrorMessageImpl_lambda_2581fa4f_vftable;
	BSFixedString_ctor(apThis + 2);
	return apThis;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_2581fa4f_ctor

// @f4 0x1427299b0  bsscript/BSScriptErrorLogger.h:159
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_2f1b5f21_ctor {
extern void* BSScript_Internal_CachedErrorMessageImpl_lambda_2f1b5f21_vftable[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor(void* apMember);

void** BSScript_Internal_CachedErrorMessageImpl_lambda_2f1b5f21_ctor(void** apThis, void* aFunctor)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = aFunctor;
	*apThis = BSScript_Internal_CachedErrorMessageImpl_lambda_2f1b5f21_vftable;
	BSFixedString_ctor(apThis + 2);
	return apThis;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_2f1b5f21_ctor

// @f4 0x1427299f0  bsscript/BSScriptErrorLogger.h:159
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_48fabceb_ctor {
extern void* BSScript_Internal_CachedErrorMessageImpl_lambda_48fabceb_vftable[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor(void* apMember);

void** BSScript_Internal_CachedErrorMessageImpl_lambda_48fabceb_ctor(void** apThis, void* aFunctor)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = aFunctor;
	*apThis = BSScript_Internal_CachedErrorMessageImpl_lambda_48fabceb_vftable;
	BSFixedString_ctor(apThis + 2);
	return apThis;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_48fabceb_ctor

// @f4 0x142729a30  bsscript/BSScriptErrorLogger.h:159
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_495adafd_ctor {
extern void* BSScript_Internal_CachedErrorMessageImpl_lambda_495adafd_vftable[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor(void* apMember);

void** BSScript_Internal_CachedErrorMessageImpl_lambda_495adafd_ctor(void** apThis, void* aFunctor)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = aFunctor;
	*apThis = BSScript_Internal_CachedErrorMessageImpl_lambda_495adafd_vftable;
	BSFixedString_ctor(apThis + 2);
	return apThis;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_495adafd_ctor

// @f4 0x142729a70  bsscript/BSScriptErrorLogger.h:159
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_4d2c9b90_ctor {
extern void* BSScript_Internal_CachedErrorMessageImpl_lambda_4d2c9b90_vftable[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor(void* apMember);

void** BSScript_Internal_CachedErrorMessageImpl_lambda_4d2c9b90_ctor(void** apThis, void* aFunctor)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = aFunctor;
	*apThis = BSScript_Internal_CachedErrorMessageImpl_lambda_4d2c9b90_vftable;
	BSFixedString_ctor(apThis + 2);
	return apThis;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_4d2c9b90_ctor

// @f4 0x142729ab0  bsscript/BSScriptErrorLogger.h:159
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_53122849_ctor {
extern void* BSScript_Internal_CachedErrorMessageImpl_lambda_53122849_vftable[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor(void* apMember);

void** BSScript_Internal_CachedErrorMessageImpl_lambda_53122849_ctor(void** apThis, void* aFunctor)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = aFunctor;
	*apThis = BSScript_Internal_CachedErrorMessageImpl_lambda_53122849_vftable;
	BSFixedString_ctor(apThis + 2);
	return apThis;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_53122849_ctor

// @f4 0x142729af0  bsscript/BSScriptErrorLogger.h:159
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_67b458e3_ctor {
extern void* BSScript_Internal_CachedErrorMessageImpl_lambda_67b458e3_vftable[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor(void* apMember);

void** BSScript_Internal_CachedErrorMessageImpl_lambda_67b458e3_ctor(void** apThis, void* aFunctor)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = aFunctor;
	*apThis = BSScript_Internal_CachedErrorMessageImpl_lambda_67b458e3_vftable;
	BSFixedString_ctor(apThis + 2);
	return apThis;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_67b458e3_ctor

// @f4 0x142729b30  bsscript/BSScriptErrorLogger.h:159
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_6d057e03_ctor {
extern void* BSScript_Internal_CachedErrorMessageImpl_lambda_6d057e03_vftable[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor(void* apMember);

void** BSScript_Internal_CachedErrorMessageImpl_lambda_6d057e03_ctor(void** apThis, void* aFunctor)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = aFunctor;
	*apThis = BSScript_Internal_CachedErrorMessageImpl_lambda_6d057e03_vftable;
	BSFixedString_ctor(apThis + 2);
	return apThis;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_6d057e03_ctor

// @f4 0x142729b70  bsscript/BSScriptErrorLogger.h:159
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_6d40ed7e_ctor {
extern void* BSScript_Internal_CachedErrorMessageImpl_lambda_6d40ed7e_vftable[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor(void* apMember);

void** BSScript_Internal_CachedErrorMessageImpl_lambda_6d40ed7e_ctor(void** apThis, void* aFunctor)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = aFunctor;
	*apThis = BSScript_Internal_CachedErrorMessageImpl_lambda_6d40ed7e_vftable;
	BSFixedString_ctor(apThis + 2);
	return apThis;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_6d40ed7e_ctor

// @f4 0x142729bb0  bsscript/BSScriptErrorLogger.h:159
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_71bc88c4_ctor {
// Data and helpers bound by address in the executable.
extern "C" {
void BSScript_ICachedErrorMessage_ctor(void* self);
void BSFixedString_ctor(void* self);
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_71bc88c4_vftable;
}

// CachedErrorMessageImpl<lambda>:: layout.  src: RTTI
struct CachedErrorImpl {
    void* vfptr;
    void* context;
    void* message;
};

// Constructs the cached-error implementation chosen for this lambda.  // src: RTTI
void* CachedErrorMessageImpl_CachedErrorMessageImpl(CachedErrorImpl* self, void* aFunctor)
{
    CachedErrorImpl* p = self;
    void* ctx = aFunctor;
    BSScript_ICachedErrorMessage_ctor(p);
    p->vfptr = &BSScript_Internal_CachedErrorMessageImpl_lambda_71bc88c4_vftable;
    p->context = ctx;
    BSFixedString_ctor(&p->message);
    return p;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_71bc88c4_ctor

// @f4 0x142729bf0  bsscript/BSScriptErrorLogger.h:159
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_73eb13ee_ctor {
extern void* BSScript_Internal_CachedErrorMessageImpl_lambda_73eb13ee_vftable[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor(void* apMember);

void** BSScript_Internal_CachedErrorMessageImpl_lambda_73eb13ee_ctor(void** apThis, void* aFunctor)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = aFunctor;
	*apThis = BSScript_Internal_CachedErrorMessageImpl_lambda_73eb13ee_vftable;
	BSFixedString_ctor(apThis + 2);
	return apThis;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_73eb13ee_ctor

// @f4 0x142729c30  bsscript/BSScriptErrorLogger.h:159
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_7ebb8ff6_ctor {
extern void* BSScript_Internal_CachedErrorMessageImpl_lambda_7ebb8ff6_vftable[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor(void* apMember);

void** BSScript_Internal_CachedErrorMessageImpl_lambda_7ebb8ff6_ctor(void** apThis, void* aFunctor)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = aFunctor;
	*apThis = BSScript_Internal_CachedErrorMessageImpl_lambda_7ebb8ff6_vftable;
	BSFixedString_ctor(apThis + 2);
	return apThis;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_7ebb8ff6_ctor

// @f4 0x142729c70  bsscript/BSScriptErrorLogger.h:159
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_8e0f4ac9_ctor {
extern void* BSScript_Internal_CachedErrorMessageImpl_lambda_8e0f4ac9_vftable[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor(void* apMember);

void** BSScript_Internal_CachedErrorMessageImpl_lambda_8e0f4ac9_ctor(void** apThis, void* aFunctor)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = aFunctor;
	*apThis = BSScript_Internal_CachedErrorMessageImpl_lambda_8e0f4ac9_vftable;
	BSFixedString_ctor(apThis + 2);
	return apThis;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_8e0f4ac9_ctor

// @f4 0x142729cb0  bsscript/BSScriptErrorLogger.h:159
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_ad73c806_ctor {
extern void* BSScript_Internal_CachedErrorMessageImpl_lambda_ad73c806_vftable[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor(void* apMember);

void** BSScript_Internal_CachedErrorMessageImpl_lambda_ad73c806_ctor(void** apThis, void* aFunctor)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = aFunctor;
	*apThis = BSScript_Internal_CachedErrorMessageImpl_lambda_ad73c806_vftable;
	BSFixedString_ctor(apThis + 2);
	return apThis;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_ad73c806_ctor

// @f4 0x142729cf0  bsscript/BSScriptErrorLogger.h:159
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_b541d196_ctor {
extern void* BSScript_Internal_CachedErrorMessageImpl_lambda_b541d196_vftable[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor(void* apMember);

void** BSScript_Internal_CachedErrorMessageImpl_lambda_b541d196_ctor(void** apThis, void* aFunctor)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = aFunctor;
	*apThis = BSScript_Internal_CachedErrorMessageImpl_lambda_b541d196_vftable;
	BSFixedString_ctor(apThis + 2);
	return apThis;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_b541d196_ctor

// @f4 0x142729d30  bsscript/BSScriptErrorLogger.h:159
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_c5582e3d_ctor {
extern void* BSScript_Internal_CachedErrorMessageImpl_lambda_c5582e3d_vftable[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor(void* apMember);

void** BSScript_Internal_CachedErrorMessageImpl_lambda_c5582e3d_ctor(void** apThis, void* aFunctor)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = aFunctor;
	*apThis = BSScript_Internal_CachedErrorMessageImpl_lambda_c5582e3d_vftable;
	BSFixedString_ctor(apThis + 2);
	return apThis;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_c5582e3d_ctor

// @f4 0x142729d70  bsscript/BSScriptErrorLogger.h:159
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_c7ee88db_ctor {
extern void* BSScript_Internal_CachedErrorMessageImpl_lambda_c7ee88db_vftable[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor(void* apMember);

void** BSScript_Internal_CachedErrorMessageImpl_lambda_c7ee88db_ctor(void** apThis, void* aFunctor)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = aFunctor;
	*apThis = BSScript_Internal_CachedErrorMessageImpl_lambda_c7ee88db_vftable;
	BSFixedString_ctor(apThis + 2);
	return apThis;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_c7ee88db_ctor

// @f4 0x142729db0  bsscript/BSScriptErrorLogger.h:159
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_de202769_ctor {
extern void* BSScript_Internal_CachedErrorMessageImpl_lambda_de202769_vftable[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor(void* apMember);

void** BSScript_Internal_CachedErrorMessageImpl_lambda_de202769_ctor(void** apThis, void* aFunctor)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = aFunctor;
	*apThis = BSScript_Internal_CachedErrorMessageImpl_lambda_de202769_vftable;
	BSFixedString_ctor(apThis + 2);
	return apThis;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_de202769_ctor

// @f4 0x142729df0  bsscript/BSScriptErrorLogger.h:159
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_eb086da3_ctor {
extern void* BSScript_Internal_CachedErrorMessageImpl_lambda_eb086da3_vftable[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor(void* apMember);

void** BSScript_Internal_CachedErrorMessageImpl_lambda_eb086da3_ctor(void** apThis, void* aFunctor)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = aFunctor;
	*apThis = BSScript_Internal_CachedErrorMessageImpl_lambda_eb086da3_vftable;
	BSFixedString_ctor(apThis + 2);
	return apThis;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_eb086da3_ctor

// @f4 0x142729e30  bsscript/BSScriptErrorLogger.h:159
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_eca80361_ctor {
extern void* BSScript_Internal_CachedErrorMessageImpl_lambda_eca80361_vftable[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor(void* apMember);

void** BSScript_Internal_CachedErrorMessageImpl_lambda_eca80361_ctor(void** apThis, void* aFunctor)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = aFunctor;
	*apThis = BSScript_Internal_CachedErrorMessageImpl_lambda_eca80361_vftable;
	BSFixedString_ctor(apThis + 2);
	return apThis;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_eca80361_ctor

// @f4 0x142729e70  bsscript/BSScriptErrorLogger.h:159
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_f393b1d3_ctor {

// The implementation object: its vtable, the context and the member.  src: reasoned name
struct MessageImpl {
    void* vtbl;             // 0x00
    void* field08;          // 0x08
    BSFixedString member;   // 0x10
};

extern "C" void BSScript_ICachedErrorMessage_ctor(MessageImpl* self);
extern "C" void* BSScript_Internal_CachedErrorMessageImpl_lambda_f393b1d3_vftable;  // ??_7CachedErrorMessageImpl<lambda_f393b1d3...>
extern "C" void BSFixedString_ctor(BSFixedString* member);

// Builds the implementation object: base constructor, context, vtable and member.
// src: RTTI (CachedErrorMessageImpl)
MessageImpl* MakeCachedErrorMessageImpl(MessageImpl* self, void* aFunctor)
{
    BSScript_ICachedErrorMessage_ctor(self);
    self->field08 = aFunctor;
    self->vtbl = &BSScript_Internal_CachedErrorMessageImpl_lambda_f393b1d3_vftable;
    BSFixedString_ctor(&self->member);
    return self;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_f393b1d3_ctor

// @f4 0x142729eb0  bsscript/BSScriptByteCode.h:196
namespace ns_BSScript_ByteCode_Argument_ctor_BSScriptCompiledScriptLoader {
class BSFixedString
{
public:
    BSFixedString(const BSFixedString& arOther) throw();
    const char* pData;
};

namespace BSScript { namespace ByteCode {

class Argument
{
public:
    enum Type { kNone = 0, kString = 1, kIdentifier = 2, kInt = 3, kFloat = 4, kBool = 5, kLocal = 6, kNull = 7, kVarName = 8 };

    Argument(const Argument& arOther);

    Type kType;                         // 0x00
    int& iVal() { return *(int*)cValBuffer; }
    int iVal() const { return *(const int*)cValBuffer; }
    char cValBuffer[8];
};

// src: PC_PDB_2019 0x142729eb0
Argument::Argument(const Argument& arOther)
{
    kType = arOther.kType;
    memset(cValBuffer, 0, sizeof(cValBuffer));
    switch (kType)
    {
    case kString:
    case kIdentifier:
    case kVarName:
        new (cValBuffer) BSFixedString(*(const BSFixedString*)arOther.cValBuffer);
        break;
    case kNone:
    case kInt:
    case kFloat:
    case kBool:
    case kLocal:
    case kNull:
        iVal() = arOther.iVal();
        break;
    }
}

}}
}   // namespace ns_BSScript_ByteCode_Argument_ctor_BSScriptCompiledScriptLoader

// @f4 0x142729f70  bsscript/BSScriptUnlinkedTypes.h:404
namespace ns_BSScript_UnlinkedTypes_FunctionDebugInfo_ctor {
struct FunctionDebugInfo;

struct FunctionDebugInfo
{
	unsigned int eFunctionType;
	char pad04[0x4];
	Member8_Object k8;
	Member10_Object k10;
	Member18_Object k18;
	unsigned __int64 InstructionLineNumberA_pScrapHeap;
	unsigned __int64 InstructionLineNumberA_pBuffer;
	unsigned int InstructionLineNumberA_uiAllocSize;
	char pad34[0x4];
	Member38_Object k38;
};

void BSFixedString_ctor(void*);
void BSTArrayBase_ctor(void*);

FunctionDebugInfo* BSScript_UnlinkedTypes_FunctionDebugInfo_ctor(FunctionDebugInfo* apThis)
{
	apThis->eFunctionType = 0;
	BSFixedString_ctor(&apThis->k8);
	BSFixedString_ctor(&apThis->k10);
	BSFixedString_ctor(&apThis->k18);
	apThis->InstructionLineNumberA_pScrapHeap = 0;
	apThis->InstructionLineNumberA_pBuffer = 0;
	apThis->InstructionLineNumberA_uiAllocSize = 0;
	BSTArrayBase_ctor(&apThis->k38);
	return apThis;
}
}   // namespace ns_BSScript_UnlinkedTypes_FunctionDebugInfo_ctor

// @f4 0x142729ff0
namespace ns_BSScript_UnlinkedTypes_ObjStruct_ctor {
class ScrapHeap;
extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;
class MemoryManager {
public:
    static MemoryManager& GetSingleton() { if(MemoryManager_Instance_uiinitFence!=2) UpdateInitState(MemoryManager_Instance_cbuffer,&MemoryManager_Instance_uiinitFence);return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer); }
    ScrapHeap* GetThreadScrapHeap();
protected: static void UpdateInitState(char*,unsigned int*);
};
namespace BSScript {namespace UnlinkedTypes {class ObjVariable;} namespace ByteCode {class Argument;}}
extern char BSTScatterTableKernel_deadbeef_ObjVariable[],BSTScatterTableKernel_deadbeef_ByteCode[],BSTScatterTableKernel_deadbeef_BSTScatterTableTraits_BSFixedString_BSTScatterTableDefaultKVStorage[];
template<class K,class V> struct ScrapMapTerminator;
template<> struct ScrapMapTerminator<BSFixedString,BSScript::UnlinkedTypes::ObjVariable> {static const void* Get(){return BSTScatterTableKernel_deadbeef_ObjVariable;}};
template<> struct ScrapMapTerminator<BSFixedString,BSScript::ByteCode::Argument> {static const void* Get(){return BSTScatterTableKernel_deadbeef_ByteCode;}};
template<> struct ScrapMapTerminator<BSFixedString,BSFixedString> {static const void* Get(){return BSTScatterTableKernel_deadbeef_BSTScatterTableTraits_BSFixedString_BSTScatterTableDefaultKVStorage;}};
class ScrapMapAllocator { public: ScrapMapAllocator():pHeap(MemoryManager::GetSingleton().GetThreadScrapHeap()){} ScrapHeap* pHeap; };
template<class K,class V> class BSTScrapHashMap {
public:
    BSTScrapHashMap():uiSize(0),uiFree(0),uiLastFree(0),pTerminator(ScrapMapTerminator<K,V>::Get()),pTable(0) {}
    unsigned char traits[12];
    unsigned int uiSize,uiFree,uiLastFree;
    const void* pTerminator;
    ScrapMapAllocator allocator;
    void* pTable;
};
namespace BSScript { namespace UnlinkedTypes {
struct ObjStruct {
    ObjStruct();
    BSTScrapHashMap<BSFixedString,ObjVariable> Variables;
    BSTScrapHashMap<BSFixedString,ByteCode::Argument> InitialValues;
    BSTScrapHashMap<BSFixedString,BSFixedString> DocStrings;
};
// src: PC_PDB_2019 0x142729ff0
ObjStruct::ObjStruct() {}
}}


}   // namespace ns_BSScript_UnlinkedTypes_ObjStruct_ctor

// @f4 0x14272a0e0
namespace ns_BSScript_UnlinkedTypes_ObjVariable_ctor_BSScriptCompiledScriptLoader {
void BSFixedString_ctor_2(void*, void*);

void* BSScript_UnlinkedTypes_ObjVariable_ctor_BSScriptCompiledScriptLoader(void* apArg1, void* apArg2)
{
    BSFixedString_ctor_2(apArg1, apArg2);
    int value = *(int*)((uint8_t*)apArg2 + 8);
    *(int*)((uint8_t*)apArg1 + 8) = value;
    uint8_t flag = *(uint8_t*)((uint8_t*)apArg2 + 0xc);
    *(uint8_t*)((uint8_t*)apArg1 + 0xc) = flag;
    return apArg1;
}
}   // namespace ns_BSScript_UnlinkedTypes_ObjVariable_ctor_BSScriptCompiledScriptLoader

// @f4 0x14272a110  bsscript/BSScriptUnlinkedTypes.h:367
namespace ns_BSScript_UnlinkedTypes_ObjVariable_ctor_BSScriptCompiledScriptLoader_2 {
extern "C" {
    void BSFixedString_ctor(void* param);
}

struct ObjVariable {
    uint64_t sType;
    uint32_t uiUserFlags;
    uint8_t bIsConst;
};

ObjVariable* BSScript_UnlinkedTypes_ObjVariable_ctor_BSScriptCompiledScriptLoader_2(ObjVariable* self) {
    BSFixedString_ctor(self);
    self->uiUserFlags = 0;
    self->bIsConst = 0;
    return self;
}
}   // namespace ns_BSScript_UnlinkedTypes_ObjVariable_ctor_BSScriptCompiledScriptLoader_2

// @f4 0x14272a140  bsscript/BSScriptUnlinkedTypes.h:347
namespace ns_BSScript_UnlinkedTypes_Property_ctor {

struct Property
{
    uint32_t ePermissions;
    BSFixedString sType;
    void* pGetFunction;
    void* pSetFunction;
    BSFixedString sAutoVar;
    BSFixedString sDocString;
    uint32_t uiUserFlags;

    Property* BSScript_UnlinkedTypes_Property_ctor();
};

extern BSFixedString BSFixedString_QEmptyString_empty;
extern uint32_t BSFixedString_QEmptyString_local_static_guard;

void BSFixedString_ctor(BSFixedString* name);
void BSFixedString_ctor_char(BSFixedString* name, const char* text);
void BSFixedString_ctor_2(BSFixedString* name, const BSFixedString& source);
void atexit_BSFixedString_QEmptyString_empty();
int atexit_atonexit(void (*cleanup)());

Property* Property::BSScript_UnlinkedTypes_Property_ctor()
{
    ePermissions = 3;
    BSFixedString_ctor(&sType);
    pGetFunction = 0;
    pSetFunction = 0;
    BSFixedString_ctor(&sAutoVar);

    if (!(BSFixedString_QEmptyString_local_static_guard & 1))
    {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, "");
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty);
    }

    BSFixedString_ctor_2(&sDocString, BSFixedString_QEmptyString_empty);
    uiUserFlags = 0;
    return this;
}
}   // namespace ns_BSScript_UnlinkedTypes_Property_ctor

// @f4 0x14272a1d0  bsscript/BSScriptUnlinkedTypes.h:438
namespace ns_BSScript_UnlinkedTypes_PropertyGroupInfo_ctor {
// Scrap-heap block of the array below: the heap, its block and the block's size.  src: PDB 1.10.155
struct ScrapHeap;
// Array that allocates from the scrap heap.  src: PDB 1.10.155
template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
};

void BSFixedString_ctor(BSFixedString* self);
void BSTArrayBase_ctor(uint32_t* count);  // BSTArrayBase::BSTArrayBase

namespace BSScript {
namespace UnlinkedTypes {

// One named group of property descriptions of a compiled script; the loader fills the names and flags
// while reading the group's byte code.  src: PDB 1.10.155
struct PropertyGroupInfo {
    PropertyGroupInfo();

    BSFixedString sObjName;
    BSFixedString sGroupName;
    BSFixedString sDocString;
    uint32_t uiUserFlags;
    BSScrapArray<BSFixedString> PropertyNamesA;
};

// Starts empty: three empty names, no user flags, an unallocated, empty property-name array.
PropertyGroupInfo::PropertyGroupInfo()
{
    BSFixedString_ctor(&sObjName);
    BSFixedString_ctor(&sGroupName);
    BSFixedString_ctor(&sDocString);
    uiUserFlags = 0;
    PropertyNamesA.heap = 0;
    PropertyNamesA.data = 0;
    PropertyNamesA.capacity = 0;
    BSTArrayBase_ctor(&PropertyNamesA.size);
}

}  // namespace UnlinkedTypes
}  // namespace BSScript
}   // namespace ns_BSScript_UnlinkedTypes_PropertyGroupInfo_ctor

// @f4 0x14272a220  bsscript/BSScriptUnlinkedTypes.h:472
namespace ns_BSScript_UnlinkedTypes_StructOrderInfo_ctor {
struct StructOrderInfo {
    char a[8];       // 00
    char b[8];       // 08
    void* VarNamesA_pScrapHeap;     // 10
    void* VarNamesA_pBuffer;    // 18
    uint32_t VarNamesA_uiAllocSize;  // 20
    char pad24[4];
    char array[8];   // 28
};
void BSFixedString_ctor(void* member);
void BSTArrayBase_ctor(void* member);

// Constructs the object: both names, the cleared fields at +0x10, then the array at +0x28.
StructOrderInfo* BSScript_UnlinkedTypes_StructOrderInfo_ctor(StructOrderInfo* object)
{
    BSFixedString_ctor(object->a);
    BSFixedString_ctor(object->b);
    object->VarNamesA_pScrapHeap = 0;
    object->VarNamesA_pBuffer = 0;
    object->VarNamesA_uiAllocSize = 0;
    BSTArrayBase_ctor(object->array);
    return object;
}
}   // namespace ns_BSScript_UnlinkedTypes_StructOrderInfo_ctor

// @f4 0x14272a320  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_ObjStruct {
struct BSFixedString {
    ~BSFixedString();
    const char* data;
};

struct Entry {
    BSFixedString key;
    uint64_t field_08;
    void* field_10;
};

struct Container {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    void* heap;
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_ObjStruct(Entry* entry, uint64_t* value);
void ScrapHeap_Deallocate(void* heap, void* memory);

// Destroys every live entry, frees the entry block and resets the container.
void BSTScatterTableBase_dtor_ObjStruct(Container* container) {
    Entry* entry = container->entries;
    if (entry) {
        uint32_t remaining = container->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->field_10) {
                    BSTScatterTableKernel_NoOpFunctor_ObjStruct(entry, &entry->field_08);
                    entry->field_10 = 0;
                    entry->key.~BSFixedString();
                }
                ++entry;
            } while (remaining != 0);
        }
        ScrapHeap_Deallocate(container->heap, container->entries);
        container->count = 0;
        container->field_08 = 0;
        container->entries = 0;
    } else {
        container->count = 0;
        container->field_08 = 0;
    }
    container->field_0c = 0;
}
}   // namespace ns_BSTScatterTableBase_dtor_ObjStruct

// @f4 0x14272a3c0  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_Property {
struct BSFixedString {
    ~BSFixedString();
    const char* data;
};

struct Entry {
    BSFixedString key;
    uint64_t field_08;
    void* field_10;
};

struct Container {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    void* heap;
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_Property(Entry* entry, uint64_t* value);
void ScrapHeap_Deallocate(void* heap, void* memory);

// Destroys every live entry, frees the entry block and resets the container.
void BSTScatterTableBase_dtor_Property(Container* container) {
    Entry* entry = container->entries;
    if (entry) {
        uint32_t remaining = container->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->field_10) {
                    BSTScatterTableKernel_NoOpFunctor_Property(entry, &entry->field_08);
                    entry->field_10 = 0;
                    entry->key.~BSFixedString();
                }
                ++entry;
            } while (remaining != 0);
        }
        ScrapHeap_Deallocate(container->heap, container->entries);
        container->count = 0;
        container->field_08 = 0;
        container->entries = 0;
    } else {
        container->count = 0;
        container->field_08 = 0;
    }
    container->field_0c = 0;
}
}   // namespace ns_BSTScatterTableBase_dtor_Property

// @f4 0x14272a460  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_BSTScrapHashMap_Function {
struct BSFixedString {
    ~BSFixedString();
    const char* data;
};

struct Entry {
    BSFixedString key;
    uint64_t field_08;
    void* field_10;
};

struct Container {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    void* heap;
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_BSTScrapHashMap_Function(Entry* entry, uint64_t* value);
void ScrapHeap_Deallocate(void* heap, void* memory);

// Destroys every live entry, frees the entry block and resets the container.
void BSTScatterTableBase_dtor_BSTScrapHashMap_Function(Container* container) {
    Entry* entry = container->entries;
    if (entry) {
        uint32_t remaining = container->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->field_10) {
                    BSTScatterTableKernel_NoOpFunctor_BSTScrapHashMap_Function(entry, &entry->field_08);
                    entry->field_10 = 0;
                    entry->key.~BSFixedString();
                }
                ++entry;
            } while (remaining != 0);
        }
        ScrapHeap_Deallocate(container->heap, container->entries);
        container->count = 0;
        container->field_08 = 0;
        container->entries = 0;
    } else {
        container->count = 0;
        container->field_08 = 0;
    }
    container->field_0c = 0;
}
}   // namespace ns_BSTScatterTableBase_dtor_BSTScrapHashMap_Function

// @f4 0x14272a500  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_UnlinkedTypes_Function {
struct BSFixedString {
    ~BSFixedString();
    const char* data;
};

struct Entry {
    BSFixedString key;
    uint64_t field_08;
    void* field_10;
};

struct Container {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    void* heap;
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_UnlinkedTypes_Function(Entry* entry, uint64_t* value);
void ScrapHeap_Deallocate(void* heap, void* memory);

// Destroys every live entry, frees the entry block and resets the container.
void BSTScatterTableBase_dtor_UnlinkedTypes_Function(Container* container) {
    Entry* entry = container->entries;
    if (entry) {
        uint32_t remaining = container->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->field_10) {
                    BSTScatterTableKernel_NoOpFunctor_UnlinkedTypes_Function(entry, &entry->field_08);
                    entry->field_10 = 0;
                    entry->key.~BSFixedString();
                }
                ++entry;
            } while (remaining != 0);
        }
        ScrapHeap_Deallocate(container->heap, container->entries);
        container->count = 0;
        container->field_08 = 0;
        container->entries = 0;
    } else {
        container->count = 0;
        container->field_08 = 0;
    }
    container->field_0c = 0;
}
}   // namespace ns_BSTScatterTableBase_dtor_UnlinkedTypes_Function

// @f4 0x14272a5a0  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_ObjVariable {
// One chained hash-map slot.  src: reasoned name
struct MapEntry
{
    uint64_t key;                   // 0x00
    uint64_t value;                 // 0x08
    uint64_t unk10;                 // 0x10
    MapEntry* next;       // 0x18
};

// src: reasoned name
struct HashMap
{
    uint32_t unk00;                 // 0x00
    uint32_t count;                 // 0x04
    uint32_t unk08;                 // 0x08
    uint32_t unk0c;                 // 0x0c
    uint32_t unk10;                 // 0x10
    uint32_t unk14;                 // 0x14
    void* allocator;                // 0x18
    MapEntry* buckets;    // 0x20
};

void ScrapHeap_Deallocate(void* allocator, void* memory);
void BSFixedString_dtor(void* string);
void BSTScatterTableKernel_NoOpFunctor_ObjVariable(MapEntry* entry, uint64_t* value);

void BSTScatterTableBase_dtor_ObjVariable(HashMap* map)
{
    MapEntry* entry = map->buckets;
    if (entry != 0) {
        uint32_t remaining = map->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->next != 0) {
                    BSTScatterTableKernel_NoOpFunctor_ObjVariable(entry, &entry->value);
                    entry->next = 0;
                    BSFixedString_dtor(&entry->value);
                    BSFixedString_dtor(entry);
                }
                ++entry;
            } while (remaining != 0);
        }
        ScrapHeap_Deallocate(map->allocator, map->buckets);
        map->count = 0;
        map->unk08 = 0;
        map->buckets = 0;
        map->unk0c = 0;
    } else {
        map->count = 0;
        map->unk08 = 0;
        map->unk0c = 0;
    }
}
}   // namespace ns_BSTScatterTableBase_dtor_ObjVariable

// @f4 0x14272a660  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_ByteCode {
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* ptr);
extern void BSFixedString_dtor(BSFixedString* str);

namespace BSScript {
namespace ByteCode {

struct Argument {
    enum Type : uint32_t {
        kNone = 0,
        kString = 1,
        kIdentifier = 2,
        kInt = 3,
        kFloat = 4,
        kBool = 5,
        kLocal = 6,
        kNull = 7,
        kVarName = 8
    };

    Type type;
    char valueBuffer[8];

    void Destroy() {
        switch (type) {
        case kString:
        case kIdentifier:
        case kVarName:
            BSFixedString_dtor(reinterpret_cast<BSFixedString*>(valueBuffer));
            break;
        default:
            break;
        }
    }
};

}
}

struct ScatterEntry {
    BSFixedString key;
    BSScript::ByteCode::Argument value;
    ScatterEntry* next;
};

extern void BSTScatterTableKernel_NoOpFunctor_ByteCode(const BSFixedString& key, const BSScript::ByteCode::Argument& value);

struct ScatterTable {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    ScatterEntry* sentinel;
    ScrapHeap* heap;
    ScatterEntry* table;

    void BSTScatterTableBase_dtor_ByteCode();
};

void ScatterTable::BSTScatterTableBase_dtor_ByteCode()
{
    ScatterEntry* entries = table;
    if (entries) {
        uint32_t count = capacity;
        while (count) {
            --count;
            if (entries->next) {
                BSTScatterTableKernel_NoOpFunctor_ByteCode(entries->key, entries->value);
                entries->next = 0;
                entries->value.Destroy();
                BSFixedString_dtor(&entries->key);
            }
            ++entries;
        }
        ScrapHeap_Deallocate(heap, table);
        capacity = 0;
        freeCount = 0;
        table = 0;
        lastFree = 0;
    } else {
        capacity = 0;
        freeCount = 0;
        lastFree = 0;
    }
}
}   // namespace ns_BSTScatterTableBase_dtor_ByteCode

// @f4 0x14272a780
namespace ns_BSTScatterTableDefaultKVStorage_dtor_UnlinkedTypes {
struct Object {
    uint8_t pad0[0x8];
    uintptr_t vtable;
};

void BSFixedString_dtor(Object* obj);

void BSTScatterTableDefaultKVStorage_dtor_UnlinkedTypes(Object* obj)
{
    BSFixedString_dtor(reinterpret_cast<Object*>(reinterpret_cast<uintptr_t>(obj) + 8));
    BSFixedString_dtor(obj);
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_dtor_UnlinkedTypes

// @f4 0x14272a7a0
namespace ns_BSTScatterTableDefaultKVStorage_dtor_ByteCode {
struct Object {
    char name[8];     // 00
    uint32_t kind;    // 08
    char text[8];     // 0C
};
void BSFixedString_dtor(void* member);

// Releases the text at +0xc for kinds 1, 2 and 8, then the name.
void BSTScatterTableDefaultKVStorage_dtor_ByteCode(Object* object)
{
    uint32_t kind = object->kind;
    if (kind - 1 <= 1 || kind == 8) {
        BSFixedString_dtor(object->text);
    }
    BSFixedString_dtor(object);
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_dtor_ByteCode

// @f4 0x14272a810  bscore/BSTScatterTable.h:73
namespace ns_BSTScatterTableEntry_dtor_UnlinkedTypes {
struct Object {
    uint8_t pad0[0x8];
    uintptr_t vtable;
    uint8_t pad10[0x8];
    uintptr_t field18;
};

void BSFixedString_dtor(Object* obj);

void BSTScatterTableEntry_dtor_UnlinkedTypes(Object* obj)
{
    obj->field18 = 0;
    BSFixedString_dtor(reinterpret_cast<Object*>(reinterpret_cast<uintptr_t>(obj) + 8));
    BSFixedString_dtor(obj);
}
}   // namespace ns_BSTScatterTableEntry_dtor_UnlinkedTypes

// @f4 0x14272a840  bscore/BSTScatterTable.h:73
namespace ns_BSTScatterTableEntry_dtor_ByteCode {
extern "C" void BSFixedString_dtor(void* self);

extern "C" void BSTScatterTableEntry_dtor_ByteCode(void* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    *reinterpret_cast<uint64_t*>(p + 0x18) = 0;
    uint32_t v = *reinterpret_cast<uint32_t*>(p + 8);
    uint32_t t = v - 1;
    if (t <= 1 || v == 8) {
        BSFixedString_dtor(p + 0xC);
    }
    BSFixedString_dtor(p);
}
}   // namespace ns_BSTScatterTableEntry_dtor_ByteCode

// @f4 0x14272a9a0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_0ea3f818_dtor {

struct Holder {
    char unknown000[0x10];
    BSFixedString member;

    void BSScript_Internal_CachedErrorMessageImpl_lambda_0ea3f818_dtor();
};

void BSFixedString_dtor(BSFixedString* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BSScript_Internal_CachedErrorMessageImpl_lambda_0ea3f818_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_0ea3f818_dtor

// @f4 0x14272a9c0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_17f62e19_dtor {

struct Holder {
    char unknown000[0x10];
    BSFixedString member;

    void BSScript_Internal_CachedErrorMessageImpl_lambda_17f62e19_dtor();
};

void BSFixedString_dtor(BSFixedString* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BSScript_Internal_CachedErrorMessageImpl_lambda_17f62e19_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_17f62e19_dtor

// @f4 0x14272a9e0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_23f83189_dtor {

struct Holder {
    char unknown000[0x10];
    BSFixedString member;

    void BSScript_Internal_CachedErrorMessageImpl_lambda_23f83189_dtor();
};

void BSFixedString_dtor(BSFixedString* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BSScript_Internal_CachedErrorMessageImpl_lambda_23f83189_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_23f83189_dtor

// @f4 0x14272aa00
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_2581fa4f_dtor {

struct Holder {
    char unknown000[0x10];
    BSFixedString member;

    void BSScript_Internal_CachedErrorMessageImpl_lambda_2581fa4f_dtor();
};

void BSFixedString_dtor(BSFixedString* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BSScript_Internal_CachedErrorMessageImpl_lambda_2581fa4f_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_2581fa4f_dtor

// @f4 0x14272aa20
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_2f1b5f21_dtor {

struct Holder {
    char unknown000[0x10];
    BSFixedString member;

    void BSScript_Internal_CachedErrorMessageImpl_lambda_2f1b5f21_dtor();
};

void BSFixedString_dtor(BSFixedString* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BSScript_Internal_CachedErrorMessageImpl_lambda_2f1b5f21_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_2f1b5f21_dtor

// @f4 0x14272aa40
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_48fabceb_dtor {

struct Holder {
    char unknown000[0x10];
    BSFixedString member;

    void BSScript_Internal_CachedErrorMessageImpl_lambda_48fabceb_dtor();
};

void BSFixedString_dtor(BSFixedString* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BSScript_Internal_CachedErrorMessageImpl_lambda_48fabceb_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_48fabceb_dtor

// @f4 0x14272aa60
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_495adafd_dtor {

struct Holder {
    char unknown000[0x10];
    BSFixedString member;

    void BSScript_Internal_CachedErrorMessageImpl_lambda_495adafd_dtor();
};

void BSFixedString_dtor(BSFixedString* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BSScript_Internal_CachedErrorMessageImpl_lambda_495adafd_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_495adafd_dtor

// @f4 0x14272aa80
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_4d2c9b90_dtor {

struct Holder {
    char unknown000[0x10];
    BSFixedString member;

    void BSScript_Internal_CachedErrorMessageImpl_lambda_4d2c9b90_dtor();
};

void BSFixedString_dtor(BSFixedString* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BSScript_Internal_CachedErrorMessageImpl_lambda_4d2c9b90_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_4d2c9b90_dtor

// @f4 0x14272aaa0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_53122849_dtor {

struct Holder {
    char unknown000[0x10];
    BSFixedString member;

    void BSScript_Internal_CachedErrorMessageImpl_lambda_53122849_dtor();
};

void BSFixedString_dtor(BSFixedString* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BSScript_Internal_CachedErrorMessageImpl_lambda_53122849_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_53122849_dtor

// @f4 0x14272aac0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_67b458e3_dtor {

struct Holder {
    char unknown000[0x10];
    BSFixedString member;

    void BSScript_Internal_CachedErrorMessageImpl_lambda_67b458e3_dtor();
};

void BSFixedString_dtor(BSFixedString* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BSScript_Internal_CachedErrorMessageImpl_lambda_67b458e3_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_67b458e3_dtor

// @f4 0x14272aae0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_6d057e03_dtor {

struct Holder {
    char unknown000[0x10];
    BSFixedString member;

    void BSScript_Internal_CachedErrorMessageImpl_lambda_6d057e03_dtor();
};

void BSFixedString_dtor(BSFixedString* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BSScript_Internal_CachedErrorMessageImpl_lambda_6d057e03_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_6d057e03_dtor

// @f4 0x14272ab00
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_6d40ed7e_dtor {

struct Holder {
    char unknown000[0x10];
    BSFixedString member;

    void BSScript_Internal_CachedErrorMessageImpl_lambda_6d40ed7e_dtor();
};

void BSFixedString_dtor(BSFixedString* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BSScript_Internal_CachedErrorMessageImpl_lambda_6d40ed7e_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_6d40ed7e_dtor

// @f4 0x14272ab20
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_71bc88c4_dtor {

struct Holder {
    char unknown000[0x10];
    BSFixedString member;

    void BSScript_Internal_CachedErrorMessageImpl_lambda_71bc88c4_dtor();
};

void BSFixedString_dtor(BSFixedString* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BSScript_Internal_CachedErrorMessageImpl_lambda_71bc88c4_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_71bc88c4_dtor

// @f4 0x14272ab40
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_73eb13ee_dtor {

struct Holder {
    char unknown000[0x10];
    BSFixedString member;

    void BSScript_Internal_CachedErrorMessageImpl_lambda_73eb13ee_dtor();
};

void BSFixedString_dtor(BSFixedString* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BSScript_Internal_CachedErrorMessageImpl_lambda_73eb13ee_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_73eb13ee_dtor

// @f4 0x14272ab60
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_7ebb8ff6_dtor {

struct Holder {
    char unknown000[0x10];
    BSFixedString member;

    void BSScript_Internal_CachedErrorMessageImpl_lambda_7ebb8ff6_dtor();
};

void BSFixedString_dtor(BSFixedString* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BSScript_Internal_CachedErrorMessageImpl_lambda_7ebb8ff6_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_7ebb8ff6_dtor

// @f4 0x14272ab80
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_8e0f4ac9_dtor {

struct Holder {
    char unknown000[0x10];
    BSFixedString member;

    void BSScript_Internal_CachedErrorMessageImpl_lambda_8e0f4ac9_dtor();
};

void BSFixedString_dtor(BSFixedString* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BSScript_Internal_CachedErrorMessageImpl_lambda_8e0f4ac9_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_8e0f4ac9_dtor

// @f4 0x14272aba0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_ad73c806_dtor {

struct Holder {
    char unknown000[0x10];
    BSFixedString member;

    void BSScript_Internal_CachedErrorMessageImpl_lambda_ad73c806_dtor();
};

void BSFixedString_dtor(BSFixedString* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BSScript_Internal_CachedErrorMessageImpl_lambda_ad73c806_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_ad73c806_dtor

// @f4 0x14272abc0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_b541d196_dtor {

struct Holder {
    char unknown000[0x10];
    BSFixedString member;

    void BSScript_Internal_CachedErrorMessageImpl_lambda_b541d196_dtor();
};

void BSFixedString_dtor(BSFixedString* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BSScript_Internal_CachedErrorMessageImpl_lambda_b541d196_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_b541d196_dtor

// @f4 0x14272abe0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_c5582e3d_dtor {

struct Holder {
    char unknown000[0x10];
    BSFixedString member;

    void BSScript_Internal_CachedErrorMessageImpl_lambda_c5582e3d_dtor();
};

void BSFixedString_dtor(BSFixedString* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BSScript_Internal_CachedErrorMessageImpl_lambda_c5582e3d_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_c5582e3d_dtor

// @f4 0x14272ac00
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_c7ee88db_dtor {

struct Holder {
    char unknown000[0x10];
    BSFixedString member;

    void BSScript_Internal_CachedErrorMessageImpl_lambda_c7ee88db_dtor();
};

void BSFixedString_dtor(BSFixedString* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BSScript_Internal_CachedErrorMessageImpl_lambda_c7ee88db_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_c7ee88db_dtor

// @f4 0x14272ac20
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_de202769_dtor {

struct Holder {
    char unknown000[0x10];
    BSFixedString member;

    void BSScript_Internal_CachedErrorMessageImpl_lambda_de202769_dtor();
};

void BSFixedString_dtor(BSFixedString* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BSScript_Internal_CachedErrorMessageImpl_lambda_de202769_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_de202769_dtor

// @f4 0x14272ac40
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_eb086da3_dtor {

struct Holder {
    char unknown000[0x10];
    BSFixedString member;

    void BSScript_Internal_CachedErrorMessageImpl_lambda_eb086da3_dtor();
};

void BSFixedString_dtor(BSFixedString* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BSScript_Internal_CachedErrorMessageImpl_lambda_eb086da3_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_eb086da3_dtor

// @f4 0x14272ac60
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_eca80361_dtor {
extern void BSFixedString_dtor(void* member);
extern void BSScript_ICachedErrorMessage_dtor(void* object);

// src: reasoned name (no symbol known)
void BSScript_Internal_CachedErrorMessageImpl_lambda_eca80361_dtor(char* object)
{
    BSFixedString_dtor(object + 0x10);
    BSScript_ICachedErrorMessage_dtor(object);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_eca80361_dtor

// @f4 0x14272ac80
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_f393b1d3_dtor {

struct Holder {
    char unknown000[0x10];
    BSFixedString member;

    void BSScript_Internal_CachedErrorMessageImpl_lambda_f393b1d3_dtor();
};

void BSFixedString_dtor(BSFixedString* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BSScript_Internal_CachedErrorMessageImpl_lambda_f393b1d3_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_f393b1d3_dtor

// @f4 0x14272ace0
namespace ns_BSScript_UnlinkedTypes_FunctionDebugInfo_dtor {
class BSFixedString {
public:
    ~BSFixedString() throw();
    const char* text;
};

void BSTArrayBase_dtor(BSTArrayBase*) throw();

struct ScrapArray : BSScrapArrayAllocator {
    BSTArrayBase entries;

    ~ScrapArray() throw()
    {
        if (data) {
            Deallocate();
            entries.size = 0;
        }
        BSTArrayBase_dtor(&entries);
    }
};

struct Record {
    char pad00[8];
    BSFixedString first;                // 0x08
    BSFixedString second;               // 0x10
    BSFixedString third;                // 0x18
    ScrapArray values;        // 0x20

    ~Record() throw();
};

// src: destructor of a record of three names and a scrap array
Record::~Record() throw() {}

void BSScript_UnlinkedTypes_FunctionDebugInfo_dtor(Record* self) throw()
{
    self->~Record();
}
}   // namespace ns_BSScript_UnlinkedTypes_FunctionDebugInfo_dtor

// @f4 0x14272ad70  bsscript/BSScriptUnlinkedTypes.h:348
namespace ns_BSScript_UnlinkedTypes_Property_dtor {
struct Property {
    char pad00[8];
    char a[0x18];  // 08
    char b[8];     // 20
    char c[8];     // 28
};
void BSScript_UnlinkedTypes_Property_Clear(Property* object);
void BSFixedString_dtor(void* member);

// Tears down the object: BSScript_UnlinkedTypes_Property_Clear, then its strings at +0x28, +0x20 and +8.
void BSScript_UnlinkedTypes_Property_dtor(Property* object)
{
    BSScript_UnlinkedTypes_Property_Clear(object);
    BSFixedString_dtor(object->c);
    BSFixedString_dtor(object->b);
    BSFixedString_dtor(object->a);
}
}   // namespace ns_BSScript_UnlinkedTypes_Property_dtor

// @f4 0x14272ae30
namespace ns_BSScript_UnlinkedTypes_StructOrderInfo_dtor {
// Destructor of a record with two names and a scrap-allocated array of names (class name unknown): destroys the
// array's strings, frees its block, then the two names.

// src: symbol map (~BSFixedString is bound)
class BSFixedString
{
public:
    ~BSFixedString() throw();

    const char* data;
};

// src: RTTI (BSScrapArrayAllocator)
class LocalBSScrapArrayAllocator
{
public:
    void BSScrapArrayAllocator_Deallocate() throw();   // Deallocate

    void* heap;          // 00
    void* data;          // 08
    uint32_t capacity;   // 10
};

void BSTArrayBase_dtor(BSTArrayBase* base) throw();   // ~BSTArrayBase

struct NameScrapArray
{
    ~NameScrapArray() throw()
    {
        BSFixedString* items = (BSFixedString*)allocator.data;
        if (items) {
            uint32_t count = base.size;
            for (uint32_t i = 0; i < count; ++i) {
                items->~BSFixedString();
                ++items;
            }
            allocator.BSScrapArrayAllocator_Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
    }

    LocalBSScrapArrayAllocator allocator;   // 00
    BSTArrayBase base;                          // 18
};

struct NamedRecord
{
    ~NamedRecord();

    BSFixedString first;               // 00
    BSFixedString second;              // 08
    NameScrapArray names;     // 10
};

NamedRecord::~NamedRecord()
{
}
}   // namespace ns_BSScript_UnlinkedTypes_StructOrderInfo_dtor

// @f4 0x14272aeb0  bscore/bstscraphashmap.h:75
namespace ns_BSTScrapHashMap_operator_new_UnlinkedTypes {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void* MemoryManager_GetThreadScrapHeap(void* self);
extern "C" void* ScrapHeap_Allocate(void* heap, void* data, uint32_t size);

extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void* MemoryManager_Instance_cbuffer;

extern "C" void* BSTScrapHashMap_operator_new_UnlinkedTypes(void* auiBytes)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    void* result = ScrapHeap_Allocate(heap, (uint8_t*)auiBytes + 8, 8);
    if (result != nullptr) {
        *(void**)result = heap;
        result = (uint8_t*)result + 8;
    }
    return result;
}
}   // namespace ns_BSTScrapHashMap_operator_new_UnlinkedTypes

// @f4 0x14272af20  bsscript/BSScriptUnlinkedTypes.h:161
namespace ns_BSScript_UnlinkedTypes_Function_operator_new {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void* MemoryManager_GetThreadScrapHeap(void* self);
extern "C" void* ScrapHeap_Allocate(void* heap, void* data, uint32_t size);

extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void* MemoryManager_Instance_cbuffer;

extern "C" void* BSScript_UnlinkedTypes_Function_operator_new(void* auiBytes)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    void* result = ScrapHeap_Allocate(heap, (uint8_t*)auiBytes + 8, 8);
    if (result != nullptr) {
        *(void**)result = heap;
        result = (uint8_t*)result + 8;
    }
    return result;
}
}   // namespace ns_BSScript_UnlinkedTypes_Function_operator_new

// @f4 0x14272af90  bsscript/BSScriptUnlinkedTypes.h:345
namespace ns_BSScript_UnlinkedTypes_Property_operator_new {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void* MemoryManager_GetThreadScrapHeap(void* self);
extern "C" void* ScrapHeap_Allocate(void* heap, void* data, uint32_t size);

extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void* MemoryManager_Instance_cbuffer;

extern "C" void* BSScript_UnlinkedTypes_Property_operator_new(void* auiBytes)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    void* result = ScrapHeap_Allocate(heap, (uint8_t*)auiBytes + 8, 8);
    if (result != nullptr) {
        *(void**)result = heap;
        result = (uint8_t*)result + 8;
    }
    return result;
}
}   // namespace ns_BSScript_UnlinkedTypes_Property_operator_new

// @f4 0x14272b020  bssystem/BSTSmartPointer.h:194
namespace ns_BSTSmartPointer_operator_assign_IStore {
// BSTSmartPointer<BSScript::IStore,BSTSmartPointerIntrusiveRefCount>::operator= // src: PDB 1.10.155

struct IStore
{
    void* vtable;           // 0
    volatile long refCount; // 8
};

struct SmartPtr
{
    IStore* pPtr; // 0
};

typedef void(__fastcall* DestroyFn)(IStore*, __int64);

SmartPtr* BSTSmartPointer_operator_assign_IStore(SmartPtr* thisPtr, const SmartPtr* aRhs)
{
    IStore* pPtr = aRhs->pPtr;
    IStore* previous = thisPtr->pPtr;
    if (pPtr != previous)
    {
        if (pPtr != nullptr)
            _InterlockedIncrement(&pPtr->refCount);
        thisPtr->pPtr = pPtr;
        if (previous != nullptr && _InterlockedDecrement(&previous->refCount) == 0)
            ((DestroyFn*)previous->vtable)[0](previous, 1);
    }
    return thisPtr;
}
}   // namespace ns_BSTSmartPointer_operator_assign_IStore

// @f4 0x14272b180  bscore/bsthashmaputils.h:36
namespace ns_BSContainer_HashMapDeleter_operator_call_Function {
void BSScript_UnlinkedTypes_Function_dtor(void* object);
void ScrapHeap_Deallocate(void* heap, void* block);

// Destroys the object and frees its block (the heap pointer sits 8 bytes before it); answers 1.
uint32_t BSContainer_HashMapDeleter_operator_call_Function(void* a, void* b, char* apItem)
{
    if (apItem) {
        BSScript_UnlinkedTypes_Function_dtor(apItem);
        void** block = reinterpret_cast<void**>(apItem - 8);
        ScrapHeap_Deallocate(*block, block);
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSContainer_HashMapDeleter_operator_call_Function

// @f4 0x14272b1c0
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_ObjStruct {
struct MemoryManager;
struct RecordPayload
{
    uint32_t kind;
    uint32_t primaryValue;
    uint32_t secondaryValue;
};

struct OwnedRecord
{
    RecordPayload payload;
    void* owner;

    OwnedRecord* BSTScatterTableEntry_scalar_deleting_dtor_ObjStruct(uint32_t flags);
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void BSFixedString_dtor(RecordPayload* record);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

inline void ReleaseRecordStorage(OwnedRecord* record)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, record, false);
}

OwnedRecord* OwnedRecord::BSTScatterTableEntry_scalar_deleting_dtor_ObjStruct(uint32_t flags)
{
    owner = 0;
    BSFixedString_dtor(&payload);
    if (flags & 1)
        ReleaseRecordStorage(this);
    return this;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_ObjStruct

// @f4 0x14272b220
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_Property {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSFixedString_dtor(void*, int);

void* BSTScatterTableEntry_scalar_deleting_dtor_Property(void* apArg1, int apArg2)
{
    *(void**)((char*)apArg1 + 0x10) = 0;
    BSFixedString_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_Property

// @f4 0x14272b280
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BSTScrapHashMap_Function {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSFixedString_dtor(void*, int);

void* BSTScatterTableEntry_scalar_deleting_dtor_BSTScrapHashMap_Function(void* apArg1, int apArg2)
{
    *(void**)((char*)apArg1 + 0x10) = 0;
    BSFixedString_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BSTScrapHashMap_Function

// @f4 0x14272b2e0
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_UnlinkedTypes_Function {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSFixedString_dtor(void*, int);

void* BSTScatterTableEntry_scalar_deleting_dtor_UnlinkedTypes_Function(void* apArg1, int apArg2)
{
    *(void**)((char*)apArg1 + 0x10) = 0;
    BSFixedString_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_UnlinkedTypes_Function

// @f4 0x14272b340
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_ObjVariable {
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(void* manager, int* state);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// Stand-in for the member type; its destructor is BSFixedString_dtor.
class Part_BSFixedString_dtor
{
public:
    ~Part_BSFixedString_dtor() throw();

    void* data;
};

class Holder
{
public:
    static void operator delete(void* memory)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, false);
    }

    ~Holder() throw() { tail = 0; }

    void* BSTScatterTableEntry_scalar_deleting_dtor_ObjVariable(uint32_t flags);

    Part_BSFixedString_dtor first;    // 0x00
    Part_BSFixedString_dtor second;   // 0x08
    void* pad10;
    void* tail;                  // 0x18
};

void* Holder::BSTScatterTableEntry_scalar_deleting_dtor_ObjVariable(uint32_t flags)
{
    this->Holder::~Holder();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_ObjVariable

// @f4 0x14272b3b0
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_ByteCode {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    int m8; // +0x8
    unsigned char mc; // +0xc
    uint8_t padd[0xb];
    void* m18; // +0x18
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSFixedString_dtor(void*);

void* BSTScatterTableEntry_scalar_deleting_dtor_ByteCode(Object* apArg1, int apArg2)
{
    apArg1->m18 = 0;
    if (((unsigned int)(apArg1->m8 - 1)) <= 1 || apArg1->m8 == 8)
    {
        BSFixedString_dtor(&apArg1->mc);
    }
    BSFixedString_dtor(apArg1);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_ByteCode

// @f4 0x14272b430
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_0ea3f818 {
extern int MemoryManager_Instance_uiinitFence;       // memory manager init state
extern uint8_t MemoryManager_Instance_cbuffer[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_0ea3f818 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_0ea3f818* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_0ea3f818* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_0ea3f818* CachedErrorMessageImpl_0ea3f818::ScalarDeletingDestructor(uint32_t flags)
{
    BSFixedString_dtor(&message);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_0ea3f818

// @f4 0x14272b4a0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_17f62e19 {
extern int MemoryManager_Instance_uiinitFence;       // memory manager init state
extern uint8_t MemoryManager_Instance_cbuffer[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_17f62e19 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_17f62e19* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_17f62e19* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_17f62e19* CachedErrorMessageImpl_17f62e19::ScalarDeletingDestructor(uint32_t flags)
{
    BSFixedString_dtor(&message);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_17f62e19

// @f4 0x14272b510
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_23f83189 {
extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);
void BSFixedString_dtor(void* string) throw();   // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(void* message);  // BSScript::Internal::CachedErrorMessage destructor

struct BSFixedString
{
    ~BSFixedString() { BSFixedString_dtor(this); }

    const char* data;
};

// src: RTTI. BSScript::Internal::CachedErrorMessage, the base of every CachedErrorMessageImpl<>.
class __declspec(novtable) CachedErrorMessage
{
public:
    virtual ~CachedErrorMessage() { BSScript_ICachedErrorMessage_dtor(this); }

    void* storage;  // 08
};

// src: RTTI. BSScript::Internal::CachedErrorMessageImpl<lambda_23f831893d8eb6d1de2c3f97c98ebf21>; the lambda
// captures a single BSFixedString by value.
class CachedErrorMessageImpl_23f83189 : public CachedErrorMessage
{
public:
    CachedErrorMessageImpl_23f83189* ScalarDeletingDestructor(unsigned int flags);

    static void operator delete(void* block)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
    }

    BSFixedString capturedName;  // 10
};

// src: RTTI. CachedErrorMessageImpl<lambda_23f83189...>, virtual slot 0 (scalar deleting destructor).
CachedErrorMessageImpl_23f83189* CachedErrorMessageImpl_23f83189::ScalarDeletingDestructor(unsigned int flags)
{
    this->CachedErrorMessageImpl_23f83189::~CachedErrorMessageImpl_23f83189();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_23f83189

// @f4 0x14272b580
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_2581fa4f {
extern int MemoryManager_Instance_uiinitFence;       // memory manager init state
extern uint8_t MemoryManager_Instance_cbuffer[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_2581fa4f {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_2581fa4f* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_2581fa4f* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_2581fa4f* CachedErrorMessageImpl_2581fa4f::ScalarDeletingDestructor(uint32_t flags)
{
    BSFixedString_dtor(&message);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_2581fa4f

// @f4 0x14272b5f0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_2f1b5f21 {
extern int MemoryManager_Instance_uiinitFence;       // memory manager init state
extern uint8_t MemoryManager_Instance_cbuffer[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_2f1b5f21 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_2f1b5f21* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_2f1b5f21* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_2f1b5f21* CachedErrorMessageImpl_2f1b5f21::ScalarDeletingDestructor(uint32_t flags)
{
    BSFixedString_dtor(&message);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_2f1b5f21

// @f4 0x14272b660
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_48fabceb {
extern int MemoryManager_Instance_uiinitFence;       // memory manager init state
extern uint8_t MemoryManager_Instance_cbuffer[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_48fabceb {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_48fabceb* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_48fabceb* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_48fabceb* CachedErrorMessageImpl_48fabceb::ScalarDeletingDestructor(uint32_t flags)
{
    BSFixedString_dtor(&message);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_48fabceb

// @f4 0x14272b6d0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_495adafd {
extern int MemoryManager_Instance_uiinitFence;       // memory manager init state
extern uint8_t MemoryManager_Instance_cbuffer[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_495adafd {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_495adafd* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_495adafd* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_495adafd* CachedErrorMessageImpl_495adafd::ScalarDeletingDestructor(uint32_t flags)
{
    BSFixedString_dtor(&message);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_495adafd

// @f4 0x14272b740
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_4d2c9b90 {
extern int MemoryManager_Instance_uiinitFence;       // memory manager init state
extern uint8_t MemoryManager_Instance_cbuffer[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_4d2c9b90 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_4d2c9b90* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_4d2c9b90* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_4d2c9b90* CachedErrorMessageImpl_4d2c9b90::ScalarDeletingDestructor(uint32_t flags)
{
    BSFixedString_dtor(&message);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_4d2c9b90

// @f4 0x14272b7b0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_53122849 {
extern int MemoryManager_Instance_uiinitFence;       // memory manager init state
extern uint8_t MemoryManager_Instance_cbuffer[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_53122849 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_53122849* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_53122849* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_53122849* CachedErrorMessageImpl_53122849::ScalarDeletingDestructor(uint32_t flags)
{
    BSFixedString_dtor(&message);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_53122849

// @f4 0x14272b820
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_67b458e3 {
extern int MemoryManager_Instance_uiinitFence;       // memory manager init state
extern uint8_t MemoryManager_Instance_cbuffer[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_67b458e3 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_67b458e3* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_67b458e3* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_67b458e3* CachedErrorMessageImpl_67b458e3::ScalarDeletingDestructor(uint32_t flags)
{
    BSFixedString_dtor(&message);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_67b458e3

// @f4 0x14272b890
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_6d057e03 {
extern int MemoryManager_Instance_uiinitFence;       // memory manager init state
extern uint8_t MemoryManager_Instance_cbuffer[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_6d057e03 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_6d057e03* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_6d057e03* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_6d057e03* CachedErrorMessageImpl_6d057e03::ScalarDeletingDestructor(uint32_t flags)
{
    BSFixedString_dtor(&message);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_6d057e03

// @f4 0x14272b900
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_6d40ed7e {
struct ResourceRecord;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* object, bool aligned);
void BSFixedString_dtor(FixedString* string);
void BSScript_ICachedErrorMessage_dtor(ResourceRecord* record);

struct ResourceRecord
{
    void* dispatch;
    void* owner;
    FixedString name;

    ResourceRecord* BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_6d40ed7e(uint32_t flags);
};

ResourceRecord* ResourceRecord::BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_6d40ed7e(uint32_t flags)
{
    BSFixedString_dtor(&name);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_6d40ed7e

// @f4 0x14272b970
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_71bc88c4 {
extern int MemoryManager_Instance_uiinitFence;       // memory manager init state
extern uint8_t MemoryManager_Instance_cbuffer[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_71bc88c4 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_71bc88c4* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_71bc88c4* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_71bc88c4* CachedErrorMessageImpl_71bc88c4::ScalarDeletingDestructor(uint32_t flags)
{
    BSFixedString_dtor(&message);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_71bc88c4

// @f4 0x14272b9e0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_73eb13ee {
extern int MemoryManager_Instance_uiinitFence;       // memory manager init state
extern uint8_t MemoryManager_Instance_cbuffer[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_73eb13ee {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_73eb13ee* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_73eb13ee* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_73eb13ee* CachedErrorMessageImpl_73eb13ee::ScalarDeletingDestructor(uint32_t flags)
{
    BSFixedString_dtor(&message);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_73eb13ee

// @f4 0x14272ba50
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_7ebb8ff6 {
extern int MemoryManager_Instance_uiinitFence;       // memory manager init state
extern uint8_t MemoryManager_Instance_cbuffer[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_7ebb8ff6 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_7ebb8ff6* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_7ebb8ff6* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_7ebb8ff6* CachedErrorMessageImpl_7ebb8ff6::ScalarDeletingDestructor(uint32_t flags)
{
    BSFixedString_dtor(&message);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_7ebb8ff6

// @f4 0x14272bac0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_8e0f4ac9 {
extern int MemoryManager_Instance_uiinitFence;       // memory manager init state
extern uint8_t MemoryManager_Instance_cbuffer[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_8e0f4ac9 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_8e0f4ac9* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_8e0f4ac9* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_8e0f4ac9* CachedErrorMessageImpl_8e0f4ac9::ScalarDeletingDestructor(uint32_t flags)
{
    BSFixedString_dtor(&message);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_8e0f4ac9

// @f4 0x14272bb30
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_ad73c806 {
extern int MemoryManager_Instance_uiinitFence;       // memory manager init state
extern uint8_t MemoryManager_Instance_cbuffer[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_ad73c806 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_ad73c806* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_ad73c806* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_ad73c806* CachedErrorMessageImpl_ad73c806::ScalarDeletingDestructor(uint32_t flags)
{
    BSFixedString_dtor(&message);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_ad73c806

// @f4 0x14272bba0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_b541d196 {
extern int MemoryManager_Instance_uiinitFence;       // memory manager init state
extern uint8_t MemoryManager_Instance_cbuffer[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_b541d196 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_b541d196* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_b541d196* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_b541d196* CachedErrorMessageImpl_b541d196::ScalarDeletingDestructor(uint32_t flags)
{
    BSFixedString_dtor(&message);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_b541d196

// @f4 0x14272bc10
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_c5582e3d {
extern int MemoryManager_Instance_uiinitFence;       // memory manager init state
extern uint8_t MemoryManager_Instance_cbuffer[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_c5582e3d {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_c5582e3d* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_c5582e3d* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_c5582e3d* CachedErrorMessageImpl_c5582e3d::ScalarDeletingDestructor(uint32_t flags)
{
    BSFixedString_dtor(&message);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_c5582e3d

// @f4 0x14272bc80
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_c7ee88db {
extern int MemoryManager_Instance_uiinitFence;       // memory manager init state
extern uint8_t MemoryManager_Instance_cbuffer[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_c7ee88db {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_c7ee88db* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_c7ee88db* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_c7ee88db* CachedErrorMessageImpl_c7ee88db::ScalarDeletingDestructor(uint32_t flags)
{
    BSFixedString_dtor(&message);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_c7ee88db

// @f4 0x14272bcf0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_de202769 {
extern int MemoryManager_Instance_uiinitFence;       // memory manager init state
extern uint8_t MemoryManager_Instance_cbuffer[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_de202769 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_de202769* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_de202769* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_de202769* CachedErrorMessageImpl_de202769::ScalarDeletingDestructor(uint32_t flags)
{
    BSFixedString_dtor(&message);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_de202769

// @f4 0x14272bd60
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_eb086da3 {
extern int MemoryManager_Instance_uiinitFence;       // memory manager init state
extern uint8_t MemoryManager_Instance_cbuffer[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_eb086da3 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_eb086da3* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_eb086da3* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_eb086da3* CachedErrorMessageImpl_eb086da3::ScalarDeletingDestructor(uint32_t flags)
{
    BSFixedString_dtor(&message);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_eb086da3

// @f4 0x14272bdd0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_eca80361 {
extern int MemoryManager_Instance_uiinitFence;       // memory manager init state
extern uint8_t MemoryManager_Instance_cbuffer[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_eca80361 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_eca80361* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_eca80361* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_eca80361* CachedErrorMessageImpl_eca80361::ScalarDeletingDestructor(uint32_t flags)
{
    BSFixedString_dtor(&message);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_eca80361

// @f4 0x14272be40
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_f393b1d3 {
extern int MemoryManager_Instance_uiinitFence;       // memory manager init state
extern uint8_t MemoryManager_Instance_cbuffer[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_f393b1d3 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_f393b1d3* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_f393b1d3* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_f393b1d3* CachedErrorMessageImpl_f393b1d3::ScalarDeletingDestructor(uint32_t flags)
{
    BSFixedString_dtor(&message);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_f393b1d3

// @f4 0x14272beb0
namespace ns_BSScript_CompiledScriptLoader_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void BSScript_CompiledScriptLoader_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BSScript_CompiledScriptLoader_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSScript_CompiledScriptLoader_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSScript_CompiledScriptLoader_scalar_deleting_dtor

// @f4 0x14272bf10
namespace ns_BSScript_UnlinkedTypes_Function_scalar_deleting_dtor {
void BSScript_UnlinkedTypes_Function_dtor(void* object);
void ScrapHeap_Deallocate(void* heap, void* block);

// Destroys the object (BSScript_UnlinkedTypes_Function_dtor), freeing its block (header 8 bytes before it) when flags bit 0 is set.
void* BSScript_UnlinkedTypes_Function_scalar_deleting_dtor(char* object, uint32_t flags)
{
    BSScript_UnlinkedTypes_Function_dtor(object);
    if ((flags & 1) && object) {
        ScrapHeap_Deallocate(*reinterpret_cast<void**>(object - 8), object - 8);
    }
    return object;
}
}   // namespace ns_BSScript_UnlinkedTypes_Function_scalar_deleting_dtor

// @f4 0x14272bf60  bscore/BSTArray.inl:584
namespace ns_BSTArray_Add_FunctionDebugInfo {
struct ScrapArray {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

// Appends a pointer-sized element to a scrap-allocated array and returns its index.
uint32_t BSTArray_Add_FunctionDebugInfo(ScrapArray* array, void** aValue)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xFFFFFFFF) {
        void** slot = &static_cast<void**>(array->allocator.data)[index];
        if (slot) {
            *slot = *aValue;
        }
    }
    return index;
}
}   // namespace ns_BSTArray_Add_FunctionDebugInfo

// @f4 0x14272bfc0  bscore/BSTArray.inl:584
namespace ns_BSTArray_Add_UnlinkedTypes_PropertyGroupInfo {
struct ScrapArray {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

// Appends a pointer-sized element to a scrap-allocated array and returns its index.
uint32_t BSTArray_Add_PropertyGroupInfo(ScrapArray* array, void** aValue)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xFFFFFFFF) {
        void** slot = &static_cast<void**>(array->allocator.data)[index];
        if (slot) {
            *slot = *aValue;
        }
    }
    return index;
}
}   // namespace ns_BSTArray_Add_UnlinkedTypes_PropertyGroupInfo

// @f4 0x14272c020  bscore/BSTArray.inl:584
namespace ns_BSTArray_Add_StructOrderInfo {
struct ScrapArray {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

// Appends a pointer-sized element to a scrap-allocated array and returns its index.
uint32_t BSTArray_Add_StructOrderInfo(ScrapArray* array, void** aValue)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xFFFFFFFF) {
        void** slot = &static_cast<void**>(array->allocator.data)[index];
        if (slot) {
            *slot = *aValue;
        }
    }
    return index;
}
}   // namespace ns_BSTArray_Add_StructOrderInfo

// @f4 0x14272c080  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_FunctionDebugInfo {

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    uint32_t BSTArray_AddUninitialized_UnlinkedTypes();
};

// Makes room for one more item; returns its index.
uint32_t Array::BSTArray_AddUninitialized_UnlinkedTypes()
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    return AddUninitialized(functor, oldCapacity, 8);
}
}   // namespace ns_BSTArray_AddUninitialized_FunctionDebugInfo

// @f4 0x14272c0c0  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_UnlinkedTypes_PropertyGroupInfo {
struct BSScript_UnlinkedTypes_PropertyGroupInfo;  // BSScript::UnlinkedTypes::PropertyGroupInfo
class ScrapHeap;

// BSTArray<BSScript::UnlinkedTypes::PropertyGroupInfo*, BSScrapArrayAllocator>
struct BSScript_UnlinkedTypes_PropertyGroupInfoPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSScript_UnlinkedTypes_PropertyGroupInfoPtrArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSScript_UnlinkedTypes_PropertyGroupInfo*));
}
}   // namespace ns_BSTArray_AddUninitialized_UnlinkedTypes_PropertyGroupInfo

// @f4 0x14272c100  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_StructOrderInfo {
struct BSScript_UnlinkedTypes_StructOrderInfo;  // BSScript::UnlinkedTypes::StructOrderInfo
class ScrapHeap;

// BSTArray<BSScript::UnlinkedTypes::StructOrderInfo*, BSScrapArrayAllocator>
struct BSScript_UnlinkedTypes_StructOrderInfoPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSScript_UnlinkedTypes_StructOrderInfoPtrArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSScript_UnlinkedTypes_StructOrderInfo*));
}
}   // namespace ns_BSTArray_AddUninitialized_StructOrderInfo

// @f4 0x14272c320  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_FunctionDebugInfo {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_Clear_FunctionDebugInfo(bool enable);
};

void NiCamera::BSTArray_Clear_FunctionDebugInfo(bool abFreeMemory)
{
    if (unk08) {
        if (abFreeMemory) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace ns_BSTArray_Clear_FunctionDebugInfo

// @f4 0x14272c350  bscore/BSTScatterTable.h:209
namespace ns_BSTScatterTableKernel_ConstructEntry_uchar_BSTScatterTableScrapAllocator {
struct TargetObject
{
    uint8_t unknown000[8];
    uint8_t unknown008;
    uint8_t unknown009[7];
    void* unknown010;
};

void BSFixedString_ctor_2(TargetObject* object, void* data);

void BSTScatterTableKernel_ConstructEntry_uchar_BSTScatterTableScrapAllocator(TargetObject* apEntry, void* apNext, void* aKey, uint8_t* aValue)
{
    if (apEntry == NULL)
        return;
    BSFixedString_ctor_2(apEntry, aKey);
    uint8_t byte = *aValue;
    apEntry->unknown010 = apNext;
    apEntry->unknown008 = byte;
}
}   // namespace ns_BSTScatterTableKernel_ConstructEntry_uchar_BSTScatterTableScrapAllocator

// @f4 0x14272c390  bscore/BSTScatterTable.h:209
namespace ns_BSTScatterTableKernel_ConstructEntry_ObjStruct {
void BSFixedString_ctor_2(ChainTarget* target, void* key);

// Stores the key, links the target and copies the value the caller points at.
void BSTScatterTableKernel_ConstructEntry_ObjStruct(ChainTarget* apEntry, void* apNext, void* aKey, void** aValue)
{
    if (apEntry == 0)
        return;
    BSFixedString_ctor_2(apEntry, aKey);
    apEntry->unk08 = *aValue;
    apEntry->unk10 = apNext;
}
}   // namespace ns_BSTScatterTableKernel_ConstructEntry_ObjStruct

// @f4 0x14272c530  bscore/BSTScatterTable.h:209
namespace ns_BSTScatterTableKernel_ConstructEntry_ByteCode {
extern "C" void BSFixedString_ctor_2(void* self, void* a);
extern "C" void BSScript_ByteCode_Argument_ctor(void* self, void* a);

struct Cls {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    void* ptr18;
};

extern "C" void BSTScatterTableKernel_ConstructEntry_ByteCode(Cls* apEntry, void* apNext, void* aKey, void* aValue)
{
    if (apEntry == nullptr) {
        return;
    }
    BSFixedString_ctor_2(apEntry, aKey);
    BSScript_ByteCode_Argument_ctor(&apEntry->unk08, aValue);
    apEntry->ptr18 = apNext;
}
}   // namespace ns_BSTScatterTableKernel_ConstructEntry_ByteCode

// @f4 0x14272c640  bscore/BSTScatterTable.h:211
namespace ns_BSTScatterTableKernel_DestructEntry_UnlinkedTypes {
struct Object {
    uint8_t pad0[0x8];
    uintptr_t vtable;
    uint8_t pad10[0x8];
    uintptr_t field18;
};

void BSFixedString_dtor(Object* obj);

void BSTScatterTableKernel_DestructEntry_UnlinkedTypes(Object* apEntry)
{
    apEntry->field18 = 0;
    BSFixedString_dtor(reinterpret_cast<Object*>(reinterpret_cast<uintptr_t>(apEntry) + 8));
    BSFixedString_dtor(apEntry);
}
}   // namespace ns_BSTScatterTableKernel_DestructEntry_UnlinkedTypes

// @f4 0x14272c670  bscore/BSTScatterTable.h:211
namespace ns_BSTScatterTableKernel_DestructEntry_ByteCode {
extern "C" void BSFixedString_dtor(void* self);

extern "C" void BSTScatterTableKernel_DestructEntry_ByteCode(void* apEntry)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(apEntry);
    *reinterpret_cast<uint64_t*>(p + 0x18) = 0;
    uint32_t v = *reinterpret_cast<uint32_t*>(p + 8);
    uint32_t t = v - 1;
    if (t <= 1 || v == 8) {
        BSFixedString_dtor(p + 0xC);
    }
    BSFixedString_dtor(p);
}
}   // namespace ns_BSTScatterTableKernel_DestructEntry_ByteCode

// @f4 0x14272c790  bscore/bsthashmap.h:388
namespace ns_BSTHashMapBase_GetAt_BSTScrapHashMap {
void BSFixedString_operator_assign(void* source, void* target);

struct TargetData
{
    uint8_t unknown000[8];
    void* unknown008;
};

struct HandleData
{
    TargetData* target;
};

void BSTHashMapBase_GetAt_BSTScrapHashMap(void* object, HandleData* aWhere, void* aKey, void** aValue)
{
    if (aWhere->target != NULL)
    {
        BSFixedString_operator_assign(aKey, aWhere->target);
        *aValue = aWhere->target->unknown008;
    }
}
}   // namespace ns_BSTHashMapBase_GetAt_BSTScrapHashMap

// @f4 0x14272c7e0  bscore/bsthashmap.h:388
namespace ns_BSTHashMapBase_GetAt_UnlinkedTypes_Function {
void BSFixedString_operator_assign(void* source, void* target);

struct TargetData
{
    uint8_t unknown000[8];
    void* unknown008;
};

struct HandleData
{
    TargetData* target;
};

void BSTHashMapBase_GetAt_UnlinkedTypes_Function(void* object, HandleData* aWhere, void* aKey, void** aValue)
{
    if (aWhere->target != NULL)
    {
        BSFixedString_operator_assign(aKey, aWhere->target);
        *aValue = aWhere->target->unknown008;
    }
}
}   // namespace ns_BSTHashMapBase_GetAt_UnlinkedTypes_Function

// @f4 0x14272c830  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_BSScriptCompiledScriptLoader_2 {
struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t m_next;
    TableEntry* sentinel;

    TableEntry* BSTScatterTableKernel_GetAt_BSScriptCompiledScriptLoader_2(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_BSScriptCompiledScriptLoader_2(TableEntry* apTable, uint32_t aHashValue, const uint64_t& aKey) const {
    TableEntry* res = 0;
    if (apTable) {
        TableEntry* entry = &apTable[aHashValue & (capacity - 1)];
        if (entry && entry->next) {
            uint64_t k = aKey;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSScriptCompiledScriptLoader_2

// @f4 0x14272c890  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSFixedString_BSScript_BSScriptCompiledScriptLoader_2 {
struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t m_next;
    TableEntry* sentinel;

    TableEntry* BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSFixedString_BSScript_BSScriptCompiledScriptLoader_2(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSFixedString_BSScript_BSScriptCompiledScriptLoader_2(TableEntry* apTable, uint32_t aHashValue, const uint64_t& aKey) const {
    TableEntry* res = 0;
    if (apTable) {
        TableEntry* entry = &apTable[aHashValue & (capacity - 1)];
        if (entry && entry->next) {
            uint64_t k = aKey;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSFixedString_BSScript_BSScriptCompiledScriptLoader_2

// @f4 0x14272c8f0  bscore/BSTScatterTable.h:1406
namespace ns_BSTScatterTableBase_GetAtImpl_BSTScrapHashMap_UnlinkedTypes_Function_ConstIterator {
void BSFixedString_operator_assign(void* source, void* target);

struct TargetData
{
    uint8_t unknown000[8];
    void* unknown008;
};

struct HandleData
{
    TargetData* target;
};

void BSTScatterTableBase_GetAtImpl_BSTScrapHashMap_UnlinkedTypes_Function_ConstIterator(void* object, HandleData* aWhere, void* aKey, void** aValue)
{
    if (aWhere->target != NULL)
    {
        BSFixedString_operator_assign(aKey, aWhere->target);
        *aValue = aWhere->target->unknown008;
    }
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_BSTScrapHashMap_UnlinkedTypes_Function_ConstIterator

// @f4 0x14272c930  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_BSTScrapHashMap_BSScript_UnlinkedTypes_Function {
void BSCRC32_GenerateCRC_uint64(uint32_t *hash, const void *key, uint32_t unk);

// One chained entry of the map: the key, the value and the next entry.
struct HashEntry {
    const void *key;    // +0x00
    uint64_t value;     // +0x08
    HashEntry *next;    // +0x10
};

// The map: a bucket array of chained entries plus the end marker it stops at.
struct HashTable {
    uint32_t unk000;      // +0x00
    uint32_t mask;        // +0x04
    uint32_t unk008;      // +0x08
    uint32_t unk00c;      // +0x0c
    HashEntry *end;       // +0x10
    uint64_t unk018;      // +0x18
    HashEntry *buckets;   // +0x20
};

bool BSTScatterTableBase_GetAtImpl_BSTScrapHashMap_BSScript_UnlinkedTypes_Function(HashTable *table, const void **aKey, uint64_t *aValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);

    HashEntry *found = 0;
    HashEntry *buckets = table->buckets;
    if (buckets) {
        uint64_t index = (table->mask - 1) & (uint64_t)hash;
        HashEntry *entry = &buckets[index];
        if (entry && entry->next) {
            do {
                if (entry->key == *aKey) {
                    found = entry;
                    break;
                }
                entry = entry->next;
                if (!entry)
                    break;
            } while (entry != table->end);
        }
    }

    bool result = found != 0;
    if (result)
        *aValue = found->value;

    return result;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_BSTScrapHashMap_BSScript_UnlinkedTypes_Function

// @f4 0x14272c9d0  bscore/BSTScatterTable.h:1406
namespace ns_BSTScatterTableBase_GetAtImpl_UnlinkedTypes_Function_ConstIterator {
void BSFixedString_operator_assign(void* source, void* target);

struct TargetData
{
    uint8_t unknown000[8];
    void* unknown008;
};

struct HandleData
{
    TargetData* target;
};

void BSTScatterTableBase_GetAtImpl_UnlinkedTypes_Function_ConstIterator(void* object, HandleData* aWhere, void* aKey, void** aValue)
{
    if (aWhere->target != NULL)
    {
        BSFixedString_operator_assign(aKey, aWhere->target);
        *aValue = aWhere->target->unknown008;
    }
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_UnlinkedTypes_Function_ConstIterator

// @f4 0x14272ca10  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_BSScript_UnlinkedTypes_Function {
void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

struct HashMap
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t unk08;
    uint32_t unk0C;
    HashEntry* sentinel;
    uint64_t unk18;
    HashEntry* entries;
};

bool BSTScatterTableBase_GetAtImpl_BSScript_UnlinkedTypes_Function(HashMap* map, const uint64_t* aKey, uint64_t* aValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    HashEntry* found = nullptr;
    if (map->entries) {
        HashEntry* entry = &map->entries[hash & (map->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *aKey) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != map->sentinel);
        }
    }
    bool result = found != nullptr;
    if (result) {
        *aValue = found->value;
    }
    return result;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_BSScript_UnlinkedTypes_Function

// @f4 0x14272cab0  bsscript/BSScriptErrorLogger.h:164
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_0ea3f818_GetErrorMsg {
struct Object;
struct Object2;
struct CompiledScriptLoader;

struct Object
{
    uint8_t pad0[0x8];
    Object2* m8; // +0x8
    void* m10; // +0x10
};

struct Object2
{
    CompiledScriptLoader* m0; // +0x0
};

struct CompiledScriptLoader
{
    uint8_t pad0[0x30];
    unsigned char ucFileMajorVersion; // +0x30
    unsigned char ucFileMinorVersion; // +0x31
};

extern int BSFixedString_QEmptyString_local_static_guard;
extern unsigned char str_empty[];
extern void* BSFixedString_QEmptyString_empty;
void* BSsprintf_char_uint64(void*, int, const char*, int, int, int, int);
void* BSFixedString_ctor_char(void*, void*);
void* BSFixedString_operator_shl(void*, void*);
void BSFixedString_operator_assign(void*, void*);
void* atexit_atonexit(void (*)());
void atexit_BSFixedString_QEmptyString_empty();

void BSScript_Internal_CachedErrorMessageImpl_lambda_0ea3f818_GetErrorMsg(Object* apArg1, void* arMessage)
{
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0)
    {
        BSFixedString_QEmptyString_local_static_guard = BSFixedString_QEmptyString_local_static_guard | 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, str_empty);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty);
    }
    {
        unsigned char tmp[1024];
        if (apArg1->m10 == BSFixedString_QEmptyString_empty)
        {
            BSsprintf_char_uint64(tmp, 0x400, "Version number is too new. Expected %u.%u or lower, found %u.%u", 3, 9, apArg1->m8->m0->ucFileMajorVersion, apArg1->m8->m0->ucFileMinorVersion);
            BSFixedString_operator_shl(&apArg1->m10, tmp);
        }
    }
    BSFixedString_operator_assign(arMessage, &apArg1->m10);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_0ea3f818_GetErrorMsg

// @f4 0x14272cb80  bsscript/BSScriptErrorLogger.h:164
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_17f62e19_GetErrorMsg {
extern "C" void BSFixedString_ctor_char(void* a, void* b);
extern "C" void atexit_atonexit(void* a);
extern "C" void* BSFixedString_QString(void* a);
extern "C" int BSsprintf_char_uint64(char* buf, uint64_t size, const char* fmt, ...);
extern "C" void BSFixedString_operator_shl(void* a, void* b);
extern "C" void BSFixedString_operator_assign(void* a, void* b);
extern "C" uint32_t BSFixedString_QEmptyString_local_static_guard;
extern "C" void* BSFixedString_QEmptyString_empty;
extern "C" char str_empty;
extern "C" char atexit_BSFixedString_QEmptyString_empty_address;

struct Cls {
    uint8_t unk00[8];
    void* unk08;
    void* unk10;
};

extern "C" void BSScript_Internal_CachedErrorMessageImpl_lambda_17f62e19_GetErrorMsg(Cls* self, void* arMessage)
{
    if ((BSFixedString_QEmptyString_local_static_guard & 1U) == 0) {
        BSFixedString_QEmptyString_local_static_guard |= 1U;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, &str_empty);
        atexit_atonexit(&atexit_BSFixedString_QEmptyString_empty_address);
    }
    if (self->unk10 == BSFixedString_QEmptyString_empty) {
        void* p = *static_cast<void**>(self->unk08);
        void* name = BSFixedString_QString(static_cast<uint8_t*>(p) + 0xC0);
        char buf[0x400];
        BSsprintf_char_uint64(buf, 0x400, "Object \"%s\" must have at least the empty state", name);
        BSFixedString_operator_shl(&self->unk10, buf);
    }
    BSFixedString_operator_assign(arMessage, &self->unk10);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_17f62e19_GetErrorMsg

// @f4 0x14272cc40  bsscript/BSScriptErrorLogger.h:164
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_23f83189_GetErrorMsg {
extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern StringHandle BSFixedString_QEmptyString_empty;
extern char str_empty;
extern void atexit_BSFixedString_QEmptyString_empty_address();

void BSFixedString_ctor_char(StringHandle* handle, const char* text);
void atexit_atonexit(void (*function)());
void BSScriptCompiledScriptLoader_lambda_23f83189_operator_call(void* owner, StringHandle* name);
void* BSFixedString_operator_assign(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* BSScript_Internal_CachedErrorMessageImpl_lambda_23f83189_GetErrorMsg(MessageObject* object, void* arMessage)
{
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, &str_empty);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty_address);
    }
    if (object->name.field_0 == BSFixedString_QEmptyString_empty.field_0) {
        BSScriptCompiledScriptLoader_lambda_23f83189_operator_call(object->owner, &object->name);
    }
    return BSFixedString_operator_assign(arMessage, &object->name);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_23f83189_GetErrorMsg

// @f4 0x14272ccc0  bsscript/BSScriptErrorLogger.h:164
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_2581fa4f_GetErrorMsg {
struct NameHolder {
    FixedString* name;
};

struct CachedErrorMessage {
    void* vtable;
    NameHolder* holder;
    FixedString message;
    FixedString* GetMessage(FixedString* result);
};

extern FixedString BSFixedString_QEmptyString_empty;
extern unsigned int BSFixedString_QEmptyString_local_static_guard;
extern char str_empty;
void BSFixedString_ctor_char(FixedString* string, const char* text);
void atexit_BSFixedString_QEmptyString_empty();
int atexit_atonexit(void (*function)());
const char* BSFixedString_QString(FixedString* string);
void BSFixedString_operator_shl(FixedString* destination, const char* text);
FixedString* BSFixedString_operator_assign(FixedString* destination, FixedString* source);
int FormatTextBuffer(char* buffer, unsigned __int64 size, const char* format, ...);

FixedString* CachedErrorMessage::GetMessage(FixedString* arMessage)
{
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, &str_empty);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty);
    }
    if (message.data == BSFixedString_QEmptyString_empty.data) {
        char buffer[1024];
        FixedString* nameString = holder->name;
        const char* functionName = BSFixedString_QString(nameString);
        FormatTextBuffer(buffer, 1024, "Native function\"%s\" cannot have locals", functionName);
        BSFixedString_operator_shl(&message, buffer);
    }
    return BSFixedString_operator_assign(arMessage, &message);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_2581fa4f_GetErrorMsg

// @f4 0x14272cd70  bsscript/BSScriptErrorLogger.h:164
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_2f1b5f21_GetErrorMsg {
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
extern const char str_Cannot_open_store_for_class_s_missing_fi[];

// Lazily formatted script error message, cached in a BSFixedString.  src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda_2f1b5f214f0a62905ff748180067474c>
class CachedErrorMessage {
public:
    void GetMessage(BSFixedString* out);
    void* vtable;
    const uint64_t** capture;
    BSFixedString message;
};

// src: RTTI (virtual slot 1 of CachedErrorMessageImpl<lambda_2f1b5f21...>; format "Cannot open store for class '%s', missing file?")
void CachedErrorMessage::GetMessage(BSFixedString* arMessage)
{
    if (!(BSFixedString_QEmptyString_local_static_guard & 1)) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_QEmptyString_empty.BSFixedString::BSFixedString(str_empty);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty);
    }
    if (message == BSFixedString_QEmptyString_empty) {
        char buffer[0x400];
        FormatTextBuffer(buffer, 0x400, str_Cannot_open_store_for_class_s_missing_fi, **capture);
        message = buffer;
    }
    BSFixedString_operator_assign(arMessage, &message);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_2f1b5f21_GetErrorMsg

// @f4 0x14272cf80  bsscript/BSScriptErrorLogger.h:164
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_4d2c9b90_GetErrorMsg {
extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern StringHandle BSFixedString_QEmptyString_empty;
extern char str_empty;
extern void atexit_BSFixedString_QEmptyString_empty_address();

void BSFixedString_ctor_char(StringHandle* handle, const char* text);
void atexit_atonexit(void (*function)());
void BSScriptCompiledScriptLoader_lambda_4d2c9b90_operator_call(void* owner, StringHandle* name);
void* BSFixedString_operator_assign(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* BSScript_Internal_CachedErrorMessageImpl_lambda_4d2c9b90_GetErrorMsg(MessageObject* object, void* arMessage)
{
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, &str_empty);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty_address);
    }
    if (object->name.field_0 == BSFixedString_QEmptyString_empty.field_0) {
        BSScriptCompiledScriptLoader_lambda_4d2c9b90_operator_call(object->owner, &object->name);
    }
    return BSFixedString_operator_assign(arMessage, &object->name);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_4d2c9b90_GetErrorMsg

// @f4 0x14272d000  bsscript/BSScriptErrorLogger.h:164
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_53122849_GetErrorMsg {
extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern StringHandle BSFixedString_QEmptyString_empty;
extern char str_empty;
extern void atexit_BSFixedString_QEmptyString_empty_address();

void BSFixedString_ctor_char(StringHandle* handle, const char* text);
void atexit_atonexit(void (*function)());
void BSScriptCompiledScriptLoader_lambda_53122849_operator_call(void* owner, StringHandle* name);
void* BSFixedString_operator_assign(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* BSScript_Internal_CachedErrorMessageImpl_lambda_53122849_GetErrorMsg(MessageObject* object, void* arMessage)
{
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, &str_empty);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty_address);
    }
    if (object->name.field_0 == BSFixedString_QEmptyString_empty.field_0) {
        BSScriptCompiledScriptLoader_lambda_53122849_operator_call(object->owner, &object->name);
    }
    return BSFixedString_operator_assign(arMessage, &object->name);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_53122849_GetErrorMsg

// @f4 0x14272d080  bsscript/BSScriptErrorLogger.h:164
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_67b458e3_GetErrorMsg {

struct NameSource;

extern BSFixedString BSFixedString_QEmptyString_empty;
extern uint32_t BSFixedString_QEmptyString_local_static_guard;

void BSFixedString_ctor_char(BSFixedString* name, const char* text);
BSFixedString& BSFixedString_operator_assign(BSFixedString* name, const BSFixedString& source);
void BSScriptCompiledScriptLoader_lambda_67b458e3_operator_call(NameSource* source, BSFixedString& name);
int atexit_atonexit(void (*cleanup)());
void atexit_BSFixedString_QEmptyString_empty();

struct NamedObject
{
    const void* vtable;
    NameSource* source;
    BSFixedString name;

    BSFixedString& BSScript_Internal_CachedErrorMessageImpl_lambda_67b458e3_GetErrorMsg(BSFixedString& output);
};

BSFixedString& NamedObject::BSScript_Internal_CachedErrorMessageImpl_lambda_67b458e3_GetErrorMsg(BSFixedString& arMessage)
{
    if (!(BSFixedString_QEmptyString_local_static_guard & 1))
    {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, "");
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty);
    }

    if (name.pData == BSFixedString_QEmptyString_empty.pData)
        BSScriptCompiledScriptLoader_lambda_67b458e3_operator_call(source, name);

    return BSFixedString_operator_assign(&arMessage, name);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_67b458e3_GetErrorMsg

// @f4 0x14272d100  bsscript/BSScriptErrorLogger.h:164
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_6d057e03_GetErrorMsg {
// BSScript::Internal::CachedErrorMessageImpl<...>::GetErrorMsg  // src: PDB 1.10.155

extern const unsigned char str_empty[];
extern unsigned __int64 BSFixedString_QEmptyString_empty;
extern unsigned BSFixedString_QEmptyString_local_static_guard;

extern "C" void BSFixedString_ctor_char(unsigned __int64* aDest, const char* apSrc);
extern "C" void BSFixedString_operator_assign(unsigned __int64* aDest, const unsigned __int64* apSrc);
extern "C" void BSScriptCompiledScriptLoader_lambda_6d057e03_operator_call(void* apFunctor, unsigned __int64* apCached);
extern "C" void atexit_atonexit(void (*apFunc)());
extern "C" void atexit_BSFixedString_QEmptyString_empty();

struct CachedErrorMessageImpl {
  void* vtable;                  // 0x00
  void* functor;                 // 0x08
  unsigned __int64 cachedData;   // 0x10
};

void BSScript_Internal_CachedErrorMessageImpl_lambda_6d057e03_GetErrorMsg(CachedErrorMessageImpl* apThis, unsigned __int64* arMessage)
{
  unsigned guard = BSFixedString_QEmptyString_local_static_guard;
  if ((guard & 1) == 0) {
    BSFixedString_QEmptyString_local_static_guard = guard | 1;
    BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, (const char*)str_empty);
    atexit_atonexit(atexit_BSFixedString_QEmptyString_empty);
  }
  if (apThis->cachedData == BSFixedString_QEmptyString_empty) {
    BSScriptCompiledScriptLoader_lambda_6d057e03_operator_call(apThis->functor, &apThis->cachedData);
  }
  BSFixedString_operator_assign(arMessage, &apThis->cachedData);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_6d057e03_GetErrorMsg

// @f4 0x14272d180  bsscript/BSScriptErrorLogger.h:164
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_6d40ed7e_GetErrorMsg {
extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern StringHandle BSFixedString_QEmptyString_empty;
extern char str_empty;
extern void atexit_BSFixedString_QEmptyString_empty_address();

void BSFixedString_ctor_char(StringHandle* handle, const char* text);
void atexit_atonexit(void (*function)());
void BSScriptCompiledScriptLoader_lambda_6d40ed7e_operator_call(void* owner, StringHandle* name);
void* BSFixedString_operator_assign(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* BSScript_Internal_CachedErrorMessageImpl_lambda_6d40ed7e_GetErrorMsg(MessageObject* object, void* arMessage)
{
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, &str_empty);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty_address);
    }
    if (object->name.field_0 == BSFixedString_QEmptyString_empty.field_0) {
        BSScriptCompiledScriptLoader_lambda_6d40ed7e_operator_call(object->owner, &object->name);
    }
    return BSFixedString_operator_assign(arMessage, &object->name);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_6d40ed7e_GetErrorMsg

// @f4 0x14272d200  bsscript/BSScriptErrorLogger.h:164
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_71bc88c4_GetErrorMsg {
extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern StringHandle BSFixedString_QEmptyString_empty;
extern char str_empty;
extern void atexit_BSFixedString_QEmptyString_empty_address();

void BSFixedString_ctor_char(StringHandle* handle, const char* text);
void atexit_atonexit(void (*function)());
void BSScriptCompiledScriptLoader_lambda_71bc88c4_operator_call(void* owner, StringHandle* name);
void* BSFixedString_operator_assign(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* BSScript_Internal_CachedErrorMessageImpl_lambda_71bc88c4_GetErrorMsg(MessageObject* object, void* arMessage)
{
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, &str_empty);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty_address);
    }
    if (object->name.field_0 == BSFixedString_QEmptyString_empty.field_0) {
        BSScriptCompiledScriptLoader_lambda_71bc88c4_operator_call(object->owner, &object->name);
    }
    return BSFixedString_operator_assign(arMessage, &object->name);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_71bc88c4_GetErrorMsg

// @f4 0x14272d280  bsscript/BSScriptErrorLogger.h:164
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_73eb13ee_GetErrorMsg {
extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern StringHandle BSFixedString_QEmptyString_empty;
extern char str_empty;
extern void atexit_BSFixedString_QEmptyString_empty_address();

void BSFixedString_ctor_char(StringHandle* handle, const char* text);
void atexit_atonexit(void (*function)());
void BSScriptCompiledScriptLoader_lambda_73eb13ee_operator_call(void* owner, StringHandle* name);
void* BSFixedString_operator_assign(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* BSScript_Internal_CachedErrorMessageImpl_lambda_73eb13ee_GetErrorMsg(MessageObject* object, void* arMessage)
{
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, &str_empty);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty_address);
    }
    if (object->name.field_0 == BSFixedString_QEmptyString_empty.field_0) {
        BSScriptCompiledScriptLoader_lambda_73eb13ee_operator_call(object->owner, &object->name);
    }
    return BSFixedString_operator_assign(arMessage, &object->name);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_73eb13ee_GetErrorMsg

// @f4 0x14272d3b0  bsscript/BSScriptErrorLogger.h:164
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_8e0f4ac9_GetErrorMsg {
struct Object;
struct Object2;
struct CompiledScriptLoader;

struct Object
{
    uint8_t pad0[0x8];
    Object2* m8; // +0x8
    void* m10; // +0x10
};

struct Object2
{
    CompiledScriptLoader* m0; // +0x0
};

struct CompiledScriptLoader
{
    uint8_t pad0[0x30];
    unsigned char ucFileMajorVersion; // +0x30
    unsigned char ucFileMinorVersion; // +0x31
};

extern int BSFixedString_QEmptyString_local_static_guard;
extern unsigned char str_empty[];
extern void* BSFixedString_QEmptyString_empty;
void* BSsprintf_char_uint64(void*, int, const char*, int, int);
void* BSFixedString_ctor_char(void*, void*);
void* BSFixedString_operator_shl(void*, void*);
void BSFixedString_operator_assign(void*, void*);
void* atexit_atonexit(void (*)());
void atexit_BSFixedString_QEmptyString_empty();

void BSScript_Internal_CachedErrorMessageImpl_lambda_8e0f4ac9_GetErrorMsg(Object* apArg1, void* arMessage)
{
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0)
    {
        BSFixedString_QEmptyString_local_static_guard = BSFixedString_QEmptyString_local_static_guard | 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, str_empty);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty);
    }
    {
        unsigned char tmp[1024];
        if (apArg1->m10 == BSFixedString_QEmptyString_empty)
        {
            BSsprintf_char_uint64(tmp, 0x400, "Version number is too old. Expected 3.0 or higher, found %u.%u", apArg1->m8->m0->ucFileMajorVersion, apArg1->m8->m0->ucFileMinorVersion);
            BSFixedString_operator_shl(&apArg1->m10, tmp);
        }
    }
    BSFixedString_operator_assign(arMessage, &apArg1->m10);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_8e0f4ac9_GetErrorMsg

// @f4 0x14272d460  bsscript/BSScriptErrorLogger.h:164
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_ad73c806_GetErrorMsg {
extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern StringHandle BSFixedString_QEmptyString_empty;
extern char str_empty;
extern void atexit_BSFixedString_QEmptyString_empty_address();

void BSFixedString_ctor_char(StringHandle* handle, const char* text);
void atexit_atonexit(void (*function)());
void BSScriptCompiledScriptLoader_lambda_ad73c806_operator_call(void* owner, StringHandle* name);
void* BSFixedString_operator_assign(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* BSScript_Internal_CachedErrorMessageImpl_lambda_ad73c806_GetErrorMsg(MessageObject* object, void* arMessage)
{
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, &str_empty);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty_address);
    }
    if (object->name.field_0 == BSFixedString_QEmptyString_empty.field_0) {
        BSScriptCompiledScriptLoader_lambda_ad73c806_operator_call(object->owner, &object->name);
    }
    return BSFixedString_operator_assign(arMessage, &object->name);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_ad73c806_GetErrorMsg

// @f4 0x14272d4e0  bsscript/BSScriptErrorLogger.h:164
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_b541d196_GetErrorMsg {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x8];
    Object2* m8; // +0x8
    void* m10; // +0x10
};

struct Object2
{
    Object3* m0; // +0x0
};

struct Object3
{
    uint8_t pad0[0xc0];
    unsigned char mc0; // +0xc0
};

extern int BSFixedString_QEmptyString_local_static_guard;
extern unsigned char str_empty[];
extern void* BSFixedString_QEmptyString_empty;
void* BSsprintf_char_uint64(void*, int, const char*, void*);
void* BSFixedString_ctor_char(void*, void*);
void* BSFixedString_operator_shl(void*, void*);
void BSFixedString_operator_assign(void*, void*);
void* BSFixedString_QString(void*);
void* atexit_atonexit(void (*)());
void atexit_BSFixedString_QEmptyString_empty();

void BSScript_Internal_CachedErrorMessageImpl_lambda_b541d196_GetErrorMsg(Object* apArg1, void* arMessage)
{
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0)
    {
        BSFixedString_QEmptyString_local_static_guard = BSFixedString_QEmptyString_local_static_guard | 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, str_empty);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty);
    }
    {
        unsigned char tmp[1024];
        if (apArg1->m10 == BSFixedString_QEmptyString_empty)
        {
            void* result3 = BSFixedString_QString(&apArg1->m8->m0->mc0);
            BSsprintf_char_uint64(tmp, 0x400, "Duplicate empty state in object \"%s\"", result3);
            BSFixedString_operator_shl(&apArg1->m10, tmp);
        }
    }
    BSFixedString_operator_assign(arMessage, &apArg1->m10);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_b541d196_GetErrorMsg

// @f4 0x14272d5a0  bsscript/BSScriptErrorLogger.h:164
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_c5582e3d_GetErrorMsg {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x8];
    Object2* m8; // +0x8
    void* m10; // +0x10
};

struct Object2
{
    Object3* m0; // +0x0
};

struct Object3
{
    unsigned short m0; // +0x0
};

extern int BSFixedString_QEmptyString_local_static_guard;
extern unsigned char str_empty[];
extern void* BSFixedString_QEmptyString_empty;
void* BSsprintf_char_uint64(void*, int, const char*, int, int);
void* BSFixedString_ctor_char(void*, void*);
void* BSFixedString_operator_shl(void*, void*);
void BSFixedString_operator_assign(void*, void*);
void* atexit_atonexit(void (*)());
void atexit_BSFixedString_QEmptyString_empty();

void BSScript_Internal_CachedErrorMessageImpl_lambda_c5582e3d_GetErrorMsg(Object* apArg1, void* arMessage)
{
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0)
    {
        BSFixedString_QEmptyString_local_static_guard = BSFixedString_QEmptyString_local_static_guard | 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, str_empty);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty);
    }
    {
        unsigned char tmp[1024];
        if (apArg1->m10 == BSFixedString_QEmptyString_empty)
        {
            BSsprintf_char_uint64(tmp, 0x400, "Game ID number doesn't match. Expected 0x%Xh found 0x%Xh", 2, apArg1->m8->m0->m0);
            BSFixedString_operator_shl(&apArg1->m10, tmp);
        }
    }
    BSFixedString_operator_assign(arMessage, &apArg1->m10);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_c5582e3d_GetErrorMsg

// @f4 0x14272d650  bsscript/BSScriptErrorLogger.h:164
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_c7ee88db_GetErrorMsg {
extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern StringHandle BSFixedString_QEmptyString_empty;
extern char str_empty;
extern void atexit_BSFixedString_QEmptyString_empty_address();

void BSFixedString_ctor_char(StringHandle* handle, const char* text);
void atexit_atonexit(void (*function)());
void BSScriptCompiledScriptLoader_lambda_c7ee88db_operator_call(void* owner, StringHandle* name);
void* BSFixedString_operator_assign(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* BSScript_Internal_CachedErrorMessageImpl_lambda_c7ee88db_GetErrorMsg(MessageObject* object, void* arMessage)
{
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, &str_empty);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty_address);
    }
    if (object->name.field_0 == BSFixedString_QEmptyString_empty.field_0) {
        BSScriptCompiledScriptLoader_lambda_c7ee88db_operator_call(object->owner, &object->name);
    }
    return BSFixedString_operator_assign(arMessage, &object->name);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_c7ee88db_GetErrorMsg

// @f4 0x14272d6d0  bsscript/BSScriptErrorLogger.h:164
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_de202769_GetErrorMsg {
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
extern const char str_Cannot_load_class_s_without_a_store[];

// Lazily formatted script error message, cached in a BSFixedString.  src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda_de202769c8cb78fbd5d5b701638899ab>
class CachedErrorMessage {
public:
    void GetMessage(BSFixedString* out);
    void* vtable;
    const uint64_t** capture;
    BSFixedString message;
};

// src: RTTI (virtual slot 1 of CachedErrorMessageImpl<lambda_de202769...>; format "Cannot load class '%s' without a store")
void CachedErrorMessage::GetMessage(BSFixedString* arMessage)
{
    if (!(BSFixedString_QEmptyString_local_static_guard & 1)) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_QEmptyString_empty.BSFixedString::BSFixedString(str_empty);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty);
    }
    if (message == BSFixedString_QEmptyString_empty) {
        char buffer[0x400];
        FormatTextBuffer(buffer, 0x400, str_Cannot_load_class_s_without_a_store, **capture);
        message = buffer;
    }
    BSFixedString_operator_assign(arMessage, &message);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_de202769_GetErrorMsg

// @f4 0x14272d780  bsscript/BSScriptErrorLogger.h:164
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_eb086da3_GetErrorMsg {
extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern StringHandle BSFixedString_QEmptyString_empty;
extern char str_empty;
extern void atexit_BSFixedString_QEmptyString_empty_address();

void BSFixedString_ctor_char(StringHandle* handle, const char* text);
void atexit_atonexit(void (*function)());
void BSScriptCompiledScriptLoader_lambda_eb086da3_operator_call(void* owner, StringHandle* name);
void* BSFixedString_operator_assign(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* BSScript_Internal_CachedErrorMessageImpl_lambda_eb086da3_GetErrorMsg(MessageObject* object, void* arMessage)
{
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, &str_empty);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty_address);
    }
    if (object->name.field_0 == BSFixedString_QEmptyString_empty.field_0) {
        BSScriptCompiledScriptLoader_lambda_eb086da3_operator_call(object->owner, &object->name);
    }
    return BSFixedString_operator_assign(arMessage, &object->name);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_eb086da3_GetErrorMsg

// @f4 0x14272d800  bsscript/BSScriptErrorLogger.h:164
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_eca80361_GetErrorMsg {
extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern StringHandle BSFixedString_QEmptyString_empty;
extern char str_empty;
extern void atexit_BSFixedString_QEmptyString_empty_address();

void BSFixedString_ctor_char(StringHandle* handle, const char* text);
void atexit_atonexit(void (*function)());
void BSScriptCompiledScriptLoader_lambda_eca80361_operator_call(void* owner, StringHandle* name);
void* BSFixedString_operator_assign(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* BSScript_Internal_CachedErrorMessageImpl_lambda_eca80361_GetErrorMsg(MessageObject* object, void* arMessage)
{
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, &str_empty);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty_address);
    }
    if (object->name.field_0 == BSFixedString_QEmptyString_empty.field_0) {
        BSScriptCompiledScriptLoader_lambda_eca80361_operator_call(object->owner, &object->name);
    }
    return BSFixedString_operator_assign(arMessage, &object->name);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_eca80361_GetErrorMsg

// @f4 0x14272d880  bsscript/BSScriptErrorLogger.h:164
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_f393b1d3_GetErrorMsg {
extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern StringHandle BSFixedString_QEmptyString_empty;
extern char str_empty;
extern void atexit_BSFixedString_QEmptyString_empty_address();

void BSFixedString_ctor_char(StringHandle* handle, const char* text);
void atexit_atonexit(void (*function)());
void BSScriptCompiledScriptLoader_lambda_f393b1d3_operator_call(void* owner, StringHandle* name);
void* BSFixedString_operator_assign(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* BSScript_Internal_CachedErrorMessageImpl_lambda_f393b1d3_GetErrorMsg(MessageObject* object, void* arMessage)
{
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, &str_empty);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty_address);
    }
    if (object->name.field_0 == BSFixedString_QEmptyString_empty.field_0) {
        BSScriptCompiledScriptLoader_lambda_f393b1d3_operator_call(object->owner, &object->name);
    }
    return BSFixedString_operator_assign(arMessage, &object->name);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_f393b1d3_GetErrorMsg

// @f4 0x14272d960  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_uchar_BSTScatterTableScrapAllocator {
// BSTScatterTableEntry<BSFixedString, uchar>: one slot of the hash table.
struct BSFixedStringUcharEntry {
    void* key;
    uint8_t value;
    BSFixedStringUcharEntry* next;
};

// BSTScatterTableKernel for keys BSFixedString and values uchar: the counts of a hash table.
struct BSFixedStringUcharEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSFixedStringUcharEntry* GetNewEntry(BSFixedStringUcharEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringUcharEntry* BSFixedStringUcharEntryKernel::GetNewEntry(BSFixedStringUcharEntry* apTable)
{
    BSFixedStringUcharEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!apTable[freeIndex].next) {
                entry = &apTable[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_uchar_BSTScatterTableScrapAllocator

// @f4 0x14272d9c0  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_ObjStruct {
// BSTScatterTableEntry<BSFixedString, BSScript::UnlinkedTypes::ObjStruct*>: one slot of the hash table.
struct BSFixedStringBSScript_UnlinkedTypes_ObjStructEntry {
    void* key;
    void* value;
    BSFixedStringBSScript_UnlinkedTypes_ObjStructEntry* next;
};

// BSTScatterTableKernel for keys BSFixedString and values BSScript::UnlinkedTypes::ObjStruct*: the counts of a hash table.
struct BSFixedStringBSScript_UnlinkedTypes_ObjStructEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSFixedStringBSScript_UnlinkedTypes_ObjStructEntry* GetNewEntry(BSFixedStringBSScript_UnlinkedTypes_ObjStructEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringBSScript_UnlinkedTypes_ObjStructEntry* BSFixedStringBSScript_UnlinkedTypes_ObjStructEntryKernel::GetNewEntry(BSFixedStringBSScript_UnlinkedTypes_ObjStructEntry* apTable)
{
    BSFixedStringBSScript_UnlinkedTypes_ObjStructEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!apTable[freeIndex].next) {
                entry = &apTable[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_ObjStruct

// @f4 0x14272da20  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_Property {
// BSTScatterTableEntry<BSFixedString, BSScript::UnlinkedTypes::Property*>: one slot of the hash table.
struct BSFixedStringBSScript_UnlinkedTypes_PropertyEntry {
    void* key;
    void* value;
    BSFixedStringBSScript_UnlinkedTypes_PropertyEntry* next;
};

// BSTScatterTableKernel for keys BSFixedString and values BSScript::UnlinkedTypes::Property*: the counts of a hash table.
struct BSFixedStringBSScript_UnlinkedTypes_PropertyEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSFixedStringBSScript_UnlinkedTypes_PropertyEntry* GetNewEntry(BSFixedStringBSScript_UnlinkedTypes_PropertyEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringBSScript_UnlinkedTypes_PropertyEntry* BSFixedStringBSScript_UnlinkedTypes_PropertyEntryKernel::GetNewEntry(BSFixedStringBSScript_UnlinkedTypes_PropertyEntry* apTable)
{
    BSFixedStringBSScript_UnlinkedTypes_PropertyEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!apTable[freeIndex].next) {
                entry = &apTable[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_Property

// @f4 0x14272da80  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_BSTScrapHashMap_Function {
// BSTScatterTableEntry<BSFixedString, BSTScrapHashMap<BSFixedString,BSScript::UnlinkedTypes::Function*>*>: one slot of the hash table.
struct BSFixedStringBSTScrapHashMapBSFixedStringBSScript_UnlinkedTypes_FunctionEntry {
    void* key;
    void* value;
    BSFixedStringBSTScrapHashMapBSFixedStringBSScript_UnlinkedTypes_FunctionEntry* next;
};

// BSTScatterTableKernel for keys BSFixedString and values BSTScrapHashMap<BSFixedString,BSScript::UnlinkedTypes::Function*>*: the counts of a hash table.
struct BSFixedStringBSTScrapHashMapBSFixedStringBSScript_UnlinkedTypes_FunctionEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSFixedStringBSTScrapHashMapBSFixedStringBSScript_UnlinkedTypes_FunctionEntry* GetNewEntry(BSFixedStringBSTScrapHashMapBSFixedStringBSScript_UnlinkedTypes_FunctionEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringBSTScrapHashMapBSFixedStringBSScript_UnlinkedTypes_FunctionEntry* BSFixedStringBSTScrapHashMapBSFixedStringBSScript_UnlinkedTypes_FunctionEntryKernel::GetNewEntry(BSFixedStringBSTScrapHashMapBSFixedStringBSScript_UnlinkedTypes_FunctionEntry* apTable)
{
    BSFixedStringBSTScrapHashMapBSFixedStringBSScript_UnlinkedTypes_FunctionEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!apTable[freeIndex].next) {
                entry = &apTable[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_BSTScrapHashMap_Function

// @f4 0x14272dae0  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_UnlinkedTypes_Function {
// BSTScatterTableEntry<BSFixedString, BSScript::UnlinkedTypes::Function*>: one slot of the hash table.
struct BSFixedStringBSScript_UnlinkedTypes_FunctionEntry {
    void* key;
    void* value;
    BSFixedStringBSScript_UnlinkedTypes_FunctionEntry* next;
};

// BSTScatterTableKernel for keys BSFixedString and values BSScript::UnlinkedTypes::Function*: the counts of a hash table.
struct BSFixedStringBSScript_UnlinkedTypes_FunctionEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSFixedStringBSScript_UnlinkedTypes_FunctionEntry* GetNewEntry(BSFixedStringBSScript_UnlinkedTypes_FunctionEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringBSScript_UnlinkedTypes_FunctionEntry* BSFixedStringBSScript_UnlinkedTypes_FunctionEntryKernel::GetNewEntry(BSFixedStringBSScript_UnlinkedTypes_FunctionEntry* apTable)
{
    BSFixedStringBSScript_UnlinkedTypes_FunctionEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!apTable[freeIndex].next) {
                entry = &apTable[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_UnlinkedTypes_Function

// @f4 0x14272db40  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_ObjVariable {
struct HashSlot
{
    unsigned __int64 key;
    unsigned __int64 value;
    unsigned __int64 hash;
    void* occupied;
};

struct HashSlotPool
{
    unsigned int state;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeSearchIndex;
};

// src: reasoned name; scans backward through a power-of-two table for an unused slot.
HashSlot* AcquireUnusedHashSlot(HashSlotPool* pool, HashSlot* apTable)
{
    HashSlot* result = 0;
    if (pool->freeCount) {
        unsigned int mask = pool->capacity - 1;
        do {
            pool->freeSearchIndex = (pool->freeSearchIndex - 1) & mask;
            HashSlot* candidate = &apTable[pool->freeSearchIndex];
            if (!candidate->occupied)
                result = candidate;
        } while (!result);
        --pool->freeCount;
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_ObjVariable

// @f4 0x14272db90  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_ByteCode {
struct HashEntry
{
    char field_0[0x18];
    HashEntry* next;
};


// Finds an unused entry by scanning the table backwards from its free cursor; returns it, or null when none are free.
HashEntry* BSTScatterTableKernel_GetNewEntry_ByteCode(HashTable* table, HashEntry* apTable)
{
    HashEntry* found = 0;
    uint32_t count = table->freeCount;
    if (count != 0) {
        uint32_t mask = table->capacity - 1;
        do {
            table->freeCursor = (table->freeCursor - 1) & mask;
            HashEntry* entry = &apTable[table->freeCursor];
            if (!entry->next)
                found = entry;
        } while (!found);
        table->freeCount = count - 1;
    }
    return found;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_ByteCode

// @f4 0x14272dbe0  bscore/BSTScatterTable.h:171
namespace ns_BSTScatterTableKernel_GetOccupied_BSTScrapHashMap {
// addr: 0x140cd2190
// src: reasoned name

struct Node {
    char pad[0x10];
    void* field10;
};

Node* BSTScatterTableKernel_GetOccupied_BSTScrapHashMap(Node* apStart, Node* apEnd)
{
    auto keepGoing = [](Node* c, Node* e) {
        return c < e && c->field10 == nullptr;
    };
    while (keepGoing(apStart, apEnd))
        apStart = (Node*)((char*)apStart + 0x18);
    return apStart;
}
}   // namespace ns_BSTScatterTableKernel_GetOccupied_BSTScrapHashMap

// @f4 0x14272dc00  bscore/BSTScatterTable.h:171
namespace ns_BSTScatterTableKernel_GetOccupied_UnlinkedTypes_Function {
// addr: 0x140cd2190
// src: reasoned name

struct Node {
    char pad[0x10];
    void* field10;
};

Node* BSTScatterTableKernel_GetOccupied_UnlinkedTypes_Function(Node* apStart, Node* apEnd)
{
    auto keepGoing = [](Node* c, Node* e) {
        return c < e && c->field10 == nullptr;
    };
    while (keepGoing(apStart, apEnd))
        apStart = (Node*)((char*)apStart + 0x18);
    return apStart;
}
}   // namespace ns_BSTScatterTableKernel_GetOccupied_UnlinkedTypes_Function

// @f4 0x14272dc20  bscore/BSTScatterTable.h:217
namespace ns_BSTScatterTableKernel_HashToEntry_uchar {
extern "C" uint64_t BSTScatterTableKernel_HashToEntry_uchar(void* rcx, uint64_t apTable, uint32_t auiHashValue) {
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);

    uint64_t mask = static_cast<uint64_t>(auiHashValue);
    uint64_t intermediate = static_cast<uint64_t>(val - 1) & mask;

    uint64_t offset = intermediate + (intermediate * 2);

    return apTable + (offset * 8);
}
}   // namespace ns_BSTScatterTableKernel_HashToEntry_uchar

// @f4 0x14272dc40  bscore/BSTScatterTable.h:217
namespace ns_BSTScatterTableKernel_HashToEntry_ObjStruct {
extern "C" uint64_t BSTScatterTableKernel_HashToEntry_ObjStruct(void* rcx, uint64_t apTable, uint32_t auiHashValue) {
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);

    uint64_t mask = static_cast<uint64_t>(auiHashValue);
    uint64_t intermediate = static_cast<uint64_t>(val - 1) & mask;

    uint64_t offset = intermediate + (intermediate * 2);

    return apTable + (offset * 8);
}
}   // namespace ns_BSTScatterTableKernel_HashToEntry_ObjStruct

// @f4 0x14272dc60  bscore/BSTScatterTable.h:217
namespace ns_BSTScatterTableKernel_HashToEntry_Property {
extern "C" uint64_t BSTScatterTableKernel_HashToEntry_Property(void* rcx, uint64_t apTable, uint32_t auiHashValue) {
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);

    uint64_t mask = static_cast<uint64_t>(auiHashValue);
    uint64_t intermediate = static_cast<uint64_t>(val - 1) & mask;

    uint64_t offset = intermediate + (intermediate * 2);

    return apTable + (offset * 8);
}
}   // namespace ns_BSTScatterTableKernel_HashToEntry_Property

// @f4 0x14272dc80  bscore/BSTScatterTable.h:217
namespace ns_BSTScatterTableKernel_HashToEntry_BSScriptCompiledScriptLoader {
extern "C" uint64_t BSTScatterTableKernel_HashToEntry_BSScriptCompiledScriptLoader(void* rcx, uint64_t apTable, uint32_t auiHashValue) {
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);

    uint64_t mask = static_cast<uint64_t>(auiHashValue);
    uint64_t intermediate = static_cast<uint64_t>(val - 1) & mask;

    uint64_t offset = intermediate + (intermediate * 2);

    return apTable + (offset * 8);
}
}   // namespace ns_BSTScatterTableKernel_HashToEntry_BSScriptCompiledScriptLoader

// @f4 0x14272dca0  bscore/BSTScatterTable.h:215
namespace ns_BSTScatterTableKernel_HashToEntry_BSScriptCompiledScriptLoader_2 {
extern "C" uint64_t BSTScatterTableKernel_HashToEntry_BSScriptCompiledScriptLoader_2(void* rcx, uint64_t apTable, uint32_t auiHashValue) {
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);

    uint64_t mask = static_cast<uint64_t>(auiHashValue);
    uint64_t intermediate = static_cast<uint64_t>(val - 1) & mask;

    uint64_t offset = intermediate + (intermediate * 2);

    return apTable + (offset * 8);
}
}   // namespace ns_BSTScatterTableKernel_HashToEntry_BSScriptCompiledScriptLoader_2

// @f4 0x14272dcc0  bscore/BSTScatterTable.h:217
namespace ns_BSTScatterTableKernel_HashToEntry_BSTScatterTableTraits_BSFixedString_BSScript_BSScriptCompiledScriptLoader {
extern "C" uint64_t BSTScatterTableKernel_HashToEntry_BSTScatterTableTraits_BSFixedString_BSScript_BSScriptCompiledScriptLoader(void* rcx, uint64_t apTable, uint32_t auiHashValue) {
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);

    uint64_t mask = static_cast<uint64_t>(auiHashValue);
    uint64_t intermediate = static_cast<uint64_t>(val - 1) & mask;

    uint64_t offset = intermediate + (intermediate * 2);

    return apTable + (offset * 8);
}
}   // namespace ns_BSTScatterTableKernel_HashToEntry_BSTScatterTableTraits_BSFixedString_BSScript_BSScriptCompiledScriptLoader

// @f4 0x14272dce0  bscore/BSTScatterTable.h:215
namespace ns_BSTScatterTableKernel_HashToEntry_BSTScatterTableTraits_BSFixedString_BSScript_BSScriptCompiledScriptLoader_2 {
extern "C" uint64_t BSTScatterTableKernel_HashToEntry_BSTScatterTableTraits_BSFixedString_BSScript_BSScriptCompiledScriptLoader_2(void* rcx, uint64_t apTable, uint32_t auiHashValue) {
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);

    uint64_t mask = static_cast<uint64_t>(auiHashValue);
    uint64_t intermediate = static_cast<uint64_t>(val - 1) & mask;

    uint64_t offset = intermediate + (intermediate * 2);

    return apTable + (offset * 8);
}
}   // namespace ns_BSTScatterTableKernel_HashToEntry_BSTScatterTableTraits_BSFixedString_BSScript_BSScriptCompiledScriptLoader_2

// @f4 0x14272dd00  bscore/BSTScatterTable.h:217
namespace ns_BSTScatterTableKernel_HashToEntry_ObjVariable {
namespace BSScript
{
    struct ScatterBucketState
    {
        uint32_t reserved;
        uint32_t capacity;
    };

    struct ScatterBucket
    {
        unsigned char valueStorage[24];
        ScatterBucket* next;
    };

    // src: Reasoned from the capacity mask, entry size, and adjacent scatter-table lookup routines.
    ScatterBucket* GetBucketForHash(const ScatterBucketState& state, ScatterBucket* apTable, uint32_t auiHashValue)
    {
        const size_t mask = state.capacity - 1;
        return apTable + (mask & auiHashValue);
    }
}
}   // namespace ns_BSTScatterTableKernel_HashToEntry_ObjVariable

// @f4 0x14272dd20  bscore/BSTScatterTable.h:217
namespace ns_BSTScatterTableKernel_HashToEntry_ByteCode {
struct TargetStruct
{
    uint32_t unk00;
    uint32_t unk04;
};

extern "C" uint64_t BSTScatterTableKernel_HashToEntry_ByteCode(TargetStruct* self, uint64_t apTable, uint32_t auiHashValue)
{
    uint32_t val = self->unk04;
    val -= 1;
    uint64_t result = static_cast<uint64_t>(val & auiHashValue);
    result <<= 5;
    result += apTable;

    return result;
}
}   // namespace ns_BSTScatterTableKernel_HashToEntry_ByteCode

// @f4 0x14272dd40  bscore/BSTScatterTable.h:213
namespace ns_BSTScatterTableKernel_HashToIndex_uchar {
// BSTScatterTableKernel<...> layout: uiSize at offset +4.  // src: PDB 1.10.155
struct ScatterTableKernel
{
    unsigned char reserved;
    unsigned int uiSize;
};

// BSTScatterTableKernel<...>::HashToIndex  // src: PDB 1.10.155
unsigned int BSTScatterTableKernel_HashToIndex_uchar(ScatterTableKernel* kernel, unsigned int auiHashValue)
{
    return (kernel->uiSize - 1) & auiHashValue;
}
}   // namespace ns_BSTScatterTableKernel_HashToIndex_uchar

// @f4 0x14272dd50  bscore/BSTScatterTable.h:213
namespace ns_BSTScatterTableKernel_HashToIndex_ObjStruct {
uint32_t BSTScatterTableKernel_HashToIndex_ObjStruct(const void *object, uint32_t auiHashValue) {
  const char *bytes = static_cast<const char *>(object);
  return (*reinterpret_cast<const uint32_t *>(bytes + 4) - 1) & auiHashValue;
}
}   // namespace ns_BSTScatterTableKernel_HashToIndex_ObjStruct

// @f4 0x14272dd60  bscore/BSTScatterTable.h:213
namespace ns_BSTScatterTableKernel_HashToIndex_Property {
// Maps an index onto this ring's live slot range (wrap size stored at +0x04).
unsigned int BSTScatterTableKernel_HashToIndex_Property(unsigned int* ring, unsigned int auiHashValue)
{
    return (ring[1] - 1) & auiHashValue;
}
}   // namespace ns_BSTScatterTableKernel_HashToIndex_Property

// @f4 0x14272dd70  bscore/BSTScatterTable.h:213
namespace ns_BSTScatterTableKernel_HashToIndex_BSTScrapHashMap {
// Maps an index onto this ring's live slot range (wrap size stored at +0x04).
unsigned int BSTScatterTableKernel_HashToIndex_BSTScrapHashMap(unsigned int* ring, unsigned int auiHashValue)
{
    return (ring[1] - 1) & auiHashValue;
}
}   // namespace ns_BSTScatterTableKernel_HashToIndex_BSTScrapHashMap

// @f4 0x14272dd80  bscore/BSTScatterTable.h:213
namespace ns_BSTScatterTableKernel_HashToIndex_UnlinkedTypes_Function {
// Maps an index onto this ring's live slot range (wrap size stored at +0x04).
unsigned int BSTScatterTableKernel_HashToIndex_UnlinkedTypes_Function(unsigned int* ring, unsigned int auiHashValue)
{
    return (ring[1] - 1) & auiHashValue;
}
}   // namespace ns_BSTScatterTableKernel_HashToIndex_UnlinkedTypes_Function

// @f4 0x14272dd90  bscore/BSTScatterTable.h:213
namespace ns_BSTScatterTableKernel_HashToIndex_ObjVariable {
// Maps an index onto this ring's live slot range (wrap size stored at +0x04).
unsigned int BSTScatterTableKernel_HashToIndex_ObjVariable(unsigned int* ring, unsigned int auiHashValue)
{
    return (ring[1] - 1) & auiHashValue;
}
}   // namespace ns_BSTScatterTableKernel_HashToIndex_ObjVariable

// @f4 0x14272dda0  bscore/BSTScatterTable.h:213
namespace ns_BSTScatterTableKernel_HashToIndex_ByteCode {
// Maps an index onto this ring's live slot range (wrap size stored at +0x04).
unsigned int BSTScatterTableKernel_HashToIndex_ByteCode(unsigned int* ring, unsigned int auiHashValue)
{
    return (ring[1] - 1) & auiHashValue;
}
}   // namespace ns_BSTScatterTableKernel_HashToIndex_ByteCode

// @f4 0x14272ddb0  bscore/BSTScatterTable.h:701
struct ArrayObject
{
    int32_t unk0;
    int32_t count;
};

void BSTScatterTableKernel_InitializeTable_uchar(ArrayObject* obj, void** data)
{
    if (!data)
        return;
    if (obj->count == 0)
        return;

    void** p = (void**)((uint8_t*)data + 0x10);
    int count = obj->count;
    while (count--)
    {
        *p = nullptr;
        p = (void**)((uint8_t*)p + 0x18);
    }
}

// @f4 0x14272ddd0  bscore/BSTScatterTable.h:701
namespace ns_BSTScatterTableKernel_InitializeTable_ObjStruct {
// BSTScatterTableKernel_InitializeTable_ObjStruct: clears the pointer at +0x10 of each of the table's entries in the given block.
// src: reasoned (name unknown)

struct Entry {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    void*    value;  // 10
};
struct Table {
    uint32_t unk00;  // 00
    uint32_t count;  // 04

    void BSTScatterTableKernel_InitializeTable_ObjStruct(Entry* a_entries);
};

void Table::BSTScatterTableKernel_InitializeTable_ObjStruct(Entry* apTable)
{
    if (apTable) {
        for (uint32_t n = count; n; --n, ++apTable) {
            apTable->value = 0;
        }
    }
}
}   // namespace ns_BSTScatterTableKernel_InitializeTable_ObjStruct

// @f4 0x14272ddf0  bscore/BSTScatterTable.h:701
namespace ns_BSTScatterTableKernel_InitializeTable_Property {
// BSTScatterTableKernel_InitializeTable_Property: clears the pointer at +0x10 of each of the table's entries in the given block.
// src: reasoned (name unknown)

struct Entry {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    void*    value;  // 10
};
struct Table {
    uint32_t unk00;  // 00
    uint32_t count;  // 04

    void BSTScatterTableKernel_InitializeTable_Property(Entry* a_entries);
};

void Table::BSTScatterTableKernel_InitializeTable_Property(Entry* apTable)
{
    if (apTable) {
        for (uint32_t n = count; n; --n, ++apTable) {
            apTable->value = 0;
        }
    }
}
}   // namespace ns_BSTScatterTableKernel_InitializeTable_Property

// @f4 0x14272de10  bscore/BSTScatterTable.h:701
namespace ns_BSTScatterTableKernel_InitializeTable_BSTScrapHashMap {
// BSTScatterTableKernel_InitializeTable_BSTScrapHashMap: clears the pointer at +0x10 of each of the table's entries in the given block.
// src: reasoned (name unknown)

struct Entry {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    void*    value;  // 10
};
struct Table {
    uint32_t unk00;  // 00
    uint32_t count;  // 04

    void BSTScatterTableKernel_InitializeTable_BSTScrapHashMap(Entry* a_entries);
};

void Table::BSTScatterTableKernel_InitializeTable_BSTScrapHashMap(Entry* apTable)
{
    if (apTable) {
        for (uint32_t n = count; n; --n, ++apTable) {
            apTable->value = 0;
        }
    }
}
}   // namespace ns_BSTScatterTableKernel_InitializeTable_BSTScrapHashMap

// @f4 0x14272de30  bscore/BSTScatterTable.h:701
namespace ns_BSTScatterTableKernel_InitializeTable_UnlinkedTypes_Function {
// BSTScatterTableKernel_InitializeTable_UnlinkedTypes_Function: clears the pointer at +0x10 of each of the table's entries in the given block.
// src: reasoned (name unknown)

struct Entry {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    void*    value;  // 10
};
struct Table {
    uint32_t unk00;  // 00
    uint32_t count;  // 04

    void BSTScatterTableKernel_InitializeTable_UnlinkedTypes_Function(Entry* a_entries);
};

void Table::BSTScatterTableKernel_InitializeTable_UnlinkedTypes_Function(Entry* apTable)
{
    if (apTable) {
        for (uint32_t n = count; n; --n, ++apTable) {
            apTable->value = 0;
        }
    }
}
}   // namespace ns_BSTScatterTableKernel_InitializeTable_UnlinkedTypes_Function

// @f4 0x14272de50  bscore/BSTScatterTable.h:701
namespace ns_BSTScatterTableKernel_InitializeTable_ObjVariable {
struct Entry20
{
	void* pA;
	void* pB;
	void* pC;
	void* pD;
};

void BSTScatterTableKernel_InitializeTable_ObjVariable(char* apThis, Entry20* apTable)
{
	if (!apTable)
		return;
	for (int i = *reinterpret_cast<int*>(apThis + 4); i; --i, ++apTable)
		apTable->pD = 0;
}
}   // namespace ns_BSTScatterTableKernel_InitializeTable_ObjVariable

// @f4 0x14272de70  bscore/BSTScatterTable.h:701
namespace ns_BSTScatterTableKernel_InitializeTable_ByteCode {
struct Entry20
{
	void* pA;
	void* pB;
	void* pC;
	void* pD;
};

void BSTScatterTableKernel_InitializeTable_ByteCode(char* apThis, Entry20* apTable)
{
	if (!apTable)
		return;
	for (int i = *reinterpret_cast<int*>(apThis + 4); i; --i, ++apTable)
		apTable->pD = 0;
}
}   // namespace ns_BSTScatterTableKernel_InitializeTable_ByteCode

// @f4 0x14272de90  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_ObjStruct {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_ObjStruct()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_ObjStruct

// @f4 0x14272dea0  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_Property {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_Property()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_Property

// @f4 0x14272deb0  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_BSTScrapHashMap_Function {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_BSTScrapHashMap_Function()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_BSTScrapHashMap_Function

// @f4 0x14272dec0  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_UnlinkedTypes_Function {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_UnlinkedTypes_Function()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_UnlinkedTypes_Function

// @f4 0x14272ded0  bscore/BSTScatterTable.h:148
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_ObjVariable()
{
}

// @f4 0x14272dee0  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_ByteCode {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_ByteCode()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_ByteCode

// @f4 0x14272def0  bscore/bsthashmap.h:216
namespace ns_BSTHashMapBase_QContainsKey_BSTScrapHashMap {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_QContainsKeyImpl_BSTScrapHashMap(void*);

void BSTHashMapBase_QContainsKey_BSTScrapHashMap(Object* apArg1)
{
    BSTScatterTableBase_QContainsKeyImpl_BSTScrapHashMap(&apArg1->m8);
}
}   // namespace ns_BSTHashMapBase_QContainsKey_BSTScrapHashMap

// @f4 0x14272df00  bscore/bsthashmap.h:216
namespace ns_BSTHashMapBase_QContainsKey_UnlinkedTypes_Function {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_QContainsKeyImpl_UnlinkedTypes_Function(void*);

void BSTHashMapBase_QContainsKey_UnlinkedTypes_Function(Object* apArg1)
{
    BSTScatterTableBase_QContainsKeyImpl_UnlinkedTypes_Function(&apArg1->m8);
}
}   // namespace ns_BSTHashMapBase_QContainsKey_UnlinkedTypes_Function

// @f4 0x14272df10  bscore/bsthashmap.h:216
namespace ns_BSTHashMapBase_QContainsKey_BSTBTreePolicy_BSTScrapSet_Entry {

template <class Key>
class BSTScrapSet {
public:
    struct Entry;
};

template <class Object, class Allocator, unsigned int BlockSize>
class BSTObjectArena {
    struct Block;
    Block* blocks;
    Object* freeList;
};

template <class Key, class Value, class Entry, class Allocator, unsigned int BlockSize, unsigned int Flags>
class BSTBTreePolicy {
public:
    bool QContainsKeyImpl(const Key& key) const {
        if (root) {
            NoOpFunctor visit;
            return Search(root, key, visit);
        }
        return false;
    }

private:
    struct Node {
        Key keys[6];
        Node* children[7];
        unsigned int size;
    };

    struct NoOpFunctor {
        void operator()(const Node&, unsigned int) const {}
    };

    template <class Visitor>
    static bool Search(const Node* node, const Key& key, Visitor& visit) {
        do {
            const unsigned int size = node->size;
            unsigned int first = 0;
            unsigned int last = size;
            if (size) {
                do {
                    const unsigned int middle = (first + last) / 2;
                    if (key.QString() <= node->keys[middle].QString()) {
                        last = middle;
                    } else {
                        first = middle + 1;
                    }
                } while (first < last);
                if (last < size && node->keys[last] == key) {
                    visit(*node, last);
                    return true;
                }
            }
            node = node->children[last];
        } while (node);
        return false;
    }

    BSTObjectArena<Node, Allocator, BlockSize> arena;
    Node* root;
};

template <class Key, class Value, class Policy>
struct BSTHashMapTraits {
    typedef Key KeyType;
    typedef Policy PolicyType;
};

template <class Traits>
class BSTHashMapBase : public Traits::PolicyType {
public:
    bool QContainsKey(const typename Traits::KeyType& key) const;
};

typedef BSTBTreePolicy<BSFixedString, BSFixedString, BSTScrapSet<BSFixedString>::Entry,
                       BSTObjectArenaScrapAlloc, 128, 0> ScrapSetPolicy;
typedef BSTHashMapTraits<BSFixedString, BSFixedString, ScrapSetPolicy> ScrapSetTraits;

// src: PC_PDB_2019 0x14272df10
template <>
bool BSTHashMapBase<ScrapSetTraits>::QContainsKey(const BSFixedString& aKey) const {
    return QContainsKeyImpl(aKey);
}
}   // namespace ns_BSTHashMapBase_QContainsKey_BSTBTreePolicy_BSTScrapSet_Entry

// @f4 0x14272df30  bscore/BSTScatterTable.h:360
namespace ns_BSTScatterTableKernel_QContainsKey_BSTScrapHashMap {

struct HashTableHeader
{
    unsigned int pad00;         // 00
    unsigned int capacity;      // 04
    unsigned long long pad08;   // 08
    HashEntry* sentinel;        // 10
};

bool BSTScatterTableKernel_QContainsKey_BSTScrapHashMap(HashTableHeader* table, HashEntry* apTable, unsigned int auiHashValue, const unsigned long long* aKey)
{
    HashEntry* found = 0;
    if (apTable) {
        HashEntry* entry = &apTable[auiHashValue & (table->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *aKey) {
                    found = entry;
                    break;
                }
                entry = entry->next;
                if (!entry) {
                    break;
                }
            } while (entry != table->sentinel);
        }
    }
    return found ? true : false;
}
}   // namespace ns_BSTScatterTableKernel_QContainsKey_BSTScrapHashMap

// @f4 0x14272dfa0  bscore/BSTScatterTable.h:360
namespace ns_BSTScatterTableKernel_QContainsKey_UnlinkedTypes_Function {
struct ResourceEntry {
    uint64_t key;
    void* value;
    ResourceEntry* next;
};

struct ResourceTable {
    uint32_t settings;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeSlotHint;
    ResourceEntry* chainEnd;

    bool BSTScatterTableKernel_QContainsKey_UnlinkedTypes_Function(ResourceEntry* buckets, uint32_t hash, const uint64_t& key) const;
};

bool ResourceTable::BSTScatterTableKernel_QContainsKey_UnlinkedTypes_Function(ResourceEntry* apTable, uint32_t auiHashValue, const uint64_t& aKey) const
{
    ResourceEntry* found = 0;
    if (apTable) {
        ResourceEntry* entry = apTable + (static_cast<size_t>(capacity - 1) & auiHashValue);
        if (entry && entry->next) {
            do {
                if (entry->key == aKey) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != chainEnd);
        }
    }
    return found ? true : false;
}
}   // namespace ns_BSTScatterTableKernel_QContainsKey_UnlinkedTypes_Function

// @f4 0x14272e030  bscore/BSTScatterTable.h:1138
namespace ns_BSTScatterTableBase_QContainsKeyImpl_BSTScrapHashMap {
extern "C" void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);


struct ScatterTable {
    uint32_t pad0;
    uint32_t capacity;
    uint8_t pad8[8];
    ScatterEntry* sentinel;
    uint8_t pad18[8];
    ScatterEntry* entries;

    __forceinline ScatterEntry* find(const uint64_t& key)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC_uint64(&hash, key, 0);
        ScatterEntry* result = 0;
        if (entries) {
            ScatterEntry* e = &entries[hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == key) { result = e; break; }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        return result;
    }
};

// src: reasoned name (hash-table membership test)
bool ScatterTableContains(ScatterTable* table, const uint64_t& aKey)
{
    return table->find(aKey) ? true : false;
}
}   // namespace ns_BSTScatterTableBase_QContainsKeyImpl_BSTScrapHashMap

// @f4 0x14272e0c0  bscore/BSTScatterTable.h:1138
namespace ns_BSTScatterTableBase_QContainsKeyImpl_UnlinkedTypes_Function {
extern "C" void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);


struct ScatterTable {
    uint32_t pad0;
    uint32_t capacity;
    uint8_t pad8[8];
    ScatterEntry* sentinel;
    uint8_t pad18[8];
    ScatterEntry* entries;

    __forceinline ScatterEntry* find(const uint64_t& key)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC_uint64(&hash, key, 0);
        ScatterEntry* result = 0;
        if (entries) {
            ScatterEntry* e = &entries[hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == key) { result = e; break; }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        return result;
    }
};

// src: reasoned name (hash-table membership test)
bool ScatterTableContains(ScatterTable* table, const uint64_t& aKey)
{
    return table->find(aKey) ? true : false;
}
}   // namespace ns_BSTScatterTableBase_QContainsKeyImpl_UnlinkedTypes_Function

// @f4 0x14272e430  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_uchar_BSTScatterTableScrapAllocator {
struct Entry {
    void* key;
    void* field_08;
    void* value;
};

struct Table {
    uint32_t field_00;
    uint32_t capacity;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    void* allocator;
    Entry* entries;
};

extern void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, int flags);
extern Entry* ScrapHeap_Allocate(void* allocator, size_t bytes, int alignment);
extern void ScrapHeap_Deallocate(void* allocator, void* memory);
extern void BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_uchar_BSScriptCompiledScriptLoader_2(Table* table, Entry* entries, uint32_t hash, Entry* entry);

// Grows a hash table's entry array and reinserts the old entries.
void BSTScatterTableBase_Rehash_uchar_BSTScatterTableScrapAllocator(Table* table) {
    uint32_t oldCount = table->capacity;
    Entry* oldEntries = table->entries;
    uint32_t newCount = oldCount != 0 ? oldCount * 2 : 8;
    Entry* fresh = ScrapHeap_Allocate(table->allocator, newCount * sizeof(Entry), 16);
    table->capacity = newCount;
    table->field_08 = newCount;
    table->entries = fresh;
    table->field_0c = newCount;
    if (fresh != 0 && newCount != 0) {
        Entry* entry = fresh;
        uint32_t remaining = newCount;
        do {
            entry->value = 0;
            ++entry;
            --remaining;
        } while (remaining != 0);
    }
    if (oldEntries != 0) {
        Entry* entry = oldEntries;
        uint32_t remaining = oldCount;
        while (remaining != 0) {
            --remaining;
            if (entry->value != 0) {
                uint32_t hash;
                BSCRC32_GenerateCRC_uint64(&hash, entry->key, 0);
                BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_uchar_BSScriptCompiledScriptLoader_2(table, table->entries, hash, entry);
            }
            ++entry;
        }
        ScrapHeap_Deallocate(table->allocator, oldEntries);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_uchar_BSTScatterTableScrapAllocator

// @f4 0x14272e500  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_ObjStruct {
struct Entry {
    void* key;
    void* field_08;
    void* value;
};

struct Table {
    uint32_t field_00;
    uint32_t capacity;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    void* allocator;
    Entry* entries;
};

extern void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, int flags);
extern Entry* ScrapHeap_Allocate(void* allocator, size_t bytes, int alignment);
extern void ScrapHeap_Deallocate(void* allocator, void* memory);
extern void BSTScatterTableKernel_SetAt_ObjStruct(Table* table, Entry* entries, uint32_t hash, Entry* entry);

// Grows a hash table's entry array and reinserts the old entries.
void BSTScatterTableBase_Rehash_ObjStruct(Table* table) {
    uint32_t oldCount = table->capacity;
    Entry* oldEntries = table->entries;
    uint32_t newCount = oldCount != 0 ? oldCount * 2 : 8;
    Entry* fresh = ScrapHeap_Allocate(table->allocator, newCount * sizeof(Entry), 16);
    table->capacity = newCount;
    table->field_08 = newCount;
    table->entries = fresh;
    table->field_0c = newCount;
    if (fresh != 0 && newCount != 0) {
        Entry* entry = fresh;
        uint32_t remaining = newCount;
        do {
            entry->value = 0;
            ++entry;
            --remaining;
        } while (remaining != 0);
    }
    if (oldEntries != 0) {
        Entry* entry = oldEntries;
        uint32_t remaining = oldCount;
        while (remaining != 0) {
            --remaining;
            if (entry->value != 0) {
                uint32_t hash;
                BSCRC32_GenerateCRC_uint64(&hash, entry->key, 0);
                BSTScatterTableKernel_SetAt_ObjStruct(table, table->entries, hash, entry);
            }
            ++entry;
        }
        ScrapHeap_Deallocate(table->allocator, oldEntries);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_ObjStruct

// @f4 0x14272e5d0  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_Property {
struct Entry {
    void* key;
    void* field_08;
    void* value;
};

struct Table {
    uint32_t field_00;
    uint32_t capacity;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    void* allocator;
    Entry* entries;
};

extern void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, int flags);
extern Entry* ScrapHeap_Allocate(void* allocator, size_t bytes, int alignment);
extern void ScrapHeap_Deallocate(void* allocator, void* memory);
extern void BSTScatterTableKernel_SetAt_Property(Table* table, Entry* entries, uint32_t hash, Entry* entry);

// Grows a hash table's entry array and reinserts the old entries.
void BSTScatterTableBase_Rehash_Property(Table* table) {
    uint32_t oldCount = table->capacity;
    Entry* oldEntries = table->entries;
    uint32_t newCount = oldCount != 0 ? oldCount * 2 : 8;
    Entry* fresh = ScrapHeap_Allocate(table->allocator, newCount * sizeof(Entry), 16);
    table->capacity = newCount;
    table->field_08 = newCount;
    table->entries = fresh;
    table->field_0c = newCount;
    if (fresh != 0 && newCount != 0) {
        Entry* entry = fresh;
        uint32_t remaining = newCount;
        do {
            entry->value = 0;
            ++entry;
            --remaining;
        } while (remaining != 0);
    }
    if (oldEntries != 0) {
        Entry* entry = oldEntries;
        uint32_t remaining = oldCount;
        while (remaining != 0) {
            --remaining;
            if (entry->value != 0) {
                uint32_t hash;
                BSCRC32_GenerateCRC_uint64(&hash, entry->key, 0);
                BSTScatterTableKernel_SetAt_Property(table, table->entries, hash, entry);
            }
            ++entry;
        }
        ScrapHeap_Deallocate(table->allocator, oldEntries);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_Property

// @f4 0x14272e6a0  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_BSTScrapHashMap_Function {
struct Entry {
    void* key;
    void* field_08;
    void* value;
};

struct Table {
    uint32_t field_00;
    uint32_t capacity;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    void* allocator;
    Entry* entries;
};

extern void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, int flags);
extern Entry* ScrapHeap_Allocate(void* allocator, size_t bytes, int alignment);
extern void ScrapHeap_Deallocate(void* allocator, void* memory);
extern void BSTScatterTableKernel_SetAt_BSScriptCompiledScriptLoader_2(Table* table, Entry* entries, uint32_t hash, Entry* entry);

// Grows a hash table's entry array and reinserts the old entries.
void BSTScatterTableBase_Rehash_BSTScrapHashMap_Function(Table* table) {
    uint32_t oldCount = table->capacity;
    Entry* oldEntries = table->entries;
    uint32_t newCount = oldCount != 0 ? oldCount * 2 : 8;
    Entry* fresh = ScrapHeap_Allocate(table->allocator, newCount * sizeof(Entry), 16);
    table->capacity = newCount;
    table->field_08 = newCount;
    table->entries = fresh;
    table->field_0c = newCount;
    if (fresh != 0 && newCount != 0) {
        Entry* entry = fresh;
        uint32_t remaining = newCount;
        do {
            entry->value = 0;
            ++entry;
            --remaining;
        } while (remaining != 0);
    }
    if (oldEntries != 0) {
        Entry* entry = oldEntries;
        uint32_t remaining = oldCount;
        while (remaining != 0) {
            --remaining;
            if (entry->value != 0) {
                uint32_t hash;
                BSCRC32_GenerateCRC_uint64(&hash, entry->key, 0);
                BSTScatterTableKernel_SetAt_BSScriptCompiledScriptLoader_2(table, table->entries, hash, entry);
            }
            ++entry;
        }
        ScrapHeap_Deallocate(table->allocator, oldEntries);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_BSTScrapHashMap_Function

// @f4 0x14272e770  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_UnlinkedTypes_Function {
struct Entry {
    void* key;
    void* field_08;
    void* value;
};

struct Table {
    uint32_t field_00;
    uint32_t capacity;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    void* allocator;
    Entry* entries;
};

extern void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, int flags);
extern Entry* ScrapHeap_Allocate(void* allocator, size_t bytes, int alignment);
extern void ScrapHeap_Deallocate(void* allocator, void* memory);
extern void BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_BSScript_BSScriptCompiledScriptLoader_3(Table* table, Entry* entries, uint32_t hash, Entry* entry);

// Grows a hash table's entry array and reinserts the old entries.
void BSTScatterTableBase_Rehash_UnlinkedTypes_Function(Table* table) {
    uint32_t oldCount = table->capacity;
    Entry* oldEntries = table->entries;
    uint32_t newCount = oldCount != 0 ? oldCount * 2 : 8;
    Entry* fresh = ScrapHeap_Allocate(table->allocator, newCount * sizeof(Entry), 16);
    table->capacity = newCount;
    table->field_08 = newCount;
    table->entries = fresh;
    table->field_0c = newCount;
    if (fresh != 0 && newCount != 0) {
        Entry* entry = fresh;
        uint32_t remaining = newCount;
        do {
            entry->value = 0;
            ++entry;
            --remaining;
        } while (remaining != 0);
    }
    if (oldEntries != 0) {
        Entry* entry = oldEntries;
        uint32_t remaining = oldCount;
        while (remaining != 0) {
            --remaining;
            if (entry->value != 0) {
                uint32_t hash;
                BSCRC32_GenerateCRC_uint64(&hash, entry->key, 0);
                BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_BSScript_BSScriptCompiledScriptLoader_3(table, table->entries, hash, entry);
            }
            ++entry;
        }
        ScrapHeap_Deallocate(table->allocator, oldEntries);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_UnlinkedTypes_Function

// @f4 0x14272e840  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_ObjVariable {
struct ResourceAllocator;
struct ResourceEntry {
    uint64_t key;
    uint64_t resourceData[2];
    ResourceEntry* next;
};

ResourceEntry* ScrapHeap_Allocate(ResourceAllocator*, size_t bytes, uint32_t alignment);
void ScrapHeap_Deallocate(ResourceAllocator*, ResourceEntry*);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);

struct ResourceTable {
    uint32_t settings;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeSlotHint;
    ResourceEntry* endOfChain;
    ResourceAllocator* allocator;
    ResourceEntry* entries;

    bool BSTScatterTableKernel_SetAt_ObjVariable(ResourceEntry* destination, uint32_t hash, const ResourceEntry* entry);
    void BSTScatterTableBase_Rehash_ObjVariable();
};

void ResourceTable::BSTScatterTableBase_Rehash_ObjVariable()
{
    uint32_t oldCapacity = capacity;
    ResourceEntry* oldEntries = entries;
    uint32_t newCapacity = oldCapacity ? oldCapacity * 2 : 8;
    ResourceEntry* newEntries = ScrapHeap_Allocate(allocator, sizeof(ResourceEntry) * newCapacity, 16);
    capacity = newCapacity;
    freeCount = newCapacity;
    entries = newEntries;
    freeSlotHint = newCapacity;

    if (newEntries && newCapacity) {
        ResourceEntry* entry = newEntries;
        uint32_t remaining = newCapacity;
        do {
            entry->next = 0;
            ++entry;
        } while (--remaining);
    }

    if (oldEntries) {
        ResourceEntry* entry = oldEntries;
        if (oldCapacity) {
            do {
                --oldCapacity;
                if (entry->next) {
                    uint32_t hash;
                    BSCRC32_GenerateCRC_uint64(&hash, entry->key, 0);
                    BSTScatterTableKernel_SetAt_ObjVariable(entries, hash, entry);
                }
                ++entry;
            } while (oldCapacity);
        }
        ScrapHeap_Deallocate(allocator, oldEntries);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_ObjVariable

// @f4 0x14272e910  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_ByteCode {
struct HashEntry
{
    unsigned long long key;
    unsigned long long value[2];
    HashEntry* next;
};

void* ScrapHeap_Allocate(void* allocator, unsigned long long size, unsigned int alignment);
void ScrapHeap_Deallocate(void* allocator, void* memory);
void BSCRC32_GenerateCRC_uint64(unsigned int* hash, unsigned long long key, unsigned int seed);

struct HashTable
{
    unsigned int pad0;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    unsigned long long pad10;
    void* allocator;
    HashEntry* entries;

    void BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_BSScript_BSScriptCompiledScriptLoader_4(HashEntry* table, unsigned int hash, HashEntry* entry);
    void BSTScatterTableBase_Rehash_ByteCode();
};

void HashTable::BSTScatterTableBase_Rehash_ByteCode()
{
    unsigned int oldCapacity = capacity;
    HashEntry* oldEntries = entries;
    unsigned int newCapacity = oldCapacity ? oldCapacity * 2 : 8;

    HashEntry* newEntries = (HashEntry*)ScrapHeap_Allocate(allocator, (unsigned long long)newCapacity * sizeof(HashEntry), 16);
    capacity = newCapacity;
    freeCount = newCapacity;
    entries = newEntries;
    freeIndex = newCapacity;
    if (newEntries) {
        for (unsigned int i = newCapacity; i; --i) {
            newEntries->next = 0;
            ++newEntries;
        }
    }

    if (oldEntries) {
        HashEntry* entry = oldEntries;
        while (oldCapacity) {
            --oldCapacity;
            if (entry->next) {
                unsigned int hash;
                BSCRC32_GenerateCRC_uint64(&hash, entry->key, 0);
                BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_BSScript_BSScriptCompiledScriptLoader_4(entries, hash, entry);
            }
            ++entry;
        }
        ScrapHeap_Deallocate(allocator, oldEntries);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_ByteCode

// @f4 0x14272eaa0  bscore/BSTArray.inl:451
namespace ns_BSTArray_SetAllocSize_FunctionDebugInfo {
// Allocator that keeps its items in the scrap heap's block.

// A BSTArray of pointer-sized items on the scrap allocator: the allocator followed by the element count.
struct ScrapPointerArray {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

// Grows the block so it can hold the requested number of items and returns whether it could.
extern "C" bool BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor* allocator,
                              uint32_t capacity, uint32_t requested, uint32_t itemSize);

// Reserves room for the requested number of items, growing the block when it is too small.
bool BSTArray_SetAllocSize_FunctionDebugInfo(ScrapPointerArray* array, uint32_t aiAllocSize)
{
    uint32_t capacity = array->allocator.capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(&array->allocator);
    return BSTArrayBase_SetAllocSize(&array->base, &allocator, capacity, aiAllocSize, sizeof(void*));
}
}   // namespace ns_BSTArray_SetAllocSize_FunctionDebugInfo

// @f4 0x14272eae0  bscore/BSTArray.inl:451
namespace ns_BSTArray_SetAllocSize_UnlinkedTypes_PropertyGroupInfo {
// The scrap-heap block of an array.  src: RTTI (class key); layout: modding community

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    void BSTArray_SetAllocSize_UnlinkedTypes_PropertyGroupInfo(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_SetAllocSize_UnlinkedTypes_PropertyGroupInfo(uint32_t aiAllocSize)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, aiAllocSize, 8);
}
}   // namespace ns_BSTArray_SetAllocSize_UnlinkedTypes_PropertyGroupInfo

// @f4 0x14272eb20  bscore/BSTArray.inl:451
namespace ns_BSTArray_SetAllocSize_StructOrderInfo {
// The scrap-heap block of an array.  src: RTTI (class key); layout: modding community

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    void BSTArray_SetAllocSize_StructOrderInfo(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_SetAllocSize_StructOrderInfo(uint32_t aiAllocSize)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, aiAllocSize, 8);
}
}   // namespace ns_BSTArray_SetAllocSize_StructOrderInfo

// @f4 0x14272eba0  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_uchar_BSScriptCompiledScriptLoader_2 {
struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_uchar_BSTScatterTableScrapAllocator(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_uchar_BSScriptCompiledScriptLoader_2(ScatterTable* table, ScatterEntry* entries, uint32_t auiHashValue, const ScatterEntry* apEntry)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(auiHashValue) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_uchar_BSTScatterTableScrapAllocator(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_uint64(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), apEntry, sizeof(*apEntry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_uchar_BSScriptCompiledScriptLoader_2

// @f4 0x14272ecf0  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_ObjStruct {
struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_ObjStruct(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_ObjStruct(ScatterTable* table, ScatterEntry* entries, uint32_t auiHashValue, const ScatterEntry* apEntry)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(auiHashValue) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_ObjStruct(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_uint64(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), apEntry, sizeof(*apEntry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_ObjStruct

// @f4 0x14272ee40  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_Property {
struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_Property(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_Property(ScatterTable* table, ScatterEntry* entries, uint32_t auiHashValue, const ScatterEntry* apEntry)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(auiHashValue) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_Property(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_uint64(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), apEntry, sizeof(*apEntry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_Property

// @f4 0x14272ef90  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_BSScriptCompiledScriptLoader_2 {
struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_BSTScrapHashMap_Function(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_BSScriptCompiledScriptLoader_2(ScatterTable* table, ScatterEntry* entries, uint32_t auiHashValue, const ScatterEntry* apEntry)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(auiHashValue) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BSTScrapHashMap_Function(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_uint64(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), apEntry, sizeof(*apEntry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSScriptCompiledScriptLoader_2

// @f4 0x14272f0e0  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_BSScript_BSScriptCompiledScriptLoader_3 {
struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_UnlinkedTypes_Function(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_BSScript_BSScriptCompiledScriptLoader_3(ScatterTable* table, ScatterEntry* entries, uint32_t auiHashValue, const ScatterEntry* apEntry)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(auiHashValue) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_UnlinkedTypes_Function(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_uint64(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), apEntry, sizeof(*apEntry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_BSScript_BSScriptCompiledScriptLoader_3

// @f4 0x14272f230  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_ObjVariable {
struct SetEntry
{
    uint64_t key;
    uint64_t data[2];
    SetEntry* next;
};

struct SetTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    SetEntry* chainEnd;
};

extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

inline SetEntry* GetFreeEntry(SetTable* table, SetEntry* entries)
{
    SetEntry* result = 0;
    if (table->freeCount) {
        do {
            table->freeCursor = (table->freeCursor - 1) & (table->capacity - 1);
            SetEntry* entry = &entries[table->freeCursor];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        --table->freeCount;
    }
    return result;
}

// Inserts a copy of value at its hash slot; a slot held by another chain's entry is moved to a free slot first.
bool BSTScatterTableKernel_SetAt_ObjVariable(SetTable* table, SetEntry* entries, uint32_t auiHashValue, const SetEntry* apEntry)
{
    if (entries) {
    SetEntry* bucket = &entries[size_t(auiHashValue) & (table->capacity - 1)];
    if (!bucket->next) {
        memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
        bucket->next = table->chainEnd;
        --table->freeCount;
        return true;
    }
    SetEntry* freeEntry = GetFreeEntry(table, entries);
    uint32_t residentHash;
    BSCRC32_GenerateCRC_uint64(&residentHash, bucket->key, 0);
    SetEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
    if (bucket == home) {
        memcpy_s(freeEntry, sizeof(*freeEntry), apEntry, sizeof(*apEntry));
        freeEntry->next = bucket->next;
        bucket->next = freeEntry;
    } else {
        while (home->next != bucket) {
            home = home->next;
        }
        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
        home->next = freeEntry;
        memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
        bucket->next = table->chainEnd;
    }
    return true;
    }
    return false;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_ObjVariable

// @f4 0x14272f3d0  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_BSScript_BSScriptCompiledScriptLoader_4 {
struct SetEntry
{
    uint64_t key;
    uint64_t data[2];
    SetEntry* next;
};

struct SetTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    SetEntry* chainEnd;
};

extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

inline SetEntry* GetFreeEntry(SetTable* table, SetEntry* entries)
{
    SetEntry* result = 0;
    if (table->freeCount) {
        do {
            table->freeCursor = (table->freeCursor - 1) & (table->capacity - 1);
            SetEntry* entry = &entries[table->freeCursor];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        --table->freeCount;
    }
    return result;
}

// Inserts a copy of value at its hash slot; a slot held by another chain's entry is moved to a free slot first.
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_BSScript_BSScriptCompiledScriptLoader_4(SetTable* table, SetEntry* entries, uint32_t auiHashValue, const SetEntry* apEntry)
{
    if (entries) {
    SetEntry* bucket = &entries[size_t(auiHashValue) & (table->capacity - 1)];
    if (!bucket->next) {
        memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
        bucket->next = table->chainEnd;
        --table->freeCount;
        return true;
    }
    SetEntry* freeEntry = GetFreeEntry(table, entries);
    uint32_t residentHash;
    BSCRC32_GenerateCRC_uint64(&residentHash, bucket->key, 0);
    SetEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
    if (bucket == home) {
        memcpy_s(freeEntry, sizeof(*freeEntry), apEntry, sizeof(*apEntry));
        freeEntry->next = bucket->next;
        bucket->next = freeEntry;
    } else {
        while (home->next != bucket) {
            home = home->next;
        }
        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
        home->next = freeEntry;
        memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
        bucket->next = table->chainEnd;
    }
    return true;
    }
    return false;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_BSScript_BSScriptCompiledScriptLoader_4

// @f4 0x14272f5a0  bscore/BSTScatterTable.h:1120
namespace ns_BSTScatterTableBase_SetAtIfNotPresentImpl_BSFixedString_BSScript_UnlinkedTypes_BSScriptCompiledScriptLoader_4 {
// Folds an eight-byte value into a CRC-32 hash, writing the result.
void BSCRC32_GenerateCRC_uint64(unsigned int* a_result, unsigned __int64 a_value, unsigned int a_seed);


// A scatter (open hash) table keyed by an eight-byte value, its entries at +0x20.
struct ScatterTable
{
	unsigned int m_unk00;                  // 00
	unsigned int m_capacity;               // 04
	unsigned int m_free;                   // 08
	unsigned int m_good;                   // 0C
	ScatterEntry* m_sentinel;    // 10
	void* m_unk18;                         // 18
	ScatterEntry* m_entries;     // 20

	// Places the key in the entries: 0 when the table is full (the table is grown and the call repeated), 1 when
	// inserted, otherwise already present. The value and the flag are not read by this table kind.
	int BSTScatterTableKernel_SetAtIfNotPresent_ObjStruct(ScatterEntry* a_entries, unsigned int a_hash, const unsigned __int64& a_key,
		void* a_value, bool* a_inserted);
	void BSTScatterTableBase_Rehash_ObjStruct();  // grows the table

	bool BSTScatterTableBase_SetAtIfNotPresentImpl_BSFixedString_BSScript_UnlinkedTypes_BSScriptCompiledScriptLoader_4(const unsigned __int64& a_key, void* a_value);
};

// The key's CRC-32 hash.
inline unsigned int HashKey(const unsigned __int64& a_key)
{
	unsigned int hash;
	BSCRC32_GenerateCRC_uint64(&hash, a_key, 0);
	return hash;
}

// Inserts the key with its value, growing the table while it is full; true when the key was new.
bool ScatterTable::BSTScatterTableBase_SetAtIfNotPresentImpl_BSFixedString_BSScript_UnlinkedTypes_BSScriptCompiledScriptLoader_4(const unsigned __int64& aKey, void* aValue)
{
	unsigned int hash = HashKey(aKey);
	bool functor;
	int result;
	while ((result = BSTScatterTableKernel_SetAtIfNotPresent_ObjStruct(m_entries, hash, aKey, aValue, &functor)) == 0)
		BSTScatterTableBase_Rehash_ObjStruct();
	return result == 1;
}
}   // namespace ns_BSTScatterTableBase_SetAtIfNotPresentImpl_BSFixedString_BSScript_UnlinkedTypes_BSScriptCompiledScriptLoader_4

// @f4 0x14272f640  bscore/BSTScatterTable.h:1120
namespace ns_BSTScatterTableBase_SetAtIfNotPresentImpl_BSFixedString_BSScript_UnlinkedTypes_BSScriptCompiledScriptLoader_5 {
// Folds an eight-byte value into a CRC-32 hash, writing the result.
void BSCRC32_GenerateCRC_uint64(unsigned int* a_result, unsigned __int64 a_value, unsigned int a_seed);


// A scatter (open hash) table keyed by an eight-byte value, its entries at +0x20.
struct ScatterTable
{
	unsigned int m_unk00;                  // 00
	unsigned int m_capacity;               // 04
	unsigned int m_free;                   // 08
	unsigned int m_good;                   // 0C
	ScatterEntry* m_sentinel;    // 10
	void* m_unk18;                         // 18
	ScatterEntry* m_entries;     // 20

	// Places the key in the entries: 0 when the table is full (the table is grown and the call repeated), 1 when
	// inserted, otherwise already present. The value and the flag are not read by this table kind.
	int BSTScatterTableKernel_SetAtIfNotPresent_Property(ScatterEntry* a_entries, unsigned int a_hash, const unsigned __int64& a_key,
		void* a_value, bool* a_inserted);
	void BSTScatterTableBase_Rehash_Property();  // grows the table

	bool BSTScatterTableBase_SetAtIfNotPresentImpl_BSFixedString_BSScript_UnlinkedTypes_BSScriptCompiledScriptLoader_5(const unsigned __int64& a_key, void* a_value);
};

// The key's CRC-32 hash.
inline unsigned int HashKey(const unsigned __int64& a_key)
{
	unsigned int hash;
	BSCRC32_GenerateCRC_uint64(&hash, a_key, 0);
	return hash;
}

// Inserts the key with its value, growing the table while it is full; true when the key was new.
bool ScatterTable::BSTScatterTableBase_SetAtIfNotPresentImpl_BSFixedString_BSScript_UnlinkedTypes_BSScriptCompiledScriptLoader_5(const unsigned __int64& aKey, void* aValue)
{
	unsigned int hash = HashKey(aKey);
	bool functor;
	int result;
	while ((result = BSTScatterTableKernel_SetAtIfNotPresent_Property(m_entries, hash, aKey, aValue, &functor)) == 0)
		BSTScatterTableBase_Rehash_Property();
	return result == 1;
}
}   // namespace ns_BSTScatterTableBase_SetAtIfNotPresentImpl_BSFixedString_BSScript_UnlinkedTypes_BSScriptCompiledScriptLoader_5

// @f4 0x14272f6e0  bscore/BSTScatterTable.h:1120
namespace ns_BSTScatterTableBase_SetAtIfNotPresentImpl_BSFixedString_BSScript_UnlinkedTypes_BSScriptCompiledScriptLoader_6 {
// Folds an eight-byte value into a CRC-32 hash, writing the result.
void BSCRC32_GenerateCRC_uint64(unsigned int* a_result, unsigned __int64 a_value, unsigned int a_seed);


// A scatter (open hash) table keyed by an eight-byte value, its entries at +0x20.
struct ScatterTable
{
	unsigned int m_unk00;                  // 00
	unsigned int m_capacity;               // 04
	unsigned int m_free;                   // 08
	unsigned int m_good;                   // 0C
	ScatterEntry* m_sentinel;    // 10
	void* m_unk18;                         // 18
	ScatterEntry* m_entries;     // 20

	// Places the key in the entries: 0 when the table is full (the table is grown and the call repeated), 1 when
	// inserted, otherwise already present. The value and the flag are not read by this table kind.
	int BSTScatterTableKernel_SetAtIfNotPresent_ObjVariable(ScatterEntry* a_entries, unsigned int a_hash, const unsigned __int64& a_key,
		void* a_value, bool* a_inserted);
	void BSTScatterTableBase_Rehash_ObjVariable();  // grows the table

	bool BSTScatterTableBase_SetAtIfNotPresentImpl_BSFixedString_BSScript_UnlinkedTypes_BSScriptCompiledScriptLoader_6(const unsigned __int64& a_key, void* a_value);
};

// The key's CRC-32 hash.
inline unsigned int HashKey(const unsigned __int64& a_key)
{
	unsigned int hash;
	BSCRC32_GenerateCRC_uint64(&hash, a_key, 0);
	return hash;
}

// Inserts the key with its value, growing the table while it is full; true when the key was new.
bool ScatterTable::BSTScatterTableBase_SetAtIfNotPresentImpl_BSFixedString_BSScript_UnlinkedTypes_BSScriptCompiledScriptLoader_6(const unsigned __int64& aKey, void* aValue)
{
	unsigned int hash = HashKey(aKey);
	bool functor;
	int result;
	while ((result = BSTScatterTableKernel_SetAtIfNotPresent_ObjVariable(m_entries, hash, aKey, aValue, &functor)) == 0)
		BSTScatterTableBase_Rehash_ObjVariable();
	return result == 1;
}
}   // namespace ns_BSTScatterTableBase_SetAtIfNotPresentImpl_BSFixedString_BSScript_UnlinkedTypes_BSScriptCompiledScriptLoader_6

// @f4 0x14272f780  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_uchar_BSScriptCompiledScriptLoader_2 {
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_uchar_BSScriptCompiledScriptLoader(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_uchar_BSTScatterTableScrapAllocator(HashMap* map);

void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_uchar_BSScriptCompiledScriptLoader_2(HashMap* map, void** aKey, void** aValue)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_uchar_BSScriptCompiledScriptLoader(map, map->entries, keyHash, aKey, aValue, &result))
        BSTScatterTableBase_Rehash_uchar_BSTScatterTableScrapAllocator(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_uchar_BSScriptCompiledScriptLoader_2

// @f4 0x14272f810  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_BSScriptCompiledScriptLoader_2 {
struct Entry;
struct Resource;

struct ResourceTable
{
    uint32_t growthPolicy;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeHint;
    Entry* chainEnd;
    void* allocator;
    Entry* entries;
};

void BSCRC32_GenerateCRC_uint64(uint32_t* hash, const char* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BSScriptCompiledScriptLoader(ResourceTable* table, Entry* entries, uint32_t hash,
    const char* const& key, Resource* resource, bool* inserted);
void BSTScatterTableBase_Rehash_BSTScrapHashMap_Function(ResourceTable* table);

void BSTScatterTableBase_SetAtImpl_BSScriptCompiledScriptLoader_2(ResourceTable* table, const char* const& aKey, Resource* aValue)
{
    uint32_t hashOutput;
    BSCRC32_GenerateCRC_uint64(&hashOutput, aKey, 0);
    const uint32_t hash = hashOutput;
    bool inserted;
    while (!BSTScatterTableKernel_SetAt_BSScriptCompiledScriptLoader(table, table->entries, hash, aKey, aValue, &inserted))
        BSTScatterTableBase_Rehash_BSTScrapHashMap_Function(table);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSScriptCompiledScriptLoader_2

// @f4 0x14272f8a0  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_BSScript_BSScriptCompiledScriptLoader_3 {
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_BSScript_BSScriptCompiledScriptLoader(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_UnlinkedTypes_Function(HashMap* map);

void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_BSScript_BSScriptCompiledScriptLoader_3(HashMap* map, void** aKey, void** aValue)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_BSScript_BSScriptCompiledScriptLoader(map, map->entries, keyHash, aKey, aValue, &result))
        BSTScatterTableBase_Rehash_UnlinkedTypes_Function(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_BSScript_BSScriptCompiledScriptLoader_3

// @f4 0x14272f930  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_BSScript_BSScriptCompiledScriptLoader_4 {
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_BSScript_BSScriptCompiledScriptLoader_2(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_ByteCode(HashMap* map);

void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_BSScript_BSScriptCompiledScriptLoader_4(HashMap* map, void** aKey, void** aValue)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_BSScript_BSScriptCompiledScriptLoader_2(map, map->entries, keyHash, aKey, aValue, &result))
        BSTScatterTableBase_Rehash_ByteCode(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_BSScript_BSScriptCompiledScriptLoader_4

// @f4 0x14272ff20  bsscript/BSScriptUnlinkedTypes.h:169
namespace ns_BSScript_UnlinkedTypes_Function_Swap {
struct Function;
struct Object2;

struct Function
{
    uint8_t pad0[0x8];
    unsigned char m8;
    uint8_t pad9[0x7];
    unsigned char bNative;
    unsigned char bStatic;
    uint8_t pad12[0x2];
    int eFunctionType;
    int uiUserFlags;
    uint8_t pad1c[0x4];
    void* ArgumentNamesA_pScrapHeap;
    void* ArgumentNamesA_pBuffer;
    int ArgumentNamesA_uiAllocSize;
    uint8_t pad34[0x4];
    int ArgumentNamesA_iSize;
    uint8_t pad3c[0x4];
    void* ArgumentTypesA_pScrapHeap;
    void* ArgumentTypesA_pBuffer;
    int ArgumentTypesA_uiAllocSize;
    uint8_t pad54[0x4];
    int ArgumentTypesA_iSize;
    uint8_t pad5c[0x4];
    void* LocalNamesA_pScrapHeap;
    void* LocalNamesA_pBuffer;
    int LocalNamesA_uiAllocSize;
    uint8_t pad74[0x4];
    int LocalNamesA_iSize;
    uint8_t pad7c[0x4];
    void* LocalTypesA_pScrapHeap;
    void* LocalTypesA_pBuffer;
    int LocalTypesA_uiAllocSize;
    uint8_t pad94[0x4];
    int LocalTypesA_iSize;
    uint8_t pad9c[0x4];
    unsigned char ma0;
};

struct Object2
{
    uint8_t pad0[0x8];
    unsigned char m8;
    uint8_t pad9[0x7];
    unsigned char m10;
    unsigned char m11;
    uint8_t pad12[0x2];
    int m14;
    int m18;
    uint8_t pad1c[0x4];
    void* m20;
    void* m28;
    int m30;
    uint8_t pad34[0x4];
    int m38;
    uint8_t pad3c[0x4];
    void* m40;
    void* m48;
    int m50;
    uint8_t pad54[0x4];
    int m58;
    uint8_t pad5c[0x4];
    void* m60;
    void* m68;
    int m70;
    uint8_t pad74[0x4];
    int m78;
    uint8_t pad7c[0x4];
    void* m80;
    void* m88;
    int m90;
    uint8_t pad94[0x4];
    int m98;
    uint8_t pad9c[0x4];
    unsigned char ma0;
};

void BSFixedString_ctor_3(void*, void*);
void BSFixedString_dtor(void*);
void BSFixedString_operator_assign_2(void*, void*);
void BSScript_UnlinkedTypes_InstructionStream_Swap(void*, void*);

void BSScript_UnlinkedTypes_Function_Swap(Object2* apArg1, Function* arOther)
{
    {
        __int64 tmp;
        BSFixedString_ctor_3(&tmp, arOther);
        BSFixedString_operator_assign_2(arOther, apArg1);
        BSFixedString_operator_assign_2(apArg1, &tmp);
        BSFixedString_dtor(&tmp);
        BSFixedString_ctor_3(&tmp, &arOther->m8);
        BSFixedString_operator_assign_2(&arOther->m8, &apArg1->m8);
        BSFixedString_operator_assign_2(&apArg1->m8, &tmp);
        BSFixedString_dtor(&tmp);
    }
    int value = arOther->bNative;
    (&arOther->bNative)[0] = apArg1->m10;
    (&apArg1->m10)[0] = value;
    int value3 = arOther->bStatic;
    (&arOther->bStatic)[0] = apArg1->m11;
    (&apArg1->m11)[0] = value3;
    int value5 = arOther->eFunctionType;
    (&arOther->eFunctionType)[0] = apArg1->m14;
    (&apArg1->m14)[0] = value5;
    int value7 = arOther->uiUserFlags;
    (&arOther->uiUserFlags)[0] = apArg1->m18;
    (&apArg1->m18)[0] = value7;
    int value9 = arOther->ArgumentNamesA_iSize;
    (&arOther->ArgumentNamesA_iSize)[0] = apArg1->m38;
    (&apArg1->m38)[0] = value9;
    void* value11 = arOther->ArgumentNamesA_pScrapHeap;
    (&arOther->ArgumentNamesA_pScrapHeap)[0] = apArg1->m20;
    (&apArg1->m20)[0] = value11;
    void* value13 = arOther->ArgumentNamesA_pBuffer;
    (&arOther->ArgumentNamesA_pBuffer)[0] = apArg1->m28;
    (&apArg1->m28)[0] = value13;
    int value15 = arOther->ArgumentNamesA_uiAllocSize;
    (&arOther->ArgumentNamesA_uiAllocSize)[0] = apArg1->m30;
    (&apArg1->m30)[0] = value15;
    int value17 = arOther->ArgumentTypesA_iSize;
    (&arOther->ArgumentTypesA_iSize)[0] = apArg1->m58;
    (&apArg1->m58)[0] = value17;
    void* value19 = arOther->ArgumentTypesA_pScrapHeap;
    (&arOther->ArgumentTypesA_pScrapHeap)[0] = apArg1->m40;
    (&apArg1->m40)[0] = value19;
    void* value21 = arOther->ArgumentTypesA_pBuffer;
    (&arOther->ArgumentTypesA_pBuffer)[0] = apArg1->m48;
    (&apArg1->m48)[0] = value21;
    int value23 = arOther->ArgumentTypesA_uiAllocSize;
    (&arOther->ArgumentTypesA_uiAllocSize)[0] = apArg1->m50;
    (&apArg1->m50)[0] = value23;
    int value25 = arOther->LocalNamesA_iSize;
    (&arOther->LocalNamesA_iSize)[0] = apArg1->m78;
    (&apArg1->m78)[0] = value25;
    void* value27 = arOther->LocalNamesA_pScrapHeap;
    (&arOther->LocalNamesA_pScrapHeap)[0] = apArg1->m60;
    (&apArg1->m60)[0] = value27;
    void* value29 = arOther->LocalNamesA_pBuffer;
    (&arOther->LocalNamesA_pBuffer)[0] = apArg1->m68;
    (&apArg1->m68)[0] = value29;
    int value31 = arOther->LocalNamesA_uiAllocSize;
    (&arOther->LocalNamesA_uiAllocSize)[0] = apArg1->m70;
    (&apArg1->m70)[0] = value31;
    int value33 = arOther->LocalTypesA_iSize;
    (&arOther->LocalTypesA_iSize)[0] = apArg1->m98;
    (&apArg1->m98)[0] = value33;
    void* value35 = arOther->LocalTypesA_pScrapHeap;
    (&arOther->LocalTypesA_pScrapHeap)[0] = apArg1->m80;
    (&apArg1->m80)[0] = value35;
    void* value37 = (&arOther->LocalTypesA_pBuffer)[0];
    (&arOther->LocalTypesA_pBuffer)[0] = apArg1->m88;
    (&apArg1->m88)[0] = value37;
    int value39 = arOther->LocalTypesA_uiAllocSize;
    (&arOther->LocalTypesA_uiAllocSize)[0] = apArg1->m90;
    (&apArg1->m90)[0] = value39;
    BSScript_UnlinkedTypes_InstructionStream_Swap(&apArg1->ma0, &arOther->ma0);
}
}   // namespace ns_BSScript_UnlinkedTypes_Function_Swap

// @f4 0x142730110  bsscript/BSScriptUnlinkedTypes.h:420
namespace ns_BSScript_UnlinkedTypes_FunctionDebugInfo_Swap {
struct FunctionDebugInfo;
struct Object2;

struct FunctionDebugInfo
{
    int eFunctionType; // +0x0
    uint8_t pad4[0x4];
    unsigned char m8; // +0x8
    uint8_t pad9[0x7];
    unsigned char m10; // +0x10
    uint8_t pad11[0x7];
    unsigned char m18; // +0x18
    uint8_t pad19[0x7];
    void* InstructionLineNumberA_pScrapHeap; // +0x20
    void* InstructionLineNumberA_pBuffer; // +0x28
    int InstructionLineNumberA_uiAllocSize; // +0x30
    uint8_t pad34[0x4];
    int InstructionLineNumberA_iSize; // +0x38
    void Swap(Object2* apArg2);
};

struct Object2
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    unsigned char m8; // +0x8
    uint8_t pad9[0x7];
    unsigned char m10; // +0x10
    uint8_t pad11[0x7];
    unsigned char m18; // +0x18
    uint8_t pad19[0x7];
    void* m20; // +0x20
    void* m28; // +0x28
    int m30; // +0x30
    uint8_t pad34[0x4];
    int m38; // +0x38
};

void BSFixedString_ctor_3(void*, void*);
void BSFixedString_dtor(void*);
void BSFixedString_operator_assign_2(void*, void*);

void FunctionDebugInfo::Swap(Object2* arOther)
{
    __int64 tmp;
    int value = arOther->m0;
    arOther->m0 = eFunctionType;
    eFunctionType = value;
    BSFixedString_ctor_3(&tmp, &arOther->m8);
    BSFixedString_operator_assign_2(&arOther->m8, &m8);
    BSFixedString_operator_assign_2(&m8, &tmp);
    BSFixedString_dtor(&tmp);
    BSFixedString_ctor_3(&tmp, &arOther->m10);
    BSFixedString_operator_assign_2(&arOther->m10, &m10);
    BSFixedString_operator_assign_2(&m10, &tmp);
    BSFixedString_dtor(&tmp);
    BSFixedString_ctor_3(&tmp, &arOther->m18);
    BSFixedString_operator_assign_2(&arOther->m18, &m18);
    BSFixedString_operator_assign_2(&m18, &tmp);
    BSFixedString_dtor(&tmp);
    int value3 = arOther->m38;
    arOther->m38 = InstructionLineNumberA_iSize;
    InstructionLineNumberA_iSize = value3;
    void* value5 = (&arOther->m20)[0];
    (&arOther->m20)[0] = (&InstructionLineNumberA_pScrapHeap)[0];
    (&InstructionLineNumberA_pScrapHeap)[0] = value5;
    void* value7 = arOther->m28;
    arOther->m28 = InstructionLineNumberA_pBuffer;
    InstructionLineNumberA_pBuffer = value7;
    int value9 = arOther->m30;
    arOther->m30 = (&InstructionLineNumberA_uiAllocSize)[0];
    int value10 = InstructionLineNumberA_uiAllocSize;
    InstructionLineNumberA_uiAllocSize = value9;
}
}   // namespace ns_BSScript_UnlinkedTypes_FunctionDebugInfo_Swap

// @f4 0x142730330  bsscript/BSScriptUnlinkedTypes.h:486
// BSScript_UnlinkedTypes_StructOrderInfo_Swap: 198 bytes.
// Swap two engine records that own two pointer-sized handles plus several scalar fields.

extern "C" {
void* BSFixedString_ctor_3(void* dst, void* src);
void* BSFixedString_operator_assign_2(void* lhs, void* rhs);
void BSFixedString_dtor(void* holder);
}

struct SwapRecord {
    uint64_t handle0;
    uint64_t handle1;
    uint64_t field10;
    uint64_t field18;
    uint32_t field20;
    uint32_t padding24;
    uint32_t field28;
};

template <class T>
static void swapValue(T& lhs, T& rhs)
{
    T saved = lhs;
    lhs = rhs;
    rhs = saved;
}

void BSScript_UnlinkedTypes_StructOrderInfo_Swap(SwapRecord* first, SwapRecord* second)
{
    uint64_t temporary;

    BSFixedString_ctor_3(&temporary, &second->handle0);
    BSFixedString_operator_assign_2(&second->handle0, &first->handle0);
    BSFixedString_operator_assign_2(&first->handle0, &temporary);
    BSFixedString_dtor(&temporary);

    BSFixedString_ctor_3(&temporary, &second->handle1);
    BSFixedString_operator_assign_2(&second->handle1, &first->handle1);
    BSFixedString_operator_assign_2(&first->handle1, &temporary);
    BSFixedString_dtor(&temporary);

    swapValue(second->field28, first->field28);
    swapValue(second->field10, first->field10);
    swapValue(second->field18, first->field18);
    swapValue(second->field20, first->field20);
}

// @f4 0x142730630  bsscript/BSScriptCompiledScriptLoader.h:67
namespace ns_BSScript_CompiledScriptLoader_VersionOlderThan {
struct CompiledScriptLoader
{
    char pad[0x30];
    uint8_t ucFileMajorVersion;
    uint8_t ucFileMinorVersion;
    bool VersionOlderThan(uint8_t major, uint8_t minor);
};

bool CompiledScriptLoader::VersionOlderThan(uint8_t ucTargetMajor, uint8_t ucTargetMinor)
{
    if (ucFileMajorVersion < ucTargetMajor || (ucFileMajorVersion == ucTargetMajor && ucFileMinorVersion < ucTargetMinor)) return true;
    return false;
}
}   // namespace ns_BSScript_CompiledScriptLoader_VersionOlderThan

// @f4 0x142b489a0  bsscript/bsscriptconstants.h:46
namespace ns_init_BSScript_Constants_sBaseObjectNameC_BSScriptCompiledScriptLoader {
class BSFixedString;

extern BSFixedString sBaseObjectNameC_BSScriptCompiledScriptLoader;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sBaseObjectNameC_BSScriptCompiledScriptLoader();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sBaseObjectNameC_BSScriptCompiledScriptLoader()
{
    BSFixedString_ctor_char(&sBaseObjectNameC_BSScriptCompiledScriptLoader, "ScriptObject");
    atexit_atonexit(atexit_BSScript_Constants_sBaseObjectNameC_BSScriptCompiledScriptLoader);
}
}   // namespace ns_init_BSScript_Constants_sBaseObjectNameC_BSScriptCompiledScriptLoader

// @f4 0x142b489d0  bsscript/bsscriptconstants.h:42
namespace ns_init_BSScript_Constants_sEmptyStateNameC_BSScriptCompiledScriptLoader {
extern unsigned char str_empty[];
extern unsigned char sEmptyStateNameC_BSScriptCompiledScriptLoader[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sEmptyStateNameC_BSScriptCompiledScriptLoader();

void init_BSScript_Constants_sEmptyStateNameC_BSScriptCompiledScriptLoader()
{
    BSFixedString_ctor_char(sEmptyStateNameC_BSScriptCompiledScriptLoader, str_empty);
    atexit_atonexit(atexit_BSScript_Constants_sEmptyStateNameC_BSScriptCompiledScriptLoader);
}
}   // namespace ns_init_BSScript_Constants_sEmptyStateNameC_BSScriptCompiledScriptLoader

// @f4 0x142b48a00  bsscript/BSScriptCompiledScriptLoader.cpp:22
namespace ns_init_BSScript_sEmptyStatePrintableNameC {
class BSFixedString;

extern BSFixedString sEmptyStatePrintableNameC;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_sEmptyStatePrintableNameC();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_sEmptyStatePrintableNameC()
{
    BSFixedString_ctor_char(&sEmptyStatePrintableNameC, "<empty state>");
    atexit_atonexit(atexit_BSScript_sEmptyStatePrintableNameC);
}
}   // namespace ns_init_BSScript_sEmptyStatePrintableNameC

// @f4 0x142b48a30  bsscript/bsscriptconstants.h:45
namespace ns_init_BSScript_Constants_sSelfVarNameC_BSScriptCompiledScriptLoader {
class BSFixedString;

extern BSFixedString sSelfVarNameC_BSScriptCompiledScriptLoader;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sSelfVarNameC_BSScriptCompiledScriptLoader();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sSelfVarNameC_BSScriptCompiledScriptLoader()
{
    BSFixedString_ctor_char(&sSelfVarNameC_BSScriptCompiledScriptLoader, "self");
    atexit_atonexit(atexit_BSScript_Constants_sSelfVarNameC_BSScriptCompiledScriptLoader);
}
}   // namespace ns_init_BSScript_Constants_sSelfVarNameC_BSScriptCompiledScriptLoader

// @f4 0x142b48a60  bsscript/bsscriptconstants.h:44
namespace ns_init_BSScript_Constants_sStateVarNameC_BSScriptCompiledScriptLoader {
class BSFixedString;

extern BSFixedString sStateVarNameC_BSScriptCompiledScriptLoader;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sStateVarNameC_BSScriptCompiledScriptLoader();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sStateVarNameC_BSScriptCompiledScriptLoader()
{
    BSFixedString_ctor_char(&sStateVarNameC_BSScriptCompiledScriptLoader, "::State");
    atexit_atonexit(atexit_BSScript_Constants_sStateVarNameC_BSScriptCompiledScriptLoader);
}
}   // namespace ns_init_BSScript_Constants_sStateVarNameC_BSScriptCompiledScriptLoader

// @f4 0x142b48a90  bsscript/bsscriptconstants.h:43
namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BSScriptCompiledScriptLoader {
extern unsigned char str_empty[];
extern unsigned char sUngroupedPropertyGroupNameC_BSScriptCompiledScriptLoader[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BSScriptCompiledScriptLoader();

void init_BSScript_Constants_sUngroupedPropertyGroupNameC_BSScriptCompiledScriptLoader()
{
    BSFixedString_ctor_char(sUngroupedPropertyGroupNameC_BSScriptCompiledScriptLoader, str_empty);
    atexit_atonexit(atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BSScriptCompiledScriptLoader);
}
}   // namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BSScriptCompiledScriptLoader

// @f4 0x142b48ac0  bsscript/BSScriptCompiledScriptLoader.cpp:25
namespace ns_init_BSScript_sUnknownComputerNameC {
class BSFixedString;

extern BSFixedString sUnknownComputerNameC;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_sUnknownComputerNameC();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_sUnknownComputerNameC()
{
    BSFixedString_ctor_char(&sUnknownComputerNameC, "<unknown computer>");
    atexit_atonexit(atexit_BSScript_sUnknownComputerNameC);
}
}   // namespace ns_init_BSScript_sUnknownComputerNameC

// @f4 0x142b48af0  bsscript/BSScriptCompiledScriptLoader.cpp:23
namespace ns_init_BSScript_sUnknownFilenameC {
class BSFixedString;

extern BSFixedString sUnknownFilenameC;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_sUnknownFilenameC();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_sUnknownFilenameC()
{
    BSFixedString_ctor_char(&sUnknownFilenameC, "<unknown file>");
    atexit_atonexit(atexit_BSScript_sUnknownFilenameC);
}
}   // namespace ns_init_BSScript_sUnknownFilenameC

// @f4 0x142b48b20  bsscript/BSScriptCompiledScriptLoader.cpp:24
namespace ns_init_BSScript_sUnknownUsernameC {
class BSFixedString;

extern BSFixedString sUnknownUsernameC;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_sUnknownUsernameC();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_sUnknownUsernameC()
{
    BSFixedString_ctor_char(&sUnknownUsernameC, "<unknown user>");
    atexit_atonexit(atexit_BSScript_sUnknownUsernameC);
}
}   // namespace ns_init_BSScript_sUnknownUsernameC

// @f4 0x142c07980
namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BSScriptCompiledScriptLoader {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sBaseObjectNameC_BSScriptCompiledScriptLoader;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sBaseObjectNameC_BSScriptCompiledScriptLoader() { BSFixedString_dtor(&sBaseObjectNameC_BSScriptCompiledScriptLoader); }
}   // namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BSScriptCompiledScriptLoader

// @f4 0x142c07990
namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BSScriptCompiledScriptLoader {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sEmptyStateNameC_BSScriptCompiledScriptLoader;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sEmptyStateNameC_BSScriptCompiledScriptLoader() { BSFixedString_dtor(&sEmptyStateNameC_BSScriptCompiledScriptLoader); }
}   // namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BSScriptCompiledScriptLoader

// @f4 0x142c079a0
namespace ns_atexit_BSScript_sEmptyStatePrintableNameC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sEmptyStatePrintableNameC;
void BSFixedString_dtor(void *object);

void atexit_BSScript_sEmptyStatePrintableNameC() { BSFixedString_dtor(&sEmptyStatePrintableNameC); }
}   // namespace ns_atexit_BSScript_sEmptyStatePrintableNameC

// @f4 0x142c079b0
namespace ns_atexit_BSScript_Constants_sSelfVarNameC_BSScriptCompiledScriptLoader {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sSelfVarNameC_BSScriptCompiledScriptLoader;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sSelfVarNameC_BSScriptCompiledScriptLoader() { BSFixedString_dtor(&sSelfVarNameC_BSScriptCompiledScriptLoader); }
}   // namespace ns_atexit_BSScript_Constants_sSelfVarNameC_BSScriptCompiledScriptLoader

// @f4 0x142c079c0
namespace ns_atexit_BSScript_Constants_sStateVarNameC_BSScriptCompiledScriptLoader {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sStateVarNameC_BSScriptCompiledScriptLoader;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sStateVarNameC_BSScriptCompiledScriptLoader() { BSFixedString_dtor(&sStateVarNameC_BSScriptCompiledScriptLoader); }
}   // namespace ns_atexit_BSScript_Constants_sStateVarNameC_BSScriptCompiledScriptLoader

// @f4 0x142c079d0
namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BSScriptCompiledScriptLoader {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUngroupedPropertyGroupNameC_BSScriptCompiledScriptLoader;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BSScriptCompiledScriptLoader() { BSFixedString_dtor(&sUngroupedPropertyGroupNameC_BSScriptCompiledScriptLoader); }
}   // namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BSScriptCompiledScriptLoader

// @f4 0x142c079e0
namespace ns_atexit_BSScript_sUnknownComputerNameC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUnknownComputerNameC;
void BSFixedString_dtor(void *object);

void atexit_BSScript_sUnknownComputerNameC() { BSFixedString_dtor(&sUnknownComputerNameC); }
}   // namespace ns_atexit_BSScript_sUnknownComputerNameC

// @f4 0x142c079f0
namespace ns_atexit_BSScript_sUnknownFilenameC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUnknownFilenameC;
void BSFixedString_dtor(void *object);

void atexit_BSScript_sUnknownFilenameC() { BSFixedString_dtor(&sUnknownFilenameC); }
}   // namespace ns_atexit_BSScript_sUnknownFilenameC

// @f4 0x142c07a00
namespace ns_atexit_BSScript_sUnknownUsernameC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUnknownUsernameC;
void BSFixedString_dtor(void *object);

void atexit_BSScript_sUnknownUsernameC() { BSFixedString_dtor(&sUnknownUsernameC); }
}   // namespace ns_atexit_BSScript_sUnknownUsernameC
