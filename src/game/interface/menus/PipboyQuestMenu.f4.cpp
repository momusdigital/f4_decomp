// Functions of game/interface/menus/PipboyQuestMenu in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSFixedString.h"
#include "MemoryManager.h"
#include "Scaleform_GFx_Value.h"
#include <stdio.h>
#include <utility>
#include <string.h>
#include <stdarg.h>
#include "shared/PipboyValue.h"
#include "enums/BSContainer.h"

// @f4 0x140b99a10  game/interface/menus/PipboyQuestMenu.cpp:53
namespace ns_PipboyQuestMenu_lambda_28924bb7_operator_call {
struct GFxValue;

class BSFixedString {
public:
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();

    void* data;
};

struct BSFixedStringCS;
void BSFixedStringCS_ctor_2(BSFixedStringCS* self, const BSFixedStringCS* other);
void BSFixedStringCS_dtor(BSFixedStringCS* self);

struct BSFixedStringCS {
    void* pData;

    BSFixedStringCS(const BSFixedStringCS& other) {
        BSFixedStringCS_ctor_2(this, &other);
    }

    ~BSFixedStringCS() {
        BSFixedStringCS_dtor(this);
    }
};

extern BSFixedString PipboyQuestData_TextKeySC;
extern BSFixedString PipboyQuestData_SWFFileKeySC;
extern BSFixedString PipboyQuestData_FormIDKeySC;
extern BSFixedString PipboyQuestData_InstanceKeySC;
extern BSFixedString PipboyQuestData_ActiveKeySC;
extern BSFixedString PipboyQuestData_EnableKeySC;
extern BSFixedString PipboyQuestData_TypeKeySC;
extern BSFixedString PipboyQuestData_SortValKeySC;
extern BSFixedString PipboyQuestData_DescriptionKeySC;

void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
void Scaleform_GFx_Movie_CreateObject(void* movie, GFxValue* result, const char* className, const GFxValue* args, uint32_t argCount);
void Scaleform_GFx_Value_ObjectInterface_ObjectRelease(void* objInterface, GFxValue* val, void* data);
bool Scaleform_GFx_Value_ObjectInterface_SetMember(void* objInterface, void* data, const char* name, const GFxValue* val, bool isDisplayObject);
bool Scaleform_GFx_Value_ObjectInterface_PushBack(void* objInterface, void* data, const GFxValue* val);
BSFixedStringCS BSFixedStringCS_ctor_3(const BSFixedStringCS& source);
const char* BSFixedStringCS_QString(const BSFixedStringCS& self);
BSFixedString BSFixedString_ctor_3(const BSFixedString& source);
const char* BSFixedString_QString(const BSFixedString& self);

struct GFxValue {
    void* pObjectInterface;
    uint32_t type;
    union {
        const char* pString;
        void* pData;
        uint32_t uValue;
        bool bValue;
    } value;
    void* dataAux;

    GFxValue() : pObjectInterface(0), type(0) {}

    GFxValue(const char* str) : pObjectInterface(0), type(6) {
        value.pString = str;
    }

    GFxValue(uint32_t v) : pObjectInterface(0), type(4) {
        value.uValue = v;
    }

    GFxValue(bool v) : pObjectInterface(0), type(2) {
        value.bValue = v;
    }

    ~GFxValue() {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        type = 0;
    }

    bool IsManagedValue() const {
        return (bool)((type >> 6) & 1);
    }

    void ReleaseManagedValue() {
        Scaleform_GFx_Value_ObjectInterface_ObjectRelease(pObjectInterface, this, value.pData);
        pObjectInterface = 0;
    }

    bool IsDisplayObject() const {
        return (type & 0x8F) == 0x0A;
    }

    bool SetMember(const char* name, const GFxValue& val) {
        return Scaleform_GFx_Value_ObjectInterface_SetMember(pObjectInterface, value.pData, name, &val, IsDisplayObject());
    }

    bool PushBack(const GFxValue& val) {
        return Scaleform_GFx_Value_ObjectInterface_PushBack(pObjectInterface, value.pData, &val);
    }
};

struct LocalStringValue {
    uint8_t pad00[0x18];
    BSFixedStringCS value;
};

struct FixedStringValue {
    uint8_t pad00[0x18];
    BSFixedString value;

