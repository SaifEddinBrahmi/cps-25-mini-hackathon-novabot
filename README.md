[![Review Assignment Due Date](https://classroom.github.com/assets/deadline-readme-button-22041afd0340ce965d47ae6ef1cefeee28c7c493a6346c4f15d667ab976d596c.svg)](https://classroom.github.com/a/LnaYywFW)
# CPS 25 - Part II: Mini-Hackathon — "Follow, Balance, and Autopilot!"

Welcome to the **2-Day Mini-Hackathon** featuring the **Pololu 3Pi+ 2040 Robot**!  
Your mission is to design, tune, and deploy an **autonomous control strategy** that guides your robot through the arena shown below.

![Arena](img/Arena2.jpg)


## Challenge Overview

Your robot must complete the following **four stages** in sequence:

| Stage | Description | Objective |
|--------|--------------|------------|
| **(1)** | **Calibrate** | Calibrate then Start: The robot begins by calibrating its sensors and then starts to move autonomously. |
| **(2)** | **Follow** | Line Following: Follow the black line precisely along the track, handling straight, curved, and sharp turns. |
| **(3)** | **Balance** | Self-Balancing Bridge: Cross a seesaw platform and maintain **stable balance for 5 seconds** at the center before continuing. |
| **(4)** | **Autopilot** | Autonomous Driving to Finish: After crossing the bridge, the robot must navigate a short autonomous section to reach the finish zone. |

The final objective: Complete the full circuit **autonomously, smoothly, and robustly**!

---

## Learning Objectives

You will learn and demonstrate:
- **Sensor calibration** for accurate line following.  
- **PID Tuning and Closed-loop balance control** using IMU or gyroscope data.  
- **Finite-state machine design** to handle multi-phase autonomous tasks.  
- **Autonomous decision-making** under uncertainty.  
- **Collaborative development and version control** using Git and GitHub.

In this, you will need to overcome
- Sensor noise and calibration drift.  
- PID parameter instability on different surface segments.  
- Maintaining balance on a moving/tilting surface.  
- Robust transitions between distinct control modes (line-following → balancing → autonomous navigation).  
- Integration under time pressure in a team setting.

---

## 2-Day Schedule (Tentative)

| Phase | Time | Activity | Description |
|-------|------|----------|-------------|
| 0 | **The Day before**| Get set | Team formation + self introduction to Lingua Franca. |
| 1 | **Fri. 31/10 09:00-10:00** | Kickoff | Overview, rules, arena, and the repo starter code. |
| 2 | **Fri. 31/10 10:00-10:30** | Teams & place organization | Set-up the roles and working environment. |
| 3 | **Fri. 31/10 10:30-11:00** | Design | Architeture and Behavior design. |
| 4 | **Fri. 31/10 11:00-14:00** | Sensor Calibration & PID Line Following | Teams implement and tune line following using IR sensors. Mentors assist with calibration and testing. |
| 5 | **Fri. 31/10 14:00-18:00** | Balancing & FSM Integration | Implement the balancing phase and integrate with line-following logic. |
| 6 | **Sat. 01/11 08:00-12:30** | Odometry & Autonomous navigation | Sensor fusion (opional), navigate & integrate all modules, test, refine parameters. |
| 7 | **Sat. 01/11 12:30-14:30** | Dry run | Test the full circuit.  |
| 8 | **Sat. 01/11 14:30-17:00** | The Battle | Live demo of each team's robot run, scoring, and achievements announcement. |

> __NOTE__: Since only 2 robots are available, during phases 1 - 5, time will be divided among groups to access them. A projection will keep track of the process.


## Team Rules

- Teams must consist of **3 to 5 participants**.  
- Code must be **tracked with Git**, with **frequent commits from all team members**.
- Work should **can be** divided in parallel across tasks (e.g., calibration, line following, balancing, autonomous driving).
- Each feature or module should be developed in a separate branch, followed by a Pull Request (PR).
- Peer validation is mandatory: at least one other team member must review and approve each PR before merging into main.
- All contributions should be documented clearly in the repository. Commit messages should be concise but informative (e.g., feat: improve PID stability on balance phase).
- Each team must provide clear and structured documentation of their design decisions in the project root directory. This will also ensure transparency, reproducibility, and fair evaluation. Two markdown files are required:
	* `COLLABORATORS.md`: where you will list all team members and describes how responsibilities were shared during the hackathon.
	* `SOLUTION.md`: where you will describe your technical approach, design reasoning, and key challenges.


# Code organization and Development Workflow

Each team must maintain a clean, modular, and collaborative codebase throughout the hackathon. The repository should clearly document the structure, coding conventions, and contributions of each team member.

Teams have two main architectural options for organizing their project code:

## **Option A**: Using Lingua Franca (Recommended for Advanced Teams)

Teams may choose to use [Lingua Franca (LF)](https://www.lf-lang.org/), a coordination language designed for deterministic and time-synchronized execution of distributed and embedded systems.
LF allows teams to:

 - Design the robot’s logic as a set of reactors that communicate through logical time events.
 - Structure the project in a modular and predictable way, simplifying debugging and extensions.
 - Integrate directly with the Pololu 3pi+ 2040 Robot SDK, as LF builds on top of the Raspberry Pi Pico SDK and the Pololu robot library.

This option promotes formal reasoning about concurrency and timing and is particularly suited for teams interested in research-grade or reproducible control strategies.

> __NOTE__: If you choose this option, your contributions will be in [`lingua-franca-starter`](./lingua-franca-starter/) directory. The [`README.md`](./lingua-franca-starter/README.md) will walk you through the code organization.

## **Option B**: Using the Pololu and Pico SDKs Directly

Teams may alternatively develop directly in C using the Pico SDK and Pololu robot libraries, as practiced in the Part I labs.
This approach provides lower-level control and is suitable for teams who wish to focus on optimization, direct hardware interfacing, and tuning.

> __NOTE__: If you choose this option, your contributions will be in [`pico-pololu-starter`](./pico-pololu-starter/) directory. The [`READNE.md`](./pico-pololu-starter/README.md) file will walk you through the code organization.

# Getting Started with the Challenge

Before you begin, make sure you are familiar with the following key concepts and practices.

## Topics to Review

- **IR Sensors for Line Detection**: 
  Review [Section 6.5: Line and Bump Sensors](https://www.pololu.com/docs/0J86/6.5) from the [Pololu 3pi+ 2040 Robot User’s Guide](https://www.pololu.com/docs/0J86). Note that it is **not recommended** to use line sensors and bump sensors simultaneously.

- **Calibration**: Learn how to calibrate your sensors accurately to ensure consistent readings during your runs.

- **Line Following (PI Control) and Balancing**:  Implement a control loop that periodically adjusts wheel speeds to maintain sensor readings near a desired setpoint. As a hint, consider using a **PI controller** to achieve stable line following behavior. Consider reading the article availbale here about [PID vs. Other Control Methods](https://www.realpars.com/blog/pid-vs-advanced-control-methods) and watching the associated video for more information into the topic.

- **Odometry and Sensor Fusion (Optional)**: Building on concepts from Lab 3, you can use wheel encoders to estimate the robot's position and navigate to the FINISH point during the autopilot phase. For improved accuracy, you may combine (fuse) data from the IMU and the wheel encoders to obtain more reliable position estimates. This step is optional. You are encouraged to explore resources, including LLMs, to learn about the Kalman Filter and how to implement it for sensor fusion. 

- **Exploring the Codebase**:   Even if you are using the `pico-pololu-starter` project, you are encouraged to explore the C code inside the LF library and example programs for inspiration.


## Required Practices

- Calibrate your sensors before every run.  
- Keep wheel speeds within safe and reasonable limits.  
- Use the OLED display to show system status and timing information. 
- At the end of a lap, when you reach the FINISH point, log timing data per phase into the OLED display. This should stay until the robot is powered off.
- Structure your project into clear modules (e.g. `follower`, `balancer`, `autopilot`).  
- Implement state machines to switch between behaviors in a predictable manner.  
- Commit early and often!


# The Battle Format 

The challenge will take place in a tournament-style competition where robots compete 1 vs 1.  

## Competition Rounds

1. Quarter Finals  
2. Semi Finals  
3. Final

Each match will consist of two robots attempting to complete the challenge course autonomously. The first criteria is completion, the second is timing.
Performance in each match will determine which teams advance to the next round.


## Awards

1. **Grand Champion** — Highest acheivements.
2. **Best Control Logic** — For the most stable and efficient FSM + PID implementation. 
3. **Most Balance** — Creative sensing or adaptive balancing.  
4. **Crowd Favorite** — Voted by peers for design, style, or presentation.


## Scoring

Performance will be evaluated based on:
- Completion of each phase (e.g., calibration, line following, autopilot).  
- Time Efficiency — speed, smoothness, and stability of the robot’s motion.
- Accuracy and robustness — how well each phase is executed.    
- Code quality and structure — clarity, modularity, and correctness of your implementation.

A shared sheet with the detailed evaluation criteria will keep track of the scores.

**Enjoy!**



# Reference & Acknowledgments

The LF starter code is derived from the [Lingua Franca Embedded Lab](https://github.com/lf-lang/embedded-lab). See `LICENCE` under `lingua-franca-starter`.