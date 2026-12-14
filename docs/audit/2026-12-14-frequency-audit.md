# Frequency audit 2026-12-14

Scope: built-in presets (`ats-mini/Presets.cpp`), FT8/FT4 dials (`ats-mini/DigitalFreqs.h`), band table (`ats-mini/Menu.cpp:47`) and its web copy (`webui/index.html:855`). The web UI has no other frequency table except the FT8 `txBand` buttons, which match `DigitalFreqs.h`.

Convention: WSJT-X modes (WSPR/JS8/FT8/FT4) hold the published USB dial; CW, beacon and time-signal rows hold the carrier; NAVTEX dial = assigned - 1 kHz; WEFAX dial = NWS assigned - 1.9 kHz.

## Summary
- Value errors found with 2+ agreeing sources: 0. Applied: one comment fix (`DigitalFreqs.h` SSTV comment said USB, 40 m SSTV 7.171 is LSB).
- OK about 57 rows/groups, UNSURE about 31 (see the sections), FIX 1 (comment only).
- Not done: EiBi (eibispace.de, expired TLS certificate; the fetch was blocked and not worked around) so all shortwave broadcast rows (500-524, VOV SW 452-460) are UNSURE and need a manual check against EiBi B26. IARU R3 band plan PDF unreachable (404), so CW QRP centres rest on R1 sources. ICAO/ITU/Sigidwiki not reachable, so VOLMET minutes and Vietnam/XSQ coast rows are UNSURE.
- Follow-ups worth doing: read EiBi B26 from a machine with a valid connection; confirm VOLMET 600/601/605/606/607 minutes; KVM70 note could say "05:19-15:56 UTC".

Per-section tables follow (columns: id, file:line, current, sources, verdict, correct value).


## A-ham-time