    BSFixedString GetValue() const {
        return value;
    }
};

struct UIntValue {
    uint8_t pad00[0x18];
    uint32_t value;
};

struct BoolValue {
    uint8_t pad00[0x18];
    bool value;
};

struct ValueEntry {
    void* key;
    void* value;
    ValueEntry* next;
};

struct ValueMap {
    uint8_t pad00[0x24];
    uint32_t capacity;
    uint8_t pad28[8];
    ValueEntry* sentinel;
    uint8_t pad38[8];
    ValueEntry* entries;

    template <class T>
    bool Lookup(const BSFixedString& key, T*& value) const {
        uint32_t hash;
        BSCRC32_GenerateCRC_uint64(&hash, key.data, 0);
        ValueEntry* result = 0;
        if (entries) {
            ValueEntry* e = &entries[(size_t)hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == key.data) {
                        result = e;
                        break;
                    }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        ValueEntry* e = result;
        bool ok = e != 0;
        if (ok) {
            value = (T*)e->value;
        }
        return ok;
    }

    template <class T>
    T* Get(const BSFixedString& key) const {
        T* value = 0;
        Lookup(key, value);
        return value;
    }
};

struct GFxMovie {
    void Scaleform_GFx_Movie_CreateObject(GFxValue* result, const char* className, const GFxValue* args, uint32_t argCount);
};

struct MovieHolder {
    GFxMovie* movie;

