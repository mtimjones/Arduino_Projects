#include <Adafruit_GFX.h>
#include <Adafruit_ST7789.h>

#define LCD_MOSI 23
#define LCD_SCLK 18
#define LCD_CS   15
#define LCD_DC    2
#define LCD_RST   4
#define LCD_BLK  32
Adafruit_ST7789 lcd = Adafruit_ST7789(LCD_CS, LCD_DC, LCD_RST);

void setup() {
  // put your setup code here, to run once:
  lcd.init(lcd.width(),lcd.height());
  lcd.fillScreen(ST77XX_BLACK);
}

void loop() {
  uint32_t x = random() % lcd.height();
  uint32_t y = random() % lcd.width();
  uint32_t color = random() % 0xffff;

  // put your main code here, to run repeatedly:
  lcd.drawPixel(x, y, color);
  //lcd.setTextSize(0);
  //lcd.print("Hello, Tim\n");
  //delay(10000);
}
