#pragma once
#include <string>
#include <cstdlib>
#include <iostream>
#include <vector>
using namespace std;

namespace Input {

	bool UserChoose(string TitleAppearsOnScreen) {

		bool userChoose;

		cout << TitleAppearsOnScreen << ": ";
		cin >> userChoose;
		cout << endl;

		return userChoose;

	}

	// Function that read positive number from user and return it to call funtion.
	float ReadPositiveNumber(string TitleAppearsOnScreen) {

		float number;

		cout << TitleAppearsOnScreen << ": ";
		cin >> number;
		cout << endl;

		while (cin.fail() || number <= 0) {

			cin.clear();
			cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');


			cout << "Invalid number, please try again: ";
			cin >> number;
			cout << endl;
		}

		return number;
	}

	float ReadLimitedPositiveNumber(string TitleAppearsOnScreen, int From, int To) {

		float number;

		cout << TitleAppearsOnScreen << " (" << From << " - " << To << ")" << ": ";
		cin >> number;
		cout << endl;

		while (cin.fail() || number < From || number > To) {

			cin.clear();
			cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');


			cout << "Invalid number, please try again: ";
			cin >> number;
			cout << endl;
		}

		return number;
	}

	// Function that read positive number (Include Zero) from user and return it to call funtion.
	float ReadPositiveNumberWithZero(string TitleAppearsOnScreen) {

		float number;

		cout << TitleAppearsOnScreen << ": ";
		cin >> number;
		cout << endl;

		while (cin.fail() || number < 0) {

			cin.clear();
			cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');


			cout << "Invalid number, please try again: ";
			cin >> number;
			cout << endl;
		}

		return number;
	}

	// Function that read Text from user and return it to call funtion.
	string ReadText(string TitleAppearsOnScreen) {

		string text;

		cout << TitleAppearsOnScreen << ": ";
		getline(cin >> ws, text);

		return text;
	}

	// Function that read Char from user and return it to call funtion.
	char ReadChar(string textAppearOnScreen) {


		char letter;
		cout << textAppearOnScreen << " : ";
		cin >> letter;
		cout << endl;

		return letter;
	}


}

namespace Vector {

	vector <string> Split(string S1, string delim)
	{
		vector <string> vWords;

		short pos = 0;
		string sword;

		while ((pos = S1.find(delim)) != string::npos)
		{
			sword = S1.substr(0, pos);

			if (sword != "")
			{
				vWords.push_back(sword);
			}

			S1.erase(0, pos + delim.length());
		}

		if (S1 != "")
		{
			vWords.push_back(S1);
		}

		return vWords;
	}
}