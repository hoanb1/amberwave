#include "Common.h"
#include "Draw.h"
#include "Menu.h"
#include "Utils.h"
#include "Presets.h"
#include "V3sUi.h"
#include "MenuScreen.h"
#include "EIBI.h"
#include "EibiTime.h"
#include "EibiPage.h"
#include "Layout-FT8.h"

#include <sys/time.h>
#include <esp_heap_caps.h>

#if defined(BOARD_V3S)

#define LIST_CAP   1500      // stations kept, 2 bytes each, in PSRAM
#define LANG_CAP   12
#define LIST_ROWS  5
#define HEAD_ROWS  4         // Back, ON AIR, Band, Language

enum { ROW_BACK, ROW_AIR, ROW_BAND, ROW_LANG };

struct Lang { char code[4]; uint16_t count; };

static uint16_t *list;       // indexes into the schedule file
static int count;
static int sel = HEAD_ROWS;
static bool truncated;
static bool filterAir = true;
static int filterBand = -1;  // band index, -1: all bands
static char filterLang[4];   // "": any
static Lang langs[LANG_CAP];
static int langCount;
static int dow, nowMin;      // UTC, from the system clock
static bool timeOk;
static bool loaded;
static Memory origin;        // the station before the page, for Back
static bool moved;           // the knob tuned an entry

static bool utcNow()
{
  struct timeval tv;
  gettimeofday(&tv, NULL);
  if(tv.tv_sec <= 1700000000L) return(false);   // not set by SNTP or the web page
  uint32_t days = tv.tv_sec / 86400;
  dow = (days + 3) % 7;                          // 1 Jan 1970 was a Thursday; Monday = 0
  nowMin = (tv.tv_sec % 86400) / 60;
  return(true);
}

// Schedule text of a memory for the Memory list: "ON AIR" when an EiBi entry on its frequency is on air now,
// else the next start as "H:MM-H:MM" (no leading zero on the hour), else "" (no entry).
// EiBi records are in frequency order: binary search, then the run of equal frequencies.
bool eibiMemSchedule(uint32_t freqHz, char *out, size_t size)
{
  static uint32_t cFreq, cMin = 0xFFFFFFFF;
  static char cText[16];
  static bool cOk;
  out[0] = '\0';
  uint32_t khz = (freqHz + 500) / 1000;
  if(!khz || khz > 0xFFFF || !eibiAvailable()) return(false);
  bool clock = utcNow();
  uint32_t minKey = clock ? (uint32_t)(dow * 1440 + nowMin) : 0xFFFFFFFE;
  if(khz == cFreq && minKey == cMin) { strlcpy(out, cText, size); return(cOk); }

  size_t lo = 0, hi = eibiCount();
  StationSchedule e;
  while(lo < hi)
  {
    size_t mid = (lo + hi) / 2;
    if(!eibiRead(mid, e)) { hi = lo; break; }
    if(e.freq < khz) lo = mid + 1; else hi = mid;
  }

  bool air = false, have = false;
  int best = 0, bestSH = 0, bestSM = 0, bestEH = 0, bestEM = 0;
  for(size_t i = lo ; i < lo + 40 && eibiRead(i, e) && e.freq == khz ; i++)
  {
    if(clock && eibiOnAir(e.days, e.start_h, e.start_m, e.end_h, e.end_m, dow, nowMin)) { air = true; break; }
    if(e.start_h < 0) continue;
    int start = e.start_h * 60 + e.start_m;
    int now = clock ? nowMin : 0;
    int wait = start >= now ? start - now : start + 1440 - now;   // minutes until its next start
    if(!have || wait < best) { have = true; best = wait; bestSH = e.start_h; bestSM = e.start_m; bestEH = e.end_h; bestEM = e.end_m; }
  }

  if(air) strlcpy(cText, "ON AIR", sizeof(cText));
  else if(have) snprintf(cText, sizeof(cText), "%d:%02d-%d:%02d", bestSH, bestSM, bestEH, bestEM);
  else cText[0] = '\0';
  cOk = cText[0];
  cFreq = khz;
  cMin = minKey;
  strlcpy(out, cText, size);
  return(cOk);
}

static bool collect(size_t index, const StationSchedule &e, void *)
{
  if(filterAir && !eibiOnAir(e.days, e.start_h, e.start_m, e.end_h, e.end_m, dow, nowMin)) return(true);
  if(filterBand >= 0 && !isFreqInBand(&bands[filterBand], e.freq)) return(true);

  // Languages of what passed, whatever the language filter is
  if(e.lang[0])
  {
    int i = 0;
    while(i < langCount && strcmp(langs[i].code, e.lang)) i++;
    if(i == langCount && langCount < LANG_CAP) { strlcpy(langs[i].code, e.lang, 4); langs[i].count = 0; langCount++; }
    if(i < langCount) langs[i].count++;
  }
  if(filterLang[0] && strcmp(filterLang, e.lang)) return(true);

  if(count >= LIST_CAP) { truncated = true; return(true); }
  list[count++] = index;
  return(true);
}

