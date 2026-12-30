#include "f4_common.h"
#include "BSExtraData.h"
#include "BSTArray.h"

void* operator new(size_t) throw();
void operator delete(void*) throw();

class BGSKeyword;
class BGSSoundKeywordMapping;
class TBO_InstanceData;
class TESObjectCELL;

template <class T> class BSScrapArray;


class ExtraRefWeaponSounds : public BSExtraData {
public:
    ExtraRefWeaponSounds(const BGSSoundKeywordMapping& mapping) throw();
    const BGSSoundKeywordMapping* soundKeywords;
    char pad20[0x10];
};

class ExtraDataList {
public:
    BSExtraData* AddExtra(BSExtraData* extra) throw();
    BSExtraData* GetExtraData(unsigned char type) const throw();
    bool RemoveExtra(unsigned char type) throw();
    TBO_InstanceData* GetInstanceData() const throw();
};

template <class T, class RefCount = void>
class BSTSmartPointer {
public:
    T* ptr;
};

class TESForm {
public:
    virtual ~TESForm();
    char pad08[0x12];
    unsigned char formType;
};

class TESBoundObject : public TESForm {
};

class TESObjectWEAP : public TESBoundObject {
public:
    struct InstanceData;
    void CollectSoundKeywords(BSScrapArray<const BGSKeyword*>& keywords, const InstanceData* instance) const throw();
};

class TESObjectREFR {
public:
    char pad00[0xb8];
    TESObjectCELL* pParentCell;
    char padC0[0x20];
    TESBoundObject* objectReference;
    char padE8[0x18];
    BSTSmartPointer<ExtraDataList> spExtraList;
};

class ScrapHeap;
struct BSScrapArrayAllocator {
    void Deallocate() throw();
    ScrapHeap* allocator;
    void* data;
    unsigned int capacity;
};

extern "C" void BSTArrayBase_ctor(BSTArrayBase*) throw();
extern "C" void BSTArrayBase_dtor(BSTArrayBase*) throw();

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArray() throw() {
        allocator = 0;
        data = 0;
        capacity = 0;
        BSTArrayBase_ctor(this);
    }
    ~BSTArray() throw() {
        if (data) {
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
};

namespace BGSAudio {
bool KeywordListToSoundData(const BSScrapArray<const BGSKeyword*>& keywords, const BGSSoundKeywordMapping*& outMapping) throw();
}

namespace {

// src: PC_PDB_2019 0x140483370
ExtraRefWeaponSounds* SetupWeaponSounds(TESObjectREFR& arRef) {
    TESBoundObject* obj = arRef.objectReference;
    ExtraRefWeaponSounds* result = 0;
    const BGSSoundKeywordMapping* pmapping = 0;
    if (obj != 0 && obj->formType == 0x2b) {
        TBO_InstanceData* instanceData = arRef.spExtraList.ptr->GetInstanceData();
        BSScrapArray<const BGSKeyword*> soundKeywords;
        static_cast<TESObjectWEAP*>(obj)->CollectSoundKeywords(soundKeywords, reinterpret_cast<const TESObjectWEAP::InstanceData*>(instanceData));
        if (BGSAudio::KeywordListToSoundData(soundKeywords, pmapping)) {
            BSExtraData* extra = arRef.spExtraList.ptr->GetExtraData(0xd2);
            if (extra == 0) {
                result = new ExtraRefWeaponSounds(*pmapping);
                arRef.spExtraList.ptr->AddExtra(result);
            } else {
                result = static_cast<ExtraRefWeaponSounds*>(extra);
                result->soundKeywords = pmapping;
            }
        } else {
            arRef.spExtraList.ptr->RemoveExtra(0xd2);
        }
    }
    return result;
}

}
