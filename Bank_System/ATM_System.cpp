#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <iomanip>
#include "Important_Functions.h"

using namespace std;

string ClientsFileName = "../Bank_Data/Clients.txt";

enum en_ATM_Main_Screen_Components {

	  ATM_QuickWithdraw = 1
	, ATM_NormalWithdraw
	, ATM_Deposit
	, ATM_CheckBalance
	, ATM_Logout
};

struct stClients {

	string AccountNumber;
	string PINCode;
	string ClientName;
	string PhoneNumber;
	double AccountBalance;
	bool MarkToDelete = false;

};

stClients Current_Client_In_ATM;

stClients ConvertClientDataLineToRecord(string line, string Delim = "#//#") {

	stClients ClientRecord;

	vector <string> vRecord = Vector::Split(line, Delim);

	ClientRecord.AccountNumber = vRecord.at(0);
	ClientRecord.PINCode = vRecord.at(1);
	ClientRecord.ClientName = vRecord.at(2);
	ClientRecord.PhoneNumber = vRecord.at(3);
	ClientRecord.AccountBalance = stod(vRecord.at(4));

	return ClientRecord;

}

string ConvertRecordToClientDataLine(stClients Client, string Delim = "#//#") {

	string ClientDataLine = "";

	ClientDataLine += Client.AccountNumber + Delim;
	ClientDataLine += Client.PINCode + Delim;
	ClientDataLine += Client.ClientName + Delim;
	ClientDataLine += Client.PhoneNumber + Delim;
	ClientDataLine += to_string(Client.AccountBalance);

	return ClientDataLine;
}

vector <stClients> LoadClientsRecordFromFile(string ClientsFileName) {

	vector <stClients> vClientRecord;
	fstream ClientsFile;

	ClientsFile.open(ClientsFileName, ios::in);

	if (ClientsFile.is_open()) {

		string line;

		while (getline(ClientsFile, line)) {

			if (!line.empty())
				vClientRecord.push_back(ConvertClientDataLineToRecord(line));
		}
		ClientsFile.close();
	}
	return vClientRecord;
}

void LoadClientsRecordToFile(vector <stClients>& vClientRecord, string& ClientsFileName) {

	fstream ClientsFile;

	ClientsFile.open(ClientsFileName, ios::out);

	if (ClientsFile.is_open()) {

		for (stClients& Record : vClientRecord) {

			if (Record.MarkToDelete == false)
			{
				ClientsFile << ConvertRecordToClientDataLine(Record) << endl;
			}


		}

		ClientsFile.close();
	}
}

bool Client_To_ATM_Login_Check(vector <stClients> vClientRecord, string AccountNumber, string PINCode) {

	for (stClients& C : vClientRecord) {

		if (C.AccountNumber == AccountNumber && C.PINCode == PINCode)
		{
			Current_Client_In_ATM = C;
			return true;
		}

	}

	return false;
}

void Show_ATM_Quick_Withdraw_Menu() {


	cout << "=======================================\n";
	cout << "\t        Quick Withdraw\n";
	cout << "=======================================\n";
	cout << "       [1] 20       [2] 50\n";
	cout << "       [3] 100      [4] 200 \n";
	cout << "       [5] 400      [6] 600 \n";
	cout << "       [7] 800      [8] 1000 \n";
	cout << "       [9] Exit\n";
	cout << "=======================================\n";

}

void Show_ATM_Main_Menu_Screen() {


	cout << "=======================================\n";
	cout << "\t     ATM Main Menu Screen\n";
	cout << "=======================================\n";
	cout << "     [1] Quick Withdraw.\n";
	cout << "     [2] Normal Withdraw.\n";
	cout << "     [3] Diposit.\n";
	cout << "     [4] Check Balance.\n";
	cout << "     [5] Logout.\n";
	cout << "=======================================\n";

}

void ShowServiceTitle(string Title) {

	cout << "\n-------------------------------------\n";
	cout << "\t" << Title;
	cout << "\n-------------------------------------\n\n";

}

void BackMessage(string BackTo) {

	cout << "Press Any Key To Go Back To " << BackTo << "...";
	system("pause > 0");
}

void ShowClientRecord(stClients& Client) {

	cout << "\n\nThe following is client data: \n\n";
	cout << " Account number: " << Client.AccountNumber << endl;
	cout << " PIN Code: " << Client.PINCode << endl;
	cout << " Client name: " << Client.ClientName << endl;
	cout << " Phone number: " << Client.PhoneNumber << endl;
	cout << " Account balance: " << Client.AccountBalance << endl;
}

bool Is_Valid_Withdraw_Operation(short Amount) {

	if ((Current_Client_In_ATM.AccountBalance - Amount) < 0)
		return false;
	else
		return true;
}

short ATM_Quick_Withdraw_Amount(short Choose) {

	short AmountsArr[8] = { 20,50 , 100 , 200 , 400,600,800,1000 };
	return AmountsArr[Choose - 1];
}

void Applying_Client_Info_Changes_To_File() {

	vector <stClients> vClientRecord = LoadClientsRecordFromFile(ClientsFileName);

	for (stClients& C : vClientRecord) {

		if (C.AccountNumber == Current_Client_In_ATM.AccountNumber && C.ClientName == Current_Client_In_ATM.ClientName) {

			C = Current_Client_In_ATM;
		}
	}

	LoadClientsRecordToFile(vClientRecord, ClientsFileName);
}

