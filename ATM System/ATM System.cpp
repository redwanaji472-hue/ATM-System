#include<iostream>
#include<vector>
#include<iomanip>
#include<string>
#include<fstream>
using namespace std;
struct sClient
{
	string AccountNumber;
	string PinCode;
	string Name;
	string PhoneNumber;
	double AccountBnur;
	bool markForDelete=false;
};
void LogInAccount(); 
void ShowQuickWithdrawScreen();
void ShowNormalWithdraw();
const string ClientFilleName = "Clients.txt";
sClient CarentClient;
void ShowMainMenue();
void GoToMainMenue();
enum enMainMenueOptions {
	eQucikWithdraw = 1, eNormalWithDraw = 2, eDeposit = 3,
	eCheckBalance = 4, eExit = 5
};


vector<string> SliptString(string S,string Dlim){
	int pos = 0;
	string Word = "";
	vector<string>vString;
	while ((pos = S.find(Dlim)) != std::string::npos) {
		Word = S.substr(0,pos);
		if (Word != "") {
			vString.push_back(Word);
		}
		S.erase(0, pos + Dlim.length());
	}

	if (S != "") {
		vString.push_back(S);
	}
	return vString;
}
sClient convertLineToRecord(string S,string Sperater="#//#") {
	sClient Client;
	vector<string>vString = SliptString(S, Sperater);
	Client.AccountNumber = vString[0];
	Client.PinCode = vString[1];
	Client.Name = vString[2];
	Client.PhoneNumber = vString[3];
	Client.AccountBnur =stod( vString[4]);
	return Client;
}

string ConvertRecordToLine(sClient Client,string Sperater = "#//#"){

	string StClinent = "";

	StClinent += Client.AccountNumber + Sperater;
	StClinent += Client.PinCode + Sperater;
	StClinent += Client.Name + Sperater;
	StClinent += Client.PhoneNumber + Sperater;
	StClinent += to_string( Client.AccountBnur);

	return StClinent;
}


vector<sClient>LoadClintDataToFile(string FillName) {

	vector<sClient>vClent;
	fstream MyFile;
	string Line;
	sClient Client;
	MyFile.open(FillName, ios::in);

	if (MyFile.is_open()) {

		while (getline(MyFile, Line))
		{

			Client = convertLineToRecord(Line);
			vClent.push_back(Client);
		
		}

		MyFile.close();
	
	}
	return vClent;
}


bool findClient(string AccountNumber, string PinCode, sClient& Clent) {


	vector<sClient>vClient = LoadClintDataToFile(ClientFilleName);
	for (sClient C : vClient)
	{

		if (C.AccountNumber == AccountNumber && C.PinCode == PinCode) {
			Clent = C;
			return true;
		}
	
	}

	return false;

}



vector<sClient>SaveClientDataToFile(string FileName, vector<sClient>vClient) {
	fstream MyFile;
	MyFile.open(FileName, ios::out);
	string DataLine;
	if (MyFile.is_open()) {
		for (sClient C : vClient)
		{
			if (C.markForDelete == false) {
				DataLine = ConvertRecordToLine(C);
				MyFile << DataLine << endl;
			}
		}
		MyFile.close();
	}
	return vClient;
}


bool DepoistAcxountBalans(string Account ,double Amount,vector<sClient>&vClient){
	char Anser = 'n';
	cout << "\n\nAre you sure you want perfrom this transaction? y/n ? ";
	cin >> Anser;
	if(Anser=='Y'||Anser=='y') {
		for (sClient&C : vClient)
		{
			if (C.AccountNumber == Account) {
				C.AccountBnur += Amount;
				SaveClientDataToFile(ClientFilleName, vClient);
				cout << "\n\nDone Successfully. New balance is: " << C.AccountBnur;
				return true;
			}
		}
	}
	return false;

}


short ReadQuickWithdrawOption() {
	short Choice = 0;
	while (Choice < 1 || Choice>9) {
		cout << "\nChoose what to do from [1] to [9] ? ";
		cin >> Choice;
	}
	return Choice;
}


short getQuickWithDrawAmount(short QuickWithdrawOption) {
	switch(QuickWithdrawOption){
	case 1:return 20;
	case 2:return 50;
	case 3:return 100;
	case 4:return 200;
	case 5:return 400;
	case 6:return 600;
	case 7:return 800;
	case 8:return 1000;
	default:return 0;
	}
}

void PerfromQuickWithdrawOption(short QuickWithdrawOption) {
	
	if (QuickWithdrawOption == 9) {
		return;
	}
	short WithDrawBalance = getQuickWithDrawAmount(QuickWithdrawOption);
	if (WithDrawBalance > CarentClient.AccountBnur) {
		cout << "\nThe amount exceeds your balance, make another choice.\n";
		cout << "Press Anykey to continue...";
		system("cls");
		ShowQuickWithdrawScreen();
		return;
	}
	vector <sClient>vClient = LoadClintDataToFile(ClientFilleName);
	DepoistAcxountBalans(CarentClient.AccountNumber, WithDrawBalance * -1, vClient);
	CarentClient.AccountBnur -= WithDrawBalance;
}



double ReadDepositAmount() {
	double Amount;
	cout << "Pleas Enter a Postive Deposit Amount ? ";
	cin >> Amount;
	while (Amount <= 0) {
		cout << "Pleas Enter a Postive Deposit Amount ? ";
		cin >> Amount;
	}
	return Amount;
}



