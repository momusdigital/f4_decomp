#include "f4_common.h"

namespace Scaleform {
namespace GFx {
class ASStringNode {
public:
    void AddRef() { ++RefCount; }
    void Release() { if (--RefCount == 0) ReleaseNode(); }
    void ReleaseNode();
    uint64_t unk00, unk08, unk10;
    unsigned RefCount;   // 18
};
class ASString {
public:
    ASString(const ASString& src) : pNode(src.pNode) { pNode->AddRef(); }
    ~ASString() { pNode->Release(); }
    ASString& operator=(const ASString& src) { AssignNode(src.pNode); return *this; }
    void AssignNode(ASStringNode* pnode) { pnode->AddRef(); pNode->Release(); pNode = pnode; }
    ASStringNode* pNode;
};
}
template <class T1, class T2> struct Pair { T1 First; T2 Second; };
namespace Alg {
template <class T> inline void Swap(T& a, T& b) { T temp(a); a = b; b = temp; }
template <class T1, class T2> void Swap(Pair<T1, T2>& l, Pair<T1, T2>& r);
}
}

using namespace Scaleform;

// src: PC_PDB_2019 0x1422b8060
template <>
void Alg::Swap<GFx::ASString, unsigned long>(Pair<GFx::ASString, unsigned long>& l, Pair<GFx::ASString, unsigned long>& r) {
    Swap(l.First, r.First);
    Swap(l.Second, r.Second);
}
