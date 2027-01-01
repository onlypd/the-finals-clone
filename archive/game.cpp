#include "net.h"
#include <GL/gl.h>
#include <thread>
HWND win;HDC dc;
int mint=0x50ffe1,ink=0x101d30,gold=0xffad32;
void color(int c,float f=1){
 glColor3f((c>>16)*f/255,((c>>8)&255)*f/255,(c&255)*f/255);
}
void box(V p,V h,int c,float light=1){
 static int faces[]={0,1,3,2,4,5,7,6,0,4,6,2,1,5,7,3,0,1,5,4,2,3,7,6};
 glBegin(GL_QUADS);
 for(int i=0;i<24;i++){
  color(c,light*(i<8?.86f:i<16?.62f:i<20?.42f:1.f));
  int j=faces[i];glVertex3f(p.x+(j&1?h.x:-h.x),p.y+(j&2?h.y:-h.y),p.z+(j&4?h.z:-h.z));
 }
 glEnd();
}
void label(int x,int y,const char*s,int c=0xffffff,int base=100){
 color(c);glRasterPos2i(x,y);glListBase(base);glCallLists(strlen(s),GL_UNSIGNED_BYTE,s);
}
void rect(int x,int y,int width,int height,int c){
 color(c);glRecti(x,y,x+width,y+height);
}
Drill drill;
void draw(Input in,int me,bool menu,bool waiting){
 RECT size;GetClientRect(win,&size);glViewport(0,0,size.right,size.bottom);
 glClearColor(.53,.78,.91,1);glClear(GL_COLOR_BUFFER_BIT|GL_DEPTH_BUFFER_BIT);
 glEnable(GL_DEPTH_TEST);glMatrixMode(GL_PROJECTION);glLoadIdentity();
 double zoom=(in.keys&256)&&!menu?.68:1;
 glFrustum(-.063*zoom,.063*zoom,-.03544*zoom,.03544*zoom,.05,140);
 glMatrixMode(GL_MODELVIEW);glLoadIdentity();
 Player a=w.p[me];
 V eye=menu?V{11,7,14}:a.p+V{0,1.55,0};
 glRotatef(menu?18:-in.pitch*57.29578,1,0,0);glRotatef(menu?22:in.yaw*57.29578,0,1,0);
 glTranslatef(-eye.x,-eye.y,-eye.z);
 for(int i=-9;i<=9;i++)for(int j=-9;j<=9;j++)
  box({2.f*i,-.1,2.f*j},{.995,.1,.995},(i+j)%2?0x526577:0x56697e);
 for(int s:{-1,1}){
  for(int j=-8;j<=8;j++){
   float height=4+(j*j*17+31*j+90)%11;
   box({s*26.f,height*.5f,j*3.f},{3,height*.5f,1.4},0x7295ab);
   box({j*3.f,height*.5f,s*26.f},{1.4,height*.5f,3},0x8eabbc);
  }
  box({16.5f*s,1,0},{.3,1,17},ink);box({0,1,16.5f*s},{17,1,.3},ink);
  box({16.5f*s,2,0},{.32,.05,17},mint);box({0,2,16.5f*s},{17,.05,.32},mint);
  for(int j=-7;j<=7;j++)box({s*2.f,.006f,j*2.f},{.047,.005,.64},gold);
 }
 for(int j=0;j<n;j++){
  int hp=w.life[j];auto u=b[j];
  if(!menu&&((drill.stage==0&&j==drill.panel)||(drill.stage==2&&j==drill.root)))u.color=0x50ffe1;
  if(hp>0){
   box(u.p,u.h,u.color,.5f+.5f*hp/u.hp);
   if(u.hp==3)box(u.p+V{0,1,0},{u.h.x,.08,.15},ink);
  }else if(hp>-100){
   float t=-hp/60.f;
   for(int s:{-1,1})box(u.p+V{s*(u.h.x*.5f+t*.22f),-fall(j),s*t*.25f},u.h*.46f,u.color,.74);
  }
 }
 auto enemy=w.p[1-me];
 if(enemy.active){
  V p=enemy.p;
  box(p+V{0,1,0},{.31,.43,.21},0xff354c);
  box(p+V{0,1.61,0},{.22,.19,.2},ink);
  for(int s:{-1,1})box(p+V{s*.17f,.33,0},{.12,.33,.13},ink);
 }
 glLoadIdentity();
 if(!menu){
  glClear(GL_DEPTH_BUFFER_BIT);
  glTranslatef(zoom<1?.12:.30,(zoom<1?-.25:-.29)-.18*sin(a.reload*3.14159/90),-.62+a.cool*.009);
  box({0,0,0},{.092,.095,.34},ink);
  box({0,.073,0},{.10,.04,.24},0xeceadf);
  box({0,0,-.43},{.047,.048,.15},0x252638);
  box({0,.155,0},{.04,.05,.06},ink);
  box({0,.17,.062},{.02,.012,.003},mint);
  box({0,0,.34},{.085,.03,.01},gold);
  if(a.cool>5)box({0,0,-.65},{.07,.07,.09},0xffec83);
 }
 glDisable(GL_DEPTH_TEST);glLoadIdentity();glMatrixMode(GL_PROJECTION);glLoadIdentity();glOrtho(0,1280,720,0,-1,1);
 if(menu){
  rect(45,80,486,552,ink);rect(45,80,486,7,mint);
  label(81,150,"01     /     STRUCTURAL TEST RANGE",mint);
  label(78,239,"FRACTURE",0xffffff,300);label(78,307,"ARENA",gold,300);
  rect(82,368,410,64,mint);label(100,407,"ENTER      OFFLINE TRAINING",ink);
  label(100,484,"J              JOIN LOCAL SERVER");
  label(100,570,"ESC          EXIT",0xaac4d9);
 }else{
  rect(28,26,310,49,ink);label(45,58,"FRACTURE   /   BREACH LAB",mint);
  rect(28,627,300,66,ink);
  char buf[96];sprintf(buf,"HP  %03d      /      KILLS  %d",a.hp,a.kills);
  label(48,663,buf);rect(48,675,a.hp*2,5,mint);
  label(369,686,"WASD    SHIFT    SPACE    LMB FIRE    RMB AIM    R RELOAD    ESC MENU");
  rect(632,359,17,3,ink);rect(639,352,3,17,ink);rect(638,358,5,5,0xffffff);
  if(a.marker)for(int i:{-1,1})for(int j:{-1,1})rect(638+11*i,358+11*j,5,5,gold);
  rect(1000,599,249,55,ink);
  sprintf(buf,"RIFLE    %02d / 24",a.rounds);
  label(1020,633,a.reload?"RELOADING":buf,a.reload?gold:mint);
  if(a.reload)rect(1000,649,249*(90-a.reload)/90,5,gold);
  if(drill.panel>=0){
   const char* prompts[]={"01   SHOOT MINT PANEL","02   WALK THROUGH GAP","03   DROP MINT PILLAR","CLEAR    /    F5 RETRY"};
   rect(395,26,460,49,ink);
   sprintf(buf,"%s     %05.2f s",prompts[drill.stage],(drill.finish?drill.finish:w.tick)/60.);
   label(413,58,buf,mint);
  }
  rect(879,26,370,49,ink);label(900,58,waiting?"WAITING FOR UDP SERVER": "BREACH PANELS / DROP PILLARS",gold);
 }
 SwapBuffers(dc);
}
bool key(int k){return GetAsyncKeyState(k)&0x8000;}
int WINAPI WinMain(HINSTANCE inst,HINSTANCE,LPSTR args,int){
 bool smoke=!strcmp(args,"--smoke"),online=*args&&!smoke,menu=!online&&!smoke;
 WSADATA data;WSAStartup(0x202,&data);
 SOCKET s=channel();auto addr=address(online?args:"127.0.0.1",39731);
 connect(s,(sockaddr*)&addr,sizeof addr);
 WNDCLASSA wc={};wc.style=CS_OWNDC;wc.lpfnWndProc=DefWindowProcA;wc.hInstance=inst;
 wc.lpszClassName="FractureLab";wc.hCursor=LoadCursor(nullptr,IDC_ARROW);RegisterClassA(&wc);
 int width=std::min(1280,GetSystemMetrics(0)-60);
 RECT bounds={0,0,width,width*9/16};DWORD style=WS_CAPTION|WS_SYSMENU|WS_MINIMIZEBOX;
 AdjustWindowRect(&bounds,style,0);
 win=CreateWindowA(wc.lpszClassName,"Fracture Arena | Breach Lab",style,20,20,bounds.right-bounds.left,bounds.bottom-bounds.top,0,0,inst,0);
 dc=GetDC(win);PIXELFORMATDESCRIPTOR pf={};pf.nSize=sizeof pf;pf.nVersion=1;
 pf.dwFlags=PFD_DRAW_TO_WINDOW|PFD_SUPPORT_OPENGL|PFD_DOUBLEBUFFER;pf.cColorBits=24;pf.cDepthBits=24;
 if(!SetPixelFormat(dc,ChoosePixelFormat(dc,&pf),&pf)||!wglMakeCurrent(dc,wglCreateContext(dc)))return 2;
 for(int base:{100,300}){
  auto font=CreateFontA(base==100?-20:-72,0,0,0,800,0,0,0,0,0,0,0,0,"Arial");
  auto old=SelectObject(dc,font);if(!wglUseFontBitmapsA(dc,32,95,base+32))return 3;SelectObject(dc,old);DeleteObject(font);
 }
 if(!smoke)ShowWindow(win,SW_SHOW);
 if(smoke)drill.start();else {reset();spawn(0);}Input in[2]={};int me=0,frames=0;Reply reply={};
 bool esc=false,focused=false;auto t=Clock::now(),last=t-std::chrono::seconds(3);
 while(IsWindow(win)){
  MSG msg;while(PeekMessage(&msg,0,0,0,PM_REMOVE))DispatchMessage(&msg);
  if(!IsWindow(win))break;
  bool active=GetForegroundWindow()==win&&!smoke;
  if(active&&key(VK_ESCAPE)&&!esc){if(menu)break;menu=true;online=false;drill={};reset();spawn(0);me=0;}
  esc=key(VK_ESCAPE);
  if(menu&&active&&(key(VK_RETURN)||key('J'))){
   online=key('J');drill={};if(!online)drill.start();menu=false;in[0]={};reply={};last=t-std::chrono::seconds(3);
  }
  auto &u=in[0];u.keys=0;
  if(active&&!menu){
   SetCursor(nullptr);POINT center={width/2,width*9/32},p;ClientToScreen(win,&center);GetCursorPos(&p);
   if(focused){u.yaw+=(p.x-center.x)*.0025f;u.pitch=std::clamp(u.pitch-(p.y-center.y)*.0025f,-1.5f,1.5f);}
   SetCursorPos(center.x,center.y);
   u.keys=key('W')+2*key('S')+4*key('D')+8*key('A')+16*key(VK_SPACE)+32*key(VK_SHIFT)+64*key(VK_LBUTTON)+128*key('R')+256*key(VK_RBUTTON);
   if(!online&&key(VK_F5)){drill.start();u={};}
  }
  focused=active&&!menu;
  if(online){
   sendInput(s,u);
   if(readState(s,reply)){
    if(me!=reply.slot)u.yaw=reply.slot?3.14159f:0;
    me=reply.slot;w=reply.state;last=t;
   }
  }else if(!menu){
   if(smoke)u.keys=drill.stage==1?1:drill.stage==3?0:64;
   V before=w.p[0].p;
   step(in);drill.advance(before);
  }
  draw(u,me,menu,online&&t-last>std::chrono::seconds(1));
  if(smoke&&++frames==200)return glGetError()||drill.stage!=3?4:0;
  t+=std::chrono::microseconds(16667);std::this_thread::sleep_until(t);if(Clock::now()-t>std::chrono::milliseconds(100))t=Clock::now();
 }
 return 0;
}
