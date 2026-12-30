// Functions of game/interface/UISaveLoadManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "havok_base.h"
#include <new>
#include <intrin.h>
#include "shared/EntryManager.h"
#include "shared/HandleEntry.h"
#include "shared/HandleRefObject.h"
#include "shared/ManagedObject.h"
#include "BSScaleformExternalTexture.h"
#include "BSTArray_inst.h"
#include "types/BGSSaveLoadFileEntry.h"
#include "types/_FILETIME.h"
#include "types/_SYSTEMTIME.h"

// @f4 0x1412bc0e0  game/interface/UISaveLoadManager.cpp:142
namespace ns_UISaveLoadManager_Shutdown {
namespace Scaleform
{
    namespace GFx
    {
        class Value
        {
        public:
            class ObjectInterface
            {
            public:
                void ObjectRelease(Value* value, void* object);
            };

            bool IsManagedValue() const { return ((type >> 6) & 1) != 0; }

            void ReleaseManagedValue()
            {
                objectInterface->ObjectRelease(this, object);
                objectInterface = 0;
            }

            void SetUndefined()
            {
                if (IsManagedValue())
                {
                    ReleaseManagedValue();
                }
                type = 0;
            }

        private:
            ObjectInterface* objectInterface;   // 0x00
            uint32_t type;                      // 0x08
            void* object;                       // 0x10
            uint64_t dataAux;                   // 0x18
        };
    }
}

class NiTexture;


namespace BSTextureDB
{
    void PurgeUnusedTextures(bool force);
}

class BGSSaveLoadManager
{
public:
    void DeleteSaveGameList();

    uint8_t unk00[0x140];
    void* pSysUtilSaveCompleteCallback;                     // 0x140
    void* pSysUtilLoadCompleteCallback;                     // 0x148
};

extern BGSSaveLoadManager* pSaveLoadManager;

class UISaveLoadManager
{
public:
    virtual ~UISaveLoadManager();
    void Shutdown();

    uint64_t unk08;                                     // 0x08
    BSScaleformExternalTexture ScreenshotTexture[1];    // 0x10
    Scaleform::GFx::Value SaveLoadEntryList;            // 0x28
    uint32_t uiCurrIndex;                               // 0x48
    uint64_t uiLastBatchUpdateTime;                     // 0x50
    uint8_t byBatchSize;                                // 0x58
    bool bLoadingSaves;                                 // 0x59
    bool bPlayWithoutSaving;                            // 0x5a
    bool bSaveLoadEntryListInitialized;                 // 0x5b
};

// src: PC_PDB_2019 0x1412bc0e0
void UISaveLoadManager::Shutdown()
{
    for (BSScaleformExternalTexture& texture : ScreenshotTexture)
    {
        texture.SetTexture(0);
    }
    BSTextureDB::PurgeUnusedTextures(false);
    pSaveLoadManager->DeleteSaveGameList();
    SaveLoadEntryList.SetUndefined();
    uiCurrIndex = 0;
    uiLastBatchUpdateTime = 0;
    bLoadingSaves = false;
    pSaveLoadManager->pSysUtilSaveCompleteCallback = 0;
    pSaveLoadManager->pSysUtilLoadCompleteCallback = 0;
}
}   // namespace ns_UISaveLoadManager_Shutdown

// @f4 0x1412bc190  game/interface/UISaveLoadManager.cpp:156
namespace ns_UISaveLoadManager_ResetSaveList {
namespace Scaleform {
namespace GFx {

// A value passed between the game and its Scaleform movies.  src: modding community (Buffout 4 PDB)
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VT_Null = 1,
        VT_Boolean = 2,
        VT_Int = 3,
        VT_UInt = 4,
        VT_Number = 5,
        VT_String = 6,
        VT_StringW = 7,
        VT_Object = 8,
        VT_Array = 9,
        VT_DisplayObject = 10,
        VT_Closure = 11,
        VTC_ManagedBit = 0x40,
        VTC_ConvertBit = 0x80,
        VTC_TypeMask = VTC_ConvertBit | 0x0F
    };

    // The movie side of a managed value.  src: modding community (Buffout 4 PDB)
    class ObjectInterface {
    public:
        // Scaleform::GFx::Value::ObjectInterface::SetMember  // src: modding community (Buffout 4 PDB)
        bool Scaleform_GFx_Value_ObjectInterface_SetMember(void* data, const char* name, const Value& value, bool isDisplayObject);
        // Scaleform::GFx::Value::ObjectInterface::GetMember  // src: modding community (Buffout 4 PDB)
        bool Scaleform_GFx_Value_ObjectInterface_GetMember(void* data, const char* name, Value* value, bool isDisplayObject);
        // Scaleform::GFx::Value::ObjectInterface::Invoke  // src: modding community (Buffout 4 PDB)
        bool Scaleform_GFx_Value_ObjectInterface_Invoke(void* data, Value* result, const char* name, const Value* args, uint64_t count,
                           bool isDisplayObject);
        // Scaleform::GFx::Value::ObjectInterface::GetElement  // src: modding community (Buffout 4 PDB)
        bool Scaleform_GFx_Value_ObjectInterface_GetElement(void* data, uint32_t index, Value* value);
        // Scaleform::GFx::Value::ObjectInterface::ObjectAddRef  // src: modding community (Buffout 4 PDB)
        void Scaleform_GFx_Value_ObjectInterface_ObjectAddRef(Value* value, void* data);
        // Scaleform::GFx::Value::ObjectInterface::ObjectRelease  // src: modding community (Buffout 4 PDB)
        void Scaleform_GFx_Value_ObjectInterface_ObjectRelease(Value* value, void* data);
    };

