// Functions of shared/formcomponents/BGSMod_Template in the original source (src: PDB 1.10.155).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#include "f4_common.h"
#include <string.h>
#include "BSScrapArray.h"
#include <limits.h>
#include "TESForm.h"
#include "BSFixedString.h"
#include "MemoryManager.h"
#include "BaseFormComponent.h"
#include "BSTArray.h"
#include <new>
#include <stdint.h>
#include "shared/ManagedObject.h"
#include "TESFileContainer.h"
#include "shared/BGSLocalizedString.h"
#include "shared/BSDataBufferHeapAllocator.h"
#include "shared/BSTDataBuffer.h"
#include "types/BSFixedStringCS.h"
#include "types/BGSKeyword.h"
#include "enums/BSContainer.h"

// @f4 0x140050470  shared/formcomponents/BGSMod_Template.cpp:468
namespace ns_BGSMod_Template_Item_Data_ClearName {
struct MemoryManager;
struct InstanceResourceOwner;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);
template <class T>
T& ResourceField(InstanceResourceOwner* object, size_t offset)
{
    return *reinterpret_cast<T*>(reinterpret_cast<uint8_t*>(object) + offset);
}

// src: reasoned name; clears the owned resource and its validity flag.
void ReleasePrimaryInstanceResource(InstanceResourceOwner* object)
{
    void* resource = ResourceField<void*>(object, 0x18);
    ResourceField<uint8_t>(object, 0x28) = 0;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, resource, false);
    ResourceField<void*>(object, 0x18) = 0;
}
}   // namespace ns_BGSMod_Template_Item_Data_ClearName

// @f4 0x140050810  shared/formcomponents/BGSMod_Template.cpp:197
namespace ns_BGSMod_Template_Item_PassesFilter {
// src: Modding community restricted keyword flag.
class BGSKeyword : public TESForm {
public:
    bool IsRestricted() const { return ((iFormFlags >> 15) & 1) != 0; }
};

// src: PC_PDB_2019 base component and full name layout.
class TESFullName : public BaseFormComponent {
public:
    BSFixedString fullName;
};

// src: Modding community tuple layout.
template <class First, class Second>
struct BSTTuple {
    First first;
    Second second;
};

// src: PC_PDB_2019 layout, with the shared scrap allocator and array base.
template <class T>
struct BSScrapArray : BSScrapArrayAllocator, BSTArrayBase {
    const T* GetData() const { return static_cast<const T*>(data); }
};

// src: PC_PDB_2019
struct INSTANCE_FILTER {
    unsigned int GetKeywordChance(BGSKeyword* keyword) const;

    unsigned int uiLevelOverride;
    unsigned char cTierStartLevel;
    unsigned char cAltLevelsPerTier;
    bool bEpic;
    BSScrapArray<BSTTuple<BGSKeyword*, unsigned int> > KeywordChanceA;
};

namespace BGSMod {

// src: Modding community object modifier container layout.
class Container {
public:
    struct Data;
    Data* properties;
    unsigned int propertyCount;
};

namespace Template {

class Item;

// src: Reasoned name for the parent template's item collection.
class Items : public BaseFormComponent {
public:
    BSTArrayHeapAllocator items;
};

struct KeywordFilter {
    bool& passes;
    const INSTANCE_FILTER& filter;

    bool operator()(BGSKeyword* keyword) const {
        if (keyword && keyword->IsRestricted())
            passes = filter.GetKeywordChance(keyword) != 0;
        return passes;
    }
};

// src: PC_PDB_2019
class Item : public TESFullName, public Container {
public:
    bool PassesFilter(const INSTANCE_FILTER& arFilter) const;
    bool HasNameKeyword(const BGSKeyword* keyword) const;

    // src: Reasoned parent item lookup.
    const Item* GetParent() const {
        if (pParentTemplate) {
            const unsigned short parentIndex = usParent;
            if (parentIndex != USHRT_MAX)
                return static_cast<Item**>(pParentTemplate->items.data)[parentIndex];
        }
        return nullptr;
    }

    // src: PC_PDB_2019 keyword visitor.
    template <class Visitor>
    void ForNameKeyword(Visitor visit, bool includeParents) const;

    Items* pParentTemplate;
    BGSKeyword** pNameKeywordA;
    unsigned short usParent;
    unsigned char cLevelMin;
    unsigned char cLevelMax;
    unsigned char cKeywords;
    unsigned char cTierStartLevel;
    unsigned char cAltLevelsPerTier;
    bool bDefault : 1;
    bool bFullNameEditorOnly : 1;
};

}
}

void BGSMod_Template_Item_ForNameKeyword_lambda_00bed3d4(const BGSMod::Template::Item* item, BGSMod::Template::KeywordFilter filter, bool includeParents);

template <class Visitor>
void BGSMod::Template::Item::ForNameKeyword(Visitor visit, bool includeParents) const
{
    if (cKeywords) {
        for (unsigned int index = 0; index < cKeywords; ++index) {
            if (!visit(pNameKeywordA[index]))
                return;
        }
    }

    const Item* parent = includeParents ? GetParent() : nullptr;
    if (!parent)
        return;
    BGSMod_Template_Item_ForNameKeyword_lambda_00bed3d4(parent, visit, true);
}

// src: PC_PDB_2019 0x140050810
bool BGSMod::Template::Item::PassesFilter(const INSTANCE_FILTER& arFilter) const
{
    bool bpasses = true;
    KeywordFilter filter = {bpasses, arFilter};
    ForNameKeyword(filter, true);

    if (bpasses) {
        unsigned int count = arFilter.KeywordChanceA.size;
        if (count) {
            const BSTTuple<BGSKeyword*, unsigned int>* chances = arFilter.KeywordChanceA.GetData();
            for (unsigned int index = 0; index < count; ++index) {
                BGSKeyword* keyword = chances[index].first;
                if (keyword && chances[index].second >= 100)
                    bpasses = HasNameKeyword(keyword);
                if (!bpasses)
                    index = count;
            }
        }
    }
    return bpasses;
}
}   // namespace ns_BGSMod_Template_Item_PassesFilter

// @f4 0x140050950  shared/formcomponents/BGSMod_Template.cpp:451
namespace ns_BGSMod_Template_Item_SetName {
struct Item;
struct Data;

struct Item
{
	char pad00[0x28];
	unsigned __int64 u28;
	char pad30[0x4];
	unsigned char u34;
    void SetName(Data* apArg1);
};

struct Data
{
	char pad00[0x18];
	unsigned __int64 u18;
	char pad20[0x8];
	unsigned char u28;
};

extern unsigned int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void*, void*);

void Item::SetName(Data* arData)
{
	unsigned __int64 u282 = u28;
	u34 = 0;
	if (MemoryManager_Instance_uiinitFence != 2)
	{
	MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	}
	MemoryManager_Instance_cbuffer.Deallocate((void*)u282, false);
	u28 = 0;
	unsigned char u283 = arData->u28;
	if ((unsigned char)u283)
	{
	u34 = (unsigned char)u283;
	unsigned __int64 u182 = arData->u18;
	u28 = u182;
	arData->u18 = 0;
	arData->u28 = 0;
	}
}
}   // namespace ns_BGSMod_Template_Item_SetName

// @f4 0x1400509e0  shared/formcomponents/BGSMod_Template.cpp:438
namespace ns_BGSMod_Template_Item_ClearName {
struct MemoryManager;
struct InstanceResourceOwner;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);
template <class T>
T& ResourceField(InstanceResourceOwner* object, size_t offset)
{
    return *reinterpret_cast<T*>(reinterpret_cast<uint8_t*>(object) + offset);
}

// src: reasoned name; clears the owned resource and its validity flag.
void ReleaseSecondaryInstanceResource(InstanceResourceOwner* object)
{
    void* resource = ResourceField<void*>(object, 0x28);
    ResourceField<uint8_t>(object, 0x34) = 0;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, resource, false);
    ResourceField<void*>(object, 0x28) = 0;
}
}   // namespace ns_BGSMod_Template_Item_ClearName

// @f4 0x140050a40  shared/formcomponents/BGSMod_Template.cpp:238
namespace ns_BGSMod_Template_Item_GetCalcLevelMin {
class BGSKeyword;

namespace BGSMod {
namespace Template {

class Item;

class Items {
public:
    uint8_t pad0[0x8];
    Item** pItems; // +0x8
};

class Item {
public:
    unsigned char GetCalcLevelMin() const;

    const Item* GetParent() const
    {
        if (pParentTemplate && usParent != 0xffff) {
            return pParentTemplate->pItems[usParent];
        }
        return 0;
    }

