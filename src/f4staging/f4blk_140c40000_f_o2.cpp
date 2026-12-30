// src/f4staging/f4blk_140c40000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSoundHandle.h"
#include <atomic>
#include <intrin.h>
#include "BSSimpleList.h"
#include "BSTArray.h"
#include "TESForm.h"

// @f4 0x140c4f010
namespace f4m_140c4f010 {
class Listener_140c4f010
{
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10();
    virtual void OnActiveChanged(void* effect);     // 0x58
};

// src: RTTI
class AbsorbEffect
{
public:
    virtual void v00(); virtual void v01(); virtual void v02();
    virtual void v03(); virtual void v04(); virtual void v05();
    virtual void Update();                          // 0x30
    virtual void FUN_140c4f010();                   // 0x38

    bool IsActive() const { return (~(flags >> 15)) & 1; }
    bool IsBit17() const { return (flags >> 17) & 1; }
    bool IsBit18() const { return (flags >> 18) & 1; }

    char pad08[0x50];
    Listener_140c4f010* listener;   // 0x58
    char pad60[0x84 - 0x60];
    uint32_t flags;                 // 0x84
    uint32_t count;                 // 0x88
};

void FUN_140c4e610(AbsorbEffect* effect);

void AbsorbEffect::FUN_140c4f010()
{
    bool wasActive = IsActive();
    Update();
    if (count)
    {
        if (!IsActive() && IsBit17() && !IsBit18())
            flags &= 0xfffcffff;
    }
    if (count == 0)
        flags |= 0x8000;
    else
        flags &= 0xffff7fff;
    if (!IsActive() && wasActive)
        FUN_140c4e610(this);
    else if (IsActive() && !wasActive)
        flags &= 0xfffffff1;
    if (listener)
    {
        if (IsActive() != wasActive)
            listener->OnActiveChanged(this);
    }
}
}   // namespace f4m_140c4f010

// @f4 0x140c4f0f0
namespace f4m_140c4f0f0 {
// src: PC_PDB_2019 0x140c4f0f0

// Slot 103 is pure in MagicItem; SpellItem's override returns the dword at +0x110 (a type code).
class MagicItem {
public:
    virtual ~MagicItem();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();
    virtual void VirtualSlot30();
    virtual void VirtualSlot31();
    virtual void VirtualSlot32();
    virtual void VirtualSlot33();
    virtual void VirtualSlot34();
    virtual void VirtualSlot35();
    virtual void VirtualSlot36();
    virtual void VirtualSlot37();
    virtual void VirtualSlot38();
    virtual void VirtualSlot39();
    virtual void VirtualSlot40();
    virtual void VirtualSlot41();
    virtual void VirtualSlot42();
    virtual void VirtualSlot43();
    virtual void VirtualSlot44();
    virtual void VirtualSlot45();
    virtual void VirtualSlot46();
    virtual void VirtualSlot47();
    virtual void VirtualSlot48();
    virtual void VirtualSlot49();
    virtual void VirtualSlot50();
    virtual void VirtualSlot51();
    virtual void VirtualSlot52();
    virtual void VirtualSlot53();
    virtual void VirtualSlot54();
    virtual void VirtualSlot55();
    virtual void VirtualSlot56();
    virtual void VirtualSlot57();
    virtual void VirtualSlot58();
    virtual void VirtualSlot59();
    virtual void VirtualSlot60();
    virtual void VirtualSlot61();
    virtual void VirtualSlot62();
    virtual void VirtualSlot63();
    virtual void VirtualSlot64();
    virtual void VirtualSlot65();
    virtual void VirtualSlot66();
    virtual void VirtualSlot67();
    virtual void VirtualSlot68();
    virtual void VirtualSlot69();
    virtual void VirtualSlot70();
    virtual void VirtualSlot71();
    virtual void VirtualSlot72();
    virtual void VirtualSlot73();
    virtual void VirtualSlot74();
    virtual void VirtualSlot75();
    virtual void VirtualSlot76();
    virtual void VirtualSlot77();
    virtual void VirtualSlot78();
    virtual void VirtualSlot79();
    virtual void VirtualSlot80();
    virtual void VirtualSlot81();
    virtual void VirtualSlot82();
    virtual void VirtualSlot83();
    virtual void VirtualSlot84();
    virtual void VirtualSlot85();
    virtual void VirtualSlot86();
    virtual void VirtualSlot87();
    virtual void VirtualSlot88();
    virtual void VirtualSlot89();
    virtual void VirtualSlot90();
    virtual void VirtualSlot91();
    virtual void VirtualSlot92();
    virtual void VirtualSlot93();
    virtual void VirtualSlot94();
    virtual void VirtualSlot95();
    virtual void VirtualSlot96();
    virtual void VirtualSlot97();
    virtual void VirtualSlot98();
    virtual void VirtualSlot99();
    virtual void VirtualSlot100();
    virtual void VirtualSlot101();
    virtual void VirtualSlot102();
    virtual int VirtualSlot103() const;
};

class EffectSetting {
public:
    bool GetFlag(unsigned int uiBit) const { return ((uiFlags >> uiBit) & 1) != 0; }

