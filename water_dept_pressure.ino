/*
Time-series water pressure until 1000m

***
imulates a dive from 0 m to 1000 m depth.
Calculates water pressure using:
P=P0+ρgh
P=P0​+ρgh
Plots pressure over time as a scrolling graph.
Displays current depth and pressure (in kPa) on screen.
Clears the screen when the graph reaches the edge.
***

OLED wire connecction
 Wiring: I2C OLED
OLED Pin	Arduino Uno / Mega
VCC	5V
GND	GND
SDA	A4 (Uno) / 20 (Mega)
SCL	A5 (Uno) / 21 (Mega)
*/

#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

// Constants
const float P0 = 101.325;       // Surface pressure in kPa
const float rho = 1000.0;       // Water density in kg/m³
const float g = 9.81;           // Gravitational acceleration in m/s²
const float step = 10.0;        // Increase depth by 10 m per update
const float maxDepth = 1000.0;  // Max depth to simulate

int xPos = 0;
float depth = 0.0;
int lastDepthY = SCREEN_HEIGHT - 1;  // For time-series line continuity

// Label height reserved at top
const int labelHeight = 16;

void drawLabels() {
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(0, 0);
  display.println("Water Pressure vs Dept");
  display.setCursor(0, 10);
  display.println("P = P0 + rho * g * h");
}

void setup() {
  Serial.begin(9600);
  display.begin(SSD1306_SWITCHCAPVCC, 0x3C);
  display.clearDisplay();

  drawLabels();
  display.display();
  delay(2000); // Show label initially before graphing
}

void loop() {
  // Simulate diving
  depth += step;
  if (depth > maxDepth) {
    depth = 0.0;
    xPos = 0;
    lastDepthY = SCREEN_HEIGHT - 1;
  }

  // Calculate pressure in kPa
  float pressure = P0 + (rho * g * depth) / 1000.0;

  // Print to Serial
  Serial.print("Depth: ");
  Serial.print(depth, 0);
  Serial.print(" m | Pressure: ");
  Serial.print(pressure, 1);
  Serial.println(" kPa");

  // Clear display each loop
  display.clearDisplay();

  // Redraw label every loop
  drawLabels();

  // ---- Draw Thermometer Bar for Pressure (Right side: x=120 to 127, below label) ----
  int pressureHeight = mapFloat(pressure, P0, 10000.0, 0, SCREEN_HEIGHT - labelHeight);
  pressureHeight = constrain(pressureHeight, 0, SCREEN_HEIGHT - labelHeight);
  display.fillRect(SCREEN_WIDTH - 8, SCREEN_HEIGHT - pressureHeight, 6, pressureHeight, SSD1306_WHITE);

  // ---- Draw Depth Time-Series Line (Left side: x=0 to 119, below label) ----
  int depthY = mapFloat(depth, 0, maxDepth, SCREEN_HEIGHT - 1, labelHeight);
  depthY = constrain(depthY, labelHeight, SCREEN_HEIGHT - 1);

  if (xPos < SCREEN_WIDTH - 10) {  // Leave margin for pressure bar
    display.drawLine(xPos, lastDepthY, xPos + 1, depthY, SSD1306_WHITE);
    xPos++;
    lastDepthY = depthY;
  } else {
    xPos = 0;
    lastDepthY = SCREEN_HEIGHT - 1;
  }

  // ---- Draw numeric values ----
  display.setTextSize(1);
  display.setCursor(0, 22);
  display.print("Depth: ");
  display.print(depth, 0);  // integer meters
  display.print(" m");

  display.setCursor(80, 22);
  display.print("P: ");
  display.print(pressure, 1);  // 1 decimal place kPa
  display.print(" kPa");

  display.display();
  delay(300);
}

// Helper: maps float to screen coordinate range
int mapFloat(float x, float in_min, float in_max, float out_min, int out_max) {
  return (int)((x - in_min) * (out_max - out_min) / (in_max - in_min) + out_min);
}
