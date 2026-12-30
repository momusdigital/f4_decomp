// Functions of game/interface/menus/PipboyRadioMenu in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "shared/MemberValue.h"
#include "enums/BSContainer.h"

// @f4 0x140b9b180  game/interface/menus/PipboyRadioMenu.cpp:35
namespace ns_PipboyRadioMenu_UpdateData {
namespace Scaleform {
namespace GFx {

// A value exchanged with ActionScript.  src: Scaleform GFx 4 SDK (public headers)
class Value {
public:
    enum ValueType {
        VT_Array = 9,
        VT_DisplayObject = 10,
        VTC_ManagedBit = 0x40,
        VTC_TypeMask = 0x8F
    };

    class ObjectInterface;

    Value() : objectInterface(0), type(0) {}
    ~Value();

    bool IsArray() const { return (type & VTC_TypeMask) == VT_Array; }
    bool IsDisplayObject() const { return (type & VTC_TypeMask) == VT_DisplayObject; }
    bool IsManagedValue() const { return (type & VTC_ManagedBit) != 0; }

    bool GetMember(const char* name, Value* member) const;
    bool ClearElements();

    ObjectInterface* objectInterface;
    uint32_t type;
    void* data;
};

class Value::ObjectInterface {
public:
    virtual ~ObjectInterface();

    void* movieRoot;
};

} // namespace GFx
} // namespace Scaleform

using Scaleform::GFx::Value;

bool Scaleform_GFx_Value_ObjectInterface_GetMember(Value::ObjectInterface* objectInterface, void* data, const char* name, Value* member, bool isDisplayObject);
bool Scaleform_GFx_Value_ObjectInterface_RemoveElements(Value::ObjectInterface* objectInterface, void* data, uint32_t index, int32_t count);
void Scaleform_GFx_Value_ObjectInterface_ObjectRelease(Value::ObjectInterface* objectInterface, Value* value, void* data);

inline Value::~Value()
{
    if (IsManagedValue()) {
        Scaleform_GFx_Value_ObjectInterface_ObjectRelease(objectInterface, this, data);
    }
}

inline bool Value::GetMember(const char* name, Value* member) const
{
    return Scaleform_GFx_Value_ObjectInterface_GetMember(objectInterface, data, name, member, IsDisplayObject());
}

inline bool Value::ClearElements()
{
    return Scaleform_GFx_Value_ObjectInterface_RemoveElements(objectInterface, data, 0, -1);
}

// Adds one radio station's entry to the menu's list.
struct RadioListBuilder {
    void** movieRoot;
    Value* list;
};

extern char* BSTSingletonSDMBase_pinstanceS_PipboyDataManager;
void PipboyRadioData_ForEachRadioStation_lambda_4e03de11(void* stations, RadioListBuilder& builder);

// One page of the Pip-Boy.  src: RTTI
class PipboySubMenu {
public:
    virtual ~PipboySubMenu();
    virtual void ProcessEvent();
    virtual void UpdateData() = 0;

    Value* dataObject;
};

// The Pip-Boy's radio page.  src: RTTI
class PipboyRadioMenu : public PipboySubMenu {
public:
    void UpdateData();
};

// src: reasoned name (the pure virtual slot 2 of PipboySubMenu that every page overrides to refill its data object)
// Rebuilds the RadioList array of the page's data object from the known radio stations.
void PipboyRadioMenu::UpdateData()
{
    Value radioEntryList;
    dataObject->GetMember("RadioList", &radioEntryList);
    if (radioEntryList.IsArray()) {
        radioEntryList.ClearElements();
        void* pmovie = dataObject->objectInterface->movieRoot;
        RadioListBuilder builder = {&pmovie, &radioEntryList};
        PipboyRadioData_ForEachRadioStation_lambda_4e03de11(BSTSingletonSDMBase_pinstanceS_PipboyDataManager + 0xA28, builder);
    }
}
}   // namespace ns_PipboyRadioMenu_UpdateData

// @f4 0x140b9b390  game/interface/menus/PipboyRadioMenu.cpp:46
namespace ns_PipboyRadioMenu_lambda_4e03de11_operator_call {
// Builds a Scaleform object (text, frequency, active, enabled) for one Pipboy
// entry that has a non-empty text and appends it to a Scaleform array.

struct GFxValue;
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, const char* key, uint32_t seed);

struct FixedText
{
    const char* data;
};

template <class T>
struct PrimitiveValue : MemberValue
{
    T value;                     // 18

    T GetValue() const { return value; }
};

struct MemberEntry
{
    const char*  key;
    MemberValue* value;
    MemberEntry* next;
};

