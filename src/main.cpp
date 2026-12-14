/**

  This is m5 Cardputer implementation of the game front end.

  by Miloslav Ciz (drummyfish), 2021

  Sadly compiling can't be done with any other optimization flag than -Os.

  Released under CC0 1.0 (https://creativecommons.org/publicdomain/zero/1.0/)
  plus a waiver of all other intellectual property. The goal of this work is to
  be and remain completely in the public domain forever, available for any use
  whatsoever.
*/

#define SFG_CAN_SAVE 1 // for version without saving, set this to 0

#define SFG_FOV_HORIZONTAL 240

#define SFG_SCREEN_RESOLUTION_X 240
#define SFG_SCREEN_RESOLUTION_Y 135
#define SFG_FPS 60
#define SFG_RAYCASTING_MAX_STEPS 50
#define SFG_RAYCASTING_SUBSAMPLE 2
#define SFG_DIMINISH_SPRITES 1
#define SFG_CAN_EXIT 0
#define SFG_DITHERED_SHADOW 1
/*
#define SFG_SCREEN_RESOLUTION_X 128
#define SFG_SCREEN_RESOLUTION_Y 128
#define SFG_FPS 30
#define SFG_RAYCASTING_MAX_STEPS 40
#define SFG_RAYCASTING_SUBSAMPLE 2
#define SFG_CAN_EXIT 0
#define SFG_DITHERED_SHADOW 1
#define SFG_RAYCASTING_MAX_HITS 10
#define SFG_ENABLE_FOG 0
#define SFG_DIMINISH_SPRITES 0
#define SFG_ELEMENT_DISTANCES_CHECKED_PER_FRAME 16
#define SFG_FOG_DIMINISH_STEP 2048
//#define SFG_DIFFERENT_FLOOR_CEILING_COLORS 1
*/

#define SFG_AVR 1

#include "M5Cardputer.h"
#include <M5GFX.h>

#if SFG_CAN_SAVE
#include <EEPROM.h>
#define SAVE_VALID_VALUE 73
#endif

#include "game.h"

#include "sounds.h"

M5GFX display;

uint16_t gamescreen[SFG_SCREEN_RESOLUTION_Y][SFG_SCREEN_RESOLUTION_X];
int keys[10];

bool mapToggle = false;
bool mapKeyPrev = false;
bool suppressMenuUntilRelease = false;

void SFG_setPixel(uint16_t x, uint16_t y, uint8_t colorIndex)
{
  //gamescreen[y * SFG_SCREEN_RESOLUTION_X + x] = colorIndex;
  gamescreen[y][x] = paletteRGB565[colorIndex];
}

void SFG_sleepMs(uint16_t timeMs)
{
}

uint32_t SFG_getTimeMs()
{
  return millis();
}

int8_t SFG_keyPressed(uint8_t key)
{
  switch (key)
  {
    case SFG_KEY_UP:    return keys[0]; break;
    case SFG_KEY_DOWN:  return keys[1]; break;
    case SFG_KEY_RIGHT: return keys[2]; break;
    case SFG_KEY_LEFT:  return keys[3]; break;
    case SFG_KEY_A:     return keys[4]; break;
    case SFG_KEY_B:     return keys[5]; break;
    case SFG_KEY_C:     return keys[6]; break; // weapon switch
    case SFG_KEY_MAP:   return keys[7]; break;
    case SFG_KEY_MENU:  return keys[8]; break;
    case SFG_KEY_JUMP:  return keys[9]; break;
    default: return 0; break;
  }
}

void SFG_getMouseOffset(int16_t *x, int16_t *y)
{
  *x = 0;
  *y = 0;

  if (!(SFG_game.settings & 0x10))
    return;

  float gx = 0, gy = 0, gz = 0;
  if (M5.Imu.getGyro(&gx, &gy, &gz))
  {
    // dead zone
    if (fabs(gz) < 2.5f) gz = 0;
    if (fabs(gx) < 2.5f) gx = 0;

    *x = (int16_t)(-gz * 3.2f);

    if ((SFG_game.settings & 0x0c) == 0x0c)
    {
      *y = (int16_t)(-gx * 0.65f);
    }
  }
}

int16_t activeSoundIndex = -1; //-1 means inactive
uint16_t activeSoundOffset = 0;
uint16_t activeSoundVolume = 0;

