#include <SFML/Graphics.hpp>
#include <cmath>
#include <vector>

struct Body {
    sf::Vector2<double> pos;
    sf::Vector2<double> vel;
    double mass;
    sf::CircleShape shape;
};

const double G = 300.0;
const double dt = 0.0005;
const double EPS = 0.5;
const double REL_CORR = 2000.0;
const double EVENT_HORIZON = 25.0; // Black hole radius for swallowing

int main() {
    sf::ContextSettings settings;
    settings.majorVersion = 2;
    settings.minorVersion = 1;

    sf::RenderWindow window(sf::VideoMode(800, 600), "Black Hole Simulator", sf::Style::Default, settings);
    window.setFramerateLimit(60);

    std::vector<Body> bodies;

    // Central black hole
    Body blackHole;
    blackHole.mass = 50000;
    blackHole.pos = {400, 300};
    blackHole.vel = {0, 0};
    blackHole.shape = sf::CircleShape(20);
    blackHole.shape.setFillColor(sf::Color::Cyan);
    blackHole.shape.setOrigin(20, 20);
    bodies.push_back(blackHole);

    // 4 smaller orbiting bodies
    double radii[4] = {8, 6, 10, 5};
    sf::Color colors[4] = {sf::Color::Yellow, sf::Color::Green, sf::Color::Magenta, sf::Color::Red};
    sf::Vector2<double> positions[4] = {
        {400, 150}, {300, 400}, {500, 400}, {450, 200}
    };

    for (int i = 0; i < 4; ++i) {
        Body b;
        b.mass = radii[i] * 5;
        b.pos = positions[i];

        // Perpendicular velocity for initial orbit
        sf::Vector2<double> r_vec = b.pos - blackHole.pos;
        double r = std::sqrt(r_vec.x*r_vec.x + r_vec.y*r_vec.y);
        double v_circular = std::sqrt(G * blackHole.mass / r);
        b.vel = {-r_vec.y / r * v_circular, r_vec.x / r * v_circular};

        b.shape = sf::CircleShape(radii[i]);
        b.shape.setFillColor(colors[i]);
        b.shape.setOrigin(radii[i], radii[i]);

        bodies.push_back(b);
    }

    while (window.isOpen()) {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed)
                window.close();
        }

        // Compute forces
        std::vector<sf::Vector2<double>> forces(bodies.size(), {0,0});
        for (size_t i = 0; i < bodies.size(); ++i) {
            for (size_t j = 0; j < bodies.size(); ++j) {
                if (i == j) continue;
                sf::Vector2<double> r_vec = bodies[j].pos - bodies[i].pos;
                double dist2 = r_vec.x*r_vec.x + r_vec.y*r_vec.y + EPS*EPS;
                double dist = std::sqrt(dist2);
                double f = G * bodies[i].mass * bodies[j].mass / dist2;
                f *= (1.0 + REL_CORR / dist2);
                forces[i] += f * (r_vec / dist);
            }
        }

        // Update velocities and positions
        for (size_t i = 0; i < bodies.size(); ++i) {
            bodies[i].vel += forces[i] / bodies[i].mass * dt;
            bodies[i].pos += bodies[i].vel * dt;
            bodies[i].shape.setPosition(bodies[i].pos.x, bodies[i].pos.y);
        }

        // Remove bodies that fall into black hole
        for (size_t i = bodies.size() - 1; i > 0; --i) { // skip black hole at index 0
            sf::Vector2<double> r_vec = bodies[i].pos - blackHole.pos;
            double dist = std::sqrt(r_vec.x*r_vec.x + r_vec.y*r_vec.y);
            if (dist < EVENT_HORIZON) {
                bodies.erase(bodies.begin() + i); // swallowed by black hole
            }
        }

        // Render
        window.clear(sf::Color::Black);
        for (auto& body : bodies)
            window.draw(body.shape);
        window.display();
    }
}
