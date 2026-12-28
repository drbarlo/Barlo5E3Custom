#pragma once

#include <array>
#include <cmath>
#include <algorithm>

/**
 * Dr. Barlo 5E3 Custom v1.1 - Algorithmic 1957-59 Tweed Deluxe (5E3) + Big-Iron 5881/5E7 Mode + Split-Routed GE-7 & 666 Hz Shelf
 *
 * v1.1 Circuit Accuracy Upgrade:
 *   - Authentic 1957-59 5E3 Nodal Volume Mixer (Exact Thevenin Solver + True 10% Vintage Log Pot Taper):
 *       V1a and V1b plates feed the WIPERS of the 1M audio volume pots; the top lugs tie directly together.
 *       Result:
 *         * Vol 1.5-3.0 (unused low): Sparkling, dynamic Tweed clean.
 *         * Vol 4.5-6.5 (unused low): Early muscular bark & punch.
 *         * Vol 7.5-12  (unused low): Full 4x12-crushing Tweed Deluxe roar.
 *         * Unused channel turned HIGH (10-12): ~28-38 kOhm plate impedance shunts the shared node ->
 *           authentic voltage-divider drop into the famous, compressed "interactive 5E3 clean"!
 *         * JUMPED mode: both V1a & V1b drive the exact same nodal network in parallel.
 *   - Cathodyne (Split-Load) Phase Inverter (Zero Global NFB, 100% Local NFB).
 *   - Switchable Push-Pull Power Stage & Paper-Layer Output Transformer:
 *       * 6V6GT + 5E3 OT: Matched RCA Clear-Glass 6V6GT + ClassicTone 5E3 paper-wound OT.
 *       * 5881 + 5E7 OT:  USA Tung-Sol 5881 + ClassicTone/Heyboer 5E7 paper-wound big-iron OT.
 *   - 3-Way Rectifier (5Y3GT / GZ34 / SS) + Live B+ SAG Meter + Split-Routed GE-7 & 666 Hz Shelf.
 */

class Tweed5E3OnePoleF
{
public:
    void reset() noexcept { z = 0.0f; }

    inline float processLP (float x, float fc, float fs) noexcept
    {
        constexpr float kPi = 3.14159265358979323846f;
        const float clampedFc = std::min (std::max (fc, 10.0f), fs * 0.45f);
        const float g = std::tan (kPi * clampedFc / fs);
        const float v = (x - z) * (g / (1.0f + g));
        const float y = v + z;
        z = y + v;
        return y;
    }

    inline float processHP (float x, float fc, float fs) noexcept
    {
        return x - processLP (x, fc, fs);
    }

private:
    float z = 0.0f;
};

class Tweed5E3ShelfF
{
public:
    void reset() noexcept { z = 0.0f; }

    inline float processHighShelf (float x, float fc, float gainDb, float fs) noexcept
    {
        constexpr float kPi = 3.14159265358979323846f;
        const float G = std::pow (10.0f, gainDb * 0.05f);
        const float sqG = std::sqrt (G);
        const float fcEff = std::min (fc / sqG, fs * 0.45f);
        const float g = std::tan (kPi * fcEff / fs);
        const float v = (x - z) * (g / (1.0f + g));
        const float lp = v + z;
        z = lp + v;
        return lp + G * (x - lp);
    }

    inline float processLowShelf (float x, float fc, float gainDb, float fs) noexcept
    {
        constexpr float kPi = 3.14159265358979323846f;
        const float G = std::pow (10.0f, gainDb * 0.05f);
        const float sqG = std::sqrt (G);
        const float fcEff = std::min (fc * sqG, fs * 0.45f);
        const float g = std::tan (kPi * fcEff / fs);
        const float v = (x - z) * (g / (1.0f + g));
        const float lp = v + z;
        z = lp + v;
        return G * lp + (x - lp);
    }

private:
    float z = 0.0f;
};

