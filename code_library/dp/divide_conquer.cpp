int L, R, res;
auto f = [&](int l, int r){
   auto add = [&](int x){ };
   auto rem = [&](int x){ };
   while(L>l) add(--L);
   while(R<r) add(++R);  
   while(L<l) rem(L++); 
   while(R>r) rem(R--);  
};

vector<int> dp(n + 1, inf), ndp(n + 1);
dp[0] = 0;

function<void(int, int, int, int)> dnc = [&](int l, int r, int tl, int tr){
   if(r < l)      return;

   int mid = (l + r)/2, tt;

   ndp[mid] = inf;
   for(int i = tl; i <= min(mid, tr); i++){
      f(i, mid);

      int tmp = dp[i - 1] + res;

      if(tmp < ndp[mid]){
         ndp[mid] = tmp;
         tt = i;
      }
   }  

   dnc(l, mid - 1, tl, tt);
   dnc(mid + 1, r, tt, tr);
};
