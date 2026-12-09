# P9 defect log

| No. | Problem | File | Fix | Verification | Status |
|---|---|---|---|---|---|
| 1 | Files with 1–23 valid measurements produced a normal report. | input.c, common.h | Enforce the 24-record minimum after reading and validating the CSV. | 23-record fixture fails. 24-record fixtures pass. | Closed |
| 2 | A day or hour larger than the int range could become a valid value after narrowing. | input.c | Check conversion and the allowed range before assigning to int. | Day 4294967297 is rejected at line 2. | Closed |
| 3 | Editing a module header could leave stale object files on an incremental build. | Makefile | Generate and include GCC header dependency files. | Touching control.h rebuilds its dependent objects and relinks. | Closed |
