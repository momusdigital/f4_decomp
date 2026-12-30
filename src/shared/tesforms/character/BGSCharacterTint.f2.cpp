// Functions of shared/tesforms/character/BGSCharacterTint in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <type_traits>
#include "BSFixedString.h"

// @f4 0x1402a4980  shared/tesforms/character/BGSCharacterTint.cpp:636
namespace ns_BGSCharacterTint_Entries_SetEntryData {
template <class T> struct ArrayIterator {
  T *p;
  ArrayIterator(T *start) : p(start) {}
  T &operator*() const { return *p; }
  void operator++() { ++p; }
  bool operator!=(const ArrayIterator &other) const { return p != other.p; }
};
template <class T>
class TintArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
  bool empty() const { return size == 0; }
  T *begin() const { return empty() ? 0 : static_cast<T *>(data); }
  T *end() const { return empty() ? 0 : static_cast<T *>(data) + size; }
  T &operator[](unsigned i) const { return static_cast<T *>(data)[i]; }
};

namespace BGSCharacterTint {
namespace Template {
class Entry;
class Groups;
}
struct FindContext {
  const uint16_t *id;
  Template::Entry **result;
};
struct FindFunctor {
  FindContext *context;
};
extern bool BSTArray_ForEach_lambda_e19177ee(const Template::Groups *self, FindFunctor *functor);

class Entry {
public:
  char header[0x10];
  uint16_t uniqueID;
  uint8_t value;
  char pad[5];
  uint32_t color;
  uint16_t colorIndex;
};

namespace Template {
class Entry {
public:
  virtual ~Entry();
  virtual float GetDefaultValue();
  char name[0x10];
  int slot;
  uint16_t uniqueID;
  uint8_t flags;
  bool IsPalette() const {
    int type = 0;
    if (slot >= 7)
      type = (slot >= 21) + 1;
    return type == 1;
  }
};

class ColorInfo {
public:
  char header[0x30];
  uint32_t color;
  char pad[0x0c];
  uint8_t flags;
  uint32_t GetColor() const { return (flags & 2) ? 0 : color; }
};

class ColorValue {
public:
  ColorInfo *info;
  char pad[8];
  uint16_t index;
};

class Palette : public Template::Entry {
public:
  char pad[0x10];
  TintArray<ColorValue> colors;
  uint32_t GetDefaultColor() const;
};

class Group {
public:
  char name[0x10];
  TintArray<Entry *> entries;
};

class Groups {
public:
  TintArray<Group *> groups;
  Entry *GetEntryByID(uint16_t ausID) const {
    const Groups *self = this;
    Entry *pret = 0;
    FindContext context = {&ausID, &pret};
    FindFunctor functor = {&context};
    BSTArray_ForEach_lambda_e19177ee(self, &functor);
    return pret;
  }
};
}

class Entries {
public:
  TintArray<Entry *> EntriesA;
  Entry *GetEntryByID(uint16_t ausID) const {
    Entry *pret = 0;
    ArrayIterator<Entry *> it(EntriesA.begin()), end(EntriesA.end());
    for (; it != end; ++it) {
      if ((*it)->uniqueID == ausID) {
        pret = *it;
        break;
      }
    }
    return pret;
  }
  void Add(Entry *apEntry, const Template::Groups *apSortTemplate);
  void RemoveAt(unsigned auiIndex);
  void SetEntryData(const Template::Groups &arTemplate, const uint16_t ausID,
                    float afValue, uint32_t auiColor);
};
}

extern uint32_t BGSCharacterTint_Template_Palette_GetDefaultColor(void *self);
extern BGSCharacterTint::Entry *BGSCharacterTint_Entry_Create(BGSCharacterTint::Template::Entry *arTemplate);
extern void BGSCharacterTint_Entries_Add(void *self, BGSCharacterTint::Entry *apEntry,
                          const BGSCharacterTint::Template::Groups *apSortTemplate);
extern void BGSCharacterTint_Entries_RemoveAt(void *self, unsigned auiIndex);

extern const float real_3f800000;
extern const float real_42c80000;

