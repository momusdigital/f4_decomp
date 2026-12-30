// Functions of game/interface/menus/MainMenu_ModManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include <stddef.h>
#include <stdint.h>
#include <functional>
#include "BSTArray.h"
#include <new>
#include "Setting.h"
#include <string.h>
#include "BSScrapArray.h"
#include "shared/DynamicMemoryManagementPol.h"
#include "shared/BSTArrayIterator.h"
#include "types/ScrapHeap.h"
#include "enums/BSContainer.h"

// @f4 0x140b65b70  game/interface/menus/MainMenu_ModManager.cpp:1337
namespace ns_ModManager_PopulateModData {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* buffer, uint32_t* initFence);


class DynamicMemoryManagementPol
{
public:
    static void Deallocate(void* block) { MemoryManager::Instance().Deallocate(block, false); }
};

// A heap string with a 16-bit length and capacity.
template <class T, int N = -1, class Policy = DynamicMemoryManagementPol>
class BSStringT : public Policy
{
public:
    ~BSStringT()
    {
        if (pString) {
            Policy::Deallocate(pString);
            pString = 0;
        }
    }
    const T* c_str() const { return pString ? pString : ""; }

    T* pString;
    uint16_t length;
    uint16_t capacity;
};

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTArrayBase_dtor(BSTArrayBase* base);

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    BSTArray()
    {
        BSTArrayHeapAllocator_ctor(this);
        BSTArrayBase_ctor(this);
    }
    ~BSTArray()
    {
        T* items = static_cast<T*>(data);
        if (items) {
            uint32_t count = size;
            for (uint32_t i = 0; i < count; ++i)
                items[i].~T();
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
        BSTArrayHeapAllocator_dtor(this);
    }
    T* begin()
    {
        T* items = static_cast<T*>(data);
        return size == 0 ? 0 : items;
    }
    T* end()
    {
        T* items = static_cast<T*>(data);
        return size == 0 ? 0 : items + size;
    }
};

namespace Scaleform
{
namespace GFx
{
class Movie;
class Value;

class ObjectInterface
{
public:
    virtual ~ObjectInterface();

    Movie* pMovieRoot;
};

bool Scaleform_GFx_Value_ObjectInterface_GetMember(ObjectInterface* self, void* data, const char* name, Value* value, bool isDisplayObject);
void Scaleform_GFx_Value_ObjectInterface_ObjectRelease(ObjectInterface* self, Value* value, void* data);
bool Scaleform_GFx_Value_ObjectInterface_PushBack(ObjectInterface* self, void* data, const Value& value);
bool Scaleform_GFx_Value_ObjectInterface_SetMember(ObjectInterface* self, void* data, const char* name, const Value& value, bool isDisplayObject);
void Scaleform_GFx_Movie_CreateArray(Movie* movie, Value* value);
void Scaleform_GFx_Movie_CreateObject(Movie* movie, Value* value, const char* className, const Value* args, uint32_t argCount);

class Value
{
public:
    enum ValueType
    {
        VT_Undefined = 0,
        VT_Null = 1,
        VT_Boolean = 2,
        VT_Int = 3,
        VT_UInt = 4,
        VT_Number = 5,
        VT_String = 6,
        VT_DisplayObject = 10,
        VTC_ManagedBit = 0x40,
        VTC_ConvertBit = 0x80,
        VTC_TypeMask = VTC_ConvertBit | 0x0f
    };

    union ValueUnion
    {
        double NValue;
        bool BValue;
        uint32_t UValue;
        const char* pString;
        void* pData;
    };

    Value() : pObjectInterface(0), Type(VT_Undefined) {}
    Value(bool value) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = value; }
    Value(uint32_t value) : pObjectInterface(0), Type(VT_UInt) { mValue.UValue = value; }
    Value(const char* value) : pObjectInterface(0), Type(VT_String) { mValue.pString = value; }
    ~Value()
    {
        if (IsManagedValue())
            ReleaseManagedValue();
        Type = VT_Undefined;
    }

    bool IsManagedValue() const { return ((static_cast<uint32_t>(Type) >> 6) & 1) != 0; }
    bool IsDisplayObject() const { return (Type & VTC_TypeMask) == VT_DisplayObject; }
    bool GetBool() const { return mValue.BValue; }
    Movie* GetMovie() const { return pObjectInterface->pMovieRoot; }
    void ReleaseManagedValue()
    {
        Scaleform_GFx_Value_ObjectInterface_ObjectRelease(pObjectInterface, this, mValue.pData);
        pObjectInterface = 0;
    }
    bool GetMember(const char* name, Value* value) const
    {
        return Scaleform_GFx_Value_ObjectInterface_GetMember(pObjectInterface, mValue.pData, name, value, IsDisplayObject());
    }
    bool SetMember(const char* name, const Value& value)
    {
        return Scaleform_GFx_Value_ObjectInterface_SetMember(pObjectInterface, mValue.pData, name, value, IsDisplayObject());
    }
    bool PushBack(const Value& value) { return Scaleform_GFx_Value_ObjectInterface_PushBack(pObjectInterface, mValue.pData, value); }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    uint64_t DataAux;
};
}
}

namespace UIUtils
{
void UIUtils_CreateManagedString(Scaleform::GFx::Movie& movie, Scaleform::GFx::Value* value, const char* text);
}
using UIUtils::UIUtils_CreateManagedString;

namespace BSPlatform
{
enum BNetResult
{
    kBNetResult_OK = 0
};

class BSBethesdaPlatform;
}

typedef BSTArray<BSStringT<char>, BSTArrayHeapAllocator> StringArray;
typedef std::function<void(BSPlatform::BNetResult, unsigned __int64, const StringArray&)> StringListCallback;

BSPlatform::BNetResult BSPlatform_BSBethesdaPlatform_GetCategoriesList(BSPlatform::BSBethesdaPlatform* platform, StringArray& categories, bool cached);
unsigned __int64 BSPlatform_BSBethesdaPlatform_GetBlacklistAsync(BSPlatform::BSBethesdaPlatform* platform, StringListCallback callback);
extern BSPlatform::BSBethesdaPlatform* BSTSingletonSDMBase_pinstanceS_BSPlatform;

void ModManager_ShowSpinnerText(const char* text);
void ModManager_StartCategoryRefresh(uint32_t category);
void ModManager_RefreshDownloadedModsInfo();
void ModManager_GetBlacklistCallbackFn(BSPlatform::BNetResult result, unsigned __int64 requestId, const StringArray& blacklist);

// The mod menu's state flags, its ready state, its root object and the array of category entries.
extern uint32_t ModManager_QueuedActions;
extern uint32_t ModManager_ModDataInitState;
extern Scaleform::GFx::Value ModManager_ManagerObj;
extern Scaleform::GFx::Value ModManager_ModsCategoryArray;

namespace ModManager
{
// A request to the platform that is still waiting for its answer.
struct AsyncModRequest
{
    AsyncModRequest(unsigned __int64 requestId, uint32_t type, uint32_t category)
        : requestId(requestId), type(type), category(category), userData(0)
    {
    }
    virtual ~AsyncModRequest();

    static void* operator new(size_t size) { return MemoryManager::Instance().Allocate(size, 0, false); }

    unsigned __int64 requestId;
    uint32_t type;
    uint32_t category;
    void* userData;
};

void AddAsyncRequest_NoCreate(AsyncModRequest* request);
void PopulateModData();
}

