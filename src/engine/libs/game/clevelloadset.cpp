#include "game/clevelloadset.h"
#include "essentials/cmemorycontext.h"

namespace NRadEngine {
unsigned int CLevelLoadSet::Contains(CSymbol64 name) const {
    for (unsigned __int64 i = 0; i < Used(); ++i) {
        if ((*this)[i].levelname == name)
            return 1;
    }
    return 0;
}
}

namespace NRadEngine {
void NRadEngine::CLevelLoadSet::Append(const NRadEngine::SLevelLoad &desc) {
    for (unsigned __int64 i = 0; i < Used(); ++i) {
        if (data[i].levelname == desc.levelname) {
            data[i] = GetLast();
            GetLast() = desc;
            return;
        }
    }

    if (used != 32) {
        Grow(desc);
        return;
    }

    do { NWriteLog::WriteLog(NWriteLog::eError, 0, "Exceeded maximum number of levels in level set.\nAdded:"); } while (0);
    for (unsigned __int64 i = 0; i < Used(); ++i) {
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "\t%s", data[i].levelname.String()); } while (0);
    }
    do { NWriteLog::WriteLog(NWriteLog::eError, 0, "Not added:\n\t%s", desc.levelname.String()); } while (0);
}
}
