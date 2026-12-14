#pragma once
#include <opxy/types.hpp>
#include <stdint.h>
namespace opxy { namespace platform {
constexpr unsigned kScreen=100,kPlaying=104,kTicks96=108,kSelectedTrack=112;
unsigned word(unsigned);unsigned byte(unsigned);unsigned audio_bpm_x10();bool shift_held();
unsigned project_bpm_x10();
void* resolve(unsigned);void* address(unsigned);
template<class F> F* stock(unsigned a){return reinterpret_cast<F*>(resolve(a));}
template<class F,unsigned A> F* stock_whole(){return stock<F>(A);}
template<class T> T* at(unsigned a){return static_cast<T*>(address(a));}
}}
