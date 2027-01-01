#include "net.h"
#include <thread>
int main(int argc,char**argv){
 WSADATA data;WSAStartup(0x202,&data);reset();
 if(argc>1&&!strcmp(argv[1],"--test")){test();return 0;}
 Host host{channel(39731)};
 puts("Fracture Arena | UDP 39731 | two slots | Ctrl+C to stop");
 auto t=Clock::now();
 while(true){host.update();t+=std::chrono::microseconds(16667);std::this_thread::sleep_until(t);}
}
