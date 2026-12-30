#include "f4_common.h"
#include "BSPointerHandle.h"
#include "TESObjectREFR.h"
#include "Workshop_WorkshopMenuNode.h"
#include "NiPointer.h"
#include "shared/HandleManager.h"
#include "types/BGSSoundDescriptorForm.h"
#include "types/BGSPickupPutdownSounds.h"
#include "types/TESDescription.h"

class BGSComponent;



namespace BGSTypedFormValuePair
{
    // src: PC_PDB_2019 0x140154f60
    union SharedVal
    {
        unsigned int count;
        float value;
    };
}

// src: PC_PDB_2019 0x140154f60
template <class First, class Second>
struct BSTTuple
{
    First first;
    Second second;
};

typedef BSTTuple<TESForm*, BGSTypedFormValuePair::SharedVal> RequiredItem;
typedef BSTArray<RequiredItem, BSTArrayHeapAllocator> RequiredItems;

// src: Iterator over the recipe's required items
class RequiredItemIterator
{
public:
    explicit RequiredItemIterator(const RequiredItem* item) : item(item) {}

    bool operator!=(const RequiredItemIterator& other) const { return item != other.item; }
    const RequiredItem& operator*() const { return *item; }
    void operator++() { ++item; }

private:
    const RequiredItem* item;
};

// src: Range over the recipe's required items
class RequiredItemsView
{
public:
    explicit RequiredItemsView(const RequiredItems& items) : items(items) {}
    RequiredItemIterator begin() const { return RequiredItemIterator(items.size == 0 ? nullptr : static_cast<const RequiredItem*>(items.data)); }
    RequiredItemIterator end() const { return RequiredItemIterator(items.size == 0 ? nullptr : static_cast<const RequiredItem*>(items.data) + items.size); }
private:
    const RequiredItems& items;
};

// src: RTTI and the required-item routines
class BGSConstructibleObject : public TESForm, public BGSPickupPutdownSounds, public TESDescription
{
public:
    RequiredItems* requiredItems;
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > WorkshopRefHandle;

// src: PC_PDB_2019 0x14000ac90
template <class Object, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const BSPointerHandle<Object, BSUntypedPointerHandle<21, 5> >& handle,
                                NiPointer<Object>& object);
};

// src: PC_PDB_2019 0x14000ac90
template <>
class NiPointer<TESObjectREFR>
{
public:
    explicit NiPointer(const WorkshopRefHandle& handle) : m_pObject(Resolve(handle)) {}

    TESObjectREFR* m_pObject;

private:
    NiPointer() : m_pObject(nullptr) {}

    static TESObjectREFR* Resolve(const WorkshopRefHandle& handle)
    {
        NiPointer resolved;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(handle, resolved);
        return resolved.m_pObject;
    }
};

namespace Workshop
{
    // src: PC_PDB_2019 0x1401f8cd0
    WorkshopMenuNode* GetSelectedWorkshopMenuNode(unsigned int row, unsigned int& column);

    // src: PC_PDB_2019 0x1401f58e0
    WorkshopRefHandle QSharedWorkshopContainer();
}

// src: PC_PDB_2019 0x141270710
class FavoritesManager
{
public:
    bool IsComponentFavorite(const TESBoundObject* item) const;
};

extern unsigned short Workshop_uiCurrentRow;
extern FavoritesManager* BSTSingletonSDMBase_pinstanceS_FavoritesManager;

unsigned int TESObjectREFR_GetInventoryObjectCount(const TESObjectREFR* container, const TESBoundObject* item);
unsigned int TESObjectREFR_GetComponentItemCount(const TESObjectREFR* container, BGSComponent* component, bool includeInventory);

enum { kComponentFormType = 8 }; // src: modding community

// src: PC_PDB_2019 0x140bf5b60
class WorkshopMenu
{
protected:
    unsigned int ShouldShowTagForSearch();
};

// src: PC_PDB_2019 0x140bf5b60
unsigned int WorkshopMenu::ShouldShowTagForSearch()
{
    unsigned int uicolumn = 0;
    Workshop::WorkshopMenuNode* selectedNode = Workshop::GetSelectedWorkshopMenuNode(Workshop_uiCurrentRow, uicolumn);
    unsigned int showTagButton = 0;
    // Q14: Keep the resolved container and the visitor result in the enclosing scope.
    const NiPointer<TESObjectREFR> spWorkshopSharedCont(Workshop::QSharedWorkshopContainer());

    const BGSConstructibleObject* recipe = selectedNode->pRecipe;
    if (recipe && recipe->requiredItems)
    {
        const auto checkItem = [&](const RequiredItem& requiredItem) -> bool
        {
            unsigned int availableCount = 0;
            const unsigned int requiredCount = requiredItem.second.count;
            TESForm* form = requiredItem.first;
            TESObjectREFR* const sharedContainer = spWorkshopSharedCont.m_pObject;
            if (sharedContainer)
            {
                if (form->IsBoundObject())
                    availableCount = TESObjectREFR_GetInventoryObjectCount(sharedContainer,
                                                  reinterpret_cast<TESBoundObject*>(form));
                if (form->cFormType == kComponentFormType)
                    availableCount += TESObjectREFR_GetComponentItemCount(sharedContainer,
                                                   reinterpret_cast<BGSComponent*>(form), true);
            }

            if (BSTSingletonSDMBase_pinstanceS_FavoritesManager->IsComponentFavorite(reinterpret_cast<TESBoundObject*>(form)))
            {
                showTagButton = 1;
                return false;
            }
            if (availableCount < requiredCount)
            {
                showTagButton = 2;
                return false;
            }
            return true;
        };

        const RequiredItemsView range(*recipe->requiredItems);
        RequiredItemIterator item = range.begin();
        const RequiredItemIterator end = range.end();
        for (; item != end; ++item)
        {
            if (!checkItem(*item))
                break;
        }
    }

    if (spWorkshopSharedCont.m_pObject)
        spWorkshopSharedCont.m_pObject->DecRefCount();
    return showTagButton;
}