    uint8_t pad0[0x20];
    Items* pParentTemplate; // +0x20
    uint8_t pad28[0x8];
    unsigned short usParent; // +0x30
    unsigned char cLevelMin; // +0x32
    unsigned char cLevelMax; // +0x33
    unsigned char cKeywords; // +0x34
    unsigned char cTierStartLevel; // +0x35
    unsigned char cAltLevelsPerTier; // +0x36
    bool bDefault : 1;
    bool bFullNameEditorOnly : 1;
};

unsigned char Item::GetCalcLevelMin() const
{
    int level;
    if (cLevelMin) {
        level = cLevelMin;
    } else {
        const Item* parent = GetParent();
        if (!parent) {
            return 0;
        }
        level = parent->GetCalcLevelMin();
    }
    return static_cast<unsigned char>(level);
}

}
}
}   // namespace ns_BGSMod_Template_Item_GetCalcLevelMin

// @f4 0x140050a90  shared/formcomponents/BGSMod_Template.cpp:246
namespace ns_BGSMod_Template_Item_GetCalcLevelMax {
// src: RTTI
class BGSKeyword;

namespace BGSMod {
namespace Template {

// src: PC_PDB_2019 BGSMod::Template::Item
class Item;

class Items {
public:
    char unk00[0x8];
    Item** pItems;
};

// src: PC_PDB_2019 BGSMod::Template::Item
class Item {
public:
    unsigned char GetCalcLevelMax() const;

    const Item* GetParent() const
    {
        if (pParentTemplate && usParent != 0xffff) {
            return pParentTemplate->pItems[usParent];
        }
        return 0;
    }

    char unk00[0x20];
    Items* pParentTemplate;
    BGSKeyword** pNameKeywordA;
    unsigned short usParent;
    unsigned char cLevelMin;
    unsigned char cLevelMax;
    unsigned char cKeywords;
    unsigned char cTierStartLevel;
    unsigned char cAltLevelsPerTier;
    bool bDefault : 1;
    bool bFullNameEditorOnly : 1;
};

// src: PC_PDB_2019 0x140050a90
unsigned char Item::GetCalcLevelMax() const
{
    int level;
    if (cLevelMax) {
        level = cLevelMax;
    } else {
        const Item* parent = GetParent();
        if (!parent) {
            return 0;
        }
        level = parent->GetCalcLevelMax();
    }
    return static_cast<unsigned char>(level);
}

}
}
}   // namespace ns_BGSMod_Template_Item_GetCalcLevelMax

// @f4 0x140050ae0  shared/formcomponents/BGSMod_Template.cpp:256
namespace ns_BGSMod_Template_Item_CheckLevel {
class BGSKeyword;

// src: RTTI; BSFixedString stores the display name.
class TESFullName : public BaseFormComponent {
    BSFixedString fullName;
};

namespace BGSMod {

// src: RTTI; the container stores the mod data and its owning form.
class Container {
    struct Data;
    Data* modData;
    TESForm* owner;
};

namespace Template {

class Item;

// src: reasoned names for the owning form and the template item table.
class Items {
public:
    TESForm* owner;
    Item** pItemA;
};

// src: PC_PDB_2019 0x140050ae0
class Item : public TESFullName, public Container {
public:
    bool CheckLevel(unsigned char aucTestLevel) const;
    unsigned char GetCalcLevelMin() const; // src: PC_PDB_2019 0x140050a40
    unsigned char GetCalcLevelMax() const; // src: PC_PDB_2019 0x140050a90

private:
    Items* pParentTemplate;
    BGSKeyword** pNameKeywordA;
    unsigned short usParent;
    unsigned char cLevelMin;
    unsigned char cLevelMax;
    unsigned char cKeywords;
    unsigned char cTierStartLevel;
    unsigned char cAltLevelsPerTier;
    bool bDefault : 1;
    bool bFullNameEditorOnly : 1;
};

// src: PC_PDB_2019 0x140050ae0
bool Item::CheckLevel(unsigned char aucTestLevel) const
{
    bool passesLevel = true;
    if (aucTestLevel != 0) {
        const unsigned short noParent = 0xFFFF; // src: reasoned name for the invalid parent index.
        unsigned char minLevel = cLevelMin;
        if (minLevel == 0) {
            const Item* parent = pParentTemplate && usParent != noParent
                ? pParentTemplate->pItemA[usParent]
                : nullptr;
            minLevel = parent ? parent->GetCalcLevelMin() : 0;
        }

        unsigned char maxLevel = cLevelMax;
        if (maxLevel == 0) {
            const Item* parent = pParentTemplate && usParent != noParent
                ? pParentTemplate->pItemA[usParent]
                : nullptr;
            maxLevel = parent ? parent->GetCalcLevelMax() : 0;
        }

        if (maxLevel != 0) {
            passesLevel = aucTestLevel <= maxLevel;
        }
        if (passesLevel && minLevel != 0) {
            passesLevel = aucTestLevel >= minLevel;
        }
    }
    return passesLevel;
}

}
}
}   // namespace ns_BGSMod_Template_Item_CheckLevel

// @f4 0x140050bd0  shared/formcomponents/BGSMod_Template.cpp:141
// Looks up an element by index; null for a missing table or the sentinel index. // src: reasoned name

struct EntryTable {
    void* unused;
    void** entries;
};

void* LookupElement(void* self)
{
    void* result = 0;
    EntryTable* table = *(EntryTable**)((char*)self + 0x20);
    if (table) {
        unsigned short index = *(unsigned short*)((char*)self + 0x30);
        if (index != 0xffff)
            result = table->entries[index];
    }
    return result;
}

// @f4 0x140050c00  shared/formcomponents/BGSMod_Template.cpp:149
struct Node;
struct NodeTable
{
    uint64_t capacity;
    Node** entries;
};

struct Node
{
    void* dispatch;
    uint32_t references;
    const char* name;
    void* parentObject;
    NodeTable* ancestors;
    uint64_t flags;
    uint16_t parentIndex;

    Node* Parent() const
    {
        NodeTable* table = ancestors;
        Node* parent;
        if (table && parentIndex != 0xffff)
            parent = table->entries[parentIndex];
        else
            parent = 0;
        return parent;
    }
};

bool BGSMod_Template_Item_IsDescendantOf(const Node* node, const Node* ancestor)
{
    bool found = false;
    Node* parent = node->Parent();
    while (parent && !found)
    {
        if (ancestor == parent)
            found = true;
        else
            parent = parent->Parent();
    }
    return found;
}

// @f4 0x140050c80  shared/formcomponents/BGSMod_Template.cpp:169
namespace ns_BGSMod_Template_Item_Set {
struct Sub
{
    char pad[0x10];
};

struct Data
{
    char pad0[0x20];
    uint8_t b20;
    uint8_t pad21;
    uint8_t b22;
    uint8_t pad23;
    uint16_t w24;
    uint8_t b26;
    uint8_t b27;
    uint8_t pad28;
    uint8_t b29;
    uint8_t b2a;
};

struct Item
{
    char pad0[0x10];
    Sub sub;
    char pad20[0x30 - 0x20];
    uint16_t w30;
    uint8_t b32;
    uint8_t b33;
    uint8_t pad34;
    uint8_t b35;
    uint8_t b36;
    uint8_t flag0 : 1;
    uint8_t flag1 : 1;

    void BGSMod_Template_Item_Set(Data* src);
};

void BGSMod_Container_Set(Sub* sub);
void BGSMod_Template_Item_SetName(Item* dst, Data* src);

void Item::BGSMod_Template_Item_Set(Data* arData)
{
    BGSMod_Container_Set(&sub);
    BGSMod_Template_Item_SetName(this, arData);
    b32 = arData->b20;
    b33 = arData->b22;
    w30 = arData->w24;
    b35 = arData->b26;
    b36 = arData->b27;
    flag1 = arData->b2a;
    flag0 = arData->b29;
}
}   // namespace ns_BGSMod_Template_Item_Set

// @f4 0x140050d00  shared/formcomponents/BGSMod_Template.cpp:355
namespace ns_BGSMod_Template_Item_Load {
// src: PC_PDB_2019 0x140050d00
// Shared/FormComponents/BGSMod_Template.cpp


namespace BSStreamer
{
class ScrapStreamer;
}

namespace BGSMod
{
namespace Template
{
class Items;
}

class Container
{
public:
    struct Data
    {
        void* pUnk00;               // 0x00
        void* pUnk08;               // 0x08
        unsigned int uiUnk10;       // 0x10
        unsigned int uiUnk14;       // 0x14

        Data()
        {
            pUnk00 = 0;
            pUnk08 = 0;
            uiUnk10 = 0;
            uiUnk14 = 0;
        }
    };