using namespace BGSCharacterTint;

// src: PC_PDB_2019 0x1402a4980
void Entries::SetEntryData(const Template::Groups &arTemplate, const uint16_t ausID,
                           float afValue, uint32_t auiColor) {
  Template::Entry *pTemplateEntry = arTemplate.GetEntryByID(ausID);
  if (!pTemplateEntry)
    return;
  Entry *pEntry = GetEntryByID(ausID);

  Template::Palette *pPalette =
      pTemplateEntry->IsPalette() ? static_cast<Template::Palette *>(pTemplateEntry) : 0;
  bool bIsDefault;
  if (afValue == pTemplateEntry->GetDefaultValue()) {
    bIsDefault = true;
    if (pPalette && afValue > 0.0f)
      bIsDefault = auiColor == BGSCharacterTint_Template_Palette_GetDefaultColor(pPalette);
  } else {
    bIsDefault = false;
  }

  if (!pEntry) {
    if (bIsDefault)
      return;
    pEntry = BGSCharacterTint_Entry_Create(pTemplateEntry);
    BGSCharacterTint_Entries_Add(this, pEntry, &arTemplate);
    if (!pEntry)
      return;
  }

  if (!bIsDefault) {
    pEntry->value = (uint8_t)(((pTemplateEntry->flags & 1) > 0
                                   ? (afValue > 0.0f ? real_3f800000 : 0.0f)
                                   : afValue) *
                              real_42c80000);
    if (pPalette) {
      pEntry->color = auiColor;
      pEntry->colorIndex = 0xFFFF;
      ArrayIterator<Template::ColorValue> cv(pPalette->colors.begin()),
          cvEnd(pPalette->colors.end());
      for (; cv != cvEnd; ++cv) {
        if (cv.p->info && cv.p->info->GetColor() == auiColor) {
          pEntry->colorIndex = cv.p->index;
          break;
        }
      }
    }
  } else {
    unsigned index = 0xFFFFFFFF;
    for (unsigned i = 0; i < EntriesA.size && index == 0xFFFFFFFF; ++i) {
      if (EntriesA[i] == pEntry)
        index = i;
    }
    if (index < 0xFFFFFFFFu)
      BGSCharacterTint_Entries_RemoveAt(this, index);
  }
}
}   // namespace ns_BGSCharacterTint_Entries_SetEntryData

// @f4 0x1402a5700  shared/tesforms/character/BGSCharacterTint.cpp:195
struct TintValue
{
    virtual void Destroy();
    virtual float GetOpacity() const;
};

struct TintEntry
{
    std::aligned_storage<0x12, 2>::type entryState;
    uint8_t opacityPercent;
};

bool BGSCharacterTint_Entry_GetMatchesTemplateDefault(const TintEntry* entry, const TintValue* value)
{
    const float opacity = static_cast<float>(entry->opacityPercent);
    if (opacity == value->GetOpacity() * 100.0f)
        return true;
    return false;
}

// @f4 0x1402a5a80  shared/tesforms/character/BGSCharacterTint.cpp:274
namespace ns_BGSCharacterTint_PaletteEntry_GetMatchesTemplateDefault {
class BGSColorForm
{
public:
    uint64_t unk00;
    uint64_t SourceFiles_pArray;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t strFullName_StringData_pData;
    uint32_t color;
    uint32_t unk34;
    uint64_t Conditions_pHead;
    uint32_t flags;
};

namespace BGSCharacterTint
{
    namespace Template
    {
        struct ColorValue
        {
            BGSColorForm* color;
            float alpha;
            uint32_t unk0C;
            uint16_t templateIndex;
            uint16_t unk12;
            uint32_t unk14;
        };

        struct ColorValueArray : BSTArrayHeapAllocator, BSTArrayBase
        {
        };

        // A template's tint entry (the palette layout: default colour index and colour list).
        class Entry
        {
        public:
            virtual ~Entry();
            virtual float GetDefaultValue() const;