    union ValueUnion {
        int32_t IValue;
        uint32_t UIValue;
        double NValue;
        bool BValue;
        const char* pString;
        const char** pStringManaged;
        void* pData;
    };

    Value() : pObjectInterface(0), Type(VT_Undefined) {}
    Value(bool v) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = v; }
    Value(int32_t v) : pObjectInterface(0), Type(VT_Int) { mValue.IValue = v; }
    Value(uint32_t v) : pObjectInterface(0), Type(VT_UInt) { mValue.UIValue = v; }
    Value(double v) : pObjectInterface(0), Type(VT_Number) { mValue.NValue = v; }
    Value(const char* v) : pObjectInterface(0), Type(VT_String) { mValue.pString = v; }

    ~Value()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Undefined;
    }

    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }
    bool IsArray() const { return (Type & VTC_TypeMask) == VT_Array; }
    bool IsNull() const { return (Type & VTC_TypeMask) == VT_Null; }
    bool IsObject() const
    {
        uint32_t type = Type & VTC_TypeMask;
        return type == VT_Object || type == VT_Array || type == VT_DisplayObject || type == VT_Closure;
    }
    bool IsDisplayObject() const { return (Type & VTC_TypeMask) == VT_DisplayObject; }
    bool GetBool() const { return mValue.BValue; }
    const char* GetString() const { return IsManagedValue() ? *mValue.pStringManaged : mValue.pString; }

    void SetUndefined()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Undefined;
    }

    void SetNumber(double v)
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Number;
        mValue.NValue = v;
    }

    void SetBoolean(bool v)
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Boolean;
        mValue.BValue = v;
    }

    void AcquireManagedValue(const Value& src)
    {
        pObjectInterface = src.pObjectInterface;
        pObjectInterface->Scaleform_GFx_Value_ObjectInterface_ObjectAddRef(this, mValue.pData);
    }
    void ReleaseManagedValue()
    {
        pObjectInterface->Scaleform_GFx_Value_ObjectInterface_ObjectRelease(this, mValue.pData);
        pObjectInterface = 0;
    }

    bool SetMember(const char* name, const Value& value)
    {
        return pObjectInterface->Scaleform_GFx_Value_ObjectInterface_SetMember(mValue.pData, name, value, IsDisplayObject());
    }
    bool Invoke(const char* name, Value* result, const Value* args, uint64_t count)
    {
        return pObjectInterface->Scaleform_GFx_Value_ObjectInterface_Invoke(mValue.pData, result, name, args, count, IsDisplayObject());
    }
    bool GetElement(uint32_t index, Value* value) const { return pObjectInterface->Scaleform_GFx_Value_ObjectInterface_GetElement(mValue.pData, index, value); }
    bool GetMember(const char* name, Value* value) const
    {
        return pObjectInterface->Scaleform_GFx_Value_ObjectInterface_GetMember(mValue.pData, name, value, IsDisplayObject());
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    uint64_t DataAux;  // src: reasoned (copied at +0x18)
};

}  // namespace GFx
}  // namespace Scaleform

// Loads and saves games.  src: modding community (Buffout 4 PDB)
class BGSSaveLoadManager {
public:
    // BGSSaveLoadManager::DeleteSaveGameList  // src: modding community (Buffout 4 PDB)
    void DeleteSaveGameList();
};

// The save and load manager.  src: reasoned
extern BGSSaveLoadManager* pSaveLoadManager;

// The save list shared by the menus.  src: modding community (Buffout 4 PDB)
class UISaveLoadManager {
public:
    // UISaveLoadManager::ResetSaveList  // src: modding community (Buffout 4 PDB)
    void ResetSaveList();

    uint8_t pad000[0x28];  // src: reasoned (the list value starts at +0x28)
    Scaleform::GFx::Value saveList;
    uint32_t saveCount;  // src: reasoned (+0x48)
    void* selectedSave;  // src: reasoned (+0x50)
    bool listBuilt;
    bool listChanged;  // src: reasoned (+0x59)
};

// Drops the list of saved games and the movie's copy of it.
void UISaveLoadManager::ResetSaveList()
{
    pSaveLoadManager->DeleteSaveGameList();
    saveList.SetUndefined();
    saveCount = 0;
    selectedSave = 0;
    listChanged = false;
}
}   // namespace ns_UISaveLoadManager_ResetSaveList

// @f4 0x1412bc200  game/interface/UISaveLoadManager.cpp:191
typedef void (*CallbackFunc)();

// src: reasoned name; calls the given callback if there is one and always reports success
bool InvokeOptionalCallback(void* a_context, CallbackFunc a_callback)
{
    if (a_callback)
        a_callback();
    return true;
}

// @f4 0x1412bc220  game/interface/UISaveLoadManager.cpp:461
namespace ns_UISaveLoadManager_IsSaveValid {
struct Type;
struct Type1_8;

struct Type
{
	char pad00[0x8];
	Type1_8* p8;
	char pad10[0x8];
	unsigned int u18;
};

struct Type1_8
{
	unsigned __int64 a0[1];
};

extern Type* pSaveLoadManager;
unsigned char BGSSaveLoadFileEntry_IsCorrupt(unsigned __int64, unsigned __int64, Type*);
unsigned char BGSSaveLoadFileEntry_GetNeedsSync(unsigned __int64);

unsigned char UISaveLoadManager_IsSaveValid(void*, unsigned __int64 aiSaveIndex)
{
	if ((int)((unsigned int)aiSaveIndex) >= 0)
	{
	Type* v0 = pSaveLoadManager;
	unsigned int u182 = v0->u18;
	if ((int)((unsigned int)aiSaveIndex) < (int)u182)
	{
	unsigned __int64 v2 = v0->p8->a0[(unsigned __int64)((u182 - (unsigned int)aiSaveIndex) - 1)];
	unsigned __int64 v4;
	v4 = (unsigned __int64)v0->p8;
	if (v2)
	{
	unsigned char corrupt = BGSSaveLoadFileEntry_IsCorrupt(v2, aiSaveIndex, v0);
	unsigned __int64 v3;
	v3 = corrupt;
	if (!(unsigned char)corrupt)
	{
	unsigned char needsSync = BGSSaveLoadFileEntry_GetNeedsSync(v2);
	if (!(unsigned char)needsSync)
	{
	return 1;
	}
	v3 = needsSync;
	}
	v4 = v3;
	}
	}
	}
	return 0;
}
}   // namespace ns_UISaveLoadManager_IsSaveValid

