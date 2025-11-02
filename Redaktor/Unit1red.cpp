//---------------------------------------------------------------------------

#include <vcl.h>
#pragma hdrstop

#include "Unit1red.h"
#include "Unit2about.h"
//---------------------------------------------------------------------------
#pragma package(smart_init)
#pragma resource "*.dfm"
TForm1 *Form1;
AnsiString fn;
//---------------------------------------------------------------------------
__fastcall TForm1::TForm1(TComponent* Owner)
        : TForm(Owner)
{
fn = "";
SpeedButton1->OnClick = N4Click;
SpeedButton2->OnClick = N5Click;
}

bool __fastcall TForm1::SaveText()
{
if ( fn == "" )
{
SaveDialog1->Options << ofPathMustExist
<< ofOverwritePrompt;
if ( SaveDialog1->Execute() )
fn = SaveDialog1->FileName;
else
return false;
}
RichEdit1->Lines->SaveToFile(fn);
return true;
}

//---------------------------------------------------------------------------
void __fastcall TForm1::N5Click(TObject *Sender) //Сохранение
{
if ( SaveText() )
{
RichEdit1->Modified = false;
Form1->Caption = "Микро редактор - " + fn;
}
}
//---------------------------------------------------------------------------
void __fastcall TForm1::N4Click(TObject *Sender) //Чтение
{
int r;
if ( RichEdit1->Modified )
{
r = MessageDlg("Текст был изменён. Сохранить изменения?",
mtWarning, TMsgDlgButtons() << mbYes << mbNo << mbCancel, 0);
if ( r == mrCancel )
return;
if ( ( r == mrYes ) && ( ! SaveText() ))
return;
}

OpenDialog1->FileName = "*.txt";
OpenDialog1->Options << ofPathMustExist << ofFileMustExist;
if ( OpenDialog1->Execute())
{
RichEdit1->Lines->LoadFromFile(OpenDialog1->FileName);
RichEdit1->Modified = false;
Form1->Caption = "Микро редактор - " + OpenDialog1->FileName;
fn = OpenDialog1->FileName;
}
}
//---------------------------------------------------------------------------
void __fastcall TForm1::N6Click(TObject *Sender)    // Выход
{
 Form1->Close();
}
//---------------------------------------------------------------------------
void __fastcall TForm1::FormCloseQuery(TObject *Sender, bool &CanClose)
{
  int r;
if ( RichEdit1->Modified ) // текст изменен
{
r = MessageDlg("Текст был изменен.\n"
"Сохранить изменения?",
mtWarning, TMsgDlgButtons()
<< mbYes << mbNo << mbCancel, 0);
switch ( r )
{
case mrYes : // пользователь щелкнул на кнопке Yes
if ( ! SaveText() )
CanClose = false; // окно не закрывать
break;
case mrCancel : // пользователь щелкнул на Cancel
CanClose = false; // продолжить работу
// c текстом
}
}      
}
//---------------------------------------------------------------------------
void __fastcall TForm1::N2Click(TObject *Sender)  // Инвертируем панель инструментов
{
 // скрыть/отобразить панель инструментов
ToolBar1->Visible = ! ToolBar1->Visible;
// поставить/убрать "галочку" в меню Параметры/Панель
// инструментов
N2->Checked = ! N2->Checked;
}
//---------------------------------------------------------------------------
void __fastcall TForm1::N3Click(TObject *Sender)
{
 TForm2 *AboutForm;
// свойству Position формы AboutForm надо присвоить
// значение poOwnerForm
AboutForm = new TForm2 (this);
AboutForm->ShowModal();
delete AboutForm;
}
//---------------------------------------------------------------------------

void __fastcall TForm2::Button1Click(TObject *Sender)
{

 ModalResult = mrOk;

}