// src: PC_PDB_2019 0x140b65b70
void ModManager::PopulateModData()
{
    using Scaleform::GFx::Value;

    ModManager_QueuedActions &= ~2;
    Value newObject;
    Value newArray;
    Value newString;
    Value minimalMode;
    ModManager_ManagerObj.GetMember("dataArray", &ModManager_ModsCategoryArray);
    ModManager_ManagerObj.GetMember("minimalMode", &minimalMode);
    if (minimalMode.GetBool())
        ModManager_ShowSpinnerText("$Loading mods...");
    else
        ModManager_ShowSpinnerText("$LoadingModsIntro");

    for (uint32_t i = 0; i < 19; ++i) {
        Scaleform_GFx_Movie_CreateObject(ModManager_ManagerObj.GetMovie(), &newObject, 0, 0, 0);
        newObject.SetMember("loaded", Value(false));
        switch (i) {
        case 1:
            newObject.SetMember("loaded", Value(true));
            break;
        case 2:
            newObject.SetMember("text", Value("$Need Updates"));
            break;
        case 3:
            newObject.SetMember("text", Value("$My Library"));
            newObject.SetMember("modLimitExist", Value(false));
            break;
        case 4:
            newObject.SetMember("text", Value("$My Favorites"));
            break;
        case 5:
            newObject.SetMember("text", Value("$My Creations"));
            break;
        case 0:
            newObject.SetMember("text", Value("$Featured"));
            break;
        case 6:
            newObject.SetMember("text", Value("$MostPopularToday"));
            newObject.SetMember("subFilterIndex", Value(6u));
            newObject.SetMember("prevSubFilter", Value(9u));
            break;
        case 7:
            newObject.SetMember("text", Value("$MostPopularThisWeek"));
            newObject.SetMember("subFilterIndex", Value(7u));
            break;
        case 8:
            newObject.SetMember("text", Value("$MostPopularThisMonth"));
            newObject.SetMember("subFilterIndex", Value(8u));
            break;
        case 9:
            newObject.SetMember("text", Value("$MostPopularAllTime"));
            newObject.SetMember("subFilterIndex", Value(9u));
            newObject.SetMember("nextSubFilter", Value(6u));
            break;
        case 10:
            newObject.SetMember("text", Value("$HighestRatedToday"));
            newObject.SetMember("subFilterIndex", Value(10u));
            newObject.SetMember("prevSubFilter", Value(13u));
            break;
        case 11:
            newObject.SetMember("text", Value("$HighestRatedThisWeek"));
            newObject.SetMember("subFilterIndex", Value(11u));
            break;
        case 12:
            newObject.SetMember("text", Value("$HighestRatedThisMonth"));
            newObject.SetMember("subFilterIndex", Value(12u));
            break;
        case 13:
            newObject.SetMember("text", Value("$HighestRatedAllTime"));
            newObject.SetMember("subFilterIndex", Value(13u));
            newObject.SetMember("nextSubFilter", Value(10u));
            break;
        case 14:
            newObject.SetMember("text", Value("$MostFavoritedToday"));
            newObject.SetMember("subFilterIndex", Value(14u));
            newObject.SetMember("prevSubFilter", Value(17u));
            break;
        case 15:
            newObject.SetMember("text", Value("$MostFavoritedThisWeek"));
            newObject.SetMember("subFilterIndex", Value(15u));
            break;
        case 16:
            newObject.SetMember("text", Value("$MostFavoritedThisMonth"));
            newObject.SetMember("subFilterIndex", Value(16u));
            break;
        case 17:
            newObject.SetMember("text", Value("$MostFavoritedAllTime"));
            newObject.SetMember("subFilterIndex", Value(17u));
            newObject.SetMember("nextSubFilter", Value(14u));
            break;
        case 18:
            newObject.SetMember("text", Value("$Latest"));
            break;
        }
        switch (i) {
        case 9:
        case 13:
        case 17:
            newObject.SetMember("filterString", Value("$TimeFilterAll"));
            newObject.SetMember("isSelectedFilter", Value(false));
            break;
        case 8:
        case 12:
        case 16:
            newObject.SetMember("filterString", Value("$TimeFilterMonth"));
            newObject.SetMember("isSelectedFilter", Value(false));
            break;
        case 7:
        case 11:
        case 15:
            newObject.SetMember("filterString", Value("$TimeFilterWeek"));
            newObject.SetMember("isSelectedFilter", Value(false));
            break;
        case 6:
        case 10:
        case 14:
            newObject.SetMember("filterString", Value("$TimeFilterToday"));
            newObject.SetMember("isSelectedFilter", Value(true));
            break;
        }
        Scaleform_GFx_Movie_CreateArray(ModManager_ManagerObj.GetMovie(), &newArray);
        newObject.SetMember("entries", newArray);
        ModManager_ModsCategoryArray.PushBack(newObject);
    }

    StringArray modCategories;
    if (BSPlatform_BSBethesdaPlatform_GetCategoriesList(BSTSingletonSDMBase_pinstanceS_BSPlatform, modCategories, true) == BSPlatform::kBNetResult_OK) {
        for (BSStringT<char>& category : modCategories) {
            Scaleform_GFx_Movie_CreateObject(ModManager_ManagerObj.GetMovie(), &newObject, 0, 0, 0);
            UIUtils_CreateManagedString(*ModManager_ManagerObj.GetMovie(), &newString, category.c_str());
            newObject.SetMember("text", newString);
            Scaleform_GFx_Movie_CreateArray(ModManager_ManagerObj.GetMovie(), &newArray);
            newObject.SetMember("entries", newArray);
            newObject.SetMember("loaded", Value(false));
            ModManager_ModsCategoryArray.PushBack(newObject);
        }
    }

    unsigned __int64 requestId = BSPlatform_BSBethesdaPlatform_GetBlacklistAsync(BSTSingletonSDMBase_pinstanceS_BSPlatform, StringListCallback(&ModManager_GetBlacklistCallbackFn));
    if (requestId != static_cast<unsigned __int64>(-1))
        AddAsyncRequest_NoCreate(new AsyncModRequest(requestId, 0x17, 0x145));
    ModManager_RefreshDownloadedModsInfo();
    for (uint32_t i = 0; !minimalMode.GetBool() && i < 19; ++i)
        ModManager_StartCategoryRefresh(i);
    ModManager_ModDataInitState = 1;
}
}   // namespace ns_ModManager_PopulateModData

// @f4 0x140b6a3e0  game/interface/menus/MainMenu_ModManager.cpp:3604
#pragma push_macro("SF_INLINE")
namespace ns_ModManager_UninstallMod_NoUpdate {

// Scaleform's own inline marker (Kernel/SF_Types.h: __forceinline under MSVC).  src: modding community (Scaleform SDK)
#define SF_INLINE __forceinline

namespace Scaleform {
namespace GFx {

// A value passed between the game and its Scaleform movies (0x20 bytes).  src: PC_PDB_2019 (layout)
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VT_Boolean = 2,
        VT_UInt = 4,
        VT_String = 6,
        VT_Object = 8,
        VT_Array = 9,
        VT_DisplayObject = 10,
        VT_Closure = 11,
        VTC_ManagedBit = 0x40,
        VTC_ConvertBit = 0x80,
        VTC_TypeMask = VTC_ConvertBit | 0x0F,
    };

    union ValueUnion {
        double NValue;
        bool BValue;
        unsigned int UIValue;
        const char* pString;
        const char** pStringManaged;
        void* pData;
    };

    // The movie side of a managed value.  src: PC_PDB_2019 (class name)
    class ObjectInterface {
    public:
        // src: PC_PDB_2019 (bound names)
        bool GetMember(void* data, const char* name, Value* value, bool isDisplayObject) const;
        bool SetMember(void* data, const char* name, const Value& value, bool isDisplayObject);
        bool GetElement(void* data, unsigned int index, Value* value) const;
        unsigned int GetArraySize(void* data) const;
        bool RemoveElements(void* data, unsigned int index, int count);
        bool Invoke(void* data, Value* result, const char* name, const Value* args, uint64_t argCount, bool isDisplayObject);
        // src: PC_PDB_2019 (bound name)
        void ObjectAddRef(Value* value, void* data);
        // Scaleform::GFx::Value::ObjectInterface::ObjectRelease  // src: PC_PDB_2019 0x1420b9c80
        void ObjectRelease(Value* value, void* data);
    };

    Value() : pObjectInterface(0), Type(VT_Undefined) {}
    Value(bool v) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = v; }
    Value(unsigned int v) : pObjectInterface(0), Type(VT_UInt) { mValue.UIValue = v; }
    Value(const char* v) : pObjectInterface(0), Type(VT_String) { mValue.pString = v; }
    Value(const Value& src) : pObjectInterface(0), Type(src.Type), mValue(src.mValue), DataAux(src.DataAux)
    {
        if (src.IsManagedValue()) {
            AcquireManagedValue(src);
        }
    }
    Value& operator=(const Value& src)
    {
        if (this != &src) {
            if (IsManagedValue()) {
                ReleaseManagedValue();
            }
            Type = src.Type;
            mValue = src.mValue;
            DataAux = src.DataAux;
            if (src.IsManagedValue()) {
                AcquireManagedValue(src);
            }
        }
        return *this;
    }
    void AcquireManagedValue(const Value& src)
    {
        pObjectInterface = src.pObjectInterface;
        pObjectInterface->ObjectAddRef(this, mValue.pData);
    }
    ~Value()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Undefined;
    }

    ValueType GetType() const { return ValueType(Type & VTC_TypeMask); }
    bool IsBool() const { return GetType() == VT_Boolean; }
    bool IsString() const { return GetType() == VT_String; }
    bool IsArray() const { return GetType() == VT_Array; }
    bool IsDisplayObject() const { return GetType() == VT_DisplayObject; }
    bool IsObject() const
    {
        return GetType() == VT_Object || GetType() == VT_Array || GetType() == VT_DisplayObject ||
               GetType() == VT_Closure;
    }
    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }

    bool GetBool() const { return mValue.BValue; }
    SF_INLINE const char* GetString() const { return IsManagedValue() ? *mValue.pStringManaged : mValue.pString; }

    bool GetMember(const char* name, Value* value) const
    {
        return pObjectInterface->GetMember(mValue.pData, name, value, IsDisplayObject());
    }
    bool SetMember(const char* name, const Value& value)
    {
        return pObjectInterface->SetMember(mValue.pData, name, value, IsDisplayObject());
    }

    bool GetElement(unsigned int index, Value* value) const
    {
        return pObjectInterface->GetElement(mValue.pData, index, value);
    }
    unsigned int GetArraySize() const { return pObjectInterface->GetArraySize(mValue.pData); }
    bool RemoveElements(unsigned int index, int count = -1)
    {
        return pObjectInterface->RemoveElements(mValue.pData, index, count);
    }
    bool RemoveElement(unsigned int index) { return RemoveElements(index, 1); }
    bool Invoke(const char* name, Value* result, const Value* args, uint64_t argCount)
    {
        return pObjectInterface->Invoke(mValue.pData, result, name, args, argCount, IsDisplayObject());
    }

    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, mValue.pData);
        pObjectInterface = 0;
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    uint64_t DataAux;
};

}  // namespace GFx
}  // namespace Scaleform