namespace Tweed5E3Math
{
static inline float triodeSat (float u, float cPos, float cNeg) noexcept
{
    if (u >= 0.0f)
        return cPos * std::tanh (u / cPos);

    const float un = u / cNeg;
    return cNeg * (un / std::sqrt (1.0f + un * un));
}

// Matched RCA Clear-Glass 6V6GT: warm woody tweed sag with crisp top-end definition
static inline float rca6v6Sat (float u, float cPos, float cNeg) noexcept
{
    if (u >= 0.0f)
        return cPos * std::tanh (u / cPos);

    const float un = u / cNeg;
    return cNeg * (un / std::sqrt (1.0f + 0.80f * un * un));
}

// Vintage USA Tung-Sol 5881 beam tetrode: bigger headroom, round creamy mids, muscular 5E7 punch
static inline float ts5881Sat (float u, float cPos, float cNeg) noexcept
{
    if (u >= 0.0f)
        return cPos * std::tanh (u / (cPos * 1.14f));

    const float un = u / (cNeg * 1.10f);
    return (cNeg * 1.10f) * (un / std::sqrt (1.0f + 0.65f * un * un));
}
} // namespace Tweed5E3Math

class TweedTriodeStage
{
public:
    void prepare (double sampleRate) noexcept
    {
        fs = static_cast<float> (std::max (sampleRate, 8000.0));
        atkCoeff = 1.0f - std::exp (-1.0f / (0.008f * fs));
        relCoeff = 1.0f - std::exp (-1.0f / (0.070f * fs));
        reset();
    }

    void reset() noexcept
    {
        biasEnv = 0.0f;
        dcHp.reset();
        millerLp.reset();
    }

    inline float process (float x, float gain, float hpFc, float lpFc) noexcept
    {
        constexpr float kGridThresh = 0.62f;
        float xGrid = x;
        float gCur = 0.0f;
        if (x > kGridThresh)
        {
            const float over = x - kGridThresh;
            xGrid = kGridThresh + 0.50f * (over / (1.0f + over / 0.50f));
            gCur = over;
        }

        const float coeff = (gCur > biasEnv) ? atkCoeff : relCoeff;
        biasEnv += coeff * (gCur - biasEnv);
        const float biasShift = 0.25f * std::tanh (biasEnv * 1.15f);

        const float u = (xGrid - biasShift) * gain;
        float y = -Tweed5E3Math::triodeSat (u, 1.95f, 2.50f);
        y = dcHp.processHP (y, hpFc, fs);
        y = millerLp.processLP (y, lpFc, fs);
        return y;
    }

private:
    float fs = 88200.0f;
    float atkCoeff = 0.001f;
    float relCoeff = 0.0001f;
    float biasEnv = 0.0f;

    Tweed5E3OnePoleF dcHp;
    Tweed5E3OnePoleF millerLp;
};

class TweedCathodynePI
{
public:
    void prepare (double sampleRate) noexcept
    {
        fs = static_cast<float> (std::max (sampleRate, 8000.0));
        gridAtk = 1.0f - std::exp (-1.0f / (0.009f * fs));
        gridRel = 1.0f - std::exp (-1.0f / (0.085f * fs));
        reset();
    }

    void reset() noexcept
    {
        gridEnv = 0.0f;
        hpPlate.reset();
        hpCathode.reset();
        plateLp.reset();
    }

    // Authentic 5E3 Cathodyne (Split-Load) Phase Inverter:
    // 100% local negative feedback -> unity gain until grid conduction,
    // then asymmetric plate vs cathode clipping creates the unmistakable 5E3 tweed bark!
    inline void process (float input, float& outPlate, float& outCathode) noexcept
    {
        const float absIn = std::abs (input);
        const float coeff = (absIn > gridEnv) ? gridAtk : gridRel;
        gridEnv += coeff * (absIn - gridEnv);
        const float biasShift = 0.16f * std::tanh (gridEnv * 0.95f);

        // Plate output (inverted, higher output impedance -> softer top-end & earlier asymmetric compression)
        const float uP = -(input - biasShift) * 1.20f;
        float p = Tweed5E3Math::triodeSat (uP, 1.42f, 1.68f);
        p = plateLp.processLP (p, 11800.0f, fs);
        p = hpPlate.processHP (p, 38.0f, fs);

        // Cathode output (non-inverted, lower output impedance -> firmer, slightly wider swing)
        const float uC = (input - biasShift * 0.85f) * 1.14f;
        float c = Tweed5E3Math::triodeSat (uC, 1.62f, 1.54f);
        c = hpCathode.processHP (c, 38.0f, fs);

        outPlate   = p;
        outCathode = c;
    }

private:
    float fs = 88200.0f;
    float gridAtk = 0.001f;
    float gridRel = 0.0001f;
    float gridEnv = 0.0f;

