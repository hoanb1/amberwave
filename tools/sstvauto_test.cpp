// Host test of the Auto SSTV header detector (ats-mini/SstvAutoDetect.h) on generated 6 kHz
// audio. A VIS header must trigger it; voice-like audio, noise, a lone 1900 Hz tone and CW must not.
// Build and run:
//   g++ -O2 -std=c++17 -Iats-mini tools/sstvauto_test.cpp -o /tmp/sstvauto_test && /tmp/sstvauto_test
// SNR is signal power over noise power in a 2.5 kHz bandwidth.

#include <cmath>
#include <cstdio>
#include <random>
#include <vector>
#include "SstvAutoDetect.h"

static const int FS = 6000;
static const double PI2 = 6.283185307179586;
static std::mt19937 rng(7);

struct Audio {
  std::vector<float> v;
  double phase = 0;
  void tone(double hz, double ms, double amp = 1000) {
    int n = (int)lround(ms * FS / 1000);
    for (int i = 0; i < n; i++) { phase += PI2 * hz / FS; v.push_back((float)(amp * sin(phase))); }
  }
  void silence(double ms) { v.insert(v.end(), (size_t)lround(ms * FS / 1000), 0.0f); }
};

// Leader, break, leader, start bit, 7 data bits + parity (LSB first), stop bit
static void vis(Audio &a, int code, double off) {
  a.tone(1900 + off, 300); a.tone(1200 + off, 10); a.tone(1900 + off, 300); a.tone(1200 + off, 30);
  int ones = 0;
  for (int b = 0; b < 7; b++) { int bit = (code >> b) & 1; ones += bit; a.tone((bit ? 1100 : 1300) + off, 30); }
  a.tone(((ones & 1) ? 1100 : 1300) + off, 30);
  a.tone(1200 + off, 30);
}

// Picture-like audio after the header: syncs and random video tones
static void picture(Audio &a, double sec) {
  std::uniform_real_distribution<double> f(1500, 2300);
  for (double t = 0; t < sec; t += 0.45) {
    a.tone(1200, 5);
    for (int i = 0; i < 100; i++) a.tone(f(rng), 4.45);
  }
}

// Voice-like: glottal pulse train (f0 drifting 90-260 Hz) through three moving formants, syllables
static void voice(Audio &a, double sec) {
  std::uniform_real_distribution<double> u(0, 1);
  double f0 = 140, t = 0, ph = 0;
  double fm[3] = {600, 1500, 2500}, y[3][2] = {{0}};
  int n = (int)(sec * FS);
  for (int i = 0; i < n; i++, t += 1.0 / FS) {
    if (i % 600 == 0) {
      f0 = 90 + 170 * u(rng);
      fm[0] = 300 + 600 * u(rng); fm[1] = 900 + 1400 * u(rng); fm[2] = 2200 + 800 * u(rng);
    }
    ph += f0 / FS;
    double x = 0;
    if (ph >= 1) { ph -= 1; x = 1; }
    double env = 0.5 + 0.5 * sin(PI2 * 4 * t);         // four syllables a second
    double out = 0;
    for (int k = 0; k < 3; k++) {                      // two-pole resonators
      double r = 0.97, w = PI2 * fm[k] / FS;
      double yn = x + 2 * r * cos(w) * y[k][0] - r * r * y[k][1];
      y[k][1] = y[k][0]; y[k][0] = yn; out += yn;
    }
    a.v.push_back((float)(out * env * 200));
  }
}

static void addNoise(Audio &a, double snrDb, double sigPow = 1000.0 * 1000.0 / 2) {
  // White noise over 3 kHz, scaled to the given SNR in 2.5 kHz
  double nPow = sigPow / pow(10, snrDb / 10) * (3000.0 / 2500.0);
  std::normal_distribution<double> g(0, sqrt(nPow));
  for (float &s : a.v) s += (float)g(rng) + 2048.0f;   // and the ADC's DC level
}

static int run(const Audio &a, double *firstMs = nullptr) {
  sstvauto::Detector d;
  int hits = 0;
  for (size_t i = 0; i < a.v.size(); i++)
    if (d.feed(a.v[i])) { if (!hits && firstMs) *firstMs = i * 1000.0 / FS; hits++; }
  return hits;
}

static int failures = 0;
static void check(const char *name, bool ok, const char *detail) {
  printf("%-40s %s  %s\n", name, ok ? "PASS" : "FAIL", detail);
  if (!ok) failures++;
}

int main() {
  char buf[96];
  // Must trigger: headers at several SNRs and tuning offsets
  const double offs[] = {0, -60, 60, 90};
  const double snrs[] = {20, 10, 5};
  for (double off : offs) for (double snr : snrs) {
    Audio a; a.silence(500); vis(a, 44, off); picture(a, 3); addNoise(a, snr);
    double at = 0; int h = run(a, &at);
    snprintf(buf, sizeof(buf), "hits %d, at %.0f ms (header ends 1410 ms)", h, at);
    char name[64]; snprintf(name, sizeof(name), "VIS off %+.0f Hz SNR %.0f dB", off, snr);
    check(name, h == 1 && at > 1380 && at < 1500, buf);
  }

  // Must not trigger
  { Audio a; voice(a, 120); addNoise(a, 20, 200.0 * 200.0); int h = run(a);
    snprintf(buf, sizeof(buf), "hits %d in 120 s", h); check("voice-like audio", h == 0, buf); }
  { Audio a; a.silence(120000); addNoise(a, 0); int h = run(a);
    snprintf(buf, sizeof(buf), "hits %d in 120 s", h); check("white noise", h == 0, buf); }
  { Audio a; a.tone(1900, 5000); a.tone(1000, 2000); addNoise(a, 20); int h = run(a);
    snprintf(buf, sizeof(buf), "hits %d", h); check("1900 Hz tone without VIS", h == 0, buf); }
  { Audio a; for (int i = 0; i < 200; i++) { a.tone(1200, i % 3 ? 60 : 180); a.silence(60); } addNoise(a, 20); int h = run(a);
    snprintf(buf, sizeof(buf), "hits %d", h); check("CW at 1200 Hz", h == 0, buf); }
  { Audio a; a.tone(1900, 150); a.tone(1200, 300); addNoise(a, 20); int h = run(a);
    snprintf(buf, sizeof(buf), "hits %d", h); check("leader too short (150 ms)", h == 0, buf); }
  { Audio a; a.tone(1900, 300); a.tone(1200, 10); a.tone(1900, 300); a.tone(1200, 100); a.tone(1700, 500); addNoise(a, 20); int h = run(a);
    snprintf(buf, sizeof(buf), "hits %d", h); check("leader, then VIS cut at 100 ms", h == 0, buf); }

  printf("%s: %d failure(s)\n", failures ? "FAILED" : "ALL PASS", failures);
  return failures ? 1 : 0;
}
