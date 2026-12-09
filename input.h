/* input.h - Module 1: sadece fonksiyon prototipleri */
#ifndef INPUT_H
#define INPUT_H

#include "common.h"

/* CSV dosyasini okur ve her kaydi kontrol eder.
 * Basarili: okunan kayit sayisini dondurur (>= 1).
 * Hata    : mesaji stderr'e yazar ve -1 dondurur. */
int read_records(const char *filename, Record records[], int max_records);

#endif
