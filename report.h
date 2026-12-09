/* report.h - Module 4 */
#ifndef REPORT_H
#define REPORT_H

#include "common.h"

/* Rapor dosyasini yazar. Basarili: 0, hata: -1 */
int write_report(const char *filename, const Record records[], int count);

#endif