            uint64_t SourceFiles_pArray;
            uint64_t unk10;
            int32_t slot;
            uint32_t unk1C;
            uint64_t unk20;
            uint32_t defaultColor;
            uint32_t unk2C;
            ColorValueArray colors;

            uint32_t GetColor() const
            {
                uint32_t result = 0xffffff;
                if (defaultColor < colors.size)
                {
                    BGSColorForm* form = static_cast<const ColorValue*>(colors.data)[defaultColor].color;
                    if (form)
                    {
                        if (form->flags & 2)
                            result = 0;
                        else
                            result = form->color;
                    }
                }
                return result;
            }
            uint16_t GetTemplateIndex() const
            {
                uint16_t result = 0xffff;
                if (defaultColor < colors.size)
                    result = static_cast<const ColorValue*>(colors.data)[defaultColor].templateIndex;
                return result;
            }
        };
    }

    class Entry
    {
    public:
        virtual ~Entry();
        virtual void Unk01();
        virtual void Unk02();
        virtual void Unk03();
        virtual bool GetMatchesTemplateDefault(const Template::Entry* templ);
        virtual int32_t GetType() const;

        uint64_t SourceFiles_pArray;
        uint16_t unk10;
        uint8_t value;
    };

    class PaletteEntry : public Entry
    {
    public:
        bool GetMatchesTemplateDefault(const Template::Entry* templ);

        uint32_t color;
        uint16_t colorID;
    };
}

// Slot ranges of the template entries: below 7, 7 to 20, and 21 and up.
inline int32_t GetSlotType(int32_t slot)
{
    int32_t type = 0;
    if (slot >= 7)
        type = (slot >= 21) + 1;
    return type;
}

// True when this palette entry still holds the template's defaults: same entry
// type, same value (percent of the default), same colour and colour index.
bool BGSCharacterTint::PaletteEntry::GetMatchesTemplateDefault(const Template::Entry* arTemplate)
{
    if (GetType() == GetSlotType(arTemplate->slot) && value == arTemplate->GetDefaultValue() * 100.0f &&
        color == arTemplate->GetColor() && colorID == arTemplate->GetTemplateIndex())
        return true;
    return false;
}
}   // namespace ns_BGSCharacterTint_PaletteEntry_GetMatchesTemplateDefault

// @f4 0x1402a6450  shared/tesforms/character/BGSCharacterTint.cpp:1012
namespace ns_BGSCharacterTint_Template_Palette_GetSwatchIDForColor {
// src: modding community (BSTArray over the shared allocator and base)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        explicit const_iterator(const T* apCurrent) : pCurrent(apCurrent) {}
        bool operator!=(const const_iterator& arOther) const { return pCurrent != arOther.pCurrent; }
        const_iterator& operator++() { ++pCurrent; return *this; }
        const T* operator->() const { return pCurrent; }
        const T& operator*() const { return *pCurrent; }

        const T* pCurrent;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(this->data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(this->data) + size); }
};

// src: PC_PDB_2019 (BGSColorForm: the colour at 0x30, the flags at 0x40)
class BGSColorForm
{
public:
    unsigned int GetColor() const { return (uiFlags & 2) ? 0 : uiColor; }

    char cFormData[0x30];
    unsigned int uiColor;   // 0x30
    char cColorData[0x0c];
    unsigned int uiFlags;   // 0x40
};

namespace BGSCharacterTint
{
    namespace Template
    {
        // src: PC_PDB_2019 (BGSCharacterTint::Template::Entry; only its size is needed here)
        class Entry
        {
        public:
            char cEntryData[0x20];
        };

        // src: PC_PDB_2019 (BGSCharacterTint::Template::Palette, 72 bytes)
        class Palette : public Entry
        {
        public:
            // One colour of the palette: its colour form, lookup value and id (24 bytes; field names assumed).
            struct ColorValue
            {
                BGSColorForm* pColor;
                float fValue;
                unsigned int uiBlendOperation;
                unsigned short usID;
            };

            unsigned short GetSwatchIDForColor(unsigned int auiColor, float aLookupValue) const;