// @f4 0x1412bc280  game/interface/UISaveLoadManager.cpp:226
int UISaveLoadManager_CanSaveOnCurrentDevice()
{
    return 0;
}

// @f4 0x1412bc290  game/interface/UISaveLoadManager.cpp:236
struct State
{
    uint8_t unk00[0x28];
    void* unk28;
    uint32_t unk30;
    uint8_t unk34[4];
    void* unk38;
    uint8_t unk40[0x18];
    uint8_t unk58;
    uint8_t unk59[2];
    uint8_t unk5b;
};

void Scaleform_GFx_Value_operator_assign(void** slot, void* context);
int Scaleform_GFx_Value_ObjectInterface_GetArraySize(void* first, void* second);

void UISaveLoadManager_SetSaveLoadListParams(State* state, void* context, uint8_t flag)
{
    Scaleform_GFx_Value_operator_assign(&state->unk28, context);
    if ((state->unk30 & 0x8f) == 9) {
        int result = Scaleform_GFx_Value_ObjectInterface_GetArraySize(state->unk28, state->unk38);
        state->unk58 = flag;
        if (result == 0)
            state->unk5b = (uint8_t)result;
    } else {
        state->unk58 = flag;
    }
}

// @f4 0x1412bc7a0  game/interface/UISaveLoadManager.cpp:577
namespace ns_UISaveLoadManager_FillCharacterList {
union GfxPayload {
    void* pointer;
    double number;
};

namespace Scaleform {
namespace GFx {

class Movie {
public:
    uint8_t unk00[0x18];
    void* pASMovieRoot;
};

class Value {
public:
    void* object;
    uint32_t flags;
    uint32_t unk0c;
    GfxPayload payload;
    uint64_t dataAux;
};

}
}

typedef Scaleform::GFx::Value GfxValue;

struct SaveEntry {
    uint64_t id;
    BSFixedString name;
    SaveEntry* next;
};

struct BGSSaveLoadManager {
    uint8_t unk00[0x7c];
    uint32_t PlayerIDNameMap_uiSize;
    uint8_t unk80[0x18];
    SaveEntry* PlayerIDNameMap_pTable;
};

struct CallbackContext {
    Scaleform::GFx::Movie* movie;
    GfxValue* value;
    double* id;
    GfxValue* list;
};

class UISaveLoadManager {
public:
    uint8_t unk00[0x10];
    uint8_t ScreenshotTexture[0x18];
    Scaleform::GFx::Value SaveLoadEntryList;
    uint32_t uiCurrIndex;
    uint32_t unk4c;
    uint64_t uiLastBatchUpdateTime;
    uint8_t byBatchSize;
    bool bLoadingSaves;
    bool bPlayWithoutSaving;
    bool bSaveLoadEntryListInitialized;

    void FillCharacterList(Scaleform::GFx::Movie& arMovie, Scaleform::GFx::Value& arEntryList);
};

extern const char str_id[];
extern BGSSaveLoadManager* pSaveLoadManager;

bool Scaleform_GFx_Value_ObjectInterface_RemoveElements(void* object, void* data, uint32_t count, int mode);
void Scaleform_GFx_Movie_CreateObject(void* movie, GfxValue* value, uint32_t arg2, uint32_t arg3, uint32_t arg4);
bool Scaleform_GFx_Value_ObjectInterface_SetMember(void* object, void* data, const char* name, const GfxValue* value, bool flag);
void Scaleform_GFx_Value_ObjectInterface_ObjectRelease(void* object, GfxValue* value, void* data);
bool Scaleform_GFx_Value_ObjectInterface_PushBack(void* object, void* data, const GfxValue* value);
void BGSSaveLoadManager_FillPlayerIDNameMap(BGSSaveLoadManager* manager);
int UISaveLoadManager_lambda_1f2d4251_operator_call(CallbackContext* context, uint64_t id, void* data);

struct SaveEntryIter {
    SaveEntry* cur;
    SaveEntry* end;
    bool atEmpty() const { return cur < end && cur->next == 0; }
};

static inline bool HasBit(uint32_t value, unsigned int bit)
{
    return (value >> bit) & 1;
}

static inline void ReleaseValue(GfxValue& value)
{
    if (HasBit(value.flags, 6))
        Scaleform_GFx_Value_ObjectInterface_ObjectRelease(value.object, &value, value.payload.pointer);
}

static inline void SetMemberAndRelease(GfxValue& owner, const char* name, GfxValue& value)
{
    bool flag = (owner.flags & 0x8f) == 0xa;
    Scaleform_GFx_Value_ObjectInterface_SetMember(owner.object, owner.payload.pointer, name, &value, flag);
    ReleaseValue(value);
}

// src: PC_PDB_2019 0x1412bc7a0
void UISaveLoadManager::FillCharacterList(Scaleform::GFx::Movie& arMovie, Scaleform::GFx::Value& arEntryList)
{
    Scaleform_GFx_Value_ObjectInterface_RemoveElements(arEntryList.object, arEntryList.payload.pointer, 0, -1);

    GfxValue obj;
    obj.object = 0;
    obj.flags = 0;
    double id = 0.0;
    Scaleform_GFx_Movie_CreateObject(&arMovie, &obj, 0, 0, 0);

    {
        GfxValue value;
        value.payload.pointer = const_cast<char*>("$Show All Saves");
        value.object = 0;
        value.flags = 6;
        SetMemberAndRelease(obj, "text", value);
    }
    {
        GfxValue value;
        value.payload.number = id;
        value.object = 0;
        value.flags = 5;
        SetMemberAndRelease(obj, str_id, value);
    }

    Scaleform_GFx_Value_ObjectInterface_PushBack(arEntryList.object, arEntryList.payload.pointer, &obj);

    BGSSaveLoadManager_FillPlayerIDNameMap(pSaveLoadManager);

    {
    SaveEntry* begin = pSaveLoadManager->PlayerIDNameMap_pTable;
    CallbackContext context;
    context.movie = &arMovie;
    context.value = &obj;
    context.id = &id;
    context.list = &arEntryList;

    SaveEntry* it = 0;
    SaveEntry* end = 0;
    if (begin) {
        SaveEntryIter i;
        i.cur = begin;
        i.end = i.cur + pSaveLoadManager->PlayerIDNameMap_uiSize;
        while (i.atEmpty())
            ++i.cur;
        it = i.cur;
        end = i.end;
    }
    SaveEntry* stop = 0;
    if (begin)
        stop = begin + pSaveLoadManager->PlayerIDNameMap_uiSize;
    int result = 1;
    while (it != stop) {
        if (result != 1)
            break;
        result = UISaveLoadManager_lambda_1f2d4251_operator_call(&context, it->id, &it->name);
        do {
            ++it;
        } while (it < end && it->next == 0);
    }
    }

    ReleaseValue(obj);
}
}   // namespace ns_UISaveLoadManager_FillCharacterList

