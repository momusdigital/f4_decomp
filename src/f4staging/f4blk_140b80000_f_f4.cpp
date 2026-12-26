// src/f4staging/f4blk_140b80000_f_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x140b8f220
namespace f4m_140b8f220 {
class TESForm {
public:
    enum FormType : uint8_t { kBook = 0x1e, kNote = 0x32 };
    virtual ~TESForm();

    void* formData;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    FormType formType;
};
class TESBoundObject : public TESForm {};
class BGSListForm : public TESForm {
public:
    int GetItemIndex(const TESForm*) const;
};
class Actor;
class BGSEquipSlot;

class PlayerCharacter {
public:
    class ScopedInventoryChangeMessageContext {
    public:
        ScopedInventoryChangeMessageContext(bool suppressChangeMessages, bool suppressEquipMessages);
        ~ScopedInventoryChangeMessageContext();

    private:
        bool suppressChangeMessages;
        bool suppressEquipMessages;
    };
};

namespace InventoryInterface {
class Handle {
public:
    explicit Handle(const unsigned int& id);
    ~Handle();

private:
    unsigned int id;
};
}

extern "C" InventoryInterface::Handle* FUN_1401a34b0(InventoryInterface::Handle*, const unsigned int&);
inline InventoryInterface::Handle::Handle(const unsigned int& id) { FUN_1401a34b0(this, id); }

class ActorEquipManager {
public:
    bool ToggleEquipItem(Actor*, const InventoryInterface::Handle&, unsigned int, const BGSEquipSlot*, bool, bool);
};
class BGSInventoryInterface {
public:
    static bool IsValidHandle(const unsigned int&);
    TESBoundObject* GetObjectA(const unsigned int&) const;
};

namespace MiscStatManager {
void SendStatUpdateEvent(const BSFixedString& stat);
}

extern "C" bool FUN_1401e14d0(unsigned int category, const BSFixedString& stat, const char* label, int delta, bool track);
extern Actor* DAT_145aa4388;
extern ActorEquipManager* DAT_1459d75c8;
extern BGSInventoryInterface* DAT_1458d4980;
extern BGSListForm* DAT_1459da5f0;
extern const BSFixedString DAT_1458df480;

class PipboyInventoryMenu {
public:
    static void UseItem(unsigned int handleID, unsigned int stackIndex, bool& used, bool& openedBook);

private:
    static void PlayHolotape(TESBoundObject* object);
    static bool ReadItem(TESBoundObject* object, unsigned int handleID, unsigned int stackIndex, bool& openedBook);
};

// src: PC_PDB_2019 0x140b8f220
void PipboyInventoryMenu::UseItem(unsigned int handleID, unsigned int stackIndex, bool& used, bool& openedBook) {
    if (!BGSInventoryInterface::IsValidHandle(handleID))
        return;

    PlayerCharacter::ScopedInventoryChangeMessageContext suppressMessages(true, false);
    {
        const InventoryInterface::Handle handle(handleID);
        used = DAT_1459d75c8->ToggleEquipItem(DAT_145aa4388, handle, stackIndex, nullptr, true, false);
    }
    if (used) {
        TESBoundObject* object = DAT_1458d4980->GetObjectA(handleID);
        if (object) {
            const TESForm::FormType formType = object->formType;
            if (formType == TESForm::kNote) {
                PlayHolotape(object);
                if (DAT_1459da5f0 && DAT_1459da5f0->GetItemIndex(object) >= 0) {
                    FUN_1401e14d0(7, DAT_1458df480, DAT_1458df480.QString(), 1, true);
                    MiscStatManager::SendStatUpdateEvent(DAT_1458df480);
                }
            } else if (formType == TESForm::kBook) {
                used = ReadItem(object, handleID, stackIndex, openedBook);
            }
        }
    }
}
}   // namespace f4m_140b8f220