    void Set(const Data& arData);

protected:
    void LoadMods(BSStreamer::ScrapStreamer& arStream);

public:
    void* pUnk00;                   // 0x00
    void* pUnk08;                   // 0x08
};
} // namespace BGSMod

class TESFullName
{
public:
    void* pUnk00;                   // 0x00
    const char* pName;              // 0x08
};

struct FORM
{
    unsigned int uiType;            // 0x00
    unsigned int uiSize;            // 0x04
    unsigned int uiFlags;           // 0x08
    unsigned int uiFormID;          // 0x0c
    unsigned int uiVersionControl;  // 0x10
    unsigned short usVersion;       // 0x14
    unsigned short usUnknown;       // 0x16
};

struct TESFileMap
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
    unsigned int unk0c;
    unsigned int unk10;
    unsigned int unk14;
    unsigned int unk18;
    unsigned int unk1c;
    unsigned int unk20;
    unsigned int unk24;
    unsigned int unk28;
    unsigned int unk2c;
};

class BSFile;
class TESObjectCELL;
class TESFile
{
public:
    unsigned int m_lastError;           // 0x000
    TESFile* pThreadSafeParent;         // 0x008
    TESFileMap ThreadSafeFileMap;       // 0x010
    void* spPageCache;                  // 0x040
    BSFile* m_pLockedFile;                // 0x048
    BSFile* m_pFile;                      // 0x050
    void* pFormUserDataBitArray;        // 0x058
    void* pFormVersionBitArray;         // 0x060
    void* pFormIDBitArray;              // 0x068
    char m_Filename[260];               // 0x070
    char m_Path[260];                   // 0x174
    char* m_pBuffer;                    // 0x278
    unsigned int m_uiBufferAllocSize;   // 0x280
    unsigned int m_firstCellOffset;     // 0x284
    unsigned int m_currCellOffset;      // 0x288
    unsigned int unk28c;                // 0x28c
    TESObjectCELL* m_pCurrCell;                  // 0x290
    unsigned int m_currRefOffset;       // 0x298
    FORM m_currentform;                 // 0x29c
    unsigned int m_currentchunkID;      // 0x2b4
    unsigned int m_actualChunkSize;     // 0x2b8
};

namespace BSStreamer
{
class ScrapStreamer
{
public:
    unsigned long long pBuffer;     // 0x00
    unsigned int uiSize;            // 0x08
    unsigned int uiUnk0C;           // 0x0c
    unsigned char* pCursor;         // 0x10
    unsigned short usVersion;       // 0x18
    unsigned short usUnk1A;         // 0x1a
    unsigned int uiUnk1C;           // 0x1c
};
} // namespace BSStreamer

namespace BGSMod
{
namespace Template
{
class Item : public TESFullName, public BGSMod::Container
{
public:
    struct Data : Container::Data
    {
        BGSKeyword** pNameKeywordA;         // 0x18
        unsigned short usLevelMin;          // 0x20
        unsigned short usLevelMax;          // 0x22
        unsigned short usParent;            // 0x24
        unsigned char cTierStartLevel;      // 0x26
        unsigned char cAltLevelsPerTier;    // 0x27
        unsigned char cKeywords;            // 0x28
        bool bDefault;                      // 0x29
        bool bFullNameEditorOnly;           // 0x2a

        Data()
        {
            pNameKeywordA = 0;
            usLevelMin = 0;
            usLevelMax = 0;
            usParent = 0xffff;
            cTierStartLevel = 0;
            cAltLevelsPerTier = 0;
            cKeywords = 0;
            bDefault = false;
            bFullNameEditorOnly = false;
        }
    };

    Items* pParentTemplate;             // 0x20
    BGSKeyword** pNameKeywordA;         // 0x28
    unsigned short usParent;            // 0x30
    unsigned char cLevelMin;            // 0x32
    unsigned char cLevelMax;            // 0x33
    unsigned char cKeywords;            // 0x34
    unsigned char cTierStartLevel;      // 0x35
    unsigned char cAltLevelsPerTier;    // 0x36
    bool bDefault : 1;                  // 0x37
    bool bFullNameEditorOnly : 1;       // 0x37

protected:
    void Load(TESFile* apFile);
};
} // namespace Template
} // namespace BGSMod

extern "C"
{
    int TESFile_GetTESChunk(TESFile* pFile);
    bool TESFile_NextChunk(TESFile* pFile);
    bool TESFile_GetChunkData_uint(TESFile* pFile, void* pData, unsigned int uiSize);
    void TESFullName_LoadFullNameChunk(void* pFullName, TESFile* pFile);
    void BGSMod_Template_Item_Data_Load(void* pData, BSStreamer::ScrapStreamer* pStream);
    void BGSMod_Container_Set(void* pContainer, const void* pData);
    void BGSMod_Container_LoadMods(void* pContainer, BSStreamer::ScrapStreamer* pStream);
    void BSStreamer_ScrapAllocator_Allocate(BSStreamer::ScrapStreamer* pStream);
    void BSStreamer_ScrapAllocator_Free(BSStreamer::ScrapStreamer* pStream);
    void MemoryManager_UpdateInitState(char* cbuffer, unsigned int* fence);
    void MemoryManager_Deallocate(char* cbuffer, void* pBlock, bool abUnk);
    extern unsigned int MemoryManager_Instance_uiinitFence;
    extern char MemoryManager_Instance_cbuffer[];
}

void BGSMod::Template::Item::Load(TESFile* apFile)
{
    unsigned int uiChunk = (unsigned int)TESFile_GetTESChunk(apFile);
    Data data;

    if (uiChunk == 0x4d54424f)
    {
        TESFile_GetChunkData_uint(apFile, &data.uiUnk10, 8);
        TESFile_NextChunk(apFile);
        uiChunk = (unsigned int)TESFile_GetTESChunk(apFile);
    }

    if ((unsigned int)TESFile_GetTESChunk(apFile) == 0x4654424f)
    {
        TESFile_NextChunk(apFile);
        data.bFullNameEditorOnly = true;
        uiChunk = (unsigned int)TESFile_GetTESChunk(apFile);
    }

    if (uiChunk == 0x4c4c5546)
    {
        TESFullName_LoadFullNameChunk(this, apFile);
        TESFile_NextChunk(apFile);
        TESFile_GetTESChunk(apFile);
    }

    BSStreamer::ScrapStreamer stream;
    stream.uiSize = apFile->m_actualChunkSize;
    BSStreamer_ScrapAllocator_Allocate(&stream);
    stream.pCursor = (unsigned char*)stream.pBuffer;
    stream.usVersion = apFile->m_currentform.usVersion;
    TESFile_GetChunkData_uint(apFile, stream.pCursor, stream.uiSize);

    BGSMod_Template_Item_Data_Load(&data, &stream);
    BGSMod::Container::Set(data);

    BGSKeyword** pOldKeywords = pNameKeywordA;
    cKeywords = 0;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, pOldKeywords, false);
    pNameKeywordA = 0;

    if (data.cKeywords)
    {
        cKeywords = data.cKeywords;
        data.cKeywords = 0;
        pNameKeywordA = data.pNameKeywordA;
        data.pNameKeywordA = 0;
    }

    cLevelMin = (unsigned char)data.usLevelMin;
    cLevelMax = (unsigned char)data.usLevelMax;
    usParent = data.usParent;
    cTierStartLevel = data.cTierStartLevel;
    cAltLevelsPerTier = data.cAltLevelsPerTier;
    bDefault = data.bDefault;
    bFullNameEditorOnly = data.bFullNameEditorOnly;

    BGSMod::Container::LoadMods(stream);

    if (apFile->m_currentform.usVersion < 0x3e)
        bDefault = false;

    TESFile_NextChunk(apFile);
    BSStreamer_ScrapAllocator_Free(&stream);
}
}   // namespace ns_BGSMod_Template_Item_Load

// @f4 0x140050ef0  shared/formcomponents/BGSMod_Template.cpp:531
namespace ns_BGSMod_Template_Item_Init {
class TESFile;


class TESForm : public BaseFormComponent
{
public:
    TESFile* GetFile(int aiIndex);
    static void AddCompileIndex(unsigned int& aruiFormID, TESFile* apFile);
    static TESForm* GetFormByNumericID(unsigned int auiFormID);

    TESFileContainer SourceFiles;
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};



class TESFullName : public BaseFormComponent
{
public:
    BGSLocalizedString cFullName;
};


namespace BGSMod
{
    class Container : public BSTDataBuffer<2, BSDataBufferHeapAllocator>
    {
    protected:
        void Init(TESForm* apOwner);
    };

    namespace Template
    {
        class Item;

        class Items : public BaseFormComponent
        {
        public:
            Item** ppItemA;  // array data; meaning guessed
        };

        class Item : public TESFullName, public Container
        {
        public:
            Item* GetParentItem() const
            {
                if (pParentTemplate && usParent != 0xffff)
                    return pParentTemplate->ppItemA[usParent];
                return 0;
            }

            unsigned char GetCalcLevelMin() const
            {
                return !cLevelMin ? (GetParentItem() ? GetParentItem()->GetCalcLevelMin() : 0) : cLevelMin;
            }

            unsigned char GetCalcLevelMax() const
            {
                return !cLevelMax ? (GetParentItem() ? GetParentItem()->GetCalcLevelMax() : 0) : cLevelMax;
            }

