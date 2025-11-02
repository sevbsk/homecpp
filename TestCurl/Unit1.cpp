//---------------------------------------------------------------------------

#include <vcl.h>
#include <curl/curl.h>
#include <windows.h>
#pragma hdrstop

#include "Unit1.h"
//---------------------------------------------------------------------------
#pragma package(smart_init)
#pragma resource "*.dfm"
TForm1 *Form1;

typedef CURL* (*CURL_EASY_INIT)();
typedef CURLcode (*CURL_EASY_PERFORM)(CURL*);

//---------------------------------------------------------------------------
__fastcall TForm1::TForm1(TComponent* Owner)
        : TForm(Owner)
{

}
//---------------------------------------------------------------------------

void __fastcall TForm1::Button1Click(TObject *Sender)
{
HINSTANCE hLib = LoadLibrary("libcurl.dll");
    if (hLib) {
        CURL_EASY_INIT curl_easy_init = (CURL_EASY_INIT)GetProcAddress(hLib, "curl_easy_init");
        CURL_EASY_PERFORM curl_easy_perform = (CURL_EASY_PERFORM)GetProcAddress(hLib, "curl_easy_perform");

        if (curl_easy_init && curl_easy_perform) {
            CURL* curl = curl_easy_init();
            if (curl) {
                curl_easy_setopt(curl, CURLOPT_URL, "http://example.com");
                CURLcode res = curl_easy_perform(curl);
            }
        }
        FreeLibrary(hLib);
    }
}
//---------------------------------------------------------------------------