    void CreateObject(GFxValue* result) {
        movie->Scaleform_GFx_Movie_CreateObject(result, 0, 0, 0);
    }
};

struct EntryBuilder {
    MovieHolder* holder;
    GFxValue* list;
};
// src: STRING "swfFile"
uint32_t PipboyQuestMenu_lambda_28924bb7_operator_call(EntryBuilder* self, ValueMap* arQuest) {
    GFxValue sfQuest;
    self->holder->CreateObject(&sfQuest);

    {
        LocalStringValue* v = arQuest->Get<LocalStringValue>(PipboyQuestData_TextKeySC);
        sfQuest.SetMember("text", GFxValue(BSFixedStringCS_QString(BSFixedStringCS_ctor_3(BSFixedStringCS(v->value)))));
    }
    {
        FixedStringValue* v = arQuest->Get<FixedStringValue>(PipboyQuestData_SWFFileKeySC);
        sfQuest.SetMember("swfFile", GFxValue(BSFixedString_QString(BSFixedString_ctor_3(v->GetValue()))));
    }
    {
        UIntValue* v = arQuest->Get<UIntValue>(PipboyQuestData_FormIDKeySC);
        sfQuest.SetMember("formID", GFxValue(v->value));
    }
    {
        UIntValue* v = arQuest->Get<UIntValue>(PipboyQuestData_InstanceKeySC);
        sfQuest.SetMember("instance", GFxValue(v->value));
    }
    {
        BoolValue* v = arQuest->Get<BoolValue>(PipboyQuestData_ActiveKeySC);
        sfQuest.SetMember("active", GFxValue(v->value));
    }
    {
        BoolValue* v = arQuest->Get<BoolValue>(PipboyQuestData_EnableKeySC);
        sfQuest.SetMember("enabled", GFxValue(v->value));
    }
    {
        UIntValue* v = arQuest->Get<UIntValue>(PipboyQuestData_TypeKeySC);
        sfQuest.SetMember("type", GFxValue(v->value));
    }
    {
        UIntValue* v = arQuest->Get<UIntValue>(PipboyQuestData_SortValKeySC);
        sfQuest.SetMember("sortval", GFxValue(v->value));
    }
    {
        LocalStringValue* v = arQuest->Get<LocalStringValue>(PipboyQuestData_DescriptionKeySC);
        if (v) {
            sfQuest.SetMember("description", GFxValue(BSFixedStringCS_QString(BSFixedStringCS_ctor_3(BSFixedStringCS(v->value)))));
        }
    }

    self->list->PushBack(sfQuest);
    return BSContainer::Continue;
}
}   // namespace ns_PipboyQuestMenu_lambda_28924bb7_operator_call

// @f4 0x140b9a210  game/interface/menus/PipboyQuestMenu.cpp:130
namespace ns_PipboyQuestMenu_lambda_bc6a57aa_operator_call {
using Scaleform::GFx::Movie;
using Scaleform::GFx::Value;

class BSFixedStringCS {
  BSStringPool::Entry *pData;

public:
  BSFixedStringCS(const BSFixedStringCS &);
  BSFixedStringCS(BSFixedStringCS &&);
  ~BSFixedStringCS();
  const char *QString() const;
};

template<class T, int MaxLen> class DynamicMemoryManagementPol {};

template<class T, int MaxLen, template<class, int> class Policy> class BSStringT;
typedef BSStringT<char, -1, DynamicMemoryManagementPol> BSString;
extern bool BSStringT_char_1_DynamicMemoryManagementPol_Set(BSString *, const char *, size_t);
template<class T, int MaxLen, template<class, int> class Policy>
class BSStringT : public Policy<T, MaxLen> {
public:
  unsigned GetLength() const { return sLen == 65535 ? (unsigned)strlen(pString) : sLen; }
  T *pString;
  unsigned short sLen, sMaxLen;
  explicit BSStringT(const T *str) : pString(0), sLen(0), sMaxLen(0) {
    BSStringT_char_1_DynamicMemoryManagementPol_Set(this, str, 0);
  }
  ~BSStringT() {
    if (pString)
      MemoryManager::Instance().Deallocate(pString, false);
  }
};

// The allocation call passes the policy object first and writes through the third argument.
// @f4-second-body 0x140043110
unsigned __int64 DynamicMemoryManagementPol_char_1_Allocate(DynamicMemoryManagementPol<char, -1> *self, unsigned __int64 uiSize, char *&arpArray) {
  const size_t limit = static_cast<size_t>(-1);
  const size_t size = limit < uiSize ? limit : uiSize;
  arpArray = static_cast<char *>(MemoryManager::Instance().Allocate(size, 0, false));
  return arpArray ? size : 0;
}

// The destination string precedes the source and length limit.
// @f4-second-body 0x140044040
bool BSStringT_char_1_DynamicMemoryManagementPol_Set(BSString *self, const char *apString, unsigned __int64 auiMaxLen) {
  size_t length = apString ? strlen(apString) : 0;
  if (!auiMaxLen)
    auiMaxLen = length + 1;
  else
    ++auiMaxLen;
  char *old = self->pString;
  if (auiMaxLen > self->sMaxLen) {
    size_t capacity = DynamicMemoryManagementPol_char_1_Allocate(self, auiMaxLen, self->pString);
    self->sMaxLen = static_cast<unsigned short>(capacity <= 65535 ? capacity : 65535);
    if (self->sMaxLen < auiMaxLen)
      auiMaxLen = self->sMaxLen;
  }
  if (auiMaxLen <= length)
    length = auiMaxLen - 1;
  if (self->pString) {
    if (apString) {
      if (self->sMaxLen >= 1) {
        size_t copied = self->sMaxLen < length ? self->sMaxLen : length;
        if (apString + length > self->pString && self->pString + copied > apString)
          memmove_s(self->pString, copied, apString, length);
        else
          memcpy_s(self->pString, copied, apString, length);
        self->pString[length] = 0;
        self->sLen = static_cast<unsigned short>(length <= 65535 ? length : 65535);
      } else {
        self->sLen = 0;
      }
    } else if (auiMaxLen) {
      *self->pString = 0;
      self->sLen = 0;
    } else {
      self->pString = 0;
      self->sLen = self->sMaxLen = 0;
    }
    if (old != self->pString && old)
      MemoryManager::Instance().Deallocate(old, false);
  }
  return length != 0;
}

// The destination string precedes the format and argument list.
// @f4-second-body 0x14006e520
int BSStringT_char_1_DynamicMemoryManagementPol_VSPrintF(BSString *self, const char *apFormat, va_list aList) {
  char buffer[4096];
  if (strlen(apFormat) > sizeof(buffer))
    const_cast<char *>(apFormat)[sizeof(buffer) - 1] = 0;
  int length = vsprintf_s(buffer, sizeof(buffer), apFormat, aList);
  BSStringT_char_1_DynamicMemoryManagementPol_Set(self, buffer, 0);
  return length;
}

// The string object precedes the variable argument list.
// @f4-second-body 0x14006e490
int BSStringT_char_1_DynamicMemoryManagementPol_SPrintF(BSString *self, const char *apFormat, ...) {
  va_list args;
  va_start(args, apFormat);
  int length = BSStringT_char_1_DynamicMemoryManagementPol_VSPrintF(self, apFormat, args);
  va_end(args);
  return length;
}

// Appending takes the destination first and returns it by reference.
// @f4-second-body 0x14006e150
BSString &BSStringT_char_1_DynamicMemoryManagementPol_operator_add_assign(BSString *self, const char *apString) {
    if (apString) {
        size_t added = strlen(apString);
        size_t newLength = self->GetLength() + added;
        if (newLength >= self->sMaxLen) {
            BSStringT_char_1_DynamicMemoryManagementPol_Set(self, self->pString, newLength);
            size_t available = size_t(self->sMaxLen) - 1;
            newLength = newLength < available ? newLength : available;
            added = newLength - self->GetLength();
        }
        if (self->pString) {
            unsigned start = self->GetLength();
            size_t room = self->sMaxLen - size_t(start);
            size_t size = room < added ? room : added;
            if (apString + added > self->pString + start && self->pString + size > apString)
                memmove_s(self->pString + start, size, apString, added);
            else
                memcpy_s(self->pString + start, size, apString, added);
            self->pString[newLength] = 0;
            self->sLen = (unsigned short)(newLength <= 65535 ? newLength : 65535);
        } else
            BSStringT_char_1_DynamicMemoryManagementPol_Set(self, apString, 0);
    }
    return *self;
}

extern const char str_empty[];
extern const char *sHUDFailed_UpperCase_uValue_str, *sOr_uValue_str;

static inline const char *text(const BSString &s) { return s.pString ? s.pString : str_empty; }

static __forceinline void clearText(BSString &s) {
  char *old = s.pString;
  size_t required = 1;
  if (required > s.sMaxLen) {
    size_t capacity = DynamicMemoryManagementPol_char_1_Allocate(&s, required, s.pString);
    const size_t actual = static_cast<unsigned short>(capacity <= 65535 ? capacity : 65535);
    s.sMaxLen = static_cast<unsigned short>(actual);
    required = actual < size_t(1) ? actual : size_t(1);
  }
  if (s.pString) {
    if (required) {
      s.pString[0] = 0;
      s.sLen = 0;
    } else {
      s.pString = 0;
      s.sLen = s.sMaxLen = 0;
    }
    if (old != s.pString && old)
      MemoryManager::Instance().Deallocate(old, false);
  }
}

template <class T> struct Primitive : PipboyValue {
  T value;
  T GetValue() const { return value; }
};
extern void BSCRC32_GenerateCRC_uint64(unsigned &, unsigned __int64, unsigned);
struct MemberMapStorage {
  struct Entry {
    BSFixedString key;
    PipboyValue *value;
    Entry *next;
  };
  void *tableState;
  unsigned metadata, capacity, freeCount, freeIndex;
  Entry *sentinel;
  void *allocator;
  Entry *entries;
  Entry *Find(const BSFixedString &key) const {
    unsigned hash;
    BSCRC32_GenerateCRC_uint64(hash, (unsigned __int64)key.pData, 0);
    Entry *match = 0;
    Entry *e = 0;
    if (entries) {
      e = entries + ((capacity - 1) & hash);
      if (e && e->next) {
        do {
          if (e->key.pData == key.pData) {
            match = e;
            break;
          }
          e = e->next;
        } while (e && e != sentinel);
      }
    }
    return match;
  }
  bool GetAt(const BSFixedString &key, PipboyValue *&output) const {
    Entry *e = Find(key);
    bool hit = e != 0;
    if (hit)
      output = e->value;
    return hit;
  }
};
struct PipboyObject : PipboyValue {
  MemberMapStorage MemberMap;
  template <class T> T *Get(const BSFixedString &key) const {
    PipboyValue *value = 0;
    MemberMap.GetAt(key, value);
    return static_cast<T *>(value);
  }
};
extern Primitive<bool> *PipboyObject_GetPrimitiveMember_bool_PipboyPerksMenu(PipboyObject *, const BSFixedString &);
extern Primitive<unsigned> *PipboyObject_GetPrimitiveMember_unsigned_int_PipboyMapMenu(PipboyObject *, const BSFixedString &);
extern Primitive<int> *PipboyObject_GetPrimitiveMember_int_PipboyQuestMenu(PipboyObject *, const BSFixedString &);

extern BSFixedString PipboyQuestData_TextKeySC, PipboyQuestData_ObjectiveOrKeySC, PipboyQuestData_EnableKeySC, PipboyQuestData_CompleteKeySC;
extern BSFixedString PipboyQuestData_FailedKeySC, PipboyQuestData_ActiveKeySC, PipboyQuestData_FormIDKeySC, PipboyQuestData_InstanceKeySC, PipboyQuestData_TargetIDKeySC;

extern bool Scaleform_GFx_Value_ObjectInterface_SetMember(Value::ObjectInterface *, void *, const char *, const Value &, bool);
extern void Scaleform_GFx_Value_ObjectInterface_ObjectRelease(Value::ObjectInterface *, Value *, void *);
extern bool Scaleform_GFx_Value_ObjectInterface_PushBack(Value::ObjectInterface *, void *, const Value &);
// The movie call receives a class name, constructor arguments and an argument count.
extern void Scaleform_GFx_Movie_CreateObject(Movie *, Value *, const char *, const Value *, unsigned);

struct ScopedValue : Value {
  ScopedValue() {
    pObjectInterface = 0;
    Type = VT_Undefined;
  }
  ScopedValue(bool b) {
    pObjectInterface = 0;
    Type = VT_Boolean;
    mValue.BValue = b;
  }
  ScopedValue(unsigned n) {
    pObjectInterface = 0;
    Type = VT_UInt;
    mValue.UIValue = n;
  }
  ScopedValue(int n) {
    pObjectInterface = 0;
    Type = VT_Int;
    mValue.IValue = n;
  }
  ScopedValue(const char *s) {
    pObjectInterface = 0;
    Type = VT_String;
    mValue.pString = s;
  }
  bool IsManagedValue() const { return ((static_cast<unsigned>(Type) >> 6) & 1) != 0; }
  ~ScopedValue() {
    if (IsManagedValue())
      Scaleform_GFx_Value_ObjectInterface_ObjectRelease(pObjectInterface, this, mValue.pData);
  }
  void set(const char *name, const ScopedValue &value) {
    Scaleform_GFx_Value_ObjectInterface_SetMember(pObjectInterface, mValue.pData, name, value, (Type & VTC_TypeMask) == VT_DisplayObject);
  }
};
struct ObjectiveClosure {
  BSString *prefix;
  Movie **movie;
  const unsigned *questType;
  Value *objectives;

