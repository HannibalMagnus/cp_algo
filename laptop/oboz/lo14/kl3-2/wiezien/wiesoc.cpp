#include <bits/stdc++.h>
#define debug(x...) cerr << "[" #x "]: ", [](auto... $) {((cerr << $ << "; "), ...); }(x), cerr << '\n'
#define inf 1'000'000'000
typedef long long ll;

using namespace std;

const int MN = 105;

int n, liczba_zapytan;
int tab[MN][MN];
ll dp[MN][MN];

bool poprawnosc_sciezki(string s) {
    int p = 0, d = 0;
    if((int)s.size() != 2 * n - 2)
    	return false;
    for(int i = 0; i < (int)s.size(); i++) {
        if(s[i] == 'P')
        	p++;
        else if(s[i] == 'D')
        	d++;
        else
        	return false;
    }
    if(p != d)
    	return false;
    return true;
}

long long najdlozsza_sciezka() {
    for (int i = 1; i <= n; i++) dp[0][i] = dp[i][0] = -inf;
    for (int i = 1; i <= n; i++)
     for (int j = 1; j <= n; j++)
     dp[i][j] = ((i == 1 && j == 1)? 0 : max(dp[i - 1][j], dp[i][j - 1])) + tab[i - 1][j - 1];
    return dp[n][n];
}

long long suma_na_sciezce(string s) {
    liczba_zapytan++;
    long long odp = 0;
    int x = 0, y = 0;
    odp += tab[y][x];
    for(int i = 0; i < (int)s.size(); i++) {
        if(s[i] == 'D')
       		y++;
        else
        	x++;
        odp += tab[y][x];
    }
    return odp;
}

void end(int d, string msg) {
	if(d == 0)
		cout << "WRONG\n";
	else
		cout << "OK\n";
	cout << msg << '\n' << d << '\n';
}

int main(int argc, char** argv) {
	assert(argc == 4);
	int num_processes = atoi(argv[1]);
	assert(num_processes == 1);
	FILE *in = fdopen(atoi(argv[2]), "r");
	assert(in);
	FILE *out = fdopen(atoi(argv[3]), "w");

    cin >> n;
    for(int i = 0; i < n; i++) {
    	for(int j = 0; j < n; j++) {
    		cin >> tab[i][j];
    	}
    }
    fprintf(out, "%d\n", n);
    fflush(out);

    for(int i = 0; i <= n * n * n; i++) {
        char co;
        fscanf(in, " %c", &co);
        if(co == '?') {
            string zap = "";
            char buffer[256];
            fscanf(in, " %s", buffer);
            zap = buffer;
            if(i == n * n * n) {
                break;
            }
            if(poprawnosc_sciezki(zap) == false) {
                end(0, "Podano niepoprawną ścieżkę");
                return 0;
            }
            fprintf(out, "%lld\n", suma_na_sciezce(zap));
            fflush(out);
        }
        else if(co == '!') {
            string ans = "";
            char buffer[256];
            fscanf(in, " %s", buffer);
            ans = buffer;
            if(poprawnosc_sciezki(ans) == false) {
                end(0, "Podano niepoprawną ścieżkę");
                return 0;
            }
            ll mx_length = najdlozsza_sciezka();
            ll user_length = suma_na_sciezce(ans);
            liczba_zapytan--;
            if (user_length != mx_length) 
                end(0, "Oczekiwana długość [" + to_string(mx_length) + "] niezgodna z długością podanej ścieżki [" + to_string(user_length) + "]");
            else if (liczba_zapytan <= n * n - 2 * n + 2)
                end(100, "OK");
            else if (liczba_zapytan <= n * n)
                end(80, "OK");
            else if (liczba_zapytan <= 2 * n * n)
                end(50, "OK");
            else if(liczba_zapytan <= n * n * n)
                end(20, "OK");
            else
                end(0, "");
            return 0;
        }
        else {
            cerr << "Oczekiwano ? lub !\n";
            end(0, "Oczekiwano ? lub !");
            return 0;
        }
    }
    cerr << "Przekroczono limit zapytań\n";
    end(0, "Przekroczono limit zapytań");

    return 0;
}
