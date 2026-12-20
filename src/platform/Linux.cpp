#include "platform.hpp"

#include <chrono>
#include <cstdio>
#include <cstring>
#include <fcntl.h>
#include <glob.h>
#include <iostream>
#include <linux/input.h>
#include <string>
#include <thread>
#include <unistd.h>
#include <vector>

namespace
{
	constexpr int kKeyCount = 12;

	struct KeyState
	{
		bool down = false;
		bool pressed = false;
	};

	KeyState states[kKeyCount];
	std::vector<int> devices;
	bool devicesScanned = false;

	int inputCode(Key key)
	{
		switch (key)
		{
		case Key::F1: return KEY_F1;
		case Key::F2: return KEY_F2;
		case Key::F3: return KEY_F3;
		case Key::F4: return KEY_F4;
		case Key::F6: return KEY_F6;
		case Key::NumPad0: return KEY_KP0;
		case Key::NumPad1: return KEY_KP1;
		case Key::NumPad2: return KEY_KP2;
		case Key::NumPad3: return KEY_KP3;
		case Key::Alt: return KEY_LEFTALT;
		case Key::Space: return KEY_SPACE;
		case Key::Mouse4: return BTN_SIDE;
		}
		return 0;
	}

	void scanDevices()
	{
		devicesScanned = true;
		glob_t paths;
		if (glob("/dev/input/event*", 0, nullptr, &paths) != 0)
			return;
		for (size_t i = 0; i < paths.gl_pathc; ++i)
		{
			const int fd = open(paths.gl_pathv[i], O_RDONLY | O_NONBLOCK);
			if (fd >= 0)
				devices.push_back(fd);
		}
		globfree(&paths);
	}

	void pollEvents()
	{
		if (!devicesScanned)
			scanDevices();
		if (devices.empty())
			return;

		input_event events[64];
		for (int fd : devices)
		{
			const ssize_t bytes = read(fd, events, sizeof(events));
			if (bytes <= 0)
				continue;
			const ssize_t count = bytes / static_cast<ssize_t>(sizeof(input_event));
			for (ssize_t i = 0; i < count; ++i)
			{
				if (events[i].type != EV_KEY)
					continue;
				for (int k = 0; k < kKeyCount; ++k)
				{
					if (inputCode(static_cast<Key>(k)) != events[i].code)
						continue;
					KeyState& state = states[k];
					if (events[i].value == 1)
					{
						state.down = true;
						state.pressed = true;
					}
					else if (events[i].value == 0)
					{
						state.down = false;
					}
				}
			}
		}
	}
}

void sleep_ms(int ms)
{
	std::this_thread::sleep_for(std::chrono::milliseconds(ms));
}

bool key_down(Key key)
{
	pollEvents();
	return states[static_cast<int>(key)].down;
}

bool key_pressed(Key key)
{
	pollEvents();
	KeyState& state = states[static_cast<int>(key)];
	const bool pressed = state.pressed;
	state.pressed = false;
	return pressed;
}

void console_clear()
{
	std::printf("\033[2J\033[H");
	std::fflush(stdout);
}

void console_color(ConsoleColor color)
{
	const char* code = "\033[0m";
	switch (color)
	{
	case ConsoleColor::Green: code = "\033[92m"; break;
	case ConsoleColor::Red: code = "\033[91m"; break;
	case ConsoleColor::Yellow: code = "\033[93m"; break;
	case ConsoleColor::LightRed: code = "\033[91m"; break;
	case ConsoleColor::LightBlue: code = "\033[94m"; break;
	case ConsoleColor::Default: break;
	}
	std::printf("%s", code);
	std::fflush(stdout);
}

void console_title(const char* title)
{
	std::printf("\033]0;%s\a", title);
	std::fflush(stdout);
}

void console_move(int x, int y)
{
	std::printf("\033[%d;%dH", y + 1, x + 1);
	std::fflush(stdout);
}

void console_move_up(int lines)
{
	if (lines <= 0)
		return;
	std::printf("\033[%dA\r", lines);
	std::fflush(stdout);
}

void console_resize(int width, int height)
{
	std::printf("\033[8;%d;%dt", height, width);
	std::fflush(stdout);
}

void show_message(const char* text, const char* title)
{
	std::printf("%s: %s\n", title, text);
	std::fflush(stdout);
}

Choice show_choice(const char* text, const char* title)
{
	std::printf("%s\n%s (y/n/c): ", title, text);
	std::fflush(stdout);
	std::string answer;
	if (!std::getline(std::cin, answer))
		return Choice::Cancel;
	if (answer == "y" || answer == "Y")
		return Choice::Yes;
	if (answer == "n" || answer == "N")
		return Choice::No;
	return Choice::Cancel;
}

bool window_open(const char* title)
{
	(void)title;
	// shortcut: no window lookup on Linux yet, upgrade when the CS2 port picks a display server
	return true;
}
