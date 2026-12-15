#pragma once
#include <juce_audio_processors/juce_audio_processors.h>
#include <cmath>

namespace nb
{
// sources
constexpr int sW = 0, sP = 1, sBr = 2, sBl = 3, sVi = 4, sIm = 5, sTn = 6;   // white pink brown blue violet impulses tone
// filters
constexpr int fNone = 0, fLP = 1, fHP = 2, fBP = 3;

// p1/p2: impulses -> density per sec / decay ; tone -> Hz / harmonics.  am/amD: amplitude-mod rate Hz / depth
struct NoiseDef { const char* name; int src; float p1 = 0, p2 = 0; int fm = fNone; float fc = 0, q = 1, am = 0, amD = 0; };

inline constexpr NoiseDef kNoises[] = {
    // colours (0-11)
    {"White",sW},{"Pink",sP},{"Brown",sBr},{"Blue",sBl},{"Violet",sVi},
    {"Grey",sW,0,0,fBP,3000,.35f},{"Green",sP,0,0,fBP,500,.8f},{"Red",sBr,0,0,fLP,400,.7f},
    {"Orange",sP,0,0,fBP,1200,1.2f},{"Yellow",sP,0,0,fHP,1000,.7f},{"Black",sBr,0,0,fLP,120,.7f},{"Velvet",sIm,4000,0},
    // rumbles (12-20)
    {"Deep Rumble",sBr,0,0,fLP,90,.7f},{"Sub Bass Rumble",sBr,0,0,fLP,50,1},{"Engine Idle",sBr,0,0,fLP,150,.8f,14,.5f},
    {"Truck Rumble",sBr,0,0,fLP,110,1.2f,9,.4f},{"Distant Thunder",sBr,0,0,fLP,120,.7f,.2f,.9f},
    {"Earthquake",sBr,0,0,fLP,60,1.2f,3,.6f},{"Ocean Swell",sP,0,0,fLP,800,.7f,.12f,.8f},
    {"Washing Machine",sBr,0,0,fLP,220,.8f,2,.4f},{"Subway Tunnel",sBr,0,0,fLP,200,.7f,.5f,.5f},
    // hums and drones (21-31)
    {"Mains Hum 50 Hz",sTn,50,3},{"Mains Hum 60 Hz",sTn,60,3},{"Fluorescent Buzz",sTn,120,8},
    {"Transformer Hum",sTn,100,4},{"Power Line Buzz",sTn,60,12},{"Refrigerator Hum",sTn,55,3,fNone,0,1,.05f,.15f},
    {"Neon Sign Buzz",sTn,120,10,fNone,0,1,6,.15f},{"Ground Loop",sTn,50,6},{"Tube Amp Hum",sTn,100,5},
    {"Generator Drone",sTn,30,6,fNone,0,1,6,.2f},{"Low Drone",sTn,40,1},
    // tape and radio hiss (32-41)
    {"Tape Hiss Light",sW,0,0,fHP,4000,.7f},{"Tape Hiss Heavy",sW,0,0,fHP,2500,.7f},{"Cassette Hiss",sW,0,0,fHP,3000,.7f,.3f,.1f},
    {"Reel-to-Reel Hiss",sP,0,0,fHP,3500,.7f},{"VHS Noise",sBl,0,0,fBP,5000,.5f,50,.3f},{"Console Hiss",sP,0,0,fHP,5000,.7f},
    {"Preamp Hiss",sW,0,0,fHP,6000,.7f},{"Radio Hiss",sW,0,0,fBP,3000,.6f},{"Walkie Talkie",sW,0,0,fBP,1800,1.2f,5,.3f},
    {"AM Radio",sW,0,0,fBP,1000,.5f},
    // static and TV (42-50)
    {"Radio Static",sW,0,0,fBP,2500,.3f,8,.4f},{"TV Snow",sW,0,0,fHP,800,.7f},{"CRT Hiss",sBl,0,0,fHP,3000,.7f},
    {"Shortwave",sW,0,0,fBP,1500,2,.7f,.6f},{"Interference",sW,0,0,fBP,900,3,11,.8f},{"Modem Hiss",sW,0,0,fBP,2100,6,4,.5f},
    {"Dial-Up Squeal",sTn,2100,2,fNone,0,1,.8f,.7f},{"Satellite Crackle",sIm,300,.6f,fHP,4000,.7f},{"Static Burst",sW,0,0,fNone,0,1,3,1},
    // vinyl and crackle (51-62)
    {"Vinyl Crackle Light",sIm,20,.6f},{"Vinyl Crackle",sIm,60,.65f},{"Vinyl Crackle Heavy",sIm,150,.7f},
    {"Vinyl Pops",sIm,1.5f,.998f,fLP,500,.7f},{"Scratchy Record",sIm,25,.95f,fHP,1500,.7f},{"Dust and Scratches",sIm,250,.3f},
    {"Old Shellac 78",sIm,200,.75f,fBP,2500,.5f},{"Needle Drop",sIm,.3f,.999f,fLP,200,.7f},{"Dirty Record",sIm,120,.8f,fLP,6000,.7f},
    {"Fire Crackle",sIm,25,.75f,fLP,4000,.7f},{"Popcorn",sIm,8,.9f,fBP,900,1},{"Static Cling",sIm,30,.4f,fHP,5000,.7f},
    // nature (63-75)
    {"Light Rain",sIm,400,.8f,fLP,6000,.7f},{"Heavy Rain",sIm,2500,.85f},{"Rain on Roof",sIm,800,.9f,fBP,2500,.6f},
    {"Rain on Window",sIm,120,.93f,fBP,3500,1},{"Drizzle",sIm,250,.7f,fHP,3000,.7f},{"Soft Wind",sP,0,0,fBP,400,.7f,.3f,.7f},
    {"Wind Howl",sW,0,0,fBP,700,6,.2f,.8f},{"Wind Gusts",sP,0,0,fLP,600,.7f,.1f,.95f},{"Ocean Waves",sP,0,0,fLP,1500,.7f,.1f,.85f},
    {"River",sW,0,0,fBP,1800,.4f},{"Waterfall",sP,0,0,fLP,5000,.7f},{"Stream",sW,0,0,fBP,3000,.5f,3,.2f},
    {"Rustling Leaves",sIm,40,.8f,fBP,4000,.8f},
    // machines (76-86)
    {"Spaceship Drone",sTn,55,4,fNone,0,1,.2f,.5f},{"Engine Room",sBr,0,0,fLP,180,.8f,20,.3f},{"Jet Engine",sW,0,0,fLP,2000,.7f,.1f,.1f},
    {"Airplane Cabin",sP,0,0,fLP,1200,.7f},{"Train Tracks",sIm,6,.97f,fLP,800,.8f},{"Vacuum Cleaner",sW,0,0,fBP,1400,.5f},
    {"Hairdryer",sW,0,0,fHP,600,.7f},{"Server Room",sP,0,0,fBP,900,.6f},{"Hard Drive Ticks",sIm,12,.9f,fBP,2500,1},
    {"Clock Ticks",sIm,2,.92f,fBP,3500,2},{"Geiger Counter",sIm,25,.5f,fHP,2000,.7f},
    // digital (87-93)
    {"Digital Grit",sIm,8000,0},{"Glitch Ticks",sIm,15,.1f,fHP,6000,.7f},{"Data Stream",sW,0,0,fBP,4000,3,20,.9f},
    {"Cyber Hum",sTn,150,6,fNone,0,1,9,.6f},{"Robot Chatter",sW,0,0,fBP,1000,5,12,.9f},{"Flutter Noise",sP,0,0,fNone,0,1,18,.9f},
    {"Pulse Noise",sW,0,0,fNone,0,1,8,1},
    // ambience (94-99)
    {"Room Tone",sP,0,0,fLP,3000,.7f},{"Cafe Murmur",sP,0,0,fBP,900,.4f,.6f,.4f},{"Crowd Murmur",sP,0,0,fBP,600,.3f,1.1f,.5f},
    {"Cave Air",sBr,0,0,fLP,250,.7f,.1f,.4f},{"Underwater",sBr,0,0,fLP,400,.7f,.3f,.5f},{"Heartbeat Thump",sBr,0,0,fLP,80,.7f,1.2f,1}
};
constexpr int kNumNoises = (int) (sizeof (kNoises) / sizeof (kNoises[0]));
static_assert (kNumNoises == 100, "noise table must hold 100 entries");

// Per-noise level trim, measured so the 100 noises come out at a similar loudness
// (steady noises matched by average level, clicks and crackles matched by peak).
inline constexpr float kTrim[] = {
    0.61f, 1.32f, 1.24f, 0.82f, 0.71f, 1.36f, 1.36f, 0.70f, 1.72f, 2.42f,
    0.86f, 1.18f, 0.93f, 0.98f, 0.97f, 0.86f, 1.02f, 1.01f, 0.99f, 0.86f,
    0.96f, 0.70f, 0.70f, 0.67f, 0.69f, 0.66f, 0.74f, 0.70f, 0.67f, 0.68f,
    0.73f, 0.77f, 0.69f, 0.66f, 0.70f, 3.43f, 3.03f, 3.79f, 0.71f, 1.27f,
    1.18f, 1.13f, 1.43f, 0.63f, 0.82f, 1.12f, 1.18f, 1.11f, 1.00f, 1.08f,
    0.96f, 1.18f, 1.18f, 1.18f, 1.21f, 1.14f, 1.18f, 1.44f, 1.22f, 1.35f,
    1.80f, 2.72f, 1.29f, 1.28f, 1.18f, 1.17f, 1.29f, 1.05f, 1.36f, 1.37f,
    0.99f, 1.08f, 1.25f, 1.33f, 1.33f, 1.46f, 0.86f, 0.85f, 1.10f, 0.93f,
    1.53f, 1.18f, 0.63f, 1.65f, 2.13f, 2.98f, 1.27f, 1.18f, 1.75f, 1.14f,
    0.88f, 1.35f, 1.37f, 0.96f, 1.15f, 1.88f, 1.74f, 0.88f, 0.86f, 1.09f,
};
static_assert (sizeof (kTrim) / sizeof (kTrim[0]) == 100, "trim table must hold 100 entries");

// One running noise voice: generator -> optional TPT filter -> optional amplitude modulation
struct NoiseLayer
{
    int idx = -1;
    float a1 = 0, a2 = 0, a3 = 0, k = 1, gain = 1;
    float ic1 = 0, ic2 = 0, b0 = 0, b1 = 0, b2 = 0, b3 = 0, b4 = 0, b5 = 0, b6 = 0;
    float brown = 0, prevW = 0, prevBl = 0, env = 0, ph = 0, lfo = 0;

