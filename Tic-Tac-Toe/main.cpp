#include "main.h"
#include<graphics.h>


char board_data[3][3]={
    {'-', '-', '-'},
    {'-', '-', '-'},
    {'-', '-', '-'}
};

char current_piece = 'O';

bool CheckWin(char c)  //检测玩家是否获胜
{
  if (board_data[0][0]==c && board_data[0][1]==c&& board_data[0][2]==c)
      return true;
  if (board_data[1][0]==c && board_data[1][1]==c&& board_data[1][2]==c)
      return true;
  if (board_data[2][0]==c && board_data[2][1]==c&& board_data[2][2]==c)
      return true;
  if (board_data[0][0]==c && board_data[1][0]==c&& board_data[2][0]==c)
      return true;
  if (board_data[0][1]==c && board_data[1][1]==c&& board_data[2][1]==c)
      return true;
  if (board_data[0][2]==c && board_data[1][2]==c&& board_data[2][2]==c)
      return true;
  if (board_data[0][0]==c && board_data[1][1]==c&& board_data[2][2]==c  )
      return true;
  if (board_data[0][2]==c && board_data[1][1]==c&& board_data[2][0]==c)
      return true;
    
    return false;
}

bool CheckDraw()  //检测是否平局
{
    for (int i = 0; i<3;i++)
    {
        for (int j = 0; j<3;j++)
        {
            if (board_data[i][j]=='-')
            {
                return false;
            }
        }
    }
    return true;
}

void DrawBoard() //绘制棋盘网格
{
    line(0, 200, 600, 200);
    line(0, 400, 600, 400);
    line(200, 0, 200, 600);
    line(400, 0, 400, 600);
}

void DrawPieces() //绘制棋子
{
    for (int i = 0; i<3;i++)
    {
        for (int j = 0; j<3;j++)
        {
            switch (board_data[i][j])
            {
                case 'O':
                    circle(200 * j + 100, 200 * i + 100, 100);
                    break;
                case 'X':
                     line(200 * j, 200 * i,200 * (j + 1), 200 * (i + 1));
                    line(200 * (j + 1), 200 * i,200 * j, 200 * (i + 1));
                    break;
                case '-':
                    break;
            }
        }
    }
}

void DrawTipText()  //绘制提示信息
{
    static TCHAR str[64];
    _stprintf_s(str,_T("当前棋子类型：%c"), current_piece);
    settextcolor(RGB(225, 175, 45));
    outtextxy(0, 0, str);
    
}

int main()
{
    initgraph(600, 600);
    
    bool running = true;
    ExMessage msg;
    BeginBatchDraw();
    while (running)
    {
        DWORD start_time = GetTickCount();
        while (peekmessage(&msg))
        {
            if (msg.message == WM_LBUTTONDOWN)
            {
                int x = msg.x;
                int y = msg.y;
                
                int index_X = x/200;
                int index_y = y/200;
                
                if (board_data[index_y][index_X] == '-')
                {
                    board_data[index_y][index_X] = current_piece;
                    current_piece = (current_piece == 'O') ? 'X' : 'O';
                }
            }
        }    
        cleardevice();
        
        DrawBoard();
        DrawPieces();
        DrawTipText();
        FlushBatchDraw();
        
        if (CheckWin('X'))
        {
            MessageBox(GetHWnd(),_T("X 玩家获胜"),_T("游戏结束"),MB_OK);
            running = false;
        }
        else if (CheckWin('O'))
        {
            MessageBox(GetHWnd(),_T("O 玩家获胜"),_T("X 玩家获胜"),MB_OK);
            running = false;
        }
        else if (CheckDraw())
        {
            MessageBox(GetHWnd(),_T("游戏平局"),_T("游戏结束"),MB_OK);
            running = false;
        }
        DWORD end_time = GetTickCount();
        DWORD delta_time = end_time - start_time; 
        
        if (delta_time < 1000/60)
        {
            Sleep(1000 / 60 - delta_time);
        }
        
    }
    EndBatchDraw();
    return 0;
    
}
