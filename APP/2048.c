#include "2048.h"
#include "stdlib.h"
#include "string.h"
#include "Tim3.h"
#include "FLASH.h"
#include "stdio.h"
#define easymodeaddr 0, 0, 0, 0
#define hardmodeaddr 0, 10, 0, 0
uint8_t move_dir = 0;
uint8_t randx = 0;
uint8_t randy = 0;
uint8_t flag = 1;
uint8_t mode;
uint16_t hs = 0;   // 最高
uint16_t zhs = 0;  // 最高
uint16_t cs = 0;   // 目前
uint8_t level = 0; // 1 easy  2hard
uint16_t Location_2048[4][4] = {
    0, 0, 0, 0,
    0, 0, 0, 0,
    0, 0, 0, 0,
    0, 0, 0, 0};

uint16_t Location_2048_clear[4] = {
    0,
    0,
    0,
    0,
};
extern uint32_t const color_2048[];
void App_2048_lost()
{
  key_Stop();
  LCD_Display_ASCIIString(90, 200, "Game Over", BLACK, LCD_Color24_16(0xffe4ce));
  hs = cs;
  cs = 0;
  App_2048_Ready();
}

uint8_t tim = 0;
void App_2048_rand(void)
{
  srand((unsigned)TIM3->CNT);

  // 检查是否还有空位
  uint8_t empty_count = 0;
  for (int i = 0; i < 4; i++)
  {
    for (int j = 0; j < 4; j++)
    {
      if (Location_2048[i][j] == 0)
      {
        empty_count++;
      }
    }
  }

  // 如果没有空位，触发游戏结束逻辑
  if (empty_count == 0)
  {
    for (int i = 0; i < 3; i++)
    {
      for (int j = 0; j < 3; j++)
      {

        if (Location_2048[i][j] == Location_2048[i][j + 1])
        {
          return;
        }
        if (Location_2048[i][j] == Location_2048[i + 1][j])
        {
          return;
        }
      }
    }
    for (int i = 0; i < 3; i++)
    {
      if (Location_2048[i][3] == Location_2048[i + 1][3])
      {
        return;
      }
    }
    for (int j = 0; j < 3; j++)
    {
      if (Location_2048[3][j] == Location_2048[3][j + 1])
      {
        return;
      }
    }
    App_2048_lost();
  }

  // 使用循环而非递归的方式查找空位
  uint8_t found = 0;
  uint8_t attempts = 0;
  while (!found && attempts < 100)
  { // 限制尝试次数防止无限循环
    randx = rand() % 4;
    randy = rand() % 4;
    attempts++;

    if (Location_2048[randx][randy] == 0)
    {
      if (mode == 1)
      {
        Location_2048[randx][randy] = 2;
      }
      else if (mode == 2)
      {
        Location_2048[randx][randy] = (rand() % 2 + 1) * 2;
      }
      found = 1;
    }
  }

  // 如果循环方式找不到，使用系统化搜索方式
  if (!found)
  {
    for (int i = 0; i < 4; i++)
    {
      for (int j = 0; j < 4; j++)
      {
        if (Location_2048[i][j] == 0)
        {
          Location_2048[i][j] = 2;
          randx = i;
          randy = j;
          return;
        }
      }
    }
  }
}
void App_2048_Ready(void)
{
  uint8_t tmp11[4];

  if (hs > zhs)
  {
    zhs = hs;
    if (mode == 1)
    {
      FLASH_Sector_Erase(0, 0);
      FLASH_WriteBytes(easymodeaddr, number_to_string(hs), 4);
    }
    else if (mode == 2)
    {
      FLASH_Sector_Erase(0, 10);
      FLASH_WriteBytes(hardmodeaddr, number_to_string(hs), 4);
    }
  }
  if (mode == 1)
  {
    FLASH_ReadBytes(easymodeaddr, tmp11, 4);
  }
  else if (mode == 2)
  {
    FLASH_ReadBytes(hardmodeaddr, tmp11, 4);
  }
  hs = string_to_number(tmp11);
  LCD_ffff_cl();
  LCD_ffff(hs, cs);
  LCD_Display_ASCIIString(90, 240, "UP restart", BLACK, LCD_Color24_16(0xffe4ce));
  key_Start();
  for (int i = 0; i < 4; i++)
  {
    for (int j = 0; j < 4; j++)
    {
      Location_2048[i][j] = 0;
    }
  }
  flag = 1;
  while (flag)
  {
  }
  App_2048_rand();
}

