#pragma once

#include "engine/libs/containers/ctable.h"
#include "engine/libs/containers/ctablext.h"
#include "engine/libs/essentials/csymbol64.h"
#include <stddef.h>
namespace NRadEngine { class CSerializer; }
namespace NRadEngine { struct SVisGraphSectorData; }
namespace NRadEngine { struct SSectorTextureRequirement; }
namespace NRadEngine { class CStream; }
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { struct STextureStreamData; }
namespace NRadEngine { struct SObjectTSData; }
namespace NRadEngine { class COBB; }
namespace NRadEngine { struct SSectorTSData; }
namespace NRadEngine {
struct SVisGraphSectorData {
public:
    int offset;
    int count;
    int Serialize(::NRadEngine::CSerializer &);
};
}
static_assert(sizeof(::NRadEngine::SVisGraphSectorData) == 8, "sizeof NRadEngine::SVisGraphSectorData");
static_assert(offsetof(::NRadEngine::SVisGraphSectorData, offset) == 0, "offsetof NRadEngine::SVisGraphSectorData::offset");
static_assert(offsetof(::NRadEngine::SVisGraphSectorData, count) == 4, "offsetof NRadEngine::SVisGraphSectorData::count");
namespace NRadEngine {
struct SVisibilityGraph {
public:
    ::NRadEngine::CTable<::NRadEngine::SVisGraphSectorData> sectordata;
    ::NRadEngine::CTable<unsigned __int64> connections;
    int Serialize(::NRadEngine::CSerializer &);
};
}
static_assert(sizeof(::NRadEngine::SVisibilityGraph) == 112, "sizeof NRadEngine::SVisibilityGraph");
static_assert(offsetof(::NRadEngine::SVisibilityGraph, sectordata) == 0, "offsetof NRadEngine::SVisibilityGraph::sectordata");
static_assert(offsetof(::NRadEngine::SVisibilityGraph, connections) == 56, "offsetof NRadEngine::SVisibilityGraph::connections");
namespace NRadEngine {
struct SObjectTSData {
public:
    int texture;
    float maxtexelratio;
    int Serialize(::NRadEngine::CSerializer &);
};
}
static_assert(sizeof(::NRadEngine::SObjectTSData) == 8, "sizeof NRadEngine::SObjectTSData");
static_assert(offsetof(::NRadEngine::SObjectTSData, texture) == 0, "offsetof NRadEngine::SObjectTSData::texture");
static_assert(offsetof(::NRadEngine::SObjectTSData, maxtexelratio) == 4, "offsetof NRadEngine::SObjectTSData::maxtexelratio");
namespace NRadEngine {
struct SSectorTextureRequirement {
public:
    int texture;
    int mip;
    int Serialize(::NRadEngine::CSerializer &);
};
}
static_assert(sizeof(::NRadEngine::SSectorTextureRequirement) == 8, "sizeof NRadEngine::SSectorTextureRequirement");
static_assert(offsetof(::NRadEngine::SSectorTextureRequirement, texture) == 0, "offsetof NRadEngine::SSectorTextureRequirement::texture");
static_assert(offsetof(::NRadEngine::SSectorTextureRequirement, mip) == 4, "offsetof NRadEngine::SSectorTextureRequirement::mip");
namespace NRadEngine {
struct SSectorTSData {
public:
    ::NRadEngine::CTable<::NRadEngine::SSectorTextureRequirement> requirements;
    int Serialize(::NRadEngine::CSerializer &);
    int AttachToStream(::NRadEngine::CStream &);
};
}
static_assert(sizeof(::NRadEngine::SSectorTSData) == 56, "sizeof NRadEngine::SSectorTSData");
static_assert(offsetof(::NRadEngine::SSectorTSData, requirements) == 0, "offsetof NRadEngine::SSectorTSData::requirements");
namespace NRadEngine {
struct STextureStreamData {
public:
    unsigned int reversedmipoffsets[16];
    unsigned int reversedcmpmipsizes[16];
    unsigned int reversedmipsizes[16];
    int Serialize(::NRadEngine::CSerializer &);
};
}
static_assert(sizeof(::NRadEngine::STextureStreamData) == 192, "sizeof NRadEngine::STextureStreamData");
static_assert(offsetof(::NRadEngine::STextureStreamData, reversedmipoffsets) == 0, "offsetof NRadEngine::STextureStreamData::reversedmipoffsets");
static_assert(offsetof(::NRadEngine::STextureStreamData, reversedcmpmipsizes) == 64, "offsetof NRadEngine::STextureStreamData::reversedcmpmipsizes");
static_assert(offsetof(::NRadEngine::STextureStreamData, reversedmipsizes) == 128, "offsetof NRadEngine::STextureStreamData::reversedmipsizes");
namespace NRadEngine {
class CGTextureStreamingData {
public:
    ::NRadEngine::CSymbol64 packfilename;
    ::NRadEngine::CTable<::NRadEngine::CSymbol64> textures;
    ::NRadEngine::CTable<::NRadEngine::STextureStreamData> packfilelayouts;
    ::NRadEngine::CTable<::NRadEngine::SObjectTSData> objecttsdata;
    ::NRadEngine::CTable<::NRadEngine::COBB> sectorobbs;
    ::NRadEngine::CTableXT<::NRadEngine::SSectorTSData> sectortsdata;
    static const unsigned __int64 kDataVersion;
    CGTextureStreamingData();
    int Serialize(::NRadEngine::CSerializer &);
    int AttachToStream(::NRadEngine::CStream &);
    unsigned int Valid() const;
    void Reset();
    unsigned int ObjectSystem() const;
    const ::NRadEngine::CTable<::NRadEngine::CSymbol64> & Textures() const;
    const ::NRadEngine::CTable<::NRadEngine::COBB> & OBBs() const;
    const ::NRadEngine::SSectorTSData & SectorTexRequirements(unsigned __int64) const;
    const ::NRadEngine::CTable<::NRadEngine::SObjectTSData> & ObjectTexRequirements() const;
};
}
static_assert(sizeof(::NRadEngine::CGTextureStreamingData) == 288, "sizeof NRadEngine::CGTextureStreamingData");
static_assert(offsetof(::NRadEngine::CGTextureStreamingData, packfilename) == 0, "offsetof NRadEngine::CGTextureStreamingData::packfilename");
static_assert(offsetof(::NRadEngine::CGTextureStreamingData, textures) == 8, "offsetof NRadEngine::CGTextureStreamingData::textures");
static_assert(offsetof(::NRadEngine::CGTextureStreamingData, packfilelayouts) == 64, "offsetof NRadEngine::CGTextureStreamingData::packfilelayouts");
static_assert(offsetof(::NRadEngine::CGTextureStreamingData, objecttsdata) == 120, "offsetof NRadEngine::CGTextureStreamingData::objecttsdata");
static_assert(offsetof(::NRadEngine::CGTextureStreamingData, sectorobbs) == 176, "offsetof NRadEngine::CGTextureStreamingData::sectorobbs");
static_assert(offsetof(::NRadEngine::CGTextureStreamingData, sectortsdata) == 232, "offsetof NRadEngine::CGTextureStreamingData::sectortsdata");

namespace NRadEngine {
inline unsigned int CGTextureStreamingData::ObjectSystem() const { return objecttsdata.Used() > 0; }
}

#include "engine/libs/essentials/csymbol64.h"
inline const ::NRadEngine::CTable<::NRadEngine::COBB> & NRadEngine::CGTextureStreamingData::OBBs() const { return sectorobbs; }
inline const ::NRadEngine::CTable<::NRadEngine::SObjectTSData> & NRadEngine::CGTextureStreamingData::ObjectTexRequirements() const { return objecttsdata; }
inline const ::NRadEngine::CTable<::NRadEngine::CSymbol64> & NRadEngine::CGTextureStreamingData::Textures() const { return textures; }
