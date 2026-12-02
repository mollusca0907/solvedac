#include <bits/stdc++.h>
using namespace std;
using ll = long long;

vector<int>visited(1'000'005, 0);

int main(){

	ll mn, mx;
	cin >> mn >> mx;

	ll cnt = mx-mn+1;

	for (ll i = 2; i * i <= mx; i++){
		ll mul = mn /( i*i);
		if (mul * i * i < mn){
			mul++;
		}
		for (ll j = mul*i*i; j <=mx; j+=i*i){
			if (!visited[j-mn]){
				cnt--;
				visited[j-mn]=1;
			}
		}
	}

	cout << cnt;




	return 0;
}