// The engine's ref-counted string handle.  src: PC_PDB_2019 (class name)
class BSFixedString {
public:
    // src: PC_PDB_2019 (bound names)
    BSFixedString();
    ~BSFixedString();
    const char* QString() const;
    void* data;
};

// A file opened from the system.  src: PC_PDB_2019 (class name); layout src: reasoned (the size of the local, which
// ends at the saved registers)
class BSSystemFileStorage {
public:
    // src: PC_PDB_2019 (bound names)
    BSSystemFileStorage(const char* path, unsigned int accessMode, unsigned int openMode);
    virtual ~BSSystemFileStorage();
    bool IsGood() const;
    uint8_t pad08[0x38];
};

// A BSTArray block taken from a scrap heap.  src: PC_PDB_2019 (class name and layout)
class BSScrapArrayAllocator {
public:
    BSScrapArrayAllocator() : heap(0), data(0), capacity(0) {}
    // BSScrapArrayAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void Deallocate();
    ScrapHeap* heap;
    void* data;
    uint32_t capacity;
};

// BSTArrayBase::BSTArrayBase and BSTArrayBase::~BSTArrayBase, called by placeholder as BSTArray.h says.
// src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(BSTArrayBase& array);
void BSTArrayBase_dtor(BSTArrayBase* array);

template <class T>
class BSTArrayIterator {
public:
    BSTArrayIterator(T* item) : current(item) {}
    BSTArrayIterator(const BSTArrayIterator& other) : current(other.current) {}
    ~BSTArrayIterator() {}
    T& operator*() const { return *current; }
    T* operator->() const { return current; }
    BSTArrayIterator& operator++()
    {
        ++current;
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return current != other.current; }
    T* current;
};

// A BSTArray on a scrap heap.  src: PC_PDB_2019 (class name)
template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    typedef BSTArrayIterator<T> iterator;
    BSScrapArray() { BSTArrayBase_ctor(*this); }
    ~BSScrapArray()
    {
        if (data) {
            T* item = static_cast<T*>(data);
            uint32_t count = size;
            for (uint32_t i = 0; i < count; ++i) {
                item[i].~T();
            }
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }
    iterator begin()
    {
        T* item = static_cast<T*>(data);
        if (!size) {
            item = 0;
        }
        return iterator(item);
    }
    iterator end()
    {
        T* item;
        if (!size) {
            item = 0;
        } else {
            item = static_cast<T*>(data) + size;
        }
        return iterator(item);
    }
};

// A plugin file.  src: PC_PDB_2019 (class name)
class TESFile {
public:
    // src: PC_PDB_2019 (bound name)
    void SetChecked(bool checked);
};
// The game's loaded data.  src: PC_PDB_2019 (class name)
class TESDataHandler {
public:
    // src: PC_PDB_2019 (bound name)
    TESFile* GetListFile(const char* name);
};
// The data handler.  src: PC_PDB_2019 (TESDataHandler* pinstanceS)
extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_TESDataHandler;

// The mod manager's plugin helpers.  src: PC_PDB_2019 (namespace name)
namespace ModManagerPluginUtility {
    // src: PC_PDB_2019 (bound names)
    void GetManifestFilepath(Scaleform::GFx::Value& entry, BSFixedString& path);
    void GetPluginFilesFromManifest(const BSSystemFileStorage& manifest, BSScrapArray<BSFixedString>& plugins);
}

// The mod manager menu's functions.  src: PC_PDB_2019 (namespace name)
namespace ModManager {
    // src: PC_PDB_2019 (bound name)
    void UninstallMod_NoUpdate(Scaleform::GFx::Value& arModEntry);
}

// Unchecks the plugins the mod's manifest lists and marks the mod for uninstall, without refreshing the menu.
// src: PC_PDB_2019 0x140b6a3e0
void ModManager::UninstallMod_NoUpdate(Scaleform::GFx::Value& arModEntry)
{
    BSFixedString strmanifestName;
    ModManagerPluginUtility::GetManifestFilepath(arModEntry, strmanifestName);
    BSSystemFileStorage manifestFile(strmanifestName.QString(), 0, 0);
    if (manifestFile.IsGood()) {
        BSScrapArray<BSFixedString> pluginFiles;
        ModManagerPluginUtility::GetPluginFilesFromManifest(manifestFile, pluginFiles);
        for (BSScrapArray<BSFixedString>::iterator it = pluginFiles.begin(); it != pluginFiles.end(); ++it) {
            TESFile* file = BSTSingletonSDMBase_pinstanceS_TESDataHandler->GetListFile(it->QString());
            if (file) {
                file->SetChecked(false);
            }
        }
        Scaleform::GFx::Value undefVal;
        arModEntry.SetMember("installQueued", undefVal);
        arModEntry.SetMember("uninstallQueued", Scaleform::GFx::Value(true));
    }
}
}   // namespace ns_ModManager_UninstallMod_NoUpdate
#pragma pop_macro("SF_INLINE")

// @f4 0x140b6b870  game/interface/menus/MainMenu_ModManager.cpp:4060
namespace ns_ModManager_SetLoadedPlugins {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// src: f4decomp_symbols.json (BSTArrayHeapAllocator::BSTArrayHeapAllocator, BSTArrayHeapAllocator::~BSTArrayHeapAllocator,
// BSTArrayBase::BSTArrayBase, BSTArrayBase::~BSTArrayBase)
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator) throw();
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator) throw();
void BSTArrayBase_ctor(BSTArrayBase* base) throw();
void BSTArrayBase_dtor(BSTArrayBase* base) throw();

// A BSTArray on the heap allocator.  src: f4decomp_symbols.json (PluginsFile::WriteOut)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArray()
    {
        BSTArrayHeapAllocator_ctor(this);
        BSTArrayBase_ctor(this);
    }
    ~BSTArray()
    {
        if (this->data) {
            this->Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
        BSTArrayHeapAllocator_dtor(this);
    }
};

namespace Scaleform {
namespace GFx {

// A user-interface value: an interface, a type whose bit 6 marks managed data, and the data.
// src: f4decomp_symbols.json (Scaleform::GFx::Value::ObjectInterface)
class Value {
public:
    class ObjectInterface {
    public:
        void ObjectRelease(Value* val, void* pobj);
        unsigned GetArraySize(void* pdata) const;
        bool GetElement(void* pdata, unsigned idx, Value* pval) const;
        bool GetMember(void* pdata, const char* name, Value* pval, bool isdobj) const;
    };

    enum ValueType {
        VT_Array = 9,
        VT_DisplayObject = 10,
        VTC_TypeMask = 0x8f
    };

    Value() : pObjectInterface(nullptr), Type(0) {}
    ~Value()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = 0;
    }

    ValueType GetType() const { return ValueType(Type & VTC_TypeMask); }
    bool IsArray() const { return GetType() == VT_Array; }
    bool IsDisplayObject() const { return GetType() == VT_DisplayObject; }
    bool IsManagedValue() const { return ((Type >> 6) & 1) != 0; }
    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, pData);
        pObjectInterface = nullptr;
    }

    const char* GetString() const { return IsManagedValue() ? *pStringManaged : pString; }
    unsigned GetArraySize() const { return IsArray() ? pObjectInterface->GetArraySize(pData) : 0; }
    bool GetElement(unsigned idx, Value* pval) const { return pObjectInterface->GetElement(pData, idx, pval); }
    bool GetMember(const char* name, Value* pval) const { return pObjectInterface->GetMember(pData, name, pval, IsDisplayObject()); }

    ObjectInterface* pObjectInterface;
    uint32_t Type;
    union {
        void* pData;
        const char* pString;
        const char** pStringManaged;
    };
    uint64_t DataAux;
};

}
}

class TESFile;

// src: f4decomp_symbols.json (TESDataHandler::GetListFile, TESDataHandler::SortAndLoadPluginsFromPluginsFile)
class TESDataHandler {
public:
    TESFile* GetListFile(const char* apName);
    bool SortAndLoadPluginsFromPluginsFile(bool abMergePlugins);
};

// The data handler singleton.
extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_TESDataHandler;

// src: f4decomp_symbols.json (PluginsFile members)
namespace PluginsFile {
enum BackupRestoreType {
    BRT_DEFAULT
};

bool WriteOut(const BSTArray<TESFile*, BSTArrayHeapAllocator>& arPlugins);
bool SupportsBackup();
bool Backup(BackupRestoreType aeType);
}

// The menu's list of plugins, each an object with a filename.
extern Scaleform::GFx::Value ModManager_LibraryPluginArray;
// Set once the plugins were written out and loaded again.
extern bool ModManager_ChangedPluginOrder;

namespace ModManager {
void PopulateLibraryPluginList();
void SetLoadedPlugins(bool abRefreshData);
}

