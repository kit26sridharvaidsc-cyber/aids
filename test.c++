
#include <iostream>
#include <string>
#include <cctype>
#include <algorithm>
using namespace std;

int main() {
    int min_words, base_charge, extra_rate;
    cin >> min_words >> base_charge >> extra_rate;

    int n;
    cin >> n;

    int chargeable_words = 0;
    int free_stops = 0;

    bool urgent = false;

    for (int i = 0; i < n; i++) {
        string word;
        cin >> word;

        if (i == 0 && word == "URGENT") {
            urgent = true;
        }

        if (word == "STOP" && free_stops < 3) {
            free_stops++;
        }
        else {
            bool digits_only = true;

            for (char c : word) {
                if (!isdigit(c)) {
                    digits_only = false;
                    break;
                }
            }

            if (digits_only) {
                chargeable_words += (word.length() + 4) / 5;
            }
            else {
                chargeable_words += (word.length() + 9) / 10;
            }
        }
    }

    long long total_cost = base_charge;

    if (chargeable_words > min_words) {
        total_cost += (long long)(chargeable_words - min_words) * extra_rate;
    }

    if (urgent) {
        total_cost *= 2;
    }

    cout << "[" << chargeable_words << ", "
         << free_stops << ", "
         << total_cost << "]";

    return 0;
}
