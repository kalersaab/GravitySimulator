# Quick Start Guide

## Run the Simulation

```bash
cd /home/kaler/CLionProjects/GravitySimulator
./build/GravitySimulator
```

## What You'll See

### Visual Elements

🔵 **Cyan Circle (Center)** - The Black Hole
- Mass: 50,000 units
- Creates strong spacetime curvature

🟠 **Orange Circle** - Event Horizon
- Schwarzschild radius: rs = 2GM/c²
- Point of no return!

🟡 **Yellow Circle** - Photon Sphere
- 1.5 × Schwarzschild radius
- Where light can orbit (unstable)

🔵 **Blue Circle** - ISCO
- 3 × Schwarzschild radius
- Innermost Stable Circular Orbit
- Inside this: orbits become unstable!

🎨 **Colored Bodies** - Orbiting Objects
- Yellow, Green, Magenta, Red
- Each has different orbital characteristics
- Leave fading trails showing their path

🕸️ **Red Grid** - Spacetime Curvature
- Bends toward the black hole
- Visualizes how mass warps spacetime
- Brighter = stronger curvature

### On-Screen Info
Top-left corner displays:
- Simulation title
- Event horizon radius
- Photon sphere radius
- ISCO radius
- Number of active bodies

## What to Watch For

### 1. **Perihelion Precession** ⭐
The magenta and red bodies have elliptical orbits that slowly **rotate**!
- This is the same effect Einstein predicted for Mercury
- Caused by spacetime curvature
- NOT present in Newtonian gravity

### 2. **Orbital Trails**
Watch the fading colored trails:
- They form rosette patterns (not closed ellipses)
- This is relativistic precession in action
- Different from Newtonian orbits

### 3. **Spacetime Grid**
The curved red grid shows Einstein's geometric view:
- "Mass tells spacetime how to curve"
- "Curved spacetime tells matter how to move"
- Grid warps more near the black hole

### 4. **Event Horizon**
If a body gets too close:
- It crosses the orange circle
- Gets removed from simulation
- Representing falling into the black hole

### 5. **ISCO Instability**
Bodies inside the blue circle (ISCO):
- Cannot maintain stable circular orbits
- Will spiral inward
- Pure relativistic effect!

## Technical Details

### Physics
- **Theory**: General Relativity (Post-Newtonian approximation)
- **Integration**: Runge-Kutta 4th order
- **Time Step**: 0.0002 simulation units
- **Frame Rate**: 60 FPS

### Key Constants
- Speed of light: c = 500
- Gravitational constant: G = 300
- Black hole mass: M = 50,000

### Calculation
- Schwarzschild radius: rs = 2GM/c² = 0.24 units
- ISCO: 3rs = 0.72 units
- Photon sphere: 1.5rs = 0.36 units

## Performance

- The simulation runs at 60 FPS
- Orbital calculations use relativistic corrections
- RK4 integration ensures accuracy
- Grid rendering shows ~400 curved line segments

## Close the Simulation

- Press **ESC** or click the **X** button

## Rebuild After Changes

If you modify the code:
```bash
cd build
make
```

Or from scratch:
```bash
rm -rf build
mkdir build
cd build
cmake ..
make
```

## Next Steps

1. **Read**: `README.md` for detailed physics explanation
2. **Compare**: `RELATIVITY_FEATURES.md` to see what changed from Newtonian physics
3. **Modify**: Adjust constants in `main.cpp` to experiment:
   - Change black hole mass
   - Adjust speed of light
   - Modify initial orbital velocities

## Enjoy the Simulation! 🚀🌌

You're watching Einstein's universe in action!