static void langSort()
{
  for(int i = 1 ; i < langCount ; i++)
    for(int j = i ; j > 0 && langs[j].count > langs[j - 1].count ; j--)
    { Lang t = langs[j]; langs[j] = langs[j - 1]; langs[j - 1] = t; }
}

static void rebuild()
{
  count = 0;
  langCount = 0;
  truncated = false;
  timeOk = utcNow();
  loaded = eibiAvailable();
  if(!list) list = (uint16_t *)heap_caps_malloc(LIST_CAP * sizeof(uint16_t), MALLOC_CAP_SPIRAM);
  if(!list) list = (uint16_t *)malloc(LIST_CAP * sizeof(uint16_t));
  if(!list || !loaded || (filterAir && !timeOk)) return;
  eibiForEach(collect, NULL);
  langSort();
}

static const char *langName(const char *code)
{
  static const struct { const char *code, *name; } names[] =
  {
    {"E", "English"}, {"F", "French"}, {"S", "Spanish"}, {"A", "Arabic"}, {"G", "German"},
    {"R", "Russian"}, {"P", "Portuguese"}, {"C", "Chinese"}, {"J", "Japanese"}, {"K", "Korean"},
    {"I", "Italian"}, {"VN", "Vietnamese"},
  };
  for(auto &n : names) if(!strcmp(code, n.code)) return(n.name);
  return(code);
}

// Index of the first station at or above the tuned frequency
static int nearest()
{
  uint16_t khz = currentMode == FM ? 0 : currentFrequency;
  for(int i = 0 ; i < count ; i++)
  {
    StationSchedule e;
    if(eibiRead(list[i], e) && e.freq >= khz) return(HEAD_ROWS + i);
  }
  return(count ? HEAD_ROWS + count - 1 : HEAD_ROWS);
}

void eibiPageOpen()
{
  origin.freq = freqToHz(currentFrequency, currentMode) + currentBFO;
  origin.band = bandIdx;
  origin.mode = currentMode;
  moved = false;
  filterAir = true;
  filterLang[0] = '\0';
  filterBand = currentMode != FM && bandIdx >= 2 && bandIdx < FT8_FIRST_BAND ? bandIdx : -1;
  rebuild();
  sel = nearest();
  currentCmd = CMD_EIBI;
}

static bool tuneEntry(const StationSchedule &e)
{
  Memory m = {};
  m.freq = (uint32_t)e.freq * 1000UL;
  m.mode = AM;
  m.band = presetBand(m.freq, AM, PRESET_SWBC);
  strlcpy(m.name, e.name, sizeof(m.name));
  return(tuneToMemory(&m));
}

static void tuneSelected()
{
  StationSchedule e;
  int i = sel - HEAD_ROWS;
  if(i < 0 || i >= count || !eibiRead(list[i], e)) return;
  if(tuneEntry(e)) moved = true;
}

void eibiPageTurn(int enc)
{
  int rows = HEAD_ROWS + count;
  sel = ((sel + enc) % rows + rows) % rows;
  if(sel >= HEAD_ROWS) tuneSelected();
}

bool eibiPageClick()
{
  switch(sel)
  {
    case ROW_BACK: eibiPageBack(); return(false);
    case ROW_AIR:
      filterAir = !filterAir;
      rebuild();
      sel = ROW_AIR;
      return(true);
    case ROW_BAND:
      filterBand =filterBand >= 0 ? -1 : (bandIdx >= 2 && bandIdx < FT8_FIRST_BAND ? bandIdx : -1);
      rebuild();
      sel = ROW_BAND;
      return(true);
    case ROW_LANG:
    {
      // Any, then each language of the list, the most frequent first
      int i = 0;
      while(i < langCount && strcmp(langs[i].code, filterLang)) i++;
      if(!filterLang[0]) strlcpy(filterLang, langCount ? langs[0].code : "", sizeof(filterLang));
      else if(i + 1 < langCount) strlcpy(filterLang, langs[i + 1].code, sizeof(filterLang));
      else filterLang[0] = '\0';
      rebuild();
      sel = ROW_LANG;
      return(true);
    }
    default:
      // Leave it tuned
      currentCmd = CMD_NONE;
      return(true);
  }
}

void eibiPageBack()
{
  if(moved) tuneToMemory(&origin);

}

