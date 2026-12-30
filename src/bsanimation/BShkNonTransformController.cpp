// Functions of bsanimation/BShkNonTransformController in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include "hkPlanarPrelude.h"
#include <string.h>
#include "BSFixedString.h"
#include <intrin.h>
#include <cstdint>
#include <xmmintrin.h>
#include "shared/FactoryCreator.h"
#include "shared/TableEntry.h"
#include "NiAVObject.h"
#include "types/BSUtilities.h"
#include "types/BShkNonTransformController.h"

// @f4 0x1416e6880  bsanimation/BShkNonTransformController.cpp:100
namespace ns_BShkNonTransformController_ConstructionInfo_ParseName {
class BShkNonTransformController {
public:
    class ConstructionInfo {
    public:
        const hkStringPtr& rName;
        NiAVObject* pRoot;
        unsigned int uiSource;
        char cTypeA[32];
        char cParamA[32];
        char cTargetA[64];
        void ParseName();
    protected:
        static bool SetString(char* dest, const char* src, unsigned int len, unsigned int size);
    };
};

// src: PC_PDB_2019 0x1416e6880
void BShkNonTransformController::ConstructionInfo::ParseName()
{
    const hkStringPtr& input = rName;
    char* targetText = cTargetA;
    char* parameterText = cParamA;
    char* typeText = cTypeA;
    cTargetA[0] = 0;
    cParamA[0] = 0;
    cTypeA[0] = 0;
    const char* text = input;
    const char* first = 0;
    const char* second = 0;
    const char* cursor = text;
    for (;;) {
        char ch = *cursor;
        if (!ch) return;
        if (ch == ':') { first = cursor; break; }
        ++cursor;
    }
    const char* targetStart = first + 1;
    cursor = first + 1;
    for (; *cursor; ++cursor) {
        if (*cursor == ':') { second = cursor; break; }
    }
    if (first && SetString(typeText, text, (unsigned int)(first - text), 32))
    {
        if (second)
        {
            SetString(targetText, targetStart, (unsigned int)(second - targetStart), 64);
            SetString(parameterText, second + 1, 31, 32);
        }
        else
        {
            SetString(targetText, targetStart, 63, 64);
        }
    }
}
}   // namespace ns_BShkNonTransformController_ConstructionInfo_ParseName

// @f4 0x1416e6990  bsanimation/BShkNonTransformController.cpp:177
bool BSStringUtilities_FindStrippedEnds(const char* text, size_t* start, size_t* end);

// Copies a string into a local buffer, trims it and copies the trimmed text out when it fits.
bool BShkNonTransformController_ConstructionInfo_SetString(char* dest, const char* source, uint32_t sourceLength, uint32_t destSize)
{
    dest[0] = 0;

    bool result = sourceLength < 0x7f;
    if (result)
    {
        char buffer[0x80];
        size_t copyLength = sourceLength;
        strncpy_s(buffer, copyLength + 1, source, copyLength);
        buffer[copyLength] = 0;

        size_t start;
        size_t end;
        result = BSStringUtilities_FindStrippedEnds(buffer, &start, &end);
        if (result)
        {
            size_t length = end - start + 1;
            result = length < destSize - 1;
            if (result)
            {
                strncpy_s(dest, length + 1, buffer + start, length);
                dest[length] = 0;
            }
        }
    }
    return result;
}

