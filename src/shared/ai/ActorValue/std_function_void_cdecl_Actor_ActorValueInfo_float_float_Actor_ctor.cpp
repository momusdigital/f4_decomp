#include <functional>

class Actor;
class ActorValueInfo;

typedef void FnType(Actor*, const ActorValueInfo&, float, float, Actor*);

// src: PC_PDB_2019 0x1406a03f0
template std::function<FnType>::function(FnType&&);
