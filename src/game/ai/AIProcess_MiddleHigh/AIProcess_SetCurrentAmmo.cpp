#define NIREFOBJECTDECREF_SPECIAL_MEMBERS
#include "f4_common.h"
#include <new>
#include <type_traits>
#include "AIProcess.h"
#include "Actor.h"
#include "NiRefObject.h"
#include "NiPointer.h"
#include "BSReadWriteLock.h"
#include "BSFixedString.h"
#include "NiPoint3.h"
#include "shared/BGSEquipIndex.h"
#include "shared/BSAutoLockReadLockPolicy.h"
#include "types/BGSKeyword.h"
#include "types/BGSDestructibleObjectForm.h"
#include "types/BGSKeywordForm.h"


class BGSProjectile;
class QueuedFile;
class QueuedChildren;
class PlayerCharacter;
class NiAVObject;
namespace BSContainer { enum ForEachResult : int; }

// src: PDB 1.10.155
enum IO_TASK_PRIORITY
{
    IO_TASK_PRIORITY_CRITICAL = 0,
    IO_TASK_PRIORITY_VERY_LOW = 5
};

// src: PDB 1.10.155
class IOTask
{
public:
    virtual ~IOTask(); // Q14: The final reference drop calls the deleting destructor without unwind cleanup.

    void IncRefCount() { _InterlockedIncrement(&iRefCount); }

    void DecRefCount()
    {
        if (_InterlockedDecrement(&iRefCount) == 0)
            delete this;
    }

    unsigned __int64 iKey;
    IOTask* pLeft;
    IOTask* pRight;
    IOTask** ppRoot;
    unsigned __int64 uiParentAndBlack;
    long iRefCount;
    int eState;
    bool bPausable;
};

// src: PC_PDB_2019 0x1400030d0
void* AllocateDefaultAlignedBytes(size_t size);

// src: PC_PDB_2019 0x141ca7bd0
class QueuedFile : public IOTask
{
public:
    // Q14: A null allocation skips construction.
    static void* operator new(size_t size)
    {
        return AllocateDefaultAlignedBytes(size);
    }

    QueuedFile(IO_TASK_PRIORITY priority, QueuedFile* parent, bool queueing); // Q14: allocation has no constructor cleanup.
    void QueueMe(); // Q14: Called during collection destruction without a nested unwind path.

    int eContext;
    NiPointer<QueuedFile> spParent;
    QueuedChildren* pChildren;
    unsigned int uiState;
};

namespace AnimationSystemUtils
{
// src: RTTI and the queue's reference-counting operations
class TESModelAndAnimationHandles : public QueuedFile
{
};
}

// src: reasoned from the queue's reference-counting operations
template <class T> struct BSTSmartPointerGamebryoRefCount
{
};

template <class T>
class BSTSmartPointer<T, BSTSmartPointerGamebryoRefCount>
{
public:
    BSTSmartPointer() : pPtr(nullptr) {}
    // Q14: The final reference drop has no exception cleanup in this caller.
    ~BSTSmartPointer()
    {
        T* collection = pPtr;
        if (collection)
            collection->DecRefCount();
    }

    T* pPtr;
};

// src: RTTI and the queue's scoped lifetime
template <class T>
class BSAutoQueuedResourceCollection
{
public:
    BSAutoQueuedResourceCollection(IO_TASK_PRIORITY priority, QueuedFile* parent)
        : pParent(parent), ePriority(priority) {}

    // Q14: Queue and release are a single cleanup path in this caller.
    virtual ~BSAutoQueuedResourceCollection()
    {
        if (T* collection = spCollection.pPtr)
            collection->QueueMe();
    }

    BSTSmartPointer<T, BSTSmartPointerGamebryoRefCount> spCollection;
    QueuedFile* pParent;
    IO_TASK_PRIORITY ePriority;
};

typedef BSAutoQueuedResourceCollection<AnimationSystemUtils::TESModelAndAnimationHandles> QueuedModels;

class BGSSoundDescriptorForm;
class BGSSoundTagSet;
class BGSTransform;
class DestructibleObjectData;
class BGSTextureSet;
namespace BSResource { struct ID; }

// src: RTTI and the component accessors on TESBoundObject
namespace BGSMod
{
namespace Template
{
class Item;
class Items : public BaseFormComponent
{
public:
    Item** items;
    unsigned int itemCount;
};
}
}

class BGSPreviewTransform : public BaseFormComponent
{
public:
    BGSTransform* transform;
};

class BGSSoundTagComponent : public BaseFormComponent
{
public:
    BGSSoundTagSet* soundTagSet;
};

class TESBoundObject : public TESForm
{
public:
    struct Bounds
    {
        short minX, minY, minZ;
        short maxX, maxY, maxZ;
    };

    Bounds bounds;
    BGSMod::Template::Items objectTemplate;
    BGSPreviewTransform previewTransform;
    BGSSoundTagComponent soundTagComponent;
};

