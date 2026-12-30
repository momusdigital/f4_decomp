#include "f4_common.h"
#include "BSTArray.h"

// src: PC_PDB_2019 0x140051140
// Shared/FormComponents/BGSMod_Template.cpp

class TESForm;

class BaseFormComponent
{
public:
    virtual void v00();
    virtual int GetComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
};

namespace BGSMod
{
namespace Template
{

class Item
{
public:
    struct Data
    {
        struct ContainerData
        {
            void* pType0;
            void* pType1;
            uint32_t count0;
            uint32_t count1;
        };

        ContainerData container;    // 0x00
        void** nameKeywords;        // 0x18
        uint16_t unk20;             // 0x20
        uint16_t unk22;             // 0x22
        uint16_t unk24;             // 0x24
        uint8_t unk26;              // 0x26
        uint8_t unk27;              // 0x27
        uint8_t nameKeywordCount;   // 0x28
        uint8_t unk29;              // 0x29
        uint8_t unk2a;              // 0x2a
    };

    void* vtable;               // 0x00
    void* name;                 // 0x08
    void* containerData;        // 0x10
    uint32_t containerOffset;   // 0x18
    uint32_t unk1c;             // 0x1c
    void* owner;                // 0x20
    void** nameKeywords;        // 0x28
    uint16_t unk30;             // 0x30
    uint8_t unk32;              // 0x32
    uint8_t unk33;              // 0x33
    uint8_t nameKeywordCount;   // 0x34
    uint8_t unk35;              // 0x35
    uint8_t unk36;              // 0x36
    uint8_t flags;              // 0x37
};

bool BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator,
                   uint32_t capacity, uint32_t count, uint32_t itemSize);

struct ItemArray
{
    Item** data;                // 0x00
    uint32_t capacity;          // 0x08
    uint32_t unk0c;             // 0x0c
    uint32_t size;              // 0x10
    uint32_t unk14;             // 0x14

    void SetAllocSize(uint32_t count)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(
            reinterpret_cast<BSTArrayHeapAllocator*>(this));
        BSTArrayBase_SetAllocSize(reinterpret_cast<BSTArrayBase*>(&size), allocator,
                      capacity, count, sizeof(Item*));
    }
};

class Items : public BaseFormComponent
{
public:
    ItemArray ItemA;            // 0x08

    virtual void CopyComponent(BaseFormComponent* apCopyFC, TESForm* apOwner);
};

} // namespace Template
} // namespace BGSMod

extern "C"
{
    void BGSMod_Container_GetData(void* container, void* data);
    void* BGSMod_Template_Items_Add(BGSMod::Template::Items* items, BGSMod::Template::Item::Data* data);
    void TESFullName_CopyComponent(void* self, void* copyFC);
    void MemoryManager_UpdateInitState(char* cbuffer, unsigned int* fence);
    void* MemoryManager_Allocate(char* cbuffer, unsigned long long size, unsigned int align, bool unk);
    extern uint32_t MemoryManager_Instance_uiinitFence;
    extern char MemoryManager_Instance_cbuffer[];
}

inline void* operator new[](size_t size)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Allocate(MemoryManager_Instance_cbuffer, size, 0, false);
}

void BGSMod::Template::Items::CopyComponent(BaseFormComponent* apCopyFC, TESForm* apOwner)
{
    if (!apCopyFC)
        return;

    Items* pCopy = static_cast<Items*>(apCopyFC);
    if (pCopy->GetComponentType() != GetComponentType())
        return;

    ClearDataComponent();

    ItemA.SetAllocSize(pCopy->ItemA.size);

    for (uint32_t i = 0; i < pCopy->ItemA.size; ++i)
    {
        Item::Data copyData;
        copyData.nameKeywords = 0;
        copyData.container.pType0 = 0;
        copyData.container.pType1 = 0;
        copyData.unk20 = 0;
        copyData.unk22 = 0;
        copyData.unk24 = 0xffff;
        copyData.unk26 = 0;
        copyData.unk27 = 0;
        copyData.nameKeywordCount = 0;
        copyData.unk29 = 0;
        copyData.unk2a = 0;
        copyData.container.count0 = 0;
        copyData.container.count1 = 0;

        Item* pItem = pCopy->ItemA.data[i];

        copyData.nameKeywordCount = pItem->nameKeywordCount;
        copyData.nameKeywords = pItem->nameKeywords;
        copyData.unk20 = pItem->unk32;
        copyData.unk22 = pItem->unk33;
        copyData.unk24 = pItem->unk30;
        copyData.unk26 = pItem->unk35;
        copyData.unk27 = pItem->unk36;
        copyData.unk2a = (pItem->flags >> 1) & 1;
        copyData.unk29 = pItem->flags & 1;

        BGSMod_Container_GetData(&pItem->containerData, &copyData);

        if (copyData.nameKeywordCount)
        {
            void** pOld = copyData.nameKeywords;
            copyData.nameKeywords = new void*[copyData.nameKeywordCount];
            for (uint32_t j = 0; j < copyData.nameKeywordCount; ++j)
                copyData.nameKeywords[j] = pOld[j];
        }

        BGSMod_Template_Items_Add(this, &copyData);
        TESFullName_CopyComponent(ItemA.data[i], pCopy->ItemA.data[i]);
    }
}
