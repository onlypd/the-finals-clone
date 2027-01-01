#include <winsock2.h>
#include <ws2tcpip.h>
#include "arena.h"
#include <chrono>
using Clock=std::chrono::steady_clock;
struct Packet {unsigned magic; Input in;};
struct Reply {unsigned magic; int slot; World state;};
constexpr unsigned id=0x41465232;
static_assert(sizeof(Reply)<1200);
sockaddr_in address(const char* ip,int port){
 sockaddr_in a={}; a.sin_family=AF_INET;a.sin_port=htons(port);
 inet_pton(AF_INET,ip,&a.sin_addr);return a;
}
SOCKET channel(int port=0,const char*ip="0.0.0.0"){
 SOCKET s=socket(AF_INET,SOCK_DGRAM,0);
 auto a=address(ip,port);
 if(bind(s,(sockaddr*)&a,sizeof a))exit(3);
 u_long on=1;ioctlsocket(s,FIONBIO,&on);return s;
}
struct Host {
 SOCKET s; sockaddr_in peer[2]={}; Input in[2]={}; unsigned last[2]={};
 void update(){
  for(int count=0;count<32;count++){
   sockaddr_in src; int len=sizeof src;Packet m;
   int bytes=recvfrom(s,(char*)&m,sizeof m,0,(sockaddr*)&src,&len);
   if(bytes<0)break;
   if(bytes!=sizeof m||m.magic!=id||!std::isfinite(m.in.yaw)||!std::isfinite(m.in.pitch))continue;
   int i=-1;
   for(int j:{0,1})if(w.p[j].active&&peer[j].sin_port==src.sin_port&&peer[j].sin_addr.s_addr==src.sin_addr.s_addr)i=j;
   if(i<0)for(int j:{0,1})if(!w.p[j].active){i=j;spawn(i);peer[i]=src;break;}
   if(i>=0){in[i]=m.in;last[i]=w.tick;}
  }
  for(int i:{0,1}){
   if(w.tick-last[i]>12)in[i]={};
   if(w.tick-last[i]>180)w.p[i].active=false;
  }
  step(in);
  for(int i:{0,1})if(w.p[i].active){
   Reply m={id,i,w};sendto(s,(char*)&m,sizeof m,0,(sockaddr*)&peer[i],sizeof peer[i]);
  }
 }
};
void sendInput(SOCKET s,Input in){
 Packet m={id,in};send(s,(char*)&m,sizeof m,0);
}
bool readState(SOCKET s,Reply &r){
 Reply m;bool ok=false;
 for(int i=0;i<64;i++){
  int bytes=recv(s,(char*)&m,sizeof m,0);
  if(bytes<0)break;
  if(bytes==sizeof m&&m.magic==id&&unsigned(m.slot)<2&&m.state.tick>=r.state.tick){r=m;ok=true;}
 }
 return ok;
}
void test(){
 Input in[2]={};
 Drill drill;drill.start();
 for(int frame=0;frame<200;frame++){
  V before=w.p[0].p;
  in[0].keys=drill.stage==1?1:64;
  step(in);drill.advance(before);
 }
 assert(drill.stage==3&&drill.finish>100&&drill.finish<200&&w.life[drill.root+1]<0);
 printf("PASS training run in %u ticks\n",drill.finish);
 drill.start();assert(!drill.stage&&w.life[drill.panel]==3);
 reset();spawn(0);
 w.p[0].p.x=3;
 assert(blocked({3,0,2.85}));
 in[0].keys=64;
 for(int i=0;i<15;i++)step(in);
 assert(!blocked({3,0,2.85})&&blocked({4.2,0,2.85}));
 in[0].keys=1;
 for(int i=0;i<110;i++)step(in);
 assert(w.p[0].p.z<2);
 for(int k:{0,n/2}){
  reset();for(int i=0;i<9;i++)hit(k);
  assert(w.life[k+1]<0&&w.life[(k+n/2)%n+1]>0);
  for(int i=0;i<15;i++)step(in);
  assert(fall(k+1)>.2&&fall(k+1)<1);
  for(int i=0;i<90;i++)step(in);
  assert(w.life[k+1]==-100);
 }
 reset();spawn(0);spawn(1);
 w.p[0].p.x=w.p[1].p.x=10;
 in[0].keys=64;
 for(int i=0;i<22;i++)step(in);
 assert(w.p[0].kills==1&&w.p[0].rounds==20&&w.p[1].hp==100);
 in[0].keys=128;step(in);assert(w.p[0].reload==90);
 in[0].keys=64;
 for(int i=0;i<90;i++)step(in);
 assert(w.p[0].rounds==24&&!w.p[0].reload);
 w.p[0].rounds=1;step(in);step(in);
 assert(w.p[0].reload==90&&!w.p[0].rounds);
 puts("PASS rifle, respawn, manual and automatic reload");
 reset();Host h{channel(0,"127.0.0.1")};sockaddr_in a;int len=sizeof a;
 getsockname(h.s,(sockaddr*)&a,&len);
 SOCKET c[2]={channel(),channel()};Reply r[2]={};
 for(auto s:c)connect(s,(sockaddr*)&a,sizeof a);
 auto start=Clock::now();
 for(int i=0;i<3000;i++){
  int players=i<30?1:2;
  for(int j=0;j<players;j++)sendInput(c[j],{j?3.4f:.352f,0,64});
  h.update();
  if(i==29){assert(w.p[0].active);assert(!blocked({3,0,2.85}));}
  for(int j=0;j<players;j++){
   for(int tries=0;tries<50&&r[j].state.tick<w.tick;tries++)if(!readState(c[j],r[j]))Sleep(1);
   assert(r[j].slot==j&&r[j].state.tick==w.tick&&!memcmp(w.life,r[j].state.life,sizeof w.life));
  }
 }
 printf("PASS breach, traversal, independent collapses, gravity, cleanup, UDP late join, 3000 ticks / 5970 snapshots (%zu bytes), %.2f ms wall time\n",sizeof(Reply),std::chrono::duration<double,std::milli>(Clock::now()-start).count());
}
