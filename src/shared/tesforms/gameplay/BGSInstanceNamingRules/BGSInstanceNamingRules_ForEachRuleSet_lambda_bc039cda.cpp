#include "f4_common.h"
#include "BSTArray.h"
#include "BaseFormComponent.h"
#include "BSFixedString.h"
#include "TESForm.h"
#include "types/BGSKeywordForm.h"

namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

// src: modding community (BSTArray over the shared allocator and base)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    class iterator
    {
    public:
        explicit iterator(T* apItem) : pItem(apItem) {}
        bool operator!=(const iterator& arRhs) const { return pItem != arRhs.pItem; }
        iterator& operator++()
        {
            ++pItem;
            return *this;
        }
        T& operator*() const { return *pItem; }

        T* pItem;
    };

    iterator begin() { return iterator(size == 0 ? 0 : static_cast<T*>(data)); }
    iterator end() { return iterator(size == 0 ? 0 : static_cast<T*>(data) + size); }

    // Visits the elements until the functor stops.
    template <class F>
    BSContainer::ForEachResult ForEach(const F& functor)
    {
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        for (iterator it = begin(), itEnd = end(); it != itEnd; ++it)
        {
            eResult = functor(*it);
            if (eResult != BSContainer::Continue)
                break;
        }
        return eResult;
    }
};



// src: PC_PDB_2019 (BGSInstanceNamingRules, 304 bytes: pRuleSetA[10] at 0x28)
class BGSInstanceNamingRules
{
public:
    enum
    {
        RULE_SET_COUNT = 10,
    };

    // One naming rule (0x38 bytes): its text, then the keywords it needs.  src: PC_PDB_2019 (layout from the offsets used)
    struct Rule
    {
        BSFixedString strText;
        BGSKeywordForm kKeywords;
        char cRule[0x38 - 0x28];
    };

    typedef BSTArray<Rule> RuleSet;

    template <class F>
    void ForEachRuleSet(const F& arFunctor);

    char cTESForm[0x20];
    unsigned int eType;
    unsigned int uiPad24;
    RuleSet pRuleSetA[RULE_SET_COUNT];
};

// The lambda in BGSInstanceNamingRules.cpp that initializes the keywords of a rule for a form: what it captures.
class lambda_bc039cda0b04cccd0c91c34346a6adf6
{
public:
    BSContainer::ForEachResult operator()(BGSInstanceNamingRules::Rule& arRule) const
    {
        arRule.kKeywords.InitComponent(pForm);
        return BSContainer::Continue;
    }

    TESForm* pForm;
};

// Visits every rule of every rule set until the functor stops.
// src: PC_PDB_2019 0x1402d4ff0
template <class F>
void BGSInstanceNamingRules::ForEachRuleSet(const F& arFunctor)
{
    BSContainer::ForEachResult eResult = BSContainer::Continue;
    for (unsigned int i = 0; eResult == BSContainer::Continue && i < RULE_SET_COUNT; ++i)
        eResult = pRuleSetA[i].ForEach(arFunctor);
}

template void BGSInstanceNamingRules::ForEachRuleSet<lambda_bc039cda0b04cccd0c91c34346a6adf6>(const lambda_bc039cda0b04cccd0c91c34346a6adf6& arFunctor);
