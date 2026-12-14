# Passive Suspension Modeling – Quarter-Car & Half-Car

Mathematical modeling and simulation of a **passive vehicle suspension** with a quarter-car and a half-car model, using Newton's laws, transfer functions, state-space representation, MATLAB and Simulink.

The project studies how the vertical position and the pitch of a car body respond to changes in road height, such as driving over a speed bump.

![Quarter-car suspension model](photos/quarter-car-suspension-cover.png)

---

## Project Overview

Developed for the course **Modelación y Automatización** at **Tecnológico de Monterrey** (July–August 2025) by a team of three.

A passive suspension uses springs and dampers with fixed stiffness and damping constants that do not adapt to the road. Two models were built to analyze it:

* **Quarter-car model (2 DOF):** one corner of the car, with the sprung mass (body), the unsprung mass (wheel), the suspension spring and damper, and the tire modeled as a spring. It is a SISO system: road height in, body position out.
* **Half-car model:** front and rear suspension, which adds the pitch angle of the car body and two unsprung masses. Because it has several inputs and outputs, it was represented in state space.

**My role:** team leader. I was mainly responsible for the mathematical modeling, the state-space representation and the simulation in MATLAB/Simulink.

---

## Project Objectives

* Model a passive suspension as a mass–spring–damper system.
* Derive the differential equations with Newton's laws.
* Obtain the transfer function of the quarter-car model.
* Build a state-space model for the half-car system.
* Simulate the car driving over a 25 cm × 30 cm bump at different speeds.
* Analyze the maximum body bounce, the pitch angle and the position of each wheel.
* Evaluate how stiffness and damping affect comfort and stability.

---

## Quarter-Car Model

![Quarter-car diagram](photos/quarter-car-diagram.png)

The force balance on both masses, in the Laplace domain, gives:

$$
(m_1s^2+bs+k_1)Y_1(s)=(bs+k_1)Y_2(s)
$$

$$
(m_2s^2+bs+k_1+k_2)Y_2(s)=k_2X(s)+(bs+k_1)Y_1(s)
$$

Solving for the body position $Y_1$ with respect to the road input $X$:

$$
\frac{Y_1(s)}{X(s)}=\frac{k_2(bs+k_1)}{-(bs+k_1)^2+(m_2s^2+bs+k_1+k_2)(m_1s^2+bs+k_1)}
$$

### Parameters

The parameters were based on a **BMW X5 xDrive30d (G05)** of about 2120 kg:

| Parameter | Value |
| --- | ---: |
| Sprung mass (¼ of the car) | 540 kg |
| Unsprung mass (wheel) | 40 kg |
| Suspension stiffness | 160,000 N/m |
| Tire stiffness | 160,000 N/m |
| Damping coefficient | 1,500 N·s/m |

---

## Half-Car Model

![Half-car diagram](photos/half-car-diagram.png)

The half-car model adds the body's pitch angle $\phi$, the front and rear distances to the center of gravity ($b_1$, $b_2$) and the body's moment of inertia $I_3$. Four coupled equations describe the body heave, the body pitch and the vertical motion of each wheel.

![Half-car parameters](photos/half-car-model-parameters.jpg)

### State-Space Representation

$$
\dot{x}=Ax+Bu \qquad y=Cx+Du
$$

with the state vector

$$
x=\begin{bmatrix}x_s & \dot{x}_s & x_u & \dot{x}_u\end{bmatrix}^T
$$

where $x_s$ is the position of the sprung mass (body) and $x_u$ the position of the unsprung mass (wheel).

$$
A=\begin{bmatrix}
0 & 1 & 0 & 0\\
-\frac{k_s}{m_s} & -\frac{b_s}{m_s} & \frac{k_s}{m_s} & \frac{b_s}{m_s}\\
0 & 0 & 0 & 1\\
\frac{k_s}{m_u} & \frac{b_s}{m_u} & -\frac{k_s+k_t}{m_u} & -\frac{b_s}{m_u}
\end{bmatrix}
\qquad
B=\begin{bmatrix}0\\0\\0\\\frac{k_t}{m_u}\end{bmatrix}
$$

