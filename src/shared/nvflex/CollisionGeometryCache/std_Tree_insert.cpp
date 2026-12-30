#include "f4_common.h"

// addr: 0x140259b10
// src: PC_PDB_2019 0x140259b10
// src: public symbol name, PC_PDB_2019 0x140259b10

inline void* operator new(unsigned __int64, void* _Where) { return _Where; }
inline void operator delete(void*, void*) {}

// std::pair<char const*, double>
struct LocalPair
{
    const char* first;
    double second;
};

// std::pair<char const* const, double>
struct CPair
{
    const char* const first;
    double second;

    CPair(LocalPair&& _Right) : first(_Right.first), second(_Right.second) {}
};

// std::_Tree_node
struct Node
{
    Node* _Left;
    Node* _Parent;
    Node* _Right;
    char _Color;
    char _Isnil;
    CPair _Myval;
};

// std::_Tree_const_iterator / _Tree_iterator
struct Iter
{
    Node* _Ptr;
};

// std::_Tree<std::_Tmap_traits<char const*, double, ...>>
class Tree
{
public:
    // _Buynode0
    Node* std_Tree_buy_Buynode0_char_double();
    // _Insert_hint
    Iter std_Tree_Insert_hint_char_double(Iter _Where, CPair& _Val, Node* _Node);

    Node* _Buynode(LocalPair&& _Val)
    {
        Node* _Pnode = std_Tree_buy_Buynode0_char_double();
        _Pnode->_Color = 0;
        _Pnode->_Isnil = 0;
        new ((void*)&_Pnode->_Myval) CPair(static_cast<LocalPair&&>(_Val));
        return _Pnode;
    }

    // insert
    Iter std_Tree_insert_double(Iter _Where, LocalPair&& _Val);
};

Iter Tree::std_Tree_insert_double(Iter _Where, LocalPair&& _Val)
{
    Node* _Newnode = _Buynode(static_cast<LocalPair&&>(_Val));
    return std_Tree_Insert_hint_char_double(_Where, _Newnode->_Myval, _Newnode);
}
