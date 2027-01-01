#pragma once

#include "engine/libs/containers/cmemblock.h"
#include <stddef.h>
namespace NRadEngine { class CStream; }
namespace NRadEngine {
struct SBVHTreeData {
public:
    ::NRadEngine::CMemBlockA<16> triangles;
    ::NRadEngine::CMemBlockA<16> nodes;
    int root;
    unsigned int _pad0;
    unsigned int _pad1;
    unsigned int _pad2;
    SBVHTreeData();
    int AttachToStream(::NRadEngine::CStream &);
    void Reset();
};
class CSerializer;
int Serialize(CSerializer &, SBVHTreeData &);
}
static_assert(sizeof(::NRadEngine::SBVHTreeData) == 64, "sizeof NRadEngine::SBVHTreeData");
static_assert(offsetof(::NRadEngine::SBVHTreeData, triangles) == 0, "offsetof NRadEngine::SBVHTreeData::triangles");
static_assert(offsetof(::NRadEngine::SBVHTreeData, nodes) == 24, "offsetof NRadEngine::SBVHTreeData::nodes");
static_assert(offsetof(::NRadEngine::SBVHTreeData, root) == 48, "offsetof NRadEngine::SBVHTreeData::root");
static_assert(offsetof(::NRadEngine::SBVHTreeData, _pad0) == 52, "offsetof NRadEngine::SBVHTreeData::_pad0");
static_assert(offsetof(::NRadEngine::SBVHTreeData, _pad1) == 56, "offsetof NRadEngine::SBVHTreeData::_pad1");
static_assert(offsetof(::NRadEngine::SBVHTreeData, _pad2) == 60, "offsetof NRadEngine::SBVHTreeData::_pad2");

#include "engine/libs/essentials/csymbol64.h"
inline NRadEngine::SBVHTreeData::SBVHTreeData() : root(0), _pad0(0), _pad1(0), _pad2(0) {}

namespace NRadEngine { class CSerializer; int Serialize(CSerializer &, SBVHTreeData &); }
