# Ball Balancing Beam

A beam that balances a ping-pong ball on its own. An ultrasonic sensor tracks the ball, and a servo tilts the beam to keep it in place, even after it's pushed.

![Demo of the beam bringing the ball back after a push](media/demo.gif)

[Watch the full demo video](media/demo.mp4)

## Overview

I wanted to work on a project that combined mechanical design, electronics, 3D printing and PID control. The goal was to get the beam to hold a ping-pong ball in one spot, even after it gets pushed.
| Result | Value |
|---|---|
| Recovery after a push (back within 10 mm) | 2.9 s and 2.7 s |
| Largest push it recovered from | About 76 mm |
| Control loop speed | 25 times per second |
| Custom 3D-printed parts | 8 |

## How It Works

1. The HC-SR04 sensor measures how far away the ball is.
2. The Arduino compares that to where the ball should be.
3. A PID controller works out how much to tilt the beam.
4. The servo tilts the beam through a small link, and the ball rolls back toward the target.

### PID Control

The tilt comes from three terms added together, where $e$ is how far the ball is from the target and $v$ is how fast it's moving:

$$\text{tilt} = K_P e + K_I \int e dt - K_D v$$

| Term | Value | What It Does |
|---|---|---|
| Proportional ($K_P$) | 1.2 | Tilts more when the ball is farther from the target |
| Integral ($K_I$) | 0.3 | Slowly fixes a ball that settles off to one side |
| Derivative ($K_D$) | 1.6 | Slows the ball down so it doesn't roll past the target |

Tuning was mostly trial and error: run it, watch what the ball does, change a value and try again. On the first runs the ball took a while to settle, so I raised $K_D$ to slow it down more and lowered $K_P$ and $K_I$ so the beam wouldn't push as hard. Errors under 8 mm are ignored, which cuts down on the servo twitching once the ball is in place.

## Mechanical Design

<img src="media/assembly_cad.png" alt="SolidWorks assembly" width="600">

*The full assembly in SolidWorks.*

I designed the parts in SolidWorks and put them together in an assembly to check the fit before printing anything. The beam is two 6 mm wooden dowels that sit in a printed cradle, and the whole thing pivots on an M4 bolt. I printed everything in PLA on my Bambu Lab A1.

| Part | Purpose |
|---|---|
| Base | Holds the post, servo bracket, breadboard and Arduino |
| Pivot post | Holds the beam up at its pivot |
| Cradle | Holds the two rods and connects to the pivot and link |
| Link | Connects the servo to the cradle |
| Servo bracket | Holds the servo, with slots to adjust its position |
| Sensor bracket | Holds the sensor and aims it at the ball |
| Ball stop | Keeps the ball from getting too close to the sensor |
| Plain end | Holds the rods together at the far end |

All of the STL files are in the [`cad`](cad) folder.

<img src="media/assembly_photo.jpg" alt="Top view of the finished build" width="420">

*The finished build from above. The electronics sit on the base beside the beam.*

## Electronics

<img src="media/wiring_diagram.png" alt="Wiring diagram" width="700">

*The circuit in Tinkercad. The power supply takes the place of the breadboard power module I used, and the resistor values are typical ones.*

The servo runs off its own 5 V supply with a 470 µF capacitor, so it doesn't affect the sensor or the Arduino when it draws a lot of current. The two supplies share a ground. I used the LCD and potentiometer for testing, and the final code doesn't need them.

## Results

![Ball position after each push](media/recovery_graph.png)

*Ball position during the demo, where 0 is the spot it settles at. After the first two pushes, it was back within 10 mm in under 3 seconds.*

These numbers come from tracking the ball in the demo video, using its 40 mm diameter as the scale, so the distances are approximate. The gap in the line is where my hand covers the ball. The data is in the [`data`](data) folder.

## Problems I Ran Into

**The sensor readings were way off.** With the ball at the pivot, the sensor was off by about 38 mm. It turned out the bracket was loose on the rods, so the sensor wasn't pointing at the ball. I reprinted it with tighter holes and a 3° downward tilt, and the error dropped to about 7 mm.

**Some echoes still bounced.** Farther down the beam, the sound sometimes bounced off something else before coming back. That path is longer, so a bad reading makes the ball look farther away than it is. To get around it, the code uses the closest of the last five readings, and I moved the target closer to the sensor where the readings are better.

**The servo kept jittering.** It would click and shake instead of moving smoothly. The problem was a weak 9 V battery, so I swapped it out and later switched to a wall adapter.

**The rods were loose.** The dowels measured 6.0 mm with calipers, smaller than what I designed for. I resized the holes and reprinted the parts that hold them.

## What I'd Improve

- Swap the ultrasonic sensor for a laser one, so the ball can balance right at the pivot
- Use the potentiometer to move the target while it's running
