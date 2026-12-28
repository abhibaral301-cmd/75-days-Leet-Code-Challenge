class Solution {
public:
    int minLights(vector<int>& lights){
        int n=lights.size();
        vector<pair<int,int>>temp;
        for(int i=0;i<n;i++){
            if(lights[i]==0) continue;
            int l2=max(0,i-lights[i]);
            int r2=min(n-1,i+lights[i]);
            if(temp.empty()) temp.push_back({l2,r2});
            else{
                int l1=temp.back().first;
                int r1=temp.back().second;
                if(l2<=r1){
                   temp.back().first=min(l1,l2);
                   temp.back().second=max(r1,r2);
                }
                else temp.push_back({l2,r2});
            } 
        }
        for(auto it:temp){
            for(int i=it.first;i<=it.second;i++) lights[i]=1;
        }
        int ans=0;
        for(int i=0;i<n;i++){
            if(lights[i]==0){
                if(i+1<n && lights[i+1]==0) i+=2;
                else i++;
                ans++;
            }
        }
        return  ans;
    }
};