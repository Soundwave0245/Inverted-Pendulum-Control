# STM32 Rotary Inverted Pendulum

**Automatic Swing-Up and Cascaded PID Balance Control**

An STM32-based rotary inverted pendulum (Furuta pendulum)
featuring automatic swing-up, upright stabilization, and
rotary arm position control.

Developed during my freshman year at Harbin Institute of Technology.

## 1. Experimental Demonstration

**May 18, 2026 · Harbin, China**

[▶ Watch the experimental demonstration](./Experimental%20Demonstration.mp4)

## 2. Project Overview

The rotary inverted pendulum is a classic nonlinear,
underactuated, and inherently unstable mechanical system.

This project implements an embedded control system capable
of swinging the pendulum up from its downward equilibrium
and maintaining its upright position through feedback control.

### Key Features

- Automatic swing-up using a finite-state machine
- Cascaded PID control for upright stabilization
- Rotary arm position regulation
- Real-time sensor feedback
- PWM-based motor control
- OLED-based real-time parameter monitoring

## 3. Hardware and Software

| Component | Specification |
|---|---|
| Microcontroller | STM32F10x |
| Programming Language | C |
| Development Environment | Keil MDK-ARM |
| Firmware Library | STM32 Standard Peripheral Library |
| Angle Measurement | ADC-based sensing |
| Position Measurement | Encoder |
| Motor Control | PWM |
| Display | OLED |

## 4. Control Strategy

The control system consists of two primary operating stages.

### 4.1 Automatic Swing-Up

A finite-state machine coordinates motor actuation to
progressively increase the pendulum's oscillation amplitude.

Once the pendulum enters the predefined upright capture
region, the controller transitions to balance control.

### 4.2 Cascaded PID Control

The stabilization controller consists of two feedback loops.

- **Inner loop — Angle control**

  Maintains the pendulum near its upright equilibrium
  by adjusting the motor PWM output.

- **Outer loop — Position control**

  Regulates the rotary arm position by adjusting the
  reference angle of the inner loop.

### Controller Parameters

| Parameter | Angle Loop | Position Loop |
|---|---:|---:|
| Kp | 0.30 | 0.40 |
| Ki | 0.01 | 0.00 |
| Kd | 0.40 | 4.00 |

The outer loop operates as a PD controller under the
current parameter configuration.

## 5. Where It All Started

May 18, 2026.

I was a first-year undergraduate at Harbin Institute
of Technology.

With limited resources and challenging working conditions,
I developed this project in the study room of Dormitory B06
on Campus II.

I still remember the moment when the pendulum finally
stood upright on its own.

This project was one of my earliest experiences in bringing
feedback control theory into a physical system.

*That little study room became my laboratory.*

## 6. Acknowledgements

I would like to express my sincere gratitude to
**江协科技 (Jiangxie Technology)** for their educational
resources, reference implementations, and technical guidance.

This project was developed based on their instructional
materials and example code.

Their work helped me establish a practical foundation
in embedded systems, feedback control, and experimental
engineering.

## 7. Author

**Baowen Cheng (程宝文)**

School of Astronautics  
Harbin Institute of Technology  
Harbin, China

Research interests:
- Robotics
- Control Engineering
- Embedded Systems
- Autonomous Systems

---

*May 2026 · Freshman Year*