        protected:
            void Init(TESForm* apOwner);

        public:
            Items* pParentTemplate;
            BGSKeyword** pNameKeywordA;
            unsigned short usParent;
            unsigned char cLevelMin;
            unsigned char cLevelMax;
            unsigned char cKeywords;
            unsigned char cTierStartLevel;
            unsigned char cAltLevelsPerTier;
            bool bDefault : 1;
            bool bFullNameEditorOnly : 1;
        };
    }
}

// src: PC_PDB_2019 0x140050ef0
void BGSMod::Template::Item::Init(TESForm* apOwner)
{
    Container::Init(apOwner);
    cLevelMin = GetCalcLevelMin();
    cLevelMax = GetCalcLevelMax();

    // Keyword slots hold form IDs until the owner is resolved.
    for (unsigned int i = 0; i < cKeywords; ++i)
    {
        BGSKeyword*& rpKeyword = pNameKeywordA[i];
        unsigned int uitempInt = static_cast<unsigned int>(reinterpret_cast<uintptr_t>(rpKeyword));
        if (uitempInt && apOwner)
        {
            TESForm::AddCompileIndex(uitempInt, apOwner->GetFile(-1));
            rpKeyword = dynamic_cast<BGSKeyword*>(TESForm::GetFormByNumericID(uitempInt));
        }
    }
}
}   // namespace ns_BGSMod_Template_Item_Init

// @f4 0x1400510c0  shared/formcomponents/BGSMod_Template.cpp:57
namespace ns_BGSMod_Template_Items_ClearDataComponent {
class Item {
public:
    virtual ~Item();
};

struct ItemIter {
    Item** cur;
    bool operator!=(const ItemIter& other) const { return cur != other.cur; }
    ItemIter& operator++() { ++cur; return *this; }
    Item*& operator*() const { return *cur; }
};

struct ItemArray : BSTArrayHeapAllocator, BSTArrayBase {
    ItemIter begin() { ItemIter i; i.cur = size == 0 ? 0 : (Item**)data; return i; }
    ItemIter end() { ItemIter i; i.cur = size == 0 ? 0 : (Item**)data + size; return i; }
};

struct Items {
    void* field00;
    ItemArray items;
};

void BGSMod_Template_Items_ClearDataComponent(Items* self)
{
    ItemArray* array = &self->items;
    ItemIter it = array->begin();
    ItemIter last = array->end();
    for (; it != last; ++it) {
        if (*it) {
            delete *it;
        }
    }
    if (array->data) {
        array->Deallocate();
        array->size = 0;
    }
}
}   // namespace ns_BGSMod_Template_Items_ClearDataComponent

// @f4 0x140051370  shared/formcomponents/BGSMod_Template.cpp:334
namespace ns_BGSMod_Template_Items_InitComponent {

struct BGSMod_Template_Item
{
    uint8_t pad00[0x30];
    uint16_t index;
};

void BGSMod_Template_Item_Init(BGSMod_Template_Item* item, TESForm* owner);

namespace BGSMod
{
namespace Template
{
class Items
{
public:
    BGSMod_Template_Item** ItemA;
    uint8_t pad10[8];
    uint32_t ItemACount;

    // src: PC_PDB_2019 0x140051370
    virtual void InitComponent(TESForm* apOwner);
};
}
}

void BGSMod::Template::Items::InitComponent(TESForm* apOwner)
{
    uint32_t count = ItemACount;
    uint32_t index = 0;
    if (count != 0)
    {
        uint16_t sentinel = 0xffff;
        do
        {
            uint16_t oldIndex = ItemA[index]->index;
            if (oldIndex != sentinel && (uint32_t)oldIndex >= count)
                ItemA[index]->index = sentinel;
            BGSMod_Template_Item_Init(ItemA[index], apOwner);
            count = ItemACount;
            ++index;
        } while (index < count);
    }
}
}   // namespace ns_BGSMod_Template_Items_InitComponent

// @f4 0x140051600  shared/formcomponents/BGSMod_Template.cpp:75
namespace ns_BGSMod_Template_Items_Add {
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* manager, int* state) throw();

class BSFixedString;
void BGSLocalizedString_ctor(BSFixedString*) throw();

class BSFixedString {
public:
    struct EmptyName {};
    BSFixedString(EmptyName) throw() { BGSLocalizedString_ctor(this); }
private:
    const char* data;
};

class TESFullName {
public:
    TESFullName() throw() : name(BSFixedString::EmptyName()) {}
    virtual const char* GetName();
private:
    BSFixedString name;
};

struct ItemData
{
    ItemData() throw()
    {
        field10 = 0;
        field18 = 0;
    }

    void* field10;              // 0x10
    uint32_t field18;           // 0x18
    char pad1c[4];
    void* field20;              // 0x20
    void* field28;              // 0x28
    char pad30[4];
    uint8_t field34;            // 0x34
    uint8_t pad35[2];
    uint8_t flags37;            // 0x37
};

namespace BGSMod
{
namespace Template
{

// src: RTTI (class name)
class Item : public TESFullName, public ItemData {
public:
    Item(void* arg) throw();

    static void* operator new(size_t size) throw()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return ((MemoryManager*)&MemoryManager_Instance_cbuffer)->Allocate(size, 0, false);
    }
    static void operator delete(void*) throw() {}
    virtual void v1();

    void Set(void* arg) throw();
};

Item::Item(void* arg) throw()
{
    field20 = 0;
    field28 = 0;
    flags37 &= 0xfc;
    field34 = 0;
    Set(arg);
}

}
}

struct ItemArray
{
    BSTArrayHeapAllocator allocator;    // 0x00
    BSTArrayBase base;                  // 0x10

    void Add(BGSMod::Template::Item* item)
    {
        uint32_t cap = allocator.capacity;
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
        uint32_t index = base.AddUninitialized(functor, cap, sizeof(void*));
        if (index != 0xffffffff)
            new ((BGSMod::Template::Item**)allocator.data + index) BGSMod::Template::Item*(item);
    }
};

struct Items
{
    void* unknown00;
    ItemArray items;          // 0x08

    BGSMod::Template::Item* BGSMod_Template_Items_Add(void* arg);
};

BGSMod::Template::Item* Items::BGSMod_Template_Items_Add(void* arData)
{
    BGSMod::Template::Item* item = new BGSMod::Template::Item(arData);
    item->field20 = this;
    items.Add(item);
    return item;
}
}   // namespace ns_BGSMod_Template_Items_Add

// @f4 0x140051be0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSMod_Template_lambda_3917b636_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_Streamer_RescheduleEntry_NiNode(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool BGSMod_Template_lambda_3917b636_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_NiNode(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_BGSMod_Template_lambda_3917b636_operator_call

// @f4 0x140051c30  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSMod_Template_lambda_4b841932_operator_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}

// @f4 0x140051cb0  shared/formcomponents/BGSMod_Template.cpp:59
class VisitedOwnedObject {
public:
    virtual ~VisitedOwnedObject();
};

// src: reasoned name; deletes the supplied object and returns the continue result.
int DeleteOwnedObjectVisitor(void* context, VisitedOwnedObject* object)
{
    (void)context;
    delete object;
    return 1;
}

// @f4 0x140051ce0  shared/formcomponents/BGSMod_Template.cpp:62
namespace ns_BGSMod_Template_lambda_d914c5b5_helper_func_cdecl {
class Item {
public:
    virtual ~Item();
};

// src: reasoned name; deletes the supplied object and returns the continue result.
int DeleteOwnedObjectAndContinue(Item* apItem)
{
    delete apItem;
    return BSContainer::Continue;
}
}   // namespace ns_BGSMod_Template_lambda_d914c5b5_helper_func_cdecl

// @f4 0x140051d40  shared/formcomponents/BGSMod_Template.cpp:202
namespace ns_BGSMod_Template_lambda_00bed3d4_operator_call {
struct StatusQueryContext { uint8_t* result; void* subject; };
class TESFileArray;
class TESForm {
public:
    virtual ~TESForm();
    TESFileArray* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
    bool HasQueryFlag() const { return ((formFlags >> 15) & 1) != 0; }
};
extern int INSTANCE_FILTER_GetKeywordChance(void* subject);

// src: reasoned name; updates the query result for a form carrying the relevant flag.
uint32_t EvaluateFlaggedFormQuery(StatusQueryContext* context, const TESForm* apKey)
{
    if (apKey && apKey->HasQueryFlag())
        *context->result = INSTANCE_FILTER_GetKeywordChance(context->subject) != 0;
    return *context->result != 0;
}
}   // namespace ns_BGSMod_Template_lambda_00bed3d4_operator_call

