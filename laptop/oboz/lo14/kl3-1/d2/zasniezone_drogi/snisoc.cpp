#include <bits/stdc++.h>

using namespace std;

void _result(bool correct, int points, string comment) {

    cerr << "Werdykt nieostateczny:\n";
    cerr << (correct ? "OK" : "WRONG") << endl << flush << flush;
    cerr << comment << endl << flush;
    cerr << points << endl << flush;
    cerr << "Jeśli nie zgadza się on z poniższym werdyktem, prawdopodobnie nastąpił błąd komunikacji"<<endl << flush;

    cout << (correct ? "OK" : "WRONG") << endl << flush << flush;
    cout << comment << endl << flush;
    cout << points << endl << flush;
    exit(0);
}

void fail(string comment = "", int points = 0) {
    _result(false, points, comment);
}

void success(string comment = "", int points = 100) {
    _result(true, points, comment);
}

const int MAX_TURNS = 20;
const int MAX_VERT = 505;

vector<pair<int, int>> E[MAX_VERT];
vector<int> to_root[MAX_VERT];

void dfs(int v){
    for(auto [u, e] : E[v]){
        if(to_root[u].empty() && u){
            to_root[u].push_back(e);
            for(int e : to_root[v]){
                to_root[u].push_back(e);
            }
            dfs(u);
        }
    }
}

char buffor[10 * MAX_VERT];

string read_string(FILE* fp){
	fscanf(fp, "%s", buffor);
	
	int len = strlen(buffor);
	return string(buffor, buffor+len);
}

int main(int argc, char** argv) {

    if (argc != 6) {
		fail("argc = " + to_string(argc) + " != 6");
	}
	int num_processes = atoi(argv[1]);
	if (num_processes != 2) {
		fail("num_processes = " + to_string(num_processes) + " != 2");
	}
	FILE *in_0 = fdopen(atoi(argv[2]), "r");
	if (!in_0) {
		fail("Failed to open file descriptor " + string(argv[2]));
	}
	FILE *out_0 = fdopen(atoi(argv[3]), "w");
	if (!out_0) {
		fail("Failed to open file descriptor " + string(argv[3]));
	}

	FILE *in_1 = fdopen(atoi(argv[4]), "r");
	if (!in_1) {
		fail("Failed to open file descriptor " + string(argv[4]));
	}
	FILE *out_1 = fdopen(atoi(argv[5]), "w");
	if (!out_1) {
		fail("Failed to open file descriptor " + string(argv[5]));
	}

    int t, n;
    cin >> t >> n ;
    fprintf(out_0, "%d A %d\n", t, n);
	fflush(out_0);
    fprintf(out_1, "%d K %d\n", t, n);
	fflush(out_1);
    

    for (int i = 0; i < n - 1; ++i) {
        int u, v;
        cin >> u >> v;
        assert(u >= 0 && u <= n-1);
        assert(v >= 0 && v <= n-1);
        fprintf(out_0, "%d %d\n", u, v);
        fflush(out_0);
        fprintf(out_1, "%d %d\n", u, v);
        fflush(out_1);
        E[u].push_back({v, i});
        E[v].push_back({u, i});
    }

    dfs(0);

    int Q;
    cin >> Q;

    fprintf(out_0, "%d\n", Q);
    fflush(out_0);
    fprintf(out_1, "%d\n", Q);
    fflush(out_1);



    int m_siz = 0;

    for (int _ = 0; _ < Q; ++_) {
        string s;
        cin >> s;
        int k;
        cin >> k;
        vector<int> V(k);
        for(int & i: V){
            cin >> i;
        }
        assert(size(s));

        fprintf(out_0, "%s\n", s.c_str());
        fflush(out_0);
        

        
        string t = read_string(in_0);

        for(char c : t){
            if(c != '0' && c != '1'){
                fail("WA, zbyt duży rozmiar");
            }
        }

        if(size(t) > 5000){
            fail("WA, zbyt duży rozmiar");
        }

        m_siz = max(m_siz, int(size(t)));
        

        fprintf(out_1, "%d %d\n", size(t), k);
        fflush(out_1);


        for(int v : V){
            fprintf(out_1, "%d\n", v);
            fflush(out_1);
            char c = 0;
            int turns = 0;
            while(c <= 32)fscanf(in_1, "%c", &c);
            while(c == '?'){
                if(++ turns > 20){
                    fail("Za dużo zapytań");
                }
                int b;
                fscanf(in_1, "%d", &b);
                // b--;
                if(b < 0 || b >= size(t)){
                    fail("Indeks spoza zakresu");
                }
                fprintf(out_1, "%c\n", t[b]);
                fflush(out_1);
                
                c = 0;
                while(c <=32)fscanf(in_1, "%c", &c);
            }
            if(c != '!'){
                fail("Oczekiwano ? lub !, otrzymano " + c);
            }
            int ans;

            fscanf(in_1, "%d", &ans);

            auto licz = [&s, &v](){
                int cnt = 0;
                for(int e : to_root[v]){
                    cnt += s[e] - '0';
                }
                return cnt;
            };
            int num = licz();
            if(ans != num){
                fail("Zła odpowiedź");
            }
            

        }
    }
    int Ql = 1000, Qr = 5000;
    if(t == 5){
        Qr = 1010;
        Ql = 670;
    }
    if(m_siz > Qr){
        fail("WA, największa długość " + to_string(m_siz));
    }
    int siz = max(m_siz, Ql);
    int score = (100 * (Qr - siz))/(Qr - Ql);
    success("OK, największa długość " + to_string(m_siz), score);
    return 0;
}
