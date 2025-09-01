#include <bits/stdc++.h>
using namespace std;

// convert string "value" in given base -> decimal int
long long convertToDecimal(const string& val, int base) {
    long long result = 0;
    for (char c : val) {
        int digit;
        if (c >= '0' && c <= '9') digit = c - '0';
        else if (c >= 'a' && c <= 'z') digit = 10 + (c - 'a');
        else if (c >= 'A' && c <= 'Z') digit = 10 + (c - 'A');
        else {
            cerr << "Invalid character in value: " << c << "\n";
            exit(1);
        }
        if (digit >= base) {
            cerr << "Digit " << c << " not valid for base " << base << "\n";
            exit(1);
        }
        result = result * base + digit;
    }
    return result;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    ifstream f("input.json");
    if (!f) {
        cerr << "Could not open input.json\n";
        return 1;
    }

    string line;
    int n = 0, k = 0;
    map<int, pair<int,string>> data;

    while (getline(f, line)) {
        // remove spaces
        line.erase(remove_if(line.begin(), line.end(), ::isspace), line.end());

        // keys
        if (line.find("\"n\":") != string::npos) {
            n = stoi(line.substr(line.find(":")+1));
        }
        if (line.find("\"k\":") != string::npos) {
            k = stoi(line.substr(line.find(":")+1));
        }

        // entries like "1": { "base": "6", "value": "134..." }
        if (line.size() > 0 && line[0] == '\"' && isdigit(line[1])) {
            // extract key
            int quote2 = line.find("\"",1);
            int x = stoi(line.substr(1, quote2-1));

            // read next two lines for base and value
            string baseLine, valueLine;
            getline(f, baseLine);
            getline(f, valueLine);

            baseLine.erase(remove_if(baseLine.begin(), baseLine.end(), ::isspace), baseLine.end());
            valueLine.erase(remove_if(valueLine.begin(), valueLine.end(), ::isspace), valueLine.end());

            int base = stoi(baseLine.substr(baseLine.find(":\"")+2, baseLine.rfind("\"") - (baseLine.find(":\"")+2)));
            string val = valueLine.substr(valueLine.find(":\"")+2, valueLine.rfind("\"") - (valueLine.find(":\"")+2));

            data[x] = {base, val};
        }
    }

    // Collect first k points
    vector<pair<double,double>> points;
    int cnt = 0;
    for (auto &kv : data) {
        if (cnt >= k) break;
        int x = kv.first;
        int base = kv.second.first;
        string val = kv.second.second;
        long long y = convertToDecimal(val, base);
        points.push_back({(double)x,(double)y});
        cnt++;
    }

    // Lagrange interpolation coefficients
    vector<double> coeff(k,0.0);

    for (int i = 0; i < k; i++) {
        vector<double> basis = {1.0};
        double denom = 1.0;
        for (int j = 0; j < k; j++) {
            if (i == j) continue;
            double x_i = points[i].first;
            double x_j = points[j].first;

            vector<double> newBasis(basis.size()+1,0.0);
            for (int d=0; d<(int)basis.size(); d++) {
                newBasis[d] += -x_j * basis[d];
                newBasis[d+1] += basis[d];
            }
            basis = newBasis;
            denom *= (x_i - x_j);
        }
        double scale = points[i].second / denom;
        for (int d=0; d<(int)basis.size(); d++) {
            coeff[d] += basis[d] * scale;
        }
    }

    // Output only constant term
    cout << fixed << setprecision(0);
    cout << coeff[0] << "\n";

    return 0;
}
