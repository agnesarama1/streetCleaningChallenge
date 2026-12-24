// Mixed fleets. Derived from the local clipp/optimizer.cpp search kernel.
#include <chrono>
#include <tuple>
#include <fstream> // Arcs 2*j and 2*j+1 share street j.
#include <algorithm>
#include <cstdio>
#include <charconv>
#include <array>
#include <cmath>
#include <functional>
#include <iostream>
#include <string>
#include <utility>
#include <queue>
#include <stdexcept>
#include <vector>
using namespace std;
using Cost = long long;
constexpr Cost INF = 1LL << 58;
using Tour = vector<int>;
struct Arc { int u, v, time; };
struct Street { char kind; int length, requirement; bool two; double gain; };

struct Network {
    vector<int> caps;
    int n, m, vehicles, depot;
    Cost limit;
    double alpha;
    vector<Street> streets;
    vector<Arc> arc;
    vector<Tour> out, in;
    vector<Cost> home, dist;
    Tour back, pred, touched;


    Network() {
        // Integer street records dominate input size. Tokenize them in
        // chunks with from_chars, avoiding locale-aware stream extraction.
        array<char,65536> buffer;
        char *cursor=buffer.data(), *end=cursor;
        auto token=[&](auto &value) {
            while (true) {
                while (cursor<end && *cursor<=' ') ++cursor;
                if (end-cursor>=32 || feof(stdin)) break;
                auto left=end-cursor;
                if (left) std::move(cursor,end,buffer.begin());
                cursor=buffer.data();
                end=cursor+left;
                end+=fread(end,1,buffer.size()-left,stdin);
                if (ferror(stdin)) return false;
            }
            if (cursor==end) return false;
            if constexpr (is_same_v<decay_t<decltype(value)>,char>) {
                value=*cursor++;
            } else {
                auto parsed=from_chars(cursor,end,value);
                if (parsed.ec!=errc()) return false;
                cursor+=parsed.ptr-cursor;
            }
            return cursor==end || *cursor<=' ';
        };
        if (scanf("%d%d%lld%d%d%lf",&n,&m,&limit,&vehicles,&depot,&alpha)!=6 || !isfinite(alpha) ||
            n<=0 || m<0 || vehicles<=0 || depot<0 || depot>=n ||
            limit<0 || alpha<0 || alpha>1)
            throw runtime_error("Bad header");
        arc.reserve(2LL*m);
        streets.reserve(m);

        out.resize(n);
        in.resize(n);
        double length = 0, waste = 0;
        for (int j = 0; j < m; ++j) {
            int u,v,d,t,l,r;
            char k;
            if (!(token(u) && token(v) && token(d) && token(t) && token(l) && token(k) && token(r)) || u<0 || v<0 ||
                u>=n || v>=n || t<0 || l<0 || r<0 || r>30 || (k!='M' && k!='C' && k!='O') || (d!=1 && d!=2))
                throw runtime_error("Bad street record");
            streets.push_back({k,l,r,d==2,0});
            if (k!='C') { length += l; waste += double(l)*(30-r); }
            arc.push_back({u,v,t});
            arc.push_back({v,u,t});
            for (int a=2*j; a<2*j+d; ++a) {
                out[arc[a].u].push_back(a);
                in[arc[a].v].push_back(a);
            }
        }
        for (int i=0; i<vehicles; ++i) {
            char type;
            if ( !token(type) || (type!='L' && type!='S' && type!='M')) throw runtime_error("Bad fleet");
            caps.push_back(type=='S'?10:type=='M'?20:30);
        }
        if(all_of(caps.begin(),caps.end(),[](int c){return c==30;})){
            for(auto &s:streets){
                s.gain=alpha*s.length/length-(waste?(1-alpha)*s.length*(30-s.requirement)/waste:0);
                s.requirement=(s.kind=='M' || s.gain>0)?30:0;
            }
        }
        home.assign(n,INF);
        back.resize(n);
        dist.assign(n,INF);
        pred.resize(n);
        using Item = pair<Cost,int>;
        priority_queue<Item,vector<Item>,greater<Item>> q;
        home[depot]=0;
        q.emplace(0,depot);
        while (!q.empty()) {
            auto [d,v]=q.top(); q.pop();
            if (home[v]!=d) continue;
            for (int a:in[v]) {
                auto [u,_,t]=arc[a];
                if (d+t<home[u]) {
                    home[u]=d+t;
                    back[u]=a;
                    q.emplace(d+t,u);
                }
            }
        }
    }

    // Stop as soon as the closest feasible service start is settled.
    // With pending == nullptr, build a complete shortest path tree.
    int policy=0;
    int bias=0;
    bool prefer(int a,int b) const {
        if (policy==1) return home[arc[a].v]<home[arc[b].v];
        if (policy==2) return arc[a].time<arc[b].time;
        if (policy==3) return arc[a].time>arc[b].time;
        return home[arc[a].v]>home[arc[b].v];
    }

