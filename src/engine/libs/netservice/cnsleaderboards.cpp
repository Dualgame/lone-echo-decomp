#include "engine/libs/essentials/inspect.h"
#include "engine/libs/crypt/crypt.h"
#include "engine/libs/netservice/cnsleaderboards.h"
#include "engine/libs/netservice/cnsileaderboards.h"
#include "engine/libs/netservice/cnsprovider.h"
namespace NRadEngine {
static CNSILeaderboards *nsleaderboards;
void CNSLeaderboards::Refresh() {
    if (nsleaderboards) nsleaderboards->Refresh();
}
}
