#include "platform.hpp"
#include <Windows.h>
#include <cstdlib>

namespace
{
	int vkCode(Key key)
	{
		switch (key)
		{
		case Key::F1: return VK_F1;
		case Key::F2: return VK_F2;
		case Key::F3: return VK_F3;
		case Key::F4: return VK_F4;
		case Key::F6: return VK_F6;
		case Key::NumPad0: return VK_NUMPAD0;
		case Key::NumPad1: return VK_NUMPAD1;
		case Key::NumPad2: return VK_NUMPAD2;
		case Key::NumPad3: return VK_NUMPAD3;
		case Key::Alt: return VK_MENU;
		case Key::Space: return VK_SPACE;
		case Key::Mouse4: return VK_XBUTTON1;
		}
		return 0;
	}
}

void sleep_ms(int ms)
{
	Sleep(ms);
}

bool key_down(Key key)
{
	return (GetAsyncKeyState(vkCode(key)) & 0x8000) != 0;
}

bool key_pressed(Key key)
{
	return (GetAsyncKeyState(vkCode(key)) & 1) != 0;
}

void console_clear()
{
	system("cls");
}

void console_color(ConsoleColor color)
{
	WORD attr = FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE;
	switch (color)
	{
	case ConsoleColor::Green: attr = FOREGROUND_GREEN | FOREGROUND_INTENSITY; break;
	case ConsoleColor::Red: attr = FOREGROUND_RED | FOREGROUND_INTENSITY; break;
	case ConsoleColor::Yellow: attr = 0x0E; break;
	case ConsoleColor::LightRed: attr = 0x0C; break;
	case ConsoleColor::LightBlue: attr = 0x0B; break;
	case ConsoleColor::Default: break;
	}
	SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), attr);
}

void console_title(const char* title)
{
	SetConsoleTitleA(title);
}

void console_move(int x, int y)
{
	COORD position = { static_cast<SHORT>(x), static_cast<SHORT>(y) };
	SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), position);
}

void console_move_up(int lines)
{
	HANDLE handle = GetStdHandle(STD_OUTPUT_HANDLE);
	CONSOLE_SCREEN_BUFFER_INFO info;
	if (!GetConsoleScreenBufferInfo(handle, &info))
		return;
	COORD position = { 0, static_cast<SHORT>(info.dwCursorPosition.Y - lines) };
	SetConsoleCursorPosition(handle, position);
}

void console_resize(int width, int height)
{
	HWND console = GetConsoleWindow();
	RECT rect;
	if (!GetWindowRect(console, &rect))
		return;
	MoveWindow(console, rect.left, rect.top, width, height, TRUE);
}

void show_message(const char* text, const char* title)
{
	MessageBoxA(0, text, title, MB_OK | MB_ICONINFORMATION);
}

Choice show_choice(const char* text, const char* title)
{
	const int result = MessageBoxA(0, text, title, MB_YESNOCANCEL);
	if (result == IDYES)
		return Choice::Yes;
	if (result == IDNO)
		return Choice::No;
	return Choice::Cancel;
}

bool window_open(const char* title)
{
	return FindWindowA(0, title) != nullptr;
}
