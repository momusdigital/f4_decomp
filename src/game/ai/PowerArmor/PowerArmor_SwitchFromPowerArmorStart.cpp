#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include <new>
#include "BSPointerHandle.h"
#include "shared/HandleManager.h"
#include "enums/INPUT_DEVICE_LIGHT_STATE.h"
#include "enums/PROCESS_TYPE.h"

class Actor;
class BGSKeyword;
class BGSObjectInstanceExtra;
class BGSPrimitive;
class BSInputDeviceManager;
class INSTANCE_FILTER;
class NiAVObject;
class PlayerCharacter;
class TESDataHandler;
class TESFurniture;
class TESNPC;
class TESObjectARMO;
class TESObjectCELL;
class TESWorldSpace;

template<int IndexBits, int AgeBits>
class BSUntypedPointerHandle {
public:
    unsigned iBits;
};


typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ReferenceHandle;

class ExtraDataList {
public:
    long refCount;
    ~ExtraDataList();

    __forceinline void Destroy()
    {
        this->~ExtraDataList();
        MemoryManager::Instance().Deallocate(this, false);
    }
};

class BSHandleRefObject : public NiRefObject {
public:
    void ReleaseHandleReference()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3ff) == 0)
            DeleteThis();
    }
};

struct BSTSmallArrayHeapAllocatorCore {
    unsigned uiAllocSize : 31;
    unsigned uiUsingInternalBuffer : 1;
    union {
        unsigned char InternalA[16];
        void* pExternal;
    } Buffer;
    BSTSmallArrayHeapAllocatorCore() : uiAllocSize(0), uiUsingInternalBuffer(1) {}
    void Deallocate();
};

struct RemoveItemStacks : BSTSmallArrayHeapAllocatorCore, BSTArrayBase {
    ~RemoveItemStacks()
    {
        if (uiUsingInternalBuffer || Buffer.pExternal) {
            Deallocate();
            size = 0;
        }
    }
};

class LOADED_REF_DATA;
class BGSInventoryList;
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    struct __declspec(align(16)) RemoveItemData {
        __forceinline explicit RemoveItemData(TESBoundObject* object)
            : pObject(object), iNumber(1), eReason(0), pOtherContainer(nullptr),
              pDropLoc(nullptr), pRotate(nullptr) {}

        RemoveItemStacks StackDataA;
        TESBoundObject* pObject;
        int iNumber;
        int eReason;
        TESObjectREFR* pOtherContainer;
        const NiPoint3* pDropLoc;
        const NiPoint3* pRotate;
    };

    struct ReferenceVTable {
        void* beforeRemoveItem[109];
        ReferenceHandle* (*RemoveItem)(TESObjectREFR*, ReferenceHandle*, const RemoveItemData&);
        void* beforeGetFullyLoaded3D[31];
        NiAVObject* (*GetFullyLoaded3D)(TESObjectREFR*);
        void* beforeGetHeading[57];
        float (*GetHeading)(const TESObjectREFR*);
    };

    const ReferenceVTable& VTable() const
    {
        return **reinterpret_cast<const ReferenceVTable* const*>(this);
    }

    unsigned char eventInterfaces[0x88];
    TESObjectCELL* pParentCell;
    struct {
        NiPoint3 Angle;
        float anglePadding;
        NiPoint3 Location;
        float locationPadding;
        TESBoundObject* pObjectReference;
        void* padding;
    } data;
    LOADED_REF_DATA* pLoadedData;
    BGSInventoryList* pInventoryList;
    ExtraDataList* spExtraList;
};

class Actor : public TESObjectREFR {
public:
    TESNPC* GetNPC() const;
};

class TESNPC {
public:
    TESFurniture* GetPowerArmorFurniture() const { return pPowerArmorFurn; }

    unsigned char npcData[0x2a8];
    TESFurniture* pPowerArmorFurn;
};

template<class T>
class NiPointer {
public:
    T* m_pObject;

    NiPointer() : m_pObject(nullptr) {}

    void Assign(const NiPointer& other)
    {
        if (m_pObject != other.m_pObject) {
            T* oldObject = m_pObject;
            if (other.m_pObject)
                other.m_pObject->IncRefCount();
            m_pObject = other.m_pObject;
            if (oldObject)
                oldObject->ReleaseHandleReference();
        }
    }