uint8_t musicOn = 0;

#define MUSIC_VOLUME   64

// ^ this has to be init to 0 (not 1), else a few samples get played at start

#define AUDIO_BUF_LEN 256
uint8_t audioBuf[2][AUDIO_BUF_LEN];
uint8_t currentAudioBuf = 0;

void updateAudioBuffer()
{
  if (M5Cardputer.Speaker.isPlaying(0) < 2)
  {
    uint8_t *buf = audioBuf[currentAudioBuf];

    for (uint16_t i = 0; i < AUDIO_BUF_LEN; ++i)
    {
      int16_t s = 0;

      //SFG_musicTrackAverages should be not in program memory!
      if (musicOn) s = ((SFG_getNextMusicSample() - SFG_musicTrackAverages[SFG_MusicState.track]) & 0xffff) * MUSIC_VOLUME;

      if (activeSoundIndex >= 0)
      {
        s += (128 - SFG_GET_SFX_SAMPLE(activeSoundIndex, activeSoundOffset)) * activeSoundVolume;
        ++activeSoundOffset;
        if (activeSoundOffset >= SFG_SFX_SAMPLE_COUNT) activeSoundIndex = -1;
      }

      s = 128 + (s >> 5);
      if (s < 0) s = 0;
      if (s > 255) s = 255;

      buf[i] = (uint8_t)s;
    }

    M5Cardputer.Speaker.playRaw(buf, AUDIO_BUF_LEN, 8000, false, 1, 0);
    currentAudioBuf ^= 1;
  }
}

void SFG_setMusic(uint8_t value)
{
  switch (value)
  {
    case SFG_MUSIC_TURN_ON: musicOn = 1; break;
    case SFG_MUSIC_TURN_OFF: musicOn = 0; break;
    case SFG_MUSIC_NEXT: SFG_nextMusicTrack(); break;
    default: break;
  }
}

void SFG_setMasterVolume(uint8_t vol)
{
  M5Cardputer.Speaker.setVolume(vol);
}

void SFG_save(uint8_t data[SFG_SAVE_SIZE])
{
#if SFG_CAN_SAVE
  EEPROM.write(0, SAVE_VALID_VALUE);

  for (uint8_t i = 0; i < SFG_SAVE_SIZE; ++i)
    EEPROM.write(i + 1, data[i]);

  EEPROM.write(SFG_SAVE_SIZE + 1, SFG_game.volume + 1);

  EEPROM.commit();
#endif
}

void SFG_processEvent(uint8_t event, uint8_t data)
{
}

uint8_t SFG_load(uint8_t data[SFG_SAVE_SIZE])
{
#if SFG_CAN_SAVE
  if (EEPROM.read(0) == SAVE_VALID_VALUE)
  {
    for (uint8_t i = 0; i < SFG_SAVE_SIZE; ++i)
      data[i] = EEPROM.read(i + 1);

    uint8_t raw = EEPROM.read(SFG_SAVE_SIZE + 1);
    if (raw >= 1 && raw <= 226 && ((raw - 1) % 25 == 0))
      SFG_game.volume = raw - 1;
  }

  return 1;
#else
  return 0;
#endif
}

void SFG_playSound(uint8_t soundIndex, uint8_t volume)
{
  activeSoundOffset = 0;
  activeSoundIndex = soundIndex;
  activeSoundVolume = 1 << (volume / 37);
}

/* Draw a frame to the display without scaling.
// Not normally called. Edit the code to use this function
void draw_frame(uint32_t fb[144][160]) {
  for(unsigned int i = 0; i < LCD_WIDTH; i++) {
    for(unsigned int j = 0; j < LCD_HEIGHT; j++) {
      if(fb[j][i] != swap_fb[j][i]) {
        M5Cardputer.Display.drawPixel((int32_t)i, (int32_t)j, fb[j][i]);
      }
      swap_fb[j][i] = fb[j][i];
    } 
  }
}
*/

uint32_t fpsLastTime = 0;
uint16_t fpsFrames = 0;
uint16_t currentFps = 0;
uint32_t lastRenderedFrame = 0;