    void* pUnknown000[14];  // 0x00 .. 0x6F
    unsigned int uiFlags;   // 0x70
};

class EffectItem {
public:
    float fMagnitude;               // 0x00
    unsigned int uiArea;            // 0x04
    unsigned int uiDuration;        // 0x08
    EffectSetting* pEffectSetting;  // 0x10
};

class ActiveEffect {
public:
    virtual ~ActiveEffect();

    bool ShouldUpdate() const;

    bool GetFlag(unsigned int uiBit) const { return ((uiFlags >> uiBit) & 1) != 0; }

    // The slot-103 type codes the extra checks below apply to.
    static bool IsCheckedSpellType(int iType) { return iType == 1 || iType == 4 || iType == 10; }

    unsigned int uiRefCount;          // 0x08 (BSIntrusiveRefCounted)
    void* HitEffectController[4];     // 0x10 (ActiveEffectReferenceEffectController)
    unsigned int PersistentSound[2];  // 0x30 (BSSoundHandle)
    unsigned int hCaster;             // 0x38
    void* spSourceNode;               // 0x40
    MagicItem* pSpell;                // 0x48
    EffectItem* pEffect;              // 0x50
    void* pTarget;                    // 0x58
    void* pSource;                    // 0x60
    void* pHitEffects;                // 0x68
    MagicItem* pDisplacementSpell;    // 0x70
    float fElapsedSeconds;            // 0x78
    float fDuration;                  // 0x7C
    float fMagnitude;                 // 0x80
    unsigned int uiFlags;             // 0x84
};

bool ActiveEffect::ShouldUpdate() const {
    const bool bUpdate = !GetFlag(31);
    if (bUpdate && pSpell && IsCheckedSpellType(pSpell->VirtualSlot103()) && pEffect->pEffectSetting->GetFlag(1) && GetFlag(16)) {
        if (GetFlag(7) || pDisplacementSpell || GetFlag(18) || GetFlag(6) || GetFlag(5)) {
            return true;
        }
        return false;
    }
    return bUpdate;
}
}   // namespace f4m_140c4f0f0

// @f4 0x140c4f340
namespace f4m_140c4f340 {
// src: PC_PDB_2019 0x140c4f340
struct ActiveEffect {
    virtual void Slot0();
    char pad[0x84 - 8];
    uint32_t uiFlags;
    void SetBit(uint32_t m, bool on) { if (on) uiFlags |= m; else uiFlags &= ~m; }
    void EnableAudioVisuals(bool abOn);
};
void ActiveEffect::EnableAudioVisuals(bool abOn)
{
    SetBit(4, !abOn); SetBit(2, !abOn); SetBit(8, !abOn);
}
}   // namespace f4m_140c4f340

// @f4 0x140c4f380
namespace f4m_140c4f380 {
struct Flags_140c4f380 {
    uint32_t value;
    void Set(uint32_t mask) { value |= mask; }
    void Clear(uint32_t mask) { value &= mask; }
};

struct Cls_140c4f380 {
    uint8_t unk00[0x84];
    Flags_140c4f380 flags;
};

extern "C" void FUN_140c4f380(Cls_140c4f380* self, bool enable)
{
    if (enable) {
        self->flags.Set(4);
        std::atomic_signal_fence(std::memory_order_seq_cst);
        self->flags.Set(0x10);
    } else {
        self->flags.Clear(0xfffffffb);
        std::atomic_signal_fence(std::memory_order_seq_cst);
        self->flags.Clear(0xffffffef);
    }
}
}   // namespace f4m_140c4f380

// @f4 0x140c4f3b0
namespace f4m_140c4f3b0 {
class ActiveEffect;

bool FUN_140c4f3b0(const ActiveEffect*)
{
    return false;
}
}   // namespace f4m_140c4f3b0

// @f4 0x140c4f3c0
namespace f4m_140c4f3c0 {
class ActiveEffect;

bool FUN_140c4f3c0(const ActiveEffect*)
{
    return false;
}
}   // namespace f4m_140c4f3c0

