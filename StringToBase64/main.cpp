#include <windows.h>
#include <iostream>
#include <string>

const char base64Characters[65] =
"ABCDEFGHIJKLMNOPQRSTUVWXYZ"
"abcdefghijklmnopqrstuvwxyz"
"0123456789+/";

std::string stringToBase64(const std::string& input) 
{
    std::string output;
    int val = 0, valb = -6;
    for (unsigned char c : input) {
        val = (val << 8) + c;
        valb += 8;
        while (valb >= 0) {
            output.push_back(base64Characters[(val >> valb) & 0x3F]);
            valb -= 6;
        }
    }
    if (valb > -6) output.push_back(base64Characters[((val << 8) >> (valb + 8)) & 0x3F]);
    while (output.size() % 4) output.push_back('=');
    return output;
}

int main()
{
    // had to use SetConsoleTitle to identify this project easily
    SetConsoleTitle(L"Simple String To Base64 Converter");

    std::string text;
    std::cout << "Enter a string to convert into base64: ";
    std::getline(std::cin, text);

    std::string base64Output = stringToBase64(text);
    std::cout << "Converted string into base64 is: " << base64Output << std::endl;

    system("pause");
    return 0;
}