namespace Scaleform {

class RefCountNTSImpl {
public:
    virtual ~RefCountNTSImpl();
    mutable int RefCount; // +0x08
    void Release() const;
};

namespace GFx {

class ASString {
public:
    void operator=(const char* str);
};

struct InfoInner {
    char pad00[0x38];
    int Type; // +0x38
};

struct InfoMid {
    char pad00[0x18];
    InfoInner* pInner; // +0x18
};

struct MovieDef {
    char pad00[0x38];
    InfoMid* pMid; // +0x38
};

struct DisplayObj : RefCountNTSImpl {
    virtual void v08(); virtual void v10(); virtual void v18();
    virtual void v20(); virtual void v28(); virtual void v30(); virtual void v38();
    virtual void v40(); virtual void v48(); virtual void v50(); virtual void v58();
    virtual void v60(); virtual void v68(); virtual void v70(); virtual void v78();
    virtual void v80(); virtual void v88(); virtual void v90(); virtual void v98();
    virtual void va0(); virtual void va8(); virtual void vb0(); virtual void vb8();
    virtual void vc0(); virtual void vc8(); virtual void vd0(); virtual void vd8();
    virtual void ve0(); virtual void ve8(); virtual void vf0(); virtual void vf8();
    virtual void v100(); virtual void v108(); virtual void v110(); virtual void v118();
    virtual void v120(); virtual void v128(); virtual void v130(); virtual void v138();
    virtual void v140(); virtual void v148(); virtual void v150(); virtual void v158();
    virtual void v160(); virtual void v168(); virtual void v170(); virtual void v178();
    virtual void v180(); virtual void v188(); virtual void v190(); virtual void v198();
    virtual void v1a0(); virtual void v1a8(); virtual void v1b0(); virtual void v1b8();
    virtual void v1c0(); virtual void v1c8(); virtual void v1d0(); virtual void v1d8();
    virtual void v1e0(); virtual void v1e8(); virtual void v1f0(); virtual void v1f8();
    virtual void v200(); virtual void v208();
    virtual MovieDef* GetMovieDef() const; // +0x210
};

struct Ptr {
    DisplayObj* pObject;
    __forceinline Ptr(const Ptr& src) {
        if (src.pObject) {
            ++src.pObject->RefCount;
        }
        pObject = src.pObject;
    }
    __forceinline ~Ptr() {
        if (pObject) {
            pObject->Release();
        }
    }
    operator DisplayObj*() const { return pObject; }
};

struct Content {
    char pad00[0x60];
    Ptr pDispObj; // +0x60

    __forceinline Ptr GetDispObj() const { return pDispObj; }
};

struct LoaderInfo {
    char pad00[0x60];
    Content* pContent; // +0x60

    void contentTypeGet(ASString& result);
};

void LoaderInfo::contentTypeGet(ASString& result) {
    if (pContent) {
        DisplayObj* d = pContent ? static_cast<DisplayObj*>(pContent->GetDispObj()) : 0;
        int type = d->GetMovieDef()->pMid->pInner->Type;
        if (type == 1) {
            result = "application/x-shockwave-flash";
            return;
        }
        if (type == 2) {
            result = "image";
            return;
        }
        result = "unknown";
        return;
    }
    result = "unknown";
}

}
}