// @f4 0x140051db0  shared/formcomponents/BGSMod_Template.cpp:217
namespace ns_BGSMod_Template_lambda_28742b73_operator_call {
struct StatusQueryContext { uint8_t* result; void* subject; };
extern uint8_t BGSMod_Template_Item_HasNameKeyword(void* subject);

// src: reasoned name; updates the query when the object is present and the threshold is reached.
uint32_t EvaluateThresholdStatusQuery(StatusQueryContext* context, const void* apKey, uint32_t auiChance)
{
    if (apKey && auiChance >= 100)
        *context->result = BGSMod_Template_Item_HasNameKeyword(context->subject);
    return *context->result != 0;
}
}   // namespace ns_BGSMod_Template_lambda_28742b73_operator_call

// @f4 0x140051e10  shared/formcomponents/BGSMod_Template.cpp:838
// BGSMod_Template_lambda_65b5a54b_operator_call
// <lambda_65b5a54b8964b25f612e3b6b1459c04e>::operator()  // src: PDB 1.10.155

namespace BSRandom {
    unsigned int UnsignedInt(unsigned int upper);
}

struct ChoiceData {
    void* holder;
    unsigned int* values;
    void* reserved;
    union {
        unsigned int count;
        unsigned int countReload;
    };
};

struct ChoiceClosure {
    ChoiceData* data;
    void* reserved;
    unsigned int* result;
};

void BGSMod_Template_lambda_65b5a54b_operator_call(ChoiceClosure* self) {
    ChoiceData* data = self->data;
    if (self->data->count == 0) {
        *self->result = 0;
        return;
    }
    unsigned int index = BSRandom::UnsignedInt(data->countReload);
    *self->result = data->values[index];
}

// @f4 0x140051e80  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSMod_Template_lambda_eeafc5c1_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool BGSMod_Template_lambda_eeafc5c1_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_BGSMod_Template_lambda_eeafc5c1_operator_call

// @f4 0x140051f00  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSMod_Template_lambda_197e5cb6_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool BGSMod_Template_lambda_197e5cb6_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_BGSMod_Template_lambda_197e5cb6_operator_call

// @f4 0x140051f90  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSMod_Template_lambda_cbf8e69c_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSMod_Template_lambda_cbf8e69c_operator_call(void* context, ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_BGSMod_Template_lambda_cbf8e69c_operator_call

// @f4 0x140051fe0  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSMod_Template_lambda_cbf8e69c_helper_func_cdecl(ManagedObject* const& object)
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

// @f4 0x140052060  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSMod_Template_lambda_875ebd44_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool BGSMod_Template_lambda_875ebd44_operator_call(void*, void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSMod_Template_lambda_875ebd44_operator_call

// @f4 0x140052080  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSMod_Template_lambda_875ebd44_helper_func_cdecl {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool BGSMod_Template_lambda_875ebd44_helper_func_cdecl(void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSMod_Template_lambda_875ebd44_helper_func_cdecl

// @f4 0x140052110  bscore/BSTArray.h:700
namespace ns_BSTArray_ForEach_lambda_d914c5b5 {
class Item
{
public:
    virtual void unknown000(int value);
};

class ItemArray
{
public:
    bool empty() const { return count == 0; }
    Item** begin() const { return empty() ? 0 : data; }
    Item** end() const { return empty() ? 0 : data + count; }

    uint32_t BSTArray_ForEach_lambda_d914c5b5();

    Item** data;
    uint8_t unknown010[0x8];
    uint32_t count;
};

uint32_t ItemArray::BSTArray_ForEach_lambda_d914c5b5()
{
    for (Item* item : *this)
    {
        if (item != 0)
            item->unknown000(1);
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSTArray_ForEach_lambda_d914c5b5

// @f4 0x140052170  shared/formcomponents/TESLeveledList.h:70
namespace ns_INSTANCE_FILTER_ForEachKeywordChance_lambda_28742b73 {
class BGSKeyword;

namespace BGSMod
{
namespace Template
{
class Item
{
public:
    bool HasNameKeyword(BGSKeyword const* keyword) const;
};
}
}

struct KeywordEntry
{
    BGSKeyword const* keyword;
    uint32_t unknown008;
};

struct INSTANCE_FILTER
{
    uint8_t unknown000[0x10];
    KeywordEntry* KeywordChanceA_pBuffer;
    uint8_t unknown018[0x8];
    uint32_t KeywordChanceA_iSize;
};

struct MatchResult
{
    bool* found;
    BGSMod::Template::Item* item;
};

void INSTANCE_FILTER_ForEachKeywordChance_lambda_28742b73(INSTANCE_FILTER* list, MatchResult* arFunc)
{
    uint32_t index = 0;
    while (index < list->KeywordChanceA_iSize)
    {
        BGSKeyword const* keyword = list->KeywordChanceA_pBuffer[index].keyword;
        if (keyword && list->KeywordChanceA_pBuffer[index].unknown008 >= 100)
            *arFunc->found = arFunc->item->HasNameKeyword(keyword);
        if (!*arFunc->found)
            index = list->KeywordChanceA_iSize;
        ++index;
    }
}
}   // namespace ns_INSTANCE_FILTER_ForEachKeywordChance_lambda_28742b73

// @f4 0x1400521e0  shared/formcomponents/BGSMod_Template.h:174
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
namespace ns_BGSMod_Template_Item_ForNameKeyword_lambda_00bed3d4 {
#define BSTARRAYHEAP_SPECIAL_MEMBERS

// src: PDB 1.10.155 0x1400521e0 (function name and the parameters)
// src: PDB 1.10.155 (class, struct, member, method, enumerator and layout of the stand-in types; untouched ranges are gaps named by their offset)

// src: PDB 1.10.155 (enumeration BSContainer::ForEachResult)
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
        SkipChildren = 2
    };
}

// src: PDB 1.10.155 (class template over the kit's allocator and base: the index operator)
template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    T& operator[](unsigned int auiIndex) { return static_cast<T*>(this->QBuffer())[auiIndex]; }
    const T& operator[](unsigned int auiIndex) const { return this->QBuffer()[auiIndex]; }
};

// src: PDB 1.10.155 (base, member, the restricted-keyword test; the size, 0x28)
class BGSKeyword : public TESForm
{
public:
    bool QRestrictedKeyword() const { return ((iFormFlags >> 15) & 1) ? true : false; }

    BSFixedString cFormEditorID;  // 20
};

// src: PDB 1.10.155 (struct, members, GetKeywordChance with its parameter; the size, 0x28)
struct INSTANCE_FILTER
{
    unsigned int GetKeywordChance(BGSKeyword* apKeyword) const;

    unsigned int uiLevelOverride;      // 00
    unsigned char cTierStartLevel;     // 04
    unsigned char cAltLevelsPerTier;   // 05
    bool bEpic;                        // 06
    unsigned char unknown007;          // 07
    uint8_t unknown008[0x20];          // 08
};

// src: PDB 1.10.155 (base, virtual slots 7 and 8, member; the size, 0x10)
class TESFullName : public BaseFormComponent
{
public:
    virtual unsigned int GetFullNameLength() const;
    virtual const char* GetFullName() const;

    uint8_t unknown008[0x8];  // 08
};

class lambda_00bed3d4bc4d503c5df92f8c14dfc872;

namespace BGSMod
{
    // src: PDB 1.10.155 (the BSTDataBuffer<2, BSDataBufferHeapAllocator> base's members; the size, 0x10)
    class Container
    {
    public:
        void* pBuffer;             // 00
        unsigned int uiSize;       // 08
        uint8_t unknown00c[0x4];   // 0c
    };

    namespace Template
    {
        class Items;

        // src: PDB 1.10.155 (bases, the destructor, GetParentItem, members at their offsets; the size, 0x38)
        class Item : public TESFullName, public Container
        {
        public:
            virtual ~Item();

            Item* GetParentItem() const;

            // BGSMod::Template::Item::ForNameKeyword<<lambda_00bed3d4bc4d503c5df92f8c14dfc872> > (src: PDB 1.10.155 0x1400521e0): the
            // shared map has no name for this template instance, so it is reached through its placeholder.
            void ForNameKeyword(lambda_00bed3d4bc4d503c5df92f8c14dfc872 aFunctor, bool abRecurse) const;

            Items* pParentTemplate;         // 20
            BGSKeyword** pNameKeywordA;     // 28
            unsigned short usParent;        // 30
            unsigned char cLevelMin;        // 32
            unsigned char cLevelMax;        // 33
            unsigned char cKeywords;        // 34
            unsigned char cTierStartLevel;  // 35
            unsigned char cAltLevelsPerTier;  // 36
            bool bDefault : 1;              // 37 bit 0
            bool bFullNameEditorOnly : 1;   // 37 bit 1
        };

