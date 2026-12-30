#include "DawnSignal.h"
#if WITH_DEV_AUTOMATION_TESTS
#include "Misc/AutomationTest.h"

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FDawnSignalRulesReplay, "Arcade.DawnSignal.RulesReplay",
    EAutomationTestFlags::EditorContext | EAutomationTestFlags::ProductFilter)

bool FDawnSignalRulesReplay::RunTest(const FString& Parameters)
{
    using Studio::Game;
    using Studio::Keys;
    using Studio::Pad;
    int32 SeenCases = 0;
    bool bAllPassed = true;
    const auto VerifyStep = [&](bool bResult, const char* Label)
    {
        ++SeenCases;
        bAllPassed &= TestTrue(UTF8_TO_TCHAR(Label), bResult);
    };
    Game a;Pad p;Keys b{};
    p.next(a,b);VerifyStep(a.tick==0,"await start");
    b.enter=true;p.next(a,b);b={};b.p=true;p.next(a,b);VerifyStep(p.pause&&a.tick==0,"pause freeze");
    b={};a.x=320;a.y=420;b.j=true;
    a.step(b,{});for(int i=1;i<5;i++)a.step(b,b);
    VerifyStep(a.foe==100,"startup safe");a.step(b,b);VerifyStep(a.foe==93&&a.charge==1,"jab connects");
    for(int i=0;i<10;i++)a.step(b,b);
    VerifyStep(a.foe==93,"single strike");
    a=Game();a.x=300;a.y=400;a.wind=1;b={};b.down=true;a.step(b,{});
    VerifyStep(a.hp==100&&a.charge==4&&a.stun>0,"parry");
    a.stun=0;a.wind=1;a.guardAge=6;a.step(b,b);VerifyStep(a.hp==98,"guard chips after six");
    a=Game();b={};b.k=true;a.step(b,{});VerifyStep(!a.move,"insufficient burst charge");
    a.tick=39;a.move=16;a.y=a.x+100;a.step({},{});VerifyStep(a.foe==89&&a.beats==1,"pulse damage");
    a=Game();a.tick=3599;a.step({},{});VerifyStep(a.over&&!a.won,"timeout tie");
    a=Game();p=Pad();p.start=true;
    int ReplayBudget = 12000;
    while(!a.over && ReplayBudget-- > 0) { p.next(a,a.demo()); }
    if(!a.over) { AddError(TEXT("Replay exceeded 12000 simulation ticks")); return false; }
    VerifyStep(a.won&&a.foe<=0,"full replay win");
    b={};b.r=true;p.next(a,b);VerifyStep(!a.over&&a.tick==0&&a.hp==100,"restart");
    const bool bComplete = TestEqual(TEXT("Independent rule case count"), SeenCases, 12);
    return bAllPassed && bComplete;
}
#endif