// @f4 0x140c4f3d0
namespace f4m_140c4f3d0 {
class BGSSaveGameBuffer;
extern void FUN_140d0a110(BGSSaveGameBuffer *, unsigned);
class BGSSaveGameBuffer {
public:
  virtual ~BGSSaveGameBuffer();
  char *data;
  unsigned capacity, position;
  void FUN_140d09eb0(const void *source, unsigned bytes, unsigned elementSize,
                     unsigned flags);
  template <class T>
  void SaveData(const T *source, unsigned bytes, unsigned flags = 0) {
    if (bytes == sizeof(T)) {
      T value = *source;
      unsigned end = position + sizeof(T);
      if (end > capacity)
        FUN_140d0a110(this, end);
      *reinterpret_cast<T *>(data + position) = value;
      position = end;
    } else {
      FUN_140d09eb0(source, bytes, sizeof(T), flags);
    }
  }
};

class BGSSaveFormBuffer : public BGSSaveGameBuffer {};

class TESForm { char formState[32]; };
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();
    long references;
    void DecRefCount() {
        unsigned remaining = _InterlockedDecrement(&references);
        if ((remaining & 0x3ff) == 0)
            DeleteThis();
    }
};
class Actor : public TESForm {
public:
    BSHandleRefObject handleRef;
};
class MagicTarget;
extern bool FUN_140023740(void *aHandle, void *spSmartPointerOut);
extern void FUN_140d09aa0(BGSSaveGameBuffer *, TESForm const *, unsigned);
extern unsigned FUN_140c6d260(MagicTarget *);
extern void FUN_140d09a20(BGSSaveGameBuffer *, unsigned, unsigned);
extern unsigned FUN_140d09c10(BGSSaveGameBuffer *);
extern void FUN_140d09d80(BGSSaveGameBuffer *, unsigned, unsigned);

struct ReferenceEffect {
    struct Methods {
        void *baseMethods[47];
        unsigned (*GetType)(ReferenceEffect *);
        void (*SaveGame)(ReferenceEffect *, BGSSaveFormBuffer *);
    } *methods;
};
struct EffectListIterator {
    typedef BSSimpleList<ReferenceEffect *> Node;
    Node *node;
    EffectListIterator(Node *p) : node(p) {}
    ReferenceEffect *operator*() const { return node->m_item; }
    void operator++() { node = node->m_pkNext; }
    bool operator!=(const EffectListIterator &end) const { return node != end.node; }
};
struct ActiveEffectReferenceEffectController {
    struct Methods {
        void *baseMethods[33];
        void (*SaveGame)(const ActiveEffectReferenceEffectController *, BGSSaveFormBuffer *);
    } *methods;
    char effectState[24];
};
class ActiveEffect {
    char refCount[8];
    ActiveEffectReferenceEffectController HitEffectController;
    char PersistentSound[8];
    unsigned hCaster;
    void *spSourceNode, *pSpell, *pEffect;
    MagicTarget *pTarget;
    TESForm *pSource;
    BSSimpleList<ReferenceEffect *> *pHitEffects;
    TESForm *pDisplacementSpell;
    float fElapsedSeconds, fDuration, fMagnitude;
    unsigned uiFlags, eConditionStatus;
    unsigned short usUniqueID;
    unsigned eCastingSource;
public:
    virtual void SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) const;
};

// src: PC_PDB_2019 0x140c4f3d0
void ActiveEffect::SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) const
{
    apSaveGameBuffer->SaveData(&fElapsedSeconds, sizeof(float));
    apSaveGameBuffer->SaveData(&fMagnitude, sizeof(float));
    apSaveGameBuffer->SaveData(&fDuration, sizeof(float));
    unsigned uisaveFlags = uiFlags & ~0xc00u;
    apSaveGameBuffer->SaveData(&uisaveFlags, sizeof(uisaveFlags));
    unsigned handle = hCaster;
    Actor *resolved = 0;
    FUN_140023740(&handle, &resolved);
    Actor *caster = resolved;
    FUN_140d09aa0(apSaveGameBuffer, caster, 0);
    if (caster)
        caster->handleRef.DecRefCount();
    FUN_140d09a20(apSaveGameBuffer, pTarget ? FUN_140c6d260(pTarget) : 0, 0);
    FUN_140d09aa0(apSaveGameBuffer, pDisplacementSpell, 0);
    FUN_140d09aa0(apSaveGameBuffer, pSource, 0);

    unsigned count = 0;
    unsigned position = FUN_140d09c10(apSaveGameBuffer);
    for (EffectListIterator node(pHitEffects), end(0); node != end; ++node) {
        ReferenceEffect *effect = *node;
        if (effect) {
            unsigned char chitEffectType = static_cast<unsigned char>(effect->methods->GetType(effect));
            apSaveGameBuffer->SaveData(&chitEffectType, sizeof(chitEffectType));
            effect->methods->SaveGame(effect, apSaveGameBuffer);
            ++count;
        }
    }
    FUN_140d09d80(apSaveGameBuffer, count, position);
    apSaveGameBuffer->FUN_140d09eb0(&eConditionStatus, 4, 4, 0);
    apSaveGameBuffer->SaveData(&usUniqueID, sizeof(usUniqueID));
    HitEffectController.methods->SaveGame(&HitEffectController, apSaveGameBuffer);
    apSaveGameBuffer->FUN_140d09eb0(&eCastingSource, 4, 4, 0);
}
}   // namespace f4m_140c4f3d0

