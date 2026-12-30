#pragma once
#include "f4_common.h"
template <class T> struct NiRect;

class BSGFxDisplayObject {unsigned char storage[72];public:virtual ~BSGFxDisplayObject();

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void RemoveChild(const BSGFxDisplayObject &);
    bool GotoAndStop(const char *);
    bool SetText(const char *);
    NiRect<float> GetBounds(const char *) const;
    void *GetDisplayObject() const;
    float GetAlphaNormalized() const;
    float GetBlendedAlpha() const;

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    bool GotoAndPlay(const char *);
    bool GotoAndPlayI(unsigned int);
    bool GotoAndStopI(unsigned int);
    bool SetTextHTML(const char *);
};
