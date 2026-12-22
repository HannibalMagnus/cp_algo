#include <iostream>

using namespace std;

int main() {
    string s = " ", l1, l2, l3, l4, l5;
    getline(cin, s);
    while (cin.get() != EOF) {
        for (int i = 0; i < s.size(); i++) {
            if (s[i] == 'a') {
                l1 += " .-. ";
            } else if (s[i] == 'b') {
                l1 += "|''\\ ";
            } else if (s[i] == 'c') {
                l1 += "  .-''";
            } else if (s[i] == 'd') {
                l1 += "|''-. ";
            } else if (s[i] == 'e') {
                l1 += "|\"\"\"\"";
            } else if (s[i] == 'f') {
                l1 += "|\"\"\"\"";
            } else if (s[i] == 'g') {
                l1 += "  .--. ";
            } else if (s[i] == 'h') {
                l1 += "|    |";
            } else if (s[i] == 'i') {
                l1 += "|";
            } else if (s[i] == 'j') {
                l1 += "    |";
            } else if (s[i] == 'k') {
                l1 += "|  /";
            } else if (s[i] == 'l') {
                l1 += "|    ";
            } else if (s[i] == 'm') {
                l1 += "|\\   /|";
            } else if (s[i] == 'n') {
                l1 += "|\\    |";
            } else if (s[i] == 'o') {
                l1 += "  .--.  ";
            } else if (s[i] == 'p') {
                l1 += "|''-. ";
            } else if (s[i] == 'q') {
                l1 += "  .--.  ";
            } else if (s[i] == 'r') {
                l1 += "|''-. ";
            } else if (s[i] == 's') {
                l1 += " .--. ";
            } else if (s[i] == 't') {
                l1 += "\"\"\"|\"\"\"";
            } else if (s[i] == 'u') {
                l1 += "|     |";
            } else if (s[i] == 'v') {
                l1 += "|   |";
            } else if (s[i] == 'w') {
                l1 += "|     |";
            } else if (s[i] == 'x') {
                l1 += "\\   /";
            } else if (s[i] == 'y') {
                l1 += "\\   /";
            } else if (s[i] == 'z') {
                l1 += "\"\"\"\"/";
            } if (s[i] == ' ') {
                l1 += "    ";
            } 
            l1 += "   ";
            if (s[i] == 'a') {
                l2 += "/   \\";
            } else if (s[i] == 'b') {
                l2 += "|   |";
            } else if (s[i] == 'c') {
                l2 += " /    ";
            } else if (s[i] == 'd') {
                l2 += "|    \\";
            } else if (s[i] == 'e') {
                l2 += "|    ";
            } else if (s[i] == 'f') {
                l2 += "|    ";
            } else if (s[i] == 'g') {
                l2 += " /     ";
            } else if (s[i] == 'h') {
                l2 += "|    |";
            } else if (s[i] == 'i') {
                l2 += "|";
            } else if (s[i] == 'j') {
                l2 += "    |";
            } else if (s[i] == 'k') {
                l2 += "| / ";
            } else if (s[i] == 'l') {
                l2 += "|    ";
            } else if (s[i] == 'm') {
                l2 += "| \\ / |";
            } else if (s[i] == 'n') {
                l2 += "| \\   |";
            } else if (s[i] == 'o') {
                l2 += " /    \\ ";
            } else if (s[i] == 'p') {
                l2 += "|    |";
            } else if (s[i] == 'q') {
                l2 += " /    \\ ";
            } else if (s[i] == 'r') {
                l2 += "|    |";
            } else if (s[i] == 's') {
                l2 += "|     ";
            } else if (s[i] == 't') {
                l2 += "   |   ";
            } else if (s[i] == 'u') {
                l2 += "|     |";
            } else if (s[i] == 'v') {
                l2 += "|_ _|";
            } else if (s[i] == 'w') {
                l2 += "|     |";
            } else if (s[i] == 'x') {
                l2 += " \\ / ";
            } else if (s[i] == 'y') {
                l2 += " \\ / ";
            } else if (s[i] == 'z') {
                l2 += "   / ";
            } if (s[i] == ' ') {
                l2 += "    ";
            } 
            l2 += "   ";
            if (s[i] == 'a') {
                l3 += "|___|";
            } else if (s[i] == 'b') {
                l3 += "|--< ";
            } else if (s[i] == 'c') {
                l3 += "|     ";
            } else if (s[i] == 'd') {
                l3 += "|    |";
            } else if (s[i] == 'e') {
                l3 += "|----";
            } else if (s[i] == 'f') {
                l3 += "|----";
            } else if (s[i] == 'g') {
                l3 += "|    _ ";
            } else if (s[i] == 'h') {
                l3 += "|----|";
            } else if (s[i] == 'i') {
                l3 += "|";
            } else if (s[i] == 'j') {
                l3 += "    |";
            } else if (s[i] == 'k') {
                l3 += "|<  ";
            } else if (s[i] == 'l') {
                l3 += "|    ";
            } else if (s[i] == 'm') {
                l3 += "|  '  |";
            } else if (s[i] == 'n') {
                l3 += "|  \\  |";
            } else if (s[i] == 'o') {
                l3 += "|      |";
            } else if (s[i] == 'p') {
                l3 += "|..-' ";
            } else if (s[i] == 'q') {
                l3 += "|      |";
            } else if (s[i] == 'r') {
                l3 += "|..-' ";
            } else if (s[i] == 's') {
                l3 += " '--. ";
            } else if (s[i] == 't') {
                l3 += "   |   ";
            } else if (s[i] == 'u') {
                l3 += "|     |";
            } else if (s[i] == 'v') {
                l3 += " | | ";
            } else if (s[i] == 'w') {
                l3 += "|  A  |";
            } else if (s[i] == 'x') {
                l3 += "  X  ";
            } else if (s[i] == 'y') {
                l3 += "  |  ";
            } else if (s[i] == 'z') {
                l3 += "  /  ";
            } if (s[i] == ' ') {
                l3 += "    ";
            } 
            l3 += "   ";
            if (s[i] == 'a') {
                l4 += "|   |";
            } else if (s[i] == 'b') {
                l4 += "|   |";
            } else if (s[i] == 'c') {
                l4 += " \\    ";
            } else if (s[i] == 'd') {
                l4 += "|    /";
            } else if (s[i] == 'e') {
                l4 += "|    ";
            } else if (s[i] == 'f') {
                l4 += "|    ";
            } else if (s[i] == 'g') {
                l4 += " \\  ' |";
            } else if (s[i] == 'h') {
                l4 += "|    |";
            } else if (s[i] == 'i') {
                l4 += "|";
            } else if (s[i] == 'j') {
                l4 += "\\   /";
            } else if (s[i] == 'k') {
                l4 += "| \\ ";
            } else if (s[i] == 'l') {
                l4 += "|    ";
            } else if (s[i] == 'm') {
                l4 += "|     |";
            } else if (s[i] == 'n') {
                l4 += "|   \\ |";
            } else if (s[i] == 'o') {
                l4 += " \\    / ";
            } else if (s[i] == 'p') {
                l4 += "|     ";
            } else if (s[i] == 'q') {
                l4 += " \\    / ";
            } else if (s[i] == 'r') {
                l4 += "|  \\  ";
            } else if (s[i] == 's') {
                l4 += "     |";
            } else if (s[i] == 't') {
                l4 += "   |   ";
            } else if (s[i] == 'u') {
                l4 += "\\     /";
            } else if (s[i] == 'v') {
                l4 += " |_| ";
            } else if (s[i] == 'w') {
                l4 += "| / \\ |";
            } else if (s[i] == 'x') {
                l4 += " / \\ ";
            } else if (s[i] == 'y') {
                l4 += "  |  ";
            } else if (s[i] == 'z') {
                l4 += " /   ";
            } if (s[i] == ' ') {
                l4 += "    ";
            } 
            l4 += "   ";
            if (s[i] == 'a') {
                l5 += "|   |";
            } else if (s[i] == 'b') {
                l5 += "|../ ";
            } else if (s[i] == 'c') {
                l5 += "  '-..";
            } else if (s[i] == 'd') {
                l5 += "|..-' ";
            } else if (s[i] == 'e') {
                l5 += "|____";
            } else if (s[i] == 'f') {
                l5 += "|    ";
            } else if (s[i] == 'g') {
                l5 += "  '--' ";
            } else if (s[i] == 'h') {
                l5 += "|    |";
            } else if (s[i] == 'i') {
                l5 += "|";
            } else if (s[i] == 'j') {
                l5 += " '-' ";
            } else if (s[i] == 'k') {
                l5 += "|  \\";
            } else if (s[i] == 'l') {
                l5 += "|____";
            } else if (s[i] == 'm') {
                l5 += "|     |";
            } else if (s[i] == 'n') {
                l5 += "|    \\|";
            } else if (s[i] == 'o') {
                l5 += "  '--'  ";
            } else if (s[i] == 'p') {
                l5 += "|     ";
            } else if (s[i] == 'q') {
                l5 += "  '--'\\ ";
            } else if (s[i] == 'r') {
                l5 += "|   \\ ";
            } else if (s[i] == 's') {
                l5 += " '--' ";
            } else if (s[i] == 't') {
                l5 += "   |   ";
            } else if (s[i] == 'u') {
                l5 += " '._.' ";
            } else if (s[i] == 'v') {
                l5 += "  |  ";
            } else if (s[i] == 'w') {
                l5 += "|/   \\|";
            } else if (s[i] == 'x') {
                l5 += "/   \\";
            } else if (s[i] == 'y') {
                l5 += "  |  ";
            } else if (s[i] == 'z') {
                l5 += "/____";
            } if (s[i] == ' ') {
                l5 += "    ";
            } 
            l5 += "   ";
        }
        cout << l1 << "\n" << l2 << "\n" << l3 << "\n" << l4 << "\n" << l5 << "\n\n";
        getline(cin, s);
    } 
} 