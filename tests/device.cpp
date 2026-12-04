#include <cassert>
#include <cstdio>
#include <cstring>
#include <vector>
#include "../native/pp_device.cpp"
namespace {
U test_us,test_ticks,active_ui,ui_depth,run_flag,track_id=2,forwards,normal_turns,project_id=40,tempo_x10=1200;
struct Packet { U kind; std::vector<u8> bytes; };
std::vector<Packet> sent;
void time_get(uint64_t* out){*out=test_us;}
void* missing_file(const char*,const char*){return nullptr;}
U queue_send(void*,U kind,const u8* b,U n,U,U,U){sent.push_back({kind,{b,b+n}});return 0;}
void draw_line(int*,int*,const U*){}
}
namespace opxy { namespace platform {
unsigned word(unsigned a){
    switch(a){case 0x840a0524:return project_id; case kTicks96:return test_ticks;case 0x0801ed38:return ui_depth;case 0x0801ed24:return active_ui?120:0;case 120:return 200;
        case 200+0x18:return 0x8c09cbf4;case kScreen:return active_ui;default:return 0;}
}
unsigned byte(unsigned a){return a==kPlaying?run_flag:a==kSelectedTrack?track_id:0;}
unsigned audio_bpm_x10(){return tempo_x10;}unsigned project_bpm_x10(){return 1200;}bool shift_held(){return false;}
void* address(unsigned a){return reinterpret_cast<void*>(uintptr_t(a));}
void* resolve(unsigned a){switch(a){
 case 0x8d5be3a0:return reinterpret_cast<void*>(&time_get);
 case 0x8fed0348:return reinterpret_cast<void*>(&missing_file);
 case 0x11a00ec0:return reinterpret_cast<void*>(&queue_send);
 case 0x8d51f97e:return reinterpret_cast<void*>(&draw_line);
 default:assert(false);return nullptr;}}
}}
void pp_stock_turn(U,const int*){++normal_turns;}
bool pp_bar_busy(const void*,unsigned){return false;}
void pp_forward(const U*){++forwards;}
bool press(unsigned key,bool on,bool eligible=true){
    U raw[4]={key,on,123,456};return pp_key(raw,eligible);
}
int main(){
    assert(!ready && !press(1,true,false));
    assert(press(1,true));test_us=999999;pp_draw();assert(!opened);
    assert(!press(1,false));assert(forwards==1);
    test_us=1000000;assert(press(1,true));test_us+=1000000;pp_draw();
    assert(opened&&!settings && !system_origin);assert(press(1,false));
    assert(!history.take() && !run_flag);
    int detents[]={0,2,0};pp_turn(0,detents);assert(scope==2 && !normal_turns);
    assert(press(17,true) && press(17,false));assert(tracks()==12);
    for(unsigned key=10;key<=13;++key)assert(press(key,true)&&press(key,false));
    assert(opened&&!settings&&!preview.playing&&scope==2&&!status);
    assert(press(6,true)&&press(6,true)&&scope==0&&press(6,false));
    assert(press(8,true)&&press(8,false)&&status);
    assert(press(9,true)&&press(9,false)&&opened);
    assert(press(7,true)&&press(7,false)&&settings);
    assert(press(9,true)&&press(9,false)&&!settings);
    assert(press(1,true));test_us+=1000000;pp_update();assert(press(1,false)&&!opened);
    pp_turn(0,detents);assert(normal_turns==1);
    active_ui=42;ui_depth=6;assert(!system_page());ui_depth=0;assert(!system_page());
    ui_depth=1;assert(press(1,true));test_us+=1000000;pp_update();
    assert(opened && settings && system_origin && press(1,false));
    assert(press(9,true)&&!opened&&press(9,false));
    for(unsigned key=6;key<=13;++key)assert(!press(key,true)&&!press(key,false));
    history.init(3,true);run_flag=1;test_ticks=0;pp_update();
    const u8 packet[]={2,53,100,0,0,0,1,0};
    assert(!pp_attack(packet,8));
    test_ticks=12;
    const u8 release[]={2,53,1};
    pp_release_queue(nullptr,0x99,release,3,0,255,255);
    test_ticks=384;run_flag=0;pp_stopped();test_ticks=0;
    const Pass* pass=history.pin();assert(pass && pass->lanes[2].notes[0].length==12);
    assert(pass->lanes[2].notes[0].release_tag==1);
    active_ui=0;opened=true;scope=0;origin=2;system_origin=false;
    tempo_x10=0;sent.clear();start_preview();
    assert(preview.playing && sent.size()==1 && sent[0].kind==0x98);
    test_us+=62500;pp_draw();
    assert(sent.size()==2 && sent[1].kind==0x99 && sent[1].bytes==std::vector<u8>({2,53,1}));
    start_preview();assert(!preview.playing && sent.back().kind==0xa7);
    physical[2][60].held=true;physical[2][60].gate={60,100,0,0,100};
    start_preview();sent.clear();start_preview();
    assert(sent.size()==2 && sent[0].kind==0x99 && sent[0].bytes[2]==1 &&
           sent[1].kind==0xa7 && sent[1].bytes==std::vector<u8>({2}));
    start_preview();sent.clear();pp_stopped();assert(!preview.playing && sent.size()==2 && sent.back().kind==0xa7);
    run_flag=1;test_ticks=0;start_preview();sent.clear();
    test_ticks=384;pp_update();
    assert(sent.size()==2 && sent[0].kind==0x99 && sent[0].bytes[2]==1 && sent[1].kind==0x98);
    close();
    assert(!preview.playing && sent.size()==4 && sent[2].kind==0x99 && sent[3].kind==0xa7);
    // Real K2 dispatch with a pinned take and running preview.
    auto& frozen=history.banks[0];
    frozen=*pass;frozen.lanes[2].notes[0].start=5;
    history.pinned=0;opened=true;settings=false;scope=0;origin=2;
    test_ticks=0;start_preview();int turn[]={0,1};
    pp_turn(1,turn);assert(preview.playing && panel_take()->lanes[2].notes[0].start==0);
    pp_turn(1,turn);assert(preview.playing && panel_take()->lanes[2].notes[0].start==24);
    assert(press(11,true) && press(11,false));
    assert(preview.playing && panel_take()==&frozen && frozen.lanes[2].notes[0].start==5);
    close();
    puts("PASS cold TEMPO hold, stopped-frame clock, final note release, M3 stop and transport stop");
    puts("PASS native input ownership, threshold, scope detents, paired releases, system preferences entry, physical packet capture");
}
