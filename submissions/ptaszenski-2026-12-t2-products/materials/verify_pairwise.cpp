// Independent exhaustive verifier: for every pair of columns, all v^2
// ordered symbol pairs must occur. Exact integer bit masks; no sampling.
#include <cstdint>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>
#include <iostream>
#include <stdexcept>
using namespace std;
int main(int argc,char**argv){
 if(argc!=5)return 2;int n=stoi(argv[2]),k=stoi(argv[3]),v=stoi(argv[4]);
 if(n<1||k<2||v<2||v>32)return 2;
 ifstream f(argv[1]);if(!f)return 2;
 int w=(n+63)/64;vector<uint64_t> bits(size_t(k)*v*w,0);
 string line;int row=0;while(getline(f,line)){istringstream s(line);if(row>=n)return 2;
  for(int c=0;c<k;c++){int a;if(!(s>>a)||a<0||a>=v)return 2;bits[(size_t(c)*v+a)*w+row/64]|=uint64_t(1)<<(row%64);}
  string rest;if(s>>rest)return 2;row++;
 }
 if(row!=n)return 2;
 uint64_t pairs=0,tuples=0;
 for(int c=0;c<k;c++)for(int d=c+1;d<k;d++){
  pairs++;
  for(int a=0;a<v;a++)for(int b=0;b<v;b++){
   bool yes=false;
   auto p=&bits[(size_t(c)*v+a)*w],q=&bits[(size_t(d)*v+b)*w];
   for(int j=0;j<w;j++)if(p[j]&q[j]){yes=true;break;}
   if(!yes){cerr<<"MISSING "<<c<<" "<<d<<" "<<a<<" "<<b<<"\n";return 1;}
   tuples++;
  }
 }
 cout<<"VERIFIED "<<n<<" "<<k<<" "<<v<<" pairs "<<pairs<<" interactions "<<tuples<<"\n";
}
