#include "FMTX.h"

// Register addresses for KT0803K
uint8_t fmtx_reg[18] = {
    0x00, 0x01, 0x02, 0x04, 0x0B,
    0x0C, 0x0E, 0x0F, 0x10, 0x12,
    0x13, 0x14, 0x15, 0x16, 0x17,
    0x1E, 0x26, 0x27
};

// Optional: default register values (can be filled from datasheet)
uint8_t fmtx_reg_val[18] = {0};

// ------------------------- I2C Functions -------------------------
void i2c_init() {
    Wire.begin();
    Wire.setClock(I2C_FREQ);
}

void fmtx_write_reg(uint8_t reg, uint8_t dt) {
    Wire.beginTransmission(FM_ADDR);
    Wire.write(reg);
    Wire.write(dt);
    Wire.endTransmission();
}

uint8_t fmtx_read_reg(uint8_t reg) {
    Wire.beginTransmission(FM_ADDR);
    Wire.write(reg);
    if (Wire.endTransmission() != 0)
        return 0xFF;

    Wire.requestFrom(FM_ADDR, (uint8_t)1);
    unsigned long t0 = millis();
    while (Wire.available() == 0) {
        if (millis() - t0 > 100)
            return 0xFF;
    }
    return Wire.read();
}

void fmtx_read_all(uint8_t *buf) {
    for (uint8_t i = 0; i < 18; i++)
        buf[i] = fmtx_read_reg(fmtx_reg[i]);
}

// ------------------------- FM Control ----------------------------
void fmtx_set_freq(float freq) {
    uint16_t f = (uint16_t)(freq * 20) & 0x0FFF;
    uint8_t reg0 = fmtx_read_reg(0x02);
    uint8_t reg1_8 = (uint8_t)(f >> 1);
    uint8_t reg9_11 = fmtx_read_reg(0x01) & 0xF8;

    if (f & 0x01)
        reg0 |= 0x80;
    else
        reg0 &= ~0x80;

    reg9_11 |= (uint8_t)(f >> 9);
    fmtx_write_reg(0x02, reg0);
    fmtx_write_reg(0x01, reg9_11);
    fmtx_write_reg(0x00, reg1_8);
}

void fmtx_set_pga(fmtx_pga_type pga) {
    uint8_t reg = fmtx_read_reg(0x01);
    uint8_t pga_val = (uint8_t)pga & ~0xC7;
    reg = (reg & 0xC7) | pga_val;
    fmtx_write_reg(0x01, reg);
}

void fmtx_set_rfgain(uint8_t rfgain) {
    uint8_t reg0_1 = fmtx_read_reg(0x01);
    uint8_t reg2 = fmtx_read_reg(0x13);
    uint8_t reg3 = fmtx_read_reg(0x02);

    rfgain &= 0x0F;
    reg0_1 = (reg0_1 & 0x3F) | (rfgain << 6);

    if (rfgain & 0x04) reg2 |= 0x80; else reg2 &= ~0x80;
    if (rfgain & 0x08) reg3 |= 0x40; else reg3 &= ~0x40;

    fmtx_write_reg(0x01, reg0_1);
    fmtx_write_reg(0x13, reg2);
    fmtx_write_reg(0x02, reg3);
}

void fmtx_set_alc(uint8_t sta) {
    uint8_t reg = fmtx_read_reg(0x04);
    if (sta) reg |= 0x80; else reg &= ~0x80;
    fmtx_write_reg(0x04, reg);
}

void fmtx_pa_external() {
    uint8_t reg = fmtx_read_reg(0x13);
    while (!(fmtx_read_reg(0x0F) & 0x10));
    reg |= 0x04;
    fmtx_write_reg(0x13, reg);
}

void fmtx_set_sl() {
    uint8_t reg;

    reg = fmtx_read_reg(0x12);
    fmtx_write_reg(0x12, (reg & 0x81) | 0x7E);

    reg = fmtx_read_reg(0x14);
    fmtx_write_reg(0x14, (reg & 0x02) | 0xDD);

    reg = fmtx_read_reg(0x16);
    fmtx_write_reg(0x16, (reg & 0xF8) | 0x07);

    reg = fmtx_read_reg(0x12);
    fmtx_write_reg(0x12, reg & 0x7F);
}

void fmtx_set_phcnst(country_type country) {
    uint8_t reg = fmtx_read_reg(0x02);
    switch (country) {
        case USA:
        case JAPAN: reg &= ~0x01; break;
        case EUROPE:
        case AUSTRALIA:
        case CHINA: reg |= 0x01; break;
        default: break;
    }
    fmtx_write_reg(0x02, reg);
}

void fmtx_set_au_enhance() {
    uint8_t reg = fmtx_read_reg(0x17);
    fmtx_write_reg(0x17, reg | 0x20);
}

void fmtx_set_xtal() {
    uint8_t reg = fmtx_read_reg(0x1E);
    fmtx_write_reg(0x1E, reg | 0x40);
}

// ------------------------- FM Init -------------------------------
void fmtx_init(float freq, country_type country) {
    Serial.println("FMTX Initializing...");
    i2c_init();
    Serial.println("FMTX Initialized");

    Serial.println("FMTX setting frequency...");
    fmtx_set_freq(freq);
    Serial.println("FMTX frequency set.");

    fmtx_set_rfgain(15);
    Serial.println("FMTX RF gain set.");
    fmtx_set_pga(PGA_12DB);
    Serial.println("FMTX PGA set.");
    fmtx_set_phcnst(country);
    Serial.println("FMTX channel spacing set.");
    fmtx_set_xtal();
    Serial.println("FMTX crystal oscillator enabled.");
    fmtx_set_sl();
    fmtx_set_au_enhance();
    fmtx_set_alc(1);

    // Enable audio input
    uint8_t reg10 = fmtx_read_reg(0x10);
    fmtx_write_reg(0x10, reg10 | 0x80);

    Serial.println("FMTX All Done.");
}
