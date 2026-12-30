#include "f4_common.h"
#include <string.h>
#include "BSFixedString.h"
#include "Setting.h"
#include "shared/BSTObjectArenaHeapAlloc.h"

// One key/value pair of the settings B-tree: an interned name and the setting it names (16 bytes). Setting.h does not
// declare SettingCollectionMap<Setting>::Entry yet, so this stands in for that nested type.
struct SettingCollectionMapEntry
{
    BSFixedString key;    // 0x00
    Setting*      value;  // 0x08
};


// Policy of a B-tree over the settings. A node holds four entries, one child pointer more than entries, then the
// number of entries in use.
template <class Key, class T, class Entry, class Allocator, unsigned int ulNodeSize, unsigned int ulNodeLevelCount>
class BSTBTreePolicy
{
public:
    struct Node
    {
        Entry        entries[4];       // 0x00
        Node*        children[5];      // 0x40
        unsigned int uiUsedEntries;    // 0x68
    };

private:
    static void MoveRight(Node* apNode, unsigned int auiStart, unsigned int auiDest, unsigned int auiCount);
};

// Moves auiCount entries, and the child pointers that follow them, from index auiStart to index auiDest of the node.
// src: PC_PDB_2019 0x140024650
template <class Key, class T, class Entry, class Allocator, unsigned int ulNodeSize, unsigned int ulNodeLevelCount>
void BSTBTreePolicy<Key, T, Entry, Allocator, ulNodeSize, ulNodeLevelCount>::MoveRight(Node* apNode, unsigned int auiStart, unsigned int auiDest, unsigned int auiCount)
{
    // Q14: the distance lives in a local; the game's code holds that value from the entry on (MoveLeft is built the same way).
    const unsigned int uiDistance = auiDest - auiStart;
    if (uiDistance && auiCount)
    {
        memmove_s(&apNode->entries[auiDest], sizeof(Entry) * auiCount, &apNode->entries[auiStart], sizeof(Entry) * auiCount);
        memmove_s(&apNode->children[auiDest] + 1, sizeof(Node*) * auiCount, &apNode->children[auiStart] + 1, sizeof(Node*) * auiCount);
    }
}

// The settings tree is built on this policy.
typedef BSTBTreePolicy<BSFixedString, Setting*, SettingCollectionMapEntry, BSTObjectArenaHeapAlloc, 128, 0> SettingTreePolicy;
template class BSTBTreePolicy<BSFixedString, Setting*, SettingCollectionMapEntry, BSTObjectArenaHeapAlloc, 128, 0>;