$$
C=\begin{bmatrix}1 & 0 & 0 & 0\end{bmatrix} \qquad D=0
$$

The output is the body position, chosen to evaluate passenger comfort. The road input acts only on the wheel, and $D = 0$ because the road does not act directly on the output.

---

## MATLAB & Simulink Implementation

The half-car equations were implemented in a **MATLAB Function block** inside Simulink. The bump is built from step and sine-wave blocks, with a delay between the front and rear wheel that depends on the car's speed.

![Simulink half-car model](photos/simulink-half-car-model.png)

![Simulink subsystem](photos/simulink-half-car-subsystem.png)

![Half-car equations in the MATLAB Function block](photos/matlab-function-half-car-equations.png)

A MATLAB script runs the Simulink model in a loop for different speeds and stores the maximum body bounce $x_{max}$ for each one.

---

## Results

### Maximum bounce vs. speed

![Maximum bounce vs speed](photos/max-bounce-vs-speed.png)

* The maximum body bounce is highest at low speed: about **0.067 m at 20 km/h**.
* It drops sharply between 20 and 30 km/h.
* From about 30 km/h the curve flattens and the suspension shows less bounce.
* The quarter-car and half-car models gave almost the same curve. The bump is applied symmetrically and the system is well damped, so the vertical bounce dominates over the pitch.

### Half-car signals

| Body center position $x_c$ | Wheel positions $x_1$, $x_2$ | Body pitch angle |
| --- | --- | --- |
| ![Xc](photos/body-center-position-xc.png) | ![X1 and X2](photos/wheel-positions-x1-x2.png) | ![Pitch](photos/pitch-angle.png) |

All signals settle around **30 s**, with no sustained oscillation or resonance. The system behaves as an underdamped second-order system, which balances comfort with a fast response to the road.

---

## Individual Work: Quarter-Car Simulation by Four Methods

Before the team project, I modeled a single-mass quarter-car ($m$ = 250 kg, $k$ = 15,000 N/m, $b$ = 1,000 N·s/m) and simulated its step response with four methods:

1. Transfer function in MATLAB (`tf`, `step`)
2. Simulink with transfer-function and derivative blocks
3. Direct solution of the differential equation with `ode45`
4. State-space representation (`ss`, `lsim`)

All four methods gave the same position, velocity and acceleration responses.

| Step response | Simulink model | State-space response |
| --- | --- | --- |
| ![Step](photos/quarter-car-step-response.png) | ![Simulink](photos/quarter-car-simulink.png) | ![State space](photos/quarter-car-state-space-response.png) |

---

## Discussion & Limitations

* Higher stiffness transmits more force to the body and reduces comfort; too little stiffness cannot absorb the impact.
* More damping means fewer oscillations; less damping makes the system take longer to settle.
* The model is linear, with constant stiffness and only vertical motion.
* It does not consider the wheel losing contact with the ground at high speed. A proposed improvement is a wheel–ground contact logic that sets the tire force to zero while the wheel is in the air.

---

## Repository Contents

| Folder | Content |
| --- | --- |
| `final-report/` | Team report (quarter-car and half-car) and individual quarter-car report, each in Spanish (original), English and German |
| `presentation/` | Final presentation in Spanish (original) and English |
| `code/half-car/` | Simulink model `half_car_ride_model.slx` (R2023a) and the speed-sweep script |
| `code/quarter-car/` | MATLAB scripts for the individual quarter-car simulation (transfer function, `ode45`, state space) |
| `photos/` | Diagrams, Simulink models and result plots |

---

## Technologies

**MATLAB · Simulink · State-Space Modeling · Transfer Functions · Newton's Laws · ode45 · Vehicle Dynamics · Passive Suspension · Quarter-Car Model · Half-Car Model · System Simulation**

---

## Team

* José Pablo Rodríguez Pinal (team leader)
* Emilio Marroquín Treviño
* German Emiliano Rojas Lobatón