// @f4 0x140c4fa00
namespace f4m_140c4fa00 {
class Node_140c4fa00;

struct Inner_140c4fa00
{
    uint8_t unk00[0x70];
    uint32_t flags;             
};

struct Middle_140c4fa00
{
    uint8_t unk00[0x10];
    Inner_140c4fa00* inner;     
};

struct ListEntry_140c4fa00
{
    Node_140c4fa00* node;       
    ListEntry_140c4fa00* next;  
};

class Node_140c4fa00
{
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unka0();
    virtual void unka8();
    virtual void unkb0();
    virtual void unkb8();
    virtual void unkc0();
    virtual void unkc8();
    virtual void unkd0();
    virtual void unkd8();
    virtual void unke0();
    virtual void unke8();
    virtual void unkf0();
    virtual void unkf8();
    virtual void unk100();
    virtual void unk108();
    virtual void unk110();
    virtual void unk118();
    virtual void unk120();
    virtual void unk128();
    virtual void unk130();
    virtual void unk138();
    virtual void unk140();
    virtual void unk148();
    virtual void unk150();
    virtual void unk158();
    virtual void unk160();
    virtual void unk168();
    virtual void unk170();
    virtual void unk178();
    virtual void unk180();
    virtual void unk188();
    virtual void unk190(void* arg);
};

struct Root_140c4fa00
{
    uint8_t unk00[0x50];
    Middle_140c4fa00* middle;   
    uint8_t unk58[0x10];
    ListEntry_140c4fa00* list;  
};

extern void* DAT_1458cee98;

void FUN_140c50830(Root_140c4fa00* root, void* arg);
void FUN_140f0d920(void* manager, Node_140c4fa00* node);

void FUN_140c4fa00(Root_140c4fa00* root, void* arg)
{
    Inner_140c4fa00* inner = root->middle->inner;
    uint32_t flags = inner->flags;
    if ((uint8_t)(flags >> 0xc) & 1)
        FUN_140c50830(root, arg);

    for (ListEntry_140c4fa00* entry = root->list; entry != 0; entry = entry->next)
    {
        Node_140c4fa00* node = entry->node;
        if (node != 0)
        {
            node->unk190(arg);
            FUN_140f0d920(DAT_1458cee98, node);
        }
    }
}
}   // namespace f4m_140c4fa00

// @f4 0x140c4fa80
namespace f4m_140c4fa80 {
// src: REASONED sets the field to the observed constant.
void SetDwordAt90To4(uint32_t* fields) {
    fields[36] = 0x4;
}
}   // namespace f4m_140c4fa80

// @f4 0x140c4faa0
namespace f4m_140c4faa0 {
// src: PC_PDB_2019 0x140c4faa0 (function name, parameter and local names)
// src: PDB 1.10.155 (class, member, method, parameter and enumeration names, slots, bases, layouts, the save
// helpers' layering)

class TESForm;

// src: PDB 1.10.155 (member)
class BGSSaveLoadBuffer
{
public:
    char* pBuffer;
};

// src: PDB 1.10.155 (members, the virtual destructor, SaveDataEndian, ExpandBuffer, SaveFormID, the SaveData overload
// used here and SaveSimpleData, with their parameters); SaveData writes a value of its own size directly and hands any
// other size to SaveDataEndian, and SaveSimpleData grows the buffer when needed, as the game's own copies of them do
// (SaveData for unsigned char 0x140043f00; SaveSimpleData<unsigned char> 0x1400419d0)
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveDataEndian(const void* apData, unsigned int auiSize, unsigned int auiElementSize,
                        unsigned int aiUnusuedMetaDataArg);