// @f4 0x1412bc9c0  game/interface/UISaveLoadManager.cpp:620
namespace ns_UISaveLoadManager_SetCurrentCharacter {
namespace Scaleform
{
    namespace GFx
    {
        class Value
        {
        public:
            class ObjectInterface
            {
            public:
                void ObjectRelease(Value* value, void* object);
            };

            bool IsManagedValue() const { return (type >> 6) & 1; }

            void ReleaseManagedValue()
            {
                objectInterface->ObjectRelease(this, object);
                objectInterface = 0;
            }

            void ChangeType(uint32_t newType)
            {
                if (IsManagedValue())
                    ReleaseManagedValue();
                type = newType;
            }

            void SetUndefined() { ChangeType(0); }

        private:
            ObjectInterface* objectInterface;   // 0x00
        public:
            uint32_t type;                      // 0x08
        private:
            void* object;                       // 0x10
            uint64_t dataAux;                   // 0x18
        };
    }
}

class BGSSaveLoadManager
{
public:
    void DeleteSaveGameList();
    void ChangeDisplayPlayerID(uint64_t aID);
    void BuildSaveGameList(uint64_t aID);
};

extern BGSSaveLoadManager* pSaveLoadManager;

class UISaveLoadManager
{
public:
    void SetCurrentCharacter(uint64_t aCurrentID);

    char pad00[0x28];
    Scaleform::GFx::Value SaveLoadEntryList;    // 0x28
    uint32_t uiCurrIndex;                       // 0x48
    char pad4c[4];
    uint64_t uiLastBatchUpdateTime;             // 0x50
    char pad58;
    bool bLoadingSaves;                         // 0x59
};

// src: PC_PDB_2019 0x1412bc9c0
void UISaveLoadManager::SetCurrentCharacter(uint64_t aCurrentID)
{
    pSaveLoadManager->DeleteSaveGameList();
    SaveLoadEntryList.SetUndefined();
    uiCurrIndex = 0;
    uiLastBatchUpdateTime = 0;
    bLoadingSaves = false;
    pSaveLoadManager->ChangeDisplayPlayerID(aCurrentID);
    pSaveLoadManager->BuildSaveGameList(aCurrentID);
}
}   // namespace ns_UISaveLoadManager_SetCurrentCharacter

// @f4 0x1412bca50  game/interface/UISaveLoadManager.cpp:406
namespace ns_UISaveLoadManager_GetContinueCharacter {
extern void* pSaveLoadManager;
void* nsBGSSaveLoadManager_GetPlayerIDFromFileName(void* arg);

struct ArrayEntry { void* value; };
struct ArrayObject {
    BSSpinLock lock;
    BSTArrayHeapAllocator allocator;
    uint32_t size;
};
struct CountView {
    char pad[0x18];
    uint32_t count;
};

void* UISaveLoadManager_GetContinueCharacter()
{
    ArrayObject* arr = static_cast<ArrayObject*>(pSaveLoadManager);
    if (static_cast<CountView*>(pSaveLoadManager)->count != 0) {
        void** data = static_cast<void**>(arr->allocator.data);
        void* entry = data[arr->size - 1];
        if (entry != nullptr)
            return nsBGSSaveLoadManager_GetPlayerIDFromFileName(static_cast<ArrayEntry*>(entry)->value);
    }
    return nullptr;
}
}   // namespace ns_UISaveLoadManager_GetContinueCharacter

// @f4 0x1412bca80  game/interface/UISaveLoadManager.cpp:345
extern void* pSaveLoadManager;

void BGSSaveLoadManager_SaveGame(void*, int, uint32_t, int, bool);

void UISaveLoadManager_SaveNewGame(void*, void*, uint32_t value3)
{
    BGSSaveLoadManager_SaveGame(pSaveLoadManager, 0, value3 | 0xffffffff, 0, true);
}