    void setup (const NoiseDef& d, int i, float fs)
    {
        idx = i;
        gain = 1.f;
        if (d.fm == fNone) return;
        const float fc = juce::jmin (d.fc, 0.45f * fs);
        const float g = std::tan (juce::MathConstants<float>::pi * fc / fs);
        k = 1.f / d.q;
        a1 = 1.f / (1.f + g * (g + k));
        a2 = g * a1;
        a3 = g * a2;
        const float nyq = 0.5f * fs;
        if (d.src == sIm || d.src == sTn || d.fm == fHP) gain = 1.f;
        else if (d.fm == fLP) gain = 0.5f * juce::jmin (6.f, std::sqrt (nyq / fc));
        else gain = 0.4f * juce::jmin (8.f, std::sqrt (nyq * d.q / fc));
    }

    float next (const NoiseDef& d, float fs, juce::Random& r)
    {
        const float w = r.nextFloat() * 2.f - 1.f;
        float y = 0.f;
        switch (d.src)
        {
            case sW: y = w; break;
            case sP:
                b0 = 0.99886f * b0 + w * 0.0555179f;  b1 = 0.99332f * b1 + w * 0.0750759f;
                b2 = 0.96900f * b2 + w * 0.1538520f;  b3 = 0.86650f * b3 + w * 0.3104856f;
                b4 = 0.55000f * b4 + w * 0.5329522f;  b5 = -0.7616f * b5 - w * 0.0168980f;
                y = (b0 + b1 + b2 + b3 + b4 + b5 + b6 + w * 0.5362f) * 0.11f;
                b6 = w * 0.115926f;
                break;
            case sBr: brown = (brown + 0.02f * w) / 1.02f; y = brown * 3.5f; break;
            case sBl: y = (w - prevW) * 0.5f; prevW = w; break;
            case sVi: { const float bl = w - prevW; y = (bl - prevBl) * 0.35f; prevBl = bl; prevW = w; break; }
            case sIm:
                if (r.nextFloat() < d.p1 / fs)
                    env = (r.nextBool() ? 1.f : -1.f) * (0.3f + 0.7f * r.nextFloat());
                y = env;  env *= d.p2;
                break;
            case sTn:
                ph += d.p1 / fs;  if (ph >= 1.f) ph -= 1.f;
                for (int h = 1; h <= (int) d.p2; ++h)
                    y += std::sin (juce::MathConstants<float>::twoPi * (float) h * ph) / (float) h;
                y *= 0.6f;
                break;
            default: break;
        }

        if (d.fm != fNone)
        {
            const float v3 = y - ic2;
            const float v1 = a1 * ic1 + a2 * v3;
            const float v2 = ic2 + a2 * ic1 + a3 * v3;
            ic1 = 2.f * v1 - ic1;  ic2 = 2.f * v2 - ic2;
            y = (d.fm == fLP ? v2 : d.fm == fHP ? y - k * v1 - v2 : k * v1) * gain;
        }

        if (d.amD > 0.f)
        {
            lfo += d.am / fs;  if (lfo >= 1.f) lfo -= 1.f;
            y *= 1.f - d.amD * (0.5f + 0.5f * std::sin (juce::MathConstants<float>::twoPi * lfo));
        }
        return std::tanh (y) * (idx >= 0 ? kTrim[idx] : 1.f);
    }
};
} // namespace nb