struct PipboyObject
{
    uint8_t      pad00[0x24];
    uint32_t     capacity;       // 24
    uint64_t     unk28;
    MemberEntry* sentinel;       // 30
    uint64_t     unk38;
    MemberEntry* entries;        // 40

    MemberEntry* FindEntry(const char* key, uint32_t hash)
    {
        MemberEntry* result = 0;
        MemberEntry* entry = &entries[hash & (capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == key) {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
        return result;
    }

    MemberValue* Find(const FixedText& name)
    {
        MemberValue* result = 0;
        uint32_t hash;
        BSCRC32_GenerateCRC_uint64(&hash, name.data, 0);
        if (entries) {
            MemberEntry* entry = FindEntry(name.data, hash);
            if (entry)
                result = entry->value;
        }
        return result;
    }
};

struct ObjectWithValue28
{
    uint8_t        pad00[0x18];
    PipboyObject** items;        // 18
};

void BSCRC32_GenerateCRC_uint64(uint32_t* hash, const char* key, uint32_t seed);
const char* BSFixedStringCS_QString(const FixedText* text);
uint32_t BSFixedStringCS_QLength(const FixedText* text);

extern FixedText PipboyRadioData_StationNameKeySC;
extern FixedText PipboyRadioData_StationFrequencyKeySC;
extern FixedText PipboyRadioData_StationActiveKeySC;
extern FixedText PipboyRadioData_StationInRangeKeySC;

struct TextBase_BSFixedStringCS_dtor : FixedText
{
    ~TextBase_BSFixedStringCS_dtor();
};

struct TextCopy_BSFixedStringCS_ctor_2 : TextBase_BSFixedStringCS_dtor
{
    TextCopy_BSFixedStringCS_ctor_2(const TextCopy_BSFixedStringCS_ctor_2& source);
};

struct TextRef_BSFixedStringCS_ctor_3 : TextBase_BSFixedStringCS_dtor
{
    TextRef_BSFixedStringCS_ctor_3(const FixedText& source);
    const char* c_str() const { return BSFixedStringCS_QString(this); }
};
void Scaleform_GFx_Movie_CreateObject(void* movie, GFxValue* out, const char* className, const GFxValue* args, uint32_t argCount);
void Scaleform_GFx_Movie_CreateArray(void* movie, GFxValue* out);
bool Scaleform_GFx_Value_ObjectInterface_SetMember(void* objInterface, void* data, const char* name, const GFxValue* val, bool isDisplayObject);
void Scaleform_GFx_Value_ObjectInterface_ObjectRelease(void* objInterface, GFxValue* val, void* data);
bool Scaleform_GFx_Value_ObjectInterface_PushBack(void* objInterface, void* data, const GFxValue* val);
ObjectWithValue28* PipboyObject_GetMember_PipboyArray_PipboyLogMenu(PipboyObject* object, FixedText* name);
uint32_t ReadValue28(const ObjectWithValue28* object);

struct GFxValue
{
    void*    pObjectInterface;
    uint32_t type;
    union {
        bool        bValue;
        int32_t     iValue;
        uint32_t    uValue;
        double      nValue;
        const char* pString;
        void*       pData;
    } value;
    uint64_t dataAux;            // 18

    GFxValue() : pObjectInterface(0), type(0) {}
    GFxValue(bool b) : pObjectInterface(0), type(2) { value.bValue = b; }
    GFxValue(int32_t v) : pObjectInterface(0), type(3) { value.iValue = v; }
    GFxValue(uint32_t v) : pObjectInterface(0), type(4) { value.uValue = v; }
    GFxValue(double v) : pObjectInterface(0), type(5) { value.nValue = v; }
    GFxValue(const char* s) : pObjectInterface(0), type(6) { value.pString = s; }

    ~GFxValue()
    {
        if (IsManagedValue()) {
            Scaleform_GFx_Value_ObjectInterface_ObjectRelease(pObjectInterface, this, value.pData);
            pObjectInterface = 0;
        }
        type = 0;
    }

    bool IsManagedValue() const { return (type & 0x40) != 0; }
    bool IsDisplayObject() const { return (type & 0x8f) == 0x0a; }

    bool SetMember(const char* name, const GFxValue& val)
    {
        return Scaleform_GFx_Value_ObjectInterface_SetMember(pObjectInterface, value.pData, name, &val, IsDisplayObject());
    }

    bool PushBack(const GFxValue& val)
    {
        return Scaleform_GFx_Value_ObjectInterface_PushBack(pObjectInterface, value.pData, &val);
    }
};

struct EntryContext
{
    void**    movie;             // 00
    GFxValue* list;              // 08
};

inline MemberEntry* FindEntry(PipboyObject* object, const char* key, uint32_t hash)
{
    MemberEntry* entry = &object->entries[hash & (object->capacity - 1)];
    if (entry && entry->next) {
        while (entry->key != key) {
            entry = entry->next;
            if (!entry || entry == object->sentinel) {
                entry = 0;
                break;
            }
        }
    } else {
        entry = 0;
    }
    return entry;
}

template <class T>
inline PrimitiveValue<T>* FindMember(PipboyObject* object, const FixedText& name)
{
    return (PrimitiveValue<T>*)object->Find(name);
}

PrimitiveValue<float>* PipboyObject_GetPrimitiveMember_float_PipboyRadioMenu(PipboyObject* object, FixedText* name);
PrimitiveValue<bool>* PipboyObject_GetPrimitiveMember_bool_PipboyPerksMenu(PipboyObject* object, FixedText* name);

int PipboyRadioMenu_lambda_4e03de11_operator_call(EntryContext* ctx, PipboyObject* arRadioStation)
{
    TextRef_BSFixedStringCS_ctor_3 stationName(FindMember<TextCopy_BSFixedStringCS_ctor_2>(arRadioStation, PipboyRadioData_StationNameKeySC)->GetValue());
    if (BSFixedStringCS_QLength(&stationName) != 0) {
        GFxValue sfRadioStation;
        Scaleform_GFx_Movie_CreateObject(*ctx->movie, &sfRadioStation, 0, 0, 0);
        sfRadioStation.SetMember("text", stationName.c_str());
        sfRadioStation.SetMember("frequency", (double)PipboyObject_GetPrimitiveMember_float_PipboyRadioMenu(arRadioStation, &PipboyRadioData_StationFrequencyKeySC)->value);
        sfRadioStation.SetMember("active", PipboyObject_GetPrimitiveMember_bool_PipboyPerksMenu(arRadioStation, &PipboyRadioData_StationActiveKeySC)->value);
        sfRadioStation.SetMember("enabled", PipboyObject_GetPrimitiveMember_bool_PipboyPerksMenu(arRadioStation, &PipboyRadioData_StationInRangeKeySC)->value);
        ctx->list->PushBack(sfRadioStation);
    }
    return BSContainer::Continue;
}
}   // namespace ns_PipboyRadioMenu_lambda_4e03de11_operator_call

// @f4 0x140b9bb60  game/interface/PipboyRadioData.h:81
namespace ns_PipboyRadioData_ForEachRadioStation_lambda_4e03de11 {
// For each Pipboy sub-entry that has a non-empty text, builds a Scaleform
// object (text, frequency, active, enabled) and appends it to a Scaleform array.

struct Value;
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, const char* key, uint32_t seed);

struct FixedText
{
    const char* data;
};

template <class T>
struct PrimitiveValue : MemberValue
{
    T value;                     // 18

