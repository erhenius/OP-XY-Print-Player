#include "pp_writer.hpp"
#include <cassert>
#include <cstdio>
#include <initializer_list>
using namespace pp;
namespace {
struct Editor {
    Scene live{};
    Record records[8][16]{};
    unsigned counts[8]{},publishes=0;
    bool shared=false;
    void sync_writes() {}
    void init(){
        live.project=5;
        for(unsigned t=0;t<8;++t){
            counts[t]=1;auto& r=records[t][0];
            __builtin_memset(r.b,0xab,RecordBytes);r.b[0]=16;
            r.b[0x30]=1;
            const U type=t==2?2:6;
            __builtin_memcpy(r.b+0x34,&type,sizeof type);
            Lane empty{};notes::Container c;U steps;
            assert(encode(empty,384,{nullptr,nullptr,1,1},c,steps));
            __builtin_memcpy(r.b+NotesOffset,&c,sizeof c);
        }
    }
    bool scene(Scene& s){s=live;return true;}
    bool track(unsigned t,const Scene&,View& v){v={records[t],counts+t,1,1};return true;}
    bool pitch_identity(unsigned,unsigned){return true;}
    bool other_ref(const Scene&,unsigned,unsigned){return shared;}
    void publish(const unsigned char* rows,unsigned mask){
        for(unsigned t=0;t<8;++t)if(mask&(1u<<t))assert(rows[t]<counts[t]);
        __builtin_memcpy(live.rows,rows,33);++publishes;
    }
};
Editor e;
History h;
Writer<Editor> writer;
struct Audio{
    unsigned starts=0,stops=0;
    void on(unsigned,Gate){++starts;}
    void off(unsigned,unsigned,unsigned){++stops;}
};
}
int main(){
    static_assert(sizeof(writer)<20000, "Pattern snapshots must stay compact");
    Record fixture{};
    for(unsigned i=0;i<RecordBytes;++i)fixture.b[i]=i%251;
    Stamp stamp;
    stamp.capture(fixture);
    const U expected[]={0x5559b6edu,0x50c1e5e2u,0x723e570du,0x3d36ffb4u,0xab635f95u,0xb4ee7701u,0x43eb7009u,0x5f68bdfdu};
    assert(!differs(stamp.h,expected,32) && stamp.matches(fixture));
    for(unsigned index: {0u,63u,64u,NotesOffset,RecordBytes-1}){
        fixture.b[index]^=1;assert(!stamp.matches(fixture));fixture.b[index]^=1;
    }
    // The earliest selected onset anchors both tracks, including chords and
    // off-grid notes. A wrapped tail remains a single stock note.
    static Pass groove{},moved{};
    groove.length=96;groove.valid=true;
    groove.lanes[1].count=3;
    groove.lanes[1].notes[0]={9,18,{60,88,0,0,88},1};
    groove.lanes[1].notes[1]={9,32,{64,72,0,0,72},0};
    groove.lanes[1].notes[2]={77,8,{67,96,0,0,96},0};
    groove.lanes[2].count=1;groove.lanes[2].notes[0]={5,12,{48,100,0,0,100},1};
    assert(grid_offset(groove,6,0,1)==91 && grid_offset(groove,2,0,1)==87);
    assert(grid_offset(groove,6,91,-1)==67 && grid_offset(groove,6,91,5)==19);
    assert(grid_offset(groove,0,19,-1)==19);
    rotate_pass(groove,19,moved);
    const Lane& rotated=moved.lanes[1];
    assert(rotated.notes[0].start==0 && rotated.notes[0].gate.key==67);
    assert(rotated.notes[1].start==28 && rotated.notes[2].start==28);
    assert(moved.lanes[2].notes[0].start==24 && groove.lanes[2].notes[0].start==5);
    rotate_pass(groove,67,moved);
    assert(moved.lanes[2].notes[0].start==72);
    notes::Container encoded; U steps;
    assert(encode(moved.lanes[1],moved.length,{nullptr,nullptr,1,1},encoded,steps));
    assert(steps==4 && encoded.count==3 && encoded.slots[2].note.position==76*20 &&
           encoded.slots[2].note.length==32*20 && encoded.slots[2].note.pitch==64);
    Audition<Audio> wrapped{}; Audio playback;
    wrapped.start(playback,2);wrapped.update(playback,moved,76);wrapped.update(playback,moved,96);
    assert(wrapped.active[1][64] && !wrapped.active[1][60]);
    wrapped.update(playback,moved,108);assert(!wrapped.active[1][64] && playback.starts==playback.stops);
    wrapped.start(playback,2);wrapped.update(playback,moved,0);
    assert(wrapped.active[1][64]);wrapped.stop(playback);assert(playback.starts==playback.stops);
    h.init(3,true);e.init();
    for(unsigned bar=0;bar<3;++bar){
        const unsigned char keys[]={53,60,65,72};
        for(unsigned n=0;n<5;++n){
            U at=bar*384+n*24;
            h.clock(at,true);
            if(n<4)h.attack(2,{keys[n],100,0,0,100});
            if(n)h.attack(3,{keys[n-1],100,0,0,100});
            h.clock(at+12,true);
            if(n<4)h.release(2,keys[n]);
            if(n)h.release(3,keys[n-1]);
        }
    }
    const auto* pass=h.pin();assert(pass && pass->start==384 && pass->lanes[2].count==4);
    writer.pin(e);
    h.clock(2304,true);assert(h.take()==pass && pass->start==384);
    ++e.records[3][0].b[400];assert(writer.write(e,pass,12));assert(e.counts[2]==1 && e.publishes==0);
    writer.pin(e);e.counts[3]=16;assert(writer.write(e,pass,12));assert(e.counts[2]==1 && e.publishes==0);
    e.counts[3]=1;writer.pin(e);
    assert(!writer.write(e,pass,12));
    for(unsigned t=2;t<=3;++t){
        notes::Container c;__builtin_memcpy(&c,e.records[t][1].b+NotesOffset,sizeof c);
        bool used[120];assert(notes::valid(c,used) && c.count==4);
        for(unsigned i=0;i<4;++i){
            assert(c.slots[i].note.position==int((i+t-2)*480));
            assert(c.slots[i].note.length==240 && c.slots[i].note.velocity==100);
        }
        const auto& source=e.records[t][0];
        const auto& printed=e.records[t][1];
        assert(source.b[0x30]==1 && printed.b[0x30]==0);
        assert(!__builtin_memcmp(printed.b+0x34,source.b+0x34,NotesOffset-0x34));
        assert(printed.b[0x34]==(t==2?2:6));
        assert(e.records[t][1].b[400]==e.records[t][0].b[400]);
    }
    e.shared=true;assert(!writer.undo(e));e.shared=false;
    ++e.records[2][1].b[313];assert(!writer.undo(e));--e.records[2][1].b[313];
    assert(writer.undo(e) && e.counts[2]==1 && e.counts[3]==1 && e.publishes==2);
    Audio audio;Audition<Audio> player{};player.start(audio,12);
    for(U t=0;t<384;++t)player.update(audio,*pass,t);
    player.stop(audio);assert(audio.starts==8 && audio.stops==8);
    h.init(3,true);h.clock(0,true);h.attack(0,{48,100,0,0,100});h.clock(384,true);
    h.release(0,48);h.clock(768,false);auto* p=h.pin();assert(p && p->lanes[0].notes[0].length==0);
    h.init(3,true);h.clock(0,true);for(unsigned i=0;i<121;++i){
        h.attack(4,{60,100,0,0,100});h.clock(i+1,true);h.release(4,60);}
    h.clock(384,false);p=h.pin();assert(p && p->lanes[4].lost);
    writer.pin(e);assert(writer.write(e,p,17));assert(e.publishes==2);
    std::puts("PASS T3/T4 delayed phrase, note lengths and velocity, frozen bar, two-track print, unchanged originals, group undo, full/edited pattern refusal, carry and overflow");
}
