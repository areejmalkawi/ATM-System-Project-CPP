#include<iostream>
#include<iomanip>
#include<fstream>
#include<vector>
#include<string>

using namespace std;

string ClientsFileName = "Clients.txt";

enum enATMMainMenuOptions{
	eQuickWithdraw = 1, eNormalWithDraw = 2, eDeposit = 3,
	eCheckBalance = 4, eLogOut = 5
};

enum enWithdrawChoice {
	e20 = 1, e50 = 2, e100 = 3,
	e200 = 4, e400 = 5, e600 = 6,
	e800 = 7, e1000 = 8, eExit = 9,
};

void ShowNormalWithdrawScreen();
void ShowQuickWithdrawScreen();
void ShowATMMainMenu();
void Login();

struct stClient {

	string AccountNumber = "";
	string PINCode = "";
	string Name = "";
	string Phone = "";
	double Balance = 0;
	bool DeleteRecord = false;
};

stClient CurrentClient;

vector <string> SplitText(string S1, string dilem) {

	vector <string> vString;

	short pos = 0;
	string sWord;

	while ((pos = S1.find(dilem)) != std::string::npos) {

		sWord = S1.substr(0, pos);

		if (sWord != "") {

			vString.push_back(sWord);
		}

		S1.erase(0, pos + dilem.length());
	}

	if (S1 != "") {

		vString.push_back(S1);
	}

	return vString;
}


stClient ConvertLineToRecord(string stLine, string Separator = "#//#") {

	stClient Client;
	vector <string> vLine = SplitText(stLine, Separator);

	Client.AccountNumber = vLine[0];
	Client.PINCode = vLine[1];
	Client.Name = vLine[2];
	Client.Phone = vLine[3];
	Client.Balance = stod(vLine[4]);

	return Client;

}

vector <stClient> LoadClientsDataFromFile() {

	vector <stClient> vClients;
	stClient MyClient;

	fstream Clients;
	Clients.open("Clients.txt", ios::in);

	if (Clients.is_open()) {

		string Line;

		while (getline(Clients, Line)) {

			MyClient = ConvertLineToRecord(Line, "#//#");
			vClients.push_back(MyClient);
		}

		Clients.close();
	}

	return vClients;
}

void GoBackToATMMainMenu() {

	cout << "\nPress Any Key To Go Back To Main Menu ... ";
	system("pause>0");
	system("cls");
	ShowATMMainMenu();
}

short ReadATMMainMenuOption() {

	short Choice = 0;
	cout << "Choose What Do You Want to Do? [1 to 5]?";
	cin >> Choice;

	return Choice;
}

short ReadWithdrawChoice() {

	short Choice = 0;
	cout << "Choose What Withdraw from [1] to [8]? ";
	cin >> Choice;

	return Choice;
}

string ConvertRecordToLine(stClient Client, string Separator = "#//#") {

	string RecordsLine = "";

	RecordsLine += Client.AccountNumber + Separator;
	RecordsLine += Client.PINCode + Separator;
	RecordsLine += Client.Name + Separator;
	RecordsLine += Client.Phone + Separator;
	RecordsLine += to_string(Client.Balance);

	return RecordsLine;
}

vector <stClient> SaveTheUpdatedDataToFile(string FileName, vector <stClient> vClients) {

	fstream MyClient;
	MyClient.open(FileName, ios::out);

	if (MyClient.is_open()) {

		for (stClient& Client : vClients) {

			MyClient << ConvertRecordToLine(Client) << endl;
		}

		MyClient.close();
	}

	return vClients;
}


bool DepositByAccountNumber(double Amount, string AccountNumber, vector <stClient> vClients) {

	char SureToDeposit = 'n';
	cout << "\nAre You Sure To Perform This Transacton ? (y/n)? ";
	cin >> SureToDeposit;

	if (tolower(SureToDeposit) == 'y') {

		for (stClient& EachClient : vClients) {

			if (EachClient.AccountNumber == AccountNumber) {
				EachClient.Balance += Amount;
				CurrentClient.Balance = EachClient.Balance;
				cout << "\nDone Succesfully. The Updated Balance Is : " << EachClient.Balance << endl;
				SaveTheUpdatedDataToFile(ClientsFileName, vClients);
				return true;
			}
		}
	}

	return false;

}

void GoBackToQuickWithdrawScreen() {

	cout << "\nPress Any Key To Continue ... ";
	system("pause>0");
	system("cls");
	ShowQuickWithdrawScreen();
}

void GoBackToNormalWithdrawScreen() {

	cout << "\nPress Any Key To Continue ... ";
	system("pause>0");
	system("cls");
	ShowNormalWithdrawScreen();
}

void PerformQuickWithdrawChoice(enWithdrawChoice Choice) {


	int ChoiceAmount[8] = { 20, 50, 100, 200, 400, 600, 800, 1000 };

	if (ChoiceAmount[Choice - 1] > CurrentClient.Balance) {
		cout << "\nThe Amount Exceeds Your Balance, Make Another Choice.\n";
		GoBackToQuickWithdrawScreen();
	}

	if (Choice == enWithdrawChoice::eExit) {
		ShowATMMainMenu();
		return;
	}

	vector <stClient> vClients = LoadClientsDataFromFile();

	
	DepositByAccountNumber(ChoiceAmount[Choice - 1] * -1, CurrentClient.AccountNumber, vClients);
	

}