// @f4 0x140b8f370
namespace f4m_140b8f370 {
// src: PC_PDB_2019 0x140b8f370
class TESForm { public: char formData[0x1a]; unsigned char formType; };
class TESBoundObject : public TESForm {};
class BGSInventoryItem { public: TESBoundObject* object; };
class TBO_InstanceData { public: virtual ~TBO_InstanceData(); long refCount; };
class BGSObjectInstance {
public:
    BGSObjectInstance(TESForm*,TBO_InstanceData*);
    TESForm* form;
    TBO_InstanceData* instance;
    ~BGSObjectInstance() { TBO_InstanceData* data = instance; if (data && !_InterlockedDecrement(&data->refCount)) delete data; }
};
template<class T,class Alloc> class BSTArray : public Alloc, public BSTArrayBase {};
void FUN_141b10d00(BSTArrayBase*);
void FUN_141b10fc0(BSTArrayBase*);
class BSTSmallArrayHeapAllocatorCore {
public:
    unsigned capacity:31, local:1;
    union { void* heap; unsigned inlineValues[4]; };
    void Deallocate();
};
class StackData : public BSTSmallArrayHeapAllocatorCore, public BSTArrayBase {
public:
    StackData() { capacity = 0; local = 1; FUN_141b10d00(this); }
    ~StackData() { if (local || heap) { Deallocate(); size = 0; } FUN_141b10fc0(this); }
};
typedef BSTArray<unsigned,BSTArrayHeapAllocator> StackIDs;
struct StackVisitor { StackData& output; };
void FUN_140b92590(StackIDs&,const StackVisitor&);
struct DropHandle { unsigned value; };
class PlayerCharacter {
public:
    class ScopedInventoryChangeMessageContext {
    public:
        bool previous[2];
        ScopedInventoryChangeMessageContext(bool,bool);
        ~ScopedInventoryChangeMessageContext();
    };
    struct Methods {
        void* preceding[235];
        DropHandle* (*Drop)(PlayerCharacter*,DropHandle*,const BGSObjectInstance&,StackData&,unsigned,void*,void*);
    }* methods;
};
class BGSInventoryInterface {
public:
    TESBoundObject* GetObjectA(const unsigned&) const;
    bool IsItemQuestObject(const unsigned&,unsigned) const;
    const BGSInventoryItem* RequestInventoryItem(const unsigned&) const;
};
extern BGSInventoryInterface* DAT_1458d4980;
extern PlayerCharacter* DAT_145aa4388;
extern const char* DAT_14372e750;
extern const char* DAT_143731900;
namespace SendHUDMessage { void ShowHUDMessage(const char*,const char*,bool,bool); }
class PipboyInventoryMenu {
public: static void DropItem(unsigned handleID,StackIDs& stackIDs,unsigned auiCount);
};
void PipboyInventoryMenu::DropItem(unsigned handleID,StackIDs& stackIDs,unsigned auiCount) {
    PlayerCharacter::ScopedInventoryChangeMessageContext scopedMessageContext(true,false);
    TESBoundObject* object = DAT_1458d4980->GetObjectA(handleID);
    if (object) {
        if (stackIDs.size && DAT_1458d4980->IsItemQuestObject(handleID,static_cast<unsigned*>(stackIDs.data)[0])) {
            SendHUDMessage::ShowHUDMessage(DAT_14372e750,0,true,true);
        } else if (object->formType == 0x2f) {
            SendHUDMessage::ShowHUDMessage(DAT_143731900,0,true,true);
        } else {
            const BGSInventoryItem* item = DAT_1458d4980->RequestInventoryItem(handleID);
            if (item) {
                StackData stackDataA;
                StackVisitor visitor = {stackDataA};
                FUN_140b92590(stackIDs,visitor);
                BGSObjectInstance instance(item->object,0);
                DropHandle result;
                DAT_145aa4388->methods->Drop(DAT_145aa4388,&result,instance,stackDataA,auiCount,0,0);
            }
        }
    }
}
}   // namespace f4m_140b8f370
