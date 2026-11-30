#pragma once
#include <SFML/System.hpp>
#include <SFML/Window.hpp>
#include <SFML/Graphics.hpp>

#include <string>

using namespace sf;
using namespace std;

class MyKeyboard
{
public:
    string check(Event event, bool loggedIn)
    {
        if(loggedIn)
        {    
            if(event.key.code == Keyboard::A)
                return event.key.shift ?  "A" : "a";
            else if(event.key.code == Keyboard::B)
                return event.key.shift ? "B" : "b";
            else if(event.key.code == Keyboard::C)
                return event.key.shift ? "C" : "c";
            else if(event.key.code == Keyboard::D)
                return event.key.shift ? "D" : "d";
            else if(event.key.code == Keyboard::E)
                return event.key.shift ? "E" : "e";
            else if(event.key.code == Keyboard::F)
                return event.key.shift ? "F" : "f";
            else if(event.key.code == Keyboard::G)
                return event.key.shift ? "G" : "g";
            else if(event.key.code == Keyboard::H)
                return event.key.shift ? "H" : "h";
            else if(event.key.code == Keyboard::I)
                return event.key.shift ? "I" : "i";
            else if(event.key.code == Keyboard::J)
                return event.key.shift ? "J" : "j";
            else if(event.key.code == Keyboard::K)
                return event.key.shift ? "K" : "k";
            else if(event.key.code == Keyboard::L)
                return event.key.shift ? "L" : "l";
            else if(event.key.code == Keyboard::M)
                return event.key.shift ? "M" : "m";
            else if(event.key.code == Keyboard::N)
                return event.key.shift ? "N" : "n";
            else if(event.key.code == Keyboard::O)
                return event.key.shift ? "O" : "o";
            else if(event.key.code == Keyboard::P)
                return event.key.shift ? "P" : "p";
            else if(event.key.code == Keyboard::Q)
                return event.key.shift ? "Q" : "q";
            else if(event.key.code == Keyboard::R)
                return event.key.shift ? "R" : "r";
            else if(event.key.code == Keyboard::S)
                return event.key.shift ? "S" : "s";
            else if(event.key.code == Keyboard::T)
                return event.key.shift ? "T" : "t";
            else if(event.key.code == Keyboard::U)
                return event.key.shift ? "U" : "u";
            else if(event.key.code == Keyboard::V)
                return event.key.shift ? "V" : "v";
            else if(event.key.code == Keyboard::W)
                return event.key.shift ? "W" : "w";
            else if(event.key.code == Keyboard::X)
                return event.key.shift ? "X" : "x";
            else if(event.key.code == Keyboard::Y)
                return event.key.shift ? "Y" : "y";
            else if(event.key.code == Keyboard::Z)
                return event.key.shift ? "Z" : "z";
            else if(event.key.code == Keyboard::Backspace)
                return "BACKSPACE";
            else if(event.key.code == Keyboard::Space)
                return " ";
            else if(event.key.code == Keyboard::Enter)
                return "ENTER";
            else 
                return ""; 
        }
        else
        {   
            if(event.key.code == Keyboard::Num1)
                return "1";
            else if(event.key.code == Keyboard::Num2)
                return "2";
            else if(event.key.code == Keyboard::Num3)
                return "3";
            else if(event.key.code == Keyboard::Num4)
                return "4";
            else if(event.key.code == Keyboard::Num5)
                return "5";
            else if(event.key.code == Keyboard::Num6)
                return "6";
            else if(event.key.code == Keyboard::Num7)
                return "7";
            else if(event.key.code == Keyboard::Num8)
                return "8";
            else if(event.key.code == Keyboard::Num9)
                return "9";
            else if(event.key.code == Keyboard::Num0)
                return "0";
            else if(event.key.code == Keyboard::Backspace)
                return "BACKSPACE";
            else 
                return "";
            
        }
    }
};