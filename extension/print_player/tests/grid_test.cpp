#include <opxy/print_player.hpp>
#include "pp_engine.hpp"
#include <cassert>
int main() {
    static pp::Pass src{}, result{};
    src.length=96;src.lanes[1].count=2;
    src.lanes[1].notes[0]={5,12,{48,100,0,0,100},1};
    src.lanes[1].notes[1]={81,8,{67,90,0,0,90},1};
    const auto offset=pp::grid_offset(src,2,0,1);
    assert(offset==91);
    pp::rotate_pass(src,pp::grid_offset(src,2,offset,1),result);
    assert(result.lanes[1].notes[0].start==4 && result.lanes[1].notes[1].start==24);
    assert(src.lanes[1].notes[0].start==5);
}
