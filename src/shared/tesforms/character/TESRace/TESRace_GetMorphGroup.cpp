#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <type_traits>
#include "SEX.h"
#include "shared/TESObjectWEAP.h"
#include "types/BGSMovementType.h"
#include "types/BGSSoundDescriptorForm.h"


class BSFixedString { // src: PC_PDB_2019 0x141b41ca0
public:
    BSFixedString() throw();
    BSFixedString& operator=(const BSFixedString& other);

    bool operator==(const BSFixedString& other) const
    {
        return pData == other.pData;
    }

    struct Entry;
    Entry* pData;
};

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator) throw();
void BSTArrayBase_ctor(BSTArrayBase* array) throw();

// src: PC_PDB_2019, array bases and constructor calls
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray {
public:
    BSTArray()
    {
        BSTArrayHeapAllocator_ctor(&heapAllocator);
        BSTArrayBase_ctor(&arrayBase);
    }

    class Iterator {
    public:
        Iterator() : item(nullptr) {}
        explicit Iterator(T* first) : item(first) {}

        T& operator*() const { return *item; }
        bool operator!=(const Iterator& other) const { return item != other.item; }
        Iterator& operator++()
        {
            ++item;
            return *this;
        }

    private:
        T* item;
    };

    Iterator begin()
    {
        if (!arrayBase.size) {
            return Iterator();
        }
        return Iterator(static_cast<T*>(heapAllocator.data));
    }

    Iterator end()
    {
        return Iterator(!arrayBase.size ? nullptr :
                        static_cast<T*>(heapAllocator.data) + arrayBase.size);
    }

    unsigned int Add(const T& item)
    {
        BSTArrayAllocatorFunctor<Allocator> allocator(&heapAllocator);
        unsigned int index = arrayBase.AddUninitialized(allocator, heapAllocator.capacity, sizeof(T));
        if (index != static_cast<unsigned int>(-1)) {
            T* slot = static_cast<T*>(heapAllocator.data) + index;
            if (slot) {
                new (slot) T(item);
            }
        }
        return index;
    }

private:
    Allocator heapAllocator;
    BSTArrayBase arrayBase;
};

namespace BGSCharacterMorph {
struct Preset;
struct Slider;

// src: PC_PDB_2019 0x140604520
struct Group {
    Group() : usPresetMaskID(0xFFFF) {}

    BSFixedString Name;
    BSTArray<Preset> PresetsA;
    BSTArray<unsigned int> SlidersA;
    unsigned short usPresetMaskID;
};
}

class TESQuest;
class BGSVoiceType;
class BGSBodyPartData;
class BGSMaterialType;
class BGSArtObject;
class BGSTextureSet;
class ActorValueInfo;
struct EquipSlotData;

// src: PC_PDB_2019 0x140604520
class TESRace {
public:
    struct FaceRelatedData;

    BGSCharacterMorph::Group* GetMorphGroup(SEX aeSex, const BSFixedString& arcName,
                                            bool abCreateIfNotExist);

private:
    struct MOVEMENT_SPEED_OVERRIDE;
    struct BodyMorphData;