    void SaveData(const unsigned char* apData, unsigned int auiSize, unsigned int aiUnusuedMetaDataArg)
    {
        if (auiSize == sizeof(unsigned char))
            SaveSimpleData(*apData);
        else
            SaveDataEndian(apData, auiSize, sizeof(unsigned char), aiUnusuedMetaDataArg);
    }
    unsigned int GetBufferPosition() const { return iBufferPosition; }
    unsigned int StartVariableSizedValue();
    void SaveVariableSizedValue(unsigned int aiVariableValue);
    void SaveVariableSizedValue(unsigned int aiVariableValue, unsigned int aiPosition);
    void SaveFormID(const TESForm* apForm, unsigned int aiUnusuedMetaDataArg);

    template <class T>
    void SaveSimpleData(T aData)
    {
        unsigned int newPosition = iBufferPosition + sizeof(T);
        if (newPosition > iBufferSize)
            ExpandBuffer(newPosition);
        *reinterpret_cast<T*>(Buffer.pBuffer + iBufferPosition) = aData;
        iBufferPosition = newPosition;
    }

protected:
    void ExpandBuffer(unsigned int);

    BGSSaveLoadBuffer Buffer;
    unsigned int iBufferSize;
    unsigned int iBufferPosition;
};

// src: PDB 1.10.155 (base)
class BGSSaveFormBuffer : public BGSSaveGameBuffer
{
};

class BGSLoadFormBuffer;

// src: PDB 1.10.155 (the virtual destructor)
class TESForm
{
public:
    virtual ~TESForm();
};

namespace EffectArchetypes
{
    // src: PDB 1.10.155 (the enumeration's name; its enumerators are not needed here)
    enum ArchetypeID
    {
    };
}

// src: PDB 1.10.155 (base, the archetype in its data, QEffectArchetype; the size of the part used here)
class EffectSetting : public TESForm
{
public:
    EffectArchetypes::ArchetypeID QEffectArchetype() const { return eArchetype; }

private:
    uint8_t unknown008[0xC8];
    EffectArchetypes::ArchetypeID eArchetype;
};

// src: PDB 1.10.155 (member; the size, 0x28)
class EffectItem
{
public:
    uint8_t unknown000[0x10];
    EffectSetting* pEffectSetting;
    uint8_t unknown018[0x10];
};

// src: PDB 1.10.155 (base, GetEffectItemIndex)
class MagicItem : public TESForm
{
public:
    unsigned int GetEffectItemIndex(EffectItem* apEffect) const;
};

// src: PDB 1.10.155 (the virtual destructor, slots 1 to 10, SaveGame and LoadGame in slots 11 and 12, members,
// SaveActiveEffect; the size, 0x98)
class ActiveEffect
{
public:
    virtual ~ActiveEffect();
    virtual void unknownVirtual008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) const;
    virtual void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);

    void SaveActiveEffect(BGSSaveFormBuffer* apSaveGameBuffer) const;

private:
    uint8_t unknown008[0x40];
    MagicItem* pSpell;
    EffectItem* pEffect;
    uint8_t unknown058[0x40];
};

// Saves the effect's spell and the index of its effect item in the spell, the effect's archetype, then the effect's
// own data behind a size reserved in front of it and filled in after it. The metadata argument is unused by these
// writes and the game's code shows no value for it: written 0.
void ActiveEffect::SaveActiveEffect(BGSSaveFormBuffer* apSaveGameBuffer) const
{
    apSaveGameBuffer->SaveFormID(pSpell, 0);
    unsigned char ceffectIndex = static_cast<unsigned char>(pSpell->GetEffectItemIndex(pEffect));
    apSaveGameBuffer->SaveData(&ceffectIndex, sizeof(ceffectIndex), 0);
    apSaveGameBuffer->SaveVariableSizedValue(pEffect->pEffectSetting->QEffectArchetype());
    unsigned int sizePosition = apSaveGameBuffer->StartVariableSizedValue();
    unsigned int dataStart = apSaveGameBuffer->GetBufferPosition();
    SaveGame(apSaveGameBuffer);
    apSaveGameBuffer->SaveVariableSizedValue(apSaveGameBuffer->GetBufferPosition() - dataStart, sizePosition);
}
}   // namespace f4m_140c4faa0