        // src: PDB 1.10.155 (base, member; the size, 0x20)
        class Items : public BaseFormComponent
        {
        public:
            BSTArray<Item*, BSTArrayHeapAllocator> ItemA;  // 08
        };
    }
}

// The lambda of this function, written out as the closure the compiler generates (its captures and its call operator), because the checker binds only placeholders.
// The function is BGSMod::Template::Item::PassesFilter. It records whether the keyword passes the filter and stops the iteration when it does not.
// src: PDB 1.10.155 (the closure's captures and its call operator with its parameter)
class lambda_00bed3d4bc4d503c5df92f8c14dfc872
{
public:
    lambda_00bed3d4bc4d503c5df92f8c14dfc872(bool& _Bpasses, const INSTANCE_FILTER& _ArFilter) : bpasses(_Bpasses), arFilter(_ArFilter) {}

    BSContainer::ForEachResult operator()(BGSKeyword* apKey) const
    {
        if (apKey && apKey->QRestrictedKeyword())
            bpasses = arFilter.GetKeywordChance(apKey) != 0;
        return bpasses ? BSContainer::Continue : BSContainer::Stop;
    }

    bool& bpasses;                      // 00
    const INSTANCE_FILTER& arFilter;    // 08
};

// src: PC_PDB_2019 0x140050bd0
inline BGSMod::Template::Item* BGSMod::Template::Item::GetParentItem() const
{
    if (pParentTemplate && usParent != 0xffff)
        return pParentTemplate->ItemA[usParent];
    return 0;
}

// src: PDB 1.10.155 0x1400521e0
void BGSMod::Template::Item::ForNameKeyword(lambda_00bed3d4bc4d503c5df92f8c14dfc872 aFunctor, bool abRecurse) const
{
    if (cKeywords)  // Q14: a redundant test of the key count (the loop below already ends at zero), kept for the bytes; without it the target DIFFERS (measured)
    {
        for (unsigned int uiKeyword = 0; uiKeyword < cKeywords; ++uiKeyword)
        {
            if (aFunctor(pNameKeywordA[uiKeyword]) != BSContainer::Continue)
                return;
        }
    }

    Item* pParentItem = 0;
    if (abRecurse)
    {
        pParentItem = abRecurse ? GetParentItem() : 0;  // Q14: abRecurse is already known here, tested again for the bytes; without it the target DIFFERS (measured)
        if (pParentItem)
            pParentItem->ForNameKeyword(aFunctor, abRecurse);
    }
}
}   // namespace ns_BGSMod_Template_Item_ForNameKeyword_lambda_00bed3d4
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")

// @f4 0x1400522d0  bscore/bstarrayalg.inl:487
struct ScrapArrayStorage { void* heap; void* data; uint32_t capacity; };
struct ScrapValueArray { ScrapArrayStorage allocator; BSTArrayBase elements; };
extern uint32_t BSRandom_UnsignedInt_uint(uint32_t count);

// src: reasoned name; returns a randomly selected value slot from the array.
uint32_t* ChooseScrapValueSlot(ScrapValueArray* array)
{
    uint32_t index = BSRandom_UnsignedInt_uint(array->elements.size);
    return static_cast<uint32_t*>(array->allocator.data) + index;
}

// @f4 0x140052320  bssystem/BSBasicStreamer.h:124
namespace ns_BSStreamer_BaseT_BSStreamer_ScrapAllocator_ctor {
struct ManagedBufferCursor {
    BSTArrayHeapAllocator storage;
    void* cursor;
    uint16_t state;
};
extern void BSStreamer_ScrapAllocator_Allocate(BSTArrayHeapAllocator* storage);

// src: reasoned name; allocates a buffer and starts its cursor at the beginning.
ManagedBufferCursor* InitializeManagedBufferCursor(ManagedBufferCursor* buffer, uint32_t auiSize)
{
    buffer->storage.capacity = auiSize;
    BSStreamer_ScrapAllocator_Allocate(&buffer->storage);
    buffer->state = 0;
    buffer->cursor = buffer->storage.data;
    return buffer;
}
}   // namespace ns_BSStreamer_BaseT_BSStreamer_ScrapAllocator_ctor

// @f4 0x140052390  shared/formcomponents/BGSMod_Template.h:142
namespace ns_BGSMod_Template_Item_ctor_Data_2 {

class BGSLocalizedString {
public:
    BGSLocalizedString();
    uint64_t data;
};

class TESFullName {
public:
    virtual void Init();
    BGSLocalizedString fullName;
};

namespace BGSMod {

class Container {
public:
    struct Data {
        uint64_t field00;
        uint64_t field08;
        uint64_t field10;
    };

    Container()
        : pData(0)
        , uiDataSize(0)
    {}

    void* pData;
    uint32_t uiDataSize;
};

namespace Template {

class Items;

class Item : public TESFullName, public Container {
public:
    struct Data : public Container::Data {
        BGSKeyword** pNameKeywordA;
        unsigned short usLevelMin;
        unsigned short usLevelMax;
        unsigned short usParent;
        unsigned char cTierStartLevel;
        unsigned char cAltLevelsPerTier;
        unsigned char cKeywords;
        bool bDefault;
        bool bFullNameEditorOnly;
    };

    Item(Data& arData);
    void Set(Data& arData);

    Items* pParentTemplate;
    BGSKeyword** pNameKeywordA;
    unsigned short usParent;
    unsigned char cLevelMin;
    unsigned char cLevelMax;
    unsigned char cKeywords;
    unsigned char cTierStartLevel;
    unsigned char cAltLevelsPerTier;
    bool bDefault : 1;
    bool bFullNameEditorOnly : 1;
};

} // namespace Template
} // namespace BGSMod

// src: PC_PDB_2019 0x140052390
BGSMod::Template::Item::Item(BGSMod::Template::Item::Data& arData)
    : pParentTemplate(0)
    , pNameKeywordA(0)
    , cKeywords(0)
    , bDefault(false)
    , bFullNameEditorOnly(false)
{
    Set(arData);
}
}   // namespace ns_BGSMod_Template_Item_ctor_Data_2

// @f4 0x1400523f0  shared/formcomponents/BGSMod_Template.h:135
namespace ns_BGSMod_Template_Item_ctor {
class BGSLocalizedString { public: BGSLocalizedString(); unsigned long long unk00; };
class TESFullName { public: TESFullName() {} virtual ~TESFullName() {} BGSLocalizedString fullName; };
namespace BGSMod
{
    class Container { public: Container() : pAttachments(0), uiCount(0) {} void* pAttachments; unsigned int uiCount; };
    namespace Template
    {
        class Items;
        class BGSKeyword;
        class Item : public TESFullName, public Container
        {
        public:
            Item();
            virtual ~Item() {}
            Items* pParentTemplate;
            BGSKeyword** pNameKeywordA;
            unsigned short usParent;
            unsigned char cLevelMin;
            unsigned char cLevelMax;
            unsigned char cKeywords;
            unsigned char cTierStartLevel;
            unsigned char cAltLevelsPerTier;
            bool bDefault : 1;
            bool bFullNameEditorOnly : 1;
        };
        // src: PC_PDB_2019 0x1400523f0
        Item::Item()
        {
            pParentTemplate = 0;
            pNameKeywordA = 0;
            usParent = 0xffff;
            cLevelMin = 0;
            cLevelMax = 0;
            cKeywords = 0;
            cTierStartLevel = 0;
            cAltLevelsPerTier = 0;
            bDefault = false;
            bFullNameEditorOnly = false;
        }
    }
}
}   // namespace ns_BGSMod_Template_Item_ctor

// @f4 0x140052450  bssystem/BSBasicStreamer.h:81
namespace ns_BSStreamer_ScrapAllocator_ctor {
struct ManagedByteBuffer { BSTArrayHeapAllocator storage; };
extern void BSStreamer_ScrapAllocator_Allocate(BSTArrayHeapAllocator* storage);

// src: reasoned name; allocates the requested number of buffer bytes.
ManagedByteBuffer* InitializeSizedManagedBuffer(ManagedByteBuffer* buffer, uint32_t auiSize)
{
    buffer->storage.capacity = auiSize;
    BSStreamer_ScrapAllocator_Allocate(&buffer->storage);
    return buffer;
}
}   // namespace ns_BSStreamer_ScrapAllocator_ctor

// @f4 0x140052470  bssystem/BSBasicStreamer.h:313
namespace ns_BSStreamer_ScrapStreamer_ctor {
struct ScrapStreamer {
    BSTArrayHeapAllocator storage;
    void* pLoc;
    uint16_t usVersion;
};
extern void BSStreamer_ScrapAllocator_Allocate(BSTArrayHeapAllocator* storage);

// Allocates this buffer specialization and resets its cursor and state.
ScrapStreamer* BSStreamer_ScrapStreamer_ctor(ScrapStreamer* buffer, uint32_t auiSize)
{
    buffer->storage.capacity = auiSize;
    BSStreamer_ScrapAllocator_Allocate(&buffer->storage);
    buffer->usVersion = 0;
    buffer->pLoc = buffer->storage.data;
    return buffer;
}
}   // namespace ns_BSStreamer_ScrapStreamer_ctor

