#include "net.h"
// Run only against a fresh, isolated local server.
int main(){
 WSADATA data;WSAStartup(0x202,&data);
 reset();
 auto a=address("127.0.0.1",39731);
 SOCKET c[2]={channel(),channel()};Reply r[2]={};
 for(auto s:c)connect(s,(sockaddr*)&a,sizeof a);
 for(int j=0;j<180;j++){
  for(int i=0;i<(j<45?1:2);i++){
   sendInput(c[i],{i?3.14159f:.352f,0,j<40?64:0});
   readState(c[i],r[i]);
  }
  Sleep(16);
 }
 assert(r[0].state.tick>120&&r[1].state.tick>120);
 assert(r[0].slot==0&&r[1].slot==1);
 for(auto& m:r){
  w=m.state;
  assert(w.p[0].active&&w.p[1].active&&!blocked({3,0,2.85}));
 }
 puts("PASS external server: two sockets, breach persisted after late join");
}