// @f4 0x1416e6a60  bsanimation/BShkNonTransformController.cpp:55
namespace ns_BShkNonTransformController_Create_hkStringPtr {
class NiAVObject;
struct ConstructionInfo
{
    void* rName;
    void* pRoot;
    int uiSource;
    char name[128];
};

struct Object;
struct BShkNonTransformController;

struct Object
{
    virtual void vf0();
    virtual BShkNonTransformController* Create();
};

struct BShkNonTransformController
{
    virtual void* vf0(uint32_t);
    virtual bool Init(ConstructionInfo*);
};

void* BSTSingletonImplicit_QInstance_BShkNonTransformController() throw();
void BShkNonTransformController_ConstructionInfo_ParseName(ConstructionInfo*) throw();
Object* BSTFactoryManager_GetFactory_BShkNonTransformController(void*, void*) throw();
void* BSFixedString_ctor_char(BSFixedString*, const char*) throw();
void BSFixedString_dtor(BSFixedString*) throw();

BShkNonTransformController* BShkNonTransformController_Create_hkStringPtr(void* apArg1, unsigned int auiSource, NiAVObject* apRoot)
{
    ConstructionInfo cinfo;
    cinfo.rName = apArg1;
    BShkNonTransformController_ConstructionInfo_ParseName(&cinfo);
    cinfo.uiSource = auiSource;
    cinfo.pRoot = apRoot;
    BSFixedString tmp3;
    void* result2 = BSFixedString_ctor_char(&tmp3, cinfo.name);
    BShkNonTransformController* value6 = 0;
    void* result3 = BSTSingletonImplicit_QInstance_BShkNonTransformController();
    Object* result4 = BSTFactoryManager_GetFactory_BShkNonTransformController(result3, result2);
    if (result4 != 0)
    {
        value6 = result4->Create();
    }
    BSFixedString_dtor(&tmp3);
    if (value6 != 0)
    {
        if (!value6->Init(&cinfo))
        {
            value6->vf0(1);
            value6 = 0;
        }
    }
    return value6;
}
}   // namespace ns_BShkNonTransformController_Create_hkStringPtr

// @f4 0x1416e6b30  bsanimation/BShkNonTransformController.cpp:68
namespace ns_BShkNonTransformController_Create_ConstructionInfo {
struct ConstructionInfo
{
    uint64_t rName;
    uint64_t pRoot;
    uint32_t uiSource;
    char name[4];
};

struct LocalBSFixedString
{
    const char* data;
};

struct BShkNonTransformController
{
    virtual void release(int flags) = 0;
    virtual bool accepts(ConstructionInfo* context) = 0;
};

struct Resolver
{
    virtual void unk00() = 0;
    virtual BShkNonTransformController* resolve() = 0;
};

LocalBSFixedString* BSFixedString_ctor_char(LocalBSFixedString* string, const char* text);
void BSFixedString_dtor(LocalBSFixedString* string);
void* BSTSingletonImplicit_QInstance_BShkNonTransformController();
Resolver* BSTFactoryManager_GetFactory_BShkNonTransformController(void* manager, LocalBSFixedString* name);

BShkNonTransformController* BShkNonTransformController_Create_ConstructionInfo(ConstructionInfo* context)
{
    LocalBSFixedString name;
    LocalBSFixedString* namePtr = BSFixedString_ctor_char(&name, context->name);
    BShkNonTransformController* handler = 0;
    Resolver* resolver = BSTFactoryManager_GetFactory_BShkNonTransformController(BSTSingletonImplicit_QInstance_BShkNonTransformController(), namePtr);
    if (resolver != 0)
        handler = resolver->resolve();
    BSFixedString_dtor(&name);
    if (handler != 0)
    {
        if (!handler->accepts(context))
        {
            void** vtable = *(void***)handler;
            ((void(*)(BShkNonTransformController*, int))vtable[0])(handler, 1);
            handler = 0;
        }
    }
    return handler;
}
}   // namespace ns_BShkNonTransformController_Create_ConstructionInfo

// @f4 0x1416e6bd0  bsanimation/BShkNonTransformController.cpp:35

uint64_t BSFixedString_ctor_char(uint8_t *, char *);
void BSFixedString_dtor(uint8_t *);

inline uint32_t decref_16(uint8_t * v1, uint8_t * v3)
{
    uint32_t count = _InterlockedDecrement((long *)&*v3);
    if (count == 0) {
        (*(void (**)(uint8_t *))(*(int64_t *)v1 + 8))(v1);
    }
    return count;
}

// src: PC_PDB_2019 0x1416e6bd0
bool BShkNonTransformController::FindTarget(char const * apName, NiAVObject * apRoot)
{
    uint8_t *self = (uint8_t *)this;
    char * a1 = (char *)apName;
    uint8_t * a2 = (uint8_t *)apRoot;
    uint8_t *v1;
    uint8_t *v2;
    uint8_t *v3;
    uint64_t home_10;

    if ((a1 != (char *)0x0) && (*a1 != '\0')) {
        v2 = (uint8_t *)BSFixedString_ctor_char((uint8_t *)(&home_10),a1);
        v3 = ((uint8_t *)(BSUtilities::GetObjectByName((NiAVObject *)(a2), *(BSFixedString const *)(v2), true, true)));
        v1 = *(uint8_t **)(self + 0x10);
        if (v1 != v3) {
            if (v3 != (uint8_t *)0x0) {
                _InterlockedIncrement((long *)&*(int *)(v3 + 8));
            }
            *(uint8_t **)(self + 0x10) = v3;
            if (v1 != (uint8_t *)0x0) {
                v3 = v1 + 8;
                decref_16(v1, v3);
            }
        }
        BSFixedString_dtor((uint8_t *)(&home_10));
    }
    return *(int64_t *)(self + 0x10) != 0;
}

