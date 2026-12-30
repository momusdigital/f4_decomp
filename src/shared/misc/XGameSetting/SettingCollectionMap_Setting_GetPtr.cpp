#include "f4_common.h"
#include "Setting.h"

// src: PC_PDB_2019 (BSFixedString, reduced)
class BSFixedString
{
public:
    BSFixedString(const char* apString);
    ~BSFixedString();

    const char* pData;
};

// src: PC_PDB_2019 (BSTBTreePolicy<...>::ExtractValueFunctor: copies the value of the entry found)
template <class T>
struct ExtractValueFunctor
{
    ExtractValueFunctor(T*& arValue) : pValue(&arValue) {}

    T** pValue;
};

// BSTBTreePolicy<BSFixedString,Setting*,SettingCollectionMap<Setting>::Entry,BSTObjectArenaHeapAlloc,128,0>
//     ::Search<ExtractValueFunctor> (its policy and entry types are not modelled in the shared headers)
bool BSTBTreePolicy_Search_Setting(const void* apNode, const BSFixedString& arKey, ExtractValueFunctor<Setting>& arFunctor);

// BSTBTree::Search inlined: the functor copies the value of the entry with this key into arValue.
// The shared header keeps the tree as raw bytes; its root node is at +0x10.
template <class T>
inline void SearchSettingTree(const uint8_t* apTree, const BSFixedString& arKey, T*& arValue)
{
    ExtractValueFunctor<T> kFunctor(arValue);
    const void* pRoot = *(void* const*)(apTree + 0x10);
    if (pRoot)
        BSTBTreePolicy_Search_Setting(pRoot, arKey, kFunctor);
}

// src: PC_PDB_2019 0x140254ff0
template <class T>
T* SettingCollectionMap<T>::GetPtr(const char* apID)
{
    T* ps = 0;
    SearchSettingTree(Settings, BSFixedString(apID), ps);
    return ps;
}

template Setting* SettingCollectionMap<Setting>::GetPtr(const char* key);
