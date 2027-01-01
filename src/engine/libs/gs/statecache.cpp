#include "engine/libs/gs/cgresourcetracker.h"
#include "engine/libs/gs/cgrasterizerstate.h"
#include "engine/libs/gs/cgdepthstencilstate.h"
#include "engine/libs/essentials/utils.h"
#include "engine/libs/gs/cgshaderset.h"
namespace NRadEngine {
static void PackUint(unsigned __int64 &hash, unsigned int val, unsigned int shift) { hash |= (unsigned __int64)val << shift; }
static void PackUint(unsigned __int64 &hash, unsigned int val, unsigned int shift, unsigned int bits) {
    const unsigned int mask = (1u << bits) - 1;
    PackUint(hash, val & mask, shift);
}
static void PackReal(unsigned __int64 &hash, float value, unsigned int shift) { PackUint(hash, bitcast_<unsigned int>(value), shift); }
unsigned __int64 MakeSamplerHash(const SSamplerData &sampler) {
    unsigned __int64 hash = 0;
    PackUint(hash, sampler.wraps, 0, 3);
    PackUint(hash, sampler.wrapt, 3, 3);
    PackUint(hash, sampler.wrapr, 6, 3);
    PackUint(hash, sampler.minlod, 9, 6);
    PackUint(hash, sampler.maxlod, 15, 6);
    PackUint(hash, sampler.maxaniso - 1, 21, 3);
    PackUint(hash, sampler.minfilter, 27, 1);
    PackUint(hash, sampler.maxfilter, 28, 1);
    PackUint(hash, sampler.filtermips, 29, 1);
    PackReal(hash, sampler.bias, 32);
    return hash;
}
unsigned __int64 MakeRasterizerHash(const SGRasterizerStateDesc &statedesc) {
    unsigned __int64 hash = 0;
    PackUint(hash, statedesc.cullmode, 0, 2);
    PackUint(hash, statedesc.wireframe, 2, 1);
    PackUint(hash, statedesc.depthbias, 3, 32);
    PackUint(hash, statedesc.enablezclip, 36, 1);
    return hash;
}
unsigned __int64 MakeDepthStencilHash(const SGDepthStencilStateDesc &statedesc) {
    unsigned __int64 hash = 0;
    PackUint(hash, statedesc.depthtest, 0, 1);
    PackUint(hash, statedesc.depthwrite, 1, 1);
    PackUint(hash, statedesc.depthtestfunc, 2, 3);
    PackUint(hash, statedesc.stencilmode, 5, 2);
    PackUint(hash, statedesc.readmask, 7, 8);
    PackUint(hash, statedesc.writemask, 15, 8);
    PackUint(hash, statedesc.stencilref, 23, 8);
    PackUint(hash, statedesc.frontstencilstate.failop, 31, 3);
    PackUint(hash, statedesc.frontstencilstate.depthfailop, 34, 3);
    PackUint(hash, statedesc.frontstencilstate.passop, 37, 3);
    PackUint(hash, statedesc.frontstencilstate.func, 40, 3);
    PackUint(hash, statedesc.backstencilstate.failop, 43, 3);
    PackUint(hash, statedesc.backstencilstate.depthfailop, 46, 3);
    PackUint(hash, statedesc.backstencilstate.passop, 49, 3);
    PackUint(hash, statedesc.backstencilstate.func, 52, 3);
    return hash;
}
}
