#include <SFML/Graphics.hpp>
#include <cmath>
#include <vector>
#include <deque>

struct Body {
    sf::Vector2<double> pos;
    sf::Vector2<double> vel;
    double mass;
    double properTime;  // Proper time (affected by time dilation)
    sf::CircleShape shape;
    std::deque<sf::Vector2f> trail;  // Trail of previous positions
    sf::Color color;
};

// Physical constants (in simulation units)
const double c = 500.0;              // Speed of light
const double G = 300.0;              // Gravitational constant
const double dt = 0.0002;            // Time step
const int TRAIL_LENGTH = 300;        // Trail length

// Schwarzschild radius: rs = 2GM/c²
double schwarzschildRadius(double M) {
    return 2.0 * G * M / (c * c);
}

// Gravitational time dilation factor: sqrt(1 - rs/r)
double timeDilationFactor(double r, double rs) {
    if (r <= rs * 1.01) return 0.01;  // Near event horizon
    return std::sqrt(1.0 - rs / r);
}

// Post-Newtonian correction to acceleration (includes frame-dragging and perihelion precession)
sf::Vector2<double> relativisticAcceleration(
    const sf::Vector2<double>& pos,
    const sf::Vector2<double>& vel,
    const sf::Vector2<double>& centerPos,
    double M)
{
    sf::Vector2<double> r_vec = pos - centerPos;
    double r = std::sqrt(r_vec.x * r_vec.x + r_vec.y * r_vec.y);
    
    if (r < 1e-6) return {0, 0};
    
    sf::Vector2<double> r_unit = r_vec / r;
    double v2 = vel.x * vel.x + vel.y * vel.y;
    double v_r = (vel.x * r_vec.x + vel.y * r_vec.y) / r;  // Radial velocity
    
    // Newtonian term
    double a_newt = -G * M / (r * r);
    
    // Post-Newtonian corrections (1PN order)
    // These terms cause perihelion precession and other relativistic effects
    double pn_factor = 1.0 + (4.0 * G * M / (r * c * c)) - (v2 / (c * c)) + (2.0 * v_r * v_r / (c * c));
    
    // Additional term for orbit precession (Schwarzschild effect)
    double rs = schwarzschildRadius(M);
    double precession_term = 3.0 * G * M * v2 / (r * r * c * c);
    
    sf::Vector2<double> accel = r_unit * (a_newt * pn_factor - precession_term);
    
    // Tangential correction (frame dragging approximation)
    sf::Vector2<double> v_tang = vel - r_unit * v_r;
    accel += v_tang * (-4.0 * G * M * v_r / (r * r * c * c));
    
    return accel;
}

// Generate spacetime curvature grid
void drawSpacetimeCurvature(sf::RenderWindow& window, const sf::Vector2<double>& blackHolePos, double M) {
    const int gridSize = 20;
    const double spacing = 40.0;
    double rs = schwarzschildRadius(M);
    
    std::vector<sf::Vertex> lines;
    
    // Horizontal grid lines
    for (int i = 0; i <= gridSize; ++i) {
        for (int j = 0; j < gridSize; ++j) {
            double x1 = j * spacing;
            double y1 = i * spacing;
            double x2 = (j + 1) * spacing;
            double y2 = i * spacing;
            
            // Calculate curvature displacement
            sf::Vector2<double> p1(x1, y1);
            sf::Vector2<double> p2(x2, y2);
            
            double r1 = std::sqrt(std::pow(p1.x - blackHolePos.x, 2) + std::pow(p1.y - blackHolePos.y, 2));
            double r2 = std::sqrt(std::pow(p2.x - blackHolePos.x, 2) + std::pow(p2.y - blackHolePos.y, 2));
            
            // Curvature effect (stronger near black hole)
            double curve1 = 30.0 * rs / (r1 + rs * 0.5);
            double curve2 = 30.0 * rs / (r2 + rs * 0.5);
            
            sf::Vector2<double> dir1 = (p1 - blackHolePos) / (r1 + 1e-6);
            sf::Vector2<double> dir2 = (p2 - blackHolePos) / (r2 + 1e-6);
            
            p1 -= dir1 * curve1;
            p2 -= dir2 * curve2;
            
            // Color based on distance (redder = more curved)
            uint8_t intensity1 = std::min(255.0, 30.0 + 225.0 * std::exp(-r1 / 100.0));
            uint8_t intensity2 = std::min(255.0, 30.0 + 225.0 * std::exp(-r2 / 100.0));
            
            lines.emplace_back(sf::Vector2f(p1.x, p1.y), sf::Color(intensity1, intensity1 / 3, intensity1 / 3, 80));
            lines.emplace_back(sf::Vector2f(p2.x, p2.y), sf::Color(intensity2, intensity2 / 3, intensity2 / 3, 80));
        }
    }
    
    // Vertical grid lines
    for (int j = 0; j <= gridSize; ++j) {
        for (int i = 0; i < gridSize; ++i) {
            double x1 = j * spacing;
            double y1 = i * spacing;
            double x2 = j * spacing;
            double y2 = (i + 1) * spacing;
            
            sf::Vector2<double> p1(x1, y1);
            sf::Vector2<double> p2(x2, y2);
            
            double r1 = std::sqrt(std::pow(p1.x - blackHolePos.x, 2) + std::pow(p1.y - blackHolePos.y, 2));
            double r2 = std::sqrt(std::pow(p2.x - blackHolePos.x, 2) + std::pow(p2.y - blackHolePos.y, 2));
            
            double curve1 = 30.0 * rs / (r1 + rs * 0.5);
            double curve2 = 30.0 * rs / (r2 + rs * 0.5);
            
            sf::Vector2<double> dir1 = (p1 - blackHolePos) / (r1 + 1e-6);
            sf::Vector2<double> dir2 = (p2 - blackHolePos) / (r2 + 1e-6);
            
            p1 -= dir1 * curve1;
            p2 -= dir2 * curve2;
            
            uint8_t intensity1 = std::min(255.0, 30.0 + 225.0 * std::exp(-r1 / 100.0));
            uint8_t intensity2 = std::min(255.0, 30.0 + 225.0 * std::exp(-r2 / 100.0));
            
            lines.emplace_back(sf::Vector2f(p1.x, p1.y), sf::Color(intensity1, intensity1 / 3, intensity1 / 3, 80));
            lines.emplace_back(sf::Vector2f(p2.x, p2.y), sf::Color(intensity2, intensity2 / 3, intensity2 / 3, 80));
        }
    }
    
    window.draw(&lines[0], lines.size(), sf::Lines);
}

