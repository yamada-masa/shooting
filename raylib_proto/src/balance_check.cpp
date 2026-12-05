// Headless balance harness for Proto C (no raylib). Mirrors card.cpp logic.
// Compile: g++ -std=c++17 balance_check.cpp -o balance_check && ./balance_check
#include <algorithm>
#include <cstdio>
#include <map>
#include <random>
#include <string>
#include <vector>

enum class Tag { OVERHEAT, STEALTH, DAMAGED, SYNC };
struct RunState {
    std::vector<Tag> tags;
    int charge = 0;
    bool sync = false;
    bool densityDown = false;
    bool scanNext = false;
    bool limiter = false;
    bool has(Tag t) const {
        for (auto v : tags) if (v == t) return true;
        return false;
    }
    void addTag(Tag t) {
        for (auto v : tags) if (v == t) return;
        tags.push_back(t);
        while (tags.size() > 2) tags.erase(tags.begin());
    }
};
static const char* IDS[12] = {"barrel","graze","reflect","debris","burner","chaff","siphon","phantom","limiter","pile","scan","odcannon"};
struct Hand { int defIdx; bool sealed=false; };
struct Run {
    RunState st; int phase=0; int score=0;
    std::vector<Hand> hand; std::map<std::string,int> picks;
    std::string ending; bool odUsed=false; int phantomCrits=0, pileBlasts=0;
};
int IdxOf(const std::string& id){ for(int i=0;i<12;i++) if(IDS[i]==id) return i; return -1; }
bool HandHas(const Run&r,const char* id){ for(auto&h:r.hand) if(std::string(IDS[h.defIdx])==id) return true; return false; }
void InjectCard(Run&r,const char* id,std::mt19937& rng){
    int want=IdxOf(id); if(want<0||HandHas(r,id)) return;
    std::vector<int> cand;
    for(int i=0;i<(int)r.hand.size();i++){ if(std::string(IDS[r.hand[i].defIdx])=="odcannon") continue; cand.push_back(i); }
    if(cand.empty()) return; r.hand[cand[rng()%cand.size()]].defIdx=want;
}
void DealHand(Run&r,std::mt19937&rng){
    r.hand.clear(); if(r.phase>=5) return;
    int n=r.st.scanNext?4:3; r.st.scanNext=false;
    std::vector<int> pool;
    for(int i=0;i<12;i++){ if(std::string(IDS[i])=="odcannon"&&r.st.charge<3) continue; pool.push_back(i); }
    std::shuffle(pool.begin(),pool.end(),rng);
    if(r.phase==4&&r.st.charge>=3){ int od=IdxOf("odcannon"); r.hand.push_back({od}); pool.erase(std::remove(pool.begin(),pool.end(),od),pool.end()); n--; }
    for(int i=0;i<n&&i<(int)pool.size();i++) r.hand.push_back({pool[i]});
    bool stealth=r.st.has(Tag::STEALTH), heat=r.st.has(Tag::OVERHEAT);
    if(stealth&&r.phase>=1&&(rng()%100)<65) InjectCard(r,"phantom",rng);
    if(heat&&r.phase>=1&&(rng()%100)<65) InjectCard(r,"pile",rng);
    if(!r.st.sync&&r.phase<=3&&(rng()%100)<45) InjectCard(r,"reflect",rng);
    if(r.st.charge<3&&r.phase<=3&&(rng()%100)<45) InjectCard(r,(rng()%2)?"graze":"siphon",rng);
    if(!stealth&&r.phase<=2&&(rng()%100)<35) InjectCard(r,"debris",rng);
    for(auto&h:r.hand){ std::string id=IDS[h.defIdx]; h.sealed=(id=="barrel"&&r.st.has(Tag::DAMAGED)); }
}
std::string LocalEnding(const Run&r){
    bool hasS=r.st.has(Tag::STEALTH);
    bool hasD=r.st.has(Tag::DAMAGED)||r.st.has(Tag::OVERHEAT);
    if(r.st.sync&&(r.odUsed||r.st.charge>=2)) return "A";
    if(r.odUsed&&r.st.sync) return "A";
    if(hasD) return "B"; if(hasS) return "C"; return "A-";
}
int ApplyPick(Run&r,int pos){
    std::string id=IDS[r.hand[pos].defIdx];
    bool stealth=r.st.has(Tag::STEALTH), heat=r.st.has(Tag::OVERHEAT), dmg=r.st.has(Tag::DAMAGED);
    int gain=0;
    if(id=="barrel") gain=100;
    else if(id=="graze"){ r.st.charge=std::min(5,r.st.charge+1); gain=120; }
    else if(id=="reflect"){ r.st.sync=true; gain=120; }
    else if(id=="debris"){ r.st.addTag(Tag::STEALTH); gain=120; }
    else if(id=="burner"){ r.st.addTag(Tag::OVERHEAT); r.st.addTag(Tag::DAMAGED); gain=150; }
    else if(id=="chaff"){ r.st.densityDown=true; gain=150; }
    else if(id=="siphon"){ r.st.charge=std::min(5,r.st.charge+1); gain=120; }
    else if(id=="phantom"){ if(stealth){gain=400;r.phantomCrits++;} else gain=80; }
    else if(id=="limiter"){ r.st.addTag(Tag::DAMAGED); r.st.limiter=true; gain=60; }
    else if(id=="pile"){ if(heat){gain=450;r.pileBlasts++;} else gain=90; }
    else if(id=="scan"){ r.st.scanNext=true; gain=80; }
    else if(id=="odcannon"){ r.st.charge=0; r.odUsed=true; gain=600; }
    if(heat){ bool atk=(id=="pile"||id=="burner"||id=="phantom"||id=="odcannon"); bool def=(id=="barrel"||id=="reflect"||id=="chaff");
        if(atk&&id!="pile"&&id!="odcannon") gain*=2; else if(def) gain/=2; }
    if(dmg){ if(id=="pile") gain+=80; else if(id=="burner") gain+=50; else if(id=="chaff") gain=(gain*7)/10; }
    if(r.st.limiter&&id!="limiter"){ gain*=2; r.st.limiter=false; }
    r.score+=gain; r.picks[id]++; r.phase++;
    if(r.phase>=5) r.ending=LocalEnding(r);
    return gain;
}
int PolicyPick(Run&r,std::mt19937&rng,int strat){
    int best=-1,bs=-999;
    for(int i=0;i<(int)r.hand.size();i++){ if(r.hand[i].sealed) continue;
        std::string id=IDS[r.hand[i].defIdx]; int v=10+(int)(rng()%5);
        if(id=="odcannon") v=(r.phase==4)?200:100;
        else if(id=="pile") v=r.st.has(Tag::OVERHEAT)?90:10;
        else if(id=="phantom") v=r.st.has(Tag::STEALTH)?70:12;
        else if(id=="reflect") v=r.st.sync?22:(r.phase<=2?70:45);
        else if(id=="debris") v=r.st.has(Tag::STEALTH)?20:45;
        else if(id=="graze"||id=="siphon") v=(r.st.charge<3)?(r.phase>=2?80:65):25;
        else if(id=="burner") v=(!r.st.has(Tag::OVERHEAT)&&r.phase>=1&&r.phase<=3)?60:18;
        else if(id=="scan") v=(r.phase<3)?45:15;
        else if(id=="chaff") v=r.st.has(Tag::DAMAGED)?18:32;
        else if(id=="limiter") v=20; else if(id=="barrel") v=25;
        if(strat==0){ if(id=="reflect"||id=="graze"||id=="siphon") v+=25; }
        else if(strat==1){ if(id=="burner"||id=="pile") v+=25; }
        else if(strat==2){ if(id=="debris"||id=="phantom") v+=25; }
        if(v>bs){bs=v;best=i;} }
    return best<0?0:best;
}
int main(){
    const int N=2000; std::mt19937 rng(777);
    // stratified: thirds aim A / B / C to prove each route reachable
    int a=0,b=0,c=0,am=0; long tot=0,tA=0,tB=0,tC=0,syncN=0,odN=0,critN=0,blastN=0;
    std::map<std::string,long> sum; std::map<std::string,int> pk;
    int perStrat[3]={0,0,0}; int endByStrat[3][4]={};
    for(int k=0;k<N;k++){ Run r; DealHand(r,rng);
        int strat = (k%3); // 0=A-lean 1=B-lean 2=C-lean
        perStrat[strat]++;
        while(r.phase<5){ ApplyPick(r,PolicyPick(r,rng,strat)); if(r.phase<5) DealHand(r,rng); }
        tot+=r.score;
        int ei = (r.ending=="A")?0:(r.ending=="B")?1:(r.ending=="C")?2:3;
        endByStrat[strat][ei]++;
        if(r.ending=="A"){a++;tA+=r.score;} else if(r.ending=="B"){b++;tB+=r.score;}
        else if(r.ending=="C"){c++;tC+=r.score;} else am++;
        if(r.st.sync)syncN++; if(r.odUsed)odN++;
        if(r.phantomCrits>0)critN++; if(r.pileBlasts>0)blastN++;
        for(auto&kv:r.picks){pk[kv.first]++;sum[kv.first]+=r.score;} }
    printf("N=%d A=%d A-=%d B=%d C=%d avg=%.0f (A%.0f/B%.0f/C%.0f)\n",N,a,am,b,c,tot/(double)N,a?tA/(double)a:0,b?tB/(double)b:0,c?tC/(double)c:0);
    printf("SYNC %.1f%% OD %.1f%% PHcrit %.1f%% PILEblast %.1f%%\n",syncN*100.0/N,odN*100.0/N,critN*100.0/N,blastN*100.0/N);
    for(auto&kv:pk) printf("  %-8s picked %4d avgRun %.0f\n",kv.first.c_str(),kv.second,sum[kv.first]/(double)kv.second);
    printf("strat A-lean: A=%d B=%d C=%d A-=%d | B-lean: A=%d B=%d C=%d A-=%d | C-lean: A=%d B=%d C=%d A-=%d\n",
        endByStrat[0][0],endByStrat[0][1],endByStrat[0][2],endByStrat[0][3],
        endByStrat[1][0],endByStrat[1][1],endByStrat[1][2],endByStrat[1][3],
        endByStrat[2][0],endByStrat[2][1],endByStrat[2][2],endByStrat[2][3]);
    bool ok = (a>=N*0.15 && b>=N*0.10 && c>=N*0.10 && odN*100.0/N>=10);
    printf("%s\n", ok ? "BALANCE_OK: all routes reachable" : "BALANCE_WARN: a route is starved");
    return ok?0:2;
}
