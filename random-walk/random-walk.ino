#include <Adafruit_GFX.h>
#include <Adafruit_ST7789.h>

#define LCD_MOSI 23
#define LCD_SCLK 18
#define LCD_CS   15
#define LCD_DC    2
#define LCD_RST   4
#define LCD_BLK  32
Adafruit_ST7789 lcd = Adafruit_ST7789(LCD_CS, LCD_DC, LCD_RST);

int num_steps = 0;

typedef struct walk {
  uint16_t x;
  uint16_t y;
};

walk walks[3];

void setup() {
  // put your setup code here, to run once:
  lcd.init(lcd.width(),lcd.height());
}

void loop() {

  if (num_steps == 0) {
    delay(5000);
    num_steps = 5000;
    walks[0].x = lcd.width() / 2;
    walks[0].y = lcd.height() * 0.25;
    walks[1].x = lcd.width() / 2;
    walks[1].y = lcd.height() / 2;
    walks[2].x = lcd.width() / 2;
    walks[2].y = lcd.height() * 0.75;
    lcd.fillScreen(ST77XX_BLACK);
  } else {
    for (int i = 0 ; i < 3 ; i++) {
      walks[i].x = walks[i].x + (random() % 3) - 1;
      walks[i].y = walks[i].y + (random() % 3) - 1;
    }
    num_steps--;
    delay(10);
  }

  // put your main code here, to run repeatedly:
  lcd.drawPixel(walks[0].x, walks[0].y, ST77XX_BLUE);
  lcd.drawPixel(walks[1].x, walks[1].y, ST77XX_YELLOW);
  lcd.drawPixel(walks[2].x, walks[2].y, ST77XX_GREEN);

  //lcd.setTextSize(0);
  //lcd.print("Hello, Tim\n");
  //delay(10000);
}
