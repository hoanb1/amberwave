#ifndef EIBI_PAGE_H
#define EIBI_PAGE_H

#include "Board.h"

#if defined(BOARD_V3S)

// V3S EiBi On Air browser (CMD_EIBI): the stations of the EiBi schedule that are on air now,
// UTC time and weekday from the radio clock. The knob tunes each entry, a push leaves it tuned.
// Rows: Back, the ON AIR / Band / Language filters, then the stations.

void eibiPageOpen();            // false rows are shown as a notice: no schedule, no clock
void eibiPageTurn(int enc);
bool eibiPageClick();           // false: the Back row, the menu is shown again
void eibiPageBack();            // hold or the Back row: the station before the page comes back;
                                // the caller returns to the menu
void eibiPageDraw();

// Memory list right column: "ON AIR", the next "H:MM-H:MM", or "" (false) when EiBi has nothing
bool eibiMemSchedule(uint32_t freqHz, char *out, size_t size);

#endif
#endif // EIBI_PAGE_H
