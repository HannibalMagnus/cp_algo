#include <cassert>
#include <fstream>
#include <iostream>
#include <vector>
using namespace std;

int main(int argc, char** argv) {
  assert(argc == 4);
  int num_processes = atoi(argv[1]);
  assert(num_processes == 1);

  int in_fd = atoi(argv[2]);
  int out_fd = atoi(argv[3]);

  ifstream in;
  ofstream out;

  in.open("/dev/fd/" + to_string(in_fd));
  out.open("/dev/fd/" + to_string(out_fd));

  assert(in.is_open());
  assert(out.is_open());

  int n, q;
  cin >> n >> q;

  vector<int> V(n);
  for (int i = 0; i < n; i++) {
    cin >> V[i];
  }

  out << n << endl;

  char c;
  int i = 0;

  for (; i <= q; i++) {
    in >> c;
    if (c == '?') {
      int l, r, x;
      in >> l >> r >> x;
      bool found = false;

      for (int j = l - 1; j <= r - 1; j++) {
        if (V[j] % x == 0) {
          found = true;
          break;
        }
      }

      out << static_cast<int>(found) << endl;

    } else if (c == '!') {
      vector<int> ans(n);

      for (int j = 0; j < n; j++) {
        in >> ans[j];
      }

      if (ans == V) {
        cout << "OK" << endl;
        cout << "Wykonano " << i << " zapytan." << endl;
        cout << 100 << endl;
      } else {
        cout << "Niepoprawna odpowiedz" << endl;
      }
    }
  }

  in.close();
  out.close();

  return 0;
}