// Writes the plugins the menu lists to the plugins file and loads them again.  src: PC_PDB_2019 0x140b6b870
void ModManager::SetLoadedPlugins(bool abRefreshData)
{
    if (abRefreshData) {
        PopulateLibraryPluginList();
    }
    Scaleform::GFx::Value pluginDataEntry;
    Scaleform::GFx::Value pluginNameVal;
    BSTArray<TESFile*, BSTArrayHeapAllocator> modfileA;
    uint32_t count = ModManager_LibraryPluginArray.GetArraySize();
    for (uint32_t i = 0; i < count; ++i) {
        ModManager_LibraryPluginArray.GetElement(i, &pluginDataEntry);
        pluginDataEntry.GetMember("filename", &pluginNameVal);
        TESFile* modfile = BSTSingletonSDMBase_pinstanceS_TESDataHandler->GetListFile(pluginNameVal.GetString());
        if (modfile) {
            Unknown_Functor functor;
            functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
            functor.allocator = &modfileA;
            uint32_t index = modfileA.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), modfileA.capacity, sizeof(TESFile*));
            functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
            if (index != 0xffffffff) {
                new (static_cast<TESFile**>(modfileA.data) + index) TESFile*(modfile);
            }
        }
    }
    PluginsFile::WriteOut(modfileA);
    if (PluginsFile::SupportsBackup()) {
        PluginsFile::Backup(PluginsFile::BRT_DEFAULT);
    }
    BSTSingletonSDMBase_pinstanceS_TESDataHandler->SortAndLoadPluginsFromPluginsFile(true);
    if (!abRefreshData) {
        PopulateLibraryPluginList();
    }
    ModManager_ChangedPluginOrder = true;
}
}   // namespace ns_ModManager_SetLoadedPlugins

// @f4 0x140b6c020  game/interface/menus/MainMenu_ModManager.cpp:2280
#pragma push_macro("SF_INLINE")
namespace ns_ModManager_CreateQuickAccount {
// The game's heap.  src: PC_PDB_2019 (class name)
class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
        }
        return MemoryManager_Instance_cbuffer;
    }

    // MemoryManager::Allocate  src: PC_PDB_2019 (bound name)
    void* Allocate(size_t size, uint32_t alignment, bool aligned);
    // MemoryManager::Deallocate  // src: PC_PDB_2019 0x141b0f2e0
    void Deallocate(void* block, bool aligned);

protected:
    // MemoryManager::UpdateInitState  // src: PC_PDB_2019 0x141b0f450
    static void UpdateInitState(char* instance, unsigned int* state);

    // The singleton and its init state (2 when ready).  src: reasoned
    static MemoryManager MemoryManager_Instance_cbuffer;
    static unsigned int MemoryManager_Instance_uiinitFence;
};

// Scaleform's own inline marker (Kernel/SF_Types.h: __forceinline under MSVC).  src: modding community (Scaleform SDK)
#define SF_INLINE __forceinline

namespace Scaleform {
namespace GFx {

// A value passed between the game and its Scaleform movies (0x20 bytes).  src: PC_PDB_2019 (layout)
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VT_Boolean = 2,
        VT_UInt = 4,
        VT_String = 6,
        VT_DisplayObject = 10,
        VTC_ManagedBit = 0x40,
        VTC_ConvertBit = 0x80,
        VTC_TypeMask = VTC_ConvertBit | 0x0F,
    };

    union ValueUnion {
        double NValue;
        bool BValue;
        unsigned int UIValue;
        const char* pString;
        const char** pStringManaged;
        void* pData;
    };

    // The movie side of a managed value.  src: PC_PDB_2019 (class name)
    class ObjectInterface {
    public:
        // src: PC_PDB_2019 (bound names)
        bool GetMember(void* data, const char* name, Value* value, bool isDisplayObject) const;
        bool SetMember(void* data, const char* name, const Value& value, bool isDisplayObject);
        bool GetElement(void* data, unsigned int index, Value* value) const;
        unsigned int GetArraySize(void* data) const;
        bool RemoveElements(void* data, unsigned int index, int count);
        bool Invoke(void* data, Value* result, const char* name, const Value* args, uint64_t argCount, bool isDisplayObject);
        // src: PC_PDB_2019 (bound name)
        void ObjectAddRef(Value* value, void* data);
        // Scaleform::GFx::Value::ObjectInterface::ObjectRelease  // src: PC_PDB_2019 0x1420b9c80
        void ObjectRelease(Value* value, void* data);
    };

    Value() : pObjectInterface(0), Type(VT_Undefined) {}
    Value(bool v) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = v; }
    Value(unsigned int v) : pObjectInterface(0), Type(VT_UInt) { mValue.UIValue = v; }
    Value(const char* v) : pObjectInterface(0), Type(VT_String) { mValue.pString = v; }
    Value(const Value& src) : pObjectInterface(0), Type(src.Type), mValue(src.mValue), DataAux(src.DataAux)
    {
        if (src.IsManagedValue()) {
            AcquireManagedValue(src);
        }
    }
    Value& operator=(const Value& src)
    {
        if (this != &src) {
            if (IsManagedValue()) {
                ReleaseManagedValue();
            }
            Type = src.Type;
            mValue = src.mValue;
            DataAux = src.DataAux;
            if (src.IsManagedValue()) {
                AcquireManagedValue(src);
            }
        }
        return *this;
    }
    void AcquireManagedValue(const Value& src)
    {
        pObjectInterface = src.pObjectInterface;
        pObjectInterface->ObjectAddRef(this, mValue.pData);
    }
    ~Value()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Undefined;
    }

    ValueType GetType() const { return ValueType(Type & VTC_TypeMask); }
    bool IsBool() const { return GetType() == VT_Boolean; }
    bool IsString() const { return GetType() == VT_String; }
    bool IsDisplayObject() const { return GetType() == VT_DisplayObject; }
    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }

    bool GetBool() const { return mValue.BValue; }
    SF_INLINE const char* GetString() const { return IsManagedValue() ? *mValue.pStringManaged : mValue.pString; }

    bool GetMember(const char* name, Value* value) const
    {
        return pObjectInterface->GetMember(mValue.pData, name, value, IsDisplayObject());
    }
    bool SetMember(const char* name, const Value& value)
    {
        return pObjectInterface->SetMember(mValue.pData, name, value, IsDisplayObject());
    }

    bool GetElement(unsigned int index, Value* value) const
    {
        return pObjectInterface->GetElement(mValue.pData, index, value);
    }
    unsigned int GetArraySize() const { return pObjectInterface->GetArraySize(mValue.pData); }
    bool RemoveElements(unsigned int index, int count = -1)
    {
        return pObjectInterface->RemoveElements(mValue.pData, index, count);
    }
    bool RemoveElement(unsigned int index) { return RemoveElements(index, 1); }
    bool Invoke(const char* name, Value* result, const Value* args, uint64_t argCount)
    {
        return pObjectInterface->Invoke(mValue.pData, result, name, args, argCount, IsDisplayObject());
    }

    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, mValue.pData);
        pObjectInterface = 0;
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    uint64_t DataAux;
};

}  // namespace GFx
}  // namespace Scaleform


// BSTArrayBase::~BSTArrayBase and BSTArrayHeapAllocator::~BSTArrayHeapAllocator  src: PC_PDB_2019 (bound names; not
// declared by BSTArray.h yet)
void BSTArrayBase_dtor(BSTArrayBase* array);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// The engine's dynamic array.  src: PC_PDB_2019 (class name)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    ~BSTArray()
    {
        if (data) {
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
        BSTArrayHeapAllocator_dtor(this);
    }

    T& operator[](uint32_t index) { return static_cast<T*>(data)[index]; }
};


// The engine's string.  src: PC_PDB_2019 (class name)
template <class C, int N, class Policy>
class BSStringT {
public:
    ~BSStringT()
    {
        C* string = data;
        if (string) {
            MemoryManager::GetSingleton().Deallocate(string, false);
            data = 0;
        }
    }

    // src: PC_PDB_2019 (bound name)
    bool Set(const C* string, size_t length);

    C* data;
    uint16_t size;
    uint16_t capacity;
};

namespace BSPlatform {
    // The result of a Bethesda.net request.  src: PC_PDB_2019 (enum name)
    enum BNetResult {};

    // What a new Bethesda.net account is made with.  src: PC_PDB_2019 (class name); layout src: reasoned (the
    // constructor and the inlined destructor)
    class BSBNetAccountInfo {
    public:
        // src: PC_PDB_2019 (bound names)
        BSBNetAccountInfo();
        void AcceptLegalDocument(int document);

        BSStringT<char, -1, DynamicMemoryManagementPol> email;      // +00
        BSStringT<char, -1, DynamicMemoryManagementPol> password;   // +10
        bool newsChecked;                                            // +20
        bool coppaChecked;                                           // +21
        BSTArray<int> acceptedDocuments;                             // +28
    };

    // The Bethesda.net platform.  src: PC_PDB_2019 (class name)
    class BSBethesdaPlatform {
    public:
        typedef std::function<void (BNetResult, uint64_t)> Callback;

        // src: PC_PDB_2019 (bound names)
        BNetResult Logout();
        uint64_t CreateQuickAccountAsync(const BSBNetAccountInfo& info, Callback callback);
    };
}

// The platform singleton.  src: reasoned
extern BSPlatform::BSBethesdaPlatform* BSTSingletonSDMBase_pinstanceS_BSPlatform;

// The mod manager menu's functions.  src: PC_PDB_2019 (namespace name)
namespace ModManager {
    // What a pending request was for.  src: PC_PDB_2019 (enum name)
    enum ASYNC_REQUEST_TYPE {
        kCreateQuickAccount = 14,
    };

    // A request waiting for Bethesda.net.  src: PC_PDB_2019 (struct name); layout src: reasoned
    struct AsyncModRequest {
        static void* operator new(size_t size) { return MemoryManager::GetSingleton().Allocate(size, 0, false); }
        static void operator delete(void* block) { MemoryManager::GetSingleton().Deallocate(block, false); }
        virtual ~AsyncModRequest();

