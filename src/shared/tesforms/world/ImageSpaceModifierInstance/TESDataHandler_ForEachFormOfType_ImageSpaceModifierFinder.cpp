#include "f4_common.h"
#include "BSTArray.h"
#include "BSFixedString.h"

bool operator==(const BSFixedString& akLeft, const char* apRight);

// A form; only the entry used here is named.
class TESForm {
public:
    virtual void Unk00();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void Unk05();
    virtual void Unk06();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void Load();
    virtual void LoadPartial();
    virtual void LoadEdit();
    virtual void CreateDuplicateForm();
    virtual void AddChange();
    virtual void RemoveChange();
    virtual void FindInFileFast();
    virtual void CheckSaveGame();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void InitLoadGame();
    virtual void FinishLoadGame();
    virtual void Revert();
    virtual void InitItemImpl();
    virtual void GetRevertFile();
    virtual void GetDescriptionOwnerFile();
    virtual void GetSavedFormType();
    virtual void GetFormDetailedString();
    virtual void GetKnown();
    virtual void GetRandomAnim();
    virtual void GetPlayable();
    virtual void IsHeadingMarker();
    virtual void IsHeadtrackMarker();
    virtual void GetDangerous();
    virtual void QHasCurrents();
    virtual void GetObstacle();
    virtual void QIsLODLandObject();
    virtual void GetOnLocalMap();
    virtual void GetMustUpdate();
    virtual void SetOnLocalMap();
    virtual void GetIgnoredBySandbox();
    virtual void SetDelete();
    virtual void SetAltered();
    virtual void SaveObjectBound();
    virtual void LoadObjectBound();
    virtual void SavePreviewTransform();
    virtual void LoadPreviewTransform();
    virtual void IsBoundObject();
    virtual void IsObject();
    virtual void IsMagicItem();
    virtual void IsWater();
    virtual void Unk50();
    virtual void Unk51();
    virtual void GetRefCount();
    virtual void GetTextForParsedSubTag();
    virtual void Copy();
    virtual void BelongsInGroup();
    virtual void CreateGroupData();
    virtual void GetFormEditorIDLength();
    virtual const char* GetFormEditorID() const;
};

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    T* begin()
    {
        T* pResult = 0;
        if (size) {
            pResult = static_cast<T*>(data);
        }
        return pResult;
    }
    T* end()
    {
        T* pResult = 0;
        if (size) {
            pResult = static_cast<T*>(data) + size;
        }
        return pResult;
    }
};

enum ENUM_FORM_ID {
    kFormIDCount = 0x9F
};

// Finds the image space modifier with a given editor name; returns false to stop the search.
struct ImageSpaceModifierFinder {
    bool operator()(TESForm* apForm)
    {
        if (*m_pName == apForm->GetFormEditorID()) {
            m_pResult = apForm;
            return false;
        }
        return true;
    }

    TESForm* m_pResult;
    const BSFixedString* m_pName;
};

class TESDataHandler {
public:
    // src: PC_PDB_2019 0x140398060
    template <class Functor>
    void ForEachFormOfType(ENUM_FORM_ID aeType, Functor& arFunc)
    {
        BSTArray<TESForm*>& rForms = m_aFormArrays[aeType];
        TESForm** ppIter = rForms.begin();
        TESForm** ppEnd = rForms.end();
        for (; ppIter != ppEnd; ++ppIter) {
            TESForm* pForm = *ppIter;
            if (pForm && !arFunc(pForm)) {
                break;
            }
        }
    }

    char unk00[0x68];
    BSTArray<TESForm*> m_aFormArrays[kFormIDCount];
};

template void TESDataHandler::ForEachFormOfType<ImageSpaceModifierFinder>(ENUM_FORM_ID, ImageSpaceModifierFinder&);
