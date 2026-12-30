// Functions of game/interface/menus/PipboyPerksMenu in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include "shared/MemberValue.h"
#include "enums/BSContainer.h"

// @f4 0x140b98930  game/interface/menus/PipboyPerksMenu.cpp:51
// Builds a Scaleform object for one Pipboy perk entry that is shown and has
// a rank (clip, file, ranks, text, per-rank descriptions) and appends it to
// a Scaleform array.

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
extern const char str_empty[];
extern char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;

struct TextBuffer;
void MemoryManager_UpdateInitState(void* heap, int* state);
bool BSStringT_char_1_DynamicMemoryManagementPol_Set(TextBuffer* buffer, const char* text, uint32_t length);
extern FixedText PipboyPerksData_PerkChainListVisibilityKeySC;
extern FixedText PipboyPerksData_PerkChainRankKeySC;
extern FixedText PipboyPerksData_PerkChainPerksKeySC;
extern FixedText PipboyPerksData_PerkChainMaxRankKeySC;
extern FixedText PipboyPerksData_PerkChainClipKeySC;
extern FixedText PipboyPerksData_PerkChainSWFFileKeySC;
extern FixedText PipboyPerksData_PerkChainNameKeySC;
extern FixedText PipboyPerksData_PerkDescriptionKeySC;

static inline void HeapFree(void* memory)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    ((MemoryManager*)MemoryManager_Instance_cbuffer)->Deallocate(memory, false);
}

struct TextBuffer
{
    char*    data;               // 00
    uint16_t length;             // 08
    uint16_t capacity;           // 0A

    const char* c_str() const { return data ? data : str_empty; }

    void Copy(const TextBuffer& source)
    {
        const char* text = source.c_str();
        data = 0;
        length = 0;
        capacity = 0;
        BSStringT_char_1_DynamicMemoryManagementPol_Set(this, text, 0);
    }
};

struct OwnedText
{
    char*       data;
    const char* text;

    OwnedText(TextBuffer& buffer)
    {
        text = buffer.data ? buffer.data : "";
        data = buffer.data;
        buffer.data = 0;
        buffer.length = 0;
        buffer.capacity = 0;
    }

    ~OwnedText()
    {
        if (data)
            HeapFree(data);
    }

    const char* c_str() const { return text; }
};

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
void Scaleform_GFx_Movie_CreateArray(void* movie, GFxValue* out);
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

    void SetUndefined()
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

template <class T>
inline PrimitiveValue<T>* FindMember(PipboyObject* object, const FixedText& name)
{
    return (PrimitiveValue<T>*)object->Find(name);
}

struct Movie
{
    void UIUtils_CreateManagedString(GFxValue* out, const char* text);

    void MakeText(GFxValue* out, TextBuffer& buffer)
    {
        OwnedText text(buffer);
        UIUtils_CreateManagedString(out, text.c_str());
    }
};

struct MoviePtr
{
    Movie* object;

    Movie* operator->() const { return object; }
};

struct EntryContext
{
    MoviePtr* movie;             // 00
    GFxValue* list;              // 08
};

ObjectWithValue28* PipboyObject_GetMember_PipboyArray_PipboyPerksMenu(PipboyObject* object, FixedText* name);
PrimitiveValue<uint32_t>* PipboyObject_GetPrimitiveMember_unsigned_int_PipboyMapMenu(PipboyObject* object, FixedText* name);
PrimitiveValue<TextCopy_BSFixedStringCS_ctor_2>* PipboyObject_GetPrimitiveMember_BSFixedStringCS_PipboyPerksMenu(PipboyObject* object, FixedText* name);

int PipboyPerksMenu_lambda_9e60007a_operator_call(EntryContext* ctx, PipboyObject* arPerkChain)
{
    bool shown = FindMember<bool>(arPerkChain, PipboyPerksData_PerkChainListVisibilityKeySC)->value;
    uint32_t rank = FindMember<uint32_t>(arPerkChain, PipboyPerksData_PerkChainRankKeySC)->value;
    if (shown && rank) {
        GFxValue PerkChainObj;
        Scaleform_GFx_Movie_CreateObject(ctx->movie->object, &PerkChainObj, 0, 0, 0);
        ObjectWithValue28* descriptions = PipboyObject_GetMember_PipboyArray_PipboyPerksMenu(arPerkChain, &PipboyPerksData_PerkChainPerksKeySC);
        uint32_t maxRank = PipboyObject_GetPrimitiveMember_unsigned_int_PipboyMapMenu(arPerkChain, &PipboyPerksData_PerkChainMaxRankKeySC)->value;
        PerkChainObj.SetMember("clipName", PipboyObject_GetPrimitiveMember_unsigned_int_PipboyMapMenu(arPerkChain, &PipboyPerksData_PerkChainClipKeySC)->value);
        PerkChainObj.SetMember("SWFFile", TextRef_BSFixedStringCS_ctor_3(PipboyObject_GetPrimitiveMember_BSFixedStringCS_PipboyPerksMenu(arPerkChain, &PipboyPerksData_PerkChainSWFFileKeySC)->GetValue()).c_str());
        PerkChainObj.SetMember("rank", rank);
        PerkChainObj.SetMember("maxRank", maxRank);
        PerkChainObj.SetMember("text", TextRef_BSFixedStringCS_ctor_3(PipboyObject_GetPrimitiveMember_BSFixedStringCS_PipboyPerksMenu(arPerkChain, &PipboyPerksData_PerkChainNameKeySC)->GetValue()).c_str());
        PerkChainObj.SetMember("available", rank < maxRank);
        GFxValue descArray;
        GFxValue tempStr;
        Scaleform_GFx_Movie_CreateArray(ctx->movie->object, &descArray);
        for (uint32_t i = 0; i < maxRank; ++i) {
            PipboyObject* sub = descriptions->items[i];
            {
                TextBuffer buffer;
                buffer.Copy(FindMember<TextBuffer>(sub, PipboyPerksData_PerkDescriptionKeySC)->value);
                MoviePtr movie = *ctx->movie;
                OwnedText text(buffer);
                movie->UIUtils_CreateManagedString(&tempStr, text.c_str());
            }
            descArray.PushBack(tempStr);
            tempStr.SetUndefined();
        }
        PerkChainObj.SetMember("descriptions", descArray);
        ctx->list->PushBack(PerkChainObj);
    }
    return BSContainer::Continue;
}
