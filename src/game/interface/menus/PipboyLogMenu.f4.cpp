// Functions of game/interface/menus/PipboyLogMenu in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "shared/MemberValue.h"

// @f4 0x140b84d60  game/interface/menus/PipboyLogMenu.cpp:36
// Rebuilds the Pipboy "GeneralStatsList" Scaleform array: one object per
// stat category (text, statArray) holding one object per shown stat
// (text, value).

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

struct ObjectWithValue28
{
    uint8_t        pad00[0x18];
    PipboyObject** items;        // 18
};

const char* BSFixedStringCS_QString(const FixedText* text);
extern FixedText PipboyLogData_StatTypeNameKeySC;
extern FixedText PipboyLogData_StatArrayKeySC;
extern FixedText PipboyLogData_StatNameKeySC;
extern FixedText PipboyLogData_StatShowIfZeroKeySC;
extern FixedText PipboyLogData_StatValueKeySC;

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

void Scaleform_GFx_Movie_CreateArray(void* movie, Value* out);
void Scaleform_GFx_Movie_CreateObject(void* movie, Value* out, const char* className, const Value* args, uint32_t argCount);
bool Scaleform_GFx_Value_ObjectInterface_SetMember(void* objInterface, void* data, const char* name, const Value* val, bool isDisplayObject);
bool Scaleform_GFx_Value_ObjectInterface_GetMember(void* objInterface, void* data, const char* name, Value* val, bool isDisplayObject);
void Scaleform_GFx_Value_ObjectInterface_ObjectRelease(void* objInterface, Value* val, void* data);
bool Scaleform_GFx_Value_ObjectInterface_PushBack(void* objInterface, void* data, const Value* val);
bool Scaleform_GFx_Value_ObjectInterface_RemoveElements(void* objInterface, void* data, uint32_t index, int32_t count);
void Scaleform_RefCountImpl_AddRef(void* movie);
void Scaleform_GFx_Movie_Release(void* movie);
uint32_t ReadValue28(const ObjectWithValue28* object);

struct ObjectInterface
{
    void* vtable;
    void* movie;                 // 08
};

struct Value
{
    ObjectInterface* pObjectInterface;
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
    Value(int32_t v) : pObjectInterface(0), type(3) { value.iValue = v; }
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
    bool IsArray() const { return (type & 0x8f) == 9; }

    bool SetMember(const char* name, const Value& val)
    {
        return Scaleform_GFx_Value_ObjectInterface_SetMember(pObjectInterface, value.pData, name, &val, IsDisplayObject());
    }

    bool GetMember(const char* name, Value* val) const
    {
        return Scaleform_GFx_Value_ObjectInterface_GetMember(pObjectInterface, value.pData, name, val, IsDisplayObject());
    }

    bool PushBack(const Value& val)
    {
        return Scaleform_GFx_Value_ObjectInterface_PushBack(pObjectInterface, value.pData, &val);
    }

    bool ClearElements()
    {
        return Scaleform_GFx_Value_ObjectInterface_RemoveElements(pObjectInterface, value.pData, 0, -1);
    }
};

template <class T>
inline PrimitiveValue<T>* FindMember(PipboyObject* object, const FixedText& name)
{
    return (PrimitiveValue<T>*)object->Find(name);
}

struct StatsData
{
    uint8_t            pad000[0x7b8];
    ObjectWithValue28* categories;   // 7B8
};

extern StatsData* BSTSingletonSDMBase_pinstanceS_PipboyDataManager;

struct PipboyLogMenu
{
    void*     unk00;
    Value* root;              // 08

    void PipboyLogMenu_UpdateData();
};

void PipboyLogMenu::PipboyLogMenu_UpdateData()
{
    Value sfStatTypeArray;
    root->GetMember("GeneralStatsList", &sfStatTypeArray);
    if (sfStatTypeArray.IsArray()) {
        sfStatTypeArray.ClearElements();
        void* movie = sfStatTypeArray.pObjectInterface->movie;
        if (movie)
            Scaleform_RefCountImpl_AddRef(movie);
        ObjectWithValue28* categories = BSTSingletonSDMBase_pinstanceS_PipboyDataManager->categories;
        for (uint32_t i = 0; i < ReadValue28(categories); ++i) {
            Value sfStatTypeObj;
            Scaleform_GFx_Movie_CreateObject(movie, &sfStatTypeObj, 0, 0, 0);
            Value sfStatArray;
            Scaleform_GFx_Movie_CreateArray(movie, &sfStatArray);
            PipboyObject* category = categories->items[i];
            ObjectWithValue28* statList = (ObjectWithValue28*)category->Find(PipboyLogData_StatArrayKeySC);
            sfStatTypeObj.SetMember("text", TextRef_BSFixedStringCS_ctor_3(FindMember<TextCopy_BSFixedStringCS_ctor_2>(category, PipboyLogData_StatTypeNameKeySC)->GetValue()).c_str());
            sfStatTypeObj.SetMember("statArray", sfStatArray);
            for (uint32_t j = 0; j < ReadValue28(statList); ++j) {
                PipboyObject* stat = statList->items[j];
                uint32_t value = FindMember<uint32_t>(stat, PipboyLogData_StatValueKeySC)->value;
                bool show = FindMember<bool>(stat, PipboyLogData_StatShowIfZeroKeySC)->value;
                if (show || value) {
                    Value sfStatObj;
                    Scaleform_GFx_Movie_CreateObject(movie, &sfStatObj, 0, 0, 0);
                    sfStatObj.SetMember("text", TextRef_BSFixedStringCS_ctor_3(FindMember<TextCopy_BSFixedStringCS_ctor_2>(stat, PipboyLogData_StatNameKeySC)->GetValue()).c_str());
                    sfStatObj.SetMember("value", (int32_t)value);
                    sfStatArray.PushBack(sfStatObj);
                }
            }
            sfStatTypeArray.PushBack(sfStatTypeObj);
        }
        if (movie)
            Scaleform_GFx_Movie_Release(movie);
    }
}