// @f4 0x1416e6c50  bscore/BSTScatterTable.h:342
struct Resource;
struct ResourceKey;

struct ResourceEntry
{
    const ResourceKey* key;
    Resource* resource;
    ResourceEntry* next;
};

struct ResourceTable
{
    uint32_t population;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeHint;
    const ResourceEntry* chainEnd;

    bool BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_BShkNonTransformController(ResourceEntry* entries, uint32_t hash, const ResourceKey* const& key, Resource*& result);
};

bool ResourceTable::BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_BShkNonTransformController(ResourceEntry* entries, uint32_t hash, const ResourceKey* const& key, Resource*& result)
{
    ResourceEntry* found = 0;
    if (entries)
    {
        size_t bucket = size_t(capacity - 1) & size_t(hash);
        ResourceEntry* entry = entries + bucket;
        if (entry && entry->next)
        {
            do
            {
                if (entry->key == key)
                {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != chainEnd);
        }
    }

    bool present = found != 0;
    if (present)
        result = found->resource;
    return present;
}

// @f4 0x1416e6ce0  bssystem/bstcreatefactory.h:79
class BSFixedString;
class FactoryManager;

FactoryManager* BSTSingletonImplicit_QInstance_BShkNonTransformController();
FactoryCreator* BSTFactoryManager_GetFactory_BShkNonTransformController(FactoryManager* manager, const BSFixedString& name);

// src: reasoned name (singleton creator table lookup by name, then the creator's Create slot)
void* CreateByName(const BSFixedString& name)
{
    void* result = 0;
    FactoryCreator* creator = BSTFactoryManager_GetFactory_BShkNonTransformController(BSTSingletonImplicit_QInstance_BShkNonTransformController(), name);
    if (creator)
        result = creator->Create();
    return result;
}

// @f4 0x1416e6d30  bscore/BSTScatterTable.h:301
struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_BShkNonTransformController_2(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_BShkNonTransformController_2(TableEntry* table, uint32_t hash, const uint64_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint64_t k = key;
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

// @f4 0x1416e6d90  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_BShkNonTransformController {
extern "C" void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);

struct Entry { uint64_t key; void* value; Entry* next; };

struct Table {
    uint8_t pad0[0x4];
    uint32_t capacity;
    uint8_t pad8[0x8];
    Entry* sentinel;
    uint8_t pad18[0x300];
    Entry* entries;

    __forceinline Entry* find(const uint64_t& key)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC_uint64(&hash, key, 0);
        Entry* result = 0;
        if (entries) {
            Entry* e = &entries[hash & (capacity - 1)];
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

// src: reasoned name (hash-table get: copies the mapped value out when the key is present)
bool ScatterTableGet(Table* table, const uint64_t& aKey, void*& aValue)
{
    Entry* entry = table->find(aKey);
    bool found = entry != 0;
    if (found)
        aValue = entry->value;
    return found;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_BShkNonTransformController

// @f4 0x1416e6e30  bssystem/bstfactory.h:124
namespace ns_BSTFactoryManager_GetFactory_BShkNonTransformController {
extern "C" void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);

struct Entry { uint64_t key; void* value; Entry* next; };

struct Table {
    uint8_t pad0[0x4];
    uint32_t capacity;
    uint8_t pad8[0x8];
    Entry* sentinel;
    uint8_t pad18[0x300];
    Entry* entries;

    __forceinline Entry* find(const uint64_t& key)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC_uint64(&hash, key, 0);
        Entry* result = 0;
        if (entries) {
            Entry* e = &entries[hash & (capacity - 1)];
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

struct Owner {
    uint8_t pad0[0x8];
    Table table;
};

// src: reasoned name (hash-table find returning the mapped value, or 0)
void* ScatterTableFindValue(Owner* table, const uint64_t& arName)
{
    void* value = 0;
    Entry* e = table->table.find(arName);
    if (e)
        value = e->value;
    return value;
}
}   // namespace ns_BSTFactoryManager_GetFactory_BShkNonTransformController