bool ATM_Quick_Withdraw_Service() {


	short Choose;
	short Withdraw_Amount;

	while (true) {

		system("cls");
		Show_ATM_Quick_Withdraw_Menu();

		cout << "Your Balance is: " << Current_Client_In_ATM.AccountBalance << endl;

		Choose = Input::ReadLimitedPositiveNumber("Choose what to withdraw", 1, 9);

		if (Choose == 9) return false;

		Withdraw_Amount = ATM_Quick_Withdraw_Amount(Choose);

		if (Is_Valid_Withdraw_Operation(Withdraw_Amount)) {

			if (tolower(Input::ReadChar("Are you sure you want to perform this transaction? (Y/N)")) == 'y') {

				Current_Client_In_ATM.AccountBalance -= Withdraw_Amount;

				Applying_Client_Info_Changes_To_File();

				cout << "Done Successfully, new balnce is: " << Current_Client_In_ATM.AccountBalance << endl;

				cout << "\nPrees any key to continue...";

				system("pause>0");
			}
		}
		else {
			cout << "\nAmount exceeds your balance, make another choose...";
			system("pause>0");
		}

	}
	return true;
}

bool ATM_Normal_Withdraw() {


	short Withdraw_Amount;

	while (true) {

		system("cls");

		ShowServiceTitle("Noraml Withdraw Screen");

		cout << "Your Balance is: " << Current_Client_In_ATM.AccountBalance << endl << endl;

		do {

			Withdraw_Amount = Input::ReadLimitedPositiveNumber("Enter withdraw amount [Multiple of 5],", 1, 10000);

		} while (Withdraw_Amount % 5 != 0);

		if (Is_Valid_Withdraw_Operation(Withdraw_Amount)) {

			if (tolower(Input::ReadChar("Are you sure you want to perform this transaction? (Y/N)")) == 'y') {

				Current_Client_In_ATM.AccountBalance -= Withdraw_Amount;

				Applying_Client_Info_Changes_To_File();

				cout << "Done Successfully, new balnce is: " << Current_Client_In_ATM.AccountBalance << endl;

				cout << "\nPrees any key to continue...";

				system("pause>0");

				return true;
			}
		}
		else {
			cout << "\nAmount exceeds your balance, make another choose...";
			system("pause>0");
		}

	}
}

bool ATM_Diposit() {

	short Diposit_Amount;

	system("cls");

	ShowServiceTitle("Diposit Screen");

	cout << "Your Balance is: " << Current_Client_In_ATM.AccountBalance << endl;

	Diposit_Amount = Input::ReadLimitedPositiveNumber("Enter Diposit Amount Or Enter 0 to Exit", 0, 10000);

	if (Diposit_Amount == 0) return false;

	if (tolower(Input::ReadChar("Are you sure you want to perform this transaction? (Y/N)")) == 'y') {

		Current_Client_In_ATM.AccountBalance += Diposit_Amount;

		Applying_Client_Info_Changes_To_File();

		cout << "Done Successfully, new balnce is: " << Current_Client_In_ATM.AccountBalance << endl;

		cout << "\nPrees any key to continue...";

		system("pause>0");
	}
}

bool ATM_Check_Balance() {

	system("cls");

	ShowServiceTitle("Check Balance Screen");

	cout << "Your Balance: " << Current_Client_In_ATM.AccountBalance << endl;

	cout << "\nPress any key to continue...";

	system("pause>0");

	return true;
}

bool ATM_Logut() {

	system("cls");

	cout << "\n\nYou have been logged out....";

	system("pause>0");

	return true;
}

void ATM_Services(en_ATM_Main_Screen_Components Choose) {


	switch (Choose) {

	case en_ATM_Main_Screen_Components::ATM_QuickWithdraw:

		ATM_Quick_Withdraw_Service();

		break;
	case en_ATM_Main_Screen_Components::ATM_NormalWithdraw:

		ATM_Normal_Withdraw();

		break;
	case en_ATM_Main_Screen_Components::ATM_Deposit:

		ATM_Diposit();

		break;
	case en_ATM_Main_Screen_Components::ATM_CheckBalance:

		ATM_Check_Balance();
		break;

	case en_ATM_Main_Screen_Components::ATM_Logout:

		ATM_Logut();

		break;
	}

}

void Start_ATM_System() {

	en_ATM_Main_Screen_Components Choose;

	do {

		system("cls");

		Show_ATM_Main_Menu_Screen();

		cout << "Wellcome: " << Current_Client_In_ATM.ClientName << endl;

		Choose = (en_ATM_Main_Screen_Components)Input::ReadLimitedPositiveNumber("Choose what do you want to do?", 1, 5);

		ATM_Services(Choose);

	} while (Choose != en_ATM_Main_Screen_Components::ATM_Logout);
}

void Client_To_ATM_Login() {

	stClients Client;

	bool LoginFailed = false;

	vector <stClients> vClients = LoadClientsRecordFromFile(ClientsFileName);

	while (true) {

		system("cls");

		ShowServiceTitle("ATM Login Screen");

		if (LoginFailed) cout << "Invalid Account Number / PIN Code!\n\n";

		Client.AccountNumber = Input::ReadText("Please Enter Account Number");

		Client.PINCode = Input::ReadText("Please enter PIN code");

		if (Client_To_ATM_Login_Check(vClients, Client.AccountNumber, Client.PINCode)) {

			LoginFailed = false;

			Start_ATM_System();

		}
		else
		{
			LoginFailed = true;
		}
	}
}

int main()
{

	Client_To_ATM_Login();

	return 0;
}