int main() {
    sf::ContextSettings settings;
    settings.majorVersion = 2;
    settings.minorVersion = 1;
    settings.antialiasingLevel = 8;

    sf::RenderWindow window(sf::VideoMode(800, 600), "Relativistic Black Hole Simulator", sf::Style::Default, settings);
    window.setFramerateLimit(60);

    std::vector<Body> bodies;

    // Central black hole
    Body blackHole;
    blackHole.mass = 50000;
    blackHole.pos = {400, 300};
    blackHole.vel = {0, 0};
    blackHole.properTime = 0;
    blackHole.shape = sf::CircleShape(20);
    blackHole.color = sf::Color(0, 255, 255);
    blackHole.shape.setFillColor(blackHole.color);
    blackHole.shape.setOrigin(20, 20);
    bodies.push_back(blackHole);

    double rs = schwarzschildRadius(blackHole.mass);
    
    // Event horizon visualization
    sf::CircleShape eventHorizon(rs);
    eventHorizon.setOrigin(rs, rs);
    eventHorizon.setPosition(blackHole.pos.x, blackHole.pos.y);
    eventHorizon.setFillColor(sf::Color(0, 0, 0, 200));
    eventHorizon.setOutlineColor(sf::Color(255, 100, 0, 150));
    eventHorizon.setOutlineThickness(2);
    
    // Photon sphere (1.5 * rs)
    sf::CircleShape photonSphere(1.5 * rs);
    photonSphere.setOrigin(1.5 * rs, 1.5 * rs);
    photonSphere.setPosition(blackHole.pos.x, blackHole.pos.y);
    photonSphere.setFillColor(sf::Color::Transparent);
    photonSphere.setOutlineColor(sf::Color(255, 255, 0, 80));
    photonSphere.setOutlineThickness(1);
    
    // Innermost stable circular orbit (3 * rs for Schwarzschild)
    sf::CircleShape isco(3.0 * rs);
    isco.setOrigin(3.0 * rs, 3.0 * rs);
    isco.setPosition(blackHole.pos.x, blackHole.pos.y);
    isco.setFillColor(sf::Color::Transparent);
    isco.setOutlineColor(sf::Color(100, 150, 255, 60));
    isco.setOutlineThickness(1);

    // Create orbiting bodies with various initial conditions
    struct BodyConfig {
        double radius;
        sf::Vector2<double> pos;
        sf::Color color;
        double velocityFactor;  // Multiplier for orbital velocity
    };
    
    BodyConfig configs[] = {
        {8, {400, 150}, sf::Color::Yellow, 0.95},      // Slightly elliptical
        {6, {300, 400}, sf::Color::Green, 1.0},        // Circular
        {10, {500, 400}, sf::Color::Magenta, 1.05},    // Slightly fast (precesses more)
        {5, {450, 200}, sf::Color::Red, 0.90}          // More elliptical
    };

    for (const auto& config : configs) {
        Body b;
        b.mass = config.radius * 5;
        b.pos = config.pos;
        b.properTime = 0;
        b.color = config.color;

        // Calculate relativistic orbital velocity
        sf::Vector2<double> r_vec = b.pos - blackHole.pos;
        double r = std::sqrt(r_vec.x * r_vec.x + r_vec.y * r_vec.y);
        
        // Newtonian circular velocity with relativistic correction
        double v_circ = std::sqrt(G * blackHole.mass / r);
        v_circ *= config.velocityFactor;
        
        // Perpendicular direction
        b.vel = {-r_vec.y / r * v_circ, r_vec.x / r * v_circ};

        b.shape = sf::CircleShape(config.radius);
        b.shape.setFillColor(config.color);
        b.shape.setOrigin(config.radius, config.radius);

        bodies.push_back(b);
    }

    sf::Font font;
    sf::Text infoText;
    // Try to load a font (optional)
    if (font.loadFromFile("/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf")) {
        infoText.setFont(font);
        infoText.setCharacterSize(14);
        infoText.setFillColor(sf::Color::White);
        infoText.setPosition(10, 10);
    }

    while (window.isOpen()) {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed)
                window.close();
        }

        // Physics update - use RK4 integration for better accuracy
        for (size_t i = 1; i < bodies.size(); ++i) {  // Skip black hole
            sf::Vector2<double> r_vec = bodies[i].pos - blackHole.pos;
            double r = std::sqrt(r_vec.x * r_vec.x + r_vec.y * r_vec.y);
            
            // Time dilation
            double dilationFactor = timeDilationFactor(r, rs);
            double dt_proper = dt * dilationFactor;
            bodies[i].properTime += dt_proper;
            
            // Check if beyond event horizon
            if (r <= rs * 1.05) {
                bodies.erase(bodies.begin() + i);
                --i;
                continue;
            }
            
            // Runge-Kutta 4th order integration for smooth orbits
            auto accel = [&](const sf::Vector2<double>& p, const sf::Vector2<double>& v) {
                return relativisticAcceleration(p, v, blackHole.pos, blackHole.mass);
            };
            
            sf::Vector2<double> p0 = bodies[i].pos;
            sf::Vector2<double> v0 = bodies[i].vel;
            
            sf::Vector2<double> k1v = accel(p0, v0);
            sf::Vector2<double> k1p = v0;
            
            sf::Vector2<double> k2v = accel(p0 + k1p * (dt * 0.5), v0 + k1v * (dt * 0.5));
            sf::Vector2<double> k2p = v0 + k1v * (dt * 0.5);
            
            sf::Vector2<double> k3v = accel(p0 + k2p * (dt * 0.5), v0 + k2v * (dt * 0.5));
            sf::Vector2<double> k3p = v0 + k2v * (dt * 0.5);
            
            sf::Vector2<double> k4v = accel(p0 + k3p * dt, v0 + k3v * dt);
            sf::Vector2<double> k4p = v0 + k3v * dt;
            
            bodies[i].vel += (k1v + k2v * 2.0 + k3v * 2.0 + k4v) * (dt / 6.0);
            bodies[i].pos += (k1p + k2p * 2.0 + k3p * 2.0 + k4p) * (dt / 6.0);
            
            // Update trail
            bodies[i].trail.push_front(sf::Vector2f(bodies[i].pos.x, bodies[i].pos.y));
            if (bodies[i].trail.size() > TRAIL_LENGTH) {
                bodies[i].trail.pop_back();
            }
            
            bodies[i].shape.setPosition(bodies[i].pos.x, bodies[i].pos.y);
        }

        // Render
        window.clear(sf::Color(5, 5, 15));
        
        // Draw spacetime curvature grid
        drawSpacetimeCurvature(window, blackHole.pos, blackHole.mass);
        
        // Draw reference circles
        window.draw(isco);
        window.draw(photonSphere);
        window.draw(eventHorizon);
        
        // Draw trails
        for (size_t i = 1; i < bodies.size(); ++i) {
            if (bodies[i].trail.size() > 1) {
                std::vector<sf::Vertex> trailVertices;
                for (size_t j = 0; j < bodies[i].trail.size(); ++j) {
                    float alpha = 255.0f * (1.0f - static_cast<float>(j) / TRAIL_LENGTH);
                    sf::Color trailColor = bodies[i].color;
                    trailColor.a = static_cast<uint8_t>(alpha);
                    trailVertices.emplace_back(bodies[i].trail[j], trailColor);
                }
                window.draw(&trailVertices[0], trailVertices.size(), sf::LineStrip);
            }
        }
        
        // Draw bodies
        for (auto& body : bodies) {
            window.draw(body.shape);
        }
        
        // Draw info text
        if (infoText.getFont()) {
            std::string info = "Relativistic Black Hole Simulation\n";
            info += "Orange: Event Horizon (rs = " + std::to_string(static_cast<int>(rs)) + ")\n";
            info += "Yellow: Photon Sphere (1.5rs)\n";
            info += "Blue: ISCO (3rs)\n";
            info += "Bodies: " + std::to_string(bodies.size() - 1);
            infoText.setString(info);
            window.draw(infoText);
        }
        
        window.display();
    }

    return 0;
}
