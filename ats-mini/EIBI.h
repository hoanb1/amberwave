#ifndef EIBI_H
#define EIBI_H

struct BandLabel
{
  uint16_t freq_start;  // Starting frequency
  uint16_t freq_end;    // Ending frequency
  const char *name;     // Band name
};

struct StationSchedule
{
  uint16_t freq;        // Frequency in kHz
  int8_t   start_h;     // Starting hour (0..23, -1 = any)
  int8_t   start_m;     // Starting minute
  int8_t   end_h;       // Ending hour
  int8_t   end_m;       // Ending minute
  char     name[32];    // Station name (UTF-8)
  uint8_t  days;        // Days of the week, bit 0 = Monday ... bit 6 = Sunday (EibiTime.h)
  char     itu[4];      // ITU country code of the transmitter
  char     lang[4];     // Language code
};

bool eibiAvailable();
void eibiReleaseFsIfUnused();
bool eibiLoadSchedule();
// Why the last load failed ("" when it did not)
const char *eibiLoadError();
// The schedule as a table in frequency order, for the V3S on-air browser
size_t eibiCount();
bool eibiRead(size_t index, StationSchedule &entry);
bool eibiForEach(bool (*fn)(size_t index, const StationSchedule &entry, void *ctx), void *ctx);
const StationSchedule *eibiLookup(uint16_t freq, uint8_t hour, uint8_t minute, size_t *offset=NULL);
const StationSchedule *eibiPrev(uint16_t freq, uint8_t hour, uint8_t minute, size_t *offset);
const StationSchedule *eibiNext(uint16_t freq, uint8_t hour, uint8_t minute, size_t *offset);

#endif // EIBI_H
const StationSchedule *eibiAtSameFreq(uint8_t hour, uint8_t minute, size_t *offset, bool same);
