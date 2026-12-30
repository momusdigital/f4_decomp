#pragma once
#include "f4_common.h"

// An object that takes input events.  src: PC_PDB_2019 (class name)
class InputEvent;
class BSInputEventUser {
public:
    virtual ~BSInputEventUser();
    bool inputEventHandlingEnabled;

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void HandleInputEvent(const InputEvent *);

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void SetInputEventHandlingEnabled(bool);
};
