#include <string.h>

namespace Scaleform {
namespace GFx {

struct ASStringNode {
    char pad00[0x18];
    unsigned int RefCount; // +0x18
    void ReleaseNode();
};

class ASString {
public:
    ASStringNode* pNode;

    ASString(ASStringNode* pnode) : pNode(pnode) {
        ++pNode->RefCount;
    }
    ~ASString() {
        ASStringNode* p = pNode;
        if (--p->RefCount == 0) {
            p->ReleaseNode();
        }
    }
    ASString& operator=(const ASString& src) {
        ++src.pNode->RefCount;
        ASStringNode* p = pNode;
        if (--p->RefCount == 0) {
            p->ReleaseNode();
        }
        pNode = src.pNode;
        return *this;
    }
};

class ASStringManager {
public:
    ASStringNode* CreateConstStringNode(const char* pstr, unsigned __int64 length, unsigned long strFlags);
    ASString CreateConstString(const char* pstr) {
        return ASString(CreateConstStringNode(pstr, strlen(pstr), 0));
    }
};

struct LocalMovieImpl {
    char pad00[0x3120];
    int DeviceOrientation; // +0x3120
};

struct MovieRoot {
    char pad00[0x10];
    LocalMovieImpl* pMovieImpl; // +0x10
};

struct StringMgrHolder {
    char pad00[0x208];
    ASStringManager* pStringManager; // +0x208
};

struct LocalVM {
    char pad00[0x10];
    StringMgrHolder* pHolder; // +0x10
    char pad18[0x2B8];
    MovieRoot* pMovieRoot;    // +0x2D0
};

struct LocalTraits {
    char pad00[0x80];
    LocalVM* pVM; // +0x80
};

struct Stage {
    char pad00[0x28];
    LocalTraits* pTraits; // +0x28

    void deviceOrientationGet(ASString& result);
};

void Stage::deviceOrientationGet(ASString& result) {
    LocalVM* vm = pTraits->pVM;
    const char* s;
    switch (vm->pMovieRoot->pMovieImpl->DeviceOrientation) {
    case 0:
        s = "default";
        break;
    case 1:
        s = "rotatedLeft";
        break;
    case 2:
        s = "rotatedRight";
        break;
    case 3:
        s = "upsideDown";
        break;
    default:
        s = "unknown";
        break;
    }
    result = vm->pHolder->pStringManager->CreateConstString(s);
}

}
}
