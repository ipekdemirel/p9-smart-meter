# Test plan (purpose + expected result written BEFORE running)

Run: `./smart_meter tests/<file>.csv out.txt` then compare with the expected result.
Valid files -> exit code 0. Invalid files -> exit code 1, ONE line on stderr, no out.txt.

## Valid input (full-report tests)
| File | Purpose | Expected |
|---|---|---|
| sample_input.csv | Public case | Total 47.73 kWh; NIGHT 6.06 / DAY 21.71 / PEAK 19.96; cost 143.20; penalty 2.53; bill 145.72; peak 5.01 kW day 1 hour 18; alerts OVERLOAD=1, LOW_VOLTAGE=1, LOW_PF=3 |
| night_only.csv | All hours NIGHT, no alerts | 24 records, all NIGHT, all NONE; total 7.33 kWh; bill 11.00 TL |
| period_edges.csv | Hours 5,6,16,17,21,22 | NIGHT,DAY,DAY,PEAK,PEAK,NIGHT; each 2.21 kWh (all equal: peak power reported at the FIRST one, day 1 hour 5); NIGHT=DAY=PEAK=4.42 kWh; bill 35.33 TL |
| alert_priority.csv | Alert priority + penalty with OVERLOAD | Hour 18: OVERLOAD (5.30 kW, PF 0.85) and cost 23.34 includes penalty; hour 19 LOW_VOLTAGE (PF 0.80, penalty added); hour 20 LOW_PF; hour 21 NONE; penalty 3.51; bill 47.44 |
| boundary_values.csv | Limit values | 5.00 kW -> NONE; V=207.0 -> NONE; PF=0.90 -> no penalty; PF=0.8998 -> LOW_PF + penalty; V=206.9 -> LOW_VOLTAGE; V=100,I=0 -> 0.00 kW LOW_VOLTAGE; 300 V x 100 A -> 30.00 kW OVERLOAD; bill 108.41 |
| long_month.csv | 31 days x 24 h = 744 records (R1 maximum possible) | 744 data lines in report (755 lines total); Total 1129.36 kWh; NIGHT=207.92, DAY=638.27, PEAK=283.16; cost 3040.22; penalty 106.83; bill 3147.05; peak 4.01 kW day 15 hour 12; alerts OVERLOAD=0, LOW_VOLTAGE=41, LOW_PF=262 |
| crlf_ok.csv | Windows line endings + trailing blank line | 24 records read, no error |

## Invalid input (Module 1 tests)
| File | Problem | Expected stderr |
|---|---|---|
| invalid_pf.csv | PF 1.20 | ERROR: invalid record at line 3 |
| invalid_pf_zero.csv | PF 0.0 (must be > 0) | ERROR: invalid record at line 2 |
| invalid_hour24.csv | hour 24 | ERROR: invalid record at line 4 |
| invalid_day0.csv | day 0 | ERROR: invalid record at line 2 |
| invalid_time_back.csv | time goes back (day 2 -> day 1) | ERROR: invalid record at line 3 |
| invalid_time_same.csv | same (day,hour) twice | ERROR: invalid record at line 4 |
| invalid_voltage_low.csv | 95 V | ERROR: invalid record at line 2 |
| invalid_current_high.csv | 100.5 A | ERROR: invalid record at line 2 |
| invalid_text.csv | voltage = abc | ERROR: invalid record at line 3 |
| invalid_missing_field.csv | 4 fields | ERROR: invalid record at line 2 |
| invalid_extra_field.csv | 6 fields | ERROR: invalid record at line 2 |
| invalid_blank_middle.csv | empty line between records | ERROR: invalid record at line 3 |
| header_only.csv | no data lines | ERROR: invalid record at line 2 |
| too_few_records.csv | 23 records | ERROR: invalid record at line 25 |
| invalid_large_day.csv | Day exceeds int range | ERROR: invalid record at line 2 |
| (nonexistent file) | cannot open | error message, exit 1 |
| (no arguments) | wrong usage | Usage line, exit 1 |

## Module 3 threshold test

`tests/m3_thresholds.csv` checks the power factor and voltage thresholds.
For day 1, hours 0–3, the expected alerts are `LOW_PF`, `NONE`,
`LOW_VOLTAGE`, and `NONE`. The expected hourly costs are
1.37, 1.24, 1.24, and 1.24 TL.

## Module 4 report checks

| Test file | Expected result |
|---|---|
| `sample_input.csv` | 24 hourly rows, 47.73 kWh total energy, 145.72 TL total bill, and alert counts of 1 OVERLOAD, 1 LOW_VOLTAGE, and 3 LOW_PF. |
| `tests/period_edges.csv` | The report keeps the first record when peak power is tied. The peak is 2.21 kW on day 1 at hour 5. |
| `tests/alert_priority.csv` | Day 1 at hour 18 shows OVERLOAD and a penalty-inclusive cost of 23.34 TL. The summary shows 3.51 TL in penalties and a total bill of 47.44 TL. |