    T GetValue() const { return value; }
};

struct MemberEntry
{
    const char*  key;
    MemberValue* value;
    MemberEntry* next;
};

struct PipboyObject
{
    uint8_t      pad00[0x24];
    uint32_t     capacity;       // 24
    uint64_t     unk28;
    MemberEntry* sentinel;       // 30
    uint64_t     unk38;
    MemberEntry* entries;        // 40

    MemberEntry* FindEntry(const char* key, uint32_t hash)
    {
        MemberEntry* result = 0;
        MemberEntry* entry = &entries[hash & (capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == key) {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
        return result;
    }

    MemberValue* Find(const FixedText& name)
    {
        MemberValue* result = 0;
        uint32_t hash;
        BSCRC32_GenerateCRC_uint64(&hash, name.data, 0);
        if (entries) {
            MemberEntry* entry = FindEntry(name.data, hash);
            if (entry)
                result = entry->value;
        }
        return result;
    }
};

struct PipboyArray
{
    uint8_t        pad00[0x18];
    PipboyObject** items;        // 18
};

void BSCRC32_GenerateCRC_uint64(uint32_t* hash, const char* key, uint32_t seed);
const char* BSFixedStringCS_QString(const FixedText* text);
uint32_t BSFixedStringCS_QLength(const FixedText* text);

extern FixedText PipboyRadioData_StationNameKeySC;
extern FixedText PipboyRadioData_StationFrequencyKeySC;
extern FixedText PipboyRadioData_StationActiveKeySC;
extern FixedText PipboyRadioData_StationInRangeKeySC;

struct TextBase_BSFixedStringCS_dtor : FixedText
{
    ~TextBase_BSFixedStringCS_dtor();
};

struct TextCopy_BSFixedStringCS_ctor_2 : TextBase_BSFixedStringCS_dtor
{
    TextCopy_BSFixedStringCS_ctor_2(const TextCopy_BSFixedStringCS_ctor_2& source);
};

struct TextRef_BSFixedStringCS_ctor_3 : TextBase_BSFixedStringCS_dtor
{
    TextRef_BSFixedStringCS_ctor_3(const FixedText& source);
    const char* c_str() const { return BSFixedStringCS_QString(this); }
};
void Scaleform_GFx_Movie_CreateObject(void* movie, Value* out, const char* className, const Value* args, uint32_t argCount);
void Scaleform_GFx_Movie_CreateArray(void* movie, Value* out);
bool Scaleform_GFx_Value_ObjectInterface_SetMember(void* objInterface, void* data, const char* name, const Value* val, bool isDisplayObject);
void Scaleform_GFx_Value_ObjectInterface_ObjectRelease(void* objInterface, Value* val, void* data);
bool Scaleform_GFx_Value_ObjectInterface_PushBack(void* objInterface, void* data, const Value* val);
PipboyArray* PipboyObject_GetMember_PipboyArray_PipboyLogMenu(PipboyObject* object, FixedText* name);
uint32_t ReadValue28(const PipboyArray* object);

struct Value
{
    void*    pObjectInterface;
    uint32_t type;
    union {
        bool        bValue;
        int32_t     iValue;
        uint32_t    uValue;
        double      nValue;
        const char* pString;
        void*       pData;
    } value;
    uint64_t DataAux;            // 18

    Value() : pObjectInterface(0), type(0) {}
    Value(bool b) : pObjectInterface(0), type(2) { value.bValue = b; }
    Value(int32_t v) : pObjectInterface(0), type(3) { value.iValue = v; }
    Value(uint32_t v) : pObjectInterface(0), type(4) { value.uValue = v; }
    Value(double v) : pObjectInterface(0), type(5) { value.nValue = v; }
    Value(const char* s) : pObjectInterface(0), type(6) { value.pString = s; }

    ~Value()
    {
        if (IsManagedValue()) {
            Scaleform_GFx_Value_ObjectInterface_ObjectRelease(pObjectInterface, this, value.pData);
            pObjectInterface = 0;
        }
        type = 0;
    }

    bool IsManagedValue() const { return (type & 0x40) != 0; }
    bool IsDisplayObject() const { return (type & 0x8f) == 0x0a; }

    bool SetMember(const char* name, const Value& val)
    {
        return Scaleform_GFx_Value_ObjectInterface_SetMember(pObjectInterface, value.pData, name, &val, IsDisplayObject());
    }

    bool PushBack(const Value& val)
    {
        return Scaleform_GFx_Value_ObjectInterface_PushBack(pObjectInterface, value.pData, &val);
    }
};

struct EntryContext
{
    void**    movie;             // 00
    Value* list;              // 08
};

inline MemberEntry* FindEntry(PipboyObject* object, const char* key, uint32_t hash)
{
    MemberEntry* entry = &object->entries[hash & (object->capacity - 1)];
    if (entry && entry->next) {
        while (entry->key != key) {
            entry = entry->next;
            if (!entry || entry == object->sentinel) {
                entry = 0;
                break;
            }
        }
    } else {
        entry = 0;
    }
    return entry;
}

template <class T>
inline PrimitiveValue<T>* FindMember(PipboyObject* object, const FixedText& name)
{
    return (PrimitiveValue<T>*)object->Find(name);
}

struct PipboyRadioData
{
    uint8_t            pad00[0xa8];
    PipboyArray* rRadioStations;  // A8
};

void PipboyRadioData_ForEachRadioStation_lambda_4e03de11(PipboyRadioData* self, EntryContext* arFunc)
{
    for (uint32_t i = 0; i < ReadValue28(self->rRadioStations); ++i) {
        PipboyObject* sub = self->rRadioStations->items[i];
        TextRef_BSFixedStringCS_ctor_3 text(FindMember<TextCopy_BSFixedStringCS_ctor_2>(sub, PipboyRadioData_StationNameKeySC)->GetValue());
        if (BSFixedStringCS_QLength(&text) != 0) {
            Value entry;
            Scaleform_GFx_Movie_CreateObject(*arFunc->movie, &entry, 0, 0, 0);
            entry.SetMember("text", text.c_str());
            entry.SetMember("frequency", (double)FindMember<float>(sub, PipboyRadioData_StationFrequencyKeySC)->value);
            entry.SetMember("active", FindMember<bool>(sub, PipboyRadioData_StationActiveKeySC)->value);
            entry.SetMember("enabled", FindMember<bool>(sub, PipboyRadioData_StationInRangeKeySC)->value);
            arFunc->list->PushBack(entry);
        }
    }
}
}   // namespace ns_PipboyRadioData_ForEachRadioStation_lambda_4e03de11
