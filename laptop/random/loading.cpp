#include <iostream>

using namespace std;

void clear() {
    for (int i = 0; i < 20; i++) printf("                             \n");
    for (int i = 0; i < 20; i++) printf("\x1b[1A");
}

int main() {
    int n = 1;
    while (true) {
        n++;
        // if (n == 8000000 * 32) n = 0;
        // x *= x;
        // x %= 3456788;
        // if (n % 8000000 == 0) {
        // system("clear");
        clear();
        switch (n % 32) {
            case 0:printf("    .-\"\"\"\"-.\n \x1b[1A");break;
            case 1:printf("     -\"\"\"\"-.\n            \"\n\x1b[1A\x1b[1A");break;
            case 2:printf("      \"\"\"\"-.\n            \".\n\x1b[1A\x1b[1A");break;
            case 3:printf("       \"\"\"-.\n            \".\n              \\\n\x1b[1A\x1b[1A\x1b[1A");break;
            case 4:printf("        \"\"-.\n            \".\n              \\\n               |\n\x1b[1A\x1b[1A\x1b[1A\x1b[1A");break;
            case 5:printf("         \"-.\n            \".\n              \\\n               |\n               |\n\x1b[1A\x1b[1A\x1b[1A\x1b[1A\x1b[1A");break;
            case 6:printf("          -.\n            \".\n              \\\n               |\n               |\n              /\n\x1b[1A\x1b[1A\x1b[1A\x1b[1A\x1b[1A\x1b[1A");break;
            case 7:printf("           .\n            \".\n              \\\n               |\n               |\n              /\n            .\n\x1b[1A\x1b[1A\x1b[1A\x1b[1A\x1b[1A\x1b[1A\x1b[1A");break;
            case 8:printf("\n            \".\n              \\\n               |\n               |\n              /\n            .\"\n\x1b[1A\x1b[1A\x1b[1A\x1b[1A\x1b[1A\x1b[1A\x1b[1A");break;
            case 9:printf("\n             .\n              \\\n               |\n               |\n              /\n            .\"\n           \"\n\x1b[1A\x1b[1A\x1b[1A\x1b[1A\x1b[1A\x1b[1A\x1b[1A\x1b[1A");break;
            case 10:printf("\n\n              \\\n               |\n               |\n              /\n            .\"\n          -\"\n\x1b[1A\x1b[1A\x1b[1A\x1b[1A\x1b[1A\x1b[1A\x1b[1A\x1b[1A");break;
            case 11:printf("\n\n\n               |\n               |\n              /\n            .\"\n         .-\"\n\x1b[1A\x1b[1A\x1b[1A\x1b[1A\x1b[1A\x1b[1A\x1b[1A\x1b[1A");break;
            case 12:printf("\n\n\n\n               |\n              /\n            .\"\n        ..-\"\n\x1b[1A\x1b[1A\x1b[1A\x1b[1A\x1b[1A\x1b[1A\x1b[1A\x1b[1A");break;
            case 13:printf("\n\n\n\n\n              /\n            .\"\n       ...-\"\n\x1b[1A\x1b[1A\x1b[1A\x1b[1A\x1b[1A\x1b[1A\x1b[1A\x1b[1A");break;
            case 14:printf("\n\n\n\n\n\n            .\"\n      ....-\"\n\x1b[1A\x1b[1A\x1b[1A\x1b[1A\x1b[1A\x1b[1A\x1b[1A\x1b[1A");break;
            case 15:printf("\n\n\n\n\n\n            .\n     -....-\"\n\x1b[1A\x1b[1A\x1b[1A\x1b[1A\x1b[1A\x1b[1A\x1b[1A\x1b[1A");break;
            case 16:printf("\n\n\n\n\n\n\n    \"-....-\"\n\x1b[1A\x1b[1A\x1b[1A\x1b[1A\x1b[1A\x1b[1A\x1b[1A\x1b[1A");break;
            case 17:printf("\n\n\n\n\n\n   .\n    \"-....-\n\x1b[1A\x1b[1A\x1b[1A\x1b[1A\x1b[1A\x1b[1A\x1b[1A\x1b[1A");break;
            case 18:printf("\n\n\n\n\n\n  \".\n    \"-....\n\x1b[1A\x1b[1A\x1b[1A\x1b[1A\x1b[1A\x1b[1A\x1b[1A\x1b[1A");break;
            case 19:printf("\n\n\n\n\n \\\n  \".\n    \"-...\n\x1b[1A\x1b[1A\x1b[1A\x1b[1A\x1b[1A\x1b[1A\x1b[1A\x1b[1A");break;
            case 20:printf("\n\n\n\n|\n \\\n  \".\n    \"-..\n\x1b[1A\x1b[1A\x1b[1A\x1b[1A\x1b[1A\x1b[1A\x1b[1A\x1b[1A");break;
            case 21:printf("\n\n\n|\n|\n \\\n  \".\n    \"-.\n\x1b[1A\x1b[1A\x1b[1A\x1b[1A\x1b[1A\x1b[1A\x1b[1A\x1b[1A");break;
            case 22:printf("\n\n /\n|\n|\n \\\n  \".\n    \"-\n\x1b[1A\x1b[1A\x1b[1A\x1b[1A\x1b[1A\x1b[1A\x1b[1A\x1b[1A");break;
            case 23:printf("\n  .\n /\n|\n|\n \\\n  \".\n    \"\n\x1b[1A\x1b[1A\x1b[1A\x1b[1A\x1b[1A\x1b[1A\x1b[1A\x1b[1A");break;
            case 24:printf("\n  .\"\n /\n|\n|\n \\\n  \".\n\x1b[1A\x1b[1A\x1b[1A\x1b[1A\x1b[1A\x1b[1A\x1b[1A");break;
            case 25:printf("    .\n  .\"\n /\n|\n|\n \\\n  \"\n\x1b[1A\x1b[1A\x1b[1A\x1b[1A\x1b[1A\x1b[1A\x1b[1A");break;
            case 26:printf("    .-\n  .\"\n /\n|\n|\n \\\n\x1b[1A\x1b[1A\x1b[1A\x1b[1A\x1b[1A\x1b[1A");break;
            case 27:printf("    .-\"\n  .\"\n /\n|\n|\n\x1b[1A\x1b[1A\x1b[1A\x1b[1A\x1b[1A");break;
            case 28:printf("    .-\"\"\n  .\"\n /\n|\n\x1b[1A\x1b[1A\x1b[1A\x1b[1A");break;
            case 29:printf("    .-\"\"\"\n  .\"\n /\n\x1b[1A\x1b[1A\x1b[1A");break;
            case 30:printf("    .-\"\"\"\"\n  .\"\n\x1b[1A\x1b[1A");break;
            case 31:printf("    .-\"\"\"\"-\n   \"\n\x1b[1A\x1b[1A");break;
        }
        system("sleep 0.1");
    }
    // printf("    .-\"\"\"\"-.\n  .\"        \".\n /            \\\n|              |\n|              |\n \\            /\n  \".        .\"\n    \"-....-\"\n");
}