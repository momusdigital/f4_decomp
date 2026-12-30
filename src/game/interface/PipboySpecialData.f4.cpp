// Functions of game/interface/PipboySpecialData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSFixedString.h"
#include "MemoryManager.h"
#include "TESForm.h"
#include "BSTEventSink.h"
#include "shared/PipboyDataGroup.h"

// @f4 0x140c3f8e0  game/interface/PipboySpecialData.cpp:122
class BSFixedStringCS {
public:
  explicit BSFixedStringCS(const char *);
  ~BSFixedStringCS();
  const char *data;
};
template <class T, int Limit> class DynamicMemoryManagementPol {
protected:
  // @f4-second-body 0x140043110
  size_t Allocate(size_t count, T *&out) {
    if (count > static_cast<size_t>(Limit))
      count = static_cast<size_t>(Limit);
    out = static_cast<T *>(
        MemoryManager::Instance().Allocate(count * sizeof(T), 0, false));
    return out ? count : 0;
  }
};
extern char str_empty[];
template <class T, int Limit, template <class, int> class Allocator>
class BSStringT : public Allocator<T, Limit> {
public:
  T *pString;
  unsigned short sLen, sMaxLen;
  BSStringT() : pString(0), sLen(0), sMaxLen(0) {}
  BSStringT(const BSStringT &other) : pString(0), sLen(0), sMaxLen(0) {
    Set(other.c_str(), 0);
  }
  const T *c_str() const { return pString ? pString : str_empty; }
  // @f4-second-body 0x140044040
  bool Set(const T *apString, size_t auiMaxLen) {
    size_t sourceLength = apString ? strlen(apString) : 0;
    if (auiMaxLen == 0)
      auiMaxLen = sourceLength + 1;
    else
      ++auiMaxLen;
    T *previous = pString;
    if (auiMaxLen > sMaxLen) {
      size_t allocated = this->Allocate(auiMaxLen, pString);
      sMaxLen =
          static_cast<unsigned short>(allocated <= 65535 ? allocated : 65535);
      if (sMaxLen < auiMaxLen)
        auiMaxLen = sMaxLen;
    }
    if (auiMaxLen <= sourceLength)
      sourceLength = auiMaxLen - 1;
    if (pString) {
      if (apString) {
        if (sMaxLen >= 1) {
          size_t bytes = sMaxLen < sourceLength ? sMaxLen : sourceLength;
          if (apString + sourceLength > pString && pString + bytes > apString)
            memmove_s(pString, bytes, apString, sourceLength);
          else
            memcpy_s(pString, bytes, apString, sourceLength);
          pString[sourceLength] = 0;
          sLen = static_cast<unsigned short>(
              sourceLength <= 65535 ? sourceLength : 65535);
        } else
          sLen = 0;
      } else if (auiMaxLen) {
        *pString = 0;
        sLen = 0;
      } else {
        pString = 0;
        sLen = 0;
        sMaxLen = 0;
      }
      if (previous != pString && previous)
        MemoryManager::Instance().Deallocate(previous, false);
    }
    return sourceLength != 0;
  }
  ~BSStringT() {
    T *buffer = pString;
    if (buffer) {
      MemoryManager::Instance().Deallocate(buffer, false);
      pString = 0;
    }
  }
};
typedef BSStringT<char, -1, DynamicMemoryManagementPol> DynamicString;
class BSString : public DynamicString {};
class TESDescription {
public:
  void Get(BSString *, TESForm *);
};
class ActorValueInfo : public TESForm {
public:
  char fullName[0x10];
  TESDescription description;
  const char *GetActorValueName() const;
};
class PipboyValue {
public:
  PipboyValue(size_t);
  virtual ~PipboyValue();
  unsigned uiId;
  bool dirtyGame, dirtyCompanion;
  PipboyValue *parent;
  static void *operator new(size_t size) {
    return MemoryManager::Instance().Allocate(size, 0, false);
  }
};
template <class T> class PipboyPrimitiveValue : public PipboyValue {
public:
  PipboyPrimitiveValue(T initial, PipboyValue *owner)
      : PipboyValue(reinterpret_cast<size_t>(owner)), value(initial) {}
  T value;
};
template <>
PipboyPrimitiveValue<DynamicString>::PipboyPrimitiveValue(DynamicString,
                                                          PipboyValue *);
class PipboyObject : public PipboyValue {
public:
  char members[0x98 - sizeof(PipboyValue)];
  PipboyObject(PipboyValue *);

private:
  void AddMember(const BSFixedString &, PipboyValue *);

public:
  template <class T>
  PipboyPrimitiveValue<T> &CreateMember(const BSFixedString &name,
                                        const T &value) {
    PipboyPrimitiveValue<T> *member = new PipboyPrimitiveValue<T>(value, this);
    AddMember(name, member);
    return *member;
  }
};
template <>
PipboyPrimitiveValue<BSFixedStringCS> &
PipboyObject::CreateMember(const BSFixedString &, const BSFixedStringCS &);
class PipboyArray : public PipboyValue {
public:
  PipboyObject *AddObject() {
    PipboyObject *member = new PipboyObject(this);
    AddElement(member);
    return member;
  }

private:
  void AddElement(PipboyValue *);
};
namespace ActorValueEvents {
struct ActorValueChangedEvent;
}
template <class T> class BSTEventSource {
public:
  void RegisterSink(BSTEventSink<T> *);
};
class PlayerCharacter {
public:
  char actorState[0x60];
  BSTEventSource<ActorValueEvents::ActorValueChangedEvent> valueChanged;
};
extern PlayerCharacter *pPlayer_2;
extern ActorValueInfo *PipboySpecialData_SpecialStatTypesSC[7];
extern BSFixedString PipboySpecialData_SpecialNameKeySC, PipboySpecialData_SpecialValueKeySC, PipboySpecialData_SpecialModifierKeySC, PipboySpecialData_SpecialDescriptionKeySC;
class PipboySpecialData
    : public PipboyDataGroup,
      public BSTEventSink<ActorValueEvents::ActorValueChangedEvent> {
public:
  PipboyArray &rSpecialsArray;
  virtual void Populate(bool);

private:
  void UpdateSpecial(PipboyObject &, const ActorValueInfo &);
};
// src: PC_PDB_2019 0x140c3f8e0
void PipboySpecialData::Populate(bool) {
  pPlayer_2->valueChanged.RegisterSink(this);
  for (unsigned i = 0; i < 7; ++i) {
    ActorValueInfo *info = PipboySpecialData_SpecialStatTypesSC[i];
    PipboyArray &values = rSpecialsArray;
    PipboyObject *special = values.AddObject();
    special->CreateMember(PipboySpecialData_SpecialNameKeySC,
                          BSFixedStringCS(info->GetActorValueName()));
    special->CreateMember(PipboySpecialData_SpecialValueKeySC, 0);
    special->CreateMember(PipboySpecialData_SpecialModifierKeySC, 0);
    BSString description;
    info->description.Get(&description, 0);
    special->CreateMember(PipboySpecialData_SpecialDescriptionKeySC, DynamicString(description));
    UpdateSpecial(*special, *info);
  }
}
