#include <opxy/extension.hpp>
#include <opxy/print_player.hpp>

// Selecting this extension links the OS-specific capture and editor service.
namespace opxy { namespace extensions { namespace print_player {
static_assert(print_player_api == 1, "Print Player SDK service mismatch");
extern constexpr Hooks hooks = Hooks();
}}}