    Tweed5E3OnePoleF hpPlate;
    Tweed5E3OnePoleF hpCathode;
    Tweed5E3OnePoleF plateLp;
};

class Tweed5E3PowerStage
{
public:
    void prepare (double sampleRate) noexcept
    {
        fs = static_cast<float> (std::max (sampleRate, 8000.0));
        biasAtk = 1.0f - std::exp (-1.0f / (0.015f * fs));
        biasRel = 1.0f - std::exp (-1.0f / (0.105f * fs));
        reset();
    }

    void reset() noexcept
    {
        sagEnv = 0.0f;
        cathodeBiasEnv = 0.0f;
        lastSagFraction = 0.0f;
        otBassLp.reset();
        otTopLp.reset();
        otMidShelf.reset();
        dcHp.reset();
        spkLp1.reset();
        spkLp2.reset();
        clearGlassShelf.reset();
    }

    // is5881BigIron: false = Matched RCA Clear-Glass 6V6GT + ClassicTone 5E3 Paper OT
    //                true  = USA Tung-Sol 5881 + ClassicTone/Heyboer 5E7 Paper OT
    // rectMode: 0 = 5Y3GT (soft vintage sag), 1 = GZ34 (tight punchy sag), 2 = SS (stiff rail)
    inline float process (float drivePlate, float driveCathode, bool is5881BigIron, int rectMode) noexcept
    {
        const float driveScale = is5881BigIron ? 3.55f : 4.35f;
        const float uP = drivePlate   * driveScale;
        const float uC = driveCathode * driveScale;

        // Shared cathode resistor bias shift (classic 5E3 breathing compression)
        const float currentSum = std::max (0.0f, uP) + std::max (0.0f, uC);
        const float bCoeff = (currentSum > cathodeBiasEnv) ? biasAtk : biasRel;
        cathodeBiasEnv += bCoeff * (currentSum - cathodeBiasEnv);
        const float kBias = (is5881BigIron ? 0.25f : 0.34f) * std::tanh (cathodeBiasEnv * 0.72f);

        // Rectifier dynamics: 5Y3GT (soft/spongy) vs GZ34 (punchy/fast) vs SS (stiff)
        float sagAtkMs = 16.0f;
        float sagRelMs = 115.0f;
        float sagDepth = 0.135f;
        if (rectMode == 1)      { sagAtkMs = 11.0f; sagRelMs = 72.0f; sagDepth = 0.068f; } // GZ34
        else if (rectMode == 2) { sagAtkMs = 8.0f;  sagRelMs = 50.0f; sagDepth = 0.012f; } // SS

        const float sAtk = 1.0f - std::exp (-1.0f / (sagAtkMs * 0.001f * fs));
        const float sRel = 1.0f - std::exp (-1.0f / (sagRelMs * 0.001f * fs));
        const float curDraw = std::max (0.0f, 0.5f * (std::abs (uP) + std::abs (uC)) - 0.35f);
        sagEnv += ((curDraw > sagEnv) ? sAtk : sRel) * (curDraw - sagEnv);

        const float bPlus = 1.0f / (1.0f + sagDepth * std::min (sagEnv, 3.0f));
        lastSagFraction = 1.0f - bPlus;

        float iP = 0.0f;
        float iC = 0.0f;
        if (is5881BigIron)
        {
            iP = Tweed5E3Math::ts5881Sat (uP - kBias, 1.06f * bPlus, 1.46f * bPlus);
            iC = Tweed5E3Math::ts5881Sat (uC - kBias, 1.04f * bPlus, 1.44f * bPlus);
        }
        else
        {
            iP = Tweed5E3Math::rca6v6Sat (uP - kBias, 0.86f * bPlus, 1.32f * bPlus);
            iC = Tweed5E3Math::rca6v6Sat (uC - kBias, 0.84f * bPlus, 1.30f * bPlus);
        }

        // Push-Pull differential primary
        float y = 0.5f * (iP - iC);
        y = dcHp.processHP (y, is5881BigIron ? 34.0f : 42.0f, fs);

        // Paper-Layer Output Transformer Character:
        //   5E3 ClassicTone Paper OT: smaller ~14W core saturates earlier below 165 Hz, silky ~8.9 kHz rolloff
        //   5E7 ClassicTone/Heyboer Paper OT: bigger ~28W core stays tight down to 118 Hz, open ~10.2 kHz top
        const float otBassFc   = is5881BigIron ? 118.0f : 165.0f;
        const float otCoreCeil = is5881BigIron ? 0.98f  : 0.74f;
        const float otTopFc    = is5881BigIron ? 10200.0f : 8900.0f;

        const float lowFlux = otBassLp.processLP (y, otBassFc, fs);
        const float highPart = y - lowFlux;
        const float satLow = otCoreCeil * std::tanh (lowFlux / otCoreCeil);
        float yOt = satLow + highPart;

        if (is5881BigIron)
            yOt = otMidShelf.processLowShelf (yOt, 340.0f, 1.4f, fs);
        else
            yOt = clearGlassShelf.processHighShelf (yOt, 2400.0f, 1.1f, fs);

        yOt = otTopLp.processLP (yOt, otTopFc, fs);

        // Subtle electrical speaker voice-coil resonance (~105 Hz, NOT a cab IR)
        const float resLp = spkLp1.processLP (yOt, 132.0f, fs);
        const float resBp = resLp - spkLp2.processLP (resLp, 78.0f, fs);
        return yOt + 0.14f * resBp;
    }

