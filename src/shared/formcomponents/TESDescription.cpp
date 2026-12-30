// Functions of shared/formcomponents/TESDescription in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdlib.h>
#include "NiRefObject.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <xmmintrin.h>
#include <new>
#include "BSScrapArray.h"
#include "TESForm.h"
#include <atomic>
#include <ctype.h>
#include <string.h>
#include <stdint.h>
#include <intrin.h>
#include "shared/BGSLocalizedStringDL.h"
#include "types/ScrapHeap.h"

// @f4 0x14014fa00  shared/formcomponents/TESDescription.cpp:67
extern void BGSLocalizedStringDL_ctor(BGSLocalizedStringDL *string);
class TESDescription {
public:
  TESDescription();
  virtual ~TESDescription();
  uint32_t fileOffset;
  uint32_t chunkOffset;
  BGSLocalizedStringDL descriptionText;
};

// src: RTTI and modding community TESDescription layout.
TESDescription::TESDescription() {
  BGSLocalizedStringDL_ctor(&descriptionText);
  fileOffset = 0;
  chunkOffset = 0;
}

// @f4 0x14014fa40  shared/formcomponents/TESDescription.cpp:79
// AlchemyItem virtual slot 2 (RTTI). The form keeps its source-file list at
// offset 0x08 (the pointer TESForm::GetFile walks); this override detaches the
// form from that list by clearing the pointer.
struct Self {
    void* vtable;
    void* fileList;
};

void TESDescription_InitializeDataComponent(Self* self)
{
    memset(&self->fileList, 0, sizeof(self->fileList));
}

// @f4 0x14014fa50  shared/formcomponents/TESDescription.cpp:89
// Does nothing (an empty override or callback).
void TESDescription_ClearDataComponent()
{
}

// @f4 0x14014faf0  shared/formcomponents/TESDescription.cpp:164
namespace ns_TESDescription_GetDescription {
class BSString;
struct DataLoadState {
    char unk0000[0x1010];
    bool loading;
};
extern DataLoadState* BSTSingletonSDMBase_pinstanceS_TESDataHandler;

// A form component holding the form's description text.  src: F4SE 0.6.23 (GameFormComponents.h)
class TESDescription {
public:
    virtual ~TESDescription();
    void Get(BSString* out, TESForm* parent);
};

void TESDescription_LoadDescriptionFromFile(TESDescription* self, BSString* out, TESForm* parent);

// Reads the description into `out`; the owning form is found from the component when not given.
void TESDescription::Get(BSString* arOutString, TESForm* apForm)
{
    if (BSTSingletonSDMBase_pinstanceS_TESDataHandler->loading)
        return;
    if (!apForm)
        apForm = dynamic_cast<TESForm*>(this);
    TESDescription_LoadDescriptionFromFile(this, arOutString, apForm);
}
}   // namespace ns_TESDescription_GetDescription

