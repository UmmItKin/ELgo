## ELgo

This is a cheat tool for CS:GO, written in C++. It was originally created with Microsoft Visual Studio; the project now builds with CMake.

### Purpose

This project was created for technical and stand-alone use. It was not intended for widespread distribution or use in competitive play but rather as a personal exploration into game modifications and automation.

## Update for 2024

I developed this script during high school (F3-F4, 2018-2019). Previously, this project was closed-source, but I’ve decided to make it open-source now.

### Will You Continue Development?

Yes. Since I’ve been using GNU/Linux as my daily driver for a long time, Windows software is no longer a priority for me, so development will continue as a Linux version for CS2. No more Windows-related updates are planned.

## Status

**Important:** this project is still in the preparation stage. The Linux platform layer builds with `just build`, but the source files still use the original CS:GO memory offsets, so it is not usable with CS2 yet.

## Build

Requires CMake, Ninja and [just](https://github.com/casey/just). No prebuilt executable is included; build it with the commands below.

```sh
just build        # Release build
just build Debug  # Debug build
just run          # build and run
just clean        # remove build output
```

Without just:

```sh
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Release
cmake --build build --parallel
./build/elgo
```

## Features

Here’s a list of the features included in this CS:GO cheat:

- **Trigger Bot** - Press F1 to toggle, hold ALT to trigger
- **BunnyHop** - Press F2 to toggle, hold SPACE to bunnyhop
- **Anti-Flash** - Press F3 to toggle
- **Anti-Smoke** - Press F4 to toggle
- **No Hand** - Press NumPad0 to toggle
- **Radar Hack** - Press NumPad1 to toggle
- **FOV Changer** - Press NumPad2 to toggle
- **Enable 3rd Person Mode** - Press NumPad3 to toggle

![wait](./Wait-you-open-csgo.png)
![main](./Main.png)
