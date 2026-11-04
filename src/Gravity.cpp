#include <SFML/Graphics.hpp>
#include <set>
#include <cmath>
#include <iostream>
#include <ctime>

const char author[] = "Keltmaldan";
const long double G = 6.674; //6.674e-11;
const long double PI = 3.14159265358979323846;
const sf::VideoMode DESKTOP = sf::VideoMode::getDesktopMode();
const unsigned int LENGHT = DESKTOP.size.x;
const unsigned int WIDTH = DESKTOP.size.y;
const float SIZEFACTOR = 0.1f;
const bool ASK4NMBER = 1;
const bool COLLISION = 1;
const bool GROWONCOLLISION = 0;

float zoom = 1.f;
//std::set<int, std::greater<int>> rank;

int getPlanetSize() {
    int prob = std::rand() % 101;
    return prob >= 80 ? 2 : 1;
}
std::set<sf::Sprite*> planetList;
class Planet : public sf::Sprite {
    public :
        int size;
        long double m, x, y, vx = 0, vy = 0;
        bool isSun;
        Planet(int sz, const sf::Texture &t, long double m_, long double x_, long double y_, bool is_sun = 0) :
            size(sz), sf::Sprite(t), m(m_), x(x_), y(y_), isSun(is_sun) {
            constructor(sz, t, m_, x_, y_, is_sun);
        }
        Planet(const sf::Texture &t, long double x_, long double y_) : sf::Sprite(t), x(x_), y(y_) {
            int sz = getPlanetSize();
            size = sz;
            m = sz * 1e-4;
            isSun = 0;
            constructor(sz, t, sz * 1e-4, x_, y_, 0);
        }
        void tick() {
            Planet* collideWith = nullptr;
            float fsize = static_cast<float>(size) * SIZEFACTOR * zoom;
            setScale(sf::Vector2f(fsize, fsize));
            for (sf::Sprite* s : planetList) {
                Planet* o = static_cast<Planet*>(s);
                if (o == this)
                    continue;
                long double dx = o -> x - x;
                long double dy = o -> y - y;
                long double d = std::sqrt(dx * dx + dy * dy);
                if (COLLISION && d <= std::max(size, o -> size) * 3.2f * SIZEFACTOR) {
                    collideWith = o;
                    continue;
                }
                long double a = G * o -> m / (d * d);
                long double ax = a * dx / d;
                long double ay = a * dy / d;
                vx += ax;
                vy += ay;
            }
            x += vx;
            y += vy;
            setPosition(sf::Vector2f(
                static_cast<float>(x * zoom + LENGHT / 2),
                static_cast<float>(y * zoom + WIDTH / 2)
            ));
            if (collideWith != nullptr) {
                if (m >= collideWith -> m)
                    collide(collideWith);
                else collideWith -> collide(this);
            }
        }
    private :
        sf::Color color;
        void collide(Planet* o) {
            if (GROWONCOLLISION) {
                m += o -> m;
                size += o -> size;
            }
            planetList.erase(o);
        }
        void constructor(int sz, const sf::Texture &t, long double m_, long double x_, long double y_, bool is_sun) {
            setTexture(t, 1);
            sf::Vector2f size = static_cast<sf::Vector2f>(t.getSize());
            setOrigin(sf::Vector2f(
                size.x / 2,
                size.y / 2
            ));
            if (is_sun)
                color = sf::Color::Yellow;
            else {
                uint8_t r = std::rand() % 255;
                uint8_t g = std::rand() % 255;
                uint8_t b = std::rand() % 255;
                color = sf::Color(r, g, b, 255);
            }
            setColor(color);
            planetList.insert(this);
        }
};

int main() {
    int qtny = 100;
    if (ASK4NMBER) {
        std::cout << "Enter the number of planets\n";
        std::cin >> qtny;
    }
    sf::RenderWindow window(sf::VideoMode({LENGHT, WIDTH}), "Planets");
    sf::Texture texture("img.png");
    bool paused = 0;
    Planet sun(10, texture, 1, 0, 0, 1);
    for (long double t = 0; t <= 2 * PI; t += 2 * PI / (qtny-1)) {

        long double d = std::rand() % 500 + 75;
        std::srand(std::rand() + static_cast<int>(std::time(0)));

        Planet* planet = new Planet(
            texture,
            d * std::cos(t),
            d * std::sin(t)
        );

        long double v = std::sqrt(G * sun.m / d);

        planet->vx = -v * std::sin(t);
        planet->vy =  v * std::cos(t);
    }
    window.setFramerateLimit(30);
    while (window.isOpen())
    {
        while (std::optional<sf::Event> event = window.pollEvent())
        {
            if (event->is<sf::Event::Closed>())
                window.close();

            if (event->is<sf::Event::KeyPressed>())
                paused = !paused;

            if (const auto* wheel = event->getIf<sf::Event::MouseWheelScrolled>()) {
                if (wheel -> delta > 0)
                    zoom *= 1.1f;
                else
                    zoom /= 1.1f;
            }
        }
        if (paused)
            continue;
        window.clear();
        //rank.clear();
        for (sf::Sprite* s : planetList) {
            Planet* o = static_cast<Planet*>(s);
            o -> tick();
            window.draw(*s);
            /*if (rank.size() < 10 || *rank.rbegin() < o -> size) {
                rank.insert(o -> size);
                if (rank.size() >= 10)
                    rank.extract(*rank.begin());
            }*/
        }
        /*for (int i : rank) {
            std::cout << i << std::endl;
        }*/
        window.display();
    }
}