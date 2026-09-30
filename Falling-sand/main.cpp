#include <iostream>
#include <SFML/Graphics.hpp>

//0 = empty
//1 = sand
//2 = water
//3 = stone
int main()
{
    sf::RenderWindow window(sf::VideoMode({ 800,600 }), "Falling Sand");
    
    

    

    while (window.isOpen()) 
    {
        while (const std::optional event = window.pollEvent())
        {
            if (event->is<sf::Event::Closed>())
            {
                window.close();
            }
        }
    }



    return 0;
}
