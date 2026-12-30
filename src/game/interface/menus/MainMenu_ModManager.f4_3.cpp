// Functions of game/interface/menus/MainMenu_ModManager in the original source (src: PDB 1.10.155).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSScrapArray.h"
#include <stddef.h>
#include "shared/FixedString.h"
#include "NiAVObject.h"
#include "shared/BSSystemFile.h"

// @f4 0x140b67cc0  game/interface/menus/MainMenu_ModManager.cpp:1812
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#define BSSCRAPARRAY_SPECIAL_MEMBERS

extern "C" void* memset(void*, int, size_t);
extern "C" __declspec(dllimport) int __stdcall strcpy_s(char*, size_t, const char*);

struct MovieInterface
{
    void* context;
    void* movie;
};

struct SomeObj
{
    uint64_t storage[8];
};

struct Value;
struct ScrapArray;

void* Scaleform_GFx_Value_ObjectInterface_GetMember(void*, void*, const char*, void*, unsigned char);
void Scaleform_GFx_Movie_CreateObject(__int64, __int64, int, int, int);
void Scaleform_GFx_Value_ObjectInterface_SetMember(void*, uint64_t, const char*, void*, bool) throw();
void* Scaleform_GFx_Value_ObjectInterface_ObjectRelease(void*, void*, void*);
void UIUtils_CreateManagedString(void*, void*, const char*);
void BSFixedString_ctor(void*);
void* BSFixedString_QString(void*);
void BSSystemFileStorage_ctor(SomeObj*, const char*, int, int) throw();
bool BSSystemFileStorage_IsGood(SomeObj*) throw();
void BSTArrayBase_ctor(void*);
void* TESDataHandler_GetListFile(void*, const char*) throw();
void BSFixedString_dtor(void*, int);
void BSScrapArrayAllocator_Deallocate(NiAVObject*);
void BSTArrayBase_dtor(void*);
void BSSystemFileStorage_dtor(SomeObj*) throw();

bool ModManager_IsModBlacklisted(const char*);
char* BSstristr_TESDataHandler(char*, const char*);
void ModManagerPluginUtility_GetManifestFilepath(Value*, FixedString*);
void ModManagerPluginUtility_GetPluginFilesFromManifest(const SomeObj*, ScrapArray*);
bool TESFile_GetChecked(void*);

extern void* BSTSingletonSDMBase_pinstanceS_TESDataHandler;
extern unsigned char str_empty[];
extern MovieInterface* ModManager_ModsDataMap;
extern uint32_t ModManager_ModsDataMap_Type;
extern uint64_t ModManager_ModsDataMap_mValue_IValue;
extern MovieInterface* ModManager_BlacklistedMods;
extern uint32_t ModManager_BlacklistedMods_Type;
extern uint64_t ModManager_BlacklistedMods_mValue_IValue;

struct Value
{
    union Data
    {
        void* object;
        uint64_t raw;
        int32_t integer;
        uint32_t unsignedInteger;
        bool boolean;
        double number;
        const char* string;
    };

    MovieInterface* objectInterface;
    uint32_t type;
    Data data;
    void* next;

    Value() : objectInterface(0), type(0) {}
    Value(bool value) : objectInterface(0), type(2) { data.boolean = value; }
    Value(int32_t value) : objectInterface(0), type(3) { data.integer = value; }
    Value(uint32_t value) : objectInterface(0), type(4) { data.unsignedInteger = value; }
    Value(double value) : objectInterface(0), type(5) { data.number = value; }
    Value(const char* value) : objectInterface(0), type(6) { data.string = value; }
    Value(const Value&);

    bool IsDisplayObject() const
    {
        return (type & 0x8f) == 10;
    }

    bool IsManaged() const
    {
        return (static_cast<uint8_t>(type >> 6) & 1) != 0;
    }

    ~Value()
    {
        if (IsManaged())
            Scaleform_GFx_Value_ObjectInterface_ObjectRelease(objectInterface, this, data.object);
    }

    __forceinline void Clear()
    {
        if (IsManaged()) {
            Scaleform_GFx_Value_ObjectInterface_ObjectRelease(objectInterface, this, data.object);
            objectInterface = 0;
        }
        type = 0;
    }

    void SetMember(const char* name, const Value& value) const
    {
        Scaleform_GFx_Value_ObjectInterface_SetMember(objectInterface, data.raw, name,
                      const_cast<Value*>(&value), IsDisplayObject());
    }
};

