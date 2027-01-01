namespace NRadEngine { namespace NRadGame {
enum EHologramBillboardStyle : int { eBillboardToCam = 0, eBillboardToCamNoRoll = 1, eBillboardToCamRotatedToSphere = 2, eBillboardToCamNoRollRotatedToSphere = 3, eBillboardToPolarCoords = 4, eBillboardToSpine = 5, eBillboardToCone = 6, eBillboardNone = 7 };
}}
#include "game/r14/r14utils/sr14touchinteractutils.h"
#include "engine/libs/numerics/cmath.h"
#include "engine/libs/numerics/cquaternion.h"
#include "engine/libs/numerics/c3vector.h"
#include "engine/libs/components/ctransformcs.h"
#include "engine/libs/numerics/ctransf.h"
#include "engine/libs/components/cinputcs.h"
#include "engine/libs/containers/ctablext.h"
#include "engine/libs/essentials/cmemorycontext.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/input/data/sinputdata.h"
#include "engine/libs/numerics/c44matrix.h"
#include "game/r14/r14components/cr14playernavcs.h"

namespace NRadEngine { namespace NRadGame {
float SR14TouchInteractUtils::AngleAroundAxis(const CQuaternion &ori, const CQuaternion &initialori, const C3Vector &angleaxis)
{
    C3Vector baseforward = initialori.LeftMultUnitZ();
    C3Vector baseup = initialori.LeftMultUnitY();
    C3Vector baseright = initialori.LeftMultUnitX();
    C3Vector basedir = angleaxis.x * baseright + angleaxis.y * baseup + angleaxis.z * baseforward;
    basedir.Normalize();
    C3Vector outputaxis = basedir.Cross(baseright);
    if (outputaxis.SquaredMag() < 9.53674316e-07f)
        outputaxis = basedir.Cross(baseup);
    outputaxis.Normalize();
    C3Vector basedirlocal = angleaxis.Cross(C3Vector::unitx);
    if (basedirlocal.SquaredMag() < 9.53674316e-07f)
        basedirlocal = angleaxis.Cross(C3Vector::unity);
    basedirlocal.Normalize();
    C3Vector currdir = basedirlocal * ori;
    currdir.Normalize();
    C3Vector outputnormal = basedir.Cross(outputaxis).Normalized();
    float outputangle = C3Vector::AngleBetween(currdir, outputnormal);
    if (currdir.Cross(outputnormal).Dot(basedir) > 0.0f)
        outputangle = 6.28318548f - outputangle;
    outputangle = CMath::Mod(outputangle + 1.57079637f, 6.28318548f);
    if (outputangle > 3.14159274f)
        outputangle = (3.14159274f - (outputangle - 3.14159274f)) * -1.0f;
    return outputangle;
}
}}

