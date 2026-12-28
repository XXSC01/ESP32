#include "oled_display.h"
#include "config.h"

namespace {

// Built-in 5x7 glyph set. Each glyph is five column bytes; bit 0 is the top
// row. Only the characters rendered by this project are included.
const uint8_t G_SPACE[5] = {0x00, 0x00, 0x00, 0x00, 0x00};
const uint8_t G_0[5] = {0x3E, 0x51, 0x49, 0x45, 0x3E};
const uint8_t G_1[5] = {0x00, 0x42, 0x7F, 0x40, 0x00};
const uint8_t G_2[5] = {0x42, 0x61, 0x51, 0x49, 0x46};
const uint8_t G_3[5] = {0x21, 0x41, 0x45, 0x4B, 0x31};
const uint8_t G_4[5] = {0x18, 0x14, 0x12, 0x7F, 0x10};
const uint8_t G_5[5] = {0x27, 0x45, 0x45, 0x45, 0x39};
const uint8_t G_6[5] = {0x3C, 0x4A, 0x49, 0x49, 0x30};
const uint8_t G_7[5] = {0x01, 0x71, 0x09, 0x05, 0x03};
const uint8_t G_8[5] = {0x36, 0x49, 0x49, 0x49, 0x36};
const uint8_t G_9[5] = {0x06, 0x49, 0x49, 0x29, 0x1E};

const uint8_t G_A[5] = {0x7E, 0x11, 0x11, 0x11, 0x7E};
const uint8_t G_C[5] = {0x3E, 0x41, 0x41, 0x41, 0x22};
const uint8_t G_D[5] = {0x7F, 0x41, 0x41, 0x22, 0x1C};
const uint8_t G_E[5] = {0x7F, 0x49, 0x49, 0x49, 0x41};
const uint8_t G_F[5] = {0x7F, 0x09, 0x09, 0x09, 0x01};
const uint8_t G_G[5] = {0x3E, 0x41, 0x49, 0x49, 0x7A};
const uint8_t G_H[5] = {0x7F, 0x08, 0x08, 0x08, 0x7F};
const uint8_t G_I[5] = {0x00, 0x41, 0x7F, 0x41, 0x00};
const uint8_t G_L[5] = {0x7F, 0x40, 0x40, 0x40, 0x40};
const uint8_t G_M[5] = {0x7F, 0x02, 0x0C, 0x02, 0x7F};
const uint8_t G_N[5] = {0x7F, 0x04, 0x08, 0x10, 0x7F};
const uint8_t G_O[5] = {0x3E, 0x41, 0x41, 0x41, 0x3E};
const uint8_t G_P[5] = {0x7F, 0x09, 0x09, 0x09, 0x06};
const uint8_t G_R[5] = {0x7F, 0x09, 0x19, 0x29, 0x46};
const uint8_t G_S[5] = {0x46, 0x49, 0x49, 0x49, 0x31};
const uint8_t G_T[5] = {0x01, 0x01, 0x7F, 0x01, 0x01};
const uint8_t G_U[5] = {0x3F, 0x40, 0x40, 0x40, 0x3F};
const uint8_t G_V[5] = {0x1F, 0x20, 0x40, 0x20, 0x1F};
const uint8_t G_W[5] = {0x3F, 0x40, 0x38, 0x40, 0x3F};
const uint8_t G_Y[5] = {0x07, 0x08, 0x70, 0x08, 0x07};

const uint8_t G_MINUS[5] = {0x00, 0x00, 0x7F, 0x00, 0x00};
const uint8_t G_DOT[5] = {0x00, 0x00, 0x00, 0x00, 0x60};
const uint8_t G_COLON[5] = {0x00, 0x36, 0x36, 0x00, 0x00};
const uint8_t G_PERCENT[5] = {0x63, 0x13, 0x08, 0x64, 0x63};

} // namespace

const uint8_t *OledDisplay::glyphFor(char c) {
    switch (c) {
        case ' ': return G_SPACE;
        case '0': return G_0; case '1': return G_1; case '2': return G_2;
        case '3': return G_3; case '4': return G_4; case '5': return G_5;
        case '6': return G_6; case '7': return G_7; case '8': return G_8;
        case '9': return G_9;
        case 'A': return G_A; case 'C': return G_C; case 'D': return G_D;
        case 'E': return G_E; case 'F': return G_F; case 'G': return G_G;
        case 'H': return G_H; case 'I': return G_I; case 'L': return G_L;
        case 'M': return G_M; case 'N': return G_N; case 'O': return G_O;
        case 'P': return G_P; case 'R': return G_R; case 'S': return G_S;
        case 'T': return G_T; case 'U': return G_U; case 'V': return G_V;
        case 'W': return G_W; case 'Y': return G_Y;
        case '-': return G_MINUS; case '.': return G_DOT;
        case ':': return G_COLON; case '%': return G_PERCENT;
        default: return G_SPACE;
    }
}

