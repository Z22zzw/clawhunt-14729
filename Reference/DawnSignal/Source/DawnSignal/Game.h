#pragma once
#include "Stage.h"
#include "Visual.h"
namespace Studio {
struct Game{
 static constexpr int ProofFrame=137;
 int tick=0,hp=100,foe=100,charge=0,chain=0,best=0,stun=0,move=0,flash=0,hurt=0,wind=0,rest=40,guardAge=0;
 int parries=0,last=-500,beats=0;float x=224,y=742;bool heavy=false,guard=false,over=false,won=false;
 int phase()const{return tick%40;}
 bool pulse()const{return phase()<=4||phase()>=36;}
 void step(Keys b,Keys old){
    if(over)return;
    ++tick;
    if(flash)--flash;
    if(hurt)--hurt;
    if(rest)--rest;
    if(stun)--stun;
    if(tick-last>60)chain=0;
    guard=b.down&&!move&&!hurt;
    guardAge=guard?guardAge+1:0;
    if(!hurt&&!guard&&!move){
       x=clip(x+4.7f*(b.right-b.left),55,y-74);
       if((b.j&&!old.j)||(b.k&&!old.k&&charge>=2)){
          heavy=b.k&&!old.k&&charge>=2;move=heavy?32:21;
          if(heavy)charge-=2;
       }
    }
    if(!stun&&!wind){
       if(y-x>101)y-=2.75f;
       else if(!rest)wind=23;
    }
    if(move){
       if(move==(heavy?22:16)&&y-x<=(heavy?155:116)){
          int bonus=pulse()?4:0;beats+=bonus?1:0;
          foe-=heavy?24+bonus:7+bonus;flash=7;
          if(!heavy)charge=int(clip(charge+1,0,4));
          ++chain;if(chain>best)best=chain;last=tick;
          y=clip(y+(heavy?52:19),x+74,900);
          if(heavy||bonus){wind=0;stun=heavy?29:13;rest=18;}
       }
       --move;
    }
    if(foe>0&&wind&&!stun&&!--wind){
       if(y-x<=126){
          if(guard&&guardAge<=6){stun=34;charge=4;++parries;}
          else if(guard)hp-=2;
          else {hp-=14;hurt=12;move=0;chain=0;x=clip(x-30,55,880);}
       }
       rest=26;
    }
    over=foe<=0||hp<=0||tick>=3600;won=foe<=0||(tick>=3600&&hp>foe);
 }
 Keys demo()const{
    Keys b{};b.right=y-x>89;
    if(wind&&wind<=5)b.down=true;
    else if(!move&&!hurt&&y-x<111){b.k=charge>=2;b.j=!b.k;}
    return b;
 }
 #include "Look.inl"
};
}