// src: PC_PDB_2019 0x140e705d0 and the component types in RTTI
class TESFullName : public BaseFormComponent
{
public:
    BSFixedString fullName;
};

class TESModel : public BaseFormComponent
{
public:
    BSFixedString model;
    BSResource::ID* textures;
    BSResource::ID* materials;
    BSResource::ID* addons;
    unsigned short textureCount;
    unsigned short materialCount;
    unsigned short addonCount;
    unsigned char flags;
};

class BGSModelMaterialSwap : public TESModel
{
public:
    class BGSMaterialSwap* materialSwap;
    float colorRemappingIndex;
};

class TESIcon : public BaseFormComponent
{
public:
    BSFixedString icon;
};

class BGSMessageIcon : public BaseFormComponent
{
public:
    TESIcon icon;
};

class TESValueForm : public BaseFormComponent
{
public:
    unsigned int value;
};


class BGSPickupPutdownSounds : public BaseFormComponent
{
public:
    BGSSoundDescriptorForm* pickupSound;
    BGSSoundDescriptorForm* putdownSound;
};

class TESDescription : public BaseFormComponent
{
public:
    unsigned int fileOffset;
    unsigned int chunkOffset;
    BSFixedString description;
};


class TESWeightForm : public BaseFormComponent
{
public:
    float weight;
};

struct AMMO_DATA
{
    BGSProjectile* projectile;
    unsigned int health;
    unsigned char flags;
    float damage;
};

class TESAmmo : public TESBoundObject,
                public TESFullName,
                public BGSModelMaterialSwap,
                public TESIcon,
                public BGSMessageIcon,
                public TESValueForm,
                public BGSDestructibleObjectForm,
                public BGSPickupPutdownSounds,
                public TESDescription,
                public BGSKeywordForm,
                public TESWeightForm
{
public:
    AMMO_DATA data;
    BSFixedString shortDescription;
    TESModel shellCasing;
};

// src: RTTI and PC_PDB_2019 0x1402fb240
class BGSPreloadable : public BaseFormComponent
{
public:
    // Q14: The resource preload does not unwind through the collection.
    void QueueModels(QueuedModels& queued, IO_TASK_PRIORITY priority,
                                         const NiPointer<QueuedFile>& parent, const TBO_InstanceData* instanceData)
    {
        QueueModelsImpl(queued, priority, parent, instanceData);
    }

protected:
    // Q14: Same non-unwinding resource call as the public forwarding method.
    virtual void QueueModelsImpl(QueuedModels& queued, IO_TASK_PRIORITY priority,
                                                    QueuedFile* parent, const TBO_InstanceData* instanceData) = 0;
};

class BGSProjectile : public TESBoundObject, public TESFullName, public TESModel, public BGSPreloadable
{
};

// src: modding community sound-handle layout
class BSSoundHandle
{
public:
    unsigned int soundID;
    bool assumeSuccess;
    int state;
};

// src: RTTI and the equipped weapon's ammo and projectile preload fields
class EquippedWeaponData : public NiRefObject
{
    friend class NiPointer<EquippedWeaponData>;
public:
    TESAmmo* pAmmo;
    unsigned int uiAmmoCount;
    BSSoundHandle attackSound;
    BSSoundHandle attackLoopSound;
    BSSoundHandle attackFailSound;
    BSTArray<NiPoint3, BSTArrayHeapAllocator> fireLocations;
    NiAVObject* fireNode;
    NiPointer<QueuedFile> spProjectilePreload;
};

// Q14: Release the final reference through the stored weapon data pointer.
template <> inline NiPointer<EquippedWeaponData>::~NiPointer()
{
    if (m_pObject && _InterlockedDecrement(reinterpret_cast<long*>(&m_pObject->m_uiRefCount)) == 0)
        m_pObject->DeleteThis();
}

// src: PC_PDB_2019 0x1401a5f80
class BGSInventoryItem
{
public:
    class Stack;
    static BGSInventoryItem& GetScratchItem();

    TESBoundObject* pObject;
    BSTSmartPointer<Stack, BSTSmartPointerIntrusiveRefCount>* stackData;
};


namespace BSContainer
{
    // src: reasoned from the traversal result
    enum ForEachResult : int
    {
        kStop,
        kContinue
    };
}

// src: PC_PDB_2019 0x1401afbd0 (scoped inventory traversal)
class BGSInventoryList : public BSTEventSource<BGSInventoryListEvent::Event>
{
public:
    BSTArray<BGSInventoryItem, BSTArrayHeapAllocator> DataA;
    float fCachedWeight;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hOwner;
    mutable BSReadWriteLock RWLock;
};

// src: reasoned from the paired begin and end iterators of the inventory array.
struct InventoryItemRange
{
    explicit InventoryItemRange(const BSTArray<BGSInventoryItem, BSTArrayHeapAllocator>& items)
        : last(nullptr), first(nullptr)
    {
        if (const unsigned int count = items.size)
        {
            const BGSInventoryItem* data = static_cast<const BGSInventoryItem*>(items.data);
            last = data + count;
            first = data;
        }
    }