void OledDisplay::begin(TwoWire &wire) {
    _wire = &wire;
    _wire->begin(OLED_SDA_PIN, OLED_SCL_PIN);
    _wire->setClock(100000);

    command(0xAE); // display off
    command(0x20); command(0x00); // horizontal addressing mode
    command(0xC8);                // COM scan direction
    command(0xA1);                // segment remap
    command(0xA8); command(0x3F); // multiplex ratio 1/64
    command(0xD3); command(0x00); // display offset 0
    command(0xD5); command(0x80); // clock divide
    command(0xD9); command(0xF1); // pre-charge period
    command(0xDA); command(0x12); // COM pins configuration
    command(0xDB); command(0x30); // VCOMH deselect level
    command(0x8D); command(0x14); // charge pump enable
    command(0xA4);                // resume RAM content
    command(0xA6);                // normal display (not inverted)
    command(0xAF);                // display on

    clear();
    flush();
}

void OledDisplay::command(uint8_t cmd) {
    _wire->beginTransmission(OLED_I2C_ADDR);
    _wire->write(0x00);
    _wire->write(cmd);
    _wire->endTransmission();
}

void OledDisplay::clear() {
    memset(_buffer, 0, sizeof(_buffer));
}

void OledDisplay::setPixel(uint8_t x, uint8_t y, bool on) {
    if (x >= WIDTH || y >= HEIGHT) return;
    const uint8_t page = y / 8;
    const uint8_t bit = (uint8_t)(1 << (y % 8));
    if (on) _buffer[page * WIDTH + x] |= bit;
    else    _buffer[page * WIDTH + x] &= (uint8_t)~bit;
}

uint8_t OledDisplay::textWidth(const char *text) const {
    uint8_t w = 0;
    for (const char *p = text; *p; ++p) w += 6;
    return w;
}

void OledDisplay::drawText(uint8_t x, uint8_t y, const char *text) {
    uint8_t cursor = x;
    for (const char *p = text; *p; ++p) {
        const uint8_t *glyph = glyphFor(*p);
        for (uint8_t col = 0; col < 5; ++col) {
            const uint8_t bits = glyph[col];
            for (uint8_t row = 0; row < 7; ++row) {
                if (bits & (1 << row)) setPixel((uint8_t)(cursor + col),
                                               (uint8_t)(y + row), true);
            }
        }
        cursor = (uint8_t)(cursor + 6);
    }
}

void OledDisplay::drawBar(uint8_t x, uint8_t y, uint8_t w, uint8_t h,
                          float level, float peak) {
    if (w < 4 || h < 3) return;

    // Border rectangle.
    for (uint8_t i = 0; i < w; ++i) {
        setPixel(x + i, y, true);
        setPixel(x + i, (uint8_t)(y + h - 1), true);
    }
    for (uint8_t i = 0; i < h; ++i) {
        setPixel(x, y + i, true);
        setPixel((uint8_t)(x + w - 1), y + i, true);
    }

    float lvl = level;
    if (lvl < 0.0f) lvl = 0.0f;
    if (lvl > 1.0f) lvl = 1.0f;
    float pk = peak;
    if (pk < 0.0f) pk = 0.0f;
    if (pk > 1.0f) pk = 1.0f;

    const uint8_t innerW = (uint8_t)(w - 2);
    const uint8_t filled = (uint8_t)(lvl * innerW);
    for (uint8_t col = 0; col < filled; ++col) {
        for (uint8_t row = 1; row < (h - 1); ++row) {
            setPixel((uint8_t)(x + 1 + col), (uint8_t)(y + row), true);
        }
    }

    // Peak marker: one vertical tick near the held peak position.
    const uint8_t peakX = (uint8_t)(x + 1 + (uint8_t)(pk * innerW));
    for (uint8_t row = 0; row < h; ++row) {
        setPixel(peakX, (uint8_t)(y + row), true);
    }
}

void OledDisplay::flush() {
    for (uint8_t page = 0; page < HEIGHT / 8; ++page) {
        command((uint8_t)(0xB0 | page));
        command(0x00);
        command(0x10);
        _wire->beginTransmission(OLED_I2C_ADDR);
        _wire->write(0x40);
        _wire->write(&_buffer[page * WIDTH], WIDTH);
        _wire->endTransmission();
    }
}
