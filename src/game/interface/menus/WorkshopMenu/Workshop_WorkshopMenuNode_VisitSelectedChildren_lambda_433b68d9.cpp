#include "IKeywordFormBase.h"
#include "TESForm.h"
#include "Workshop_WorkshopMenuNode.h"
#include "types/BGSConstructibleObject.h"

using Workshop::WorkshopMenuNode;
enum WorkshopFormType { ActorForm = 0x2d, ArtObjectForm = 0x81, RecipeForm = 0x8f };

class BGSKeywordForm : public BaseFormComponent {
  public:
    // The secondary interface takes a keyword and optional instance data in slot one.
    struct KeywordOperations {
        void (*Destroy)(IKeywordFormBase *, unsigned);
        bool (*HasKeyword)(const IKeywordFormBase *, const BGSKeyword *, const void *);
    };

    bool HasKeyword(const BGSKeyword *keyword, const void *instanceData) const {
        const IKeywordFormBase &base = keywordInterface;
        const KeywordOperations *operations;
        memcpy(&operations, &base, sizeof(operations));
        return operations->HasKeyword(&base, keyword, instanceData);
    }

    // The art object passes the secondary subobject directly, without a nullable base conversion.
    IKeywordFormBase keywordInterface;
    BGSKeyword **ppKeywords;
    unsigned int numKeywords;
};

class BGSArtObject : public TESForm {
  public:
    char boundObjectData[0x68 - sizeof(TESForm)];
    BGSKeywordForm keywords;
};

class TESNPC : public TESForm {
  public:
    char actorComponents[0x158 - sizeof(TESForm)];
    BGSKeywordForm keywords;
};

extern BGSArtObject *BGSConstructibleObject_GetMenuArt(const BGSConstructibleObject *);
extern bool Workshop_CheckWire(BGSConstructibleObject *);

typedef BSTArray<TESForm *, BSTArrayHeapAllocator> FormArray;
class TESDataHandler {
  public:
    char handlerState[0x68];
    FormArray pFormArrayA[159];
};
extern TESDataHandler *BSTSingletonSDMBase_pinstanceS_TESDataHandler;

// The callback consumes a 16-bit row and column and a single visibility byte.
struct SelectItem;
extern int WorkshopMenu_lambda_433b68d9_operator_call(const SelectItem *, TESForm *, unsigned short, unsigned short, unsigned, bool);
struct WireVisitor {
    SelectItem &add;
    WorkshopMenuNode *&node;
    bool &visible;
    unsigned short &column;
};
extern void TESDataHandler_ForEachFormOfType_lambda_bd00ecd3(TESDataHandler *, int, const WireVisitor &);
struct RecipeVisitor {
    WorkshopMenuNode *&parent;
    SelectItem &add;
    WorkshopMenuNode *owner;
    unsigned &index;
    unsigned short &column;
    bool &visible;
    bool &found;
};
extern int WorkshopMenu_lambda_6287f404_operator_call(const RecipeVisitor *, TESForm *);
struct KeywordVisitor {
    BGSArtObject *&art;
    bool &special;
    SelectItem &add;
    TESForm *&form;
    WorkshopMenuNode *const &owner;
    unsigned &index;
    bool &visible;
    unsigned short &column;
    unsigned short &row;
    bool &found;
    int &result;
};
extern void BGSKeywordForm_ForEachKeyword_lambda_000af948(const BGSKeywordForm *, const KeywordVisitor &);

struct ActorArtVisitor {
    WorkshopMenuNode *&node;
    TESForm **pactor;
    bool &special;
    SelectItem &add;
    WorkshopMenuNode *owner;
    unsigned &index;
    bool &visible;
    unsigned short &column;
    unsigned short &row;
    bool &found;

    __forceinline int operator()(TESForm *form) const {
        TESForm *&actor = *pactor;
        int result = 1;
        BGSArtObject *art = static_cast<BGSArtObject *>(form);
        if (node->pRecipe) {
            KeywordVisitor visit = {art,     special, add, form,  owner, index,
                                    visible, column,  row, found, result};
            BGSKeywordForm_ForEachKeyword_lambda_000af948(&static_cast<TESNPC *>(actor)->keywords, visit);
        }
        return result;
    }
};

static inline bool Empty(const FormArray &forms) { return forms.size == 0; }
static inline TESForm **Begin(const FormArray &forms) {
    return Empty(forms) ? nullptr : static_cast<TESForm **>(forms.data);
}
static inline TESForm **End(const FormArray &forms) {
    return Empty(forms) ? nullptr : static_cast<TESForm **>(forms.data) + forms.size;
}

template <class Visitor> static __forceinline void ForEachForm(WorkshopFormType type, const Visitor &visit) {
    FormArray &forms = BSTSingletonSDMBase_pinstanceS_TESDataHandler->pFormArrayA[type];
    TESForm **begin = Begin(forms);
    TESForm **end = End(forms);
    for (; begin != end; ++begin)
        if (*begin && !visit(*begin))
            break;
}