void drawFpsOverlay()
{
  if (!(SFG_game.settings & 0x20))
    return;

  fpsFrames++;

  uint32_t now = millis();
  if (now - fpsLastTime >= 1000)
  {
    currentFps = fpsFrames;
    fpsFrames = 0;
    fpsLastTime = now;
  }

  uint8_t d1 = (currentFps / 10) % 10;
  uint8_t d2 = currentFps % 10;
  char fpsStr[3] = { (char)('0' + d1), (char)('0' + d2), 0 };

  uint16_t posX = SFG_SCREEN_RESOLUTION_X - 12;
  SFG_drawText(fpsStr, posX, 2, 1, 7, 2, 0);
}


void setup()
{
  auto cfg = M5.config();
  M5Cardputer.begin(cfg,true);
  M5Cardputer.Speaker.begin();

  int textsize = M5Cardputer.Display.height() / 60;
  if (textsize == 0) {
        textsize = 1;
    }
  M5Cardputer.Display.setTextSize(textsize);

#if SFG_CAN_SAVE
  EEPROM.begin(SFG_SAVE_SIZE + 2);
#endif

  SFG_init();

}

void loop() {
  /*
  Cardputer input
  i dont get how to translate the m5 cardputer input events to anarch ones but ill try
  */
  //memset(keys, 0, sizeof(keys));

  M5Cardputer.update();
  memset(keys, 0, sizeof(keys));
  bool mapKeyNow = false;

    if (M5Cardputer.Keyboard.isPressed()) {
        Keyboard_Class::KeysState status = M5Cardputer.Keyboard.keysState();
        /*
        e = up
        s = down
        d = right
        a = left

        , = A - fire
        . = B - cancel
        L = C - jump
        ; = MAP
        */
        for (auto i : status.word) {
          // letter keys input
          switch (i) {
            case 'e': keys[0] = 1; break; // UP
            case 's': keys[1] = 1; break; // DOWN
            case 'd': keys[2] = 1; break; // RIGHT
            case 'a': keys[3] = 1; break; // LEFT
            case ',': keys[4] = 1; break; // FIRE
            case '.': keys[5] = 1; break; // CANCEL
            case '/': keys[6] = 1; break; // WEAPON SWITCH
            case ';': mapKeyNow = true; break; // MAP
            case '`': case '~': keys[8] = 1; break; // MENU
            case 'l': keys[9] = 1; break; // JUMP
            default: break;
          }
        }

        if (status.del) {
                
        }

        if (status.enter) {
                
        }
    }
    else{
      memset(keys, 0, sizeof(keys));
    }

    // switching the map by pressing ;
    if (mapKeyNow && !mapKeyPrev) {
      mapToggle = !mapToggle;
    }
    mapKeyPrev = mapKeyNow;

    // if map is open, pressing . or Esc closes the map and blocks pause menu until key release
    if (mapToggle && (keys[5] || keys[8])) {
      mapToggle = false;
      suppressMenuUntilRelease = true;
    }

    if (suppressMenuUntilRelease) {
      if (!keys[5] && !keys[8]) {
        suppressMenuUntilRelease = false; // the key has been released, you can use Esc again.
      } else {
        keys[5] = 0;
        keys[8] = 0;
      }
    }

    keys[7] = mapToggle ? 1 : 0;


    updateAudioBuffer();
    SFG_mainLoopBody();
  /*
  Display code
  trying to determine how to print framebuffer to the screen 
  old pixel by pixel drawing is slow so im upgrading it using the bitmapto screen method hopefully
  */
  /*
    static uint16_t scrbf[SFG_SCREEN_RESOLUTION_X];
    uint32_t readscrbf=0;
    for (uint32_t j=0; j<SFG_SCREEN_RESOLUTION_Y; j++){
      for (uint32_t i=0; i<SFG_SCREEN_RESOLUTION_X; i++){
        scrbf[i]=paletteRGB565[gamescreen[readscrbf++]];
        //M5Cardputer.Display.drawPixel(i, j, scrbf[i]);
      }
        
    }

    
/*/
    if (SFG_game.frame != lastRenderedFrame)
    {
      lastRenderedFrame = SFG_game.frame;
      drawFpsOverlay();
      M5Cardputer.Display.drawBitmap(0,0,SFG_SCREEN_RESOLUTION_X,SFG_SCREEN_RESOLUTION_Y,gamescreen);
      }


}