    inline float getLastSagFraction() const noexcept { return lastSagFraction; }

private:
    float fs = 88200.0f;
    float biasAtk = 0.001f;
    float biasRel = 0.0001f;
    float sagEnv = 0.0f;
    float cathodeBiasEnv = 0.0f;
    float lastSagFraction = 0.0f;

    Tweed5E3OnePoleF otBassLp;
    Tweed5E3OnePoleF otTopLp;
    Tweed5E3ShelfF   otMidShelf;
    Tweed5E3ShelfF   clearGlassShelf;
    Tweed5E3OnePoleF dcHp;
    Tweed5E3OnePoleF spkLp1;
    Tweed5E3OnePoleF spkLp2;
};

class Tweed5E3AmpChannel
{
public:
    void prepare (double sampleRate) noexcept
    {
        fs = static_cast<float> (std::max (sampleRate, 8000.0));
        v1Bright.prepare (sampleRate);
        v1Inst.prepare (sampleRate);
        v2a.prepare (sampleRate);
        pi.prepare (sampleRate);
        power.prepare (sampleRate);
        reset();
    }

    void reset() noexcept
    {
        inHp.reset();
        inLp.reset();
        brightCapHp.reset();
        toneLp.reset();
        noLoadBite.reset();
        v1Bright.reset();
        v1Inst.reset();
        v2a.reset();
        pi.reset();
        power.reset();
    }

