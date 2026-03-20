#include <Adafruit_GFX.h>
#include <Adafruit_ST7789.h>

#define LCD_MOSI 23
#define LCD_SCLK 18
#define LCD_CS   15
#define LCD_DC    2
#define LCD_RST   4
#define LCD_BLK  32
Adafruit_ST7789 g_lcd = Adafruit_ST7789(LCD_CS, LCD_DC, LCD_RST);

#define GRID_W 134 // g_lcd.width()
#define GRID_H 240 // g_lce.height()

uint32_t num_steps;

typedef struct coord {
  int16_t x;
  int16_t y;
};

typedef struct window {
  coord    walk;
  int16_t color;
  coord    topleft;
};

#define WIDTH    4
#define DEPTH    8

window windows[WIDTH][DEPTH];
int16_t g_pwidth, g_pdepth;

void drawBoxes()
{
  g_lcd.fillScreen(ST77XX_BLACK);

  g_pwidth = (GRID_W / WIDTH);
  g_pdepth = (GRID_H / DEPTH);

  for (int w = 0 ; w < WIDTH ; w++) {
    for (int d = 0 ; d < DEPTH ; d++) {
        windows[w][d].topleft.x = (w * g_pwidth);
        windows[w][d].topleft.y = (d * g_pdepth);
        windows[w][d].walk.x = windows[w][d].topleft.x + g_pwidth/2;
        windows[w][d].walk.y = windows[w][d].topleft.y + g_pdepth/2;
        windows[w][d].color = 100 + (w + d) * 1000;
        g_lcd.drawRect(
          windows[w][d].topleft.x,
          windows[w][d].topleft.y,
          g_pwidth,
          g_pdepth,
          ST77XX_WHITE
        );
    }
  }
}

void setup() {
  // put your setup code here, to run once:
  g_lcd.init(GRID_W,GRID_H);
  num_steps = 0;
}

void loop() {
  if (num_steps == 0) {
    delay(5000);
    num_steps = 250;
    drawBoxes();
  } else {
    for (int w = 0 ; w < WIDTH ; w++) {
      for (int d = 0 ; d < DEPTH ; d++) {
        // Random walk
        int16_t delta_x = (random() % 3) - 1;
        int16_t delta_y = (random() % 3) - 1;
        if ((windows[w][d].walk.x + delta_x < windows[w][d].topleft.x + g_pwidth) &&
            (windows[w][d].walk.x + delta_x > windows[w][d].topleft.x) &&
            (windows[w][d].walk.y + delta_y < windows[w][d].topleft.y + g_pdepth) &&
            (windows[w][d].walk.y + delta_y > windows[w][d].topleft.y)) {
            windows[w][d].walk.x += delta_x;
            windows[w][d].walk.y += delta_y;
            g_lcd.drawPixel(windows[w][d].walk.x, windows[w][d].walk.y, windows[w][d].color);
        }
      }
    }
    num_steps--;
    delay(25);
  }
}
