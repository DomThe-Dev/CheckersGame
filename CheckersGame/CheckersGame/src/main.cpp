#include <SFML/Graphics.hpp>
#include "core/Game.h"

int main()
{
    Game game(800, 800);
    game.Load();

    while (game.GetWindow().isOpen())
    {
        game.HandleInput();
        game.Update();
        game.Render();
    }
}