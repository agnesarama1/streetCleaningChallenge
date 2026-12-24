// C++17 deterministic search for the supplied m instance.
// Stage 1: capacity-aware insertion, relocation and exchanges.
// Stage 2: reoptimize traversal directions by dynamic programming.
// Stage 3: load a validated route file and exchange equal-capacity route tails.
// Stage 4: block relocation and direction-aware reversal.
// Positive street indices are 1-based internally. Arc 0 is the depot sentinel.
#ifndef STAGE
#define STAGE 3
#endif
#include <sstream>
#include <algorithm>
#include <cmath>
#include <iostream>
#include <fstream>
#include <vector>
#include <numeric>
#include <string>
using namespace std;
const int N=220,K=16,M=2600;
int D[N][N],nxt[N][N],n,m,T,k,dep,cap[K],u[M],v[M],t[M],req[M],lengths[M],dir[M];
char kind[M];double alpha,gain[K][M],best=-1e50;
using V=vector<int>;
struct State{V r[K];int cost[K]={};bool has[M]={};double val=0;};
int linkcost(int a,int b){return D[v[a]][u[b]];}
int delta(int a,int x,int b){return linkcost(a,x)+t[x]+linkcost(x,b)-linkcost(a,b);}
double pen,weight;
// Stage 5 prices scarce vehicle time differently during the local search.
double loss(int i,int c){return weight*(STAGE!=5?1.0:cap[i]==20?1.7:cap[i]==10?1.07:1.0)*c+pen*max(c-T,0);}
struct Move{int i=0,h=0,x=0,dt=0;double l=1e30;};
Move insert(const State&s,int j){
 Move b;
 for(int i=0;i<k;i++)if(cap[i]>=req[j] && (kind[j]=='M'||gain[i][j]>0)){
 auto &r=s.r[i];int dt=1e9,h=0,x=0;
 for(int a=j*2;a<j*2+dir[j];a++)for(int q=1;q<(int)r.size();q++){
 int d=delta(r[q-1],a,r[q]);if(d<dt)dt=d,h=q,x=a;}
 double l=loss(i,s.cost[i]+dt)-loss(i,s.cost[i])-gain[i][j];
 if(l<b.l)b={i,h,x,dt,l};
 }return b;
}
void add(State&s,Move a){int i=a.i;auto&r=s.r[i];r.insert(r.begin()+a.h,a.x);s.has[a.x/2]=1;s.cost[i]+=a.dt;s.val+=gain[i][a.x/2];}
int drop(State&s,int i,int q){
 auto&r=s.r[i];int j=r[q]/2;s.val-=gain[i][j];s.cost[i]-=delta(r[q-1],r[q],r[q+1]);r.erase(r.begin()+q);s.has[j]=0;return j;
}
double obj(const State&s){double z=-s.val;for(int i=0;i<k;i++)z+=loss(i,s.cost[i]);return z;}
int over(const State&s){int z=0;for(int i=0;i<k;i++)z+=max(0,s.cost[i]-T);return z;}
State elite;
void orient(State &s){
 for(int i=0;i<k;i++){
 auto&r=s.r[i];int parent[M][2],d[2]={0,0};
 for(int q=1;q<r.size();q++){
 int w=r[q]/2,a=r[q-1]/2,nd[2]={100000000,100000000};
 for(int b=0;b<(w?dir[w]:1);b++)for(int h=0;h<(a?dir[a]:1);h++){
 int z=d[h]+linkcost(2*a+h,2*w+b)+t[2*w];
 if(z<nd[b])nd[b]=z,parent[q][b]=h;
 }
 d[0]=nd[0];d[1]=nd[1];
 }
 int b=0;for(int q=(int)r.size()-1;q>0;q--){r[q]=2*(r[q]/2)+b;b=parent[q][b];}
 s.cost[i]=d[0];
 }
}
string path;
void save(const State&s){
 if(over(s)||s.val<=best+1e-6)return;
 elite=s;best=s.val;ofstream f(path+".tmp");f<<k<<"\n";
 for(int i=0;i<k;i++){
 V p={dep},c;
 for(int a:s.r[i]){
 while(p.back()!=u[a])p.push_back(nxt[p.back()][u[a]]);
 if(a)p.push_back(v[a]),c.push_back(a/2-1);
 }
 f<<p.size()-1<<"\n";for(int x:p)f<<x<<" ";f<<"\n";for(int j:c)f<<j<<" ";f<<"\n";
 }f.close();rename((path+".tmp").c_str(),path.c_str());cerr<<"best "<<1-alpha+best/1e6<<"\n";
}
void improve(State&s,int step){
 for(int it=0;it<6;it++){
 bool changed=false;
 for(int z=0;z<k;z++){int i=(step+z)%k;
 for(int q=1;q+1<s.r[i].size();q++){
 double old=obj(s);int x=s.r[i][q],dt=delta(s.r[i][q-1],x,s.r[i][q+1]);int j=drop(s,i,q);
 Move a=insert(s,j);
 if(kind[j]=='O'&&obj(s)<old-1e-6&&a.l>=0){changed=true;q--;continue;}
 if(obj(s)+a.l<old-1e-6){add(s,a);changed=true;if(a.i!=i||a.h>q)q--;}
 else add(s,{i,q,x,dt,0});
 }}
 if(!changed)break;
 }
}
void repair(State s){
 for(int i=0;i<k;i++)while(s.cost[i]>T){
    int qbest=0;double b=1e30;
    auto&r=s.r[i];
    for(int q=1;q+1<r.size();q++)if(kind[r[q]/2]=='O'){
      int d=delta(r[q-1],r[q],r[q+1]);
      if(d>0&&gain[i][r[q]/2]/min(d,s.cost[i]-T)<b)b=gain[i][r[q]/2]/min(d,s.cost[i]-T),qbest=q;
    }
    if(!qbest)return;
    drop(s,i,qbest);
 }
 save(s);
}
void exchange(State &s,int step){
 // Exchange services across two routes, evaluating both orientations.
 for(int i=0;i<k;i++)for(int h=i+1;h<k;h++){
 auto &r=s.r[i],&p=s.r[h];
 for(int a=1;a+1<r.size();a++)for(int b=1;b+1<p.size();b++){
 int x=r[a]/2,y=p[b]/2;if(req[y]>cap[i]||req[x]>cap[h])continue;
 int A=2*y,B=2*x;
 auto da=[&](int w){return delta(r[a-1],w,r[a+1]);};
 auto db=[&](int w){return delta(p[b-1],w,p[b+1]);};
 if(dir[y]==2&&da(A+1)<da(A))A++;
 if(dir[x]==2&&db(B+1)<db(B))B++;
 int c=s.cost[i]+da(A)-da(r[a]),d=s.cost[h]+db(B)-db(p[b]);
 double g=gain[i][y]+gain[h][x]-gain[i][x]-gain[h][y];
 if(loss(i,c)+loss(h,d)-g<loss(i,s.cost[i])+loss(h,s.cost[h])-1e-6){
    r[a]=A;p[b]=B;s.val+=g;s.cost[i]=c;s.cost[h]=d;
 }
 }}
}
// Exchange suffixes only between vehicles of equal capacity.
void tails(State&s){
 for(int i=0;i<k;i++)for(int h=i+1;h<k;h++)if(cap[i]==cap[h]){
 auto&r=s.r[i],&p=s.r[h];double bestDelta=-1e-6;int a0=0,b0=0,C=0,F=0;
 int l=0;
 for(int a=1;a<r.size();a++){
 int z=0;
 for(int b=1;b<p.size();b++){
 int c=l+linkcost(r[a-1],p[b])+s.cost[h]-z-linkcost(p[b-1],p[b]);
 int d=z+linkcost(p[b-1],r[a])+s.cost[i]-l-linkcost(r[a-1],r[a]);
 double diff=loss(i,c)+loss(h,d)-loss(i,s.cost[i])-loss(h,s.cost[h]);
 if(diff<bestDelta)bestDelta=diff,a0=a,b0=b,C=c,F=d;
 z+=linkcost(p[b-1],p[b])+t[p[b]];
 }
 l+=linkcost(r[a-1],r[a])+t[r[a]];
 }
 if(a0){
 V end(r.begin()+a0,r.end());r.resize(a0);r.insert(r.end(),p.begin()+b0,p.end());
 p.resize(b0);p.insert(p.end(),end.begin(),end.end());s.cost[i]=C;s.cost[h]=F;
 }
 }
}
// Move a consecutive block, preserving internal arcs. Evaluate all gaps.
void chain(State&s,int i,int maxLen){
 auto&r=s.r[i];
 double bestDiff=-1e-6;int A=0,B=0,H=0,Q=0,dc=0,dd=0;double dg=0;
 for(int a=1;a+1<r.size();a++){
   int internal=t[r[a]],need=req[r[a]/2];double g[K]={};
   for(int b=a+1;b+1<r.size()&&b<a+maxLen;b++){
     internal+=linkcost(r[b-1],r[b])+t[r[b]]; need=max(need,req[r[b]/2]);
     int removed=internal+linkcost(r[a-1],r[a])+linkcost(r[b],r[b+1])-linkcost(r[a-1],r[b+1]);
     for(int h=0;h<k;h++){
       if(cap[h]<need)continue;
       if(b==a+1)g[h]=gain[h][r[a]/2]-gain[i][r[a]/2];
       g[h]+=gain[h][r[b]/2]-gain[i][r[b]/2];
       auto&p=s.r[h];int d=100000000,q0=0;
       for(int q=1;q<p.size();q++){
          if(i==h&&q>=a&&q<=b+1)continue;
          int z=internal+linkcost(p[q-1],r[a])+linkcost(r[b],p[q])-linkcost(p[q-1],p[q]);
          if(z<d)d=z,q0=q;
       }
       if(!q0)continue;
       double diff=i==h?loss(i,s.cost[i]+d-removed)-loss(i,s.cost[i]):loss(i,s.cost[i]-removed)+loss(h,s.cost[h]+d)-loss(i,s.cost[i])-loss(h,s.cost[h])-g[h];
       if(diff<bestDiff)bestDiff=diff,A=a,B=b,H=h,Q=q0,dc=removed,dd=d,dg=g[h];
     }
   }
 }
 if(A){
   V part(r.begin()+A,r.begin()+B+1);r.erase(r.begin()+A,r.begin()+B+1);
   if(i==H&&Q>B)Q-=part.size();
   s.r[H].insert(s.r[H].begin()+Q,part.begin(),part.end());
   s.cost[i]-=dc;s.cost[H]+=dd;s.val+=dg;
 }
}
// Reverse service order with the cheapest available orientation per arc.
void invert(State&s,int i){
 auto&r=s.r[i];int A=0,B=0,change=0;
 auto rev=[](int a){return dir[a/2]==2?(a^1):a;};
 for(int a=1;a+2<r.size();a++){
   int diff=0;
   for(int b=a+1;b+1<r.size();b++){
     diff+=linkcost(rev(r[b]),rev(r[b-1]))-linkcost(r[b-1],r[b]);
     int d=diff+linkcost(r[a-1],rev(r[b]))+linkcost(rev(r[a]),r[b+1])-linkcost(r[a-1],r[a])-linkcost(r[b],r[b+1]);
     if(d<change)change=d,A=a,B=b;
   }
 }
 if(A){reverse(r.begin()+A,r.begin()+B+1);for(int j=A;j<=B;j++)r[j]=rev(r[j]);s.cost[i]+=change;}
}
// Restricted exchange: replace an optional service by a better one anywhere
// on the same tour. Also allow dropping a service to buy shorter travel.
void replaceOpt(State &s,int i,const V&options,double price){
 auto &r=s.r[i];
 int removed=0;Move bestMove;double bestGain=0;
 for(int b=0;b<=int(options.size());b++){
   int j=b==options.size()?0:options[b];
   if(j&&(s.has[j]||req[j]>cap[i]||gain[i][j]<=0))continue;
   Move pool[3];
   if(j)for(int q=1;q<r.size();q++){
     int x=2*j,d=delta(r[q-1],x,r[q]);
     if(dir[j]==2&&delta(r[q-1],x+1,r[q])<d){x++;d=delta(r[q-1],x,r[q]);}
     Move z{i,q,x,d,double(d)};
     for(auto &p:pool)if(z.l<p.l)swap(z,p);
   }
   for(int a=0;a+1<r.size();a++){
     int y=r[a]/2;
     if(a&&kind[y]!='O')continue;
     int saved=a?delta(r[a-1],r[a],r[a+1]):0;
     Move z{i,0,0,0,0};
     if(j){
       z.dt=100000000;
       for(auto p:pool)if(p.x&&(!a||(p.h!=a&&p.h!=a+1))){
         z=p;if(a&&z.h>a)z.h--;break;
       }
       if(a)for(int x=2*j;x<2*j+dir[j];x++){
         int d=delta(r[a-1],x,r[a+1]);
         if(d<z.dt)z={i,a,x,d,0};
       }
     }
     int dt=z.dt-saved;
     double g=gain[i][j]-gain[i][y]-price*dt;
     if(g>bestGain+1e-6 && s.cost[i]+dt<=T)removed=a,bestMove=z,bestGain=g;
   }
 }
 if(bestGain>0){
    if(removed)drop(s,i,removed);
    if(bestMove.x)add(s,bestMove);
 }
}
// For each pair of vehicles, allow exchanges with unrestricted reinsertion.
// At most two of the three cheapest original gaps are lost on removal.
struct Gap { int dt=100000000, at=0, arc=0; };
struct Choices {
    Gap pool[3];
    void prepare(const V&r,int j){
        for(int q=1;q<r.size();++q){
            int a=2*j,d=delta(r[q-1],a,r[q]);
            if(dir[j]==2){
                int other=delta(r[q-1],a+1,r[q]);
                if(other<d) d=other,++a;
            }
            Gap g{d,q,a};
            for(auto &p:pool)if(g.dt<p.dt)swap(g,p);
        }
    }
    Gap after(const V&r,int q,int j)const{
        Gap g;
        for(int a=2*j;a<2*j+dir[j];a++){
            int d=delta(r[q-1],a,r[q+1]);
            if(d<g.dt)g={d,q,a};
        }
        for(auto &p:pool)if(p.at!=q&&p.at!=q+1&&p.dt<g.dt){
            g=p;if(g.at>q)g.at--;break;
        }
        return g;
    }
};
void swapBest(State&s,int i,int h){
 auto&r=s.r[i],&p=s.r[h];
 vector<Choices> rp(r.size()),pr(p.size());
 for(int a=1;a+1<r.size();a++)if(req[r[a]/2]<=cap[h])rp[a].prepare(p,r[a]/2);
 for(int b=1;b+1<p.size();b++)if(req[p[b]/2]<=cap[i])pr[b].prepare(r,p[b]/2);
 double bestChange=-1e-6;int A=0,B=0;Gap R,P;
 for(int a=1;a+1<r.size();a++){
  int x=r[a]/2;
  if(req[x]>cap[h])continue;
  int ca=s.cost[i]-delta(r[a-1],r[a],r[a+1]);
  for(int b=1;b+1<p.size();b++){
   int y=p[b]/2;if(req[y]>cap[i])continue;
   int cb=s.cost[h]-delta(p[b-1],p[b],p[b+1]);
   Gap g=pr[b].after(r,a,y),z=rp[a].after(p,b,x);
   double diff=loss(i,ca+g.dt)+loss(h,cb+z.dt)-loss(i,s.cost[i])-loss(h,s.cost[h])
     +gain[i][x]+gain[h][y]-gain[i][y]-gain[h][x];
   if(diff<bestChange)bestChange=diff,A=a,B=b,R=g,P=z;
  }
 }
 if(A){drop(s,i,A);drop(s,h,B);add(s,{i,R.at,R.arc,R.dt,0});add(s,{h,P.at,P.arc,P.dt,0});}
}
int main(int argc,char**argv){
 if(argc<4 || argc>5) return 2;
 path=argv[1];int mode=atoi(argv[2]),rounds=atoi(argv[3]);
 if(!(cin>>n>>m>>T>>k>>dep>>alpha)||n>N||2*m+2>M||k>K||mode<0||mode>100||rounds<0) return 1;
 u[0]=v[0]=dep;
 for(int i=0;i<n;i++)for(int j=0;j<n;j++)D[i][j]=i==j?0:100000000;
 double L=0,W=0;V jobs,opts;
 for(int j=1;j<=m;j++){
 int x=2*j;cin>>u[x]>>v[x]>>dir[j]>>t[x]>>lengths[j]>>kind[j]>>req[j];
 u[x+1]=v[x];v[x+1]=u[x];t[x+1]=t[x];
 for(int a=x;a<x+dir[j];a++)D[u[a]][v[a]]=t[x],nxt[u[a]][v[a]]=v[a];
 if(kind[j]!='C'){L+=lengths[j];W+=(30-req[j])*lengths[j];(kind[j]=='M'?jobs:opts).push_back(j);}
 }
 for(int h=0;h<n;h++)for(int a=0;a<n;a++)for(int b=0;b<n;b++)if(D[a][h]+D[h][b]<D[a][b])D[a][b]=D[a][h]+D[h][b],nxt[a][b]=nxt[a][h];
 State s;
 for(int i=0;i<k;i++){char c;cin>>c;cap[i]=c=='S'?10:c=='M'?20:30;s.r[i]={0,0};
 for(int j=1;j<=m;j++)gain[i][j]=1e6*lengths[j]*(alpha/L-(1-alpha)*(cap[i]-req[j])/W);}
 pen=10;weight=1;
 stable_sort(jobs.begin(),jobs.end(),[&](int a,int b){
 if(req[a]!=req[b])return req[a]>req[b];
 if(mode%3==1)return t[2*a]>t[2*b];
 if(mode%3==2)return lengths[a]>lengths[b];return dir[a]<dir[b];});
 if(argc>4){
    ifstream seed(argv[4]);int num;
    if(!(seed>>num)||num!=k)return 2;
    for(int i=0;i<k;i++){
      int count;if(!(seed>>count)||count<0)return 2;
      V nodes(count+1);for(int &x:nodes)seed>>x;
      string line;getline(seed,line);getline(seed,line);istringstream ids(line);
      int id;vector<bool> take(m+1);
      while(ids>>id){if(id<0||id>=m)return 2;take[id+1]=true;}
      for(int q=0;q<count;q++)for(int j=1;j<=m;j++)if(take[j]){
        for(int a=2*j;a<2*j+dir[j];a++)if(u[a]==nodes[q]&&v[a]==nodes[q+1]){
          if(s.has[j]||kind[j]=='C'||req[j]>cap[i])return 2;
          int h=s.r[i].size()-1;
          add(s,{i,h,a,delta(s.r[i][h-1],a,0),0});take[j]=false;break;
        }
      }
    }
    for(int j:jobs)if(!s.has[j])return 2;
    if(over(s))return 2;
    save(s);
 } else
 for(int j:jobs){Move a=insert(s,j);if(!a.x)return 1;add(s,a);}
 improve(s,0);save(s);State champion=s;int low=over(s);
 for(int step=1;step<=rounds;step++){
 bool feasible=low==0;
 pen=feasible?0.2+0.14*((step/17+mode)%13):1.5+(step%9)*.85;
 if(step%35>=29)pen=10;
#if STAGE == 1
 weight=feasible?.018+.012*((step/60+mode)%10):.32+.1*((step/40+mode)%8);
 if(step%501==0)s=champion;
 State z=s;V removed;
 int count=2+step%(6+mode%17);int start=(step*7+step/11+mode)%k;
#elif STAGE == 2
 weight=feasible?.018+.012*((step/60+mode)%10):.32+.1*((step/40+mode)%8);
 if(step%147==0)s=best>-1e49?elite:champion;
 if(feasible && step%35==34)weight=.003;
 State z=s;V removed;
 int count=2+step%(6+mode%17);int start=(step*7+step/11+mode)%k;
#else
 weight=feasible?.018+.012*((step/60+mode)%10):.32+.1*((step/40+mode)%8);
 if(step%(STAGE==4?90+mode*8:70+mode*9)==0)s=best>-1e49?elite:champion;
 if(feasible){
 weight*=0.5+(mode%5)*.32;
 if(step%35==34)weight=.003;
 if(mode%2)pen*=.6;
 if(STAGE==7){
    // Periodically release slack in congested routes, then restore feasibility.
    weight=.09+.01*((mode+step/15)%8);
    pen=(step%21<17)?.16+.04*(step%8):9;
    if(mode%3==0 && step%7==0)weight=.035;
 }
 if(STAGE==6){weight=.072+.008*((step/7+mode)%12);pen=step%20<15?.23+.17*((step/13)%6):12;}
 if(STAGE==4 && step%70>55)pen=8;
 if(STAGE==5){
    weight=.058+.008*((step/27+mode)%13);
    pen=.25+.1*((step/5+mode)%13);
    if(step%31>25){pen=8;weight=.017;}
    if(step%7==0)weight=.15;
 }

 }
 State z=s;V removed;
 int count=1+step%(5+mode%17);int start=(step*7+step/11+mode)%k;
#endif
 if(STAGE==7)count=2+step%(4+mode%7);
 for(int p=0;p<count && p<jobs.size();p++){
 int i=(start+p/(1+step%6))%k;
 for(int a=0;a<k&&z.r[i].size()==2;a++)i=(i+1)%k;
 int q=1+((step*13+step/3+mode*7+p*(step%3))%(z.r[i].size()-2));
 if(STAGE==7 && (step+p)%3==0){
    int top=-100000000;auto&r=z.r[i];
    for(int at=1;at+1<r.size();at++){
      int a=r[at];
      int d=delta(r[at-1],a,r[at+1])-t[a];
      if(kind[a/2]=='O')d+=t[a]-int(gain[i][a/2]/weight);
      if(d>top)top=d,q=at;
    }
 }
 int j=drop(z,i,q);if(kind[j]=='M')removed.push_back(j);
 }
 if(step%2)reverse(removed.begin(),removed.end());
#if STAGE == 1
 for(int j:removed)add(z,insert(z,j));
 if(feasible && step%35<29){
 for(int b=0;b<opts.size();b++){int j=opts[(step*11+b)%opts.size()];if(z.has[j])continue;
 Move a=insert(z,j);if(a.l<0)add(z,a);}
 }
 if(step%3==0)exchange(z,step);
 improve(z,step);if(feasible)repair(z);int e=over(z);
 if(e==0)save(z);if(e<low||(e==0&&z.val>champion.val+1e-6)){low=e;champion=z;save(z);}
 double tol=(feasible?3400:5200)*(1-(step%70)/70.);
#elif STAGE == 2
 for(int j:removed)add(z,insert(z,j));
 if(feasible && (step%35<29||step%35==34)){
 for(int b=0;b<opts.size();b++){int j=opts[(step*11+b)%opts.size()];if(z.has[j])continue;
 Move a=insert(z,j);if(a.l<0)add(z,a);}
 }
 if(step%2==0)exchange(z,step);
 orient(z);improve(z,step);orient(z);if(feasible)repair(z);int e=over(z);
 if(e==0)save(z);if(e<low||(e==0&&z.val>champion.val+1e-6)){low=e;champion=z;save(z);}
 double tol=(feasible?(1500+500*(mode%7)):5200)*(1-(step%70)/70.);
#else
 for(int j:removed)add(z,insert(z,j));
 if(feasible && (step%35<29||step%35==34)){
 for(int b=0;b<opts.size();b++){int j=opts[(step*11+b)%opts.size()];if(z.has[j])continue;
 Move a=insert(z,j);if(a.l<0)add(z,a);}
 }
 if(step%2==0)exchange(z,step);
 if(step%3==0)tails(z);
 if(STAGE>=4){
 for(int h=0;h<k;h++)invert(z,h);
 chain(z,(step+step/7)%k,6);
 if(step%(STAGE==5?13:5)==0)for(int h=0;h<k;h++)chain(z,h,4);
 }

 orient(z);improve(z,step);orient(z);if(feasible)repair(z);int e=over(z);
 if(e==0)save(z);if(e<low||(e==0&&z.val>champion.val+1e-6)){low=e;champion=z;save(z);}
 double tol=(feasible?(1500+500*(mode%7)):5200)*(1-(step%70)/70.);
#endif
 if(STAGE==5 && step%4==0 && !over(z)){
    double w=weight,p=pen;weight=.001;pen=1e6;
    for(int b=0;b<opts.size();b++){
      int j=opts[(step*5+b)%opts.size()];if(z.has[j])continue;
      Move a=insert(z,j);if(a.l<0 && z.cost[a.i]+a.dt<=T)add(z,a);
    }
    save(z);weight=w;pen=p;
 }
 if(STAGE==7){
    int i=(step+step/13)%k;
    for(int a=1;a<k;a+=3)swapBest(z,i,(i+a+step%3)%k==i?(i+1)%k:(i+a+step%3)%k);
    int h=(i+3)%k;
    replaceOpt(z,h,opts,(step%3)*.055);
    if(step%4==0)orient(z);
    if(!over(z))save(z);
    if(step%11==0){
       State q=elite;
       for(int idx=0;idx<k;idx++){
         int c=(idx+i)%k;
         replaceOpt(q,c,opts,step%2?.14:.08);
         replaceOpt(q,c,opts,0);
       }
       save(q);
    }
    tol=350+(mode%5)*250;
 }
 if(STAGE==6){
    int h=(step+step/11)%k;
    replaceOpt(z,h,opts,step%2?.1:.0);
    if(step%13==0){
      State q=elite;
      for(int i=0;i<k;i++)replaceOpt(q,(h+i)%k,opts,0);
      save(q);
    }
    if(!over(z))save(z);
 }
 if(obj(z)<obj(s)+tol)s=z;
 if(step%500==0)cerr<<step<<" excess "<<low<<" obj "<<obj(champion)<<"\n";
 }
 return best < -1e49 ? 1 : 0;
}