// @f4 0x1400524a0
extern void BGSLocalizedString_ctor(BSFixedStringCS* string);
class TESFullName {
public:
    TESFullName();
    virtual ~TESFullName();
    BSFixedStringCS fullName;
};

// src: RTTI for TESFullName; initializes its full-name string.
TESFullName::TESFullName()
{
    BGSLocalizedString_ctor(&fullName);
}

// @f4 0x1400524d0  bscore/BSTArray.inl:155
namespace ns_BSTArray_BGSMod_Template_Item_BSTArrayHeapAllocator_dtor {
struct BGSMod_Template_Item;  // BGSMod::Template::Item
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BGSMod::Template::Item*, BSTArrayHeapAllocator>
struct BGSMod_Template_ItemPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BGSMod_Template_Item_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BGSMod_Template_ItemPtrArray::BSTArray_BGSMod_Template_Item_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BGSMod_Template_Item_BSTArrayHeapAllocator_dtor

// @f4 0x140052570  shared/formcomponents/BGSMod_Template.h:151
namespace ns_BGSMod_Template_Item_dtor {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

extern const void* BGSMod_Template_Item_vftable[];   // BGSMod::Template::Item vtable
extern const void* BaseFormComponent_vftable[];   // BaseFormComponent vtable

// Heap array member: data pointer and count.
struct ItemArray {
    void* data;       // 0x00
    uint32_t size;    // 0x08
};

void BSTDataBuffer_2_BSDataBufferHeapAllocator_FreeBuffer(ItemArray* array);   // ItemArray destructor
void BSFixedStringCS_dtor(void* text);         // string member destructor

// Object template item.  src: RTTI (BGSMod::Template::Item)
struct Item {
    const void* const* vtable;   // 0x00
    void* name;                  // 0x08
    ItemArray entries;           // 0x10
    void* unk20;                 // 0x20
    void* buffer;                // 0x28
    uint32_t unk30;              // 0x30
    bool bufferUsed;             // 0x34

    void BGSMod_Template_Item_dtor();
};

// Destructor body: frees the buffer, destroys the members, restores the base vtable.
void Item::BGSMod_Template_Item_dtor()
{
    vtable = BGSMod_Template_Item_vftable;
    void* memory = buffer;
    bufferUsed = false;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Instance_cbuffer.Deallocate(memory, false);
    buffer = 0;
    BSTDataBuffer_2_BSDataBufferHeapAllocator_FreeBuffer(&entries);
    BSFixedStringCS_dtor(&name);
    vtable = BaseFormComponent_vftable;
}
}   // namespace ns_BGSMod_Template_Item_dtor

// @f4 0x140052610
namespace ns_TESFullName_dtor {
struct BSFixedStringCS;
extern void BSFixedStringCS_dtor(BSFixedStringCS* string);
struct BSFixedStringCS {
    const char* data;
    ~BSFixedStringCS() { BSFixedStringCS_dtor(this); }
};
class BaseFormComponent {
public:
    virtual ~BaseFormComponent() {}
};
class TESFullName : public BaseFormComponent {
public:
    virtual ~TESFullName();
    BSFixedStringCS fullName;
};

// src: reasoned name; destroys the full-name storage and its base component.
void DestroyFullNameStorage(TESFullName* object)
{
    object->fullName.BSFixedStringCS::~BSFixedStringCS();
    object->BaseFormComponent::~BaseFormComponent();
}
}   // namespace ns_TESFullName_dtor

// @f4 0x140052690
namespace ns_BGSMod_Template_Item_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void BGSMod_Template_Item_dtor(void* object);

void* BGSMod_Template_Item_scalar_deleting_dtor(void* object, unsigned int flags)
{
    BGSMod_Template_Item_dtor(object);
    if (flags & 1u) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_BGSMod_Template_Item_scalar_deleting_dtor

// @f4 0x1400526f0
namespace ns_BGSMod_Template_Items_scalar_deleting_dtor {
// BGSMod::Template::Items::`scalar deleting destructor'  // src: PDB 1.10.155

// BGSMod::Template::Items vftable  // src: RTTI
extern const unsigned char BGSMod_Template_Items_vftable[];
// BaseFormComponent vftable  // src: RTTI
extern const unsigned char BaseFormComponent_vftable[];
// MemoryManager::Instance cbuffer and init fence  // src: PDB 1.10.155
extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;

// BGSMod::Template::Items::ClearDataComponent  // src: PDB 1.10.155
extern void BGSMod_Template_Items_ClearDataComponent(void* self);
// BSTArrayHeapAllocator::Deallocate  // src: PDB 1.10.155
extern void BSTArrayHeapAllocator_Deallocate(void* self);
// BSTArrayBase::~BSTArrayBase  // src: PDB 1.10.155
extern void BSTArrayBase_dtor(void* self);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: PDB 1.10.155
extern void BSTArrayHeapAllocator_dtor(void* self);
// MemoryManager::UpdateInitState  // src: PDB 1.10.155
extern void MemoryManager_UpdateInitState(unsigned char* buffer, unsigned* fence);
// MemoryManager::Deallocate  // src: PDB 1.10.155
extern void MemoryManager_Deallocate(unsigned char* buffer, void* block, bool release);

// Heap block and element count of BGSMod::Template::Items::ItemA.  // src: PDB 1.10.155
struct ItemAData {
    void* pBuffer;      // 0x00 (abs 0x08)
    uint32_t capacity;  // 0x08 (abs 0x10)
    uint32_t padding;   // 0x0c (abs 0x14)
    uint32_t iSize;     // 0x10 (abs 0x18)
};

// BGSMod::Template::Items  // src: PDB 1.10.155
struct Items {
    const unsigned char* vftable; // 0x00
    ItemAData ItemA;              // 0x08
};

Items* BGSMod_Template_Items_scalar_deleting_dtor(Items* self, int flags)
{
    self->vftable = BGSMod_Template_Items_vftable;
    BGSMod_Template_Items_ClearDataComponent(self);
    if (self->ItemA.pBuffer != nullptr) {
        BSTArrayHeapAllocator_Deallocate(&self->ItemA);
        self->ItemA.iSize = 0;
    }
    BSTArrayBase_dtor((char*)&self->ItemA + 0x10);
    BSTArrayHeapAllocator_dtor(&self->ItemA);
    self->vftable = BaseFormComponent_vftable;
    if ((flags & 1) != 0) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, self, false);
    }
    return self;
}
}   // namespace ns_BGSMod_Template_Items_scalar_deleting_dtor

// @f4 0x140052790
extern "C" {
    void BSFixedStringCS_dtor(void* p);
    extern void* BaseFormComponent_vftable;
    extern int MemoryManager_Instance_uiinitFence;
    extern char MemoryManager_Instance_cbuffer;
    void MemoryManager_UpdateInitState(void* a, void* b);
    void MemoryManager_Deallocate(void* a, void* b, int c);
}

struct Obj { void* vtbl; };

Obj* TESFullName_scalar_deleting_dtor(Obj* self, uint32_t b)
{
    BSFixedStringCS_dtor((char*)self + 8);
    self->vtbl = &BaseFormComponent_vftable;
    if (b & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, 0);
    }
    return self;
}

// @f4 0x140052800  bscore/BSTArray.inl:584
namespace ns_BSTArray_BGSMod_Template_Item_BSTArrayHeapAllocator_Add {
struct BGSMod_Template_Item;  // BGSMod::Template::Item

// BSTArray<BGSMod::Template::Item*, BSTArrayHeapAllocator>
struct BGSMod_Template_ItemPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_BGSMod_Template_Item_BSTArrayHeapAllocator_Add(BGSMod_Template_Item* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BGSMod_Template_ItemPtrArray::BSTArray_BGSMod_Template_Item_BSTArrayHeapAllocator_Add(BGSMod_Template_Item* const& aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BGSMod_Template_Item*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BGSMod_Template_Item**>(data)[index]) BGSMod_Template_Item*(aValue);
    }
    return index;
}
}   // namespace ns_BSTArray_BGSMod_Template_Item_BSTArrayHeapAllocator_Add

// @f4 0x140052860  bscore/BSTArray.inl:731
namespace ns_BSTArray_BGSMod_Template_Item_BSTArrayHeapAllocator_AddUninitialized {
struct BGSMod_Template_Item;  // BGSMod::Template::Item

// BSTArray<BGSMod::Template::Item*, BSTArrayHeapAllocator>
struct BGSMod_Template_ItemPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BGSMod_Template_ItemPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BGSMod_Template_Item*));
}
}   // namespace ns_BSTArray_BGSMod_Template_Item_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x1400528a0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BGSMod_Template_Item_BSTArrayHeapAllocator_Clear {
struct BGSMod_Template_Item;  // BGSMod::Template::Item

// BSTArray<BGSMod::Template::Item*, BSTArrayHeapAllocator>
struct BGSMod_Template_ItemPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BGSMod_Template_ItemPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BGSMod_Template_Item_BSTArrayHeapAllocator_Clear

