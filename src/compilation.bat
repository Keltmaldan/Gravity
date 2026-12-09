@echo off
title planets compilation
windres resources.rc -O coff -o resources.o
g++ Gravity.cpp resources.o -o Gravity.exe -IC:/SFML-3.0.2/include -LC:/SFML-3.0.2/lib -lsfml-graphics -lsfml-window -lsfml-system
g++ FastGravity.cpp -o FastGravity.exe -IC:/SFML-3.0.2/include -LC:/SFML-3.0.2/lib -lsfml-graphics -lsfml-window -lsfml-system