    void Assign(T* object)
    {
        if (m_pObject != object) {
            T* oldObject = m_pObject;
            if (object)
                object->IncRefCount();
            m_pObject = object;
            if (oldObject)
                oldObject->ReleaseHandleReference();
        }
    }

    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->ReleaseHandleReference();
    }
};

typedef NiPointer<TESObjectREFR> ReferencePointer;

struct HandleEntry {
    unsigned flags;
    BSHandleRefObject* object;
};

extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template<class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    // @f4-second-body 0x14000ab60
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& handle,
                                NiPointer<T>& result)
    {
        unsigned bits = handle.iBits;
        if (bits) {
            unsigned index = bits & 0x1fffff;
            unsigned generation = bits & 0x3e00000;
            const HandleEntry& entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
            result.Assign(static_cast<T*>(entry.object));
            const unsigned flags = entry.flags;
            if ((flags & 0x4000000) && (flags & 0x3e00000) == generation
                && (result.m_pObject->NiRefObject::GetRefCount() >> 11) == index)
                return result.m_pObject != nullptr;
            handle.iBits = 0;
        }
        result.Assign(nullptr);
        return result.m_pObject != nullptr;
    }
};

typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> ReferenceHandleManager;

extern const unsigned char NEW_REFR_DATA_vftable[];

struct NEW_REFR_DATA {
    const void* vtable;
    NiPoint3 kLocation;
    NiPoint3 kDirection;
    TESFurniture* pObject;
    TESObjectCELL* pInterior;
    TESWorldSpace* pWorld;
    TESObjectREFR* pReference;
    BGSPrimitive* pAddPrimitive;
    void* pAdditionalData;
    ExtraDataList* spExtra;
    INSTANCE_FILTER* pInstanceFilter;
    BGSObjectInstanceExtra* pModExtra;
    unsigned short uiMaxLevel;
    bool bForcePersist;
    bool bClearStillLoadingFlag;
    bool bInitializeScripts;
    bool bInitiallyDisabled;

    __forceinline NEW_REFR_DATA(const NiPoint3& location, float heading, TESFurniture* object,
                  TESObjectCELL* cell, TESWorldSpace* world)
        : vtable(NEW_REFR_DATA_vftable), kLocation(location), kDirection(0.0f, 0.0f, heading), pObject(object),
          pInterior(cell), pWorld(world), pReference(nullptr), pAddPrimitive(nullptr),
          pAdditionalData(nullptr), spExtra(nullptr), pInstanceFilter(nullptr), pModExtra(nullptr),
          uiMaxLevel(0), bForcePersist(false), bClearStillLoadingFlag(true),
          bInitializeScripts(true), bInitiallyDisabled(false)
    {}
};

extern const char str_SwitchFromPowerArmor[];
extern bool PowerArmor_bPreloadPAExit_uValue_str;
extern ReferenceHandle BSUntypedPointerHandle_21_5_hNull;
extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_TESDataHandler;
extern Actor* TESObjectREFR_pPlayerRefr;
extern BSInputDeviceManager* BSTSingletonSDMBase_pinstanceS_BSInputDeviceManager;
extern PlayerCharacter* pPlayer_2;
extern bool ImageSpaceEffectModMenu_UsePowerArmorColor;
extern __declspec(thread) unsigned etMemContextS;

class MemoryContextScope {
    unsigned previous;

public:
    explicit MemoryContextScope(unsigned context) : previous(etMemContextS)
    {
        etMemContextS = context;
    }

    ~MemoryContextScope() { etMemContextS = previous; }
};

