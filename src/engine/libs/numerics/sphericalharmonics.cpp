#include "numerics/c3vector.h"
#include "numerics/crandom.h"
#include "numerics/cmath.h"

namespace NRadEngine {

static void SquareToConcetricDiskMapping(float x, float y, float &u, float &v) {
    float r, phi;
    float a = 2.0f * x - 1.0f;
    float b = 2.0f * y - 1.0f;
    if (a > -b) {
        if (a > b) {
            r = a;
            phi = 0.785398185f * (b / a);
        } else {
            r = b;
            phi = 0.785398185f * (2.0f - a / b);
        }
    } else {
        if (a < b) {
            r = -a;
            phi = 0.785398185f * (b / a) + 3.14159274f;
        } else {
            r = -b;
            if (b != 0.0f)
                phi = 0.785398185f * (6.0f - a / b);
            else
                phi = 0.0f;
        }
    }
    u = r * CMath::Cos(phi);
    v = r * CMath::Sin(phi);
}

}
namespace NRadEngine {
void GenerateJitteredCosHemisphere(C3Vector *samples, unsigned __int64 sqrtnumsamples) {
    CRandom rand(0);
    unsigned __int64 index = 0;
    for (unsigned __int64 y = 0; y < sqrtnumsamples; y++) {
        for (unsigned __int64 x = 0; x < sqrtnumsamples; x++) {
            float jitteredx = (x + rand.real_()) / sqrtnumsamples;
            float jitteredy = (y + rand.real_()) / sqrtnumsamples;
            float u, v;
            SquareToConcetricDiskMapping(jitteredx, jitteredy, u, v);
            C3Vector dir(0.0f);
            float r = u * u + v * v;
            dir.x = u;
            dir.y = CMath::Sqrt(1.0f - r);
            dir.z = v;
            samples[index++] = dir;
        }
    }
}
}

#include "engine/libs/numerics/sphericalharmonics.h"

#include "poly_coeffs.h"

