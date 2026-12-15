#include <bits/stdc++.h>
#include <ext/rope>
using namespace std;
using namespace __gnu_cxx;
using ll = long long;

struct Query {
	int l, r, res;
	int idx;
};

int cnt = 0;
int numcnt[1'000'005];

void add(int x){
	if (numcnt[x] == 0){
		cnt++;
	}
	numcnt[x]++;
}

void dim(int x){
	numcnt[x]--;
	if (numcnt[x] == 0){
		cnt--;
	}
}

int main(){

	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
 
	int n, m;
	cin >> n;
	vector<int>v(n+1);
	for (int i = 1; i <= n; i++){
		cin >> v[i];
	}
	cin >> m;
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

	vector<int>v1(v.begin()+1, v.end());

	sort(v1.begin(), v1.end());

	v1.erase(unique(v1.begin(), v1.end()), v1.end());

	for (int i = 1; i <= n; i++){
		v[i] = lower_bound(v1.begin(), v1.end(), v[i]) - v1.begin();
	}


	for (int i = l; i <= r; i++){
		add(v[i]);
	}

	for (int i = 0; i < m; i++){
		while(q[i].l < l) add(v[--l]);
		while(r < q[i].r) add(v[++r]);
		
		while(l < q[i].l) dim(v[l++]);
		while(q[i].r < r) dim(v[r--]);

		q[i].res = cnt;
	}

	sort(q.begin(), q.end(), [](auto a ,auto b){
		return a.idx < b.idx;
	});

	for (auto it : q){
		cout << it.res << "\n";
	}
	







	return 0;
}