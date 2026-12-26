#include "oled_panel.h"
#include "config.h"
#include <Wire.h>
#include <string.h>
#include <stdio.h>

bool OledPanel::begin() {
  Wire.begin(PD_PIN_I2C_SDA, PD_PIN_I2C_SCL);

  static const uint8_t initSequence[] = {
    0xAE,             // display off
    0xD5, 0x80,      // clock divide ratio
    0xA8, 0x3F,      // multiplex ratio (64 lines)
    0xD3, 0x00,      // display offset
    0x40,             // start line
    0x8D, 0x14,      // charge pump enable
    0x20, 0x00,      // horizontal addressing mode
    0xA1,             // segment remap
    0xC8,             // COM scan direction
    0xDA, 0x12,      // COM pin configuration (128x64)
    0x81, 0xCF,      // contrast
    0xA4,             // output follows RAM
    0xA6,             // normal (non-inverted) display
    0xAF              // display on
  };
  for (uint8_t c : initSequence) command(c);

  ready_ = true;
  clear();
  show();
  return ready_;
}

void OledPanel::command(uint8_t c) {
  Wire.beginTransmission(PD_OLED_ADDR);
  Wire.write(0x00);
  Wire.write(c);
  Wire.endTransmission();
}

void OledPanel::setPixel(uint8_t x, uint8_t y, bool on) {
  if (x >= PD_OLED_WIDTH || y >= PD_OLED_HEIGHT) return;
  uint8_t page = y >> 3;
  uint8_t bit  = y & 0x07;
  uint16_t idx = x + static_cast<uint16_t>(page) * PD_OLED_WIDTH;
  if (on) buffer_[idx] |= static_cast<uint8_t>(1 << bit);
  else    buffer_[idx] &= static_cast<uint8_t>(~(1 << bit));
}

void OledPanel::clear() {
  memset(buffer_, 0, sizeof(buffer_));
}

void OledPanel::fillRect(uint8_t x, uint8_t y, uint8_t w, uint8_t h, bool on) {
  for (uint8_t yy = 0; yy < h; ++yy) {
    for (uint8_t xx = 0; xx < w; ++xx) {
      setPixel(x + xx, y + yy, on);
    }
  }
}

void OledPanel::show() {
  if (!ready_) return;
  command(0x21);                       // column address range
  command(0x00);
  command(PD_OLED_WIDTH - 1);
  command(0x22);                       // page address range
  command(0x00);
  command(7);

  Wire.beginTransmission(PD_OLED_ADDR);
  Wire.write(0x40);
  Wire.write(buffer_, sizeof(buffer_));
  Wire.endTransmission();
}

const uint8_t* OledPanel::glyph(char c) {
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
  static const uint8_t G_COLON[5] = {0x00, 0x36, 0x36, 0x00, 0x00};
  static const uint8_t G_SLASH[5] = {0x20, 0x10, 0x08, 0x04, 0x02};
  static const uint8_t G_DOT[5]   = {0x00, 0x60, 0x60, 0x00, 0x00};
  static const uint8_t G_DASH[5]  = {0x08, 0x08, 0x08, 0x08, 0x08};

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
    case ':': return G_COLON; case '/': return G_SLASH;
    case '.': return G_DOT;   case '-': return G_DASH;
    default:  return G_SPACE;
  }
}

void OledPanel::drawText(uint8_t x, uint8_t y, const char* text) {
  for (size_t i = 0; text[i] != '\0'; ++i) {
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
    if (x >= PD_OLED_WIDTH) break;
  }
}

void OledPanel::render(const OccupancyTracker& tracker, uint8_t page) {
  clear();

  fillRect(0, 0, PD_OLED_WIDTH, 9, true);   // header strip
  drawText(4, 13, "PRESENCEDESK");

  char line[32];

  if (page == 0) {
    drawText(4, 25, tracker.occupied() ? "PRESENT" : "AWAY");

    uint32_t dwellSec = tracker.dwellSeconds();
    uint32_t dwMin  = dwellSec / 60U;
    uint32_t dwSec  = dwellSec % 60U;
    snprintf(line, sizeof(line), "DWEL %02u:%02u",
             static_cast<unsigned>(dwMin), static_cast<unsigned>(dwSec));
    drawText(4, 37, line);

    uint32_t level = dwellSec > PD_BAR_SESSION_LIMIT_S
                         ? PD_BAR_SESSION_LIMIT_S : dwellSec;
    uint8_t barW = static_cast<uint8_t>(
        120U * level / PD_BAR_SESSION_LIMIT_S);
    fillRect(4, 49, 120, 8, false);
    fillRect(4, 49, barW, 8, true);

    drawText(108, 58, "1/2");
  } else {
    snprintf(line, sizeof(line), "EVENTS %u",
             static_cast<unsigned>(tracker.eventCount()));
    drawText(4, 25, line);

    uint32_t totalSec = tracker.totalDwellSeconds();
    uint32_t th = totalSec / 3600U;
    uint32_t tm = (totalSec % 3600U) / 60U;
    uint32_t ts = totalSec % 60U;
    snprintf(line, sizeof(line), "TOTAL %02u:%02u:%02u",
             static_cast<unsigned>(th), static_cast<unsigned>(tm),
             static_cast<unsigned>(ts));
    drawText(4, 37, line);

    drawText(4, 49, "SAVED TO NVS");
    drawText(108, 58, "2/2");
  }

  show();
}
