#include <SFML/Graphics.hpp>
using namespace sf;
using namespace std;

int main()
{

    RenderWindow window(VideoMode({ 600, 600 }), "Task 101");

    float radius = 50.0f;
    CircleShape circle(radius);

    circle.setFillColor(Color::Red);

    // Set origin to center
    circle.setOrigin({ radius, radius });

    // Set position using Vector2f
    circle.setPosition({ 300.0f, 300.0f });

    while (window.isOpen())
    {
        while (const optional event = window.pollEvent())
        {
            if (event->is<Event::Closed>())
                window.close();
        }

        window.clear();
        window.draw(circle);
        window.display();
    }

    return 0;
}