    // channelMode: 0 = BRIGHT, 1 = INST, 2 = JUMPED (both channels driven in parallel!)
    // isV1_12AX7:  false = 12AY7 (authentic vintage 5E3), true = 12AX7 (hotter, earlier roar)
    // is5881BigIron: false = RCA Clear-Glass 6V6GT + 5E3 OT, true = USA Tung-Sol 5881 + 5E7 OT
    // rectMode: 0 = 5Y3GT, 1 = GZ34, 2 = SS
    inline float processSample (float input,
                                float brightVol01,
                                float instVol01,
                                float tone01,
                                bool isHiInput,
                                int channelMode,
                                bool isV1_12AX7,
                                bool is5881BigIron,
                                int rectMode) noexcept
    {
        const float inPad = isHiInput ? 1.0f : 0.50f;
        float x = input * 2.00f * inPad;
        x = inHp.processHP (x, 28.0f, fs);
        x = inLp.processLP (x, isHiInput ? 18000.0f : 13500.0f, fs);

        // 1. V1a (Bright) and V1b (Instrument) dual-triode preamp
        const float v1Gain = isV1_12AX7 ? 4.85f : 3.25f;

        const float inBright = (channelMode == 0 || channelMode == 2) ? x : 0.0f;
        const float inInst   = (channelMode == 1 || channelMode == 2) ? x : 0.0f;

        const float vB = v1Bright.process (inBright, v1Gain, 42.0f, 15800.0f);
        const float vI = v1Inst.process   (inInst,   v1Gain, 32.0f, 12500.0f);

        // 2. EXACT 1957-59 5E3 Interactive Dual-Volume Nodal Mixer (Thevenin Equivalent)!
        //    V1 plates feed the WIPERS of the 1M 10%-audio-taper pots; the TOP lugs tie directly together.
        //    - Unused channel LOW (1-3): Rth ~ 1000 kOhm -> ZERO shunting -> FULL ROARING GAIN!
        //    - Unused channel HIGH (10-12): Rth drops to ~28-38 kOhm -> shunts shared node ->
        //      dramatic gain drop into the famous compressed "interactive 5E3 clean"!
        constexpr float kRp = 1000.0f; // 1 MOhm pot (in kOhms)
        constexpr float kRl = 680.0f;  // Effective downstream load (Tone + V2a grid, in kOhms)
        const float kRs = isV1_12AX7 ? 38.0f : 28.0f; // V1 plate AC source impedance (kOhms)

        // Authentic vintage 10%-log audio taper (Vol 1 -> 0, Vol 3 -> ~0.009, Vol 6.5 -> ~0.14, Vol 12 -> 1.0)
        const float alphaB = std::pow (std::clamp (brightVol01, 0.0f, 1.0f), 2.85f);
        const float alphaI = std::pow (std::clamp (instVol01,   0.0f, 1.0f), 2.85f);

        const float r1B = (1.0f - alphaB) * kRp;
        const float r2B = alphaB * kRp;
        const float r1I = (1.0f - alphaI) * kRp;
        const float r2I = alphaI * kRp;

        // Thevenin voltage & resistance of each channel seen from the shared top-lug node
        const float vThB = vB * (r2B / (kRs + r2B));
        const float rThB = r1B + (kRs * r2B) / (kRs + r2B);

        const float vThI = vI * (r2I / (kRs + r2I));
        const float rThI = r1I + (kRs * r2I) / (kRs + r2I);

        const float gB = 1.0f / std::max (rThB, 1.0f);
        const float gI = 1.0f / std::max (rThI, 1.0f);
        const float gL = 1.0f / kRl;

        float yMix = (vThB * gB + vThI * gI) / (gB + gI + gL);

        // Authentic 500pF bright cap across Bright pot's top-to-wiper (r1B)
        const float nodeLoadFactor = (1.0f / (gB + gI + gL)) / 320.0f;
        const float brightCapAmt = (1.0f - alphaB) * std::sqrt (alphaB) * 0.22f * std::min (nodeLoadFactor, 1.1f);
        yMix += brightCapAmt * brightCapHp.processHP (vB, 2400.0f, fs);

        // 3. Classic 5E3 Passive Tone (1.0..11.5) with smooth No-Load Direct Bypass (11.5..12.0)
        const float toneVal = 1.0f + tone01 * 11.0f;
        const float noLoadMix = std::clamp ((toneVal - 11.5f) * 2.0f, 0.0f, 1.0f);
        const float toneFc = 650.0f * std::pow (22.0f, std::min (tone01, 0.96f));
        const float yToneNorm = toneLp.processLP (yMix, toneFc, fs) * 1.02f;
        const float yNoLoad   = noLoadBite.processHighShelf (yMix, 1450.0f, 2.0f, fs) * 1.24f;
        const float yTone     = yToneNorm * (1.0f - noLoadMix) + yNoLoad * noLoadMix;

        // 4. V2a Recovery Triode (12AX7, direct-coupled to Cathodyne PI)
        const float yV2a = v2a.process (yTone, 3.85f, 34.0f, 14200.0f);

        // 5. V2b Cathodyne (Split-Load) Phase Inverter
        float pOut = 0.0f;
        float cOut = 0.0f;
        pi.process (yV2a, pOut, cOut);

        // 6. Push-Pull 6V6GT + 5E3 OT  OR  USA Tung-Sol 5881 + 5E7 OT
        const float yPwr = power.process (pOut, cOut, is5881BigIron, rectMode);
        return yPwr * 0.44f;
    }