static inline bool MemberFound(void* result)
{
    return static_cast<uint8_t>(reinterpret_cast<uintptr_t>(result)) != 0;
}

static inline const char* StringOrEmpty(const char* const& value)
{
    return value ? value : reinterpret_cast<const char*>(str_empty);
}

namespace BSPlatform
{
    struct BSUserContent
    {
        uint64_t reserved00;
        const char* title;
        uint64_t reserved10;
        uint64_t reserved18;
        uint64_t reserved20;
        const char* author;
        uint64_t reserved30;
        uint64_t reserved38;
        uint64_t reserved40;
        const char* contentId;
        uint64_t reserved50;
        uint64_t reserved58;
        uint16_t reserved60;
        bool workInProgress;
        uint8_t pad63[0x1];
        uint32_t reserved64;
        uint64_t reserved68;
        uint64_t reserved70;
        int32_t projectId;
        int32_t branchId;
        int32_t version;
        uint8_t pad84[0x4];
        uint64_t fileSize;
        float rating;
        int32_t ratingCount;
        uint64_t reserved98;
        int32_t favorites;
        int32_t downloads;
        uint64_t reservedA8;
        const char* thumbnailURL;
        uint64_t reservedB8;
        uint32_t thumbnailSize;
    };
}

static_assert(offsetof(BSPlatform::BSUserContent, contentId) == 0x48, "contentId offset");
static_assert(offsetof(BSPlatform::BSUserContent, workInProgress) == 0x62, "workInProgress offset");
static_assert(offsetof(BSPlatform::BSUserContent, projectId) == 0x78, "projectId offset");
static_assert(offsetof(BSPlatform::BSUserContent, thumbnailSize) == 0xc0, "thumbnailSize offset");


static __forceinline void DestroyFixedString(FixedString* string)
{
    typedef void (*Destructor)(void*);
    reinterpret_cast<Destructor>(BSFixedString_dtor)(string);
}

struct ScrapArray
{
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;

    ScrapArray()
    {
        BSTArrayBase_ctor(&base);
    }

    bool empty() const
    {
        return base.size == 0;
    }

    __forceinline FixedString* begin()
    {
        return empty() ? 0 : static_cast<FixedString*>(allocator.QBuffer());
    }

    __forceinline FixedString* end()
    {
        return empty() ? 0 : static_cast<FixedString*>(allocator.QBuffer()) + base.size;
    }