bool ExtraDataList_HasExtra(const ExtraDataList*, unsigned char);
unsigned BGSObjectInstanceExtra_GetNumMods(const BGSObjectInstanceExtra*, unsigned);
BGSObjectInstanceExtra* ExtraDataList_GetExtraData(const ExtraDataList*, unsigned char);
void ExtraDataList_SetPowerArmorHandle(ExtraDataList*, const ReferenceHandle&);
bool ExtraDataList_GetPowerArmorHandle(const ExtraDataList*, ReferenceHandle&);
unsigned char ExtraDataList_GetPowerArmorState(const ExtraDataList*);
void ExtraDataList_SetPowerArmorState(ExtraDataList*, unsigned char);
ReferenceHandle* TESDataHandler_CreateReferenceAtLocation(TESDataHandler*, ReferenceHandle*, NEW_REFR_DATA&);
BGSKeyword* PowerArmor_GetLinkedFurnitureKeyword();
bool TESObjectREFR_IsCellAttached(const TESObjectREFR*);
void TESObjectREFR_DisableInputForPlayer(TESObjectREFR*, const char*, unsigned);
TESBoundObject* TESObjectREFR_GetOriginalObjectReference(const TESObjectREFR*);
void TESObjectREFR_SetAngleOnReferenceZ(TESObjectREFR*, float);
void TESObjectREFR_SetLocationOnReference(TESObjectREFR*, const NiPoint3&);
void TESObjectREFR_SetLocationOnReferenceZ(TESObjectREFR*, float);
void TESObjectREFR_MoveRefToNewSpace(TESObjectREFR*, TESObjectCELL*, TESWorldSpace*);
void TESObjectREFR_Enable(TESObjectREFR*, bool);
TESWorldSpace* TESObjectREFR_GetWorldSpace(const TESObjectREFR*);
void TESObjectREFR_SetFirstFreeMarkerReserved(TESObjectREFR*, TESObjectREFR*, bool);
void TESObjectREFR_SetOwner(TESObjectREFR*, TESForm*);
TESObjectREFR* TESObjectREFR_GetLinkedRef(const TESObjectREFR*, BGSKeyword*);
void TESObjectREFR_SetLinkedRef(TESObjectREFR*, TESObjectREFR*, BGSKeyword*);
TESObjectARMO* PowerArmor_GetPowerArmorArmorObject(Actor&, bool);
void PowerArmor_PreloadSwitchFromPowerArmor(Actor&, TESObjectREFR&);
void PowerArmor_SwitchFromPowerArmorFurnitureLoaded(Actor&, int);
TESBoundObject* PowerArmor_GetBatteryObject(TESObjectREFR&);
ExtraDataList* PowerArmor_GetInventoryObjectFirstStackExtra(Actor&, TESObjectARMO*);
int Actor_GetProcessLevel(const Actor*);
void PlayerCharacter_SetActorDoingPlayerCommand(PlayerCharacter*, Actor*);
void BSInputDeviceManager_SetInputDeviceLightState(BSInputDeviceManager*, int, bool);

