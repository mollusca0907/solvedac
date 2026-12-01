#include <bits/stdc++.h>
using namespace std;

struct G{
	int i;
	int t;
	int s;
};

int main(){

	int n;
	cin >> n;

	vector<G> v(n);

	for (int i =0; i < n; i++){
		cin >> v[i].t >> v[i].s;
		v[i].i = i+1;
	}

	sort(v.begin(), v.end(), [](auto a, auto b){
		if (b.t * a.s == a.t*b.s){
			return a.i < b.i;
		}
		return  b.t * a.s > a.t * b.s;
	});

	for (auto it : v){
		cout << it.i << " ";
	}


	return 0;
}