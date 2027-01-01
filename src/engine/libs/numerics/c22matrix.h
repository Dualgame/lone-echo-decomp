#pragma once

namespace NRadEngine {

class C22Matrix {
public:
    float a0;
    float a1;
    float b0;
    float b1;
    C22Matrix() {}
    C22Matrix(float ma0, float ma1, float mb0, float mb1) : a0(ma0), a1(ma1), b0(mb0), b1(mb1) {}
};

}
