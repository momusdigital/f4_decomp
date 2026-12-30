// Functions of shared/tesforms/world/TESImageSpace in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>
#include "Setting.h"
#include "shared/FormFactoryBase.h"
#include "NiPointer.h"

// @f4 0x140399720  shared/tesforms/world/TESImageSpace.cpp:58
namespace ns_TESImageSpace_Load {
// src: PC_PDB_2019 0x140399720
class TESFile{public:void*f0;void*f8;void*f10;void*f18;void*f20;void*f28;void*f30;void*f38;void*f40;void*f48;void*f50;void*f58;void*f60;void*f68;void*f70;void*f78;void*f80;void*f88;void*f90;void*f98;void*fa0;void*fa8;void*fb0;void*fb8;void*fc0;void*fc8;void*fd0;void*fd8;void*fe0;void*fe8;void*ff0;void*ff8;void*f100;void*f108;void*f110;void*f118;void*f120;void*f128;void*f130;void*f138;void*f140;void*f148;void*f150;void*f158;void*f160;void*f168;void*f170;void*f178;void*f180;void*f188;void*f190;void*f198;void*f1a0;void*f1a8;void*f1b0;void*f1b8;void*f1c0;void*f1c8;void*f1d0;void*f1d8;void*f1e0;void*f1e8;void*f1f0;void*f1f8;void*f200;void*f208;void*f210;void*f218;void*f220;void*f228;void*f230;void*f238;void*f240;void*f248;void*f250;void*f258;void*f260;void*f268;void*f270;void*f278;void*f280;void*f288;void*f290;void*f298;void*f2a0;void*f2a8;void*f2b0;unsigned m_actualChunkSize;};
unsigned char TESFile_GetTESForm(TESFile*);int TESFile_GetTESChunk(TESFile*);bool TESFile_NextChunk(TESFile*);bool TESFile_GetChunkData_uint(TESFile*,void*,unsigned);
class TESForm{public:virtual void slot0();virtual void GetFormComponentType();virtual void InitializeDataComponent();virtual void ClearDataComponent();virtual void InitComponent();virtual void slot5();virtual void slot6();virtual void InitializeData();virtual void ClearData();virtual void Load();virtual void LoadPartial();virtual void LoadEdit();virtual void CreateDuplicateForm();virtual void AddChange();virtual void RemoveChange();virtual void FindInFileFast();virtual void CheckSaveGame();virtual void SaveGame();virtual void LoadGame();virtual void InitLoadGame();virtual void FinishLoadGame();virtual void Revert();virtual void InitItemImpl();virtual void GetRevertFile();virtual void GetDescriptionOwnerFile();virtual void GetSavedFormType();virtual void GetFormDetailedString();virtual void GetKnown();virtual void GetRandomAnim();virtual void GetPlayable();virtual void IsHeadingMarker();virtual void IsHeadtrackMarker();virtual void GetDangerous();virtual void QHasCurrents();virtual void GetObstacle();virtual void QIsLODLandObject();virtual void GetOnLocalMap();virtual void GetMustUpdate();virtual void SetOnLocalMap();virtual void GetIgnoredBySandbox();virtual void SetDelete();virtual void SetAltered();virtual void SaveObjectBound();virtual void ReadBounds(TESFile*);virtual void SavePreviewTransform();virtual void ReadPattern(TESFile*);virtual void IsBoundObject();virtual void IsObject();virtual void IsMagicItem();virtual void IsWater();virtual void slot50();virtual void slot51();virtual void GetRefCount();virtual void GetTextForParsedSubTag();virtual void Copy();virtual void BelongsInGroup();virtual void CreateGroupData();virtual void GetFormEditorIDLength();virtual void GetFormEditorID();virtual void SetEditorID(const char*);virtual void IsParentForm();virtual void IsParentFormTree();virtual void IsFormTypeChild();virtual void LoopingActivate();virtual void Activate();virtual void SetFormID();virtual void GetObjectTypeName();virtual void QAvailableInGame();virtual void*GetObjectTemplate();void*f8;void*f10;void*f18;};
void TESForm_LoadForm(TESForm*,TESFile*);void TESForm_SetInitialized(TESForm*,bool);void TESForm_LoadVMData(TESForm*,TESFile*);void TESForm_LoadSoundTagComponent(TESForm*,TESFile*);void BGSMod_Template_Items_Load(void*,TESFile*);
extern __declspec(thread) int etMemContextS;class AllocationContext{public:int previous;AllocationContext():previous(etMemContextS){etMemContextS=98;}~AllocationContext(){etMemContextS=previous;}};
class MemoryManager{public:class AutoScrapBuffer{public:void*data;AutoScrapBuffer(size_t,size_t);~AutoScrapBuffer();};};
class ImageSpaceBaseData{public:float hdr[9];float cinematic[3];float tint[4];float depth[6];ImageSpaceBaseData();};class TESTexture{public:virtual ~TESTexture();const char*texture;void LoadTextureChunk(TESFile*);};class BSFixedString{public:const char*value;~BSFixedString();};class NiTexture;namespace BSResource{enum ErrorCode{None};}class ImageSpaceManager{public:static BSResource::ErrorCode GetOrCreateLUTDataTexture(NiPointer<NiTexture>&,const BSFixedString&);};
class TESImageSpace:public TESForm{public:ImageSpaceBaseData Data;TESTexture LutTexture;NiPointer<NiTexture>spLutTexture;virtual bool Load(TESFile*);BSFixedString GetImagespaceLUTTexture()const;};
bool TESImageSpace::Load(TESFile*apFile){if(TESFile_GetTESForm(apFile)!=0x5c)return false;TESForm_LoadForm(this,apFile);TESForm_SetInitialized(this,false);ImageSpaceBaseData data;int chunk=TESFile_GetTESChunk(apFile);while(chunk){switch(chunk){
case 0x44494445:{AllocationContext context;MemoryManager::AutoScrapBuffer buffer(apFile->m_actualChunkSize,8);char*name=(char*)buffer.data;TESFile_GetChunkData_uint(apFile,name,apFile->m_actualChunkSize);SetEditorID(name);break;}
case 0x44414d56:TESForm_LoadVMData(this,apFile);break;
case 0x30305854:LutTexture.LoadTextureChunk(apFile);break;
case 0x444e424f:ReadBounds(apFile);break;
case 0x4d414e43:TESFile_GetChunkData_uint(apFile,data.cinematic,sizeof(data.cinematic));memcpy_s(Data.cinematic,sizeof(Data.cinematic),data.cinematic,sizeof(data.cinematic));break;
case 0x4d414e44:TESFile_GetChunkData_uint(apFile,data.depth,sizeof(data.depth));memcpy_s(Data.depth,sizeof(Data.depth),data.depth,sizeof(data.depth));break;
case 0x4d414e54:TESFile_GetChunkData_uint(apFile,data.tint,sizeof(data.tint));memcpy_s(Data.tint,sizeof(Data.tint),data.tint,sizeof(data.tint));break;
case 0x4d414e48:TESFile_GetChunkData_uint(apFile,data.hdr,sizeof(data.hdr));memcpy_s(Data.hdr,sizeof(Data.hdr),data.hdr,sizeof(data.hdr));break;
case 0x4d414e45:{float olddata[14];TESFile_GetChunkData_uint(apFile,olddata,sizeof(olddata));Data.hdr[1]=olddata[1];Data.hdr[3]=olddata[3];Data.hdr[2]=olddata[2];Data.hdr[0]=olddata[0];Data.hdr[7]=olddata[6];Data.hdr[6]=olddata[5];Data.hdr[5]=olddata[4];Data.hdr[4]=olddata[4];memcpy_s(Data.cinematic,sizeof(Data.cinematic),olddata+7,sizeof(Data.cinematic));memcpy_s(Data.tint,sizeof(Data.tint),olddata+10,sizeof(Data.tint));break;}
case 0x4e525450:ReadPattern(apFile);break;
case 0x4554424f:case 0x4c4d424f:case 0x544c424f:{void*objectTemplate=GetObjectTemplate();if(objectTemplate)BGSMod_Template_Items_Load(objectTemplate,apFile);break;}
case 0x50435453:TESForm_LoadSoundTagComponent(this,apFile);break;
}if(!TESFile_NextChunk(apFile))break;chunk=TESFile_GetTESChunk(apFile);}ImageSpaceManager::GetOrCreateLUTDataTexture(spLutTexture,GetImagespaceLUTTexture());TESForm_SetInitialized(this,true);return true;}
}   // namespace ns_TESImageSpace_Load

