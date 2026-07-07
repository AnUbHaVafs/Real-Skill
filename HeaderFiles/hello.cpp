int n = nums.size();
for(int i=0;i<n;i++){
    nums[i]%=k;
}
int ans = INF;
for(int x=0;x<k;x++){
    for(int y=0;y<k;y++){
        if(x==y)continue;
        int c1=0,c2=0;
        for(int i=0;i<n;i++){
            if(i&1){
                int d=abs(y-nums[i]);
                c2+=min(d,k-d);
            }
            else{
                int d=abs(x-nums[i]);
                c1+=min(d,k-d);
            }
        }
        ans=min(ans,c1+c2);
        c1=0,c2=0;
        for(int i=0;i<n;i++){
            if(i&1){
                int d=abs(x-nums[i]);
                c1+=min(d,k-d);
            }
            else{
                int d=abs(y-nums[i]);
                c2+=min(d,k-d);
            }
        }
        ans=min(ans,c1+c2);
    }
}
return ans;