  unsigned operator()(PipboyObject &arObjective) const;
};

// The objective visitor is a closure with four captured references.
// src: PC_PDB_2019 0x140b9a210
unsigned ObjectiveClosure::operator()(PipboyObject &arObjective) const {
  BSString objectiveText(BSFixedStringCS(std::move(arObjective.Get<Primitive<BSFixedStringCS>>(PipboyQuestData_TextKeySC)->GetValue())).QString());
  if (arObjective.Get<Primitive<bool>>(PipboyQuestData_ObjectiveOrKeySC)->value) {
    BSStringT_char_1_DynamicMemoryManagementPol_SPrintF(prefix, " %s %s%s", sOr_uValue_str, text(objectiveText),
                  text(*prefix));
  } else {
    ScopedValue sfObjective;
    Scaleform_GFx_Movie_CreateObject(*movie, &sfObjective, 0, 0, 0);
    if (prefix->sLen) {
      BSStringT_char_1_DynamicMemoryManagementPol_operator_add_assign(&objectiveText, text(*prefix));
      clearText(*prefix);
    }
    sfObjective.set("enabled", PipboyObject_GetPrimitiveMember_bool_PipboyPerksMenu(&arObjective, PipboyQuestData_EnableKeySC)->value);
    sfObjective.set("completed", PipboyObject_GetPrimitiveMember_bool_PipboyPerksMenu(&arObjective, PipboyQuestData_CompleteKeySC)->value);
    bool failed = PipboyObject_GetPrimitiveMember_bool_PipboyPerksMenu(&arObjective, PipboyQuestData_FailedKeySC)->value;
    sfObjective.set("failed", failed);
    if (failed)
      BSStringT_char_1_DynamicMemoryManagementPol_SPrintF(&objectiveText, "%s: %s", sHUDFailed_UpperCase_uValue_str, text(objectiveText));
    sfObjective.set("text", text(objectiveText));
    if (*questType == 6) {
      sfObjective.set("active", PipboyObject_GetPrimitiveMember_bool_PipboyPerksMenu(&arObjective, PipboyQuestData_ActiveKeySC)->value);
      sfObjective.set("formID", PipboyObject_GetPrimitiveMember_unsigned_int_PipboyMapMenu(&arObjective, PipboyQuestData_FormIDKeySC)->value);
      sfObjective.set("instance", PipboyObject_GetPrimitiveMember_unsigned_int_PipboyMapMenu(&arObjective, PipboyQuestData_InstanceKeySC)->value);
    }
    Primitive<int> *target = PipboyObject_GetPrimitiveMember_int_PipboyQuestMenu(&arObjective, PipboyQuestData_TargetIDKeySC);
    if (target)
      sfObjective.set("questTargetID", target->value);
    Value *array = objectives;
    Scaleform_GFx_Value_ObjectInterface_PushBack(array->pObjectInterface, array->mValue.pData, sfObjective);
  }

  return 1;
}
}   // namespace ns_PipboyQuestMenu_lambda_bc6a57aa_operator_call
