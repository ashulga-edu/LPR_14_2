#include <vcl.h>
#pragma hdrstop

#include "LPR13_2_Main.h"
#include "LPR13_2_DM.h"

#pragma package(smart_init)
#pragma resource "*.dfm"

#include <IniFiles.hpp>

TMainForm *MainForm;

__fastcall TMainForm::TMainForm(TComponent* Owner)
    : TForm(Owner)
{
}

void __fastcall TMainForm::btnAddRentClick(TObject *Sender)
{
	try
    {
        dmVideo->tblRent->Insert();
    }
    catch (Exception &e)
    {
        ShowMessage(e.Message);
    }
}
void __fastcall TMainForm::btnEditRentClick(TObject *Sender)
{
	try
    {
        dmVideo->tblRent->Edit();
    }
    catch (Exception &e)
    {
        ShowMessage(e.Message);
	}
}
void __fastcall TMainForm::btnDeleteRentClick(TObject *Sender)
{
    if (Application->MessageBox(L"Видалити поточний запис?", L"Підтвердження", MB_YESNO | MB_ICONQUESTION) != IDYES)
		return;
	try
    {
        dmVideo->tblRent->Delete();
    }
    catch (Exception &e)
    {
        ShowMessage(e.Message);
    }
}
void __fastcall TMainForm::btnSaveRentClick(TObject *Sender)
{
	try
    {
        if (dmVideo->tblRent->State == dsEdit || dmVideo->tblRent->State == dsInsert)
            dmVideo->tblRent->Post();
    }
    catch (Exception &e)
    {
        ShowMessage(e.Message);
    }
}
void __fastcall TMainForm::btnCancelRentClick(TObject *Sender)
{
	try
    {
        if (dmVideo->tblRent->State == dsEdit || dmVideo->tblRent->State == dsInsert)
            dmVideo->tblRent->Cancel();
    }
    catch (Exception &e)
    {
        ShowMessage(e.Message);
	}
}
void __fastcall TMainForm::btnSortApplyClick(TObject *Sender)
{
	try
    {
        UnicodeString f = cbSortField->Text.Trim();
        if (f.IsEmpty())
            return;

        if (f.Pos(L" ") > 0 || f.Pos(L"(") > 0 || f.Pos(L")") > 0)
            f = L"[" + f + L"]";

        dmVideo->tblCassettes->Sort = f;
    }
    catch (Exception &e)
    {
        ShowMessage(e.Message);
	}
}
void __fastcall TMainForm::btnSortResetClick(TObject *Sender)
{
	try
    {
        dmVideo->tblCassettes->Sort = L"";
    }
    catch (Exception &e)
    {
        ShowMessage(e.Message);
    }
}
void __fastcall TMainForm::btnFilterApplyClick(TObject *Sender)
{
	try
    {
        UnicodeString t = edFilterText->Text.Trim();

        if (t.IsEmpty())
        {
            dmVideo->tblCassettes->Filtered = false;
            dmVideo->tblCassettes->Filter = L"";
            return;
        }

        t = StringReplace(t, L"'", L"''", TReplaceFlags() << rfReplaceAll);
        dmVideo->tblCassettes->Filter = L"[Назва_касети] LIKE '" + t + L"%'";
        dmVideo->tblCassettes->Filtered = true;
    }
    catch (Exception &e)
    {
        ShowMessage(e.Message);
	}
}
void __fastcall TMainForm::btnFilterResetClick(TObject *Sender)
{
	try
    {
        dmVideo->tblCassettes->Filtered = false;
        dmVideo->tblCassettes->Filter = L"";
        edFilterText->Clear();
    }
    catch (Exception &e)
    {
        ShowMessage(e.Message);
	}
}
void __fastcall TMainForm::btnSearchClick(TObject *Sender)
{
	try
    {
        UnicodeString t = edSearchText->Text.Trim();
        if (t.IsEmpty())
            return;

        bool ok = dmVideo->tblCassettes->Locate(L"Назва_касети", t,
            TLocateOptions() << loPartialKey << loCaseInsensitive);

        if (!ok)
            ShowMessage(L"Не знайдено");
    }
    catch (Exception &e)
    {
        ShowMessage(e.Message);
	}
}
void __fastcall TMainForm::btnQuery1Click(TObject *Sender)
{
    try
    {
        dmVideo->qryQueries->Close();
        dmVideo->qryQueries->SQL->Clear();

        dmVideo->qryQueries->SQL->Add(
            L"SELECT r.[Код_операції], c.[Назва_касети], "
            L"cl.[Прізвище] & ' ' & cl.[Ім'я] & ' ' & cl.[Побатькові] AS [Клієнт], "
            L"r.[Дата_видачі], r.[Дата_прийому], r.[Кількість_копій], r.[Відмітка_повернення], r.[Дата_повернення] "
            L"FROM ([Пункт_прокату] AS r "
            L"INNER JOIN [Касети] AS c ON r.[Код_касети] = c.[Код_касети]) "
            L"INNER JOIN [Клієнт] AS cl ON r.[Код_клієнта] = cl.[Код_клієнта] "
            L"ORDER BY r.[Код_операції]"
        );

		dmVideo->qryQueries->Open();
	for (int i = 0; i < gridQueries->Columns->Count; i++)
{
    TColumn *c = gridQueries->Columns->Items[i];
    if (c->Width > 220) c->Width = 220;
    if (c->Width < 60)  c->Width = 60;
}

    }
    catch (Exception &e)
    {
        ShowMessage(e.Message);
	}
}
void __fastcall TMainForm::btnQuery2Click(TObject *Sender)
{
	try
    {
        dmVideo->qryQueries->Close();
        dmVideo->qryQueries->SQL->Clear();

        dmVideo->qryQueries->SQL->Add(
            L"SELECT c.[Назва_касети], Count(r.[Код_операції]) AS [Кількість_прокатів] "
            L"FROM [Касети] AS c "
            L"LEFT JOIN [Пункт_прокату] AS r ON r.[Код_касети] = c.[Код_касети] "
            L"GROUP BY c.[Назва_касети] "
            L"ORDER BY Count(r.[Код_операції]) DESC"
        );

		dmVideo->qryQueries->Open();
	for (int i = 0; i < gridQueries->Columns->Count; i++)
{
    TColumn *c = gridQueries->Columns->Items[i];
    if (c->Width > 220) c->Width = 220;
    if (c->Width < 60)  c->Width = 60;
}

    }
    catch (Exception &e)
    {
        ShowMessage(e.Message);
	}
}
void __fastcall TMainForm::btnQuery3Click(TObject *Sender)
{
	try
    {
        dmVideo->qryQueries->Close();
        dmVideo->qryQueries->SQL->Clear();

        dmVideo->qryQueries->SQL->Add(
            L"SELECT r.[Код_операції], c.[Назва_касети], "
            L"cl.[Прізвище] & ' ' & cl.[Ім'я] AS [Клієнт], "
            L"r.[Дата_видачі], r.[Кількість_копій] "
            L"FROM ([Пункт_прокату] AS r "
            L"INNER JOIN [Касети] AS c ON r.[Код_касети] = c.[Код_касети]) "
            L"INNER JOIN [Клієнт] AS cl ON r.[Код_клієнта] = cl.[Код_клієнта] "
            L"WHERE r.[Відмітка_повернення] = False "
            L"ORDER BY r.[Дата_видачі] DESC"
        );

		dmVideo->qryQueries->Open();
	for (int i = 0; i < gridQueries->Columns->Count; i++)
{
    TColumn *c = gridQueries->Columns->Items[i];
    if (c->Width > 220) c->Width = 220;
    if (c->Width < 60)  c->Width = 60;
}
    }
    catch (Exception &e)
    {
        ShowMessage(e.Message);
	}
}
void __fastcall TdmVideo::tblRenttblRentRentClientSurnameChange(TField *Sender)
{
}