        uint64_t handle;
        ASYNC_REQUEST_TYPE type;
        uint32_t timeout;
        const char* contentId;
    };

    // A request that keeps a movie value for its answer.  src: PC_PDB_2019 (class name); layout src: reasoned (the
    // value at +0x20)
    struct SavedGFxValueRequest : AsyncModRequest {
        // src: PC_PDB_2019 (bound name)
        SavedGFxValueRequest(ASYNC_REQUEST_TYPE type, uint64_t handle, Scaleform::GFx::Value value, const char* contentId);

        Scaleform::GFx::Value _Value;   // +20
    };

    // A legal document the user must accept.  src: reasoned (0x40 bytes, its id first)
    struct LegalDocument {
        int id;
        uint8_t pad04[0x3c];
    };
    // The legal documents shown on the EULA screen.  src: reasoned
    extern BSTArray<LegalDocument> ModManager_LegalDocsA;

    // src: PC_PDB_2019 (bound names)
    void ShowSpinnerText(const char* text);
    void StandardBnetCallbackFn(BSPlatform::BNetResult result, uint64_t handle);
    void AddAsyncRequest_NoCreate(AsyncModRequest* request);
    void ReturnToLoginAfterFailure(BSPlatform::BNetResult result, ASYNC_REQUEST_TYPE type);

    void CreateQuickAccount(Scaleform::GFx::Value& astrEmailAddress, bool aCoppaChecked, bool aNewsChecked);
}

// Logs out, then asks Bethesda.net for a quick account with the given email and the accepted legal documents; the
// email value is kept for the answer.  src: PC_PDB_2019 0x140b6c020
void ModManager::CreateQuickAccount(Scaleform::GFx::Value& astrEmailAddress, bool aCoppaChecked, bool aNewsChecked)
{
    BSTSingletonSDMBase_pinstanceS_BSPlatform->Logout();
    ShowSpinnerText("$Creating quick account...");
    BSPlatform::BSBNetAccountInfo quickAcctInfo;
    quickAcctInfo.email.Set(astrEmailAddress.GetString(), 0);
    quickAcctInfo.coppaChecked = aCoppaChecked;
    quickAcctInfo.newsChecked = aNewsChecked;
    for (uint32_t i = 0; i < ModManager_LegalDocsA.size; ++i) {
        quickAcctInfo.AcceptLegalDocument(ModManager_LegalDocsA[i].id);
    }
    uint64_t handle;
    SavedGFxValueRequest* request =
        (handle = BSTSingletonSDMBase_pinstanceS_BSPlatform->CreateQuickAccountAsync(quickAcctInfo, BSPlatform::BSBethesdaPlatform::Callback(StandardBnetCallbackFn)))
            != (uint64_t)-1
        ? new SavedGFxValueRequest(kCreateQuickAccount, handle, Scaleform::GFx::Value(static_cast<const char*>(0)), 0)
        : 0;
    if (handle != (uint64_t)-1) {
        AddAsyncRequest_NoCreate(request);
    }
    if (request) {
        request->_Value = astrEmailAddress;
    } else {
        ReturnToLoginAfterFailure(static_cast<BSPlatform::BNetResult>(0x142), kCreateQuickAccount);
    }
}
}   // namespace ns_ModManager_CreateQuickAccount
#pragma pop_macro("SF_INLINE")

// @f4 0x140b6c9f0  game/interface/menus/MainMenu_ModManager.cpp:1701
namespace ns_ModManager_UninstallBlacklistedMods {
namespace Scaleform {
namespace GFx {
class Value;

class ObjectInterface {
public:
  virtual ~ObjectInterface();
};

bool Scaleform_GFx_Value_ObjectInterface_GetMember(ObjectInterface *self, void *data, const char *name,
                   Value *value, bool isDisplayObject) throw();
void Scaleform_GFx_Value_ObjectInterface_ObjectRelease(ObjectInterface *self, Value *value, void *data) throw();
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
    VT_DisplayObject = 10,
    VTC_ManagedBit = 0x40,
    VTC_ConvertBit = 0x80,
    VTC_TypeMask = VTC_ConvertBit | 0x0f
  };

  union ValueUnion {
    double NValue;
    bool BValue;
    int IValue;
    uint32_t UValue;
    const char *pString;
    const char **pStringManaged;
    void *pData;
  };

  Value() : pObjectInterface(0), Type(VT_Undefined) {}
  ~Value() {
    if (IsManagedValue())
      ReleaseManagedValue();
    Type = VT_Undefined;
  }

  bool IsManagedValue() const {
    return ((static_cast<uint32_t>(Type) >> 6) & 1) != 0;
  }
  bool IsDisplayObject() const {
    return (Type & VTC_TypeMask) == VT_DisplayObject;
  }
  bool GetBool() const { return mValue.BValue; }
  const char *GetString() const {
    return IsManagedValue() ? *mValue.pStringManaged : mValue.pString;
  }
  unsigned GetType() const { return Type & VTC_TypeMask; }
  void ReleaseManagedValue() {
    Scaleform_GFx_Value_ObjectInterface_ObjectRelease(pObjectInterface, this, mValue.pData);
    pObjectInterface = 0;
  }
  bool GetMember(const char *name, Value *value) const {
    return Scaleform_GFx_Value_ObjectInterface_GetMember(pObjectInterface, mValue.pData, name, value,
                         IsDisplayObject());
  }
  ObjectInterface *pObjectInterface;
  ValueType Type;
  ValueUnion mValue;
  uint64_t DataAux;
};
} // namespace GFx
} // namespace Scaleform

using Scaleform::GFx::Value;
extern bool Scaleform_GFx_Value_ObjectInterface_Invoke(void *, void *, Value *, const char *, const Value *,
                          size_t, bool) throw();
extern unsigned Scaleform_GFx_Value_ObjectInterface_GetArraySize(void *, void *) throw();
extern bool Scaleform_GFx_Value_ObjectInterface_GetElement(void *, void *, unsigned, Value *) throw();
class BSFixedString {
public:
  BSFixedString() throw();
  BSFixedString(const BSFixedString &) throw();
  ~BSFixedString() throw();
  const char *QString() const throw();
  const char *data;
};
class BSSystemFileStorage {
public:
  BSSystemFileStorage(const char *, unsigned, unsigned) throw();
  virtual ~BSSystemFileStorage() throw();
  bool IsGood() const throw();
  char storageState[24];
  char TheFile[16];
  bool ReadSupported, WriteSupported, FileIsGood;
};
extern void BSTArrayBase_ctor(BSTArrayBase *) throw();
extern void BSTArrayBase_dtor(BSTArrayBase *) throw();
struct IteratorBase {
  ~IteratorBase() {}
};
template <class T> struct ArrayIterator : IteratorBase {
  T *current;
  ArrayIterator(T *p) : current(p) {}
  T &operator*() const { return *current; }
  T *operator->() const { return current; }
  void operator++() { ++current; }
  bool operator!=(const ArrayIterator &p) const { return current != p.current; }
};
template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
  BSScrapArray() {
    heap = 0;
    data = 0;
    capacity = 0;
    BSTArrayBase_ctor(this);
  }
  ~BSScrapArray() {
    if (data) {
      T *p = static_cast<T *>(data);
      if (size) {
        size_t n = size;
        do {
          p->~T();
          ++p;
        } while (--n);
      }
      Deallocate();
      size = 0;
    }
    BSTArrayBase_dtor(this);
  }
  typedef ArrayIterator<T> Iterator;
  Iterator begin() const {
    T *p = static_cast<T *>(data);
    if (!size)
      p = 0;
    return p;
  }
  Iterator end() const {
    T *p = 0;
    if (size)
      p = static_cast<T *>(data) + size;
    return p;
  }
};
extern const void *BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[], *BSTArrayBase_IAllocatorFunctor_vftable[];
template <class T> struct HeapArray : BSTArrayHeapAllocator, BSTArrayBase {
  typedef ArrayIterator<T> Iterator;
  Iterator begin() const {
    T *p = static_cast<T *>(data);
    if (!size)
      p = 0;
    return p;
  }
  Iterator end() const {
    T *p = size == 0 ? 0 : static_cast<T *>(data) + size;
    return p;
  }
  __forceinline void AddUnique(const T &item) throw() {
    const unsigned count = size;
    unsigned found = ~0u;
    for (unsigned i = 0; i < count && found == ~0u; ++i)
      if (static_cast<T *>(data)[i].data == item.data)
        found = i;
    if (found == ~0u) {
      struct Functor {
        const void **vtable;
        BSTArrayHeapAllocator *allocator;
      } f = {BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable, this};
      unsigned i = AddUninitialized(reinterpret_cast<IAllocatorFunctor &>(f),
                                    capacity, sizeof(T));
      f.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
      if (i != ~0u)
        new (static_cast<T *>(data) + i) T(item);
    }
  }
};
struct BlacklistEntry {
  const char *name;
  unsigned __int64 modId;
};
extern HeapArray<BlacklistEntry> ModManager_BlacklistedModsA;
extern HeapArray<BSFixedString> ModManager_BlacklistedPluginFiles;
extern Value ModManager_BlacklistedMods, ModManager_LibraryPluginArray, ModManager_ManagerObj;
extern void ModManager_UninstallMod_NoUpdate(Value &) throw();
extern void ModManagerPluginUtility_GetManifestFilepath(Value &, BSFixedString &) throw();
extern void ModManagerPluginUtility_GetPluginFilesFromManifest(const BSSystemFileStorage &,
                          BSScrapArray<BSFixedString> &) throw();
