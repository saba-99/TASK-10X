#include <cmath>
#include <SFML/Graphics.hpp>
using namespace sf;
using namespace std;

struct ball {
	CircleShape shape;
	float speed;
	float x;
	float y;
};

void initi(ball& b, float radius, Color color, float posx, float posy, float spd) {
	b.shape.setRadius({ radius });
	b.shape.setFillColor(color);
	b.shape.setOrigin({ radius,radius });
	b.shape.setPosition({ posx,posy });
	b.speed = spd;
	b.x = posx;
	b.y = posy;
}
void automove(ball& b, float dt) {
	b.x += b.speed * dt;
	b.shape.setPosition({ b.x,b.y });
}
void keyuse(ball& b, float dt) {
	if (Keyboard::isKeyPressed(Keyboard::Key::Right))
		b.x += b.speed * dt;
	if (Keyboard::isKeyPressed(Keyboard::Key::Left))
		b.x -= b.speed * dt;
	if (Keyboard::isKeyPressed(Keyboard::Key::Up))
		b.y -= b.speed * dt;
	if (Keyboard::isKeyPressed(Keyboard::Key::Down))
		b.y += b.speed * dt;
	b.shape.setPosition({ b.x,b.y });
}
void drawball(ball& b, RenderWindow& window) {
	window.draw(b.shape);
}
void setcolour(ball& b, Color color) {
	b.shape.setFillColor(color);
}
void setpos(ball& b, float posx, float posy) {
	b.x = posx;
	b.y = posy;
	b.shape.setPosition({ b.x,b.y });
}
bool collison(ball& b1, ball& b2) {
	float dx = b1.x - b2.x;
	float dy = b1.y - b2.y;
	float dist = sqrt(dx * dx + dy * dy);
	return dist < b1.shape.getRadius() + b2.shape.getRadius();
}
int main() {

	RenderWindow window(VideoMode({ 800,600 }), "collison check(task 103)");
	ball circle1, circle2;
	initi(circle1, 40.f, Color::Blue, 0.f, 300.f, 200.f);
	initi(circle2, 40.f, Color::Green, 400.f, 100.f, 300.f);
	Clock clock;
	while (window.isOpen()) {
		float dt = clock.restart().asSeconds();

		while (const optional<Event> event = window.pollEvent())
		{
			if (event->is<Event::Closed>())
				window.close();
		}
		automove(circle1, dt);
		keyuse(circle2, dt);
		if (circle1.x > (float)window.getSize().x)
			setpos(circle1, 0.f, 300.f);

		if (collison(circle1, circle2)) {
			setcolour(circle1, Color::Red);
			setcolour(circle2, Color::Red);
		}
		else {
			setcolour(circle1, Color::Blue);
			setcolour(circle2, Color::Green);
		}
		window.clear();
		drawball(circle1, window);
		drawball(circle2, window);
		window.display();

	}
}