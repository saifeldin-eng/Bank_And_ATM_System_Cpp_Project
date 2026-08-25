#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <iomanip>
#include "Important_Functions.h";
using namespace std;

string UsersFileName = "../Bank_Data/Users.txt";

string ClientsFileName = "../Bank_Data/Clients.txt";

struct stUser {

	string UserName;
	string Password;
	short Permision = 0;
	bool MarkToDelete = false;

};

stUser CurrentUser;

enum enMainScreenComponents
{
	ShowClientList = 1
	, AddNewClient
	, DeleteClient
	, UpdateClientInfo
	, FindClient
	, Transactions
	, ManageUsers
	, LogOut

};

enum enTransactionsScreenComponents {
	Diposit = 1
	, Withdraw
	, TotalBalances
	, MainMenu
};

enum enManageUsersScreenComponents {
	ListUsers = 1
	, AddNewUser
	, DeleteUser
	, UpdateUser
	, FindUser
	, eMainMenu
};

enum enPermisions {
	All_Permisions = -1
	, ShowClients_Permision = 1
	, AddClients_Permision = 2
	, DeleteClients_Permision = 4
	, UpdateClientInfo_Permision = 8
	, FindClient_Permision = 16
	, Transactions_Permision = 32
	, ManageUsers_Permision = 64
};

struct stClients {

	string AccountNumber;
	string PINCode;
	string ClientName;
	string PhoneNumber;
	double AccountBalance;
	bool MarkToDelete = false;

};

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

