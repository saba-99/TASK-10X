#include <cmath>
#include <SFML/Graphics.hpp>
using namespace sf;
using namespace std;

const float WINDOW_W = 800.f;
const float WINDOW_H = 600.f;
const float INIT_RADIUS = 10.f;
const float GROWTH_RATE = 40.f;

struct ball {
    CircleShape shape;
    float radius;
    float x;
    float y;
};

void initi(ball& b, float radius, Color color, float posx, float posy) {
    b.radius = radius;
    b.x = posx;
    b.y = posy;
    b.shape.setRadius(radius);
    b.shape.setFillColor(color);
    b.shape.setOrigin({ radius, radius });
    b.shape.setPosition({ posx, posy });
}

void grow(ball& b, float dt) {
    b.radius += GROWTH_RATE * dt;
    b.shape.setRadius(b.radius);
    b.shape.setOrigin({ b.radius, b.radius });
}

bool collidesWithBounds(ball& b) {
    return (b.x - b.radius <= 0.f)
        || (b.x + b.radius >= WINDOW_W)
        || (b.y - b.radius <= 0.f)
        || (b.y + b.radius >= WINDOW_H);
}

void resetball(ball& b, float posx, float posy) {
    initi(b, INIT_RADIUS, b.shape.getFillColor(), posx, posy);
}

void drawball(ball& b, RenderWindow& window) {
    window.draw(b.shape);
}

int main() {
    RenderWindow window(VideoMode({ (unsigned)WINDOW_W, (unsigned)WINDOW_H }),
        "Task 102");
    window.setFramerateLimit(60);

    ball circle;
    initi(circle, INIT_RADIUS, Color::Cyan, WINDOW_W / 2.f, WINDOW_H / 2.f);

    Clock clock;

    while (window.isOpen()) {
        float dt = clock.restart().asSeconds();

        while (const optional<Event> event = window.pollEvent()) {
            if (event->is<Event::Closed>())
                window.close();

        }

        grow(circle, dt);

        if (collidesWithBounds(circle))
            resetball(circle, WINDOW_W / 2.f, WINDOW_H / 2.f);

        window.clear(Color(20, 20, 40));
        drawball(circle, window);
        window.display();
    }
}