class TESFile;
class TESDataHandler {
public:
  TESFile *GetListFile(const char *) throw();
};
extern TESDataHandler *BSTSingletonSDMBase_pinstanceS_TESDataHandler;
extern bool ModManager_CanInstallPlugin(TESFile *) throw();
extern void ModManager_PopulateLibraryPluginList() throw();
extern void ModManager_SetLoadedPlugins(bool) throw();
namespace ModManager {
// src: PC_PDB_2019 0x140b6c9f0
void UninstallBlacklistedMods() {
  bool changed = false;
  for (BlacklistEntry &entry : ModManager_BlacklistedModsA) {
    Value modDataObj, installedVal;
    if (ModManager_BlacklistedMods.GetMember(entry.name ? entry.name : "", &modDataObj)) {
      if (modDataObj.GetMember("installed", &installedVal) &&
          installedVal.GetType() == 2 && installedVal.GetBool()) {
        ModManager_UninstallMod_NoUpdate(modDataObj);
        changed = true;
      }
      BSFixedString strmanifestName;
      ModManagerPluginUtility_GetManifestFilepath(modDataObj, strmanifestName);
      BSSystemFileStorage manifestFile(strmanifestName.QString(), 0, 0);
      if (manifestFile.IsGood()) {
        BSScrapArray<BSFixedString> pluginFiles;
        ModManagerPluginUtility_GetPluginFilesFromManifest(manifestFile, pluginFiles);
        for (const BSFixedString &file : pluginFiles)
          ModManager_BlacklistedPluginFiles.AddUnique(file);
      }
    }
    Value pluginDataEntry, dataModObj, pluginNameVal, isInstalledVal;
    unsigned count = ModManager_LibraryPluginArray.GetType() == 9
                         ? Scaleform_GFx_Value_ObjectInterface_GetArraySize(ModManager_LibraryPluginArray.pObjectInterface,
                                         ModManager_LibraryPluginArray.mValue.pData)
                         : 0;
    for (unsigned i = 0; i < count; ++i) {
      Scaleform_GFx_Value_ObjectInterface_GetElement(ModManager_LibraryPluginArray.pObjectInterface, ModManager_LibraryPluginArray.mValue.pData,
                    i, &pluginDataEntry);
      pluginDataEntry.GetMember("filename", &pluginNameVal);
      pluginDataEntry.GetMember("dataObj", &dataModObj);
      if (dataModObj.GetType() != 0 &&
          !ModManager_CanInstallPlugin(
              BSTSingletonSDMBase_pinstanceS_TESDataHandler->GetListFile(pluginNameVal.GetString())) &&
          dataModObj.GetMember("installed", &isInstalledVal) &&
          isInstalledVal.GetBool()) {
        ModManager_UninstallMod_NoUpdate(dataModObj);
        Scaleform_GFx_Value_ObjectInterface_Invoke(ModManager_ManagerObj.pObjectInterface,
                      ModManager_ManagerObj.mValue.pData, 0, "onDataObjectChange",
                      &dataModObj, 1, ModManager_ManagerObj.IsDisplayObject());
        changed = true;
      }
    }
  }
  if (changed) {
    ModManager_PopulateLibraryPluginList();
    ModManager_SetLoadedPlugins(true);
  }
}
} // namespace ModManager
}   // namespace ns_ModManager_UninstallBlacklistedMods

// @f4 0x140b6fb70  game/interface/menus/MainMenu_ModManager.cpp:1608
namespace ns_MainMenu_ModManager_lambda_9a1c741b_operator_call {
class BSFixedString {
public:
    BSFixedString(const char* name);
    ~BSFixedString();

    const char* data;
};

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

struct DLCNameFunctor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* self);
extern void BSTArrayBase_ctor(BSTArrayBase* self);
extern void BSTArrayBase_dtor(BSTArrayBase* self);
extern void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* self);

class TESFile {
public:
    bool GetChecked() const;
};

class TESDataHandler {
public:
    TESFile* GetListFile(const char* pname);
    unsigned __int64 GetModFileSize(const char* apPluginName);

    char pad00[0xfb0];
    struct FileNode {
        TESFile* item;
        FileNode* next;
    } fileList;
};

extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_TESDataHandler;
extern const char* pBaseESMName;

extern const char* BSstristr_BGSModelMaterialSwap(const char* apString1, const char* apString2);
extern bool BSGameDataSystemUtility_IsDLCMasterOrCCFile(const char* apFilename);
extern bool ModManager_IsPluginBlacklisted(const char* aPluginFileName);
extern bool ModManager_CanInstallPlugin(TESFile* apPluginFile);

namespace Scaleform
{
namespace GFx
{
class Movie;
class Value;

class ObjectInterface
{
public:
    virtual ~ObjectInterface();

    Movie* pMovieRoot;
};

void Scaleform_GFx_Value_ObjectInterface_ObjectRelease(ObjectInterface* self, Value* value, void* data);
bool Scaleform_GFx_Value_ObjectInterface_PushBack(ObjectInterface* self, void* data, const Value& value);
bool Scaleform_GFx_Value_ObjectInterface_SetMember(ObjectInterface* self, void* data, const char* name, const Value& value, bool isDisplayObject);
void Scaleform_GFx_Movie_CreateObject(Movie* movie, Value* value, const char* className, const Value* args, uint32_t argCount);

class Value
{
public:
    enum ValueType
    {
        VT_Undefined = 0,
        VT_Null = 1,
        VT_Boolean = 2,
        VT_Int = 3,
        VT_UInt = 4,
        VT_Number = 5,
        VT_String = 6,
        VT_DisplayObject = 10,
        VTC_ManagedBit = 0x40,
        VTC_ConvertBit = 0x80,
        VTC_TypeMask = VTC_ConvertBit | 0x0f
    };

    union ValueUnion
    {
        double NValue;
        bool BValue;
        int IValue;
        uint32_t UValue;
        const char* pString;
        void* pData;
    };

    Value() : pObjectInterface(0), Type(VT_Undefined) {}
    Value(bool value) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = value; }
    Value(uint32_t value) : pObjectInterface(0), Type(VT_UInt) { mValue.UValue = value; }
    Value(double value) : pObjectInterface(0), Type(VT_Number) { mValue.NValue = value; }
    ~Value()
    {
        if (IsManagedValue())
            ReleaseManagedValue();
        Type = VT_Undefined;
    }

    bool IsManagedValue() const { return ((static_cast<uint32_t>(Type) >> 6) & 1) != 0; }
    bool IsDisplayObject() const { return (Type & VTC_TypeMask) == VT_DisplayObject; }
    Movie* GetMovie() const { return pObjectInterface->pMovieRoot; }
    void ReleaseManagedValue()
    {
        Scaleform_GFx_Value_ObjectInterface_ObjectRelease(pObjectInterface, this, mValue.pData);
        pObjectInterface = 0;
    }
    bool SetMember(const char* name, const Value& value)
    {
        return Scaleform_GFx_Value_ObjectInterface_SetMember(pObjectInterface, mValue.pData, name, value, IsDisplayObject());
    }
    bool PushBack(const Value& value) { return Scaleform_GFx_Value_ObjectInterface_PushBack(pObjectInterface, mValue.pData, value); }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    uint64_t DataAux;
};
}
}

namespace UIUtils
{
void CreateManagedString(Scaleform::GFx::Movie& movie, Scaleform::GFx::Value* value, const char* text);
}
using UIUtils::CreateManagedString;
extern Scaleform::GFx::Value ModManager_LibraryPluginArray;

