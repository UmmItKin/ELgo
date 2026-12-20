#pragma once

enum class Key
{
	F1, F2, F3, F4, F6,
	NumPad0, NumPad1, NumPad2, NumPad3,
	Alt, Space, Mouse4
};

enum class ConsoleColor
{
	Default, Green, Red, Yellow, LightRed, LightBlue
};

enum class Choice
{
	Yes, No, Cancel
};

void sleep_ms(int ms);
bool key_down(Key key);
bool key_pressed(Key key);
void console_clear();
void console_color(ConsoleColor color);
void console_title(const char* title);
void console_move(int x, int y);
void console_move_up(int lines);
void console_resize(int width, int height);
void show_message(const char* text, const char* title);
Choice show_choice(const char* text, const char* title);
bool window_open(const char* title);