// @f4 0x1400528d0  shared/formcomponents/BGSMod_Template.h:347
// Does nothing (an empty override or callback).
void BGSMod_Template_Items_CopyComponent()
{
}

// @f4 0x1400528e0  bscore/BSTArray.inl:1452
// Does nothing (an empty override or callback).
void BSTArray_BGSMod_Template_Item_BSTArrayHeapAllocator_DestructItems()
{
}

// @f4 0x1400528f0  shared/formcomponents/BGSMod_Template.h:155
extern void BGSMod_Container_GetData(void*);

struct S { char pad[0x34]; uint8_t f34; char rest[0x20]; };
struct D {
    char pad[0x18];
    uint64_t f18;
    uint16_t f20;
    uint16_t f22;
    uint16_t f24;
    uint8_t f26;
    uint8_t f27;
    uint8_t f28;
    uint8_t f29;
    uint8_t f2a;
};

D* BGSMod_Template_Item_GetData(S* self, D* dst)
{
    char* src = (char*)self + 0x10;
    dst->f28 = self->f34;
    dst->f18 = *(uint64_t*)(src + 0x18);
    dst->f20 = *(uint8_t*)(src + 0x22);
    dst->f22 = *(uint8_t*)(src + 0x23);
    dst->f24 = *(uint16_t*)(src + 0x20);
    dst->f26 = *(uint8_t*)(src + 0x25);
    dst->f27 = *(uint8_t*)(src + 0x26);
    dst->f2a = (*(uint8_t*)(src + 0x27) >> 1) & 1;
    dst->f29 = *(uint8_t*)(src + 0x27) & 1;
    BGSMod_Container_GetData(src);
    return dst;
}

// @f4 0x140052960  shared/formcomponents/BGSMod_Template.h:341
// BGSMod_Template_Items_GetFormComponentType: returns the constant 0x544a424f.
// src: reasoned â€” immediate-return shape.
int BGSMod_Template_Items_GetFormComponentType(void* self) { return 0x544a424f; }

// @f4 0x140052970  shared/fileio/TESFile.h:394
namespace ns_TESFile_GetFormVersion {
// An object holding a 16-bit field at offset 0x2B0.
struct TESFile {
    uint8_t unk000[0x2B0];
    uint16_t m_currentform_sFormVersion;

    uint16_t TESFile_GetFormVersion();
};

// Returns the 16-bit field at 0x2B0.
uint16_t TESFile::TESFile_GetFormVersion()
{
    return m_currentform_sFormVersion;
}
}   // namespace ns_TESFile_GetFormVersion

// @f4 0x140052980  shared/formcomponents/TESFullName.h:61
namespace ns_TESFullName_GetFullName_BGSMod_Template {
struct TESFullName;

struct TESFullName
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BGSLocalizedString_QString(void*);

void TESFullName_GetFullName_BGSMod_Template(TESFullName* apArg1)
{
    BGSLocalizedString_QString(&apArg1->m8);
}
}   // namespace ns_TESFullName_GetFullName_BGSMod_Template

// @f4 0x140052990  shared/formcomponents/TESFullName.h:58
namespace ns_TESFullName_GetFullNameLength_BGSMod_Template {
struct TESFullName;

struct TESFullName
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

extern "C" uint32_t BGSLocalizedString_QLength(void*);

void TESFullName_GetFullNameLength_BGSMod_Template(TESFullName* apArg1)
{
    BGSLocalizedString_QLength(&apArg1->m8);
}
}   // namespace ns_TESFullName_GetFullNameLength_BGSMod_Template

// @f4 0x1400529a0  shared/formcomponents/BGSMod_Template.h:203
namespace ns_BGSMod_Template_Item_HasNameKeyword {
class BGSKeyword;

namespace BGSMod
{
namespace Template
{

class Item;

class Items
{
public:
    Item* At(unsigned int index) const { return pItemA[index]; }

    char pad00[8];
    Item** pItemA;
};

class Item
{
public:
    char pad00[0x20];
    Items* pParentTemplate;
    BGSKeyword** pNameKeywordA;
    unsigned short usParent;
    unsigned char cLevelMin;
    unsigned char cLevelMax;
    unsigned char cKeywords;
    unsigned char cTierStartLevel;
    unsigned char cAltLevelsPerTier;
    bool bDefault : 1;
    bool bFullNameEditorOnly : 1;

    Item* GetParentItem() const
    {
        return pParentTemplate && usParent != 0xffff ? pParentTemplate->At(usParent) : nullptr;
    }

    bool HasNameKeyword(BGSKeyword const* apKeyword) const;
};

}
}

// src: PC_PDB_2019 0x1400529a0
bool BGSMod::Template::Item::HasNameKeyword(BGSKeyword const* apKeyword) const
{
    bool found = false;

    // Q14: Keep the empty-list check separate from the loop bound.
    if (cKeywords != 0)
    {
        for (unsigned int index = 0; index < cKeywords && !found; ++index)
            found = pNameKeywordA[index] == apKeyword;
    }

    if (!found)
    {
        if (Item* parent = GetParentItem())
            found = parent->HasNameKeyword(apKeyword);
    }

    return found;
}
}   // namespace ns_BGSMod_Template_Item_HasNameKeyword

// @f4 0x140052a30  shared/formcomponents/BGSMod_Template.h:343
namespace ns_BGSMod_Template_Items_InitializeDataComponent {
namespace BGSMod
{
    namespace Template
    {
        class Items;
    }
}

// src: RTTI and CommonLibF4, BGSMod::Template::Items::InitializeDataComponent, slot 2.
extern "C" void BGSMod_Template_Items_InitializeDataComponent(BGSMod::Template::Items*)
{
}
}   // namespace ns_BGSMod_Template_Items_InitializeDataComponent

// @f4 0x140052a40  bssystem/BSBasicStreamer.h:76
// src: reasoned; reads the pointer the object starts with.
void* BSStreamer_ScrapAllocator_QBuffer(void* const* self)
{
    return self[0];
}

// @f4 0x140052a50  shared/formcomponents/BGSMod_Template.h:253
struct Self {
    void* f000; void* f008; void* f010; void* f018; void* f020; void* f028; int f030; short f034; char f036;
    unsigned char value;
};

// src: reasoned - low bit of the byte at 0x37
bool BGSMod_Template_Item_QDefault(Self* self)
{
    if (self->value & 1)
        return true;
    return false;
}

// @f4 0x140052a60  bssystem/BSBasicStreamer.h:78
// src: reasoned; reads the 32-bit field at 8.
uint32_t BSStreamer_ScrapAllocator_QMaxSize(uint32_t const* self)
{
    return self[2];
}

// @f4 0x140052a70  shared/formcomponents/BGSMod_Template.h:241
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint16_t unk30;
};

unsigned int BGSMod_Template_Item_QParent(UnkObject* self) {
    return self->unk30;
}

// @f4 0x140052a80  shared/tesforms/character/BGSKeyword.h:124
struct Record
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned int flags;
};
unsigned char BGSKeyword_QRestrictedKeyword(const Record* record)
{
    unsigned char bits = static_cast<unsigned char>(record->flags >> 15);
    return static_cast<unsigned char>(bits & 0x1ULL);
}

// @f4 0x140052a90  bssystem/BSBasicStreamer.h:129
// A cursor that remembers where it started.
struct Cursor {
    void* current;
    void* unk08;
    void* saved;

    void BSStreamer_BaseT_BSStreamer_ScrapAllocator_Reset();
};

// Saves the current position into the saved slot.
void Cursor::BSStreamer_BaseT_BSStreamer_ScrapAllocator_Reset()
{
    saved = current;
}

// @f4 0x140052aa0  bscore/BSTArray.inl:451
namespace ns_BSTArray_BGSMod_Template_Item_BSTArrayHeapAllocator_SetAllocSize {
struct BGSMod_Template_Item;  // BGSMod::Template::Item
// BSTArrayBase::SetAllocSize  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_SetAllocSize(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t newSize, uint32_t itemSize);

// BSTArray<BGSMod::Template::Item*, BSTArrayHeapAllocator>
struct BGSMod_Template_ItemPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void SetAllocSize(uint32_t newSize);  // BSTArray::SetAllocSize  // src: modding community (Buffout 4 PDB)
};

// Grows or shrinks the block to room for newSize items.
void BGSMod_Template_ItemPtrArray::SetAllocSize(uint32_t aiAllocSize)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    BSTArrayBase_SetAllocSize(*this, allocator, currentCapacity, aiAllocSize, sizeof(BGSMod_Template_Item*));
}
}   // namespace ns_BSTArray_BGSMod_Template_Item_BSTArrayHeapAllocator_SetAllocSize

// @f4 0x1429a28e0  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_BGSMod_Template[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BGSMod_Template()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_BGSMod_Template, 0);
}
