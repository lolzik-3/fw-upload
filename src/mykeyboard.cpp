#include "mykeyboard.h"

#if defined(CARDPUTER_ADV)
  #include <M5Cardputer.h>
#endif

namespace {
  void pollInput() {
  #if defined(CARDPUTER_ADV)
    M5Cardputer.update();
  #elif defined(CARDPUTER)
    Keyboard.update();
  #endif
  }

  bool isKeyPressedAdvOrBase(char c) {
  #if defined(CARDPUTER_ADV)
    auto st = M5Cardputer.Keyboard.keysState();
    for (char ch : st.word) {
      if (ch == c) return true;
    }
    return false;
  #elif defined(CARDPUTER)
    return Keyboard.isKeyPressed(c);
  #else
    (void)c;
    return false;
  #endif
  }

  bool isEnterPressedAdvOrBase() {
  #if defined(CARDPUTER_ADV)
    return M5Cardputer.Keyboard.keysState().enter || digitalRead(0) == LOW;
  #elif defined(CARDPUTER)
    return Keyboard.isKeyPressed(KEY_ENTER) || digitalRead(0) == LOW;
  #else
    return false;
  #endif
  }
}

/* Verifies Upper Btn to go to previous item */
bool checkNextPress() {
#if defined(CARDPUTER_ADV) || defined(CARDPUTER)
  pollInput();
  if (isKeyPressedAdvOrBase('/') || isKeyPressedAdvOrBase('.'))
#else
  if (digitalRead(DW_BTN) == LOW)
#endif
  {
    return true;
  }

  return false;
}

/* Verifies Down Btn to go to next item */
bool checkPrevPress() {
#if defined(STICK_C_PLUS2)
  if (digitalRead(UP_BTN) == LOW)
#elif defined(STICK_C_PLUS)
  if (axp192.GetBtnPress())
#elif defined(CARDPUTER_ADV) || defined(CARDPUTER)
  pollInput();
  if (isKeyPressedAdvOrBase(',') || isKeyPressedAdvOrBase(';'))
#endif
  {
    return true;
  }

  return false;
}

/* Verifies if Select or OK was pressed */
bool checkSelPress() {
#if defined(CARDPUTER_ADV) || defined(CARDPUTER)
  pollInput();
  if (isEnterPressedAdvOrBase())
#else
  if (digitalRead(SEL_BTN) == LOW)
#endif
  {
    return true;
  }

  return false;
}

bool checkEscPress() {
#if defined(STICK_C_PLUS2)
  if (digitalRead(UP_BTN) == LOW)
#elif defined(STICK_C_PLUS)
  if (axp192.GetBtnPress())
#elif defined(CARDPUTER_ADV) || defined(CARDPUTER)
  pollInput();
  if (isKeyPressedAdvOrBase('`'))
#endif
  {
    returnToMenu = true;
    return true;
  }

  return false;
}

