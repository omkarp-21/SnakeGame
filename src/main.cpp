#include <cstdlib>
#include <ctime>

#include "core/Game.h"

int main()
{
    srand(time(0));
    Game game;
    game.run();
}