namespace NRadEngine { namespace NRadGame {

CQuaternion SR14TouchInteractUtils::CalcBillboardOrientation(unsigned __int64 billboardstyle, const CTransfQS &playerfinaltrans, const CTransfQS &playertrans,
                                                             const C3Vector &objpos, const CQuaternion &initobjrot, float coneanglemax)
{
    CQuaternion result;
    switch (billboardstyle)
    {
    case eBillboardToSpine:
    {
        C3Vector forward = playerfinaltrans.T() - objpos;
        forward.Normalize();
        C3Vector up = playertrans.R().LeftMultUnitY();
        C3Vector right = up.Cross(forward);
        right.Normalize();
        C3Vector newforward = right.Cross(up);
        newforward.Normalize();
        forward = newforward;
        { C44Matrix rot(right, up, forward); result = CQuaternion::QFromRotationMatrix(rot); }
        break;
    }
    case eBillboardToCamNoRoll:
    {
        C3Vector playerbaseup = playertrans.R().LeftMultUnitY();
        C3Vector forward = playerfinaltrans.R().LeftMultUnitZ() * -1.0f;
        C3Vector right = playerfinaltrans.R().LeftMultUnitX() * -1.0f;
        right = right - right.Dot(playerbaseup) * playerbaseup;
        if (right.SquaredMag() > 9.53674316e-07f)
            right.Normalize();
        else
            right = playerfinaltrans.R().LeftMultUnitX();
        C3Vector up = forward.Cross(right).Normalized();
        { C44Matrix rot(right, up, forward); result = CQuaternion::QFromRotationMatrix(rot); }
        break;
    }
    case eBillboardToPolarCoords:
    {
        CQuaternion initialrot = initobjrot;
        initialrot = playertrans.R() * initialrot;
        C3Vector initialforward = initialrot.LeftMultUnitZ();
        C3Vector initialup = initialrot.LeftMultUnitY();
        C3Vector desiredforward = (playerfinaltrans.T() - objpos).Normalized();
        C3Vector desiredforwardflat = desiredforward - desiredforward.Dot(initialup) * initialup;
        desiredforwardflat.Normalize();
        CQuaternion rotateforward(initialforward, desiredforwardflat);
        rotateforward.Normalize();
        CQuaternion rotatetilt(initialforward * rotateforward, desiredforward);
        rotatetilt.Normalize();
        C3Vector right = initialrot.LeftMultUnitX() * rotateforward;
        C3Vector up = initialrot.LeftMultUnitY() * rotateforward;
        C3Vector forward = initialrot.LeftMultUnitZ() * rotateforward;
        up = up * rotatetilt;
        forward = forward * rotatetilt;
        right = right * rotatetilt;
        { C44Matrix rot(right, up, forward); result = CQuaternion::QFromRotationMatrix(rot); }
        break;
    }
    case eBillboardToCamRotatedToSphere:
    {
        result = playerfinaltrans.R();
        C3Vector lookfwd = result.LeftMultUnitZ();
        C3Vector tointeract = (objpos - playerfinaltrans.T()).Normalized();
        CQuaternion rotateforward(lookfwd, tointeract);
        rotateforward.Normalize();
        result = rotateforward * result;
        CQuaternion fliprot = CQuaternion::QFromAngleAxis(3.14159274f, result.LeftMultUnitY());
        result = fliprot * result;
        result.Normalize();
        break;
    }
    case eBillboardToCamNoRollRotatedToSphere:
    {
        C3Vector playerbaseup = playertrans.R().LeftMultUnitY();
        C3Vector forward = playerfinaltrans.R().LeftMultUnitZ() * -1.0f;
        C3Vector right = playerfinaltrans.R().LeftMultUnitX() * -1.0f;
        right = right - right.Dot(playerbaseup) * playerbaseup;
        if (right.SquaredMag() > 9.53674316e-07f)
            right.Normalize();
        else
            right = playerfinaltrans.R().LeftMultUnitX();
        C3Vector up = forward.Cross(right).Normalized();
        { C44Matrix rot(right, up, forward); result = CQuaternion::QFromRotationMatrix(rot); }
        C3Vector lookfwd = result.LeftMultUnitZ();
        C3Vector tointeract = (playerfinaltrans.T() - objpos).Normalized();
        CQuaternion rotateforward(lookfwd.Normalized(), tointeract.Normalized());
        rotateforward.Normalize();
        result = rotateforward * result;
        break;
    }
    case eBillboardToCam:
    {
        result = playerfinaltrans.R();
        CQuaternion fliprot = CQuaternion::QFromAngleAxis(3.14159274f, result.LeftMultUnitY());
        result = fliprot * result;
        result.Normalize();
        break;
    }
    case eBillboardToCone:
    {
        C3Vector tointeract = (playerfinaltrans.T() - objpos).Normalized();
        CQuaternion rotateforward(initobjrot.LeftMultUnitZ().Normalized(), tointeract);
        rotateforward.Normalize();
        float angle;
        C3Vector axis(0.0f);
        rotateforward.ToAngleAxis(angle, axis);
        angle = CMath::Clamp(angle, -coneanglemax, coneanglemax);
        result = CQuaternion::QFromAngleAxis(angle, axis) * initobjrot;
        break;
    }
    default:
        result = initobjrot;
        break;
    }
    return result;
}

}}