// @f4 0x140c4fb60
namespace f4m_140c4fb60 {
class Actor;
class TESBoundObject;
class TESForm {
public:
    virtual ~TESForm();
};
struct EffectSetting {
    char effectState[0xd0];
    int archetype;
};
class EffectItem {
public:
    char effectData[0x10];
    EffectSetting* pEffectSetting;
};
class MagicItem : public TESForm {
    char formState[0x90];
    struct Effects : BSTArrayHeapAllocator, BSTArrayBase {} effects;
public:
    EffectItem* GetEffectItemByIndex(unsigned index) const {
        return index < effects.size ? static_cast<EffectItem**>(effects.data)[index] : 0;
    }
};
class BGSLoadGameBuffer {
public:
    char bufferState[0x24];
    unsigned currentOffset;
};
class BGSLoadFormBuffer : public BGSLoadGameBuffer {};
extern bool FUN_140d06bc0(BGSLoadGameBuffer* self, unsigned& aiFormID);
extern TESForm* FUN_140152c90(unsigned aiSearchID);
extern void FUN_140d06e20(BGSLoadGameBuffer* self, void* apData, unsigned auiSize, unsigned auiElementSize);
extern unsigned FUN_140d06dc0(BGSLoadGameBuffer* self);
class ActiveEffect {
public:
    struct Methods {
        void* effectMethods[12];
        void (*LoadGame)(ActiveEffect*, BGSLoadFormBuffer*);
    } *methods;
    static ActiveEffect* LoadActiveEffect(BGSLoadFormBuffer* apLoadGameBuffer);
};
extern ActiveEffect* FUN_140c6b110(Actor* apCaster,int aeCastingSource,MagicItem* apSpell,EffectItem* apEffectItem,TESBoundObject* apSource,bool abWornEnchantment);
extern const char DAT_142d2d470[];
extern void FUN_140cd9da0(const char* format,...);

// src: PC_PDB_2019 0x140c4fb60
ActiveEffect* ActiveEffect::LoadActiveEffect(BGSLoadFormBuffer* apLoadGameBuffer) {
    unsigned formID = 0;
    FUN_140d06bc0(apLoadGameBuffer, formID);
    MagicItem* spell = dynamic_cast<MagicItem*>(FUN_140152c90(formID));
    unsigned char ceffectIndex = 0;
    FUN_140d06e20(apLoadGameBuffer, &ceffectIndex, 1, 1);
    unsigned savedArchetype = FUN_140d06dc0(apLoadGameBuffer);
    EffectItem* effect = spell ? spell->GetEffectItemByIndex(ceffectIndex) : 0;
    int archetype = effect ? effect->pEffectSetting->archetype : -1;
    unsigned size = FUN_140d06dc0(apLoadGameBuffer);
    unsigned start = apLoadGameBuffer->currentOffset;
    ActiveEffect* result = 0;
    if (static_cast<unsigned>(archetype) == savedArchetype) {
        result = FUN_140c6b110(0, 4, spell, effect, 0, false);
        result->methods->LoadGame(result, apLoadGameBuffer);
    }
    if (apLoadGameBuffer->currentOffset < start + size)
        apLoadGameBuffer->currentOffset = start + size;
    if (!result)
        FUN_140cd9da0(DAT_142d2d470, ceffectIndex, savedArchetype);
    return result;
}
}   // namespace f4m_140c4fb60

// @f4 0x140c4fcb0
namespace f4m_140c4fcb0 {
extern "C" void FUN_140023870(void* a, void* b);

struct RefCountBase_140c4fcb0 {
    void** vtable;
    volatile long refCount;
    uint32_t unk0c;
};

struct RefCounted_140c4fcb0 {
    uint8_t unk00[0x20];
    RefCountBase_140c4fcb0 base;
};

extern "C" bool FUN_140c4fcb0(void* self, void* other)
{
    uint32_t id = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0x38);
    void* result = nullptr;
    uint32_t key = id;
    FUN_140023870(&key, &result);
    RefCounted_140c4fcb0* obj = static_cast<RefCounted_140c4fcb0*>(result);
    bool same = (obj == other);
    if (obj != nullptr) {
        RefCountBase_140c4fcb0* base = &obj->base;
        long prev = _InterlockedExchangeAdd(&base->refCount, -1);
        if (((prev - 1) & 0x3FF) == 0) {
            void** vtbl = base->vtable;
            reinterpret_cast<void(*)(RefCountBase_140c4fcb0*)>(vtbl[1])(base);
        }
    }
    return same;
}
}   // namespace f4m_140c4fcb0

// @f4 0x140c4fd20
namespace f4m_140c4fd20 {
class BGSLocalizedString
{
public:
	const char*	QString() const;	// 00
private:
	const char*	pString;		// 00
};

// Effect setting flags used for sorting: bit 9 flags an effect without a duration,
// bit 10 one without a magnitude. Both sort as if they held the largest value.
class EffectSetting
{
public:
	bool	IsNoDuration() const { return (uiFlags & 0x200) != 0; }
	bool	IsNoMagnitude() const { return (uiFlags & 0x400) != 0; }

