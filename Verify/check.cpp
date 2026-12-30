#include "Game.h"
#include <iostream>
using namespace Studio;
int main(){
 int total=0,bad=0;
 auto test=[&](bool ok,const char* msg){++total;if(!ok)++bad;std::cout<<(ok?"PASS ":"FAIL ")<<msg<<"\n";};
 Game a;Pad p;Keys b{};
 p.next(a,b);test(a.tick==0,"await start");
 b.enter=true;p.next(a,b);b={};b.p=true;p.next(a,b);test(p.pause&&a.tick==0,"pause freeze");
 b={};a.x=320;a.y=420;b.j=true;
 a.step(b,{});for(int i=1;i<5;i++)a.step(b,b);
 test(a.foe==100,"startup safe");a.step(b,b);test(a.foe==93&&a.charge==1,"jab connects");
 for(int i=0;i<10;i++)a.step(b,b);
 test(a.foe==93,"single strike");
 a=Game();a.x=300;a.y=400;a.wind=1;b={};b.down=true;a.step(b,{});
 test(a.hp==100&&a.charge==4&&a.stun>0,"parry");
 a.stun=0;a.wind=1;a.guardAge=6;a.step(b,b);test(a.hp==98,"guard chips after six");
 a=Game();b={};b.k=true;a.step(b,{});test(!a.move,"insufficient burst charge");
 a.tick=39;a.move=16;a.y=a.x+100;a.step({},{});test(a.foe==89&&a.beats==1,"pulse damage");
 a=Game();a.tick=3599;a.step({},{});test(a.over&&!a.won,"timeout tie");
 a=Game();p=Pad();p.start=true;
 while(!a.over)p.next(a,a.demo());
 test(a.won&&a.foe<=0,"full replay win");std::cout<<"frames "<<a.tick<<" hp "<<a.hp<<" chain "<<a.best<<"\n";
 b={};b.r=true;p.next(a,b);test(!a.over&&a.tick==0&&a.hp==100,"restart");
 std::cout<<total<<" checks / "<<bad<<" failed\n";return bad;
}