#include "oled_display.h"
#include "config.h"
#include <Wire.h>
#include <string.h>

bool OledDisplay::begin() {
    Wire.begin(CB_PIN_I2C_SDA, CB_PIN_I2C_SCL);

    static const uint8_t initSequence[] = {
        0xAE,
        0xD5, 0x80,
        0xA8, 0x3F,
        0xD3, 0x00,
        0x40,
        0x8D, 0x14,
        0x20, 0x00,
        0xA1,
        0xC8,
        0xDA, 0x12,
        0x81, 0xCF,
        0xA4,
        0xA6,
        0xAF
    };
    for (uint8_t c : initSequence) command(c);

    ready_ = true;
    clear();
    show();
    return ready_;
}

void OledDisplay::command(uint8_t c) {
    Wire.beginTransmission(CB_OLED_ADDR);
    Wire.write(0x00);
    Wire.write(c);
    Wire.endTransmission();
}

void OledDisplay::setPixel(uint8_t x, uint8_t y, bool on) {
    if (x >= CB_OLED_WIDTH || y >= CB_OLED_HEIGHT) return;
    uint8_t page = y >> 3;
    uint8_t bit = y & 0x07;
    uint16_t idx = x + static_cast<uint16_t>(page) * CB_OLED_WIDTH;
    if (on) buffer_[idx] |= static_cast<uint8_t>(1 << bit);
    else    buffer_[idx] &= static_cast<uint8_t>(~(1 << bit));
}

void OledDisplay::clear() {
    memset(buffer_, 0, sizeof(buffer_));
}

void OledDisplay::fillRect(uint8_t x, uint8_t y, uint8_t w, uint8_t h, bool on) {
    for (uint8_t yy = 0; yy < h; ++yy) {
        for (uint8_t xx = 0; xx < w; ++xx) {
            setPixel(x + xx, y + yy, on);
        }
    }
}

