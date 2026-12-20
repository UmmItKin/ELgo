#include<iostream>
#include<string>
#include <thread>
#include <chrono>
#include "../platform/platform.hpp"

using std::string;
using std::cout;
using std::flush;
using std::this_thread::sleep_for;
using std::chrono::milliseconds;

bool check = true;
bool cho = true;

void slow_print(const string&, unsigned int);

void slow_print(const string&message, unsigned int millis_per_char)
{
	for (const char c : message)
	{
		cout << c << flush;
		sleep_for(milliseconds(millis_per_char));
	}
}

string O123 = "1) Login\n\n2) Exit Program\n\nChoice : ";
string U = "UserName / ID : ";
string P = "PassWord : ";
string E = "\nUncorrect please try angin.\n";

void Starting()
{
	string message = "------------------------------------------------------------------------------\n\n";
	string message1 = "------------------------------------------------------------------------------\n\n";
	string message2 = "------------------------------------------------------------------------------\n\n";
	string message3 = "---------------------------------Login System---------------------------------\n\n";
	string message4 = "------------------------------------------------------------------------------\n\n";
	string message5 = "------------------------------------------------------------------------------\n\n";
	string message6 = "------------------------------------------------------------------------------\n\n";

	console_color(ConsoleColor::Green);
	slow_print(message + message1 + message2 + message3 + message4 + message5 + message6, 4);
}

void wh()
{
	console_resize(800, 450);
}

void Login()
{
	console_clear();
	console_color(ConsoleColor::LightBlue);
	while (check)
	{
		::Starting();
		slow_print(U, 10);
		string name;
		std::cin >> name;
		std::cout << "\n";
		slow_print(P, 10);
		string pasw;
		std::cin >> pasw;

		if (name == "Amin" && pasw == "OMGTHISHAHA")
		{
			show_message("Welcome Back ! Admin", "Successful");
			check = false;
			console_clear();
		}
		else
		{
			console_color(ConsoleColor::Red);
			slow_print(E, 10);
			sleep_ms(2000);
			console_color(ConsoleColor::LightBlue);
			console_clear();
		}
	}
}

void Be()
{
	console_clear();
	console_color(ConsoleColor::LightBlue);
	while (cho)
	{
	::Starting();
	slow_print(O123, 10);
	int begin_ch;
	std::cin >> begin_ch;
		if (begin_ch == 1)
		{
			cho = false;
			Login();
		}
		else if (begin_ch == 2)
		{
			cho = false;
			exit(0);
		}
		else
		{
			console_color(ConsoleColor::Red);
			std::cout << "\nPlease Try Choice 1 or 2 ";
			sleep_ms(2000);
			console_clear();
			Be();
		}
	}
}