// @f4 0x140399dc0  shared/formcomponents/TESForm.h:231
namespace ns_ConcreteObjectFormFactory_TESImageSpace_92_59_6_ctor {
// The constructor of ConcreteObjectFormFactory<TESImageSpace, 92, 59, 6>: its ConcreteFormFactory part stores the name
// and registers the factory for form type 92 (0x5c); then it sets its own vtable.  src: RTTI (the vtables it stores)

class TESImageSpace;  // src: RTTI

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

template ConcreteObjectFormFactory<TESImageSpace, 92, 59, 6>::ConcreteObjectFormFactory(const char* a_name);
}   // namespace ns_ConcreteObjectFormFactory_TESImageSpace_92_59_6_ctor

// @f4 0x140399e30
namespace ns_ConcreteObjectFormFactory_TESImageSpace_92_59_6_dtor {
// The destructor of ConcreteFormFactory<TESImageSpace, 92>: clears the factory slot of form type 92 (0x5c), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

class TESImageSpace;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase {
public:
    void ConcreteObjectFormFactory_TESImageSpace_92_59_6_dtor();
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(FORM_TYPE);
}

// The same code as the destructor, under its own address (the destructor's name belongs to another copy of it).
template <class T, uint32_t FORM_TYPE>
void ConcreteFormFactory<T, FORM_TYPE>::ConcreteObjectFormFactory_TESImageSpace_92_59_6_dtor()
{
    this->ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory();
}

template void ConcreteFormFactory<TESImageSpace, 92>::ConcreteObjectFormFactory_TESImageSpace_92_59_6_dtor();
}   // namespace ns_ConcreteObjectFormFactory_TESImageSpace_92_59_6_dtor

// @f4 0x142b68870
namespace ns_atexit_sImageSpaceFactory {
// Destroys the global ConcreteFormFactory<TESImageSpace, 92>: clears the factory slot of form type 92 (0x5c), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

class TESImageSpace;  // src: RTTI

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

// The global factory for TESImageSpace (form type 92).
extern ConcreteFormFactory<TESImageSpace, 92> sImageSpaceFactory;

// Destroys the global factory at shutdown.
void atexit_sImageSpaceFactory()
{
    sImageSpaceFactory.ConcreteFormFactory<TESImageSpace, 92>::~ConcreteFormFactory();
}
}   // namespace ns_atexit_sImageSpaceFactory