    inline float getLastSagFraction() const noexcept { return power.getLastSagFraction(); }

private:
    float fs = 88200.0f;
    Tweed5E3OnePoleF inHp;
    Tweed5E3OnePoleF inLp;
    Tweed5E3OnePoleF brightCapHp;
    Tweed5E3OnePoleF toneLp;
    Tweed5E3ShelfF   noLoadBite;

    TweedTriodeStage   v1Bright;
    TweedTriodeStage   v1Inst;
    TweedTriodeStage   v2a;
    TweedCathodynePI   pi;
    Tweed5E3PowerStage power;
};

class Tweed5E3GyratorGE7Block
{
public:
    static constexpr int kNumBands = 7;
    static constexpr std::array<float, kNumBands> kBandFreqs = {
        100.0f, 200.0f, 400.0f, 800.0f, 1600.0f, 3200.0f, 6400.0f
    };

    void prepare (double sampleRate) noexcept
    {
        fs = std::max (sampleRate, 8000.0);
        constexpr float kPi = 3.14159265358979323846f;
        constexpr float kBaseQ = 2.20f;

        for (int i = 0; i < kNumBands; ++i)
        {
            const float fc = std::min (kBandFreqs[static_cast<size_t> (i)],
                                       static_cast<float> (fs * 0.45));
            const float g = std::tan (kPi * fc / static_cast<float> (fs));
            const float k = 1.0f / kBaseQ;
            const float a1Val = 1.0f / (1.0f + g * (g + k));
            const float a2Val = g * a1Val;
            const float a3Val = g * a2Val;

            kDamp[static_cast<size_t> (i)] = k;
            a1[static_cast<size_t> (i)] = a1Val;
            a2[static_cast<size_t> (i)] = a2Val;
            a3[static_cast<size_t> (i)] = a3Val;
            gInst[static_cast<size_t> (i)] = k * a2Val;
        }
        reset();
    }

    void reset() noexcept
    {
        ic1Pos.fill (0.0f);
        ic2Pos.fill (0.0f);
        ic1Neg.fill (0.0f);
        ic2Neg.fill (0.0f);
    }

    inline float processSample (float x,
                                const std::array<float, kNumBands>& wPos,
                                const std::array<float, kNumBands>& wNeg,
                                float levelGain) noexcept
    {
        float num = x;
        float denom = 1.0f;

        for (int i = 0; i < kNumBands; ++i)
        {
            const auto idx = static_cast<size_t> (i);
            const float wp = wPos[idx];
            const float wn = wNeg[idx];

            if (wp > 1.0e-6f)
            {
                const float sPos = kDamp[idx] * (a1[idx] * ic1Pos[idx] - a2[idx] * ic2Pos[idx]);
                num += wp * (gInst[idx] * x + sPos);
            }

            if (wn > 1.0e-6f)
            {
                const float sNeg = kDamp[idx] * (a1[idx] * ic1Neg[idx] - a2[idx] * ic2Neg[idx]);
                num -= wn * sNeg;
                denom += wn * gInst[idx];
            }
        }

        const float y = num / denom;

        for (int i = 0; i < kNumBands; ++i)
        {
            const auto idx = static_cast<size_t> (i);

            const float v3p = x - ic2Pos[idx];
            const float v1p = a1[idx] * ic1Pos[idx] + a2[idx] * v3p;
            const float v2p = ic2Pos[idx] + a2[idx] * ic1Pos[idx] + a3[idx] * v3p;
            ic1Pos[idx] = 2.0f * v1p - ic1Pos[idx];
            ic2Pos[idx] = 2.0f * v2p - ic2Pos[idx];

            const float v3n = y - ic2Neg[idx];
            const float v1n = a1[idx] * ic1Neg[idx] + a2[idx] * v3n;
            const float v2n = ic2Neg[idx] + a2[idx] * ic1Neg[idx] + a3[idx] * v3n;
            ic1Neg[idx] = 2.0f * v1n - ic1Neg[idx];
            ic2Neg[idx] = 2.0f * v2n - ic2Neg[idx];
        }

        float out = y * levelGain;
        constexpr float kCeiling = 3.8f;
        return kCeiling * std::tanh (out / kCeiling);
    }

private:
    double fs = 88200.0;
    std::array<float, kNumBands> kDamp {};
    std::array<float, kNumBands> a1 {};
    std::array<float, kNumBands> a2 {};
    std::array<float, kNumBands> a3 {};
    std::array<float, kNumBands> gInst {};
    std::array<float, kNumBands> ic1Pos {};
    std::array<float, kNumBands> ic2Pos {};
    std::array<float, kNumBands> ic1Neg {};
    std::array<float, kNumBands> ic2Neg {};
};