namespace NRadEngine { namespace NRadGame {
void SR14TouchInteractUtils::PlayerPosLookDirLevelSpace(const CComponentHandle<CR14PlayerNavCS> &hplayer, CncaGameSpace::MT *gamespace, C3Vector &pos, C3Vector &lookdir) {
    if (hplayer.Valid()) {
        CTransfQ xform = hplayer.ComponentSystem<CR14PlayerNavCS>()->FinalTransformLevelSpace(hplayer.Component(), gamespace);
        pos = xform.T();
        lookdir = xform.R().LeftMultUnitZ();
    }
}
}}

namespace NRadEngine { namespace NRadGame {
unsigned int SR14TouchInteractUtils::IsPlayerLookingAtPos(C3Vector playerposlevelspace, C3Vector playerviewlevelspace, C3Vector poslevelspace)
{
    C3Vector toplayer = poslevelspace - playerposlevelspace;
    float squareddist = toplayer.SquaredMag();
    float cosangle = CMath::Cos(toplayer.Dot(playerviewlevelspace) / toplayer.Mag());
    return squareddist < 4.0f && cosangle < CMath::Cos(0.785398185f);
}

unsigned int SR14TouchInteractUtils::IsPlayerLookingAtTransform(const CComponentHandle<CTransformCS> &transform, C3Vector playerposlevelspace, C3Vector playerviewlevelspace)
{
    const CTransformCS::MT *transformcs = transform.ComponentSystem<CTransformCS>();
    CTransfQ levelspacetrans = transformcs->ComputeLocalToLevelTransfQ(transform.Component());
    return IsPlayerLookingAtPos(playerposlevelspace, playerviewlevelspace, levelspacetrans.T());
}
}}

namespace NRadEngine { namespace NRadGame {
unsigned __int64 SR14TouchInteractUtils::BindSinglePressInput(CComponentHandle<CInputCS> &inputhandle, CSymbol64 input, CSymbol64 action, unsigned __int64 user)
{
    CTableXT<SInputActionData> actions(CMemParmsT<unsigned __int64>(1, 0, CMemoryContext::CurrentPtr()));
    actions.Grow();
    SInputActionData &newaction = actions.GetLast();
    newaction.action = action;
    newaction.holdtime = 0;
    newaction.userange = 0;
    newaction.bindings.Grow();
    SInputBindingData &binding = newaction.bindings.GetLast();
    binding.devicetype = RAD_SYM("Gamepad");
    binding.input = input;
    CInputCS *inputcs = inputhandle.ComponentSystem<CInputCS>()->GetST();
    inputcs->BindInputs(inputhandle.Component(), user, actions, 0);
    return 0;
}
}}

namespace NRadEngine { namespace NRadGame {
void SR14TouchInteractUtils::BindSinglePressFace3Input(CComponentHandle<CInputCS> &hinput, unsigned __int64 callback) {
    BindSinglePressInput(hinput, RAD_SYM("FaceButton3"), RAD_SYM("GamepadActivate"), callback);
}
}}

namespace NRadEngine { namespace NRadGame {
unsigned int SR14TouchInteractUtils::Input0Pressed(CComponentHandle<CInputCS> &inputhandle, unsigned __int64 user, const CTransfQS &playertrans, const C3Vector &interactpos)
{
    C3Vector tointeract = interactpos - playertrans.T();
    if (tointeract.SquaredMag() <= 1.0f)
    {
        C3Vector playerfwd = playertrans.R().LeftMultUnitZ();
        if (playerfwd.Dot(tointeract.Normalized()) > 0.25f)
            return inputhandle.ComponentSystem<CInputCS>()->Pressed(inputhandle.Component(), user, 0, 0);
    }
    return 0;
}
}}
