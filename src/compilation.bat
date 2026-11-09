@echo off
g++ Gravity.cpp -o Gravity.exe -IC:/SFML-3.0.2/include -LC:/SFML-3.0.2/lib -lsfml-graphics -lsfml-window -lsfml-system
g++ FastGravity.cpp -o FastGravity.exe -IC:/SFML-3.0.2/include -LC:/SFML-3.0.2/lib -lsfml-graphics -lsfml-window -lsfml-system