    // Layout of the embedded components and fields used by race records.
    std::aligned_storage<32, 8>::type form;
    std::aligned_storage<16, 8>::type fullName;
    std::aligned_storage<24, 8>::type description;
    std::aligned_storage<16, 8>::type spellList;
    std::aligned_storage<16, 8>::type skin;
    std::aligned_storage<16, 8>::type bipedObjects;
    std::aligned_storage<32, 8>::type keywords;
    std::aligned_storage<16, 8>::type attackData;
    std::aligned_storage<16, 8>::type propertySheet;
    std::aligned_storage<8, 8>::type preloadable;
    std::aligned_storage<48, 8>::type pSkeletonModel[2];
    std::aligned_storage<48, 8>::type pSkeletonChargenModel[2];
    std::aligned_storage<256, 8>::type Data;
    float fClampFaceGeoValue;
    float fClampFaceGeoValue2;
    std::aligned_storage<48, 8>::type pBodyTextureModels[2];
    std::aligned_storage<48, 8>::type pBehaviorGraph[2];
    BSFixedString pRootBehaviorGraphName[2];
    BSFixedString pBehaviorGraphProjectName[2];
    BGSVoiceType* pDefaultVoiceType[2];
    BGSBodyPartData* pBodyPartData;
    std::aligned_storage<8, 8>::type SoundTagComponent;
    std::aligned_storage<24, 8>::type AttachParents;
    BSFixedString cFormEditorID;
    BGSMaterialType* pBloodImpactMaterial;
    BGSArtObject* pDismemberBlood;
    BGSTextureSet* pMeatCapTextureSet;
    BGSTextureSet* pMeatCollarTextureSet;
    BGSSoundDescriptorForm* pCorpseOpenSound;
    BGSSoundDescriptorForm* pCorpseCloseSound;
    BSFixedString cBipedObjectNameA[32];
    ActorValueInfo* pBipedObjectConditionA[32];
    BSTArray<EquipSlotData> EquipSlotArray;
    unsigned int uiValidEquipTypes;
    TESObjectWEAP* pUnarmedWeapon;
    TESRace* pMorphRace;
    TESRace* pArmorParentRace;
    TESQuest* pDialogueQuest;
    BSTArray<MOVEMENT_SPEED_OVERRIDE> SpeedOverrideA;
    BSTArray<BSFixedString> pPhonemeTargetsA;
    std::aligned_storage<48, 8>::type MorphSliders;
    BGSMovementType* pBaseMoveTypesA[4];
    FaceRelatedData* pFaceRelatedData[2];
    BodyMorphData* pBodyMorphData[2];
    std::aligned_storage<16, 8>::type HairColorLookupTexture;
    std::aligned_storage<16, 8>::type HairColorLookupTextureExt;
};

// src: PC_PDB_2019 0x14060c450; morphGroups names the array used for group lookup
struct TESRace::FaceRelatedData {
    FaceRelatedData() throw();

    std::aligned_storage<56, 8>::type faceData;
    BSTArray<BGSCharacterMorph::Group*>* morphGroups;
    std::aligned_storage<40, 8>::type additionalFaceData;
};

extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;

class MemoryManager { // src: PC_PDB_2019 0x141b0efd0
public:
    void* Allocate(size_t size, unsigned int alignment, bool aligned);

    static MemoryManager& GetSingleton() // src: reasoned from initialization and access
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }

protected:
    static void UpdateInitState(char* buffer, unsigned int* fence);
};

void operator delete(void* memory, MemoryManager& manager) throw();

inline void* operator new(size_t size, MemoryManager& manager) throw()
{
    return manager.Allocate(size, 0, false);
}

// src: PC_PDB_2019 0x140604520
BGSCharacterMorph::Group* TESRace::GetMorphGroup(SEX aeSex, const BSFixedString& arcName,
                                                bool abCreateIfNotExist)
{
    BGSCharacterMorph::Group* result = nullptr;
    if (FaceRelatedData* faceData = pFaceRelatedData[aeSex]) {
        if (BSTArray<BGSCharacterMorph::Group*>* groups = faceData->morphGroups) {
            for (BGSCharacterMorph::Group* group : *groups) {
                if (group->Name == arcName) {
                    result = group;
                    break;
                }
            }
        }
    }

    if (!result && abCreateIfNotExist) {
        result = new (MemoryManager::GetSingleton()) BGSCharacterMorph::Group;
        result->Name = arcName;

        if (!pFaceRelatedData[aeSex]) {
            pFaceRelatedData[aeSex] = new (MemoryManager::GetSingleton()) FaceRelatedData;
        }
        if (!pFaceRelatedData[aeSex]->morphGroups) {
            pFaceRelatedData[aeSex]->morphGroups =
                new (MemoryManager::GetSingleton()) BSTArray<BGSCharacterMorph::Group*>;
        }
        pFaceRelatedData[aeSex]->morphGroups->Add(result);
    }
    return result;
}
