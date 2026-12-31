#ifndef RusFont_h
#define RusFont_h

#include <Adafruit_GFX.h>

// Заготовка шрифта.
// Сюда вставляется сгенерированный Adafruit GFX font.
// (Нужен полный массив Bitmap/Glyph для настоящей кириллицы)

const uint8_t RusFontBitmaps[] PROGMEM = {
  0x00
};

const GFXglyph RusFontGlyphs[] PROGMEM = {
  {0,1,1,4,0,-1}
};

const GFXfont RusFont PROGMEM = {
  (uint8_t *)RusFontBitmaps,
  (GFXglyph *)RusFontGlyphs,
  0x20,
  0x7E,
  1
};

#endif