    const BGSInventoryItem* last;
    const BGSInventoryItem* first;
};

namespace InventoryUserUIUtils
{
// src: PC_PDB_2019 0x140af0a00
class ItemChangeComparator
{
protected:
    static void SetItemInfoHelper(const BGSInventoryItem& item, unsigned int stackIndex,
                                  float& damage, int& value); // Q14: no unwind through the read lock.
};
}

extern float InventoryUserUIUtils_ItemChangeComparator_fAmmoDamage;
extern int InventoryUserUIUtils_ItemChangeComparator_iAmmoValue;

// src: PC_PDB_2019 0x140e89df0
struct SetAmmoItemInfoFunctor : InventoryUserUIUtils::ItemChangeComparator
{
    BSContainer::ForEachResult operator()(const BGSInventoryItem& item) const
    {
        if (item.pObject != ammo)
            return BSContainer::kContinue;
        SetItemInfoHelper(item, 0, InventoryUserUIUtils_ItemChangeComparator_fAmmoDamage, InventoryUserUIUtils_ItemChangeComparator_iAmmoValue);
        return BSContainer::kStop;
    }

    const TESAmmo* ammo;
};

struct FindAmmoInContainer
{
    BGSInventoryItem& item;
    const SetAmmoItemInfoFunctor& findAndSetAmmoItemInfo;
};

// src: RTTI and Actor's inherited inventory and process fields
class PlayerCharacter : public Actor
{
};

class TESContainer;
extern NiPointer<PlayerCharacter> pPlayer;

void DeferredDeleter_Add_QueuedFile(const NiPointer<QueuedFile>& projectilePreload);
TESContainer* TESObjectREFR_HasContainer(TESObjectREFR* reference);
BSContainer::ForEachResult TESContainer_ForEachContainerObject_lambda_b0ccfa3f(TESContainer* container, const FindAmmoInContainer& visitor);
bool AIProcess_GetEquippedWeaponData(const AIProcess* process, BGSEquipIndex equipIndex,
                  NiPointer<EquippedWeaponData>& weaponData);

// The locals of SetCurrentAmmo that live for the whole call, in stack order.
struct AmmoUpdate
{
    NiPointer<EquippedWeaponData> weaponData;
    SetAmmoItemInfoFunctor findAndSetAmmoItemInfo;
};

// src: PC_PDB_2019 0x140e705d0 (AIProcess::SetCurrentAmmo)
void AIProcess::SetCurrentAmmo(BGSEquipIndex aEquipIndex, TESAmmo* apAmmo)
{
    AmmoUpdate update;
    NiPointer<EquippedWeaponData>& spequippedWeaponData = update.weaponData;
    if (AIProcess_GetEquippedWeaponData(this, aEquipIndex, spequippedWeaponData) &&
        spequippedWeaponData->pAmmo != apAmmo)
    {
        EquippedWeaponData* __restrict ammoOwner = spequippedWeaponData;
        ammoOwner->pAmmo = apAmmo;
        EquippedWeaponData* const& weaponData = spequippedWeaponData;
        if (weaponData->spProjectilePreload)
        {
            DeferredDeleter_Add_QueuedFile(weaponData->spProjectilePreload);
            weaponData->spProjectilePreload = nullptr;
        }

        if (apAmmo)
        {
            if (BGSProjectile* projectile = apAmmo->data.projectile)
            {
                const IO_TASK_PRIORITY priority = this == pPlayer->pCurrentProcess
                    ? IO_TASK_PRIORITY_CRITICAL : IO_TASK_PRIORITY_VERY_LOW;
                weaponData->spProjectilePreload = new QueuedFile(priority, nullptr, true);
                QueuedModels queued(priority, weaponData->spProjectilePreload);
                projectile->QueueModels(queued, priority, weaponData->spProjectilePreload, nullptr);
            }
        }
        else
        {
            spequippedWeaponData->uiAmmoCount = 0;
        }

        PlayerCharacter* player = pPlayer;
        if (player && player->pCurrentProcess == this)
        {
            SetAmmoItemInfoFunctor& findAndSetAmmoItemInfo = update.findAndSetAmmoItemInfo;
            findAndSetAmmoItemInfo.ammo = apAmmo;
            if (BGSInventoryList* inventory = player->pInventoryList)
            {
                BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> lock(inventory->RWLock);
                InventoryItemRange items(inventory->DataA);
                for (const BGSInventoryItem* item = items.first; item != items.last; ++item)
                {
                    if (findAndSetAmmoItemInfo(*item) == BSContainer::kStop)
                        break;
                }
            }
            else if (TESContainer* container = TESObjectREFR_HasContainer(player))
            {
                FindAmmoInContainer visitor = {BGSInventoryItem::GetScratchItem(), findAndSetAmmoItemInfo};
                TESContainer_ForEachContainerObject_lambda_b0ccfa3f(container, visitor);
            }
        }
    }
}