// @f4 0x1412bcab0  game/interface/UISaveLoadManager.cpp:352
namespace ns_UISaveLoadManager_OverwriteSave {
struct StackEntry;

// Stack of entries; index 0 is the most recent.
struct EntryStack
{
    void* allocator;
    StackEntry** data;  // 0x08
    uint32_t capacity;  // 0x10
    uint32_t pad14;
    uint32_t size;      // 0x18
};

extern EntryStack* pSaveLoadManager;

void BGSSaveLoadFileEntry_SaveGame(StackEntry* entry);

struct UISaveLoadManager
{
    void UISaveLoadManager_OverwriteSave(int depth);
};

// Activates the entry depth places below the top of the global stack, if there is one.
void UISaveLoadManager::UISaveLoadManager_OverwriteSave(int auiSaveIndex)
{
    if (auiSaveIndex >= 0)
    {
        EntryStack* stack = pSaveLoadManager;
        int size = (int)stack->size;
        if (auiSaveIndex < size)
        {
            StackEntry* entry = stack->data[stack->size - auiSaveIndex - 1];
            if (entry)
                BGSSaveLoadFileEntry_SaveGame(entry);
        }
    }
}
}   // namespace ns_UISaveLoadManager_OverwriteSave

// @f4 0x1412bcaf0  game/interface/UISaveLoadManager.cpp:362
namespace ns_UISaveLoadManager_LoadSavedGame {
struct Object;
struct Object2;

struct Object
{
    bool pad0[0x8];
    void* m8; // +0x8
    uint8_t pad10[0x8];
    int m18; // +0x18
    uint8_t pad1c[0x24];
    uint32_t m40; // +0x40
    uint8_t pad44[0x4];
    void* __restrict m48; // +0x48
};

struct Object2
{
    int8_t pad0[0x3c];
    float m3c; // +0x3c
    float m40; // +0x40
};

extern Object* __restrict pSaveLoadManager;
extern float LoadingMenu_fLoadGameLevelProgress;
extern float LoadingMenu_fLoadGameLevelThreshold;
extern int LoadingMenu_uiLoadGameLevel;
unsigned int BGSSaveLoadFileEntry_GetPlayerLevel(void*) throw();
void BGSSaveLoadFileEntry_LoadData(void*, unsigned int, void*);

void UISaveLoadManager_LoadSavedGame(void* __restrict apArg1, int auiSaveIndex)
{
    if (0 <= auiSaveIndex && auiSaveIndex < pSaveLoadManager->m18)
    {
        auto t3 = (void**)pSaveLoadManager->m8;
        auto t7 = pSaveLoadManager->m18;
        void* __restrict value4 = (t3)[(unsigned int)((t7 - auiSaveIndex) - 1)];
        if (0 != (((void**)pSaveLoadManager->m8)[(unsigned int)((pSaveLoadManager->m18 - auiSaveIndex) - 1)]))
        {
            Object2* value;
            auto t5 = (&pSaveLoadManager->m18)[0];
            auto t2 = (void**)pSaveLoadManager->m8;
            auto t1 = pSaveLoadManager->m18;
            value = (Object2*)(((t2))[(unsigned int)((((t5)) - auiSaveIndex) - 1)]);
            auto t6 = (void**)pSaveLoadManager->m8;
            BGSSaveLoadFileEntry_LoadData((t6)[(unsigned int)((t1 - auiSaveIndex) - 1)], auiSaveIndex, pSaveLoadManager);
            float value2 = value->m40;
            float value3;
            value3 = value->m3c;
            LoadingMenu_uiLoadGameLevel = BGSSaveLoadFileEntry_GetPlayerLevel(value);
            LoadingMenu_fLoadGameLevelProgress = value3;
            LoadingMenu_fLoadGameLevelThreshold = value2;
            pSaveLoadManager->m48 = value;
            (pSaveLoadManager->m40) |= 64;
            value4 = value;
        }
    }
}
}   // namespace ns_UISaveLoadManager_LoadSavedGame

// @f4 0x1412bcb90  game/interface/UISaveLoadManager.cpp:370
namespace ns_UISaveLoadManager_ContinueLastSavedGame {
class IMessageBoxCallback;

// src: PC_PDB_2019 (enum key; the value name is reasoned: the type passed by this call)
enum WARNING_TYPES
{
    kWarningType6 = 6
};

// src: PC_PDB_2019 (class key, CreateOKMessage)
class MessageMenuManager
{
public:
    void CreateOKMessage(const char* apHeader, const char* apBody, IMessageBoxCallback* apCallback, WARNING_TYPES aeType, bool abFlag);
};


// src: PC_PDB_2019 (class key, BuildSaveGameList); member names reasoned from their use, offsets from the game
class BGSSaveLoadManager
{
public:
    virtual ~BGSSaveLoadManager();
    void BuildSaveGameList(uint64_t auiTime);

