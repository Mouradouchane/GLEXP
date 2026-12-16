#pragma once

#ifndef MAIN_ENTRY_CPP
#define MAIN_ENTRY_CPP

#include "core/macros.hpp"
#include "core/window/window.hpp"

#ifdef WINDOWS
    #include "game/icon/resource.h"
#endif

#include "engine/engine.hpp"
#include "game/game.hpp"

#ifdef WINDOWS
    int APIENTRY wWinMain(
        _In_ HINSTANCE h_instance, _In_opt_ HINSTANCE h_prev_instance, _In_ LPWSTR lp_cmd_line, _In_ int n_cmd_show
    )
#else
    int main( int argc, char* argv[] )
#endif
{

    game::init();
    game::run();
    game::shutdown();

    return 0;
}

#endif