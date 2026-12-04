#pragma once
#include "pp_engine.hpp"
#include "note_container.hpp"
namespace pp {
namespace notes=opxy::platform::notes;
constexpr unsigned RecordBytes=0x53f4, SceneBytes=33, MaxSlots=16, NotesOffset=0x457c;
struct Record { alignas(4) unsigned char b[RecordBytes]; };
struct Scene { U project,generation;unsigned id; unsigned char rows[SceneBytes],links[18]; };
inline bool differs(const void* a,const void* b,unsigned bytes){
    auto* x=static_cast<const unsigned char*>(a);
    auto* y=static_cast<const unsigned char*>(b);
    for(unsigned i=0;i<bytes;++i)if(x[i]!=y[i])return true;
    return false;
}
inline bool same(const Scene&a,const Scene&b) {
    return a.project==b.project && a.generation==b.generation && a.id==b.id &&
        !differs(a.rows,b.rows,SceneBytes) && !differs(a.links,b.links,sizeof a.links);
}
struct View { Record* records; U* count; U num,den; };
inline bool scale(U tick,U num,U den,U& out) {
    if(!num || num>1024 || !den || den>1024 || tick>16*384) return false;
    U product=tick*20*num;
    out=product/den;return product%den==0;
}
inline bool encode(const Lane& l,U span,const View& v, notes::Container& output,U& steps) {
    U size;
    if(l.lost || l.count>Capacity || !scale(span,v.num,v.den,size) || !size ||
       size%480 || size>128*480)return false;
    steps=size/480;
    __builtin_memset(&output,0,sizeof output);
    unsigned count=0;
    for(unsigned i=0;i<l.count;++i){
        const auto& n=l.notes[i];
        if(!n.length)continue;
        U start,len;
        if(n.start>=span || n.length>span || !scale(n.start,v.num,v.den,start) ||
           !scale(n.length,v.num,v.den,len) || !len)return false;
        output.slots[count++].note={int(start),len,n.gate.key,n.gate.velocity,0,0};
    }
    output.count=count;output.head=count?0:-1;output.tail=int(count)-1;
    output.free=count==Capacity?-1:int(count);
    for(unsigned i=0;i<Capacity;++i){
        output.slots[i].previous=i<count?int(i)-1:-1;
        output.slots[i].next=i+1==count || i+1==Capacity?-1:int(i+1);
    }
    return true;
}
template<class Editor> struct Writer {
    Record sources[Tracks], copies[Tracks];
    notes::Container staged[Tracks];
    Scene before,after,undo_before;
    U counts[Tracks], steps[Tracks], pinned, undo_mask;
    static bool valid(const View& v,unsigned slot) {
        return v.records && v.count && *v.count<=MaxSlots && slot<*v.count;
    }
    void pin(Editor& e) {
        pinned=0;
        if(!e.scene(before))return;
        for(unsigned t=0;t<Tracks;++t){
            View v{}; const unsigned slot=before.rows[t];
            if(!e.track(t,before,v) || !valid(v,slot) || *v.count>=MaxSlots)continue;
            const auto& src=v.records[slot];
            notes::Container check;
            __builtin_memcpy(&check,src.b+NotesOffset,sizeof check);
            if(!notes::clearable(check))continue;
            counts[t]=*v.count;sources[t]=src;pinned|=1u<<t;
        }
    }
    const char* write(Editor& e,const Pass* pass,unsigned mask) {
        if(!pass)return "First pass incomplete";
        if(!mask)return "Select tracks";
        Scene now{};
        if(!e.scene(now) || !same(before,now))return "Scene changed";
        if((mask&pinned)!=mask)return "No free or eligible slot";
        View views[Tracks]{};
        bool any_notes=false;
        for(unsigned t=0;t<Tracks;++t) if(mask&(1u<<t)){
            auto& v=views[t];const unsigned slot=now.rows[t];
            if(!e.track(t,now,v) || !valid(v,slot) || *v.count!=counts[t] ||
               differs(&sources[t],v.records+slot,RecordBytes))return "Pattern changed";
            for(unsigned i=0;i<pass->lanes[t].count;++i) {
                unsigned k=pass->lanes[t].notes[i].gate.key;
                if(!e.pitch_identity(t,k))return "Track transpose active";
            }
            if(!encode(pass->lanes[t],pass->length,v,staged[t],steps[t]))return "Pass exceeds pattern format";
            if(staged[t].count)any_notes=true;
        }
        if(!any_notes)return "Selected pass is empty";
        // All error exits precede the first mutation. Targets remain hidden
        // until all copies are present and their track counts are published.
        undo_before=now;
        for(unsigned t=0;t<Tracks;++t) if(mask&(1u<<t)){
            auto& record=views[t].records[counts[t]];
            record=sources[t];record.b[0]=steps[t];record.b[0x14]&=~8u;
            // Stock stores player enable at +0x30 and the editor's player type
            // at +0x34. Bypass the generator while keeping its page and settings.
            record.b[0x30]=0;
            __builtin_memcpy(record.b+NotesOffset,&staged[t],sizeof staged[t]);
            now.rows[t]=counts[t];
        }
        e.sync_writes();
        for(unsigned t=0;t<Tracks;++t) if(mask&(1u<<t))++*views[t].count;
        e.sync_writes();
        e.publish(now.rows,mask);
        for(unsigned t=0;t<Tracks;++t)if(mask&(1u<<t))copies[t]=views[t].records[counts[t]];
        undo_mask=e.scene(after)?mask:0;pinned=0;
        return nullptr;
    }
    bool undo(Editor& e) {
        Scene now{};View views[Tracks]{};
        if(!undo_mask || !e.scene(now) || !same(now,after))return false;
        for(unsigned t=0;t<Tracks;++t)if(undo_mask&(1u<<t)){
            auto& v=views[t];const unsigned slot=now.rows[t];
            if(!e.track(t,now,v) || !valid(v,slot) || *v.count!=slot+1 ||
               e.other_ref(now,t,slot) || differs(&copies[t],v.records+slot,RecordBytes))return false;
        }
        e.publish(undo_before.rows,undo_mask);
        for(unsigned t=0;t<Tracks;++t)if(undo_mask&(1u<<t))--*views[t].count;
        pinned=undo_mask=0;return true;
    }
};
}
