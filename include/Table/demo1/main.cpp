#include<iostream>
#include<windows.h>
using namespace std;
#include"table.h"
void gotoxy(int x, int y)
{
    COORD pos;
    pos.X = x;
    pos.Y = y;

    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), pos);
}
// thu nghiem bang co ban: xong
// hang cot
// khi di chuyen con tro chuot setw va in ra man hinh vs cout thi no se ghi de
// syntax chuan xoa cout<<setw(N)<<setfill(' ')<<"";
int main()
{
	    table bang1(5,5);
	while(true)
	{
	bang1=table(5,5);
    bang1.in();
    gotoxy(0,0);
    cout<<"|"<<setw(15-1)<<"hello world";// ghi de dc tren consol
    sleep(1);
    gotoxy(0,0);
    cout<<"|"<<setw(20-1)<<setfill(' ')<<"";
	}
	cin.get();
	return 0;
}