    // 08: the save-game list (BSTArray of entries: data, capacity, size)
    BGSSaveLoadFileEntry** ppSaveGames;     // 08
    uint32_t uiSaveGamesCapacity;           // 10
    uint32_t uiPad14;                       // 14
    uint32_t uiNumSaveGames;                // 18
    uint32_t uiPad1C;                       // 1c
    bool bSaveGameListBuilt;                // 20
    uint32_t uiNumSaves;                    // 24
    uint8_t unk028[0xd8 - 0x28];
    uint64_t uiListTime;                    // d8
};

extern BGSSaveLoadManager* pSaveLoadManager;
extern MessageMenuManager* BSTSingletonSDMBase_pinstanceS_MessageMenuManager;
extern const char str_empty[];
extern const char* sSaveNotAvailable_uValue_str;
extern const char* sSaveGameCorruptMenuMessage_uValue_str;

class UISaveLoadManager
{
public:
    bool ContinueLastSavedGame();

protected:
    void QueueLoadGame(BGSSaveLoadFileEntry* apEntry);
};

// src: PC_PDB_2019 0x1412bcb90
bool UISaveLoadManager::ContinueLastSavedGame()
{
    bool bResult = false;
    if (pSaveLoadManager->uiNumSaves > 0)
    {
        if (!pSaveLoadManager->bSaveGameListBuilt)
        {
            pSaveLoadManager->BuildSaveGameList(pSaveLoadManager->uiListTime);
        }

        BGSSaveLoadFileEntry* pEntry = pSaveLoadManager->ppSaveGames[pSaveLoadManager->uiNumSaveGames - 1];
        if (!pEntry)
        {
            BSTSingletonSDMBase_pinstanceS_MessageMenuManager->CreateOKMessage(str_empty, sSaveNotAvailable_uValue_str, 0, kWarningType6, false);
        }
        else if (pEntry->IsCorrupt() || pEntry->GetNeedsSync())
        {
            BSTSingletonSDMBase_pinstanceS_MessageMenuManager->CreateOKMessage(str_empty, sSaveGameCorruptMenuMessage_uValue_str, 0, kWarningType6, false);
        }
        else
        {
            QueueLoadGame(pEntry);
            bResult = true;
        }
    }
    return bResult;
}
}   // namespace ns_UISaveLoadManager_ContinueLastSavedGame

// @f4 0x1412bcc60  game/interface/UISaveLoadManager.cpp:436
namespace ns_UISaveLoadManager_DeleteSave {
struct ItemListHolder {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    int32_t count;
};

struct GlobalItemList {
    uint64_t unk00;
    void** items;
};

struct UISaveLoadManager {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t SaveLoadEntryList_pObjectInterface;
    uint64_t unk30;
    uint64_t SaveLoadEntryList_mValue;
    uint64_t SaveLoadEntryList_DataAux;
    int32_t uiCurrIndex;
    uint64_t uiLastBatchUpdateTime;
    uint8_t byBatchSize;
    uint8_t bLoadingSaves;
    void DeleteSave(int32_t index);
};

extern GlobalItemList* pSaveLoadManager;

void BGSSaveLoadFileEntry_DeleteGame(void* item);

void UISaveLoadManager::DeleteSave(int32_t aiSaveIndex)
{
    if (aiSaveIndex < 0)
        return;

    ItemListHolder* list = (ItemListHolder*)pSaveLoadManager;
    int32_t count = list->count;
    if (aiSaveIndex >= count)
        return;

    uint32_t slot = (uint32_t)(count - aiSaveIndex - 1);
    void* item = ((GlobalItemList*)list)->items[slot];
    if (item == 0)
        return;

    BGSSaveLoadFileEntry_DeleteGame(item);

    if (bLoadingSaves != 0)
        uiCurrIndex--;
}
}   // namespace ns_UISaveLoadManager_DeleteSave

// @f4 0x1412bd010  game/interface/UISaveLoadManager.cpp:519
namespace ns_UISaveLoadManager_ParseDateString {


extern "C" __declspec(dllimport) int __stdcall FileTimeToLocalFileTime(const _FILETIME* lpFileTime, _FILETIME* lpLocalFileTime);
extern "C" __declspec(dllimport) int __stdcall FileTimeToSystemTime(const _FILETIME* lpFileTime, _SYSTEMTIME* lpSystemTime);

class BSString {
public:
    char* pString;
    unsigned short sLen;
    unsigned short sMaxLen;
};

int FormatBSString(BSString* apString, const char* apFormat, ...);


class UISaveLoadManager {
public:
    bool ParseDateString(BGSSaveLoadFileEntry* apSaveEntry, BSString& arOutString) const;
};

// src: PC_PDB_2019 0x1412bd010 (UISaveLoadManager::ParseDateString)
bool UISaveLoadManager::ParseDateString(BGSSaveLoadFileEntry* apSaveEntry, BSString& arOutString) const {
    _FILETIME saveFileTime;
    apSaveEntry->GetSaveCreationFileTime(saveFileTime);
    if (saveFileTime.dwHighDateTime == 0 && saveFileTime.dwLowDateTime == 0) {
        return false;
    }
    _FILETIME localTime;
    FileTimeToLocalFileTime(&saveFileTime, &localTime);
    _SYSTEMTIME LocalSysTime;
    FileTimeToSystemTime(&localTime, &LocalSysTime);
    FormatBSString(&arOutString, "%u/%u/%d", LocalSysTime.wMonth, LocalSysTime.wDay, LocalSysTime.wYear % 100);
    return true;
}
}   // namespace ns_UISaveLoadManager_ParseDateString

// @f4 0x1412bd0b0  game/interface/UISaveLoadManager.cpp:420
namespace ns_UISaveLoadManager_QueueLoadGame {

struct AudioManager
{
    uint8_t managerState[0x40];
    uint32_t flags;
    BGSSaveLoadFileEntry* activeEvent;
};

struct AudioEventVisitor;

extern AudioManager* pSaveLoadManager;
extern uint32_t LoadingMenu_uiLoadGameLevel;
extern float LoadingMenu_fLoadGameLevelProgress;
extern float LoadingMenu_fLoadGameLevelThreshold;

void BGSSaveLoadFileEntry_LoadData(BGSSaveLoadFileEntry* event);
uint32_t BGSSaveLoadFileEntry_GetPlayerLevel(BGSSaveLoadFileEntry* event);

void UISaveLoadManager_QueueLoadGame(AudioEventVisitor* visitor, BGSSaveLoadFileEntry* apSaveEntry)
{
    if (apSaveEntry)
    {
        BGSSaveLoadFileEntry_LoadData(apSaveEntry);
        const float pitch = apSaveEntry->fLevelThreshold;
        const float volume = apSaveEntry->fLevelProgress;
        LoadingMenu_uiLoadGameLevel = BGSSaveLoadFileEntry_GetPlayerLevel(apSaveEntry);
        LoadingMenu_fLoadGameLevelProgress = volume;
        LoadingMenu_fLoadGameLevelThreshold = pitch;
        AudioManager* manager = pSaveLoadManager;
        manager->flags |= 0x40;
        manager->activeEvent = apSaveEntry;
    }
}
}   // namespace ns_UISaveLoadManager_QueueLoadGame