namespace PowerArmor {
TESFurniture* GetDefaultFrameFurniture();

// src: PC_PDB_2019 0x1409cee60
void SwitchFromPowerArmorStart(Actor& arWearer)
{
    bool createdFurniture = false;
    ReferenceHandle hArmorFurniture = BSUntypedPointerHandle_21_5_hNull;
    const unsigned char armorState = ExtraDataList_GetPowerArmorState(arWearer.spExtraList);
    ExtraDataList_GetPowerArmorHandle(arWearer.spExtraList, hArmorFurniture);
    ReferencePointer sparmorFurniture;
    ReferenceHandleManager::GetSmartPointer(hArmorFurniture, sparmorFurniture);

    TESObjectREFR*& furniture = sparmorFurniture.m_pObject;
    if (armorState != 2 || (furniture && furniture->VTable().GetFullyLoaded3D(furniture)))
        return;

    if (&arWearer == TESObjectREFR_pPlayerRefr) {
        BSInputDeviceManager_SetInputDeviceLightState(BSTSingletonSDMBase_pinstanceS_BSInputDeviceManager, DEVICE_LIGHT_STATE_POWER_ARMOR, false);
        ImageSpaceEffectModMenu_UsePowerArmorColor = false;
        PlayerCharacter_SetActorDoingPlayerCommand(pPlayer_2, nullptr);
    }

    // Q14: The two requests occupy adjoining, independently aligned storage.
    struct {
        __declspec(align(16)) unsigned char removal[sizeof(TESObjectREFR::RemoveItemData)];
        __declspec(align(16)) unsigned char creation[sizeof(NEW_REFR_DATA)];
    } requests;
    if (hArmorFurniture.iBits == BSUntypedPointerHandle_21_5_hNull.iBits) {
        TESFurniture* frame = arWearer.GetNPC() ? arWearer.GetNPC()->GetPowerArmorFurniture() : NULL;
        if (frame || (frame = GetDefaultFrameFurniture())) {
            const float heading = arWearer.VTable().GetHeading(&arWearer);
            TESObjectCELL* cell = arWearer.pParentCell;
            TESWorldSpace* world = TESObjectREFR_GetWorldSpace(&arWearer);
            NEW_REFR_DATA& refData =
                *new (requests.creation) NEW_REFR_DATA(arWearer.data.Location, heading, frame, cell, world);
            ReferenceHandle result;
            hArmorFurniture = *TESDataHandler_CreateReferenceAtLocation(BSTSingletonSDMBase_pinstanceS_TESDataHandler, &result, refData);
            if (hArmorFurniture.iBits != BSUntypedPointerHandle_21_5_hNull.iBits) {
                {
                    ReferencePointer newFurniture;
                    ReferenceHandleManager::GetSmartPointer(hArmorFurniture, newFurniture);
                    sparmorFurniture.Assign(newFurniture);
                }
                ExtraDataList_SetPowerArmorHandle(arWearer.spExtraList, hArmorFurniture);
                createdFurniture = true;
                TESObjectREFR_SetOwner(furniture,
                    reinterpret_cast<TESForm*>(TESObjectREFR_GetOriginalObjectReference(&arWearer)));
                if (!TESObjectREFR_GetLinkedRef(&arWearer, PowerArmor_GetLinkedFurnitureKeyword()) && furniture)
                    TESObjectREFR_SetLinkedRef(&arWearer, furniture, PowerArmor_GetLinkedFurnitureKeyword());
            }
            ExtraDataList* extra = refData.spExtra;
            if (extra) {
                if (_InterlockedDecrement(&extra->refCount) == 0)
                    extra->Destroy();
            }
        }
        if (hArmorFurniture.iBits == BSUntypedPointerHandle_21_5_hNull.iBits)
            return;
    }

    MemoryContextScope memoryContext(101);
    if (furniture) {
        TESObjectREFR_SetFirstFreeMarkerReserved(furniture, &arWearer, true);
        TESObjectARMO* armor = PowerArmor_GetPowerArmorArmorObject(arWearer, false);
        ExtraDataList* stack = PowerArmor_GetInventoryObjectFirstStackExtra(arWearer, armor);
        BGSObjectInstanceExtra* instance = stack ? ExtraDataList_GetExtraData(stack, 0x35) : nullptr;
        if (!instance || !BGSObjectInstanceExtra_GetNumMods(instance, 0)) {
            TESBoundObject* battery = PowerArmor_GetBatteryObject(*furniture);
            if (battery) {
                TESObjectREFR::RemoveItemData& data =
                    *new (requests.removal) TESObjectREFR::RemoveItemData(battery);
                ReferenceHandle removed;
                furniture->VTable().RemoveItem(furniture, &removed, data);
                data.~RemoveItemData();
            }
        }

        if (Actor_GetProcessLevel(&arWearer) <= 0 && PowerArmor_bPreloadPAExit_uValue_str && TESObjectREFR_IsCellAttached(&arWearer)
            && !ExtraDataList_HasExtra(arWearer.spExtraList, 0xce))
            PowerArmor_PreloadSwitchFromPowerArmor(arWearer, *furniture);

        if (!createdFurniture) {
            NiPoint3 pos = arWearer.data.Location;
            TESObjectREFR_SetLocationOnReference(furniture, pos);
            if (&arWearer == TESObjectREFR_pPlayerRefr)
                TESObjectREFR_SetLocationOnReferenceZ(furniture, pos.z + 200.0f);
            TESObjectREFR_SetAngleOnReferenceZ(furniture, arWearer.VTable().GetHeading(&arWearer));
            TESObjectCELL* cell = arWearer.pParentCell;
            if (furniture->pParentCell != cell) {
                TESObjectREFR_MoveRefToNewSpace(furniture, cell, TESObjectREFR_GetWorldSpace(&arWearer));
                furniture->AddChange(0x400);
            }
            TESObjectREFR_Enable(furniture, true);
        }
        if (&arWearer == TESObjectREFR_pPlayerRefr)
            TESObjectREFR_DisableInputForPlayer(furniture, str_SwitchFromPowerArmor, 1509);
        ExtraDataList_SetPowerArmorState(arWearer.spExtraList, 3);
        if (Actor_GetProcessLevel(&arWearer) > 1)
            PowerArmor_SwitchFromPowerArmorFurnitureLoaded(arWearer, PROCESS_TYPE_COUNT);
    }
}
}
