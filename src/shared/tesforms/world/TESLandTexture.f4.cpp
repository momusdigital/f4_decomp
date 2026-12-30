// Functions of shared/tesforms/world/TESLandTexture in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSSimpleList.h"
#include "Setting.h"
#include "shared/FormFactoryBase.h"
#include "MemoryManager.h"

// @f4 0x1403ab150  shared/tesforms/world/TESLandTexture.cpp:100
namespace ns_TESLandTexture_InitItemImpl {
class TESFileArray;
class TESForm {
public:
  virtual void InitItemImpl();
  TESFileArray* sourceFiles;
  unsigned formFlags, formID;
  unsigned short changeFlags;
  unsigned char formType;
  bool initialized() const { return ((formFlags >> 3) & 1) != 0; }
};
class TESFile;
class TESGrass : public TESForm {};
class BGSMaterialType : public TESForm {};
struct ShaderTextureSet {
  struct Methods {
    void *slots[41];
    void (*GetTexture)(ShaderTextureSet *, unsigned);
  } *methods;
};
class BGSTextureSet : public TESForm {
public:
  char boundObjectAndTextures[0x68 - sizeof(TESForm)];
  ShaderTextureSet textures;
  char textureData[0x108 - 0x70];
  unsigned short flags;
};
class TESLandTexture : public TESForm {
  BGSTextureSet *pTextureSet;
  unsigned char surfaceData[8];
  BGSMaterialType *pMaterialType;
  unsigned char cSpecularExponent;
  int iShaderTextureIndex;
  BSSimpleList<TESGrass *> TextureGrassList;

public:
  virtual void InitItemImpl();
};
extern unsigned MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
extern __declspec(thread) unsigned etMemContextS;
extern TESFile *TESForm_GetFile(const TESForm *, int);
extern void TESForm_AddCompileIndex(unsigned &, TESFile *);
extern TESForm *TESForm_GetFormByNumericID(unsigned);
extern void TESForm_SetInitialized(TESForm *, bool);
typedef BSSimpleList<TESGrass *> GrassList;
extern void BSSimpleList_TESGrass_RemoveAll(GrassList *, void *, void *);
extern void MemoryManager_UpdateInitState(char *, unsigned *);
extern void MemoryManager_Deallocate(MemoryManager *, void *, bool);
static MemoryManager *GetMemoryManager() {
  if (MemoryManager_Instance_uiinitFence != 2)
    MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
  return reinterpret_cast<MemoryManager *>(MemoryManager_Instance_cbuffer);
}
struct MemoryContext {
  unsigned previous;
  MemoryContext() : previous(etMemContextS) { etMemContextS = 98; }
  ~MemoryContext() { etMemContextS = previous; }
};
// src: PC_PDB_2019 0x1403ab150
void TESLandTexture::InitItemImpl() {
  MemoryContext context;
  if (initialized())
    return;
  unsigned uitempint;
  GrassList *node = &TextureGrassList, *previous = 0;
  while (node && (node->m_pkNext || node->m_item)) {
    uitempint =
        static_cast<unsigned>(reinterpret_cast<uintptr_t>(node->m_item));
    TESForm_AddCompileIndex(uitempint, TESForm_GetFile(this, -1));
    TESForm *grass = TESForm_GetFormByNumericID(uitempint);
    if (grass && grass->formType == 0x27) {
      node->m_item = static_cast<TESGrass *>(grass);
      previous = node;
      node = node->m_pkNext;
    } else if (previous) {
      GrassList *head = previous;
      TESGrass *value =
          reinterpret_cast<TESGrass *>(static_cast<uintptr_t>(uitempint));
      if (value && (head->m_pkNext || head->m_item)) {
        GrassList *node = head;
        GrassList *previous = node;
        for (; node; node = node->m_pkNext) {
          if (node->m_item == value) {
            if (node == head) {
              GrassList *next = head->m_pkNext;
              if (next) {
                head->m_pkNext = next->m_pkNext;
                head->m_item = next->m_item;
                next->m_pkNext = 0;
                BSSimpleList_TESGrass_RemoveAll(next, 0, 0);
                MemoryManager_Deallocate(GetMemoryManager(), next, false);
              } else
                head->m_item = 0;
            } else {
              previous->m_pkNext = node->m_pkNext;
              node->m_pkNext = 0;
              BSSimpleList_TESGrass_RemoveAll(node, 0, 0);
              MemoryManager_Deallocate(GetMemoryManager(), node, false);
            }
            break;
          }
          previous = node;
        }
      }
      node = previous->m_pkNext;
    } else {
      GrassList *next = node->m_pkNext;
      if (next) {
        node->m_pkNext = next->m_pkNext;
        node->m_item = next->m_item;
        next->m_pkNext = 0;
        BSSimpleList_TESGrass_RemoveAll(next, 0, 0);
        MemoryManager_Deallocate(GetMemoryManager(), next, false);
      } else
        node->m_item = 0;
    }
  }
  if (pTextureSet) {
    uitempint = static_cast<unsigned>(reinterpret_cast<uintptr_t>(pTextureSet));
    TESForm_AddCompileIndex(uitempint, TESForm_GetFile(this, -1));
    TESForm *form = TESForm_GetFormByNumericID(uitempint);
    if (form && form->formType == 9)
      pTextureSet = static_cast<BGSTextureSet *>(form);
    else
      pTextureSet = 0;
    if (pTextureSet) {
      pTextureSet->textures.methods->GetTexture(&pTextureSet->textures, 0);
      pTextureSet->textures.methods->GetTexture(&pTextureSet->textures, 1);
      pTextureSet->flags |= 1;
    }
  }
  if (pMaterialType) {
    uitempint =
        static_cast<unsigned>(reinterpret_cast<uintptr_t>(pMaterialType));
    TESForm_AddCompileIndex(uitempint, TESForm_GetFile(this, -1));
    TESForm *form = TESForm_GetFormByNumericID(uitempint);
    if (form && form->formType == 0x66)
      pMaterialType = static_cast<BGSMaterialType *>(form);
    else
      pMaterialType = 0;
  }
  TESForm_SetInitialized(this, true);
}
}   // namespace ns_TESLandTexture_InitItemImpl

