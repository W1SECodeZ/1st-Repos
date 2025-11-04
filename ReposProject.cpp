//ATM project

//Chris Copening

#include <iostream>
#include <iomanip>
#include <stdlib.h>
#include <fstream>
#include <string>
using namespace std;

//Public constant variables.
const int MAX_ATTEMPTS = 5;
const double MAX_WITHDRAW = 1500;
string FROST = "Frost", ROSE = "Rose", MIKE = "MIKE";

//prototypes
string Login();
string Confirmation(string, const int[], int);
void FailedLog();
void AccountMenu(string, double&);
void Withdraw(double&);
void Logout();
void Terminate();

//Arrays for users PIN
const int PIN_SIZE = 6;
int Frost[PIN_SIZE] = { 4, 2, 6, 0, 4, 3 };
int Rose[PIN_SIZE] = { 0, 6, 3, 6, 2, 1 };
int Mike[PIN_SIZE] = { 7, 4, 2, 8, 4, 1 };

int main()
{
	//Login variable
	string AccountName;
	string ConfirmResult;

	//account variables
	double FrostBalance = 1250.33;
	double RoseBalance = 2120.87;
	double MikeBalance = 876.11;

	cout << "ATM Login Screen" << endl;
	cout << "---------------------------" << endl;

	//formats numbers
	cout << fixed << showpoint << setprecision(2);

	//calls the Confrimation funtcion to autorize the input and logs the specfic user in. If not, calls the FailedLog function.
	ConfirmResult = Login();
	if (ConfirmResult == "Fro")
	{
		AccountName = "Frost";
		AccountMenu(AccountName, FrostBalance);
	}
	else if (ConfirmResult == "Ros")
	{
		AccountName = "Rose";
		AccountMenu(AccountName, RoseBalance);
	}
	else if (ConfirmResult == "Mik")
	{
		AccountName = "Mike";
		AccountMenu(AccountName, MikeBalance);
	}
	else if (ConfirmResult == "Fail")
	{
		FailedLog();
		cout << "Too many failed attempts, the attempted logins will be recorded\nand the program will now terminate." << endl;
		Terminate();
	}
	return 0;
}

string Login()
{
	//result variables
	string Result, ConfirmationRes;

	//Input variables;
	string Name;
	int PIN[PIN_SIZE]{};

	cout << "Enter your username and PIN number, press space after each number" << endl;
	cin >> Name >> PIN[0] >> PIN[1] >> PIN[2] >> PIN[3] >> PIN[4] >> PIN[5];

	//while loop to track attempts.
	for (int Count = 0; Count < MAX_ATTEMPTS; Count++)
	{
		//Confirmation
		Confirmation(Name, PIN, PIN_SIZE);
		ConfirmationRes = Confirmation(Name, PIN, PIN_SIZE);
		if (Name == FROST || ConfirmationRes == "Frost")
		{
			Result = "Fro";
		}
		else if (Name == ROSE || ConfirmationRes == "Rose")
		{
			Result = "Ros";
		}
		else if (Name == MIKE || ConfirmationRes == "Mike")
		{
			Result = "Mik";
		}
		else if (ConfirmationRes == "No")
		{
			cout << "Invalid username or password, try again." << endl << (MAX_ATTEMPTS - (Count + 1)) << " attempts remaining." << endl;
			cin >> Name >> PIN[0, 1, 2, 3, 4, 5];
		}
		if (Count == (MAX_ATTEMPTS - 1))
		{
			Result = "Fail";
		}
	}
	return Result;
}

string Confirmation(string UserName, int Code[], int Size)
{
	//Counter variables
	int FrostCount = 0, RoseCount = 0, MikeCount = 0;
	//PIN check variable (Counter variable has to equal it to pass.
	const int Check = 6;
	//String result variable
	string LoopResult;

	//for loop for each caomparison of arrays.
	for (int Count = 0; Count < Size; Count++)
	{
		if (Code[Count] == Frost[Count])
			FrostCount += 1;
		else if (Code[Count] == Rose[Count])
			RoseCount += 1;
		else if (Code[Count] == Mike[Count])
			MikeCount += 1;
		else
		{
			LoopResult = "No";
		}
	}
	//Checks to see if any PIN matches.
	if (FrostCount == Check)
	{
		LoopResult = "Fro";
	}
	else if (RoseCount == Check)
	{
		LoopResult = "Ros";
	}
	else if (MikeCount == Check)
	{
		LoopResult = "Mik";
	}
	return LoopResult;
}
void FailedLog()
{
	//Opens the log file and writes the failed login attempt.
	ofstream FailLog;
	FailLog.open("FailLog.txt");
	FailLog << "There was a failed login attempt.";
	FailLog.close();
}

void AccountMenu(string User, double& Balance)
{
	//choice variable
	char Choice;

	cout << "Welcome " << User << " .";
	cout << "\tAccount balance: $" << Balance << ".\n\n";

	//Allows the user to input W/w for a withdraw, or E/e for loggout.
	cout << "Enter W for a withdraw or E to loggout... ";
	cin >> Choice;

	//validates input
	while (Choice != 'w' && Choice != 'W' && Choice != 'e' && Choice != 'E')
	{
		cout << "Please enter W for a withdraw or E to logout... ";
		cin >> Choice;
	}

	//Goes to the function withdraw or loggout based on the user's input
	if (Choice == 'w' || Choice == 'W')
		Withdraw(Balance);
	else if (Choice == 'e' || Choice == 'E')
		Logout();
	terminate();
}

void Withdraw(double& UserBalance)
{
	//Withdraw variable
	double WithdrawValue;

	//Ask the user how much money they would like to withdraw.
	cout << "How much you would like to withdraw?" << endl;
	cin >> WithdrawValue;

	//validates input (can't go over the withdraw limit nor account balance.
	while (WithdrawValue > UserBalance || WithdrawValue > MAX_WITHDRAW)
		if (WithdrawValue > UserBalance)
		{
			cout << "This exceeds your account balance. Please enter an anmount\nwithin your account range." << endl;
			cin >> WithdrawValue;
		}
		else
		{
			cout << "You can only withdraw an amount from up to $" << MAX_WITHDRAW << ". Please try again." << endl;
			cin >> WithdrawValue;
		}
	//performs calulations
	cout << "Processing..." << endl;
	UserBalance = UserBalance - WithdrawValue;
	cout << "Withdraw complete. Your account balance is now $" << UserBalance << ".";
}

void Logout()
{
	cout << "Logging out..." << endl;
}

void Terminate()
{
	cout << "Closing program..." << endl;
}