namespace NRadEngine {
static double kClebschGordanCoeffs[9][9][9] = {
    {
        {0.2820954243025208, 1.54588865738e-05, 2.1611291802e-06, -8.7716883291e-06, -2.93060766824e-05, 1.62474338928e-05, -1.39514733246e-05, 3.35703859247e-05, 2.81461677531e-05},
        {1.54588865738e-05, 0.2820800087806409, 1.25852289918e-05, -2.27004269311e-05, -2.58186875378e-05, -3.4752507951e-06, 9.4130827403e-06, -1.0640444006e-06, -2.45415833198e-05},
        {2.1611291802e-06, 1.25852289918e-05, 0.2820830928810676, 2.60035521298e-05, -1.0640444006e-06, 3.08265865953e-05, 1.35986032016e-05, 8.3075302302e-06, -1.5858898944e-06},
        {-8.7716883291e-06, -2.27004269311e-05, 2.60035521298e-05, 0.2821236127083445, -1.00189053871e-05, -1.0640444006e-06, 1.70015969448e-05, -6.6470305836e-06, 4.6786402472e-06},
        {-2.93060766824e-05, -2.58186875378e-05, -1.0640444006e-06, -1.00189053871e-05, 0.282020857762314, -8.883788871e-07, 2.2221103692e-05, 2.6699820912e-06, 6.67676184046e-05},
        {1.62474338928e-05, -3.4752507951e-06, 3.08265865953e-05, -1.0640444006e-06, -8.883788871e-07, 0.2820845133722095, -1.18032344343e-05, -1.21752645582e-05, -2.51199296198e-05},
        {-1.39514733246e-05, 9.4130827403e-06, 1.35986032016e-05, 1.70015969448e-05, 2.2221103692e-05, -1.18032344343e-05, 0.2820974620351407, 1.5619860109e-05, -3.2546002872e-05},
        {3.35703859247e-05, -1.0640444006e-06, 8.3075302302e-06, -6.6470305836e-06, 2.6699820912e-06, -1.21752645582e-05, 1.5619860109e-05, 0.2820820247417227, 3.52093972331e-05},
        {2.81461677531e-05, -2.45415833198e-05, -1.5858898944e-06, 4.6786402472e-06, 6.67676184046e-05, -2.51199296198e-05, -3.2546002872e-05, 3.52093972331e-05, 0.2821900696179871},
    },
    {
        {1.54588865738e-05, 0.2820800087806409, 1.25852289918e-05, -2.27004269311e-05, -2.58186875378e-05, -3.4752507951e-06, 9.4130827403e-06, -1.0640444006e-06, -2.45415833198e-05},
        {0.2820800087806409, 3.02590966982e-05, -2.691922143e-06, -1.99991024475e-05, -9.0961730835e-05, 4.09838546483e-05, -0.1261465467232268, -6.881364651e-07, -0.2185411483401206},
        {1.25852289918e-05, -2.691922143e-06, 2.3878210793e-05, -8.242066118e-07, -6.881364651e-07, 0.2185020858841617, -9.1427612004e-06, -9.4309349718e-06, -1.94578459965e-05},
        {-2.27004269311e-05, -1.99991024475e-05, -8.242066118e-07, -7.7606235776e-06, 0.2184527783792108, -6.881364651e-07, 1.72124213744e-05, 2.0681626553e-06, 5.17180603661e-05},
        {-2.58186875378e-05, -9.0961730835e-05, -6.881364651e-07, 0.2184527783792109, -1.49725655758e-05, -2.74936522314e-05, 5.40811941449e-05, -1.21883724151e-05, 6.42874239417e-05},
        {-3.4752507951e-06, 4.09838546483e-05, 0.2185020858841617, -6.881364651e-07, -2.74936522314e-05, 3.26961465249e-05, -4.3775802835e-06, 2.91157287591e-05, -1.02292406869e-05},
        {9.4130827403e-06, -0.1261465467232268, -9.1427612004e-06, 1.72124213744e-05, 5.40811941449e-05, -4.3775802836e-06, 2.15307894862e-05, 1.6668105686e-06, 1.50808948355e-05},
        {-1.0640444006e-06, -6.881364651e-07, -9.4309349718e-06, 2.0681626554e-06, -1.21883724151e-05, 2.91157287591e-05, 1.6668105686e-06, 4.1578956509e-06, 2.51576465477e-05},
        {-2.45415833198e-05, -0.2185411483401206, -1.94578459965e-05, 5.17180603661e-05, 6.42874239417e-05, -1.02292406869e-05, 1.50808948355e-05, 2.51576465477e-05, 3.38820680771e-05},
    },
    {
        {2.1611291802e-06, 1.25852289918e-05, 0.2820830928810676, 2.60035521298e-05, -1.0640444006e-06, 3.08265865953e-05, 1.35986032016e-05, 8.3075302302e-06, -1.5858898944e-06},
        {1.25852289918e-05, -2.691922143e-06, 2.3878210793e-05, -8.242066118e-07, -6.881364651e-07, 0.2185020858841617, -9.1427612004e-06, -9.4309349718e-06, -1.94578459965e-05},
        {0.2820830928810676, 2.3878210793e-05, 1.43240893262e-05, 6.4349958888e-06, -9.4309349718e-06, 5.690309801e-06, 0.2523016591388778, 4.754122938e-05, -9.638440378e-07},
        {2.60035521298e-05, -8.242066118e-07, 6.4349958888e-06, -5.1487762664e-06, 2.0681626554e-06, -9.4309349718e-06, 1.20991116252e-05, 0.2185001581960884, 2.72731269299e-05},
        {-1.0640444006e-06, -6.881364651e-07, -9.4309349718e-06, 2.0681626554e-06, -1.21883724151e-05, 2.91157287591e-05, 1.6668105686e-06, 4.1578956509e-06, 2.51576465477e-05},
        {3.08265865953e-05, 0.2185020858841617, 5.690309801e-06, -9.4309349718e-06, 2.91157287591e-05, -9.5413097521e-06, 3.70137939468e-05, 5.509897904e-07, -1.4269125437e-05},
        {1.35986032016e-05, -9.1427612004e-06, 0.2523016591388778, 1.20991116252e-05, 1.6668105686e-06, 3.70137939468e-05, 5.97338544009e-05, 3.27039512183e-05, -1.25540141362e-05},
        {8.3075302302e-06, -9.4309349718e-06, 4.754122938e-05, 0.2185001581960884, 4.1578956509e-06, 5.509897904e-07, 3.27039512183e-05, -4.262825759e-05, -3.72723670634e-05},
        {-1.5858898944e-06, -1.94578459965e-05, -9.638440378e-07, 2.72731269299e-05, 2.51576465477e-05, -1.4269125437e-05, -1.25540141362e-05, -3.72723670634e-05, 1.54299185479e-05},
    },
    {
        {-8.7716883291e-06, -2.27004269311e-05, 2.60035521298e-05, 0.2821236127083445, -1.00189053871e-05, -1.0640444006e-06, 1.70015969448e-05, -6.6470305836e-06, 4.6786402472e-06},
        {-2.27004269311e-05, -1.99991024475e-05, -8.242066118e-07, -7.7606235776e-06, 0.2184527783792108, -6.881364651e-07, 1.72124213744e-05, 2.0681626553e-06, 5.17180603661e-05},
        {2.60035521298e-05, -8.242066118e-07, 6.4349958888e-06, -5.1487762664e-06, 2.0681626554e-06, -9.4309349718e-06, 1.20991116252e-05, 0.2185001581960884, 2.72731269299e-05},
        {0.2821236127083445, -7.7606235776e-06, -5.1487762664e-06, -1.27509721558e-05, 1.24743898973e-05, 2.0681626553e-06, -0.1261969668574597, 5.38581173947e-05, 0.2186265507314618},
        {-1.00189053871e-05, 0.2184527783792108, 2.0681626554e-06, 1.24743898973e-05, -2.680572549e-07, -1.21883724151e-05, 1.48023335678e-05, 2.2821640864e-05, -6.5078871379e-06},
        {-1.0640444006e-06, -6.881364651e-07, -9.4309349718e-06, 2.0681626554e-06, -1.21883724151e-05, 2.91157287591e-05, 1.6668105686e-06, 4.1578956509e-06, 2.51576465477e-05},
        {1.70015969448e-05, 1.72124213744e-05, 1.20991116252e-05, -0.1261969668574597, 1.48023335678e-05, 1.6668105686e-06, 9.314127344e-06, -2.9485608556e-05, -3.75097561189e-05},
        {-6.6470305836e-06, 2.0681626554e-06, 0.2185001581960884, 5.38581173947e-05, 2.2821640864e-05, 4.1578956509e-06, -2.9485608556e-05, -4.54290053678e-05, 2.06305964096e-05},
        {4.6786402472e-06, 5.17180603661e-05, 2.72731269299e-05, 0.2186265507314618, -6.5078871379e-06, 2.51576465477e-05, -3.75097561189e-05, 2.06305964096e-05, -3.65911027883e-05},
    },
    {
        {-2.93060766824e-05, -2.58186875378e-05, -1.0640444006e-06, -1.00189053871e-05, 0.282020857762314, -8.883788871e-07, 2.2221103692e-05, 2.6699820912e-06, 6.67676184046e-05},
        {-2.58186875378e-05, -9.0961730835e-05, -6.881364651e-07, 0.2184527783792109, -1.49725655758e-05, -2.74936522314e-05, 5.40811941449e-05, -1.21883724151e-05, 6.42874239417e-05},
        {-1.0640444006e-06, -6.881364651e-07, -9.4309349718e-06, 2.0681626554e-06, -1.21883724151e-05, 2.91157287591e-05, 1.6668105686e-06, 4.1578956509e-06, 2.51576465477e-05},
        {-1.00189053871e-05, 0.2184527783792108, 2.0681626554e-06, 1.24743898973e-05, -2.680572549e-07, -1.21883724151e-05, 1.48023335678e-05, 2.2821640864e-05, -6.5078871379e-06},
        {0.282020857762314, -1.49725655758e-05, -1.21883724151e-05, -2.680572549e-07, -0.0001440648828465, 4.19541928422e-05, -0.1801761844875496, -4.40116879405e-05, -1.21795563788e-05},
        {-8.883788871e-07, -2.74936522314e-05, 2.91157287591e-05, -1.21883724151e-05, 4.19541928422e-05, -6.3776862984e-06, 8.136152078e-07, 0.156037781105493, -4.23950569009e-05},
        {2.2221103692e-05, 5.40811941449e-05, 1.6668105686e-06, 1.48023335678e-05, -0.1801761844875496, 8.136152078e-07, -4.70215217619e-05, 8.8603956619e-06, -6.99334390822e-05},
        {2.6699820912e-06, -1.21883724151e-05, 4.1578956509e-06, 2.2821640864e-05, -4.40116879405e-05, 0.156037781105493, 8.8603956619e-06, 4.5112946962e-06, -4.36228074399e-05},
        {6.67676184046e-05, 6.42874239417e-05, 2.51576465477e-05, -6.5078871379e-06, -1.21795563788e-05, -4.23950569009e-05, -6.99334390822e-05, -4.36228074399e-05, 4.64225779228e-05},
    },
    {
        {1.62474338928e-05, -3.4752507951e-06, 3.08265865953e-05, -1.0640444006e-06, -8.883788871e-07, 0.2820845133722095, -1.18032344343e-05, -1.21752645582e-05, -2.51199296198e-05},
        {-3.4752507951e-06, 4.09838546483e-05, 0.2185020858841617, -6.881364651e-07, -2.74936522314e-05, 3.26961465249e-05, -4.3775802835e-06, 2.91157287591e-05, -1.02292406869e-05},
        {3.08265865953e-05, 0.2185020858841617, 5.690309801e-06, -9.4309349718e-06, 2.91157287591e-05, -9.5413097521e-06, 3.70137939468e-05, 5.509897904e-07, -1.4269125437e-05},
        {-1.0640444006e-06, -6.881364651e-07, -9.4309349718e-06, 2.0681626554e-06, -1.21883724151e-05, 2.91157287591e-05, 1.6668105686e-06, 4.1578956509e-06, 2.51576465477e-05},
        {-8.883788871e-07, -2.74936522314e-05, 2.91157287591e-05, -1.21883724151e-05, 4.19541928422e-05, -6.3776862984e-06, 8.136152078e-07, 0.156037781105493, -4.23950569009e-05},
        {0.2820845133722095, 3.26961465249e-05, -9.5413097521e-06, 2.91157287591e-05, -6.3776862984e-06, 6.55872342347e-05, 0.0900941274016154, -2.074106599e-07, -0.1561155708913414},
        {-1.18032344343e-05, -4.3775802835e-06, 3.70137939468e-05, 1.6668105686e-06, 8.136152078e-07, 0.0900941274016154, -3.20269356517e-05, -2.56083912221e-05, 5.6075613965e-06},
        {-1.21752645582e-05, 2.91157287591e-05, 5.509897904e-07, 4.1578956509e-06, 0.156037781105493, -2.074106599e-07, -2.56083912221e-05, 1.36780136611e-05, 5.4444904973e-06},
        {-2.51199296198e-05, -1.02292406868e-05, -1.4269125437e-05, 2.51576465477e-05, -4.23950569009e-05, -0.1561155708913414, 5.6075613965e-06, 5.4444904973e-06, -7.9556331239e-06},
    },
    {
        {-1.39514733246e-05, 9.4130827403e-06, 1.35986032016e-05, 1.70015969448e-05, 2.2221103692e-05, -1.18032344343e-05, 0.2820974620351407, 1.5619860109e-05, -3.2546002872e-05},
        {9.4130827403e-06, -0.1261465467232268, -9.1427612004e-06, 1.72124213744e-05, 5.40811941449e-05, -4.3775802836e-06, 2.15307894862e-05, 1.6668105686e-06, 1.50808948355e-05},
        {1.35986032016e-05, -9.1427612004e-06, 0.2523016591388778, 1.20991116252e-05, 1.6668105686e-06, 3.70137939468e-05, 5.97338544009e-05, 3.27039512183e-05, -1.25540141362e-05},
        {1.70015969448e-05, 1.72124213744e-05, 1.20991116252e-05, -0.1261969668574597, 1.48023335678e-05, 1.6668105686e-06, 9.314127344e-06, -2.9485608556e-05, -3.75097561189e-05},
        {2.2221103692e-05, 5.40811941449e-05, 1.6668105686e-06, 1.48023335678e-05, -0.1801761844875496, 8.136152078e-07, -4.70215217619e-05, 8.8603956619e-06, -6.99334390822e-05},
        {-1.18032344343e-05, -4.3775802835e-06, 3.70137939468e-05, 1.6668105686e-06, 8.136152078e-07, 0.0900941274016154, -3.20269356517e-05, -2.56083912221e-05, 5.6075613965e-06},
        {0.2820974620351408, 2.15307894862e-05, 5.97338544009e-05, 9.314127344e-06, -4.70215217619e-05, -3.20269356517e-05, 0.1801934854271032, 2.80010439081e-05, 5.06586481766e-05},
        {1.5619860109e-05, 1.6668105686e-06, 3.27039512183e-05, -2.9485608556e-05, 8.8603956619e-06, -2.56083912221e-05, 2.80010439081e-05, 0.0901270850079641, 3.1851330686e-06},
        {-3.2546002872e-05, 1.50808948355e-05, -1.25540141362e-05, -3.75097561189e-05, -6.99334390822e-05, 5.6075613965e-06, 5.06586481766e-05, 3.1851330686e-06, -0.1803076317537277},
    },
    {
        {3.35703859247e-05, -1.0640444006e-06, 8.3075302302e-06, -6.6470305836e-06, 2.6699820912e-06, -1.21752645582e-05, 1.5619860109e-05, 0.2820820247417227, 3.52093972331e-05},
        {-1.0640444006e-06, -6.881364651e-07, -9.4309349718e-06, 2.0681626554e-06, -1.21883724151e-05, 2.91157287591e-05, 1.6668105686e-06, 4.1578956509e-06, 2.51576465477e-05},
        {8.3075302302e-06, -9.4309349718e-06, 4.754122938e-05, 0.2185001581960884, 4.1578956509e-06, 5.509897904e-07, 3.27039512183e-05, -4.262825759e-05, -3.72723670634e-05},
        {-6.6470305836e-06, 2.0681626554e-06, 0.2185001581960884, 5.38581173947e-05, 2.2821640864e-05, 4.1578956509e-06, -2.9485608556e-05, -4.54290053678e-05, 2.06305964096e-05},
        {2.6699820912e-06, -1.21883724151e-05, 4.1578956509e-06, 2.2821640864e-05, -4.40116879405e-05, 0.156037781105493, 8.8603956619e-06, 4.5112946962e-06, -4.36228074399e-05},
        {-1.21752645582e-05, 2.91157287591e-05, 5.509897904e-07, 4.1578956509e-06, 0.156037781105493, -2.074106599e-07, -2.56083912221e-05, 1.36780136611e-05, 5.4444904973e-06},
        {1.5619860109e-05, 1.6668105686e-06, 3.27039512183e-05, -2.9485608556e-05, 8.8603956619e-06, -2.56083912221e-05, 2.80010439081e-05, 0.0901270850079641, 3.1851330686e-06},
        {0.2820820247417228, 4.1578956509e-06, -4.262825759e-05, -4.54290053678e-05, 4.5112946962e-06, 1.36780136611e-05, 0.0901270850079641, 9.80584958486e-05, 0.1560933300376668},
        {3.52093972331e-05, 2.51576465477e-05, -3.72723670634e-05, 2.06305964096e-05, -4.36228074399e-05, 5.4444904973e-06, 3.1851330686e-06, 0.1560933300376669, 8.60112076302e-05},
    },
    {
        {2.81461677531e-05, -2.45415833198e-05, -1.5858898944e-06, 4.6786402472e-06, 6.67676184046e-05, -2.51199296198e-05, -3.2546002872e-05, 3.52093972331e-05, 0.2821900696179871},
        {-2.45415833198e-05, -0.2185411483401206, -1.94578459965e-05, 5.17180603661e-05, 6.42874239417e-05, -1.02292406869e-05, 1.50808948355e-05, 2.51576465477e-05, 3.38820680771e-05},
        {-1.5858898944e-06, -1.94578459965e-05, -9.638440378e-07, 2.72731269299e-05, 2.51576465477e-05, -1.4269125437e-05, -1.25540141362e-05, -3.72723670634e-05, 1.54299185479e-05},
        {4.6786402472e-06, 5.17180603661e-05, 2.72731269299e-05, 0.2186265507314618, -6.5078871379e-06, 2.51576465477e-05, -3.75097561189e-05, 2.06305964096e-05, -3.65911027883e-05},
        {6.67676184046e-05, 6.42874239417e-05, 2.51576465477e-05, -6.5078871379e-06, -1.21795563788e-05, -4.23950569009e-05, -6.99334390822e-05, -4.36228074399e-05, 4.64225779228e-05},
        {-2.51199296198e-05, -1.02292406868e-05, -1.4269125437e-05, 2.51576465477e-05, -4.23950569009e-05, -0.1561155708913414, 5.6075613965e-06, 5.4444904973e-06, -7.9556331239e-06},
        {-3.2546002872e-05, 1.50808948355e-05, -1.25540141362e-05, -3.75097561189e-05, -6.99334390822e-05, 5.6075613965e-06, 5.06586481766e-05, 3.1851330686e-06, -0.1803076317537277},
        {3.52093972331e-05, 2.51576465477e-05, -3.72723670634e-05, 2.06305964096e-05, -4.36228074399e-05, 5.4444904973e-06, 3.1851330686e-06, 0.1560933300376669, 8.60112076302e-05},
        {0.2821900696179871, 3.38820680771e-05, 1.54299185479e-05, -3.65911027883e-05, 4.64225779228e-05, -7.9556331239e-06, -0.1803076317537277, 8.60112076302e-05, 0.0001244924615471},
    },
};

static const double kFactorialTable[] = {1.0, 1.0, 2.0, 6.0, 24.0, 120.0, 720.0, 5040.0,
    40320.0, 362880.0, 3628800.0, 39916800.0, 479001600.0, 6227020800.0, 87178291200.0, 1307674368000.0,
    20922789888000.0, 355687428096000.0, 6402373705728000.0, 1.21645100408832e+17, 2.43290200817664e+18, 5.109094217170944e+19, 1.1240007277776077e+21, 2.585201673888498e+22,
    6.204484017332394e+23, 1.5511210043330986e+25, 4.0329146112660565e+26, 1.0888869450418352e+28, 3.0488834461171387e+29, 8.841761993739702e+30, 2.6525285981219107e+32, 8.222838654177922e+33,
    2.631308369336935e+35, 8.683317618811886e+36};

double Factorial(unsigned __int64 x)
{
    RAD_ASSERT(x <= 33);
    return kFactorialTable[x];
}
}
#include "engine/libs/numerics/c3lvector.h"
namespace NRadEngine {
}
#include "essentials/cmemorycontext.h"
namespace NRadEngine {
void CartesianXYZToSphericalZUP(const C3Vector &v, float &r, float &theta, float &phi);

void CartesianXYZToSphericalZUP(const C3Vector &v, float &r, float &theta, float &phi)
{
    r = v.Mag();
    theta = CMath::ArcCos(v.z / r);
    phi = CMath::ArcTan2(v.y, v.x);
}

void CartesianXYZToSphericalZUP(const C3lVector &v, double &r, double &theta, double &phi)
{
    r = v.Mag();
    theta = CMath::ArcCos(v.z / r);
    phi = CMath::ArcTan2(v.y, v.x);
}

void SphericalToCartesianXYZYUP(float r, float theta, float phi, C3Vector &out)
{
    out.x = r * CMath::Cos(phi) * CMath::Sin(theta);
    out.y = r * CMath::Cos(theta);
    out.z = r * CMath::Sin(theta) * CMath::Sin(phi);
}

void GenerateRandomSphericalSHSamples(C3Vector *samples, unsigned __int64 sqrtnumsamples)
{
    CRandom rand(0);
    float inv = 1.0f / sqrtnumsamples;
    unsigned __int64 index = 0;
    for (unsigned __int64 i = 0; i < sqrtnumsamples; ++i) {
        for (unsigned __int64 j = 0; j < sqrtnumsamples; ++j) {
            float x = (i + rand.real_()) * inv;
            float y = (j + rand.real_()) * inv;
            float theta = 2.0f * CMath::ArcCos(CMath::Sqrt(1.0f - x));
            float phi = 6.28318548f * y;
            C3Vector dir(0.0f);
            SphericalToCartesianXYZYUP(1.0f, theta, phi, dir);
            samples[index] = dir;
            ++index;
        }
    }
}
void SphericalToCartesianXYZYUP(double r, double theta, double phi, C3lVector &out);

void SphericalToCartesianXYZYUP(double r, double theta, double phi, C3lVector &out)
{
    out.x = r * CMath::Cos(phi) * CMath::Sin(theta);
    out.y = r * CMath::Cos(theta);
    out.z = r * CMath::Sin(theta) * CMath::Sin(phi);
}

double SHNormalizationWeight(__int64 l, __int64 m)
{
    double weight = (2.0 * l + 1.0) * Factorial(l - m) / (12.566370614359172 * Factorial(l + m));
    return CMath::Sqrt(weight);
}

SH9 EvalSHDirection(const C3Vector &dir)
{
    SH9 result;
    result[0] = 0.282094985f;
    result[1] = 0.488602996f * dir.y;
    result[2] = 0.488602996f * dir.z;
    result[3] = 0.488602996f * dir.x;
    result[4] = 1.09254801f * dir.x * dir.y;
    result[5] = 1.09254801f * dir.y * dir.z;
    result[6] = 0.315391988f * (3.0f * dir.z * dir.z - 1.0f);
    result[7] = 1.09254801f * dir.x * dir.z;
    result[8] = 0.546274006f * (dir.x * dir.x - dir.y * dir.y);
    return result;
}

SHColor ProjectOntoSHColor(const C3Vector &dir, const C3Vector &color)
{
    SH9 basis = EvalSHDirection(dir);
    SHColor result = SHColor::Zero();
    for (unsigned __int64 i = 0; i < 9; ++i) {
        result.r[i] = basis[i] * color.x;
        result.g[i] = basis[i] * color.y;
        result.b[i] = basis[i] * color.z;
    }
    return result;
}

float SHDotProduct(const SH9 &a, const SH9 &b)
{
    float sum = 0.0f;
    for (unsigned __int64 i = 0; i < 9; ++i)
        sum += a[i] * b[i];
    return sum;
}

C3Vector SHColorDotProduct(const SHColor &a, const SHColor &b)
{
    C3Vector result(0.0f);
    result.x = SHDotProduct(a.r, b.r);
    result.y = SHDotProduct(a.g, b.g);
    result.z = SHDotProduct(a.b, b.b);
    return result;
}

void CalculatePreethamSH(float theta, float phi, float turbidity, __int64 numbands, unsigned int window, SH9 &rout, SH9 &gout, SH9 &bout, float scale)
{
    SHColor sky = SHColor::Zero();
    float *r = &sky.r[0];
    float *g = &sky.g[0];
    float *b = &sky.b[0];
    double thetaturbidity[14][8];
    double thetas[14];
    double turbidities[8];
    thetaturbidity[0][0] = 1.0;
    thetas[0] = 1.0;
    thetas[1] = thetaturbidity[1][0] = theta;
    for (__int64 i = 2; i < 14; ++i) {
        thetas[i] = thetas[i - 1] * theta;
        thetaturbidity[i][0] = thetas[i];
    }
    turbidities[0] = 1.0;
    turbidities[1] = thetaturbidity[0][1] = turbidity;
    for (__int64 j = 2; j < 8; ++j) {
        turbidities[j] = turbidities[j - 1] * turbidity;
        thetaturbidity[0][j] = turbidities[j];
    }
    for (__int64 i = 0; i < 14; ++i) {
        for (__int64 j = 0; j < 8; ++j)
            thetaturbidity[i][j] = thetas[i] * turbidities[j];
    }
    for (__int64 l = 0; l < numbands; ++l) {
        for (__int64 m = -l; m <= l; ++m) {
            __int64 band = l + m;
            double rsum, gsum, bsum;
            rsum = gsum = bsum = 0.0;
            for (__int64 i = 0; i < 14; ++i) {
                for (__int64 j = 0; j < 8; ++j) {
                    if (l == 0) {
                        rsum += thetaturbidity[i][j] * PreethamSHband0[band][i][j][0];
                        gsum += thetaturbidity[i][j] * PreethamSHband0[band][i][j][1];
                        bsum += thetaturbidity[i][j] * PreethamSHband0[band][i][j][2];
                    }
                    if (l == 1) {
                        rsum += thetaturbidity[i][j] * PreethamSHband1[band][i][j][0];
                        gsum += thetaturbidity[i][j] * PreethamSHband1[band][i][j][1];
                        bsum += thetaturbidity[i][j] * PreethamSHband1[band][i][j][2];
                    }
                    if (l == 2) {
                        rsum += thetaturbidity[i][j] * PreethamSHband2[band][i][j][0];
                        gsum += thetaturbidity[i][j] * PreethamSHband2[band][i][j][1];
                        bsum += thetaturbidity[i][j] * PreethamSHband2[band][i][j][2];
                    }
                    if (l == 3) {
                        rsum += thetaturbidity[i][j] * PreethamSHband3[band][i][j][0];
                        gsum += thetaturbidity[i][j] * PreethamSHband3[band][i][j][1];
                        bsum += thetaturbidity[i][j] * PreethamSHband3[band][i][j][2];
                    }
                    if (l == 4) {
                        rsum += thetaturbidity[i][j] * PreethamSHband4[band][i][j][0];
                        gsum += thetaturbidity[i][j] * PreethamSHband4[band][i][j][1];
                        bsum += thetaturbidity[i][j] * PreethamSHband4[band][i][j][2];
                    }
                    if (l == 5) {
                        rsum += thetaturbidity[i][j] * PreethamSHband5[band][i][j][0];
                        gsum += thetaturbidity[i][j] * PreethamSHband5[band][i][j][1];
                        bsum += thetaturbidity[i][j] * PreethamSHband5[band][i][j][2];
                    }
                    if (l == 6) {
                        rsum += thetaturbidity[i][j] * PreethamSHband6[band][i][j][0];
                        gsum += thetaturbidity[i][j] * PreethamSHband6[band][i][j][1];
                        bsum += thetaturbidity[i][j] * PreethamSHband6[band][i][j][2];
                    }
                }
            }
            __int64 index = l * (l + 1) + m;
            r[index] = (float)rsum;
            g[index] = (float)gsum;
            b[index] = (float)bsum;
        }
    }
    for (int l = 0; l < numbands; ++l) {
        for (int m = 1; m <= l; ++m) {
            __int64 pos = l * (l + 1) + m;
            __int64 neg = l * (l + 1) - m;
            double rpos = r[pos];
            double gpos = g[pos];
            double bpos = b[pos];
            double rneg = r[neg];
            double gneg = g[neg];
            double bneg = b[neg];
            double c = CMath::Cos(m * phi);
            double s = CMath::Sin(m * phi);
            r[pos] = (float)(rpos * c - rneg * s);
            g[pos] = (float)(gpos * c - gneg * s);
            b[pos] = (float)(bpos * c - bneg * s);
            r[neg] = (float)(rneg * c + rpos * s);
            g[neg] = (float)(gneg * c + gpos * s);
            b[neg] = (float)(bneg * c + bpos * s);
        }
    }
    if (window) {
        for (__int64 l = 1; l < numbands; ++l) {
            __int64 index = l * (l + 1);
            double weight = CMath::Sin(3.14159265358979323846 * l / numbands) / (3.14159265358979323846 * l / numbands);
            r[index] *= (float)weight;
            g[index] *= (float)weight;
            b[index] *= (float)weight;
        }
    }
    __int64 numcoeffs = numbands * numbands;
    for (__int64 i = 0; i < numcoeffs; ++i) {
        r[i] *= scale;
        g[i] *= scale;
        b[i] *= scale;
    }
    SHColor result = SHColor::Zero();
    const unsigned __int64 sqrtnumsamples = 25;
    const unsigned __int64 numsamples = sqrtnumsamples * sqrtnumsamples;
    C3Vector samples[numsamples];
    GenerateRandomSphericalSHSamples(samples, sqrtnumsamples);
    for (unsigned __int64 i = 0; i < numsamples; ++i) {
        C3Vector dir = samples[i];
        SHColor basis = ProjectOntoSHColor(C3Vector(-dir.x, -dir.z, dir.y), C3Vector(1.0f));
        C3Vector radiance = SHColorDotProduct(basis, sky);
        result += ProjectOntoSHColor(dir, radiance);
    }
    result *= 4.0f * 3.14159265f / numsamples;
    rout = result.r;
    gout = result.g;
    bout = result.b;
}

double ClebschGordan(unsigned __int64 i, unsigned __int64 j, unsigned __int64 k) { return kClebschGordanCoeffs[i][j][k]; }

void CombineShVectors(const SH9 &a, const SH9 &b, SH9 &out)
{
    float product[9][9];
    for (unsigned __int64 i = 0; i < 9; ++i) {
        for (unsigned __int64 j = 0; j < 9; ++j) {
            product[i][j] = (float)(a[0] * ClebschGordan(i, j, 0) + a[1] * ClebschGordan(i, j, 1) + a[2] * ClebschGordan(i, j, 2) + a[3] * ClebschGordan(i, j, 3) + a[4] * ClebschGordan(i, j, 4) +
                                    a[5] * ClebschGordan(i, j, 5) + a[6] * ClebschGordan(i, j, 6) + a[7] * ClebschGordan(i, j, 7) + a[8] * ClebschGordan(i, j, 8));
        }
    }
    for (unsigned __int64 i = 0; i < 9; ++i) {
        float sum = 0.0f;
        for (unsigned __int64 j = 0; j < 9; ++j)
            sum += product[i][j] * b[j];
        out[i] = sum;
    }
}
}
namespace NRadEngine {

void GenerateRandomSphericalSHSamples(SHSample *samples, unsigned __int64 sqrtnumsamples);
double SH(__int64 l, __int64 m, double theta, double phi);
void EvalSH25Direction(const C3Vector &dir, SH25 &out);
SHL9 ProjectOntoSHL9(const C3lVector &dir, double scale);
void GenerateRandomSphericalSHSamples(C3lVector *samples, unsigned __int64 sqrtnumsamples);
void ProjectOntoSH25(const C3Vector &dir, float scale, SH25 &out);
void ProjectOntoSH25Color(const C3Vector &dir, const C3Vector &color, SH25Color &out);
float SH25DotProduct(const SH25 &a, const SH25 &b);
float SH4DotProduct(const SH4 &a, const SH4 &b);

void AddSHColors(const SH25Color &a, const SH25Color &b, SH25Color &out)
{
    for (unsigned __int64 i = 0; i < 25; ++i) {
        out.r.c[i] = a.r.c[i] + b.r.c[i];
        out.g.c[i] = a.g.c[i] + b.g.c[i];
        out.b.c[i] = a.b.c[i] + b.b.c[i];
    }
}

void AddSHColors(const SHColor &a, const SHColor &b, SHColor &out)
{
    for (unsigned __int64 i = 0; i < 9; ++i) {
        out.r.c[i] = a.r.c[i] + b.r.c[i];
        out.g.c[i] = a.g.c[i] + b.g.c[i];
        out.b.c[i] = a.b.c[i] + b.b.c[i];
    }
}

void AddSHVectors(const SH25 &a, const SH25 &b, SH25 &out)
{
    for (unsigned __int64 i = 0; i < 25; ++i)
        out[i] = a[i] + b[i];
}

void AddSHVectors(const SH9 &a, const SH9 &b, SH9 &out)
{
    for (unsigned __int64 i = 0; i < 9; ++i)
        out[i] = a[i] + b[i];
}

double AssociatedLegendrePolyniomal(__int64 l, __int64 m, double x)
{
    double pmm = 1.0;
    if (m > 0) {
        double somx2 = CMath::Sqrt((1.0 - x) * (1.0 + x));
        double fact = 1.0;
        for (__int64 i = 1; i <= m; ++i) {
            pmm *= (-fact) * somx2;
            fact += 2.0;
        }
    }
    if (l == m)
        return pmm;
    double pmmp1 = x * (2.0 * m + 1.0) * pmm;
    if (l == m + 1)
        return pmmp1;
    double pll = 0.0;
    for (__int64 ll = m + 2; ll <= l; ++ll) {
        pll = ((2.0 * ll - 1.0) * x * pmmp1 - (ll + m - 1.0) * pmm) / (ll - m);
        pmm = pmmp1;
        pmmp1 = pll;
    }
    return pll;
}

void CalculateSimpleAreaDirLight(SH9 &r, SH9 &g, SH9 &b, const C3Vector &dir, const C3Vector &color, float scale)
{
    r = SH9::Zero();
    g = SH9::Zero();
    b = SH9::Zero();
    C3Vector lightdir = dir.Normalized();
    const unsigned __int64 sqrtnumsamples = 32;
    SHSample samples[sqrtnumsamples * sqrtnumsamples];
    GenerateRandomSphericalSHSamples(samples, sqrtnumsamples);
    for (unsigned __int64 s = 0; s < sqrtnumsamples * sqrtnumsamples; ++s) {
        C3Vector sampledir = samples[s].dir;
        float falloff = CMath::Pow(CMath::Saturate(C3Vector::Dot(sampledir, lightdir)), 9.0f);
        C3Vector light = falloff * scale * color;
        for (unsigned __int64 i = 0; i < 9; ++i) {
            r[i] += samples[s].coeff[i] * light.x;
            g[i] += samples[s].coeff[i] * light.y;
            b[i] += samples[s].coeff[i] * light.z;
        }
    }
    const float norm = 0.0122718466f;
    for (unsigned __int64 i = 0; i < 9; ++i) {
        r[i] *= norm;
        g[i] *= norm;
        b[i] *= norm;
    }
}

void GenerateRandomSphericalSHSamples(SHSample *samples, unsigned __int64 sqrtnumsamples)
{
    CRandom rand(0);
    float inv = 1.0f / sqrtnumsamples;
    unsigned __int64 index = 0;
    for (unsigned __int64 i = 0; i < sqrtnumsamples; ++i) {
        for (unsigned __int64 j = 0; j < sqrtnumsamples; ++j) {
            float x = (i + rand.real_()) * inv;
            float y = (j + rand.real_()) * inv;
            float theta = 2.0f * CMath::ArcCos(CMath::Sqrt(1.0f - x));
            float phi = 6.28318548f * y;
            samples[index].sphc = C3Vector(theta, phi, 1.0f);
            C3Vector dir(0.0f);
            SphericalToCartesianXYZYUP(1.0f, theta, phi, dir);
            samples[index].dir = dir;
            samples[index].coeff = EvalSHDirection(dir);
            ++index;
        }
    }
}

void CalculateSimpleAreaDirLight(SH9 &r, SH9 &g, SH9 &b, float theta, float phi, const C3Vector &color, float scale)
{
    C3Vector dir(0.0f);
    SphericalToCartesianXYZYUP(1.0f, theta, phi, dir);
    CalculateSimpleAreaDirLight(r, g, b, dir, color, scale);
}

void CalculateSunSH(float theta, float phi, float turbidity, __int64 numbands, float r[], float g[], float b[], float scale)
{
    float cos2theta = CMath::Cos(theta) * CMath::Cos(theta);
    float zenithx = (0.00165f * (theta * theta * theta) - 0.00374f * (theta * theta) + 0.00208f * theta + 0.0f) * (turbidity * turbidity) + (-0.02902f * (theta * theta * theta) + 0.06377f * (theta * theta) - 0.03202f * theta + 0.00394f) * turbidity + (0.11693f * (theta * theta * theta) - 0.21196f * (theta * theta) + 0.06052f * theta + 0.25885f);
    float zenithy = (0.00275f * (theta * theta * theta) - 0.0061f * (theta * theta) + 0.00316f * theta + 0.0f) * (turbidity * turbidity) + (-0.04214f * (theta * theta * theta) + 0.0897f * (theta * theta) - 0.04153f * theta + 0.00515f) * turbidity + (0.15346f * (theta * theta * theta) - 0.26756f * (theta * theta) + 0.06669f * theta + 0.26688f);
    float zenithlum = (4.0453f * turbidity - 4.971f) * CMath::Tan((0.444444448f - turbidity / 120.0f) * (3.14159274f - 2.0f * theta)) - 0.2155f * turbidity + 2.4192f;
    zenithlum *= 1000.0f;
    float px[5];
    float py[5];
    float plum[5];
    px[0] = -0.01925f * turbidity - 0.25922f;
    px[1] = -0.06651f * turbidity + 0.00081f;
    px[2] = -0.00041f * turbidity + 0.21247f;
    px[3] = -0.06409f * turbidity - 0.89887f;
    px[4] = -0.00325f * turbidity + 0.04517f;
    py[0] = -0.01669f * turbidity - 0.26078f;
    py[1] = -0.09495f * turbidity + 0.00921f;
    py[2] = -0.00792f * turbidity + 0.21023f;
    py[3] = -0.04405f * turbidity - 1.65369f;
    py[4] = -0.01092f * turbidity + 0.05291f;
    plum[0] = 0.17872f * turbidity - 1.46303f;
    plum[1] = -0.3554f * turbidity + 0.42749f;
    plum[2] = -0.02266f * turbidity + 5.32505f;
    plum[3] = 0.12064f * turbidity - 2.57705f;
    plum[4] = -0.06696f * turbidity + 0.37027f;
    float numx = (1.0f + px[0] * CMath::Exp(px[1] / CMath::Cos(theta))) * (1.0f + px[2]) + px[4];
    float numy = (1.0f + py[0] * CMath::Exp(py[1] / CMath::Cos(theta))) * (1.0f + py[2]) + py[4];
    float numlum = (1.0f + plum[0] * CMath::Exp(plum[1] / CMath::Cos(theta))) * (1.0f + plum[2]) + plum[4];
    float denx = (1.0f + px[0] * CMath::Exp(px[1])) * (1.0f + px[2] * CMath::Exp(px[3] * theta) + px[4] * cos2theta);
    float deny = (1.0f + py[0] * CMath::Exp(py[1])) * (1.0f + py[2] * CMath::Exp(py[3] * theta) + py[4] * cos2theta);
    float denlum = (1.0f + plum[0] * CMath::Exp(plum[1])) * (1.0f + plum[2] * CMath::Exp(plum[3] * theta) + plum[4] * cos2theta);
    float x = numx / denx * zenithx;
    float y = numy / deny * zenithy;
    float lum = numlum / denlum * zenithlum;
    float X = x / y * lum;
    float Y = lum;
    float Z = (1.0f - x - y) / y * lum;
    float red = 3.24047899f * X - 1.53715003f * Y - 0.498535007f * Z;
    float green = -0.969255984f * X + 1.87599194f * Y + 0.0415560007f * Z;
    float blue = 0.055647999f * X - 0.204043001f * Y + 1.05731106f * Z;
    red *= scale;
    green *= scale;
    blue *= scale;
    for (__int64 l = 0; l < numbands; ++l) {
        for (__int64 m = -l; m <= l; ++m) {
            float sh = (float)SH(l, m, theta, phi);
            __int64 index = l * (l + 1) + m;
            r[index] += red * sh;
            g[index] += green * sh;
            b[index] += blue * sh;
        }
    }
}

double SH(__int64 l, __int64 m, double theta, double phi)
{
    const double sqrt2 = CMath::Sqrt(2.0);
    if (m == 0)
        return SHNormalizationWeight(l, 0) * AssociatedLegendrePolyniomal(l, m, CMath::Cos(theta));
    else if (m > 0)
        return sqrt2 * SHNormalizationWeight(l, m) * CMath::Cos(m * phi) * AssociatedLegendrePolyniomal(l, m, CMath::Cos(theta));
    else
        return sqrt2 * SHNormalizationWeight(l, -m) * CMath::Sin(-m * phi) * AssociatedLegendrePolyniomal(l, -m, CMath::Cos(theta));
}

void CartesianXYZToSphericalYUP(const C3Vector &v, float &r, float &theta, float &phi)
{
    r = v.Mag();
    theta = CMath::ArcCos(v.y / r);
    phi = CMath::ArcTan2(v.z, v.x);
}

void CartesianXYZToSphericalYUP(const C3lVector &v, double &r, double &theta, double &phi)
{
    r = v.Mag();
    theta = CMath::ArcCos(v.y / r);
    phi = CMath::ArcTan2(v.z, v.x);
}

static const float cosinekernel0 = 3.14159298f;
static const float cosinekernel1 = 2.09439492f;
static const float cosinekernel2 = 0.785398006f;

float ComputeColorInDirection(SH9 &sh, C3Vector &dir)
{
    SH9 basis = EvalSHDirection(dir);
    for (unsigned __int64 i = 0; i < 9; ++i)
        basis[i] *= sh[i];
    float color = basis[0] + basis[1] + basis[2] + basis[3] + basis[4] + basis[5] + basis[6] + basis[7] + basis[8];
    basis[0] *= cosinekernel0;
    basis[1] *= cosinekernel1;
    basis[2] *= cosinekernel1;
    basis[3] *= cosinekernel1;
    basis[4] *= cosinekernel2;
    basis[5] *= cosinekernel2;
    basis[6] *= cosinekernel2;
    basis[7] *= cosinekernel2;
    basis[8] *= cosinekernel2;
    color = basis[0] + basis[1] + basis[2] + basis[3] + basis[4] + basis[5] + basis[6] + basis[7] + basis[8];
    return color;
}

SHL9 EvalSHDirection(const C3lVector &dir)
{
    SHL9 result;
    result[0] = 0.282095;
    result[1] = 0.488603 * dir.y;
    result[2] = 0.488603 * dir.z;
    result[3] = 0.488603 * dir.x;
    result[4] = 1.092548 * dir.x * dir.y;
    result[5] = 1.092548 * dir.y * dir.z;
    result[6] = 0.315392 * (3.0 * dir.z * dir.z - 1.0);
    result[7] = 1.092548 * dir.x * dir.z;
    result[8] = 0.546274 * (dir.x * dir.x - dir.y * dir.y);
    return result;
}

SH9 ProjectOntoSH9(const C3Vector &dir, float scale)
{
    SH9 result = EvalSHDirection(dir);
    for (unsigned __int64 i = 0; i < 9; ++i)
        result[i] *= scale;
    return result;
}

SH4 ProjectOntoSH4(const C3Vector &dir, float scale)
{
    SH4 result;
    float c0 = scale * 0.282094985f;
    float c1 = scale * 0.488602996f * dir.y;
    float c2 = scale * 0.488602996f * dir.z;
    float c3 = scale * 0.488602996f * dir.x;
    result[0] = c0;
    result[1] = c1;
    result[2] = c2;
    result[3] = c3;
    return result;
}

SHL4 ProjectOntoSHL4(const C3lVector &dir, double scale)
{
    SHL4 result;
    double c0 = scale * 0.282095;
    double c1 = scale * 0.488603 * dir.y;
    double c2 = scale * 0.488603 * dir.z;
    double c3 = scale * 0.488603 * dir.x;
    result[0] = c0;
    result[1] = c1;
    result[2] = c2;
    result[3] = c3;
    return result;
}

void ConvolveWithCosineKernel(SH9 &sh)
{
    const float a0 = 1.0f;
    const float a1 = 0.666984975f;
    const float a2 = 0.249999955f;
    sh.c[0] *= a0;
    sh.c[1] *= a1;
    sh.c[2] *= a1;
    sh.c[3] *= a1;
    sh.c[4] *= a2;
    sh.c[5] *= a2;
    sh.c[6] *= a2;
    sh.c[7] *= a2;
    sh.c[8] *= a2;
}

void ConvolveWithCosineKernel(SHColor &sh)
{
    ConvolveWithCosineKernel(sh.r);
    ConvolveWithCosineKernel(sh.g);
    ConvolveWithCosineKernel(sh.b);
}

SH25 EvalSH25Direction(const C3Vector &dir)
{
    SH25 result;
    EvalSH25Direction(dir, result);
    return result;
}

void EvalSH25Direction(const C3Vector &dir, SH25 &out)
{
    float x = dir.x;
    float y = dir.y;
    float z = dir.z;
    float x2 = x * x;
    float y2 = y * y;
    float z2 = z * z;
    float x4 = x2 * x2;
    float y4 = y2 * y2;
    float z4 = z2 * z2;
    out[0] = 0.282094985f;
    out[1] = 0.488602996f * y;
    out[2] = 0.488602996f * z;
    out[3] = 0.488602996f * x;
    out[4] = 1.09254801f * x * y;
    out[5] = 1.09254801f * y * z;
    out[6] = 0.315391988f * (3.0f * z2 - 1.0f);
    out[7] = 1.09254801f * x * z;
    out[8] = 0.546274006f * (x2 - y2);
    out[9] = 0.590043008f * y * (3.0f * x2 - y2);
    out[10] = 2.89061093f * y * x * z;
    out[11] = 0.457044989f * y * (-1.0f + 5.0f * z2);
    out[12] = 0.373176008f * z * (5.0f * z2 - 3.0f);
    out[13] = 0.457044989f * x * (-1.0f + 5.0f * z2);
    out[14] = 1.44530499f * (x2 - y2) * z;
    out[15] = 0.590043008f * x * (x2 - 3.0f * y2);
    out[16] = 2.50334191f * y * x * (x2 - y2);
    out[17] = 1.77013004f * y * (3.0f * x2 - y2) * z;
    out[18] = 0.946174026f * y * x * (-1.0f + 7.0f * z2);
    out[19] = 0.669045985f * y * z * (-3.0f + 7.0f * z2);
    out[20] = 0.105784997f * (35.0f * z4 - 30.0f * z2 + 3.0f);
    out[21] = 0.669045985f * x * z * (-3.0f + 7.0f * z2);
    out[22] = 0.473087013f * (x2 - y2) * (-1.0f + 7.0f * z2);
    out[23] = 1.77013004f * x * (x2 - 3.0f * y2) * z;
    out[24] = 0.625835001f * (x4 - 6.0f * y2 * x2 + y4);
}

void GenerateChebchGordanMatrix(double *matrix)
{
    const unsigned __int64 sqrtnumsamples = 200;
    C3lVector *samples = 0;
    samples = (C3lVector *)CMemoryContext::Current().Alloc(sqrtnumsamples * sqrtnumsamples * sizeof(C3lVector));
    GenerateRandomSphericalSHSamples(samples, sqrtnumsamples);
    const unsigned __int64 numi = 9;
    const unsigned __int64 numj = 9;
    const unsigned __int64 numk = 9;
    for (unsigned __int64 i = 0; i < numi; ++i) {
        for (unsigned __int64 j = 0; j < numj; ++j) {
            for (unsigned __int64 k = 0; k < numk; ++k) {
                const unsigned __int64 oi = i * 81;
                const unsigned __int64 oj = j * 9;
                const unsigned __int64 ok = k;
                const unsigned __int64 index = oi + oj + ok;
                matrix[index] = 0.0;
            }
        }
    }
    for (unsigned __int64 s = 0; s < sqrtnumsamples * sqrtnumsamples; ++s) {
        SHL9 basis = ProjectOntoSHL9(samples[s], 1.0);
        for (unsigned __int64 i = 0; i < numi; ++i) {
            for (unsigned __int64 j = 0; j < numj; ++j) {
                for (unsigned __int64 k = 0; k < numk; ++k) {
                    const unsigned __int64 oi = i * 81;
                    const unsigned __int64 oj = j * 9;
                    const unsigned __int64 ok = k;
                    const unsigned __int64 index = oi + oj + ok;
                    matrix[index] += basis[i] * basis[j] * basis[k];
                }
            }
        }
    }
    const double norm = 12.566370614359172 / (sqrtnumsamples * sqrtnumsamples);
    for (unsigned __int64 i = 0; i < numi; ++i) {
        for (unsigned __int64 j = 0; j < numj; ++j) {
            for (unsigned __int64 k = 0; k < numk; ++k) {
                const unsigned __int64 oi = i * 81;
                const unsigned __int64 oj = j * 9;
                const unsigned __int64 ok = k;
                const unsigned __int64 index = oi + oj + ok;
                matrix[index] *= norm;
            }
        }
    }
    CMemoryContext::Current().Free(samples);
}

void GenerateRandomSphericalSHSamples(C3lVector *samples, unsigned __int64 sqrtnumsamples)
{
    CRandom rand(0);
    double inv = 1.0f / sqrtnumsamples;
    unsigned __int64 index = 0;
    for (unsigned __int64 i = 0; i < sqrtnumsamples; ++i) {
        for (unsigned __int64 j = 0; j < sqrtnumsamples; ++j) {
            double x = (i + rand.real_()) * inv;
            double y = (j + rand.real_()) * inv;
            double theta = 2.0 * CMath::ArcCos(CMath::Sqrt(1.0 - x));
            double phi = 6.283185307179586 * y;
            C3lVector dir(0.0);
            SphericalToCartesianXYZYUP(1.0, theta, phi, dir);
            samples[index] = dir;
            ++index;
        }
    }
}

SHL9 ProjectOntoSHL9(const C3lVector &dir, double scale)
{
    SHL9 result = EvalSHDirection(dir);
    for (unsigned __int64 i = 0; i < 9; ++i)
        result[i] *= scale;
    return result;
}

void GenerateJitteredCosHemisphere(SHSample *samples, unsigned __int64 sqrtnumsamples)
{
    CRandom rand(0);
    unsigned __int64 index = 0;
    for (unsigned __int64 y = 0; y < sqrtnumsamples; y++) {
        for (unsigned __int64 x = 0; x < sqrtnumsamples; x++) {
            float jitteredx = (x + rand.real_()) / sqrtnumsamples;
            float jitteredy = (y + rand.real_()) / sqrtnumsamples;
            float u, v;
            SquareToConcetricDiskMapping(jitteredx, jitteredy, u, v);
            C3Vector dir(0.0f);
            float r = u * u + v * v;
            dir.x = u;
            dir.y = CMath::Sqrt(1.0f - r);
            dir.z = v;
            C3Vector sphc(0.0f);
            CartesianXYZToSphericalZUP(dir, sphc.z, sphc.x, sphc.y);
            samples[index].dir = dir;
            samples[index].sphc = sphc;
            samples[index].coeff = EvalSHDirection(dir);
            index++;
        }
    }
}

void GenerateJitteredCosHemisphere(SUnitSphericalPoint *samples, unsigned __int64 sqrtnumsamples)
{
    CRandom rand(0);
    unsigned __int64 index = 0;
    for (unsigned __int64 y = 0; y < sqrtnumsamples; y++) {
        for (unsigned __int64 x = 0; x < sqrtnumsamples; x++) {
            float jitteredx = (x + rand.real_()) / sqrtnumsamples;
            float jitteredy = (y + rand.real_()) / sqrtnumsamples;
            float u, v;
            SquareToConcetricDiskMapping(jitteredx, jitteredy, u, v);
            C3Vector dir(0.0f);
            float r = u * u + v * v;
            dir.x = u;
            dir.y = CMath::Sqrt(1.0f - r);
            dir.z = v;
            float theta, phi;
            CartesianXYZToSphericalZUP(dir, r, theta, phi);
            SUnitSphericalPoint point;
            point.theta = theta;
            point.phi = phi;
            samples[index] = point;
            index++;
        }
    }
}

void GenerateRandomSphericalSHSamples(SUnitSphericalPoint *samples, unsigned __int64 sqrtnumsamples)
{
    CRandom rand(0);
    float inv = 1.0f / sqrtnumsamples;
    unsigned __int64 index = 0;
    for (unsigned __int64 i = 0; i < sqrtnumsamples; ++i) {
        for (unsigned __int64 j = 0; j < sqrtnumsamples; ++j) {
            float x = (i + rand.real_()) * inv;
            float y = (j + rand.real_()) * inv;
            float theta = 2.0f * CMath::ArcCos(CMath::Sqrt(1.0f - x));
            float phi = 6.28318548f * y;
            SUnitSphericalPoint point;
            point.theta = theta;
            point.phi = phi;
            samples[index] = point;
            ++index;
        }
    }
}

void GetDirectionalColor(SHColor &sh, C3Vector &color, C3Vector &dir)
{
    C3Vector red(sh.r[1], sh.r[2], sh.r[3]);
    C3Vector green(sh.g[1], sh.g[2], sh.g[3]);
    C3Vector blue(sh.b[1], sh.b[2], sh.b[3]);
    float redmag = red.Mag();
    if (redmag > FLT_EPSILON)
        red /= redmag;
    float greenmag = red.Mag();
    if (green.Mag() > FLT_EPSILON)
        green /= greenmag;
    float bluemag = red.Mag();
    if (blue.Mag() > FLT_EPSILON)
        blue /= bluemag;
    dir = (red + green + blue) / 3.0f;
    float mag = dir.Mag();
    if (mag > FLT_EPSILON)
        dir /= mag;
    color.x = ComputeColorInDirection(sh.r, dir);
    color.y = ComputeColorInDirection(sh.g, dir);
    color.z = ComputeColorInDirection(sh.b, dir);
}

SH4 ProjectOntoH4(const C3Vector &dir, float scale)
{
    SH4 result;
    result.c[0] = (1.0f / CMath::Sqrt(6.28318024f)) * scale;
    result.c[1] = -CMath::Sqrt(0.477465212f) * dir.y * scale;
    result.c[2] = CMath::Sqrt(0.477465212f) * (2.0f * dir.z - 1.0f) * scale;
    result.c[3] = -CMath::Sqrt(0.477465212f) * dir.x * scale;
    return result;
}

SH25 ProjectOntoSH25(const C3Vector &dir, float scale)
{
    SH25 result;
    ProjectOntoSH25(dir, scale, result);
    return result;
}

void ProjectOntoSH25(const C3Vector &dir, float scale, SH25 &out)
{
    EvalSH25Direction(dir, out);
    for (unsigned __int64 i = 0; i < 25; ++i)
        out[i] *= scale;
}

SH25Color ProjectOntoSH25Color(const C3Vector &dir, const C3Vector &color)
{
    SH25Color result;
    ProjectOntoSH25Color(dir, color, result);
    return result;
}

void ProjectOntoSH25Color(const C3Vector &dir, const C3Vector &color, SH25Color &out)
{
    SH25 basis;
    EvalSH25Direction(dir, basis);
    for (unsigned __int64 i = 0; i < 25; ++i) {
        out.r[i] = basis[i] * color.x;
        out.g[i] = basis[i] * color.y;
        out.b[i] = basis[i] * color.z;
    }
}

SH4 ProjectOntoSH4(float theta, float phi, float scale)
{
    C3Vector dir(0.0f);
    SphericalToCartesianXYZYUP(1.0f, theta, phi, dir);
    return ProjectOntoSH4(dir, scale);
}

SH9 ProjectOntoSH9(float theta, float phi, float scale)
{
    C3Vector dir(0.0f);
    SphericalToCartesianXYZYUP(1.0f, theta, phi, dir);
    return ProjectOntoSH9(dir, scale);
}

SHL4 ProjectOntoSHL4(double theta, double phi, double scale)
{
    C3lVector dir(0.0);
    SphericalToCartesianXYZYUP(1.0, theta, phi, dir);
    return ProjectOntoSHL4(dir, scale);
}

SHL9 ProjectOntoSHL9(double theta, double phi, double scale)
{
    C3lVector dir(0.0);
    SphericalToCartesianXYZYUP(1.0, theta, phi, dir);
    return ProjectOntoSHL9(dir, scale);
}

C3Vector SH25ColorDotProduct(const SH25Color &a, const SH25Color &b)
{
    C3Vector result(0.0f);
    result.x = SH25DotProduct(a.r, b.r);
    result.y = SH25DotProduct(a.g, b.g);
    result.z = SH25DotProduct(a.b, b.b);
    return result;
}

float SH25DotProduct(const SH25 &a, const SH25 &b)
{
    float sum = 0.0f;
    for (unsigned __int64 i = 0; i < 25; ++i)
        sum += a[i] * b[i];
    return sum;
}

C3Vector SH25ColorDotProduct(const SH25Color &a, const SH25 &b)
{
    C3Vector result(0.0f);
    result.x = SH25DotProduct(a.r, b);
    result.y = SH25DotProduct(a.g, b);
    result.z = SH25DotProduct(a.b, b);
    return result;
}

C3Vector SH4ColorDotProduct(const SH4Color &a, const SH4Color &b)
{
    C3Vector result(0.0f);
    result.x = SH4DotProduct(a.r, b.r);
    result.y = SH4DotProduct(a.g, b.g);
    result.z = SH4DotProduct(a.b, b.b);
    return result;
}

float SH4DotProduct(const SH4 &a, const SH4 &b)
{
    float sum = 0.0f;
    for (unsigned __int64 i = 0; i < 4; ++i)
        sum += a[i] * b[i];
    return sum;
}

C3Vector SH4ColorDotProduct(const SH4Color &a, const SH4 &b)
{
    C3Vector result(0.0f);
    result.x = SH4DotProduct(a.r, b);
    result.y = SH4DotProduct(a.g, b);
    result.z = SH4DotProduct(a.b, b);
    return result;
}

C3Vector SHColorDotProduct(const SHColor &a, const SH9 &b)
{
    C3Vector result(0.0f);
    result.x = SHDotProduct(a.r, b);
    result.y = SHDotProduct(a.g, b);
    result.z = SHDotProduct(a.b, b);
    return result;
}

C3Vector SHColorOptimalLinearDir(const SHColor &sh)
{
    C3Vector red(sh.r[3], sh.g[2], sh.b[1]);
    C3Vector green(sh.r[3], sh.g[2], sh.b[1]);
    C3Vector blue(sh.r[3], sh.g[2], sh.b[1]);
    C3Vector dir = red + green + blue;
    float mag = dir.Mag();
    if (mag >= FLT_EPSILON)
        dir /= mag;
    return dir;
}

C3Vector SHOptimalLinearDir(const SH9 &sh)
{
    C3Vector dir(sh[3], sh[2], sh[1]);
    float mag = dir.Mag();
    if (mag >= FLT_EPSILON)
        dir /= mag;
    return dir;
}

void ScaleSH(const SH25 &a, float s, SH25 &out)
{
    for (unsigned __int64 i = 0; i < 25; ++i)
        out.c[i] = a.c[i] * s;
}

void ScaleSH(const SH9 &a, float s, SH9 &out)
{
    for (unsigned __int64 i = 0; i < 9; ++i)
        out.c[i] = a.c[i] * s;
}

void ScaleSHColor(const SH25Color &a, float s, SH25Color &out)
{
    for (unsigned __int64 i = 0; i < 25; ++i) {
        out.r.c[i] = a.r.c[i] * s;
        out.g.c[i] = a.g.c[i] * s;
        out.b.c[i] = a.b.c[i] * s;
    }
}

void ScaleSHColor(const SHColor &a, float s, SHColor &out)
{
    for (unsigned __int64 i = 0; i < 9; ++i) {
        out.r.c[i] = a.r.c[i] * s;
        out.g.c[i] = a.g.c[i] * s;
        out.b.c[i] = a.b.c[i] * s;
    }
}

void SphericalToCartesianXYZZUP(float r, float theta, float phi, C3Vector &out)
{
    out.x = r * CMath::Cos(phi) * CMath::Sin(theta);
    out.z = r * CMath::Cos(theta);
    out.y = r * CMath::Sin(theta) * CMath::Sin(phi);
}

void SphericalToCartesianXYZZUP(double r, double theta, double phi, C3lVector &out)
{
    out.x = r * CMath::Cos(phi) * CMath::Sin(theta);
    out.z = r * CMath::Cos(theta);
    out.y = r * CMath::Sin(theta) * CMath::Sin(phi);
}

void SubSHColors(const SH25Color &a, const SH25Color &b, SH25Color &out)
{
    for (unsigned __int64 i = 0; i < 25; ++i) {
        out.r.c[i] = a.r.c[i] - b.r.c[i];
        out.g.c[i] = a.g.c[i] - b.g.c[i];
        out.b.c[i] = a.b.c[i] - b.b.c[i];
    }
}

void SubSHColors(const SHColor &a, const SHColor &b, SHColor &out)
{
    for (unsigned __int64 i = 0; i < 9; ++i) {
        out.r.c[i] = a.r.c[i] - b.r.c[i];
        out.g.c[i] = a.g.c[i] - b.g.c[i];
        out.b.c[i] = a.b.c[i] - b.b.c[i];
    }
}

void SubSHVectors(const SH25 &a, const SH25 &b, SH25 &out)
{
    for (unsigned __int64 i = 0; i < 25; ++i)
        out[i] = a[i] - b[i];
}

void SubSHVectors(const SH9 &a, const SH9 &b, SH9 &out)
{
    for (unsigned __int64 i = 0; i < 9; ++i)
        out[i] = a[i] - b[i];
}

}