void PerfromDepositOption() {
	double AmountDeposit = ReadDepositAmount();

	vector<sClient>vClilent = LoadClintDataToFile(ClientFilleName);
	DepoistAcxountBalans(CarentClient.AccountNumber, AmountDeposit, vClilent);
	CarentClient.AccountBnur += AmountDeposit;
}



void ShowDepositScreen() {
	cout << "============================================\n";
	cout << "\t\t Deposit Secreen \n";
	cout << "============================================\n";
	PerfromDepositOption();
}


void ShowBalansSecrren() {
	cout << "============================================\n";
	cout << "\t\t Check Balanse \n";
	cout << "============================================\n";
	cout << "Account Balans " << CarentClient.AccountBnur << endl;
	string S;
	cin >> S;
	GoToMainMenue();
}


int ReadWithDrawAmont() {
	int Amount = 0;
	cout << "Enter an Amount multiple of 5's ";

	cin >> Amount;

	while (Amount % 5 != 0) {

		cout << "Enter an Amount multiple of 5's ";
		cin >> Amount;
	
	}
	return Amount;
}



void PerfromNormalWithdrawOption() {
	int WithDrawBalans = ReadWithDrawAmont();

	if (WithDrawBalans > CarentClient.AccountBnur) {
		cout << "\nThe amount exceeds your balance, make another choice.\n";
		cout << "Press Anykey to continue...";
		system("pause>0");
		ShowNormalWithdraw();
		return;
	}
	vector <sClient>vClient = LoadClintDataToFile(ClientFilleName);
	DepoistAcxountBalans(CarentClient.AccountNumber, WithDrawBalans * -1, vClient);
	
	CarentClient.AccountBnur -= WithDrawBalans;
}



void ShowNormalWithdraw() {
	cout << "============================================\n";
	cout << "\t\t Normal Withdraw Secreen \n";
	cout << "============================================\n";
	PerfromNormalWithdrawOption();
}


void ShowQuickWithdrawScreen() {
	cout << "============================================\n";
	cout << "\t\t tQucik Withdraw Secreen \n";
	cout << "============================================\n";
	cout << "\t[1] 20\t\t[2] 50\n";
	cout << "\t[3] 100\t\t[4] 200\n";
	cout << "\t[5] 400\t\t[6] 600\n";
	cout << "\t[7] 800\t\t[8] 1000\n";
	cout << "\t[9] Exit\n";
	cout << "===========================================\n";
	cout << "Account Balanse = " << CarentClient.AccountBnur<<endl;
	PerfromQuickWithdrawOption(ReadQuickWithdrawOption());
}



void GoToMainMenue() {
	cout << "\n\nPress any key to go back to Main Menue...";
	system("pause>0");
	ShowMainMenue();
}



void PerfromMainMenueOption(enMainMenueOptions MainMenueOptions){
	switch (MainMenueOptions) {
	case enMainMenueOptions::eQucikWithdraw: {
		system("cls");
		ShowQuickWithdrawScreen();
		GoToMainMenue();
		break;
	}
	case enMainMenueOptions::eNormalWithDraw: {
		system("cls");
		ShowNormalWithdraw();
		GoToMainMenue();
		break;
	}
	case enMainMenueOptions::eDeposit: {
		system("cls");
		ShowDepositScreen();
		GoToMainMenue();
		break;
	}
	case enMainMenueOptions::eCheckBalance: {
		system("cls");
		ShowBalansSecrren();
		GoToMainMenue();
		break;
	}
	case enMainMenueOptions::eExit: {
		system("cls");
		LogInAccount();
		GoToMainMenue();
		break;
	}
	default:
		break;

  }
}
short ReadMainMenueOption()
{
	cout << "Choose what do you want to do? [1 to 5]? ";
	short Choice = 0;
	cin >> Choice;

	return Choice;
}

void ShowMainMenue()
{
	system("cls");
	cout << "===========================================\n";
	cout << "\t\tATM Main Menue Screen\n";
	cout << "===========================================\n";
	cout << "\t[1] Quick Withdraw.\n";
	cout << "\t[2] Normal Withdraw.\n";
	cout << "\t[3] Deposit\n";
	cout << "\t[4] Check Balance.\n";
	cout << "\t[5] Logout.\n";
	cout << "===========================================\n";
	PerfromMainMenueOption(enMainMenueOptions( ReadMainMenueOption()));
}



bool LogInFileds(string AccountNumber, string PinCode) {
	if (findClient(AccountNumber,PinCode, CarentClient)) {
		return true;
	}
	return false;
}
void LogInAccount() {
	bool LodInFiled = false;
	string Account, Pin;
	do
	{
		system("cls");
	cout << "\n-----------------------------------\n";
	cout << "\tLogIn  Screen";
	cout << "\n-----------------------------------\n";
	if (LodInFiled) {
		cout << "Invalid Account oR Pin";
	}
	cout << "pleas Enter Account Number ";
	cin >> Account;
	cout << "pleas Enter Pin Code ";
	cin >> Pin;
	LodInFiled = !LogInFileds(Account, Pin);
	} while (LodInFiled);
	ShowMainMenue();
}
int main() {
	LogInAccount();
}