class DLCNameArray {
public:
    DLCNameArray() {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }
    ~DLCNameArray() {
        uint32_t n = base.size;
        BSFixedString* items = static_cast<BSFixedString*>(allocator.data);
        if (items) {
            if (n) {
                unsigned __int64 i = n;
                do { items->~BSFixedString(); ++items; } while (--i);
            }
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
        BSTArrayHeapAllocator_dtor(&allocator);
    }
    void Add(const char* name) {
        uint32_t capacity = allocator.capacity;
        DLCNameFunctor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), capacity, 8);
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff)
            new (&static_cast<BSFixedString*>(allocator.data)[index]) BSFixedString(name);
    }
    uint32_t Find(const BSFixedString& value) {
        uint32_t found = 0xffffffff;
        uint32_t n = base.size;
        uint32_t i = 0;
        if (n) {
            BSFixedString* items = static_cast<BSFixedString*>(allocator.data);
            for (; i < n && found == 0xffffffff; ++i, ++items)
                if (items->data == value.data)
                    found = i;
        }
        return found;
    }
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// src: PC_PDB_2019 0x140b6fb70
int MainMenu_ModManager_lambda_9a1c741b_operator_call(void* self, const char* apFilePath)
{
    using Scaleform::GFx::Value;

    const char* apFileName = strrchr(apFilePath, '/') + 1;
    const char* ext = strrchr(apFilePath, '.');
    Value newTitleObj;
    Value newTextObj;
    DLCNameArray unreleasedDLCNames;
    unreleasedDLCNames.Add("DLCNukaWorld.esm");
    unreleasedDLCNames.Add("DLCworkshop02.esm");
    unreleasedDLCNames.Add("DLCworkshop03.esm");
    bool isPlugin = ext && *ext &&
        (_stricmp(ext, ".ESM") == 0 || _stricmp(ext, ".ESP") == 0 || _stricmp(ext, ".ESL") == 0) &&
        !BSstristr_BGSModelMaterialSwap(apFileName, pBaseESMName) && !BSGameDataSystemUtility_IsDLCMasterOrCCFile(apFileName) &&
        unreleasedDLCNames.Find(BSFixedString(apFileName)) == 0xffffffff;
    if (isPlugin) {
        TESFile* file = BSTSingletonSDMBase_pinstanceS_TESDataHandler->GetListFile(apFileName);
        Scaleform_GFx_Movie_CreateObject(ModManager_LibraryPluginArray.GetMovie(), &newTitleObj, 0, 0, 0);
        CreateManagedString(*ModManager_LibraryPluginArray.GetMovie(), &newTextObj, apFileName);
        newTitleObj.SetMember("text", newTextObj);
        newTitleObj.SetMember("filename", newTextObj);
        newTitleObj.SetMember("fileSizeDisplay", Value(static_cast<double>(BSTSingletonSDMBase_pinstanceS_TESDataHandler->GetModFileSize(apFileName))));
        if (ModManager_IsPluginBlacklisted(apFileName))
            newTitleObj.SetMember("blacklisted", Value(true));
        if (ModManager_CanInstallPlugin(file)) {
            newTitleObj.SetMember("checked", Value(file->GetChecked()));
            uint32_t index = 0;
            bool found = false;
            TESDataHandler::FileNode* node = &BSTSingletonSDMBase_pinstanceS_TESDataHandler->fileList;
            while (!found) {
                if (!node) break;
                if (node->item == file)
                    found = true;
                else
                    ++index;
                node = node->next;
            }
            newTitleObj.SetMember("sortIndex", Value(index));
        } else {
            newTitleObj.SetMember("disabled", Value(true));
            newTitleObj.SetMember("checked", Value(false));
        }
        ModManager_LibraryPluginArray.PushBack(newTitleObj);
    }
    return BSContainer::Continue;
}
}   // namespace ns_MainMenu_ModManager_lambda_9a1c741b_operator_call

// @f4 0x140b70130  game/interface/menus/MainMenu_ModManager.cpp:1662
namespace ns_MainMenu_ModManager_lambda_aab07fd1_operator_call {
namespace Scaleform {
    namespace GFx {
        // src: PC_PDB_2019
        class Value {
        public:
            // src: PC_PDB_2019
            class ObjectInterface {
            public:
                // src: PC_PDB_2019 0x1420a8060
                bool GetMember(void* data, const char* name, Value* value, bool isDisplayObject) const;
                // src: PC_PDB_2019 0x1420b9c80
                void ObjectRelease(Value* value, void* data);
            };

            enum {
                kManagedBit = 0x40,
                kTypeMask = 0x8F,
                kDisplayObject = 10
            };

            Value() : objectInterface(0), type(0) {}
            ~Value()
            {
                if (IsManaged()) {
                    objectInterface->ObjectRelease(this, value.data);
                    objectInterface = 0;
                }
                type = 0;
            }

            bool IsManaged() const { return (type & kManagedBit) != 0; }
            bool IsDisplayObject() const { return (type & kTypeMask) == kDisplayObject; }
            bool GetMember(const char* name, Value* member) const
            {
                return objectInterface->GetMember(value.data, name, member, IsDisplayObject());
            }

            ObjectInterface* objectInterface;
            uint32_t type;
            union {
                double number;
                void* data;
            } value;
            uint64_t dataAux;
        };
    }
}

// src: PC_PDB_2019
class BSFixedString {
public:
    // src: PC_PDB_2019 0x141b41e60
    ~BSFixedString();
    // src: PC_PDB_2019 0x141b41fe0
    const char* QString() const;

    void* data;
};

// src: PC_PDB_2019
class ScrapHeap;

// src: PC_PDB_2019
class BSScrapArrayAllocator {
public:
    BSScrapArrayAllocator() : heap(0), data(0), capacity(0) {}

    // src: PC_PDB_2019 0x141b114b0
    void Deallocate();

    ScrapHeap* heap;    // 00
    void* data;         // 08
    uint32_t capacity;  // 10
};

BSTArrayBase* BSTArrayBase_ctor(BSTArrayBase* base);
void BSTArrayBase_dtor(BSTArrayBase* base);


// src: PC_PDB_2019
template <class T>
class BSScrapArray {
public:
    BSScrapArray()
    {
        BSTArrayBase_ctor(&base);
    }
    ~BSScrapArray()
    {
        T* items = static_cast<T*>(allocator.data);
        if (items) {
            uint32_t count = base.size;
            for (uint32_t i = 0; i < count; ++i) {
                items[i].~T();
            }
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
    }

    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(base.size == 0 ? 0 : static_cast<T*>(allocator.data)); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(base.size == 0 ? 0 : static_cast<T*>(allocator.data) + base.size); }

    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;                // 18
};

// src: PC_PDB_2019
class BSSystemFile {
public:
    // src: PC_PDB_2019
    enum AccessMode {
        kAccessRead = 0
    };
    // src: PC_PDB_2019
    enum OpenMode {
        kOpenDefault = 0
    };

    uint64_t unk00;  // 00
    uint64_t hFile;  // 08
};

// src: PC_PDB_2019
class BSSystemFileStorage {
public:
    // src: PC_PDB_2019 0x141b62a60
    BSSystemFileStorage(const char* path, BSSystemFile::AccessMode accessMode, BSSystemFile::OpenMode openMode);
    // src: PC_PDB_2019 0x141b62ae0
    virtual ~BSSystemFileStorage();
    // src: PC_PDB_2019 0x141b62b10
    bool IsGood() const;

