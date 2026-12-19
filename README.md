# PF-Calculator-260201060
# C++ Calculator Using Raylib

**Created by:** Aleena Wasim  
**Roll no:** 260201060
**Section:** CS 07-A

## Project Description
A simple graphical calculator developed in C++ using the Raylib graphics library. It performs basic arithmetic operations through an interactive graphical interface.

## GUI Library Used

- Raylib

## Tools Used

- C++
- Raylib
- Visual Studio Code
- Ubuntu WSL
- MinGW-w64 (for Windows executable)

## Build Command (Linux / WSL)
g++ main.cpp -o calculator $(pkg-config --cflags raylib) -lraylib -lX11 -lGL -lm -lpthread -ldl -lrt

## Run Command (Linux / WSL)
./calculator
