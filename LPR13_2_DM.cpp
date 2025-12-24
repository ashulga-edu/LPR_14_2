#include <vcl.h>
#pragma hdrstop

#include "LPR13_2_DM.h"
#include <Vcl.Forms.hpp>
#include <Vcl.Dialogs.hpp>

#pragma package(smart_init)
#pragma classgroup "Vcl.Controls.TControl"
#pragma resource "*.dfm"

TdmVideo *dmVideo;

__fastcall TdmVideo::TdmVideo(TComponent* Owner)
    : TDataModule(Owner)
{
}

void __fastcall TdmVideo::DataModuleCreate(TObject *Sender)
{
    try
    {
        tblCassettes->Active = false;
        tblClients->Active = false;
        tblRent->Active = false;

        conVideo->Connected = false;
        conVideo->LoginPrompt = false;

        String dbPath = ExtractFilePath(Application->ExeName) + "Video.mdb";

        conVideo->ConnectionString =
            "Provider=Microsoft.Jet.OLEDB.4.0;Data Source=" + dbPath +
            ";Persist Security Info=False";

        conVideo->Connected = true;

        tblCassettes->Open();
        tblClients->Open();
        tblRent->Open();
    }
    catch (Exception &e)
    {
        ShowMessage(L"Помилка відкриття БД:\n" + e.Message);
    }
}

void __fastcall TdmVideo::tblRentCalcFields(TDataSet *DataSet)
{
    double price = 0;
    int copies = 0;

    TField *fPrice = DataSet->FindField(L"RentPrice");
    if (fPrice && !fPrice->IsNull)
        price = fPrice->AsFloat;

    TField *fCopies = DataSet->FindField(L"Кількість_копій");
    if (fCopies && !fCopies->IsNull)
        copies = fCopies->AsInteger;

    TField *fSum = DataSet->FindField(L"Sum");
    if (!fSum)
        fSum = DataSet->FindField(L"Сума");

    if (fSum)
        fSum->AsFloat = price * copies;
}
void __fastcall TdmVideo::tblRentAfterInsert(TDataSet *DataSet)
{
	try
    {
        DataSet->FieldByName(L"Дата_видачі")->AsDateTime = Date();
        DataSet->FieldByName(L"Відмітка_повернення")->AsBoolean = false;
        DataSet->FieldByName(L"Кількість_копій")->AsInteger = 1;
    }
    catch (...)
    {
	}
}
