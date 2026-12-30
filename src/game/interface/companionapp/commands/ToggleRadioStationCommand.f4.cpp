// Functions of game/interface/companionapp/commands/ToggleRadioStationCommand in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stddef.h>
#include "shared/PipboyValue.h"
#include "MemoryManager.h"

// @f4 0x1409fbb40  game/interface/companionapp/commands/ToggleRadioStationCommand.cpp:56
struct BSFixedString {
  const char *text;
};

extern void BSCRC32_GenerateCRC_uint64(unsigned *result, const char *key, unsigned seed);

template <class Value> struct PropertyIndex {
  struct Entry {
    BSFixedString key;
    Value value;
    Entry *next;
  };
  unsigned long long tableStorage;
  unsigned allocation;
  unsigned capacity;
  unsigned freeCount;
  unsigned freePosition;
  Entry *sentinel;
  void *allocator;
  Entry *entries;

  Entry *locate(const BSFixedString &key) const {
    unsigned hash;
    BSCRC32_GenerateCRC_uint64(&hash, key.text, 0);
    Entry *found = 0;
    if (entries) {
      Entry *entry = entries + (hash & (capacity - 1));
      if (entry && entry->next) {
        do {
          if (entry->key.text == key.text) {
            found = entry;
            break;
          }
          entry = entry->next;
        } while (entry && entry != sentinel);
      }
    }
    return found;
  }
  bool find(const BSFixedString &key, Value &result) const {
    Entry *found = locate(key);
    bool present = found != 0;
    if (present)
      result = found->value;
    return present;
  }
};

struct JsonValue;
struct BinarySerializer;

template <class T> struct PipboyScalar : PipboyValue {
  T value;
  void set(T replacement) {
    if (value != replacement) {
      value = replacement;
      changed();
    }
  }
};

class PipboyObject : public PipboyValue {
public:
  PropertyIndex<PipboyValue *> fields;
  template <class T> T *get(const BSFixedString &name) const {
    PipboyValue *property = 0;
    fields.find(name, property);
    return static_cast<T *>(property);
  }
};

class PipboyRadioData {
public:
    const PipboyObject *GetRadioStation(unsigned int auiId) const;
};

struct PipboyDataManager {
    char pad[0xa28];
    PipboyRadioData RadioData;
};

class BGSNote;
class PlayerCharacter {
public:
    void StopHolotape(BGSNote *apHolotape);
};

struct RadioState {
    char pad[0x1ac];
    float fFrequency;
};

namespace RadioManager {
void EnablePlayerRadio(bool abEnable, bool abPlayOnOffSound);
}

extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(char *apInstanceBuffer, unsigned int *apuiInitFence);
extern void *MemoryManager_Allocate(MemoryManager *self, unsigned long long aSize, unsigned int auiAlignment, bool abAlignmentRequired);

class PipboyCommandResult {
public:
    PipboyCommandResult(unsigned int auiCommandId, bool abSuccess, bool abRefresh);
    static void *operator new(size_t aSize) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Allocate(reinterpret_cast<MemoryManager *>(MemoryManager_Instance_cbuffer), aSize, 0, false);
    }
    char data[0x10];
};

class PipboyCommand {
public:
    virtual ~PipboyCommand();
    unsigned int uiCommandId;
    char pad[0x28 - 0xc];
};

class ToggleRadioStationCommand : public PipboyCommand {
public:
    virtual const PipboyCommandResult *DoExecute();
    unsigned int uiRadioStationId;
};

extern PipboyDataManager *BSTSingletonSDMBase_pinstanceS_PipboyDataManager;
extern RadioState *BSTSingletonSDMBase_pinstanceS_PipboyManager;
extern PlayerCharacter *pPlayer_2;
extern BSFixedString PipboyRadioData_StationFrequencyKeySC, PipboyRadioData_StationActiveKeySC;

// src: PC_PDB_2019 0x1409fbb40
const PipboyCommandResult *ToggleRadioStationCommand::DoExecute() {
    const PipboyObject *station = BSTSingletonSDMBase_pinstanceS_PipboyDataManager->RadioData.GetRadioStation(uiRadioStationId);
    float frequency = station->get<PipboyScalar<float> >(PipboyRadioData_StationFrequencyKeySC)->value;
    bool active = station->get<PipboyScalar<bool> >(PipboyRadioData_StationActiveKeySC)->value;
    if (active) {
        RadioManager::EnablePlayerRadio(false, true);
    } else {
        RadioManager::EnablePlayerRadio(true, true);
        BSTSingletonSDMBase_pinstanceS_PipboyManager->fFrequency = frequency;
        pPlayer_2->StopHolotape(0);
    }
    return new PipboyCommandResult(uiCommandId, true, false);
}