static const char *dayName(int d)
{
  static const char *n[] = {"Mon", "Tue", "Wed", "Thu", "Fri", "Sat", "Sun"};
  return(n[d % 7]);
}

static void headRow(int y, bool focus, V3sIconId icon, const char *name, const char *value, bool good)
{
  uint16_t text = focus ? V3C_BG : V3C_TEXT;
  if(focus) spr.fillSmoothRoundRect(6, y + 1, 300, 22, 8, V3C_LIME, V3C_BG);
  v3sIcon(icon, 14, y + 4, text);
  int w = v3sText(40, y + 16, name, VF_13X, text, V3_LEFT, 170);
  v3sText(298, y + 16, value, VF_115B, focus ? V3C_BG : good ? V3C_GOOD : V3C_MUTED, V3_RIGHT, 250 - w);
}

void eibiPageDraw()
{
  char right[24] = "";
  if(timeOk) snprintf(right, sizeof(right), "%s %02d:%02d UTC", dayName(dow), nowMin / 60, nowMin % 60);
  v3sHeader(VI_GLOBE, "EiBi On Air", right, V3C_MUTED);

  int rows = HEAD_ROWS + count;
  int first = constrain(sel - LIST_ROWS / 2, 0, max(0, rows - LIST_ROWS));
  char value[32];
  bool anyBand = filterBand < 0;

  for(int i = 0 ; i < LIST_ROWS && first + i < rows ; i++)
  {
    int pos = first + i, y = 27 + i * 24;
    bool focus = pos == sel;
    switch(pos)
    {
      case ROW_BACK: headRow(y, focus, VI_BACK, "Back", "", false); break;
      case ROW_AIR:
        headRow(y, focus, VI_CLOCK, "ON AIR", filterAir ? "now" : "any time", filterAir);
        break;
      case ROW_BAND:
        headRow(y, focus, VI_BAND, "Band", anyBand ? "all" : bands[filterBand].bandName, !anyBand);
        break;
      case ROW_LANG:
        if(filterLang[0]) snprintf(value, sizeof(value), "%s (%s)", langName(filterLang), filterLang);
        else strlcpy(value, "any", sizeof(value));
        headRow(y, focus, VI_GLOBE, "Language", value, filterLang[0]);
        break;
      default:
      {
        StationSchedule e;
        if(!eibiRead(list[pos - HEAD_ROWS], e)) break;
        uint16_t text = focus ? V3C_BG : V3C_TEXT, dim = focus ? V3C_BG : V3C_MUTED;
        if(focus) spr.fillSmoothRoundRect(6, y + 1, 300, 22, 8, V3C_LIME, V3C_BG);
        snprintf(value, sizeof(value), "%u", e.freq);
        v3sText(50, y + 16, value, VF_13X, text, V3_RIGHT);
        v3sText(56, y + 16, e.name, VF_115B, text, V3_LEFT, 108);
        v3sText(170, y + 16, e.itu, VF_105B, dim, V3_LEFT, 26);
        v3sText(198, y + 16, e.lang, VF_105B, dim, V3_LEFT, 26);
        if(e.start_h >= 0)
        {
          snprintf(value, sizeof(value), "%02d%02d-%02d%02d", e.start_h, e.start_m, e.end_h, e.end_m);
          v3sText(300, y + 16, value, VF_105B, dim, V3_RIGHT);
        }
      }
    }
  }

  if(rows > LIST_ROWS)
  {
    int h = max(12, 120 * LIST_ROWS / rows);
    spr.fillRect(312, 27, 3, 120, V3C_BAR_BG);
    spr.fillRect(312, 27 + (120 - h) * first / (rows - LIST_ROWS), 3, h, V3C_LIME);
  }

  // Notices instead of a wrong list
  const char *notice = !loaded ? "No schedule: Network and Time > Load EiBi" :
                       filterAir && !timeOk ? "Clock not set: connect Wi-Fi" :
                       !count ? "Nothing on air with these filters" : NULL;
  if(notice)
  {
    v3sIcon(VI_WARNING, 14, 27 + HEAD_ROWS * 24 + 4, V3C_AMBER);
    v3sText(42, 27 + HEAD_ROWS * 24 + 18, notice, VF_115B, V3C_AMBER, V3_LEFT, 266);
  }
  else if(truncated && sel == rows - 1)
    v3sText(160, 143, "list cut at 1500: use a filter", VF_105B, V3C_AMBER, V3_CENTER, 300);

  v3sFooter(sel >= HEAD_ROWS ? "tune" : "move", sel >= HEAD_ROWS ? "keep" : sel == ROW_BACK ? "back" : "change", "back");
}

#endif
