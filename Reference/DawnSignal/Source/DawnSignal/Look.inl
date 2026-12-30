 // A dawn broadcast. Pin the beat strip outside the fighters' silhouettes.
 void boxer(Board& c,bool rival,bool live)const{
    const int f=rival?-1:1,base=423;
    bool block=!rival&&guard,hit=live&&(rival?flash:hurt),dizzy=live&&rival&&stun;
    float a=rival?y:x;
    float out=live?(rival?(wind?clip(1-wind*.127f,0,1):0):(move?clip(1-std::abs(move-(heavy?21:15))*.174f,0,1):0)):0;
    float sway=live?std::sin(.18f*tick+f):0;
    float hip=base-52+(block?8:0)+sway*2,chest=hip-(rival?49:41)+(dizzy?9:0);
    float lean=f*(out*11+(block?-8:hit?-10:dizzy?9:0)),u=a+lean;
    RGB coat=hit?White:rival?0xFF783A:0x30EAD5,lite=rival?0xFFD879:0xB2FFF0,low=rival?0x8A2944:0x0D7592;
    RGB skin=rival?0xA54F36:0xDA7550;
    c.rect(a-44,421,88,7,0x16102E);
    for(int k:{-1,1}){
       float knee=a+f*(k*20+6),foot=a+f*k*(26+out*8+sway*2);
       stroke(c,a+k*10,hip,knee,base-28,18,k<0?0x242344:0x393559);
       stroke(c,knee,base-28,foot,base-9,14,k<0?low:coat);
       c.line(knee,base-25,foot,base-13,5,lite);
       stroke(c,foot-5*f,base-5,foot+12*f,base-5,10,0x191529);
       c.rect(foot+(f>0?-8:-15),base-3,25,4,lite);
    }
    float ex=u+f*(19+28*out),ey=chest+(block?11:25-24*out);
    float thrust=out*(rival?59:heavy?93:64);
    float hand=u+f*(block?30:34+thrust),high=chest+(block?-25:-7+sway*3);
    if(out>.55f&&hit==false&&y-x>65)hand=rival?clip(hand,x+15,y):clip(hand,x,y-15);
    stroke(c,u+f*9,chest,ex,ey,16,low);stroke(c,ex,ey,hand,high,13,skin);
    outline(c,hand,high,rival?16:13,coat);c.rect(hand-8,high-3,15,5,lite);
    stroke(c,a,hip,u,chest,rival?43:33,low);
    c.line(a+f*6,hip-4,u+f*7,chest,18,coat);
    c.line(a-9*f,hip-6,u-13*f,chest,5,lite);
    c.rect(a-21,hip-3,42,9,Ink);c.rect(a-4,hip-2,11,7,Gold);
    float h=u+f*3,top=chest-28;
    c.dot(h,top,22,0x110F27);c.dot(h,top,18,skin);
    c.rect(h+(f>0?3:-18),top-5,15,8,Ink);c.rect(h+10*f-2,top-4,7,3,White);
    if(!rival){
       // Mica: swept ponytail, headphones, signal cable, cyan kick boots.
       c.line(h-14,top-12,h-36,top-22,14,Ink);
       c.line(h-36,top-22,h-53,top-7+sway*6,14,Ink);
       c.line(h-37,top-23,h-53,top-8+sway*6,5,0x814273);
       c.dot(h-3,top-14,17,Ink);c.rect(h-7,top-22,26,13,Ink);
       c.rect(h-10,top-23,23,4,0x814273);c.rect(h-19,top-11,35,4,lite);
       c.dot(h-14,top,12,Ink);c.dot(h-14,top,8,coat);c.dot(h-14,top,4,Ink);
       c.line(h-13,top+6,h+6,top+11,3,Ink);
    }else{
       // Static: a boxed speaker mask, mohawk and shoulder shells.
       for(int i=0;i<4;i++){c.line(h-11+i*8,top-15,h-6+i*10,top-31+i*3,8,Ink);c.line(h-11+i*8,top-15,h-6+i*10,top-30+i*3,4,coat);}
       cut(c,h-23,top-18,46,35,Ink);
       c.rect(h-20,top-13,38,11,low);c.rect(h-20,top-11,26,5,Gold);
       c.rect(h+5,top-11,10,24,coat);
       for(int j=0;j<4;j++)c.rect(h-17+j*5,top+3,2,8,0xBFB1A9);
    }
    float back=u-f*(out>0?25:17);
    stroke(c,u-f*14,chest,back,chest+24,16,low);
    outline(c,u-f*16,chest,rival?15:10,coat);
    float fist=block?u+f*7:out>0?back-f*10:u+f*8;
    float pos=block?chest-7:out>0?chest+12:chest+3;
    stroke(c,back,chest+23,fist,pos,13,skin);
    outline(c,fist,pos,rival?14:11,coat);c.rect(fist-6,pos-4,12,3,lite);
    if(dizzy)for(int j=0;j<3;j++)c.dot(h-14+j*14,top-42+4*std::sin(tick*.47f+j*2),3,Gold);
 }
 void draw(Board& c,const Pad& p)const{
    bool live=p.start&&!over&&!p.pause;
    c.rect(0,0,960,540,0x130F26);sky(c,65,239,0x392368,0xF36D76);sky(c,239,394,0xF36D76,0xFFBF72);
    c.dot(482,248,111,0xFD966D);c.dot(482,248,102,0xFFBD72);c.dot(482,248,98,0xFFE498);
    for(int i=0;i<7;i++)c.rect(375,251+i*13,215,i+2,0xF68471);
    for(int i=0;i<14;i++){
       int u=i*241%960,v=143+i*147%140;
       c.rect(u,v,56+i,2,0xFFB596);c.rect(u+16,v-4,26,4,0xFFB596);
    }
    for(int k=0;k<2;k++)for(int i=0;i<33;++i){
       int u=i*31-k*9,h=33+(i*47+k*35)%90,v=368+26*k-h;
       c.rect(u,v,30,h+10,k?0x342653:0x9A4569);c.rect(u+7,v-8,15,9,k?0x342653:0x9A4569);
       for(int j=0;j<4;++j)c.rect(u+5,v+7+j*8,17,3,j%3?0x654372:0xF99273);
    }
    for(int f:{-1,1}){
       int u=480+f*352;
       for(int side:{-1,1})c.line(u,116,u+side*55,405,6,Ink);
       for(int j=0;j<9;j++){
          int t=j*31;
          c.line(u-t*.19f,118+t,u+(t+31)*.19f,149+t,3,Ink);
          c.line(u+t*.19f,118+t,u-(t+31)*.19f,149+t,3,Ink);
       }
       c.line(u,120,u,93,4,Ink);c.dot(u,96,6,pulse()?White:Red);
       c.line(u,132,480+f*110,176,2,Ink);
       int box=f<0?0:903;
       c.rect(box,280,57,139,Ink);
       for(int j=0;j<2;j++){int by=313+j*62;c.dot(box+28,by,24,0x553462);c.dot(box+28,by,18,0x251E42);c.dot(box+28,by,pulse()?11:8,j?0xDF6172:Gold);}
    }
    c.rect(0,394,960,84,0x271C42);
    for(int j=-9;j<10;j++)c.line(480+j*56,394,480+j*89,477,2,0x52315E);
    for(int z:{406,425,456})c.rect(0,z,960,2,0x54365F);
    c.rect(0,392,960,3,0xFA8D83);
    for(int j=0;j<32;j++)c.rect(j*30,462,25,6,j%2?0x68396D:0xEB747F);
    c.rect(0,0,960,79,Ink);c.rect(0,78,960,2,0x6D4275);
    c.text(28,10,20,Mint,"MICA    /   01");c.text(312,11,19,White,number(hp>0?hp:0));
    c.text(614,10,20,Gold,"02    /   STATIC");c.text(896,11,19,White,number(foe>0?foe:0));
    meter(c,28,39,319,hp,100,Mint,10);meter(c,614,39,319,foe,100,Gold,10);
    for(int i=0;i<4;i++)c.rect(28+i*36,58,31,7,i<charge?Gold:0x4A445E);
    c.text(186,53,13,charge>=2?Gold:White,charge>=2?"BURST READY":"CHARGE  "+number(charge)+" / 4");
    c.text(614,53,13,White,"CHAIN   "+two(chain));c.text(793,53,13,White,"PARRIES    "+two(parries));
    c.text(451,8,36,White,two((3659-tick)/60));c.dot(423,60,4,Red);c.text(436,51,14,White,"ON AIR    /    90.0");
    if(live){
       cut(c,361,100,238,55,Ink);
       for(int j=-14;j<=14;j++){
          int h=int(4+15*std::abs(std::cos(.41f*j+.10f*tick)));
          c.rect(478+j*7,131-h/2,4,h,std::abs(j)>10?Gold:0x754967);
       }
       c.rect(374,143,211,3,0x775880);
       c.dot(375+210*phase()/40.f,144,6,pulse()?White:Mint);
       c.text(433,103,11,pulse()?Gold:White,pulse()?"ON BEAT  +4":"SIGNAL   PULSE");
    }
    boxer(c,true,live);boxer(c,false,live);
    if(live){
       if(flash||hurt)spark(c,flash?y-34:x+29,323,7-clip(float(flash+hurt),0,7),flash?Gold:Red);
       if(wind||stun||flash||hurt){
          float left=clip(y-85,20,774);
          cut(c,left,201,166,38,Ink);
          RGB tint=stun?Mint:hurt?Red:wind&&wind<=6?Mint:Gold;
          c.text(left+11,207,16,tint,hurt?"HIT   -14":wind?(wind<=6?"PARRY NOW  ":"GUARD IN   ")+two(wind):stun?"STUN    "+two(stun):"HIT   x"+number(chain));
          c.rect(left+11,231,144*clip(wind?wind/23.f:stun/34.f,0,1),3,tint);
       }
    }else{
       cut(c,283,120,394,122,Ink,10);
       slash(c,306,137,4,Red);c.text(350,132,14,Mint,"FM   90.0    /    THE ROOFTOP SHOW");
       c.text(304,152,32,White,!p.start?"DAWN SIGNAL":p.pause?"PAUSED":won?"SIGNAL RESTORED":"OFF AIR");
       c.text(305,200,16,Gold,over?"ENTER   Retry     Chain  "+number(best)+"       On-beat hits  "+number(beats):p.pause?"P     Resume the broadcast":"ENTER    Start   /   Strike on the pulse");
    }
    key(c,21,"A D","MOVE",Mint);key(c,171,"S","GUARD",Mint);key(c,305,"J","JAB",Mint);key(c,416,"K","BURST  /  2 BARS",Gold);key(c,663,"P","PAUSE",Mint);key(c,810,"R","RESET",Mint);
 }
