#include "audio/wwise/cwwisesoundbankresource.h"
#include "resource/cresourceinstance.h"
#include "audio/wwise/cwwiseengine.h"
#include "engine/libs/audio/wwise/cwwiseengine.h"
#include "engine/libs/essentials/cglobal.h"
#include "engine/libs/audio/wwise/cwwisesoundbankresource.h"
#include "engine/libs/presence/cpresence.h"
#include "engine/libs/error/errormacros.h"

#include "engine/libs/essentials/csymbol64.h"
namespace NRadEngine {
const CSymbol64 CWWiseSoundBankResource::kStreamedFileResource = RAD_SYM("CWwiseStreamedFileWin7");
}

namespace NRadEngine {
CWWiseSoundBankResource::CWWiseSoundBankResource(const CPresenceInit &data)
    : CResource(data) {
}
}

namespace NRadEngine {
void CWWiseSoundBankResource::Reset() { bank.Reset(); }
}

namespace NRadEngine {
int CWWiseSoundBankResource::Load(SResourceLoadContext &context) {
    RAD_RETURN_ON_ERROR(bank.AttachToStream(context.data[0]));
    return 0;
}
}

namespace NRadEngine {
int CWWiseSoundBankInstance::Initialize() {
    RAD_CHECK(CResourceInstanceT<CWWiseSoundBankResource>::Initialize());
    CGlobal<CWwiseEngine> engine(0);
    RAD_CHECK(engine->LoadBank(*Resource(), 0));
    return 0;
}
}

namespace NRadEngine {
int CWWiseSoundBankInstance::Shutdown()
{
    int result = CGlobal<CWwiseEngine>::Instance()->UnloadBank(*Resource(), nullptr);
    if (result == 0)
        return CResourceInstance::Shutdown();
    return result;
}
}