	void*		pUnk00;			// 00
	void*		pUnk08;			// 08
	void*		pUnk10;			// 10
	void*		pUnk18;			// 18
	void*		pUnk20;			// 20
	void*		pUnk28;			// 28
	void*		pUnk30;			// 30
	void*		pUnk38;			// 38
	void*		pUnk40;			// 40
	void*		pUnk48;			// 48
	void*		pUnk50;			// 50
	void*		pUnk58;			// 58
	void*		pUnk60;			// 60
	void*		pUnk68;			// 68
	unsigned int	uiFlags;		// 70
};

class EffectItem
{
public:
	void*				pUnk00;			// 00
	void*				pUnk08;			// 08
	EffectSetting*			pEffectSetting;		// 10

	const BGSLocalizedString&	GetEffectName() const;
};

class ActiveEffect
{
public:
	virtual int	Compare(ActiveEffect* apCompare);	// 00
	void*		pUnk08;			// 08
	void*		pUnk10;			// 10
	void*		pUnk18;			// 18
	void*		pUnk20;			// 20
	void*		pUnk28;			// 28
	void*		unkPersistentSound;	// 30
	void*		hCaster;		// 38
	void*		spSourceNode;		// 40
	void*		pSpell;			// 48
	EffectItem*	pEffect;		// 50
	void*		pTarget;		// 58
	void*		pSource;		// 60
	void*		pHitEffects;		// 68
	void*		pDisplacementSpell;	// 70
	float		fElapsedSeconds;	// 78
	float		fDuration;		// 7c
	float		fMagnitude;		// 80
	unsigned int	uiFlags;		// 84
	int		eConditionStatus;	// 88
	unsigned short	usUniqueID;		// 8c
	int		eCastingSource;		// 90

	float		GetMagnitude() const;
};

int BSsprintf(char* apBuffer, size_t auiBufferSize, const char* apFormat, ...);

// src: PC_PDB_2019 0x140c4fd20
int ActiveEffect::Compare(ActiveEffect* apCompare)
{
	char		ucompare1[0x100];
	char		ucompare2[0x100];
	EffectItem*	pEffect;

	pEffect = this->pEffect;
	BSsprintf(ucompare2, 0x100, "%c%.30s%.1f%.1f", 'A',
		pEffect->GetEffectName().QString(),
		pEffect->pEffectSetting->IsNoMagnitude() ? 1000.0f : this->GetMagnitude(),
		pEffect->pEffectSetting->IsNoDuration() ? 1000.0f : this->fDuration);

	pEffect = apCompare->pEffect;
	BSsprintf(ucompare1, 0x100, "%c%.30s%.1f%.1f", 'A',
		pEffect->GetEffectName().QString(),
		pEffect->pEffectSetting->IsNoMagnitude() ? 1000.0f : apCompare->GetMagnitude(),
		pEffect->pEffectSetting->IsNoDuration() ? 1000.0f : apCompare->fDuration);

	return _stricmp(ucompare2, ucompare1);
}
}   // namespace f4m_140c4fd20

// @f4 0x140c4fe80
namespace f4m_140c4fe80 {
class ReferenceEffect;

class ActiveEffect
{
public:
    class HitEffectVisitor
    {
    public:
        virtual ~HitEffectVisitor();
        virtual int Visit(ReferenceEffect* apEffect);
    };

    void ForEachHitEffect(HitEffectVisitor& arVisitor);

    char pad0[0x68];
    BSSimpleList<ReferenceEffect*>* pHitEffects;
};

// src: PC_PDB_2019 0x140c4fe80
void ActiveEffect::ForEachHitEffect(HitEffectVisitor& arVisitor)
{
    int result = 1;
    for (BSSimpleList<ReferenceEffect*>* node = pHitEffects; node && (node->m_pkNext || node->m_item) && result == 1; node = node->m_pkNext)
        result = arVisitor.Visit(node->m_item);
}
}   // namespace f4m_140c4fe80

// @f4 0x140c4fee0
namespace f4m_140c4fee0 {
class Actor;
class EffectItem;
class HandleManager;
class MagicItem;
class MagicTarget;
class NiNode;

// src: PC_PDB_2019 ActiveEffect layout
class BSIntrusiveRefCounted {
    uint32_t refCount;
};

// src: PC_PDB_2019 ActiveEffect layout
class ActiveEffectReferenceEffectController {
    // The controller is embedded. Its internals are unused here.
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
};

// src: PC_PDB_2019 GetSmartPointer declaration
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle {
    uint32_t handle;
};

template <class T, class Handle>
class BSPointerHandle : public Handle {};

template <class T>
class NiPointer {
public:
    NiPointer() : object(nullptr) {}

