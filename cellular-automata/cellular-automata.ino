#include <Adafruit_GFX.h>
#include <Adafruit_ST7789.h>

#define LCD_MOSI 23
#define LCD_SCLK 18
#define LCD_CS   15
#define LCD_DC    2
#define LCD_RST   4
#define LCD_BLK  32
Adafruit_ST7789 display = Adafruit_ST7789(LCD_CS, LCD_DC, LCD_RST);

// -----------------------------------------------------------------------------
// Configuration
// -----------------------------------------------------------------------------

static int const GRID_W = 120;
static int const GRID_H = 260;

// If your display is larger, each cell can be drawn as a block of pixels.
// For true pixel-per-cell, keep CELL_SIZE = 1.
static const int CELL_SIZE = 4;

// Colors for color displays. For monochrome displays, use 1 and 0.
static const uint16_t ALIVE_COLOR = 0xFFFF; // white
static const uint16_t DEAD_COLOR  = 0x0000; // black

// Milliseconds between generations
static const unsigned long STEP_DELAY_MS = 60;

// -----------------------------------------------------------------------------
// State buffers
// -----------------------------------------------------------------------------

uint8_t currentGrid[GRID_H][GRID_W];
uint8_t nextGrid[GRID_H][GRID_W];

unsigned long lastStep = 0;

// -----------------------------------------------------------------------------
// Utility
// -----------------------------------------------------------------------------

int wrapX(int x) {
  if (x < 0) return GRID_W - 1;
  if (x >= GRID_W) return 0;
  return x;
}

int wrapY(int y) {
  if (y < 0) return GRID_H - 1;
  if (y >= GRID_H) return 0;
  return y;
}

int countNeighbors(int x, int y) {
  int count = 0;

  for (int dy = -1; dy <= 1; dy++) {
    for (int dx = -1; dx <= 1; dx++) {
      if (dx == 0 && dy == 0) continue;

      int nx = wrapX(x + dx);
      int ny = wrapY(y + dy);

      count += currentGrid[ny][nx];
    }
  }

  return count;
}

// -----------------------------------------------------------------------------
// Initialization
// -----------------------------------------------------------------------------

void randomizeGrid() {
  for (int y = 0; y < GRID_H; y++) {
    for (int x = 0; x < GRID_W; x++) {
      currentGrid[y][x] = (random(100) < 30) ? 1 : 0; // 30% alive
      nextGrid[y][x] = 0;
    }
  }
}

// Optional: seed a glider
void seedGlider(int x, int y) {
  currentGrid[wrapY(y + 0)][wrapX(x + 1)] = 1;
  currentGrid[wrapY(y + 1)][wrapX(x + 2)] = 1;
  currentGrid[wrapY(y + 2)][wrapX(x + 0)] = 1;
  currentGrid[wrapY(y + 2)][wrapX(x + 1)] = 1;
  currentGrid[wrapY(y + 2)][wrapX(x + 2)] = 1;
}

void clearGrid() {
  for (int y = 0; y < GRID_H; y++) {
    for (int x = 0; x < GRID_W; x++) {
      currentGrid[y][x] = 0;
      nextGrid[y][x] = 0;
    }
  }
}

// -----------------------------------------------------------------------------
// Rendering
// -----------------------------------------------------------------------------

void drawCell(int x, int y, bool alive) {
  uint16_t color = alive ? ALIVE_COLOR : DEAD_COLOR;

  int px = x * CELL_SIZE;
  int py = y * CELL_SIZE;

  if (CELL_SIZE == 1) {
    display.drawPixel(px, py, color);
  } else {
    // Fill the logical cell with pixels using drawPixel()
    for (int yy = 0; yy < CELL_SIZE; yy++) {
      for (int xx = 0; xx < CELL_SIZE; xx++) {
        display.drawPixel(px + xx, py + yy, color);
      }
    }
  }
}

void drawGrid() {
  for (int y = 0; y < GRID_H; y++) {
    for (int x = 0; x < GRID_W; x++) {
      drawCell(x, y, currentGrid[y][x]);
    }
  }
}

// -----------------------------------------------------------------------------
// Simulation step
// -----------------------------------------------------------------------------

void stepSimulation() {
  int aliveCount = 0;

  for (int y = 0; y < GRID_H; y++) {
    for (int x = 0; x < GRID_W; x++) {
      int neighbors = countNeighbors(x, y);

      if (currentGrid[y][x]) {
        // Live cell
        nextGrid[y][x] = (neighbors == 2 || neighbors == 3) ? 1 : 0;
      } else {
        // Dead cell
        nextGrid[y][x] = (neighbors == 3) ? 1 : 0;
      }

      aliveCount += nextGrid[y][x];
    }
  }

  // Swap buffers
  for (int y = 0; y < GRID_H; y++) {
    for (int x = 0; x < GRID_W; x++) {
      currentGrid[y][x] = nextGrid[y][x];
    }
  }

  // If population dies out, restart
  if (aliveCount == 0) {
    randomizeGrid();
  }
}

// -----------------------------------------------------------------------------
// Arduino setup / loop
// -----------------------------------------------------------------------------

void setup() {
  Serial.begin(115200);
  randomSeed(analogRead(A0));

  display.init(GRID_W, GRID_H);

  // ---------------------------------------------------------------------------
  // Replace with your actual display initialization
  // ---------------------------------------------------------------------------
  // Example:
  // display.begin();
  // display.setRotation(1);
  // ---------------------------------------------------------------------------

  clearGrid();
  randomizeGrid();

  // Optional instead of random start:
  // clearGrid();
  // seedGlider(5, 5);

  drawGrid();
  lastStep = millis();
}

void loop() {
  unsigned long now = millis();

  if (now - lastStep >= STEP_DELAY_MS) {
    stepSimulation();
    drawGrid();
    lastStep = now;
  }
}