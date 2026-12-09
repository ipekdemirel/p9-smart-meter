/* control.h - Module 3 */
#ifndef CONTROL_H
#define CONTROL_H

#include "common.h"

/* Maliyet, PF cezasi ve uyariyi hesaplar. */
void control_records(Record records[], int count);

const char *period_name(Period p);
const char *alert_name(Alert a);

#endif
