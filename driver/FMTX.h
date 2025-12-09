#ifndef FMTX_H
#define FMTX_H

#include <Arduino.h>
#include <Wire.h>

// I2C configuration
#define I2C_FREQ 100000L
#define FM_ADDR  (0x7C >> 1)  // KT0803K I2C address

// PGA gain types
typedef enum {
    PGA_0DB = 0,
    PGA_6DB,
    PGA_12DB,
    PGA_18DB
} fmtx_pga_type;

// Supported countries for channel spacing
typedef enum {
    USA,
    JAPAN,
    EUROPE,
    AUSTRALIA,
    CHINA
} country_type;

// ------------------------- I2C Functions -------------------------
void i2c_init();
void fmtx_write_reg(uint8_t reg, uint8_t dt);
uint8_t fmtx_read_reg(uint8_t reg);
void fmtx_read_all(uint8_t *buf);

// ------------------------- FM Control Functions ------------------
void fmtx_set_freq(float freq);
void fmtx_set_pga(fmtx_pga_type pga);
void fmtx_set_rfgain(uint8_t rfgain);
void fmtx_set_alc(uint8_t sta);
void fmtx_pa_external();
void fmtx_set_sl();
void fmtx_set_phcnst(country_type country);
void fmtx_set_au_enhance();
void fmtx_set_xtal();

// ------------------------- Initialization ------------------------
void fmtx_init(float freq, country_type country);

#endif
