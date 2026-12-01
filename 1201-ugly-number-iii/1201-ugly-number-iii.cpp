class Solution {
public:
    using ll=long long;
    ll lcm(ll a, ll b) {
        return (a/gcd(a,b))*b;
    }

    ll gcd(ll a,ll b){
        if(b==0) return a;
        return gcd(b,a%b);
    }

    int nthUglyNumber(int n,int a,int b,int c){

        ll ab=lcm(a,b);
        ll bc=lcm(b,c);
        ll ac=lcm(a,c);

        ll abc=lcm(ab,c);

        ll low=1;
        ll high=2000000000;

        while(low<high){
            ll mid=low+(high-low)/2;
            ll cnt=(mid/a)+(mid/b)+(mid/c)-(mid/ab)-(mid/bc)-(mid/ac)+(mid/abc);
            if(cnt>=n) high=mid;
            else low=mid+1;
        }
        return low;
    }
};