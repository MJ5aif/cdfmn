using T = __int128; 
T extended_euclid(T a, T b, T &x, T &y) {
   T xx = y = 0;
   T yy = x = 1;
   while (b) {
      T q = a / b;
      T t = b; b = a % b; a = t;
      t = xx; xx = x - q * xx; x = t;
      t = yy; yy = y - q * yy; y = t;
   }
   return a;
}