const uint8_t* OledDisplay::glyph(char c) {
    static const uint8_t G_SPACE[5]  = {0x00, 0x00, 0x00, 0x00, 0x00};
    static const uint8_t G_0[5] = {0x3E, 0x51, 0x49, 0x45, 0x3E};
    static const uint8_t G_1[5] = {0x00, 0x42, 0x7F, 0x40, 0x00};
    static const uint8_t G_2[5] = {0x42, 0x61, 0x51, 0x49, 0x46};
    static const uint8_t G_3[5] = {0x21, 0x41, 0x45, 0x4B, 0x31};
    static const uint8_t G_4[5] = {0x18, 0x14, 0x12, 0x7F, 0x10};
    static const uint8_t G_5[5] = {0x2F, 0x49, 0x49, 0x49, 0x31};
    static const uint8_t G_6[5] = {0x3E, 0x49, 0x49, 0x49, 0x32};
    static const uint8_t G_7[5] = {0x01, 0x71, 0x09, 0x05, 0x03};
    static const uint8_t G_8[5] = {0x36, 0x49, 0x49, 0x49, 0x36};
    static const uint8_t G_9[5] = {0x06, 0x49, 0x49, 0x29, 0x1E};
    static const uint8_t G_A[5] = {0x7E, 0x11, 0x11, 0x11, 0x7E};
    static const uint8_t G_B[5] = {0x7F, 0x49, 0x49, 0x49, 0x36};
    static const uint8_t G_C[5] = {0x3E, 0x41, 0x41, 0x41, 0x22};
    static const uint8_t G_D[5] = {0x7F, 0x41, 0x41, 0x41, 0x3E};
    static const uint8_t G_E[5] = {0x7F, 0x49, 0x49, 0x49, 0x41};
    static const uint8_t G_F[5] = {0x7F, 0x09, 0x09, 0x09, 0x01};
    static const uint8_t G_G[5] = {0x3E, 0x41, 0x49, 0x49, 0x7A};
    static const uint8_t G_H[5] = {0x7F, 0x08, 0x08, 0x08, 0x7F};
    static const uint8_t G_I[5] = {0x00, 0x41, 0x7F, 0x41, 0x00};
    static const uint8_t G_J[5] = {0x20, 0x40, 0x41, 0x3F, 0x00};
    static const uint8_t G_K[5] = {0x7F, 0x08, 0x14, 0x22, 0x41};
    static const uint8_t G_L[5] = {0x7F, 0x40, 0x40, 0x40, 0x40};
    static const uint8_t G_M[5] = {0x7F, 0x02, 0x0C, 0x02, 0x7F};
    static const uint8_t G_N[5] = {0x7F, 0x04, 0x08, 0x10, 0x7F};
    static const uint8_t G_O[5] = {0x3E, 0x41, 0x41, 0x41, 0x3E};
    static const uint8_t G_P[5] = {0x7F, 0x09, 0x09, 0x09, 0x06};
    static const uint8_t G_Q[5] = {0x3E, 0x41, 0x51, 0x21, 0x5E};
    static const uint8_t G_R[5] = {0x7F, 0x09, 0x19, 0x29, 0x46};
    static const uint8_t G_S[5] = {0x46, 0x49, 0x49, 0x49, 0x31};
    static const uint8_t G_T[5] = {0x01, 0x01, 0x7F, 0x01, 0x01};
    static const uint8_t G_U[5] = {0x3F, 0x40, 0x40, 0x40, 0x3F};
    static const uint8_t G_V[5] = {0x1F, 0x20, 0x40, 0x20, 0x1F};
    static const uint8_t G_W[5] = {0x3F, 0x40, 0x38, 0x40, 0x3F};
    static const uint8_t G_X[5] = {0x63, 0x14, 0x08, 0x14, 0x63};
    static const uint8_t G_Y[5] = {0x07, 0x08, 0x70, 0x08, 0x07};
    static const uint8_t G_Z[5] = {0x61, 0x51, 0x49, 0x45, 0x43};
    static const uint8_t G_DOT[5]    = {0x00, 0x60, 0x60, 0x00, 0x00};
    static const uint8_t G_COLON[5]  = {0x00, 0x36, 0x36, 0x00, 0x00};
    static const uint8_t G_DASH[5]    = {0x08, 0x08, 0x08, 0x08, 0x08};
    static const uint8_t G_SLASH[5]   = {0x20, 0x10, 0x08, 0x04, 0x02};
    static const uint8_t G_EXCL[5]    = {0x00, 0x00, 0x5F, 0x00, 0x00};
    static const uint8_t G_PLUS[5]    = {0x08, 0x08, 0x3E, 0x08, 0x08};

    switch (c) {
        case ' ': return G_SPACE;
        case '0': return G_0; case '1': return G_1; case '2': return G_2;
        case '3': return G_3; case '4': return G_4; case '5': return G_5;
        case '6': return G_6; case '7': return G_7; case '8': return G_8;
        case '9': return G_9;
        case 'A': return G_A; case 'B': return G_B; case 'C': return G_C;
        case 'D': return G_D; case 'E': return G_E; case 'F': return G_F;
        case 'G': return G_G; case 'H': return G_H; case 'I': return G_I;
        case 'J': return G_J; case 'K': return G_K; case 'L': return G_L;
        case 'M': return G_M; case 'N': return G_N; case 'O': return G_O;
        case 'P': return G_P; case 'Q': return G_Q; case 'R': return G_R;
        case 'S': return G_S; case 'T': return G_T; case 'U': return G_U;
        case 'V': return G_V; case 'W': return G_W; case 'X': return G_X;
        case 'Y': return G_Y; case 'Z': return G_Z;
        case '.': return G_DOT;   case ':': return G_COLON;
        case '-': return G_DASH;  case '/': return G_SLASH;
        case '!': return G_EXCL;  case '+': return G_PLUS;
        default:  return G_SPACE;
    }
}

void OledDisplay::drawText(uint8_t x, uint8_t y, const String& text) {
    for (size_t i = 0; i < text.length(); ++i) {
        char c = text[i];
        if (c >= 'a' && c <= 'z') c = static_cast<char>(c - 'a' + 'A');
        const uint8_t* g = glyph(c);
        for (uint8_t col = 0; col < 5; ++col) {
            uint8_t bits = g[col];
            for (uint8_t row = 0; row < 7; ++row) {
                if (bits & (1 << row)) setPixel(x + col, y + row, true);
            }
        }
        x += 6;
        if (x >= CB_OLED_WIDTH) break;
    }
}

void OledDisplay::drawText(uint8_t x, uint8_t y, const char* text) {
    drawText(x, y, String(text));
}

void OledDisplay::show() {
    if (!ready_) return;
    command(0x21);
    command(0x00);
    command(CB_OLED_WIDTH - 1);
    command(0x22);
    command(0x00);
    command(7);

    Wire.beginTransmission(CB_OLED_ADDR);
    Wire.write(0x40);
    Wire.write(buffer_, sizeof(buffer_));
    Wire.endTransmission();
}
