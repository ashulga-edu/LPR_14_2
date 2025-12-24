#ifndef LPR13_2_MainH
#define LPR13_2_MainH

#include <System.Classes.hpp>
#include <Vcl.Controls.hpp>
#include <Vcl.StdCtrls.hpp>
#include <Vcl.Forms.hpp>
#include <Vcl.ComCtrls.hpp>
#include <Vcl.DBGrids.hpp>
#include <Vcl.DBCtrls.hpp>
#include <Vcl.ExtCtrls.hpp>
#include <Vcl.Grids.hpp>
#include <Data.DB.hpp>
#include <Vcl.Buttons.hpp>
#include <Vcl.Mask.hpp>

class TMainForm : public TForm
{
__published:
    TPageControl *pagesMain;

    TTabSheet *tabRent;
    TTabSheet *tabCassettes;
    TTabSheet *tabClients;

    TDBNavigator *navRent;
    TDBGrid *gridRent;

    TDBNavigator *navCassettes;
    TDBGrid *gridCassettes;
    TDBMemo *memCassInfo;

    TDBNavigator *navClients;
    TDBGrid *gridClients;
    TDBMemo *memClientInfo;
	TTabSheet *tsRentForm;
	TTabSheet *tsTools;
	TTabSheet *tsQueries;
	TGroupBox *gbRent;
	TLabel *lblCassette;
	TLabel *lblClient;
	TLabel *lblDateOut;
	TLabel *lblDateIn;
	TLabel *lblCopies;
	TLabel *lblReturnDate;
	TDBLookupComboBox *lcCassette;
	TDBLookupComboBox *lcClient;
	TDBEdit *edDateOut;
	TDBEdit *edDateIn;
	TDBEdit *edCopies;
	TDBEdit *edReturnDate;
	TDBCheckBox *cbReturned;
	TButton *btnAddRent;
	TButton *btnEditRent;
	TButton *btnDeleteRent;
	TButton *btnSaveRent;
	TButton *btnCancelRent;
	TDBGrid *gridToolsCassettes;
	TGroupBox *gbSort;
	TGroupBox *gbFilter;
	TGroupBox *gbSearch;
	TLabel *lblSortField;
	TComboBox *cbSortField;
	TButton *btnSortApply;
	TButton *btnSortReset;
	TLabel *lblFilterText;
	TEdit *edFilterText;
	TButton *btnFilterApply;
	TButton *btnFilterReset;
	TLabel *lblSearchText;
	TEdit *edSearchText;
	TButton *btnSearch;
	TDBGrid *gridQueries;
	TGroupBox *gbQueries;
	TButton *btnQuery1;
	TButton *btnQuery2;
	TButton *btnQuery3;
	void __fastcall btnAddRentClick(TObject *Sender);
	void __fastcall btnEditRentClick(TObject *Sender);
	void __fastcall btnDeleteRentClick(TObject *Sender);
	void __fastcall btnSaveRentClick(TObject *Sender);
	void __fastcall btnCancelRentClick(TObject *Sender);
	void __fastcall btnSortApplyClick(TObject *Sender);
	void __fastcall btnSortResetClick(TObject *Sender);
	void __fastcall btnFilterApplyClick(TObject *Sender);
	void __fastcall btnFilterResetClick(TObject *Sender);
	void __fastcall btnSearchClick(TObject *Sender);
	void __fastcall btnQuery1Click(TObject *Sender);
	void __fastcall btnQuery2Click(TObject *Sender);
	void __fastcall btnQuery3Click(TObject *Sender);

public:
    __fastcall TMainForm(TComponent* Owner);
};

extern PACKAGE TMainForm *MainForm;

#endif