    uint32_t uiRefCount;     // 08
    uint64_t upStreamBuffer__Myptr;     // 10
    uint64_t unk18;     // 18
    BSSystemFile file;  // 20
    uint64_t unk30;     // 30
};

namespace ModManagerPluginUtility {
    // src: PC_PDB_2019 0x140b64670
    void GetPluginFilesFromManifest(const BSSystemFileStorage& storage, BSScrapArray<BSFixedString>& plugins);
}

namespace ModManager {
    // src: PC_PDB_2019 0x140b687d0
    void AddModDataToPluginArray(const char* pluginName, Scaleform::GFx::Value& pluginArray);
}

extern Scaleform::GFx::Value ModManager_ModsDataMap;
extern Scaleform::GFx::Value ModManager_BlacklistedMods;

// The name buffer a manifest scan fills with the mod name of each file it visits.
struct ManifestScan {
    char* modName;  // 00
};

// For a "<dir>/<mod>-<suffix>.manifest" file, finds the mod's plugin array in the menu data and adds the
// manifest's plugin files to it.
uint32_t MainMenu_ModManager_lambda_aab07fd1_operator_call(ManifestScan* scan, const char* apFilePath)
{
    Scaleform::GFx::Value modDataObj;
    const char* fileName = strrchr(apFilePath, '/') + 1;
    const char* dash = strrchr(apFilePath, '-');
    const char* extension = strrchr(apFilePath, '.');
    memset(scan->modName, 0, 260);
    if (dash && extension && !_stricmp(extension, ".manifest")) {
        size_t length = dash - fileName;
        strncpy_s(scan->modName, length + 1, fileName, length);
        if (ModManager_ModsDataMap.GetMember(scan->modName, &modDataObj) ||
            ModManager_BlacklistedMods.GetMember(scan->modName, &modDataObj)) {
            BSSystemFileStorage manifestFile(apFilePath, BSSystemFile::kAccessRead, BSSystemFile::kOpenDefault);
            if (manifestFile.IsGood()) {
                BSScrapArray<BSFixedString> pluginFiles;
                ModManagerPluginUtility::GetPluginFilesFromManifest(manifestFile, pluginFiles);
                for (BSFixedString& plugin : pluginFiles) {
                    ModManager::AddModDataToPluginArray(plugin.QString(), modDataObj);
                }
            }
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_MainMenu_ModManager_lambda_aab07fd1_operator_call

// @f4 0x140b750f0  bscore/BSTArray.inl:1352
namespace ns_BSTArray_ConstructItems_BSPlatform_BSUserContent {
template <class Char, int Max, class Policy> class BSStringT {
public:
  Char *pString;
  unsigned short sLen, sMaxLen;
  bool Set(const Char *, size_t);
  BSStringT(const BSStringT &s) : pString(0), sLen(0), sMaxLen(0) {
    Set(s.pString ? s.pString : "", 0);
  }
};
typedef BSStringT<char, -1, DynamicMemoryManagementPol> BSString;
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
  template <class P>
  void ConstructItems(unsigned aiStartIndex, unsigned aiCount, P aP0);

public:
  BSTArray(const BSTArray &);
};
namespace BSPlatform {
class BNetImage {
public:
  BSString sImageURL;
  unsigned __int64 uiImageSize;
};
enum BNetPlatform : int;
class BSUserContent {
public:
  enum DLC : int;
  class ReleaseNote;
  bool bIsBrief;
  BSString sTitle;
  BSString sDescription;
  BSString sAuthorName;
  BSString sAuthorId;
  BSString sContentId;
  int iContentId;
  int iEntitlementId;
  bool bIsPublished;
  bool bIsPublic;
  bool bIsWIP;
  BSString sLastUpdated;
  int iProjectId;
  int iBranchId;
  int iVersion;
  unsigned __int64 uiFileSize;
  float fRating;
  int iRatingCount;
  int iViewCount;
  int iLikeCount;
  int iFollowerCount;
  int iTotalDownloadCount;
  int iWeekDownloadCount;
  BNetImage PreviewImage;
  BSTArray<BNetImage> DetailedImages;
  BSTArray<BNetPlatform> Platforms;
  BSTArray<BSString> Categories;
  BSTArray<BSString> RequiredMods;
  BSTArray<DLC> RequiredDLC;
  BSTArray<ReleaseNote> ReleaseNotes;
};
} // namespace BSPlatform
extern void BSTArray_BSPlatform_BNetPlatform_BSTArrayHeapAllocator_ctor(void *, const void *);
extern void BSTArray_BSPlatform_BSUserContent_DLC_BSTArrayHeapAllocator_ctor_MainMenu_ModManager(void *, const void *);
template <>
inline BSTArray<BSPlatform::BNetPlatform>::BSTArray(const BSTArray &other) {
  BSTArray_BSPlatform_BNetPlatform_BSTArrayHeapAllocator_ctor(this, &other);
}
template <>
inline BSTArray<BSPlatform::BSUserContent::DLC>::BSTArray(
    const BSTArray &other) {
  BSTArray_BSPlatform_BSUserContent_DLC_BSTArrayHeapAllocator_ctor_MainMenu_ModManager(this, &other);
}

template <class T, class Allocator>
template <class P>
// src: PC_PDB_2019 0x140b750f0
void BSTArray<T, Allocator>::ConstructItems(unsigned aiStartIndex,
                                            unsigned aiCount, P aP0) {
  T *next = static_cast<T *>(this->data) + aiStartIndex;
  for (unsigned i = 0; i < aiCount; ++i, ++next)
    new (next) T(aP0);
}
template void BSTArray<BSPlatform::BSUserContent>::ConstructItems<
    const BSPlatform::BSUserContent &>(unsigned, unsigned,
                                       const BSPlatform::BSUserContent &);
}   // namespace ns_BSTArray_ConstructItems_BSPlatform_BSUserContent

// @f4 0x140b78490  game/interface/menus/MainMenu_ModManager.cpp:2044
namespace ns_ModManager_ReportMod_ConfirmCallback_operator_call {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];


// The engine heap and its initialisation state.
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

// MemoryManager::UpdateInitState.  src: f4decomp_symbols.json
void MemoryManager_UpdateInitState(MemoryManager* apManager, int32_t* apState);

// The engine heap, initialised on first use.
inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

// The heap policy of a BSStringT.  src: PC_PDB_2019 DynamicMemoryManagementPol
class DynamicMemoryManagementPol {
public:
    static void Deallocate(void* apMemory) { GetMemoryManager().Deallocate(apMemory, false); }
};

// A string on the heap.  src: PC_PDB_2019 BSStringT (layout), f4decomp_symbols.json (Set)
template <class T, int N, class Pol>
class BSStringT {
public:
    BSStringT(const T* apString) : pString(nullptr), sLen(0), sMaxLen(0) { Set(apString, 0); }
    ~BSStringT()
    {
        if (pString) {
            Pol::Deallocate(pString);
            pString = nullptr;
        }
    }

    bool Set(const T* apString, size_t auiLength);

    T* pString;
    uint16_t sLen;
    uint16_t sMaxLen;
};

typedef BSStringT<char, -1, DynamicMemoryManagementPol> BSString;

// The scrap-heap block of a BSScrapArray.  src: PC_PDB_2019 (layout), f4decomp_symbols.json (Deallocate)
class BSScrapArrayAllocator {
public:
    void Deallocate();

    ScrapHeap* pScrapHeap;
    void* pBuffer;
    uint32_t uiAllocSize;
};

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

// BSTArrayBase::BSTArrayBase and BSTArrayBase::~BSTArrayBase.  src: f4decomp_symbols.json
void BSTArrayBase_ctor(BSTArrayBase* base) throw();
void BSTArrayBase_dtor(BSTArrayBase* base) throw();

// A BSTArray on the scrap allocator.  src: PC_PDB_2019 BSScrapArray
template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    BSScrapArray()
    {
        pScrapHeap = nullptr;
        pBuffer = nullptr;
        uiAllocSize = 0;
        BSTArrayBase_ctor(this);
    }
    ~BSScrapArray()
    {
        if (pBuffer) {
            T* item = static_cast<T*>(pBuffer);
            uint32_t count = size;
            for (uint32_t i = 0; i < count; ++i) {
                item->~T();
                ++item;
            }
            BSScrapArrayAllocator::Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }

    void Add(const char* apString)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), uiAllocSize, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff) {
            new (static_cast<T*>(pBuffer) + index) T(apString);
        }
    }
};

namespace Scaleform {
namespace GFx {

// A value shared with the interface.  src: PC_PDB_2019 Scaleform::GFx::Value (layout)
class Value {
public:
    // The interface of a managed value.  src: f4decomp_symbols.json (ObjectAddRef)
    class ObjectInterface {
    public:
        void ObjectAddRef(Value* apValue, void* apObject);
    };

    enum ValueType {
    };

    union ValueUnion {
        void* pData;
    };

    Value(const Value& arSource) : pObjectInterface(nullptr), Type(arSource.Type), mValue(arSource.mValue), DataAux(arSource.DataAux)
    {
        if (arSource.IsManagedValue()) {
            AcquireManagedValue(arSource);
        }
    }

    bool IsManagedValue() const { return ((static_cast<uint32_t>(Type) >> 6) & 1) != 0; }
    void AcquireManagedValue(const Value& arSource)
    {
        pObjectInterface = arSource.pObjectInterface;
        pObjectInterface->ObjectAddRef(this, mValue.pData);
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    uint64_t DataAux;
};

}  // namespace GFx
}  // namespace Scaleform

// An intrusive reference count.  src: PC_PDB_2019 BSIntrusiveRefCounted
class BSIntrusiveRefCounted {
public:
    BSIntrusiveRefCounted() : uiRefCount(0) {}

    uint32_t uiRefCount;
};

// Receives the button a message box was closed with.  src: PC_PDB_2019 IMessageBoxCallback
class IMessageBoxCallback : public BSIntrusiveRefCounted {
public:
    virtual ~IMessageBoxCallback();
    virtual void operator()(char acButtonPressed) = 0;

    void* operator new(size_t auiSize) { return GetMemoryManager().Allocate(auiSize, 0, false); }
    void operator delete(void* apMemory) { DynamicMemoryManagementPol::Deallocate(apMemory); }
};

// The kinds of message box.  src: f4decomp_symbols.json (Create_VariableButtons)
enum WARNING_TYPES {
    WARNING_TYPE_REPORT_MOD = 0x14
};

// Shows message boxes.  src: f4decomp_symbols.json (Create_VariableButtons)
class MessageMenuManager {
public:
    void Create_VariableButtons(const char* apTitle, const char* apBody, IMessageBoxCallback* apCallback, WARNING_TYPES aeType, const BSScrapArray<BSString>& arButtons, bool abShowWarning, bool abAllowEscape);
};

// The message menu manager singleton.
extern MessageMenuManager* BSTSingletonSDMBase_pinstanceS_MessageMenuManager;

// The names of the categories a mod can be reported under; the first is offered last.
extern const char* ModManager_pAbuseCategoryNames[8];

// The empty string.
extern const char str_empty[];

class ModManager {
public:
    // Reports a mod under the chosen category.  src: RTTI, PC_PDB_2019 (layout)
    struct ReportMod_CategoryCallback : public IMessageBoxCallback {
        ReportMod_CategoryCallback(const Scaleform::GFx::Value& arReportMod) : reportMod(arReportMod) {}
        virtual ~ReportMod_CategoryCallback();
        virtual void operator()(char acButtonPressed);

        Scaleform::GFx::Value reportMod;
    };

    // Asks whether to report a mod.  src: RTTI, PC_PDB_2019 (layout)
    struct ReportMod_ConfirmCallback : public IMessageBoxCallback {
        virtual ~ReportMod_ConfirmCallback();
        virtual void operator()(char acButtonPressed);

        Scaleform::GFx::Value reportMod;
    };
};

// On confirmation, asks for the category to report the mod under.  src: PC_PDB_2019 0x140b78490
void ModManager::ReportMod_ConfirmCallback::operator()(char acButtonPressed)
{
    if (acButtonPressed == 1) {
        BSScrapArray<BSString> categoryA;
        for (uint32_t i = 1; i < 8; ++i) {
            categoryA.Add(ModManager_pAbuseCategoryNames[i]);
        }
        categoryA.Add(ModManager_pAbuseCategoryNames[0]);
        categoryA.Add("$Cancel");
        BSTSingletonSDMBase_pinstanceS_MessageMenuManager->Create_VariableButtons(str_empty, "$ReportMod_ChooseCategory", new ReportMod_CategoryCallback(reportMod), WARNING_TYPE_REPORT_MOD, categoryA, true, false);
    }
}
}   // namespace ns_ModManager_ReportMod_ConfirmCallback_operator_call
