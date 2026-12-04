// Render the production panel to RGB frames with a small illustrative take.
#include "../native/pp_engine.hpp"
#include <cstdio>
#include <cstdlib>
using namespace pp;
using u8=unsigned char;
static u8 pixels[220][480][3];
void draw_line(int* a,int* b,const U* ink){
    const int y=a[1]/1024;
    for(int x=a[0]/1024;x<=b[0]/1024;++x){
        pixels[y][x][0]=u8(*ink>>16); pixels[y][x][1]=u8(*ink>>8); pixels[y][x][2]=u8(*ink);
    }
}
template<class F> F* stock(U){return reinterpret_cast<F*>(&draw_line);}
bool pending=false,opened=true,ready=true,settings=false,listen=true;
unsigned setting=3,scope=2,origin=2,selection=12;
U shift_ticks=0;
Pass raw{},rotated{};
struct {bool playing;U phase;} preview;
const char* status=nullptr;
bool playing(){return true;}
bool shift_held(){return false;}
bool system_page(){return false;}
void pp_update(){}
unsigned tracks(){return mask(scope,origin,selection);}
const Pass* panel_take(){return shift_ticks?&rotated:&raw;}
#include "../native/pp_display.inc"
int main(int argc,char** argv){
    if(argc!=4)return 2;
    const int mode=std::atoi(argv[1]),delta=std::atoi(argv[2]),cursor=std::atoi(argv[3]);
    const unsigned onsets[]={7,68,124,199,254,343};
    const unsigned pitches[]={50,55,57,62,55,59};
    raw.length=384;
    for(unsigned i=0;i<6;++i)for(unsigned t=2;t<=3;++t){
        auto& lane=raw.lanes[t];
        lane.notes[lane.count++]={onsets[i]+(t-2)*17,18,{u8(pitches[i]+(t-2)*5),96,0,0,96},0};
    }
    settings=mode==3;scope=mode==0?0:mode==1?1:2;
    if(settings)setting=delta;
    else if(delta){
        shift_ticks=grid_offset(raw,tracks(),0,delta);
        rotate_pass(raw,shift_ticks,rotated);
    }
    preview.playing=cursor>=0;preview.phase=U(cursor);
    pp_draw();
    return std::fwrite(pixels,1,sizeof pixels,stdout)==sizeof pixels?0:1;
}
