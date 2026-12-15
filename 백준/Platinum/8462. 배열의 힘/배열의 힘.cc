#include <bits/stdc++.h>
#include <ext/rope>
using namespace std;
using namespace __gnu_cxx;
using ll = long long;

struct Query {
	ll l, r, res;
	ll idx;
};

ll numcnt[1'000'005]; //[x] == 구간 내 x 개수
ll sum = 0;

void add(ll x){
	sum += x * (2LL * numcnt[x]++ + 1);
}

void dim(ll x){
	sum-= x * (2LL * --numcnt[x] + 1); 
}

int main(){


	int n, m;
	cin >> n >> m;
	vector<int>v(n+1);
	for (int i = 1; i <= n; i++){
		cin >> v[i];
	}
	vector<Query>q(m);
	for (int i = 0; i < m; i++){
		cin >> q[i].l >> q[i].r;
		q[i].idx = i;
	}

	int s = sqrt(n);

	sort(q.begin(), q.end(), [s](auto a, auto b){
		if (a.l / s != b.l / s){
			return a.l / s < b.l / s;
		}
		return a.r < b.r;
	});

	int l = q[0].l;
	int r = q[0].r;
	for (int i = l; i <= r; i++){
		add(v[i]);
	}

	for (int i = 0; i < m; i++){
		while(l < q[i].l) dim(v[l++]);
		while(q[i].r < r) dim(v[r--]);

		while(q[i].l < l) add(v[--l]);
		while(r < q[i].r) add(v[++r]);

		q[i].res = sum;
	}

	sort(q.begin(), q.end(), [](auto a ,auto b){
		return a.idx < b.idx;
	});

	for (auto it : q){
		cout << it.res << "\n";
	}
	







	return 0;
}