stUser ConvertUsersDataLineToRecord(string line, string Delim = "#//#") {

	stUser UsersRecord;

	vector <string> vRecord = Vector::Split(line, Delim);

	UsersRecord.UserName = vRecord.at(0);
	UsersRecord.Password = vRecord.at(1);
	UsersRecord.Permision = stoi(vRecord.at(2));


	return UsersRecord;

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

string ConvertRecordToUserDataLine(stUser User, string Delim = "#//#") {

	string ClientDataLine = "";

	ClientDataLine += User.UserName + Delim;
	ClientDataLine += User.Password + Delim;
	ClientDataLine += to_string(User.Permision);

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

vector <stUser> LoadUsersRecordFromFile(string UsersFileName) {

	vector <stUser> vUsersRecord;
	fstream UsersFile;

	UsersFile.open(UsersFileName, ios::in);

	if (UsersFile.is_open()) {

		string line;

		while (getline(UsersFile, line)) {

			if (!line.empty())
				vUsersRecord.push_back(ConvertUsersDataLineToRecord(line));
		}
		UsersFile.close();
	}
	return vUsersRecord;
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

void LoadUsersRecordToFile(vector <stUser>& vUserRecord, string& UserFileName) {

	fstream UsersFile;

	UsersFile.open(UserFileName, ios::out);

	if (UsersFile.is_open()) {

		for (stUser& User : vUserRecord) {

			if (User.MarkToDelete == false)
			{
				UsersFile << ConvertRecordToUserDataLine(User) << endl;
			}


		}

		UsersFile.close();
	}
}

stClients NewClientRecord(string AccountNumber) {

	stClients NewClient;

	NewClient.AccountNumber = AccountNumber;

	cout << "\nEnter PIN Code: ";
	getline(cin >> ws, NewClient.PINCode);
	cout << endl;
	cout << "Enter Client Name: ";
	getline(cin, NewClient.ClientName);
	cout << endl;
	cout << "Enter Phone Number: ";
	getline(cin, NewClient.PhoneNumber);
	cout << endl;
	cout << "Enter Account Balance: ";
	cin >> NewClient.AccountBalance;
	cout << endl;
	cout << endl;

	return NewClient;
}

void AccessDeniedScreen();

void UserPermisionsManage(stUser& User) {



	if (tolower(Input::ReadChar("Do you want to Give Full Access?(Y/N)")) == tolower('y')) {

		User.Permision = -1;
	}
	else {
		cout << "\n\nDo you want to give access to: \n\n";

		User.Permision = (tolower(Input::ReadChar("Show Client List?(Y/N)")) == tolower('y')) ? User.Permision | enPermisions::ShowClients_Permision : User.Permision;
		User.Permision = (tolower(Input::ReadChar("Add New Client?(Y/N)")) == tolower('y')) ? User.Permision | enPermisions::AddClients_Permision : User.Permision;
		User.Permision = (tolower(Input::ReadChar("Delete Clients?(Y/N)")) == tolower('y')) ? User.Permision | enPermisions::DeleteClients_Permision : User.Permision;
		User.Permision = (tolower(Input::ReadChar("Update Clients?(Y/N)")) == tolower('y')) ? User.Permision | enPermisions::UpdateClientInfo_Permision : User.Permision;
		User.Permision = (tolower(Input::ReadChar("Find Client?(Y/N)")) == tolower('y')) ? User.Permision | enPermisions::FindClient_Permision : User.Permision;
		User.Permision = (tolower(Input::ReadChar("Transaction?(Y/N)")) == tolower('y')) ? User.Permision | enPermisions::Transactions_Permision : User.Permision;
		User.Permision = (tolower(Input::ReadChar("Manage Users?(Y/N)")) == tolower('y')) ? User.Permision | enPermisions::ManageUsers_Permision : User.Permision;

	}

}

stUser NewUserRecord(string UserName) {

	stUser User;

	User.UserName = UserName;

	cout << "\nEnter The Password: ";
	getline(cin >> ws, User.Password);
	cout << endl;

	UserPermisionsManage(User);

	return User;
}

bool FindClientByAccountNumber(vector <stClients>& vClientRecord, string& AccountNumber, stClients& Client) {

	for (stClients& C : vClientRecord) {

		if (C.AccountNumber == AccountNumber)
		{
			Client = C;
			return true;
		}

	}
	return false;
}

bool FindUserByUserName(vector <stUser>& vUserRecord, string UserName, stUser& User) {

	for (stUser& U : vUserRecord) {

		if (U.UserName == UserName)
		{
			User = U;
			return true;
		}

	}
	return false;
}

bool CheckLoginInfo(vector <stUser> vUsers, string UserName, string Password) {

	for (stUser& U : vUsers) {

		if (U.UserName == UserName)
		{
			if (U.Password == Password)
			{

				CurrentUser = U;
				return true;
			}
		}

	}

	return false;
}

void ShowTransactionsScreen() {

	cout << "=======================================\n";
	cout << "\t   Transactions Menu Screen\n";
	cout << "=======================================\n";
	cout << "     [1] Diposit.\n";
	cout << "     [2] Withdraw.\n";
	cout << "     [3] TotalBalances.\n";
	cout << "     [4] MainMenu.\n";
	cout << "=======================================\n";
}

void ShowMainMenuScreen() {


	cout << "=======================================\n";
	cout << "\t    Main Menu Screen\n";
	cout << "=======================================\n";
	cout << "     [1] Show Client List.\n";
	cout << "     [2] Add New Client.\n";
	cout << "     [3] Delete Client.\n";
	cout << "     [4] Update Client Info.\n";
	cout << "     [5] Find Client.\n";
	cout << "     [6] Transactions.\n";
	cout << "     [7] Manage Users.\n";
	cout << "     [8] Logout.\n";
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

void ShowUserRecord(stUser& User) {

	cout << "\n\nThe following is User data: \n\n";
	cout << " UserName: " << User.UserName << endl;
	cout << " Password: " << User.Password << endl;
	cout << " Permision: " << User.Permision << endl;

}

bool CheckAccessPermision(enPermisions Permision) {

	if (CurrentUser.Permision == enPermisions::All_Permisions)
		return true;

	if ((CurrentUser.Permision & Permision) == enPermisions(Permision))
		return true;

	return false;
}

bool ShowClientsList(vector <stClients>& vClientRecord) {

	if (!CheckAccessPermision(enPermisions::ShowClients_Permision))
	{
		AccessDeniedScreen();
		return false;
	}

	system("cls");

	cout << "\t\t\t    Client List (" << vClientRecord.size() << ") Clients\n";
	cout << "-----------------------------------------------------------------------------\n";
	cout << "|" << left << setw(15) << "Account Number";
	cout << "|" << left << setw(15) << "PIN Code";
	cout << "|" << left << setw(20) << "Client Name";
	cout << "|" << left << setw(15) << "Phone";
	cout << "|" << left << setw(15) << "Balance" << endl;
	cout << "-----------------------------------------------------------------------------\n";



	for (stClients& Clinet : vClientRecord) {

		cout << "|" << left << setw(15) << Clinet.AccountNumber;
		cout << "|" << left << setw(15) << Clinet.PINCode;
		cout << "|" << left << setw(20) << Clinet.ClientName;
		cout << "|" << left << setw(15) << Clinet.PhoneNumber;
		cout << "|" << left << setw(15) << Clinet.AccountBalance;
		cout << endl;
	}
	cout << "-----------------------------------------------------------------------------\n\n\n";

	BackMessage("main menu");
}

void ShowTotalBalances(vector <stClients>& vClientRecord) {

	double Balances = 0;

	system("cls");

	cout << "\t\t\t Client List (" << vClientRecord.size() << ") Clients\n";
	cout << "-----------------------------------------------------------------------------\n";
	cout << "|" << left << setw(15) << "Account Number";
	cout << "|" << left << setw(20) << "Client Name";
	cout << "|" << left << setw(15) << "Balance" << endl;
	cout << "-----------------------------------------------------------------------------\n";



	for (stClients& Clinet : vClientRecord) {

		Balances += Clinet.AccountBalance;

		cout << "|" << left << setw(15) << Clinet.AccountNumber;
		cout << "|" << left << setw(20) << Clinet.ClientName;
		cout << "|" << left << setw(15) << Clinet.AccountBalance;
		cout << endl;
	}
	cout << "-----------------------------------------------------------------------------\n\n";

	cout << "Total Balances Amount: " << Balances << endl << endl;
	BackMessage("Transaction menu");
}

void AddNewClientToFile(stClients Client, string& ClientsFileName) {

	fstream MyFile;

	MyFile.open(ClientsFileName, ios::out | ios::app);

	if (MyFile.is_open()) {

		MyFile << ConvertRecordToClientDataLine(Client) << endl;;

		MyFile.close();
	}

}

void AddNewUserToFile(stUser User, string UsersFileName) {

	fstream MyFile;

	MyFile.open(UsersFileName, ios::out | ios::app);

	if (MyFile.is_open()) {

		MyFile << ConvertRecordToUserDataLine(User) << endl;;

		MyFile.close();
	}

}

bool AddNewClient_Service(vector <stClients>& vClientRecord) {

	if (!CheckAccessPermision(enPermisions::AddClients_Permision))
	{
		AccessDeniedScreen();
		return false;
	}

	system("cls");

	ShowServiceTitle("Add New Client Screen");

	stClients Client;

	string AccountNumber = Input::ReadText("Enter Client Account Number");

	while (FindClientByAccountNumber(vClientRecord, AccountNumber, Client)) {

		cout << "\n\nThe client with number (" << AccountNumber << ") is already exit.\n";

		if (tolower(Input::ReadChar("\nDo you want to try again? (Y/N)")) == 'y') {

			AccountNumber = Input::ReadText("Try another account number");
		}
		else {

			return false;
		}
	}
	Client = NewClientRecord(AccountNumber);
	vClientRecord.push_back(Client);
	AddNewClientToFile(Client, ClientsFileName);

	cout << "Client (" << AccountNumber << ") added succesfully\n\n";

	BackMessage("main menu");
	return true;
}

void MarkClientToDeleteByAccountNumber(vector <stClients>& vClientRecord, string& AccountNumber) {

	for (stClients& C : vClientRecord) {

		if (C.AccountNumber == AccountNumber) {

			C.MarkToDelete = true;
		}
	}

}

void MarkUserToDeleteByUserName(vector <stUser>& vUserRecord, string& UserName) {

	for (stUser& U : vUserRecord) {

		if (U.UserName == UserName) {

			U.MarkToDelete = true;
		}
	}

}

bool DeleteClient_Service(vector <stClients>& vClientRecord) {


	if (!CheckAccessPermision(enPermisions::DeleteClients_Permision))
	{
		AccessDeniedScreen();
		return false;
	}

	system("cls");

	ShowServiceTitle("Delete Client Screen");

	stClients Client;

	string AccountNumber = Input::ReadText("Enter Account Number");

	while (!FindClientByAccountNumber(vClientRecord, AccountNumber, Client)) {

		cout << "\n\nClient not found.\n\n";

		if (tolower(Input::ReadChar("Do you want to try again? (Y/N)")) == 'y') {

			AccountNumber = Input::ReadText("\nEnter account number");
		}
		else {
			return false;
		}
	}
	ShowClientRecord(Client);
	cout << endl;

	if (tolower(Input::ReadChar("Are you sure you want to delete this client? (Y/N)")) == 'y') {

		MarkClientToDeleteByAccountNumber(vClientRecord, AccountNumber);
		LoadClientsRecordToFile(vClientRecord, ClientsFileName);
		vClientRecord = LoadClientsRecordFromFile(ClientsFileName);

		cout << "\nClient (" << AccountNumber << ") deleted succesfully.\n\n\n";
	}

	BackMessage("main menu");
	return true;
}

bool CheckUserDeleteValidation(vector <stUser>& vUserRecord, string& UserName, stUser& User) {

	while (true) {

		if (!FindUserByUserName(vUserRecord, UserName, User)) {

			cout << "\n\nClient not found.\n\n";

			if (tolower(Input::ReadChar("Do you want to try again? (Y/N)")) == 'y') {

				UserName = Input::ReadText("\nEnter UserName");
			}
			else {
				return false;
			}
		}
		else if (UserName == "Admin") {

			UserName = Input::ReadText("\nYou Cannot Delete Admin, Please Try Another User");
		}
		else if (UserName == CurrentUser.UserName) {

			UserName = Input::ReadText("\nYou Cannot Delete the Current User, Please Try Another User");

		}
		else {

			return true;
		}

	}

}

bool DeleteUser_Service(vector <stUser>& vUsersRecord) {

	system("cls");

	ShowServiceTitle("Delete Client Screen");

	stUser User;

	string UserName = Input::ReadText("Enter UserName");

	if (!CheckUserDeleteValidation(vUsersRecord, UserName, User)) return false;


	ShowUserRecord(User);

	cout << endl;

	if (tolower(Input::ReadChar("Are you sure you want to delete this User? (Y/N)")) == 'y') {

		MarkUserToDeleteByUserName(vUsersRecord, UserName);

		LoadUsersRecordToFile(vUsersRecord, UsersFileName);

		vUsersRecord = LoadUsersRecordFromFile(UsersFileName);

		cout << "\User (" << UserName << ") deleted succesfully.\n\n\n";
	}

	BackMessage("main menu");
	return true;
}

void StartClientUpdateOperation(vector <stClients>& vClientRecord, string& AccountNumber) {

	for (stClients& C : vClientRecord) {

		if (C.AccountNumber == AccountNumber) {

			C = NewClientRecord(AccountNumber);
			break;
		}
	}

}

void StartUserUpdateOperation(vector <stUser>& vUsersRecord, string& UserName) {

	for (stUser& U : vUsersRecord) {

		if (U.UserName == UserName) {

			U = NewUserRecord(UserName);
			break;
		}
	}

}

void DipositOperation(vector <stClients>& vClientRecord, string& accountNumber) {

	float DipositAmount = Input::ReadPositiveNumber("\nPlease Enter Diposit Amount?");

	if (tolower(Input::ReadChar("\n\nAre You Sure You Want To Perform This Transaction? (Y/N)")) == 'y') {

		for (stClients& C : vClientRecord) {

			if (C.AccountNumber == accountNumber) {

				C.AccountBalance += DipositAmount;
				cout << "\Diposit Operation Done Successfuly," << " New balance is: " << C.AccountBalance << endl << endl;
				break;
			}
		}
	}
	else {
		cout << "\nDeposit Operation Failed.\n\n";
	}
}

void Diposit_Service(vector <stClients>& vClientRecord) {

	system("cls");
	ShowServiceTitle("Diposit Screen");

	stClients Client;

	string AccountNumber = Input::ReadText("\nPlease enter account number");

	while (!FindClientByAccountNumber(vClientRecord, AccountNumber, Client)) {

		cout << "\nClient with (" << AccountNumber << ") dose not exit\n";
		AccountNumber = Input::ReadText("\nPlease Try Again");
	}
	ShowClientRecord(Client);

	DipositOperation(vClientRecord, AccountNumber);
	LoadClientsRecordToFile(vClientRecord, ClientsFileName);
	BackMessage("Transaction menu");
}

void WithdrawOperation(vector <stClients>& vClientRecord, string& accountNumber) {

	float WithdrawAmount = Input::ReadPositiveNumber("\nPlease Enter Withdraw Amount?");

	for (stClients& C : vClientRecord) {

		if (C.AccountNumber == accountNumber) {

			while (C.AccountBalance < WithdrawAmount) {

				cout << "Amount Exceeds the balance, you can draw up to " << C.AccountBalance << endl;
				WithdrawAmount = Input::ReadPositiveNumber("\nPlease Enter another Amount?");
			}

			if (tolower(Input::ReadChar("\n\nAre You Sure You Want To Perform This Transaction? (Y/N)")) == 'y') {
				C.AccountBalance -= WithdrawAmount;
				cout << "\Withdraw Operation Done Successfuly," << " New balance is: " << C.AccountBalance << endl << endl;
			}
			else {
				cout << "\nWithdraw Operation Failed.\n\n";
			}
		}
	}
}

void Withdraw_Service(vector <stClients>& vClientRecord) {

	system("cls");
	ShowServiceTitle("Withdraw Screen");

	stClients Client;

	string AccountNumber = Input::ReadText("\nPlease enter account number");

	while (!FindClientByAccountNumber(vClientRecord, AccountNumber, Client)) {

		cout << "\nClient with (" << AccountNumber << ") dose not exit\n";
		AccountNumber = Input::ReadText("\nPlease Try Again");
	}
	ShowClientRecord(Client);

	WithdrawOperation(vClientRecord, AccountNumber);
	LoadClientsRecordToFile(vClientRecord, ClientsFileName);
	BackMessage("Transaction menu");
}

void Transaction_Services(enTransactionsScreenComponents TransactionChoose, vector <stClients>& vClientRecord) {


	switch (TransactionChoose) {

	case enTransactionsScreenComponents::Diposit:

		Diposit_Service(vClientRecord);


		break;
	case enTransactionsScreenComponents::Withdraw:

		Withdraw_Service(vClientRecord);

		break;
	case enTransactionsScreenComponents::TotalBalances:

		ShowTotalBalances(vClientRecord);

		break;
	case enTransactionsScreenComponents::MainMenu:

		break;

	}

}

bool GoToTransactionService(vector <stClients>& vClientRecord) {

	if (!CheckAccessPermision(enPermisions::Transactions_Permision))
	{
		AccessDeniedScreen();
		return false;
	}

	int TransactionChoose;

	do {
		system("cls");
		ShowTransactionsScreen();
		TransactionChoose = Input::ReadLimitedPositiveNumber("Choose what do you want to do", 1, 4);
		Transaction_Services((enTransactionsScreenComponents)TransactionChoose, vClientRecord);

	} while ((enTransactionsScreenComponents)TransactionChoose != enTransactionsScreenComponents::MainMenu);

	return true;

}

bool UpdateClientInfo_Service(vector <stClients>& vClientRecord) {

	if (!CheckAccessPermision(enPermisions::UpdateClientInfo_Permision))
	{
		AccessDeniedScreen();
		return false;
	}

	system("cls");

	ShowServiceTitle("Update Client Screen");

	stClients Client;

	string AccountNumber = Input::ReadText("\nEnter account number");


	while (!FindClientByAccountNumber(vClientRecord, AccountNumber, Client)) {

		cout << "\n\nClient not found.\n\n";

		if (tolower(Input::ReadChar("Do you want to try again? (Y/N)")) == 'y') {

			AccountNumber = Input::ReadText("\nEnter account number");
		}
		else {

			return false;
		}

	}

	cout << "\nUpdate Client With Account Number (" << AccountNumber << ")";

	ShowClientRecord(Client);



	if (tolower(Input::ReadChar("\n\nAre You Sure? (Y/N)")) == 'y') {

		StartClientUpdateOperation(vClientRecord, AccountNumber);
		LoadClientsRecordToFile(vClientRecord, ClientsFileName);

		cout << "Client updated sucessfully.\n\n";
	}

	BackMessage("main menu");

	return true;
}

bool UpdateUserInfo_Service(vector <stUser>& vUsersRecord) {

	system("cls");

	ShowServiceTitle("Update User Screen");

	stUser User;

	string UserName = Input::ReadText("\nEnter UserName");


	while (!FindUserByUserName(vUsersRecord, UserName, User)) {

		cout << "\n\User not found.\n\n";

		if (tolower(Input::ReadChar("Do you want to try again? (Y/N)")) == 'y') {

			UserName = Input::ReadText("\nUserName");
		}
		else {

			return false;
		}

	}

	cout << "\nUpdate User With Name (" << UserName << ")";

	ShowUserRecord(User);

	if (tolower(Input::ReadChar("\n\nAre You Sure? (Y/N)")) == 'y') {

		StartUserUpdateOperation(vUsersRecord, UserName);
		LoadUsersRecordToFile(vUsersRecord, UsersFileName);

		cout << "User updated sucessfully.\n\n";
	}

	BackMessage("main menu");

	return true;
}

bool FindClient_Service(vector <stClients>& vClientRecord) {

	if (!CheckAccessPermision(enPermisions::FindClient_Permision))
	{
		AccessDeniedScreen();
		return false;
	}

	system("cls");

	ShowServiceTitle("Find Client Screen");

	stClients Client;

	string AccountNumber = Input::ReadText("\nEnter account number");

	while (!FindClientByAccountNumber(vClientRecord, AccountNumber, Client)) {

		cout << "\n\nClient not found.\n\n";

		if (tolower(Input::ReadChar("Do you want to try again? (Y/N)")) == 'y') {

			AccountNumber = Input::ReadText("\nEnter account number");
		}
		else {
			return false;
		}
	}

	cout << "\nClient is found.";
	ShowClientRecord(Client);

	cout << endl;
	cout << endl;

	BackMessage("main menu");
	return true;
}

void ShowManageUsersScreen() {

	cout << "=======================================\n";
	cout << "\t   Manage Users Screen\n";
	cout << "=======================================\n";
	cout << "     [1] List Users.\n";
	cout << "     [2] Add New User.\n";
	cout << "     [3] Delete User.\n";
	cout << "     [4] Update User.\n";
	cout << "     [5] Find User.\n";
	cout << "     [6] Main Menu.\n";
	cout << "=======================================\n";
}

void AccessDeniedScreen() {

	system("cls");
	cout << "\n-------------------------------------------------\n";
	cout << "                   Access Denied\n";
	cout << "   You dont have permision to use this Service\n";
	cout << "            Please Contact Your Admin\n";
	cout << "-------------------------------------------------\n\n";
	BackMessage("Main Menu");

}

void ListUsers_Service(vector <stUser>& vUsersRecord) {

	system("cls");

	cout << "\t\t\t    Users List (" << vUsersRecord.size() << ") User(s)\n";
	cout << "-----------------------------------------------------------------------------\n";
	cout << "| " << left << setw(20) << "UserName";
	cout << "| " << left << setw(20) << "Password";
	cout << "| " << left << setw(30) << "Permision" << endl;
	cout << "-----------------------------------------------------------------------------\n";

	for (stUser& User : vUsersRecord) {

		cout << "| " << left << setw(20) << User.UserName;
		cout << "| " << left << setw(20) << User.Password;
		cout << "| " << left << setw(30) << User.Permision;

		cout << endl;
	}
	cout << "-----------------------------------------------------------------------------\n\n\n";

	BackMessage("Manage User Menu");
}

bool AddNewUser_Service(vector <stUser>& vUsersRecord) {

	do {
		system("cls");

		ShowServiceTitle("Add New User");

		stUser User;

		string UserName = Input::ReadText("Enter UserName");

		while (FindUserByUserName(vUsersRecord, UserName, User)) {

			cout << "\n\nThe User (" << UserName << ") is already exit.\n";

			if (tolower(Input::ReadChar("\nDo you want to try again? (Y/N)")) == 'y') {

				ShowServiceTitle("Add New User");
				system("cls");
				UserName = Input::ReadText("Try another UserName");
			}
			else {

				return false;
			}
		}

		User = NewUserRecord(UserName);
		vUsersRecord.push_back(User);
		AddNewUserToFile(User, UsersFileName);

		cout << "User (" << UserName << ") added succesfully\n\n";

	} while (tolower(Input::ReadChar("\nDo you want to add more users? (Y/N)")) == 'y');

	cout << endl;

	BackMessage("User Manage Menu");

	return true;
}

bool FindUser_Service(vector <stUser>& vUsersRecord) {

	do {
		system("cls");
		ShowServiceTitle("Find User Screen");

		stUser User;
		string UserName = Input::ReadText("Enter UserName");

		while (!FindUserByUserName(vUsersRecord, UserName, User)) {

			cout << "\nUser With Name " << UserName << " Not Found\n\n";
			if (tolower(Input::ReadChar("Do you want to try again?(Y/N)")) == 'y') {

				string UserName = Input::ReadText("Enter UserName");

			}
			else {
				return false;
			}
		}

		cout << "\nUser is Found!";
		ShowUserRecord(User);

	} while (tolower(Input::ReadChar("\n\nDo you want to find other user?(Y/N)")) == 'y');

	BackMessage("Manage User Screen");
}

void ManageUsers_Service(short ManageUserMenuChoose, vector <stUser>& vUsersRecord) {


	switch (ManageUserMenuChoose) {

	case enManageUsersScreenComponents::ListUsers:

		ListUsers_Service(vUsersRecord);

		break;

	case enManageUsersScreenComponents::AddNewUser:

		AddNewUser_Service(vUsersRecord);

		break;


	case enManageUsersScreenComponents::DeleteUser:

		DeleteUser_Service(vUsersRecord);

		break;

	case enManageUsersScreenComponents::UpdateUser:

		UpdateUserInfo_Service(vUsersRecord);

		break;

	case enManageUsersScreenComponents::FindUser:

		FindUser_Service(vUsersRecord);

		break;

	case enManageUsersScreenComponents::eMainMenu:


		break;

	}



}

bool GoToManageUsersService(vector <stUser>& vUsers) {

	if (!CheckAccessPermision(enPermisions::ManageUsers_Permision))
	{
		AccessDeniedScreen();
		return false;
	}

	int ManageUserMenuChoose;

	do {
		system("cls");
		ShowManageUsersScreen();
		ManageUserMenuChoose = Input::ReadLimitedPositiveNumber("Choose what do you want to do", 1, 6);
		ManageUsers_Service((enManageUsersScreenComponents)ManageUserMenuChoose, vUsers);

	} while ((enManageUsersScreenComponents)ManageUserMenuChoose != enManageUsersScreenComponents::eMainMenu);

	return true;
}

void Logout() {

	system("cls");
	ShowServiceTitle("Login Screen");

}

void BankServices(enMainScreenComponents& Choose, vector <stClients>& vClientRecord, vector <stUser>& vUsers) {

	switch (Choose) {

	case enMainScreenComponents::ShowClientList:


		ShowClientsList(vClientRecord);
		system("cls");

		break;
	case enMainScreenComponents::AddNewClient:


		AddNewClient_Service(vClientRecord);
		system("cls");

		break;
	case enMainScreenComponents::DeleteClient:

		DeleteClient_Service(vClientRecord);
		system("cls");

		break;
	case enMainScreenComponents::UpdateClientInfo:

		UpdateClientInfo_Service(vClientRecord);
		system("cls");

		break;
	case enMainScreenComponents::FindClient:

		FindClient_Service(vClientRecord);
		system("cls");

		break;
	case enMainScreenComponents::Transactions:

		GoToTransactionService(vClientRecord);
		system("cls");

		break;
	case enMainScreenComponents::ManageUsers:


		GoToManageUsersService(vUsers);
		system("cls");

		break;
	case enMainScreenComponents::LogOut:

		Logout();

		break;
	}

}

void StartBankProgram(vector <stUser>& vUsers) {

	enMainScreenComponents Choose;
	vector <stClients> vClientRecord = LoadClientsRecordFromFile(ClientsFileName);

	do {

		system("cls");

		ShowMainMenuScreen();

		cout << "You are: " << CurrentUser.UserName << endl;
		Choose = (enMainScreenComponents)Input::ReadLimitedPositiveNumber("Choose what do you want to do?", 1, 8);

		BankServices(Choose, vClientRecord, vUsers);

	} while (Choose != 8);


}

void Login() {

	ShowServiceTitle("Bank Login Screen");

	stUser Users;

	vector <stUser> vUsers = LoadUsersRecordFromFile(UsersFileName);



	while (true) {

		Users.UserName = Input::ReadText("Please Enter UserName");
		Users.Password = Input::ReadText("Please Enter The Password");

		if (CheckLoginInfo(vUsers, Users.UserName, Users.Password)) {


			StartBankProgram(vUsers);

		}
		else {

			system("cls");
			ShowServiceTitle("Login Screen");
			cout << "Invalid Username or Password!\n\n";

		}

	}

}

int main()
{

	Login();

	return 0;
}