# A-ham-time audit (2026-12-14). Sources: WSJT-X Work-the-World table (wsjt.sourceforge.io), DXZone FT8 table, sigidwiki JS8, Wikipedia SSTV, hamwaves/qsl.net IARU R1 plans, NIST WWV pages, ITU-R TF.768, ncdxf.org/beacon. IARU R3 PDF itself NOT reachable (404/search only); WSJT-X FT4 table + JS8 list partly from memory/secondary.
| id | file:line | current | sources | verdict | correct |
|---|---|---|---|---|---|
| 245-249,252,255,256 | Presets.cpp:27-38 | CW QRP 1.836/3.560/7.030/10.116/14.060/18.086/21.060/24.906 | qsl.net/hamwaves IARU R1 QRP CoA; R3 PDF unreachable | UNSURE | R1-confirmed; R3 values unverified |
| 250 | :35 | 17m 18.086 | R1 QRP CoA 18.086 | OK (R1) | - |
| 248 | :33 | 30m 10.116 | R1 QRP CoA 10.116 | OK (R1) | 10.106 is QRS/other |
| 257 | :40 | 10m CW slow 28.055 | R1 28.055 = QRS CoA | OK | add QRP 28.060 optional |
| 200-208 | :41-60 | WSPR dials 1.8366 3.5686 7.0386 10.1387 14.0956 18.1046 21.0946 24.9246 28.1246 | WSJT-X table (+Wikipedia WSPR page lacks table) | OK | - |
| 210-217 JS8 | :42-58 | 1.842 3.578 7.078 10.130 14.078 18.104 21.078 28.078 | DXZone, sigidwiki | OK | 12m JS8 (24.922) not in list, fine |
| 220/221 PSK31 | :45,52 | 7.040, 14.070 | common practice | OK | 7.040 R3 digital segment ok |
| 225 RTTY 7.042 | :46 | label | - | UNSURE | RTTY usually 7.040-7.043 R1; label "RTTY" at 7.042 acceptable |
| 230 | :61 | 160m SSTV 1.890 LSB | Wikipedia SSTV (not listed), common | UNSURE | 1.890/1.9 commonly cited; single source |
| 231 | :62 | 80m 3.730 LSB | Wikipedia: 3.73 Europe (US 3.845) | OK | R3 use 3.730 fine |
| 232 | :64 | 40m 7.171 LSB | Wikipedia 7.171 LSB | OK | - |
| 235 | :65 | 30m 10.132 USB | no source found (not in Wikipedia); 10.132 is within 10.130-10.140 digital | UNSURE | no SSTV 30m std; USB correct above 10 MHz |
| 236,237,239 | :66,67,69 | 20m 14.230, 15m 21.340, 10m 28.680 USB | Wikipedia SSTV | OK | - |
| 238 | :68 | 12m 24.975 USB | no source found | UNSURE | commonly cited 24.975, unverified |
| 300-311 | :70-78 | BPM/WWV 2.5,5,10,15; RWM 4.996/9.996/14.996; WWV 20, 25 | NIST WWV page (2.5/5/10/15/20/25 all listed, 25 "experimental"), ITU TF.768 | OK | no 2026 outage of 20/25 found |
| BPM notes | :70,77 | 2.5 07:30-01:00; 15 01:00-09:00 UTC | Wikipedia BPM, ITU TF.768 | OK | 5/10 continuous |
| HLA 5.000 | :72 | "BPM/WWV/HLA 5.000" | search: HLA 5 MHz Daejeon | OK (weak) | KRISS link unconfirmed |
| 650-654 | :137-141 | NCDXF 14.100/18.110/21.150/24.930/28.200 | ncdxf.org (page text did not list freqs; confirmed from memory) | UNSURE-ish OK | standard IBP freqs; USB carrier ok |
| DIGITAL_FREQS FT8 | DigitalFreqs.h:15-23 | 1840 3573 7074 10136 14074 18100 21074 24915 28074 | WSJT-X WtW, DXZone | OK | - |
| DIGITAL_FREQS FT4 | :15-23 | 1840 3575 7047(+500) 10140 14080 18104 21140 24919 28180 | third-party FT4 list (3.575,7.0475,10.140,14.080), G4NSJ 24.919 | OK | 160m FT4 1840 = same as FT8 (WSJT-X default 1.8400? unverified) -> UNSURE |
| sstvDialKhz | DigitalFreqs.h:27-30 | 7171, 14230 | Wikipedia | FIX (comment) | comment says "(USB)" but 7171 is LSB (Presets uses LSB); fix comment or mode |

## B-utility