    ~NiPointer()
    {
        if (object)
            object->DecRefCount();
    }

    T* get() const { return object; }

private:
    T* object;
};

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>>& handle,
                                NiPointer<T>& pointer) throw();
};

// src: RTTI and modding community
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis() throw();

    void DecRefCount()
    {
        if ((_InterlockedDecrement(&refCount) & kReferenceCountMask) == 0)
            DeleteThis();
    }

private:
    enum { kReferenceCountMask = 0x3ff };
    volatile long refCount;
};

// src: modding community and the position member access
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    // Partial layout. Only the inherited reference count and position are used.
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    __m128 position;
};

// src: PC_PDB_2019 Actor layout
class Actor : public TESObjectREFR {};

// src: PC_PDB_2019 callee declaration
class EffectItem {
public:
    int GetArea() const;
};

// src: PC_PDB_2019 callee declaration
class MagicTarget {
public:
    Actor* GetTargetAsActor();
};

extern const float DAT_14372d328;

// src: PC_PDB_2019 ActiveEffect layout
class ActiveEffect : public BSIntrusiveRefCounted {
public:
    virtual ~ActiveEffect();
    bool InRange(Actor* apCasterOverride) const;

private:
    // src: reasoned accessors for effect range and participants
    int GetArea() const { return pEffect ? pEffect->GetArea() : 0; }
    Actor* GetTargetActor() const { return pTarget ? pTarget->GetTargetAsActor() : nullptr; }

    Actor* ResolveCaster(Actor* caster) const
    {
        if (!caster) {
            NiPointer<Actor> spcaster;
            BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(
                decltype(hCaster)(hCaster), spcaster);
            caster = spcaster.get();
        }
        return caster;
    }

    static bool ContainsTarget(Actor* caster, Actor* target, int area)
    {
        if (!target || !caster || (area <= 0 && target != caster))
            return false;

        const float range = static_cast<float>(area) * DAT_14372d328;
        __m128 displacement = _mm_sub_ps(caster->position, target->position);
        displacement = _mm_mul_ps(displacement, displacement);
        __m128 yz = _mm_shuffle_ps(displacement, displacement, _MM_SHUFFLE(2, 1, 2, 1));
        displacement = _mm_add_ss(displacement, yz);
        yz = _mm_shuffle_ps(yz, yz, _MM_SHUFFLE(1, 1, 1, 1));
        displacement = _mm_add_ss(displacement, yz);
        return range * range >= _mm_cvtss_f32(displacement);
    }

    ActiveEffectReferenceEffectController HitEffectController;
    BSSoundHandle PersistentSound;
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> hCaster;
    NiPointer<NiNode> spSourceNode;
    MagicItem* pSpell;
    EffectItem* pEffect;
    MagicTarget* pTarget;
};

// src: PC_PDB_2019 0x140c4fee0
bool ActiveEffect::InRange(Actor* apCasterOverride) const
{
    return ContainsTarget(ResolveCaster(apCasterOverride), GetTargetActor(), GetArea());
}
}   // namespace f4m_140c4fee0

// @f4 0x140c4ffd0
namespace f4m_140c4ffd0 {
// src: reasoned (effect setting data; flag bit 28 at 0x70)
struct EffectSetting_140c4ffd0
{
    bool IsDetrimental() const { return (flags >> 28) & 1; }

    uint8_t  unk00[0x70];
    uint32_t flags; // 0x70
};

// src: reasoned
struct EffectItem_140c4ffd0
{
    uint8_t                  unk00[0x10];
    EffectSetting_140c4ffd0* setting; // 0x10
};

// src: RTTI
class AbsorbEffect
{
public:
    bool FUN_140c4ffd0() const;

    uint8_t               unk00[0x50];
    EffectItem_140c4ffd0* effect; // 0x50
};

// Virtual slot 19: whether the effect is beneficial (setting flag bit 28 clear).
bool AbsorbEffect::FUN_140c4ffd0() const
{
    return !effect->setting->IsDetrimental();
}
}   // namespace f4m_140c4ffd0

// @f4 0x140c4fff0
namespace f4m_140c4fff0 {
class ActiveEffect;

bool FUN_140c4fff0(const ActiveEffect*)
{
    return false;
}
}   // namespace f4m_140c4fff0
