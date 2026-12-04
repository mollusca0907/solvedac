#include <bits/stdc++.h>
#include <ext/rope>
using namespace std;
using namespace __gnu_cxx;
using ll = long long;

int main(){

	int n;
	cin >> n;

	rope<int> r;


	vector<int>v(n);
	for (int i = 0; i < n; i++){
		cin >> v[i];
	}

	for (int i = n-1; i >= 0; i--){
		r.insert(v[i], i+1);
	}

	for (auto it : r){
		cout << it << "\n";
	}

	

	return 0;
}