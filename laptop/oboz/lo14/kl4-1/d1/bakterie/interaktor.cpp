#include<bits/stdc++.h>
#include "solve_dlazaw.hpp"

using namespace std;
using namespace Solve;
using ll = long long;
using vi = vector<int>;
using vvi = vector<vi>;

const int MAX_N = 23, Q_MAX = 1000;
int n, m, sub, T;
vector<vector<int>> B, K;
int stop_count, total, mic_left, succ;

function<void(int, string)>  end_prog = {};
function<void()>  print_state = {};
function<void(int)>  print_int = {};


void wait(int t){
	if(t < 1 || t > 1000)end_prog(0, "CZEKAJ wywołano na czasie równym " + to_string(t) + ", który jest poza przedziałem [1, 1000].");
	T += t;
	print_state();
}

void exam(int x, int y) {
	if(x < 1 || x > n || y < 1 || y > m){
		end_prog(0, "BADAJ wywołano dla pola (" + to_string(x) + ", " + to_string(y) + 
			"), które jest poza planszą o wymiarach "  + to_string(n) + " x " + to_string(m));
	}
	x--;
	y--;
	int ile = 0;
	if(B[(x + T * (n - 1)) % n][y]){
		ile ++;
		B[(x + T * (n - 1)) % n][y]	= 0;
	}
	if(K[x][(y + T * (m - 1) ) % m]){
		ile++;
		K[x][(y + T * (m - 1) ) % m] = 0;
	}
	
	if(!ile){
		end_prog(0, "BADAJ wywołano dla pola (" + to_string(x+1) + ", " + to_string(y+1) + 
			"), na którym nie ma żadnej bakterii");
	}
	print_int(ile);
	mic_left -= ile;
	if(ile == 1)succ++;
	if(mic_left == 0){
		double acc = (100-5*log2(max(9, stop_count)-8));
		double eff = 100 * pow(double(succ)/total, 3);
		int pts = min(100, max(0, int(acc * eff) / 100));
		end_prog(pts, "OK. dokładność: " + to_string(acc) + "%, efektywność: " + to_string(eff) + "%, wywołań CZEKAJ: "
		 + to_string(stop_count) + ", wywołań BADAJ zakończona sukcesem: " + to_string(succ) + " spośród " + to_string(total));
	}
}


int main(int argc, char** argv) {
    auto& I = Interactor::create(argc, argv);
	
	end_prog = [&] (int score, const std::string& msg) {
        I.end(score, msg);
    };
	
	auto& input = I.test_reader();
    input >> n >> m >> sub >> T;

	B.resize(n, vi(m));
	K.resize(n, vi(m));
	for(int i = 0; i < n; i++){
		for(int j = 0; j < m; j++){
			input >> B[i][j];
			total += B[i][j];
		}
	}

	for(int i = 0; i < n; i++){
		for(int j = 0; j < m; j++){
			input >> K[i][j];
			total+= K[i][j];
		}
	}
	mic_left = total;

	print_state = [&](){
		bool empty = 0;
		for(int i = 0; i < n; i++){
			for(int j = 0; j < m; j++){
				if(B[(i + T * (n - 1)) % n][j] || K[i][(j + T * (m - 1) ) % m]){
					I.writer(0) << 1;
				}
				else{
					I.writer(0) << 0;
					empty = 1;
				}
			}
			I.writer(0) << endl;
		}
		if(stop_count == 0){
			assert(empty);
		}
	};

	print_int = [&](int x){
		I.writer(0) << x << endl;
	};

	I.writer(0) << n << " " << m  << " " << sub << endl;
	print_state();

	while(true){
       	string s;
        I.reader(0) >> s;
		if(s == "CZEKAJ" && stop_count == Q_MAX){
        	end_prog(0, "CZEKAJ wywołane za dużo razy");
		}
		if(s == "BADAJ"){
			int x, y;
			I.reader(0) >> x >> y;
			exam(x, y);
        }
        else if(s == "CZEKAJ"){
			stop_count++;
			int t;
			I.reader(0) >> t;
			wait(t);
        }
        else{
        	end_prog(0, "Oczekiwano CZEKAJ lub BADAJ, otrzymano " + s);
        }
    }

	return 0;
}