// @f4 0x14014fb50  shared/formcomponents/TESDescription.cpp:186
namespace ns_TESDescription_GetDescriptionFormatted {
extern unsigned char TESForm_RTTI_Type_Descriptor[];
extern unsigned char TESDescription_RTTI_Type_Descriptor[];
extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned char MemoryManager_Instance_uiinitFence[];
extern unsigned char BSTSingletonSDMBase_pinstanceS_TESDataHandler[];
void TESDescription_LoadDescriptionFromFile(__int64, __int64, __int64);
void ReplaceTagsWithText_DescriptionReplaceTagsFunc(__int64, __int64);
void MemoryManager_Deallocate(__int64, __int64, int);
void MemoryManager_UpdateInitState(__int64, __int64);
__int64 RTDynamicCast(__int64, int, __int64, __int64, int);

void TESDescription_GetDescriptionFormatted(__int64 self, __int64 arBuffer, __int64 apBeginAngleBracketTag, __int64 apEndAngleBracketTag, __int64 apForm)
{
    struct { __int64 q[4]; } func;
    __int64 v1003;
    __int64 v1004;
    __int64 v1005;
    __int64 v1006;
    __int64 v1007;
    __int64 v1008;
    __int64 v1009;
    unsigned int v1010;
    __int64 v1011;
    __int64 v1024;
    __int64 v1025;
    __int64 v1026;
    __int64 v1040;
    __int64 v1041;
    __int64 v1055;
    __int64 v1056;
    __int64 v1057;
    __int64 v1071;
    unsigned int v1072;
    __int64 v1073;
    v1003 = (__int64)((__int64)(*(__int64*)BSTSingletonSDMBase_pinstanceS_TESDataHandler));
    v1004 = (__int64)((__int64)(self));
    v1005 = (unsigned int)((unsigned int)0);
    v1006 = (__int64)((__int64)(arBuffer));
    *(__int64*)((char*)((__int64)&func) + 16) = (__int64)((__int64)(apBeginAngleBracketTag));
    *(__int64*)((char*)((__int64)&func) + 24) = (__int64)((__int64)(apEndAngleBracketTag));
    *(__int64*)((char*)((__int64)&func)) = (__int64)(v1005);
    std::atomic_signal_fence(std::memory_order_seq_cst);
    *(int*)((char*)((__int64)&func) + 8) = (int)((unsigned int)(v1005));
    if ((unsigned char)*(unsigned char*)((char*)(v1003) + 4112) == (unsigned char)(v1005)) {
        v1007 = (__int64)((__int64)(apForm));
        if (v1007 == (__int64)0) {
            v1008 = (__int64)((__int64)TESForm_RTTI_Type_Descriptor);
            v1009 = (__int64)((__int64)TESDescription_RTTI_Type_Descriptor);
            v1010 = (unsigned int)((unsigned int)0);
            v1011 = (__int64)(v1004);
            v1007 = (__int64)RTDynamicCast((__int64)(v1011), (int)((int)(v1010)), (__int64)(v1009), (__int64)(v1008), (int)((int)(v1005)));
        }
        v1024 = (__int64)(v1007);
        v1025 = (__int64)(v1006);
        v1026 = (__int64)(v1004);
        TESDescription_LoadDescriptionFromFile((__int64)(v1026), (__int64)(v1025), (__int64)(v1024));
    }
    v1040 = (__int64)((__int64)&func);
    v1041 = (__int64)(v1006);
    ReplaceTagsWithText_DescriptionReplaceTagsFunc((__int64)(v1041), (__int64)(v1040));
    v1055 = (__int64)(*(__int64*)((char*)((__int64)&func)));
    if (v1055 != (__int64)0) {
        if ((int)(*(int*)MemoryManager_Instance_uiinitFence) != (int)2) {
            v1056 = (__int64)((__int64)MemoryManager_Instance_uiinitFence);
            v1057 = (__int64)((__int64)MemoryManager_Instance_cbuffer);
            MemoryManager_UpdateInitState((__int64)(v1057), (__int64)(v1056));
        }
        v1071 = (__int64)((__int64)MemoryManager_Instance_cbuffer);
        v1072 = (unsigned int)((unsigned int)0);
        v1073 = (__int64)(v1055);
        MemoryManager_Deallocate((__int64)(v1071), (__int64)(v1073), (int)((int)(v1072)));
    }
    return;
}
}   // namespace ns_TESDescription_GetDescriptionFormatted

// @f4 0x14014fe60  bsmain/BSQueuedResourceCollection.h:216
namespace ns_TESDescription_lambda_8b1b16eb_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool TESDescription_lambda_8b1b16eb_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_TESDescription_lambda_8b1b16eb_operator_call

// @f4 0x14014fef0  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager (the first argument is not used); always returns true.
bool TESDescription_lambda_3e6a09c2_operator_call(void* context, void* const& item)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, item);
    return true;
}

// @f4 0x14014ff10  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESDescription_lambda_3e6a09c2_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool TESDescription_lambda_3e6a09c2_helper_func_cdecl(void* const& aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_TESDescription_lambda_3e6a09c2_helper_func_cdecl

