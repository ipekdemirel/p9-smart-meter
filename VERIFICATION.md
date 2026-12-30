# P9 verification matrix

Verified with GCC and GNU Make on Linux. All 22 CSV cases, including the original sample, passed. Invalid cases returned exit code 1, printed one error line to stderr and produced no report.

| Requirement | Test | Expected result | Actual result | Pass |
|---|---|---|---|---|
| R1 | sample_input.csv, long_month.csv, too_few_records.csv | Read 24 and 744 records. Reject a file with only 23 records. | 24 and 744 hourly rows. Short file rejected at line 25. | Yes |
| R2 | invalid_*.csv | Reject invalid fields, non-increasing timestamps and out-of-range values at their file lines. | Exit code 1, expected stderr line, no report for every invalid fixture. | Yes |
| R3 | alert_priority.csv, day 1 hour 18 | 240 × 26 × 0.85 / 1000 = 5.304 kW and 5.304 kWh. | 5.30 kW and 5.30 kWh in the report. | Yes |
| R4 | period_edges.csv | Hours 5, 6, 16, 17, 21, 22 map to NIGHT, DAY, DAY, PEAK, PEAK, NIGHT at 1.50, 2.50, 2.50, 4.00, 4.00, 1.50. | All six periods and prices matched. | Yes |
| R5 | alert_priority.csv, boundary_values.csv | Hour 18 costs 5.304 × 4 × 1.10 = 23.3376 TL. PF 0.90 adds no penalty. | 23.34 TL in the hour 18 row. The PF 0.90 row matched its unpenalized charge. | Yes |
| R6 | alert_priority.csv | Hours 18–21 give OVERLOAD, LOW_VOLTAGE, LOW_PF, NONE. | All four alert labels matched. | Yes |
| R7 | sample_input.csv, period_edges.csv | Sample summary matches the specification. Equal powers keep day 1 hour 5 in the period test. | Sample summary matched exactly. Period test reported day 1 hour 5. | Yes |
| R8 | sample_input.csv | 24 hourly rows. Alert counts 1 OVERLOAD, 1 LOW_VOLTAGE, 3 LOW_PF. | 24 rows and counts 1, 1, 3. | Yes |

The record buffer holds 1,000 entries. With days 1–31, hours 0–23 and strictly increasing timestamps, the largest valid input is 744 records. For a file below the 24-record minimum, the implementation reports the first line after end of file as the missing record.
## Module 3 threshold test results

- R5 — PF 0.89995 incurred a penalty, with a total hourly cost of 1.37 TL.
  PF 0.90 incurred zero penalty, with an hourly cost of 1.24 TL. **Pass.**
- R6 — The first four alerts matched the expected sequence:
  `LOW_PF`, `NONE`, `LOW_VOLTAGE`, `NONE`. **Pass.**

  ## Module 4 final verification

Verified on Windows using MSYS2 UCRT64 after a clean build.

| Requirement | Test file | Observed result | Status |
|---|---|---|---|
| R7 | `sample_input.csv` | Total energy was 47.73 kWh and the total bill was 145.72 TL. Peak power was 5.01 kW on day 1 at hour 18. | Pass |
| R7 | `tests/period_edges.csv` | The first record with the maximum power was reported as 2.21 kW on day 1 at hour 5. Each tariff's displayed energy was 4.42 kWh. | Pass |
| R8 | `sample_input.csv` | The report contained 24 hourly rows. Alert counts were 1 OVERLOAD, 1 LOW_VOLTAGE, and 3 LOW_PF. | Pass |
| R8 | `tests/alert_priority.csv` | Day 1 at hour 18 showed OVERLOAD and a cost of 23.34 TL. The summary showed one of each alert type. | Pass |