            BSFixedString cMaskTextureName;            // 0x20
            unsigned int uiDefaultIndex;               // 0x28
            BSTArray<ColorValue> ColorValuesA;         // 0x30
        };

        // The id of the palette entry with this colour (the last one with the colour when none also has the lookup value),
        // or 0xffff.
        // src: PC_PDB_2019 0x1402a6450
        unsigned short Palette::GetSwatchIDForColor(unsigned int auiColor, float aLookupValue) const
        {
            unsigned short usID = 0xffff;
            for (BSTArray<ColorValue>::const_iterator it = ColorValuesA.begin(), itEnd = ColorValuesA.end(); it != itEnd; ++it)
            {
                if (it->pColor && it->pColor->GetColor() == auiColor)
                {
                    usID = it->usID;
                    if (aLookupValue == it->fValue)
                        break;
                }
            }
            return usID;
        }
    }
}
}   // namespace ns_BGSCharacterTint_Template_Palette_GetSwatchIDForColor

// @f4 0x1402a64c0  shared/tesforms/character/BGSCharacterTint.cpp:990
namespace ns_BGSCharacterTint_Template_Palette_GetBlendOpForColor {
// src: RTTI
class BGSColorForm
{
public:
    // src: modding community
    enum { kRemapping = 1 << 1 };

    // src: reasoned names from the form layout
    uint64_t unk00;
    uint64_t SourceFiles_pArray;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t strFullName_StringData_pData;
    unsigned int color;
    unsigned int unk34;
    unsigned int unk38;
    unsigned int unk3C;
    unsigned int colorFlags;

    unsigned int GetColor() const
    {
        return (colorFlags & kRemapping) != 0 ? 0 : color;
    }
};

// src: PC_PDB_2019 0x1402ab1f0
template <class T>
class BSTArrayIterator
{
public:
    BSTArrayIterator(const T* item) : item(item) {}

    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }
    const T* operator->() const { return item; }
    BSTArrayIterator& operator++()
    {
        ++item;
        return *this;
    }

private:
    const T* item; // src: reasoned name for the current array item
};

// src: PC_PDB_2019 0x1402a64c0
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> const_iterator;

    const_iterator begin() const
    {
        return this->size == 0 ? nullptr : static_cast<const T*>(this->data);
    }

    const_iterator end() const
    {
        return this->size == 0 ? nullptr : static_cast<const T*>(this->data) + this->size;
    }
};

// src: PC_PDB_2019 0x1402a64c0
namespace BGSCharacterTint
{
    enum BlendOp
    {
        kDefaultBlendOp = 0 // src: reasoned name for the fallback blend operation
    };

    namespace Template
    {
        class Entry
        {
            // src: reasoned names from the base layout
            uint64_t unk00;
            uint64_t SourceFiles_pArray;
            uint64_t unk10;
            uint64_t unk18;
        };

        class Palette : public Entry
        {
        public:
            struct ColorValue
            {
                // src: reasoned names from palette color matching
                BGSColorForm* colorForm;
                float lookupValue;
                BlendOp blendOp;
                uint64_t unk10;
            };

            BlendOp GetBlendOpForColor(unsigned int aColor, float aLookupValue) const;

        private:
            const char* cMaskTextureName;
            unsigned int uiDefaultIndex;
            BSTArray<ColorValue, BSTArrayHeapAllocator> ColorValuesA;
        };
    }
}

// src: PC_PDB_2019 0x1402a64c0
BGSCharacterTint::BlendOp BGSCharacterTint::Template::Palette::GetBlendOpForColor(
    unsigned int aColor, float aLookupValue) const
{
    BlendOp blendOp = kDefaultBlendOp;
    auto colorValue = ColorValuesA.begin();
    const auto end = ColorValuesA.end();
    for (; colorValue != end; ++colorValue)
    {
        if (colorValue->colorForm && colorValue->colorForm->GetColor() == aColor)
        {
            blendOp = colorValue->blendOp;
            if (aLookupValue == colorValue->lookupValue)
                break;
        }
    }
    return blendOp;
}
}   // namespace ns_BGSCharacterTint_Template_Palette_GetBlendOpForColor