// @f4 0x1403ab8e0  shared/formcomponents/TESForm.h:231
namespace ns_ConcreteObjectFormFactory_TESLandTexture_23_24_4_ctor {
// The constructor of ConcreteObjectFormFactory<TESLandTexture, 23, 24, 4>: its ConcreteFormFactory part stores the name
// and registers the factory for form type 23 (0x17); then it sets its own vtable.  src: RTTI (the vtables it stores)

class TESLandTexture;  // src: RTTI

// The base of every form factory: holds the factory's name.  src: RTTI (IFormFactory)
class __declspec(novtable) LocalIFormFactory {
public:
    LocalIFormFactory(const char* a_name) : name(a_name) {}
    virtual ~LocalIFormFactory();

    const char* name;  // 08
};

void IFormFactory_RegisterFormFactory(uint8_t a_formType, LocalIFormFactory* a_factory);  // registers the factory for a form type

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public LocalIFormFactory {
public:
    ConcreteFormFactory(const char* a_name) : LocalIFormFactory(a_name) { IFormFactory_RegisterFormFactory(FORM_TYPE, this); }
    virtual ~ConcreteFormFactory();
};

// A form factory for object forms.  src: RTTI
template <class T, uint32_t FORM_TYPE, uint32_t A, uint32_t B>
class ConcreteObjectFormFactory : public ConcreteFormFactory<T, FORM_TYPE> {
public:
    ConcreteObjectFormFactory(const char* a_name);
    virtual ~ConcreteObjectFormFactory();
};

template <class T, uint32_t FORM_TYPE, uint32_t A, uint32_t B>
ConcreteObjectFormFactory<T, FORM_TYPE, A, B>::ConcreteObjectFormFactory(const char* a_name)
    : ConcreteFormFactory<T, FORM_TYPE>(a_name)
{
}

template ConcreteObjectFormFactory<TESLandTexture, 23, 24, 4>::ConcreteObjectFormFactory(const char* a_name);
}   // namespace ns_ConcreteObjectFormFactory_TESLandTexture_23_24_4_ctor

// @f4 0x1403ab9f0
namespace ns_ConcreteObjectFormFactory_TESLandTexture_23_24_4_dtor {
// The destructor of ConcreteFormFactory<TESLandTexture, 23>: clears the factory slot of form type 23 (0x17), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

class TESLandTexture;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase {
public:
    void ConcreteObjectFormFactory_TESLandTexture_23_24_4_dtor();
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(FORM_TYPE);
}

// The same code as the destructor, under its own address (the destructor's name belongs to another copy of it).
template <class T, uint32_t FORM_TYPE>
void ConcreteFormFactory<T, FORM_TYPE>::ConcreteObjectFormFactory_TESLandTexture_23_24_4_dtor()
{
    this->ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory();
}

template void ConcreteFormFactory<TESLandTexture, 23>::ConcreteObjectFormFactory_TESLandTexture_23_24_4_dtor();
}   // namespace ns_ConcreteObjectFormFactory_TESLandTexture_23_24_4_dtor

// @f4 0x142b68f70
namespace ns_atexit_sLandTextureFactory {
// Destroys the global ConcreteFormFactory<TESLandTexture, 23>: clears the factory slot of form type 23 (0x17), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

class TESLandTexture;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase {
public:
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(FORM_TYPE);
}

// The global factory for TESLandTexture (form type 23).
extern ConcreteFormFactory<TESLandTexture, 23> sLandTextureFactory;

// Destroys the global factory at shutdown.
void atexit_sLandTextureFactory()
{
    sLandTextureFactory.ConcreteFormFactory<TESLandTexture, 23>::~ConcreteFormFactory();
}
}   // namespace ns_atexit_sLandTextureFactory
