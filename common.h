/* common.h - Tum ekip: ortak sabitler, enum ve struct tanimlari */
#ifndef COMMON_H
#define COMMON_H

/* ---- Sinirlar ---- */
#define MIN_RECORDS   24
#define MAX_RECORDS   1000     /* en fazla kayit sayisi (R1)          */
#define MAX_LINE_LEN  256      /* CSV'de bir satirin en fazla uzunlugu */

/* ---- Gecerli aralik (R2) ---- */
#define DAY_MIN        1
#define DAY_MAX        31
#define HOUR_MIN       0
#define HOUR_MAX       23
#define VOLTAGE_MIN    100.0
#define VOLTAGE_MAX    300.0
#define CURRENT_MIN    0.0
#define CURRENT_MAX    100.0
#define PF_MIN_EXCL    0.0     /* PF bundan BUYUK olmali */
#define PF_MAX         1.00

/* ---- Fiyatlar TL/kWh (R4) ---- */
#define PRICE_NIGHT    1.50
#define PRICE_DAY      2.50
#define PRICE_PEAK     4.00

/* ---- Karar esikleri (R5, R6) ---- */
#define CONTRACT_POWER_KW  5.00
#define LOW_VOLTAGE_LIMIT  207.0
#define PF_LIMIT           0.90
#define PF_PENALTY_RATE    0.10   /* %10 */
#define TOLERANCE          0.0001 /* genel kural: limit karsilastirma toleransi */

/* ---- Enumlar ---- */
typedef enum { PERIOD_NIGHT, PERIOD_DAY, PERIOD_PEAK } Period;
typedef enum { ALERT_NONE, ALERT_OVERLOAD, ALERT_LOW_VOLTAGE, ALERT_LOW_PF } Alert;

/* ---- Bir saatlik kayit ---- */
typedef struct {
    /* Module 1 (input) doldurur */
    int    day;
    int    hour;
    double voltage_V;
    double current_A;
    double power_factor;

    /* Module 2 (analysis) doldurur */
    double power_kW;
    double energy_kWh;
    Period period;
    double price_TL;

    /* Module 3 (control) doldurur */
    double base_cost_TL;   /* cezasiz maliyet                */
    double penalty_TL;     /* PF cezasi                      */
    double cost_TL;        /* base + penalty (tabloda bu)    */
    Alert  alert;
} Record;

#endif
