//---------------------------------------------------------------------------

#include <vcl.h>
#pragma hdrstop

#include "Unit1sorttemp.h"
//---------------------------------------------------------------------------
#pragma package(smart_init)
#pragma resource "*.dfm"
TForm1 *Form1;
int f;
//---------------------------------------------------------------------------
__fastcall TForm1::TForm1(TComponent* Owner)
        : TForm(Owner)
{
MonthCalendar1->ShowTodayCircle = false;
MonthCalendar1->Date = Now();
Button1->Enabled = false;
}








//---------------------------------------------------------------------------

void __fastcall TForm1::N1Click(TObject *Sender)
{
ShowMessage("И что ты хочешь открыть?");
}
//---------------------------------------------------------------------------

void __fastcall TForm1::N2Click(TObject *Sender)
{
ShowMessage("И что ты хочешь Сохранить?");
}




//---------------------------------------------------------------------------
void __fastcall TForm1::Edit1Change(TObject *Sender)
{
if ( (Edit1->Text.Length() == 0 ) || ( (Edit1->Text.Length() == 1) &&
(Edit1->Text[1] == '-') ) )
Button1->Enabled = false;
else
Button1->Enabled = true;
}
//---------------------------------------------------------------------------








void __fastcall TForm1::Button1Click(TObject *Sender)
{
//Записываем температуру
AnsiString st, fn,d=MonthCalendar1->Date.DateString();
int kolz=50, day, m, y, kb,realkz=0;

fn="meteo"+d.SubString(4,2)+".txt";

if ( FileExists(fn) )
        f = FileOpen(fn,fmOpenWrite);
else
        f = FileCreate(fn);


st = "Дата:\r\n"+MonthCalendar1->Date.DateString() + "\r\nТемпература:\r\n" +
Edit1->Text + " оС\r\n";

if ( f != -1 )
{
FileSeek(f,0,2);

FileWrite(f,st.c_str(),st.Length());

FileClose(f);
Button1->Enabled = false;

}
else
{

ShowMessage("Oшибка доступа к файлу: ни открыть,"
"ни создать не получилось");
}





}
//---------------------------------------------------------------------------





void __fastcall TForm1::Edit1KeyPress(TObject *Sender, char &Key)
{
if (( Key >= '0') && (Key <= '9'))
return;

if ( ( Key == '.') || (Key == ','))
{
Key = ',';
if ( Edit1->Text.Pos(',') != 0 )
Key = 0;
return;
}
if ( Key == 8)
return;
if ((Key == '-') && (Edit1->Text.Length() == 0))

return;

Key = 0;        
}







//---------------------------------------------------------------------------

void __fastcall TForm1::MonthCalendar1Click(TObject *Sender)
{
Edit1->Text = ""; // очистить поле ввода температуры
Edit1->SetFocus();        
}
//---------------------------------------------------------------------------


void __fastcall TForm1::Button2Click(TObject *Sender)
{
//Сортируем файл с температурой
AnsiString st, fn,d=MonthCalendar1->Date.DateString();
int kolz=50, minnom,minday, day, kb,realkz=0;
char **buf=new char* [kolz];

for (int i=0;i<kolz;i++)
{
 *(buf+i)= new char [45];
}
char *p;
char *p1;

fn="meteo"+d.SubString(4,2)+".txt";

if ( FileExists(fn) )
        f = FileOpen(fn,fmOpenRead);
else
        f = FileCreate(fn);

if ( f != -1 )
  {
  FileSeek(f,0,0);
  do
    {
    p=*(buf+realkz);
    p1=p;
    FileRead (f,p,33);
    p+=33;
    do
      {
      d=FileRead (f,p,1);
      p++;
      }
    while (*(p-1)!='\n');
    *p='\0';
    p++;
    realkz++;
    d=FileRead (f,p,1);
    FileSeek(f,-1,1);
    }
  while (d!=0);
FileClose(f);
//Сортировка
for (int i=0;i<realkz;i++)
{
  minnom=i;
  st=AnsiString(*(buf+i));
  minday=StrToInt(st.SubString(8,2))+
         StrToInt(st.SubString(11,2))*30+
         StrToInt(st.SubString(14,4))*365;
  for (int k=i+1;k<realkz;k++)
  {
  st=AnsiString(*(buf+k));
  day=StrToInt(st.SubString(8,2))+
         StrToInt(st.SubString(11,2))*30+
         StrToInt(st.SubString(14,4))*365;
  if (day<minday)
    {
    minday=day;
    minnom=k;
    }

  }
  p=*(buf+minnom);
  *(buf+minnom)=*(buf+i);
  *(buf+i)=p;
}

}
else
{

ShowMessage("Oшибка доступа к файлу на чтение: ни открыть,"
"ни создать не получилось");
}

if ( FileExists(fn) )
        f = FileOpen(fn,fmOpenWrite);
else
        f = FileCreate(fn);

if ( f != -1 )
{
FileSeek(f,0,0);
for (int i=0;i<realkz;i++)
{
FileWrite(f, *(buf+i),strlen(*(buf+i)));
}
FileClose(f);
Button1->Enabled = false;

}
else
{

ShowMessage("Oшибка доступа к файлу на запись: ни открыть,"
"ни создать не получилось");
}




}
//---------------------------------------------------------------------------