#ifndef STICK_C
/* Starts keyboard to type data */
String keyboard(String mytext, int maxSize, String msg) {
  resetTftDisplay();
  bool caps = false;
  int x = 0;
  int y = -1;
  int x2 = 0;
  int y2 = 0;
  char keys[4][12][2] = {
    {
      { '1', '!' }, { '2', '@' }, { '3', '#' }, { '4', '$' },
      { '5', '%' }, { '6', '^' }, { '7', '&' }, { '8', '*' },
      { '9', '(' }, { '0', ')' }, { '-', '_' }, { '=', '+' }
    },
    {
      { 'q', 'Q' }, { 'w', 'W' }, { 'e', 'E' }, { 'r', 'R' },
      { 't', 'T' }, { 'y', 'Y' }, { 'u', 'U' }, { 'i', 'I' },
      { 'o', 'O' }, { 'p', 'P' }, { '[', '{' }, { ']', '}' }
    },
    {
      { 'a', 'A' }, { 's', 'S' }, { 'd', 'D' }, { 'f', 'F' },
      { 'g', 'G' }, { 'h', 'H' }, { 'j', 'J' }, { 'k', 'K' },
      { 'l', 'L' }, { ';', ':' }, { '"', '\'' }, { '|', '\\' }
    },
    {
      { '\\', '|' }, { 'z', 'Z' }, { 'x', 'X' }, { 'c', 'C' },
      { 'v', 'V' }, { 'b', 'B' }, { 'n', 'N' }, { 'm', 'M' },
      { ',', '<' }, { '.', '>' }, { '?', '/' }, { '/', '/' }
    }
  };

  int i = 0;
  int j = -1;
  bool redraw = true;
  delay(200);
  int cX = 0;
  int cY = 0;
  tft.fillScreen(BGCOLOR);

  while (1) {
    if (redraw) {
      tft.setCursor(0, 0);
      tft.setTextColor(TFT_WHITE, BGCOLOR);
      tft.setTextSize(FM);

      if (y < 0) {
        tft.fillRect(0, 1, WIDTH, 22, BGCOLOR);
        tft.drawRect(7, 2, 46, 20, TFT_WHITE);
        tft.drawRect(55, 2, 50, 20, TFT_WHITE);
        tft.drawRect(107, 2, 50, 20, TFT_WHITE);
        tft.drawRect(159, 2, 74, 20, TFT_WHITE);
        tft.drawRect(3, 32, WIDTH - 3, 20, FGCOLOR);

        if (x == 0 && y == -1) {
          tft.setTextColor(BGCOLOR, TFT_WHITE);
          tft.fillRect(7, 2, 50, 20, TFT_WHITE);
        } else {
          tft.setTextColor(TFT_WHITE, BGCOLOR);
        }
        tft.drawString("OK", 18, 4);

        if (x == 1 && y == -1) {
          tft.setTextColor(BGCOLOR, TFT_WHITE);
          tft.fillRect(55, 2, 50, 20, TFT_WHITE);
        } else if (caps) {
          tft.fillRect(55, 2, 50, 20, TFT_DARKGREY);
          tft.setTextColor(TFT_WHITE, TFT_DARKGREY);
        } else {
          tft.setTextColor(TFT_WHITE, BGCOLOR);
        }
        tft.drawString("CAP", 64, 4);

        if (x == 2 && y == -1) {
          tft.setTextColor(BGCOLOR, TFT_WHITE);
          tft.fillRect(107, 2, 50, 20, TFT_WHITE);
        } else {
          tft.setTextColor(TFT_WHITE, BGCOLOR);
        }
        tft.drawString("DEL", 115, 4);

        if (x > 2 && y == -1) {
          tft.setTextColor(BGCOLOR, TFT_WHITE);
          tft.fillRect(159, 2, 74, 20, TFT_WHITE);
        } else {
          tft.setTextColor(TFT_WHITE, BGCOLOR);
        }
        tft.drawString("SPACE", 168, 4);
      }

      tft.setTextSize(FP);
      tft.setTextColor(TFT_WHITE, 0x5AAB);
      tft.drawString(msg.substring(0, 38), 3, 24);

      tft.setTextSize(FM);

      if (mytext.length() == 19 || mytext.length() == 20 || mytext.length() == 38 || mytext.length() == 39) {
        tft.fillRect(3, 32, WIDTH - 3, 20, BGCOLOR);
      }

      tft.setTextColor(TFT_WHITE);
      if (mytext.length() > 19) {
        tft.setTextSize(FP);
        if (mytext.length() > 38) {
          tft.drawString(mytext.substring(0, 38), 5, 34);
          tft.drawString(mytext.substring(38, mytext.length()), 5, 42);
        } else {
          tft.drawString(mytext, 5, 34);
        }
      } else {
        tft.drawString(mytext, 5, 34);
      }

      tft.drawRect(3, 32, WIDTH - 3, 20, FGCOLOR);
      tft.setTextColor(TFT_WHITE, BGCOLOR);
      tft.setTextSize(FM);

      for (i = 0; i < 4; i++) {
        for (j = 0; j < 12; j++) {
          if (x2 == j && y2 == i) {
            tft.setTextColor(TFT_WHITE, BGCOLOR);
            tft.fillRect(j * 18 + 11, i * 19 + 54, 21, 19, BGCOLOR);
          }
          if (x == j && y == i) {
            tft.setTextColor(BGCOLOR, TFT_WHITE);
            tft.fillRect(j * 18 + 11, i * 19 + 54, 21, 19, TFT_WHITE);
          }

          if (!caps) tft.drawChar(keys[i][j][0], (j * 18 + 16), (i * 19 + 56));
          else tft.drawChar(keys[i][j][1], (j * 18 + 16), (i * 19 + 56));

          if (x == j && y == i) {
            tft.setTextColor(TFT_WHITE, BGCOLOR);
          }
        }
      }

      x2 = x;
      y2 = y;
      redraw = false;
    }

    if (mytext.length() > 19) {
      tft.setTextSize(FP);
      if (mytext.length() > 38) {
        cY = 42;
        cX = 5 + (mytext.length() - 38) * LW;
      } else {
        cY = 34;
        cX = 5 + mytext.length() * LW;
      }
    } else {
      cY = 34;
      cX = 5 + mytext.length() * LW * 2;
    }

#if defined(CARDPUTER_ADV) || defined(CARDPUTER)
    pollInput();
  #if defined(CARDPUTER_ADV)
    if (M5Cardputer.Keyboard.isChange() || M5Cardputer.Keyboard.isPressed()) {
      tft.setCursor(cX, cY);
      auto status = M5Cardputer.Keyboard.keysState();
      for (auto ch : status.word) {
        if ((int)mytext.length() < maxSize) {
          mytext += ch;
          if (mytext.length() != 20) tft.print(ch);
          cX = tft.getCursorX();
          cY = tft.getCursorY();
          if (mytext.length() == 20 || mytext.length() == 39) redraw = true;
        }
      }
      if (status.del && mytext.length() > 0) {
        mytext.remove(mytext.length() - 1);
        int fS = FM;
        if (mytext.length() > 19) {
          tft.setTextSize(FP);
          fS = FP;
        } else {
          tft.setTextSize(FM);
        }
        tft.setCursor((cX - fS * LW), cY);
        tft.setTextColor(FGCOLOR, BGCOLOR);
        tft.print(" ");
        tft.setTextColor(TFT_WHITE, 0x5AAB);
        tft.setCursor(cX - fS * LW, cY);
        cX = tft.getCursorX();
        cY = tft.getCursorY();
        if (mytext.length() == 19 || mytext.length() == 38) redraw = true;
      }
      if (status.enter) {
        break;
      }
      delay(150);
    }
  #else
    if (Keyboard.isPressed()) {
      tft.setCursor(cX, cY);
      Keyboard_Class::KeysState status = Keyboard.keysState();
      for (auto ch : status.word) {
        if ((int)mytext.length() < maxSize) {
          mytext += ch;
          if (mytext.length() != 20) tft.print(ch);
          cX = tft.getCursorX();
          cY = tft.getCursorY();
          if (mytext.length() == 20 || mytext.length() == 39) redraw = true;
        }
      }
      if (status.del && mytext.length() > 0) {
        mytext.remove(mytext.length() - 1);
        int fS = FM;
        if (mytext.length() > 19) {
          tft.setTextSize(FP);
          fS = FP;
        } else {
          tft.setTextSize(FM);
        }
        tft.setCursor((cX - fS * LW), cY);
        tft.setTextColor(FGCOLOR, BGCOLOR);
        tft.print(" ");
        tft.setTextColor(TFT_WHITE, 0x5AAB);
        tft.setCursor(cX - fS * LW, cY);
        cX = tft.getCursorX();
        cY = tft.getCursorY();
        if (mytext.length() == 19 || mytext.length() == 38) redraw = true;
      }
      if (status.enter) {
        break;
      }
      delay(150);
    }
  #endif
    if (checkSelPress()) break;
#else
    if (checkSelPress()) {
      tft.setCursor(cX, cY);
      int z = caps ? 1 : 0;
      if (x == 0 && y == -1) break;
      else if (x == 1 && y == -1) caps = !caps;
      else if (x == 2 && y == -1 && mytext.length() > 0) {
        mytext.remove(mytext.length() - 1);
        int fS = FM;
        if (mytext.length() > 19) {
          tft.setTextSize(FP);
          fS = FP;
        } else {
          tft.setTextSize(FM);
        }
        tft.setCursor((cX - fS * LW), cY);
        tft.setTextColor(FGCOLOR, BGCOLOR);
        tft.print(" ");
        tft.setTextColor(TFT_WHITE, 0x5AAB);
        tft.setCursor(cX - fS * LW, cY);
        cX = tft.getCursorX();
        cY = tft.getCursorY();
      } else if (x > 2 && y == -1 && (int)mytext.length() < maxSize) {
        mytext += " ";
      } else if (y > -1 && (int)mytext.length() < maxSize) {
        mytext += keys[y][x][z];
        if (mytext.length() != 20) tft.print(keys[y][x][z]);
        cX = tft.getCursorX();
        cY = tft.getCursorY();
      }
      redraw = true;
      delay(200);
    }

    if (checkNextPress()) {
      delay(200);
      if (checkNextPress()) {
        x--;
        delay(250);
      } else {
        x++;
      }

      if (y < 0 && x > 3) x = 0;
      if (x > 11) x = 0;
      else if (x < 0) x = 11;
      redraw = true;
    }

    if (checkPrevPress()) {
      delay(200);
      if (checkPrevPress()) {
        y--;
        delay(250);
      } else {
        y++;
      }

      if (y > 3) {
        y = -1;
      } else if (y < -1) {
        y = 3;
      }
      redraw = true;
    }
#endif
  }

  tft.fillRect(0, 0, tft.width(), tft.height(), BGCOLOR);
  resetTftDisplay();

  return mytext;
}