    int search(int src, const vector<bool>* pending=nullptr, Cost budget=0, int stop=-1) {
        if (pending && home[src]<=budget) {
            int direct=-1;
            for (int a:out[src]) if ((*pending)[a/2] &&
                arc[a].time+home[arc[a].v]<=budget && (direct<0 || prefer(a,direct))) direct=a;
            if (direct>=0) {
                if (dist[src]==INF) touched.push_back(src);
                dist[src]=0;
                return direct;
            }
        }
        for (int u:touched) dist[u]=INF;
        touched.clear();
        dist[src]=0;
        touched.push_back(src);
        using Item=pair<Cost,int>;
        priority_queue<Item,vector<Item>,greater<Item>> q;
        auto key=[&](Cost t,int v) {
            if (!pending || !bias || home[v]==INF || home[src]==INF) return t;
            return t*10+bias*(home[v]-home[src]);
        };
        q.emplace(0,src);
        while (!q.empty()) {
            auto [score,u]=q.top(); q.pop();
            Cost d=dist[u];
            if (key(d,u)!=score || (pending && d+home[u]>budget)) continue;
            if (u==stop) break;
            int best=-1;
            for (int a:out[u]) {
                auto [_,v,t]=arc[a];
                if (pending && (*pending)[a/2] && d+t+home[v]<=budget &&
                    (best<0 || prefer(a,best))) best=a;
                if (d+t<dist[v]) {
                    if (dist[v]==INF) touched.push_back(v);
                    pred[v]=a;
                    dist[v]=d+t;
                    q.emplace(key(d+t,v),v);
                }
            }
            if (best>=0) return best;
        }
        return -1;
    }

    void connect(Tour &tour,int src,int dst) const {
        auto start=tour.size();
        while (dst!=src) {
            int a=pred[dst];
            tour.push_back(a);
            dst=arc[a].u;
        }
        reverse(tour.begin()+start,tour.end());
    }

    // Drop traversals only while another copy remains in this class.
    // Mandatory anchors stay in order. Shortest links never increase duration.
    void trim(vector<Tour>& routes, vector<Tour>& clean,int c){
        Tour count(m),order;
        for(int i=0;i<vehicles;i++) if(caps[i]==c && !routes[i].empty()){
            order.push_back(i);
            for(int a:routes[i]) ++count[a/2];
        }
        for(int pass=0;pass<4;pass++){
            if(pass) reverse(order.begin(),order.end());
            for(int i:order){
                auto &r=routes[i];
                Tour anchors, replacement;
                for(int a:r){
                    int j=a/2;
                    if(streets[j].kind!='C' && streets[j].requirement==c && count[j]==1)
                        anchors.push_back(a);
                    else --count[j];
                }
                int u=depot;
                auto link=[&](int v){
                    if(u==v)return;
                    search(u,nullptr,0,v);
                    auto start=replacement.size();
                    connect(replacement,u,v);
                    for(size_t k=start;k<replacement.size();++k)++count[replacement[k]/2];
                };
                for(int a:anchors){
                    link(arc[a].u);
                    replacement.push_back(a);
                    u=arc[a].v;
                }
                link(depot);
                r.swap(replacement);
            }
        }
        vector<bool> done(m);
        for(int i:order){
            clean[i].clear();
            for(int a:routes[i]){
                int j=a/2;
                if(!done[j] && streets[j].kind!='C' && streets[j].requirement==c){
                    done[j]=true;
                    clean[i].push_back(j);
                }
            }
        }
    }
    void run(bool portfolio){
        // The classes are independent for exact-capacity service.

        vector<Tour> routes(vehicles), clean(vehicles);
        for(int c:{10,20,30}){
            auto best=make_tuple(INF,vehicles,INF);
            vector<Tour> chosen(vehicles), service(vehicles);
            for (int b : {0}) for(int pol=0;pol<=2;pol+=2){
            if(!portfolio && (b || pol))continue;
            policy=pol; bias=b;
            for(int i=0;i<vehicles;i++) if(caps[i]==c){
                routes[i].clear(); clean[i].clear();
            }
            vector<bool> todo(m);
            int left=0;
            for(int j=0;j<m;j++) if(streets[j].kind!='C' && streets[j].requirement==c) todo[j]=true,++left;
            for(int i=0;i<vehicles && left;i++) if(caps[i]==c){
                int u=depot;
                Cost rem=limit;
                auto &r=routes[i];
                while(left){
                    int a=search(u,&todo,rem);
                    if(a<0) break;
                    connect(r,u,arc[a].u);
                    rem-=dist[arc[a].u]+arc[a].time;
                    r.push_back(a);
                    clean[i].push_back(a/2);
                    todo[a/2]=false;
                    --left;
                    u=arc[a].v;
                }
                while(u!=depot){r.push_back(back[u]);u=arc[back[u]].v;}
            }
            if(left)continue;
            if(portfolio) trim(routes,clean,c);
            Cost total=0, longest=0;
            int count=0;
            for(int i=0;i<vehicles;i++) if(caps[i]==c && !routes[i].empty()){
                Cost time=0;
                for(int a:routes[i]) time+=arc[a].time;
                total+=time; longest=max(longest,time); ++count;
            }
            auto key=make_tuple(total,count,longest);
            if(key<best){
                best=key;
                cerr<<"capacity "<<c<<" bias "<<b<<" policy "<<pol<<" travel "<<total<<endl;
                for(int i=0;i<vehicles;i++) if(caps[i]==c){
                    chosen[i]=routes[i]; service[i]=clean[i];
                }
            }
            }
            if(get<0>(best)==INF)throw runtime_error("Incomplete class");
            for(int i=0;i<vehicles;i++) if(caps[i]==c){
                routes[i].swap(chosen[i]); clean[i].swap(service[i]);
            }
        }
        cout<<vehicles<<'\n';
        for(int i=0;i<vehicles;i++){
            cout<<routes[i].size()<<'\n'<<depot;
            for(int a:routes[i]) cout<<' '<<arc[a].v;
            cout<<'\n';
            bool first=true;
            for(int j:clean[i]){if(!first)cout<<' ';cout<<j;first=false;}
            cout<<'\n';
        }
    }
};
int main(int argc,char**argv) try {
    auto start=chrono::steady_clock::now();
    Network g;
    cerr<<"load_and_reverse "<<chrono::duration<double>(chrono::steady_clock::now()-start).count()<<endl;
    g.run(argc>1);
} catch(exception &e){cerr<<e.what()<<endl;return 1;}
