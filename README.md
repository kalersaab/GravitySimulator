# Relativistic Black Hole Simulator

A gravity simulator that incorporates **General Relativity** effects to accurately model spacetime curvature around a black hole.

## Features

### 🌌 General Relativity Physics

1. **Post-Newtonian Corrections (1PN)**
   - Implements first-order relativistic corrections to Newtonian gravity
   - Includes velocity-dependent and position-dependent terms
   - Accurately models **perihelion precession** (similar to Mercury's orbit around the Sun)

2. **Schwarzschild Geodesics**
   - Uses equations derived from Schwarzschild metric
   - Proper relativistic orbital mechanics near massive objects
   - Speed of light constraint: `c = 500` (simulation units)

3. **Gravitational Time Dilation**
   - Objects closer to the black hole experience slower proper time
   - Formula: `t' = t * sqrt(1 - rs/r)` where `rs` is the Schwarzschild radius
   - Near the event horizon, time nearly stops

4. **Frame Dragging Approximation**
   - Tangential velocity corrections due to spacetime rotation
   - Models the dragging of inertial frames around rotating masses

### 🎨 Visual Features

1. **Spacetime Curvature Grid**
   - Red curved grid showing spacetime warping
   - Grid lines bend toward the black hole, visualizing Einstein's geometric interpretation
   - Color intensity increases near the event horizon

2. **Important Radii Visualization**
   - **Event Horizon (Orange)**: `rs = 2GM/c²` - Point of no return
   - **Photon Sphere (Yellow)**: `1.5rs` - Unstable orbit for light
   - **ISCO (Blue)**: `3rs` - Innermost Stable Circular Orbit

3. **Orbital Trails**
   - Fading trails show the history of each body's motion
   - Observe perihelion precession as orbits slowly rotate
   - Different colors for different bodies

4. **Real-time Information Display**
   - Shows Schwarzschild radius and orbital reference circles
   - Active body count

### ⚙️ Physics Implementation

#### Runge-Kutta 4th Order Integration
Uses RK4 for numerical stability and accuracy in solving geodesic equations:
```
k1 = f(t, y)
k2 = f(t + dt/2, y + k1*dt/2)
k3 = f(t + dt/2, y + k2*dt/2)
k4 = f(t + dt, y + k3*dt)
y_next = y + (k1 + 2k2 + 2k3 + k4) * dt/6
```

#### Relativistic Acceleration Formula
```cpp
a = a_newtonian * [1 + 4GM/(rc²) - v²/c² + 2v_r²/c²] - 3GMv²/(r²c²) + tangential_corrections
```

Where:
- `a_newtonian = -GM/r²` (Newtonian gravity)
- `v²` = velocity squared
- `v_r` = radial velocity component
- Tangential corrections model frame dragging

## Building and Running

### Requirements
- C++20 compiler (g++ 11.4+ or clang++)
- SFML 2.5+ (graphics, window, system)
- CMake 3.16+

### Build Instructions
```bash
mkdir -p build
cd build
cmake ..
make
./GravitySimulator
```

## Physics Parameters

| Constant | Value | Description |
|----------|-------|-------------|
| `G` | 300.0 | Gravitational constant |
| `c` | 500.0 | Speed of light |
| `dt` | 0.0002 | Integration time step |
| `M_blackhole` | 50000 | Black hole mass |

## Observable Phenomena

1. **Perihelion Precession**: Watch the elliptical orbits slowly rotate - the same effect that confirmed General Relativity with Mercury
2. **Orbital Decay**: Bodies spiral inward when close to ISCO due to relativistic instabilities
3. **Time Dilation**: Objects move slower in their proper time near the event horizon
4. **Spacetime Warping**: Visual grid shows how mass curves spacetime geometry

## Controls

- **Close Window**: ESC or click X

## Theory Behind the Simulation

### Einstein's Field Equations
The simulation approximates solutions to:
```
G_μν = (8πG/c⁴) T_μν
```

For a Schwarzschild (non-rotating) black hole, this gives the metric:
```
ds² = -(1 - rs/r)c²dt² + (1 - rs/r)⁻¹dr² + r²dΩ²
```

### Schwarzschild Radius
```
rs = 2GM/c²
```

Objects crossing this radius cannot escape, creating the event horizon.

### Post-Newtonian Expansion
The simulation uses the **1PN approximation** - a Taylor expansion of GR in powers of `v/c` and `GM/(rc²)`, valid for:
- Weak gravitational fields: `rs/r << 1`
- Low velocities: `v/c << 1`

This is sufficient to capture:
- Orbital precession
- Light deflection effects
- Gravitational time dilation
- Frame dragging (to first order)

## References

- Einstein, A. (1915). "The Field Equations of Gravitation"
- Schwarzschild, K. (1916). "On the Gravitational Field of a Mass Point"
- Will, C. M. (1993). "Theory and Experiment in Gravitational Physics"
- Misner, Thorne, Wheeler (1973). "Gravitation"

## License

Educational/Research Use