#else

String keyboard(String mytext, int maxSize, String msg) {
  resetTftDisplay();
  bool caps = false;
  int x = 0;
  int y = -1;
  char keys[4][12][2] = {
    {
      { '1', '!' }, { '2', '@' }, { '3', '#' }, { '4', '$' },
      { '5', '%' }, { '6', '^' }, { '7', '&' }, { '8', '*' },
      { '9', '(' }, { '0', ')' }, { '-', '_' }, { '=', '+' }
    },
    {
      { 'q', 'Q' }, { 'w', 'W' }, { 'e', 'E' }, { 'r', 'R' },
      { 't', 'T' }, { 'y', 'Y' }, { 'u', 'U' }, { 'i', 'I' },
      { 'o', 'O' }, { 'p', 'P' }, { '[', '{' }, { ']', '}' }
    },
    {
      { 'a', 'A' }, { 's', 'S' }, { 'd', 'D' }, { 'f', 'F' },
      { 'g', 'G' }, { 'h', 'H' }, { 'j', 'J' }, { 'k', 'K' },
      { 'l', 'L' }, { ';', ':' }, { '"', '\'' }, { '|', '\\' }
    },
    {
      { '\\', '|' }, { 'z', 'Z' }, { 'x', 'X' }, { 'c', 'C' },
      { 'v', 'V' }, { 'b', 'B' }, { 'n', 'N' }, { 'm', 'M' },
      { ',', '<' }, { '.', '>' }, { '?', '/' }, { '/', '/' }
    }
  };

  int i = 0;
  int j = 0;
  delay(200);
  bool redraw = true;
  while (1) {
    if (redraw) {
      tft.setCursor(0, 0);
      tft.fillScreen(BGCOLOR);
      tft.setTextColor(TFT_WHITE, BGCOLOR);
      tft.setTextSize(FM);

      tft.drawRect(7, 2, 20, 10, TFT_WHITE);
      tft.drawRect(27, 2, 25, 10, TFT_WHITE);
      tft.drawRect(52, 2, 25, 10, TFT_WHITE);
      tft.drawRect(77, 2, 50, 10, TFT_WHITE);
      tft.drawRect(3, 22, WIDTH - 3, 11, FGCOLOR);

      if (x == 0 && y == -1) {
        tft.setTextColor(BGCOLOR, TFT_WHITE);
        tft.fillRect(7, 2, 20, 10, TFT_WHITE);
      } else {
        tft.setTextColor(TFT_WHITE, BGCOLOR);
      }
      tft.drawString("OK", 10, 4);

      if (x == 1 && y == -1) {
        tft.setTextColor(BGCOLOR, TFT_WHITE);
        tft.fillRect(27, 2, 25, 10, TFT_WHITE);
      } else if (caps) {
        tft.fillRect(55, 2, 50, 20, TFT_DARKGREY);
        tft.setTextColor(TFT_WHITE, TFT_DARKGREY);
      } else {
        tft.setTextColor(TFT_WHITE, BGCOLOR);
      }
      tft.drawString("CAP", 30, 4);

      if (x == 2 && y == -1) {
        tft.setTextColor(BGCOLOR, TFT_WHITE);
        tft.fillRect(52, 2, 25, 10, TFT_WHITE);
      } else {
        tft.setTextColor(TFT_WHITE, BGCOLOR);
      }
      tft.drawString("DEL", 55, 4);

      if (x > 2 && y == -1) {
        tft.setTextColor(BGCOLOR, TFT_WHITE);
        tft.fillRect(77, 2, 50, 10, TFT_WHITE);
      } else {
        tft.setTextColor(TFT_WHITE, BGCOLOR);
      }
      tft.drawString("SPACE", 80, 4);

      tft.setTextSize(FP);
      tft.setTextColor(TFT_WHITE);
      tft.drawString(msg.substring(0, 38), 3, 14);

      tft.setTextSize(FM);
      tft.setTextColor(TFT_WHITE, 0x5AAB);
      if (mytext.length() > 19) {
        tft.setTextSize(FP);
        if (mytext.length() > 38) {
          tft.drawString(mytext.substring(0, 38), 5, 24);
          tft.drawString(mytext.substring(38, mytext.length()), 5, 32);
        } else {
          tft.drawString(mytext, 5, 24);
        }
      } else {
        tft.drawString(mytext, 5, 24);
      }

      tft.setTextColor(TFT_WHITE, BGCOLOR);
      tft.setTextSize(FM);

      for (i = 0; i < 4; i++) {
        for (j = 0; j < 12; j++) {
          if (x == j && y == i) {
            tft.setTextColor(BGCOLOR, TFT_WHITE);
            tft.fillRect(j * 11 + 15, i * 9 + 34, 10, 10, TFT_WHITE);
          }

          if (!caps) tft.drawChar(keys[i][j][0], (j * 11 + 18), (i * 9 + 36));
          else tft.drawChar(keys[i][j][1], (j * 11 + 18), (i * 9 + 36));

          if (x == j && y == i) {
            tft.setTextColor(TFT_WHITE, BGCOLOR);
          }
        }
      }
      redraw = false;
    }

    if (checkSelPress()) {
      int z = caps ? 1 : 0;
      if (x == 0 && y == -1) break;
      else if (x == 1 && y == -1) caps = !caps;
      else if (x == 2 && y == -1 && mytext.length() > 0) mytext.remove(mytext.length() - 1);
      else if (x > 2 && y == -1 && (int)mytext.length() < maxSize) mytext += " ";
      else if (y > -1 && (int)mytext.length() < maxSize) mytext += keys[y][x][z];
      redraw = true;
      delay(200);
    }

    if (checkNextPress()) {
      delay(200);
      if (checkNextPress()) {
        x--;
        delay(250);
      } else {
        x++;
      }

      if (y < 0 && x > 3) x = 0;
      if (x > 11) x = 0;
      else if (x < 0) x = 11;
      redraw = true;
    }

    if (checkPrevPress()) {
      delay(200);
      if (checkPrevPress()) {
        y--;
        delay(250);
      } else {
        y++;
      }

      if (y > 3) {
        y = -1;
      } else if (y < -1) {
        y = 3;
      }
      redraw = true;
    }
  }

  tft.fillRect(0, 0, tft.width(), tft.height(), BGCOLOR);
  resetTftDisplay();

  return mytext;
}
#endif
