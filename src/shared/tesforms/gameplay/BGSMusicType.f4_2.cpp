// Functions of shared/tesforms/gameplay/BGSMusicType in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <string.h>
#include "MemoryManager.h"

// @f4 0x1404bc3b0  shared/formcomponents/TESForm.h:210
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager*, int*);
extern void* MemoryManager_Allocate(MemoryManager*, size_t, unsigned, bool);

class TESForm;
class BSIMusicType;
class BSFixedString;
extern void TESForm_ctor(TESForm*);
extern void BSIMusicType_ctor(BSIMusicType*);
extern void BSFixedString_ctor(BSFixedString*);

class TESFileArray;
class __declspec(novtable) TESForm {
public:
    TESForm() { TESForm_ctor(this); }
    virtual ~TESForm();
    TESFileArray* sourceFiles;
    unsigned formFlags;
    unsigned formID;
    unsigned short inGameFormFlags;
    unsigned char formType;
};

struct TrackArray : BSTArrayHeapAllocator, BSTArrayBase {};

class __declspec(novtable) BSIMusicType {
public:
    BSIMusicType() { BSIMusicType_ctor(this); }
    virtual void DoUpdate() = 0;
    unsigned flags;
    signed char priority;
    unsigned short ducksOtherMusicBy;
    float fadeTime;
    unsigned currentTrackIndex;
    TrackArray trackHistory;
    TrackArray tracks;
    int typeStatus;
};

class BSFixedString {
public:
    BSFixedString() { BSFixedString_ctor(this); }
    const char* data;
};

class BGSMusicType : public TESForm, public BSIMusicType {
public:
    BGSMusicType() { formType = 113; }
    virtual ~BGSMusicType();
    virtual void DoUpdate();
    static void* operator new(size_t size) throw() {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
    }
    BSFixedString formEditorID;
};
template<class Form, int ID> class ConcreteFormFactory {
public:
    virtual TESForm* Create();
    const char* pName;
};

template<>
// src: PC_PDB_2019 0x1404bc3b0
TESForm* ConcreteFormFactory<BGSMusicType, 113>::Create()
{
    return new BGSMusicType;
}
