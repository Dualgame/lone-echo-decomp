#pragma once

#include "engine/libs/containers/cfixedstring.h"
#include "engine/libs/containers/cflags.h"
#include "engine/libs/containers/cmap.h"
#include "engine/libs/containers/ctable.h"
#include "engine/libs/gs/gstypes.h"
#include <stddef.h>
namespace NRadEngine { class CMemBlock; }
namespace NRadEngine { enum EShaderType : int; }
namespace NRadEngine { struct SShaderInputData; }
namespace NRadEngine { struct SSamplerData; }
namespace NRadEngine { class CGVertexFormat; }
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { struct SShaderInputInfo; }
namespace NRadEngine {
class CGShaderCompiler {
public:
    struct SGCompileOptions {
    public:
        const char * code;
        unsigned __int64 codesize;
        const char * entrypoint;
        ::NRadEngine::EShaderType type;
        ::NRadEngine::CFlagsT<unsigned int,1> flags;
        ::NRadEngine::CFixedStringT<64> defines[16];
        unsigned __int64 numdefines;
        ::NRadEngine::CFixedStringT<512> includedirs[16];
        unsigned int numincludedirs;
        ::NRadEngine::CGShaderCompiler::EPlatform platform;
        const char * assetid;
        SGCompileOptions();
        unsigned int TesselationEnabled() const;
        unsigned int GSEnabled() const;
    };
    static const unsigned __int64 kMaxDefines;
    static const unsigned __int64 kMaxIncludeDirs;
    enum EPlatform : int { eWin7 = 0, eWin10 = 1, ePS4 = 2, eXB1 = 3, eInvalidPlatform = 4 };
    static int CompileShader(const ::NRadEngine::CGShaderCompiler::SGCompileOptions &, ::NRadEngine::CMemBlock &, ::NRadEngine::CTable<::NRadEngine::CFixedStringT<512> > *);
    static int ReflectShader(const ::NRadEngine::CMemBlock &, ::NRadEngine::EShaderType, ::NRadEngine::CGShaderCompiler::EPlatform, const char *, ::NRadEngine::CTable<::NRadEngine::SShaderInputData> &, ::NRadEngine::CTable<::NRadEngine::SSamplerData> &, ::NRadEngine::CGVertexFormat &);
    static int FinalizeShader(const ::NRadEngine::CMemBlock &, ::NRadEngine::CGShaderCompiler::EPlatform, const char *, ::NRadEngine::CMemBlock &, ::NRadEngine::CMemBlock &, unsigned int &, ::NRadEngine::CMemBlock &, unsigned int &);
    static int RemapShaderInputs(const char *, const ::NRadEngine::CTable<::NRadEngine::SSamplerData> &, const ::NRadEngine::CMap<::NRadEngine::CSymbol64,::NRadEngine::SShaderInputInfo> &, ::NRadEngine::CTable<::NRadEngine::SShaderInputData> &, ::NRadEngine::CTable<::NRadEngine::SSamplerData> &);
    static int SplitCompileOptions(const char *, ::NRadEngine::CFixedStringT<64> *, unsigned __int64 &, const char *);
};
}
static_assert(sizeof(::NRadEngine::CGShaderCompiler) == 1, "sizeof NRadEngine::CGShaderCompiler");
static_assert(sizeof(::NRadEngine::CGShaderCompiler::SGCompileOptions) == 9272, "sizeof NRadEngine::CGShaderCompiler::SGCompileOptions");
static_assert(offsetof(::NRadEngine::CGShaderCompiler::SGCompileOptions, code) == 0, "offsetof NRadEngine::CGShaderCompiler::SGCompileOptions::code");
static_assert(offsetof(::NRadEngine::CGShaderCompiler::SGCompileOptions, codesize) == 8, "offsetof NRadEngine::CGShaderCompiler::SGCompileOptions::codesize");
static_assert(offsetof(::NRadEngine::CGShaderCompiler::SGCompileOptions, entrypoint) == 16, "offsetof NRadEngine::CGShaderCompiler::SGCompileOptions::entrypoint");
static_assert(offsetof(::NRadEngine::CGShaderCompiler::SGCompileOptions, type) == 24, "offsetof NRadEngine::CGShaderCompiler::SGCompileOptions::type");
static_assert(offsetof(::NRadEngine::CGShaderCompiler::SGCompileOptions, flags) == 28, "offsetof NRadEngine::CGShaderCompiler::SGCompileOptions::flags");
static_assert(offsetof(::NRadEngine::CGShaderCompiler::SGCompileOptions, defines) == 32, "offsetof NRadEngine::CGShaderCompiler::SGCompileOptions::defines");
static_assert(offsetof(::NRadEngine::CGShaderCompiler::SGCompileOptions, numdefines) == 1056, "offsetof NRadEngine::CGShaderCompiler::SGCompileOptions::numdefines");
static_assert(offsetof(::NRadEngine::CGShaderCompiler::SGCompileOptions, includedirs) == 1064, "offsetof NRadEngine::CGShaderCompiler::SGCompileOptions::includedirs");
static_assert(offsetof(::NRadEngine::CGShaderCompiler::SGCompileOptions, numincludedirs) == 9256, "offsetof NRadEngine::CGShaderCompiler::SGCompileOptions::numincludedirs");
static_assert(offsetof(::NRadEngine::CGShaderCompiler::SGCompileOptions, platform) == 9260, "offsetof NRadEngine::CGShaderCompiler::SGCompileOptions::platform");
static_assert(offsetof(::NRadEngine::CGShaderCompiler::SGCompileOptions, assetid) == 9264, "offsetof NRadEngine::CGShaderCompiler::SGCompileOptions::assetid");
