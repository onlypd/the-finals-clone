#include <cmath>
#include <cstdio>
#include <cassert>
#include <algorithm>
struct V {
 float x,y,z;
 V operator+(V b)const{return {x+b.x,y+b.y,z+b.z};}
 V operator*(float a)const{return {x*a,y*a,z*a};}
};
struct Block {V p,h; int parent,color,hp;};
Block b[256]; int n;
struct Input {float yaw,pitch; int keys;};
struct Player {V p; float vy; int hp,cool,kills; bool active; int rounds=24,reload=0,marker=0;};
struct World {Player p[2]; short life[256]; unsigned tick;};
World w;
void add(V p,V h,int color,int hp=3,int parent=-1){
 assert(n<256); b[n]={p,h,parent,color,hp}; w.life[n++]=hp;
}
void spawn(int i){
 w.p[i]={{0,0,i?-11.f:11.f},0,100,0,w.p[i].kills,true};
}
void reset(){
 w={}; n=0;
 for(int s:{-1,1}){
  float x=3.f*s;
  int root=n;
  add({x,1.5,0},{.42,1.5,.42},0xff762e,9);
  int deck=n;
  add({x,3.15,0},{3,.15,3},0x34445a,12,root);
  add({x,6.35,0},{3,.15,3},0x253649,12,deck);
  for(int level:{0,1})for(int face:{-1,1})for(int j=-2;j<=2;j++){
   if(level && j%2)continue;
   add({x+j*1.2f,1.5f+level*3.3f,face*2.85f},{.59,1.5,.14},
       level?0x12abaf:0xe4e7dd,3,level?deck:-1);
  }
  for(int j=0;j<11;j++)
   add({s*6.8f,.15f*(j+1),5-j*.55f},{.8,.15f*(j+1),.275},0x486178,6);
 }
}
bool inside(V a,V p,V h){
 return fabs(a.x-p.x)<h.x && fabs(a.y-p.y)<h.y && fabs(a.z-p.z)<h.z;
}
bool blocked(V a){
 if(fabs(a.x)>16||fabs(a.z)>16||a.y<0)return true;
 for(int j=0;j<n;j++)if(w.life[j]>0&&inside(a+V{0,.9,0},b[j].p,b[j].h+V{.29,.899,.29}))return true;
 return false;
}
void hit(int k){
 if(--w.life[k])return;
 w.life[k]=-1;
 for(int j=k+1;j<n;j++)if(w.life[j]>0&&b[j].parent>=0&&w.life[b[j].parent]<0)w.life[j]=-1;
}
float fall(int j){
 float t=-w.life[j]/60.f;
 return std::min(b[j].p.y-b[j].h.y,4.905f*t*t);
}
void step(Input *in){
 w.tick++;
 for(int j=0;j<n;j++)if(w.life[j]<0&&w.life[j]>-100)--w.life[j];
 for(int i:{0,1}){
  auto &a=w.p[i]; if(!a.active)continue;
  auto [y,t,k]=in[i];
  V f={sinf(y),0,-cosf(y)},r={cosf(y),0,sinf(y)};
  V d=f*((k&1)-!!(k&2))+r*(!!(k&4)-!!(k&8));
  d=d*((k&32?.135f:.085f)/std::max(1.f,hypotf(d.x,d.z)));
  for(V v:{V{d.x,0,0},V{0,0,d.z}}){
   if(!blocked(a.p+v))a.p=a.p+v;
   else if(blocked(a.p+V{0,-.02,0})&&!blocked(a.p+v+V{0,.32,0}))a.p=a.p+v+V{0,.32,0};
  }
  if((k&16)&&blocked(a.p+V{0,-.02,0}))a.vy=.15;
  a.vy=std::max(-.35f,a.vy-.006f);
  for(int m=0;m<12;m++){
   V q=a.p+V{0,a.vy/12,0};
   if(blocked(q)){a.vy=0;break;} a.p=q;
  }
  if(a.cool)--a.cool;
  if(a.marker)--a.marker;
  if(a.reload){
   if(!--a.reload)a.rounds=24;
   continue;
  }
  if(!a.rounds||((k&128)&&a.rounds<24)){a.reload=90;continue;}
  if(!(k&64)||a.cool)continue;
  --a.rounds;
  a.cool=7;
  V dir=f*cosf(t)+V{0,sinf(t),0};
  auto &other=w.p[1-i];
  for(float l=0;l<48;l+=.06f){
   V q=a.p+V{0,1.55,0}+dir*l;
   bool stop=false;
   for(int j=0;j<n;j++)if(w.life[j]>0&&inside(q,b[j].p,b[j].h)){hit(j);a.marker=4;stop=true;break;}
   if(stop)break;
   if(other.active&&inside(q,other.p+V{0,.9,0},{.33,.9,.33})){
    other.hp-=25;a.marker=6;
    if(other.hp<=0){a.kills++;spawn(1-i);}
    break;
   }
  }
 }
}

// Offline drill. Require entry through the selected panel before scoring the support.
struct Drill {
 int stage=0, panel=-1, root=-1;
 unsigned finish=0;
 void start(){
  reset();spawn(0);
  w.p[0].p.x=3;
  *this=Drill{};
  for(int i=0;i<n;i++){
   if(b[i].p.x!=3)continue;
   if(b[i].hp==9)root=i;
   if(b[i].hp==3&&b[i].p.z>0&&b[i].p.y<2)panel=i;
  }
  assert(panel>=0&&root>=0);
 }
 void advance(V previous){
  V now=w.p[0].p;
  if(stage==0&&w.life[panel]<0)stage=1;
  if(stage==1&&previous.z>=2.85f&&now.z<2.85f&&fabs(now.x-3)<.4&&now.y<1.2)stage=2;
  if(stage==2&&w.life[root]<0){stage=3;finish=w.tick;}
 }
};
