# Automatic Speed Limiter for Two-Wheeler

A GPS-based embedded system that automatically limits two-wheeler speed in accident-prone and school zones to improve road safety.

## Overview

Overspeeding in accident-prone and school zones is a major cause of road accidents involving two-wheelers. Speed-limit signs alone often fail because riders do not always comply. This project proposes a simple, cost-effective system that uses GPS location data to detect restricted zones and automatically reduce throttle output when the vehicle enters one — without depending on rider intervention.

The venture name for the concept is **LIMITRON**.

## How It Works

1. A GPS module continuously provides the vehicle's latitude and longitude.
2. The Arduino Uno compares the current location with predefined restricted zones (coordinates and radius) using the Haversine distance formula.
3. Inside a restricted zone, the controller reduces the PWM throttle signal (from full output to a limited value), slowing the vehicle through the motor driver.
4. Outside restricted zones, full throttle output is restored.
5. A buzzer alerts the rider before entering a restricted zone and during automatic deceleration.

Zone speed limits in the design are set at **30 km/h, 40 km/h and 60 km/h** for different road stretches.

## Hardware Used

| Component | Purpose |
|---|---|
| Arduino Uno | Central controller — processes GPS data and controls outputs |
| GPS module | Provides real-time location data |
| L298N motor driver | Controls motor/throttle speed |
| DC motor | Represents the throttle actuator in the prototype |
| AT24C256 EEPROM | Stores restricted-zone coordinates and speed limits |
| Buzzer | Rider alerts |
| LED indicators | System status indication |
| 12V battery pack | Power supply |
| Breadboard | Prototyping |

## Software Used

- Arduino IDE
- TinyGPS++ library for GPS data parsing
- SoftwareSerial for GPS communication
- Tinkercad for circuit simulation
- Google Maps API (zone identification in the design)

## Source Code

The Arduino sketch is available in [`src/automatic_speed_limiter.ino`](src/automatic_speed_limiter.ino). It reads GPS coordinates, checks whether the vehicle is inside any predefined accident-prone zone in Chennai, and switches the PWM throttle output between normal (255) and limited (128).

## Validation

The prototype was tested in simulated accident-prone zones:

- The buzzer alert notified the rider about 200 metres before a restricted zone.
- If the rider slowed down manually, the system did not interfere with throttle control.
- If the rider did not slow down, the system automatically reduced motor speed until it matched the limit.
- The system was also simulated in Tinkercad before hardware implementation.

## Publication

This work was published as:

> P. Prakash, G. Sankeerthan, **G. Tejeswaran**, G. Gopinath, “Design of a wireless GPS-based speed control system for two-wheeler safety,” *Proceedings of SPIE*, Vol. 14168, Sixth International Conference on Optical and Wireless Technologies (OWT 2025), article 141681S.

## Team

- Gopinath G
- Sankeerthan G
- Tejeswaran G

Guided by Dr. P. Prakash, Sri Sairam Engineering College, Chennai.

## Future Scope

- Integration with real-time traffic data and smart-city traffic management systems
- Expansion to scooters, cars and public transport
- Machine-learning-based dynamic speed adjustment using road conditions and rider behaviour
- Improved location accuracy by combining GPS with additional sensing technologies

## Sustainable Development Goals

- **SDG 3:** Good Health and Well-being
- **SDG 9:** Industry, Innovation and Infrastructure
- **SDG 11:** Sustainable Cities and Communities
