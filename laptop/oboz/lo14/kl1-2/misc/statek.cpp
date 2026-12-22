#include <iostream>
#include <vector>

using namespace std;

const int size = 21;
int x = 0;
string water1 = "  ~    ~       ~   ~   ~   ~    ~  ~    ~   ~   ~   ~  ~";
string water2 = "   ~    ~   ~    ~   ~   ~   ~      ~    ~   ~   ~   ~  ";
string water3 = "~     ~    ~    ~  ~      ~    ~  ~   ~    ~   ~   ~  ~ ";
void water() {
    for (int i = x; i < size + x; i++) cout << water1[i % water1.size()];
    cout << "\n";
    for (int i = x; i < size + x; i++) cout << water2[i % water2.size()];
    cout << "\n";
    for (int i = x; i < size + x; i++) cout << water3[i % water3.size()];
    cout << "\n";
    x++;
    for (int i = 0; i < 100000000; i++) {}
}

int main() {
    cout.tie(0);
    while (true) {
        system("clear");
        printf("\n\n\n\n_____________________\n");
        water();
        system("clear");
        printf("\n\n\n_\n/____________________\n");
        water();
        system("clear");
        printf("\n\\\n/\n__\n_/_______________\n");
        water();
        system("clear");
        printf("\n|\\\n|/\n|__\n__/__________________\n");
        water();
        system("clear");
        printf("\n |\\\n |/\n_|__\n___/_________________\n");
        water();
        system("clear");
        printf("\n| |\\\n  |/\n__|__\n____/________________\n");
        water();
        system("clear");
        printf("\\\n | |\\\n/  |/\n___|__\n_____/_______________\n");
        water();
        system("clear");
        printf("|\\\n| | |\\\n|/  |/\n|___|__\n______/______________\n");
        water();
        system("clear");
        printf(" |\\\n | | |\\\n |/  |/\n_|___|__\n_______/_____________\n");
        water();
        system("clear");
        printf("  |\\\n\\ | | |\\\n/ |/  |/\n__|___|__\n________/____________\n");
        water();
        system("clear");
        printf("   |\\\n|\\ | | |\\\n|/ |/  |/\n|__|___|__\n_________/___________\n");
        water();
        system("clear");
        printf("    |\\\n |\\ | | |\\\n |/ |/  |/\n_|__|___|__\n__________/__________\n");
        water();
        system("clear");
        printf("     |\\\n  |\\ | | |\\\n  |/ |/  |/\n__|__|___|__\n\\__________/_________\n");
        water();
        system("clear");
        printf("      |\\\n   |\\ | | |\\\n   |/ |/  |/\n __|__|___|__\n_\\__________/________\n");
        water();
        system("clear");
        printf("       |\\\n    |\\ | | |\\\n    |/ |/  |/\n  __|__|___|__\n__\\__________/_______\n");
        water();
        system("clear");
        printf("        |\\\n     |\\ | | |\\\n     |/ |/  |/\n   __|__|___|__\n___\\__________/______\n");
        water();
        system("clear");
        printf("         |\\\n      |\\ | | |\\\n      |/ |/  |/\n    __|__|___|__\n____\\__________/_____\n");
        water();
        system("clear");
        printf("          |\\\n       |\\ | | |\\\n       |/ |/  |/\n     __|__|___|__\n_____\\__________/____\n");
        water();
        system("clear");
        printf("           |\\\n        |\\ | | |\\\n        |/ |/  |/\n      __|__|___|__\n______\\__________/___\n");
        water();
        system("clear");
        printf("            |\\\n         |\\ | | |\\\n         |/ |/  |/\n       __|__|___|__\n_______\\__________/__\n");
        water();
        system("clear");
        printf("             |\\\n          |\\ | | |\\\n          |/ |/  |/\n        __|__|___|__\n________\\__________/_\n");
        water();
        system("clear");
        printf("              |\\\n           |\\ | | |\\\n           |/ |/  |/\n         __|__|___|__\n_________\\__________/\n");
        water();
        system("clear");
        printf("               |\\\n            |\\ | | |\\\n            |/ |/  |/\n          __|__|___|_\n__________\\__________\n");
        water();
        system("clear");
        printf("                |\\\n             |\\ | | |\n             |/ |/  |\n           __|__|___|\n___________\\_________\n");
        water();
        system("clear");
        printf("                 |\\\n              |\\ | | \n              |/ |/  \n            __|__|___\n____________\\________\n");
        water();
        system("clear");
        printf("                  |\\\n               |\\ | |\n               |/ |/ \n             __|__|__\n_____________\\_______\n");
        water();
        system("clear");
        printf("                   |\\\n                |\\ | \n                |/ |/ \n              __|__|_\n______________\\______\n");
        water();
        system("clear");
        printf("                    |\n                 |\\ |\n                 |/ |\n               __|__|\n_______________\\_____\n");
        water();
        system("clear");
        printf("\n                  |\\ \n                  |/ \n                __|__\n________________\\____\n");
        water();
        system("clear");
        printf("\n\n\n                   __\n___________________\\_\n");
        water();
        system("clear");
        printf("\n\n\n                    _\n____________________\\\n");
        water();
        system("clear");
        printf("\n\n\n\n_____________________\n");
        water();
    }
}