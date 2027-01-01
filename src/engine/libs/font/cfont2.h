#pragma once

#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/gs/cgtexture.h"
#include "engine/libs/resource/cresourceinstance.h"
#include <stddef.h>
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { class CFont2Resource; }
namespace NRadEngine { class CGTexture; }
namespace NRadEngine {
class CFont2 : public ::NRadEngine::CResourceInstance {
public:
    ::NRadEngine::CGTexture texture;
    ::NRadEngine::CSymbol64 fontname;
    ::NRadEngine::CSymbol64 stylename;
    unsigned __int64 languageid;
    CFont2();
    virtual ~CFont2();
    virtual int Load(::NRadEngine::CSymbol64, unsigned int);
    virtual int Unload(unsigned int);
    virtual int Initialize();
    virtual int Shutdown();
    void SetFontName(::NRadEngine::CSymbol64);
    void SetStyleName(::NRadEngine::CSymbol64);
    void SetLanguageID(unsigned __int64);
    const ::NRadEngine::CFont2Resource * Resource() const;
    const ::NRadEngine::CGTexture & Texture() const;
    ::NRadEngine::CSymbol64 FontName() const;
    ::NRadEngine::CSymbol64 StyleName() const;
    unsigned __int64 LanguageID() const;
};
}
static_assert(sizeof(::NRadEngine::CFont2) == 72, "sizeof NRadEngine::CFont2");
static_assert(offsetof(::NRadEngine::CFont2, texture) == 24, "offsetof NRadEngine::CFont2::texture");
static_assert(offsetof(::NRadEngine::CFont2, fontname) == 48, "offsetof NRadEngine::CFont2::fontname");
static_assert(offsetof(::NRadEngine::CFont2, stylename) == 56, "offsetof NRadEngine::CFont2::stylename");
static_assert(offsetof(::NRadEngine::CFont2, languageid) == 64, "offsetof NRadEngine::CFont2::languageid");

#include "engine/libs/font/cfont2resource.h"
#include "engine/libs/presence/cpresence.h"
namespace NRadEngine {
inline const CFont2Resource *CFont2::Resource() const { return prcast_<CFont2Resource>(resource); }
}

inline const ::NRadEngine::CGTexture &NRadEngine::CFont2::Texture() const { return texture; }

namespace NRadEngine {
inline void CFont2::SetFontName(CSymbol64 name) { fontname = name; }
inline void CFont2::SetStyleName(CSymbol64 name) { stylename = name; }
}

namespace NRadEngine {
inline CSymbol64 CFont2::FontName() const { return fontname; }
}
namespace NRadEngine {
inline unsigned __int64 CFont2::LanguageID() const { return languageid; }
inline void CFont2::SetLanguageID(unsigned __int64 id) { languageid = id; }
}