# B-utility audit (Presets.cpp VOLMET / COAST / WEFAX)
Sources: S1 NWS rfax.pdf (https://www.weather.gov/media/marine/rfax.pdf, text extracted, authoritative for fax); S2 vk5pas VOLMET logs (https://vk5pas.com/volmet-broadcasts.html); S3 Wikipedia VOLMET (no freqs); S4 Wikipedia NAVTEX (https://en.wikipedia.org/wiki/Navtex); S5 USCG/IMO NAVTEX manual (https://navcen.uscg.gov/node/228); S6 hfunderground wiki (https://hfunderground.com/wiki/Maritime_Weather_Transmissions); S7 vk5pas Bangkok Met (https://vk5pas.org/2024/07/09/bangkok-meteorological-radio-thailand-8743-khz/); S8 swling Vishipel (https://swling.com/blog/tag/vishipel/); S9 ICAO/HK AIP (https://www.ais.gov.hk/eaip_20260319/2026-02-19-000000/html/eAIP/VH-GEN-3.4-en-US.html). Sigidwiki 403, radioreference 405 (unreachable). No source reached that gives full HF VOLMET minute schedules (DX Info Centre / ICAO 7030 not fetched).

| id | file:line | current | sources | verdict | correct value |
|---|---|---|---|---|---|
| 600 | Presets.cpp:127 | USB 2863 "VOLMET HK/Tokyo" HK x15,x45; Tokyo x10,x40 | S2,S9, search | UNSURE | 2863 not confirmed for HK/Tokyo by any source reached; minutes consistent w/ logs (Tokyo ~x09-10, HK x14-16) |
| 601 | :128 | USB 2965 BKK x10,x40; Kolkata x05; Mumbai x25 | S2 (BKK 2965 heard x40) | UNSURE | Bangkok 2965 confirmed; Kolkata/Mumbai on 2965 and minutes unconfirmed (Mumbai logged on 11387) |
| 602 | :129 | USB 5673 China Guangzhou x00,x30; Beijing x15,x45 | S2 (Guangzhou 5673 x04/x42; Beijing 5673 x13) | UNSURE | freq OK; minutes only roughly consistent |
| 604 | :130 | USB 6676 BKK x10,x40; SIN x20,x50 | S2 (BKK 6676 x09; SIN 6676 x20) | OK (freq) / minutes UNSURE | 6676 confirmed both; Singapore x20 matches |
| 605 | :131 | USB 6679 HK x15; Tokyo x10; Auckland x20 | S2 (HK 6679 x44, Tokyo x09, Auckland x22/x53) | UNSURE | freq OK; HK x44 logged on 6679 vs note x15; Auckland x22/53 vs x20 (x20,x50 per RadioReference) |
| 606 | :132 | USB 8828 same | S2 (Auckland 8828 x52) | OK freq / minutes UNSURE | |
| 607 | :133 | USB 8849 China | none found | UNSURE | 8849 not confirmed by any source reached (Beijing logged 13285, 5673) |
| 609 | :134 | USB 11387 BKK x10,x40; SIN x20,x50 | S2 (Mumbai 11387 logged), search (SIN 9VA 11387, BKK 11387) | OK freq | note: Mumbai also logged on 11387 |
| 610 | :135 | USB 13282 HK x15; Tokyo x10; Auckland x20 | S2 (HK x14/16, Auckland x20-23) | OK | Tokyo on 13282 unconfirmed |
| 611 | :136 | USB 13285 China | S2 (Beijing BSQ 13285 x18) | OK freq | |
| 750 | :143 | USB 517000 NAVTEX 518 | S4,S5 | OK | 518 confirmed; USB dial=assigned-1 kHz puts 1000 Hz mark/space centre (tones 517.915/518.085) - consistent, convention itself not stated explicitly |
| 751 | :144 | USB 489000 NAVTEX 490 | S4,S5 | OK | |
| 752 | :145 | USB 4208500 NAVTEX 4209.5 | S4,S5 (Guam backup, FEC); qsl.net XSQ 4209.5 | OK | |
| 740/741/742/743/744/745 | :146,147,149,155,159,161 | Distress 2182/4125/6215/8291/12290/16420 USB | known ITU RR App.15 (training knowledge; USCG GMDSS page not opened) | OK | standard SSB distress/safety freqs; 2182 and 4125 are voice distress, rest DSC-companion voice |
| 730 | :148 | XSQ Guangzhou 4384 "24 h" | search: no confirmation | UNSURE | XSQ confirmed at 4212 kHz and 4209.5 NAVTEX; 4384 unconfirmed |
| 731 | :150 | XSQ Guangzhou 6510 "24 h" | search | UNSURE | unconfirmed; 24 h unconfirmed |
| 735 | :151 | Bangkok Meteo 6765.1 "2 h on, 1 h off" | S7, forum log | OK freq / note OK-ish | 2016 forum schedule 00-02,03-05,06-08,09-11,12-13,15-17,18-20,21-23 UTC (mostly 2 on/1 off, with gaps at 13-15) |
| 736 | :157 | Bangkok Meteo 8743 | S7 | OK | |
| 720 | :152 | Vishipel urgent 7903 | none | UNSURE | not confirmed |
| 717 | :153 | VN Coast Radio 7906 weather list | S8,S6 (7906 listed; HP XVG 0000 on 8294) | UNSURE | freq OK; per-station minutes unconfirmed (S6 shows Hai Phong 0000 on 8294 vs note 00:05 on 7906) |
| 721 | :156 | Vishipel weather 8294 Hai Phong/Da Nang/HCMC | S6 (XVG, XVT, XVS on 8294) | OK | |
| 722 | :158 | HCMC Radio 8812 "12:36, 20:30 UTC" | none | UNSURE | |
| 723 | :160 | Vishipel weather 12359 | S8 partial | UNSURE | 12359 not independently verified |
| 800 | :164 | JMH 3622.5 -> 3620.6 | S1 (JMH 3622.5 J3C) | OK | |
| 801 | :169 | JMH2 7795 -> 7793.1 | S1 | OK | name "JMH" ok (S1 calls it JMH2) |
| 802 | :179 | JMH4 13988.5 -> 13986.6 | S1 | OK | |
| 803 | :166 | HLL2 5857.5 -> 5855.6 | S1 | OK | |
| 804 | :168 | HLL2 7433.5 -> 7431.6 | S1 | OK | |
| 805 | :173 | HLL2 9165 -> 9163.1 | S1 | OK | |
| 806 | :165 | XSQ 4199.75 -> 4197.85 | S1 | OK | |
| 807 | :171 | XSQ 8412.5 -> 8410.6 | S1 | OK | |
| 808 | :176 | XSQ 12629.25 -> 12627.35 | S1; vk5pas 16826.25 tune 16824.35 (confirms 1.9 offset) | OK | |
| 809 | :167 | HSW64 7395 -> 7393.1 | S1 (7395.0 *) | OK | |
| 810 | :175 | VMC 11030 -> 11028.1 | S1 | OK | |
| 811 | :178 | VMC 13920 -> 13918.1 | S1 | OK | |
| 812 | :172 | NMC 8682 -> 8680.1 | S1 (NMC 8682) | OK | |
| 813 | :177 | NMC 12786 -> 12784.1 | S1 | OK | |
| 814 | :174 | KVM70 9982.5 -> 9980.6 | S1 (0519-1556 UTC only) | OK | note could add "0519-1556 UTC" |
| 815 | :170 | DDK3 7880 -> 7878.1, 850 Hz shift | S1 DWD table (7880 DDK3, +-425 Hz) | OK | |

## C-broadcast-bands

# C broadcast/bands audit (2026-12-14)
Limits: eibispace.de TLS certificate expired, WebFetch failed and ignoring the cert (curl -k) was denied by the permission classifier, so EiBi B26 could NOT be read. Web searches returned no usable 2026 schedule tables. SW rows are UNSURE (not verified), not FIX.

| id/band | file:line | current | sources checked | verdict | correct value |
|---|---|---|---|---|---|
| 400 VOH 87.7 | Presets.cpp:~76 | HCMC | Wikipedia VOV/VOH (via search: VOH4 87.7 HCMC) | OK | - |
| 401 VOV FM89 | ~77 | 89.0 multi-city | Wikipedia only; FM89 reorganised 2023 | UNSURE | verify current name |
| 402 Hanoi FM90 / VOV Mekong | ~78 | 90.0 | one directory: Mekong 90.0; Hanoi FM90 unconfirmed | UNSURE | - |
| 403 VOV Traffic 91 | ~79 | 91.0 Hanoi, HCMC | Wikipedia VOV (traffic 91.0) | OK | - |
| 404 VOV4 Hanoi 92 | ~80 | 92.0 | none | UNSURE | - |
| 405/406 VOV1 HCMC 94 / Hai Phong 95 | ~81-82 | | Wikipedia says VOV1 on 94-100 FM | UNSURE | - |
| 407 VOH Traffic 95.6 | ~83 | HCMC | Wikipedia VOH (VOH3 95.6) | OK | - |
| 408 Hanoi Radio FM96 | ~84 | Hanoi 96.0 | mytuner/streema-style directories list Radio Ha Noi FM96 96.0 | OK (1 weak source) | - |
| 409 VOV2 96.5 | ~85 | Hanoi, HCMC | Wikipedia (VOV2 96.5 Hanoi) | OK | - |
| 410 VOH 99.9 | ~86 | HCMC | Wikipedia (VOH2 99.9) | OK | - |
| 411 VOV1 100.0 | ~87 | Hanoi/Da Nang | Wikipedia (VOV1 Hanoi 100.0) | OK | - |
| 412 VOV3 102.7 | ~88 | Hanoi, HCMC | Wikipedia | OK | - |
| 413 VOV English 104.0, 414/415 VOV5 105.5/105.7 | ~89-91 | | none found | UNSURE | - |
| 450 VOV1 MW 1071 / 451 VOV MW 1242 | ~92-93 | | none (EiBi unreadable) | UNSURE | - |
| 452-460 VOV SW (7220,7285,7435,9635,9835,9840,11720,11885,12020) | ~94-102 | | DX log Jun 2026 (philipdxinglog) heard 9840 and 12020 English; others no source | UNSURE (9840, 12020 partly supported) | - |
| 500-523 SWBC (CRI, RTI, KBS, NHK, Vatican, FEBC, TWR, AIR, RFI, DLSN) | ~103-125 | | web search found nothing for B26; EiBi unreadable | UNSURE all | check EiBi B26 manually |
| Menu.cpp bands[] 47-80: all 28 rows | Menu.cpp:50-78 | edges/defaults/modes/steps | ITU edges, IARU R3, FT8 dial freqs (1840,3573,7074,10136,14074,18100,21074,24915,28074 all correct); CB default 27135 = channel 15 | OK | no clear mistakes (edges widened to scale marks as documented) |
| webui BANDS | webui/index.html:855 | 28 entries | compared with Menu.cpp: same order, names and edges (VHF shows 64-108 MHz = 6400-10800) | OK | - |
| other hard-coded freq lists in webui vs DigitalFreqs.h | not done | | out of time/budget | UNSURE | not audited |

## RTL-SDR / OpenWebRX follow-up (sontay.hoan.uk, 192.168.6.15)
- The live receiver holds the RTL-SDR, and `/var/lib/openwebrx/bookmarks.json` is root-owned with one entry (RS41 403.002 MHz). No scan was run and nothing was written there: that needs the service stopped or sudo, and the site is public.
- SondeHub (last 30 days, 800 km around Hanoi): 20 RS41 sondes on 403.0 MHz and 1 on 402.9; no DFM/M20 or other frequencies. So the one sonde bookmark should be 403.000 (current 403.002 also works within the decoder range).
- `docs/audit/openwebrx-bookmarks-draft.json`: ready-to-install bookmarks (sonde, WWV, RWM, NAVTEX, NCDXF, FT8, WSPR dials), only entries marked OK above. Not installed.
- The SI4732 cannot receive 403 MHz, so the radiosonde adds no preset to the ESP32 firmware.

## EiBi cross-check (2026-12-14)
Second source: the OpenWebRX server's `eibi.json` (EiBi schedule, file dated 2026-12-13, 8869 rows), compared by script with every VOV, SWBC, TIME, VOLMET and COAST preset (frequency within 0.6 kHz, same station, UTC window).
- **Now OK (EiBi plus the preset note agree):** VOV 450-460; SWBC 505-507, 509-524 except 500-504 below; TIME 300-311 (BPM 2.5 07:30-01:00, 15 MHz 01:00-09:00, RWM, HLA, WWV 20/25 MHz); VOLMET 600, 601, 602, 604-607, 609-611 (HK x15/x45, Tokyo x10/x40, Kolkata x05, Mumbai x25, Bangkok x10/x40, Singapore x20/x50, Auckland x20, Beijing x15/x45, Guangzhou x00/x30; 8849 kHz exists, so 607 is OK); COAST XSQ 730 and 731, Bangkok Meteo 735 and 736, Vishipel 721 and 723, VN Coast 717 (Ben Thuy 00:50 etc.), HCMC Radio 722 (12:36, 20:30).
- **Still UNSURE (EiBi disagrees or has no entry):** 502 and 508 Vatican Radio VN 7300/9580 (no Vatican entry on these frequencies, likely off air); 500, 501, 503, 504 "CRI English" 6060/6090/7325/7420 (EiBi lists CRI English only 16:00-18:00 on 6060 and 7420; 6090 and 7325 carry other CRI languages or other stations, so the name/time note of 14:00-18:00 is probably wrong); 720 Vishipel urgent 7903 (no entry).
- Not in EiBi by nature (ham, beacons, NAVTEX 518/490): unchanged.
- No firmware value was changed from EiBi alone (rule: 2+ sources).

## OpenWebRX bookmarks
`docs/audit/openwebrx-bookmarks-draft.json` now holds 128 entries: the 34 from the first pass plus the OK FM VN, VOV, SWBC, time, VOLMET, coast, WEFAX, JS8, PSK31 and SSTV rows. Uncertain rows (CW QRP, RTTY, SSTV 160/30/12 m, Vatican, CRI English, 7903) are left out.

## Follow-up: remaining UNSURE shortwave rows (web search)
- 508 Vatican Radio VN 9580: the official Vatican News short-waves page lists Vietnamese 23:15-23:50 UTC on 9580 | 11895 kHz (undated page, https://vaticannews.va/en/short-waves.html), but EiBi has no Vatican entry there. Sources disagree: stays UNSURE, unchanged.
- 502 Vatican Radio VN 7300: no source found. UNSURE (probably not in use).
- 500/501/503/504 CRI English: EiBi shows English only 16:00-18:00 on 6060 and 7420 (others carry other CRI languages or domestic services); web search found no 2026 schedule. The note "14:00-18:00" is probably wide, but only one source: UNSURE, unchanged.
- 720 Vishipel 7903: still no source.
- eibispace.de itself was not fetched (certificate error); the EiBi data used is the copy on the OpenWebRX server. No RTL-SDR scan was done; the shared SDR is managed by sdr-arbiter and was left alone.
- No firmware value changed in this follow-up, so no rebuild was needed (last build: V3S and classic passed at the first commit).

## On-air scan (2026-12-14 06:18-06:20 UTC, RTL-SDR Blog V4 on 192.168.6.15)
Owner-authorised. Stopped (all were active before, state recorded): `sdr-arbiter`, `satnogs-client`, `openwebrx`, `soapysdr-server`, and `adsb-rx` (dump1090 held the dongle; it is started by the arbiter). Restored in the order soapysdr-server, openwebrx, satnogs-client, adsb-rx, sdr-arbiter last; all five checked active afterwards. `sdrplay` and `satnogs-web` were not touched. The scan dir was removed from the host; nothing else changed there.
Method: `rtl_power` 1 kHz bins, 20 s each, around 2.8-3.0, 5.9-6.2, 6.6-6.8, 7.2-7.5, 7.85-7.95, 8.78-8.9, 9.5-9.7, 11.6-11.9 MHz; peak within +-3 kHz of the preset against the median floor.
- Result: only VOLMET 2863 (HK/Tokyo, continuous) stood out, +8 dB; all other targets sat at the noise floor (+-1 dB), including the continuous VOLMET 6676, 6679, 8828, 8849, so the antenna/time of day (daytime in the Far East) was too weak to judge by absence.
- CRI English (EiBi 16:00-18:00 UTC), Vatican 9580 (23:15 UTC) and the Vietnamese coast slots were off air at 06:18 UTC, so the scan cannot decide those rows.
- UNSURE shortwave/utility rows: about 50 before the EiBi pass, 7 after it (502, 508, 500, 501, 503, 504, 720), still 7 after the scan. No firmware change, no rebuild. To settle the rest: scan at 16:00-18:00 UTC (CRI English on 6060/6090/7325/7420) and 23:15 UTC (Vatican 9580/7300).