struct FindRecipe {
    RecipeVisitor visitor;
    __forceinline int operator()(TESForm *form) const { return WorkshopMenu_lambda_6287f404_operator_call(&visitor, form); }
};
static __forceinline WorkshopMenuNode *&ChildAt(WorkshopMenuNode *owner, unsigned index) {
    return static_cast<WorkshopMenuNode **>(owner->ChildA.data)[index];
}

namespace Workshop {
// The child pointer is the receiver of each recursive call. The shared node declaration omits this visitor
// template.
// src: PC_PDB_2019 0x140bfd670
void VisitSelectedChildren(WorkshopMenuNode *owner, SelectItem &arForEachFunc, unsigned short auiRow,
                           bool bVisitAllChildren, bool abVisible) {
    unsigned short uicolumn = 0;
    for (unsigned uiindex = 0; uiindex < owner->ChildA.size; ++uiindex) {
        bool bfound = false;
        if (ChildAt(owner, uiindex)->pRecipe) {
            bool biconSpecialCase =
                ChildAt(owner, uiindex)->pForm && (ChildAt(owner, uiindex)->pForm->cFormType == ActorForm ||
                                                   BGSConstructibleObject_GetMenuArt(ChildAt(owner, uiindex)->pRecipe));
            bool wire = Workshop_CheckWire(ChildAt(owner, uiindex)->pRecipe);
            if (ChildAt(owner, uiindex)->pForm && !biconSpecialCase && !wire) {
                WorkshopMenu_lambda_433b68d9_operator_call(&arForEachFunc, ChildAt(owner, uiindex)->pForm, ChildAt(owner, uiindex)->uiRow,
                              ChildAt(owner, uiindex)->uiColumn, ChildAt(owner, uiindex)->uiUniqueID,
                              abVisible);
                ++uicolumn;
            } else {
                WorkshopMenuNode *pnode = ChildAt(owner, uiindex);
                TESForm *selected;
                if (!biconSpecialCase)
                    selected = ChildAt(owner, uiindex)->pRecipe->pCreatedItem;
                else
                    selected = ChildAt(owner, uiindex)->pForm;
                TESForm *pform = selected;
                if (BGSConstructibleObject_GetMenuArt(ChildAt(owner, uiindex)->pRecipe)) {
                    WorkshopMenu_lambda_433b68d9_operator_call(&arForEachFunc, BGSConstructibleObject_GetMenuArt(ChildAt(owner, uiindex)->pRecipe),
                                  ChildAt(owner, uiindex)->uiRow, ChildAt(owner, uiindex)->uiColumn,
                                  ChildAt(owner, uiindex)->uiUniqueID, abVisible);
                    ++uicolumn;
                } else if (pform->cFormType == ActorForm) {
                    ActorArtVisitor visit = {pnode,   &pform,    biconSpecialCase, arForEachFunc, owner,
                                             uiindex, abVisible, uicolumn,         auiRow,        bfound};
                    ForEachForm(ArtObjectForm, visit);
                } else if (wire) {
                    WireVisitor visit = {arForEachFunc, pnode, abVisible, uicolumn};
                    TESDataHandler_ForEachFormOfType_lambda_bd00ecd3(BSTSingletonSDMBase_pinstanceS_TESDataHandler, ArtObjectForm, visit);
                } else {
                    WorkshopMenu_lambda_433b68d9_operator_call(&arForEachFunc, pnode->pRecipe->pCreatedItem, pnode->uiRow, pnode->uiColumn,
                                  pnode->uiUniqueID, abVisible);
                    ++uicolumn;
                }
            }
        } else if (ChildAt(owner, uiindex)->pFilterKeyword) {
            for (WorkshopMenuNode *pnode = ChildAt(owner, uiindex); !bfound && pnode;
                 pnode = pnode->pParent) {
                FormArray &forms = BSTSingletonSDMBase_pinstanceS_TESDataHandler->pFormArrayA[ArtObjectForm];
                TESForm **it = Begin(forms);
                TESForm **end = End(forms);
                for (; it != end; ++it) {
                    BGSArtObject *art = static_cast<BGSArtObject *>(*it);
                    if (art && art->keywords.HasKeyword(pnode->pFilterKeyword, nullptr)) {
                        unsigned short col = uicolumn++;
                        WorkshopMenuNode *display = ChildAt(owner, uiindex);
                        WorkshopMenu_lambda_433b68d9_operator_call(&arForEachFunc, art, display->uiRow, col, display->uiUniqueID,
                                      abVisible);
                        bfound = true;
                        break;
                    }
                }
                if (!bfound) {
                    FindRecipe visit = {{pnode, arForEachFunc, owner, uiindex, uicolumn, abVisible, bfound}};
                    ForEachForm(RecipeForm, visit);
                }
            }
        }
        WorkshopMenuNode *next = ChildAt(owner, uiindex);
        if (next->bSelected || bVisitAllChildren)
            VisitSelectedChildren(next, arForEachFunc, auiRow + 1, bVisitAllChildren, next->bSelected);
    }
}
} // namespace Workshop
