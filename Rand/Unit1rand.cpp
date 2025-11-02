//---------------------------------------------------------------------------

#include <vcl.h>
#pragma hdrstop
 #include <jpeg.hpp>
#include "Unit1rand.h"
//---------------------------------------------------------------------------
#pragma package(smart_init)
#pragma resource "*.dfm"
TForm1 *Form1;
int lot=0;
int vic=0;
const int KOL_LOT=7; //Количество лотов, это количество участников делить
                     //   на 5 с округлением в большую сторону.
TLabel* vvv[5];
AnsiString priz[]={   // Размер массива на 1 больше, чем количество лотов.
"Разыгрываем приз - 1 бесплатное занятие",
"Разыгрываем приз - 1 бесплатное занятие",
"Разыгрываем приз - 1 бесплатное занятие",
"Разыгрываем приз - 2 бесплатных занятия",
"Разыгрываем приз - 3 бесплатных занятия",
"Разыгрываем приз - 2 бесплатных занятия + мышка",
"Разыгрываем приз - 4 бесплатных занятия",
"Розыгрыш окончен - поздравляем победителей"
} ;

//---------------------------------------------------------------------------
__fastcall TForm1::TForm1(TComponent* Owner)
        : TForm(Owner)
{
vvv[0]=Label1;
vvv[1]=Label2;
vvv[2]=Label3;
vvv[3]=Label4;
vvv[4]=Label5;
srand(time(0));
Graphics::TBitmap * Bitmap = new Graphics::TBitmap;
TJPEGImage * examp = new TJPEGImage;

examp->LoadFromFile("logo.jpg");
Bitmap->Assign(examp);
Image1->Picture->Bitmap=Bitmap;

examp->LoadFromFile("fon.jpg");
Bitmap->Assign(examp);
Image2->Picture->Bitmap=Bitmap;

delete examp;
Button1->Caption=priz[lot++];
}
//---------------------------------------------------------------------------
void __fastcall TForm1::Button1Click(TObject *Sender)
{
for (int i=0;i<5;i++)
    {
    vvv[i]->Caption="";
    vvv[i]->Visible=false;
    }

if (lot<KOL_LOT) // Выводим победителей по 5.
  {
  Button2->Visible=false;
  for (int i=0;i<5;i++)
    {
    vic=rand()%maxchel;
    while ( c[vic]==NULL)
      vic=rand()%maxchel;
    vvv[i]->Caption=c[vic];
    vvv[i]->Visible=true;
    c[vic]=NULL;
    }
  Label6->Visible=true;
  Label6->Caption=priz[lot-1].Delete(1,19)+" выиграли:";
  Button1->Caption=priz[lot++];
  }
else       // Для последнего лота выводим всех оставшихся (<=5).
  {
  Label6->Visible=true;
  Label6->Caption=priz[lot-1].Delete(1,19)+" выиграли:";
  int i=0;
  for(int k=0;k<maxchel;k++)
     if (c[k]!=NULL)
        {
        vvv[i]->Caption=c[k];
        vvv[i++]->Visible=true;
        }
  Button1->Caption="Розыгрыш окончен - поздравляем победителей";
  Button1->Enabled=false;
  }
}
//---------------------------------------------------------------------------
void __fastcall TForm1::Timer1Timer(TObject *Sender)
{
vic=rand()%maxchel;
Button2->Caption=c[vic];
//Button2->Caption=IntToStr(vic);
}
//---------------------------------------------------------------------------











