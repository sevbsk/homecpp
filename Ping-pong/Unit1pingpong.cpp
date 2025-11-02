//---------------------------------------------------------------------------

#include <vcl.h>
#pragma hdrstop

#include "Unit1pingpong.h"
//---------------------------------------------------------------------------
#pragma package(smart_init)
#pragma resource "*.dfm"
TForm1 *Form1;
int x, y; // положение м€чика
int dx, dy; // приращение координат
int r; // радиус м€чика
TColor cBall; // цвет м€чика
TColor cBack; // цвет пол€
int wp, hp; // размер пол€ (формы)
// это переменные дл€ управлени€ движением ракетки
int rd; // 0 - ракетка не движетс€; 1 - движетс€
// влево; 2 - движетс€ вправо
int rx1, rx2; // координаты X концов ракетки
int ry; // координата Y концов ракетки
int rdx; // шаг перемещени€ ракетки

//---------------------------------------------------------------------------
__fastcall TForm1::TForm1(TComponent* Owner)
        : TForm(Owner)
{
r = 5; // ДВДpДtДyДЕДГ Д}ДСДЙДyД{Дp
x = r; y = 50; // Д~ДpДЙДpД|ДОД~ДАДu ДБДАД|ДАДwДuД~ДyДu Д}ДСДЙДyД{Дp
dx = 1;
dy = 1;
cBall = (TColor)RGB(217, 217, 25); // ДИДrДuДД Д}ДСДЙДyД{Дp
cBack = (TColor)RGB(33, 94, 33); // ДИДrДuДД ДБДАД|ДС
Form1->Color = cBack;
wp = Form1->ClientWidth;
hp = Form1->ClientHeight;
rd = 0; // ДВДpД{ДuДДД{Дp Д~Дp Д}ДuДГДДДu (Д~Дu ДtДrДyДwДuДДДГДС)
rx1 = 100;
rx2 = 125;
ry = Form1->ClientHeight - 20; // ДВДpДГДГДДДАДСД~ДyДu ДtДА Д~ДyДwД~ДuДz
// ДsДВДpД~ДyДИДН ДЖДАДВД}ДН 20 ДБДyД{ДГДuД|ДuДz
rdx = 2; // ДКДpДs ДtДrДyДwДuД~ДyДС ДВДpД{ДuДДД{Дy
// Д~ДpДГДДДВДАДzД{Дp ДДДpДzД}ДuДВДp
Timer1->Interval = 10;
Timer1->Enabled = true;

}
//---------------------------------------------------------------------------
void __fastcall TForm1::FormPaint(TObject *Sender)
{
Form1->Canvas->Pen->Color = clRed;
Form1->Canvas->Rectangle(rx1, ry, rx2, ry+1);        
}
//---------------------------------------------------------------------------
void __fastcall TForm1::Timer1Timer(TObject *Sender)
{
// стереть изображение м€ча
Form1->Canvas->Pen->Color = cBack;
Form1->Canvas->Ellipse(x,y,x+r,y+r);
// ** вычислить новое положение м€ча **
if ( dx > 0 )
{
// м€ч движетс€ вправо
if ( x + dx + r > wp ) dx = - dx;
}
else
// м€ч движетс€ влево
if ( x + dx - r < 0 ) dx = -dx;
if ( dy > 0 )
{
// м€ч движетс€ вниз
if ((x >= rx1) && (x <= rx2 -r) && (y == ry - r - 1) )
// м€чик попал в ракетку
dy = - dy;
else
if ( y + dy + r > Form1->ClientHeight ) dy = -dy;
}
else
{
// м€ч движетс€ вверх
if ((x >= rx1) && (x <= rx2) && (y >= ry - r) && (y <=
ry + r) )
{
// ћ€чик отскочил от нижней стенки и попал в
// ракетку снизу.
// „тобы не было дырок в ракетке, перерисуем ее.
Form1->Canvas->Pen->Color = clRed;
Form1->Canvas->Rectangle(rx1, ry, rx2, ry+1);
}
if ( y + dy - r < 0 ) dy = -dy;
}
x += dx;
y += dy;
// нарисовать м€ч в новой точке
Form1->Canvas->Pen->Color = cBall;
Form1->Canvas->Ellipse(x,y,x+r,y+r);
// *** ракетка ***
if ( rd != 0 )
{
// игрок нажал и удерживает одну из клавиш
// "стрелка вправо" или "стрелка влево"
// (см. FormKeyDown )
if ( rd == 1 )
{
// вправо
if ( rx2 < wp )
{
// стереть часть слева
Form1->Canvas->Pen->Color = cBack;
Form1->Canvas->Rectangle(rx1, ry, rx1 + rdx,
ry + 1);
// дорисовать часть справа
Form1->Canvas->Pen->Color = clRed;
Form1->Canvas->Rectangle (rx2, ry, rx2 + rdx,
ry + 1);
rx1 += rdx;
rx2 += rdx;
}
}
else
// влево
if (rx1 > 1 )
{ // стереть часть справа
Form1->Canvas->Pen->Color = cBack;
Form1->Canvas->Rectangle (rx2, ry, rx2 - rdx,
ry+1);
// дорисовать слева
Form1->Canvas->Pen->Color = clRed;
Form1->Canvas->Rectangle(rx1 - rdx, ry, rx1 +
rdx, ry+1);
rx1 -= rdx;
rx2 -= rdx;
}
}
}
//---------------------------------------------------------------------------
void __fastcall TForm1::FormKeyDown(TObject *Sender, WORD &Key,
      TShiftState Shift)
{
 if (rd != 0 )
// пользователь удерживает клавишу, ракетка движетс€
return;
switch ( Key )
{
case VK_LEFT : // Ўаг (стрелка) право
rd = 2; break;
case VK_RIGHT : // Ўаг (стрелка) влево
rd = 1; break;
}       
}
//---------------------------------------------------------------------------
void __fastcall TForm1::FormKeyUp(TObject *Sender, WORD &Key,
      TShiftState Shift)
{
rd = 0;        
}
//---------------------------------------------------------------------------
