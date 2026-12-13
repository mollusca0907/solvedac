#include <bits/stdc++.h>
#include <ext/rope>
using namespace std;
using namespace __gnu_cxx;
using ll = long long;
using ld = long double;

struct Point {
	ld x;
	ld y;
	bool operator<(const Point& o) const {
		if (x == o.x){
			return y < o.y;
		}
		return x < o.x;
	}
};

int ccw(Point a, Point b, Point c){
	ld res = (a.x*b.y + b.x*c.y + c.x*a.y) - (b.x*a.y + c.x*b.y + a.x*c.y);
	if (res > 0) return 1; //ccw
	if (res < 0) return -1; //cw
	return 0; //line
}

ld dist(Point a, Point b){
	return (a.x-b.x)*(a.x-b.x) + (a.y-b.y)*(a.y-b.y);
}

int main(){

	vector<Point>p(4);
	for(auto &pt : p) cin >> pt.x >> pt.y;
	
	Point q;

	sort(p.begin(),p.end());

	while(ccw(p[1],p[2],p[3]) == 0){
		next_permutation(p.begin(), p.end());
	}

	ld t = 2 * (p[1].x*(p[2].y-p[3].y) + p[2].x*(p[3].y-p[1].y) + p[3].x*(p[1].y-p[2].y));
	q.x = ((p[1].x*p[1].x + p[1].y*p[1].y)*(p[2].y-p[3].y) + (p[2].x*p[2].x + p[2].y*p[2].y)*(p[3].y-p[1].y) + (p[3].x*p[3].x + p[3].y*p[3].y)*(p[1].y-p[2].y)) / t;
	q.y = ((p[1].x*p[1].x + p[1].y*p[1].y)*(p[3].x-p[2].x) + (p[2].x*p[2].x + p[2].y*p[2].y)*(p[1].x-p[3].x) + (p[3].x*p[3].x + p[3].y*p[3].y)*(p[2].x-p[1].x)) / t;

	ld r = (sqrt(dist(q, p[1])) + sqrt(dist(q, p[0]))) / 2.0;

	cout << fixed << setprecision(6);
	cout << q.x << " " << q.y << " " << r;

	return 0;
}