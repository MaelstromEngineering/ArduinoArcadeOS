#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SH110X.h>
#include <string.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 128

Adafruit_SH1107 display = Adafruit_SH1107(128, 128, &Wire);

// ================= PINS =================
#define PIN_FIRE  2
#define PIN_UP    3
#define PIN_DOWN  4
#define PIN_LEFT  5
#define PIN_RIGHT 6
#define PIN_POT   A0

// ================= SYSTEM STATES =================
enum SystemState {
  STATE_BOOT,
  STATE_MENU,
  STATE_GAME
};

SystemState systemState = STATE_BOOT;

// ================= GAME STRUCT =================
typedef void (*GameInit)();
typedef void (*GameLoop)();

struct Game {
  const char* name;
  GameInit init;
  GameLoop loop;
};

// ================= GAME PLACEHOLDERS =================
void game1Init(); void game1Loop();
void game2Init(); void game2Loop();
void game3Init(); void game3Loop();
void game4Init(); void game4Loop();
void game5Init(); void game5Loop();

// ================= GAME REGISTRY =================
Game games[] = {
  {"Game 1", game1Init, game1Loop},
  {"Game 2", game2Init, game2Loop},
  {"Game 3", game3Init, game3Loop},
  {"Game 4", game4Init, game4Loop},
  {"Game 5", game5Init, game5Loop}
};

const int gameCount = sizeof(games) / sizeof(games[0]);

// ================= PAGINATION STRUCTURE =================
#define MAX_PAGES 10

int pageStartIndex[MAX_PAGES];
int pageItemCount[MAX_PAGES];
int totalPages = 0;

int currentPage = 0;
int selectedIndexOnPage = 0;

// ================= TITLE =================
void drawTitle(int y) {
  display.setTextSize(2);
  display.setTextColor(SH110X_WHITE);
  display.setCursor(10, y);
  display.print("Arduino");
  display.setCursor(10, y + 20);
  display.print("Arcade");
}

// ================= BOOT =================
float titleY = 60;
float targetY = 5;
bool bootComplete = false;
unsigned long lastBootAnim = 0;

void bootLoop() {

  display.clearDisplay();

  if (!bootComplete && millis() - lastBootAnim > 16) {
    lastBootAnim = millis();
    titleY += (targetY - titleY) * 0.20;

    if (abs(titleY - targetY) < 0.5) {
      titleY = targetY;
      bootComplete = true;
      systemState = STATE_MENU;
    }
  }

  drawTitle((int)titleY);
  display.display();
}

// ================= BUILD PAGES =================
void buildPages() {

  int startY = 50;
  int bottomLimit = 110;

  int y = startY;
  int page = 0;
  int index = 0;

  totalPages = 0;

  while (index < gameCount && page < MAX_PAGES) {

    pageStartIndex[page] = index;
    pageItemCount[page] = 0;

    y = startY;

    while (index < gameCount) {

      int lines = (strlen(games[index].name) / 16) + 1;
      int blockHeight = lines * 10 + 4;

      if (y + blockHeight > bottomLimit)
        break;

      y += blockHeight;
      index++;
      pageItemCount[page]++;
    }

    page++;
  }

  totalPages = page;
}

// ================= MENU DRAW =================
void drawMenu() {

  display.clearDisplay();
  drawTitle(5);
  display.setTextSize(1);

  int startY = 50;
  int y = startY;

  int startIndex = pageStartIndex[currentPage];
  int count = pageItemCount[currentPage];

  for (int i = 0; i < count; i++) {

    int actualIndex = startIndex + i;

    if (i == selectedIndexOnPage) {
      display.setCursor(5, y);
      display.print(">");
    }

    const char* name = games[actualIndex].name;
    int len = strlen(name);
    int charIndex = 0;
    int lines = (len / 16) + 1;

    for (int line = 0; line < lines; line++) {

      display.setCursor(line == 0 ? 15 : 20, y);

      for (int c = 0; c < 16 && charIndex < len; c++)
        display.print(name[charIndex++]);

      y += 10;
    }

    y += 4;
  }

  display.setCursor(40, 118);
  display.print("PAGE ");
  display.print(currentPage + 1);
  display.print("/");
  display.print(totalPages);

  display.display();
}

// ================= MENU LOOP =================
void menuLoop() {

  buildPages();

  if (digitalRead(PIN_UP) == LOW) {
    selectedIndexOnPage--;
    if (selectedIndexOnPage < 0)
      selectedIndexOnPage = pageItemCount[currentPage] - 1;
    delay(180);
  }

  if (digitalRead(PIN_DOWN) == LOW) {
    selectedIndexOnPage++;
    if (selectedIndexOnPage >= pageItemCount[currentPage])
      selectedIndexOnPage = 0;
    delay(180);
  }

  if (digitalRead(PIN_RIGHT) == LOW) {
    currentPage++;
    if (currentPage >= totalPages)
      currentPage = 0;
    selectedIndexOnPage = 0;
    delay(200);
  }

  if (digitalRead(PIN_LEFT) == LOW) {
    currentPage--;
    if (currentPage < 0)
      currentPage = totalPages - 1;
    selectedIndexOnPage = 0;
    delay(200);
  }

  if (digitalRead(PIN_FIRE) == LOW) {
    int actualIndex = pageStartIndex[currentPage] + selectedIndexOnPage;
    games[actualIndex].init();
    systemState = STATE_GAME;
    delay(200);
  }

  drawMenu();
}

// ================= RETURN TO MENU =================
unsigned long comboStart = 0;
bool comboActive = false;

void checkReturnToMenu() {

  if (digitalRead(PIN_LEFT) == LOW && digitalRead(PIN_RIGHT) == LOW) {
    if (!comboActive) {
      comboActive = true;
      comboStart = millis();
    }
    else if (millis() - comboStart > 3000) {
      systemState = STATE_MENU;
      comboActive = false;
    }
  }
  else {
    comboActive = false;
  }
}

// ================= PLACEHOLDER GAMES =================
void game1Init() {}
void game1Loop() { display.clearDisplay(); display.setCursor(30,60); display.print("GAME 1"); display.display(); checkReturnToMenu(); }

void game2Init() {}
void game2Loop() { display.clearDisplay(); display.setCursor(30,60); display.print("GAME 2"); display.display(); checkReturnToMenu(); }

void game3Init() {}
void game3Loop() { display.clearDisplay(); display.setCursor(30,60); display.print("GAME 3"); display.display(); checkReturnToMenu(); }

void game4Init() {}
void game4Loop() { display.clearDisplay(); display.setCursor(30,60); display.print("GAME 4"); display.display(); checkReturnToMenu(); }

void game5Init() {}
void game5Loop() { display.clearDisplay(); display.setCursor(30,60); display.print("GAME 5"); display.display(); checkReturnToMenu(); }

// ================= SETUP =================
void setup() {

  pinMode(PIN_FIRE, INPUT_PULLUP);
  pinMode(PIN_UP, INPUT_PULLUP);
  pinMode(PIN_DOWN, INPUT_PULLUP);
  pinMode(PIN_LEFT, INPUT_PULLUP);
  pinMode(PIN_RIGHT, INPUT_PULLUP);

  Wire.begin();

  if (!display.begin(0x3C, true)) {
    while (1);
  }

  display.setRotation(3);
  display.clearDisplay();
  display.display();
}

// ================= LOOP =================
void loop() {

  switch(systemState) {

    case STATE_BOOT:
      bootLoop();
      break;

    case STATE_MENU:
      menuLoop();
      break;

    case STATE_GAME:
      games[pageStartIndex[currentPage] + selectedIndexOnPage].loop();
      break;
  }
}