    ~ScrapArray()
    {
        FixedString* plugin = static_cast<FixedString*>(allocator.QBuffer());
        if (plugin) {
            uint32_t count = base.size;
            if (count != 0) {
                size_t remaining = count;
                do {
                    DestroyFixedString(plugin);
                    ++plugin;
                } while (--remaining != 0);
            }
            BSScrapArrayAllocator_Deallocate(reinterpret_cast<NiAVObject*>(&allocator));
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
    }
};

struct BSUserContent
{
    static void AddModInfoToMap(const BSPlatform::BSUserContent& arModInfo);
};

static __forceinline void SetRatings(Value& newObject, const BSPlatform::BSUserContent& arModInfo)
{
    newObject.SetMember("rating", Value(static_cast<double>(arModInfo.rating)));
    newObject.SetMember("ratingCount", Value(arModInfo.ratingCount));
}

static __forceinline void SetTrue(Value& newObject, const char* name)
{
    const Value value(true);
    newObject.SetMember(name, value);
}

void BSUserContent::AddModInfoToMap(const BSPlatform::BSUserContent& arModInfo)
{
    Value newObject;
    Value newValue;
    if (!MemberFound(Scaleform_GFx_Value_ObjectInterface_GetMember(ModManager_ModsDataMap,
                                  reinterpret_cast<void*>(ModManager_ModsDataMap_mValue_IValue),
                                  StringOrEmpty(arModInfo.contentId), &newObject,
                                  ((&ModManager_ModsDataMap_Type)[0] & 0x8f) == 10)) &&
        !MemberFound(Scaleform_GFx_Value_ObjectInterface_GetMember(ModManager_BlacklistedMods,
                                  reinterpret_cast<void*>(ModManager_BlacklistedMods_mValue_IValue),
                                  StringOrEmpty(arModInfo.contentId), &newObject,
                                  ((&ModManager_BlacklistedMods_Type)[0] & 0x8f) == 10))) {
        Scaleform_GFx_Movie_CreateObject(reinterpret_cast<__int64>(ModManager_ModsDataMap->movie),
                     reinterpret_cast<__int64>(&newObject), 0, 0, 0);

        const char* contentId = arModInfo.contentId;
        if (ModManager_IsModBlacklisted(StringOrEmpty(contentId))) {
            Scaleform_GFx_Value_ObjectInterface_SetMember(ModManager_BlacklistedMods, ModManager_BlacklistedMods_mValue_IValue,
                          (&contentId)[0] ? (&contentId)[0] : reinterpret_cast<const char*>(str_empty),
                          &newObject, (ModManager_BlacklistedMods_Type & 0x8f) == 10);
            newObject.SetMember("blacklisted", Value(true));
        } else {
            Scaleform_GFx_Value_ObjectInterface_SetMember(ModManager_ModsDataMap, ModManager_ModsDataMap_mValue_IValue,
                          (&contentId)[0] ? (&contentId)[0] : reinterpret_cast<const char*>(str_empty),
                          &newObject, (ModManager_ModsDataMap_Type & 0x8f) == 10);
        }

        char strTitle[260];
        memset(strTitle, 0, sizeof(strTitle));
        strcpy_s(strTitle, sizeof(strTitle), StringOrEmpty(arModInfo.title));
        char* suffix = BSstristr_TESDataHandler(strTitle, " [PS4]");
        if (!suffix)
            suffix = BSstristr_TESDataHandler(strTitle, " [XB1]");
        if (suffix)
            *suffix = '\0';

        UIUtils_CreateManagedString(ModManager_ModsDataMap->movie, &newValue, strTitle);
        newObject.SetMember("text", newValue);
        UIUtils_CreateManagedString(ModManager_ModsDataMap->movie, &newValue, StringOrEmpty(arModInfo.author));
        newObject.SetMember("author", newValue);
        newObject.SetMember("downloads", Value(arModInfo.downloads));
        newObject.SetMember("favorites", Value(arModInfo.favorites));
        UIUtils_CreateManagedString(ModManager_ModsDataMap->movie, &newValue, StringOrEmpty(arModInfo.contentId));
        newObject.SetMember("contentId", newValue);
        newObject.SetMember("imageTextureName", newValue);
        newObject.SetMember("projectId", Value(arModInfo.projectId));
        newObject.SetMember("branchId", Value(arModInfo.branchId));
        newObject.SetMember("version", Value(arModInfo.version));
        newObject.SetMember("fileSizeDisplay", Value(static_cast<double>(arModInfo.fileSize)));
        newObject.SetMember("fileSizeUpper", Value(static_cast<uint32_t>(arModInfo.fileSize >> 32)));
        newObject.SetMember("fileSizeLower", Value(static_cast<uint32_t>(arModInfo.fileSize)));
        SetRatings(newObject, arModInfo);
        newObject.SetMember("WIP", Value(arModInfo.workInProgress));
        newObject.SetMember("imageLoadState", Value(0u));
        newObject.SetMember("thumbnailURL", Value(StringOrEmpty(arModInfo.thumbnailURL)));
        newObject.SetMember("thumbnailSize", Value(arModInfo.thumbnailSize));

        FixedString strmanifestName;
        BSFixedString_ctor(&strmanifestName);
        ModManagerPluginUtility_GetManifestFilepath(&newObject, &strmanifestName);

        SomeObj manifestFile;
        BSSystemFileStorage_ctor(&manifestFile,
                     static_cast<const char*>(BSFixedString_QString(&strmanifestName)), BSSystemFile::AM_RDONLY, BSSystemFile::OM_NONE);
        if (BSSystemFileStorage_IsGood(&manifestFile)) {
            SetTrue(newObject, "downloaded");
            ScrapArray pluginFiles;
            ModManagerPluginUtility_GetPluginFilesFromManifest(&manifestFile, &pluginFiles);

            for (FixedString& plugin : pluginFiles) {
                const char* name = static_cast<const char*>(BSFixedString_QString(&plugin));
                void* file = TESDataHandler_GetListFile(BSTSingletonSDMBase_pinstanceS_TESDataHandler, name);
                if (file && TESFile_GetChecked(file))
                    SetTrue(newObject, "installed");
            }
        }

        BSSystemFileStorage_dtor(&manifestFile);
        DestroyFixedString(&strmanifestName);
    }
    newValue.Clear();
}
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