// @f4 0x1412bd150  game/interface/UISaveLoadManager.cpp:60
namespace ns_SetLocationName {
// src: PC_PDB_2019 0x1412bd150
// anonymous-namespace helper that writes a save entry's display name into a movie text field.

struct Movie;

namespace Scaleform {
namespace GFx {

class Value {
public:
    class ObjectInterface {
    public:
        void* vtable;
        Movie* pMovie;
        bool SetMember(void* object, const char* name, const Value& value, bool convert);
        void ObjectRelease(Value* value, void* object);
    };
    struct ValueUnion { void* pObject; };

    ObjectInterface* pObjectInterface;
    int Type;
    ValueUnion mValue;
    unsigned __int64 DataAux;
};

} // namespace GFx
} // namespace Scaleform

struct BGSSaveLoadFileEntry;
extern void BGSSaveLoadFileEntry_LoadData(BGSSaveLoadFileEntry* entry);

struct BGSSaveLoadFileEntry {
    char* pFileName;
    char* pPlayerName;
    char* pPlayerTitle;
    char* pLocation;
    char* pPlayTime;
    char* pRaceName;
    int iVersion;
    unsigned int uiSaveGameNumber;
    unsigned int iPlayerLevel;
    float fLevelProgress;
    float fLevelThreshold;
    unsigned int iScreenshotWidth;
    unsigned int iScreenshotHeight;
    unsigned int iScreenshotOffset;

    bool IsAutosave();
    bool IsQuicksave();
    bool IsModded();
    // LoadData called by placeholder below
    const char* GetLocation() const {
        if (!pLocation)
            BGSSaveLoadFileEntry_LoadData((BGSSaveLoadFileEntry*)this);
        return pLocation;
    }
};

static __inline const char* EnsureLocation(BGSSaveLoadFileEntry* e) {
    if (!e->pLocation)
        BGSSaveLoadFileEntry_LoadData(e);
    return e->pLocation;
}

extern bool BGSSaveLoadFileEntry_IsModded(BGSSaveLoadFileEntry* entry);
extern void UIUtils_CreateManagedString(Movie& movie, Scaleform::GFx::Value* value, const char* text);
extern "C" __declspec(dllimport) int __cdecl strcpy_s(char* dst, size_t size, const char* src);
extern "C" __declspec(dllimport) int __cdecl strcat_s(char* dst, size_t size, const char* src);

extern const char str_empty[];
extern const char* sMenuDisplayExitsaveName_uValue_str;
extern const char* sMenuDisplayQuicksaveName_uValue_str;
extern const char* sMenuDisplayUnknownLocationString_uValue_str;

void SetLocationName(Scaleform::GFx::Value& arPanelObj, BGSSaveLoadFileEntry* apEntry)
{
    char ptemp[0x104];
    strcpy_s(ptemp, sizeof(ptemp), BGSSaveLoadFileEntry_IsModded(apEntry) ? "[M] " : str_empty);

    const char* location;
    if (apEntry->IsQuicksave()) {
        location = sMenuDisplayQuicksaveName_uValue_str;
    } else if (apEntry->IsAutosave()) {
        location = sMenuDisplayExitsaveName_uValue_str;
    } else {
        const char* loc = EnsureLocation(apEntry);
        if (loc && loc[0]) {
            loc = EnsureLocation(apEntry);
            location = loc;
        } else {
            location = sMenuDisplayUnknownLocationString_uValue_str;
        }
    }
    strcat_s(ptemp, sizeof(ptemp), location);

    Scaleform::GFx::Value newValue;
    newValue.pObjectInterface = 0;
    newValue.Type = 0;
    UIUtils_CreateManagedString(*arPanelObj.pObjectInterface->pMovie, &newValue, ptemp);

    arPanelObj.pObjectInterface->SetMember(arPanelObj.mValue.pObject, "text", newValue,
                                            (arPanelObj.Type & 0x8f) == 0xa);

    bool release = (((unsigned int)newValue.Type >> 6) & 1) != 0;
    if (release)
        newValue.pObjectInterface->ObjectRelease(&newValue, newValue.mValue.pObject);
}
}   // namespace ns_SetLocationName

// @f4 0x1412bd700  bsmain/BSQueuedResourceCollection.h:216
namespace ns_UISaveLoadManager_lambda_0bc98640_operator_call {
struct UISaveLoadManager_lambda_0bc98640_operator_call_Target;

struct UISaveLoadManager_lambda_0bc98640_operator_call_Registry {
    uint8_t base[0x200];
    uint8_t table[1];
};

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* table, UISaveLoadManager_lambda_0bc98640_operator_call_Target* target, uint32_t id);

extern UISaveLoadManager_lambda_0bc98640_operator_call_Registry* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

// Registers the target under the given id when one is supplied; always reports false.
bool UISaveLoadManager_lambda_0bc98640_operator_call(const uint32_t* id, UISaveLoadManager_lambda_0bc98640_operator_call_Target** aHandle)
{
    if (*aHandle) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->table, *aHandle, *id);
    }
    return false;
}
}   // namespace ns_UISaveLoadManager_lambda_0bc98640_operator_call

