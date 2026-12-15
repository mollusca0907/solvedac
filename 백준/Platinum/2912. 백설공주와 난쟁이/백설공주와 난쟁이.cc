#include <bits/stdc++.h>
#include <ext/rope>
using namespace std;
using namespace __gnu_cxx;
using ll = long long;

struct Query {
	int l, r, res;
	int idx;
};

int mxcnt = 0;
int numcnt[10'005]; //[x] == 구간 내 x 개수

int bucket[105];

void add(int x){
	numcnt[x]++;
	bucket[x/100]++;
}

void dim(int x){
	numcnt[x]--;
	bucket[x/100]--;
}

int fnd(int len){
	int b = -1;
	for (int i = 0; i <= 100; i++){
		if (bucket[i] > len/2){
			b = i;
			break;
		}
	}
	if(b==-1){
		return-1;
	}
	int s = b*100;
	int e = min(s+99, 10'000);

	for (int i = s; i <= e; i++){
		if (numcnt[i] > len/2){
			return i;
		}
	}
	return -1;
}

int main(){


	int n, m, c;
	cin >> n >> c;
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
	for (int i = l; i <= r; i++){
		add(v[i]);
	}

	for (int i = 0; i < m; i++){
		while(l < q[i].l) dim(v[l++]);
		while(q[i].r < r) dim(v[r--]);

		while(q[i].l < l) add(v[--l]);
		while(r < q[i].r) add(v[++r]);

		q[i].res = fnd(r-l+1);
	}

	sort(q.begin(), q.end(), [](auto a ,auto b){
		return a.idx < b.idx;
	});

	for (auto it : q){
		if (it.res == -1){
			cout << "no\n";
		} else {
			cout << "yes " << it.res << "\n";
		}
	}
	







	return 0;
}