class Tweed5E3SplitShelf666Block
{
public:
    static constexpr double kPivotHz = 666.0;

    void prepare (double sampleRate) noexcept
    {
        constexpr double kPi = 3.14159265358979323846;
        const double clampedFs = std::max (sampleRate, 8000.0);
        const double clampedFc = std::min (kPivotHz, clampedFs * 0.45);
        g0 = std::tan (kPi * clampedFc / clampedFs);
        reset();
    }

    void reset() noexcept
    {
        loIc1 = 0.0; loIc2 = 0.0;
        hiIc1 = 0.0; hiIc2 = 0.0;
    }

    inline float processSample (float xIn, float lowDb, float highDb) noexcept
    {
        constexpr double k = 1.4142135623730950488;

        double y = static_cast<double> (xIn);
        {
            const double A = std::pow (10.0, static_cast<double> (lowDb) * 0.025);
            const double g = g0 / std::sqrt (A);
            const double a1 = 1.0 / (1.0 + g * (g + k));
            const double a2 = g * a1;
            const double a3 = g * a2;
            const double v3 = y - loIc2;
            const double v1 = a1 * loIc1 + a2 * v3;
            const double v2 = loIc2 + a2 * loIc1 + a3 * v3;
            loIc1 = 2.0 * v1 - loIc1;
            loIc2 = 2.0 * v2 - loIc2;
            y = y + k * (A - 1.0) * v1 + (A * A - 1.0) * v2;
        }
        {
            const double A = std::pow (10.0, static_cast<double> (highDb) * 0.025);
            const double g = g0 * std::sqrt (A);
            const double a1 = 1.0 / (1.0 + g * (g + k));
            const double a2 = g * a1;
            const double a3 = g * a2;
            const double v3 = y - hiIc2;
            const double v1 = a1 * hiIc1 + a2 * v3;
            const double v2 = hiIc2 + a2 * hiIc1 + a3 * v3;
            hiIc1 = 2.0 * v1 - hiIc1;
            hiIc2 = 2.0 * v2 - hiIc2;
            y = (A * A) * y + k * (1.0 - A) * A * v1 + (1.0 - A * A) * v2;
        }

        return static_cast<float> (y);
    }

private:
    double g0 = 0.02;
    double loIc1 = 0.0, loIc2 = 0.0;
    double hiIc1 = 0.0, hiIc2 = 0.0;
};

struct Tweed5E3ChannelEngine
{
    Tweed5E3AmpChannel amp;
    Tweed5E3GyratorGE7Block ge7;
    Tweed5E3SplitShelf666Block shelf666;

    void prepare (double sampleRate) noexcept
    {
        amp.prepare (sampleRate);
        ge7.prepare (sampleRate);
        shelf666.prepare (sampleRate);
    }

    void reset() noexcept
    {
        amp.reset();
        ge7.reset();
        shelf666.reset();
    }
};