void App_2048_win(uint16_t a)
{

  if (a == 2048)
  {
    key_Stop();
    for (int i = 0; i < 4; i++)
    {
      LCD_Dispaly_number(Location_2048[i], i);
    }
    // LCD_ClearScreen(GREEN);

    LCD_Display_ASCIIString(140, 200, "WIN", BLACK, LCD_Color24_16(0xffe4ce));

    hs = cs;
    cs = 0;
    App_2048_Ready();
  }
}
void App_2048_mode()
{

  LCD_Display_start();
  LCD_Display_ASCIIString(0, 0, "Select Mode", RED, LCD_Color24_16(0xffe4ce));
  LCD_Display_ASCIIString(0, 40, "EASY Mode:", BLACK, LCD_Color24_16(0xffe4ce));
  LCD_Display_ASCIIString(0, 80, "press Left key", BLACK, LCD_Color24_16(0xffe4ce));
  LCD_Display_ASCIIString(0, 120, "HARD Mode:", BLACK, LCD_Color24_16(0xffe4ce));
  LCD_Display_ASCIIString(0, 160, "press Right key", BLACK, LCD_Color24_16(0xffe4ce));
  while (!level)
  {
  }
  move_dir = 0;
  mode = level;
}
void App_2048_Init(void)
{
  App_2048_mode();
  uint8_t tmp[4];
  if (mode == 1)
  {
    FLASH_ReadBytes(easymodeaddr, tmp, 4);
  }
  else if (mode == 2)
  {
    FLASH_ReadBytes(hardmodeaddr, tmp, 4);
  }
  hs = string_to_number(tmp);
  zhs = hs;
  LCD_ffff_cl();
  LCD_ffff(hs, cs);
  // LCD_ClearScreen(LCD_Color24_16(0xffe4ce)); // 背景色

  App_2048_rand();
  for (int i = 0; i < 4; i++)
  {
    LCD_Dispaly_number(Location_2048[i], i);
  }
  // for (int i = 0; i < 11; i++)
  // {
  //   LCD_Display_fang(LCD_Color24_16(color_2048[i]), i);
  //   // LCD_Display_ASCIIString(20+i*30,460,">",BLACK, LCD_Color24_16(0xffe4ce));
  // }
}

void App_2048_Move(void)
{
  uint16_t test[4][4] = {};
  memcpy(test, Location_2048, sizeof(Location_2048));
  if (move_dir == 3) // 下
  {
    int n = 3;
    while (n > 0)
    {
      for (int row = 4; row > 1; row--)
      {
        for (int col = 0; col < 4; col++)
        {
          if (Location_2048[row - 2][col] == 0)
          { // 如果当前位置是0则不操作，跳过
            continue;
          }
          else
          {
            if (Location_2048[row - 1][col] == 0) // 如果要去的位置是0则直接去
            {
              Location_2048[row - 1][col] = Location_2048[row - 2][col];
              Location_2048[row - 2][col] = 0; // 把原本位置变为0
            }
            else if (Location_2048[row - 1][col] == Location_2048[row - 2][col]) // 如果要去的位置的数字和当前位置相同则相加
            {
              Location_2048[row - 1][col] = Location_2048[row - 2][col] + Location_2048[row - 1][col];
              cs++;
              Location_2048[row - 2][col] = 0; // 把原本位置变为0
              App_2048_win(Location_2048[row - 1][col]);
            }
          }
        }
      }
      n--;
    }
  }
  else if (move_dir == 4) // 上
  {
    int n = 3;
    while (n > 0)
    {
      for (int row = 0; row < 3; row++)
      {
        for (int col = 0; col < 4; col++)
        {
          if (Location_2048[row + 1][col] == 0)
          {
            continue;
          }
          else
          {
            if (Location_2048[row][col] == 0) // 如果要去的位置是0则直接去
            {
              Location_2048[row][col] = Location_2048[row + 1][col];
              Location_2048[row + 1][col] = 0;
            }
            else if (Location_2048[row][col] == Location_2048[row + 1][col]) // 如果要去的位置的数字和当前位置相同则相加
            {
              Location_2048[row][col] = Location_2048[row + 1][col] + Location_2048[row][col];
              cs++;
              Location_2048[row + 1][col] = 0;
              App_2048_win(Location_2048[row][col]);
            }
          }
        }
      }
      n--;
    }
  }
  else if (move_dir == 5) // 左
  {
    int n = 3;
    while (n > 0)
    {
      for (int col = 0; col < 3; col++)
      {
        for (int row = 0; row < 4; row++)
        {

          if (Location_2048[row][col + 1] == 0)
          {
            continue;
          }
          else
          {
            if (Location_2048[row][col] == 0) // 如果要去的位置是0则直接去
            {
              Location_2048[row][col] = Location_2048[row][col + 1];
              Location_2048[row][col + 1] = 0;
            }
            else if (Location_2048[row][col] == Location_2048[row][col + 1]) // 如果要去的位置的数字和当前位置相同则相加
            {
              Location_2048[row][col] = Location_2048[row][col + 1] + Location_2048[row][col];
              cs++;
              Location_2048[row][col + 1] = 0;
              App_2048_win(Location_2048[row][col]);
            }
          }
        }
      }
      n--;
    }
  }
  else if (move_dir == 6) // 右
  {
    int n = 3;
    while (n > 0)
    {

      for (int col = 4; col > 1; col--)
      {
        for (int row = 0; row < 4; row++)
        {

          if (Location_2048[row][col - 2] == 0)
          {
            continue;
          }
          else
          {
            if (Location_2048[row][col - 1] == 0) // 如果要去的位置是0则直接去
            {
              Location_2048[row][col - 1] = Location_2048[row][col - 2];

              Location_2048[row][col - 2] = 0;
            }
            else if (Location_2048[row][col - 1] == Location_2048[row][col - 2]) // 如果要去的位置的数字和当前位置相同则相加
            {
              Location_2048[row][col - 1] = Location_2048[row][col - 2] + Location_2048[row][col - 1];
              cs++;
              Location_2048[row][col - 2] = 0;
              App_2048_win(Location_2048[row][col - 1]);
            }
          }
        }
      }
      n--;
    }
  }

  if (move_dir != 0)
  {
    if (memcmp(test, Location_2048, sizeof(Location_2048)) == 0)
    {
      App_2048_rand();
      return;
    }
    App_2048_rand();
    for (int i = 0; i < 4; i++)
    {
      LCD_Dispaly_number(Location_2048[i], i);
    }
    move_dir = 0;
    LCD_ffff(hs, cs);
  }
}