void PerformNormalWithdraw(int Amount) {

	vector <stClient> vClients = LoadClientsDataFromFile();

	while (CurrentClient.Balance < Amount) {
		cout << "\nAmount Exceeds Your Balance, You Can Withdraw Up To "
			<< CurrentClient.Balance << endl;
		GoBackToNormalWithdrawScreen();
	}

	DepositByAccountNumber(Amount * -1, CurrentClient.AccountNumber, vClients);
}

int ReadNormalWithdrawAmount() {

	int Amount = 0;
	do {
		cout << "\nPlease Enter an Amount Multiple Of 5's? ";
		cin >> Amount;
	} while ((Amount % 5) != 0);

	return Amount;
}

void ShowCheckMainBalanceScreen() {

	system("cls");
	cout << "===================================\n";
	cout << "\tCheck Balance Screen\n";
	cout << "===================================\n";

	cout << "Your Balance Is " << CurrentClient.Balance << endl;
}



void ShowQuickWithdrawScreen() {

	system("cls");
	cout << "===================================\n";
	cout << "\tQuick Withdraw Screen\n";
	cout << "===================================\n";
	cout << "\t[1] 20  \t[2] 50\n";
	cout << "\t[3] 100 \t[4] 200\n";
	cout << "\t[5] 400 \t[6] 600\n";
	cout << "\t[7] 800 \t[8] 1000\n";
	cout << "\t[9] Exit\n";
	cout << "===================================\n";

	cout << "Your Balance Is " << CurrentClient.Balance << endl;

	PerformQuickWithdrawChoice((enWithdrawChoice)ReadWithdrawChoice());
}

void ShowNormalWithdrawScreen() {

	system("cls");
	cout << "\n==========================================\n";
	cout << "\tNormal Withdraw Screen";
	cout << "\n==========================================\n";

	int Amount = ReadNormalWithdrawAmount();

	PerformNormalWithdraw(Amount);

}

void ShowDepositScreen() {

	system("cls");
	cout << "\n==========================================\n";
	cout << "\t\tDeposit Screen";
	cout << "\n==========================================\n";

	vector <stClient> vClients = LoadClientsDataFromFile();

	double Amount = 0;

	do {
		cout << "\nEnter A Positive Deposit Amount? ";
		cin >> Amount;
	} while (Amount <= 0);

	DepositByAccountNumber(Amount, CurrentClient.AccountNumber, vClients);
}


void PerformATMMainMenuOption(enATMMainMenuOptions Option) {

	switch (Option) {
	case(enATMMainMenuOptions::eQuickWithdraw):
		ShowQuickWithdrawScreen();
		GoBackToATMMainMenu();
		break;

	case(enATMMainMenuOptions::eNormalWithDraw):
		ShowNormalWithdrawScreen();
		GoBackToATMMainMenu();
		break;

	case(enATMMainMenuOptions::eDeposit):
		ShowDepositScreen();
		GoBackToATMMainMenu();
		break;

	case(enATMMainMenuOptions::eCheckBalance):
		ShowCheckMainBalanceScreen();
		GoBackToATMMainMenu();
		break;

	case(enATMMainMenuOptions::eLogOut):
		Login();
		break;
	}
}

void ShowATMMainMenu() {

	system("cls");
	cout << "============================================\n";
	cout << "\tMain Menu Screen\n";
	cout << "============================================\n";
	cout << "\t[1] Quick Withdraw.\n";
	cout << "\t[2] Normal Withdarw.\n";
	cout << "\t[3] Deposit.\n";
	cout << "\t[4] Check Balance.\n";
	cout << "\t[5] LogOut.\n";
	cout << "============================================\n";

	PerformATMMainMenuOption((enATMMainMenuOptions)ReadATMMainMenuOption());
}

bool FindClientByAccountNumberAndPINCode(string AccountNumber, string PINCode, stClient& CurrentClient) {

	vector <stClient> vClients = LoadClientsDataFromFile();

	for (stClient C : vClients) {
		if (AccountNumber == C.AccountNumber && PINCode == C.PINCode) {
			CurrentClient = C;
			return true;
		}
	}

	return false;
}

bool LoadClinetInfo(string AccountNumber, string PINCode) {

	if (FindClientByAccountNumberAndPINCode(AccountNumber, PINCode, CurrentClient)) {

		return true;
	}
	else
		return false;
}

void Login() {

	bool LoginFailed = false;
	string AccountNumber, PINCode;

	do {

		system("cls");

		cout << "-----------------------------------\n";
		cout << "\t Login Screen\n";
		cout << "-----------------------------------\n";

		if (LoginFailed) {
			cout << "Incorrect Username/Password!\n";
		}

		cout << "Enter Account Number? ";
		cin >> AccountNumber;

		cout << "Enter PINCode? ";
		cin >> PINCode;

		LoginFailed = !LoadClinetInfo(AccountNumber, PINCode);

	} while (LoginFailed);

	ShowATMMainMenu();
}

int main() {

	Login();
	system("pause>0");
	return 0;
}