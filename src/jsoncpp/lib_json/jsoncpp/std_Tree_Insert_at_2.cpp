#include <set>
#include <string>

// src: Standard library string-node allocation and ordered insertion.
typedef std::set<std::string>::_Mybase StringTree;
template StringTree::iterator StringTree::_Insert_at<std::string, std::_Nil>(
    bool, StringTree::_Nodeptr, std::string&&, std::_Nil);