// @f4 0x14014ff40  shared/misc/GlobalFunc.h:166
namespace ns_ReplaceTagsWithText_DescriptionReplaceTagsFunc {
class MemoryManager {
public:
  static void MemoryManager_UpdateInitState(char *apInstanceBuffer, unsigned int *apuiInitFence);
  ScrapHeap *GetThreadScrapHeap();
};
extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;

inline MemoryManager &GetMemoryManager() {
  if (MemoryManager_Instance_uiinitFence != 2)
    MemoryManager::MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
  return *reinterpret_cast<MemoryManager *>(MemoryManager_Instance_cbuffer);
}

extern const char str_Cap[];
extern const char str_empty_9[];

class BSString {
public:
  char *pString;
  unsigned short usLen;
  unsigned short usMaxLen;
  bool BSStringT_char_1_DynamicMemoryManagementPol_Set(const char *apString, uint64_t auiMaxLen);
  BSString &BSStringT_char_1_DynamicMemoryManagementPol_operator_add_assign(const char *apString);
  uint64_t BSStringT_char_1_DynamicMemoryManagementPol_QLength() const;
  const char *c_str() const { return pString ? pString : ""; }
  unsigned length() const {
    if (usLen == 0xFFFF)
      return (unsigned)strlen(pString);
    return usLen;
  }
  void SetAt(uint64_t i, char c) {
    if (pString && i < length()) {
      pString[i] = c;
      if (!c)
        usLen = (unsigned short)(i <= 0xFFFF ? i : 0xFFFF);
    }
  }
};
extern int FormatBSString(BSString *, const char *, ...);

namespace {
class DescriptionReplaceTagsFunc {
public:
  BSString cBuffer;
  const char *pBeginTagFormat;
  const char *pEndTagFormat;
  const char *operator()(const char *apTag) {
    cBuffer.BSStringT_char_1_DynamicMemoryManagementPol_Set("", 0);
    FormatBSString(&cBuffer, "%s%s%s", pBeginTagFormat, apTag, pEndTagFormat);
    return cBuffer.c_str();
  }
};
} // namespace

// src: PC_PDB_2019 0x14014ff40
template <class F> void ReplaceTagsWithText(BSString &aInOutText, F &arReplaceFunc) {
  if (!strchr(aInOutText.c_str(), '<'))
    return;
  unsigned size = aInOutText.length() + 1;
  char *copy = (char *)GetMemoryManager().GetThreadScrapHeap()->Allocate(size, 8);
  strcpy_s(copy, size, aInOutText.c_str());
  aInOutText.BSStringT_char_1_DynamicMemoryManagementPol_Set("", 0);
  char *cursor = copy;
  char *open = strchr(copy, '<');
  while (open) {
    char *close = strchr(open, '>');
    if (close) {
      *close = 0;
      char *dot = strchr(open, '.');
      if (dot && dot > close)
        dot = 0;
      char *eq = strchr(open, '=');
      if (eq && eq > close)
        eq = 0;
      if (dot) {
        *dot = 0;
        ++dot;
      }
      if (eq)
        *eq = 0;
      bool capitalize = false;
      if (dot) {
        char *flag = strstr(dot, str_Cap);
        if (flag) {
          capitalize = true;
          *flag = 0;
        }
      }
      const unsigned char *text = (const unsigned char *)arReplaceFunc(open + 1);
      *open = 0;
      aInOutText.BSStringT_char_1_DynamicMemoryManagementPol_operator_add_assign(cursor);
      unsigned pos = 0;
      if (capitalize)
        pos = (unsigned)aInOutText.BSStringT_char_1_DynamicMemoryManagementPol_QLength();
      aInOutText.BSStringT_char_1_DynamicMemoryManagementPol_operator_add_assign((const char *)text);
      if (capitalize && *text && !isupper(*text))
        aInOutText.SetAt(pos, (char)toupper(*text));
      cursor = close + 1;
    } else {
      *open = 0;
      aInOutText.BSStringT_char_1_DynamicMemoryManagementPol_operator_add_assign(cursor);
      aInOutText.BSStringT_char_1_DynamicMemoryManagementPol_operator_add_assign(str_empty_9);
      cursor = open + 1;
    }
    open = strchr(cursor, '<');
  }
  aInOutText.BSStringT_char_1_DynamicMemoryManagementPol_operator_add_assign(cursor);
  GetMemoryManager().GetThreadScrapHeap()->Deallocate(copy);
}

template void ReplaceTagsWithText<DescriptionReplaceTagsFunc>(BSString &, DescriptionReplaceTagsFunc &);
}   // namespace ns_ReplaceTagsWithText_DescriptionReplaceTagsFunc

// @f4 0x140150290
namespace ns_DescriptionReplaceTagsFunc_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void DescriptionReplaceTagsFunc_dtor(void* apArg1)
{
    void* obj = *(void**)apArg1;
    if (obj != nullptr)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, obj, 0);
        *(void**)apArg1 = nullptr;
    }
}
}   // namespace ns_DescriptionReplaceTagsFunc_dtor

// @f4 0x140150300  shared/formcomponents/TESDescription.cpp:45
namespace ns_DescriptionReplaceTagsFunc_operator_call {
// A string built from three pieces; its storage lives in the object itself.
class BSString {
public:
    const char* value;      // 0x00
    uint32_t unk08;         // 0x08
    uint32_t unk0c;         // 0x0c
    const char* prefix;     // 0x10
    const char* suffix;     // 0x18
};

void BSStringT_char_1_DynamicMemoryManagementPol_Set(void* dst, const char* text, uint32_t arg);
int FormatBSString(BSString* target, const char* format, ...);
extern "C" const char str_empty[];

// Rebuild the name from its stored prefix/suffix around the supplied text,
// then hand back the resulting string or the empty fallback.
const char* DescriptionReplaceTagsFunc_operator_call(BSString* self, const char* apTag)
{
    const char* fallback = str_empty;
    BSStringT_char_1_DynamicMemoryManagementPol_Set(self, fallback, 0);
    FormatBSString(self, "%s%s%s", self->prefix, apTag, self->suffix);
    return self->value ? self->value : fallback;
}
}   // namespace ns_DescriptionReplaceTagsFunc_operator_call

// @f4 0x140150370
#pragma push_macro("BaseFormComponent_DESTRUCTOR_DECLARED")
namespace ns_TESDescription_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef BaseFormComponent_DESTRUCTOR_DECLARED
#define BaseFormComponent_DESTRUCTOR_DECLARED
class BaseFormComponent {
public:
    virtual ~BaseFormComponent() {}
};
#endif

BaseFormComponent* TESDescription_scalar_deleting_dtor(BaseFormComponent* object, unsigned int flags)
{
    object->BaseFormComponent::~BaseFormComponent();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_TESDescription_scalar_deleting_dtor
#pragma pop_macro("BaseFormComponent_DESTRUCTOR_DECLARED")

// @f4 0x1429abda0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_TESDescription {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_TESDescription;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_TESDescription(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_TESDescription);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_TESDescription

// @f4 0x142b57b80
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_TESDescription()
{
}
