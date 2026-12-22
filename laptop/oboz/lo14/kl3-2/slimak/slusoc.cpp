#include<bits/stdc++.h>
using namespace std;

void end_prog(string verdict, int score, const std::string& msg) {
	cout << verdict << "\n";
	cout << msg << "\n";
	cout << score << "\n";
	exit(0);
}
void wa(const std::string& msg) {
	end_prog("WRONG", 0, msg);
}

namespace {

const int invalid_v_range = 1;
const int invalid_k_range = 2;
const int query_limit_exceeded = 3;
const int invalid_xy_range = 4;
const int no_edge = 5;
const int answer_twice = 6;
const int invalid_answer_times = 7;

int N, L, ok;
std::vector<int> A, B, answered;
std::vector<std::vector<int>> g, dist, que;
std::vector<std::pair<int, int>> p;

int query_count = 0;
int answer_count = 0;

void dfs(int now, int pre, std::vector<std::vector<int>> &g,
         std::vector<int> &dist) {
  for (int nxt : g[now]) {
    if (nxt == pre) {
      continue;
    }
    dist[nxt] = dist[now] + 1;
    dfs(nxt, now, g, dist);
  }
}

}  // namespace

int query(int v, int k) {
  if (v < 1 || N < v) {
    wa("wierzchołek spoza zakresu");
  }
  if (k < 1 || N - 1 < k) {
    wa("odległość spoza zakresu");
  }

  query_count++;
  if (query_count > L) {
    wa("przekroczono limit zapytań");
  }

  return que[v - 1][k] + 1;
}

void answer(int x, int y) {
  if (x < 1 || N < x || y < 1 || N < y) {
    wa("końce krawędzi spoza zakresu");
  }
  if (x > y) {
    std::swap(x, y);
  }
  ok = -1;
  for (int i = 0; i < N - 1; i++) {
    if (A[i] == x && B[i] == y) {
      if (answered[i] != 0) {
	    wa("Podane krawędzi się powtarzają");
      }
      ok = i;
    }
  }

  if (ok == -1) {
    wa("WA: niepoprawna krawędź");
  }

  answered[ok] = 1;
}

int main(int argc, char *argv[]) {
    assert(argc == 4);
    int num_processes = atoi(argv[1]);
    assert(num_processes == 1);
    FILE *in = fdopen(atoi(argv[2]), "r");
    assert(in);
    FILE *out = fdopen(atoi(argv[3]), "w");


  cin >> N >> L;
	A.resize(N - 1);
	B.resize(N - 1);
	answered.resize(N - 1, 0);
	g.resize(N);
	dist.resize(N, std::vector<int>(N));
	que.resize(N);

	for (int i = 0; i < N - 1; i++) {
		cin >> A[i] >> B[i];
	}
	for (int i = 0; i < N - 1; i++) {
	if (A[i] >= B[i]) {
		std::swap(A[i], B[i]);
	}
	g[A[i] - 1].emplace_back(B[i] - 1);
	g[B[i] - 1].emplace_back(A[i] - 1);
	}

	for (int i = 0; i < N; i++) {
	dist[i][i] = 0;
	dfs(i, -1, g, dist[i]);

	p.clear();
	for (int j = 0; j < N; j++) {
		p.emplace_back(dist[i][j], j);
	}
	std::sort(p.begin(), p.end());

	for (int j = 0; j < N; j++) {
		que[i].emplace_back(p[j].second);
	}
	}

	fprintf(out, "%d %d\n", N, L);
	fflush(out);

    
	char c;
	while(c<=32)fscanf(in, "%c", &c);
    while(true){
        if(c == '!'){
            for(int i = 1; i < N; i ++){
                int u, v;
                fscanf(in, "%d %d", &u, &v);
                answer(u, v);
            }
            end_prog("OK", 100, "OK: " + to_string(query_count));
			break;
        }
        else if(c == '?'){
            int a, b;
            fscanf(in, "%d %d", &a, &b);
            fprintf(out, "%d\n", query(a, b));
			fflush(out);
		}
        else{
        	wa("Oczekiwano ? lub !");
        }
		do
		{
			fscanf(in, "%c", &c);
		} while (c <= 32);
		
    }
    return 0;
}