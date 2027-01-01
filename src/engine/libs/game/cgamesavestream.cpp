#include "game/cgamesavestream.h"
#include "error/cerrmsg.h"
#include "error/cerrordb.h"
#include "essentials/csymbol64.h"
#include "containers/cstack.h"
#include "essentials/cstream.h"
namespace NRadEngine {
void CGameSaveStream::BeginBlock(CSymbol64 name, unsigned __int64 version)
{
    SBlock block;
    block.name = name;
    block.version = version;
    block.startpos = stream->GetPos();
    block.endpos = -1;
    Copy(block.name);
    Copy(block.version);
    if (Loading() && block.name != name)
        SetError(AddErrorImpl(CErrMsg(RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/game/cgamesavestream.cpp", 31, RAD_SYM("RAD:SAVE ERROR"), "block name mismatch")));
    else
        blocks.Push(block);
}
}

namespace NRadEngine {
void CGameSaveStream::EndBlock(CSymbol64 name)
{
    SBlock block;
    if (!blocks.Pop(block)) {
        SetError(AddErrorImpl(CErrMsg(RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/game/cgamesavestream.cpp", 44, RAD_SYM("RAD:SAVE ERROR"), "ending block when none are open")));
        return;
    }
    if (block.name != name) {
        SetError(AddErrorImpl(CErrMsg(RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/game/cgamesavestream.cpp", 49, RAD_SYM("RAD:SAVE ERROR"), "ending incorrect block name")));
        return;
    }

    unsigned __int64 length = stream->GetPos() - block.startpos;
    unsigned __int64 savedlength = length;
    Copy(savedlength);
    if (Loading() && savedlength != length) {
        SetError(AddErrorImpl(CErrMsg(RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/game/cgamesavestream.cpp", 58, RAD_SYM("RAD:SAVE ERROR"), "serialized length does not match")));
        return;
    }

    CSymbol64 savedname = block.name;
    Copy(savedname);
    if (Loading() && savedname != block.name) {
        SetError(AddErrorImpl(CErrMsg(RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/game/cgamesavestream.cpp", 65, RAD_SYM("RAD:SAVE ERROR"), "savefile had incorrect block name")));
        return;
    }
}
}
