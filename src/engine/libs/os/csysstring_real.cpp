#include "os/csysstring.h"

namespace NRadEngine {

static const unsigned int kFloatQNaNInt = 0x3fc00000;
static const unsigned int kFloatInfInt = 0x7f800000;
static const float kFloatQNaN = *(const float *)&kFloatQNaNInt;
static const float kFloatInf = *(const float *)&kFloatInfInt;

class CBigInt {
public:
    unsigned int part[16];
    CBigInt(unsigned int v) {
        part[0] = v;
        for (unsigned __int64 i = 1; i < 16; ++i)
            part[i] = 0;
    }
    const CBigInt &operator+=(const CBigInt &o) {
        unsigned int carry = 0;
        for (unsigned __int64 i = 0; i < 16; ++i) {
            unsigned __int64 scratch = carry + part[i] + o.part[i];
            part[i] = (unsigned int)(scratch & 0xffffffff);
            carry = (unsigned int)(scratch >> 32);
        }
        return *this;
    }
    const CBigInt &operator-=(const CBigInt &o) {
        unsigned int carry = 0;
        for (unsigned __int64 i = 0; i < 16; ++i) {
            unsigned __int64 scratch = part[i];
            scratch -= o.part[i];
            if (carry) {
                scratch += carry;
                scratch -= 0x100000000ull;
            }
            part[i] = (unsigned int)(scratch & 0xffffffff);
            carry = (unsigned int)(scratch >> 32);
        }
        return *this;
    }
    const CBigInt &operator*=(unsigned int m) {
        unsigned int carry = 0;
        for (unsigned __int64 i = 0; i < 16; ++i) {
            unsigned __int64 scratch = part[i];
            scratch *= m;
            scratch += carry;
            part[i] = (unsigned int)(scratch & 0xffffffff);
            carry = (unsigned int)(scratch >> 32);
        }
        return *this;
    }
    unsigned int operator<=(const CBigInt &o) const {
        for (__int64 i = 15; i >= 0; --i) {
            if (part[i] < o.part[i])
                return 1;
            if (part[i] > o.part[i])
                return 0;
        }
        return 1;
    }
};

static unsigned int ExamineFloat(const char *str, int &whole, int &frac, int &exp) {
    const char *c = str;
    while (*c == ' ' || *c == '\t')
        ++c;
    if (*c == '+' || *c == '-')
        ++c;
    unsigned int negative = 0;
    unsigned int ishex = 0;
    if (c[0] == '0' && (c[1] == 'x' || c[1] == 'X')) {
        ishex = 1;
        c += 2;
    }
    if (!*c)
        return 0;
    unsigned int infrac = 0;
    while (*c) {
        if ((*c >= '0' && *c <= '9') || (ishex && ((*c >= 'a' && *c <= 'f') || (*c >= 'A' && *c <= 'F')))) {
            if (infrac)
                ++frac;
            else
                ++whole;
        } else if (*c == '.') {
            if (infrac)
                return 0;
            infrac = 1;
        } else if (*c == 'e' || *c == 'E' || *c == 'p' || *c == 'P') {
            ++c;
            if (*c == '-') {
                negative = 1;
                ++c;
            } else if (*c == '+') {
                ++c;
            }
            if (!*c)
                return 0;
            for (; *c; ++c) {
                if (*c < '0' || *c > '9')
                    return 0;
                exp *= 10;
                exp += *c - '0';
                if (exp > 38 && (!ishex || exp > 127))
                    return 0;
            }
            if (negative)
                exp = -exp;
            break;
        } else {
            return 0;
        }
        ++c;
    }
    if (whole == 0 && frac == 0)
        return 0;
    return 1;
}

static float HexToReal(const char *str, int exp, unsigned int negative) {
    int whole = 0;
    float frac = 0.0f;
    const char *c = str;
    while (*c) {
        if (*c == '.') {
            while (*c != 'p' && *c != 'P' && *c)
                ++c;
            while (*--c != '.') {
                if (*c >= '0' && *c <= '9')
                    frac += *c - '0';
                else if (*c >= 'A' && *c <= 'F')
                    frac += *c - 'A' + 10;
                else if (*c >= 'a' && *c <= 'f')
                    frac += *c - 'a' + 10;
                frac *= 0.0625f;
            }
            break;
        }
        whole <<= 4;
        if (*c >= '0' && *c <= '9')
            whole += *c - '0';
        else if (*c >= 'A' && *c <= 'F')
            whole += *c - 'A' + 10;
        else if (*c >= 'a' && *c <= 'f')
            whole += *c - 'a' + 10;
        ++c;
    }
    float val = (float)whole + frac;
    if (negative)
        val = -val;
    if (exp >= 0) {
        while (exp > 31) {
            val *= (float)(1u << 31);
            exp -= 31;
        }
        return val * (float)(1u << exp);
    }
    exp = -exp;
    for (; exp > 0; --exp)
        val *= 0.5f;
    return val;
}

float CSysString::ToReal(const char *str) {
    int whole = 0;
    int frac = 0;
    int exp = 0;
    unsigned int valid = ExamineFloat(str, whole, frac, exp);
    if (!valid)
        return kFloatQNaN;
    int wholeplaces = whole + exp;
    int fracplaces = frac - exp;
    int extrawhole = 0;
    if (fracplaces < 0) {
        extrawhole = -fracplaces;
        fracplaces = 0;
    }
    int extrafrac = 0;
    if (wholeplaces < 0) {
        extrafrac = -wholeplaces;
        wholeplaces = 0;
    }
    const char *c = str;
    while (*c == ' ' || *c == '\t')
        ++c;
    unsigned int negative = 0;
    if (*c == '-') {
        negative = 1;
        ++c;
    } else if (*c == '+') {
        ++c;
    }
    if (*c == '0' && (*(c + 1) == 'x' || *(c + 1) == 'X'))
        return HexToReal(c + 2, exp, negative);
    CBigInt wholepart(0);
    unsigned int wholetoparse = wholeplaces - extrawhole;
    for (unsigned __int64 i = 0; i < wholetoparse; ++i) {
        if (*c == '.')
            ++c;
        wholepart *= 10;
        wholepart += CBigInt(*c - '0');
        ++c;
    }
    for (__int64 i = 0; i < extrawhole; ++i)
        wholepart *= 10;
    CBigInt halfpow(1);
    for (__int64 i = 0; i < extrafrac; ++i)
        halfpow *= 5;
    unsigned int fracbits = 0;
    int fracoffset = 0;
    if (fracplaces > 0) {
        unsigned int firstbit = CBigInt(1) <= wholepart;
        int parsedfrac = 0;
        int fractoparse = fracplaces - extrafrac;
        CBigInt remainder(0);
        while (!firstbit || parsedfrac - fracoffset < 25) {
            remainder *= 10;
            if (parsedfrac < fractoparse) {
                if (*c == '.')
                    ++c;
                remainder += CBigInt(*c - '0');
                ++c;
            } else if (remainder <= CBigInt(0)) {
                break;
            }
            halfpow *= 5;
            if (halfpow <= remainder) {
                if (!firstbit) {
                    firstbit = 1;
                    fracoffset = parsedfrac;
                }
                unsigned int bit = 1 << (31 - (parsedfrac - fracoffset));
                fracbits |= bit;
                remainder -= halfpow;
            }
            ++parsedfrac;
        }
    }
    unsigned int mantissa = 0;
    unsigned int bitsused = 0;
    int exponent = 0;
    for (__int64 i = 15; i >= 0; --i) {
        if (wholepart.part[i]) {
            mantissa = wholepart.part[i];
            exponent = (int)((i + 1) * 32 - 1);
            bitsused = 32;
            while (!(mantissa & 0x80000000)) {
                mantissa <<= 1;
                --exponent;
                --bitsused;
            }
            if (i == 0)
                break;
            mantissa |= wholepart.part[i - 1] >> bitsused;
            bitsused = 32;
            break;
        }
    }
    if (bitsused == 0 && fracbits == 0)
        return 0.0f;
    if (bitsused == 0)
        exponent = -fracoffset - 1 - extrafrac;
    mantissa |= fracbits >> bitsused;
    mantissa += 0x80;
    if (!(mantissa & 0x80000000)) {
        ++exponent;
    } else {
        mantissa <<= 1;
    }
    mantissa >>= 9;
    unsigned int numasint = negative ? 0x80000000 : 0;
    exponent += 127;
    if (exponent > 255)
        return negative ? -kFloatInf : kFloatInf;
    if (exponent < 0)
        return negative ? -0.0f : 0.0f;
    numasint |= exponent << 23;
    numasint |= mantissa;
    return *(float *)&numasint;
}

}