// @f4 0x1412bd780  bsmain/BSQueuedResourceCollection.h:216
namespace ns_UISaveLoadManager_lambda_e421da7c_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool UISaveLoadManager_lambda_e421da7c_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_UISaveLoadManager_lambda_e421da7c_operator_call

// @f4 0x1412bd810  bsmain/BSQueuedResourceCollection.h:251
namespace ns_UISaveLoadManager_lambda_2899106d_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool UISaveLoadManager_lambda_2899106d_operator_call(void* context, Entry** aHandle)
{
    EntryManager* manager = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
    Entry* entry = *aHandle;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace ns_UISaveLoadManager_lambda_2899106d_operator_call

// @f4 0x1412bd860  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool UISaveLoadManager_lambda_2899106d_helper_func_cdecl(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}

// @f4 0x1412bd8e0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_UISaveLoadManager_lambda_3c50c1a0_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool UISaveLoadManager_lambda_3c50c1a0_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_UISaveLoadManager_lambda_3c50c1a0_operator_call

// @f4 0x1412bd900  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* owner, void* entry);

bool UISaveLoadManager_lambda_3c50c1a0_helper_func_cdecl(void* entry)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, entry);
    return true;
}

// @f4 0x1412bd940  bscore/BSTScatterTable.h:1505
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager MemoryManager_Instance_cbuffer;
// Its init state (2 when ready).  src: reasoned
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager::MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    kStop,
    kContinue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return kContinue;
    }
};
}


// A hash table: ids to strings.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (capacity at +4,
// entries at +0x20; an empty entry has no next)
class StringTable {
public:
    struct Entry {
        uint64_t key;
        BSFixedString value;
        Entry* next;
    };

    // BSTScatterTableBase<...>::ForEachImpl<_lambda_1f2d4251e3d5752285bb7ed3bee06bcd_>  // src: modding community (Buffout 4 PDB)
    template <class F>
    void BSTScatterTableBase_ForEachImpl_lambda_1f2d4251(F& functor);

    uint32_t pad00;
    uint32_t capacity;
    uint8_t pad08[0x18];
    Entry* entries;
};

// _lambda_1f2d4251e3d5752285bb7ed3bee06bcd_: the work done on each entry (its type has no name in C++).
struct Work1f2d4251 {
    // _lambda_1f2d4251e3d5752285bb7ed3bee06bcd_::operator()  // src: modding community (Buffout 4 PDB)
    BSContainer::ForEachResult UISaveLoadManager_lambda_1f2d4251_operator_call(uint64_t key, BSFixedString& value);

    BSContainer::ForEachResult operator()(uint64_t& key, BSFixedString& value) { return UISaveLoadManager_lambda_1f2d4251_operator_call(key, value); }
};

// Calls the functor on each used entry until it says to stop.
template <>
void StringTable::BSTScatterTableBase_ForEachImpl_lambda_1f2d4251<Work1f2d4251>(Work1f2d4251& functor)
{
    Entry* entry = 0;
    Entry* last = 0;
    if (entries) {
        last = entries + capacity;
        entry = entries;
        bool found = false;
        while (!found && entry < last) {
            if (entry->next) {
                found = true;
            } else {
                ++entry;
            }
        }
    }
    Entry* stop = entries ? entries + capacity : 0;
    BSContainer::ForEachResult result = BSContainer::kContinue;
    while (entry != stop && result == BSContainer::kContinue) {
        result = functor(entry->key, entry->value);
        do {
            ++entry;
        } while (entry < last && !entry->next);
    }
}

// @f4 0x142ad1360  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_UISaveLoadManager {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_UISaveLoadManager();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_UISaveLoadManager() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_UISaveLoadManager);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_UISaveLoadManager

// @f4 0x142ad1390  bsmain/bspointerhandlemanager.h:614
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_UISaveLoadManager()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142ad13a0  bsresource/BSResourceEntryDB.h:534
extern float Scaleform_Render_Matrix3x4_float_Identity[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            Scaleform_Render_Matrix3x4_float_Identity[row][col] = 0.0f;
    Scaleform_Render_Matrix3x4_float_Identity[0][0] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity[1][1] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity[2][2] = 1.0f;
}

// @f4 0x142ad13f0  bsresource/bsresourcestreamer.h:162
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_UISaveLoadManager();

void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_UISaveLoadManager()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_UISaveLoadManager);
}

// @f4 0x142ad1400  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_UISaveLoadManager {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_UISaveLoadManager();

void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_UISaveLoadManager()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_UISaveLoadManager);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_UISaveLoadManager

// @f4 0x142ad1410  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_UISaveLoadManager[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_UISaveLoadManager()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_UISaveLoadManager, 0);
}

// @f4 0x142bf6870
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_UISaveLoadManager {
// The handle table: 0x200000 entries ending at 0x1458cd038.
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[0x200000];

// At exit: release every entry of the handle table, last to first.
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_UISaveLoadManager()
{
    int32_t i = 0x200000 - 1;
    HandleEntry* entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject + 0x200000;
    for (; i >= 0; --i)
    {
        --entry;
        HandleRefObject* object = entry->object;
        if (object != NULL && (_InterlockedDecrement(&object->refCount) & 0x3ff) == 0)
        {
            object->DeleteThis();
        }
    }
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_UISaveLoadManager

// @f4 0x142bf68d0
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_UISaveLoadManager()
{
}

// @f4 0x142bf68e0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_UISaveLoadManager {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_UISaveLoadManager()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_UISaveLoadManager
